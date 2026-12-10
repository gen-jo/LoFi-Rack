#pragma once

#include <JuceHeader.h>

namespace BA::PitchDropout
{
struct TickBlock
{
    double startTicks = 0.0;
    double ticksPerSample = 0.0;

    double tickAtSample (const int sampleIndex) const noexcept
    {
        return startTicks + ticksPerSample * static_cast<double> (sampleIndex);
    }
};

class TransportTickProvider
{
public:
    void prepare (double sampleRate) noexcept;
    void reset() noexcept;

    TickBlock beginBlock (const juce::AudioPlayHead* playHead, int numSamples);

    /** Rack addition: the next samples of the same host block, without reading the play head again. */
    TickBlock continueBlock (int numSamples) noexcept;

private:
    double sampleRate = 44100.0;
    double runningTicks = 0.0;
    double lastKnownBpm = 120.0;
    double lastTicksPerSample = 0.0;
};
} // namespace BA::PitchDropout
