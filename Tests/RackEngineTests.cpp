#include "RackTestHelpers.h"

#include "../Source/DSP/Modules/GenParameterNames.h"
#include "../Source/DSP/PitchDropout/PitchDropoutParameters.h"
#include "../Source/DSP/Rack/MacroMapping.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

using namespace LofiRackTests;
using Catch::Matchers::WithinAbs;

namespace
{
constexpr double sampleRate = 48000.0;
constexpr int blockSize = 512;

/** Test module: y = x * multiply + add. */
class ArithmeticModule final : public LofiRack::LofiModule
{
public:
    ArithmeticModule (float multiplyBy, float addValue)
        : LofiModule (makeInfo()), multiply (multiplyBy), add (addValue)
    {
    }

    void prepare (double, int) override {}
    void reset() override {}

private:
    static LofiRack::ModuleInfo makeInfo()
    {
        LofiRack::ModuleInfo info;
        info.prefix = "test_";
        info.displayName = "Test";
        return info;
    }

    void processBlock (juce::AudioBuffer<float>& buffer, const LofiRack::ProcessContext&, const std::vector<float>&) noexcept override
    {
        for (auto channel = 0; channel < buffer.getNumChannels(); ++channel)
            for (auto sample = 0; sample < buffer.getNumSamples(); ++sample)
                buffer.setSample (channel, sample, buffer.getSample (channel, sample) * multiply + add);
    }

    float multiply = 1.0f;
    float add = 0.0f;
};

void processSeconds (RackHost& host, double seconds, juce::Random& random, bool checkFinite = true)
{
    juce::AudioBuffer<float> buffer (2, blockSize);
    juce::MidiBuffer midi;
    const auto blocks = static_cast<int> (seconds * sampleRate / blockSize);

    for (auto block = 0; block < blocks; ++block)
    {
        fillNoise (buffer, random);
        host.processBlock (buffer, midi);

        if (checkFinite)
            REQUIRE (allFinite (buffer));
    }
}
} // namespace

TEST_CASE ("AGE adds an offset and MAGNITUDE scales", "[macros]")
{
    using namespace LofiRack::Macros;

    CHECK_THAT (applyAge (0.0f, 0.0f, 100.0f, 0.3f, 1.0f), WithinAbs (30.0f, 1.0e-5));
    CHECK_THAT (applyAge (50.0f, 0.0f, 100.0f, 0.3f, 1.0f), WithinAbs (80.0f, 1.0e-5));
    CHECK_THAT (applyAge (90.0f, 0.0f, 100.0f, 0.3f, 1.0f), WithinAbs (100.0f, 1.0e-5));
    CHECK_THAT (applyAge (40.0f, 0.0f, 100.0f, 0.0f, 1.0f), WithinAbs (40.0f, 1.0e-5));

    // A curve keeps the offset small at low and middle AGE (Flux Machine Saturate: depth 0.3, curve 2.5).
    CHECK_THAT (applyAge (0.0f, 0.0f, 100.0f, 0.5f, 0.3f, 2.5f), WithinAbs (5.303f, 1.0e-3));
    CHECK_THAT (applyAge (0.0f, 0.0f, 100.0f, 1.0f, 0.3f, 2.5f), WithinAbs (30.0f, 1.0e-4));
    CHECK_THAT (applyMagnitude (80.0f, 0.0f, 0.5f), WithinAbs (40.0f, 1.0e-5));
    CHECK_THAT (applyMagnitude (80.0f, 0.0f, 1.0f), WithinAbs (80.0f, 1.0e-5));
    CHECK_THAT (applyMagnitude (80.0f, 0.0f, 0.0f), WithinAbs (0.0f, 1.0e-5));
}

