#include "PluginEditor.h"
#include "PluginProcessor.h"
#include "UI/Rack/RackView.h"

#if JucePlugin_Build_Standalone
#include <BA_StandaloneTransport/BA_StandaloneTransport.h>

 #if USE_AUDIO_FILE_PLAYER
#include <BA_AudioFilePlayer/BA_AudioFilePlayer.h>
 #endif
#endif

namespace
{
// The rack is designed at 1200 x 640 and scales uniformly.
constexpr int designWidth = LofiRack::UI::RackView::designWidth;
constexpr int designHeight = LofiRack::UI::RackView::designHeight;
constexpr int minimumEditorWidth = designWidth * 3 / 4;
constexpr int maximumEditorWidth = designWidth * 2;

#if JucePlugin_Build_Standalone
constexpr int standaloneWindowGap = 12;
#endif
} // namespace

#if JucePlugin_Build_Standalone
class StandaloneTransportWindow final : public juce::DocumentWindow
{
public:
    StandaloneTransportWindow (BA::StandaloneTransport::Controller& controller,
                               const juce::String& windowTitle)
        : juce::DocumentWindow (windowTitle,
                                juce::Colour (0xffe6eaef),
                                0,
                                true)
    {
        setUsingNativeTitleBar (true);
        setTitleBarButtonsRequired (0, false);
        setResizable (false, false);
        setAlwaysOnTop (false);
        setContentOwned (new BA::StandaloneTransport::HeaderComponent (controller), true);
        setContentComponentSize (BA::StandaloneTransport::HeaderComponent::preferredWidth(),
                                 BA::StandaloneTransport::HeaderComponent::preferredHeight());
    }

    void closeButtonPressed() override {}
};

 #if USE_AUDIO_FILE_PLAYER
class StandaloneAudioFilePlayerWindow final : public juce::DocumentWindow
{
public:
    StandaloneAudioFilePlayerWindow (BA::AudioFilePlayer::Controller& controller,
                                     const juce::String& windowTitle)
        : juce::DocumentWindow (windowTitle,
                                juce::Colour (0xffeef2f6),
                                0,
                                true)
    {
        setUsingNativeTitleBar (true);
        setTitleBarButtonsRequired (0, false);
        setResizable (true, false);
        setResizeLimits (560, 220, 2400, 1400);
        setAlwaysOnTop (false);
        setContentOwned (new BA::AudioFilePlayer::Component (controller), true);
        setContentComponentSize (BA::AudioFilePlayer::Component::preferredWidth(),
                                 BA::AudioFilePlayer::Component::preferredHeight());
    }

    void closeButtonPressed() override {}
};
 #endif
#endif

PluginEditor::PluginEditor (PluginProcessor& processorToUse)
    : AudioProcessorEditor (&processorToUse),
      pluginProcessor (processorToUse),
      rackView (std::make_unique<LofiRack::UI::RackView> (processorToUse.parameters(), processorToUse.rack(), processorToUse.visuals()))
#if JucePlugin_Build_Standalone
    , standaloneTransportWindow (std::make_unique<StandaloneTransportWindow> (
          processorToUse.standaloneTransportController(),
          processorToUse.getName() + " - Transport"))

 #if USE_AUDIO_FILE_PLAYER
    , standaloneAudioFilePlayerWindow (std::make_unique<StandaloneAudioFilePlayerWindow> (
          processorToUse.audioFilePlayerController(),
          processorToUse.getName() + " - Audio File Player"))
 #endif
#endif
{
    rackView->getPresets().installFactoryPresets();
    addAndMakeVisible (*rackView);
    setResizable (true, true);
    setResizeLimits (minimumEditorWidth,
                     minimumEditorWidth * designHeight / designWidth,
                     maximumEditorWidth,
                     maximumEditorWidth * designHeight / designWidth);

    if (auto* constrainer = getConstrainer())
        constrainer->setFixedAspectRatio (static_cast<double> (designWidth) / designHeight);

#if JucePlugin_Build_Standalone
    setSize (designWidth, designHeight);
    lastStandaloneEditorBounds = getScreenBounds();
    updateStandaloneTransportWindow();

 #if USE_AUDIO_FILE_PLAYER
    updateStandaloneAudioFilePlayerWindow();
 #endif
#else
    setSize (designWidth, designHeight);
#endif
}

