#pragma once

#include <JuceHeader.h>

namespace LoFiFluxMachineUI
{
enum SliderParameters
{
    Bright,
    Dark,
    FlutterSpeedSync,
    FlutterSpeedTime,
    Flutter,
    Instability,
    Intensity,
    Noise,
    Saturate,
    Volume,
    WarbleSpeedSync,
    WarbleSpeedTime,
    WarbleWidth,
    Warble,
    Width
};

enum ButtonParameters
{
    FlutterSpeedType,
    ToneControl,
    WarbleSpeedType
};

enum ListParameters
{
    InstabilityType,
    TapeFlutterType
};

//==========================================================================
//==========================================================================
class ComboBoxRadioGroup : public Component, public ComboBox::Listener
{
public:
    enum RadioGroupImagePosition
    {
        Left,
        Right
    };
    
    ComboBoxRadioGroup (ComboBox& box, const RadioGroupImagePosition& groupImagePos, Array<Drawable*> groupImages);
    
    void setFont (Font f);
    void setNormalFontHeight (float normalHeight);
    void setTextColour (const Colour& c);
    void setNormalTextPadding (float normalTextPadding);
    void setNormalButtonPadding (float normalButtonPadding);
    void setClickAnywhereCirclesOptions (bool state);
    
private:
    ComboBox& box;
    OwnedArray<Drawable> groupImages;
    RadioGroupImagePosition radioPos;
    Font font;
    Colour textColour { Colour (0xFF333333) };
    float normalFontHeight { 0.45f };
    float normalTextPadding { 0.05f };
    float normalButtonPadding { 0.2f };
    bool clickAnywhereCircles = false;
    
    void comboBoxChanged (ComboBox* comboBoxThatHasChanged) override;
    void paint (Graphics& g) override;
    void resized () override;
    void mouseUp (const MouseEvent& e) override;
    
    Rectangle<float> groupImageArea;
    Array<Rectangle<int>> radioAreas;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ComboBoxRadioGroup)
};

//==========================================================================
//==========================================================================
class ComboBoxButtonList : public Component, public ComboBox::Listener
{
public:
    class ButtonLAF : public DrawableButtonLAF
    {
    public:
        struct Initializer
        {
            Initializer (std::unique_ptr<Drawable> offDisabled,
                         std::unique_ptr<Drawable> offNormal,
                         std::unique_ptr<Drawable> offHover,
                         std::unique_ptr<Drawable> offClick,
                         std::unique_ptr<Drawable> onDisabled,
                         std::unique_ptr<Drawable> onNormal,
                         std::unique_ptr<Drawable> onHover,
                         std::unique_ptr<Drawable> onClick)
            :
            offDisabled (std::unique_ptr<Drawable>(offDisabled.release())),
            offNormal (std::unique_ptr<Drawable>(offNormal.release())),
            offHover (std::unique_ptr<Drawable>(offHover.release())),
            offClick (std::unique_ptr<Drawable>(offClick.release())),
            onDisabled (std::unique_ptr<Drawable>(onDisabled.release())),
            onNormal (std::unique_ptr<Drawable>(onNormal.release())),
            onHover (std::unique_ptr<Drawable>(onHover.release())),
            onClick (std::unique_ptr<Drawable>(onClick.release())) {}
            
            std::unique_ptr<Drawable> offDisabled;
            std::unique_ptr<Drawable> offNormal;
            std::unique_ptr<Drawable> offHover;
            std::unique_ptr<Drawable> offClick;
            std::unique_ptr<Drawable> onDisabled;
            std::unique_ptr<Drawable> onNormal;
            std::unique_ptr<Drawable> onHover;
            std::unique_ptr<Drawable> onClick;
        };
        struct TextPosTranslation
        {
            float x [2][3] {{0.f, 0.f, 0.f}, { 0.f, 0.f, 0.f }}; ///[on , off ] [down, hover, normal]
            float y [2][3] {{0.f, 0.f, 0.f}, { 0.f, 0.f, 0.f }};
            float normalHeight = 0.55f;
        };
        ButtonLAF (Initializer& init);

        void setButtonFont (Font f);
        void setTextTranslation (const TextPosTranslation& trans);
        void setTextColours (Colour offColour, Colour onColour);
        
