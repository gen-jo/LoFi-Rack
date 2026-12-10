#include "Widgets.h"

namespace LofiRack::UI
{
ParamWidget::ParamWidget (juce::RangedAudioParameter& parameterToUse, Gesture gestureToUse, Painter painterToUse)
    : parameter (parameterToUse),
      gesture (gestureToUse),
      painter (std::move (painterToUse)),
      attachment (parameterToUse,
                  [this] (float newValue)
                  {
                      value = newValue;
                      repaint();

                      if (onChange != nullptr)
                          onChange();
                  })
{
    setMouseCursor (gesture == Gesture::toggle ? juce::MouseCursor::PointingHandCursor
                    : gesture == Gesture::vertical ? juce::MouseCursor::UpDownResizeCursor
                                                   : juce::MouseCursor::LeftRightResizeCursor);
    attachment.sendInitialUpdate();
}

float ParamWidget::getNormalised() const noexcept
{
    return parameter.convertTo0to1 (value);
}

void ParamWidget::paint (juce::Graphics& g)
{
    if (painter != nullptr)
        painter (g, getLocalBounds().toFloat(), *this);
}

void ParamWidget::setNormalised (float normalised)
{
    const auto plain = parameter.convertFrom0to1 (juce::jlimit (0.0f, 1.0f, normalised));

    if (gestureActive)
        attachment.setValueAsPartOfGesture (plain);
    else
        attachment.setValueAsCompleteGesture (plain);
}

float ParamWidget::normalisedAt (const juce::MouseEvent& event) const
{
    return juce::jlimit (0.0f, 1.0f, static_cast<float> (event.x) / static_cast<float> (juce::jmax (1, getWidth())));
}

void ParamWidget::mouseDown (const juce::MouseEvent& event)
{
    if (gesture == Gesture::toggle)
    {
        attachment.setValueAsCompleteGesture (isOn() ? 0.0f : 1.0f);
        return;
    }

    attachment.beginGesture();
    gestureActive = true;
    dragStartNormalised = getNormalised();

    if (gesture == Gesture::horizontal)
        setNormalised (normalisedAt (event));
}

void ParamWidget::mouseDrag (const juce::MouseEvent& event)
{
    if (! gestureActive)
        return;

    if (gesture == Gesture::horizontal)
    {
        setNormalised (normalisedAt (event));
        return;
    }

    const auto speed = event.mods.isShiftDown() ? 0.2f : 1.0f;
    setNormalised (dragStartNormalised - speed * static_cast<float> (event.getDistanceFromDragStartY()) / dragDistance);
}

void ParamWidget::mouseUp (const juce::MouseEvent&)
{
    if (! gestureActive)
        return;

    attachment.endGesture();
    gestureActive = false;
}

void ParamWidget::mouseDoubleClick (const juce::MouseEvent&)
{
    if (gesture == Gesture::toggle)
        return;

    attachment.setValueAsCompleteGesture (parameter.convertFrom0to1 (parameter.getDefaultValue()));
}

void ParamWidget::mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails& wheel)
{
    if (gesture == Gesture::toggle || gestureActive)
        return;

    const auto delta = (std::abs (wheel.deltaY) > std::abs (wheel.deltaX) ? wheel.deltaY : -wheel.deltaX) * (wheel.isReversed ? -1.0f : 1.0f);
    setNormalised (getNormalised() + delta * 0.05f);
}
} // namespace LofiRack::UI
