#include "PitchDropoutEngine.h"

#include <array>

namespace BA::PitchDropout
{
namespace
{
constexpr int tapeDelayBufferSize = 44100;
constexpr int parameterSmoothSamples = 10000;
constexpr std::size_t seedStep = 0x9e3779b97f4a7c15ull;
constexpr double tapeHissOutputTrim = 0.56;
constexpr double loFiDigitalOutputTrim = 0.42;
constexpr double noiseFollowAttackMs = 2.0;
constexpr double noiseFollowReleaseMs = 45.0;
constexpr double inputFollowAttackMs = 0.1;
constexpr double inputFollowReleaseMs = 10.0;
constexpr double preDelayNoiseRatio = 0.7;

std::uint64_t makeSeed (const std::size_t value) noexcept
{
    return 0x123456789abcdef0ull + static_cast<std::uint64_t> (value) * static_cast<std::uint64_t> (seedStep);
}

double randomSigned (WhiteNoise& noise, const double minimum, const double maximum) noexcept
{
    return scale (noise.next(), -1.0, 1.0, minimum, maximum, 1.0);
}

double randomPositive (WhiteNoise& noise, const double minimum, const double maximum) noexcept
{
    return scale (std::abs (noise.next()), 0.0, 1.0, minimum, maximum, 1.0);
}

// Returns a 0..1 probability multiplier based on proximity to a musical grid.
// Peaks at 1.0 when exactly on a grid line, decays to a floor value between them.
// Uses 1/8th note grid (240 ticks at 480 PPQN) as the primary reference,
// with a secondary bias toward 1/4 notes (480 ticks).
double gridAffinity (const double ticks) noexcept
{
    constexpr double eighthNoteTicks = 240.0;
    constexpr double floor = 0.35; // minimum probability — keeps things organic

    // Distance to nearest 1/8th note grid line (0..0.5 of the grid period)
    const auto phase = std::fmod (std::abs (ticks), eighthNoteTicks) / eighthNoteTicks;
    const auto dist = phase < 0.5 ? phase : 1.0 - phase; // 0 = on grid, 0.5 = furthest away

    // Smooth proximity curve: raised cosine, so it's 1.0 on grid and decays smoothly
    const auto proximity = 0.5 + 0.5 * std::cos (dist * 2.0 * juce::MathConstants<double>::pi);

    // Slight extra boost when near a quarter note (every other 1/8th)
    const auto quarterPhase = std::fmod (std::abs (ticks), eighthNoteTicks * 2.0) / (eighthNoteTicks * 2.0);
    const auto quarterDist = quarterPhase < 0.5 ? quarterPhase : 1.0 - quarterPhase;
    const auto quarterBoost = 0.5 + 0.5 * std::cos (quarterDist * 2.0 * juce::MathConstants<double>::pi);

    // Blend: 70% 1/8th grid, 30% 1/4 grid, mapped to [floor..1.0]
    const auto raw = proximity * 0.7 + quarterBoost * 0.3;
    return floor + (1.0 - floor) * raw;
}

double quantizeTicksPerDivision (const int quantize) noexcept
{
    static constexpr std::array<double, 9> values { 120.0, 60.0, 120.0, 240.0, 480.0, 960.0, 1920.0, 3840.0, 7680.0 };
    return values[static_cast<std::size_t> (juce::jlimit (0, 8, quantize))];
}

class ParamSmooth
{
public:
    void reset() noexcept
    {
        smoothFade = 0;
        slideA.reset();
        slideB.reset();
    }

    std::pair<double, double> process (const double trigger, const double inputA, const double inputB) noexcept
    {
        if (trigger > 0.0)
            smoothFade = 0;

        auto slideTime = 0.0;

        if (smoothFade < parameterSmoothSamples)
        {
            ++smoothFade;
            slideTime = static_cast<double> (parameterSmoothSamples - smoothFade);
        }

        return { slideA.process (inputA, slideTime, slideTime),
                 slideB.process (inputB, slideTime, slideTime) };
    }

private:
    int smoothFade = 0;
    SlideSmoother slideA;
    SlideSmoother slideB;
};

class SmoothRandLfo
{
public:
    explicit SmoothRandLfo (const std::size_t seedOffset)
        : targetNoise (makeSeed (seedOffset))
    {
    }

    void reset() noexcept
    {
        trigger.reset();
        ramp.reset();
        currentTarget = 0.0;
    }

    double process (const double milliseconds, const double amount, const double sampleRate) noexcept
    {
        if (amount <= 0.0)
            return 0.0;

        const auto samplePeriod = juce::jmax (1.0, msToSamples (milliseconds, sampleRate));

        auto target = currentTarget;

        if (trigger.process (samplePeriod))
        {
            currentTarget = targetNoise.next();
            target = currentTarget;
        }

        return ramp.process (target, samplePeriod) * amount;
    }

private:
    WhiteNoise targetNoise;
    PeriodicTrigger trigger;
    LinearRamp ramp;
    double currentTarget = 0.0;
};

class RandomSpikeGenerator
{
public:
    explicit RandomSpikeGenerator (const std::size_t seedOffset)
        : intervalNoise (makeSeed (seedOffset + 1)),
          burstCountNoise (makeSeed (seedOffset + 2))
    {
    }

    void reset() noexcept
    {
        updateCounter.reset();
        updateRate = 1.0;
        burstCount = 0;
    }

    bool process (const double percent,
                  const double lowMin,
                  const double lowMax,
                  const double highMin,
                  const double highMax,
                  const int clusterMode,
                  const double sampleRate) noexcept
    {
        if (! updateCounter.process (juce::jmax (1.0, updateRate)))
            return false;

        const auto minimum = msToSamples (scale (percent, 0.0, 100.0, lowMin, highMin, 1.0), sampleRate);
        const auto maximum = msToSamples (scale (percent, 0.0, 100.0, lowMax, highMax, 1.0), sampleRate);

        if (clusterMode > 0)
        {
            if (burstCount > 0)
            {
                updateRate = randomPositive (intervalNoise, minimum * 0.15, maximum * 0.3);
                --burstCount;
            }
            else
            {
                updateRate = randomPositive (intervalNoise, minimum * 2.0, maximum * 4.0);
                burstCount = juce::jmax (0, static_cast<int> (std::floor (randomPositive (burstCountNoise, 2.0, 5.0))));
            }
        }
        else
        {
            updateRate = randomPositive (intervalNoise, minimum, maximum);
        }

        return true;
    }

private:
    WhiteNoise intervalNoise;
    WhiteNoise burstCountNoise;
    PeriodicTrigger updateCounter;
    double updateRate = 1.0;
    int burstCount = 0;
};

class CommonRetrigger
{
public:
    explicit CommonRetrigger (const std::size_t seedOffset)
        : spikeGenerator (seedOffset),
          burstTimerNoise (makeSeed (seedOffset + 10)),
          chanceNoise (makeSeed (seedOffset + 11))
    {
    }

    void reset() noexcept
    {
        spikeGenerator.reset();
        manualTriggerChange.reset();
        previousGridSlot = 0.0;
        burstRemain = 0;
        burstTimer = 0.0;
    }

