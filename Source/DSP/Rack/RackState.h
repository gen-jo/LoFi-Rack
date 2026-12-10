#pragma once

#include "RackEngine.h"

namespace LofiRack::RackState
{
/** Type of the tree that holds all parameters and the chain order (session state and presets). */
const juce::Identifier& treeType();

/** All host parameters and the chain order. */
juce::ValueTree create (juce::AudioProcessorValueTreeState& parameters, const RackEngine& engine);

/** Applies a tree from create(). Returns false if the tree is not a rack state. Message thread. */
bool apply (const juce::ValueTree& state, juce::AudioProcessorValueTreeState& parameters, RackEngine& engine);

juce::String orderToString (const RackEngine::Order& order);
RackEngine::Order orderFromString (const juce::String& text);
} // namespace LofiRack::RackState
