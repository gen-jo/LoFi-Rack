#include "PitchDropoutEditorComponent.h"

#include "FooterKnobVisualisation.h"
#include "PitchDropoutDisplayComponent.h"
#include "PitchDropoutLookAndFeel.h"
#include "PitchDropoutManualLauncher.h"
#include "PitchDropoutPresetAlertLookAndFeel.h"
#include "PitchDropoutPresetMenu.h"

#include "../DSP/PitchDropoutParameters.h"
#include "../ProductConfig.h"
#include "../PluginProcessor.h"

#include "BinaryData.h"
#include <yum_Logo/yum_Logo.h>

#include <cmath>
#include <algorithm>
#include <initializer_list>
#include <iterator>

namespace BA::PitchDropout
{
namespace
{
constexpr auto modeButtonRadioGroupId = 1001;
constexpr float refWidth = 1046.0f;
constexpr float refHeight = 524.0f;
const auto footerBackgroundColour = juce::Colour (0xff2b2b2b);
const auto footerTextColour = juce::Colour (0xfff2f2f2);
constexpr float footerKnobWidthScale = 1.38f;

juce::Image copyWithAlphaMask (const juce::Image& source, const juce::Image& alphaMask)
{
    if (! source.isValid()
        || ! alphaMask.isValid()
        || source.getBounds() != alphaMask.getBounds())
        return source;

    auto result = source.createCopy();
    for (auto y = 0; y < result.getHeight(); ++y)
    {
        for (auto x = 0; x < result.getWidth(); ++x)
        {
            const auto alpha = alphaMask.getPixelAt (x, y).getFloatAlpha();
            result.setPixelAt (x, y, result.getPixelAt (x, y).withAlpha (alpha));
        }
    }

    return result;
}

class ReactiveNameOverlay final : public juce::Component,
                                  private juce::Timer
{
public:
    struct Entry
    {
        juce::Component* component = nullptr;
        juce::Array<juce::Component*> relatedComponents;
        juce::String text;
        juce::Point<int> centre;
    };

    ReactiveNameOverlay()
    {
        setInterceptsMouseClicks (false, false);
        startTimerHz (30);
    }

    void setTextColours (juce::Colour normal, juce::Colour highlighted, juce::Colour disabled)
    {
        normalTextColour = normal;
        highlightedTextColour = highlighted;
        disabledTextColour = disabled;
    }

    void setFont (juce::Font newFont)
    {
        font = std::move (newFont);
        repaint();
    }

    void addEntry (juce::Component& component, const juce::String& text, juce::Array<juce::Component*> relatedComponents = {})
    {
        entries.push_back ({ &component, std::move (relatedComponents), text, {} });
    }

    void setEntryPosition (juce::Component& component, juce::Point<int> centre)
    {
        for (auto& entry : entries)
        {
            if (entry.component == &component)
            {
                entry.centre = centre;
                return;
            }
        }
    }

    void paint (juce::Graphics& graphics) override
    {
        graphics.setFont (font);

        for (auto& entry : entries)
        {
            if (entry.component == nullptr)
                continue;

            const auto* slider = dynamic_cast<const juce::Slider*> (entry.component);

            if (slider != nullptr && Ui::isInlineValueEditing (*slider))
                continue;

            const auto valueBoxAlpha = slider != nullptr ? Ui::getValueBoxAlpha (*slider) : 0.0f;
            const auto showValue = valueBoxAlpha > 0.0f;
            const auto displayText = showValue
                                         ? juce::String (juce::roundToInt (slider->getValue())) + "%"
                                         : entry.text;

            auto colour = entry.component->isEnabled() ? normalTextColour : disabledTextColour;

            if (showValue)
                colour = highlightedTextColour.withMultipliedAlpha (valueBoxAlpha);
            else if (isEntryHighlighted (entry))
                colour = highlightedTextColour;

            graphics.setColour (colour);

            juce::GlyphArrangement glyphs;
            glyphs.addLineOfText (font, displayText, 0.0f, 0.0f);

            juce::Rectangle<int> textArea (juce::roundToInt (std::ceil (glyphs.getBoundingBox (0, glyphs.getNumGlyphs(), true).getWidth())) + 16,
                                           juce::roundToInt (font.getHeight() * 1.3f));
            textArea.setCentre (entry.centre);

            Ui::drawVcrFittedText (graphics, displayText, textArea, juce::Justification::centred, 1);
        }
    }

private:
    static bool isHoveredOrDragged (const juce::Component* component)
    {
        return component != nullptr && (component->isMouseOver (true) || component->isMouseButtonDown());
    }

    bool isEntryHighlighted (const Entry& entry) const
    {
        if (isHoveredOrDragged (entry.component))
            return true;

        for (auto* relatedComponent : entry.relatedComponents)
        {
            if (isHoveredOrDragged (relatedComponent))
                return true;
        }

        return false;
    }

    void timerCallback() override
    {
        repaint();
    }

    std::vector<Entry> entries;
    juce::Colour normalTextColour { 0xff1a1a1a };
    juce::Colour highlightedTextColour { 0xff999999 };
    juce::Colour disabledTextColour { 0xff333333 };
    juce::Font font { Ui::getVcrFont (12.0f) };
};

class FooterControlLabel final : public juce::Component
{
public:
    FooterControlLabel()
    {
        setInterceptsMouseClicks (false, false);
    }

    void setTargetComponent (juce::Component* newTargetComponent)
    {
        targetComponent = newTargetComponent;
    }

    void setText (juce::String newText)
    {
        text = std::move (newText);
        repaint();
    }

    void setTextColour (juce::Colour newTextColour, juce::Colour newDisabledTextColour)
    {
        textColour = newTextColour;
        disabledTextColour = newDisabledTextColour;
        repaint();
    }

    void setFontHeightScale (float newFontHeightScale)
    {
        fontHeightScale = newFontHeightScale;
        repaint();
    }

    void setJustification (juce::Justification newJustification)
    {
        justification = newJustification;
        repaint();
    }

