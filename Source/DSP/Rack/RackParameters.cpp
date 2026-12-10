#include "RackParameters.h"

namespace LofiRack::RackParameters
{
namespace
{
std::unique_ptr<juce::RangedAudioParameter> createParameter (const ModuleInfo& module, const ParameterSpec& spec)
{
    const juce::ParameterID id { parameterId (module, spec), versionHint };
    const auto name = module.displayName + " " + spec.name;

    switch (spec.kind)
    {
        case ParameterSpec::Kind::toggle:
            return std::make_unique<juce::AudioParameterBool> (id, name, spec.defaultValue >= 0.5f);

        case ParameterSpec::Kind::choice:
            return std::make_unique<juce::AudioParameterChoice> (id, name, spec.choices,
                                                                 juce::roundToInt (spec.defaultValue - spec.minimum));

        case ParameterSpec::Kind::integer:
            return std::make_unique<juce::AudioParameterInt> (id, name,
                                                              juce::roundToInt (spec.minimum),
                                                              juce::roundToInt (spec.maximum),
                                                              juce::roundToInt (spec.defaultValue));

        case ParameterSpec::Kind::continuous:
            break;
    }

    return std::make_unique<juce::AudioParameterFloat> (id, name,
                                                        juce::NormalisableRange<float> (spec.minimum, spec.maximum, spec.interval),
                                                        spec.defaultValue,
                                                        juce::AudioParameterFloatAttributes().withLabel (spec.unit));
}
} // namespace

juce::AudioProcessorValueTreeState::ParameterLayout createLayout (const std::vector<const ModuleInfo*>& modules)
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { ageId, versionHint },
                                                             "Age",
                                                             juce::NormalisableRange<float> (0.0f, 100.0f),
                                                             0.0f,
                                                             juce::AudioParameterFloatAttributes().withLabel ("%")));

    layout.add (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { magnitudeId, versionHint },
                                                             "Magnitude",
                                                             juce::NormalisableRange<float> (0.0f, 100.0f),
                                                             100.0f,
                                                             juce::AudioParameterFloatAttributes().withLabel ("%")));

    for (const auto* module : modules)
    {
        layout.add (std::make_unique<juce::AudioParameterBool> (juce::ParameterID { powerParameterId (*module), versionHint },
                                                                module->displayName + " On",
                                                                true));

        for (const auto& spec : module->parameters)
            layout.add (createParameter (*module, spec));
    }

    return layout;
}

juce::StringArray allParameterIds (const std::vector<const ModuleInfo*>& modules)
{
    juce::StringArray ids { ageId, magnitudeId };

    for (const auto* module : modules)
    {
        ids.add (powerParameterId (*module));

        for (const auto& spec : module->parameters)
            ids.add (parameterId (*module, spec));
    }

    return ids;
}
} // namespace LofiRack::RackParameters
