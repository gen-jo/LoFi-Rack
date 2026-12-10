#include "ChainView.h"

#include "ChainOrder.h"

namespace LofiRack::UI
{
ChainView::ChainView (juce::AudioProcessorValueTreeState& state, RackEngine& engineToUse, RackVisuals& visuals)
    : engine (engineToUse)
{
    for (auto index = 0; index < engine.getNumModules(); ++index)
    {
        const auto& info = engine.getModule (index).getInfo();
        ModuleCard::Sources sources;

        if (info.id == ModuleId::pitchDropout)
            sources.pitchDropout = &visuals.getPitchDropout();
        else if (auto* moduleVisuals = visuals.get (info.id))
            sources.history = &moduleVisuals->getHistory();

        auto card = createModuleCard (info, state, sources);
        auto* raw = card.get();
        card->onOpen = [this, id = info.id]
        {
            if (onOpenModule != nullptr)
                onOpenModule (id);
        };
        card->onGripDown = [this, raw] (const juce::MouseEvent& e) { gripDown (*raw, e); };
        card->onGripDrag = [this, raw] (const juce::MouseEvent& e) { gripDrag (*raw, e); };
        card->onGripUp = [this, raw] (const juce::MouseEvent& e) { gripUp (*raw, e); };
        addAndMakeVisible (*card);
        cards[static_cast<size_t> (info.id)] = std::move (card);
    }

    order = engine.getOrder();
    startTimerHz (30);
}

ChainView::~ChainView()
{
    stopTimer();
}

juce::Rectangle<int> ChainView::slotBounds (int position) const
{
    return { originX + position * (ModuleCard::cardWidth + gap), originY, ModuleCard::cardWidth, ModuleCard::cardHeight };
}

void ChainView::layoutCards (bool includeDragged)
{
    for (auto position = 0; position < static_cast<int> (order.size()); ++position)
    {
        auto* card = cards[static_cast<size_t> (order[static_cast<size_t> (position)])].get();

        if (card == dragged && ! includeDragged)
            continue;

        const auto lift = (card != dragged && position == hovered) ? 3 : 0;
        card->setBounds (slotBounds (position).translated (0, -lift));
    }

    repaint();
}

void ChainView::resized()
{
    layoutCards (true);
}

void ChainView::paint (juce::Graphics& g)
{
    // Connector bars between the cards (card + card::before in the mockup).
    for (auto position = 1; position < static_cast<int> (order.size()); ++position)
    {
        const auto slot = slotBounds (position);
        const juce::Rectangle<float> bar (static_cast<float> (slot.getX() - 17), static_cast<float> (slot.getY() + 96), 18.0f, 4.0f);
        g.setColour (juce::Colours::black);
        g.fillRoundedRectangle (bar.translated (0.0f, 1.0f), 2.0f);
        g.setColour (juce::Colour (0xff3a3d44));
        g.fillRoundedRectangle (bar, 2.0f);
    }

    for (auto& card : cards)
    {
        if (card.get() == dragged)
            continue;

        const auto lifted = card->getY() < originY;
        juce::Path shape;
        shape.addRoundedRectangle (card->getBounds().toFloat(), 12.0f);
        juce::DropShadow (juce::Colour (lifted ? 0xaa000000 : 0x88000000), lifted ? 30 : 24, { 0, lifted ? 16 : 10 }).drawForPath (g, shape);
    }

    if (dragged != nullptr)
    {
        juce::Path shape;
        shape.addRoundedRectangle (dragged->getBoundsInParent().toFloat(), 12.0f);
        juce::DropShadow (juce::Colour (0xcc000000), 50, { 0, 26 }).drawForPath (g, shape);
    }
}

void ChainView::syncWithRack()
{
    if (dragged != nullptr)
        return;

    const auto rackOrder = engine.getOrder();

    if (rackOrder != order)
    {
        order = rackOrder;
        layoutCards (true);
    }
}

void ChainView::moveCard (int from, int to)
{
    order = moveInOrder (order, from, to);
    engine.setOrder (order);
    order = engine.getOrder();
    layoutCards (true);
}

void ChainView::timerCallback()
{
    syncWithRack();

    auto newHovered = -1;

    for (auto position = 0; position < static_cast<int> (order.size()); ++position)
    {
        auto& card = *cards[static_cast<size_t> (order[static_cast<size_t> (position)])];
        const auto over = dragged == nullptr && card.isMouseOver (true);
        card.setHovered (over);

        if (over)
            newHovered = position;

        if (isShowing())
            card.refreshScope();
    }

    if (newHovered != hovered)
    {
        hovered = newHovered;
        layoutCards (dragged == nullptr);
    }
}

void ChainView::gripDown (ModuleCard& card, const juce::MouseEvent& event)
{
    dragged = &card;
    dragStartPosition = static_cast<int> (std::find (order.begin(), order.end(), static_cast<int> (card.getModuleId())) - order.begin());
    dragOffsetX = event.getEventRelativeTo (this).x - card.getX();
    card.setHovered (false);
    card.toFront (false);
    card.setTransform (juce::AffineTransform::scale (1.03f, 1.03f, card.getBounds().toFloat().getCentreX(), card.getBounds().toFloat().getCentreY()));
    hovered = -1;
    repaint();
}

void ChainView::gripDrag (ModuleCard& card, const juce::MouseEvent& event)
{
    if (dragged != &card)
        return;

    const auto x = event.getEventRelativeTo (this).x - dragOffsetX;
    const auto minX = slotBounds (0).getX();
    const auto maxX = slotBounds (static_cast<int> (order.size()) - 1).getX();
    const auto clampedX = juce::jlimit (minX, maxX, x);
    card.setTransform ({});
    card.setTopLeftPosition (clampedX, slotBounds (0).getY());
    card.setTransform (juce::AffineTransform::scale (1.03f, 1.03f, card.getBounds().toFloat().getCentreX(), card.getBounds().toFloat().getCentreY()));

    const auto current = static_cast<int> (std::find (order.begin(), order.end(), static_cast<int> (card.getModuleId())) - order.begin());
    const auto target = juce::jlimit (0, static_cast<int> (order.size()) - 1,
                                      juce::roundToInt (static_cast<float> (clampedX - minX) / static_cast<float> (ModuleCard::cardWidth + gap)));

    if (target != current)
        order = moveInOrder (order, current, target);

    layoutCards (false);
}

void ChainView::gripUp (ModuleCard& card, const juce::MouseEvent&)
{
    if (dragged != &card)
        return;

    card.setTransform ({});
    dragged = nullptr;

    // The visual order is now the wanted order: give it to the rack.
    engine.setOrder (order);
    order = engine.getOrder();
    layoutCards (true);
}
} // namespace LofiRack::UI
