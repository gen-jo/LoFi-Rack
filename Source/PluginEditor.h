#pragma once

#include <JuceHeader.h>
#include <memory>

#if JucePlugin_Build_Standalone
#include <BA_AudioFilePlayer/BA_AudioFilePlayer.h>
#endif

class PluginProcessor;

namespace LofiRack::UI
{
class RackView;
}

#if JucePlugin_Build_Standalone
class StandaloneTransportWindow;

 #if USE_AUDIO_FILE_PLAYER
class StandaloneAudioFilePlayerWindow;
 #endif
#endif

class PluginEditor : public juce::AudioProcessorEditor
{
public:
    explicit PluginEditor(PluginProcessor& processor);
    ~PluginEditor() override;

    void paint(juce::Graphics& graphics) override;
    void resized() override;
    void moved() override;
    void visibilityChanged() override;
    void parentHierarchyChanged() override;

private:
    PluginProcessor& pluginProcessor;

    std::unique_ptr<LofiRack::UI::RackView> rackView;

#if JucePlugin_Build_Standalone
    void updateStandaloneTransportWindow();

   #if USE_AUDIO_FILE_PLAYER
    void updateStandaloneAudioFilePlayerWindow();
   #endif

    std::unique_ptr<StandaloneTransportWindow> standaloneTransportWindow;

   #if USE_AUDIO_FILE_PLAYER
    std::unique_ptr<StandaloneAudioFilePlayerWindow> standaloneAudioFilePlayerWindow;
   #endif

    juce::Rectangle<int> lastStandaloneEditorBounds;
    bool skipStandaloneTransportRepin = false;
#endif

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};
