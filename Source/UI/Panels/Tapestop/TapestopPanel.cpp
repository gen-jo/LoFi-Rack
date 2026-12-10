// Compiles the original Tapestop panel with its own binary data, and wires it to the rack.
#include <JuceHeader.h>
#include <TapestopBinaryData.h>

#define BinaryData TapestopBinaryData
#include "LoFiTapestopUI.cpp"
#undef BinaryData

#include "../../Hosts/GenPanelWidgets.h"
#include "../../Hosts/PanelFactory.h"

namespace LofiRack::UI
{
namespace
{
class TapestopContent final : public juce::Component
{
public:
    TapestopContent (State& state, const ModuleInfo& info, ModuleVisuals& visuals)
        : widgets (state, info),
          ui (visuals.getScope(), widgets.sliders, widgets.buttons, widgets.comboBoxes)
    {
        addAndMakeVisible (ui);
    }

    void resized() override { ui.setBounds (getLocalBounds()); }

private:
    GenPanelWidgets widgets;
    LoFiTapestopUI::UI ui;
};
} // namespace

std::unique_ptr<ModuleVisuals> createTapestopVisuals()
{
    // LoFiTapestopAudioProcessor: osciProcessor (1, 1); gen output 2 -> scope input 0.
    return std::make_unique<ModuleVisuals> (1, 1, std::vector<int> { 0 });
}

std::unique_ptr<PanelHost> createTapestopPanel (State& state, const ModuleInfo& info, ModuleVisuals& visuals)
{
    // The original editor puts its preset bar in the top 12.5 % (PluginEditor::resized).
    return std::make_unique<PanelHost> (std::make_unique<TapestopContent> (state, info, visuals),
                                        LoFiTapestopUI::UI::getRatioWidthOverHeight(),
                                        0.125f);
}
} // namespace LofiRack::UI
