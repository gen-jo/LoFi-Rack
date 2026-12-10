#include "RackTestHelpers.h"

#include "../Source/DSP/Rack/RackState.h"
#include "../Source/UI/Hosts/RackVisuals.h"
#include "../Source/UI/Rack/ChainOrder.h"
#include "../Source/UI/Rack/RackView.h"

#include <catch2/catch_test_macros.hpp>

using namespace LofiRackTests;
using LofiRack::ModuleId;

namespace
{
/** The rack as the plugin has it, with the editor's view. */
struct RackUi
{
    RackUi() : visuals (host.engine), view (host.state, host.engine, visuals)
    {
        host.prepareToPlay (48000.0, 512);
    }

    RackHost host;
    LofiRack::UI::RackVisuals visuals;
    LofiRack::UI::RackView view;
};

juce::File snapshotDirectory()
{
    if (const auto fromEnvironment = juce::SystemStats::getEnvironmentVariable ("LOFI_RACK_SNAPSHOTS", {}); fromEnvironment.isNotEmpty())
        return juce::File (fromEnvironment);

    return juce::File::getSpecialLocation (juce::File::tempDirectory).getChildFile ("LoFiRackSnapshots");
}

void writeSnapshot (juce::Component& component, const juce::String& name)
{
    const auto image = component.createComponentSnapshot (component.getLocalBounds(), true, 2.0f);
    auto file = snapshotDirectory().getChildFile (name + ".png");
    file.getParentDirectory().createDirectory();
    file.deleteFile();
    juce::FileOutputStream stream (file);
    REQUIRE (stream.openedOk());
    REQUIRE (juce::PNGImageFormat().writeImageToStream (image, stream));
}
} // namespace

TEST_CASE ("moveInOrder moves one item and keeps the others in order", "[ui]")
{
    using LofiRack::UI::moveInOrder;

    CHECK (moveInOrder ({ 0, 1, 2, 3, 4 }, 0, 4) == std::vector<int> { 1, 2, 3, 4, 0 });
    CHECK (moveInOrder ({ 0, 1, 2, 3, 4 }, 4, 0) == std::vector<int> { 4, 0, 1, 2, 3 });
    CHECK (moveInOrder ({ 0, 1, 2, 3, 4 }, 1, 3) == std::vector<int> { 0, 2, 3, 1, 4 });
    CHECK (moveInOrder ({ 0, 1, 2, 3, 4 }, 2, 2) == std::vector<int> { 0, 1, 2, 3, 4 });
    CHECK (moveInOrder ({ 0, 1, 2, 3, 4 }, 5, 0) == std::vector<int> { 0, 1, 2, 3, 4 });
}

TEST_CASE ("Moving a card in the simple view sets the chain order of the rack", "[ui]")
{
    const juce::ScopedJuceInitialiser_GUI juceInitialiser;
    RackUi ui;

    ui.view.getChain().moveCard (0, 3); // Playtime after Pitch Dropout
    CHECK (ui.host.engine.getOrder() == std::vector<int> { 1, 2, 3, 0, 4 });

    ui.view.getChain().moveCard (4, 0); // Drifter first
    CHECK (ui.host.engine.getOrder() == std::vector<int> { 4, 1, 2, 3, 0 });

    // The cards follow the rack when the order comes from elsewhere (preset, host session).
    ui.host.engine.setOrder ({ 2, 0, 1, 4, 3 });
    ui.view.getChain().syncWithRack();
    auto& chain = ui.view.getChain();
    CHECK (chain.getCard (ModuleId::tapestop).getX() < chain.getCard (ModuleId::playtime).getX());
    CHECK (chain.getCard (ModuleId::drifter).getX() < chain.getCard (ModuleId::pitchDropout).getX());
}

TEST_CASE ("The rack state keeps parameters, power switches and chain order", "[ui][state]")
{
    const juce::ScopedJuceInitialiser_GUI juceInitialiser;
    RackHost source;
    source.setParameter ("pt_mix", 37.0f);
    source.setParameter ("rack_age", 64.0f);
    source.setParameter ("fx_on", 0.0f);
    source.setParameter ("pd_mode", 3.0f);
    source.engine.setOrder ({ 4, 3, 2, 1, 0 });

    const auto state = LofiRack::RackState::create (source.state, source.engine);

    RackHost target;
    REQUIRE (LofiRack::RackState::apply (state, target.state, target.engine));
    CHECK (target.getParameter ("pt_mix") == 37.0f);
    CHECK (target.getParameter ("rack_age") == 64.0f);
    CHECK (target.getParameter ("fx_on") == 0.0f);
    CHECK (target.getParameter ("pd_mode") == 3.0f);
    CHECK (target.engine.getOrder() == std::vector<int> { 4, 3, 2, 1, 0 });

    CHECK_FALSE (LofiRack::RackState::apply (juce::ValueTree ("Other"), target.state, target.engine));
}

