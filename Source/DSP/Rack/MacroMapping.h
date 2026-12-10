#pragma once

#include <JuceHeader.h>

namespace LofiRack::Macros
{
/** AGE: adds an offset on top of the module's own value. A value of 0 still gets the offset. */
inline float applyAge (const float ownValue,
                       const float minimum,
                       const float maximum,
                       const float age01,
                       const float depth) noexcept
{
    return juce::jlimit (minimum, maximum, ownValue + age01 * depth * (maximum - minimum));
}

/** MAGNITUDE: scales how much of the effect is heard (0 = no effect, 1 = the module's own value). */
inline float applyMagnitude (const float ownValue, const float minimum, const float magnitude01) noexcept
{
    return minimum + (ownValue - minimum) * juce::jlimit (0.0f, 1.0f, magnitude01);
}
} // namespace LofiRack::Macros
