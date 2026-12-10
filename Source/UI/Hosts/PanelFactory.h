#pragma once

#include "ModuleVisuals.h"
#include "PanelHost.h"

#include "../../DSP/Rack/ModuleInfo.h"

namespace BA::PitchDropout
{
class PitchDropoutVisualisationData;
}

namespace LofiRack::UI
{
using State = juce::AudioProcessorValueTreeState;

/** The original plugin panels, wired to the rack's host parameters. */
std::unique_ptr<PanelHost> createPlaytimePanel (State& state, const ModuleInfo& info, ModuleVisuals& visuals);
std::unique_ptr<PanelHost> createFluxMachinePanel (State& state, const ModuleInfo& info, ModuleVisuals& visuals);
std::unique_ptr<PanelHost> createTapestopPanel (State& state, const ModuleInfo& info, ModuleVisuals& visuals);
std::unique_ptr<PanelHost> createDrifterPanel (State& state, const ModuleInfo& info, ModuleVisuals& visuals);
std::unique_ptr<PanelHost> createPitchDropoutPanel (State& state,
                                                    const ModuleInfo& info,
                                                    const BA::PitchDropout::PitchDropoutVisualisationData& visualisation);

/** The visual sink of each gen~ / RNBO module, with the scope setup of the original plugin. */
std::unique_ptr<ModuleVisuals> createPlaytimeVisuals();
std::unique_ptr<ModuleVisuals> createFluxMachineVisuals();
std::unique_ptr<ModuleVisuals> createTapestopVisuals();
std::unique_ptr<ModuleVisuals> createDrifterVisuals();
} // namespace LofiRack::UI
