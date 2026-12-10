// Compiles the original Pitch Dropout 2 panel with its own binary data, and wires it to the rack.
#include <JuceHeader.h>
#include <PitchDropoutBinaryData.h>

#define BinaryData PitchDropoutBinaryData
#include "PitchDropoutLookAndFeel.cpp"
#include "PitchDropoutVisualisationModel.cpp"
#include "FooterKnobVisualisation.cpp"
#include "PitchDropoutDisplayComponent.cpp"
#include "PitchDropoutEditorComponent.cpp"
#undef BinaryData

#include "../../Hosts/PanelFactory.h"

namespace LofiRack::UI
{
std::unique_ptr<PanelHost> createPitchDropoutPanel (State& state,
                                                    const ModuleInfo& info,
                                                    const BA::PitchDropout::PitchDropoutVisualisationData& visualisation)
{
    // Header with preset strip and logos: top 52 of 524 reference px (EditorComponent::Impl).
    return std::make_unique<PanelHost> (std::make_unique<BA::PitchDropout::EditorComponent> (state, info.prefix, visualisation),
                                        BA::PitchDropout::EditorComponent::aspectRatio(),
                                        52.0f / 524.0f);
}
} // namespace LofiRack::UI
