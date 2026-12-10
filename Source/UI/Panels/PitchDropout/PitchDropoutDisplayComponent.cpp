#include "PitchDropoutDisplayComponent.h"

#include "PitchDropoutLookAndFeel.h"
#include "../../../DSP/PitchDropout/PitchDropoutParameters.h"

// LoFi Rack: binary data comes from the panel wrapper (<Panel>Panel.cpp).

namespace BA::PitchDropout
{

VisualisationDisplayComponent::VisualisationDisplayComponent (
    juce::AudioProcessorValueTreeState& valueTreeState,
    const juce::String& idPrefix,
    const PitchDropoutVisualisationData& visualisationDataToUse)
    : visualisationData (visualisationDataToUse)
{
    setInterceptsMouseClicks (false, false);
    setOpaque (true);

    tapeBackground = Ui::createDrawable (BinaryData::Tape_Background_svg, BinaryData::Tape_Background_svgSize);
    pitchDropoutLogo = Ui::createDrawable (BinaryData::PD_Logo_svg, BinaryData::PD_Logo_svgSize);
    displayGlass = juce::ImageCache::getFromMemory (BinaryData::Figma_Display_Glass_png,
                                                    BinaryData::Figma_Display_Glass_pngSize);

    muffleParam = valueTreeState.getRawParameterValue (idPrefix + Parameters::Ids::muffle);
    noiseParam  = valueTreeState.getRawParameterValue (idPrefix + Parameters::Ids::noiseAmount);
    warbleParam = valueTreeState.getRawParameterValue (idPrefix + Parameters::Ids::warble);
    widthParam  = valueTreeState.getRawParameterValue (idPrefix + Parameters::Ids::width);

    startTimerHz (30);
}

VisualisationDisplayComponent::~VisualisationDisplayComponent() = default;

void VisualisationDisplayComponent::setBackgroundSnapshot (juce::Image snapshot)
{
    backgroundSnapshot = std::move (snapshot);
    repaint();
}

//==============================================================================
// Timer — animation state feeding the dot-matrix display
//==============================================================================

void VisualisationDisplayComponent::timerCallback()
{
    const auto snapshot = visualisationData.snapshot();
    const auto levels = visualisationData.levels();

    // Smooth levels (one-pole lowpass)
    constexpr float smoothing = 0.85f;
    smoothedLeftLevel  = smoothedLeftLevel  * smoothing + levels[0] * (1.0f - smoothing);
    smoothedRightLevel = smoothedRightLevel * smoothing + levels[1] * (1.0f - smoothing);

    // Smooth parameter reads (0-100 range, normalize to 0-1)
    // Blend: subtle idle hint (15%) when armed + full intensity scaled by dropout activity
    constexpr float paramSmoothing = 0.88f;
    constexpr float idleHint = 0.20f;
    const auto rawMuffle = muffleParam != nullptr ? muffleParam->load (std::memory_order_relaxed) / 100.0f : 0.0f;
    const auto rawNoise  = noiseParam  != nullptr ? noiseParam->load (std::memory_order_relaxed) / 100.0f : 0.0f;
    const auto activity = juce::jlimit (0.0f, 1.0f, (smoothedLeftLevel + smoothedRightLevel) * 2.0f);
    effectActivity = effectActivity * paramSmoothing + activity * (1.0f - paramSmoothing);
    constexpr float maxIntensity = 0.90f;
    const auto effectScale = juce::jmin (maxIntensity, idleHint + (1.0f - idleHint) * effectActivity);
    smoothedMuffle = smoothedMuffle * paramSmoothing + (rawMuffle * effectScale) * (1.0f - paramSmoothing);
    smoothedNoise  = smoothedNoise  * paramSmoothing + (rawNoise  * effectScale) * (1.0f - paramSmoothing);

    // Warble directly controls visual wobble amplitude (always on, not dropout-gated)
    const auto rawWarble = warbleParam != nullptr ? warbleParam->load (std::memory_order_relaxed) / 100.0f : 0.0f;
    smoothedWarble = smoothedWarble * paramSmoothing + rawWarble * (1.0f - paramSmoothing);

    const auto rawWidth = widthParam != nullptr ? widthParam->load (std::memory_order_relaxed) / 100.0f : 0.0f;
    smoothedWidth = smoothedWidth * paramSmoothing + rawWidth * (1.0f - paramSmoothing);

    // Ease the reels up to speed when playback starts and let their inertia
    // carry them to a smooth stop for stop/pause transitions.
    const auto nowMs = juce::Time::getMillisecondCounterHiRes();
    const auto deltaSeconds = lastReelUpdateTimeMs > 0.0
                                  ? juce::jlimit (0.0f,
                                                 0.1f,
                                                 static_cast<float> ((nowMs - lastReelUpdateTimeMs) * 0.001))
                                  : (1.0f / 30.0f);
    lastReelUpdateTimeMs = nowMs;

    leftReelMotion.update (deltaSeconds, smoothedLeftLevel);
    rightReelMotion.update (deltaSeconds, smoothedRightLevel);

    // Advance wobble LFO (~2 Hz at 30 fps)
    wobblePhase += 0.42f;

    // Advance scanline drift
    scanlinePhase += 0.3f;

    // Detect dropout intensity from envelope data
    float maxDropout = 0.0f;
    for (int i = 0; i < snapshot.numSamples; i += 8)
    {
        const auto dropL = Visualisation::shapeDropoutDepth (snapshot.left[static_cast<std::size_t> (i)]);
        const auto dropR = Visualisation::shapeDropoutDepth (snapshot.right[static_cast<std::size_t> (i)]);
        maxDropout = juce::jmax (maxDropout, dropL, dropR);
    }

    constexpr float glitchSmoothing = 0.7f;
    glitchIntensity = glitchIntensity * glitchSmoothing + maxDropout * (1.0f - glitchSmoothing);
    glitchOffset = (rng.nextFloat() - 0.5f) * 2.0f * glitchIntensity;

    visualSampleCount = juce::jlimit (2, static_cast<int> (visualLeftSamples.size()), snapshot.numSamples);
    auto strongestTraceMovement = 0.0f;
    for (auto i = 0; i < visualSampleCount; ++i)
    {
        const auto leftDepth = juce::jlimit (0.0f, 1.0f, snapshot.left[static_cast<std::size_t> (i)]);
        const auto rightDepth = juce::jlimit (0.0f, 1.0f, snapshot.right[static_cast<std::size_t> (i)]);

        visualLeftSamples[static_cast<std::size_t> (i)] = leftDepth;
        visualRightSamples[static_cast<std::size_t> (i)] = rightDepth;
        strongestTraceMovement = juce::jmax (strongestTraceMovement, leftDepth, rightDepth);
    }

    traceIntensity = traceIntensity * 0.84f + juce::jmax (effectActivity, strongestTraceMovement) * 0.16f;

    auto area = getLocalBounds().toFloat().reduced (1.0f);
    matrixArea = area;
    constexpr float matrixHorizontalInset = 0.125f;
    matrixArea.removeFromLeft (area.getWidth() * matrixHorizontalInset);
    matrixArea.removeFromRight (area.getWidth() * matrixHorizontalInset);
    matrixArea.removeFromTop (area.getHeight() * 0.235f);
    matrixArea.removeFromBottom (area.getHeight() * 0.205f);

    repaint();
}

//==============================================================================
// Paint — layered tape-inspired rendering
//==============================================================================

void VisualisationDisplayComponent::paint (juce::Graphics& graphics)
{
    auto area = getLocalBounds().toFloat();

    if (backgroundSnapshot.isValid())
        graphics.drawImage (backgroundSnapshot, area, juce::RectanglePlacement::stretchToFit);
    else
        graphics.fillAll (juce::Colour (0xff536879));

    // Modulate muffle/noise visuals with the warble LFO for cohesion
    auto effectiveMuffle = smoothedMuffle;
    auto effectiveNoise = smoothedNoise;

    if (smoothedWarble > 0.01f && (smoothedMuffle > 0.01f || smoothedNoise > 0.01f))
    {
        const auto lfo = std::sin (wobblePhase);
        const auto modDepth = smoothedWarble * 0.15f;
        effectiveMuffle *= 1.0f + lfo * modDepth;
        effectiveNoise *= 1.0f + lfo * modDepth;
    }

    // Store for use by drawing helpers this frame
    paintMuffle = effectiveMuffle;
    paintNoise = effectiveNoise;

    juce::Path bodyClip;
    bodyClip.addRoundedRectangle (area, area.getHeight() * (14.0f / 182.0f));

    {
        juce::Graphics::ScopedSaveState savedState (graphics);
        graphics.reduceClipRegion (bodyClip);

        graphics.setColour (juce::Colour (0xff1f1c1a));
        graphics.fillRect (area);

        if (tapeBackground != nullptr)
            tapeBackground->drawWithin (graphics, area, juce::RectanglePlacement::stretchToFit, 1.0f);

        const auto currentMatrixArea = matrixArea.isEmpty()
                                           ? area.reduced (area.getWidth() * 0.125f,
                                                           area.getHeight() * 0.22f)
                                           : matrixArea;
        drawMatrixDisplay (graphics, currentMatrixArea);

        const auto spoolRadius = area.getHeight() * 0.75f;
        const auto spoolCentreY = area.getCentreY() + area.getHeight() * 0.04f;
        const auto leftSpoolCentre = juce::Point<float> (area.getX() - spoolRadius * 0.35f, spoolCentreY);
        const auto rightSpoolCentre = juce::Point<float> (area.getRight() + spoolRadius * 0.35f, spoolCentreY);
        drawSpoolArc (graphics,
                      leftSpoolCentre,
                      spoolRadius,
                      leftReelMotion.angle(),
                      juce::Colour (0xff9fb4b8),
                      smoothedLeftLevel);
        drawSpoolArc (graphics,
                      rightSpoolCentre,
                      spoolRadius,
                      rightReelMotion.angle(),
                      juce::Colour (0xff8d9d69),
                      smoothedRightLevel);

        const auto activeVisuals = effectActivity > 0.01f || glitchIntensity > 0.01f;

        drawScanlines (graphics, area);

        if (activeVisuals)
        {
            drawMuffleVignette (graphics, area);
            drawGlitchBands (graphics, area);
            drawFilmGrain (graphics, area);
        }
    }

    if (displayGlass.isValid())
    {
        auto glassArea = getLocalBounds().toFloat();
        glassArea.setY (glassArea.getY() + glassArea.getHeight() * (1.0f / 182.0f));
        glassArea.setHeight (glassArea.getHeight() * (180.0f / 182.0f));
        graphics.drawImage (displayGlass, glassArea, juce::RectanglePlacement::stretchToFit);
    }

    drawTitleText (graphics, getLocalBounds().toFloat());
}

//==============================================================================
// Drawing helpers
//==============================================================================

void VisualisationDisplayComponent::drawTitleText (juce::Graphics& g, juce::Rectangle<float> area)
{
    constexpr float referenceWidth = 530.062f;
    constexpr float referenceHeight = 182.156f;
    const auto scaleX = area.getWidth() / referenceWidth;
    const auto scaleY = area.getHeight() / referenceHeight;
    const auto logoArea = juce::Rectangle<float> (area.getX() + 181.0f * scaleX,
                                                  area.getY() + 20.0f * scaleY,
                                                  160.0f * scaleX,
                                                  19.0f * scaleY);

    if (pitchDropoutLogo != nullptr)
        pitchDropoutLogo->drawWithin (g, logoArea, juce::RectanglePlacement::stretchToFit, 1.0f);
}

void VisualisationDisplayComponent::drawMatrixDisplay (juce::Graphics& g, juce::Rectangle<float> area)
{
    if (area.getWidth() <= 2.0f || area.getHeight() <= 2.0f)
        return;

    constexpr int rows = 31;
    const auto pitchY = area.getHeight() / static_cast<float> (rows);
    const auto columns = juce::jlimit (72, 110, juce::roundToInt (area.getWidth() / (pitchY * 1.28f)));
    const auto pitchX = area.getWidth() / static_cast<float> (columns);
    const auto cellW = juce::jmax (1.0f, pitchX * 0.60f);
    const auto cellH = juce::jmax (1.0f, pitchY * 0.64f);
    const auto xInset = (pitchX - cellW) * 0.5f;
    const auto yInset = (pitchY - cellH) * 0.5f;

    juce::ColourGradient matrixBackground (juce::Colour (0xff08100e),
                                            area.getCentreX(),
                                            area.getY(),
                                            juce::Colour (0xff030706),
                                            area.getCentreX(),
                                            area.getBottom(),
                                            false);
    g.setGradientFill (matrixBackground);
    g.fillRect (area);

    for (auto row = 0; row < rows; ++row)
    {
        const auto rowShade = 1.0f - static_cast<float> (row) / static_cast<float> (rows);
        const auto alpha = 0.28f + rowShade * 0.16f;
        g.setColour (juce::Colour (0xff88a58b).withAlpha (alpha));

        for (auto column = 0; column < columns; ++column)
        {
            const auto x = area.getX() + static_cast<float> (column) * pitchX + xInset;
            const auto y = area.getY() + static_cast<float> (row) * pitchY + yInset;
            g.fillRect (x, y, cellW, cellH);
        }
    }

    drawTraceGlow (g, area, columns, rows, pitchX, pitchY);

    g.setColour (juce::Colour (0x24000000));
    for (auto y = area.getY(); y < area.getBottom(); y += pitchY)
        g.drawHorizontalLine (juce::roundToInt (y), area.getX(), area.getRight());

}

void VisualisationDisplayComponent::drawTraceGlow (juce::Graphics& g,
                                                    juce::Rectangle<float> area,
                                                    int columns,
                                                    int rows,
                                                    float cellPitchX,
                                                    float cellPitchY)
{
    if (columns <= 0 || rows <= 0)
        return;

    const auto widthSeparation = smoothedWidth * 2.8f;

    if (widthSeparation < 0.12f)
    {
        drawTraceChannel (g, area, columns, rows, cellPitchX, cellPitchY, visualLeftSamples, 0.0f, 1.0f);
        return;
    }

    drawTraceChannel (g, area, columns, rows, cellPitchX, cellPitchY, visualLeftSamples, -widthSeparation * 0.5f, 0.88f);
    drawTraceChannel (g, area, columns, rows, cellPitchX, cellPitchY, visualRightSamples, widthSeparation * 0.5f, 0.88f);
}

void VisualisationDisplayComponent::drawTraceChannel (juce::Graphics& g,
                                                       juce::Rectangle<float> area,
                                                       int columns,
                                                       int rows,
                                                       float cellPitchX,
                                                       float cellPitchY,
                                                       const std::array<float, PitchDropoutVisualisationData::historySize>& samples,
                                                       float rowOffset,
                                                       float alphaScale)
{
    const auto sampleCount = juce::jmax (2, visualSampleCount);
    const auto cellW = juce::jmax (1.0f, cellPitchX * 0.74f);
    const auto cellH = juce::jmax (1.0f, cellPitchY * 0.84f);
    const auto brightness = juce::jlimit (0.84f, 1.0f, 0.94f + traceIntensity * 0.10f - paintMuffle * 0.10f);
    const auto traceAlpha = juce::jmap (juce::jlimit (0.0f, 1.0f, traceIntensity), 0.55f, 1.0f);
    const auto coreColour = juce::Colour (0xfffbffd0);
    const auto glowColour = juce::Colour (0xffbfe59a);

    for (auto column = 0; column < columns; ++column)
    {
        const auto sampleIndex = juce::jlimit (0,
                                               sampleCount - 1,
                                               juce::roundToInt (juce::jmap (static_cast<float> (column),
                                                                             0.0f,
                                                                             static_cast<float> (columns - 1),
                                                                             0.0f,
                                                                             static_cast<float> (sampleCount - 1))));

        const auto dropoutDepth = samples[static_cast<std::size_t> (sampleIndex)];
        const auto parameterWarble = std::sin (wobblePhase + static_cast<float> (column) * 0.035f)
                                    * smoothedWarble * 0.28f;
        const auto lineRow = Visualisation::traceRowForDepth (dropoutDepth,
                                                              rows,
                                                              rowOffset,
                                                              parameterWarble,
                                                              glitchOffset * 0.8f);
        const auto centreY = area.getY() + lineRow * cellPitchY;
        const auto x = area.getX() + static_cast<float> (column) * cellPitchX + (cellPitchX - cellW) * 0.5f;

        for (auto offset = -1; offset <= 1; ++offset)
        {
            const auto alpha = (offset == 0 ? 1.0f : 0.22f)
                             * brightness * alphaScale * traceAlpha;
            const auto y = centreY + static_cast<float> (offset) * cellPitchY - cellH * 0.5f;
            g.setColour ((offset == 0 ? coreColour : glowColour)
                             .withAlpha (juce::jlimit (0.0f, 1.0f, alpha)));
            g.fillRect (x, y, cellW, cellH);
        }
    }
}

void VisualisationDisplayComponent::drawScanlines (juce::Graphics& g, juce::Rectangle<float> area)
{
    // Noise makes scanlines brighter and jittery
    const auto baseAlpha = 0x05;
    const auto noiseAlpha = static_cast<juce::uint8> (baseAlpha + static_cast<int> (paintNoise * 28.0f));
    g.setColour (juce::Colour::fromRGBA (255, 255, 255, noiseAlpha));

    const auto spacing = 4.0f;
    const auto jitter = paintNoise * 3.0f;

    for (auto y = std::fmod (scanlinePhase, spacing); y < area.getHeight(); y += spacing)
    {
        const auto xShift = jitter > 0.01f ? (rng.nextFloat() - 0.5f) * jitter : 0.0f;
        g.drawHorizontalLine (static_cast<int> (area.getY() + y),
                               area.getX() + xShift,
                               area.getRight() + xShift);
    }
}

void VisualisationDisplayComponent::drawSpoolArc (juce::Graphics& g,
                                                   juce::Point<float> centre,
                                                   float radius,
                                                   float angle,
                                                   juce::Colour tint,
                                                   float level)
{
    // Outer rim — large circle, mostly clipped off-screen
    g.setColour (juce::Colour (0xff1a1a1a));
    g.fillEllipse (centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f);

    // Rim highlight arc
    g.setColour (juce::Colour (0x12ffffff));
    g.drawEllipse (centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f, 1.5f);

    // Tape ring — annular band, opacity responds to activity level
    const auto tapeInner = radius * 0.55f;
    const auto tapeOuter = radius * 0.88f;
    g.setColour (tint.withAlpha (0.03f + level * 0.08f));
    juce::Path tapeRing;
    tapeRing.addEllipse (centre.x - tapeOuter, centre.y - tapeOuter, tapeOuter * 2.0f, tapeOuter * 2.0f);
    tapeRing.setUsingNonZeroWinding (false);
    tapeRing.addEllipse (centre.x - tapeInner, centre.y - tapeInner, tapeInner * 2.0f, tapeInner * 2.0f);
    g.fillPath (tapeRing);

    // Inner hub hint
    const auto hubRadius = radius * 0.35f;
    g.setColour (juce::Colour (0xff161616));
    g.fillEllipse (centre.x - hubRadius, centre.y - hubRadius, hubRadius * 2.0f, hubRadius * 2.0f);
    g.setColour (juce::Colour (0x0effffff));
    g.drawEllipse (centre.x - hubRadius, centre.y - hubRadius, hubRadius * 2.0f, hubRadius * 2.0f, 1.0f);

    // Spokes — three matching blades rotating at 120-degree intervals.
    for (int spoke = 0; spoke < 3; ++spoke)
    {
        const auto spokeAngle = angle + static_cast<float> (spoke) * (juce::MathConstants<float>::twoPi / 3.0f);
        const auto cosA = std::cos (spokeAngle);
        const auto sinA = std::sin (spokeAngle);

        const auto outerRadius = radius * 0.86f;
        g.setColour (tint.withAlpha (0.46f));
        g.drawLine (centre.x + hubRadius * 0.42f * cosA,
                    centre.y + hubRadius * 0.42f * sinA,
                    centre.x + outerRadius * cosA,
                    centre.y + outerRadius * sinA,
                    2.4f);
    }

    // Concentric guide rings — subtle mechanical detail
    for (float ringFrac : { 0.65f, 0.78f })
    {
        const auto ringR = radius * ringFrac;
        g.setColour (tint.withAlpha (0.04f));
        g.drawEllipse (centre.x - ringR, centre.y - ringR, ringR * 2.0f, ringR * 2.0f, 0.5f);
    }
}

void VisualisationDisplayComponent::drawMuffleVignette (juce::Graphics& g, juce::Rectangle<float> area)
{
    if (paintMuffle < 0.01f)
        return;

    // Warm-tinted radial vignette that closes in as muffle increases
    const auto vignetteAlpha = paintMuffle * 0.45f;
    const auto warmColour = juce::Colour (0xff1a1008);

    // Four edge gradients converging inward — creates rounded vignette
    const auto inset = area.getWidth() * (0.35f - paintMuffle * 0.25f);

    // Top
    juce::ColourGradient topVig (warmColour.withAlpha (vignetteAlpha), area.getCentreX(), area.getY(),
                                  warmColour.withAlpha (0.0f), area.getCentreX(), area.getY() + inset, false);
    g.setGradientFill (topVig);
    g.fillRect (area.getX(), area.getY(), area.getWidth(), inset);

    // Bottom
    juce::ColourGradient bottomVig (warmColour.withAlpha (vignetteAlpha), area.getCentreX(), area.getBottom(),
                                     warmColour.withAlpha (0.0f), area.getCentreX(), area.getBottom() - inset, false);
    g.setGradientFill (bottomVig);
    g.fillRect (area.getX(), area.getBottom() - inset, area.getWidth(), inset);

    // Left
    juce::ColourGradient leftVig (warmColour.withAlpha (vignetteAlpha), area.getX(), area.getCentreY(),
                                   warmColour.withAlpha (0.0f), area.getX() + inset, area.getCentreY(), false);
    g.setGradientFill (leftVig);
    g.fillRect (area.getX(), area.getY(), inset, area.getHeight());

    // Right
    juce::ColourGradient rightVig (warmColour.withAlpha (vignetteAlpha), area.getRight(), area.getCentreY(),
                                    warmColour.withAlpha (0.0f), area.getRight() - inset, area.getCentreY(), false);
    g.setGradientFill (rightVig);
    g.fillRect (area.getRight() - inset, area.getY(), inset, area.getHeight());

    // Corner reinforcement — warm overlay in the corners at high muffle
    if (paintMuffle > 0.3f)
    {
        const auto cornerAlpha = (paintMuffle - 0.3f) * 0.3f;
        g.setColour (warmColour.withAlpha (cornerAlpha));
        const auto cornerSize = area.getHeight() * 0.3f;

        juce::ColourGradient cornerGrad (warmColour.withAlpha (cornerAlpha), area.getX(), area.getY(),
                                          warmColour.withAlpha (0.0f), area.getX() + cornerSize, area.getY() + cornerSize, true);
        g.setGradientFill (cornerGrad);
        g.fillRect (area.getX(), area.getY(), cornerSize, cornerSize);

        cornerGrad = juce::ColourGradient (warmColour.withAlpha (cornerAlpha), area.getRight(), area.getY(),
                                            warmColour.withAlpha (0.0f), area.getRight() - cornerSize, area.getY() + cornerSize, true);
        g.setGradientFill (cornerGrad);
        g.fillRect (area.getRight() - cornerSize, area.getY(), cornerSize, cornerSize);

        cornerGrad = juce::ColourGradient (warmColour.withAlpha (cornerAlpha), area.getX(), area.getBottom(),
                                            warmColour.withAlpha (0.0f), area.getX() + cornerSize, area.getBottom() - cornerSize, true);
        g.setGradientFill (cornerGrad);
        g.fillRect (area.getX(), area.getBottom() - cornerSize, cornerSize, cornerSize);

        cornerGrad = juce::ColourGradient (warmColour.withAlpha (cornerAlpha), area.getRight(), area.getBottom(),
                                            warmColour.withAlpha (0.0f), area.getRight() - cornerSize, area.getBottom() - cornerSize, true);
        g.setGradientFill (cornerGrad);
        g.fillRect (area.getRight() - cornerSize, area.getBottom() - cornerSize, cornerSize, cornerSize);
    }
}

void VisualisationDisplayComponent::drawGlitchBands (juce::Graphics& g, juce::Rectangle<float> area)
{
    if (glitchIntensity < 0.05f)
        return;

    const auto bandY = rng.nextFloat() * area.getHeight();
    const auto bandH = 3.0f + glitchIntensity * 10.0f;
    const auto shift = glitchOffset * area.getWidth() * 0.03f;

    g.setColour (juce::Colour (0xff9fb4b8).withAlpha (glitchIntensity * 0.12f));
    g.fillRect (area.getX() + shift, area.getY() + bandY, area.getWidth(), bandH);

    g.setColour (juce::Colour (0xff8d9d69).withAlpha (glitchIntensity * 0.08f));
    g.fillRect (area.getX() - shift, area.getY() + bandY + bandH, area.getWidth(), bandH * 0.5f);
}

void VisualisationDisplayComponent::drawFilmGrain (juce::Graphics& g, juce::Rectangle<float> area)
{
    // Base grain count + noise-driven static particles
    const auto baseCount = 50;
    const auto noiseExtra = static_cast<int> (paintNoise * 350.0f);
    const auto totalCount = baseCount + noiseExtra;

    // Noise increases brightness range of particles
    const auto maxBrightness = static_cast<int> (16 + paintNoise * 80.0f);

    for (int i = 0; i < totalCount; ++i)
    {
        const auto px = rng.nextFloat() * area.getWidth();
        const auto py = rng.nextFloat() * area.getHeight();
        const auto brightness = static_cast<juce::uint8> (rng.nextInt ({ 5, maxBrightness }));

        // At high noise levels, some particles are larger (2x2 or 3x1 blocks)
        if (paintNoise > 0.3f && rng.nextFloat() < paintNoise * 0.4f)
        {
            const auto blockW = rng.nextBool() ? 2.0f : 3.0f;
            const auto blockH = rng.nextBool() ? 1.0f : 2.0f;
            g.setColour (juce::Colour::fromRGBA (255, 255, 255, brightness));
            g.fillRect (area.getX() + px, area.getY() + py, blockW, blockH);
        }
        else
        {
            g.setColour (juce::Colour::fromRGBA (255, 255, 255, brightness));
            g.fillRect (area.getX() + px, area.getY() + py, 1.0f, 1.0f);
        }
    }

    // Heavy noise adds horizontal interference lines
    if (paintNoise > 0.4f)
    {
        const auto lineCount = static_cast<int> ((paintNoise - 0.4f) * 8.0f);
        for (int i = 0; i < lineCount; ++i)
        {
            const auto ly = rng.nextFloat() * area.getHeight();
            const auto lx = rng.nextFloat() * area.getWidth() * 0.3f;
            const auto lw = rng.nextFloat() * area.getWidth() * 0.4f;
            const auto la = static_cast<juce::uint8> (rng.nextInt ({ 8, 30 }));
            g.setColour (juce::Colour::fromRGBA (255, 255, 255, la));
            g.fillRect (area.getX() + lx, area.getY() + ly, lw, 1.0f);
        }
    }
}

} // namespace BA::PitchDropout
