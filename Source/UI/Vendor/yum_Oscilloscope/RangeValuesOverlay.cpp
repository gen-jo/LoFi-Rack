#include "RangeValuesOverlay.h"
#include "Display.h"

using namespace YumAudio;
using namespace YumAudio::Oscilloscope;

RangeValuesOverlay::RangeValuesOverlay (Display& d) 
:
ownerDisplay (d)
{
    setAlwaysOnTop (true);
    setInterceptsMouseClicks (false, false);

    currentNumbers.addArray (defaultNumbers);
    currentAbsNumbers.addArray (defaultNumbersAbs);
}

void RangeValuesOverlay::setNumbers (const Array<float>& n)
{
    currentNumbers = n;
    updateValues ();
}

void RangeValuesOverlay::setNumbersAbs (const Array<float>& n)
{
    currentAbsNumbers = n;
    updateValues ();
}

void RangeValuesOverlay::setFont (const Font& f, const Colour& c, const Justification& just, const float inX )
{
    font = f;
    fontColour = c;
    justification = just;
    indentX = inX;
    updateValues ();
}

void RangeValuesOverlay::updateValues ()
{
    rangeValueLabels.clear ();
    const auto isAbs = ownerDisplay.getAbsoluteWaveformMode();

    numbers.clear ();

    if (isAbs)
    {
        numbers = currentAbsNumbers;
    }
    else
        numbers = currentNumbers;    
    
    auto area = getLocalBounds ();
    const auto textHeight = font.getHeight ();
    Rectangle<float> labelArea (area.getX () + indentX, 0, area.getWidth () - (indentX * 2), textHeight);

    for (auto& n : numbers)
    {
        String txt (n);
        if (n == numbers.getFirst () && lowestIsNegativeInfinity)
            txt = juce::CharPointer_UTF8 ("-\xe2\x88\x9e"); // -∞

        if (txt.length () == 1 && justification == Justification::left)
            txt = " " + txt;
        else if (txt.length () == 1 && justification == Justification::right)
            txt += " ";
            
        if (isAbs)
        {
            const auto range = ownerDisplay.getRangeForAbsoluteWaveformMode ();
            if ( ! range.getRange ().contains (n) ) continue;
            const auto centreY = area.getBottom () - (area.getHeight () * range.convertTo0to1 (n));
            labelArea.setCentre (labelArea.getCentreX (), centreY);

            rangeValueLabels.add (std::make_pair (txt, labelArea));
        }
        else
        {
            const auto ampVal = Decibels::decibelsToGain (n);
            const auto centreY = area.getY () + area.getHeight () * 0.5f;

            const auto centreY1 = centreY - (area.getHeight () * 0.5f * ampVal);
            const auto centreY2 = centreY + (area.getHeight () * 0.5f * ampVal);

            labelArea.setCentre (labelArea.getCentreX (), centreY1);
            rangeValueLabels.add (std::make_pair (txt, labelArea));

            if (n != numbers.getFirst () || !lowestIsNegativeInfinity)
            {
                labelArea.setCentre (labelArea.getCentreX (), centreY2);
                rangeValueLabels.add (std::make_pair (txt, labelArea));
            }
        }
    }

    repaint ();
}

void RangeValuesOverlay::paint (Graphics& g)
{
    g.setFont (font);
    g.setColour (fontColour);
    for (auto& label : rangeValueLabels)
        g.drawText (label.first, label.second, justification);
}

void RangeValuesOverlay::resized ()
{
    updateValues ();
}