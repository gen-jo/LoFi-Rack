#include "ModuleCard.h"

#include "Theme.h"

#include <yum_ThreadSafeSlider/yum_ThreadSafeSlider.h>

namespace LofiRack::UI
{
namespace
{
using Gesture = ParamWidget::Gesture;
using juce::Colour;
using juce::Graphics;
using juce::Path;
using juce::PathStrokeType;
using juce::Point;
using juce::Rectangle;

constexpr auto a0 = Theme::knobStart;
constexpr auto sweep = Theme::knobSweep;

PathStrokeType stroke (float width, bool round = false)
{
    return PathStrokeType (width, PathStrokeType::curved, round ? PathStrokeType::rounded : PathStrokeType::butt);
}

/** Maps a mockup SVG view box (w x h) centred into area. */
struct ViewBox
{
    ViewBox (Rectangle<float> area, float w, float h)
        : scale (juce::jmin (area.getWidth() / w, area.getHeight() / h)),
          origin (area.getCentreX() - w * scale * 0.5f, area.getCentreY() - h * scale * 0.5f)
    {
    }

    Point<float> p (float x, float y) const { return { origin.x + x * scale, origin.y + y * scale }; }
    float s (float v) const { return v * scale; }

    float scale;
    Point<float> origin;
};

void textBox (Graphics& g, const juce::String& text, Rectangle<float> box, const juce::Font& font, Colour textColour, Colour fill, float radius)
{
    g.setColour (fill);
    g.fillRoundedRectangle (box, radius);
    Theme::drawText (g, text, box, font, textColour);
}

Rectangle<float> centredBox (Point<float> centre, const juce::String& text, const juce::Font& font, float padX, float height)
{
    const auto width = Theme::textWidth (text, font) + padX * 2.0f;
    return Rectangle<float> (width, height).withCentre (centre);
}

/** Stacks items of the given heights vertically, centred in area with a gap. */
std::vector<Rectangle<int>> column (Rectangle<int> area, std::initializer_list<int> heights, int gap)
{
    auto total = gap * static_cast<int> (heights.size() - 1);

    for (const auto h : heights)
        total += h;

    auto y = area.getY() + (area.getHeight() - total) / 2;
    std::vector<Rectangle<int>> result;

    for (const auto h : heights)
    {
        result.push_back ({ area.getX(), y, area.getWidth(), h });
        y += h + gap;
    }

    return result;
}

/** Places items of the given widths in a centred row. */
std::vector<Rectangle<int>> row (Rectangle<int> area, std::initializer_list<int> widths, int gap)
{
    auto total = gap * static_cast<int> (widths.size() - 1);

    for (const auto w : widths)
        total += w;

    auto x = area.getX() + (area.getWidth() - total) / 2;
    std::vector<Rectangle<int>> result;

    for (const auto w : widths)
    {
        result.push_back ({ x, area.getY(), w, area.getHeight() });
        x += w + gap;
    }

    return result;
}

//==============================================================================
class PlaytimeCard final : public ModuleCard
{
public:
    PlaytimeCard (const ModuleInfo& info, juce::AudioProcessorValueTreeState& s, Sources sources)
        : ModuleCard (info, s, sources),
          timeMode (parameter ("timemode"), [this] (float v) { setNotesMode (v >= 0.5f); })
    {
        mix = &addWidget ("mix", Gesture::vertical, [] (Graphics& g, Rectangle<float> area, const ParamWidget& w)
        {
            const ViewBox vb (area, 128.0f, 118.0f);
            const auto c = vb.p (64.0f, 62.0f);
            const auto r = vb.s (48.0f);
            g.setColour (Colour (0xff141518));
            g.strokePath (Theme::arc (c, r, a0, a0 + sweep), stroke (vb.s (12.0f), true));

            if (w.getNormalised() > 0.0f)
            {
                g.setColour (Colour (0xff3b86d0));
                g.strokePath (Theme::arc (c, r, a0, a0 + juce::jmax (0.01f, sweep * w.getNormalised())), stroke (vb.s (12.0f), true));
            }

            drawPill (g, Theme::percentText (w.getValue()), Rectangle<float> (vb.s (60.0f), vb.s (30.0f)).withCentre (c), Theme::strawberry (22.0f));
        });
        mix->setDragDistance (160.0f);

        feedback = &addWidget ("feedback", Gesture::vertical, [] (Graphics& g, Rectangle<float> area, const ParamWidget& w)
        {
            auto knob = area.removeFromTop (40.0f);
            const auto c = knob.getCentre();
            const auto r = 15.0f;
            g.setColour (Colour (0xff141518));
            g.strokePath (Theme::arc (c, r, a0, a0 + sweep), stroke (6.0f, true));

            if (w.getNormalised() > 0.0f)
            {
                g.setColour (Colour (0xff3b86d0));
                g.strokePath (Theme::arc (c, r, a0, a0 + juce::jmax (0.01f, sweep * w.getNormalised())), stroke (6.0f, true));
            }

            Theme::drawText (g, juce::String (juce::roundToInt (w.getValue())), Rectangle<float> (30.0f, 16.0f).withCentre (c),
                             Theme::strawberry (15.0f), Colour (0xffa9aaae));
            Theme::drawText (g, "Feedback", area.expanded (8.0f, 0.0f), Theme::naomi (26.0f), Colour (0xff7d7f85));
        });

        freeze = &addWidget ("freeze", Gesture::toggle, [] (Graphics& g, Rectangle<float> area, const ParamWidget& w)
        {
            const auto box = area.withSizeKeepingCentre (34.0f, 34.0f);

            if (w.isOn())
            {
                juce::DropShadow (Colour (0xaa5d78c8), 12, {}).drawForRectangle (g, box.toNearestInt());
                g.setColour (Colour (0xff5d78c8));
                g.fillRoundedRectangle (box, 5.0f);
            }
            else
            {
                g.setColour (Colour (0xff2f3a55));
                g.fillRoundedRectangle (box, 5.0f);
                g.setColour (Colour (0xff6b7aa6));
                g.drawRoundedRectangle (box.reduced (0.75f), 4.5f, 1.5f);
            }

            const ViewBox vb (box.withSizeKeepingCentre (20.0f, 20.0f), 20.0f, 20.0f);
            Path snow;
            snow.startNewSubPath (vb.p (10, 2)); snow.lineTo (vb.p (10, 18));
            snow.startNewSubPath (vb.p (3, 6)); snow.lineTo (vb.p (17, 14));
            snow.startNewSubPath (vb.p (17, 6)); snow.lineTo (vb.p (3, 14));
            snow.startNewSubPath (vb.p (8, 3.5f)); snow.lineTo (vb.p (10, 5.5f)); snow.lineTo (vb.p (12, 3.5f));
            snow.startNewSubPath (vb.p (8, 16.5f)); snow.lineTo (vb.p (10, 14.5f)); snow.lineTo (vb.p (12, 16.5f));
            g.setColour (Colour (0xffd9e2ff));
            g.strokePath (snow, stroke (1.8f, true));
        });

        const auto timePainter = [] (bool notes)
        {
            return [notes] (Graphics& g, Rectangle<float> area, const ParamWidget& w)
            {
                const auto text = notes ? YumAudio::sliderToNoteValue (w.getValue())
                                        : juce::String (juce::roundToInt (w.getValue())) + "ms";
                drawPill (g, text, area.withSizeKeepingCentre (area.getWidth(), 28.0f), Theme::strawberry (notes ? 22.0f : 18.0f));
            };
        };

        timeNotes = &addWidget ("timenotes", Gesture::vertical, timePainter (true));
        timeNotes->setDragDistance (120.0f);
        timeMs = &addWidget ("timems", Gesture::vertical, timePainter (false));
        timeMs->setDragDistance (400.0f);
        timeMode.sendInitialUpdate();
    }

private:
    static void drawPill (Graphics& g, const juce::String& text, Rectangle<float> box, const juce::Font& font)
    {
        g.setColour (Colour (0xff1d1e22));
        g.fillRoundedRectangle (box, 9.0f);
        g.setColour (Colour (0xff47484d));
        g.drawRoundedRectangle (box.reduced (0.5f), 8.5f, 1.0f);
        Theme::drawText (g, text, box.translated (0.0f, 1.0f), font, Colour (0xffa9aaae));
    }

