// Compiles the original Flux Machine panel with its own binary data, and wires it to the rack.
#include <JuceHeader.h>
#include <FluxMachineBinaryData.h>

#define BinaryData FluxMachineBinaryData
#include "LoFiFluxMachineUI.cpp"
#undef BinaryData

#include "../../Hosts/GenPanelWidgets.h"
#include "../../Hosts/PanelFactory.h"

namespace LofiRack::UI
{
namespace
{
class FluxMachineContent final : public juce::Component
{
public:
    FluxMachineContent (State& state, const ModuleInfo& info, ModuleVisuals& visuals)
        : widgets (state, info),
          ui (visuals.getScope(), widgets.sliders, widgets.buttons, widgets.comboBoxes, widgets.sliderLabels)
    {
        addAndMakeVisible (ui);
    }

    void resized() override { ui.setBounds (getLocalBounds()); }

private:
    GenPanelWidgets widgets;
    LoFiFluxMachineUI::UI ui;
};
} // namespace

std::unique_ptr<ModuleVisuals> createFluxMachineVisuals()
{
    // LoFiFluxMachineAudioProcessor: osciProcessor (2, 1); gen outputs 2, 3 -> scope inputs 0, 1.
    return std::make_unique<ModuleVisuals> (2, 1, std::vector<int> { 0, 1 });
}

std::unique_ptr<PanelHost> createFluxMachinePanel (State& state, const ModuleInfo& info, ModuleVisuals& visuals)
{
    // The original editor puts its preset bar in the top 9.3 % (PluginEditor::resized); the
    // INTENSITY tag reaches a little into it, so cut slightly less.
    return std::make_unique<PanelHost> (std::make_unique<FluxMachineContent> (state, info, visuals),
                                        LoFiFluxMachineUI::UI::getRatioWidthOverHeight(),
                                        0.082f);
}
} // namespace LofiRack::UI
