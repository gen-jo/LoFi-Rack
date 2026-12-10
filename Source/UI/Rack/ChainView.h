#pragma once

#include "ModuleCard.h"

#include "../Hosts/RackVisuals.h"

namespace LofiRack::UI
{
/** The five module cards in chain order. Drag a card's grip to move it in the chain. */
class ChainView final : public juce::Component,
                        private juce::Timer
{
public:
    static constexpr int gap = 16;

    /** Top left of the first card: the view fills the area under the header (#simple padding). */
    static constexpr int originX = 38;
    static constexpr int originY = 22;

    ChainView (juce::AudioProcessorValueTreeState& state, RackEngine& engine, RackVisuals& visuals);
    ~ChainView() override;

    /** Moves the card at chain position from to position to, and sets the rack's order. */
    void moveCard (int from, int to);

    ModuleCard& getCard (ModuleId id) noexcept { return *cards[static_cast<size_t> (id)]; }

    std::function<void (ModuleId)> onOpenModule;

    void paint (juce::Graphics& g) override;
    void resized() override;

    /** Keeps the cards in step with the rack (order set by presets or the host). */
    void syncWithRack();

private:
    void timerCallback() override;
    void layoutCards (bool includeDragged);
    juce::Rectangle<int> slotBounds (int position) const;

    void gripDown (ModuleCard& card, const juce::MouseEvent& event);
    void gripDrag (ModuleCard& card, const juce::MouseEvent& event);
    void gripUp (ModuleCard& card, const juce::MouseEvent& event);

    RackEngine& engine;
    std::array<std::unique_ptr<ModuleCard>, numModules> cards;
    std::vector<int> order;

    ModuleCard* dragged = nullptr;
    int dragStartPosition = 0;
    int dragOffsetX = 0;
    int hovered = -1;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ChainView)
};
} // namespace LofiRack::UI