    void setNotesMode (bool notes)
    {
        timeNotes->setVisible (notes);
        timeMs->setVisible (! notes);
    }

    void paintBackground (Graphics& g, Rectangle<float> card) override
    {
        g.fillAll (Colour (0xff26272c));
        g.setColour (Colour (0xff5fbfa2));
        g.drawRoundedRectangle (card.reduced (0.75f), 11.25f, 1.5f);
    }

    void paintName (Graphics& g, Rectangle<float> area) override
    {
        Theme::drawText (g, "Playtime", area.translated (0.0f, 3.0f), Theme::tracked (Theme::naomi (52.0f), 0.04f), Colour (0xffe9e7e2));
    }

    void paintBodyDecor (Graphics& g) override
    {
        Theme::drawText (g, "Mix", mixLabel.toFloat(), Theme::tracked (Theme::naomi (40.0f), 0.1f), Colour (0xff7d7f85));
    }

    void layoutBody (Rectangle<int> controls, Rectangle<int> secondary) override
    {
        const auto items = column (controls, { 118, 26 }, 6);
        mix->setBounds (items[0].withSizeKeepingCentre (128, 118));
        mixLabel = items[1];

        const auto cells = row (secondary.reduced (14, 0).withTrimmedBottom (6), { 64, 34, 62 }, 10);
        feedback->setBounds (cells[0]);
        freeze->setBounds (cells[1]);
        timeNotes->setBounds (cells[2]);
        timeMs->setBounds (cells[2]);
    }

