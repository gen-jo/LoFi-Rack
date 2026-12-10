#include "RackState.h"

namespace LofiRack::RackState
{
namespace
{
const juce::Identifier orderProperty { "order" };
} // namespace

const juce::Identifier& treeType()
{
    static const juce::Identifier type { "LofiRackState" };
    return type;
}

juce::String orderToString (const RackEngine::Order& order)
{
    juce::StringArray items;

    for (const auto index : order)
        items.add (juce::String (index));

    return items.joinIntoString (",");
}

RackEngine::Order orderFromString (const juce::String& text)
{
    RackEngine::Order order;

    for (const auto& item : juce::StringArray::fromTokens (text, ",", {}))
        order.push_back (item.getIntValue());

    return order;
}

juce::ValueTree create (juce::AudioProcessorValueTreeState& parameters, const RackEngine& engine)
{
    juce::ValueTree state (treeType());
    state.setProperty (orderProperty, orderToString (engine.getOrder()), nullptr);
    state.addChild (parameters.copyState(), -1, nullptr);
    return state;
}

bool apply (const juce::ValueTree& state, juce::AudioProcessorValueTreeState& parameters, RackEngine& engine)
{
    if (! state.hasType (treeType()))
        return false;

    if (const auto parameterState = state.getChildWithName (parameters.state.getType()); parameterState.isValid())
        parameters.replaceState (parameterState.createCopy());

    if (state.hasProperty (orderProperty))
        engine.setOrder (orderFromString (state.getProperty (orderProperty).toString()));

    return true;
}
} // namespace LofiRack::RackState
