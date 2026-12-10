#include "RackVisuals.h"

#include "PanelFactory.h"

#include "../../DSP/Modules/PitchDropoutModule.h"

namespace LofiRack::UI
{
RackVisuals::RackVisuals (RackEngine& engineToUse)
    : engine (engineToUse)
{
    visuals[static_cast<size_t> (ModuleId::playtime)] = createPlaytimeVisuals();
    visuals[static_cast<size_t> (ModuleId::fluxMachine)] = createFluxMachineVisuals();
    visuals[static_cast<size_t> (ModuleId::tapestop)] = createTapestopVisuals();
    visuals[static_cast<size_t> (ModuleId::drifter)] = createDrifterVisuals();

    for (auto index = 0; index < engine.getNumModules(); ++index)
        engine.getModule (index).setVisualSink (visuals[static_cast<size_t> (index)].get());

    auto* pd = dynamic_cast<PitchDropoutModule*> (&engine.getModule (static_cast<int> (ModuleId::pitchDropout)));
    jassert (pd != nullptr);
    pitchDropout = &pd->getVisualisationData();
}

RackVisuals::~RackVisuals()
{
    for (auto index = 0; index < engine.getNumModules(); ++index)
        engine.getModule (index).setVisualSink (nullptr);
}
} // namespace LofiRack::UI
