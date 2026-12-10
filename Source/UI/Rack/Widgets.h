#pragma once

#include <JuceHeader.h>

#include <functional>

namespace LofiRack::UI
{
/** A custom painted control bound to one host parameter. */
class ParamWidget final : public juce::Component
{
public:
    enum class Gesture
    {
        vertical,   // drag up / down, like a knob
        horizontal, // click and drag along the width, like a slider
        toggle      // click switches between 0 and 1
    };

    using Painter = std::function<void (juce::Graphics&, juce::Rectangle<float>, const ParamWidget&)>;

    ParamWidget (juce::RangedAudioParameter& parameter, Gesture gesture, Painter painter);

    float getValue() const noexcept { return value; }
    float getNormalised() const noexcept;
    bool isOn() const noexcept { return value >= 0.5f; }
    bool isActive() const noexcept { return isMouseOverOrDragging(); }
    juce::RangedAudioParameter& getParameter() noexcept { return parameter; }

    /** Pixels of vertical drag for the full range. */
    void setDragDistance (float pixels) noexcept { dragDistance = pixels; }

    /** Called after the value changed, from any source. */
    std::function<void()> onChange;

    void paint (juce::Graphics& g) override;
    void mouseDown (const juce::MouseEvent& event) override;
    void mouseDrag (const juce::MouseEvent& event) override;
    void mouseUp (const juce::MouseEvent& event) override;
    void mouseDoubleClick (const juce::MouseEvent& event) override;
    void mouseWheelMove (const juce::MouseEvent& event, const juce::MouseWheelDetails& wheel) override;
    void mouseEnter (const juce::MouseEvent&) override { repaint(); }
    void mouseExit (const juce::MouseEvent&) override { repaint(); }

private:
    void setNormalised (float normalised);
    float normalisedAt (const juce::MouseEvent& event) const;

    juce::RangedAudioParameter& parameter;
    Gesture gesture;
    Painter painter;
    juce::ParameterAttachment attachment;
    float value = 0.0f;
    float dragStartNormalised = 0.0f;
    float dragDistance = 160.0f;
    bool gestureActive = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ParamWidget)
};

/** A custom painted push button. */
class PressButton final : public juce::Component
{
public:
    using Painter = std::function<void (juce::Graphics&, juce::Rectangle<float>, bool down, bool over)>;

    explicit PressButton (Painter painterToUse) : painter (std::move (painterToUse))
    {
        setMouseCursor (juce::MouseCursor::PointingHandCursor);
    }

    /** true on mouse down, false on mouse up. */
    std::function<void (bool)> onPress;

    bool isDown() const noexcept { return down; }

    void paint (juce::Graphics& g) override { painter (g, getLocalBounds().toFloat(), down, isMouseOver()); }

    void mouseDown (const juce::MouseEvent&) override { setDown (true); }
    void mouseUp (const juce::MouseEvent&) override { setDown (false); }
    void mouseEnter (const juce::MouseEvent&) override { repaint(); }
    void mouseExit (const juce::MouseEvent&) override { repaint(); }

private:
    void setDown (bool shouldBeDown)
    {
        down = shouldBeDown;
        repaint();

        if (onPress != nullptr)
            onPress (shouldBeDown);
    }

    Painter painter;
    bool down = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PressButton)
};

/** Sets a parameter from a momentary press, with one gesture per press. */
class MomentaryParameter
{
public:
    explicit MomentaryParameter (juce::RangedAudioParameter& parameterToUse)
        : attachment (parameterToUse, [] (float) {})
    {
    }

    void set (float plainValue) { attachment.setValueAsCompleteGesture (plainValue); }

private:
    juce::ParameterAttachment attachment;
};
} // namespace LofiRack::UI
