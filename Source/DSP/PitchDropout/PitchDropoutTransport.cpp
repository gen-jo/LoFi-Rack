#include "PitchDropoutTransport.h"

namespace BA::PitchDropout
{
namespace
{
constexpr double ticksPerQuarterNote = 480.0;
}

void TransportTickProvider::prepare (const double newSampleRate) noexcept
{
    sampleRate = newSampleRate > 0.0 ? newSampleRate : 44100.0;
    reset();
}

void TransportTickProvider::reset() noexcept
{
    runningTicks = 0.0;
    lastKnownBpm = 120.0;
    lastTicksPerSample = 0.0;
}

TickBlock TransportTickProvider::beginBlock (const juce::AudioPlayHead* playHead, const int numSamples)
{
    TickBlock block;
    block.startTicks = runningTicks;
    block.ticksPerSample = lastKnownBpm * ticksPerQuarterNote / (60.0 * sampleRate);

    if (playHead != nullptr)
    {
        if (const auto position = playHead->getPosition())
        {
            if (const auto bpm = position->getBpm())
                lastKnownBpm = *bpm;

            if (const auto ppqPosition = position->getPpqPosition())
            {
                block.startTicks = *ppqPosition * ticksPerQuarterNote;
            }
            else if (const auto timeInSamples = position->getTimeInSamples())
            {
                block.startTicks = static_cast<double> (*timeInSamples) * lastKnownBpm * ticksPerQuarterNote / (60.0 * sampleRate);
            }

            const auto isPlaying = position->getIsPlaying();
            block.ticksPerSample = isPlaying ? lastKnownBpm * ticksPerQuarterNote / (60.0 * sampleRate) : 0.0;
        }
    }

    runningTicks = block.startTicks + block.ticksPerSample * static_cast<double> (numSamples);
    lastTicksPerSample = block.ticksPerSample;
    return block;
}

TickBlock TransportTickProvider::continueBlock (const int numSamples) noexcept
{
    TickBlock block;
    block.startTicks = runningTicks;
    block.ticksPerSample = lastTicksPerSample;
    runningTicks = block.startTicks + block.ticksPerSample * static_cast<double> (numSamples);
    return block;
}
} // namespace BA::PitchDropout
