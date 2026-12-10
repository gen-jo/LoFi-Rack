#pragma once

#include <JuceHeader.h>

#include "DSP/Rack/RackEngine.h"
#include "UI/Hosts/RackVisuals.h"

#if JucePlugin_Build_Standalone
#include <BA_StandaloneTransport/BA_StandaloneTransport.h>
#include <BA_AudioFilePlayer/BA_AudioFilePlayer.h>
#endif

class PluginProcessor : public juce::AudioProcessor
{
public:
    PluginProcessor();
    ~PluginProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    const juce::AudioPlayHead* getCustomPlayhead() const noexcept;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

#if JucePlugin_Build_Standalone
    BA::StandaloneTransport::Controller& standaloneTransportController() noexcept;
    const BA::StandaloneTransport::Controller& standaloneTransportController() const noexcept;

   #if USE_AUDIO_FILE_PLAYER
    BA::AudioFilePlayer::Controller& audioFilePlayerController() noexcept;
    const BA::AudioFilePlayer::Controller& audioFilePlayerController() const noexcept;
   #endif
#endif

    juce::AudioProcessorValueTreeState& parameters() noexcept { return valueTreeState; }
    LofiRack::RackEngine& rack() noexcept { return rackEngine; }
    LofiRack::UI::RackVisuals& visuals() noexcept { return rackVisuals; }

private:
#if JucePlugin_Build_Standalone
    BA::StandaloneTransport::Controller standaloneTransport;

   #if USE_AUDIO_FILE_PLAYER
    BA::AudioFilePlayer::Controller audioFilePlayer;
   #endif
#endif

    LofiRack::RackEngine rackEngine;
    juce::AudioProcessorValueTreeState valueTreeState;
    LofiRack::UI::RackVisuals rackVisuals { rackEngine };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginProcessor)
};