    void paint (juce::Graphics& graphics) override
    {
        if (text.isEmpty())
            return;

        const auto colour = targetComponent != nullptr && ! targetComponent->isEnabled() ? disabledTextColour : textColour;
        graphics.setColour (colour);
        graphics.setFont (Ui::getVcrFont (static_cast<float> (getHeight()) * fontHeightScale));
        Ui::drawVcrFittedText (graphics,
                               text,
                               getLocalBounds(),
                               justification,
                               text.containsChar (' ') ? 2 : 1);
    }

private:
    juce::Component* targetComponent = nullptr;
    juce::String text;
    juce::Colour textColour { 0xfff2f2f2 };
    juce::Colour disabledTextColour { 0x80f2f2f2 };
    float fontHeightScale = 0.62f;
    juce::Justification justification { juce::Justification::centred };
};

class PresetNameOverlay final : public juce::Component,
                                private juce::Timer
{
public:
    explicit PresetNameOverlay (YumPresetMenu::Presets& presetsToUse)
        : presets (presetsToUse)
    {
        setInterceptsMouseClicks (false, false);
        startTimerHz (10);
    }

    void paint (juce::Graphics& graphics) override
    {
        auto text = presets.getDisplayedPresetText();

        if (text == "PRESETS")
            text = "Presets";

        graphics.setColour (juce::Colour (0xff9c9c86));
        graphics.setFont (Ui::getVcrFont (static_cast<float> (getHeight()) * 0.5f));
        Ui::drawVcrText (graphics, text, getLocalBounds().toFloat(), juce::Justification::centred, false);
    }

private:
    void timerCallback() override
    {
        const auto currentText = presets.getDisplayedPresetText();

        if (currentText != lastText)
        {
            lastText = currentText;
            repaint();
        }
    }

    YumPresetMenu::Presets& presets;
    juce::String lastText;
};
} // namespace

class EditorComponent::Impl : private juce::MouseListener
{
public:
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    Impl (EditorComponent& ownerToUse, PluginProcessor& processorToUse)
        : owner (ownerToUse),
          processor (processorToUse),
          presetStrip (processorToUse,
                       ProductConfig::companyName(),
                       ProductConfig::productName(),
                       processorToUse.presetSessionState()),
          presetNameOverlay (presetStrip),
          display (processorToUse.valueTreeState(), processorToUse.visualisationData()),
          logoButton ("LoFiLogo", juce::DrawableButton::ImageFitted),
          amountValueEditor (amountSlider),
          chanceValueEditor (chanceSlider),
          noiseAmountVis (noiseAmountSlider),
          noiseFollowVis (noiseFollowSlider),
          noiseTypeVis (noiseTypeBox),
          widthVis (widthSlider),
          muffleVis (muffleSlider),
          warbleVis (warbleSlider),
          pitchDepthVis (pitchAmountSlider),
          chanceVis (chanceSlider),
          dropoutVis (dropoutButton)
    {
        // This opaque 2x export already contains the Figma Difference-blended
        // header, divider, and black display well.  Drawing the isolated
        // translucent header export with normal alpha produces a much darker
        // result and leaves the display-corner snapshot without its backing.
        backgroundImage = juce::ImageCache::getFromMemory (BinaryData::Background_2x_png,
                                                           BinaryData::Background_2x_pngSize);
        presetBarStateImages[0] = juce::ImageCache::getFromMemory (BinaryData::Figma_Preset_Bar_Normal_png,
                                                                   BinaryData::Figma_Preset_Bar_Normal_pngSize);
        presetBarStateImages[1] = juce::ImageCache::getFromMemory (BinaryData::Figma_Preset_Bar_Hover_png,
                                                                   BinaryData::Figma_Preset_Bar_Hover_pngSize);
        presetBarStateImages[2] = juce::ImageCache::getFromMemory (BinaryData::Figma_Preset_Bar_Click_png,
                                                                   BinaryData::Figma_Preset_Bar_Click_pngSize);
        presetBarStateImages[0] = copyWithAlphaMask (presetBarStateImages[0], presetBarStateImages[1]);
        footerShineOverlay.setImage (juce::ImageCache::getFromMemory (BinaryData::Footer_Glass_Shine_png,
                                                                      BinaryData::Footer_Glass_Shine_pngSize),
                                     juce::RectanglePlacement::stretchToFit);
        footerShineOverlay.setInterceptsMouseClicks (false, false);
        noiseBorder = Ui::createDrawable (BinaryData::Noise_Border_svg, BinaryData::Noise_Border_svgSize);
        characterBorder = Ui::createDrawable (BinaryData::Character_Border_svg, BinaryData::Character_Border_svgSize);
        presetBarStates[0] = Ui::createDrawable (BinaryData::Preset_Bar_Normal_svg, BinaryData::Preset_Bar_Normal_svgSize);
        presetBarStates[1] = Ui::createDrawable (BinaryData::Preset_Bar_Over_svg, BinaryData::Preset_Bar_Over_svgSize);
        presetBarStates[2] = Ui::createDrawable (BinaryData::Preset_Bar_Click_svg, BinaryData::Preset_Bar_Click_svgSize);

        owner.addAndMakeVisible (presetAlertAnchor);
        presetStrip.setAlertAssociatedComponent (&presetAlertAnchor);

        initialiseSliders();
        initialiseDiscreteFooterControls();
        initialiseValueDisplays();
        initialiseModeButtons();
        initialiseButtons();
        initialiseSectionLabels();
        initialiseReactiveNames();
        initialiseKnobVisualisations();
        createAttachments();
        updateModeButtonsFromComboBox();
        owner.addAndMakeVisible (footerShineOverlay);
        owner.addMouseListener (this, true);
    }

    ~Impl()
    {
        owner.removeMouseListener (this);
        presetStrip.setAlertAssociatedComponent (nullptr);

        if (triggerGestureActive && triggerParameter != nullptr)
            triggerParameter->endChangeGesture();

        clearLookAndFeels();
    }

    int getFooterHeight() const
    {
        return 0;
    }

    juce::Rectangle<int> getMainUiArea() const
    {
        return owner.getLocalBounds();
    }

    juce::Rectangle<int> scaledRect (int x, int y, int width, int height) const
    {
        const auto mainUiArea = getMainUiArea();
        const auto editorWidth = static_cast<float> (mainUiArea.getWidth());
        const auto editorHeight = static_cast<float> (mainUiArea.getHeight());

        return { mainUiArea.getX() + juce::roundToInt (editorWidth * (static_cast<float> (x) / refWidth)),
                 mainUiArea.getY() + juce::roundToInt (editorHeight * (static_cast<float> (y) / refHeight)),
                 juce::roundToInt (editorWidth * (static_cast<float> (width) / refWidth)),
                 juce::roundToInt (editorHeight * (static_cast<float> (height) / refHeight)) };
    }

    juce::Rectangle<float> scaledRectF (float x, float y, float width, float height) const
    {
        const auto mainUiArea = getMainUiArea().toFloat();

        return { mainUiArea.getX() + mainUiArea.getWidth() * (x / refWidth),
                 mainUiArea.getY() + mainUiArea.getHeight() * (y / refHeight),
                 mainUiArea.getWidth() * (width / refWidth),
                 mainUiArea.getHeight() * (height / refHeight) };
    }

    void paint (juce::Graphics& graphics)
    {
        const auto fullArea = owner.getLocalBounds().toFloat();

        if (backgroundImage.isValid())
            graphics.drawImage (backgroundImage, fullArea, juce::RectanglePlacement::stretchToFit);
        else
            graphics.fillAll (juce::Colour (0xff536879));

        if (noiseBorder != nullptr)
            noiseBorder->drawWithin (graphics,
                                     scaledRectF (18.5f, 372.5f, 421.0f, 136.0f),
                                     juce::RectanglePlacement::stretchToFit,
                                     1.0f);

        if (characterBorder != nullptr)
            characterBorder->drawWithin (graphics,
                                         scaledRectF (462.5f, 372.5f, 567.0f, 136.0f),
                                         juce::RectanglePlacement::stretchToFit,
                                         1.0f);

        graphics.setColour (juce::Colour (0xff111111));
        graphics.setFont (Ui::getVcrFont (fullArea.getHeight() * (20.0f / refHeight)));
        Ui::drawVcrText (graphics,
                         "Noise",
                         scaledRect (42, 363, 67, 20).toFloat(),
                         juce::Justification::centred,
                         false);
        Ui::drawVcrText (graphics,
                         "Character",
                         scaledRect (481, 363, 114, 20).toFloat(),
                         juce::Justification::centred,
                         false);
    }