    double process (const double chance,
                    const double lowMin,
                    const double lowMax,
                    const double highMin,
                    const double highMax,
                    const double manualTrigger,
                    const int clusterMode,
                    const double ticks,
                    const int quantize,
                    const double sampleRate) noexcept
    {
        auto triggerValue = clip (manualTriggerChange.process (manualTrigger), 0.0, 1.0);

        if (chance <= 0.0)
            return triggerValue;

        if (quantize > 0)
        {
            const auto ticksPerDiv = quantizeTicksPerDivision (quantize);
            const auto gridSlot = std::floor (ticks / ticksPerDiv);
            const auto gridCross = ! approximatelyEqual (gridSlot, previousGridSlot);
            previousGridSlot = gridSlot;

            if (gridCross && randomPositive (chanceNoise, 0.0, 100.0) < chance)
            {
                triggerValue += 1.0;

                if (clusterMode > 0)
                {
                    burstRemain = juce::jmax (0, static_cast<int> (std::floor (scale (chance, 0.0, 100.0, 1.0, 4.0, 1.0))));
                    burstTimer = msToSamples (randomPositive (burstTimerNoise, 8.0, 20.0), sampleRate);
                }
            }

            if (burstRemain > 0)
            {
                burstTimer -= 1.0;

                if (burstTimer <= 0.0)
                {
                    triggerValue += 1.0;
                    --burstRemain;
                    burstTimer = msToSamples (randomPositive (burstTimerNoise, 8.0, 20.0), sampleRate);
                }
            }
        }
        else
        {
            const auto spike = spikeGenerator.process (chance,
                                                       highMin,
                                                       highMax,
                                                       lowMin,
                                                       lowMax,
                                                       clusterMode,
                                                       sampleRate);

            // Apply musical grid affinity: spikes near beat subdivisions are more
            // likely to pass through, keeping the random feel but biasing toward
            // musically useful timing.
            if (spike)
            {
                const auto affinity = gridAffinity (ticks);
                if (randomPositive (affinityNoise, 0.0, 1.0) < affinity)
                    triggerValue += 1.0;
            }
        }

        return triggerValue;
    }

private:
    RandomSpikeGenerator spikeGenerator;
    WhiteNoise burstTimerNoise;
    WhiteNoise chanceNoise;
    WhiteNoise affinityNoise { makeSeed (12345) };
    ChangeDetector manualTriggerChange;
    double previousGridSlot = 0.0;
    int burstRemain = 0;
    double burstTimer = 0.0;
};

class PopRetrigger
{
public:
    explicit PopRetrigger (const std::size_t seedOffset)
        : spikeGenerator (seedOffset),
          spacingNoise (makeSeed (seedOffset + 10)),
          chanceNoise (makeSeed (seedOffset + 11))
    {
    }

    void reset() noexcept
    {
        spikeGenerator.reset();
        manualTriggerChange.reset();
        previousGridSlot = 0.0;
        burstRemain = 0;
        burstTimer = 0.0;
        burstSpacing = 0.0;
    }

    double process (const double chance,
                    const double lowMin,
                    const double lowMax,
                    const double highMin,
                    const double highMax,
                    const double manualTrigger,
                    const int clusterMode,
                    const double ticks,
                    const int quantize,
                    const double sampleRate) noexcept
    {
        auto triggerValue = clip (manualTriggerChange.process (manualTrigger), 0.0, 1.0);

        if (chance <= 0.0)
            return triggerValue;

        if (quantize > 0)
        {
            const auto ticksPerDiv = quantizeTicksPerDivision (quantize);
            const auto gridSlot = std::floor (ticks / ticksPerDiv);
            const auto gridCross = ! approximatelyEqual (gridSlot, previousGridSlot);
            previousGridSlot = gridSlot;

            if (gridCross && randomPositive (chanceNoise, 0.0, 100.0) < chance)
            {
                triggerValue += 1.0;

                burstRemain = juce::jmax (0, static_cast<int> (std::floor (scale (chance, 0.0, 100.0, 2.0, 7.0, 1.0))));
                burstSpacing = clusterMode > 0
                                 ? msToSamples (3.0, sampleRate)
                                 : msToSamples (randomPositive (spacingNoise, 6.0, 10.0), sampleRate);
                burstTimer = burstSpacing;
            }

            if (burstRemain > 0)
            {
                burstTimer -= 1.0;

                if (burstTimer <= 0.0)
                {
                    triggerValue += 1.0;
                    --burstRemain;

                    if (clusterMode > 0)
                        burstSpacing *= 1.6;

                    burstTimer = burstSpacing;
                }
            }
        }
        else
        {
            const auto spike = spikeGenerator.process (chance,
                                                       highMin,
                                                       highMax,
                                                       lowMin,
                                                       lowMax,
                                                       clusterMode,
                                                       sampleRate);

            if (spike)
            {
                const auto affinity = gridAffinity (ticks);
                if (randomPositive (affinityNoise, 0.0, 1.0) < affinity)
                    triggerValue += 1.0;
            }
        }

        return triggerValue;
    }

private:
    RandomSpikeGenerator spikeGenerator;
    WhiteNoise spacingNoise;
    WhiteNoise affinityNoise { makeSeed (54321) };
    WhiteNoise chanceNoise;
    ChangeDetector manualTriggerChange;
    double previousGridSlot = 0.0;
    int burstRemain = 0;
    double burstTimer = 0.0;
    double burstSpacing = 0.0;
};

class EnvAd
{
public:
    void reset() noexcept
    {
        state = State::idle;
        attackCounter = 0.0;
        releaseCounter = 0.0;
        attackSamples = 1.0;
        releaseSamples = 1.0;
        attackCurve = 1.0;
        releaseCurve = 1.0;
        output = 0.0;
    }

    double process (const bool trigger,
                    const double attackMilliseconds,
                    const double releaseMilliseconds,
                    const double newAttackCurve,
                    const double newReleaseCurve,
                    const double sampleRate) noexcept
    {
        if (trigger)
        {
            state = State::attack;
            attackCounter = 0.0;
            releaseCounter = 0.0;
            attackSamples = juce::jmax (1.0, msToSamples (attackMilliseconds, sampleRate));
            releaseSamples = juce::jmax (1.0, msToSamples (releaseMilliseconds, sampleRate));
            attackCurve = newAttackCurve;
            releaseCurve = newReleaseCurve;
            output = 0.0;
        }

        switch (state)
        {
            case State::idle:
                output = 0.0;
                break;

            case State::attack:
            {
                const auto progress = clip (attackCounter / attackSamples, 0.0, 1.0);
                output = clip (scale (progress, 0.0, 1.0, 0.0, 1.0, attackCurve), 0.0, 1.0);
                attackCounter += 1.0;

                if (attackCounter > attackSamples)
                {
                    state = State::release;
                    releaseCounter = 0.0;
                }

                break;
            }

            case State::release:
            {
                const auto progress = clip (1.0 - (releaseCounter / releaseSamples), 0.0, 1.0);
                output = clip (scale (progress, 0.0, 1.0, 0.0, 1.0, releaseCurve), 0.0, 1.0);
                releaseCounter += 1.0;

                if (releaseCounter > releaseSamples)
                {
                    state = State::idle;
                    output = 0.0;
                }

                break;
            }
        }

        return output;
    }

private:
    enum class State
    {
        idle,
        attack,
        release
    };

