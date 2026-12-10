#include "Theme.h"

#include <RackBinaryData.h>

namespace LofiRack::UI::Theme
{
namespace
{
juce::Font sized (const juce::Font& font, float size)
{
    return font.withPointHeight (size);
}
} // namespace

juce::Font naomi (float size) { return sized (YumFonts::NaomisHand::Regular(), size); }
juce::Font strawberry (float size) { return sized (YumFonts::Strawberry::Regular(), size); }
juce::Font vcr (float size) { return sized (YumFonts::VCR_OSD::Mono(), size); }
juce::Font barlow (float size) { return sized (YumFonts::Barlow::SemiBold(), size); }

juce::Font tracked (juce::Font font, float em)
{
    // CSS letter-spacing is relative to the font size (point height), JUCE kerning to the font height.
    return font.withExtraKerningFactor (em * font.getHeightInPoints() / juce::jmax (0.01f, font.getHeight()));
}

float textWidth (const juce::String& text, const juce::Font& font)
{
    juce::GlyphArrangement glyphs;
    glyphs.addLineOfText (font, text, 0.0f, 0.0f);
    return glyphs.getBoundingBox (0, -1, true).getWidth();
}

void drawText (juce::Graphics& g,
               const juce::String& text,
               juce::Rectangle<float> area,
               const juce::Font& font,
               juce::Colour colour,
               juce::Justification justification)
{
    g.setFont (font);
    g.setColour (colour);
    g.drawText (text, area, justification, false);
}

void drawNoise (juce::Graphics& g, juce::Rectangle<int> area)
{
    static const juce::Image grain = []
    {
        juce::Image image (juce::Image::ARGB, 160, 160, true);
        juce::Random random (7);

        for (auto y = 0; y < image.getHeight(); ++y)
            for (auto x = 0; x < image.getWidth(); ++x)
                image.setPixelAt (x, y, juce::Colours::white.withAlpha (random.nextFloat() * 0.05f));

        return image;
    }();

    g.setTiledImageFill (grain, 0, 0, 1.0f);
    g.fillRect (area);
}

juce::Image yumLogo()
{
    return juce::ImageCache::getFromMemory (RackBinaryData::YumAudioLogo_png, RackBinaryData::YumAudioLogo_pngSize);
}

ModuleStyle styleFor (ModuleId id)
{
    switch (id)
    {
        case ModuleId::playtime: return { juce::Colour (0xff6fd3b0), juce::Colour (0xff5b5d63), juce::Colour (0xff26272c) };
        case ModuleId::fluxMachine: return { juce::Colour (0xfff39a4a), juce::Colour (0xff4d7186), juce::Colour (0xff1e3346) };
        case ModuleId::tapestop: return { juce::Colour (0xffc0362c), juce::Colour (0xff7d82a3), juce::Colour (0xffc6cdea) };
        case ModuleId::pitchDropout: return { juce::Colour (0xff5fd03a), juce::Colour (0xff7a8597), juce::Colour (0xff434c5d) };
        case ModuleId::drifter: return { juce::Colour (0xffe8732a), juce::Colour (0xff5c6874), juce::Colour (0xff404c58) };
    }

    return {};
}

juce::Point<float> polar (juce::Point<float> centre, float radius, float angle)
{
    return { centre.x + radius * std::cos (angle), centre.y + radius * std::sin (angle) };
}

juce::Path arc (juce::Point<float> centre, float radius, float a0, float a1)
{
    juce::Path path;
    // juce::Path::addCentredArc measures from 12 o'clock; the mockup measures from 3 o'clock.
    const auto offset = juce::MathConstants<float>::halfPi;
    path.addCentredArc (centre.x, centre.y, radius, radius, 0.0f, a0 + offset, a1 + offset, true);
    return path;
}

void drawInsetShadow (juce::Graphics& g, juce::Rectangle<float> area, float radius, float alpha)
{
    juce::Graphics::ScopedSaveState state (g);
    juce::Path clip;
    clip.addRoundedRectangle (area, radius);
    g.reduceClipRegion (clip);

    juce::Path outer;
    outer.addRectangle (area.expanded (8.0f));
    outer.addRoundedRectangle (area.translated (0.0f, 1.0f), radius);
    outer.setUsingNonZeroWinding (false);
    juce::DropShadow (juce::Colours::black.withAlpha (alpha), 3, {}).drawForPath (g, outer);
}

juce::String percentText (float value)
{
    return juce::String (juce::roundToInt (value)) + " %";
}
} // namespace LofiRack::UI::Theme
