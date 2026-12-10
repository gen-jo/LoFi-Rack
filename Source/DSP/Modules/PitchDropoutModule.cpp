#include "PitchDropoutModule.h"

#include <cmath>

namespace LofiRack
{
namespace
{
namespace Ids = BA::PitchDropout::Parameters::Ids;

enum Index
{
    chance = 0,
    amount,
    mode,
    width,
    trigger,
    muffle,
    noiseAmount,
    mix,
    noiseType,
    noiseFollow,
    pitchAmount,
    warble,
    count
};

ParameterSpec makeFloat (const char* id, const char* name, float defaultValue)
{
    ParameterSpec spec;
    spec.key = id;
    spec.sourceName = id;
    spec.name = name;
    spec.unit = "%";
    spec.kind = ParameterSpec::Kind::continuous;
    spec.minimum = 0.0f;
    spec.maximum = 100.0f;
    spec.defaultValue = defaultValue;
    return spec;
}

ParameterSpec makeChoice (const char* id, const char* name, const juce::StringArray& choices)
{
    ParameterSpec spec;
    spec.key = id;
    spec.sourceName = id;
    spec.name = name;
    spec.kind = ParameterSpec::Kind::choice;
    spec.minimum = 0.0f;
    spec.maximum = static_cast<float> (choices.size() - 1);
    spec.defaultValue = 0.0f;
    spec.choices = choices;
    return spec;
}

ParameterSpec makeToggle (const char* id, const char* name)
{
    ParameterSpec spec;
    spec.key = id;
    spec.sourceName = id;
    spec.name = name;
    spec.kind = ParameterSpec::Kind::toggle;
    spec.minimum = 0.0f;
    spec.maximum = 1.0f;
    spec.defaultValue = 0.0f;
    return spec;
}
} // namespace

std::vector<ParameterSpec> PitchDropoutModule::createParameterSpecs()
{
    using namespace BA::PitchDropout::Parameters;

    // Same order, ranges and defaults as PitchDropoutParameters.cpp (createLayout).
    return {
        makeFloat (Ids::chance, "Chance", 50.0f),
        makeFloat (Ids::amount, "Amount", 50.0f),
        makeChoice (Ids::mode, "Mode", modeChoices()),
        makeFloat (Ids::width, "Width", 0.0f),
        makeToggle (Ids::trigger, "Trigger"),
        makeFloat (Ids::muffle, "Muffle", 0.0f),
        makeFloat (Ids::noiseAmount, "Noise Amount", 0.0f),
        makeFloat (Ids::mix, "Mix", 100.0f),
        makeChoice (Ids::noiseType, "Noise Type", noiseTypeChoices()),
        makeFloat (Ids::noiseFollow, "Noise Follow", 100.0f),
        makeFloat (Ids::pitchAmount, "Pitch Depth", 100.0f),
        makeFloat (Ids::warble, "Warble", 0.0f)
    };
}

PitchDropoutModule::PitchDropoutModule (ModuleInfo moduleInfo)
    : LofiModule (std::move (moduleInfo))
{
    jassert (getInfo().parameters.size() == static_cast<size_t> (Index::count));
}

void PitchDropoutModule::prepare (const double sampleRate, const int maximumBlockSize)
{
    juce::ignoreUnused (maximumBlockSize);
    engine.prepare (sampleRate);
    tapeWarble.prepare (sampleRate);
    transportTickProvider.prepare (sampleRate);
    visualisationData.prepare();
}

void PitchDropoutModule::reset()
{
    engine.reset();
    tapeWarble.reset();
    transportTickProvider.reset();
    visualisationData.reset();
}

BA::PitchDropout::Parameters::Values PitchDropoutModule::toEngineValues (const std::vector<float>& values) const noexcept
{
    BA::PitchDropout::Parameters::Values result;
    const auto get = [&values] (const Index index) { return static_cast<double> (values[static_cast<size_t> (index)]); };

    result.chance = get (chance);
    result.amount = get (amount);
    result.mode = juce::roundToInt (get (mode));
    result.width = get (width);
    result.trigger = get (trigger);
    result.muffle = get (muffle);
    result.noiseAmount = get (noiseAmount);
    result.mix = get (mix);
    result.noiseType = juce::roundToInt (get (noiseType));
    result.noiseFollow = get (noiseFollow);
    result.pitchAmount = get (pitchAmount);
    result.warble = get (warble);
    return result;
}

void PitchDropoutModule::processBlock (juce::AudioBuffer<float>& buffer,
                                       const ProcessContext& context,
                                       const std::vector<float>& values) noexcept
{
    const auto numSamples = buffer.getNumSamples();
    const auto numChannels = buffer.getNumChannels();

    if (numChannels == 0)
        return;

    // A later chunk of the same host block continues the ticks of the chunk before.
    const auto tickBlock = context.sampleOffset == 0 ? transportTickProvider.beginBlock (context.playHead, numSamples)
                                                     : transportTickProvider.continueBlock (numSamples);

    auto* leftChannel = buffer.getWritePointer (0);
    auto* rightChannel = numChannels > 1 ? buffer.getWritePointer (1) : nullptr;

    // Same flow as LoFi-Pitch-Dropout-2 PluginProcessor::processBlock (b206dc6).
    auto parameters = toEngineValues (values);

    const auto mixNorm = parameters.mix * 0.01;
    parameters.amount *= mixNorm;
    parameters.noiseAmount *= mixNorm;
    parameters.muffle *= mixNorm;
    parameters.warble *= mixNorm;
    parameters.pitchAmount *= mixNorm;

    visualisationData.beginBlock();

    for (auto sample = 0; sample < numSamples; ++sample)
    {
        const auto tick = tickBlock.tickAtSample (sample);

        const auto warbleNorm = parameters.warble / 100.0;
        parameters.warbleLfoMod = warbleNorm > 0.001 ? std::sin (tapeWarble.getPhase()) * warbleNorm * 0.12
                                                     : 0.0;

        const auto leftInput = leftChannel[sample];
        const auto rightInput = rightChannel != nullptr ? rightChannel[sample] : leftInput;
        const auto output = engine.processSample (leftInput, rightInput, tick, parameters);

        auto finalLeft = output.left;
        auto finalRight = rightChannel != nullptr ? output.right : output.left;
        tapeWarble.processSample (finalLeft, finalRight, parameters.warble / 100.0);

        leftChannel[sample] = finalLeft;

        if (rightChannel != nullptr)
            rightChannel[sample] = finalRight;

        visualisationData.pushSample (output.visualLeft, rightChannel != nullptr ? output.visualRight : output.visualLeft);
    }

    visualisationData.endBlock();
}
} // namespace LofiRack