TEST_CASE ("Presets save and load the rack state", "[ui][state]")
{
    const juce::ScopedJuceInitialiser_GUI juceInitialiser;
    const juce::TemporaryFile folder;
    RackHost host;
    LofiRack::UI::RackPresets presets (host.state, host.engine, folder.getFile());

    host.setParameter ("dr_drift", 81.0f);
    host.setParameter ("ts_on", 0.0f);
    host.engine.setOrder ({ 1, 0, 2, 3, 4 });
    REQUIRE (presets.save ("Dusty"));
    CHECK (presets.getCurrentName() == "Dusty");

    host.setParameter ("dr_drift", 20.0f);
    REQUIRE (presets.save ("Clean"));
    REQUIRE (presets.list().size() == 2);

    presets.loadInit();
    CHECK (host.getParameter ("dr_drift") == 50.0f);
    CHECK (host.getParameter ("ts_on") == 1.0f);
    CHECK (host.engine.getOrder() == std::vector<int> { 0, 1, 2, 3, 4 });

    REQUIRE (presets.load (folder.getFile().getChildFile ("Dusty.lofirack")));
    CHECK (host.getParameter ("dr_drift") == 81.0f);
    CHECK (host.getParameter ("ts_on") == 0.0f);
    CHECK (host.engine.getOrder() == std::vector<int> { 1, 0, 2, 3, 4 });

    // Clean < Dusty in the list: next from Dusty wraps around to Clean.
    REQUIRE (presets.step (1));
    CHECK (presets.getCurrentName() == "Clean");
    CHECK (host.getParameter ("dr_drift") == 20.0f);
}

// Renders the simple view and every drawer to PNG files for a visual check:
// LOFI_RACK_SNAPSHOTS=<folder> PluginProductTests "[.snapshot]"
TEST_CASE ("Render the rack views", "[.snapshot]")
{
    const juce::ScopedJuceInitialiser_GUI juceInitialiser;
    RackUi ui;

    // Some signal so the displays show something.
    juce::AudioBuffer<float> buffer (2, 512);
    juce::MidiBuffer midi;
    juce::Random random (3);

    for (auto block = 0; block < 300; ++block)
    {
        fillNoise (buffer, random, 0.3f);
        ui.host.processBlock (buffer, midi);
    }

    ui.host.setParameter ("pd_on", 1.0f);
    ui.host.setParameter ("fx_on", 0.0f);
    juce::MessageManager::getInstance()->runDispatchLoopUntil (200);

    for (auto id : { ModuleId::playtime, ModuleId::fluxMachine, ModuleId::tapestop, ModuleId::pitchDropout, ModuleId::drifter })
        ui.view.getChain().getCard (id).refreshScope();

    writeSnapshot (ui.view, "simple");

    const std::array<std::pair<ModuleId, const char*>, 5> drawers { { { ModuleId::playtime, "drawer-playtime" },
                                                                       { ModuleId::fluxMachine, "drawer-fluxmachine" },
                                                                       { ModuleId::tapestop, "drawer-tapestop" },
                                                                       { ModuleId::pitchDropout, "drawer-pitchdropout" },
                                                                       { ModuleId::drifter, "drawer-drifter" } } };

    for (const auto& [id, name] : drawers)
    {
        ui.view.openDrawer (id);
        juce::MessageManager::getInstance()->runDispatchLoopUntil (100);
        writeSnapshot (ui.view, name);
    }

    ui.view.closeDrawer();
}

TEST_CASE ("Import copies a preset into the preset folder and loads it", "[ui][state]")
{
    const juce::ScopedJuceInitialiser_GUI juceInitialiser;
    const juce::TemporaryFile folder, elsewhere;
    RackHost host;
    LofiRack::UI::RackPresets presets (host.state, host.engine, folder.getFile());
    LofiRack::UI::RackPresets other (host.state, host.engine, elsewhere.getFile());

    host.setParameter ("dr_drift", 64.0f);
    REQUIRE (other.save ("Shared"));
    host.setParameter ("dr_drift", 10.0f);
    REQUIRE (presets.save ("Shared"));

    const auto source = elsewhere.getFile().getChildFile ("Shared.lofirack");
    REQUIRE (presets.importFile (source));
    CHECK (host.getParameter ("dr_drift") == 64.0f);
    CHECK (presets.list().size() == 2);           // A different file with the same name gets a new name.
    CHECK (source.existsAsFile());

    REQUIRE (presets.importFile (source));
    CHECK (presets.list().size() == 2);           // The same file again is not copied twice.
}

TEST_CASE ("Factory presets are installed once", "[ui][state]")
{
    const juce::ScopedJuceInitialiser_GUI juceInitialiser;
    const juce::TemporaryFile folder;
    RackHost host;
    LofiRack::UI::RackPresets presets (host.state, host.engine, folder.getFile());

    presets.installFactoryPresets();
    const auto installed = presets.list();
    REQUIRE (installed.size() >= 6);

    for (const auto& file : installed)
        CHECK (presets.load (file));

    installed.getFirst().deleteFile();
    presets.installFactoryPresets();
    CHECK (presets.list().size() == installed.size() - 1);
}