    private:
        Font buttonFont;
        TextPosTranslation textTranslation;
        Colour textColour[2]; //off / on
        
        void drawAdditionalStuff (Graphics& g, ToggleButton& b, bool over, bool down, Rectangle<float> area) override;

        float ratioWoH { 1.f };
        

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ButtonLAF)
    };
    
    ComboBoxButtonList (ComboBox& box, ButtonLAF::Initializer init);
    ~ComboBoxButtonList ();

    void setEnabled (bool state);
    
    void setButtonFont (Font f);
    void setTextTranslation (const ButtonLAF::TextPosTranslation& trans);
    void setTextColours (Colour offColour, Colour onColour);
private:
    ComboBox& linkedComboBox;
    OwnedArray<YumAudio::ThreadSafeButton> buttons;

    void selectButton (const int index, NotificationType notification);

    void comboBoxChanged (ComboBox* comboBoxThatHasChanged) override;

    void resized () override;
    void paint (Graphics& g) override;


    ButtonLAF buttonLAF;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ComboBoxButtonList)
};

//==============================================================================
//==============================================================================
class WarbleFlutterNames : public Component
{
public:
    WarbleFlutterNames (YumAudio::ThreadSafeSlider& knob, bool isFlutter);
    
private:
    YumAudio::ThreadSafeSlider& knob;
    std::unique_ptr<Drawable> layers [2];
    Atomic<bool> mouseIsOver { false };
    
    void paint (Graphics& g) override;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WarbleFlutterNames)
};
//==============================================================================
//==============================================================================
class FlutterKnobLAF : public RoundedRotaryArcLAF
{
public:
    FlutterKnobLAF ();


    
private:
    bool hasBallEnd () override { return false; }
    
    void drawAdditionalStuff (Graphics&g, Slider& s, bool over, bool down, Rectangle<float> area,  float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle) override;

    
    std::unique_ptr<Drawable> knob;
    
    Colour fillColour [3] { Colour(0xFF2F2F2F), Colour(0xFF1A1A1A), Colour(0xFF1A1A1A).darker() };
    Colour bgColour { (uint8)183, (uint8)203, (uint8)213};
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FlutterKnobLAF)
};

//==============================================================================
//==============================================================================
class TimeKnobLAF : public RoundedRotaryArcLAF
{
public:
    TimeKnobLAF ();

private:
    bool hasBallEnd () override { return false; }
    
    void drawAdditionalStuff (Graphics&g, Slider& s, bool over, bool down, Rectangle<float> area,  float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle) override;

    std::unique_ptr<Drawable> knob;
    std::unique_ptr<Drawable> shine;
    
    Colour fillColour [3] { Colour(0xFF2F2F2F), Colour(0xFF1A1A1A), Colour(0xFF1A1A1A).darker() };
    Colour bgColour { (uint8)183, (uint8)203, (uint8)213};
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TimeKnobLAF)
};

#if ! FLUXLIGHT
//==============================================================================
//==============================================================================
class ToneControlKnobLAF : public RoundedRotaryArcLAF
{
public:
    ToneControlKnobLAF (bool fillFromCenter = false);

private:
    bool hasBallEnd () override { return false; }
    
    void drawAdditionalStuff (Graphics&g, Slider& s, bool over, bool down, Rectangle<float> area,  float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle) override;

    std::unique_ptr<Drawable> knob;
    std::unique_ptr<Drawable> shine;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ToneControlKnobLAF)
};


//==============================================================================
//==============================================================================
class HiLoCutLAF : public HorizontalSliderLAF
{
public:
    HiLoCutLAF (bool fillFromRight = false);
    
private:
    bool fillFromRightSide = false;
    bool fillFromRight () override { return fillFromRightSide; }
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HiLoCutLAF)
};

//==============================================================================
//==============================================================================
class ToneControlSection : public Component
{
public:
    ToneControlSection (OwnedArray<YumAudio::ThreadSafeSlider>& sliders,
                        OwnedArray<YumAudio::ThreadSafeButton>& buttons,
                        OwnedArray<YumAudio::SliderLabel>& sliderLabels);
    
    static const Image getBackgroundImage ();
    
    HiLoCutLAF hiCutLAF;
    HiLoCutLAF loCutLAF ;
    YumAudio::MouseReactiveUiNames uiNamesDark;
    YumAudio::MouseReactiveUiNames uiUnitsDark;

