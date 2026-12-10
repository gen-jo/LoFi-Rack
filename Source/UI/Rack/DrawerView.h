#pragma once

#include "Widgets.h"

#include "../Hosts/PanelHost.h"
#include "../Hosts/RackVisuals.h"

#include <memory>

namespace LofiRack::UI
{
/** The full original panel of one module, with tabs for the others in chain order. */
class DrawerView final : public juce::Component,
                         private juce::Timer
{
public:
    static constexpr int tabsHeight = 46;

    DrawerView (juce::AudioProcessorValueTreeState& state, RackEngine& engine, RackVisuals& visuals);
    ~DrawerView() override;

    void open (ModuleId id);
    std::optional<ModuleId> getOpenModule() const noexcept { return current; }

    std::function<void()> onClose;

    void paint (juce::Graphics& g) override;
    void paintOverChildren (juce::Graphics& g) override;
    void resized() override;
    void mouseUp (const juce::MouseEvent& event) override;

private:
    void timerCallback() override;
    std::unique_ptr<PanelHost> createPanel (ModuleId id);
    juce::Rectangle<int> panelBounds() const;
    void layoutTabs();
    void paintTab (juce::Graphics& g, ModuleId id, juce::Rectangle<float> area, bool active, bool over, bool on) const;

    juce::AudioProcessorValueTreeState& state;
    RackEngine& engine;
    RackVisuals& visuals;
    std::optional<ModuleId> current;
    std::unique_ptr<PanelHost> panel;
    std::unique_ptr<PressButton> closeButton;
    std::vector<int> order;
    std::array<juce::Rectangle<int>, numModules> tabAreas;
    std::array<bool, numModules> powered {};
    int overTab = -1;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DrawerView)
};
} // namespace LofiRack::UI
