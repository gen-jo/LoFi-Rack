#include "GenModule.h"
#include "GenParameterNames.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace LofiRack
{
namespace
{
constexpr double specSampleRate = 44100.0;
constexpr int specBlockSize = 512;

float notSent() noexcept
{
    return std::numeric_limits<float>::quiet_NaN();
}
} // namespace

GenModule::GenModule (const Gen::ExportApi& exportApi, ModuleInfo moduleInfo)
    : LofiModule (std::move (moduleInfo)),
      api (exportApi)
{
    createState (specSampleRate, specBlockSize);

    std::vector<ParameterSpec> specs;

    for (auto index = 0; index < api.numParams(); ++index)
    {
        const juce::String genName (api.getParameterName (state, index));

        if (GenNames::isPlayheadBpm (genName))
            bpmIndex = index;
        else if (GenNames::isPlayheadIsPlaying (genName))
            isPlayingIndex = index;

        const auto spec = GenNames::parse (genName,
                                           static_cast<float> (api.getParameterMinimum (state, index)),
                                           static_cast<float> (api.getParameterMaximum (state, index)),
                                           static_cast<float> (api.getParameter (state, index)));

        if (spec.has_value())
        {
            specs.push_back (*spec);
            genIndices.push_back (index);
        }
    }

    setParameterSpecs (std::move (specs));
    lastSentValues.assign (genIndices.size(), notSent());
}

GenModule::~GenModule()
{
    destroyState();
}

void GenModule::createState (const double sampleRate, const int blockSize)
{
    destroyState();

    state = api.create (static_cast<Gen::Param> (sampleRate), blockSize);
    jassert (state != nullptr);

    stateSampleRate = sampleRate;
    numGenInputs = api.numInputs();
    numGenOutputs = api.numOutputs();
}

void GenModule::destroyState() noexcept
{
    if (state != nullptr)
        api.destroy (state);

    state = nullptr;
}

void GenModule::prepare (const double sampleRate, const int maximumBlockSize)
{
    const auto blockSize = juce::jmax (1, maximumBlockSize);

    if (state == nullptr || ! juce::approximatelyEqual (sampleRate, stateSampleRate) || blockSize > maximumChunk)
        createState (sampleRate, blockSize);

    maximumChunk = blockSize;

    const auto allocate = [blockSize] (auto& storage, auto& pointers, const int count)
    {
        storage.assign (static_cast<size_t> (count), std::vector<Gen::Sample> (static_cast<size_t> (blockSize), Gen::Sample {}));
        pointers.resize (static_cast<size_t> (count));

        for (size_t i = 0; i < storage.size(); ++i)
            pointers[i] = storage[i].data();
    };

    allocate (inputStorage, inputPointers, numGenInputs);
    allocate (outputStorage, outputPointers, numGenOutputs);
    prepareVisualSignals (juce::jmax (0, numGenOutputs - 2), blockSize);

    lastSentValues.assign (genIndices.size(), notSent());
    lastBpm = -1.0f;
    lastIsPlaying = -1.0f;
}

void GenModule::reset()
{
    if (state != nullptr)
        api.reset (state);

    // gen~ reset() restores the export's own defaults, so send every value again.
    lastSentValues.assign (genIndices.size(), notSent());
    lastBpm = -1.0f;
    lastIsPlaying = -1.0f;
}

void GenModule::clearAudioMemory() noexcept
{
    // gen~ reset() zeroes its delay lines and data buffers in place (no allocation after the
    // first reset). It also restores the export's defaults, so every value is sent again.
    if (state != nullptr)
        api.reset (state);

    std::fill (lastSentValues.begin(), lastSentValues.end(), notSent());
    lastBpm = -1.0f;
    lastIsPlaying = -1.0f;
}

void GenModule::processBlock (juce::AudioBuffer<float>& buffer,
                              const ProcessContext& context,
                              const std::vector<float>& values) noexcept
{
    if (state == nullptr || maximumChunk <= 0)
        return;

    for (size_t i = 0; i < genIndices.size(); ++i)
    {
        // NaN never compares equal, so the first block after prepare() sends everything.
        if (! (values[i] == lastSentValues[i]))
        {
            api.setParameter (state, genIndices[i], static_cast<Gen::Param> (values[i]));
            lastSentValues[i] = values[i];
        }
    }

    const auto bpm = static_cast<float> (context.bpm);
    const auto isPlaying = context.isPlaying ? 1.0f : 0.0f;

    if (bpmIndex >= 0 && ! juce::exactlyEqual (bpm, lastBpm))
    {
        api.setParameter (state, bpmIndex, static_cast<Gen::Param> (bpm));
        lastBpm = bpm;
    }

    if (isPlayingIndex >= 0 && ! juce::exactlyEqual (isPlaying, lastIsPlaying))
    {
        api.setParameter (state, isPlayingIndex, static_cast<Gen::Param> (isPlaying));
        lastIsPlaying = isPlaying;
    }

    for (auto start = 0; start < buffer.getNumSamples(); start += maximumChunk)
        processChunk (buffer, start, juce::jmin (maximumChunk, buffer.getNumSamples() - start), context);
}

void GenModule::processChunk (juce::AudioBuffer<float>& buffer,
                              const int startSample,
                              const int numSamples,
                              const ProcessContext& context) noexcept
{
    const auto numChannels = buffer.getNumChannels();

    if (numChannels == 0)
        return;

    for (auto input = 0; input < numGenInputs; ++input)
    {
        const auto* source = buffer.getReadPointer (juce::jmin (input, numChannels - 1), startSample);
        auto* destination = inputPointers[static_cast<size_t> (input)];

        for (auto sample = 0; sample < numSamples; ++sample)
            destination[sample] = static_cast<Gen::Sample> (source[sample]);
    }

    api.perform (state, inputPointers.data(), numGenInputs, outputPointers.data(), numGenOutputs, numSamples);

    // Outputs after the stereo pair drive the plugin's display.
    if (numGenOutputs > 2)
        pushVisualSignals (outputPointers.data() + 2, numGenOutputs - 2, numSamples, context);

    for (auto channel = 0; channel < numChannels; ++channel)
    {
        const auto outputIndex = juce::jmin (channel, juce::jmin (numGenOutputs, 2) - 1);

        if (outputIndex < 0)
            break;

        const auto* source = outputPointers[static_cast<size_t> (outputIndex)];
        auto* destination = buffer.getWritePointer (channel, startSample);

        for (auto sample = 0; sample < numSamples; ++sample)
            destination[sample] = static_cast<float> (source[sample]);
    }
}
} // namespace LofiRack