    State state = State::idle;
    double attackCounter = 0.0;
    double releaseCounter = 0.0;
    double attackSamples = 1.0;
    double releaseSamples = 1.0;
    double attackCurve = 1.0;
    double releaseCurve = 1.0;
    double output = 0.0;
};

class SettleFlutter
{
public:
    explicit SettleFlutter (const std::size_t shapeSeedOffset)
        : lfo (shapeSeedOffset + 40),
          rateNoise (makeSeed (shapeSeedOffset + 41)),
          depthNoise (makeSeed (shapeSeedOffset + 42)),
          decayNoise (makeSeed (shapeSeedOffset + 43))
    {
    }

    void reset() noexcept
    {
        lfo.reset();
        depth = 0.0;
    }

    void trigger (const double maxDepth, const double sampleRate) noexcept
    {
        trigger (maxDepth, 250.0, 4000.0, sampleRate);
    }

    void trigger (const double maxDepth, const double minDecayMs, const double maxDecayMs, const double sampleRate) noexcept
    {
        rate = randomPositive (rateNoise, 25.0, 140.0);
        depth = randomPositive (depthNoise, maxDepth * 0.1, maxDepth);
        const auto decayMs = randomPositive (decayNoise, minDecayMs, maxDecayMs);
        const auto decaySamples = juce::jmax (1.0, msToSamples (decayMs, sampleRate));
        decayCoeff = std::exp (-5.0 / decaySamples);
    }

    double process (const double sampleRate) noexcept
    {
        if (depth < 0.0003)
        {
            depth = 0.0;
            return 0.0;
        }

        depth *= decayCoeff;
        return lfo.process (rate, 1.0, sampleRate) * depth;
    }

private:
    SmoothRandLfo lfo;
    WhiteNoise rateNoise;
    WhiteNoise depthNoise;
    WhiteNoise decayNoise;
    double depth = 0.0;
    double rate = 80.0;
    double decayCoeff = 0.9999;
};

class NoiseLayer
{
public:
    explicit NoiseLayer (const std::size_t seedOffset)
        : baseNoise (makeSeed (seedOffset + 0)),
          crackleTimerNoise (makeSeed (seedOffset + 1)),
          crackleValueNoise (makeSeed (seedOffset + 2)),
          crackleGainNoise (makeSeed (seedOffset + 3)),
          popTimerNoise (makeSeed (seedOffset + 4)),
          popValueNoise (makeSeed (seedOffset + 5)),
          popGainNoise (makeSeed (seedOffset + 6))
    {
    }

    void reset() noexcept
    {
        hpState1 = 0.0;
        hpState2 = 0.0;
        lpState1 = 0.0;
        lpState2 = 0.0;
        lpState3 = 0.0;
        lpState4 = 0.0;
        pinkB0 = 0.0;
        pinkB1 = 0.0;
        pinkB2 = 0.0;
        crackleTimer = 0.0;
        crackleDecay = 0.0;
        crackleValue = 0.0;
        crackleGain = 0.0;
        popTimer = 0.0;
        popValue = 0.0;
        popDecay = 0.0;
        holdCounter = 0.0;
        holdValue = 0.0;
        signalSense.reset();
        signalGate.reset();
        noiseDriveFollower.reset();
    }

    double process (const double input,
                    const double env,
                    const double amount,
                    const int noiseType,
                    const double follow,
                    const double sampleRate) noexcept
    {
        const auto amountValue = std::pow (amount * 0.01, 2.0);
        const auto rawDrive = clip (env, 0.0, 1.0);
        const auto smoothedDrive = noiseDriveFollower.process (rawDrive,
                                                               msToSamples (noiseFollowAttackMs, sampleRate),
                                                               msToSamples (noiseFollowReleaseMs, sampleRate));
        const auto followAmount = follow * 0.01;
        const auto drive = (1.0 - followAmount) * 0.06 + smoothedDrive * followAmount;
        const auto sensed = signalSense.process (std::abs (input), 10.0, 300.0);
        const auto gated = signalGate.process (sensed > 0.001 ? 1.0 : 0.0,
                                               msToSamples (2.0, sampleRate),
                                               msToSamples (30.0, sampleRate));
        const auto signalFollow = mix (0.65, clip (sensed * 2.5, 0.0, 1.0), 0.35);
        const auto signalControl = gated * signalFollow;
        const auto n = baseNoise.next();

        auto output = 0.0;

        if (noiseType == 0)
        {
            pinkB0 = 0.99765 * pinkB0 + n * 0.0990460;
            pinkB1 = 0.96300 * pinkB1 + n * 0.2965164;
            pinkB2 = 0.57000 * pinkB2 + n * 1.0526913;
            const auto pink = (pinkB0 + pinkB1 + pinkB2 + n * 0.1848) * 0.11;

            const auto lpCoeff = std::exp (-juce::MathConstants<double>::twoPi * 6000.0 / sampleRate);
            lpState1 = pink + lpCoeff * (lpState1 - pink);
            const auto warm = std::tanh (lpState1 * 2.0) * 0.55;

            const auto bodyCoeff = std::exp (-juce::MathConstants<double>::twoPi * 250.0 / sampleRate);
            lpState2 = pink + bodyCoeff * (lpState2 - pink);
            const auto body = lpState2 * 0.2;

            output = (warm * drive + body * drive * drive) * amountValue * signalControl;
        }
        else if (noiseType == 1)
        {
            const auto hpCoeff = std::exp (-juce::MathConstants<double>::twoPi * 1500.0 / sampleRate);
            hpState1 = n + hpCoeff * (hpState1 - n);
            const auto hp = n - hpState1;

            const auto lpCoeff = std::exp (-juce::MathConstants<double>::twoPi * 7000.0 / sampleRate);
            lpState1 = hp + lpCoeff * (lpState1 - hp);
            lpState2 = lpState1 + lpCoeff * (lpState2 - lpState1);

            const auto hiss = std::tanh (lpState2 * 2.5) * 0.6;

            const auto rumbleCoeff = std::exp (-juce::MathConstants<double>::twoPi * 120.0 / sampleRate);
            lpState3 = n + rumbleCoeff * (lpState3 - n);
            const auto rumble = std::tanh (lpState3 * 1.5) * 0.15;

            output = (hiss * drive + rumble * drive * drive) * amountValue * signalControl * tapeHissOutputTrim;
        }
        else if (noiseType == 2)
        {
            const auto lpCoeff = std::exp (-juce::MathConstants<double>::twoPi * 5000.0 / sampleRate);
            lpState1 = n + lpCoeff * (lpState1 - n);
            lpState2 = lpState1 + lpCoeff * (lpState2 - lpState1);
            const auto hpCoeff = std::exp (-juce::MathConstants<double>::twoPi * 400.0 / sampleRate);
            hpState1 = lpState2 + hpCoeff * (hpState1 - lpState2);
            const auto surface = (lpState2 - hpState1) * 0.5;

            crackleTimer -= 1.0;
            if (crackleTimer <= 0.0)
            {
                crackleTimer = msToSamples (randomPositive (crackleTimerNoise, 3.0, 40.0) / juce::jmax (drive * 3.0, 0.3), sampleRate);
                crackleValue = crackleValueNoise.next() * scale (std::abs (crackleGainNoise.next()), 0.0, 1.0, 0.4, 1.0, 1.0);
                crackleGain = 1.0;
            }

            crackleGain *= 0.985;
            const auto crackle = crackleValue * crackleGain * 3.0;

            popTimer -= 1.0;
            if (popTimer <= 0.0)
            {
                popTimer = msToSamples (randomPositive (popTimerNoise, 50.0, 350.0) / juce::jmax (drive, 0.15), sampleRate);
                popValue = popValueNoise.next() * scale (std::abs (popGainNoise.next()), 0.0, 1.0, 0.7, 1.0, 1.0);
                popDecay = 1.0;
            }

            popDecay *= 0.993;
            const auto pop = popValue * popDecay * 6.0;
            const auto bed = std::tanh (surface * 2.5) * 0.5;
            const auto vinyl = bed + crackle + pop;

            output = vinyl * drive * amountValue * signalControl;
        }
        else
        {
            constexpr auto holdRate = 6.0;
            holdCounter += 1.0;

            if (holdCounter >= holdRate)
            {
                holdCounter = 0.0;
                holdValue = n;
            }

            constexpr auto bits = 32.0;
            const auto loFi = std::floor (holdValue * bits) / bits;
            const auto lpCoeff = std::exp (-juce::MathConstants<double>::twoPi * 5000.0 / sampleRate);
            lpState1 = loFi + lpCoeff * (lpState1 - loFi);
            const auto hpCoeff = std::exp (-juce::MathConstants<double>::twoPi * 800.0 / sampleRate);
            hpState1 = lpState1 + hpCoeff * (hpState1 - lpState1);
            const auto filtered = lpState1 - hpState1;

            output = filtered * drive * amountValue * 1.5 * signalControl * loFiDigitalOutputTrim;
        }

        return sanitise (output);
    }

private:
    WhiteNoise baseNoise;
    WhiteNoise crackleTimerNoise;
    WhiteNoise crackleValueNoise;
    WhiteNoise crackleGainNoise;
    WhiteNoise popTimerNoise;
    WhiteNoise popValueNoise;
    WhiteNoise popGainNoise;