    int secondaryHeight() const override { return 72; }

    ParamWidget* mix = nullptr;
    ParamWidget* feedback = nullptr;
    ParamWidget* freeze = nullptr;
    ParamWidget* timeNotes = nullptr;
    ParamWidget* timeMs = nullptr;
    juce::ParameterAttachment timeMode;
    Rectangle<int> mixLabel;
};

//==============================================================================
class FluxMachineCard final : public ModuleCard
{
public:
    FluxMachineCard (const ModuleInfo& info, juce::AudioProcessorValueTreeState& s, Sources sources)
        : ModuleCard (info, s, sources)
    {
        intensity = &addWidget ("intensity", Gesture::vertical, [] (Graphics& g, Rectangle<float> area, const ParamWidget& w)
        {
            const ViewBox vb (area, 128.0f, 128.0f);
            const auto c = vb.p (64.0f, 64.0f);
            const auto angle = a0 + sweep * w.getNormalised();

            g.setColour (Colour (0xff93bdd0));
            g.fillEllipse (Rectangle<float> (vb.s (124.0f), vb.s (124.0f)).withCentre (c));
            g.setColour (Colour (0xff5f8aa0));
            g.drawEllipse (Rectangle<float> (vb.s (124.0f), vb.s (124.0f)).withCentre (c), vb.s (1.5f));

            g.setColour (Colour (0xff1e3346));
            for (auto i = 0; i <= 8; ++i)
            {
                const auto q = a0 + sweep * static_cast<float> (i) / 8.0f;
                g.drawLine (juce::Line<float> (Theme::polar (c, vb.s (50.0f), q), Theme::polar (c, vb.s (56.0f), q)), vb.s (2.5f));
            }

            g.setColour (Colour (0xffc3dbe6));
            g.strokePath (Theme::arc (c, vb.s (42.0f), a0, a0 + sweep), stroke (vb.s (5.0f)));
            g.setColour (Colour (0xff1e3346));
            g.strokePath (Theme::arc (c, vb.s (42.0f), a0, juce::jmax (angle, a0 + 0.01f)), stroke (vb.s (5.0f)));

            for (const auto& [radius, colour] : { std::pair { 31.0f, 0xff161718u }, std::pair { 24.0f, 0xff26282au }, std::pair { 11.0f, 0xff1a1b1cu } })
            {
                g.setColour (Colour (colour));
                g.fillEllipse (Rectangle<float> (vb.s (radius * 2.0f), vb.s (radius * 2.0f)).withCentre (c));
            }

            g.setColour (Colour (0xffe8eef2));
            g.drawLine (juce::Line<float> (Theme::polar (c, vb.s (12.0f), angle), Theme::polar (c, vb.s (33.0f), angle)), vb.s (5.0f));
        });
        intensity->onChange = [this] { repaintBody(); };

        const auto miniPainter = [] (const char* label)
        {
            return [label] (Graphics& g, Rectangle<float> area, const ParamWidget& w)
            {
                const auto labelFont = Theme::tracked (Theme::vcr (12.0f), 0.12f);
                const auto valueFont = Theme::vcr (15.0f);
                const auto top = area.removeFromTop (18.0f);
                textBox (g, label, centredBox (top.getCentre(), label, labelFont, 5.0f, 17.0f), labelFont, Colour (0xfff2a54a), Colour (0xff16120c), 2.0f);
                area.removeFromTop (3.0f);
                const auto text = Theme::percentText (w.getValue());
                textBox (g, text, centredBox (area.removeFromTop (20.0f).getCentre(), text, valueFont, 6.0f, 20.0f), valueFont, Colour (0xffe9f1f5), Colour (0xff25425a), 2.0f);
            };
        };

        warble = &addWidget ("warble", Gesture::vertical, miniPainter ("WARBLE"));
        flutter = &addWidget ("flutter", Gesture::vertical, miniPainter ("FLUTTER"));
    }

private:
    void paintBackground (Graphics& g, Rectangle<float> card) override
    {
        g.fillAll (Colour (0xff8fb8cb));
        radialGlow (g, card, 0.7f, 0.8f, Colour (0xff9cc4d6), 0.55f);
        radialGlow (g, card, 0.1f, 0.2f, Colour (0xff7fabc0), 0.5f);

        auto bar = card.withHeight (static_cast<float> (topHeight));
        g.setColour (Colour (0xff1e3346));
        g.fillRect (bar);
        g.setColour (Colour (0xff16283a));
        g.fillRect (bar.removeFromBottom (2.0f));
    }

