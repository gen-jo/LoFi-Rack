#include "ScopeView.h"

namespace LofiRack::UI
{
namespace
{
struct ScreenStyle
{
    juce::Colour background;
    juce::Colour innerRing;
    float innerRingWidth;
    juce::Colour outerRing;
    float outerRingWidth;
};

ScreenStyle screenStyle (ModuleId id)
{
    switch (id)
    {
        case ModuleId::playtime: return { juce::Colour (0xff0c0c0d), juce::Colour (0xff3a3b40), 3.0f, juce::Colour (0xff111111), 1.0f };
        case ModuleId::fluxMachine: return { juce::Colour (0xff231c22), juce::Colour (0xff4e6f82), 4.0f, juce::Colour (0xff2a3f4d), 1.0f };
        case ModuleId::tapestop: return { juce::Colour (0xff2b2c27), juce::Colour (0xffe3e4ea), 4.0f, juce::Colour (0xff6f7077), 2.0f };
        case ModuleId::pitchDropout: return { juce::Colour (0xff121713), juce::Colour (0xff6a7180), 3.0f, juce::Colour (0xff23272f), 2.0f };
        case ModuleId::drifter: return { juce::Colour (0xff23262f), juce::Colour (0xffb8c3cb), 4.0f, juce::Colour (0xff6b7781), 1.0f };
    }

    return {};
}
} // namespace

ScopeView::ScopeView (ModuleId moduleId,
                      const ScopeHistory* historyToUse,
                      const BA::PitchDropout::PitchDropoutVisualisationData* pitchDropoutToUse)
    : id (moduleId),
      history (historyToUse),
      pitchDropout (pitchDropoutToUse)
{
    setInterceptsMouseClicks (false, false);
}

void ScopeView::setPoweredOn (bool on)
{
    if (poweredOn != on)
    {
        poweredOn = on;
        repaint();
    }
}

void ScopeView::refresh()
{
    if (! poweredOn)
        return;

    if (pitchDropout != nullptr)
    {
        pitchDropoutSnapshot = pitchDropout->snapshot();
        repaint();
        return;
    }

    if (history == nullptr)
        return;

    for (auto signal = 0; signal < ScopeHistory::maxSignals; ++signal)
    {
        auto& trace = traces[static_cast<size_t> (signal)];
        trace.valid = history->read (signal, trace.minima, trace.maxima);

        if (! trace.valid)
            continue;

        const auto low = *std::min_element (trace.minima.begin(), trace.minima.end());
        const auto high = *std::max_element (trace.maxima.begin(), trace.maxima.end());

        // Auto range: follows growth at once, shrinks slowly.
        trace.low = low < trace.low ? low : trace.low + (low - trace.low) * 0.05f;
        trace.high = high > trace.high ? high : trace.high + (high - trace.high) * 0.05f;
    }

    repaint();
}

juce::Rectangle<float> ScopeView::getScreenArea() const
{
    return getLocalBounds().toFloat().reduced (static_cast<float> (ringSize));
}

void ScopeView::drawRings (juce::Graphics& g, juce::Rectangle<float> screen) const
{
    const auto style = screenStyle (id);
    const auto outer = screen.expanded (style.innerRingWidth + style.outerRingWidth);
    g.setColour (style.outerRing);
    g.fillRoundedRectangle (outer, 10.0f + style.innerRingWidth + style.outerRingWidth);
    g.setColour (style.innerRing);
    g.fillRoundedRectangle (screen.expanded (style.innerRingWidth), 10.0f + style.innerRingWidth);
    g.setColour (style.background);
    g.fillRoundedRectangle (screen, 10.0f);
}

void ScopeView::drawTrace (juce::Graphics& g,
                           juce::Rectangle<float> screen,
                           const Trace& trace,
                           float top,
                           float bottom,
                           juce::Colour colour,
                           float width) const
{
    if (! trace.valid)
        return;

    const auto span = trace.high - trace.low;
    const auto flat = span < 1.0e-4f;
    const auto toY = [&] (float v)
    {
        if (flat)
            return screen.getY() + screen.getHeight() * (top + bottom) * 0.5f;

        const auto proportion = (v - trace.low) / span;
        return screen.getY() + screen.getHeight() * (bottom - proportion * (bottom - top));
    };

    juce::Path path;
    const auto count = static_cast<int> (trace.minima.size());

    for (auto i = 0; i < count; ++i)
    {
        const auto x = screen.getX() + screen.getWidth() * static_cast<float> (i) / static_cast<float> (count - 1);
        // Zig-zag between window minimum and maximum: a line for slow signals, a band for fast ones.
        const auto v = (i % 2 == 0) ? trace.maxima[static_cast<size_t> (i)] : trace.minima[static_cast<size_t> (i)];
        const auto y = toY (v);

        if (i == 0)
            path.startNewSubPath (x, y);
        else
            path.lineTo (x, y);
    }

    g.setColour (colour);
    g.strokePath (path, juce::PathStrokeType (width, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

void ScopeView::drawPitchDropout (juce::Graphics& g, juce::Rectangle<float> screen) const
{
    g.setColour (juce::Colour (0xff26331f));

    for (auto x = screen.getX(); x < screen.getRight(); x += 3.0f)
        g.drawVerticalLine (juce::roundToInt (x), screen.getY(), screen.getBottom());

    for (auto y = screen.getY(); y < screen.getBottom(); y += 3.0f)
        g.drawHorizontalLine (juce::roundToInt (y), screen.getX(), screen.getRight());

    if (! poweredOn)
        return;

    const auto& data = pitchDropoutSnapshot;
    const auto count = juce::jlimit (2, BA::PitchDropout::PitchDropoutVisualisationData::historySize, data.numSamples);
    const auto first = BA::PitchDropout::PitchDropoutVisualisationData::historySize - count;
    g.setColour (juce::Colour (0xffd8e8b8));

    for (auto i = 0; i < count; i += 4)
    {
        const auto depth = juce::jlimit (0.0f, 1.0f, juce::jmax (data.left[static_cast<size_t> (first + i)], data.right[static_cast<size_t> (first + i)]));
        const auto x = screen.getX() + screen.getWidth() * static_cast<float> (i) / static_cast<float> (count - 1);
        const auto y = screen.getY() + screen.getHeight() * (0.3f + 0.55f * depth);
        g.fillEllipse (x - 1.0f, y - 1.0f, 2.0f, 2.0f);
    }
}

void ScopeView::drawGlare (juce::Graphics& g, juce::Rectangle<float> screen) const
{
    g.setColour (juce::Colour (0x10ffffff));
    juce::Path glare;
    glare.addTriangle (screen.getX(), screen.getY(), screen.getX() + screen.getWidth() * 0.22f, screen.getY(), screen.getX(), screen.getY() + screen.getHeight() * 0.55f);
    glare.addTriangle (screen.getRight(), screen.getY() + screen.getHeight() * 0.55f, screen.getRight(), screen.getBottom(), screen.getX() + screen.getWidth() * 0.8f, screen.getBottom());
    g.fillPath (glare);
}

void ScopeView::paint (juce::Graphics& g)
{
    const auto screen = getScreenArea();
    drawRings (g, screen);

    {
        juce::Graphics::ScopedSaveState state (g);
        juce::Path clip;
        clip.addRoundedRectangle (screen, 10.0f);
        g.reduceClipRegion (clip);

        if (id == ModuleId::pitchDropout)
        {
            drawPitchDropout (g, screen);
        }
        else if (poweredOn)
        {
            const auto& a = traces[0];
            const auto& b = traces[1];

            switch (id)
            {
                case ModuleId::playtime:
                    drawTrace (g, screen, a, 0.12f, 0.45f, juce::Colour (0xff4a90d0), 2.0f);
                    drawTrace (g, screen, b, 0.52f, 0.88f, juce::Colour (0xff6fd3b0), 2.0f);
                    break;
                case ModuleId::fluxMachine:
                    drawTrace (g, screen, a, 0.25f, 0.75f, juce::Colour (0xffe0506a), 2.0f);
                    drawTrace (g, screen, b, 0.3f, 0.8f, juce::Colour (0xfff39a4a), 2.0f);
                    break;
                case ModuleId::tapestop:
                    drawTrace (g, screen, a, 0.2f, 0.8f, juce::Colour (0xffd8322a), 1.75f);
                    break;
                case ModuleId::drifter:
                    drawTrace (g, screen, a, 0.25f, 0.65f, juce::Colour (0xffe8873a), 1.75f);
                    drawTrace (g, screen, b, 0.3f, 0.7f, juce::Colour (0xfff5c242), 1.75f);
                    break;
                case ModuleId::pitchDropout:
                    break;
            }
        }

        if (! poweredOn)
        {
            g.setColour (juce::Colour (0x30ffffff));
            g.fillRect (screen.getX(), screen.getCentreY() - 0.75f, screen.getWidth(), 1.5f);
        }

        drawGlare (g, screen);
    }
}
} // namespace LofiRack::UI
