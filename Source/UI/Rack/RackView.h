#pragma once

#include "ChainView.h"
#include "DrawerView.h"
#include "MacroStrip.h"
#include "RackHeader.h"
#include "RackPresets.h"

namespace LofiRack::UI
{
/** The complete rack window at its design size (1200 x 640); the editor scales it. */
class RackView final : public juce::Component
{
public:
    static constexpr int designWidth = 1200;
    static constexpr int designHeight = 640;

    RackView (juce::AudioProcessorValueTreeState& state, RackEngine& engine, RackVisuals& visuals);
    ~RackView() override;

    void openDrawer (ModuleId id);
    void closeDrawer();
    bool isDrawerOpen() const noexcept { return drawer.isVisible(); }

    ChainView& getChain() noexcept { return chain; }
    DrawerView& getDrawer() noexcept { return drawer; }
    RackPresets& getPresets() noexcept { return presets; }

    void paint (juce::Graphics& g) override;
    void resized() override;
    bool keyPressed (const juce::KeyPress& key) override;

private:
    RackPresets presets;
    RackHeader header;
    ChainView chain;
    MacroStrip macros;
    DrawerView drawer;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RackView)
};
} // namespace LofiRack::UI
