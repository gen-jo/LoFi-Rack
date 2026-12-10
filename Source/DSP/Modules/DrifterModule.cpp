#include "DrifterModule.h"
#include "GenParameterNames.h"
#include "../Drifter/RnboDrifterPatcher.h"

#include <RNBO.h>

#include <cmath>
#include <limits>

namespace LofiRack
{
namespace
{
float notSent() noexcept
{
    return std::numeric_limits<float>::quiet_NaN();
}

juce::String keyFromRnboId (const juce::String& rnboId)
{
    return rnboId.fromLastOccurrenceOf ("/", false, false).toLowerCase();
}
} // namespace

DrifterModule::DrifterModule (ModuleInfo moduleInfo)
    : LofiModule (std::move (moduleInfo)),
      rnbo (std::make_unique<RNBO::CoreObject> (RNBO::UniquePtr<RNBO::PatcherInterface> (RNBO::createLoFiDrifter())))
{
    std::vector<ParameterSpec> specs;

    for (RNBO::ParameterIndex index = 0; index < rnbo->getNumParameters(); ++index)
    {
        RNBO::ParameterInfo info;
        rnbo->getParameterInfo (index, &info);

        if (! info.visible || info.type != RNBO::ParameterTypeNumber)
            continue;

        const juce::String rnboId (rnbo->getParameterId (index));

        ParameterSpec spec;
        spec.sourceName = rnboId;
        spec.key = keyFromRnboId (rnboId);
        const auto idTail = rnboId.fromLastOccurrenceOf ("/", false, false);
        spec.name = GenNames::toDisplayName (idTail.substring (0, 1).toUpperCase() + idTail.substring (1));
        spec.unit = juce::String (info.unit);
        spec.minimum = static_cast<float> (info.min);
        spec.maximum = static_cast<float> (info.max);
        spec.defaultValue = static_cast<float> (info.initialValue);

        if (info.enumValues != nullptr && info.steps > 1)
        {
            for (auto step = 0; step < info.steps; ++step)
                spec.choices.add (juce::String (info.enumValues[step]));

            spec.kind = ParameterSpec::Kind::choice;
        }
        else if (info.steps == 1)
        {
            spec.kind = ParameterSpec::Kind::toggle;
        }
        else
        {
            spec.kind = ParameterSpec::Kind::continuous;

            // RNBO "steps" quantise the value, as in the plugin's sliders (RNBOEditor).
            if (info.steps > 1)
                spec.interval = (spec.maximum - spec.minimum) / static_cast<float> (info.steps - 1);
        }

        specs.push_back (spec);
        rnboIndices.push_back (static_cast<int> (index));
    }

    setParameterSpecs (std::move (specs));
    lastSentValues.assign (rnboIndices.size(), notSent());
}

DrifterModule::~DrifterModule() = default;

void DrifterModule::prepare (const double sampleRate, const int maximumBlockSize)
{
    maximumChunk = juce::jmax (1, maximumBlockSize);
    rnbo->prepareToProcess (sampleRate, static_cast<RNBO::Index> (maximumChunk), true);

    numRnboInputs = static_cast<int> (rnbo->getNumInputChannels());
    numRnboOutputs = static_cast<int> (rnbo->getNumOutputChannels());

    inputStorage.assign (static_cast<size_t> (numRnboInputs), std::vector<double> (static_cast<size_t> (maximumChunk), 0.0));
    outputStorage.assign (static_cast<size_t> (numRnboOutputs), std::vector<double> (static_cast<size_t> (maximumChunk), 0.0));
    inputPointers.resize (inputStorage.size());
    outputPointers.resize (outputStorage.size());

    for (size_t i = 0; i < inputStorage.size(); ++i)
        inputPointers[i] = inputStorage[i].data();

    for (size_t i = 0; i < outputStorage.size(); ++i)
        outputPointers[i] = outputStorage[i].data();

    prepareVisualSignals (juce::jmax (0, numRnboOutputs - 2), maximumChunk);

    lastSentValues.assign (rnboIndices.size(), notSent());
    lastBpm = -1.0;
    lastIsPlaying = -1;
}

void DrifterModule::reset()
{
    // RNBO has no lighter reset than preparing again with force = true.
    if (maximumChunk > 0)
        rnbo->prepareToProcess (rnbo->getSampleRate(), static_cast<RNBO::Index> (maximumChunk), true);

    lastSentValues.assign (rnboIndices.size(), notSent());
}

void DrifterModule::sendTransport (const ProcessContext& context) noexcept
{
    const auto now = rnbo->getCurrentTime();

    if (! juce::exactlyEqual (context.bpm, lastBpm))
    {
        rnbo->scheduleEvent (RNBO::TempoEvent (now, context.bpm));
        lastBpm = context.bpm;
    }

    const auto isPlaying = context.isPlaying ? 1 : 0;

    if (isPlaying != lastIsPlaying)
    {
        rnbo->scheduleEvent (RNBO::TransportEvent (now, context.isPlaying ? RNBO::TransportState::RUNNING
                                                                          : RNBO::TransportState::STOPPED));
        lastIsPlaying = isPlaying;
    }

    if (context.isPlaying && context.hasPpqPosition && context.sampleOffset == 0)
        rnbo->scheduleEvent (RNBO::BeatTimeEvent (now, context.ppqPosition));
}

void DrifterModule::processBlock (juce::AudioBuffer<float>& buffer,
                                  const ProcessContext& context,
                                  const std::vector<float>& values) noexcept
{
    if (maximumChunk <= 0)
        return;

    for (size_t i = 0; i < rnboIndices.size(); ++i)
    {
        if (! (values[i] == lastSentValues[i]))
        {
            rnbo->setParameterValue (static_cast<RNBO::ParameterIndex> (rnboIndices[i]), static_cast<RNBO::ParameterValue> (values[i]));
            lastSentValues[i] = values[i];
        }
    }

    sendTransport (context);

    for (auto start = 0; start < buffer.getNumSamples(); start += maximumChunk)
        processChunk (buffer, start, juce::jmin (maximumChunk, buffer.getNumSamples() - start), context);
}

void DrifterModule::processChunk (juce::AudioBuffer<float>& buffer,
                                  const int startSample,
                                  const int numSamples,
                                  const ProcessContext& context) noexcept
{
    const auto numChannels = buffer.getNumChannels();

    if (numChannels == 0)
        return;

    for (auto input = 0; input < numRnboInputs; ++input)
    {
        const auto* source = buffer.getReadPointer (juce::jmin (input, numChannels - 1), startSample);
        auto& destination = inputStorage[static_cast<size_t> (input)];

        for (auto sample = 0; sample < numSamples; ++sample)
            destination[static_cast<size_t> (sample)] = static_cast<double> (source[sample]);
    }

    rnbo->process (static_cast<const RNBO::SampleValue* const*> (inputPointers.data()),
                   static_cast<RNBO::Index> (numRnboInputs),
                   static_cast<RNBO::SampleValue* const*> (outputPointers.data()),
                   static_cast<RNBO::Index> (numRnboOutputs),
                   static_cast<RNBO::Index> (numSamples));

    // Outputs after the stereo pair drive the plugin's display.
    if (numRnboOutputs > 2)
        pushVisualSignals (outputPointers.data() + 2, numRnboOutputs - 2, numSamples, context);

    for (auto channel = 0; channel < numChannels; ++channel)
    {
        const auto outputIndex = juce::jmin (channel, juce::jmin (numRnboOutputs, 2) - 1);

        if (outputIndex < 0)
            break;

        const auto* source = outputPointers[static_cast<size_t> (outputIndex)];
        auto* destination = buffer.getWritePointer (channel, startSample);

        for (auto sample = 0; sample < numSamples; ++sample)
            destination[sample] = static_cast<float> (source[sample]);
    }
}
} // namespace LofiRack
