#include "GenParameterNames.h"

namespace LofiRack::GenNames
{
namespace
{
juce::String unitSymbol (const juce::String& unit)
{
    if (unit == "Percent")
        return "%";

    if (unit == "dB")
        return "dB";

    if (unit == "Ms" || unit == "Time")
        return "ms";

    return {};
}
} // namespace

juce::String toDisplayName (const juce::String& camelCaseName)
{
    juce::String result;
    juce::juce_wchar previous = 0;

    for (const auto character : camelCaseName)
    {
        const auto startsWord = previous != 0
                             && ((juce::CharacterFunctions::isUpperCase (character) && ! juce::CharacterFunctions::isUpperCase (previous))
                                 || (juce::CharacterFunctions::isDigit (character) && ! juce::CharacterFunctions::isDigit (previous)));

        if (startsWord)
            result << ' ';

        result << juce::String::charToString (character);
        previous = character;
    }

    return result;
}

bool isPlayheadBpm (const juce::String& genName)
{
    return genName == "playhead_bpm";
}

bool isPlayheadIsPlaying (const juce::String& genName)
{
    return genName == "playhead_isPlaying";
}

std::optional<ParameterSpec> parse (const juce::String& genName,
                                    const float minimum,
                                    const float maximum,
                                    const float defaultValue)
{
    const auto parts = juce::StringArray::fromTokens (genName, "_", {});

    if (parts.size() < 2)
        return std::nullopt;

    const auto& type = parts[0];
    const auto& name = parts[1];

    ParameterSpec spec;
    spec.sourceName = genName;
    spec.key = name.toLowerCase();
    spec.name = toDisplayName (name);
    spec.minimum = minimum;
    spec.maximum = maximum;
    spec.defaultValue = juce::jlimit (minimum, maximum, defaultValue);

    if (type == "slider")
    {
        const auto unit = parts.size() > 2 ? parts[2] : juce::String();
        spec.unit = unitSymbol (unit);
        spec.sourceUnit = unit == "None" ? juce::String() : unit;

        // slider_<Name>_<Unit>_<step before point>_<step after point>, as the gen wrapper reads it.
        if (parts.size() >= 5)
            spec.interval = juce::jmax (0.0f, (parts[parts.size() - 2] + "." + parts[parts.size() - 1]).getFloatValue());

        spec.kind = unit == "Notes" ? ParameterSpec::Kind::integer : ParameterSpec::Kind::continuous;
        return spec;
    }

    if (type == "list")
    {
        const auto count = parts.size() > 2 ? parts[2].getIntValue() : 0;

        for (auto i = 0; i < count && 3 + i < parts.size(); ++i)
            spec.choices.add (toDisplayName (parts[3 + i]));

        if (spec.choices.size() != juce::roundToInt (maximum - minimum) + 1)
        {
            jassertfalse; // the name and the range of a gen~ list do not agree
            return std::nullopt;
        }

        spec.kind = ParameterSpec::Kind::choice;
        return spec;
    }

    if (type == "toggle")
    {
        const auto label = parts.size() > 2 ? parts[2] : juce::String();
        spec.sourceUnit = label;

        if (label == "Enabled")
        {
            spec.key << "on";
            spec.name << " On";
        }

        spec.kind = ParameterSpec::Kind::toggle;
        return spec;
    }

    return std::nullopt;
}
} // namespace LofiRack::GenNames
