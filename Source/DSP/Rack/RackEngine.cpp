#include "RackEngine.h"
#include "RackParameters.h"

#include <algorithm>

namespace LofiRack
{
namespace
{
constexpr int bitsPerSlot = 4;
constexpr std::uint32_t slotMask = 0xF;
} // namespace

RackEngine::RackEngine (std::vector<std::unique_ptr<LofiModule>> rackModules)
    : modules (std::move (rackModules)),
      slots (modules.size())
{
    jassert (! modules.empty() && modules.size() <= audioOrder.size());
    packedOrder.store (pack (defaultOrder (getNumModules())));
}

std::vector<const ModuleInfo*> RackEngine::getModuleInfos() const
{
    std::vector<const ModuleInfo*> infos;

    for (const auto& module : modules)
        infos.push_back (&module->getInfo());

    return infos;
}

void RackEngine::bindParameters (juce::AudioProcessorValueTreeState& state)
{
    age = state.getRawParameterValue (RackParameters::ageId);
    magnitude = state.getRawParameterValue (RackParameters::magnitudeId);

    for (size_t i = 0; i < modules.size(); ++i)
    {
        modules[i]->bindParameters (state);
        slots[i].power = state.getRawParameterValue (powerParameterId (modules[i]->getInfo()));
        jassert (slots[i].power != nullptr);
    }
}

void RackEngine::prepare (const double sampleRate, const int maximumBlockSize, const int numChannels)
{
    for (auto& module : modules)
    {
        module->prepare (sampleRate, maximumBlockSize);

        if (auto* sink = module->getVisualSink())
            sink->prepare (sampleRate, maximumBlockSize);
    }

    dryBuffer.setSize (juce::jmax (1, numChannels), juce::jmax (1, maximumBlockSize), false, true, false);
    fadeStep = static_cast<float> (1.0 / juce::jmax (1.0, powerFadeSeconds * sampleRate));

    for (auto& slot : slots)
        slot.gain = slot.power == nullptr || slot.power->load() >= 0.5f ? 1.0f : 0.0f;

    smoothedAge.reset (sampleRate, macroRampSeconds);
    smoothedMagnitude.reset (sampleRate, macroRampSeconds);
    smoothedAge.setCurrentAndTargetValue (readMacro (age, 0.0f));
    smoothedMagnitude.setCurrentAndTargetValue (readMacro (magnitude, 1.0f));
}

float RackEngine::readMacro (const std::atomic<float>* parameter, const float fallback) const noexcept
{
    return parameter != nullptr ? parameter->load (std::memory_order_relaxed) * 0.01f : fallback;
}

void RackEngine::reset()
{
    for (auto& module : modules)
        module->reset();
}

RackEngine::Order RackEngine::defaultOrder (const int numModules)
{
    Order order (static_cast<size_t> (numModules));

    for (auto i = 0; i < numModules; ++i)
        order[static_cast<size_t> (i)] = i;

    return order;
}

std::uint32_t RackEngine::pack (const Order& order) noexcept
{
    std::uint32_t packed = 0;

    for (size_t position = 0; position < order.size(); ++position)
        packed |= (static_cast<std::uint32_t> (order[position]) & slotMask) << (position * bitsPerSlot);

    return packed;
}

RackEngine::Order RackEngine::unpack (const std::uint32_t packed) const
{
    Order order (modules.size());

    for (size_t position = 0; position < order.size(); ++position)
        order[position] = static_cast<int> ((packed >> (position * bitsPerSlot)) & slotMask);

    return order;
}

bool RackEngine::setOrder (const Order& newOrder)
{
    if (newOrder.size() != modules.size())
        return false;

    auto sorted = newOrder;
    std::sort (sorted.begin(), sorted.end());

    if (sorted != defaultOrder (getNumModules()))
        return false;

    packedOrder.store (pack (newOrder), std::memory_order_release);
    return true;
}

RackEngine::Order RackEngine::getOrder() const
{
    return unpack (packedOrder.load (std::memory_order_acquire));
}

bool RackEngine::isSlotActive (const int moduleIndex) const noexcept
{
    return slots[static_cast<size_t> (moduleIndex)].gain > 0.0f;
}

ProcessContext RackEngine::makeContext (const juce::AudioPlayHead* playHead) noexcept
{
    ProcessContext context;
    context.playHead = playHead;

    if (playHead != nullptr)
    {
        if (const auto position = playHead->getPosition())
        {
            if (const auto bpm = position->getBpm())
                context.bpm = *bpm;

            context.isPlaying = position->getIsPlaying();

            if (const auto ppq = position->getPpqPosition())
            {
                context.ppqPosition = *ppq;
                context.hasPpqPosition = true;
            }
        }
    }

    return context;
}

void RackEngine::process (juce::AudioBuffer<float>& buffer, const juce::AudioPlayHead* playHead) noexcept
{
    auto context = makeContext (playHead);
    smoothedAge.setTargetValue (readMacro (age, 0.0f));
    smoothedMagnitude.setTargetValue (readMacro (magnitude, 1.0f));

    const auto packed = packedOrder.load (std::memory_order_acquire);

    for (size_t position = 0; position < modules.size(); ++position)
        audioOrder[position] = static_cast<int> ((packed >> (position * bitsPerSlot)) & slotMask);

    const auto numSamples = buffer.getNumSamples();

    // Steady macros: one call per module for the whole block.
    if (! smoothedAge.isSmoothing() && ! smoothedMagnitude.isSmoothing())
    {
        context.age = smoothedAge.getCurrentValue();
        context.magnitude = smoothedMagnitude.getCurrentValue();
        processChain (buffer, context);
        return;
    }

    // A macro glides: short chunks, so the module values (gen~ / RNBO parameters, PD2 mix)
    // follow the glide in small steps instead of one jump per host block.
    for (auto start = 0; start < numSamples; start += macroChunkSize)
    {
        const auto length = juce::jmin (macroChunkSize, numSamples - start);
        context.age = smoothedAge.skip (length);
        context.magnitude = smoothedMagnitude.skip (length);
        context.sampleOffset = start;

        // Refers to the host buffer; no allocation for up to 32 channels.
        juce::AudioBuffer<float> chunk (buffer.getArrayOfWritePointers(), buffer.getNumChannels(), start, length);
        processChain (chunk, context);
    }
}

void RackEngine::processChain (juce::AudioBuffer<float>& buffer, const ProcessContext& context) noexcept
{
    for (size_t position = 0; position < modules.size(); ++position)
        processSlot (audioOrder[position], buffer, context);
}

void RackEngine::processSlot (const int moduleIndex, juce::AudioBuffer<float>& buffer, const ProcessContext& context) noexcept
{
    auto& slot = slots[static_cast<size_t> (moduleIndex)];
    const auto target = slot.power == nullptr || slot.power->load (std::memory_order_relaxed) >= 0.5f ? 1.0f : 0.0f;
    auto& module = *modules[static_cast<size_t> (moduleIndex)];

    // Fully off: skip the module, the audio passes unchanged.
    if (target == 0.0f && slot.gain == 0.0f)
        return;

    // Fully on: no extra work, the module output is used as is.
    if (target == 1.0f && slot.gain == 1.0f)
    {
        module.process (buffer, context);
        return;
    }

    // Fading in or out: crossfade between dry and processed audio.
    const auto numSamples = buffer.getNumSamples();
    const auto numChannels = juce::jmin (buffer.getNumChannels(), dryBuffer.getNumChannels());

    if (numSamples > dryBuffer.getNumSamples())
    {
        // Host sent a larger block than prepared: switch without a fade rather than allocate.
        slot.gain = target;

        if (target > 0.0f)
            module.process (buffer, context);
        else
            module.clearAudioMemory();

        return;
    }

    for (auto channel = 0; channel < numChannels; ++channel)
        dryBuffer.copyFrom (channel, 0, buffer, channel, 0, numSamples);

    module.process (buffer, context);

    auto gain = slot.gain;

    for (auto sample = 0; sample < numSamples; ++sample)
    {
        gain = target > gain ? juce::jmin (target, gain + fadeStep) : juce::jmax (target, gain - fadeStep);

        for (auto channel = 0; channel < numChannels; ++channel)
        {
            const auto dry = dryBuffer.getSample (channel, sample);
            const auto wet = buffer.getSample (channel, sample);
            buffer.setSample (channel, sample, dry + (wet - dry) * gain);
        }
    }

    slot.gain = gain;

    // Faded out completely: clear tape and delay buffers now, while the slot is silent.
    if (gain == 0.0f)
        module.clearAudioMemory();
}
} // namespace LofiRack
