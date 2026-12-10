#pragma once

#include <JuceHeader.h>
#include "Fonts.h"

namespace YumAudio
{
namespace LoFiDrifter
{

static inline const Colour sliderFillColour { 0xFFD9D9D9 };

//==============================================================================
//==============================================================================
struct WidthSliderLAF : public HorizontalSliderLAF
{
    WidthSliderLAF () : HorizontalSliderLAF (
        LOAD_SVG(BinaryData::Width_BG_svg),
        LOAD_SVG(BinaryData::Width_Mask_svg),
        sliderFillColour,
        LOAD_SVG (BinaryData::Width_Handle_svg)) {}
};

//==============================================================================
//==============================================================================
struct HissSliderLAF : public HorizontalSliderLAF
{
    HissSliderLAF () : HorizontalSliderLAF (
        LOAD_SVG(BinaryData::Hiss_BG_svg),
        LOAD_SVG(BinaryData::Hiss_Mask_svg),
        sliderFillColour,
        LOAD_SVG (BinaryData::Hiss_BG_Handle_svg)) {}
};

//==============================================================================
//==============================================================================
struct MixSliderLAF : public VerticalSliderLAF
{
    MixSliderLAF () : VerticalSliderLAF (
        LOAD_SVG(BinaryData::Mix_BG_svg),
        LOAD_SVG(BinaryData::Mix_Mask_svg),
        sliderFillColour,
        LOAD_SVG (BinaryData::Mix_Handle_svg)) {}
};

//==============================================================================
//==============================================================================
struct KnobLAF : public RoundedRotaryArcLAF
{
    KnobLAF (std::unique_ptr<Drawable> bg, Slider& knob);

private:
    ValueAnimationComponent pngOverlay;
    void drawAdditionalStuff (Graphics&g, Slider& s, bool over, bool down, Rectangle<float> area, float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle) override;
};


};
};