PluginEditor::~PluginEditor()
{
    rackView.reset();

#if JucePlugin_Build_Standalone
    standaloneTransportWindow.reset();

 #if USE_AUDIO_FILE_PLAYER
    standaloneAudioFilePlayerWindow.reset();
 #endif
#endif
}

void PluginEditor::paint (juce::Graphics& graphics)
{
    graphics.fillAll (juce::Colour (0xff1c1d21));
}

void PluginEditor::resized()
{
    rackView->setBounds (0, 0, designWidth, designHeight);
    rackView->setTransform (juce::AffineTransform::scale (static_cast<float> (getWidth()) / designWidth,
                                                          static_cast<float> (getHeight()) / designHeight));
}

void PluginEditor::moved()
{
#if JucePlugin_Build_Standalone
    const auto currentBounds = getScreenBounds();
    const auto sizeChanged = currentBounds.getWidth() != lastStandaloneEditorBounds.getWidth()
                          || currentBounds.getHeight() != lastStandaloneEditorBounds.getHeight();

    lastStandaloneEditorBounds = currentBounds;

    if (sizeChanged)
    {
        skipStandaloneTransportRepin = true;
        return;
    }

    if (skipStandaloneTransportRepin)
    {
        skipStandaloneTransportRepin = false;
        return;
    }

    updateStandaloneTransportWindow();

 #if USE_AUDIO_FILE_PLAYER
    updateStandaloneAudioFilePlayerWindow();
 #endif
#endif
}

void PluginEditor::visibilityChanged()
{
#if JucePlugin_Build_Standalone
    lastStandaloneEditorBounds = getScreenBounds();
    skipStandaloneTransportRepin = false;
    updateStandaloneTransportWindow();

 #if USE_AUDIO_FILE_PLAYER
    updateStandaloneAudioFilePlayerWindow();
 #endif
#endif
}

void PluginEditor::parentHierarchyChanged()
{
#if JucePlugin_Build_Standalone
    lastStandaloneEditorBounds = getScreenBounds();
    skipStandaloneTransportRepin = false;
    updateStandaloneTransportWindow();

 #if USE_AUDIO_FILE_PLAYER
    updateStandaloneAudioFilePlayerWindow();
 #endif
#endif
}

#if JucePlugin_Build_Standalone
void PluginEditor::updateStandaloneTransportWindow()
{
    if (standaloneTransportWindow == nullptr)
        return;

    const auto shouldBeVisible = isShowing();
    standaloneTransportWindow->setVisible (shouldBeVisible);

    if (! shouldBeVisible)
        return;

    const auto screenBounds = getScreenBounds();
    lastStandaloneEditorBounds = screenBounds;

    standaloneTransportWindow->setTopLeftPosition (screenBounds.getX(),
                                                   screenBounds.getBottom());
    standaloneTransportWindow->toFront (false);
}

 #if USE_AUDIO_FILE_PLAYER
void PluginEditor::updateStandaloneAudioFilePlayerWindow()
{
    if (standaloneAudioFilePlayerWindow == nullptr)
        return;

    const auto shouldBeVisible = isShowing();
    standaloneAudioFilePlayerWindow->setVisible (shouldBeVisible);

    if (! shouldBeVisible)
        return;

    const auto screenBounds = getScreenBounds();
    const auto transportWindowWidth = standaloneTransportWindow != nullptr
                                        ? standaloneTransportWindow->getWidth()
                                        : 0;

    standaloneAudioFilePlayerWindow->setTopLeftPosition (screenBounds.getX() + transportWindowWidth + standaloneWindowGap,
                                                          screenBounds.getBottom());
    standaloneAudioFilePlayerWindow->toFront (false);
}
 #endif
#endif
