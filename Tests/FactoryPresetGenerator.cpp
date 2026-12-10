#include "RackTestHelpers.h"

#include "../Source/UI/Rack/RackPresets.h"

#include <catch2/catch_test_macros.hpp>

// Writes the factory presets into Assets/Rack/Presets, from where they are built into the plugin:
// LOFI_RACK_FACTORY_PRESETS=<repo>/Assets/Rack/Presets PluginProductTests "[.factory]"
// Every preset starts from the defaults; only the listed values change.

namespace
{
struct FactoryPreset
{
    const char* name;
    std::vector<int> order; // Playtime 0, Flux Machine 1, Tapestop 2, Pitch Dropout 3, Drifter 4
    std::vector<std::pair<const char*, float>> values;
};

const std::vector<FactoryPreset>& factoryPresets()
{
    static const std::vector<FactoryPreset> presets {
        { "Dusty Cassette", { 0, 1, 2, 3, 4 },
          { { "pt_on", 0 }, { "ts_on", 0 }, { "rack_age", 20 },
            { "fx_intensity", 60 }, { "fx_warble", 35 }, { "fx_flutter", 20 }, { "fx_saturate", 25 }, { "fx_noise", 15 }, { "fx_dark", 20 },
            { "pd_mode", 0 }, { "pd_chance", 25 }, { "pd_amount", 35 },
            { "dr_drift", 30 }, { "dr_ripple", 20 }, { "dr_dropout", 10 }, { "dr_hiss", 35 } } },

        { "Worn VHS", { 0, 1, 2, 3, 4 },
          { { "pt_on", 0 }, { "ts_on", 0 }, { "rack_age", 30 },
            { "fx_intensity", 80 }, { "fx_warble", 55 }, { "fx_flutter", 35 }, { "fx_dark", 35 }, { "fx_width", 70 },
            { "pd_mode", 3 }, { "pd_chance", 45 }, { "pd_amount", 55 }, { "pd_muffle", 25 }, { "pd_noiseAmt", 20 },
            { "dr_drift", 45 }, { "dr_ripple", 30 }, { "dr_dropout", 25 }, { "dr_hiss", 40 } } },

        { "Tape Echo Room", { 1, 0, 2, 3, 4 },
          { { "pd_on", 0 }, { "dr_on", 0 }, { "ts_on", 0 },
            { "pt_mix", 40 }, { "pt_feedback", 45 }, { "pt_tape1age", 30 }, { "pt_tape2age", 30 },
            { "fx_intensity", 40 }, { "fx_warble", 20 }, { "fx_saturate", 20 } } },

        { "Gentle Wobble", { 0, 1, 2, 3, 4 },
          { { "pt_on", 0 }, { "ts_on", 0 }, { "pd_on", 0 },
            { "fx_intensity", 50 }, { "fx_warble", 30 }, { "fx_flutter", 10 },
            { "dr_drift", 20 }, { "dr_ripple", 0 }, { "dr_dropout", 0 }, { "dr_hiss", 20 } } },

        { "Broken Walkman", { 0, 1, 2, 3, 4 },
          { { "pt_on", 0 }, { "rack_age", 45 },
            { "fx_intensity", 100 }, { "fx_warble", 70 }, { "fx_flutter", 60 }, { "fx_instability", 70 }, { "fx_saturate", 40 },
            { "ts_flux", 30 },
            { "pd_mode", 1 }, { "pd_chance", 60 }, { "pd_amount", 70 },
            { "dr_drift", 50 }, { "dr_dropout", 50 } } },

        { "Stop Button", { 0, 1, 2, 3, 4 },
          { { "pt_on", 0 }, { "pd_on", 0 }, { "dr_on", 0 },
            { "fx_intensity", 30 }, { "fx_warble", 15 },
            { "ts_flux", 20 }, { "ts_muffle", 15 } } },

        { "Old Reel Ghosts", { 3, 0, 1, 2, 4 },
          { { "fx_on", 0 }, { "ts_on", 0 }, { "rack_age", 25 },
            { "pd_mode", 4 }, { "pd_chance", 35 }, { "pd_amount", 45 }, { "pd_warble", 30 },
            { "pt_mix", 30 }, { "pt_feedback", 60 }, { "pt_spread", 90 },
            { "dr_drift", 35 }, { "dr_ripple", 25 }, { "dr_dropout", 15 }, { "dr_hiss", 40 } } },
    };

    return presets;
}
} // namespace

TEST_CASE ("Write the factory presets", "[.factory]")
{
    const juce::ScopedJuceInitialiser_GUI juceInitialiser;
    const auto folder = juce::File (juce::SystemStats::getEnvironmentVariable ("LOFI_RACK_FACTORY_PRESETS", {}));
    REQUIRE (folder != juce::File());

    LofiRackTests::RackHost host;
    LofiRack::UI::RackPresets presets (host.state, host.engine, folder);

    for (const auto& preset : factoryPresets())
    {
        presets.loadInit();

        for (const auto& [id, value] : preset.values)
            host.setParameter (id, value);

        REQUIRE (host.engine.setOrder (preset.order));
        REQUIRE (presets.save (preset.name));
    }
}