    void paintName (Graphics& g, Rectangle<float> area) override
    {
        const auto font = Theme::tracked (Theme::vcr (15.0f), 0.08f);
        const auto box = centredBox (area.getCentre(), "FLUX MACHINE", font, 7.0f, 22.0f);
        g.setColour (Colour (0x22ffffff));
        g.fillRoundedRectangle (box.translated (0.0f, 1.0f), 3.0f);
        textBox (g, "FLUX MACHINE", box, font, Colour (0xfff2a54a), Colour (0xff16120c), 3.0f);
        g.setColour (juce::Colours::black);
        g.drawRoundedRectangle (box.reduced (0.5f), 2.5f, 1.0f);
    }

    void paintBodyDecor (Graphics& g) override
    {
        {
            juce::Graphics::ScopedSaveState saved (g);
            const auto font = Theme::tracked (Theme::barlow (13.0f), 0.42f);
            const auto box = centredBox (tag.toFloat().getCentre(), "INTENSITY", font, 7.0f, 21.0f);
            g.addTransform (juce::AffineTransform::rotation (juce::degreesToRadians (-1.5f), box.getCentreX(), box.getCentreY()));
            g.setColour (Colour (0x55000000));
            g.fillRect (box.translated (0.0f, 1.0f));
            g.setColour (Colour (0xffd64550));
            g.fillRect (box);
            Theme::drawText (g, "INTENSITY", box.withTrimmedLeft (3.0f), font, juce::Colours::white);
        }

        const auto text = Theme::percentText (intensity->getValue());
        const auto font = Theme::vcr (20.0f);
        const auto box = centredBox (lcd.toFloat().getCentre(), text, font, 8.0f, 28.0f);
        textBox (g, text, box, font, Colour (0xffe9f1f5), Colour (0xff25425a), 3.0f);
        Theme::drawInsetShadow (g, box, 3.0f, 0.5f);
    }

    int scopeTopMargin() const override { return 12; }

    void layoutBody (Rectangle<int> controls, Rectangle<int> secondary) override
    {
        const auto items = column (controls, { 21, 128, 28 }, 6);
        tag = items[0];
        intensity->setBounds (items[1].withSizeKeepingCentre (128, 128));
        lcd = items[2];

        const auto cells = row (secondary.withSizeKeepingCentre (secondary.getWidth(), 42), { 76, 76 }, 12);
        warble->setBounds (cells[0]);
        flutter->setBounds (cells[1]);
    }

