#pragma once

#include <JuceHeader.h>

namespace LoFiTapestopUI
{
enum SliderParameters
{
    Dust = 0,
    Flux,
    Muffle,
    StartTime_Time,
    StartTime_Notes,
    StopTime_Time,
    StopTime_Notes
};

enum ButtonParameters
{
    StartTimeMode = 0,
    StopTimeMode,
    Trigger
};

enum ListParameters
{
    CurveType = 0,
    Playback
};


//==============================================================================
//==============================================================================
class SliderReactiveUIElement : public Component
{
public:
    SliderReactiveUIElement (YumAudio::ThreadSafeSlider& s,
                             std::unique_ptr<Drawable> onNormal,
                             std::unique_ptr<Drawable> onHover);

private:
    YumAudio::ThreadSafeSlider& slider;
    std::unique_ptr<Drawable> states [2];


    void paint (Graphics& g) override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SliderReactiveUIElement)
};




class PlayStateElement : public Component, public ComboBox::Listener
{
public:
    PlayStateElement (ComboBox& states, YumAudio::ThreadSafeButton& trigger);
    ~PlayStateElement ();
    
    enum States
    {
        Play,
        Stop,
        
        NUMSTATES
    };
    
    std::function<void (bool)> onPlayStateChanged;
    bool isPlaying ();
    
private:
    ComboBox& states;
    YumAudio::ThreadSafeButton& trigger;
    
    YumAudio::ThreadSafeButton buttons [NUMSTATES];
    
    void paint (Graphics& g) override;
    void resized () override;
    void comboBoxChanged (ComboBox* comboBoxThatHasChanged) override;
    
    class ButtonLAF : public DrawableButtonLAF
    {
    public:
        ButtonLAF (std::unique_ptr<Drawable> offNormal,
                   std::unique_ptr<Drawable> offHover,
                   std::unique_ptr<Drawable> offClick,
                   std::unique_ptr<Drawable> onNormal,
                   std::unique_ptr<Drawable> onHover,
                   std::unique_ptr<Drawable> onClick);

    private:
//        void drawAdditionalStuff (Graphics& g, ToggleButton& b, bool over, bool down, Rectangle<float> area) override;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ButtonLAF)
    };
    ButtonLAF buttonLAF [NUMSTATES];
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PlayStateElement)
};


//==============================================================================
//==============================================================================
#define UseSvgReels 0

class TapeReels : public Component, public Timer
{
public:
    TapeReels ();
    enum Sides
    {
        Left,
        Right,
        
        NumSides
    };
    
    void feedBuffer (const AudioBuffer<float>& buf);
    void feedDrawingValue(const float f) noexcept;
private:
    std::unique_ptr<Drawable> reel [NumSides];
    std::unique_ptr<Drawable> tape;
    
    void paint (Graphics& g) override;
    void draw(Graphics& g, Rectangle<float> area);

    void timerCallback () override;
    void resized () override;
    
    
    Atomic<bool> desiredPlayState [NumSides] { false };
    bool actualPlayState [NumSides] { false };
    
    Atomic<float> rotation [NumSides] { 0.f, 0.f };
    const float maxRotationSpeed [NumSides] { 0.06f, 0.09f };
    LinearSmoothedValue<float> currentRotationSpeed { 0.f };
    
    const int framerate { 30 };
    
    Image reelImage[NumSides];
    
    Atomic<float> parentHeight{ 0 };
    Atomic<float> parentWidth{ 0 };
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TapeReels)
};

//==============================================================================
//==============================================================================
class TimeKnobLAF : public RoundedRotaryArcLAF
{
public:
    TimeKnobLAF ();

private:
    std::unique_ptr<Drawable> indicator;
    
    void drawAdditionalStuff (Graphics&g, Slider& s, bool over, bool down, Rectangle<float> area,  float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle) override;
        
    float getNormalBallEndSize () override { return (0.05f); }
    float getNormalBallEndX ()    override { return (0.43f); }
    float getNormalBallEndY ()    override { return (0.43f); }
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TimeKnobLAF)
};

//==============================================================================
//==============================================================================
class ShapeButtons : public Component, public ComboBox::Listener, public Timer
{
public:
    ShapeButtons (ComboBox& curveType);
    
    /*these are ONLY for the ui texts... they don't actually do anything or show, they only forward relevant mouse events to the uiNames component*/
    
private:
    ComboBox& curveType;
    std::unique_ptr<Drawable> bgBox;
    
    Atomic<bool> state { 0 };
    Atomic<bool> mouseIsOver [3] { false, false, false };
    Atomic<bool> mouseIsDown [3] { false, false, false };
    
