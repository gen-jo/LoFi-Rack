#include "DrawerView.h"

#include "Theme.h"

#include "../Hosts/PanelFactory.h"

namespace LofiRack::UI
{
DrawerView::DrawerView (juce::AudioProcessorValueTreeState& stateToUse, RackEngine& engineToUse, RackVisuals& visualsToUse)
    : state (stateToUse),
      engine (engineToUse),
      visuals (visualsToUse)
{
    closeButton = std::make_unique<PressButton> ([] (juce::Graphics& g, juce::Rectangle<float> area, bool, bool over)
    {
        g.setColour (over ? juce::Colour (0xff2d3037) : juce::Colour (0xff22242a));
        g.fillRoundedRectangle (area, 8.0f);
        g.setColour (juce::Colour (0xff34363d));
        g.drawRoundedRectangle (area.reduced (0.5f), 7.5f, 1.0f);
        const auto icon = area.withSizeKeepingCentre (14.0f, 14.0f);
        juce::Path cross;
        cross.startNewSubPath (icon.getX() + 2.0f, icon.getY() + 2.0f);
        cross.lineTo (icon.getRight() - 2.0f, icon.getBottom() - 2.0f);
        cross.startNewSubPath (icon.getRight() - 2.0f, icon.getY() + 2.0f);
        cross.lineTo (icon.getX() + 2.0f, icon.getBottom() - 2.0f);
        g.setColour (juce::Colour (0xffc9cbd1));
        g.strokePath (cross, juce::PathStrokeType (2.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    });
    closeButton->onPress = [this] (bool down)
    {
        if (! down && onClose != nullptr)
            onClose();
    };
    addAndMakeVisible (*closeButton);
    order = engine.getOrder();
    startTimerHz (10);
}

DrawerView::~DrawerView()
{
    stopTimer();
}

std::unique_ptr<PanelHost> DrawerView::createPanel (ModuleId id)
{
    const auto& info = engine.getModule (static_cast<int> (id)).getInfo();

    switch (id)
    {
        case ModuleId::playtime: return createPlaytimePanel (state, info, *visuals.get (id));
        case ModuleId::fluxMachine: return createFluxMachinePanel (state, info, *visuals.get (id));
        case ModuleId::tapestop: return createTapestopPanel (state, info, *visuals.get (id));
        case ModuleId::pitchDropout: return createPitchDropoutPanel (state, info, visuals.getPitchDropout());
        case ModuleId::drifter: return createDrifterPanel (state, info, *visuals.get (id));
    }

    return {};
}

void DrawerView::open (ModuleId id)
{
    if (current == id && panel != nullptr)
        return;

    // One panel at a time: the closed one is deleted, so it costs nothing while hidden.
    panel.reset();
    current = id;
    panel = createPanel (id);
    addAndMakeVisible (*panel);
    resized();
    repaint();
}

juce::Rectangle<int> DrawerView::panelBounds() const
{
    auto pane = getLocalBounds().withTrimmedTop (tabsHeight).reduced (12);

    if (panel == nullptr)
        return pane;

    const auto aspect = panel->getVisibleAspect();
    auto width = static_cast<float> (pane.getWidth());
    auto height = width / aspect;

    if (height > static_cast<float> (pane.getHeight()))
    {
        height = static_cast<float> (pane.getHeight());
        width = height * aspect;
    }

    return juce::Rectangle<int> (juce::roundToInt (width), juce::roundToInt (height)).withCentre (pane.getCentre());
}

void DrawerView::layoutTabs()
{
    auto strip = getLocalBounds().withHeight (tabsHeight).withTrimmedLeft (14).withTrimmedRight (64);
    const auto count = static_cast<int> (order.size());
    const auto gap = 6;
    const auto width = (strip.getWidth() - gap * (count - 1)) / juce::jmax (1, count);

    for (auto position = 0; position < count; ++position)
    {
        const auto id = order[static_cast<size_t> (position)];
        const auto active = current.has_value() && static_cast<int> (*current) == id;
        const auto h = active ? 42 : 36;
        tabAreas[static_cast<size_t> (id)] = { strip.getX() + position * (width + gap), tabsHeight - h, width, h };
    }
}

void DrawerView::resized()
{
    closeButton->setBounds (getWidth() - 14 - 32, 7, 32, 32);
    layoutTabs();

    if (panel != nullptr)
        panel->setBounds (panelBounds());
}

void DrawerView::timerCallback()
{
    auto changed = false;

    if (const auto rackOrder = engine.getOrder(); rackOrder != order)
    {
        order = rackOrder;
        layoutTabs();
        changed = true;
    }

    for (auto index = 0; index < engine.getNumModules(); ++index)
    {
        const auto on = state.getRawParameterValue (powerParameterId (engine.getModule (index).getInfo()))->load() >= 0.5f;

        if (powered[static_cast<size_t> (index)] != on)
        {
            powered[static_cast<size_t> (index)] = on;
            changed = true;
        }
    }

    auto over = -1;
    const auto mouse = getMouseXYRelative();

    for (auto index = 0; index < numModules; ++index)
        if (isMouseOver (false) && tabAreas[static_cast<size_t> (index)].contains (mouse))
            over = index;

    if (over != overTab)
    {
        overTab = over;
        changed = true;
    }

    if (changed)
        repaint (0, 0, getWidth(), tabsHeight);
}

void DrawerView::mouseUp (const juce::MouseEvent& event)
{
    if (! event.mouseWasClicked())
        return;

    for (auto index = 0; index < numModules; ++index)
        if (tabAreas[static_cast<size_t> (index)].contains (event.getPosition()))
            open (static_cast<ModuleId> (index));
}

void DrawerView::paintTab (juce::Graphics& g, ModuleId id, juce::Rectangle<float> area, bool active, bool over, bool on) const
{
    const auto style = Theme::styleFor (id);
    juce::Graphics::ScopedSaveState saved (g);
    g.beginTransparencyLayer (active ? 1.0f : over ? 0.85f : 0.55f);

    juce::Path shape;
    shape.addRoundedRectangle (area.getX(), area.getY(), area.getWidth(), area.getHeight() + 9.0f, 9.0f, 9.0f, true, true, false, false);
    g.setColour (style.tab);
    g.fillPath (shape);
    g.setColour (juce::Colour (0x22ffffff));
    g.fillRect (area.getX() + 6.0f, area.getY(), area.getWidth() - 12.0f, 1.0f);

    juce::String name;
    juce::Font font = Theme::vcr (15.0f);
    auto colour = juce::Colour (0xffe6e9e4);

    switch (id)
    {
        case ModuleId::playtime: name = "Playtime"; font = Theme::naomi (40.0f); colour = juce::Colour (0xffe9e7e2); break;
        case ModuleId::fluxMachine: name = "FLUX MACHINE"; font = Theme::tracked (Theme::vcr (13.0f), 0.08f); colour = juce::Colour (0xfff2a54a); break;
        case ModuleId::tapestop: name = "Tapestop"; font = Theme::naomi (40.0f); colour = juce::Colour (0xff2b2c33); break;
        case ModuleId::pitchDropout: name = "Pitch Dropout 2"; font = Theme::vcr (15.0f); break;
        case ModuleId::drifter: name = "LOFI DRIFTER"; font = Theme::tracked (Theme::barlow (15.0f), 0.14f); colour = juce::Colour (0xffeef1f3); break;
    }

    const auto textWidth = Theme::textWidth (name, font) + (id == ModuleId::fluxMachine ? 12.0f : 0.0f);
    auto line = juce::Rectangle<float> (8.0f + 9.0f + textWidth, area.getHeight()).withCentre (area.getCentre());
    const auto dot = line.removeFromLeft (8.0f).withSizeKeepingCentre (8.0f, 8.0f);

    if (on)
    {
        juce::Path glow;
        glow.addEllipse (dot);
        juce::DropShadow (style.accent, 6, {}).drawForPath (g, glow);
    }

    g.setColour (on ? style.accent : juce::Colour (0xff666666));
    g.fillEllipse (dot);
    line.removeFromLeft (9.0f);

    const auto textArea = line.translated (0.0f, font.getTypefacePtr() == Theme::naomi (40.0f).getTypefacePtr() ? 2.0f : 0.0f);

    if (id == ModuleId::fluxMachine)
    {
        const auto box = textArea.withSizeKeepingCentre (textArea.getWidth(), 20.0f);
        g.setColour (juce::Colour (0xff16120c));
        g.fillRoundedRectangle (box, 3.0f);
    }

    Theme::drawText (g, name, textArea, font, colour);
    g.endTransparencyLayer();
}

void DrawerView::paint (juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat();
    g.setColour (Theme::header);
    g.fillRect (bounds.withHeight (static_cast<float> (tabsHeight)));

    const auto pane = bounds.withTrimmedTop (static_cast<float> (tabsHeight));
    g.setColour (Theme::well);
    g.fillRect (pane);
    juce::ColourGradient inner (juce::Colours::black.withAlpha (0.8f), 0.0f, pane.getY(), juce::Colours::transparentBlack, 0.0f, pane.getY() + 8.0f, false);
    g.setGradientFill (inner);
    g.fillRect (pane.withHeight (8.0f));

    for (auto position = 0; position < static_cast<int> (order.size()); ++position)
    {
        const auto id = order[static_cast<size_t> (position)];
        const auto active = current.has_value() && static_cast<int> (*current) == id;
        paintTab (g, static_cast<ModuleId> (id), tabAreas[static_cast<size_t> (id)].toFloat(), active, overTab == id, powered[static_cast<size_t> (id)]);
    }

    g.setColour (juce::Colours::black);
    g.fillRect (0.0f, static_cast<float> (tabsHeight) - 1.0f, bounds.getWidth(), 1.0f);

    if (panel != nullptr)
    {
        juce::Path shape;
        shape.addRoundedRectangle (panel->getBounds().toFloat(), 10.0f);
        juce::DropShadow (juce::Colour (0xcc000000), 40, { 0, 14 }).drawForPath (g, shape);
    }
}

void DrawerView::paintOverChildren (juce::Graphics& g)
{
    if (panel == nullptr)
        return;

    // Round the panel corners: cover them with the pane colour.
    const auto area = panel->getBounds().toFloat();
    juce::Path corners;
    corners.addRectangle (area);
    corners.addRoundedRectangle (area, 10.0f);
    corners.setUsingNonZeroWinding (false);
    g.setColour (Theme::well);
    g.fillPath (corners);
    g.setColour (juce::Colours::black);
    g.drawRoundedRectangle (area.expanded (0.5f), 10.5f, 1.0f);
}
} // namespace LofiRack::UI