    ParamWidget* intensity = nullptr;
    ParamWidget* warble = nullptr;
    ParamWidget* flutter = nullptr;
    Rectangle<int> tag, lcd;
};

//==============================================================================
class TapestopCard final : public ModuleCard
{
public:
    TapestopCard (const ModuleInfo& info, juce::AudioProcessorValueTreeState& s, Sources sources)
        : ModuleCard (info, s, sources),
          playback (parameter ("playback")),
          trigger (parameter ("trigger"))
    {
        // Same as the original PlayStateElement: choose Start / Stop, and hold the trigger while pressed.
        const auto press = [this] (int state)
        {
            return [this, state] (bool down)
            {
                if (down)
                    playback.set (static_cast<float> (state));

                trigger.set (down ? 1.0f : 0.0f);
            };
        };

        start = &addPress (roundButton (true));
        start->onPress = press (0);
        stop = &addPress (roundButton (false));
        stop->onPress = press (1);

        flux = &addWidget ("flux", Gesture::horizontal, [] (Graphics& g, Rectangle<float> area, const ParamWidget& w)
        {
            const auto inner = area.reduced (13.0f, 0.0f);
            g.setColour (Colour (0xff2b2c33));
            g.fillRect (inner.getX() - 13.0f, area.getCentreY() - 1.0f, inner.getWidth() + 26.0f, 2.0f);

            const auto handle = Rectangle<float> (26.0f, 16.0f).withCentre ({ inner.getX() + inner.getWidth() * w.getNormalised(), area.getCentreY() });
            juce::DropShadow (Colour (0x66000000), 2, { 0, 1 }).drawForRectangle (g, handle.toNearestInt());
            juce::ColourGradient metal (Colour (0xffc9c9cf), handle.getX(), 0.0f, Colour (0xffc9c9cf), handle.getRight(), 0.0f, false);
            metal.addColour (0.5, Colour (0xff8d8e96));
            g.setGradientFill (metal);
            g.fillRoundedRectangle (handle, 3.0f);
            g.setColour (Colour (0xff55565e));
            g.drawRoundedRectangle (handle.reduced (0.5f), 2.5f, 1.0f);
        });
        flux->onChange = [this] { repaintBody(); };
    }

private:
    static PressButton::Painter roundButton (bool go)
    {
        return [go] (Graphics& g, Rectangle<float> area, bool down, bool)
        {
            auto circle = area.withSizeKeepingCentre (76.0f, 76.0f);

            if (down)
                circle = circle.withSizeKeepingCentre (76.0f * 0.94f, 76.0f * 0.94f);

            const auto outer = circle.expanded (7.0f);
            juce::Path shadow;
            shadow.addEllipse (outer.translated (0.0f, 6.0f));
            juce::DropShadow (Colour (0x55000000), 10, {}).drawForPath (g, shadow);
            g.setColour (Colour (0xff7c7e8a));
            g.fillEllipse (outer);
            g.setColour (Colour (0xff9ea0ad));
            g.fillEllipse (circle.expanded (6.0f));

            const auto light = go ? Colour (0xff6f8a66) : Colour (0xffea4a38);
            const auto dark = go ? Colour (0xff4c6346) : Colour (0xffc0362c);
            juce::ColourGradient fill (light, circle.getX() + circle.getWidth() * 0.4f, circle.getY() + circle.getHeight() * 0.35f,
                                       dark, circle.getX() + circle.getWidth() * 0.4f + circle.getWidth() * 0.5f, circle.getY() + circle.getHeight() * 0.35f, true);
            g.setGradientFill (fill);
            g.fillEllipse (circle);

            const ViewBox vb (circle.withSizeKeepingCentre (36.0f, 36.0f), 36.0f, 36.0f);
            const auto ring = Rectangle<float> (vb.s (32.0f), vb.s (32.0f)).withCentre (vb.p (18.0f, 18.0f));

            if (go)
            {
                g.setColour (Colour (0xffe9efe6));
                g.drawEllipse (ring, vb.s (2.0f));
                Path play;
                play.addTriangle (vb.p (14, 11), vb.p (25, 18), vb.p (14, 25));
                g.fillPath (play);
            }
            else
            {
                g.setColour (Colour (0xff8a231b));
                g.drawEllipse (ring, vb.s (2.0f));
                g.setColour (Colour (0xff3a1410));
                g.fillRoundedRectangle (Rectangle<float> (vb.s (14.0f), vb.s (14.0f)).withCentre (vb.p (18.0f, 18.0f)), vb.s (2.0f));
            }
        };
    }

    void paintBackground (Graphics& g, Rectangle<float> card) override
    {
        g.fillAll (Colour (0xffc6cdea));
        radialGlow (g, card, 0.8f, 0.3f, Colour (0xffd3d8f2), 0.55f);
        radialGlow (g, card, 0.2f, 0.9f, Colour (0xffb9c0e2), 0.5f);
    }

    void paintName (Graphics& g, Rectangle<float> area) override
    {
        Theme::drawText (g, "Tapestop", area.translated (0.0f, 3.0f), Theme::tracked (Theme::naomi (46.0f), 0.03f), Colour (0xff2b2c33));
    }

    void paintBodyDecor (Graphics& g) override
    {
        g.setColour (Colour (0xff3a3b44));
        g.drawRoundedRectangle (fbox.toFloat().reduced (0.75f), 5.25f, 1.5f);
        Theme::drawText (g, "Flux", fluxLabel.toFloat().translated (0.0f, 2.0f), Theme::naomi (40.0f), Colour (0xff2b2c33));

        const auto text = Theme::percentText (flux->getValue());
        const auto font = Theme::tracked (Theme::strawberry (20.0f), 0.04f);
        textBox (g, text, centredBox (fluxValue.toFloat().getCentre(), text, font, 7.0f, 24.0f), font, juce::Colours::white, Colour (0xff2b2c27), 2.0f);
    }

    int secondaryHeight() const override { return 84; }

    void layoutBody (Rectangle<int> controls, Rectangle<int> secondary) override
    {
        const auto buttons = row (controls.withSizeKeepingCentre (controls.getWidth(), 92), { 92, 92 }, 2);
        start->setBounds (buttons[0]);
        stop->setBounds (buttons[1]);

        fbox = Rectangle<int> (184, 82).withCentre ({ secondary.getCentreX(), secondary.getY() + 34 });
        auto inside = fbox.reduced (10, 0);
        inside.removeFromTop (4);
        fluxLabel = inside.removeFromTop (26);
        inside.removeFromTop (2);
        flux->setBounds (inside.removeFromTop (16));
        inside.removeFromTop (3);
        fluxValue = inside.removeFromTop (24);
    }

