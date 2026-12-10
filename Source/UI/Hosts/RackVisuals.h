#pragma once

#include "ModuleVisuals.h"

#include "../../DSP/Rack/RackEngine.h"

#include <array>
#include <memory>

namespace BA::PitchDropout
{
class PitchDropoutVisualisationData;
}

namespace LofiRack::UI
{
/**
    Display data of all modules for the editor. Owned by the processor, so it lives as long as
    the rack; the editor only reads it.
*/
class RackVisuals
{
public:
    /** Connects a visual sink to each gen~ / RNBO module. Call before the rack is prepared. */
    explicit RackVisuals (RackEngine& engine);
    ~RackVisuals();

    /** nullptr for Pitch Dropout, which has its own visualisation data. */
    ModuleVisuals* get (ModuleId id) noexcept { return visuals[static_cast<size_t> (id)].get(); }

    const BA::PitchDropout::PitchDropoutVisualisationData& getPitchDropout() const noexcept { return *pitchDropout; }

private:
    RackEngine& engine;
    std::array<std::unique_ptr<ModuleVisuals>, numModules> visuals;
    const BA::PitchDropout::PitchDropoutVisualisationData* pitchDropout = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RackVisuals)
};
} // namespace LofiRack::UI
