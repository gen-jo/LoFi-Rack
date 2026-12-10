#pragma once 

#include <yum_Helpers/yum_Helpers.h>

namespace YumAudio
{
namespace Oscilloscope
{

class Display;
class RangeValuesOverlay : public Component
{
public:
    RangeValuesOverlay (Display& ownerDisplay);

    void setNumbers (const Array<float>& numbers);
    void setNumbersAbs (const Array<float>& numbers);
    
    void updateValues ();
    void setFont (const Font& font, const Colour& colour, const Justification& just = Justification::centredLeft, const float indentX = 5.f);

    static inline const Array<float> defaultNumbers {  -15.f, -6.f, -3.f, -1.f };
    static inline const Array<float> defaultNumbersAbs { -48.f, -36.f, -24.f, -18.f, -12.f, -6.f, 0.f, 6.f };

private:
    Display& ownerDisplay;
    void paint (Graphics& g) override;
    void resized () override;

    Font font;
    Colour fontColour;
    Justification justification = Justification::centredLeft;
    float indentX;
    Array<float> numbers;
    

    bool lowestIsNegativeInfinity = false;

    Array<std::pair<String, Rectangle<float>>> rangeValueLabels;

    Array<float> currentNumbers;
    Array<float> currentAbsNumbers;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RangeValuesOverlay)
};

}; // namespace Oscilloscope
}; // namespace YumAudio