    void resized()
    {
        presetAlertAnchor.setBounds (owner.getLocalBounds());
        amountSlider.setBounds (scaledRect (43, 100, 165, 165));
        amountValueEditor.setBounds (scaledRect (84, 79, 84, 22));
        amountValueEditor.setStyle (Ui::getVcrFont (static_cast<float> (owner.getHeight()) * (20.0f / refHeight)),
                                    juce::Colour (0xff999999),
                                    juce::Colour (0xffd6ddd9),
                                    juce::Justification::centred,
                                    "%");

        displayArea = scaledRect (258, 78, 530, 182);
        display.setBounds (displayArea);

        const auto modeArea = layoutModeButtons();
        if (mixValueDisplay != nullptr)
            mixValueDisplay->setBounds (scaledRect (37, 302, 162, 30));

        chanceSlider.setBounds (scaledRect (266, 302, 378, 30));
        {
            const auto chanceInset = juce::roundToInt (static_cast<float> (chanceSlider.getWidth()) * 0.025f);
            auto chanceValueArea = chanceSlider.getBounds().reduced (chanceInset, 0);
            chanceValueArea.removeFromLeft (juce::roundToInt (static_cast<float> (chanceValueArea.getWidth()) * 0.7f));
            chanceValueEditor.setBounds (chanceValueArea);
            chanceValueEditor.setStyle (Ui::getVcrFont (static_cast<float> (chanceSlider.getHeight()) * (17.58f / 30.0f)),
                                        juce::Colour (0xffbcbcbc),
                                        juce::Colour (0xffeef1ef),
                                        juce::Justification::centredRight,
                                        " %");
        }
        dropoutButton.setBounds (scaledRect (695, 290, 82, 55));

        noiseAmountVis.setBounds (scaledLcdBounds (39.0f));
        noiseFollowVis.setBounds (scaledLcdBounds (175.0f));
        noiseTypeVis.setBounds (scaledLcdBounds (310.0f));
        widthVis.setBounds (scaledLcdBounds (482.0f));
        muffleVis.setBounds (scaledLcdBounds (623.0f));
        warbleVis.setBounds (scaledLcdBounds (763.0f));
        pitchDepthVis.setBounds (scaledLcdBounds (904.0f));

        presetStrip.setBounds (scaledRect (274, 8, 562, 35));
        presetStrip.setPresetBrowserTop (scaledRect (0, 52, 1, 1).getY(), false);
        layoutPresetArrows();
        const auto presetBarWidth = juce::roundToInt (static_cast<float> (presetStrip.getWidth()) * (475.0f / 562.0f));
        const auto presetButtonClearance = juce::roundToInt (static_cast<float> (presetStrip.getHeight()) * 1.4f);
        presetNameOverlay.setBounds (presetButtonClearance,
                                     0,
                                     juce::jmax (0, presetBarWidth - presetButtonClearance * 2),
                                     presetStrip.getHeight());
        logoButton.setBounds (scaledRectF (947.0f, 10.708333f, 62.0f, 33.583332f).toNearestInt());
        const auto yumLogoSlot = scaledRect (14, 9, 70, 33);
        auto yumLogoBounds = yumLogoSlot;
        const auto yumLogoHeight = juce::roundToInt (static_cast<float> (yumLogoSlot.getWidth()) * yumLogo.getAspectRatio());
        yumLogoBounds.setHeight (juce::jmin (yumLogoSlot.getHeight(), yumLogoHeight));
        yumLogoBounds.setCentre (yumLogoSlot.getCentre());
        yumLogo.setBounds (yumLogoBounds);
        footerShineOverlay.setBounds (scaledRect (0, 383, 1046, 96));
        layoutReactiveNames (modeArea);
        updateDisplayBackgroundSnapshot();
        reactiveNames.toFront (false);
        footerShineOverlay.toFront (false);
    }

private:
    void mouseDown (const juce::MouseEvent& event) override
    {
        const auto ownerEvent = event.getEventRelativeTo (&owner);
        const auto headerBottom = scaledRect (0, 0, 1, 52).getBottom();

        if (ownerEvent.y >= headerBottom)
            return;

        const auto* eventComponent = event.eventComponent;
        if (eventComponent == &presetStrip
            || (eventComponent != nullptr && presetStrip.isParentOf (eventComponent)))
            return;

        presetStrip.showPresetBrowser (false);
    }

    void layoutAmountModifierPanel (const juce::Rectangle<int>& mainUiArea)
    {
        if (mixValueDisplay == nullptr)
            return;

        const auto mainUiHeight = static_cast<float> (mainUiArea.getHeight());
        const auto maxBottom = mainUiArea.getBottom() - juce::jmax (4, juce::roundToInt (mainUiHeight * 0.012f));

        const auto labelHeight = juce::jmax (12, juce::roundToInt (mainUiHeight * 0.038f));
        const auto mixHeight = juce::jlimit (24, 42, juce::roundToInt (mainUiHeight * 0.072f));
        const auto knobCentreX = amountSlider.getBounds().getCentreX();
        const auto mixWidth = juce::jlimit (90, 150, juce::roundToInt (static_cast<float> (amountSlider.getWidth()) * 0.72f));
        const auto labelGap = juce::jmax (1, juce::roundToInt (mainUiHeight * 0.006f));
        const auto panelPad = juce::jmax (4, juce::roundToInt (mainUiHeight * 0.025f));

        // Position from the bottom up
        auto mixArea = juce::Rectangle<int> (mixWidth, mixHeight);
        mixArea.setCentre (knobCentreX, 0);
        mixArea.setY (maxBottom - mixHeight - panelPad);

        auto labelArea = juce::Rectangle<int> (mixWidth, labelHeight);
        labelArea.setCentre (knobCentreX, 0);
        labelArea.setY (mixArea.getY() - labelHeight - labelGap);

        mixPanelBounds = juce::Rectangle<int> (0, 0, mixWidth + panelPad * 2, 0);
        mixPanelBounds.setCentre (knobCentreX, 0);
        mixPanelBounds.setY (labelArea.getY() - panelPad);
        mixPanelBounds.setBottom (maxBottom + juce::roundToInt (mainUiHeight * 0.008f));

        mixValueDisplay->setBounds (mixArea);
        mixLabel.setBounds (labelArea);
    }

    void layoutTriggerSection (const juce::Rectangle<int>& mainUiArea, [[maybe_unused]] const juce::Rectangle<int>& modeArea)
    {
        // Horizontal: align with the display area
        const auto sectionLeft = displayArea.getX();
        const auto sectionRight = displayArea.getRight();

        // Vertical: small gap after scope, extend all the way to footer
        const auto topGap = juce::jmax (4, juce::roundToInt (static_cast<float> (mainUiArea.getHeight()) * 0.015f));
        const auto sectionTop = displayArea.getBottom() + topGap;
        const auto sectionBottom = mainUiArea.getBottom();

        triggerPanelBounds = juce::Rectangle<int> (sectionLeft,
                                                   sectionTop,
                                                   juce::jmax (1, sectionRight - sectionLeft),
                                                   juce::jmax (1, sectionBottom - sectionTop));

        const auto triggerTitleHeight = ! noisePanelBounds.isEmpty()
                                            ? juce::jmax (10, juce::roundToInt (static_cast<float> (noisePanelBounds.getHeight()) * 0.14f))
                                            : juce::jmax (10, juce::roundToInt (static_cast<float> (triggerPanelBounds.getHeight()) * 0.14f));
        const auto hPad = juce::roundToInt (static_cast<float> (triggerPanelBounds.getWidth()) * 0.03f);
        const auto vPad = juce::jmax (4, juce::roundToInt (static_cast<float> (triggerPanelBounds.getHeight()) * 0.04f));
        auto contentArea = triggerPanelBounds.withTrimmedTop (triggerTitleHeight).reduced (hPad, vPad);
        contentArea.removeFromTop (juce::jmax (4, juce::roundToInt (static_cast<float> (triggerPanelBounds.getHeight()) * 0.03f)));

        const auto innerGap = juce::jmax (4, juce::roundToInt (static_cast<float> (contentArea.getWidth()) * 0.025f));

        // Two-column layout: CHANCE (hero, ~70%) | DROPOUT (~30%)
        const auto totalWidth = contentArea.getWidth() - innerGap;
        const auto chanceWidth = juce::roundToInt (static_cast<float> (totalWidth) * 0.70f);

        auto chanceColumn = contentArea.removeFromLeft (chanceWidth);
        contentArea.removeFromLeft (innerGap);
        auto dropoutColumn = contentArea;

        // Labels above both controls
        const auto labelHeight = juce::jmax (12, juce::roundToInt (static_cast<float> (chanceColumn.getHeight()) * 0.14f));

        auto chanceLabelRow = chanceColumn.removeFromTop (labelHeight);
        chanceColumn.removeFromTop (juce::jmax (2, juce::roundToInt (static_cast<float> (chanceColumn.getHeight()) * 0.04f)));
        chanceLabel.setBounds (chanceLabelRow);
        chanceLabel.setVisible (true);

        auto dropoutLabelRow = dropoutColumn.removeFromTop (labelHeight);
        dropoutColumn.removeFromTop (juce::jmax (2, juce::roundToInt (static_cast<float> (dropoutColumn.getHeight()) * 0.04f)));
        dropoutLabel.setBounds (dropoutLabelRow);
        dropoutLabel.setVisible (true);

        // Chance slider — constrain height to ~55% of remaining space
        const auto maxChanceH = juce::roundToInt (static_cast<float> (chanceColumn.getHeight()) * 0.55f);
        auto chanceArea = chanceColumn;
        if (chanceArea.getHeight() > maxChanceH)
        {
            const auto trim = (chanceArea.getHeight() - maxChanceH) / 2;
            chanceArea.removeFromTop (trim);
            chanceArea.removeFromBottom (trim);
        }
        chanceSlider.setBounds (chanceArea);
        layoutChanceValueDisplay (chanceArea);

        // Dropout button — original SVG asset, square, centred
        const auto dropoutSize = juce::jmin (dropoutColumn.getWidth(),
                                              juce::roundToInt (static_cast<float> (dropoutColumn.getHeight()) * 0.7f));
        auto dropoutArea = juce::Rectangle<int> (dropoutSize, dropoutSize)
                               .withCentre (dropoutColumn.getCentre());
        dropoutButton.setBounds (dropoutArea);
    }

