#pragma once

#include "ModuleInfo.h"

#include <atomic>
#include <vector>

namespace LofiRack
{
/** Per-block information that every module gets. */
struct ProcessContext
{
    const juce::AudioPlayHead* playHead = nullptr;
    double bpm = 120.0;
    bool isPlaying = false;
    double ppqPosition = 0.0;
    bool hasPpqPosition = false;

    /** Global macros, both 0..1. */
    float age = 0.0f;
    float magnitude = 1.0f;

    /** Where this call starts inside the host block. The engine splits a block while a macro
        ramps; the play head describes the start of the host block, so modules read the host
        transport only when this is 0. */
    int sampleOffset = 0;
};

/**
    Receives the display signals of a module (gen~ / RNBO extra outputs, PD2's visual signal),
    for the scopes in the UI.
*/
class VisualSink
{
public:
    virtual ~VisualSink() = default;

    /** Message thread. */
    virtual void prepare (double sampleRate, int maximumBlockSize) = 0;

    /** Audio thread. Must not block or allocate. */
    virtual void push (const float* const* signals, int numSignals, int numSamples, const ProcessContext& context) noexcept = 0;
};

/**
    One effect of the rack.

    The host parameter values are never changed by the rack. Before each block the module
    computes its "effective" values (own value + AGE offset, scaled by MAGNITUDE) and passes
    only those to the DSP.
*/
class LofiModule
{
public:
    explicit LofiModule (ModuleInfo moduleInfo);
    virtual ~LofiModule() = default;

    const ModuleInfo& getInfo() const noexcept { return info; }

    /** Connects the module to its host parameters. Unbound parameters use their defaults. */
    void bindParameters (juce::AudioProcessorValueTreeState& state);

    /** Message thread. May allocate. */
    virtual void prepare (double sampleRate, int maximumBlockSize) = 0;

    /** Message thread. Clears the DSP state (delay lines, tape buffers). */
    virtual void reset() = 0;

    /** Audio thread. Clears audio memory (tape and delay buffers) without allocating, so a module
        that is switched back on does not play old audio. Called when a slot has faded out. */
    virtual void clearAudioMemory() noexcept {}

    /** Audio thread. Processes the buffer in place. */
    void process (juce::AudioBuffer<float>& buffer, const ProcessContext& context) noexcept;

    /** The values that were sent to the DSP in the last block (for tests and the UI). */
    const std::vector<float>& getEffectiveValues() const noexcept { return effectiveValues; }

    /** Message thread, before prepare(). The sink must outlive the module's processing. */
    void setVisualSink (VisualSink* sink) noexcept { visualSink = sink; }
    VisualSink* getVisualSink() const noexcept { return visualSink; }

    /** Peak of the last processed block, for the UI. */
    float getOutputPeak() const noexcept { return outputPeak.load (std::memory_order_relaxed); }

protected:
    virtual void processBlock (juce::AudioBuffer<float>& buffer,
                               const ProcessContext& context,
                               const std::vector<float>& values) noexcept = 0;

    /** Replaces the parameter list. Only for use in a derived constructor. */
    void setParameterSpecs (std::vector<ParameterSpec> specs);

    /** Message thread (prepare). Allocates the float copies of the display signals. */
    void prepareVisualSignals (int numSignals, int maximumBlockSize);

    /** Audio thread. Sends display signals (in double) to the sink, if there is one. */
    void pushVisualSignals (const double* const* signals, int numSignals, int numSamples, const ProcessContext& context) noexcept;

private:
    void computeEffectiveValues (const ProcessContext& context) noexcept;
    void rebuildMacroIndices();

    struct ResolvedTarget
    {
        int index = -1;
        float depth = 1.0f;
        float curve = 1.0f;
    };

    ModuleInfo info;
    std::vector<const std::atomic<float>*> rawValues;
    std::vector<float> effectiveValues;
    std::vector<ResolvedTarget> ageIndices;
    std::vector<ResolvedTarget> magnitudeIndices;
    std::atomic<float> outputPeak { 0.0f };

    VisualSink* visualSink = nullptr;
    std::vector<std::vector<float>> visualStorage;
    std::vector<const float*> visualPointers;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LofiModule)
};
} // namespace LofiRack
