#include "RackView.h"

#include "Theme.h"

namespace LofiRack::UI
{
RackView::RackView (juce::AudioProcessorValueTreeState& state, RackEngine& engine, RackVisuals& visuals)
    : presets (state, engine),
      header (presets),
      chain (state, engine, visuals),
      macros (state),
      drawer (state, engine, visuals)
{
    setOpaque (true);
    setWantsKeyboardFocus (true);

    addAndMakeVisible (header);
    addAndMakeVisible (chain);
    addAndMakeVisible (macros);
    addChildComponent (drawer);

    chain.onOpenModule = [this] (ModuleId id) { openDrawer (id); };
    drawer.onClose = [this] { closeDrawer(); };

    setSize (designWidth, designHeight);
}

RackView::~RackView() = default;

void RackView::openDrawer (ModuleId id)
{
    drawer.open (id);
    drawer.setVisible (true);
    chain.setVisible (false);
    macros.setVisible (false);

    if (isShowing())
        grabKeyboardFocus();
}

void RackView::closeDrawer()
{
    drawer.setVisible (false);
    chain.setVisible (true);
    macros.setVisible (true);
}

bool RackView::keyPressed (const juce::KeyPress& key)
{
    if (key == juce::KeyPress::escapeKey && isDrawerOpen())
    {
        closeDrawer();
        return true;
    }

    return false;
}

void RackView::paint (juce::Graphics& g)
{
    const auto area = getLocalBounds();
    g.fillAll (Theme::chassis);

    // radial-gradient(ellipse at 30% 0%, #26282e 0, transparent 60%)
    {
        juce::Graphics::ScopedSaveState saved (g);
        g.addTransform (juce::AffineTransform::scale (static_cast<float> (area.getWidth()), static_cast<float> (area.getHeight())));
        const auto far = std::hypot (0.7f, 1.0f);
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xff26282e), 0.3f, 0.0f, juce::Colour (0x0026282e), 0.3f + far * 0.6f, 0.0f, true));
        g.fillRect (0.0f, 0.0f, 1.0f, 1.0f);
    }

    Theme::drawNoise (g, area);

    g.setColour (juce::Colour (0xff2a2c31));
    g.fillRect (0, RackHeader::height, area.getWidth(), 1);
}

void RackView::resized()
{
    auto area = getLocalBounds();
    header.setBounds (area.removeFromTop (RackHeader::height));
    drawer.setBounds (area);

    // #simple: padding 22px 38px 0; chain 432 px; strip 82 px with 18 px margin.
    // The chain view fills the area so card shadows are not cut; the strip lies on top of it.
    chain.setBounds (area);
    auto simple = area.withTrimmedTop (ChainView::originY + ModuleCard::cardHeight + 18).reduced (ChainView::originX, 0);
    macros.setBounds (simple.removeFromTop (82));
}
} // namespace LofiRack::UI