    void layoutFooterSections (const juce::Rectangle<int>& footerArea)
    {
        const auto footerHorizontalPadding = juce::roundToInt (static_cast<float> (owner.getWidth()) * (24.0f / refWidth));
        const auto footerTopPadding = juce::roundToInt (static_cast<float> (footerArea.getHeight()) * 0.14f);
        const auto footerBottomPadding = juce::roundToInt (static_cast<float> (footerArea.getHeight()) * 0.06f);
        auto contentArea = footerArea.reduced (footerHorizontalPadding, 0);
        contentArea.removeFromTop (footerTopPadding);
        contentArea.removeFromBottom (footerBottomPadding);

        const auto noiseWidth = juce::jlimit (juce::roundToInt (static_cast<float> (contentArea.getWidth()) * 0.36f),
                                              juce::roundToInt (static_cast<float> (contentArea.getWidth()) * 0.44f),
                                              juce::roundToInt (static_cast<float> (contentArea.getWidth()) * 0.40f));
        noisePanelBounds = contentArea.removeFromLeft (noiseWidth);
        characterPanelBounds = contentArea;

        // Layout vis screens as main controls (filling the panel content area)
        auto layoutVisInSlot = [] (juce::Component& vis, juce::Rectangle<int> slotBounds)
        {
            vis.setBounds (slotBounds);
        };

        auto noiseControlsArea = getPanelContentBounds (noisePanelBounds);

        const auto noiseGap = juce::jmax (6, juce::roundToInt (static_cast<float> (noiseControlsArea.getWidth()) * 0.025f));
        const auto noiseColumnWidth = juce::jmax (1, (noiseControlsArea.getWidth() - (noiseGap * 2)) / 3);

        auto noiseColumn = noiseControlsArea.removeFromLeft (noiseColumnWidth);
        layoutVisInSlot (noiseAmountVis, noiseColumn);
        noiseControlsArea.removeFromLeft (noiseGap);

        noiseColumn = noiseControlsArea.removeFromLeft (noiseColumnWidth);
        layoutVisInSlot (noiseFollowVis, noiseColumn);
        noiseControlsArea.removeFromLeft (noiseGap);
        layoutVisInSlot (noiseTypeVis, noiseControlsArea);

        auto characterControlsArea = getPanelContentBounds (characterPanelBounds);

        const auto characterGap = juce::jmax (5, juce::roundToInt (static_cast<float> (characterControlsArea.getWidth()) * 0.02f));
        const auto characterColumnWidth = juce::jmax (1, (characterControlsArea.getWidth() - (characterGap * 3)) / 4);

        auto characterColumn = characterControlsArea.removeFromLeft (characterColumnWidth);
        layoutVisInSlot (widthVis, characterColumn);
        characterControlsArea.removeFromLeft (characterGap);

        characterColumn = characterControlsArea.removeFromLeft (characterColumnWidth);
        layoutVisInSlot (muffleVis, characterColumn);
        characterControlsArea.removeFromLeft (characterGap);

        characterColumn = characterControlsArea.removeFromLeft (characterColumnWidth);
        layoutVisInSlot (warbleVis, characterColumn);
        characterControlsArea.removeFromLeft (characterGap);

        layoutVisInSlot (pitchDepthVis, characterControlsArea);
    }

    juce::Rectangle<int> getPanelContentBounds (const juce::Rectangle<int>& panelBounds) const
    {
        // Title is now drawn above the panel body, so skip the title
        // height before computing the content area inside the panel.
        const auto titleHeight = juce::jmax (10, juce::roundToInt (static_cast<float> (panelBounds.getHeight()) * 0.14f));
        auto bodyBounds = panelBounds.withTrimmedTop (titleHeight);

        auto contentArea = bodyBounds.reduced (juce::roundToInt (static_cast<float> (bodyBounds.getWidth()) * 0.03f),
                                               juce::roundToInt (static_cast<float> (bodyBounds.getHeight()) * 0.04f));
        contentArea.removeFromTop (juce::jmax (2, juce::roundToInt (static_cast<float> (bodyBounds.getHeight()) * 0.02f)));
        return contentArea;
    }

    void paintPanels (juce::Graphics& graphics) const
    {
        // Use a consistent title height across all panels, derived from the footer panels
        const auto consistentTitleHeight = noisePanelBounds.isEmpty()
                                               ? 0.0f
                                               : juce::jmax (10.0f, static_cast<float> (noisePanelBounds.getHeight()) * 0.14f);

        // Mix panel — distinct recessed area to visually separate from the dropout knob
        if (! mixPanelBounds.isEmpty())
        {
            const auto mixArea = mixPanelBounds.toFloat();
            const auto cr = juce::jmin (mixArea.getHeight() * 0.14f, 7.0f);

            // Darker inset background
            graphics.setColour (juce::Colour (0x30000000));
            graphics.fillRoundedRectangle (mixArea, cr);

            // Thin separator line above the mix panel
            const auto separatorY = mixArea.getY() - 2.0f;
            const auto sepInset = mixArea.getWidth() * 0.08f;
            graphics.setColour (juce::Colour (0x28ffffff));
            graphics.drawLine (mixArea.getX() + sepInset, separatorY,
                               mixArea.getRight() - sepInset, separatorY, 0.75f);

            // Subtle outline
            graphics.setColour (juce::Colour (0x18ffffff));
            graphics.drawRoundedRectangle (mixArea.reduced (0.5f), cr, 0.75f);
        }

        Ui::drawPanel (graphics, triggerPanelBounds.toFloat(), "", {}, consistentTitleHeight);
        auto footerStyle = Ui::PanelStyle();
        footerStyle.accentColour = juce::Colour (0xff687980);
        footerStyle.bodyTopColour = juce::Colour (0xff2c2f31);
        footerStyle.bodyBottomColour = juce::Colour (0xff1e2022);
        footerStyle.outlineColour = juce::Colour (0x36ffffff);
        footerStyle.shadowColour = juce::Colour (0x20000000);

        Ui::drawPanel (graphics, noisePanelBounds.toFloat(), "Noise", footerStyle, consistentTitleHeight);
        Ui::drawPanel (graphics, characterPanelBounds.toFloat(), "Character", footerStyle, consistentTitleHeight);

        paintPanelDividers (graphics, noisePanelBounds, { &noiseAmountSlider, &noiseFollowSlider, &noiseTypeBox });
        paintPanelDividers (graphics, characterPanelBounds, { &widthSlider, &muffleSlider, &warbleSlider, &pitchAmountSlider });
        paintPanelDividers (graphics, triggerPanelBounds, { &chanceSlider, &dropoutButton });
    }

