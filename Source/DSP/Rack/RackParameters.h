#pragma once

#include "ModuleInfo.h"

#include <vector>

namespace LofiRack::RackParameters
{
inline constexpr auto ageId = "rack_age";
inline constexpr auto magnitudeId = "rack_magnitude";

/** Version hint for all rack parameters (AU/VST3 parameter identity). */
inline constexpr int versionHint = 1;

/**
    Every original module parameter (with its module prefix), one power switch per module and
    the two global macros. Built from the module infos, so it always matches the modules.
*/
juce::AudioProcessorValueTreeState::ParameterLayout createLayout (const std::vector<const ModuleInfo*>& modules);

/** All host parameter IDs in layout order. */
juce::StringArray allParameterIds (const std::vector<const ModuleInfo*>& modules);
} // namespace LofiRack::RackParameters
