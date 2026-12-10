#pragma once

#include <JuceHeader.h>

#include <array>
#include <cmath>

namespace BA::PitchDropout
{

class TapeWarble
{
public:
    void prepare (double newSampleRate) noexcept
    {
        sampleRate = newSampleRate;
        phase = 0.0;
        writeIndex = 0;
        smoothedAmount = 0.0;
        delayLineLeft.fill (0.0f);
        delayLineRight.fill (0.0f);
    }

    void reset() noexcept
    {
        phase = 0.0;
        writeIndex = 0;
        smoothedAmount = 0.0;
        delayLineLeft.fill (0.0f);
        delayLineRight.fill (0.0f);
    }

    void processSample (float& left, float& right, double warbleAmount) noexcept
    {
        // Smooth the amount to avoid zipper noise and clicks on parameter changes
        constexpr double smoothCoeff = 0.9997;
        smoothedAmount = smoothedAmount * smoothCoeff + warbleAmount * (1.0 - smoothCoeff);

        // Advance LFO — ~2 Hz, matching the visual wobblePhase rate
        constexpr double lfoFreqHz = 2.0;
        phase += (lfoFreqHz * juce::MathConstants<double>::twoPi) / sampleRate;

        if (phase >= juce::MathConstants<double>::twoPi)
            phase -= juce::MathConstants<double>::twoPi;

        // LFO modulation — tape wow pitch drift
        // Max delay excursion: ~1.2ms at 100%
        const auto maxDelaySamples = sampleRate * 0.0012 * smoothedAmount;
        const auto modulation = (std::sin (phase) * 0.5 + 0.5) * maxDelaySamples;

        // Fixed base delay — always applied so toggling warble causes no phase jump
        const auto baseDelay = sampleRate * 0.0015;
        const auto totalDelay = baseDelay + modulation;

        // Write into delay line
        delayLineLeft[static_cast<std::size_t> (writeIndex)] = left;
        delayLineRight[static_cast<std::size_t> (writeIndex)] = right;

        // Read with fractional delay (linear interpolation)
        const auto readPos = static_cast<double> (writeIndex) - totalDelay;
        left = readInterpolated (delayLineLeft, readPos);
        right = readInterpolated (delayLineRight, readPos);

        writeIndex = (writeIndex + 1) % delayLineSize;
    }

    double getPhase() const noexcept { return phase; }

private:
    static constexpr int delayLineSize = 256;

    float readInterpolated (const std::array<float, delayLineSize>& line, double position) const noexcept
    {
        auto intPos = static_cast<int> (std::floor (position));
        const auto frac = static_cast<float> (position - intPos);

        intPos = ((intPos % delayLineSize) + delayLineSize) % delayLineSize;
        const auto nextPos = (intPos + 1) % delayLineSize;

        return line[static_cast<std::size_t> (intPos)] * (1.0f - frac)
             + line[static_cast<std::size_t> (nextPos)] * frac;
    }

    double sampleRate = 44100.0;
    double phase = 0.0;
    double smoothedAmount = 0.0;
    int writeIndex = 0;
    std::array<float, delayLineSize> delayLineLeft {};
    std::array<float, delayLineSize> delayLineRight {};
};

} // namespace BA::PitchDropout