    void paintPanelDividers (juce::Graphics& graphics,
                             const juce::Rectangle<int>& panelBounds,
                             std::initializer_list<const juce::Component*> controls) const
    {
        if (panelBounds.isEmpty())
            return;

        // Skip the title area above the panel body (use consistent height from footer panels)
        const auto titleHeight = ! noisePanelBounds.isEmpty()
                                     ? juce::jmax (10.0f, static_cast<float> (noisePanelBounds.getHeight()) * 0.14f)
                                     : juce::jmax (10.0f, static_cast<float> (panelBounds.getHeight()) * 0.14f);
        const auto sectionArea = panelBounds.toFloat().withTrimmedTop (titleHeight);

        auto iterator = controls.begin();

        for (; iterator != controls.end(); ++iterator)
        {
            const auto* leftControl = *iterator;
            const auto* rightControl = std::next (iterator) != controls.end() ? *std::next (iterator) : nullptr;

            if (leftControl == nullptr || rightControl == nullptr)
                continue;

            const auto dividerX = juce::roundToInt ((static_cast<float> (leftControl->getBounds().getRight())
                                                     + static_cast<float> (rightControl->getBounds().getX()))
                                                    * 0.5f);

            graphics.setColour (juce::Colour (0x24000000));
            graphics.drawLine (static_cast<float> (dividerX) + 1.0f,
                               sectionArea.getY() + sectionArea.getHeight() * 0.22f,
                               static_cast<float> (dividerX) + 1.0f,
                               sectionArea.getBottom() - sectionArea.getHeight() * 0.14f,
                               1.0f);

            graphics.setColour (juce::Colour (0x18ffffff));
            graphics.drawLine (static_cast<float> (dividerX),
                               sectionArea.getY() + sectionArea.getHeight() * 0.22f,
                               static_cast<float> (dividerX),
                               sectionArea.getBottom() - sectionArea.getHeight() * 0.14f,
                               1.0f);
        }
    }

    void setupRotarySlider (juce::Slider& slider, juce::LookAndFeel* lookAndFeel = nullptr)
    {
        slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        slider.setLookAndFeel (lookAndFeel);
        slider.setMouseDragSensitivity (240);
        owner.addAndMakeVisible (slider);
    }

    void configurePercentSlider (juce::Slider& slider, double defaultValue)
    {
        slider.setRange (0.0, 100.0, 0.01);
        slider.setNumDecimalPlacesToDisplay (0);
        slider.setDoubleClickReturnValue (true, defaultValue);
    }

    void setupChoiceBox (juce::ComboBox& comboBox, const juce::StringArray& choices)
    {
        comboBox.setLookAndFeel (&footerChoiceLookAndFeel);
        comboBox.setJustificationType (juce::Justification::centred);
        comboBox.setMouseCursor (juce::MouseCursor::PointingHandCursor);
        comboBox.setScrollWheelEnabled (false);

        for (auto index = 0; index < choices.size(); ++index)
            comboBox.addItem (choices[index], index + 1);

        owner.addAndMakeVisible (comboBox);
    }


    void initialiseSliders()
    {
        setupRotarySlider (amountSlider, &amountKnobLookAndFeel);
        juce::Slider::RotaryParameters amountRotaryParameters;
        amountRotaryParameters.startAngleRadians = 0.0f;
        amountRotaryParameters.endAngleRadians = 4.7f;
        amountRotaryParameters.stopAtEnd = true;
        amountSlider.setRotaryParameters (amountRotaryParameters);
        configurePercentSlider (amountSlider, 50.0);

        setupRotarySlider (chanceSlider, &chanceSliderLookAndFeel);
        configurePercentSlider (chanceSlider, 50.0);

        setupRotarySlider (widthSlider, &footerKnobLookAndFeel);
        configurePercentSlider (widthSlider, 0.0);

        setupRotarySlider (noiseAmountSlider, &footerKnobLookAndFeel);
        configurePercentSlider (noiseAmountSlider, 0.0);

        setupRotarySlider (muffleSlider, &footerKnobLookAndFeel);
        configurePercentSlider (muffleSlider, 0.0);

        setupRotarySlider (warbleSlider, &footerKnobLookAndFeel);
        configurePercentSlider (warbleSlider, 0.0);

        setupRotarySlider (pitchAmountSlider, &footerKnobLookAndFeel);
        configurePercentSlider (pitchAmountSlider, 100.0);

        setupRotarySlider (noiseFollowSlider, &footerKnobLookAndFeel);
        configurePercentSlider (noiseFollowSlider, 100.0);
    }

    void initialiseDiscreteFooterControls()
    {
        setupChoiceBox (noiseTypeBox, Parameters::noiseTypeChoices());

        setupRotarySlider (mixSlider, &footerKnobLookAndFeel);
        configurePercentSlider (mixSlider, 100.0);
        mixSlider.setVisible (false); // hidden rotary — the mix display is the visible control
    }

    void initialiseValueDisplays()
    {
        mixValueDisplay = std::make_unique<Ui::MixValueDisplay> (mixSlider);
        owner.addAndMakeVisible (*mixValueDisplay);

        amountValueEditor.onEditingChanged = [this] (bool) { reactiveNames.repaint(); };
        chanceValueEditor.onEditingChanged = [this] (bool) { chanceSlider.repaint(); };
        chanceValueEditor.setOutlineStyle (juce::Colour (0xff262b33),
                                           [this] (const juce::Path& valuePath)
                                           {
                                               const auto range = chanceSlider.getRange();
                                               const auto normalised = range.getLength() > 0.0
                                                                           ? static_cast<float> ((chanceSlider.getValue() - range.getStart()) / range.getLength())
                                                                           : 0.0f;
                                               const auto fillBoundaryInEditor = static_cast<float> (chanceSlider.getX())
                                                                                + static_cast<float> (chanceSlider.getWidth()) * normalised
                                                                                - static_cast<float> (chanceValueEditor.getX());
                                               return fillBoundaryInEditor >= valuePath.getBounds().getX()
                                                          ? static_cast<float> (chanceSlider.getHeight()) / 30.0f
                                                          : 0.0f;
                                           });
        amountSlider.setValueEditor (&amountValueEditor);
        chanceSlider.setValueEditor (&chanceValueEditor);
        amountSlider.onValueBoxVisibilityChanged = [this] { reactiveNames.repaint(); };
        owner.addAndMakeVisible (amountValueEditor);
        owner.addAndMakeVisible (chanceValueEditor);
    }

    void initialiseModeButtons()
    {
        const auto& modeNames = Parameters::modeChoices();

        for (auto index = 0; index < modeNames.size(); ++index)
        {
            auto* button = modeButtons.add (new juce::ToggleButton());
            button->setName (modeNames[index]);
            button->setRadioGroupId (modeButtonRadioGroupId);
            button->setClickingTogglesState (true);
            button->setLookAndFeel (&modeButtonLookAndFeel);
            button->onClick = [this, index]
            {
                modeComboBox.setSelectedItemIndex (index, juce::sendNotificationSync);
            };

            modeComboBox.addItem (modeNames[index], index + 1);
            owner.addAndMakeVisible (button);
        }

        modeComboBox.setVisible (false);
        modeComboBox.onChange = [this] { updateModeButtonsFromComboBox(); };
        owner.addChildComponent (modeComboBox);
    }