    SlideSmoother signalSense;
    SlideSmoother signalGate;
    SlideSmoother noiseDriveFollower;

    double hpState1 = 0.0;
    double hpState2 = 0.0;
    double lpState1 = 0.0;
    double lpState2 = 0.0;
    double lpState3 = 0.0;
    double lpState4 = 0.0;
    double pinkB0 = 0.0;
    double pinkB1 = 0.0;
    double pinkB2 = 0.0;
    double crackleTimer = 0.0;
    double crackleDecay = 0.0;
    double crackleValue = 0.0;
    double crackleGain = 0.0;
    double popTimer = 0.0;
    double popValue = 0.0;
    double popDecay = 0.0;
    double holdCounter = 0.0;
    double holdValue = 0.0;
};

class ModeBase
{
public:
    virtual ~ModeBase() = default;
    virtual void reset() noexcept = 0;
    virtual EnvelopeResult process (const Parameters::Values& parameters,
                                    double adjustedAmount,
                                    double ticks,
                                    bool globalUpdate,
                                    double sampleRate) noexcept = 0;
};

class CassetteFluxMode final : public ModeBase
{
public:
    CassetteFluxMode (const std::size_t triggerSeedOffset, const std::size_t shapeSeedOffset)
        : retrigger (triggerSeedOffset + 0),
          attackNoise (makeSeed (shapeSeedOffset + 20)),
          releaseNoise (makeSeed (shapeSeedOffset + 21)),
          rangeNoise (makeSeed (shapeSeedOffset + 22)),
          lfo (shapeSeedOffset + 30),
          settle (shapeSeedOffset)
    {
    }

    void reset() noexcept override
    {
        retrigger.reset();
        stageA.reset();
        stageB.reset();
        lfo.reset();
        settle.reset();
        attackTime = 0.0;
        releaseTime = 0.0;
    }

    EnvelopeResult process (const Parameters::Values& parameters,
                            const double adjustedAmount,
                            const double ticks,
                            const bool,
                            const double sampleRate) noexcept override
    {
        const auto trigger = retrigger.process (parameters.chance, 250.0, 750.0, 1250.0, 3500.0,
                                                parameters.trigger, 1, ticks, parameters.quantize,
                                                sampleRate);

        auto value = 0.0;

        if (trigger > 0.0)
        {
            attackTime = randomSigned (attackNoise, msToSamples (25.0, sampleRate), msToSamples (140.0, sampleRate));
            auto r = std::abs (releaseNoise.next());
            releaseTime = msToSamples (mix (80.0, 1200.0, r * r), sampleRate);
            value = scale (std::abs (rangeNoise.next()), 0.0, 1.0,
                           scale (adjustedAmount, 0.0, 100.0, 0.02, 0.5, 1.0),
                           scale (adjustedAmount, 0.0, 100.0, 0.15, 1.0, 1.0),
                           1.0);
            settle.trigger (value * 0.25, sampleRate);
        }

        auto env = stageA.process (value, 0.0, releaseTime);
        env = stageB.process (env, attackTime, msToSamples (100.0, sampleRate));
        env *= scale (lfo.process (60.0, 1.0, sampleRate), -1.0, 1.0, 0.85, 1.0, 1.0);
        env = clip (env + settle.process (sampleRate), 0.0, 1.0);

        return { env, env * msToSamples (30.0, sampleRate) };
    }

private:
    CommonRetrigger retrigger;
    WhiteNoise attackNoise;
    WhiteNoise releaseNoise;
    WhiteNoise rangeNoise;
    SmoothRandLfo lfo;
    SettleFlutter settle;
    SlideSmoother stageA;
    SlideSmoother stageB;
    double attackTime = 0.0;
    double releaseTime = 0.0;
};

class HeavyDropMode final : public ModeBase
{
public:
    HeavyDropMode (const std::size_t triggerSeedOffset, const std::size_t shapeSeedOffset)
        : retrigger (triggerSeedOffset + 0),
          attackNoise (makeSeed (shapeSeedOffset + 20)),
          releaseNoise (makeSeed (shapeSeedOffset + 21)),
          rangeNoise (makeSeed (shapeSeedOffset + 22)),
          settle (shapeSeedOffset)
    {
    }

    void reset() noexcept override
    {
        retrigger.reset();
        stageA.reset();
        stageB.reset();
        settle.reset();
        attackTime = 0.0;
        releaseTime = 0.0;
    }