TEST_CASE ("gen~ parameter names are parsed", "[gen]")
{
    using namespace LofiRack;

    const auto slider = GenNames::parse ("slider_Feedback_Percent_1_0", 0.0f, 95.0f, 0.0f);
    REQUIRE (slider.has_value());
    CHECK (slider->key == "feedback");
    CHECK (slider->unit == "%");
    CHECK (slider->kind == ParameterSpec::Kind::continuous);

    const auto list = GenNames::parse ("list_Tape1Speed_3_Slow_Normal_Fast", 0.0f, 2.0f, 1.0f);
    REQUIRE (list.has_value());
    CHECK (list->key == "tape1speed");
    CHECK (list->choices == juce::StringArray { "Slow", "Normal", "Fast" });

    const auto enabled = GenNames::parse ("toggle_Tape1_Enabled", 0.0f, 1.0f, 1.0f);
    REQUIRE (enabled.has_value());
    CHECK (enabled->key == "tape1on");

    const auto notes = GenNames::parse ("slider_TimeNotes_Notes_1_0", 5.0f, 20.0f, 14.0f);
    REQUIRE (notes.has_value());
    CHECK (notes->kind == ParameterSpec::Kind::integer);

    CHECK_FALSE (GenNames::parse ("playhead_bpm", 0.0f, 1000.0f, 0.0f).has_value());
    CHECK_FALSE (GenNames::parse ("buffer_TapeBuffer_2000000", 0.0f, 1.0f, 0.0f).has_value());
}

TEST_CASE ("Every module processes silence and noise without NaN or Inf", "[modules]")
{
    const juce::ScopedJuceInitialiser_GUI juceInitialiser;

    for (auto solo = 0; solo < LofiRack::numModules; ++solo)
    {
        RackHost host;
        const auto infos = host.engine.getModuleInfos();

        for (auto i = 0; i < LofiRack::numModules; ++i)
            host.setParameter (LofiRack::powerParameterId (*infos[static_cast<size_t> (i)]), i == solo ? 1.0f : 0.0f);

        host.prepareToPlay (sampleRate, blockSize);
        INFO ("module " << infos[static_cast<size_t> (solo)]->displayName);

        juce::AudioBuffer<float> silence (2, blockSize);
        juce::MidiBuffer midi;

        for (auto block = 0; block < 100; ++block)
        {
            silence.clear();
            host.processBlock (silence, midi);
            REQUIRE (allFinite (silence));
        }

        juce::Random random (1234 + solo);
        processSeconds (host, 2.0, random);

        host.setParameter (LofiRack::RackParameters::ageId, 100.0f);
        host.setParameter (LofiRack::RackParameters::magnitudeId, 100.0f);
        processSeconds (host, 1.0, random);
    }
}

TEST_CASE ("The full chain processes noise at extreme macro settings", "[modules]")
{
    const juce::ScopedJuceInitialiser_GUI juceInitialiser;

    RackHost host;
    host.prepareToPlay (sampleRate, blockSize);
    juce::Random random (99);

    for (const auto age : { 0.0f, 100.0f })
    {
        for (const auto magnitude : { 0.0f, 100.0f })
        {
            host.setParameter (LofiRack::RackParameters::ageId, age);
            host.setParameter (LofiRack::RackParameters::magnitudeId, magnitude);
            processSeconds (host, 0.5, random);
        }
    }
}

TEST_CASE ("Switched-off slots pass audio bit-exact", "[bypass]")
{
    const juce::ScopedJuceInitialiser_GUI juceInitialiser;

    RackHost host;
    host.setAllSlots (false);
    host.prepareToPlay (sampleRate, blockSize);

    juce::Random random (7);
    juce::AudioBuffer<float> buffer (2, blockSize);
    juce::MidiBuffer midi;

    fillNoise (buffer, random);
    juce::AudioBuffer<float> input (buffer);
    host.processBlock (buffer, midi);
    CHECK (bitExact (buffer, input));

    SECTION ("after a fade-out the slot is bit-exact again")
    {
        host.setParameter ("pd_on", 1.0f);

        for (auto block = 0; block < 20; ++block)
        {
            fillNoise (buffer, random);
            host.processBlock (buffer, midi);
        }

        host.setParameter ("pd_on", 0.0f);

        const auto fadeBlocks = static_cast<int> (std::ceil (LofiRack::RackEngine::powerFadeSeconds * sampleRate / blockSize)) + 1;

        for (auto block = 0; block < fadeBlocks; ++block)
        {
            fillNoise (buffer, random);
            host.processBlock (buffer, midi);
            REQUIRE (allFinite (buffer));
        }

        CHECK_FALSE (host.engine.isSlotActive (static_cast<int> (LofiRack::ModuleId::pitchDropout)));

        fillNoise (buffer, random);
        input.makeCopyOf (buffer);
        host.processBlock (buffer, midi);
        CHECK (bitExact (buffer, input));
    }
}

