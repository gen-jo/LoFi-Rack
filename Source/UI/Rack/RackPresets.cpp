#include "RackPresets.h"

#include "../../DSP/Rack/RackState.h"

namespace LofiRack::UI
{
namespace
{
const juce::Identifier presetNameProperty { "presetName" };
} // namespace

RackPresets::RackPresets (juce::AudioProcessorValueTreeState& parametersToUse, RackEngine& engineToUse, juce::File directoryToUse)
    : parameters (parametersToUse),
      engine (engineToUse),
      directory (std::move (directoryToUse))
{
}

juce::File RackPresets::defaultDirectory()
{
#if JUCE_MAC
    return juce::File::getSpecialLocation (juce::File::userHomeDirectory).getChildFile ("Library/Audio/Presets/Yum Audio/LoFi Rack");
#else
    return juce::File::getSpecialLocation (juce::File::userDocumentsDirectory).getChildFile ("Yum Audio/LoFi Rack/Presets");
#endif
}

juce::Array<juce::File> RackPresets::list() const
{
    auto files = directory.findChildFiles (juce::File::findFiles, false, juce::String ("*") + fileExtension);
    files.sort();
    return files;
}

bool RackPresets::save (const juce::String& name)
{
    const auto cleanName = juce::File::createLegalFileName (name.trim());

    if (cleanName.isEmpty())
        return false;

    return saveTo (directory.getChildFile (cleanName + fileExtension));
}

bool RackPresets::saveTo (const juce::File& file)
{
    if (! file.getParentDirectory().createDirectory())
        return false;

    setCurrentName (file.getFileNameWithoutExtension());
    const auto xml = RackState::create (parameters, engine).createXml();
    return xml != nullptr && xml->writeTo (file);
}

bool RackPresets::load (const juce::File& file)
{
    const auto xml = juce::XmlDocument::parse (file);

    if (xml == nullptr)
        return false;

    if (! RackState::apply (juce::ValueTree::fromXml (*xml), parameters, engine))
        return false;

    setCurrentName (file.getFileNameWithoutExtension());
    return true;
}

void RackPresets::loadInit()
{
    for (auto* parameter : parameters.processor.getParameters())
        if (auto* ranged = dynamic_cast<juce::RangedAudioParameter*> (parameter))
            ranged->setValueNotifyingHost (ranged->getDefaultValue());

    engine.setOrder (RackEngine::defaultOrder (engine.getNumModules()));
    setCurrentName ("Init");
}

bool RackPresets::step (int delta)
{
    const auto files = list();

    if (files.isEmpty())
        return false;

    const auto current = getCurrentName();
    auto index = -1;

    for (auto i = 0; i < files.size(); ++i)
        if (files[i].getFileNameWithoutExtension() == current)
            index = i;

    const auto next = index < 0 ? (delta > 0 ? 0 : files.size() - 1)
                                : (index + delta + files.size()) % files.size();
    return load (files[next]);
}

juce::String RackPresets::getCurrentName() const
{
    return parameters.state.getProperty (presetNameProperty).toString();
}

void RackPresets::setCurrentName (const juce::String& name)
{
    parameters.state.setProperty (presetNameProperty, name, nullptr);
}
} // namespace LofiRack::UI