    EnvelopeResult process (const Parameters::Values& parameters,
                            const double adjustedAmount,
                            const double ticks,
                            const bool,
                            const double sampleRate) noexcept override
    {
        const auto trigger = retrigger.process (parameters.chance, 450.0, 1500.0, 2000.0, 4500.0,
                                                parameters.trigger, 0, ticks, parameters.quantize,
                                                sampleRate);

        auto value = 0.0;

        if (trigger > 0.0)
        {
            attackTime = msToSamples (30.0, sampleRate) * std::abs (attackNoise.next()) + msToSamples (5.0, sampleRate);
            auto r = std::abs (releaseNoise.next());
            releaseTime = msToSamples (mix (120.0, 900.0, r * r), sampleRate);
            value = scale (std::abs (rangeNoise.next()), 0.0, 1.0,
                           scale (adjustedAmount, 0.0, 100.0, 0.08, 0.8, 1.0),
                           scale (adjustedAmount, 0.0, 100.0, 0.35, 1.0, 1.0),
                           1.0);
            settle.trigger (value * 0.35, sampleRate);
        }

        auto env = stageA.process (value, 0.0, releaseTime);
        env = stageB.process (env, attackTime, 5000.0);
        env = clip (env * 1.75 + settle.process (sampleRate), 0.0, 1.0);

        return { env, env * msToSamples (20.0, sampleRate) };
    }

private:
    CommonRetrigger retrigger;
    WhiteNoise attackNoise;
    WhiteNoise releaseNoise;
    WhiteNoise rangeNoise;
    SettleFlutter settle;
    SlideSmoother stageA;
    SlideSmoother stageB;
    double attackTime = 0.0;
    double releaseTime = 0.0;
};

class DripletsMode final : public ModeBase
{
public:
    DripletsMode (const std::size_t triggerSeedOffset, const std::size_t shapeSeedOffset)
        : retrigger (triggerSeedOffset + 0),
          decayNoise (makeSeed (shapeSeedOffset + 20)),
          spikeNoise (makeSeed (shapeSeedOffset + 21)),
          settle (shapeSeedOffset)
    {
    }

    void reset() noexcept override
    {
        retrigger.reset();
        stageA.reset();
        stageB.reset();
        settle.reset();
        intensity = 0.0;
        envDecay = 0.0;
    }

    EnvelopeResult process (const Parameters::Values& parameters,
                            const double adjustedAmount,
                            const double ticks,
                            const bool globalUpdate,
                            const double sampleRate) noexcept override
    {
        if (globalUpdate)
            intensity = scale (adjustedAmount, 0.0, 100.0, 0.0, 1.0, 1.0);

        const auto trigger = retrigger.process (parameters.chance, 30.0, 50.0, 250.0, 750.0,
                                                parameters.trigger, 1, ticks, parameters.quantize,
                                                sampleRate);

        auto value = 0.0;

        if (trigger > 0.0)
        {
            auto r = std::abs (decayNoise.next());
            envDecay = msToSamples (mix (1.0, 35.0, r * r), sampleRate);
            value = spikeNoise.next() * 10.0 * intensity;

            if (parameters.trigger > 0.0)
                value = intensity * 10.0;

            settle.trigger (std::abs (value) * 0.02, sampleRate);
        }

        auto env = stageA.process (value, 1.0, envDecay);
        env = stageB.process (env, msToSamples (25.0, sampleRate), 0.0) * 0.8;
        env += settle.process (sampleRate);
        return { env, env * msToSamples (10.0, sampleRate) };
    }

private:
    PopRetrigger retrigger;
    WhiteNoise decayNoise;
    WhiteNoise spikeNoise;
    SettleFlutter settle;
    SlideSmoother stageA;
    SlideSmoother stageB;
    double intensity = 0.0;
    double envDecay = 0.0;
};

class BrokenVhsMode final : public ModeBase
{
public:
    BrokenVhsMode (const std::size_t triggerSeedOffset, const std::size_t shapeSeedOffset)
        : retrigger (triggerSeedOffset + 0),
          envAttackNoise (makeSeed (shapeSeedOffset + 20)),
          rangeNoise (makeSeed (shapeSeedOffset + 21)),
          randRateNoise (makeSeed (shapeSeedOffset + 22)),
          randMinNoise (makeSeed (shapeSeedOffset + 23)),
          randMaxNoise (makeSeed (shapeSeedOffset + 24)),
          releaseNoise (makeSeed (shapeSeedOffset + 25)),
          lfo (shapeSeedOffset + 30),
          settle (shapeSeedOffset)
    {
    }

    void reset() noexcept override
    {
        retrigger.reset();
        stageA.reset();
        stageB.reset();
        lfo.reset();
        settle.reset();
        envAttack = 0.0;
        envRelease = 250.0;
        randRate = 0.0;
        randMin = 0.9;
        randMax = 1.0;
    }

    EnvelopeResult process (const Parameters::Values& parameters,
                            const double adjustedAmount,
                            const double ticks,
                            const bool,
                            const double sampleRate) noexcept override
    {
        const auto trigger = retrigger.process (parameters.chance, 250.0, 850.0, 2000.0, 3500.0,
                                                parameters.trigger, 1, ticks, parameters.quantize,
                                                sampleRate);

        auto value = 0.0;

        if (trigger > 0.0)
        {
            envAttack = randomSigned (envAttackNoise, msToSamples (30.0, sampleRate), msToSamples (400.0, sampleRate));
            value = scale (std::abs (rangeNoise.next()), 0.0, 1.0,
                           scale (adjustedAmount, 0.0, 100.0, 0.04, 0.45, 1.0),
                           scale (adjustedAmount, 0.0, 100.0, 0.08, 1.0, 1.0),
                           1.0);
            randRate = randomSigned (randRateNoise, 4.0, 18.0);
            randMin = randomSigned (randMinNoise, 0.8, 1.0);
            randMax = randomSigned (randMaxNoise, 1.0, 1.35);
            auto r = std::abs (releaseNoise.next());
            envRelease = mix (150.0, 800.0, r * r);
            settle.trigger (value * 0.3, sampleRate);
        }

        auto env = stageA.process (value, 1.0, envAttack);
        env *= scale (lfo.process (randRate, 1.0, sampleRate), -1.0, 1.0, randMin, randMax, 1.0);
        env = stageB.process (env, 500.0, envRelease);
        env = clip (env + settle.process (sampleRate), 0.0, 1.25);

        return { clip (env, 0.0, 1.0), env * msToSamples (60.0, sampleRate) };
    }

private:
    CommonRetrigger retrigger;
    WhiteNoise envAttackNoise;
    WhiteNoise rangeNoise;
    WhiteNoise randRateNoise;
    WhiteNoise randMinNoise;
    WhiteNoise randMaxNoise;
    WhiteNoise releaseNoise;
    SmoothRandLfo lfo;
    SettleFlutter settle;
    SlideSmoother stageA;
    SlideSmoother stageB;
    double envAttack = 0.0;
    double envRelease = 250.0;
    double randRate = 7.0;
    double randMin = 0.9;
    double randMax = 1.0;
};

class VintagePlayerMode final : public ModeBase
{
public:
    VintagePlayerMode (const std::size_t triggerSeedOffset, const std::size_t shapeSeedOffset)
        : retrigger (triggerSeedOffset + 0),
          envAttackNoise (makeSeed (shapeSeedOffset + 20)),
          rndAttackNoise (makeSeed (shapeSeedOffset + 21)),
          modRateNoise (makeSeed (shapeSeedOffset + 22)),
          modAmountNoise (makeSeed (shapeSeedOffset + 23)),
          rangeNoise (makeSeed (shapeSeedOffset + 24)),
          releaseNoise (makeSeed (shapeSeedOffset + 25)),
          lfo (shapeSeedOffset + 30),
          settle (shapeSeedOffset)
    {
    }

    void reset() noexcept override
    {
        retrigger.reset();
        envSlide.reset();
        attackSmoother.reset();
        modulationOscillator.reset();
        lfo.reset();
        settle.reset();
        randomAttack = 0.0;
        envRelease = 0.0;
        modulationRate = 1.0;
        modulationAmount = 0.5;
    }

