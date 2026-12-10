#pragma once

#include <JuceHeader.h>

#include <vector>

namespace LofiRack
{
/** The five fixed modules of the rack. The numeric value is the module's slot index. */
enum class ModuleId
{
    playtime = 0,
    fluxMachine,
    tapestop,
    pitchDropout,
    drifter
};

inline constexpr int numModules = 5;

/** Describes one host parameter of a module. The host parameter ID is <module prefix> + key. */
struct ParameterSpec
{
    enum class Kind
    {
        continuous,
        integer,
        choice,
        toggle
    };

    juce::String key;
    juce::String name;
    juce::String unit;
    Kind kind = Kind::continuous;
    float minimum = 0.0f;
    float maximum = 1.0f;
    float defaultValue = 0.0f;
    juce::StringArray choices;

    /** Step size of a continuous parameter (0 = none). */
    float interval = 0.0f;

    /** Unit or label token of the original DSP name (gen~: "Percent", "Notes", "Enabled", ...). */
    juce::String sourceUnit;

    /** Name of the parameter inside the original DSP (gen~ name, RNBO id or PD2 id). */
    juce::String sourceName;
};

/** A parameter that a global macro acts on. */
struct MacroTarget
{
    juce::String key;

    /** Fraction of the parameter range that a macro at 100 % adds (AGE only). */
    float depth = 1.0f;

    /** AGE only: offset = depth * age^curve. 1 = linear; above 1 the offset stays small at low AGE. */
    float curve = 1.0f;
};

struct ModuleInfo
{
    ModuleId id = ModuleId::playtime;
    juce::String prefix;
    juce::String displayName;
    std::vector<ParameterSpec> parameters;

    /** AGE adds an offset to these parameters inside the DSP only. */
    std::vector<MacroTarget> ageTargets;

    /** MAGNITUDE scales these parameters inside the DSP only. */
    std::vector<MacroTarget> magnitudeTargets;

    int indexOf (const juce::String& key) const noexcept
    {
        for (size_t i = 0; i < parameters.size(); ++i)
            if (parameters[i].key == key)
                return static_cast<int> (i);

        return -1;
    }
};

/** Host parameter ID of a module's power switch. */
inline juce::String powerParameterId (const ModuleInfo& info)
{
    return info.prefix + "on";
}

inline juce::String parameterId (const ModuleInfo& info, const ParameterSpec& spec)
{
    return info.prefix + spec.key;
}
} // namespace LofiRack
