#include "RackTestHelpers.h"

#include <catch2/catch_test_macros.hpp>

#include <iostream>

using namespace LofiRackTests;

namespace
{
juce::File goldenFile()
{
    return juce::File (LOFI_RACK_TESTS_DIR).getChildFile ("ParameterIds.golden.txt");
}

juce::StringArray currentIds()
{
    RackHost host;
    return LofiRack::RackParameters::allParameterIds (host.engine.getModuleInfos());
}
} // namespace

// Host parameter IDs must never change: hosts store automation and sessions by ID.
// If a change is intended, run the tests with tag [update-golden] and commit the new file.
TEST_CASE ("Host parameter IDs are stable", "[parameters]")
{
    const juce::ScopedJuceInitialiser_GUI juceInitialiser;

    const auto golden = goldenFile();
    REQUIRE (golden.existsAsFile());

    juce::StringArray expected;
    expected.addLines (golden.loadFileAsString().trim());

    CHECK (currentIds() == expected);
}

TEST_CASE ("Write the golden parameter ID file", "[.update-golden]")
{
    const juce::ScopedJuceInitialiser_GUI juceInitialiser;

    const auto ids = currentIds();
    REQUIRE (goldenFile().replaceWithText (ids.joinIntoString ("\n") + "\n"));
    std::cout << ids.joinIntoString ("\n") << std::endl;
}