    void initialiseButtons()
    {
        owner.addAndMakeVisible (presetStrip);
        presetStrip.setBrowserParent (&owner);
        presetStrip.setTextColour (juce::Colour (0xff9c9c86));
        presetStrip.onDrawBackground = [this] (juce::Graphics& graphics,
                                               juce::Rectangle<int> area,
                                               bool isMouseOver,
                                               bool isMenuOpen)
        {
            const auto stateIndex = isMenuOpen ? 2 : isMouseOver ? 1 : 0;
            auto barArea = area.toFloat();
            barArea.setWidth (barArea.getWidth() * (475.0f / 562.0f));

            const auto& stateImage = presetBarStateImages[static_cast<std::size_t> (stateIndex)];

            if (stateImage.isValid())
                graphics.drawImage (stateImage, barArea, juce::RectanglePlacement::stretchToFit);
        };
        presetStrip.onConfigureFont = [] (juce::Graphics& graphics, bool, bool)
        {
            graphics.setColour (juce::Colours::transparentBlack);
        };

        YumPresetMenu::PresetArrowImagesInitializer arrowImages;
        arrowImages.prevNormal = Ui::createDrawable (BinaryData::Preset_Back_Normal_svg, BinaryData::Preset_Back_Normal_svgSize);
        arrowImages.prevHover = Ui::createDrawable (BinaryData::Preset_Back_Over_svg, BinaryData::Preset_Back_Over_svgSize);
        arrowImages.prevClick = Ui::createDrawable (BinaryData::Preset_Back_Click_svg, BinaryData::Preset_Back_Click_svgSize);
        arrowImages.nextNormal = Ui::createDrawable (BinaryData::Preset_Forward_Normal_svg, BinaryData::Preset_Forward_Normal_svgSize);
        arrowImages.nextHover = Ui::createDrawable (BinaryData::Preset_Forward_Over_svg, BinaryData::Preset_Forward_Over_svgSize);
        arrowImages.nextClick = Ui::createDrawable (BinaryData::Preset_Forward_Click_svg, BinaryData::Preset_Forward_Click_svgSize);
        presetStrip.setArrowImages (arrowImages);

        presetStrip.addAndMakeVisible (presetNameOverlay);

        owner.addAndMakeVisible (display);

        dropoutButton.setLookAndFeel (&dropoutButtonLookAndFeel);
        dropoutButton.setClickingTogglesState (false);
        dropoutButton.onStateChange = [this]
        {
            setTriggerParameter (dropoutButton.isDown());
        };
        owner.addAndMakeVisible (dropoutButton);

        const auto logoNormal = Ui::createDrawable (BinaryData::LofiSeries_Logo_Normal_svg,
                                                     BinaryData::LofiSeries_Logo_Normal_svgSize);
        const auto logoHover = Ui::createDrawable (BinaryData::LofiSeries_Logo_Over_svg,
                                                    BinaryData::LofiSeries_Logo_Over_svgSize);
        const auto logoClick = Ui::createDrawable (BinaryData::LofiSeries_Logo_Click_svg,
                                                    BinaryData::LofiSeries_Logo_Click_svgSize);

        logoButton.setImages (logoNormal.get(),
                              logoHover.get(),
                              logoClick.get(),
                              nullptr,
                              logoNormal.get(),
                              logoHover.get(),
                              logoClick.get(),
                              nullptr);
        logoButton.setEdgeIndent (0);
        logoButton.setMouseCursor (juce::MouseCursor::PointingHandCursor);
        logoButton.setWantsKeyboardFocus (false);
        logoButton.setTooltip ("Open Manual");
        logoButton.onClick = [this]
        {
            const auto result = ManualLauncher::installAndOpen (ProductConfig::companyName(),
                                                                ProductConfig::productName());

            if (result.failed())
            {
                juce::NativeMessageBox::showMessageBoxAsync (juce::MessageBoxIconType::WarningIcon,
                                                             "Manual",
                                                             result.getErrorMessage(),
                                                             &owner);
            }
        };
        owner.addAndMakeVisible (logoButton);

        yumLogo.setStillImageAlpha (0.75f);
        yumLogo.onClick = [this]
        {
            if (owner.onYumLogoClicked != nullptr)
                owner.onYumLogoClicked();
        };
        owner.addAndMakeVisible (yumLogo);
    }

    void initialiseKnobVisualisations()
    {
        noiseAmountVis.setLabel ("Amount");
        noiseFollowVis.setLabel ("Follow");
        noiseTypeVis.setFooterLabels ("Type", "Type");
        widthVis.setLabel ("Width");
        muffleVis.setLabel ("Muffle");
        warbleVis.setLabel ("Warble");
        pitchDepthVis.setLabel ("Pitch Depth");

        noiseAmountVis.setName ("Noise Amount");
        noiseFollowVis.setName ("Noise Follow");
        noiseTypeVis.setName ("Noise Type");

        owner.addAndMakeVisible (noiseAmountVis);
        owner.addAndMakeVisible (noiseFollowVis);
        owner.addAndMakeVisible (noiseTypeVis);
        owner.addAndMakeVisible (widthVis);
        owner.addAndMakeVisible (muffleVis);
        owner.addAndMakeVisible (warbleVis);
        owner.addAndMakeVisible (pitchDepthVis);

        // Hide the rotary knobs — vis screens are now the primary controls
        noiseAmountSlider.setVisible (false);
        noiseFollowSlider.setVisible (false);
        widthSlider.setVisible (false);
        muffleSlider.setVisible (false);
        warbleSlider.setVisible (false);
        pitchAmountSlider.setVisible (false);
        noiseTypeBox.setVisible (false);

        // Hide the old footer labels (now integrated into vis screens)
        noiseAmountLabel.setVisible (false);
        noiseFollowLabel.setVisible (false);
        noiseTypeLabel.setVisible (false);
        widthLabel.setVisible (false);
        muffleLabel.setVisible (false);
        warbleLabel.setVisible (false);
        pitchAmountLabel.setVisible (false);

        // Trigger section: original assets for chance & dropout
    }

    void initialiseReactiveNames()
    {
        reactiveNames.setTextColours (juce::Colour (0xff111111),
                                      juce::Colour (0xff999999),
                                      juce::Colour (0xff333333));

        reactiveNames.addEntry (amountSlider, "Dropout");

        owner.addAndMakeVisible (reactiveNames);
    }

    void initialiseSectionLabels()
    {
        auto initialiseFooterLabel = [this] (FooterControlLabel& label,
                                             juce::Component& targetComponent,
                                             const juce::String& text,
                                             float fontHeightScale = 0.62f,
                                             juce::Justification justification = juce::Justification::centred)
        {
            label.setTargetComponent (&targetComponent);
            label.setText (text);
            label.setTextColour (footerTextColour, footerTextColour.withMultipliedAlpha (0.5f));
            label.setFontHeightScale (fontHeightScale);
            label.setJustification (justification);
            owner.addAndMakeVisible (label);
        };

        initialiseFooterLabel (chanceLabel, chanceSlider, "CHANCE", 0.7f);
        initialiseFooterLabel (dropoutLabel, dropoutButton, "TRIGGER", 0.66f);
        initialiseFooterLabel (noiseAmountLabel, noiseAmountSlider, "AMOUNT");
        initialiseFooterLabel (noiseFollowLabel, noiseFollowSlider, "FOLLOW");
        initialiseFooterLabel (noiseTypeLabel, noiseTypeBox, "TYPE", 0.54f);
        initialiseFooterLabel (widthLabel, widthSlider, "WIDTH");
        initialiseFooterLabel (muffleLabel, muffleSlider, "MUFFLE");
        initialiseFooterLabel (warbleLabel, warbleSlider, "WARBLE");
        initialiseFooterLabel (pitchAmountLabel, pitchAmountSlider, "PITCH DEPTH", 0.46f);
    }