    MomentaryParameter playback;
    MomentaryParameter trigger;
    PressButton* start = nullptr;
    PressButton* stop = nullptr;
    ParamWidget* flux = nullptr;
    Rectangle<int> fbox, fluxLabel, fluxValue;
};

//==============================================================================
class PitchDropoutCard final : public ModuleCard
{
public:
    PitchDropoutCard (const ModuleInfo& info, juce::AudioProcessorValueTreeState& s, Sources sources)
        : ModuleCard (info, s, sources),
          trigger (parameter ("trigger"))
    {
        amount = &addWidget ("amount", Gesture::vertical, [] (Graphics& g, Rectangle<float> area, const ParamWidget& w)
        {
            const ViewBox vb (area, 128.0f, 128.0f);
            const auto c = vb.p (64.0f, 64.0f);
            const auto angle = a0 + sweep * w.getNormalised();

            g.setColour (Colour (0xffe6e9e4));
            for (auto i = 0; i <= 10; ++i)
            {
                const auto q = a0 + sweep * static_cast<float> (i) / 10.0f;
                g.fillEllipse (Rectangle<float> (vb.s (4.4f), vb.s (4.4f)).withCentre (Theme::polar (c, vb.s (56.0f), q)));
            }

            g.setColour (Colour (0xff262b33));
            g.strokePath (Theme::arc (c, vb.s (46.0f), a0, a0 + sweep), stroke (vb.s (4.0f)));
            g.setColour (Colour (0xfff4f6f2));
            g.strokePath (Theme::arc (c, vb.s (46.0f), a0, juce::jmax (angle, a0 + 0.01f)), stroke (vb.s (4.0f), true));

            g.setColour (Colour (0xff0e0f11));
            g.fillEllipse (Rectangle<float> (vb.s (76.0f), vb.s (76.0f)).withCentre (c));

            const auto cap = Rectangle<float> (vb.s (64.0f), vb.s (64.0f)).withCentre (c);
            juce::ColourGradient metal (Colour (0xff3a3d42), cap.getX(), cap.getY(), Colour (0xff34373c), cap.getRight(), cap.getBottom(), false);
            metal.addColour (0.5, Colour (0xff1c1d20));
            g.setGradientFill (metal);
            g.fillEllipse (cap);

            g.setColour (Colour (0xffd9dcd6));
            g.drawLine (juce::Line<float> (c, Theme::polar (c, vb.s (28.0f), angle)), vb.s (2.0f));
            g.setColour (juce::Colours::white);
            g.fillEllipse (Rectangle<float> (vb.s (6.0f), vb.s (6.0f)).withCentre (Theme::polar (c, vb.s (24.0f), angle)));
        });

        chance = &addWidget ("chance", Gesture::horizontal, [] (Graphics& g, Rectangle<float> area, const ParamWidget& w)
        {
            g.setColour (Colour (0xff1b2028));
            g.fillRoundedRectangle (area, 2.0f);
            {
                juce::Graphics::ScopedSaveState saved (g);
                g.reduceClipRegion (area.toNearestInt());
                g.setColour (Colour (0xffc9cfc9));
                g.fillRect (area.withWidth (area.getWidth() * w.getNormalised()));
            }
            Theme::drawInsetShadow (g, area, 2.0f, 0.8f);
            Theme::drawText (g, w.isActive() ? Theme::percentText (w.getValue()) : juce::String ("Chance"),
                             area.withTrimmedLeft (6.0f).translated (0.0f, 1.0f), Theme::vcr (14.0f), Colour (0xff2b3038), juce::Justification::centredLeft);
        });

        fire = &addPress ([] (Graphics& g, Rectangle<float> area, bool down, bool)
        {
            const auto body = area.withSizeKeepingCentre (46.0f, 32.0f);

            if (down)
            {
                juce::Path glow;
                glow.addEllipse (body);
                juce::DropShadow (Colour (0xff5fd03a), 14, {}).drawForPath (g, glow);
            }

            g.setColour (Colour (0xff262a32));
            g.fillEllipse (body.expanded (2.0f));
            juce::ColourGradient fill (Colour (0xff7c8494), body.getCentreX(), body.getY() + body.getHeight() * 0.4f,
                                       Colour (0xff4f5666), body.getCentreX() + body.getWidth() * 0.5f, body.getY() + body.getHeight() * 0.4f, true);
            g.setGradientFill (fill);
            g.fillEllipse (body);

            const ViewBox vb (body.withSizeKeepingCentre (28.0f, 18.0f), 28.0f, 18.0f);
            Path icon;
            icon.startNewSubPath (vb.p (3, 14));
            icon.cubicTo (vb.p (8, 4), vb.p (19, 3), vb.p (26, 4));
            icon.cubicTo (vb.p (21, 9), vb.p (11, 15), vb.p (3, 14));
            icon.closeSubPath();
            icon.startNewSubPath (vb.p (5, 13));
            icon.lineTo (vb.p (24, 5));
            g.setColour (Colour (0xff5fd03a));
            g.strokePath (icon, stroke (2.0f));
        });
        fire->onPress = [this] (bool down) { trigger.set (down ? 1.0f : 0.0f); };
    }

private:
    void paintBackground (Graphics& g, Rectangle<float> card) override
    {
        g.setGradientFill (juce::ColourGradient (Colour (0xff4a5466), card.getX() + card.getWidth() * 0.33f, card.getY(),
                                                 Colour (0xff37404f), card.getX() + card.getWidth() * 0.67f, card.getBottom(), false));
        g.fillAll();
        radialGlow (g, card, 0.2f, 0.3f, Colour (0xff4f5a6d), 0.55f);
    }

