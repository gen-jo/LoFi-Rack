#pragma once

#include <JuceHeader.h>

#include "../Source/DSP/Modules/ModuleFactory.h"
#include "../Source/DSP/Rack/RackEngine.h"
#include "../Source/DSP/Rack/RackParameters.h"

#include <cmath>

namespace LofiRackTests
{
/** Minimal processor that owns the real rack and its host parameters, like PluginProcessor. */
class RackHost final : public juce::AudioProcessor
{
public:
    RackHost() : RackHost (LofiRack::createRackModules()) {}

    explicit RackHost (std::vector<std::unique_ptr<LofiRack::LofiModule>> modules)
        : AudioProcessor (BusesProperties()
                              .withInput ("Input", juce::AudioChannelSet::stereo(), true)
                              .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
          engine (std::move (modules)),
          state (*this, nullptr, "Parameters", LofiRack::RackParameters::createLayout (engine.getModuleInfos()))
    {
        engine.bindParameters (state);
    }

    void setParameter (const juce::String& id, float plainValue)
    {
        auto* parameter = dynamic_cast<juce::RangedAudioParameter*> (state.getParameter (id));
        jassert (parameter != nullptr);
        parameter->setValueNotifyingHost (parameter->convertTo0to1 (plainValue));
    }

    float getParameter (const juce::String& id) const
    {
        return state.getRawParameterValue (id)->load();
    }

    void setAllSlots (bool on)
    {
        for (const auto* info : engine.getModuleInfos())
            setParameter (LofiRack::powerParameterId (*info), on ? 1.0f : 0.0f);
    }

    void prepareToPlay (double sampleRate, int blockSize) override { engine.prepare (sampleRate, blockSize, 2); }
    void releaseResources() override { engine.reset(); }
    void processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { engine.process (buffer, nullptr); }

    const juce::String getName() const override { return "RackHost"; }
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

    LofiRack::RackEngine engine;
    juce::AudioProcessorValueTreeState state;
};

inline void solo (RackHost& host, LofiRack::ModuleId id)
{
    host.setAllSlots (false);
    host.setParameter (LofiRack::powerParameterId (host.engine.getModule (static_cast<int> (id)).getInfo()), 1.0f);
}

inline void fillNoise (juce::AudioBuffer<float>& buffer, juce::Random& random, float level = 0.5f)
{
    for (auto channel = 0; channel < buffer.getNumChannels(); ++channel)
        for (auto sample = 0; sample < buffer.getNumSamples(); ++sample)
            buffer.setSample (channel, sample, (random.nextFloat() * 2.0f - 1.0f) * level);
}

inline bool allFinite (const juce::AudioBuffer<float>& buffer)
{
    for (auto channel = 0; channel < buffer.getNumChannels(); ++channel)
        for (auto sample = 0; sample < buffer.getNumSamples(); ++sample)
            if (! std::isfinite (buffer.getSample (channel, sample)))
                return false;

    return true;
}

inline bool bitExact (const juce::AudioBuffer<float>& a, const juce::AudioBuffer<float>& b)
{
    if (a.getNumChannels() != b.getNumChannels() || a.getNumSamples() != b.getNumSamples())
        return false;

    for (auto channel = 0; channel < a.getNumChannels(); ++channel)
        if (std::memcmp (a.getReadPointer (channel), b.getReadPointer (channel), sizeof (float) * static_cast<size_t> (a.getNumSamples())) != 0)
            return false;

    return true;
}
} // namespace LofiRackTests