    EnvelopeResult process (const Parameters::Values& parameters,
                            const double adjustedAmount,
                            const double ticks,
                            const bool,
                            const double sampleRate) noexcept override
    {
        const auto trigger = retrigger.process (parameters.chance, 250.0, 1000.0, 2000.0, 3500.0,
                                                parameters.trigger, 1, ticks, parameters.quantize,
                                                sampleRate);

        auto value = 0.0;

        if (trigger > 0.0)
        {
            juce::ignoreUnused (randomSigned (envAttackNoise, msToSamples (45.0, sampleRate), msToSamples (250.0, sampleRate)));
            randomAttack = randomSigned (rndAttackNoise, msToSamples (1.0, sampleRate), msToSamples (50.0, sampleRate));
            modulationRate = randomSigned (modRateNoise, 0.5, 5.0);
            modulationAmount = randomSigned (modAmountNoise, 0.3, 1.0);
            auto r = std::abs (releaseNoise.next());
            envRelease = msToSamples (mix (120.0, 800.0, r * r), sampleRate);
            value = scale (std::abs (rangeNoise.next()), 0.0, 1.0,
                           scale (adjustedAmount, 0.0, 100.0, 0.04, 0.45, 1.0),
                           scale (adjustedAmount, 0.0, 100.0, 0.08, 1.0, 1.0),
                           1.0);
            settle.trigger (value * 0.2, sampleRate);
        }

        auto env = envSlide.process (value, 0.0, envRelease);
        env *= std::abs (modulationOscillator.process (modulationRate, sampleRate) * modulationAmount);
        env = attackSmoother.process (env, randomAttack, msToSamples (2.0, sampleRate)) * 1.25;
        env *= scale (lfo.process (80.0, 1.0, sampleRate), -1.0, 1.0, 0.1, 1.0, 1.0) * 1.25;
        env = clip (env + settle.process (sampleRate), 0.0, 1.0);

        return { env, env * msToSamples (35.0, sampleRate) };
    }

private:
    CommonRetrigger retrigger;
    WhiteNoise envAttackNoise;
    WhiteNoise rndAttackNoise;
    WhiteNoise modRateNoise;
    WhiteNoise modAmountNoise;
    WhiteNoise rangeNoise;
    WhiteNoise releaseNoise;
    SmoothRandLfo lfo;
    SettleFlutter settle;
    SineOscillator modulationOscillator;
    SlideSmoother envSlide;
    SlideSmoother attackSmoother;
    double randomAttack = 0.0;
    double envRelease = 0.0;
    double modulationRate = 1.0;
    double modulationAmount = 0.5;
};

class PyramidMode final : public ModeBase
{
public:
    PyramidMode (const std::size_t triggerSeedOffset, const std::size_t shapeSeedOffset)
        : retrigger (triggerSeedOffset + 0),
          attackNoise (makeSeed (shapeSeedOffset + 20)),
          releaseNoise (makeSeed (shapeSeedOffset + 21)),
          attackShapeNoise (makeSeed (shapeSeedOffset + 22)),
          releaseShapeNoise (makeSeed (shapeSeedOffset + 23)),
          envAmountNoise (makeSeed (shapeSeedOffset + 24)),
          randMinNoise (makeSeed (shapeSeedOffset + 25)),
          randMaxNoise (makeSeed (shapeSeedOffset + 26)),
          lfo (shapeSeedOffset + 30),
          settle (shapeSeedOffset)
    {
    }

    void reset() noexcept override
    {
        retrigger.reset();
        env.reset();
        releaseSmoother.reset();
        lfo.reset();
        settle.reset();
        attackTime = 200.0;
        releaseTime = 550.0;
        attackShape = 2.0;
        releaseShape = 6.0;
        envAmount = 0.1;
        randMin = 0.7;
        randMax = 1.0;
    }

    EnvelopeResult process (const Parameters::Values& parameters,
                            const double adjustedAmount,
                            const double ticks,
                            const bool,
                            const double sampleRate) noexcept override
    {
        const auto trigger = retrigger.process (parameters.chance, 750.0, 2000.0, 2500.0, 4500.0,
                                                parameters.trigger, 0, ticks, parameters.quantize,
                                                sampleRate);

        if (trigger > 0.0)
        {
            attackTime = randomSigned (attackNoise, 120.0, 750.0);
            auto r = std::abs (releaseNoise.next());
            releaseTime = mix (400.0, 3500.0, r * r);
            attackShape = randomSigned (attackShapeNoise, 1.5, 6.0);
            releaseShape = randomSigned (releaseShapeNoise, 4.0, 22.0);
            envAmount = scale (std::abs (envAmountNoise.next()), 0.0, 1.0,
                               scale (adjustedAmount, 0.0, 100.0, 0.08, 0.7, 1.0),
                               scale (adjustedAmount, 0.0, 100.0, 0.2, 1.0, 1.0),
                               1.0);
            randMin = randomSigned (randMinNoise, 0.6, 1.0);
            randMax = randomSigned (randMaxNoise, 1.0, 1.4);
            settle.trigger (envAmount * 0.25, sampleRate);
        }

        auto value = env.process (trigger > 0.0, attackTime, releaseTime, attackShape, releaseShape, sampleRate);
        value *= envAmount * scale (lfo.process (35.0, 1.0, sampleRate), -1.0, 1.0, randMin, randMax, 1.0);
        value = releaseSmoother.process (value, 0.0, msToSamples (25.0, sampleRate));
        value = clip (value + settle.process (sampleRate), 0.0, 1.0);

        return { value, value * msToSamples (30.0, sampleRate) };
    }

private:
    CommonRetrigger retrigger;
    WhiteNoise attackNoise;
    WhiteNoise releaseNoise;
    WhiteNoise attackShapeNoise;
    WhiteNoise releaseShapeNoise;
    WhiteNoise envAmountNoise;
    WhiteNoise randMinNoise;
    WhiteNoise randMaxNoise;
    SmoothRandLfo lfo;
    SettleFlutter settle;
    EnvAd env;
    SlideSmoother releaseSmoother;
    double attackTime = 200.0;
    double releaseTime = 550.0;
    double attackShape = 2.0;
    double releaseShape = 6.0;
    double envAmount = 0.1;
    double randMin = 0.7;
    double randMax = 1.0;
};

// Ghost Drift — a long, gentle dropout that swells in and fades out slowly,
// like a tape machine gradually losing contact then recovering.  Uses an AD
// envelope so the shape is clearly a dropout event (not just ambient drift),
// but with very long attack/release times and moderate depth so it reads as
// a dreamy, drawn-out loss of signal rather than a sharp glitch.
class SlowDriftMode final : public ModeBase
{
public:
    SlowDriftMode (const std::size_t triggerSeedOffset, const std::size_t shapeSeedOffset)
        : retrigger (triggerSeedOffset + 0),
          attackNoise (makeSeed (shapeSeedOffset + 20)),
          releaseNoise (makeSeed (shapeSeedOffset + 21)),
          rangeNoise (makeSeed (shapeSeedOffset + 22)),
          attackShapeNoise (makeSeed (shapeSeedOffset + 23)),
          releaseShapeNoise (makeSeed (shapeSeedOffset + 24)),
          lfo (shapeSeedOffset + 30),
          settle (shapeSeedOffset)
    {
    }

