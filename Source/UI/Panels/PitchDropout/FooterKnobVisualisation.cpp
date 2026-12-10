#include "FooterKnobVisualisation.h"
#include "PitchDropoutLookAndFeel.h"

// LoFi Rack: binary data comes from the panel wrapper (<Panel>Panel.cpp).

#include <cmath>

namespace BA::PitchDropout::Ui
{

namespace
{
constexpr float twoPi = juce::MathConstants<float>::twoPi;
constexpr float pi = juce::MathConstants<float>::pi;

constexpr float lcdLabelHeightScale = 17.58f / 104.2977066f;

const juce::Colour screenAccent { 0xff7ec8a4 };
const juce::Colour screenDim { 0xff2a4438 };
const juce::Colour screenHover { 0xff9edad0 };
const juce::Colour sliderTrackColour { 0xff263832 };
const juce::Colour sliderFillColour { 0xff5c937a };

juce::Rectangle<float> getLcdCoreArea (juce::Rectangle<float> logicalBounds)
{
    return logicalBounds.withHeight (logicalBounds.getHeight() * (79.2977066f / 104.2977066f));
}

juce::Rectangle<float> getLcdInnerClipArea (juce::Rectangle<float> coreArea)
{
    return coreArea.reduced (coreArea.getWidth() * (4.0f / 106.0f),
                             coreArea.getHeight() * (4.0f / 79.2977066f));
}

juce::Rectangle<float> getLcdSliderArea (juce::Rectangle<float> logicalBounds)
{
    return { logicalBounds.getX() + logicalBounds.getWidth() * (3.2366f / 106.0f),
             logicalBounds.getY() + logicalBounds.getHeight() * (67.9695f / 104.2977066f),
             logicalBounds.getWidth() * (100.3364f / 106.0f),
             logicalBounds.getHeight() * (8.0916f / 104.2977066f) };
}

void drawLcdImage (juce::Graphics& graphics,
                   const juce::Image& image,
                   juce::Rectangle<float> destination)
{
    if (image.isValid())
        graphics.drawImage (image, destination, juce::RectanglePlacement::stretchToFit);
}

juce::Rectangle<float> getLcdAssetArea (juce::Rectangle<float> componentBounds)
{
    return { componentBounds.getX() - componentBounds.getWidth() * (11.0f / 106.0f),
             componentBounds.getY() - componentBounds.getHeight() * (12.0f / 104.2977066f),
             componentBounds.getWidth() * (128.0f / 106.0f),
             componentBounds.getHeight() * (102.0f / 104.2977066f) };
}

juce::Rectangle<float> getLcdLogicalArea (juce::Rectangle<float> expandedBounds)
{
    constexpr float expandedReferenceWidth = 128.0f;
    constexpr float expandedReferenceHeight = 116.2977066f;

    return { expandedBounds.getX() + expandedBounds.getWidth() * (11.0f / expandedReferenceWidth),
             expandedBounds.getY() + expandedBounds.getHeight() * (12.0f / expandedReferenceHeight),
             expandedBounds.getWidth() * (106.0f / expandedReferenceWidth),
             expandedBounds.getHeight() * (104.2977066f / expandedReferenceHeight) };
}

void drawLcdSlider (juce::Graphics& graphics,
                    const juce::Path& sliderMaskPath,
                    juce::Rectangle<float> assetArea,
                    juce::Rectangle<float> logicalBounds,
                    float value01,
                    bool active)
{
    if (sliderMaskPath.isEmpty())
        return;

    const auto sliderArea = getLcdSliderArea (logicalBounds);
    auto fillArea = sliderArea;
    fillArea.setWidth (sliderArea.getWidth() * juce::jlimit (0.0f, 1.0f, value01));
    const auto maskTransform = sliderMaskPath.getTransformToScaleToFit (assetArea,
                                                                        false,
                                                                        juce::Justification::centred);

    juce::Graphics::ScopedSaveState savedState (graphics);
    graphics.reduceClipRegion (sliderArea.toNearestInt());
    graphics.reduceClipRegion (sliderMaskPath, maskTransform);
    graphics.setColour (sliderTrackColour);
    graphics.fillRect (sliderArea);

    if (value01 > 0.0f)
    {
        graphics.setColour (active ? screenAccent : sliderFillColour);
        graphics.fillRect (fillArea);
    }
}
} // namespace

// ─────────────────────────────────────────────────────────────────────
// Base — interactive LCD control
// ─────────────────────────────────────────────────────────────────────
FooterKnobVisualisation::FooterKnobVisualisation (juce::Slider& sliderToWatch)
    : slider (sliderToWatch),
      valueEditor (sliderToWatch)
{
    backgroundImage = juce::ImageCache::getFromMemory (BinaryData::LCD_Background_png,
                                                       BinaryData::LCD_Background_pngSize);
    shineImage = juce::ImageCache::getFromMemory (BinaryData::LCD_Shine_png,
                                                  BinaryData::LCD_Shine_pngSize);
    if (auto sliderMask = createDrawable (BinaryData::LCD_SliderMask_svg,
                                          BinaryData::LCD_SliderMask_svgSize))
        sliderMaskPath = sliderMask->getOutlineAsPath();

    setMouseCursor (juce::MouseCursor::UpDownResizeCursor);
    valueEditor.onEditingChanged = [this] (bool)
    {
        updateValueBoxVisibility();
        repaint();
    };
    addAndMakeVisible (valueEditor);
    slider.addListener (this);
    startTimerHz (30);
}

FooterKnobVisualisation::~FooterKnobVisualisation()
{
    stopTimer();
    slider.removeListener (this);
}

void FooterKnobVisualisation::setLabel (const juce::String& text)
{
    setLabels (text, text);
}

void FooterKnobVisualisation::setLabels (const juce::String& idleText, const juce::String& activeText)
{
    labelText = idleText;
    activeLabelText = activeText;
    repaint();
}

float FooterKnobVisualisation::getValue01() const noexcept
{
    const auto range = slider.getRange();
    if (range.getLength() <= 0.0)
        return 0.0f;
    return static_cast<float> ((slider.getValue() - range.getStart()) / range.getLength());
}

void FooterKnobVisualisation::sliderValueChanged (juce::Slider*)
{
    repaint();
}


void FooterKnobVisualisation::mouseEnter (const juce::MouseEvent&)
{
    hovered = true;
    updateValueBoxVisibility();
    repaint();
}

void FooterKnobVisualisation::mouseExit (const juce::MouseEvent&)
{
    hovered = false;
    updateValueBoxVisibility();
    repaint();
}

void FooterKnobVisualisation::mouseDown (const juce::MouseEvent&)
{
    dragNotification = std::make_unique<juce::Slider::ScopedDragNotification> (slider);
    dragging = true;
    valueOnMouseDown = getValue01();
    updateValueBoxVisibility();
    repaint();
}

void FooterKnobVisualisation::mouseDrag (const juce::MouseEvent& event)
{
    if (valueEditor.isEditing())
        return;

    const auto sensitivity = 200.0f;
    const auto delta = -static_cast<float> (event.getDistanceFromDragStartY()) / sensitivity;
    auto newValue01 = juce::jlimit (0.0f, 1.0f, valueOnMouseDown + delta);

    const auto range = slider.getRange();
    slider.setValue (range.getStart() + static_cast<double> (newValue01) * range.getLength(),
                     juce::sendNotificationSync);
}

void FooterKnobVisualisation::mouseUp (const juce::MouseEvent&)
{
    dragging = false;
    dragNotification.reset();
    updateValueBoxVisibility();
    repaint();
}

void FooterKnobVisualisation::mouseDoubleClick (const juce::MouseEvent&)
{
    dragging = false;
    dragNotification.reset();
    resetSliderToDefault (slider);
    updateValueBoxVisibility();
    repaint();
}

void FooterKnobVisualisation::timerCallback()
{
    updateValueBoxVisibility();
}

void FooterKnobVisualisation::updateValueBoxVisibility()
{
    const auto nowMs = juce::Time::getMillisecondCounterHiRes();
    valueBoxVisibility.setHeldOpen (hovered
                                        || dragging
                                        || valueEditor.isEditing()
                                        || valueEditor.isMouseOver (true),
                                    nowMs);

    const auto alpha = valueBoxVisibility.getAlpha (nowMs);
    const auto editorShouldBeInteractive = alpha > 0.0f || valueEditor.isEditing();

    if (editorShouldBeInteractive != valueEditorWasInteractive)
    {
        valueEditorWasInteractive = editorShouldBeInteractive;
        valueEditor.setDirectDoubleClickEnabled (editorShouldBeInteractive);
    }

    if (std::abs (alpha - lastValueBoxAlpha) <= 0.001f)
        return;

    lastValueBoxAlpha = alpha;
    repaint();
}

void FooterKnobVisualisation::resized()
{
    const auto componentBounds = getLcdLogicalArea (getLocalBounds().toFloat());
    const auto labelHeight = componentBounds.getHeight() * lcdLabelHeightScale;
    const auto assetArea = getLcdAssetArea (componentBounds);
    const auto labelArea = juce::Rectangle<float> (assetArea.getX(),
                                                    componentBounds.getBottom() - labelHeight,
                                                    assetArea.getWidth(),
                                                    labelHeight);

    valueEditor.setBounds (labelArea.toNearestInt());
    valueEditor.setStyle (getVcrFont (labelHeight),
                          screenAccent,
                          screenAccent.brighter (0.25f),
                          juce::Justification::centred,
                          "%");
}

void FooterKnobVisualisation::paint (juce::Graphics& graphics)
{
    const auto componentBounds = getLcdLogicalArea (getLocalBounds().toFloat());
    const auto active = hovered || dragging;
    const auto value = getValue01();
    const auto valueBoxAlpha = valueBoxVisibility.getAlpha (juce::Time::getMillisecondCounterHiRes());

    const auto labelHeight = componentBounds.getHeight() * lcdLabelHeightScale;
    const auto assetArea = getLcdAssetArea (componentBounds);
    const auto labelArea = juce::Rectangle<float> (assetArea.getX(),
                                                    componentBounds.getBottom() - labelHeight,
                                                    assetArea.getWidth(),
                                                    labelHeight);

    drawLcdImage (graphics, backgroundImage, assetArea);

    const auto contentArea = getLcdCoreArea (componentBounds);

    {
        juce::Graphics::ScopedSaveState savedState (graphics);
        graphics.reduceClipRegion (getLcdInnerClipArea (contentArea).toNearestInt());
        paintScreen (graphics, contentArea, value);
    }

    drawLcdSlider (graphics, sliderMaskPath, assetArea, componentBounds, value, active);

    drawLcdImage (graphics, shineImage, assetArea);

    juce::String displayText;
    juce::Colour labelColour;

    if (valueBoxAlpha > 0.0f)
    {
        displayText = juce::String (juce::roundToInt (slider.getValue())) + "%";
        labelColour = screenAccent.withMultipliedAlpha (valueBoxAlpha);
    }
    else
    {
        displayText = active && activeLabelText.isNotEmpty() ? activeLabelText : labelText;
        labelColour = juce::Colour (active ? 0xffc4d486 : 0xff8d9d69);
    }

    if (! valueEditor.isEditing() && displayText.isNotEmpty())
    {
        graphics.setColour (labelColour);
        graphics.setFont (getVcrFont (labelHeight));
        drawVcrFittedText (graphics,
                           displayText,
                           labelArea.toNearestInt(),
                           juce::Justification::centred,
                           1,
                           0.72f);
    }
}

// ─────────────────────────────────────────────────────────────────────
// Noise Amount — stipple grain field
// ─────────────────────────────────────────────────────────────────────
void NoiseAmountVisualisation::paintScreen (juce::Graphics& graphics,
                                            juce::Rectangle<float> screenArea,
                                            float value01)
{
    const auto accent = isHovered() || isDragging() ? screenHover : screenAccent;
    juce::Random rng (42);

    const auto dotRadius = juce::jmax (1.2f, screenArea.getHeight() * 0.04f);
    constexpr int totalDots = 120;
    const auto visibleCount = static_cast<int> (2.0f + static_cast<float> (totalDots) * value01);

    for (int i = 0; i < totalDots; ++i)
    {
        const auto x = screenArea.getX() + rng.nextFloat() * screenArea.getWidth();
        const auto y = screenArea.getY() + rng.nextFloat() * screenArea.getHeight();
        const auto size = dotRadius * (0.5f + rng.nextFloat());

        if (i >= visibleCount)
            continue;

        const auto distFromEdge = static_cast<float> (visibleCount - i)
                                  / juce::jmax (1.0f, static_cast<float> (totalDots) * 0.15f);
        const auto alpha = juce::jmin (1.0f, distFromEdge) * (0.35f + rng.nextFloat() * 0.55f);

        graphics.setColour (accent.withAlpha (alpha));
        graphics.fillEllipse (x - size * 0.5f, y - size * 0.5f, size, size);
    }
}

// ─────────────────────────────────────────────────────────────────────
// Noise Follow — signal dip with noise particles that track it
// The curve shows a signal dropping out (dipping down from a high
// baseline).  Noise particles sit on a flat band at 0% Follow, then
// dip down with the dropout shape at 100% — showing the noise is
// linked to where the signal drops.
// ─────────────────────────────────────────────────────────────────────
void NoiseFollowVisualisation::paintScreen (juce::Graphics& graphics,
                                            juce::Rectangle<float> screenArea,
                                            float value01)
{
    const auto accent = isHovered() || isDragging() ? screenHover : screenAccent;
    const auto padX = screenArea.getWidth() * 0.06f;
    const auto left = screenArea.getX() + padX;
    const auto right = screenArea.getRight() - padX;
    const auto width = right - left;
    const auto top = screenArea.getY() + screenArea.getHeight() * 0.12f;
    const auto bottom = screenArea.getBottom() - screenArea.getHeight() * 0.12f;
    const auto height = bottom - top;

    // Signal baseline sits near the top; the dropout dips downward.
    const auto baseline = top + height * 0.15f;
    const auto maxDip = height * 0.75f;

    // Dropout shape: signal is high at the edges, dips in the middle.
    auto dropoutDip = [] (float t) -> float
    {
        const auto centred = (t - 0.5f) * 2.0f;
        return std::exp (-centred * centred * 4.5f);
    };

    // Draw the dropout signal curve (high baseline with a dip)
    constexpr int curveSteps = 50;
    juce::Path curvePath;

    for (int i = 0; i <= curveSteps; ++i)
    {
        const auto t = static_cast<float> (i) / static_cast<float> (curveSteps);
        const auto x = left + t * width;
        const auto y = baseline + dropoutDip (t) * maxDip;

        if (i == 0)
            curvePath.startNewSubPath (x, y);
        else
            curvePath.lineTo (x, y);
    }

    graphics.setColour (screenDim.withAlpha (0.45f));
    graphics.strokePath (curvePath, juce::PathStrokeType (1.2f,
                                                           juce::PathStrokeType::JointStyle::curved,
                                                           juce::PathStrokeType::EndCapStyle::rounded));

    // Filled area between baseline and curve (the "lost signal" region)
    {
        juce::Path filled (curvePath);
        filled.lineTo (right, baseline);
        filled.lineTo (left, baseline);
        filled.closeSubPath();
        graphics.setColour (screenDim.withAlpha (0.06f));
        graphics.fillPath (filled);
    }

    // Noise particles — at 0% they sit on a flat horizontal band near
    // the middle of the screen.  As Follow increases they dip down with
    // the dropout curve, showing the noise is coupled to the signal loss.
    juce::Random rng (71);
    constexpr int numParticles = 55;
    const auto dotRadius = juce::jmax (1.0f, screenArea.getHeight() * 0.035f);

    // Flat band position (Y coordinate, not height-from-bottom)
    const auto flatBandCenter = baseline + maxDip * 0.45f;
    constexpr auto bandSpread = 0.08f;

    for (int i = 0; i < numParticles; ++i)
    {
        const auto t = rng.nextFloat();
        const auto dipY = baseline + dropoutDip (t) * maxDip;

        // At 0%: clustered near the flat band with slight vertical jitter
        const auto jitter = (rng.nextFloat() - 0.5f) * 2.0f * bandSpread * height;
        const auto bandY = flatBandCenter + jitter;

        // Blend between flat band and curve-following position
        const auto y = bandY + value01 * (dipY - bandY);

        const auto x = left + t * width;
        const auto size = dotRadius * (0.5f + rng.nextFloat() * 0.7f);

        // Particles near the curve are brighter when following
        const auto distFromCurve = std::abs (y - dipY) / juce::jmax (1.0f, height);
        const auto proximityBoost = 1.0f - juce::jmin (1.0f, distFromCurve * 3.0f);
        const auto alpha = (0.3f + 0.3f * rng.nextFloat()) + value01 * proximityBoost * 0.35f;

        graphics.setColour (accent.withAlpha (juce::jmin (0.95f, alpha)));
        graphics.fillEllipse (x - size * 0.5f, y - size * 0.5f, size, size);
    }
}

// ─────────────────────────────────────────────────────────────────────
// Width — L/R bars spreading from centre with arrows
// ─────────────────────────────────────────────────────────────────────
void WidthVisualisation::paintScreen (juce::Graphics& graphics,
                                      juce::Rectangle<float> screenArea,
                                      float value01)
{
    const auto accent = isHovered() || isDragging() ? screenHover : screenAccent;
    const auto cx = screenArea.getCentreX();
    const auto cy = screenArea.getCentreY();
    const auto barWidth = juce::jmax (3.0f, screenArea.getWidth() * 0.06f);
    const auto barHeight = screenArea.getHeight() * 0.65f;
    const auto maxSpread = (screenArea.getWidth() * 0.5f) - barWidth - 2.0f;
    const auto spread = value01 * maxSpread;

    for (int ch = 0; ch < 2; ++ch)
    {
        const auto dir = (ch == 0) ? -1.0f : 1.0f;
        const auto bx = cx + dir * spread - barWidth * 0.5f;
        const auto by = cy - barHeight * 0.5f;

        const auto alpha = 0.45f + value01 * 0.45f;
        graphics.setColour (accent.withAlpha (alpha));
        graphics.fillRoundedRectangle (bx, by, barWidth, barHeight, barWidth * 0.25f);
    }

    if (value01 > 0.03f)
    {
        const auto headSize = juce::jmax (2.5f, screenArea.getHeight() * 0.09f);
        graphics.setColour (accent.withAlpha (juce::jmin (0.55f, value01)));

        for (int side = 0; side < 2; ++side)
        {
            const auto dir = (side == 0) ? -1.0f : 1.0f;
            const auto from = cx + dir * barWidth;
            const auto to = cx + dir * (spread - barWidth * 0.6f);
            if (std::abs (to - from) < 2.0f) continue;

            graphics.drawLine (from, cy, to, cy, 1.0f);
            juce::Path head;
            head.startNewSubPath (to, cy);
            head.lineTo (to - dir * headSize, cy - headSize * 0.45f);
            head.lineTo (to - dir * headSize, cy + headSize * 0.45f);
            head.closeSubPath();
            graphics.fillPath (head);
        }
    }

    if (value01 < 0.8f)
    {
        graphics.setColour (screenDim.withAlpha (0.45f * (1.0f - value01)));
        const auto r = juce::jmax (1.5f, screenArea.getHeight() * 0.045f);
        graphics.fillEllipse (cx - r, cy - r, r * 2.0f, r * 2.0f);
    }
}

// ─────────────────────────────────────────────────────────────────────
// Muffle — venetian blinds closing from right to left
// ─────────────────────────────────────────────────────────────────────
void MuffleVisualisation::paintScreen (juce::Graphics& graphics,
                                       juce::Rectangle<float> screenArea,
                                       float value01)
{
    const auto accent = isHovered() || isDragging() ? screenHover : screenAccent;
    constexpr int numSlats = 6;
    const auto slatSpacing = screenArea.getHeight() / static_cast<float> (numSlats + 1);
    const auto openThickness = juce::jmax (1.0f, slatSpacing * 0.12f);
    const auto closedThickness = slatSpacing * 0.72f;

    // Each slat has a staggered offset shaped like a lowpass filter response:
    // top slats stay open (flat passband), bottom slats roll off sharply.
    for (int i = 0; i < numSlats; ++i)
    {
        const auto y = screenArea.getY() + slatSpacing * static_cast<float> (i + 1);

        // Each slat has a different max closing amount to form a lowpass shape.
        // Top slat (i=0, HI freq) closes fully; bottom slat (i=max, LO freq) barely closes.
        const auto slatNorm = static_cast<float> (i) / static_cast<float> (numSlats - 1);
        const auto maxClose = 1.0f - slatNorm * slatNorm * 0.85f; // bottom slat maxes at ~15% closed
        const auto slatValue = value01 * maxClose;
        const auto closedX = screenArea.getRight() - slatValue * screenArea.getWidth();

        if (closedX > screenArea.getX())
        {
            const auto w = closedX - screenArea.getX();
            graphics.setColour (accent.withAlpha (0.65f));
            graphics.fillRoundedRectangle (screenArea.getX(), y - openThickness * 0.5f,
                                           w, openThickness, openThickness * 0.3f);
        }

        if (closedX < screenArea.getRight())
        {
            const auto w = screenArea.getRight() - closedX;
            graphics.setColour (accent.withAlpha (0.3f));
            graphics.fillRoundedRectangle (closedX, y - closedThickness * 0.5f,
                                           w, closedThickness, closedThickness * 0.12f);
        }
    }

    const auto labelH = juce::jmax (7.0f, screenArea.getHeight() * 0.2f);
    const auto labelY = screenArea.getBottom() - labelH - 1.0f;
    graphics.setColour (screenDim.withAlpha (0.55f));
    graphics.setFont (labelH * 0.78f);
    graphics.drawText ("LO", juce::Rectangle<float> (screenArea.getX() + 2.0f, labelY, screenArea.getWidth() * 0.3f, labelH),
                       juce::Justification::centredLeft, false);
    graphics.drawText ("HI", juce::Rectangle<float> (screenArea.getRight() - screenArea.getWidth() * 0.3f - 2.0f, labelY, screenArea.getWidth() * 0.3f, labelH),
                       juce::Justification::centredRight, false);
}

// ─────────────────────────────────────────────────────────────────────
// Warble — static sine that gets progressively FM-deformed
// ─────────────────────────────────────────────────────────────────────
void WarbleVisualisation::paintScreen (juce::Graphics& graphics,
                                       juce::Rectangle<float> screenArea,
                                       float value01)
{
    const auto accent = isHovered() || isDragging() ? screenHover : screenAccent;
    const auto cy = screenArea.getCentreY();
    const auto amp = screenArea.getHeight() * 0.34f;
    const auto steps = static_cast<int> (screenArea.getWidth());

    juce::Path wave;
    for (int px = 0; px <= steps; ++px)
    {
        const auto t = static_cast<float> (px) / static_cast<float> (steps);
        const auto x = screenArea.getX() + t * screenArea.getWidth();

        const auto wobble = std::sin (t * 1.6f * twoPi)
                          + 0.6f * std::sin (t * 2.9f * twoPi + 0.7f)
                          + 0.35f * std::sin (t * 4.3f * twoPi + 1.4f);
        const auto y = wobble * (value01 * amp * 0.38f) + cy;

        if (px == 0)
            wave.startNewSubPath (x, y);
        else
            wave.lineTo (x, y);
    }

    graphics.setColour (accent.withAlpha (0.8f));
    graphics.strokePath (wave, juce::PathStrokeType (1.5f,
                                                      juce::PathStrokeType::JointStyle::curved,
                                                      juce::PathStrokeType::EndCapStyle::rounded));

    if (value01 > 0.08f)
    {
        graphics.setColour (screenDim.withAlpha (0.15f + value01 * 0.15f));
        graphics.drawHorizontalLine (static_cast<int> (cy),
                                     screenArea.getX(), screenArea.getRight());
    }
}

// ─────────────────────────────────────────────────────────────────────
// Pitch Depth — downward arrow showing pitch drop range
// ─────────────────────────────────────────────────────────────────────
void PitchDepthVisualisation::paintScreen (juce::Graphics& graphics,
                                           juce::Rectangle<float> screenArea,
                                           float value01)
{
    const auto accent = isHovered() || isDragging() ? screenHover : screenAccent;
    const auto cx = screenArea.getCentreX();
    const auto topLine = screenArea.getY() + screenArea.getHeight() * 0.18f;
    // The previous 82% position is the intended full-scale endpoint.
    const auto maxLen = screenArea.getHeight() * 0.7f * 0.82f;
    const auto arrowLen = juce::jmax (0.0f, value01 * maxLen);
    const auto headW = juce::jmax (4.0f, screenArea.getWidth() * 0.1f);
    const auto headH = juce::jmax (3.0f, screenArea.getHeight() * 0.12f);

    graphics.setColour (screenDim.withAlpha (0.55f));
    const auto lineLeft = screenArea.getX() + screenArea.getWidth() * 0.15f;
    const auto lineRight = screenArea.getRight() - screenArea.getWidth() * 0.15f;
    graphics.drawHorizontalLine (static_cast<int> (topLine), lineLeft, lineRight);

    const auto labelH = juce::jmax (6.0f, screenArea.getHeight() * 0.2f);
    graphics.setFont (labelH * 0.75f);
    graphics.drawText ("0", juce::Rectangle<float> (lineRight + 1.0f, topLine - labelH * 0.5f,
                                                     screenArea.getWidth() * 0.15f, labelH),
                       juce::Justification::centredLeft, false);

    if (value01 < 0.01f)
        return;

    graphics.setColour (accent.withAlpha (0.5f + value01 * 0.45f));
    const auto shaftBottom = topLine + arrowLen;
    graphics.drawLine (cx, topLine + 1.0f, cx, shaftBottom, 1.5f);

    {
        juce::Path head;
        head.startNewSubPath (cx, shaftBottom + headH * 0.4f);
        head.lineTo (cx - headW * 0.5f, shaftBottom - headH * 0.4f);
        head.lineTo (cx + headW * 0.5f, shaftBottom - headH * 0.4f);
        head.closeSubPath();
        graphics.fillPath (head);
    }

    constexpr int maxTicks = 5;
    const auto tickCount = juce::jmax (1, static_cast<int> (value01 * static_cast<float> (maxTicks)));
    const auto tickHalfW = juce::jmax (2.0f, screenArea.getWidth() * 0.04f);

    graphics.setColour (accent.withAlpha (0.3f));
    for (int i = 1; i <= tickCount; ++i)
    {
        const auto tickY = topLine + arrowLen * (static_cast<float> (i) / static_cast<float> (tickCount + 1));
        graphics.drawLine (cx - tickHalfW, tickY, cx + tickHalfW, tickY, 0.8f);
    }
}

// ─────────────────────────────────────────────────────────────────────
// Noise Type — LCD panel with symbol per type and step-through
//
// Shows a unique visual symbol for each noise type.
// Click left half → previous type, right half → next type.
// Small arrows on left/right edges hint at the interaction.
// ─────────────────────────────────────────────────────────────────────
NoiseTypeVisualisation::NoiseTypeVisualisation (juce::ComboBox& comboBoxToWatch)
    : comboBox (comboBoxToWatch)
{
    backgroundImage = juce::ImageCache::getFromMemory (BinaryData::LCD_Background_png,
                                                       BinaryData::LCD_Background_pngSize);
    shineImage = juce::ImageCache::getFromMemory (BinaryData::LCD_Shine_png,
                                                  BinaryData::LCD_Shine_pngSize);

    setMouseCursor (juce::MouseCursor::PointingHandCursor);
    comboBox.addListener (this);
}

NoiseTypeVisualisation::~NoiseTypeVisualisation()
{
    comboBox.removeListener (this);
}

void NoiseTypeVisualisation::setFooterLabels (const juce::String& idleText, const juce::String& activeText)
{
    footerText = idleText;
    activeFooterText = activeText;
    repaint();
}

void NoiseTypeVisualisation::comboBoxChanged (juce::ComboBox*)
{
    repaint();
}

void NoiseTypeVisualisation::mouseEnter (const juce::MouseEvent&)
{
    hovered = true;
    repaint();
}

void NoiseTypeVisualisation::mouseExit (const juce::MouseEvent&)
{
    hovered = false;
    repaint();
}

void NoiseTypeVisualisation::mouseDown (const juce::MouseEvent& event)
{
    const auto numItems = comboBox.getNumItems();
    if (numItems <= 0) return;

    auto currentIndex = comboBox.getSelectedItemIndex();

    if (event.getPosition().x < getWidth() / 2)
        currentIndex = (currentIndex - 1 + numItems) % numItems;
    else
        currentIndex = (currentIndex + 1) % numItems;

    comboBox.setSelectedItemIndex (currentIndex, juce::sendNotificationSync);
}

void NoiseTypeVisualisation::paintTypeSymbol (juce::Graphics& graphics,
                                               juce::Rectangle<float> area,
                                               int typeIndex,
                                               const juce::Colour& colour) const
{
    const auto cx = area.getCentreX();
    const auto cy = area.getCentreY();
    const auto size = juce::jmin (area.getWidth(), area.getHeight()) * 0.75f;

    switch (typeIndex)
    {
        case 0: // Analog — sine wave with noise spikes
        {
            juce::Path path;
            const auto steps = 40;
            juce::Random rng (77);
            for (int i = 0; i <= steps; ++i)
            {
                const auto t = static_cast<float> (i) / static_cast<float> (steps);
                const auto x = area.getX() + t * area.getWidth();
                auto y = cy + std::sin (t * twoPi * 2.5f) * size * 0.28f;
                y += (rng.nextFloat() - 0.5f) * size * 0.15f;
                if (i == 0) path.startNewSubPath (x, y);
                else path.lineTo (x, y);
            }
            graphics.setColour (colour.withAlpha (0.8f));
            graphics.strokePath (path, juce::PathStrokeType (1.4f,
                                                              juce::PathStrokeType::JointStyle::curved));
            break;
        }
        case 1: // Tape — horizontal streaky lines
        {
            juce::Random rng (33);
            const auto numStreaks = 8;
            for (int i = 0; i < numStreaks; ++i)
            {
                const auto y = area.getY() + (static_cast<float> (i) + 0.5f) / static_cast<float> (numStreaks) * area.getHeight();
                const auto startX = area.getX() + rng.nextFloat() * area.getWidth() * 0.3f;
                const auto length = area.getWidth() * (0.2f + rng.nextFloat() * 0.6f);
                const auto alpha = 0.3f + rng.nextFloat() * 0.5f;
                graphics.setColour (colour.withAlpha (alpha));
                graphics.drawLine (startX, y, startX + length, y, 1.0f + rng.nextFloat() * 0.8f);
            }
            break;
        }
        case 2: // Vinyl — concentric arcs suggesting grooves
        {
            const auto maxR = size * 0.45f;
            constexpr int rings = 4;
            for (int i = 0; i < rings; ++i)
            {
                const auto r = maxR * (0.3f + 0.7f * static_cast<float> (i) / static_cast<float> (rings - 1));
                const auto alpha = 0.35f + 0.35f * static_cast<float> (i) / static_cast<float> (rings - 1);
                graphics.setColour (colour.withAlpha (alpha));
                juce::Path arc;
                arc.addCentredArc (cx, cy, r, r, 0.0f, -pi * 0.8f, pi * 0.6f, true);
                graphics.strokePath (arc, juce::PathStrokeType (1.0f));
            }
            // Centre dot (spindle)
            graphics.setColour (colour.withAlpha (0.65f));
            graphics.fillEllipse (cx - 2.0f, cy - 2.0f, 4.0f, 4.0f);
            break;
        }
        case 3: // Digital — stepped/quantized waveform
        {
            juce::Path path;
            constexpr int numSteps = 12;
            juce::Random rng (55);
            const auto stepW = area.getWidth() / static_cast<float> (numSteps);
            for (int i = 0; i < numSteps; ++i)
            {
                const auto x = area.getX() + static_cast<float> (i) * stepW;
                const auto level = (rng.nextFloat() - 0.5f) * size * 0.5f;
                const auto y = cy + level;
                if (i == 0) path.startNewSubPath (x, y);
                else { path.lineTo (x, y); }
                path.lineTo (x + stepW, y);
            }
            graphics.setColour (colour.withAlpha (0.8f));
            graphics.strokePath (path, juce::PathStrokeType (1.4f));
            break;
        }
        default:
            break;
    }
}

void NoiseTypeVisualisation::paint (juce::Graphics& graphics)
{
    const auto componentBounds = getLcdLogicalArea (getLocalBounds().toFloat());
    const auto active = hovered;

    const auto labelHeight = componentBounds.getHeight() * lcdLabelHeightScale;
    const auto assetArea = getLcdAssetArea (componentBounds);
    const auto labelArea = juce::Rectangle<float> (assetArea.getX(),
                                                    componentBounds.getBottom() - labelHeight,
                                                    assetArea.getWidth(),
                                                    labelHeight);
    drawLcdImage (graphics, backgroundImage, assetArea);

    const auto screenArea = getLcdCoreArea (componentBounds);
    {
        juce::Graphics::ScopedSaveState savedState (graphics);
        graphics.reduceClipRegion (getLcdInnerClipArea (screenArea).toNearestInt());

        // Arrow zones
        const auto arrowW = juce::jmax (8.0f, screenArea.getWidth() * 0.12f);
        const auto arrowH = juce::jmax (5.0f, screenArea.getHeight() * 0.18f);
        const auto arrowColour = (active ? screenHover : screenAccent).withAlpha (active ? 0.7f : 0.35f);

        // Left arrow
        {
            const auto ax = screenArea.getX() + arrowW * 0.7f;
            const auto ay = screenArea.getCentreY();
            juce::Path arrow;
            arrow.startNewSubPath (ax, ay);
            arrow.lineTo (ax + arrowH * 0.5f, ay - arrowH * 0.5f);
            arrow.lineTo (ax + arrowH * 0.5f, ay + arrowH * 0.5f);
            arrow.closeSubPath();
            graphics.setColour (arrowColour);
            graphics.fillPath (arrow);
        }

        // Right arrow
        {
            const auto ax = screenArea.getRight() - arrowW * 0.7f;
            const auto ay = screenArea.getCentreY();
            juce::Path arrow;
            arrow.startNewSubPath (ax, ay);
            arrow.lineTo (ax - arrowH * 0.5f, ay - arrowH * 0.5f);
            arrow.lineTo (ax - arrowH * 0.5f, ay + arrowH * 0.5f);
            arrow.closeSubPath();
            graphics.setColour (arrowColour);
            graphics.fillPath (arrow);
        }

        // Symbol area (centre, between arrows)
        auto symbolArea = screenArea.reduced (arrowW * 1.5f, screenArea.getHeight() * 0.08f);

        // Type name at top
        const auto nameH = juce::jmax (8.0f, symbolArea.getHeight() * 0.22f);
        auto nameArea = symbolArea.removeFromTop (nameH);
        const auto typeName = comboBox.getText();
        graphics.setColour ((active ? screenHover : screenAccent).withAlpha (0.75f));
        graphics.setFont (getVcrFont (nameH * 0.85f));
        drawVcrText (graphics, typeName.toUpperCase(), nameArea, juce::Justification::centred, false);

        // Draw the type symbol
        graphics.saveState();
        graphics.reduceClipRegion (symbolArea.toNearestInt());
        paintTypeSymbol (graphics, symbolArea, comboBox.getSelectedItemIndex(), active ? screenHover : screenAccent);
        graphics.restoreState();
    }

    drawLcdImage (graphics, shineImage, assetArea);

    const auto labelColour = juce::Colour (active ? 0xffc4d486 : 0xff8d9d69);
    graphics.setColour (labelColour);
    graphics.setFont (getVcrFont (labelHeight));
    drawVcrFittedText (graphics,
                       active && activeFooterText.isNotEmpty() ? activeFooterText : footerText,
                       labelArea.toNearestInt(),
                       juce::Justification::centred,
                       1,
                       0.72f);
}

// ─────────────────────────────────────────────────────────────────────
// Chance — probability meter painted directly on panel body
// ─────────────────────────────────────────────────────────────────────
ChanceVisualisation::ChanceVisualisation (juce::Slider& sliderToWatch)
    : slider (sliderToWatch)
{
    setMouseCursor (juce::MouseCursor::UpDownResizeCursor);
    slider.addListener (this);
}

ChanceVisualisation::~ChanceVisualisation()
{
    slider.removeListener (this);
}

void ChanceVisualisation::sliderValueChanged (juce::Slider*) { repaint(); }

float ChanceVisualisation::getValue01() const noexcept
{
    const auto range = slider.getRange();
    if (range.getLength() <= 0.0)
        return 0.0f;
    return static_cast<float> ((slider.getValue() - range.getStart()) / range.getLength());
}

void ChanceVisualisation::mouseEnter (const juce::MouseEvent&) { hovered = true; repaint(); }
void ChanceVisualisation::mouseExit (const juce::MouseEvent&) { hovered = false; repaint(); }

void ChanceVisualisation::mouseDown (const juce::MouseEvent&)
{
    dragging = true;
    valueOnMouseDown = getValue01();
    repaint();
}

void ChanceVisualisation::mouseDrag (const juce::MouseEvent& event)
{
    const auto sensitivity = 200.0f;
    const auto delta = -static_cast<float> (event.getDistanceFromDragStartY()) / sensitivity;
    auto newValue01 = juce::jlimit (0.0f, 1.0f, valueOnMouseDown + delta);
    const auto range = slider.getRange();
    slider.setValue (range.getStart() + static_cast<double> (newValue01) * range.getLength(),
                     juce::sendNotificationSync);
}

void ChanceVisualisation::mouseUp (const juce::MouseEvent&)
{
    dragging = false;
    repaint();
}

void ChanceVisualisation::mouseDoubleClick (const juce::MouseEvent&)
{
    resetSliderToDefault (slider);
}

void ChanceVisualisation::paint (juce::Graphics& graphics)
{
    auto bounds = getLocalBounds().toFloat();
    const auto active = hovered || dragging;
    const auto value01 = getValue01();
    const auto accent = active ? screenHover : screenAccent;

    // Large percentage readout — the hero element
    const auto pctH = juce::jmax (14.0f, bounds.getHeight() * 0.52f);
    const auto pctText = juce::String (juce::roundToInt (value01 * 100.0f));

    // Value text — large and prominent
    graphics.setColour (juce::Colour (0xfff2f2f2).withAlpha (active ? 0.95f : 0.8f));
    graphics.setFont (getVcrFont (pctH));
    auto textArea = bounds.withTrimmedBottom (bounds.getHeight() * 0.22f);
    drawVcrText (graphics,
                 pctText,
                 textArea.withTrimmedRight (bounds.getWidth() * 0.18f),
                 juce::Justification::centredRight,
                 false);

    // "%" symbol smaller, beside the number
    graphics.setFont (getVcrFont (pctH * 0.45f));
    graphics.setColour (accent.withAlpha (0.6f));
    drawVcrText (graphics,
                 "%",
                 textArea.withTrimmedLeft (bounds.getWidth() * 0.78f),
                 juce::Justification::centredLeft,
                 false);

    // Horizontal bar meter at the bottom
    const auto barH = juce::jmax (4.0f, bounds.getHeight() * 0.08f);
    const auto barY = bounds.getBottom() - bounds.getHeight() * 0.18f;
    const auto barPad = bounds.getWidth() * 0.04f;
    auto barArea = juce::Rectangle<float> (bounds.getX() + barPad, barY,
                                            bounds.getWidth() - barPad * 2.0f, barH);

    // Bar track
    graphics.setColour (juce::Colour (0x18ffffff));
    graphics.fillRoundedRectangle (barArea, barH * 0.4f);

    // Bar fill
    const auto fillWidth = juce::jmax (barH, value01 * barArea.getWidth());
    auto fillRect = barArea.withWidth (fillWidth);
    graphics.setColour (accent.withAlpha (0.7f));
    graphics.fillRoundedRectangle (fillRect, barH * 0.4f);

    // Bright thumb
    if (value01 > 0.01f)
    {
        const auto thumbW = juce::jmax (barH * 1.2f, barArea.getWidth() * 0.03f);
        auto thumbRect = juce::Rectangle<float> (thumbW, barH)
                             .withCentre ({ fillRect.getRight(), barArea.getCentreY() });
        thumbRect = thumbRect.getIntersection (barArea);
        graphics.setColour (accent.withAlpha (0.95f));
        graphics.fillRoundedRectangle (thumbRect, barH * 0.4f);
    }

    // "CHANCE" label below the bar
    const auto labelH = juce::jmax (9.0f, bounds.getHeight() * 0.12f);
    auto labelArea = juce::Rectangle<float> (bounds.getX(), barArea.getBottom() + 2.0f,
                                              bounds.getWidth(), labelH);
    graphics.setColour (juce::Colour (0xfff2f2f2).withAlpha (active ? 0.85f : 0.55f));
    graphics.setFont (getVcrFont (labelH * 0.85f));
    drawVcrText (graphics, "CHANCE", labelArea, juce::Justification::centred, false);
}

// ─────────────────────────────────────────────────────────────────────
// Quantize — minimal inline step-through on panel body
// ─────────────────────────────────────────────────────────────────────
QuantizeVisualisation::QuantizeVisualisation (juce::ComboBox& comboBoxToWatch)
    : comboBox (comboBoxToWatch)
{
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
    comboBox.addListener (this);
}

QuantizeVisualisation::~QuantizeVisualisation()
{
    comboBox.removeListener (this);
}

void QuantizeVisualisation::comboBoxChanged (juce::ComboBox*) { repaint(); }

void QuantizeVisualisation::mouseEnter (const juce::MouseEvent&) { hovered = true; repaint(); }
void QuantizeVisualisation::mouseExit (const juce::MouseEvent&) { hovered = false; repaint(); }

void QuantizeVisualisation::mouseDown (const juce::MouseEvent& event)
{
    const auto isLeftHalf = event.getPosition().x < getWidth() / 2;
    auto currentIndex = comboBox.getSelectedItemIndex();
    const auto numItems = comboBox.getNumItems();

    if (isLeftHalf)
        currentIndex = (currentIndex - 1 + numItems) % numItems;
    else
        currentIndex = (currentIndex + 1) % numItems;

    comboBox.setSelectedItemIndex (currentIndex, juce::sendNotificationSync);
}

void QuantizeVisualisation::paint (juce::Graphics& graphics)
{
    auto bounds = getLocalBounds().toFloat();
    const auto active = hovered;
    const auto accent = active ? screenHover : screenAccent;

    // Value text — centred, large
    const auto textH = juce::jmax (11.0f, bounds.getHeight() * 0.32f);
    const auto quantText = comboBox.getText().toUpperCase();
    auto textArea = bounds.withTrimmedBottom (bounds.getHeight() * 0.22f);
    graphics.setColour (juce::Colour (0xfff2f2f2).withAlpha (active ? 0.95f : 0.8f));
    graphics.setFont (getVcrFont (textH));
    drawVcrText (graphics, quantText, textArea, juce::Justification::centred, false);

    // Small up/down arrows above and below the text
    const auto arrowSize = juce::jmax (4.0f, bounds.getHeight() * 0.06f);
    const auto arrowColour = accent.withAlpha (active ? 0.65f : 0.3f);

    // Up arrow
    {
        const auto ax = bounds.getCentreX();
        const auto ay = textArea.getCentreY() - textH * 0.55f - arrowSize * 0.5f;
        juce::Path arrow;
        arrow.startNewSubPath (ax, ay - arrowSize);
        arrow.lineTo (ax - arrowSize * 1.2f, ay + arrowSize * 0.3f);
        arrow.lineTo (ax + arrowSize * 1.2f, ay + arrowSize * 0.3f);
        arrow.closeSubPath();
        graphics.setColour (arrowColour);
        graphics.fillPath (arrow);
    }

    // Down arrow
    {
        const auto ax = bounds.getCentreX();
        const auto ay = textArea.getCentreY() + textH * 0.55f + arrowSize * 0.5f;
        juce::Path arrow;
        arrow.startNewSubPath (ax, ay + arrowSize);
        arrow.lineTo (ax - arrowSize * 1.2f, ay - arrowSize * 0.3f);
        arrow.lineTo (ax + arrowSize * 1.2f, ay - arrowSize * 0.3f);
        arrow.closeSubPath();
        graphics.setColour (arrowColour);
        graphics.fillPath (arrow);
    }

    // "QUANTIZE" label at bottom
    const auto labelH = juce::jmax (9.0f, bounds.getHeight() * 0.12f);
    auto labelArea = juce::Rectangle<float> (bounds.getX(),
                                              bounds.getBottom() - bounds.getHeight() * 0.16f,
                                              bounds.getWidth(), labelH);
    graphics.setColour (juce::Colour (0xfff2f2f2).withAlpha (active ? 0.85f : 0.55f));
    graphics.setFont (getVcrFont (labelH * 0.85f));
    drawVcrText (graphics, "QUANTIZE", labelArea, juce::Justification::centred, false);

    // Subtle separator line on the left edge
    graphics.setColour (juce::Colour (0x18ffffff));
    graphics.drawLine (bounds.getX(), bounds.getY() + bounds.getHeight() * 0.15f,
                       bounds.getX(), bounds.getBottom() - bounds.getHeight() * 0.15f, 0.75f);
}

// ─────────────────────────────────────────────────────────────────────
// Dropout Button — raised circular trigger button on panel body
// ─────────────────────────────────────────────────────────────────────
DropoutButtonVisualisation::DropoutButtonVisualisation (juce::ToggleButton& buttonToWatch)
    : button (buttonToWatch)
{
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

DropoutButtonVisualisation::~DropoutButtonVisualisation()
{
    stopTimer();
}

void DropoutButtonVisualisation::timerCallback()
{
    if (pulseActive)
    {
        pulsePhase += 0.08f;
        if (pulsePhase >= 1.0f)
        {
            pulsePhase = 0.0f;
            pulseActive = false;
            stopTimer();
        }
        repaint();
    }
}

void DropoutButtonVisualisation::mouseEnter (const juce::MouseEvent&) { hovered = true; repaint(); }
void DropoutButtonVisualisation::mouseExit (const juce::MouseEvent&) { hovered = false; pressed = false; repaint(); }

void DropoutButtonVisualisation::mouseDown (const juce::MouseEvent&)
{
    pressed = true;
    pulseActive = true;
    pulsePhase = 0.0f;
    startTimerHz (30);
    button.setState (juce::Button::buttonDown);
    repaint();
}

void DropoutButtonVisualisation::mouseUp (const juce::MouseEvent&)
{
    pressed = false;
    button.setState (hovered ? juce::Button::buttonOver : juce::Button::buttonNormal);
    repaint();
}

void DropoutButtonVisualisation::paint (juce::Graphics& graphics)
{
    auto bounds = getLocalBounds().toFloat();
    const auto accent = pressed ? screenAccent : (hovered ? screenHover : screenAccent);

    // Button area — square, centred, above the label
    const auto labelH = juce::jmax (9.0f, bounds.getHeight() * 0.12f);
    auto bodyArea = bounds.withTrimmedBottom (bounds.getHeight() * 0.18f);
    const auto btnSize = juce::jmin (bodyArea.getWidth() * 0.75f, bodyArea.getHeight() * 0.7f);
    const auto cx = bodyArea.getCentreX();
    const auto cy = bodyArea.getCentreY();

    // Pulse rings (expand outward on press)
    if (pulseActive)
    {
        constexpr int numRings = 3;
        for (int r = 0; r < numRings; ++r)
        {
            const auto ringPhase = juce::jlimit (0.0f, 1.0f,
                pulsePhase - static_cast<float> (r) * 0.15f);
            if (ringPhase <= 0.0f)
                continue;

            const auto ringRadius = btnSize * 0.5f * (1.0f + ringPhase * 1.2f);
            const auto ringAlpha = (1.0f - ringPhase) * 0.35f;

            graphics.setColour (screenAccent.withAlpha (ringAlpha));
            graphics.drawEllipse (cx - ringRadius, cy - ringRadius,
                                  ringRadius * 2.0f, ringRadius * 2.0f,
                                  juce::jmax (1.0f, 2.0f - ringPhase * 1.5f));
        }
    }

    // Shadow beneath the button
    if (! pressed)
    {
        const auto shadowRadius = btnSize * 0.52f;
        graphics.setColour (juce::Colour (0x20000000));
        graphics.fillEllipse (cx - shadowRadius, cy - shadowRadius + btnSize * 0.04f,
                              shadowRadius * 2.0f, shadowRadius * 2.0f);
    }

    // Outer ring — raised feel
    const auto outerRadius = btnSize * 0.48f;
    {
        juce::ColourGradient ringGrad (juce::Colour (0xff3a3f44), cx, cy - outerRadius,
                                        juce::Colour (0xff22262a), cx, cy + outerRadius, false);
        graphics.setGradientFill (ringGrad);
        graphics.fillEllipse (cx - outerRadius, cy - outerRadius,
                              outerRadius * 2.0f, outerRadius * 2.0f);
    }

    // Inner disc
    const auto innerRadius = outerRadius * 0.78f;
    {
        const auto topCol = pressed ? juce::Colour (0xff1a2e22) : juce::Colour (0xff2a2f34);
        const auto botCol = pressed ? juce::Colour (0xff0e1a14) : juce::Colour (0xff1e2226);
        juce::ColourGradient discGrad (topCol, cx, cy - innerRadius,
                                        botCol, cx, cy + innerRadius, false);
        graphics.setGradientFill (discGrad);
        graphics.fillEllipse (cx - innerRadius, cy - innerRadius,
                              innerRadius * 2.0f, innerRadius * 2.0f);
    }

    // Centre indicator
    const auto dotRadius = innerRadius * 0.25f;
    const auto dotAlpha = pressed ? 0.95f : (hovered ? 0.55f : 0.3f);
    graphics.setColour (accent.withAlpha (dotAlpha));
    graphics.fillEllipse (cx - dotRadius, cy - dotRadius, dotRadius * 2.0f, dotRadius * 2.0f);

    // Highlight rim on the button
    graphics.setColour (juce::Colour (0x12ffffff));
    graphics.drawEllipse (cx - outerRadius + 0.5f, cy - outerRadius + 0.5f,
                          (outerRadius - 0.5f) * 2.0f, (outerRadius - 0.5f) * 2.0f, 1.0f);

    // "TRIGGER" label at bottom
    auto labelArea = juce::Rectangle<float> (bounds.getX(),
                                              bounds.getBottom() - bounds.getHeight() * 0.16f,
                                              bounds.getWidth(), labelH);
    graphics.setColour (juce::Colour (0xfff2f2f2).withAlpha (hovered ? 0.85f : 0.55f));
    graphics.setFont (getVcrFont (labelH * 0.85f));
    drawVcrText (graphics, "TRIGGER", labelArea, juce::Justification::centred, false);

    // Subtle separator line on the left edge
    graphics.setColour (juce::Colour (0x18ffffff));
    graphics.drawLine (bounds.getX(), bounds.getY() + bounds.getHeight() * 0.15f,
                       bounds.getX(), bounds.getBottom() - bounds.getHeight() * 0.15f, 0.75f);
}

} // namespace BA::PitchDropout::Ui
