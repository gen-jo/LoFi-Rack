# Plugin Categories

> VS Code note: after cloning or updating this project, run one build to auto-install/update the local Product Config extension. If it still does not appear in the Activity Bar, restart/reload VS Code once.

`product_config.json` does not support comments, so all valid category/type values are listed here.

## AU (`auMainType`)

Use a single value.

Full list:

- `kAudioUnitType_Output` (`auou`)
- `kAudioUnitType_MusicDevice` (`aumu`)
- `kAudioUnitType_MusicEffect` (`aumf`)
- `kAudioUnitType_FormatConverter` (`aufc`)
- `kAudioUnitType_Effect` (`aufx`)
- `kAudioUnitType_Mixer` (`aumx`)
- `kAudioUnitType_Panner` (`aupn`)
- `kAudioUnitType_Generator` (`augn`)
- `kAudioUnitType_OfflineEffect` (`auol`)
- `kAudioUnitType_MIDIProcessor` (`aumi`)
- `kAudioUnitType_SpeechSynthesizer` (`ausp`)
- `kAudioUnitType_RemoteEffect` (`aurx`)
- `kAudioUnitType_RemoteGenerator` (`aurg`)
- `kAudioUnitType_RemoteInstrument` (`auri`)
- `kAudioUnitType_RemoteMusicEffect` (`aurm`)

## VST3 (`vst3Categories`)

Use an array. Each item is one category string.

Full list:

- `Fx`
- `Fx|Analyzer`
- `Fx|Bass`
- `Fx|Channel Strip`
- `Fx|Delay`
- `Fx|Distortion`
- `Fx|Drums`
- `Fx|Dynamics`
- `Fx|EQ`
- `Fx|Filter`
- `Fx|Generator`
- `Fx|Guitar`
- `Fx|Instrument`
- `Fx|Instrument|External`
- `Fx|Mastering`
- `Fx|Microphone`
- `Fx|Modulation`
- `Fx|Network`
- `Fx|Pitch Shift`
- `Fx|Restoration`
- `Fx|Reverb`
- `Fx|Spatial`
- `Fx|Surround`
- `Fx|Tools`
- `Fx|Vocals`
- `Instrument`
- `Instrument|Drum`
- `Instrument|External`
- `Instrument|Piano`
- `Instrument|Sampler`
- `Instrument|Synth`
- `Instrument|Synth|Sampler`
- `Ambisonics`
- `Analyzer`
- `NoOfflineProcess`
- `OnlyARA`
- `OnlyOfflineProcess`
- `OnlyRT`
- `Spatial`
- `Spatial|Fx`
- `Up-Downmix`
- `Mono`
- `Stereo`
- `Surround`

## AAX (`aaxCategories`)

Use an array. Multiple entries are combined as a bitmask.

Full list:

- `AAX_ePlugInCategory_None`
- `AAX_ePlugInCategory_EQ`
- `AAX_ePlugInCategory_Dynamics`
- `AAX_ePlugInCategory_PitchShift`
- `AAX_ePlugInCategory_Reverb`
- `AAX_ePlugInCategory_Delay`
- `AAX_ePlugInCategory_Modulation`
- `AAX_ePlugInCategory_Harmonic`
- `AAX_ePlugInCategory_NoiseReduction`
- `AAX_ePlugInCategory_Dither`
- `AAX_ePlugInCategory_SoundField`
- `AAX_ePlugInCategory_HWGenerators`
- `AAX_ePlugInCategory_SWGenerators`
- `AAX_ePlugInCategory_WrappedPlugin`
- `AAX_EPlugInCategory_Effect`
- `AAX_ePlugInCategory_Example`
- `AAX_EPlugInCategory_MIDIEffect`

JUCE CMake also accepts the lowercase `e` variant for `Effect`/`MIDIEffect` (for example `AAX_ePlugInCategory_Effect`).
