#include "LofiModule.h"
#include "MacroMapping.h"

namespace LofiRack
{
LofiModule::LofiModule (ModuleInfo moduleInfo)
    : info (std::move (moduleInfo))
{
    // Modules that derive their parameters from the DSP call setParameterSpecs() later.
    if (! info.parameters.empty())
        setParameterSpecs (info.parameters);
}

void LofiModule::setParameterSpecs (std::vector<ParameterSpec> specs)
{
    info.parameters = std::move (specs);
    rawValues.assign (info.parameters.size(), nullptr);
    effectiveValues.resize (info.parameters.size());

    for (size_t i = 0; i < info.parameters.size(); ++i)
        effectiveValues[i] = info.parameters[i].defaultValue;

    rebuildMacroIndices();
}

void LofiModule::rebuildMacroIndices()
{
    const auto resolve = [this] (const std::vector<MacroTarget>& targets)
    {
        std::vector<ResolvedTarget> resolved;

        for (const auto& target : targets)
        {
            const auto index = info.indexOf (target.key);
            jassert (index >= 0); // a macro target names a parameter that does not exist

            if (index >= 0)
                resolved.push_back ({ index, target.depth, target.curve });
        }

        return resolved;
    };

    ageIndices = resolve (info.ageTargets);
    magnitudeIndices = resolve (info.magnitudeTargets);
}

void LofiModule::bindParameters (juce::AudioProcessorValueTreeState& state)
{
    for (size_t i = 0; i < info.parameters.size(); ++i)
    {
        rawValues[i] = state.getRawParameterValue (parameterId (info, info.parameters[i]));
        jassert (rawValues[i] != nullptr);
    }
}

void LofiModule::computeEffectiveValues (const ProcessContext& context) noexcept
{
    for (size_t i = 0; i < effectiveValues.size(); ++i)
    {
        effectiveValues[i] = rawValues[i] != nullptr ? rawValues[i]->load (std::memory_order_relaxed)
                                                     : info.parameters[i].defaultValue;
    }

    for (const auto& target : ageIndices)
    {
        const auto& spec = info.parameters[static_cast<size_t> (target.index)];
        auto& value = effectiveValues[static_cast<size_t> (target.index)];
        value = Macros::applyAge (value, spec.minimum, spec.maximum, context.age, target.depth, target.curve);
    }

    for (const auto& target : magnitudeIndices)
    {
        const auto& spec = info.parameters[static_cast<size_t> (target.index)];
        auto& value = effectiveValues[static_cast<size_t> (target.index)];
        value = Macros::applyMagnitude (value, spec.minimum, context.magnitude);
    }
}

void LofiModule::process (juce::AudioBuffer<float>& buffer, const ProcessContext& context) noexcept
{
    computeEffectiveValues (context);
    processBlock (buffer, context, effectiveValues);

    auto peak = 0.0f;

    for (auto channel = 0; channel < buffer.getNumChannels(); ++channel)
        peak = juce::jmax (peak, buffer.getMagnitude (channel, 0, buffer.getNumSamples()));

    outputPeak.store (peak, std::memory_order_relaxed);
}
void LofiModule::prepareVisualSignals (const int numSignals, const int maximumBlockSize)
{
    visualStorage.assign (static_cast<size_t> (juce::jmax (0, numSignals)),
                          std::vector<float> (static_cast<size_t> (juce::jmax (1, maximumBlockSize)), 0.0f));
    visualPointers.resize (visualStorage.size());

    for (size_t i = 0; i < visualStorage.size(); ++i)
        visualPointers[i] = visualStorage[i].data();
}

void LofiModule::pushVisualSignals (const double* const* signals,
                                    const int numSignals,
                                    const int numSamples,
                                    const ProcessContext& context) noexcept
{
    if (visualSink == nullptr || numSignals <= 0 || visualStorage.empty())
        return;

    const auto count = juce::jmin (numSignals, static_cast<int> (visualStorage.size()));
    const auto length = juce::jmin (numSamples, static_cast<int> (visualStorage.front().size()));

    for (auto signal = 0; signal < count; ++signal)
    {
        auto* destination = visualStorage[static_cast<size_t> (signal)].data();

        for (auto sample = 0; sample < length; ++sample)
            destination[sample] = static_cast<float> (signals[signal][sample]);
    }

    visualSink->push (visualPointers.data(), count, length, context);
}
} // namespace LofiRack