TEST_CASE ("Changing the order changes the signal flow", "[order]")
{
    std::vector<std::unique_ptr<LofiRack::LofiModule>> modules;
    modules.push_back (std::make_unique<ArithmeticModule> (1.0f, 1.0f)); // x + 1
    modules.push_back (std::make_unique<ArithmeticModule> (2.0f, 0.0f)); // x * 2

    LofiRack::RackEngine engine (std::move (modules));
    engine.prepare (sampleRate, 16, 1);

    juce::AudioBuffer<float> buffer (1, 16);

    buffer.clear();
    engine.process (buffer, nullptr);
    CHECK_THAT (buffer.getSample (0, 0), WithinAbs (2.0f, 1.0e-6)); // (0 + 1) * 2

    REQUIRE (engine.setOrder ({ 1, 0 }));
    buffer.clear();
    engine.process (buffer, nullptr);
    CHECK_THAT (buffer.getSample (0, 0), WithinAbs (1.0f, 1.0e-6)); // 0 * 2 + 1

    CHECK_FALSE (engine.setOrder ({ 0, 0 }));
    CHECK_FALSE (engine.setOrder ({ 0 }));
    CHECK (engine.getOrder() == LofiRack::RackEngine::Order { 1, 0 });
}

TEST_CASE ("AGE and MAGNITUDE never change host parameter values", "[macros]")
{
    const juce::ScopedJuceInitialiser_GUI juceInitialiser;

    RackHost host;
    host.prepareToPlay (sampleRate, blockSize);

    const auto ids = LofiRack::RackParameters::allParameterIds (host.engine.getModuleInfos());

    host.setParameter (LofiRack::RackParameters::ageId, 100.0f);
    host.setParameter (LofiRack::RackParameters::magnitudeId, 0.0f);

    std::map<juce::String, float> before;

    for (const auto& id : ids)
        before[id] = host.getParameter (id);

    juce::Random random (3);
    processSeconds (host, 0.2, random);

    for (const auto& id : ids)
    {
        INFO (id);
        CHECK (juce::exactlyEqual (host.getParameter (id), before[id]));
    }

    // The DSP sees the macro result.
    const auto& drifter = host.engine.getModule (static_cast<int> (LofiRack::ModuleId::drifter));
    const auto hissIndex = drifter.getInfo().indexOf ("hiss");
    const auto mixIndex = drifter.getInfo().indexOf ("mix");
    REQUIRE (hissIndex >= 0);
    REQUIRE (mixIndex >= 0);
    CHECK_THAT (drifter.getEffectiveValues()[static_cast<size_t> (hissIndex)], WithinAbs (100.0f, 1.0e-4));
    CHECK_THAT (drifter.getEffectiveValues()[static_cast<size_t> (mixIndex)], WithinAbs (0.0f, 1.0e-4));

    const auto& tapestop = host.engine.getModule (static_cast<int> (LofiRack::ModuleId::tapestop));
    CHECK (tapestop.getInfo().magnitudeTargets.empty());
}