    void reset() noexcept override
    {
        retrigger.reset();
        env.reset();
        outputSmoother.reset();
        lfo.reset();
        settle.reset();
        envAmount = 0.0;
        attackTime = 800.0;
        releaseTime = 3000.0;
        attackShape = 2.5;
        releaseShape = 4.0;
    }

    EnvelopeResult process (const Parameters::Values& parameters,
                            const double adjustedAmount,
                            const double ticks,
                            const bool,
                            const double sampleRate) noexcept override
    {
        const auto trigger = retrigger.process (parameters.chance, 3000.0, 5000.0, 6000.0, 10000.0,
                                                parameters.trigger, 0, ticks, parameters.quantize,
                                                sampleRate);

        if (trigger > 0.0)
        {
            attackTime = randomSigned (attackNoise, 400.0, 1500.0);
            auto r = std::abs (releaseNoise.next());
            releaseTime = mix (1500.0, 6000.0, r * r);
            attackShape = randomSigned (attackShapeNoise, 1.5, 4.0);
            releaseShape = randomSigned (releaseShapeNoise, 3.0, 10.0);
            envAmount = scale (std::abs (rangeNoise.next()), 0.0, 1.0,
                               scale (adjustedAmount, 0.0, 100.0, 0.1, 0.55, 1.0),
                               scale (adjustedAmount, 0.0, 100.0, 0.3, 1.0, 1.0),
                               1.0);
            settle.trigger (envAmount * 0.12, 1500.0, 6000.0, sampleRate);
        }

        auto value = env.process (trigger > 0.0, attackTime, releaseTime, attackShape, releaseShape, sampleRate);
        value *= envAmount;

        // Gentle slow LFO adds organic wavering inside the dropout
        value *= scale (lfo.process (55.0, 1.0, sampleRate), -1.0, 1.0, 0.75, 1.15, 1.0);

        value = outputSmoother.process (value, 0.0, msToSamples (40.0, sampleRate));
        value = clip (value + settle.process (sampleRate), 0.0, 1.0);

        return { value, value * msToSamples (40.0, sampleRate) };
    }

private:
    CommonRetrigger retrigger;
    WhiteNoise attackNoise;
    WhiteNoise releaseNoise;
    WhiteNoise rangeNoise;
    WhiteNoise attackShapeNoise;
    WhiteNoise releaseShapeNoise;
    SmoothRandLfo lfo;
    SettleFlutter settle;
    EnvAd env;
    SlideSmoother outputSmoother;
    double envAmount = 0.0;
    double attackTime = 800.0;
    double releaseTime = 3000.0;
    double attackShape = 2.5;
    double releaseShape = 4.0;
};

class ChannelModes
{
public:
    ChannelModes (const std::size_t triggerSeedOffset, const std::size_t shapeSeedOffset)
        : cassetteFlux (triggerSeedOffset + 0, shapeSeedOffset + 0),
          heavyDrop (triggerSeedOffset + 100, shapeSeedOffset + 100),
          driplets (triggerSeedOffset + 200, shapeSeedOffset + 200),
          brokenVhs (triggerSeedOffset + 300, shapeSeedOffset + 300),
          vintagePlayer (triggerSeedOffset + 400, shapeSeedOffset + 400),
          pyramid (triggerSeedOffset + 500, shapeSeedOffset + 500),
          slowDrift (triggerSeedOffset + 700, shapeSeedOffset + 700)
    {
    }

    void reset() noexcept
    {
        cassetteFlux.reset();
        heavyDrop.reset();
        driplets.reset();
        brokenVhs.reset();
        vintagePlayer.reset();
        pyramid.reset();
        slowDrift.reset();
    }

    EnvelopeResult process (const Parameters::Values& parameters,
                            const double adjustedAmount,
                            const double ticks,
                            const bool globalUpdate,
                            const double sampleRate) noexcept
    {
        if (adjustedAmount <= 0.0)
            return {};

        switch (juce::jlimit (0, 6, parameters.mode))
        {
            case 0: return cassetteFlux.process (parameters, adjustedAmount, ticks, globalUpdate, sampleRate);
            case 1: return heavyDrop.process (parameters, adjustedAmount, ticks, globalUpdate, sampleRate);
            case 2: return driplets.process (parameters, adjustedAmount, ticks, globalUpdate, sampleRate);
            case 3: return brokenVhs.process (parameters, adjustedAmount, ticks, globalUpdate, sampleRate);
            case 4: return vintagePlayer.process (parameters, adjustedAmount, ticks, globalUpdate, sampleRate);
            case 5: return pyramid.process (parameters, adjustedAmount, ticks, globalUpdate, sampleRate);
            case 6: return slowDrift.process (parameters, adjustedAmount, ticks, globalUpdate, sampleRate);
            default: break;
        }

        return {};
    }

private:
    CassetteFluxMode cassetteFlux;
    HeavyDropMode heavyDrop;
    DripletsMode driplets;
    BrokenVhsMode brokenVhs;
    VintagePlayerMode vintagePlayer;
    PyramidMode pyramid;
    SlowDriftMode slowDrift;
};
} // namespace

class PitchDropoutEngine::Impl
{
public:
    Impl()
        : leftModes (1000, 1000),
          rightModes (1000, 2000),
          leftNoise (3000),
          rightNoise (4000)
    {
    }

    void prepare (const double newSampleRate)
    {
        sampleRate = newSampleRate > 0.0 ? newSampleRate : 44100.0;
        leftTape.prepare (tapeDelayBufferSize);
        rightTape.prepare (tapeDelayBufferSize);
        reset();
    }

    void reset() noexcept
    {
        globalCounter.reset();
        leftModes.reset();
        rightModes.reset();
        leftParamSmooth.reset();
        rightParamSmooth.reset();
        leftClickSmooth.reset();
        rightClickSmooth.reset();
        leftTape.reset();
        rightTape.reset();
        leftNoise.reset();
        rightNoise.reset();
        leftFilter.reset();
        rightFilter.reset();
        leftInputEnvFollower.reset();
        rightInputEnvFollower.reset();

        for (auto& detector : parameterDetectors)
            detector.reset();
    }

