#pragma once

#include "../Rack/ModuleInfo.h"

#include <optional>

namespace LofiRack::GenNames
{
/**
    Parses the Yum Audio gen~ parameter naming scheme into a host parameter spec:

    slider_<Name>_<Unit>_...          e.g. slider_Feedback_Percent_1_0
    list_<Name>_<Count>_<Choice>...   e.g. list_Tape1Speed_3_Slow_Normal_Fast
    toggle_<Name>_<Label>             e.g. toggle_Freeze_OffOn, toggle_Tape1_Enabled

    playhead_* and buffer_* are internal and return nothing.
*/
std::optional<ParameterSpec> parse (const juce::String& genName, float minimum, float maximum, float defaultValue);

/** "Tape1Speed" -> "Tape 1 Speed" */
juce::String toDisplayName (const juce::String& camelCaseName);

bool isPlayheadBpm (const juce::String& genName);
bool isPlayheadIsPlaying (const juce::String& genName);
} // namespace LofiRack::GenNames
