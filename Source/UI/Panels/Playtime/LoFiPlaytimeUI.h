#pragma once

#include <JuceHeader.h>

namespace LoFiPlaytimeUI
{
enum SliderParameters
{
    FeedbackAmount,
    Mix,
    TapeSpread,
    Tape1Age,
    Tape1Gain,
    Tape1Brightness,
    Tape2Age,
    Tape2Gain,
    Tape2Brightness,
    BaseTimeMs,
    BaseTimeNotes
};

enum ButtonParameters
{
    Freeze,
    Tape1Reverse,
    Tape1Enabled,
    Tape2Reverse,
    Tape2Enabled,
    BaseTimeMode
};

enum ListParameters
{
     Tape1Speed,
     Tape2Speed
};

//==============================================================================
//==============================================================================
class TapeDeckElement : public Component
{
public:
    enum Side
    {
        Left,
        Right,
        
        NUMSIDES
    };
    TapeDeckElement (const Side& s);
    
private:
    Side side;
    std::unique_ptr<Drawable> bg[TapeDeckElement::NUMSIDES];
    
    void paint (Graphics& g) override;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TapeDeckElement)
};

//==============================================================================
//==============================================================================

class TapeSpeedSelector : public Component, public ComboBox::Listener
{
public:
    TapeSpeedSelector (const TapeDeckElement::Side& side, ComboBox& box);
    ~TapeSpeedSelector ();
    
    void setEnabled (bool state);
    
private:
    ComboBox& linkedComboBox;
    OwnedArray<YumAudio::ThreadSafeButton> buttons;
    
    void selectButton (const int index, NotificationType notification);
    
    void comboBoxChanged (ComboBox* comboBoxThatHasChanged) override;

    void resized () override;
    void paint (Graphics& g) override;
    
    class ButtonLAF : public DrawableButtonLAF
    {
    public:
        ButtonLAF (std::unique_ptr<Drawable> offDisabled,
                   std::unique_ptr<Drawable> offNormal,
                   std::unique_ptr<Drawable> offHover,
                   std::unique_ptr<Drawable> offClick,
                   std::unique_ptr<Drawable> onDisabled,
                   std::unique_ptr<Drawable> onNormal,
                   std::unique_ptr<Drawable> onHover,
                   std::unique_ptr<Drawable> onClick);
        
    private:
        void drawAdditionalStuff (Graphics& g, ToggleButton& b, bool over, bool down, Rectangle<float> area) override;
        
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ButtonLAF)
    };
    ButtonLAF buttonLAF;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TapeSpeedSelector)
};
//==============================================================================
//==============================================================================
class TapeSpeedLightWay : public Component, public ComboBox::Listener, public Button::Listener
{
public:
    TapeSpeedLightWay (ComboBox& box, YumAudio::ThreadSafeButton& reverseButton);
    
private:
    ComboBox& linkedComboBox;
    YumAudio::ThreadSafeButton& reverseButton;
    
    std::unique_ptr<Drawable> lightWay [4];
    
    void comboBoxChanged (ComboBox* comboBoxThatHasChanged) override;
    void buttonClicked (Button* b) override;
    void paint (Graphics& g) override;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TapeSpeedLightWay)
};


//==========================================================================
//==========================================================================
class AgeKnobLAF : public RoundedRotaryArcLAF
{
public:
    AgeKnobLAF ();
    
private:
    
    void drawAdditionalStuff (Graphics&g, Slider& s, bool over, bool down, Rectangle<float> area,  float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle) override;
    std::unique_ptr<Drawable> bg;
    Path mask;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AgeKnobLAF)
};

//==========================================================================
//==========================================================================
class BrightnessKnobLAF : public RoundedRotaryArcLAF
{
public:
    BrightnessKnobLAF ();
    
private:
    
    void drawAdditionalStuff (Graphics&g, Slider& s, bool over, bool down, Rectangle<float> area,  float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle) override;
    std::unique_ptr<Drawable> bg;
    Path mask;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BrightnessKnobLAF)
};

//==========================================================================
//==========================================================================
class FeedbackKnobLAF : public RoundedRotaryArcLAF
{
public:
    FeedbackKnobLAF ();
    
private:
    float getNormalBallEndSize  () override { return (0.06f); }
    float getNormalBallEndX     () override { return (0.44f); }
    float getNormalBallEndY     () override { return (0.45f); }
    
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FeedbackKnobLAF)
};

//==============================================================================
//==============================================================================
class GainKnobLAF : public RoundedRotaryArcLAF
{
public:
    GainKnobLAF (const TapeDeckElement::Side& side);
    
private:
    
    void drawAdditionalStuff (Graphics&g, Slider& s, bool over, bool down, Rectangle<float> area,  float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle) override;
    
    std::unique_ptr<Drawable> indicator [2]; //disabled/enabled
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (GainKnobLAF)
};

//==============================================================================
//==============================================================================
class SpreadKnobLAF : public LookAndFeel_V4
{
public:
    SpreadKnobLAF ();
    
    
private:
    void drawRotarySlider (Graphics&, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle,
                           float rotaryEndAngle, Slider&) override;
    
    std::unique_ptr<Drawable> bg[TapeDeckElement::NUMSIDES]; //2 = dots and knob
    std::unique_ptr<Drawable> disabled[TapeDeckElement::NUMSIDES];
    Path dotsMask;

    std::unique_ptr<Drawable> indicator;
    Path arcMask;
    
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SpreadKnobLAF)
};

