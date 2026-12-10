#pragma once

#include "LofiModule.h"

#include <array>
#include <atomic>
#include <memory>
#include <vector>

namespace LofiRack
{
/**
    Serial chain of modules with a reorderable order, a power switch per slot and the global
    AGE / MAGNITUDE macros.

    A switched-off slot fades out over a few milliseconds and is then skipped completely, so its
    output is bit-exact with its input. Order changes are lock-free (message thread -> audio thread).
*/
class RackEngine
{
public:
    using Order = std::vector<int>;

    explicit RackEngine (std::vector<std::unique_ptr<LofiModule>> rackModules);

    int getNumModules() const noexcept { return static_cast<int> (modules.size()); }
    LofiModule& getModule (int index) noexcept { return *modules[static_cast<size_t> (index)]; }
    const LofiModule& getModule (int index) const noexcept { return *modules[static_cast<size_t> (index)]; }
    std::vector<const ModuleInfo*> getModuleInfos() const;

    /** Binds module parameters, power switches and macros to the host parameters. */
    void bindParameters (juce::AudioProcessorValueTreeState& state);

    /** Message thread. */
    void prepare (double sampleRate, int maximumBlockSize, int numChannels);
    void reset();

    /** Audio thread. */
    void process (juce::AudioBuffer<float>& buffer, const juce::AudioPlayHead* playHead) noexcept;

    /** Message thread. Returns false (and changes nothing) if the order is not a permutation of all modules. */
    bool setOrder (const Order& newOrder);
    Order getOrder() const;
    static Order defaultOrder (int numModules);

    /** For tests and the UI: true while a slot is (fully or partly) audible. */
    bool isSlotActive (int moduleIndex) const noexcept;

    static constexpr double powerFadeSeconds = 0.01;

    /** AGE and MAGNITUDE glide to a new value over this time. */
    static constexpr double macroRampSeconds = 0.03;

    /** While a macro glides, the modules get their values in chunks of at most this many samples. */
    static constexpr int macroChunkSize = 32;

private:
    struct Slot
    {
        const std::atomic<float>* power = nullptr;
        float gain = 1.0f; // 0 = bypassed, 1 = fully on
    };

    static ProcessContext makeContext (const juce::AudioPlayHead* playHead) noexcept;
    static std::uint32_t pack (const Order& order) noexcept;
    Order unpack (std::uint32_t packed) const;
    void processChain (juce::AudioBuffer<float>& buffer, const ProcessContext& context) noexcept;
    void processSlot (int moduleIndex, juce::AudioBuffer<float>& buffer, const ProcessContext& context) noexcept;
    float readMacro (const std::atomic<float>* parameter, float fallback) const noexcept;

    std::vector<std::unique_ptr<LofiModule>> modules;
    std::vector<Slot> slots;
    std::atomic<std::uint32_t> packedOrder { 0 };
    std::array<int, 8> audioOrder {};

    const std::atomic<float>* age = nullptr;
    const std::atomic<float>* magnitude = nullptr;
    juce::SmoothedValue<float> smoothedAge { 0.0f }, smoothedMagnitude { 1.0f };

    juce::AudioBuffer<float> dryBuffer;
    float fadeStep = 1.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RackEngine)
};
} // namespace LofiRack