    EngineOutput processSample (const float leftInput,
                                const float rightInput,
                                const double ticks,
                                const Parameters::Values& parameters) noexcept
    {
        const auto adjustedAmount = parameters.amount;
        const auto pitchDepth = clip (parameters.pitchAmount * 0.01, 0.0, 1.0);
        const auto globalUpdate = globalCounter.process (2048.0);

        auto leftEnvelope = leftModes.process (parameters, adjustedAmount, ticks, globalUpdate, sampleRate);
        auto rightEnvelope = rightModes.process (parameters, adjustedAmount, ticks, globalUpdate, sampleRate);

        const auto width = parameters.width * 0.01;
        const auto centreVisual = mix (leftEnvelope.visual, rightEnvelope.visual, 0.5);
        const auto centreModulation = mix (leftEnvelope.modulation, rightEnvelope.modulation, 0.5);
        auto visualLeft = mix (centreVisual, leftEnvelope.visual, width);
        auto visualRight = mix (centreVisual, rightEnvelope.visual, width);
        auto modulationLeft = mix (centreModulation, leftEnvelope.modulation, width);
        auto modulationRight = mix (centreModulation, rightEnvelope.modulation, width);
        modulationLeft *= pitchDepth;
        modulationRight *= pitchDepth;

        auto parameterChanged = 0.0;
        parameterChanged += std::abs (parameterDetectors[0].process (parameters.chance));
        parameterChanged += std::abs (parameterDetectors[1].process (parameters.amount));
        parameterChanged += std::abs (parameterDetectors[2].process (static_cast<double> (parameters.mode)));
        parameterChanged += std::abs (parameterDetectors[3].process (parameters.width));
        // Trigger is intentionally excluded — it's an action, not a sustained
        // parameter, and its change should not engage parameter smoothing
        // (which would muffle the dropout compared to chance-fired events).
        parameterChanged += std::abs (parameterDetectors[5].process (static_cast<double> (parameters.quantize)));
        parameterChanged += std::abs (parameterDetectors[6].process (parameters.muffle));
        parameterChanged += std::abs (parameterDetectors[7].process (parameters.noiseAmount));
        parameterChanged += std::abs (parameterDetectors[8].process (parameters.mix));
        parameterChanged += std::abs (parameterDetectors[9].process (static_cast<double> (parameters.noiseType)));
        parameterChanged += std::abs (parameterDetectors[10].process (parameters.noiseFollow));
        parameterChanged += std::abs (parameterDetectors[11].process (parameters.pitchAmount));

        std::tie (modulationLeft, modulationRight) = leftParamSmooth.process (parameterChanged, modulationLeft, modulationRight);
        std::tie (visualLeft, visualRight) = rightParamSmooth.process (parameterChanged, visualLeft, visualRight);

        // Warble-influenced attack smoothing — softens click transients on slower modes
        // while preserving short burst events (max ~1.5ms at full warble)
        const auto warbleNorm = parameters.warble * 0.01;
        const auto clickAttack = warbleNorm * msToSamples (1.5, sampleRate);
        const auto clickRelease = warbleNorm * msToSamples (0.3, sampleRate);
        modulationLeft = leftClickSmooth.process (modulationLeft, clickAttack, clickRelease);
        modulationRight = rightClickSmooth.process (modulationRight, clickAttack, clickRelease);

        // Apply warble LFO modulation to muffle/noise for cohesion (after change detection
        // so it doesn't continuously trigger parameter smoothing)
        auto effectiveMuffle = parameters.muffle;
        auto effectiveNoiseAmount = parameters.noiseAmount;

        if (std::abs (parameters.warbleLfoMod) > 0.0001
            && (parameters.muffle > 0.0 || parameters.noiseAmount > 0.0))
        {
            effectiveMuffle *= 1.0 + parameters.warbleLfoMod;
            effectiveNoiseAmount *= 1.0 + parameters.warbleLfoMod;
        }

        const auto noiseLeft = leftNoise.process (leftInput, visualLeft, effectiveNoiseAmount, parameters.noiseType, parameters.noiseFollow, sampleRate);
        const auto noiseRight = rightNoise.process (rightInput, visualRight, effectiveNoiseAmount, parameters.noiseType, parameters.noiseFollow, sampleRate);

        const auto leftInputLevel = leftInputEnvFollower.process (
            std::abs (static_cast<double> (leftInput)),
            msToSamples (inputFollowAttackMs, sampleRate),
            msToSamples (inputFollowReleaseMs, sampleRate));
        const auto rightInputLevel = rightInputEnvFollower.process (
            std::abs (static_cast<double> (rightInput)),
            msToSamples (inputFollowAttackMs, sampleRate),
            msToSamples (inputFollowReleaseMs, sampleRate));

        const auto inputModLeft = mix (0.3, 1.0, clip (leftInputLevel * 4.0, 0.0, 1.0));
        const auto inputModRight = mix (0.3, 1.0, clip (rightInputLevel * 4.0, 0.0, 1.0));

        const auto preNoiseLeft = noiseLeft * preDelayNoiseRatio * inputModLeft;
        const auto preNoiseRight = noiseRight * preDelayNoiseRatio * inputModRight;
        const auto postNoiseLeft = noiseLeft * (1.0 - preDelayNoiseRatio);
        const auto postNoiseRight = noiseRight * (1.0 - preDelayNoiseRatio);

        auto wetLeft = leftTape.process (leftInput + preNoiseLeft, modulationLeft);
        auto wetRight = rightTape.process (rightInput + preNoiseRight, modulationRight);
        wetLeft += postNoiseLeft;
        wetRight += postNoiseRight;

        const auto muffleAmount = effectiveMuffle * 0.01;
        const auto leftDrive = clip (visualLeft * 3.0 * muffleAmount, 0.0, 1.0);
        const auto rightDrive = clip (visualRight * 3.0 * muffleAmount, 0.0, 1.0);
        const auto leftCutoff = scale (leftDrive, 0.0, 1.0, 20000.0, 400.0, 0.4);
        const auto rightCutoff = scale (rightDrive, 0.0, 1.0, 20000.0, 400.0, 0.4);

        EngineOutput output;
        output.left = static_cast<float> (leftFilter.process (wetLeft, leftCutoff, sampleRate));
        output.right = static_cast<float> (rightFilter.process (wetRight, rightCutoff, sampleRate));
        output.visualLeft = static_cast<float> (clip (visualLeft, 0.0, 1.0));
        output.visualRight = static_cast<float> (clip (visualRight, 0.0, 1.0));
        return output;
    }

private:
    double sampleRate = 44100.0;
    PeriodicTrigger globalCounter;
    ChannelModes leftModes;
    ChannelModes rightModes;
    ParamSmooth leftParamSmooth;
    ParamSmooth rightParamSmooth;
    SlideSmoother leftClickSmooth;
    SlideSmoother rightClickSmooth;
    TapeReadout leftTape;
    TapeReadout rightTape;
    NoiseLayer leftNoise;
    NoiseLayer rightNoise;
    ToneLowpass leftFilter;
    ToneLowpass rightFilter;
    SlideSmoother leftInputEnvFollower;
    SlideSmoother rightInputEnvFollower;
    std::array<ChangeDetector, 12> parameterDetectors;
};

PitchDropoutEngine::PitchDropoutEngine() = default;
PitchDropoutEngine::~PitchDropoutEngine() = default;
PitchDropoutEngine::PitchDropoutEngine (PitchDropoutEngine&&) noexcept = default;
PitchDropoutEngine& PitchDropoutEngine::operator= (PitchDropoutEngine&&) noexcept = default;

void PitchDropoutEngine::prepare (const double sampleRate)
{
    if (impl == nullptr)
        impl = std::make_unique<Impl>();

    impl->prepare (sampleRate);
}

void PitchDropoutEngine::reset() noexcept
{
    if (impl != nullptr)
        impl->reset();
}

EngineOutput PitchDropoutEngine::processSample (const float leftInput,
                                                const float rightInput,
                                                const double ticks,
                                                const Parameters::Values& parameters) noexcept
{
    jassert (impl != nullptr);
    return impl != nullptr ? impl->processSample (leftInput, rightInput, ticks, parameters) : EngineOutput {};
}
} // namespace BA::PitchDropout