//==============================================================================
//==============================================================================
class ButtonReactiveUIElement : public Component
{
public:
    ButtonReactiveUIElement (YumAudio::ThreadSafeButton& b,
                             std::unique_ptr<Drawable> onNormal,
                             std::unique_ptr<Drawable> onHover,
                             std::unique_ptr<Drawable> onClick,
                             std::unique_ptr<Drawable> offNormal=nullptr,
                             std::unique_ptr<Drawable> offHover=nullptr,
                             std::unique_ptr<Drawable> offClick=nullptr);
    
private:
    YumAudio::ThreadSafeButton& button;
    std::unique_ptr<Drawable> onStates [3];
    std::unique_ptr<Drawable> offStates [3];

    
    void paint (Graphics& g) override;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ButtonReactiveUIElement)
};

//==============================================================================
//==============================================================================
class UI : public Component
{
public:
    UI (YumAudio::Oscilloscope::Processor& osciProcessor,
        OwnedArray<YumAudio::ThreadSafeSlider>& sliders,
        OwnedArray<YumAudio::ThreadSafeButton>& buttons,
        OwnedArray<ComboBox>& comboBoxes);
    ~UI ();
    
    static const Image getBackgroundImage ();
    static const float getRatioWidthOverHeight ();
    
    void setStereoModeEnabled (bool state);
    
    void feedDisplayBuffer (const int index, const AudioBuffer<float>& buffer);
    void prepareToPlay (double sr, int bufSize);
    
    std::function<void ()> onYumLogoClicked;
    
    
private:
    OwnedArray<YumAudio::ThreadSafeSlider>& sliders;
    OwnedArray<YumAudio::ThreadSafeButton>& buttons;
    OwnedArray<ComboBox>& comboBoxes;
    
    TapeDeckElement tapeDeck [TapeDeckElement::NUMSIDES];
    TapeSpeedSelector tapeSpeedSelector [TapeDeckElement::NUMSIDES];
    TapeSpeedLightWay lightWay [TapeDeckElement::NUMSIDES];
    
    void setTapeDeckEnabled (const TapeDeckElement::Side& side, const bool enabled);
    
    DrawableButtonLAF powerButtonLAF [TapeDeckElement::NUMSIDES];
    DrawableButtonLAF freezeButtonLAF;
    DrawableButtonLAF baseTimeModeButtonLAF;
    DrawableButtonLAF reverseButtonLAF [TapeDeckElement::NUMSIDES];
    
    AgeKnobLAF tapeAgeLAF;
    BrightnessKnobLAF tapeBrightnessLAF;
    FeedbackKnobLAF feedbackKnobLAF;
    HorizontalSliderLAF mixSliderLAF;
    SpreadKnobLAF spreadKnobLAF;
    GainKnobLAF gainKnobLAF [TapeDeckElement::NUMSIDES];
    
    YumAudio::MouseReactiveUiNames uiNames;
//    YumAudio::WaveFormDisplay waveFormDisplay;
    YumAudio::Oscilloscope::Display oscilloscope;
    
    std::unique_ptr<YumAudio::UnitLabel> tape1AgeLabel;
    std::unique_ptr<YumAudio::UnitLabel> tape1BrightnessLabel;
    std::unique_ptr<YumAudio::UnitLabel> tape1GainLabel;
    std::unique_ptr<YumAudio::UnitLabel> tape2AgeLabel;
    std::unique_ptr<YumAudio::UnitLabel> tape2BrightnessLabel;
    std::unique_ptr<YumAudio::UnitLabel> tape2GainLabel;
    std::unique_ptr<YumAudio::UnitLabel> feedbackLabel;
    std::unique_ptr<YumAudio::UnitLabel> baseTimeMsLabel;
    std::unique_ptr<YumAudio::UnitLabel> baseTimeNotesLabel;
    std::unique_ptr<YumAudio::UnitLabel> spreadLabel;
    std::unique_ptr<YumAudio::UnitLabel> mixLabel;
    
    ButtonReactiveUIElement feedbackLine;
    ButtonReactiveUIElement baseTimeLine;
    
    YumLogo yumLogo;
    PluginLogo pluginLogo
    {
        Drawable::createFromImageData (BinaryData::Lofi_Normal_svg,
                                       BinaryData::Lofi_Normal_svgSize),
        Drawable::createFromImageData (BinaryData::Lofi_Hover_svg,
                                       BinaryData::Lofi_Hover_svgSize),
        Drawable::createFromImageData (BinaryData::Lofi_Click_svg,
                                       BinaryData::Lofi_Click_svgSize),
        YumAudio::PluginNotifications::Config {
            "lofi-playtime",
            ProjectInfo::companyName,
            1.7f, 1.0f
        }
    };
    
    void handleBaseTimeModeChange ();
    
    Image bgImage;

    void paint (Graphics& g) override;
    void draw(Graphics& g, Rectangle<float> area);

    void resized () override;
    
    static inline const float refW { 1628 };
    static inline const float refH { 662 };
    
    template <typename ValueType>
    Rectangle<ValueType> getScaledArea (const Rectangle<ValueType>& ref)
    {
        const auto width { getWidth() };
        const auto height { getHeight() };

        return Rectangle<ValueType>
        (
            width * (ref.getX() / refW),
            height * (ref.getY() / refH),
            width * (ref.getWidth() / refW),
            height * (ref.getHeight() / refH)
        );
    };
  
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(UI)
};

};//end namespace LoFiPlaytimeUI
