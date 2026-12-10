#include "MacroStrip.h"

#include "Theme.h"

#include "../../DSP/Rack/RackParameters.h"

namespace LofiRack::UI
{
namespace
{
constexpr int sliderWidth = 300;
constexpr int labelGap = 16;
constexpr int valueWidth = 54;
constexpr int macroGap = 64;

juce::Font labelFont() { return Theme::tracked (Theme::barlow (14.0f), 0.3f); }

void paintSlider (juce::Graphics& g, juce::Rectangle<float> area, const ParamWidget& w)
{
    const auto inner = area.reduced (8.0f, 0.0f);
    const auto track = juce::Rectangle<float> (area.getX(), area.getY() + 9.0f, area.getWidth(), 4.0f);
    g.setColour (juce::Colour (0xff2e3036));
    g.fillRoundedRectangle (track.translated (0.0f, 1.0f), 2.0f);
    g.setColour (juce::Colour (0xff0a0a0b));
    g.fillRoundedRectangle (track, 2.0f);

    const auto x = inner.getX() + inner.getWidth() * w.getNormalised();
    juce::ColourGradient fill (juce::Colour (0xff6fd3b0), track.getX(), 0.0f, juce::Colour (0xffe8732a), track.getRight(), 0.0f, false);
    fill.addColour (0.5, juce::Colour (0xfff39a4a));
    g.setGradientFill (fill);
    g.fillRoundedRectangle (track.withRight (x), 2.0f);

    const auto handle = juce::Rectangle<float> (16.0f, 22.0f).withCentre ({ x, area.getY() + 11.0f });
    juce::DropShadow (juce::Colour (0xaa000000), 4, { 0, 2 }).drawForRectangle (g, handle.toNearestInt());
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xffe2e3e6), 0.0f, handle.getY(), juce::Colour (0xff9a9ca4), 0.0f, handle.getBottom(), false));
    g.fillRoundedRectangle (handle, 4.0f);
    g.setColour (juce::Colour (0xff5a5c63));
    g.drawRoundedRectangle (handle.reduced (0.5f), 3.5f, 1.0f);
}
} // namespace

MacroStrip::MacroStrip (juce::AudioProcessorValueTreeState& state)
{
    const std::array<std::pair<const char*, const char*>, 2> setup { { { "AGE", RackParameters::ageId }, { "MAGNITUDE", RackParameters::magnitudeId } } };

    for (size_t i = 0; i < macros.size(); ++i)
    {
        auto* parameter = dynamic_cast<juce::RangedAudioParameter*> (state.getParameter (setup[i].second));
        jassert (parameter != nullptr);
        macros[i].label = setup[i].first;
        macros[i].slider = std::make_unique<ParamWidget> (*parameter, ParamWidget::Gesture::horizontal, paintSlider);
        macros[i].slider->onChange = [this] { repaint(); };
        addAndMakeVisible (*macros[i].slider);
    }
}

MacroStrip::~MacroStrip() = default;

void MacroStrip::paint (juce::Graphics& g)
{
    const auto area = getLocalBounds().toFloat();
    g.setColour (juce::Colour (0xff2a2c31));
    g.fillRoundedRectangle (area.translated (0.0f, 1.0f), 12.0f);
    g.setColour (Theme::well);
    g.fillRoundedRectangle (area, 12.0f);
    Theme::drawInsetShadow (g, area, 12.0f);

    for (const auto& macro : macros)
    {
        Theme::drawText (g, macro.label, macro.labelArea.toFloat(), labelFont(), juce::Colour (0xffb9bbc1), juce::Justification::centredLeft);
        Theme::drawText (g, Theme::percentText (macro.slider->getValue()), macro.valueArea.toFloat(), Theme::vcr (16.0f),
                         juce::Colour (0xffe2e3e6), juce::Justification::centredRight);
    }
}

void MacroStrip::resized()
{
    std::array<int, 2> labelWidths {};
    auto total = macroGap;

    for (size_t i = 0; i < macros.size(); ++i)
    {
        labelWidths[i] = juce::jmax (52, juce::roundToInt (Theme::textWidth (macros[i].label, labelFont())) + 4);
        total += labelWidths[i] + labelGap + sliderWidth + labelGap + valueWidth;
    }

    auto x = (getWidth() - total) / 2;
    const auto centreY = getHeight() / 2;

    for (size_t i = 0; i < macros.size(); ++i)
    {
        auto& macro = macros[i];
        macro.labelArea = { x, centreY - 11, labelWidths[i], 22 };
        x += labelWidths[i] + labelGap;
        macro.slider->setBounds (x, centreY - 11, sliderWidth, 22);
        x += sliderWidth + labelGap;
        macro.valueArea = { x, centreY - 11, valueWidth, 22 };
        x += valueWidth + macroGap;
    }
}
} // namespace LofiRack::UI