    void layoutSectionLabels()
    {
        auto layoutFooterLabel = [] (FooterControlLabel& label,
                                     const juce::Rectangle<int>& panelBounds,
                                     juce::Component& component,
                                     float widthScale = 0.98f)
        {
            label.setVisible (! panelBounds.isEmpty());

            if (panelBounds.isEmpty())
                return;

            const auto labelHeight = juce::jmax (11, juce::roundToInt (static_cast<float> (panelBounds.getHeight()) * 0.115f));
            const auto labelBottomPadding = juce::jmax (4, juce::roundToInt (static_cast<float> (panelBounds.getHeight()) * 0.03f));
            const auto labelTopGap = juce::jmax (4, juce::roundToInt (static_cast<float> (panelBounds.getHeight()) * 0.05f));
            auto labelArea = juce::Rectangle<int> (juce::roundToInt (static_cast<float> (component.getBounds().getWidth()) * widthScale),
                                                   labelHeight);
            labelArea.setX (component.getBounds().getCentreX() - (labelArea.getWidth() / 2));
            labelArea.setY (component.getBounds().getBottom() + labelTopGap);

            const auto maxBottom = panelBounds.getBottom() - labelBottomPadding;

            if (labelArea.getBottom() > maxBottom)
                labelArea.setBottom (maxBottom);

            label.setBounds (labelArea);
        };

        if (! noisePanelBounds.isEmpty())
        {
            layoutFooterLabel (noiseAmountLabel, noisePanelBounds, noiseAmountSlider);
            layoutFooterLabel (noiseFollowLabel, noisePanelBounds, noiseFollowSlider);
            layoutFooterLabel (noiseTypeLabel, noisePanelBounds, noiseTypeBox, 0.68f);
        }
        else
        {
            noiseAmountLabel.setVisible (false);
            noiseFollowLabel.setVisible (false);
            noiseTypeLabel.setVisible (false);
        }

        if (! characterPanelBounds.isEmpty())
        {
            layoutFooterLabel (widthLabel, characterPanelBounds, widthSlider);
            layoutFooterLabel (muffleLabel, characterPanelBounds, muffleSlider);
            layoutFooterLabel (warbleLabel, characterPanelBounds, warbleSlider);
            layoutFooterLabel (pitchAmountLabel, characterPanelBounds, pitchAmountSlider);
        }
        else
        {
            widthLabel.setVisible (false);
            muffleLabel.setVisible (false);
            warbleLabel.setVisible (false);
            pitchAmountLabel.setVisible (false);
        }
    }

    void createAttachments()
    {
        auto& state = processor.valueTreeState();

        amountAttachment = std::make_unique<SliderAttachment> (state, Parameters::Ids::amount, amountSlider);
        chanceAttachment = std::make_unique<SliderAttachment> (state, Parameters::Ids::chance, chanceSlider);
        widthAttachment = std::make_unique<SliderAttachment> (state, Parameters::Ids::width, widthSlider);
        noiseAmountAttachment = std::make_unique<SliderAttachment> (state, Parameters::Ids::noiseAmount, noiseAmountSlider);
        muffleAttachment = std::make_unique<SliderAttachment> (state, Parameters::Ids::muffle, muffleSlider);
        pitchAmountAttachment = std::make_unique<SliderAttachment> (state, Parameters::Ids::pitchAmount, pitchAmountSlider);
        warbleAttachment = std::make_unique<SliderAttachment> (state, Parameters::Ids::warble, warbleSlider);
        noiseFollowAttachment = std::make_unique<SliderAttachment> (state, Parameters::Ids::noiseFollow, noiseFollowSlider);
        mixAttachment = std::make_unique<SliderAttachment> (state, Parameters::Ids::mix, mixSlider);
        noiseTypeAttachment = std::make_unique<ComboAttachment> (state, Parameters::Ids::noiseType, noiseTypeBox);
        modeAttachment = std::make_unique<ComboAttachment> (state, Parameters::Ids::mode, modeComboBox);

        triggerParameter = state.getParameter (Parameters::Ids::trigger);
    }

    void updateModeButtonsFromComboBox()
    {
        const auto selectedIndex = modeComboBox.getSelectedItemIndex();

        for (auto index = 0; index < modeButtons.size(); ++index)
            modeButtons[index]->setToggleState (index == selectedIndex, juce::dontSendNotification);
    }

    void setTriggerParameter (bool isPressed)
    {
        if (triggerParameter == nullptr)
            return;

        if (isPressed && ! triggerGestureActive)
        {
            triggerParameter->beginChangeGesture();
            triggerGestureActive = true;
        }

        triggerParameter->setValueNotifyingHost (triggerParameter->convertTo0to1 (isPressed ? 1.0f : 0.0f));

        if (! isPressed && triggerGestureActive)
        {
            triggerParameter->endChangeGesture();
            triggerGestureActive = false;
        }
    }

    void layoutChanceValueDisplay (const juce::Rectangle<int>& chanceArea)
    {
        if (chanceValueDisplay == nullptr)
            return;

        const auto mainUiArea = getMainUiArea();
        const auto refDisplayWidth = juce::roundToInt (static_cast<float> (mainUiArea.getWidth()) * (130.0f / refWidth));
        const auto refDisplayHeight = juce::roundToInt (static_cast<float> (mainUiArea.getHeight()) * (46.0f / refHeight));

        auto chanceLabelArea = juce::Rectangle<int> (refDisplayWidth, refDisplayHeight);
        chanceLabelArea.setCentre (chanceArea.getCentre().translated (0, juce::roundToInt (static_cast<float> (chanceArea.getHeight()) * 0.08f)));
        chanceLabelArea.reduce (juce::roundToInt (static_cast<float> (refDisplayHeight) * 0.05f),
                                juce::roundToInt (static_cast<float> (refDisplayHeight) * 0.05f));

        chanceValueDisplay->setBounds (chanceLabelArea);
    }

    juce::Rectangle<int> layoutModeButtons()
    {
        const auto modeArea = scaledRect (809, 72, 205, 274);
        constexpr auto referenceStep = 39.1667f;

        for (auto index = 0; index < modeButtons.size(); ++index)
        {
            const auto referenceY = juce::roundToInt (72.0f + static_cast<float> (index) * referenceStep);
            modeButtons[index]->setBounds (scaledRect (809, referenceY, 205, 39));
        }

        return modeArea;
    }

    void layoutPresetStrip (const juce::Rectangle<int>& area)
    {
        auto headerArea = area;
        headerArea = headerArea.removeFromTop (juce::roundToInt (static_cast<float> (area.getHeight()) * 0.137f));
        const auto presetsHeight = juce::roundToInt (static_cast<float> (headerArea.getHeight()) * 0.65f);
        const auto presetWidthReduction = juce::roundToInt (static_cast<float> (owner.getWidth()) * (80.0f / refWidth));
        const auto presetsWidth = juce::jmax (1, juce::roundToInt (static_cast<float> (headerArea.getWidth()) * 0.6f) - presetWidthReduction);

        juce::Rectangle<int> presetArea (presetsWidth, presetsHeight);
        presetArea.setCentre (headerArea.getCentre());
        presetStrip.setBounds (presetArea);
    }

    juce::Rectangle<int> scaledLcdBounds (float logicalX) const
    {
        constexpr float effectLeft = 11.0f;
        constexpr float effectTop = 12.0f;
        constexpr float effectWidth = 128.0f;
        constexpr float totalHeight = 116.2977066f;
        return scaledRectF (logicalX - effectLeft,
                            392.0f - effectTop,
                            effectWidth,
                            totalHeight).toNearestInt();
    }