    Rectangle<float> saturateIconArea;
    Rectangle<float> noiseIconArea;

private:
    OwnedArray<YumAudio::ThreadSafeSlider>& sliders;
    OwnedArray<YumAudio::ThreadSafeButton>& buttons;
    OwnedArray<YumAudio::SliderLabel>& sliderLabels;
    
    DrawableButtonLAF toneControlButtonLAF;
    ToneControlKnobLAF knobLAF;
    ToneControlKnobLAF volKnobLAF { true };

    std::unique_ptr<Drawable> saturateIcon;
    std::unique_ptr<Drawable> noiseIcon;

    class Cover : public Component
    {
    public:
        Cover ();
        
    private:
        std::unique_ptr<Drawable> c;
        void paint (Graphics& g) override;
        
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Cover)
    };
    Atomic<bool> coverIsOpened { false };
    Rectangle<int> coverPositions [2];
    ComponentAnimator animator;
    Cover cover;
    
    void setCoverOpen (bool state);
    
    void paint (Graphics& g) override;
    void resized () override;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ToneControlSection)
};

//==============================================================================
//==============================================================================
class UI : public Component
{
public:
    UI (YumAudio::Oscilloscope::Processor& osciProcessor,
        OwnedArray<YumAudio::ThreadSafeSlider>& sliders,
        OwnedArray<YumAudio::ThreadSafeButton>& buttons,
        OwnedArray<ComboBox>& comboBoxes,
        OwnedArray<YumAudio::SliderLabel>& sliderLabels);
    ~UI ();
    
    static const Image getBackgroundImage ();
    static const float getRatioWidthOverHeight ();
    
    void feedDisplayBuffer (const int index, const AudioBuffer<float>& buffer);
    void prepareToPlay (double sr, int bufSize);
    
    std::function<void ()> onYumLogoClicked;
    
    static inline const float refW { 1628 };
    static inline const float refH { 662 };
    
    void setWarbleTimeMode (bool isInNotes);
    void setFlutterTimeMode (bool isInNotes);
    
    void draw(Graphics& g, Rectangle<float> area);

private:
    YumAudio::Oscilloscope::Display oscilloscope;
    OwnedArray<YumAudio::ThreadSafeSlider>& sliders;
    OwnedArray<YumAudio::ThreadSafeButton>& buttons;
    OwnedArray<ComboBox>& comboBoxes;
    OwnedArray<YumAudio::SliderLabel>& sliderLabels;
    
    ToneControlSection toneControlSection;
    
    
    FlutterKnobLAF flutterKnobLAF;
    WarbleFlutterNames warbleName;
    WarbleFlutterNames flutterName;
    
    ComboBoxButtonList tapeFlutterTypeButtons;
    ComboBoxRadioGroup instabilitySelector;
    
    TimeKnobLAF timeKnobLAF;
    HorizontalSliderLAF instabilityLAF;

    HorizontalSliderLAF intensityLAF;
    
    DrawableButtonLAF timeModeButtonLAF;

    YumAudio::MouseReactiveUiNames uiNamesDark;
    YumAudio::MouseReactiveUiNames uiUnitsDark;
    
    YumAudio::MouseReactiveUiNames uiNamesBright;
    YumAudio::MouseReactiveUiNames uiUnitsBright;
    
    Image bgImage;

    YumLogo yumLogo;
    PluginLogo pluginLogo
    {
        Drawable::createFromImageData (BinaryData::Lofi_Series_Normal_svg,
                                       BinaryData::Lofi_Series_Normal_svgSize),
        Drawable::createFromImageData (BinaryData::Lofi_Series_Hover_svg,
                                       BinaryData::Lofi_Series_Hover_svgSize),
        Drawable::createFromImageData (BinaryData::Lofi_Series_Click_svg,
                                       BinaryData::Lofi_Series_Click_svgSize),
        YumAudio::PluginNotifications::Config {
            "lofi-fluxmachine",
            ProjectInfo::companyName,
            1.7f, 1.0f
        }
    };
    

    void paint (Graphics& g) override;
    void resized () override;
    

    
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
  
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (UI)
};

#endif
};//end namespace LoFiFluxMachineUI
