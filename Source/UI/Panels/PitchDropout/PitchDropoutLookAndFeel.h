#pragma once

#include <JuceHeader.h>

namespace BA::PitchDropout::Ui
{
std::unique_ptr<juce::Drawable> createDrawable (const void* data, size_t size);
juce::Font getVcrFont (float height);
void drawVcrText (juce::Graphics& graphics,
                  const juce::String& text,
                  juce::Rectangle<float> area,
                  juce::Justification justification,
                  bool useEllipsesIfTooBig = false);
void drawVcrFittedText (juce::Graphics& graphics,
                        const juce::String& text,
                        juce::Rectangle<int> area,
                        juce::Justification justification,
                        int maximumLines,
                        float minimumHorizontalScale = 0.0f);
bool isInlineValueEditing (const juce::Slider& slider) noexcept;
void resetSliderToDefault (juce::Slider& slider);

class InlineSliderValueEditor final : public juce::Component,
                                      private juce::TextEditor::Listener
{
public:
    using OutlineWidthProvider = std::function<float(const juce::Path& textPath)>;

    explicit InlineSliderValueEditor (juce::Slider& sliderToEdit);
    ~InlineSliderValueEditor() override;

    void setStyle (juce::Font font,
                   juce::Colour textColour,
                   juce::Colour caretColour,
                   juce::Justification justification,
                   juce::String suffix);
    void setOutlineStyle (juce::Colour outlineColour,
                          OutlineWidthProvider outlineWidthProvider);
    void setDirectDoubleClickEnabled (bool shouldHandleDoubleClicks);
    void beginEdit();
    bool isEditing() const noexcept { return editing; }

    std::function<void(bool)> onEditingChanged;

    void paint (juce::Graphics& graphics) override;
    void resized() override;
    bool hitTest (int x, int y) override;
    void mouseDown (const juce::MouseEvent& event) override;
    void mouseDoubleClick (const juce::MouseEvent& event) override;

private:
    class Editor;

    void textEditorTextChanged (juce::TextEditor& editor) override;
    void finishEdit (bool shouldCommit);
    void updateEditorBounds();
    bool isPointOverEditableText (int x, int y) const;
    bool isEventInsideValueBox (const juce::MouseEvent& event) const noexcept;
    void startListeningForOutsideInteractions();
    void stopListeningForOutsideInteractions();

    juce::Slider& slider;
    std::unique_ptr<Editor> editor;
    juce::Font editorFont { getVcrFont (16.0f) };
    juce::Colour editorTextColour { juce::Colours::white };
    juce::Colour editorCaretColour { juce::Colours::white };
    juce::Colour editorOutlineColour { juce::Colours::transparentBlack };
    juce::Justification editorJustification { juce::Justification::centred };
    juce::String valueSuffix { "%" };
    OutlineWidthProvider outlineWidthProvider;
    bool editing = false;
    bool finishingEdit = false;
    bool normalisingEditorText = false;
    bool directDoubleClickEnabled = false;
    bool listeningForOutsideInteractions = false;
};

class ValueBoxVisibility final
{
public:
    static constexpr double hideDelayMs = 800.0;
    static constexpr double fadeDurationMs = 200.0;

    void setHeldOpen (bool shouldBeHeldOpen, double nowMs) noexcept;
    float getAlpha (double nowMs) const noexcept;

private:
    bool heldOpen = false;
    double fadeStartMs = -fadeDurationMs;
};

class ContinuousParameterSlider final : public juce::Slider,
                                        private juce::Timer
{
public:
    ContinuousParameterSlider();
    ~ContinuousParameterSlider() override;

    void setValueEditor (InlineSliderValueEditor* editorToUse);
    float getValueBoxAlpha() const noexcept;

    void mouseEnter (const juce::MouseEvent& event) override;
    void mouseExit (const juce::MouseEvent& event) override;
    void mouseDoubleClick (const juce::MouseEvent& event) override;

    std::function<void()> onValueBoxVisibilityChanged;

private:
    void timerCallback() override;
    void updateValueBoxVisibility();

    InlineSliderValueEditor* valueEditor = nullptr;
    ValueBoxVisibility valueBoxVisibility;
    float lastValueBoxAlpha = 0.0f;
    bool valueEditorWasInteractive = false;
};

float getValueBoxAlpha (const juce::Slider& slider) noexcept;

struct PanelStyle
{
    juce::Colour accentColour { 0xff7e9aa4 };
    juce::Colour bodyTopColour { 0xff33373b };
    juce::Colour bodyBottomColour { 0xff212426 };
    juce::Colour outlineColour { 0x4affffff };
    juce::Colour shadowColour { 0x26000000 };
};

void drawPanel (juce::Graphics& graphics,
                juce::Rectangle<float> area,
                juce::StringRef title,
                PanelStyle style = {},
                float fixedTitleHeight = 0.0f);

class AmountKnobLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    AmountKnobLookAndFeel();