    void paintName (Graphics& g, Rectangle<float> area) override
    {
        const auto font = Theme::tracked (Theme::vcr (15.0f), 0.02f);
        const auto text = juce::String ("Pitch Dropout");
        const auto width = Theme::textWidth (text, font);
        const auto total = width + 3.0f + 15.0f;
        auto line = Rectangle<float> (total, area.getHeight()).withCentre (area.getCentre());
        Theme::drawText (g, text, line.removeFromLeft (width + 1.0f), font, Colour (0xffe6e9e4), juce::Justification::centredLeft);
        line.removeFromLeft (2.0f);
        const auto badge = Rectangle<float> (15.0f, 15.0f).withCentre ({ line.getX() + 7.5f, area.getCentreY() - 3.0f });
        g.setColour (Colour (0xffe6e9e4));
        g.fillEllipse (badge);
        Theme::drawText (g, "2", badge.translated (0.0f, 0.5f), Theme::vcr (11.0f), Colour (0xff37404f));
    }

    void paintBodyDecor (Graphics& g) override
    {
        Theme::drawText (g, "Dropout", label.toFloat(), Theme::vcr (17.0f), Colour (0xffe6e9e4));
    }

    void layoutBody (Rectangle<int> controls, Rectangle<int> secondary) override
    {
        const auto items = column (controls, { 22, 128 }, 6);
        label = items[0];
        amount->setBounds (items[1].withSizeKeepingCentre (128, 128));

        const auto cells = row (secondary.withSizeKeepingCentre (secondary.getWidth(), 36), { 118, 50 }, 12);
        chance->setBounds (cells[0].withSizeKeepingCentre (118, 22));
        fire->setBounds (cells[1]);
    }

    MomentaryParameter trigger;
    ParamWidget* amount = nullptr;
    ParamWidget* chance = nullptr;
    PressButton* fire = nullptr;
    Rectangle<int> label;
};

//==============================================================================
class DrifterCard final : public ModuleCard
{
public:
    DrifterCard (const ModuleInfo& info, juce::AudioProcessorValueTreeState& s, Sources sources)
        : ModuleCard (info, s, sources)
    {
        drift = &addWidget ("drift", Gesture::vertical, [] (Graphics& g, Rectangle<float> area, const ParamWidget& w)
        {
            const ViewBox vb (area, 118.0f, 118.0f);
            const auto c = vb.p (59.0f, 59.0f);
            const auto angle = a0 + sweep * w.getNormalised();
            const auto face = Rectangle<float> (vb.s (92.0f), vb.s (92.0f)).withCentre (c);

            g.setColour (Colour (0x22000000));
            g.fillEllipse (face.translated (0.0f, vb.s (3.0f)));
            juce::ColourGradient white (Colour (0xfffbfbfa), face.getX() + face.getWidth() * 0.4f, face.getY() + face.getHeight() * 0.35f,
                                        Colour (0xffcfd0cf), face.getX() + face.getWidth() * 0.4f + face.getWidth() * 0.6f, face.getY() + face.getHeight() * 0.35f, true);
            g.setGradientFill (white);
            g.fillEllipse (face);
            g.setColour (Colour (0xffa7aaac));
            g.drawEllipse (face, vb.s (1.5f));

            g.setColour (Colour (0xff9aa8b3));
            g.strokePath (Theme::arc (c, vb.s (46.0f), angle - 0.22f, angle + 0.22f), stroke (vb.s (5.0f)));

            const auto centre = Rectangle<float> (vb.s (54.0f), vb.s (54.0f)).withCentre (c);
            g.setColour (Colour (0xffe8732a));
            g.fillEllipse (centre);
            g.setColour (Colour (0xffc45e1f));
            g.drawEllipse (centre, vb.s (2.0f));

            Path pointer;
            pointer.startNewSubPath (Theme::polar (c, vb.s (26.0f), angle));
            pointer.lineTo (Theme::polar (c, vb.s (46.0f), angle));
            g.setColour (Colour (0xffe8732a));
            g.strokePath (pointer, stroke (vb.s (8.0f), true));
        });
        drift->onChange = [this] { repaintBody(); };

        const auto chip = [] (const char* name, Colour dot)
        {
            return [name, dot] (Graphics& g, Rectangle<float> area, const ParamWidget& w)
            {
                // Name and value on two lines, as the chip wraps in the mockup.
                const auto font = Theme::tracked (Theme::barlow (13.0f), 0.1f);
                const auto value = Theme::percentText (w.getValue());
                const auto width = 12.0f + 6.0f + juce::jmax (Theme::textWidth (name, font), Theme::textWidth (value, font));
                auto line = Rectangle<float> (width, area.getHeight()).withCentre (area.getCentre());
                const auto circle = line.removeFromLeft (12.0f).withSizeKeepingCentre (12.0f, 12.0f).translated (0.0f, -7.0f);
                g.setColour (Colour (0xff3c4651));
                g.fillEllipse (circle.expanded (2.0f));
                g.setColour (dot);
                g.fillEllipse (circle);
                line.removeFromLeft (6.0f);
                line = Rectangle<float> (line.getX(), area.getCentreY() - 16.0f, line.getWidth() + 8.0f, 32.0f);
                Theme::drawText (g, name, line.removeFromTop (16.0f), font, Colour (0xff2d353d), juce::Justification::centredLeft);
                Theme::drawText (g, value, line, font, Colour (0xff2d353d), juce::Justification::centredLeft);
            };
        };

        ripple = &addWidget ("ripple", Gesture::vertical, chip ("RIPPLE", Colour (0xff53855f)));
        dropout = &addWidget ("dropout", Gesture::vertical, chip ("DROPOUT", Colour (0xffe9eaea)));
    }

private:
    void paintBackground (Graphics& g, Rectangle<float> card) override
    {
        g.fillAll (Colour (0xff9aa8b3));
        radialGlow (g, card, 0.6f, 0.2f, Colour (0xffa8b6c0), 0.55f);
        radialGlow (g, card, 0.1f, 0.9f, Colour (0xff8e9ca8), 0.5f);
        g.setColour (Colour (0xff404c58));
        g.fillRect (card.withHeight (static_cast<float> (topHeight)));
    }

