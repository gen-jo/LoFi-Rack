#include "PitchDropoutParameters.h"

namespace BA::PitchDropout::Parameters
{
namespace
{
double loadValue (const std::atomic<float>* value, const double fallback) noexcept
{
    return value != nullptr ? static_cast<double> (value->load (std::memory_order_relaxed)) : fallback;
}
} // namespace

Values RawPointers::read() const noexcept
{
    Values values;
    values.chance = loadValue (chance, values.chance);
    values.amount = loadValue (amount, values.amount);
    values.mode = juce::roundToInt (loadValue (mode, static_cast<double> (values.mode)));
    values.width = loadValue (width, values.width);
    values.trigger = loadValue (trigger, values.trigger);
    values.muffle = loadValue (muffle, values.muffle);
    values.noiseAmount = loadValue (noiseAmount, values.noiseAmount);
    values.mix = loadValue (mix, values.mix);
    values.noiseType = juce::roundToInt (loadValue (noiseType, static_cast<double> (values.noiseType)));
    values.noiseFollow = loadValue (noiseFollow, values.noiseFollow);
    values.pitchAmount = loadValue (pitchAmount, values.pitchAmount);
    values.warble = loadValue (warble, values.warble);
    return values;
}

juce::AudioProcessorValueTreeState::ParameterLayout createLayout()
{
    using Parameter = std::unique_ptr<juce::RangedAudioParameter>;

    std::vector<Parameter> parameters;
    parameters.reserve (12);

    parameters.push_back (std::make_unique<juce::AudioParameterFloat> (Ids::chance, "Chance", 0.0f, 100.0f, 50.0f));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> (Ids::amount, "Amount", 0.0f, 100.0f, 50.0f));
    parameters.push_back (std::make_unique<juce::AudioParameterChoice> (Ids::mode, "Mode", modeChoices(), 0));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> (Ids::width, "Width", 0.0f, 100.0f, 0.0f));
    parameters.push_back (std::make_unique<juce::AudioParameterBool> (Ids::trigger, "Trigger", false));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> (Ids::muffle, "Muffle", 0.0f, 100.0f, 0.0f));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> (Ids::noiseAmount, "Noise Amount", 0.0f, 100.0f, 0.0f));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> (Ids::mix, "Mix", 0.0f, 100.0f, 100.0f));
    parameters.push_back (std::make_unique<juce::AudioParameterChoice> (Ids::noiseType, "Noise Type", noiseTypeChoices(), 0));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> (Ids::noiseFollow, "Noise Follow", 0.0f, 100.0f, 100.0f));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> (Ids::pitchAmount, "Pitch Depth", 0.0f, 100.0f, 100.0f));
    parameters.push_back (std::make_unique<juce::AudioParameterFloat> (Ids::warble, "Warble", 0.0f, 100.0f, 0.0f));

    return { parameters.begin(), parameters.end() };
}

RawPointers makeRawPointers (juce::AudioProcessorValueTreeState& state) noexcept
{
    return {
        state.getRawParameterValue (Ids::chance),
        state.getRawParameterValue (Ids::amount),
        state.getRawParameterValue (Ids::mode),
        state.getRawParameterValue (Ids::width),
        state.getRawParameterValue (Ids::trigger),
        state.getRawParameterValue (Ids::muffle),
        state.getRawParameterValue (Ids::noiseAmount),
        state.getRawParameterValue (Ids::mix),
        state.getRawParameterValue (Ids::noiseType),
        state.getRawParameterValue (Ids::noiseFollow),
        state.getRawParameterValue (Ids::pitchAmount),
        state.getRawParameterValue (Ids::warble)
    };
}

const juce::StringArray& modeChoices()
{
    static const juce::StringArray choices { "Cassette Flux",
                                             "Tape Stall",
                                             "Crinkle",
                                             "Broken VHS",
                                             "Old Reel",
                                             "Swell",
                                             "Ghost Drift" };
    return choices;
}

const juce::StringArray& noiseTypeChoices()
{
    static const juce::StringArray choices { "Analog",
                                             "Tape",
                                             "Vinyl",
                                             "Digital" };
    return choices;
}
} // namespace BA::PitchDropout::Parameters