    void drawRotarySlider (juce::Graphics& graphics,
                           int x,
                           int y,
                           int width,
                           int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& slider) override;

private:
    juce::Image backgroundImage;
    std::unique_ptr<juce::Drawable> indicator;
    std::unique_ptr<juce::Drawable> arcBackground;
    juce::Path arcMask;
};

class ChanceSliderLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    ChanceSliderLookAndFeel();

    void drawLinearSlider (juce::Graphics& graphics,
                           int x,
                           int y,
                           int width,
                           int height,
                           float sliderPos,
                           float minSliderPos,
                           float maxSliderPos,
                           juce::Slider::SliderStyle style,
                           juce::Slider& slider) override;

    void drawRotarySlider (juce::Graphics& graphics,
                           int x,
                           int y,
                           int width,
                           int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& slider) override;

private:
    std::unique_ptr<juce::Drawable> background;
    juce::Image shadowOverlay;
};

class FooterKnobLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider (juce::Graphics& graphics,
                           int x,
                           int y,
                           int width,
                           int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& slider) override;
};

class FooterChoiceLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    FooterChoiceLookAndFeel();

    void drawComboBox (juce::Graphics& graphics,
                       int width,
                       int height,
                       bool isButtonDown,
                       int buttonX,
                       int buttonY,
                       int buttonWidth,
                       int buttonHeight,
                       juce::ComboBox& comboBox) override;

    juce::Font getComboBoxFont (juce::ComboBox& comboBox) override;
    void positionComboBoxText (juce::ComboBox& comboBox, juce::Label& label) override;
};

class FooterToggleLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    void drawToggleButton (juce::Graphics& graphics,
                           juce::ToggleButton& button,
                           bool shouldDrawButtonAsHighlighted,
                           bool shouldDrawButtonAsDown) override;
};

class ModeButtonLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    void drawToggleButton (juce::Graphics& graphics,
                           juce::ToggleButton& button,
                           bool shouldDrawButtonAsHighlighted,
                           bool shouldDrawButtonAsDown) override;

private:
    static juce::Image getBackground (bool isOn, bool isOver, bool isDown);
};

class DropoutButtonLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    DropoutButtonLookAndFeel();

    void drawToggleButton (juce::Graphics& graphics,
                           juce::ToggleButton& button,
                           bool shouldDrawButtonAsHighlighted,
                           bool shouldDrawButtonAsDown) override;

private:
    juce::Image normalState;
    juce::Image hoverState;
    juce::Image clickState;
};

class PercentValueDisplay : public juce::Component,
                            private juce::Timer
{
public:
    explicit PercentValueDisplay (juce::Slider& sliderToTrack, juce::Colour textColour);
    ~PercentValueDisplay() override;

    void paint (juce::Graphics& graphics) override;

protected:
    virtual void drawBackground (juce::Graphics& graphics, juce::Rectangle<float> area);
    virtual float getValueFontHeightScale() const noexcept;
    virtual float getValueVerticalOffsetScale() const noexcept;
    bool shouldHighlight() const noexcept;

    juce::Slider& slider;

private:
    void timerCallback() override;
    juce::String currentValueText() const;

    juce::Colour valueTextColour;
    juce::String lastValueText;
    bool lastHighlightState = false;
};

class AmountValueDisplay final : public PercentValueDisplay
{
public:
    explicit AmountValueDisplay (juce::Slider& sliderToTrack);

protected:
    void drawBackground (juce::Graphics& graphics, juce::Rectangle<float> area) override;

private:
    std::unique_ptr<juce::Drawable> background;
    std::array<std::unique_ptr<juce::Drawable>, 2> dots;
};

class ChanceValueDisplay final : public PercentValueDisplay
{
public:
    explicit ChanceValueDisplay (juce::Slider& sliderToTrack);

protected:
    float getValueFontHeightScale() const noexcept override;
    float getValueVerticalOffsetScale() const noexcept override;
};

class MixValueDisplay final : public juce::Component,
                              private juce::Timer
{
public:
    explicit MixValueDisplay (juce::Slider& sliderToTrack);

    void paint (juce::Graphics& graphics) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent& event) override;
    void mouseDrag (const juce::MouseEvent& event) override;
    void mouseUp (const juce::MouseEvent& event) override;
    void mouseWheelMove (const juce::MouseEvent& event, const juce::MouseWheelDetails& wheel) override;
    void mouseDoubleClick (const juce::MouseEvent& event) override;

private:
    void timerCallback() override;

    juce::Slider& slider;
    InlineSliderValueEditor valueEditor;
    ValueBoxVisibility valueBoxVisibility;
    std::unique_ptr<juce::Drawable> background;
    juce::Image shadowOverlay;
    float lastValueBoxAlpha = 0.0f;
    bool valueEditorWasInteractive = false;
};
} // namespace BA::PitchDropout::Ui
