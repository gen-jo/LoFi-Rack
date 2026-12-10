# Original plugin panels and vendor code

The drawer shows each plugin's own panel. The UI code and assets are copied from the
plugin repositories. Changes against the originals are kept small and are listed in the
git history of this folder (the first commit of each copy holds the unchanged copies).

| Panel | Source repo | Commit | Files |
|---|---|---|---|
| Playtime | Yum-Audio/LoFi-Playtime (V1) | 7127dac | Source/LoFiPlaytimeUI.*, Assets/ (from the .jucer resource list) |
| Flux Machine | Yum-Audio/LoFi-Flux-Machine | 777cf6c | Source/LoFiFluxMachineUI.*, Assets/ |
| Tapestop | Yum-Audio/LoFi-Tapestop | 05e8fb1 | Source/LoFiTapestopUI.*, Assets/ |
| LoFi Drifter | Yum-Audio/LoFi-Drifter | e695c6d | Source/UI/*, Source/ParameterEnum.generated.h, Assets/ |
| Pitch Dropout 2 | Yum-Audio/LoFi-Pitch-Dropout-2 | b206dc6 | Source/UI/* without presets and manual, Assets/UI/ |

Assets are in Assets/Panels/<Panel>. Each panel has its own binary-data namespace, because the
plugins use the same file names.

Vendor code:

- Source/UI/Vendor/ComboBoxElements is copied from Yum-Audio/yum_ComboBoxElements
(f35258b) with the RNBO-specific parts removed, so it does not need the
yum_RNBOAudioProcessor JUCE module.
- Source/UI/Vendor/yum_Oscilloscope is copied from Yum-Audio/yum_Oscilloscope (1e2d6ca). Change: Display's
  VBlankAttachment takes a lambda instead of std::bind (std::bind is ambiguous with JUCE 8).
