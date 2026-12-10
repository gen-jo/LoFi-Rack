// Compiles the original Playtime V1 panel with its own binary data, and wires it to the rack.
#include <JuceHeader.h>
#include <PlaytimeBinaryData.h>

#define BinaryData PlaytimeBinaryData
#include "LoFiPlaytimeUI.cpp"
#undef BinaryData

#include "../../Hosts/GenPanelWidgets.h"
#include "../../Hosts/PanelFactory.h"

namespace LofiRack::UI
{
namespace
{
class PlaytimeContent final : public juce::Component
{
public:
    PlaytimeContent (State& state, const ModuleInfo& info, ModuleVisuals& visuals)
        : widgets (state, info),
          ui (visuals.getScope(), widgets.sliders, widgets.buttons, widgets.comboBoxes)
    {
        addAndMakeVisible (ui);
        ui.setStereoModeEnabled (true);
    }

    void resized() override { ui.setBounds (getLocalBounds()); }

private:
    GenPanelWidgets widgets;
    LoFiPlaytimeUI::UI ui;
};
} // namespace

std::unique_ptr<ModuleVisuals> createPlaytimeVisuals()
{
    // LoFiPlaytimeAudioProcessor: osciProcessor (2, 2); gen outputs 2, 3, 4, 5 -> scope inputs 1, 3, 0, 2.
    return std::make_unique<ModuleVisuals> (2, 2, std::vector<int> { 1, 3, 0, 2 });
}

std::unique_ptr<PanelHost> createPlaytimePanel (State& state, const ModuleInfo& info, ModuleVisuals& visuals)
{
    // The original editor puts its preset bar in the top 10.4 % (PluginEditor::resized).
    return std::make_unique<PanelHost> (std::make_unique<PlaytimeContent> (state, info, visuals),
                                        LoFiPlaytimeUI::UI::getRatioWidthOverHeight(),
                                        0.104f);
}
} // namespace LofiRack::UI