    void layoutPresetArrows()
    {
        std::vector<juce::Component*> arrows;

        for (auto* child : presetStrip.getChildren())
        {
            if (dynamic_cast<YumPresetMenu::ArrowButton*> (child) != nullptr
                && child->isVisible()
                && ! child->getBounds().isEmpty())
                arrows.push_back (child);
        }

        std::sort (arrows.begin(), arrows.end(), [] (const auto* lhs, const auto* rhs)
        {
            return lhs->getX() < rhs->getX();
        });

        if (arrows.size() < 2)
            return;

        const auto scaleX = static_cast<float> (presetStrip.getWidth()) / 562.0f;
        const auto buttonWidth = juce::roundToInt (35.0f * scaleX);
        arrows[arrows.size() - 2]->setBounds (juce::roundToInt (489.0f * scaleX),
                                              0,
                                              buttonWidth,
                                              presetStrip.getHeight());
        arrows.back()->setBounds (juce::roundToInt (527.0f * scaleX),
                                  0,
                                  buttonWidth,
                                  presetStrip.getHeight());
    }

    void layoutReactiveNames (const juce::Rectangle<int>& modeArea)
    {
        reactiveNames.setBounds (owner.getLocalBounds());

        juce::ignoreUnused (modeArea);
        const auto mainUiHeight = static_cast<float> (owner.getHeight());

        reactiveNames.setFont (Ui::getVcrFont (mainUiHeight * (20.0f / refHeight)));
        reactiveNames.setEntryPosition (amountSlider, scaledRect (84, 79, 84, 22).getCentre());
    }

    void updateDisplayBackgroundSnapshot()
    {
        const auto areaToCapture = display.getBounds();

        if (areaToCapture.isEmpty())
            return;

        const auto wasVisible = display.isVisible();
        display.setVisible (false);
        auto snapshot = owner.createComponentSnapshot (areaToCapture, true);
        display.setVisible (wasVisible);
        display.setBackgroundSnapshot (std::move (snapshot));
    }

    void clearLookAndFeels() noexcept
    {
        amountSlider.setLookAndFeel (nullptr);
        chanceSlider.setLookAndFeel (nullptr);
        widthSlider.setLookAndFeel (nullptr);
        noiseAmountSlider.setLookAndFeel (nullptr);
        muffleSlider.setLookAndFeel (nullptr);
        pitchAmountSlider.setLookAndFeel (nullptr);
        warbleSlider.setLookAndFeel (nullptr);
        noiseFollowSlider.setLookAndFeel (nullptr);
        mixSlider.setLookAndFeel (nullptr);
        noiseTypeBox.setLookAndFeel (nullptr);
        dropoutButton.setLookAndFeel (nullptr);

        for (auto* button : modeButtons)
            button->setLookAndFeel (nullptr);
    }

    EditorComponent& owner;
    PluginProcessor& processor;
    Ui::PresetAlertAnchor presetAlertAnchor;
    PresetMenu presetStrip;
    PresetNameOverlay presetNameOverlay;
    VisualisationDisplayComponent display;
    juce::DrawableButton logoButton;
    YumLogo yumLogo;

    Ui::ContinuousParameterSlider amountSlider;
    Ui::ContinuousParameterSlider chanceSlider;
    juce::Slider widthSlider;
    juce::Slider noiseAmountSlider;
    juce::Slider muffleSlider;
    juce::Slider pitchAmountSlider;
    juce::Slider warbleSlider;
    juce::Slider noiseFollowSlider;
    juce::Slider mixSlider;
    juce::ComboBox noiseTypeBox;

    Ui::InlineSliderValueEditor amountValueEditor;
    Ui::InlineSliderValueEditor chanceValueEditor;

    Ui::NoiseAmountVisualisation noiseAmountVis;
    Ui::NoiseFollowVisualisation noiseFollowVis;
    Ui::NoiseTypeVisualisation noiseTypeVis;
    Ui::WidthVisualisation widthVis;
    Ui::MuffleVisualisation muffleVis;
    Ui::WarbleVisualisation warbleVis;
    Ui::PitchDepthVisualisation pitchDepthVis;

    Ui::ChanceVisualisation chanceVis;
    Ui::DropoutButtonVisualisation dropoutVis;

    std::unique_ptr<Ui::ChanceValueDisplay> chanceValueDisplay;
    std::unique_ptr<Ui::MixValueDisplay> mixValueDisplay;
    FooterControlLabel mixLabel;
    FooterControlLabel chanceLabel;
    FooterControlLabel dropoutLabel;
    FooterControlLabel noiseAmountLabel;
    FooterControlLabel noiseFollowLabel;
    FooterControlLabel noiseTypeLabel;
    FooterControlLabel widthLabel;
    FooterControlLabel muffleLabel;
    FooterControlLabel warbleLabel;
    FooterControlLabel pitchAmountLabel;
    ReactiveNameOverlay reactiveNames;

    juce::OwnedArray<juce::ToggleButton> modeButtons;
    juce::ComboBox modeComboBox;
    juce::ToggleButton dropoutButton;
    Ui::AmountKnobLookAndFeel amountKnobLookAndFeel;
    Ui::ChanceSliderLookAndFeel chanceSliderLookAndFeel;
    Ui::FooterKnobLookAndFeel footerKnobLookAndFeel;
    Ui::FooterChoiceLookAndFeel footerChoiceLookAndFeel;
    Ui::ModeButtonLookAndFeel modeButtonLookAndFeel;
    Ui::DropoutButtonLookAndFeel dropoutButtonLookAndFeel;

    std::unique_ptr<SliderAttachment> amountAttachment;
    std::unique_ptr<SliderAttachment> chanceAttachment;
    std::unique_ptr<SliderAttachment> widthAttachment;
    std::unique_ptr<SliderAttachment> noiseAmountAttachment;
    std::unique_ptr<SliderAttachment> muffleAttachment;
    std::unique_ptr<SliderAttachment> pitchAmountAttachment;
    std::unique_ptr<SliderAttachment> warbleAttachment;
    std::unique_ptr<SliderAttachment> noiseFollowAttachment;
    std::unique_ptr<SliderAttachment> mixAttachment;
    std::unique_ptr<ComboAttachment> noiseTypeAttachment;
    std::unique_ptr<ComboAttachment> modeAttachment;

    juce::RangedAudioParameter* triggerParameter = nullptr;
    bool triggerGestureActive = false;
    juce::Rectangle<int> mixPanelBounds;
    juce::Rectangle<int> triggerPanelBounds;
    juce::Rectangle<int> noisePanelBounds;
    juce::Rectangle<int> characterPanelBounds;
    juce::Rectangle<int> displayArea;
    juce::Image backgroundImage;
    std::array<juce::Image, 3> presetBarStateImages;
    juce::ImageComponent footerShineOverlay;
    std::unique_ptr<juce::Drawable> noiseBorder;
    std::unique_ptr<juce::Drawable> characterBorder;
    std::array<std::unique_ptr<juce::Drawable>, 3> presetBarStates;
};

int EditorComponent::defaultWidth() noexcept
{
    return minimumWidth();
}

int EditorComponent::defaultHeight() noexcept
{
    return juce::roundToInt (static_cast<float> (minimumWidth()) * (refHeight / refWidth));
}

int EditorComponent::minimumWidth() noexcept
{
    return 814;
}

int EditorComponent::minimumHeight() noexcept
{
    return defaultHeight();
}

int EditorComponent::maximumWidth() noexcept
{
    return 2600;
}

int EditorComponent::maximumHeight() noexcept
{
    return juce::roundToInt (static_cast<float> (maximumWidth()) * (refHeight / refWidth));
}

float EditorComponent::aspectRatio() noexcept
{
    return refWidth / refHeight;
}

EditorComponent::EditorComponent (PluginProcessor& processor)
    : impl (std::make_unique<Impl> (*this, processor))
{
}

EditorComponent::~EditorComponent() = default;

void EditorComponent::paint (juce::Graphics& graphics)
{
    if (impl != nullptr)
        impl->paint (graphics);
}

void EditorComponent::resized()
{
    if (impl != nullptr)
        impl->resized();
}
} // namespace BA::PitchDropout