TEST_CASE ("PD2 parameters match the PD2 plugin", "[pd2]")
{
    const juce::ScopedJuceInitialiser_GUI juceInitialiser;

    struct Pd2Host final : juce::AudioProcessor
    {
        Pd2Host() : state (*this, nullptr, "PD2", BA::PitchDropout::Parameters::createLayout()) {}
        const juce::String getName() const override { return {}; }
        void prepareToPlay (double, int) override {}
        void releaseResources() override {}
        void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override {}
        bool acceptsMidi() const override { return false; }
        bool producesMidi() const override { return false; }
        double getTailLengthSeconds() const override { return 0.0; }
        juce::AudioProcessorEditor* createEditor() override { return nullptr; }
        bool hasEditor() const override { return false; }
        int getNumPrograms() override { return 1; }
        int getCurrentProgram() override { return 0; }
        void setCurrentProgram (int) override {}
        const juce::String getProgramName (int) override { return {}; }
        void changeProgramName (int, const juce::String&) override {}
        void getStateInformation (juce::MemoryBlock&) override {}
        void setStateInformation (const void*, int) override {}
        juce::AudioProcessorValueTreeState state;
    } pd2;

    RackHost host;
    const auto& info = host.engine.getModule (static_cast<int> (LofiRack::ModuleId::pitchDropout)).getInfo();

    for (const auto& spec : info.parameters)
    {
        INFO (spec.key);
        auto* original = dynamic_cast<juce::RangedAudioParameter*> (pd2.state.getParameter (spec.sourceName));
        REQUIRE (original != nullptr);
        CHECK_THAT (original->getNormalisableRange().start, WithinAbs (spec.minimum, 1.0e-5));
        CHECK_THAT (original->getNormalisableRange().end, WithinAbs (spec.maximum, 1.0e-5));
        CHECK_THAT (original->convertFrom0to1 (original->getDefaultValue()), WithinAbs (spec.defaultValue, 1.0e-4));
    }
}

TEST_CASE ("Audio passes through every module and the modules act on it", "[modules]")
{
    const juce::ScopedJuceInitialiser_GUI juceInitialiser;

    for (auto solo = 0; solo < LofiRack::numModules; ++solo)
    {
        RackHost host;
        const auto infos = host.engine.getModuleInfos();
        const auto& info = *infos[static_cast<size_t> (solo)];
        INFO ("module " << info.displayName);

        for (auto i = 0; i < LofiRack::numModules; ++i)
            host.setParameter (LofiRack::powerParameterId (*infos[static_cast<size_t> (i)]), i == solo ? 1.0f : 0.0f);

        host.prepareToPlay (sampleRate, blockSize);

        juce::Random random (42);
        juce::AudioBuffer<float> buffer (2, blockSize);
        juce::MidiBuffer midi;
        double inputEnergy = 0.0, outputEnergy = 0.0, differenceEnergy = 0.0;

        for (auto block = 0; block < static_cast<int> (3.0 * sampleRate / blockSize); ++block)
        {
            fillNoise (buffer, random, 0.25f);
            const juce::AudioBuffer<float> input (buffer);
            host.processBlock (buffer, midi);

            if (block < 20) // let delay lines fill
                continue;

            for (auto channel = 0; channel < 2; ++channel)
            {
                for (auto sample = 0; sample < blockSize; ++sample)
                {
                    const auto in = static_cast<double> (input.getSample (channel, sample));
                    const auto out = static_cast<double> (buffer.getSample (channel, sample));
                    inputEnergy += in * in;
                    outputEnergy += out * out;
                    differenceEnergy += (out - in) * (out - in);
                }
            }
        }

        // Audio comes out (no module mutes the chain at its defaults).
        CHECK (outputEnergy > 0.1 * inputEnergy);

        // The module is really in the signal path. Tapestop is a pass-through until triggered.
        if (info.id != LofiRack::ModuleId::tapestop)
            CHECK (differenceEnergy > 1.0e-4 * inputEnergy);
    }
}

