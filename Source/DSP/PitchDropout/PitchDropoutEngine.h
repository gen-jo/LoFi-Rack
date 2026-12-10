#pragma once

#include "PitchDropoutGen.h"
#include "PitchDropoutParameters.h"

namespace BA::PitchDropout
{
class PitchDropoutEngine
{
public:
    PitchDropoutEngine();
    ~PitchDropoutEngine();

    PitchDropoutEngine (PitchDropoutEngine&&) noexcept;
    PitchDropoutEngine& operator= (PitchDropoutEngine&&) noexcept;

    void prepare (double sampleRate);
    void reset() noexcept;

    EngineOutput processSample (float leftInput,
                                float rightInput,
                                double ticks,
                                const Parameters::Values& parameters) noexcept;

private:
    class Impl;
    std::unique_ptr<Impl> impl;
};
} // namespace BA::PitchDropout
