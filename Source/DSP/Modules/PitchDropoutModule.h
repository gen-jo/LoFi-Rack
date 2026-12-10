#pragma once

#include "../PitchDropout/PitchDropoutEngine.h"
#include "../PitchDropout/PitchDropoutTransport.h"
#include "../PitchDropout/TapeWarble.h"
#include "../Rack/LofiModule.h"

namespace LofiRack
{
/** Runs the Pitch Dropout 2 C++ DSP unchanged, with the same per-sample flow as the PD2 plugin. */
class PitchDropoutModule final : public LofiModule
{
public:
    explicit PitchDropoutModule (ModuleInfo moduleInfo);

    void prepare (double sampleRate, int maximumBlockSize) override;
    void reset() override;
    void clearAudioMemory() noexcept override { reset(); }

    /** The PD2 parameters with the ranges and defaults of the PD2 plugin. */
    static std::vector<ParameterSpec> createParameterSpecs();

private:
    void processBlock (juce::AudioBuffer<float>& buffer,
                       const ProcessContext& context,
                       const std::vector<float>& values) noexcept override;

    BA::PitchDropout::Parameters::Values toEngineValues (const std::vector<float>& values) const noexcept;

    BA::PitchDropout::PitchDropoutEngine engine;
    BA::PitchDropout::TapeWarble tapeWarble;
    BA::PitchDropout::TransportTickProvider transportTickProvider;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PitchDropoutModule)
};
} // namespace LofiRack