TEST_CASE ("A slot that is switched off and on again does not play old audio", "[bypass]")
{
    const juce::ScopedJuceInitialiser_GUI juceInitialiser;

    const auto echoEnergyAfterNoise = [] (bool cyclePower)
    {
        RackHost host;
        solo (host, LofiRack::ModuleId::playtime);
        host.setParameter ("pt_feedback", 60.0f);
        host.setParameter ("pt_mix", 100.0f);
        host.prepareToPlay (sampleRate, blockSize);

        juce::Random random (5);
        juce::AudioBuffer<float> buffer (2, blockSize);
        juce::MidiBuffer midi;

        for (auto block = 0; block < 100; ++block)
        {
            fillNoise (buffer, random);
            host.processBlock (buffer, midi);
        }

        if (cyclePower)
        {
            host.setParameter ("pt_on", 0.0f);

            for (auto block = 0; block < 4; ++block)
            {
                buffer.clear();
                host.processBlock (buffer, midi);
            }

            host.setParameter ("pt_on", 1.0f);
        }

        double energy = 0.0;

        for (auto block = 0; block < 200; ++block)
        {
            buffer.clear();
            host.processBlock (buffer, midi);

            for (auto channel = 0; channel < 2; ++channel)
                for (auto sample = 0; sample < blockSize; ++sample)
                    energy += static_cast<double> (buffer.getSample (channel, sample)) * buffer.getSample (channel, sample);
        }

        return energy;
    };

    const auto withoutCycle = echoEnergyAfterNoise (false);
    const auto withCycle = echoEnergyAfterNoise (true);

    REQUIRE (withoutCycle > 1.0); // Playtime really echoes the noise
    CHECK (withCycle < withoutCycle * 0.01);
}

namespace
{
/** Test module: y = x * amount; MAGNITUDE scales amount. */
class GainModule final : public LofiRack::LofiModule
{
public:
    GainModule() : LofiModule (makeInfo()) {}

    void prepare (double, int) override {}
    void reset() override {}

private:
    static LofiRack::ModuleInfo makeInfo()
    {
        LofiRack::ModuleInfo info;
        info.prefix = "gain_";
        info.displayName = "Gain";
        LofiRack::ParameterSpec amount;
        amount.key = "amount";
        amount.name = "Amount";
        amount.defaultValue = 1.0f;
        info.parameters = { amount };
        info.magnitudeTargets = { { "amount" } };
        return info;
    }

    void processBlock (juce::AudioBuffer<float>& buffer, const LofiRack::ProcessContext&, const std::vector<float>& values) noexcept override
    {
        buffer.applyGain (values[0]);
    }
};
} // namespace

TEST_CASE ("A MAGNITUDE jump glides instead of stepping once per block", "[macros]")
{
    std::vector<std::unique_ptr<LofiRack::LofiModule>> modules;
    modules.push_back (std::make_unique<GainModule>());
    RackHost host (std::move (modules));
    host.prepareToPlay (sampleRate, blockSize);

    juce::AudioBuffer<float> buffer (2, blockSize);
    juce::MidiBuffer midi;
    const auto process = [&]
    {
        for (auto channel = 0; channel < 2; ++channel)
            juce::FloatVectorOperations::fill (buffer.getWritePointer (channel), 1.0f, blockSize);

        host.processBlock (buffer, midi);
    };

    process();
    CHECK (buffer.getSample (0, blockSize - 1) == 1.0f);

    host.setParameter (LofiRack::RackParameters::magnitudeId, 0.0f);

    auto previous = 1.0f;
    auto largestStep = 0.0f;
    const auto rampBlocks = static_cast<int> (std::ceil (LofiRack::RackEngine::macroRampSeconds * sampleRate / blockSize)) + 1;

    for (auto block = 0; block < rampBlocks; ++block)
    {
        process();

        for (auto sample = 0; sample < blockSize; ++sample)
        {
            largestStep = juce::jmax (largestStep, std::abs (buffer.getSample (0, sample) - previous));
            previous = buffer.getSample (0, sample);
        }
    }

    // 30 ms glide in 32-sample chunks at 48 kHz: steps of about 0.022 instead of one jump of 1.
    CHECK (largestStep < 0.03f);
    CHECK (previous == 0.0f);
}
