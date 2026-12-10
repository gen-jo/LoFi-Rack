#pragma once

#include <JuceHeader.h>

#include <cmath>
#include <cstdint>
#include <vector>

namespace BA::PitchDropout
{
inline bool approximatelyEqual (const double a, const double b, const double tolerance = 1.0e-12) noexcept
{
    return std::abs (a - b) <= tolerance;
}

inline double clip (const double value, const double minimum, const double maximum) noexcept
{
    return juce::jlimit (minimum, maximum, value);
}

inline double mix (const double a, const double b, const double amount) noexcept
{
    return a + (b - a) * amount;
}

inline double scale (const double value,
                     const double inputLow,
                     const double inputHigh,
                     const double outputLow,
                     const double outputHigh,
                     const double curve = 1.0) noexcept
{
    if (approximatelyEqual (inputLow, inputHigh))
        return outputLow;

    auto normalised = (value - inputLow) / (inputHigh - inputLow);

    if (! approximatelyEqual (curve, 1.0) && curve > 0.0)
    {
        const auto magnitude = std::pow (std::abs (normalised), curve);
        normalised = std::copysign (magnitude, normalised);
    }

    return outputLow + (outputHigh - outputLow) * normalised;
}

inline double msToSamples (const double milliseconds, const double sampleRate) noexcept
{
    return milliseconds * sampleRate * 0.001;
}

inline double sanitise (const double value) noexcept
{
    return std::abs (value) < 1.0e-30 ? 0.0 : value;
}

class WhiteNoise
{
public:
    explicit WhiteNoise (const std::uint64_t seed = 0x12345678ull) noexcept
        : state (seed != 0 ? seed : 0x9e3779b97f4a7c15ull)
    {
    }

    void reset (const std::uint64_t seed) noexcept
    {
        state = seed != 0 ? seed : 0x9e3779b97f4a7c15ull;
    }

    double next() noexcept
    {
        auto value = state;
        value ^= value >> 12;
        value ^= value << 25;
        value ^= value >> 27;
        state = value;

        const auto result = value * 2685821657736338717ull;
        constexpr auto scaleFactor = 1.0 / static_cast<double> (1ull << 53);
        const auto unit = static_cast<double> (result >> 11) * scaleFactor;
        return unit * 2.0 - 1.0;
    }

private:
    std::uint64_t state;
};

class ChangeDetector
{
public:
    void reset() noexcept
    {
        previous = 0.0;
        hasPrevious = false;
    }

    double process (const double input) noexcept
    {
        if (! hasPrevious)
        {
            previous = input;
            hasPrevious = true;
            return 0.0;
        }

        const auto delta = input - previous;
        previous = input;

        if (delta > 0.0)
            return 1.0;

        if (delta < 0.0)
            return -1.0;

        return 0.0;
    }

private:
    double previous = 0.0;
    bool hasPrevious = false;
};

class SlideSmoother
{
public:
    void reset (const double value = 0.0) noexcept
    {
        output = value;
    }

    double process (const double input, const double slideUp, const double slideDown) noexcept
    {
        const auto delta = input - output;
        const auto time = delta > 0.0 ? slideUp : slideDown;

        if (time <= 1.0)
        {
            output = input;
            return output;
        }

        output += delta / time;
        output = sanitise (output);
        return output;
    }

    double current() const noexcept
    {
        return output;
    }

private:
    double output = 0.0;
};

class PeriodicTrigger
{
public:
    void reset() noexcept
    {
        phase = 0.0;
    }

    bool process (const double periodInSamples) noexcept
    {
        const auto period = juce::jmax (1.0, periodInSamples);
        phase += 1.0;

        if (phase >= period)
        {
            phase -= period;
            return true;
        }

        return false;
    }

private:
    double phase = 0.0;
};

class LinearRamp
{
public:
    void reset (const double value = 0.0) noexcept
    {
        origin = value;
        destination = value;
        output = value;
        progress = 1.0;
        durationSamples = 1.0;
    }

    double process (const double target, const double timeInSamples) noexcept
    {
        const auto duration = juce::jmax (1.0, timeInSamples);

        if (! approximatelyEqual (target, destination))
        {
            origin = output;
            destination = target;
            progress = 0.0;
            durationSamples = duration;
        }
        else
        {
            durationSamples = duration;
        }

        if (progress < 1.0)
            progress = juce::jmin (1.0, progress + (1.0 / durationSamples));

        output = mix (origin, destination, progress);
        return output;
    }

private:
    double origin = 0.0;
    double destination = 0.0;
    double output = 0.0;
    double progress = 1.0;
    double durationSamples = 1.0;
};

class SineOscillator
{
public:
    void reset() noexcept
    {
        phase = 0.0;
    }

    double process (const double frequency, const double sampleRate) noexcept
    {
        const auto output = std::sin (juce::MathConstants<double>::twoPi * phase);

        if (sampleRate > 0.0)
        {
            phase += frequency / sampleRate;
            phase -= std::floor (phase);
        }

        return output;
    }

private:
    double phase = 0.0;
};

class TapeReadout
{
public:
    void prepare (const int maximumDelaySamples)
    {
        buffer.assign (static_cast<std::size_t> (maximumDelaySamples + 4), 0.0);
        reset();
    }

    void reset() noexcept
    {
        std::fill (buffer.begin(), buffer.end(), 0.0);
        writeIndex = 0;
    }

    double process (const double input, const double delaySamples) noexcept
    {
        const auto delayed = read (delaySamples);
        write (input);
        return delayed;
    }

private:
    double read (const double delaySamples) const noexcept
    {
        if (buffer.empty())
            return 0.0;

        const auto size = static_cast<int> (buffer.size());
        const auto delay = clip (delaySamples, 1.0, static_cast<double> (size - 2));
        auto readPosition = static_cast<double> (writeIndex) - delay;

        while (readPosition < 0.0)
            readPosition += static_cast<double> (size);

        const auto indexA = static_cast<int> (std::floor (readPosition));
        const auto indexB = (indexA + 1) % size;
        const auto fraction = readPosition - static_cast<double> (indexA);
        return mix (buffer[static_cast<std::size_t> (indexA)],
                    buffer[static_cast<std::size_t> (indexB)],
                    fraction);
    }

    void write (const double input) noexcept
    {
        if (buffer.empty())
            return;

        buffer[static_cast<std::size_t> (writeIndex)] = input;
        writeIndex = (writeIndex + 1) % static_cast<int> (buffer.size());
    }

    std::vector<double> buffer;
    int writeIndex = 0;
};

class ToneLowpass
{
public:
    void reset() noexcept
    {
        y1 = 0.0;
        y2 = 0.0;
    }

    double process (const double input, const double frequency, const double sampleRate) noexcept
    {
        if (sampleRate <= 0.0)
            return input;

        const auto clampedFrequency = clip (frequency, 0.0, sampleRate * 0.5);
        const auto coefficient = std::exp (-juce::MathConstants<double>::twoPi * clampedFrequency / sampleRate);

        y1 = input + coefficient * (y1 - input);
        y2 = y1 + coefficient * (y2 - y1);

        y1 = sanitise (y1);
        y2 = sanitise (y2);
        return y2;
    }

private:
    double y1 = 0.0;
    double y2 = 0.0;
};

struct EnvelopeResult
{
    double visual = 0.0;
    double modulation = 0.0;
};

struct EngineOutput
{
    float left = 0.0f;
    float right = 0.0f;
    float visualLeft = 0.0f;
    float visualRight = 0.0f;
};
} // namespace BA::PitchDropout
