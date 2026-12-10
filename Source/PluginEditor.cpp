#include "PluginEditor.h"
#include "PluginProcessor.h"

#if JucePlugin_Build_Standalone
#include <BA_StandaloneTransport/BA_StandaloneTransport.h>

 #if USE_AUDIO_FILE_PLAYER
#include <BA_AudioFilePlayer/BA_AudioFilePlayer.h>
 #endif
#endif

namespace
{
constexpr int minimumEditorWidth = 520;
constexpr int minimumEditorHeight = 280;
constexpr int maximumEditorWidth = 1920;
constexpr int maximumEditorHeight = 1440;

#if JucePlugin_Build_Standalone
constexpr int defaultWidth = 760;
constexpr int defaultEditorHeight = 420;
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
      parameterView (processorToUse)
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
    addAndMakeVisible (parameterView);
    setResizable (true, true);
    setResizeLimits (minimumEditorWidth,
                     minimumEditorHeight,
                     maximumEditorWidth,
                     maximumEditorHeight);

#if JucePlugin_Build_Standalone
    setSize (defaultWidth, defaultEditorHeight);
    lastStandaloneEditorBounds = getScreenBounds();
    updateStandaloneTransportWindow();

 #if USE_AUDIO_FILE_PLAYER
    updateStandaloneAudioFilePlayerWindow();
 #endif
#else
    setSize (640, 400);
#endif
}

PluginEditor::~PluginEditor()
{
#if JucePlugin_Build_Standalone
    standaloneTransportWindow.reset();

 #if USE_AUDIO_FILE_PLAYER
    standaloneAudioFilePlayerWindow.reset();
 #endif
#endif
}

void PluginEditor::paint (juce::Graphics& graphics)
{
    juce::ignoreUnused (pluginProcessor);

    juce::ColourGradient background (juce::Colour (0xff1b2027),
                                     0.0f,
                                     0.0f,
                                     juce::Colour (0xff11151a),
                                     0.0f,
                                     static_cast<float> (getHeight()),
                                     false);
    graphics.setGradientFill (background);
    graphics.fillAll();

#if JucePlugin_Build_Standalone
    graphics.setColour (juce::Colour (0x331b2027));
    graphics.fillRoundedRectangle (getLocalBounds().toFloat().reduced (8.0f), 10.0f);
#endif
}

void PluginEditor::resized()
{
    parameterView.setBounds (getLocalBounds().reduced (8));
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
