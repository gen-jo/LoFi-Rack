#include "ModuleFactory.h"
#include "DrifterModule.h"
#include "GenModule.h"
#include "PitchDropoutModule.h"

namespace LofiRack
{
namespace
{
// AGE adds (AGE % x depth) of the parameter range on top of the module's own value:
// AGE 100 % = +50 % of each target's range.
// MAGNITUDE scales how much of the effect is heard; it never acts on Tapestop.
constexpr float fullAgeDepth = 0.5f;

// Flux Machine Saturate sounds like a distortion knob early: AGE adds only a little of it at low
// and middle AGE (50 % -> +5 % of the range) and up to +30 % at 100 %.
constexpr float fluxSaturateAgeDepth = 0.3f;
constexpr float fluxSaturateAgeCurve = 2.5f;

ModuleInfo makeInfo (const ModuleId id,
                     const char* prefix,
                     const char* displayName,
                     std::vector<MacroTarget> ageTargets,
                     std::vector<MacroTarget> magnitudeTargets)
{
    ModuleInfo info;
    info.id = id;
    info.prefix = prefix;
    info.displayName = displayName;
    info.ageTargets = std::move (ageTargets);
    info.magnitudeTargets = std::move (magnitudeTargets);
    return info;
}
} // namespace

std::vector<std::unique_ptr<LofiModule>> createRackModules()
{
    std::vector<std::unique_ptr<LofiModule>> modules;

    modules.push_back (std::make_unique<GenModule> (
        Gen::playtimeExport(),
        makeInfo (ModuleId::playtime, "pt_", "Playtime",
                  { { "tape1age", fullAgeDepth }, { "tape2age", fullAgeDepth } },
                  { { "mix" } })));

    modules.push_back (std::make_unique<GenModule> (
        Gen::fluxMachineExport(),
        makeInfo (ModuleId::fluxMachine, "fx_", "Flux Machine",
                  { { "noise", fullAgeDepth }, { "saturate", fluxSaturateAgeDepth, fluxSaturateAgeCurve }, { "dark", fullAgeDepth } },
                  { { "intensity" } })));

    modules.push_back (std::make_unique<GenModule> (
        Gen::tapestopExport(),
        makeInfo (ModuleId::tapestop, "ts_", "Tapestop",
                  { { "dust", fullAgeDepth }, { "muffle", fullAgeDepth } },
                  {})));

    auto pitchDropoutInfo = makeInfo (ModuleId::pitchDropout, "pd_", "Pitch Dropout 2",
                                      { { BA::PitchDropout::Parameters::Ids::muffle, fullAgeDepth },
                                        { BA::PitchDropout::Parameters::Ids::noiseAmount, fullAgeDepth } },
                                      // PD2's own Mix already scales all its intensities.
                                      { { BA::PitchDropout::Parameters::Ids::mix } });
    pitchDropoutInfo.parameters = PitchDropoutModule::createParameterSpecs();
    modules.push_back (std::make_unique<PitchDropoutModule> (std::move (pitchDropoutInfo)));

    modules.push_back (std::make_unique<DrifterModule> (
        makeInfo (ModuleId::drifter, "dr_", "LoFi Drifter",
                  { { "hiss", fullAgeDepth } },
                  { { "mix" } })));

    return modules;
}
} // namespace LofiRack
