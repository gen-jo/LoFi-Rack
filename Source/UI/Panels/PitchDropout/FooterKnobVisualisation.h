#pragma once

#include <JuceHeader.h>
#include "PitchDropoutLookAndFeel.h"

namespace BA::PitchDropout::Ui
{

// ─────────────────────────────────────────────────────────────────────
// Base class — interactive LCD control that replaces a rotary knob.
// Drag vertically to change the linked slider value.
// Each subclass paints a unique symbolic illustration.
// Includes an integrated value bar and label.
// ─────────────────────────────────────────────────────────────────────
class FooterKnobVisualisation : public juce::Component,
                                private juce::Slider::Listener,
                                private juce::Timer
{
public:
    explicit FooterKnobVisualisation (juce::Slider& sliderToWatch);
    ~FooterKnobVisualisation() override;

    void setLabel (const juce::String& text);
    void setLabels (const juce::String& idleText, const juce::String& activeText);
    void paint (juce::Graphics& graphics) override final;
    void resized() override;

    void mouseEnter (const juce::MouseEvent& event) override;
    void mouseExit (const juce::MouseEvent& event) override;
    void mouseDown (const juce::MouseEvent& event) override;
    void mouseDrag (const juce::MouseEvent& event) override;
    void mouseUp (const juce::MouseEvent& event) override;
    void mouseDoubleClick (const juce::MouseEvent& event) override;

protected:
    virtual void paintScreen (juce::Graphics& graphics,
                              juce::Rectangle<float> screenArea,
                              float value01) = 0;

    float getValue01() const noexcept;
    bool isHovered() const noexcept { return hovered; }
    bool isDragging() const noexcept { return dragging; }

    juce::Slider& getSlider() noexcept { return slider; }

private:
    void sliderValueChanged (juce::Slider* changedSlider) override;
    void timerCallback() override;
    void updateValueBoxVisibility();

    juce::Slider& slider;
    InlineSliderValueEditor valueEditor;
    ValueBoxVisibility valueBoxVisibility;
    juce::Image backgroundImage;
    juce::Image shineImage;
    juce::Path sliderMaskPath;
    juce::String labelText;
    juce::String activeLabelText;
    bool hovered = false;
    bool dragging = false;
    float lastValueBoxAlpha = 0.0f;
    bool valueEditorWasInteractive = false;
    float valueOnMouseDown = 0.0f;
    std::unique_ptr<juce::Slider::ScopedDragNotification> dragNotification;
};

// Noise Amount — stipple grain field
class NoiseAmountVisualisation final : public FooterKnobVisualisation
{
public:
    using FooterKnobVisualisation::FooterKnobVisualisation;

protected:
    void paintScreen (juce::Graphics& graphics,
                      juce::Rectangle<float> screenArea,
                      float value01) override;
};

// Noise Follow — waveform envelope with follower trace
class NoiseFollowVisualisation final : public FooterKnobVisualisation
{
public:
    using FooterKnobVisualisation::FooterKnobVisualisation;

protected:
    void paintScreen (juce::Graphics& graphics,
                      juce::Rectangle<float> screenArea,
                      float value01) override;
};

// Width — two channel bars spreading from centre
class WidthVisualisation final : public FooterKnobVisualisation
{
public:
    using FooterKnobVisualisation::FooterKnobVisualisation;

protected:
    void paintScreen (juce::Graphics& graphics,
                      juce::Rectangle<float> screenArea,
                      float value01) override;
};

// Muffle — venetian blinds closing from right to left
class MuffleVisualisation final : public FooterKnobVisualisation
{
public:
    using FooterKnobVisualisation::FooterKnobVisualisation;

protected:
    void paintScreen (juce::Graphics& graphics,
                      juce::Rectangle<float> screenArea,
                      float value01) override;
};

// Warble — sine wave that gets progressively deformed
class WarbleVisualisation final : public FooterKnobVisualisation
{
public:
    using FooterKnobVisualisation::FooterKnobVisualisation;

protected:
    void paintScreen (juce::Graphics& graphics,
                      juce::Rectangle<float> screenArea,
                      float value01) override;
};

// Pitch Depth — downward arrow showing pitch drop range
class PitchDepthVisualisation final : public FooterKnobVisualisation
{
public:
    using FooterKnobVisualisation::FooterKnobVisualisation;

protected:
    void paintScreen (juce::Graphics& graphics,
                      juce::Rectangle<float> screenArea,
                      float value01) override;
};

// ─────────────────────────────────────────────────────────────────────
// Noise Type — LCD panel with per-type symbol and step-through arrows
// ─────────────────────────────────────────────────────────────────────
class NoiseTypeVisualisation final : public juce::Component,
                                     private juce::ComboBox::Listener
{
public:
    explicit NoiseTypeVisualisation (juce::ComboBox& comboBoxToWatch);
    ~NoiseTypeVisualisation() override;

    void setFooterLabels (const juce::String& idleText, const juce::String& activeText);
    void paint (juce::Graphics& graphics) override;
    void mouseDown (const juce::MouseEvent& event) override;
    void mouseEnter (const juce::MouseEvent& event) override;
    void mouseExit (const juce::MouseEvent& event) override;

private:
    void comboBoxChanged (juce::ComboBox* changedComboBox) override;
    void paintTypeSymbol (juce::Graphics& graphics,
                          juce::Rectangle<float> area,
                          int typeIndex,
                          const juce::Colour& colour) const;

    juce::ComboBox& comboBox;
    juce::Image backgroundImage;
    juce::Image shineImage;
    juce::String footerText { "Type" };
    juce::String activeFooterText { "Type" };
    bool hovered = false;
};

// ─────────────────────────────────────────────────────────────────────
// Chance — probability meter painted directly on panel body (no bezel)
// ─────────────────────────────────────────────────────────────────────
class ChanceVisualisation final : public juce::Component,
                                   private juce::Slider::Listener
{
public:
    explicit ChanceVisualisation (juce::Slider& sliderToWatch);
    ~ChanceVisualisation() override;

    void paint (juce::Graphics& graphics) override;
    void mouseEnter (const juce::MouseEvent& event) override;
    void mouseExit (const juce::MouseEvent& event) override;
    void mouseDown (const juce::MouseEvent& event) override;
    void mouseDrag (const juce::MouseEvent& event) override;
    void mouseUp (const juce::MouseEvent& event) override;
    void mouseDoubleClick (const juce::MouseEvent& event) override;

private:
    void sliderValueChanged (juce::Slider* changedSlider) override;
    float getValue01() const noexcept;

    juce::Slider& slider;
    bool hovered = false;
    bool dragging = false;
    float valueOnMouseDown = 0.0f;
};

// ─────────────────────────────────────────────────────────────────────
// Quantize — LCD step-through selector for rhythmic quantization
// ─────────────────────────────────────────────────────────────────────
class QuantizeVisualisation final : public juce::Component,
                                    private juce::ComboBox::Listener
{
public:
    explicit QuantizeVisualisation (juce::ComboBox& comboBoxToWatch);
    ~QuantizeVisualisation() override;

    void paint (juce::Graphics& graphics) override;
    void mouseDown (const juce::MouseEvent& event) override;
    void mouseEnter (const juce::MouseEvent& event) override;
    void mouseExit (const juce::MouseEvent& event) override;

private:
    void comboBoxChanged (juce::ComboBox* changedComboBox) override;

    juce::ComboBox& comboBox;
    bool hovered = false;
};

// ─────────────────────────────────────────────────────────────────────
// Dropout Button — LCD trigger button with radial pulse animation
// ─────────────────────────────────────────────────────────────────────
class DropoutButtonVisualisation final : public juce::Component,
                                         private juce::Timer
{
public:
    explicit DropoutButtonVisualisation (juce::ToggleButton& buttonToWatch);
    ~DropoutButtonVisualisation() override;

    void paint (juce::Graphics& graphics) override;
    void mouseDown (const juce::MouseEvent& event) override;
    void mouseUp (const juce::MouseEvent& event) override;
    void mouseEnter (const juce::MouseEvent& event) override;
    void mouseExit (const juce::MouseEvent& event) override;

private:
    void timerCallback() override;

    juce::ToggleButton& button;
    bool hovered = false;
    bool pressed = false;
    float pulsePhase = 0.0f;
    bool pulseActive = false;
};

} // namespace BA::PitchDropout::Ui