    Image leftIcon   [2][3];
    Image rightIcon  [2][3];
    std::unique_ptr<Drawable> centreHandle [2][3];
    
    Rectangle<int> leftClickArea;
    Rectangle<int> centreClickArea;
    Rectangle<int> rightClickArea;
     
    Rectangle<float> leftIconArea;
    Rectangle<float> centreIconArea;
    Rectangle<float> rightIconArea;
    
    Rectangle<float> textArea[3];
    StringArray names { "Linear", "Shape", "Curved" };
    
    void paint (Graphics& g) override;
    void resized () override;
    void comboBoxChanged (ComboBox* comboBoxThatHasChanged) override;
    
    void mouseEnter (const MouseEvent& e) override;
    void mouseExit  (const MouseEvent& e) override;
    void mouseDown  (const MouseEvent& e) override;
    void mouseUp    (const MouseEvent& e) override;
    void mouseMove  (const MouseEvent& e) override;

    void timerCallback () override;
    
    const float fadeInc { 0.2f };
    float fade = 0.1;
    bool fadingUp = false;
    bool fadeActive = false;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ShapeButtons)
};

//==============================================================================
//==============================================================================
class UnitsOverlay : public Component
{
public:
    UnitsOverlay ();
    
    void setMsVisible (bool state, bool state2);
    
private:
    bool msVisible [2] { true, true };
    StringArray units { "MS", "MS", "%", "%", "%" };
    
    void paint (Graphics& g) override;
    void resized () override;
    
    Rectangle<int> textAreas [5];
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (UnitsOverlay)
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

    void feedDisplayBuffer (const int index, const AudioBuffer<float>& buffer);
    void prepareToPlay (double sr, int bufSize);
    
    void feedDrawingValue(const float f) noexcept;
    std::function<void ()> onYumLogoClicked;
    
    static inline const float refW { 1628 };
    static inline const float refH { 534 };
    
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
    
private:
    OwnedArray<YumAudio::ThreadSafeSlider>& sliders;
    OwnedArray<YumAudio::ThreadSafeButton>& buttons;
    OwnedArray<ComboBox>& comboBoxes;

    YumAudio::Oscilloscope::Display oscilloscope;
    
    PlayStateElement playStateElement;
    TapeReels tapeReels;
    
    ShapeButtons shapeButtons;
    
    TimeKnobLAF timeKnobLAF;
    DrawableButtonLAF timeModeButtonLAF[TapeReels::NumSides];

    HorizontalSliderLAF fluxSliderLAF;
    HorizontalSliderLAF dustMuffleLAF;
    
    Rectangle<float> fluxBgBoxArea;
    std::unique_ptr<Drawable> fluxBgBox;
    Rectangle<float> muffleDustBgBoxArea;
    std::unique_ptr<Drawable> muffleDustBgBox;
    Rectangle<float> tapeLinesArea [TapeReels::NumSides];
    std::unique_ptr<Drawable> tapeLines;
    Rectangle<float> topMenuLineArea;
    std::unique_ptr<Drawable> topMenuLine;
    
    std::unique_ptr<YumAudio::UnitLabel> fluxLabel;
    std::unique_ptr<YumAudio::UnitLabel> timeLabel [TapeReels::NumSides][2];
    std::unique_ptr<YumAudio::UnitLabel> muffleLabel;
    std::unique_ptr<YumAudio::UnitLabel> dustLabel;
    
    
    Array<Line<float>> elementConnectionLines;

    
    YumAudio::MouseReactiveUiNames uiNames; 

    SliderReactiveUIElement muffleIcon;
    SliderReactiveUIElement dustIcon;
    
    YumLogo yumLogo;
    PluginLogo pluginLogo
    {
        Drawable::createFromImageData (BinaryData::Lofi_TS_Normal_svg,
                                       BinaryData::Lofi_TS_Normal_svgSize),
        Drawable::createFromImageData (BinaryData::Lofi_TS_Hover_svg,
                                       BinaryData::Lofi_TS_Hover_svgSize),
        Drawable::createFromImageData (BinaryData::Lofi_TS_Click_svg,
                                       BinaryData::Lofi_TS_Click_svgSize),
        YumAudio::PluginNotifications::Config {
            "lofi-tapestop",
            ProjectInfo::companyName,
            1.7f, 1.0f
        }
    };

    UnitsOverlay unitsOverlay;
    void handleBaseTimeModeChange ();
    
    Image bgImage;

    void paint (Graphics& g) override;
    void draw(Graphics& g, Rectangle<float> area);
    void resized () override;
    

    

  
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(UI)
};

};//end namespace LoFiTapestopUI
