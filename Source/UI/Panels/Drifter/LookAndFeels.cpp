/*
  ==============================================================================

    LookAndFeels.cpp
    Created: 20 Dec 2023 12:00:36pm
    Author:  Benedikt Adams

  ==============================================================================
*/

#include "LookAndFeels.h"

using namespace YumAudio;
using namespace YumAudio::LoFiDrifter;

KnobLAF::KnobLAF (std::unique_ptr<Drawable> bg, Slider& knob)
: 
RoundedRotaryArcLAF (
    bg->createCopy (),
    bg->createCopy (),
    nullptr, 0,
    Colour(0),Colour(0),Colour(0),
    true, false,
    nullptr
),
pngOverlay (knob.getValueObject (), knob.getRange ())
{
    Array<Image> images;
    StringArray resourceNames;
    for (int n = 0; n < BinaryData::namedResourceListSize; ++n)
    {
        const char* name = BinaryData::namedResourceList[n];
        if (String (name).contains ("Drifter_Knob_"))
        {
            resourceNames.add (name);
        }
    }
    resourceNames.sortNatural();
    for (auto& name : resourceNames)
    {
        int size = 0;
        const auto resource = BinaryData::getNamedResource (name.toRawUTF8 (), size);
        images.add (ImageCache::getFromMemory (resource, size));
    }
    pngOverlay.setImageSeries (images);
}

void KnobLAF::drawAdditionalStuff (Graphics&g, Slider& s, bool over, bool down, Rectangle<float> area, float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle)
{
    const auto pngBounds = pngOverlay.getLocalBounds ();
    const auto knobBounds = s.getLocalBounds ();
    if (pngBounds != knobBounds)
    {
        pngOverlay.setBounds (knobBounds);
    }
    pngOverlay.paint (g);
}