    void paintName (Graphics& g, Rectangle<float> area) override
    {
        Theme::drawText (g, "LOFI DRIFTER", area, Theme::tracked (Theme::barlow (17.0f), 0.14f), Colour (0xffeef1f3));
    }

    void paintBodyDecor (Graphics& g) override
    {
        Theme::drawText (g, "DRIFT", label.toFloat(), Theme::tracked (Theme::barlow (15.0f), 0.16f), Colour (0xff2d353d));

        const auto text = Theme::percentText (drift->getValue());
        const auto font = Theme::tracked (Theme::barlow (15.0f), 0.06f);
        const auto box = centredBox (value.toFloat().getCentre(), text, font, 12.0f, 23.0f);
        Path outline;
        outline.addRoundedRectangle (box.reduced (0.75f), 4.0f);
        Path dashed;
        const float dashes[] = { 4.0f, 3.0f };
        PathStrokeType (1.5f).createDashedStroke (dashed, outline, dashes, 2);
        g.setColour (Colour (0xff6b7781));
        g.fillPath (dashed);
        Theme::drawText (g, text, box, font, Colour (0xff2d353d));
    }

    int scopeTopMargin() const override { return 12; }

    void layoutBody (Rectangle<int> controls, Rectangle<int> secondary) override
    {
        const auto items = column (controls, { 20, 23, 118 }, 6);
        label = items[0];
        value = items[1];
        drift->setBounds (items[2].withSizeKeepingCentre (118, 118));

        const auto cells = row (secondary.withSizeKeepingCentre (secondary.getWidth(), 36), { 80, 92 }, 10);
        ripple->setBounds (cells[0]);
        dropout->setBounds (cells[1]);
    }

    ParamWidget* drift = nullptr;
    ParamWidget* ripple = nullptr;
    ParamWidget* dropout = nullptr;
    Rectangle<int> label, value;
};
} // namespace

std::unique_ptr<ModuleCard> createModuleCard (const ModuleInfo& info, juce::AudioProcessorValueTreeState& state, ModuleCard::Sources sources)
{
    switch (info.id)
    {
        case ModuleId::playtime: return std::make_unique<PlaytimeCard> (info, state, sources);
        case ModuleId::fluxMachine: return std::make_unique<FluxMachineCard> (info, state, sources);
        case ModuleId::tapestop: return std::make_unique<TapestopCard> (info, state, sources);
        case ModuleId::pitchDropout: return std::make_unique<PitchDropoutCard> (info, state, sources);
        case ModuleId::drifter: return std::make_unique<DrifterCard> (info, state, sources);
    }

    return {};
}
} // namespace LofiRack::UI
