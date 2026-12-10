#pragma once

#include "../../DSP/Rack/RackEngine.h"

namespace LofiRack::UI
{
/** User presets: the rack state (all parameters and the chain order) as files. */
class RackPresets
{
public:
    static constexpr auto fileExtension = ".lofirack";

    RackPresets (juce::AudioProcessorValueTreeState& parameters, RackEngine& engine, juce::File directory = defaultDirectory());

    /** ~/Library/Audio/Presets/Yum Audio/LoFi Rack on macOS. */
    static juce::File defaultDirectory();

    juce::File getDirectory() const { return directory; }
    juce::Array<juce::File> list() const;

    bool save (const juce::String& name);
    bool saveTo (const juce::File& file);
    bool load (const juce::File& file);

    /** Copies a preset file into the preset folder (a new name if a different file has its name) and loads it. */
    bool importFile (const juce::File& file);

    /** Writes the factory presets into the preset folder once. A preset the user deleted or changed stays so. */
    void installFactoryPresets();

    /** All parameters to their defaults and the default chain order. */
    void loadInit();

    /** Loads the next (+1) or previous (-1) preset of the list, wrapping around. */
    bool step (int delta);

    /** Name of the loaded preset; empty after a change of the chain to "Init". Stored in the session. */
    juce::String getCurrentName() const;

private:
    void setCurrentName (const juce::String& name);

    juce::AudioProcessorValueTreeState& parameters;
    RackEngine& engine;
    juce::File directory;
};
} // namespace LofiRack::UI
