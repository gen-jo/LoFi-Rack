#pragma once

#include <JuceHeader.h>

#include "../../DSP/Rack/ModuleInfo.h"

namespace LofiRack::UI::Theme
{
/** Sizes are CSS pixels of the mockup (font-size). */
juce::Font naomi (float size);
juce::Font strawberry (float size);
juce::Font vcr (float size);
juce::Font barlow (float size); // SemiBold

/** CSS letter-spacing in em. */
juce::Font tracked (juce::Font font, float em);

/** Draws text with CSS-like letter spacing, centred in area unless told otherwise. */
void drawText (juce::Graphics& g,
               const juce::String& text,
               juce::Rectangle<float> area,
               const juce::Font& font,
               juce::Colour colour,
               juce::Justification justification = juce::Justification::centred);

float textWidth (const juce::String& text, const juce::Font& font);

inline const juce::Colour chassis { 0xff1c1d21 };
inline const juce::Colour header { 0xff141518 };
inline const juce::Colour well { 0xff16171a };

/** Subtle noise grain over the chassis. */
void drawNoise (juce::Graphics& g, juce::Rectangle<int> area);

juce::Image yumLogo();

struct ModuleStyle
{
    juce::Colour accent;
    juce::Colour grip;
    juce::Colour tab;
};

ModuleStyle styleFor (ModuleId id);

/** Arc from angle a0 to a1 (radians, 0 = 3 o'clock, clockwise, like the mockup's SVG arcs). */
juce::Path arc (juce::Point<float> centre, float radius, float a0, float a1);
juce::Point<float> polar (juce::Point<float> centre, float radius, float angle);

inline constexpr float knobStart = juce::MathConstants<float>::pi * 0.75f;
inline constexpr float knobSweep = juce::MathConstants<float>::pi * 1.5f;

/** Inner shadow along the top edge of a rounded rectangle (CSS inset 0 1px 3px #000). */
void drawInsetShadow (juce::Graphics& g, juce::Rectangle<float> area, float radius, float alpha = 0.9f);

juce::String percentText (float value);
} // namespace LofiRack::UI::Theme
