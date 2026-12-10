#include "PitchDropoutLookAndFeel.h"

// LoFi Rack: binary data comes from the panel wrapper (<Panel>Panel.cpp).

namespace BA::PitchDropout::Ui
{
namespace
{
const juce::Identifier inlineValueEditingProperty { "inlineValueEditing" };

juce::Path createCleanBarMask (juce::Rectangle<float> area, float referenceWidth)
{
    constexpr float referenceHeight = 30.0f;
    constexpr float referenceInset = 2.0f;
    constexpr float referenceRadius = 5.0f;
    const auto scaleX = area.getWidth() / referenceWidth;
    const auto scaleY = area.getHeight() / referenceHeight;
    const auto innerArea = area.reduced (referenceInset * scaleX, referenceInset * scaleY);

    juce::Path mask;
    mask.addRoundedRectangle (innerArea,
                              juce::jmin (referenceRadius * scaleX,
                                          referenceRadius * scaleY));
    return mask;
}

juce::Image createSliderShadowOverlay (float referenceWidth)
{
    constexpr float referenceHeight = 30.0f;
    constexpr float renderScale = 4.0f;
    const auto width = juce::roundToInt (referenceWidth * renderScale);
    const auto height = juce::roundToInt (referenceHeight * renderScale);
    juce::Image overlay (juce::Image::ARGB, width, height, true);
    juce::Graphics graphics (overlay);
    const auto area = overlay.getBounds().toFloat();

    juce::Path sliderClip;
    sliderClip.addRoundedRectangle (area, 7.0f * renderScale);

    juce::Graphics::ScopedSaveState save (graphics);
    graphics.reduceClipRegion (sliderClip);

    const auto drawInnerShadow = [&] (juce::Colour colour,
                                      float blurRadius,
                                      juce::Point<float> offset)
    {
        const auto margin = (blurRadius + juce::jmax (std::abs (offset.x), std::abs (offset.y)) + 2.0f)
                            * renderScale;
        juce::Path shadowCaster;
        shadowCaster.addRectangle (area.expanded (margin));
        shadowCaster.addRoundedRectangle (area, 7.0f * renderScale);
        shadowCaster.setUsingNonZeroWinding (false);

        juce::DropShadow (colour,
                          juce::jmax (1, juce::roundToInt (blurRadius * renderScale)),
                          { juce::roundToInt (offset.x * renderScale),
                            juce::roundToInt (offset.y * renderScale) })
            .drawForPath (graphics, shadowCaster);
    };

    drawInnerShadow (juce::Colours::black.withAlpha (0.59f), 6.1f, { 0.0f, 4.0f });
    drawInnerShadow (juce::Colours::black.withAlpha (0.25f), 6.8f, { 3.0f, -4.0f });
    return overlay;
}

juce::Path createVcrTextPath (const juce::Font& font,
                              const juce::String& text,
                              juce::Rectangle<float> area,
                              juce::Justification justification,
                              bool useEllipsesIfTooBig)
{
    juce::GlyphArrangement glyphs;
    glyphs.addCurtailedLineOfText (font,
                                  text,
                                  0.0f,
                                  0.0f,
                                  area.getWidth(),
                                  useEllipsesIfTooBig);
    glyphs.justifyGlyphs (0,
                          glyphs.getNumGlyphs(),
                          0.0f,
                          0.0f,
                          area.getWidth(),
                          area.getHeight(),
                          justification);

    juce::Path path;
    glyphs.createPath (path);
    path.applyTransform (juce::AffineTransform::translation (area.getX(), area.getY()));
    return path;
}

struct ValueTextPaths
{
    juce::Path editableText;
    juce::Path unitText;
};

ValueTextPaths createValueTextPaths (const juce::Font& font,
                                     const juce::String& editableText,
                                     const juce::String& unitText,
                                     juce::Rectangle<float> area,
                                     juce::Justification justification)
{
    juce::GlyphArrangement editableGlyphs;
    editableGlyphs.addLineOfText (font, editableText, 0.0f, 0.0f);

    juce::GlyphArrangement glyphs;
    glyphs.addLineOfText (font, editableText + unitText, 0.0f, 0.0f);
    glyphs.justifyGlyphs (0,
                          glyphs.getNumGlyphs(),
                          area.getX(),
                          area.getY(),
                          area.getWidth(),
                          area.getHeight(),
                          justification);

    ValueTextPaths paths;
    const auto editableGlyphCount = juce::jmin (editableGlyphs.getNumGlyphs(), glyphs.getNumGlyphs());

    for (auto glyphIndex = 0; glyphIndex < glyphs.getNumGlyphs(); ++glyphIndex)
    {
        auto& path = glyphIndex < editableGlyphCount ? paths.editableText : paths.unitText;
        glyphs.getGlyph (glyphIndex).createPath (path);
    }

    return paths;
}

void drawVcrTextPath (juce::Graphics& graphics,
                      const juce::Path& path,
                      juce::Colour fillColour,
                      juce::Colour outlineColour,
                      float outsideOutlineWidth)
{
    if (outsideOutlineWidth > 0.0f)
    {
        graphics.setColour (outlineColour);
        graphics.strokePath (path,
                             juce::PathStrokeType (outsideOutlineWidth * 2.0f,
                                                   juce::PathStrokeType::JointStyle::curved,
                                                   juce::PathStrokeType::EndCapStyle::rounded));
    }

    // JUCE centres path strokes. Filling again hides the inner half and leaves
    // the outside-only text stroke used in the Figma slider variants.
    graphics.setColour (fillColour);
    graphics.fillPath (path);
}

double getValueBoxClockMs() noexcept
{
    return juce::Time::getMillisecondCounterHiRes();
}
} // namespace

bool isInlineValueEditing (const juce::Slider& slider) noexcept
{
    return static_cast<bool> (slider.getProperties()[inlineValueEditingProperty]);
}

class InlineSliderValueEditor::Editor final : public juce::TextEditor
{
public:
    bool keyPressed (const juce::KeyPress& key) override
    {
        if (key == juce::KeyPress::returnKey)
        {
            if (onCommit != nullptr)
                onCommit();

            return true;
        }

        if (key.isKeyCode (juce::KeyPress::escapeKey))
        {
            if (onCancel != nullptr)
                onCancel();

            return true;
        }

        return juce::TextEditor::keyPressed (key);
    }

    void focusLost (FocusChangeType cause) override
    {
        juce::TextEditor::focusLost (cause);

        if (cause == juce::Component::focusChangedByMouseClick)
        {
            if (onCancel != nullptr)
                onCancel();

            return;
        }

        if (onCommit != nullptr)
            onCommit();
    }

    std::function<void()> onCommit;
    std::function<void()> onCancel;
};

void resetSliderToDefault (juce::Slider& slider)
{
    if (! slider.isEnabled() || ! slider.isDoubleClickReturnEnabled())
        return;

    const auto defaultValue = slider.getDoubleClickReturnValue();

    if (defaultValue < slider.getMinimum() || defaultValue > slider.getMaximum())
        return;

    juce::Slider::ScopedDragNotification dragNotification (slider);
    slider.setValue (defaultValue, juce::sendNotificationSync);
}

InlineSliderValueEditor::InlineSliderValueEditor (juce::Slider& sliderToEdit)
    : slider (sliderToEdit),
      editor (std::make_unique<Editor>())
{
    setInterceptsMouseClicks (false, true);
    addChildComponent (*editor);

    editor->setMultiLine (false);
    editor->setReturnKeyStartsNewLine (false);
    editor->setScrollbarsShown (false);
    editor->setPopupMenuEnabled (false);
    editor->setInputRestrictions (8, "0123456789.-");
    editor->setBorder ({});
    editor->setColour (juce::TextEditor::backgroundColourId, juce::Colours::transparentBlack);
    editor->setColour (juce::TextEditor::outlineColourId, juce::Colours::transparentBlack);
    editor->setColour (juce::TextEditor::focusedOutlineColourId, juce::Colours::transparentBlack);
    editor->setColour (juce::TextEditor::shadowColourId, juce::Colours::transparentBlack);
    editor->setColour (juce::TextEditor::highlightColourId, juce::Colours::white.withAlpha (0.18f));
    editor->onCommit = [this] { finishEdit (true); };
    editor->onCancel = [this] { finishEdit (false); };
    editor->addListener (this);
}

InlineSliderValueEditor::~InlineSliderValueEditor()
{
    stopListeningForOutsideInteractions();
    editor->removeListener (this);
    editor->onCommit = nullptr;
    editor->onCancel = nullptr;

    if (editing)
        slider.getProperties().remove (inlineValueEditingProperty);
}

void InlineSliderValueEditor::setStyle (juce::Font font,
                                        juce::Colour textColour,
                                        juce::Colour caretColour,
                                        juce::Justification justification,
                                        juce::String suffix)
{
    editorFont = std::move (font);
    editorTextColour = textColour;
    editorCaretColour = caretColour;
    editorJustification = justification;
    valueSuffix = std::move (suffix);

    editor->setFont (editorFont);
    editor->setJustification (editorJustification);
    // The editor keeps ownership of selection, keyboard input and the caret.
    // Its glyphs are transparent; paint() draws the exact VCR paths used by the
    // static readouts, including their conditional outside stroke.
    editor->setColour (juce::TextEditor::textColourId, juce::Colours::transparentBlack);
    editor->setColour (juce::TextEditor::highlightedTextColourId, juce::Colours::transparentBlack);
    editor->setColour (juce::CaretComponent::caretColourId, editorCaretColour);
    updateEditorBounds();
}

void InlineSliderValueEditor::setOutlineStyle (juce::Colour outlineColour,
                                               OutlineWidthProvider provider)
{
    editorOutlineColour = outlineColour;
    outlineWidthProvider = std::move (provider);
    repaint();
}

void InlineSliderValueEditor::setDirectDoubleClickEnabled (bool shouldHandleDoubleClicks)
{
    directDoubleClickEnabled = shouldHandleDoubleClicks;
    setInterceptsMouseClicks (shouldHandleDoubleClicks, true);
}

void InlineSliderValueEditor::beginEdit()
{
    if (editing)
        return;

    editing = true;
    slider.getProperties().set (inlineValueEditingProperty, true);

    const auto numberText = juce::String (juce::roundToInt (slider.getValue()));
    editor->setText (numberText, false);
    updateEditorBounds();
    editor->setVisible (true);
    editor->toFront (false);
    editor->grabKeyboardFocus();
    startListeningForOutsideInteractions();
    editor->setHighlightedRegion ({ numberText.length(), numberText.length() });
    editor->setCaretPosition (numberText.length());

    if (onEditingChanged != nullptr)
        onEditingChanged (true);

    if (auto* parent = getParentComponent())
        parent->repaint();
}

void InlineSliderValueEditor::paint (juce::Graphics& graphics)
{
    if (! editing)
        return;

    const auto textPaths = createValueTextPaths (editorFont,
                                                 editor->getText(),
                                                 valueSuffix,
                                                 getLocalBounds().toFloat(),
                                                 editorJustification);
    auto textPath = textPaths.editableText;
    textPath.addPath (textPaths.unitText);
    const auto outlineWidth = outlineWidthProvider != nullptr
                                  ? juce::jmax (0.0f, outlineWidthProvider (textPath))
                                  : 0.0f;

    drawVcrTextPath (graphics,
                     textPath,
                     editorTextColour,
                     editorOutlineColour,
                     outlineWidth);
}

void InlineSliderValueEditor::resized()
{
    updateEditorBounds();
}

void InlineSliderValueEditor::updateEditorBounds()
{
    const auto numberText = editing ? editor->getText()
                                    : juce::String (juce::roundToInt (slider.getValue()));
    const auto paths = createValueTextPaths (editorFont,
                                             numberText,
                                             valueSuffix,
                                             getLocalBounds().toFloat(),
                                             editorJustification);
    auto editableBounds = paths.editableText.getBounds().expanded (2.0f, 0.0f).toNearestInt();
    editableBounds.setY (0);
    editableBounds.setHeight (getHeight());
    editableBounds = editableBounds.getIntersection (getLocalBounds());

    if (editableBounds.isEmpty())
        editableBounds = getLocalBounds();

    editor->setBounds (editableBounds);
    editor->setFont (editorFont);
    editor->setJustification (juce::Justification::centred);
    editor->setIndents (0,
                        juce::jmax (0,
                                    juce::roundToInt ((static_cast<float> (editor->getHeight())
                                                       - editorFont.getHeight())
                                                      * 0.5f)));
}

bool InlineSliderValueEditor::hitTest (int x, int y)
{
    if (editing)
        return getLocalBounds().contains (x, y);

    if (! directDoubleClickEnabled)
        return false;

    const auto valueText = juce::String (juce::roundToInt (slider.getValue())) + valueSuffix;
    const auto valuePath = createVcrTextPath (editorFont,
                                              valueText,
                                              getLocalBounds().toFloat(),
                                              editorJustification,
                                              false);
    const auto horizontalPadding = juce::jmax (2.0f, static_cast<float> (getWidth()) * 0.03f);
    const auto verticalPadding = juce::jmax (2.0f, static_cast<float> (getHeight()) * 0.08f);
    return valuePath.getBounds()
        .expanded (horizontalPadding, verticalPadding)
        .contains (static_cast<float> (x), static_cast<float> (y));
}

bool InlineSliderValueEditor::isPointOverEditableText (int x, int y) const
{
    const auto numberText = editing ? editor->getText()
                                    : juce::String (juce::roundToInt (slider.getValue()));
    const auto paths = createValueTextPaths (editorFont,
                                             numberText,
                                             valueSuffix,
                                             getLocalBounds().toFloat(),
                                             editorJustification);
    const auto horizontalPadding = juce::jmax (2.0f, static_cast<float> (getWidth()) * 0.03f);
    const auto verticalPadding = juce::jmax (2.0f, static_cast<float> (getHeight()) * 0.08f);
    return paths.editableText.getBounds()
        .expanded (horizontalPadding, verticalPadding)
        .contains (static_cast<float> (x), static_cast<float> (y));
}

void InlineSliderValueEditor::mouseDoubleClick (const juce::MouseEvent& event)
{
    if (directDoubleClickEnabled && isPointOverEditableText (event.x, event.y))
        beginEdit();
}

void InlineSliderValueEditor::mouseDown (const juce::MouseEvent& event)
{
    if (editing && ! isEventInsideValueBox (event))
        finishEdit (false);
}

void InlineSliderValueEditor::textEditorTextChanged (juce::TextEditor&)
{
    if (editing && ! normalisingEditorText && valueSuffix.isNotEmpty())
    {
        const juce::ScopedValueSetter<bool> normalisingGuard (normalisingEditorText, true);
        const auto currentText = editor->getText();
        const auto oldCaret = editor->getCaretPosition();
        const auto allowedCharacters = juce::String { "0123456789.-" };
        const auto numberText = currentText.retainCharacters (allowedCharacters);
        const auto caretNumberText = currentText.substring (0, oldCaret).retainCharacters (allowedCharacters);

        if (currentText != numberText)
        {
            editor->setText (numberText, false);
            editor->setCaretPosition (juce::jmin (caretNumberText.length(), numberText.length()));
        }
    }

    updateEditorBounds();
    repaint();
}

void InlineSliderValueEditor::finishEdit (bool shouldCommit)
{
    if (! editing || finishingEdit)
        return;

    const juce::ScopedValueSetter<bool> finishGuard (finishingEdit, true);

    if (shouldCommit)
    {
        auto numericText = editor->getText().retainCharacters ("0123456789.-");

        if (numericText.isNotEmpty() && numericText != "-" && numericText != "." && numericText != "-.")
        {
            juce::Slider::ScopedDragNotification gesture (slider);
            const auto value = slider.snapValue (slider.getValueFromText (numericText), juce::Slider::notDragging);
            slider.setValue (value, juce::sendNotificationSync);
        }
    }

    editing = false;
    stopListeningForOutsideInteractions();
    slider.getProperties().remove (inlineValueEditingProperty);
    editor->setVisible (false);

    if (onEditingChanged != nullptr)
        onEditingChanged (false);

    if (auto* parent = getParentComponent())
        parent->repaint();
}

bool InlineSliderValueEditor::isEventInsideValueBox (const juce::MouseEvent& event) const noexcept
{
    const auto* originalComponent = event.originalComponent;
    return originalComponent == this
           || (originalComponent != nullptr && isParentOf (originalComponent));
}

void InlineSliderValueEditor::startListeningForOutsideInteractions()
{
    if (listeningForOutsideInteractions)
        return;

    juce::Desktop::getInstance().addGlobalMouseListener (this);
    listeningForOutsideInteractions = true;
}

void InlineSliderValueEditor::stopListeningForOutsideInteractions()
{
    if (! listeningForOutsideInteractions)
        return;

    juce::Desktop::getInstance().removeGlobalMouseListener (this);
    listeningForOutsideInteractions = false;
}

void ValueBoxVisibility::setHeldOpen (bool shouldBeHeldOpen, double nowMs) noexcept
{
    if (shouldBeHeldOpen)
    {
        heldOpen = true;
        return;
    }

    if (! heldOpen)
        return;

    heldOpen = false;
    fadeStartMs = nowMs + hideDelayMs;
}

float ValueBoxVisibility::getAlpha (double nowMs) const noexcept
{
    if (heldOpen || nowMs <= fadeStartMs)
        return 1.0f;

    const auto fadeProgress = (nowMs - fadeStartMs) / fadeDurationMs;
    return static_cast<float> (juce::jlimit (0.0, 1.0, 1.0 - fadeProgress));
}

ContinuousParameterSlider::ContinuousParameterSlider()
{
    startTimerHz (30);
}

ContinuousParameterSlider::~ContinuousParameterSlider()
{
    stopTimer();
}

void ContinuousParameterSlider::setValueEditor (InlineSliderValueEditor* editorToUse)
{
    valueEditor = editorToUse;
    updateValueBoxVisibility();
}

float ContinuousParameterSlider::getValueBoxAlpha() const noexcept
{
    return valueBoxVisibility.getAlpha (getValueBoxClockMs());
}

void ContinuousParameterSlider::mouseEnter (const juce::MouseEvent& event)
{
    juce::Slider::mouseEnter (event);
    updateValueBoxVisibility();
}

void ContinuousParameterSlider::mouseExit (const juce::MouseEvent& event)
{
    juce::Slider::mouseExit (event);
    updateValueBoxVisibility();
}

void ContinuousParameterSlider::mouseDoubleClick (const juce::MouseEvent&)
{
    resetSliderToDefault (*this);
}

void ContinuousParameterSlider::timerCallback()
{
    updateValueBoxVisibility();
}

void ContinuousParameterSlider::updateValueBoxVisibility()
{
    const auto editorIsActive = valueEditor != nullptr
                                && (valueEditor->isEditing() || valueEditor->isMouseOver (true));
    const auto nowMs = getValueBoxClockMs();
    valueBoxVisibility.setHeldOpen (isMouseOverOrDragging() || editorIsActive, nowMs);

    const auto alpha = valueBoxVisibility.getAlpha (nowMs);
    const auto editorShouldBeInteractive = valueEditor != nullptr
                                           && (alpha > 0.0f || valueEditor->isEditing());

    if (valueEditor != nullptr && editorShouldBeInteractive != valueEditorWasInteractive)
    {
        valueEditorWasInteractive = editorShouldBeInteractive;
        valueEditor->setDirectDoubleClickEnabled (editorShouldBeInteractive);
    }

    if (std::abs (alpha - lastValueBoxAlpha) <= 0.001f)
        return;

    lastValueBoxAlpha = alpha;
    repaint();

    if (onValueBoxVisibilityChanged != nullptr)
        onValueBoxVisibilityChanged();
}

float getValueBoxAlpha (const juce::Slider& slider) noexcept
{
    if (const auto* continuousSlider = dynamic_cast<const ContinuousParameterSlider*> (&slider))
        return continuousSlider->getValueBoxAlpha();

    return slider.isMouseOverOrDragging() ? 1.0f : 0.0f;
}

std::unique_ptr<juce::Drawable> createDrawable (const void* data, size_t size)
{
    return juce::Drawable::createFromImageData (data, size);
}

juce::Font getVcrFont (float height)
{
    static const auto typeface =
        juce::Typeface::createSystemTypefaceFor (BinaryData::VCR_OSD_MONO_1_001_ttf,
                                                 BinaryData::VCR_OSD_MONO_1_001_ttfSize);

    return juce::Font { juce::FontOptions (typeface).withKerningFactor (0.0f).withPointHeight (height) };
}

void drawVcrText (juce::Graphics& graphics,
                  const juce::String& text,
                  juce::Rectangle<float> area,
                  juce::Justification justification,
                  bool useEllipsesIfTooBig)
{
    if (text.isEmpty() || area.isEmpty())
        return;

    graphics.fillPath (createVcrTextPath (graphics.getCurrentFont(),
                                          text,
                                          area,
                                          justification,
                                          useEllipsesIfTooBig));
}

void drawVcrFittedText (juce::Graphics& graphics,
                        const juce::String& text,
                        juce::Rectangle<int> area,
                        juce::Justification justification,
                        int maximumLines,
                        float minimumHorizontalScale)
{
    if (text.isEmpty() || area.isEmpty())
        return;

    juce::GlyphArrangement glyphs;
    glyphs.addFittedText (graphics.getCurrentFont(),
                          text,
                          0.0f,
                          0.0f,
                          static_cast<float> (area.getWidth()),
                          static_cast<float> (area.getHeight()),
                          justification,
                          maximumLines,
                          minimumHorizontalScale);

    juce::Path path;
    glyphs.createPath (path);
    graphics.fillPath (path,
                       juce::AffineTransform::translation (static_cast<float> (area.getX()),
                                                           static_cast<float> (area.getY())));
}

void drawPanel (juce::Graphics& graphics,
                juce::Rectangle<float> area,
                juce::StringRef title,
                PanelStyle style,
                float fixedTitleHeight)
{
    if (area.isEmpty())
        return;

    // Title sits above the panel body
    const auto titleHeight = fixedTitleHeight > 0.0f
                                 ? fixedTitleHeight
                                 : juce::jmax (10.0f, area.getHeight() * 0.14f);
    auto titleArea = area.removeFromTop (titleHeight);
    titleArea = titleArea.withTrimmedLeft (area.getWidth() * 0.03f);

    graphics.setColour (juce::Colour (0xfff2f2f2).withAlpha (0.85f));
    graphics.setFont (getVcrFont (titleHeight * 0.78f));
    drawVcrFittedText (graphics,
                       juce::String (title).toUpperCase(),
                       titleArea.toNearestInt(),
                       juce::Justification::centredLeft,
                       1);

    // Panel body
    const auto cornerSize = area.getHeight() * 0.11f;

    graphics.setColour (style.shadowColour);
    graphics.fillRoundedRectangle (area.translated (0.0f, area.getHeight() * 0.035f), cornerSize);

    juce::ColourGradient background (style.bodyTopColour,
                                     area.getCentreX(),
                                     area.getY(),
                                     style.bodyBottomColour,
                                     area.getCentreX(),
                                     area.getBottom(),
                                     false);
    graphics.setGradientFill (background);
    graphics.fillRoundedRectangle (area, cornerSize);

    auto innerArea = area.reduced (area.getWidth() * 0.012f, area.getHeight() * 0.04f);
    auto glowBand = innerArea.removeFromTop (area.getHeight() * 0.24f);
    juce::ColourGradient glowGradient (style.accentColour.withAlpha (0.35f),
                                       glowBand.getCentreX(),
                                       glowBand.getY(),
                                       style.accentColour.withAlpha (0.0f),
                                       glowBand.getCentreX(),
                                       glowBand.getBottom(),
                                       false);
    graphics.setGradientFill (glowGradient);
    graphics.fillRoundedRectangle (glowBand, cornerSize * 0.55f);

    juce::Path sheen;
    sheen.startNewSubPath (area.getX() + area.getWidth() * 0.64f, area.getY());
    sheen.lineTo (area.getRight(), area.getY());
    sheen.lineTo (area.getRight() - area.getWidth() * 0.14f, area.getBottom());
    sheen.lineTo (area.getX() + area.getWidth() * 0.50f, area.getBottom());
    sheen.closeSubPath();

    graphics.setColour (juce::Colour (0x12ffffff));
    graphics.fillPath (sheen);

    graphics.setColour (style.outlineColour);
    graphics.drawRoundedRectangle (area, cornerSize, 1.0f);
}

AmountKnobLookAndFeel::AmountKnobLookAndFeel()
{
    indicator = createDrawable (BinaryData::Amount_Knob_Indicator_svg, BinaryData::Amount_Knob_Indicator_svgSize);
    arcBackground = createDrawable (BinaryData::Amount_Knob_BG_svg, BinaryData::Amount_Knob_BG_svgSize);
    backgroundImage = juce::ImageCache::getFromMemory (BinaryData::Amount_Knob_BG_png, BinaryData::Amount_Knob_BG_pngSize);

    if (auto arcMaskDrawable = createDrawable (BinaryData::Amount_Knob_Mask_svg, BinaryData::Amount_Knob_Mask_svgSize))
        arcMask = arcMaskDrawable->getOutlineAsPath();
}

void AmountKnobLookAndFeel::drawRotarySlider (juce::Graphics& graphics,
                                              int,
                                              int,
                                              int,
                                              int,
                                              float sliderPosProportional,
                                              float rotaryStartAngle,
                                              float rotaryEndAngle,
                                              juce::Slider& slider)
{
    const auto area = slider.getLocalBounds().toFloat();
    const auto centre = area.getCentre();

    graphics.drawImage (backgroundImage, area, juce::RectanglePlacement::stretchToFit);

    if (arcBackground != nullptr)
        arcBackground->drawWithin (graphics, area, juce::RectanglePlacement::stretchToFit, 1.0f);

    if (indicator != nullptr)
    {
        const auto knobAngle = rotaryStartAngle + ((rotaryEndAngle - rotaryStartAngle) * sliderPosProportional);
        juce::Graphics::ScopedSaveState save (graphics);
        graphics.addTransform (juce::AffineTransform::rotation (knobAngle, centre.x, centre.y));
        indicator->drawWithin (graphics, area, juce::RectanglePlacement::centred, 1.0f);
    }

    if (arcMask.isEmpty())
        return;

    juce::Graphics::ScopedSaveState save (graphics);
    auto transformedMask = arcMask;
    transformedMask.applyTransform (arcMask.getTransformToScaleToFit (area, true, juce::Justification::centred));
    transformedMask.setUsingNonZeroWinding (false);
    graphics.reduceClipRegion (transformedMask);

    juce::Path pie;
    const auto knobAngle = rotaryStartAngle + ((rotaryEndAngle - rotaryStartAngle) * sliderPosProportional);
    pie.addPieSegment (area, rotaryStartAngle - (rotaryEndAngle / 2.0f), knobAngle - (rotaryEndAngle / 2.0f), 0.0);

    graphics.setColour (juce::Colour (0xffe6e6e6));
    graphics.fillPath (pie);
}

ChanceSliderLookAndFeel::ChanceSliderLookAndFeel()
{
    background = createDrawable (BinaryData::Chance_Background_svg, BinaryData::Chance_Background_svgSize);
    shadowOverlay = createSliderShadowOverlay (378.0f);
}

void ChanceSliderLookAndFeel::drawLinearSlider (juce::Graphics& graphics,
                                                int,
                                                int,
                                                int,
                                                int,
                                                float,
                                                float,
                                                float,
                                                juce::Slider::SliderStyle,
                                                juce::Slider& slider)
{
    const auto area = slider.getLocalBounds().toFloat();
    const auto range = slider.getRange();
    const auto normalised = range.getLength() > 0.0
                                ? static_cast<float> ((slider.getValue() - range.getStart()) / range.getLength())
                                : 0.0f;

    if (background != nullptr)
        background->drawWithin (graphics, area, juce::RectanglePlacement::stretchToFit, 1.0f);

    if (normalised > 0.0f)
    {
        juce::Graphics::ScopedSaveState save (graphics);
        graphics.reduceClipRegion (createCleanBarMask (area, 378.0f));
        graphics.reduceClipRegion (area.withWidth (area.getWidth() * normalised).toNearestInt());
        juce::ColourGradient fillGradient (juce::Colour (0xffe8eae9),
                                           area.getCentreX(),
                                           area.getY(),
                                           juce::Colour (0xffa5b2ae),
                                           area.getCentreX(),
                                           area.getY() + area.getHeight() * 0.38889f,
                                           false);
        graphics.setGradientFill (fillGradient);
        graphics.fillRect (area);
    }

    if (shadowOverlay.isValid())
        graphics.drawImage (shadowOverlay, area, juce::RectanglePlacement::stretchToFit);

    const auto textArea = area.reduced (area.getWidth() * 0.025f, 0.0f);
    graphics.setFont (getVcrFont (area.getHeight() * (17.58f / 30.0f)));
    const auto namePath = createVcrTextPath (graphics.getCurrentFont(),
                                             "Chance",
                                             textArea,
                                             juce::Justification::centredLeft,
                                             false);
    const auto valuePath = createVcrTextPath (graphics.getCurrentFont(),
                                              juce::String (juce::roundToInt (slider.getValue())) + " %",
                                              textArea,
                                              juce::Justification::centredRight,
                                              false);
    const auto fillBoundary = area.getX() + area.getWidth() * normalised;
    const auto referenceScale = area.getHeight() / 30.0f;
    const auto nameNeedsOutline = fillBoundary < namePath.getBounds().getRight();
    const auto valueNeedsOutline = fillBoundary >= valuePath.getBounds().getX();
    const auto valueBoxAlpha = getValueBoxAlpha (slider);

    drawVcrTextPath (graphics,
                     namePath,
                     juce::Colour (0xff25292f),
                     juce::Colour (0xffa5b2ae),
                     nameNeedsOutline ? referenceScale : 0.0f);
    if (! isInlineValueEditing (slider) && valueBoxAlpha > 0.0f)
        drawVcrTextPath (graphics,
                         valuePath,
                         juce::Colour (0xffbcbcbc).withMultipliedAlpha (valueBoxAlpha),
                         juce::Colour (0xff262b33).withMultipliedAlpha (valueBoxAlpha),
                         valueNeedsOutline ? referenceScale : 0.0f);
}

void ChanceSliderLookAndFeel::drawRotarySlider (juce::Graphics& graphics,
                                                int x,
                                                int y,
                                                int width,
                                                int height,
                                                float sliderPosProportional,
                                                float,
                                                float,
                                                juce::Slider& slider)
{
    drawLinearSlider (graphics,
                      x,
                      y,
                      width,
                      height,
                      sliderPosProportional,
                      0.0f,
                      1.0f,
                      juce::Slider::RotaryHorizontalVerticalDrag,
                      slider);
}

void FooterKnobLookAndFeel::drawRotarySlider (juce::Graphics& graphics,
                                              int x,
                                              int y,
                                              int width,
                                              int height,
                                              float sliderPosProportional,
                                              float rotaryStartAngle,
                                              float rotaryEndAngle,
                                              juce::Slider&)
{
    auto area = juce::Rectangle<float> (static_cast<float> (x),
                                        static_cast<float> (y),
                                        static_cast<float> (width),
                                        static_cast<float> (height));

    const auto diameter = juce::jmin (area.getHeight() * 0.92f, area.getWidth() * 0.76f);
    auto knobArea = juce::Rectangle<float> (diameter, diameter).withCentre (area.getCentre());
    auto shadowArea = knobArea.translated (0.0f, diameter * 0.07f).expanded (diameter * 0.15f, diameter * 0.15f);

    graphics.setColour (juce::Colour (0x42000000));
    graphics.fillEllipse (shadowArea);

    juce::ColourGradient outerGradient (juce::Colour (0xff343434),
                                        knobArea.getX(),
                                        knobArea.getY(),
                                        juce::Colour (0xff111111),
                                        knobArea.getCentreX(),
                                        knobArea.getBottom(),
                                        true);
    graphics.setGradientFill (outerGradient);
    graphics.fillEllipse (knobArea);

    const auto innerArea = knobArea.reduced (diameter * 0.08f);
    juce::ColourGradient innerGradient (juce::Colour (0xff393939),
                                        innerArea.getX(),
                                        innerArea.getY(),
                                        juce::Colour (0xff1b1b1b),
                                        innerArea.getCentreX(),
                                        innerArea.getBottom(),
                                        true);
    graphics.setGradientFill (innerGradient);
    graphics.fillEllipse (innerArea);

    graphics.setColour (juce::Colour (0x50ffffff));
    graphics.drawEllipse (innerArea, diameter * 0.01f);

    const auto indicatorAngle = rotaryStartAngle + ((rotaryEndAngle - rotaryStartAngle) * sliderPosProportional);
    const auto indicatorStart = innerArea.getCentre().translated (0.0f, -innerArea.getHeight() * 0.1f);
    const auto indicatorEnd = innerArea.getCentre().translated (0.0f, -innerArea.getHeight() * 0.38f);
    juce::Path indicatorPath;
    indicatorPath.addLineSegment ({ indicatorStart, indicatorEnd }, diameter * 0.07f);
    indicatorPath.applyTransform (juce::AffineTransform::rotation (indicatorAngle, innerArea.getCentreX(), innerArea.getCentreY()));

    graphics.setColour (juce::Colour (0xffd9d9d9));
    graphics.strokePath (indicatorPath,
                         juce::PathStrokeType (diameter * 0.05f,
                                               juce::PathStrokeType::JointStyle::curved,
                                               juce::PathStrokeType::EndCapStyle::rounded));
}

FooterChoiceLookAndFeel::FooterChoiceLookAndFeel()
{
    setColour (juce::ComboBox::textColourId, juce::Colour (0xff1c2225));
    setColour (juce::ComboBox::outlineColourId, juce::Colours::transparentBlack);
    setColour (juce::PopupMenu::backgroundColourId, juce::Colour (0xff151515));
    setColour (juce::PopupMenu::textColourId, juce::Colour (0xfff2f2f2));
    setColour (juce::PopupMenu::highlightedBackgroundColourId, juce::Colour (0xffa5b2ae).withAlpha (0.35f));
    setColour (juce::PopupMenu::highlightedTextColourId, juce::Colour (0xfff2f2f2));
}

void FooterChoiceLookAndFeel::drawComboBox (juce::Graphics& graphics,
                                            int width,
                                            int height,
                                            bool isButtonDown,
                                            int buttonX,
                                            int buttonY,
                                            int buttonWidth,
                                            int buttonHeight,
                                            juce::ComboBox& comboBox)
{
    auto area = juce::Rectangle<float> (0.5f, 0.5f, static_cast<float> (width) - 1.0f, static_cast<float> (height) - 1.0f);
    const auto cornerSize = area.getHeight() * 0.22f;
    const auto isHighlighted = comboBox.isEnabled() && (comboBox.isMouseOver (true) || comboBox.hasKeyboardFocus (true));
    const auto bodyTop = juce::Colour (isButtonDown ? 0xff222426 : 0xff34383b);
    const auto bodyBottom = juce::Colour (isButtonDown ? 0xff111214 : 0xff1a1c1d);

    graphics.setColour (juce::Colour (0x2d000000));
    graphics.fillRoundedRectangle (area.translated (0.0f, area.getHeight() * 0.08f), cornerSize);

    juce::ColourGradient background (bodyTop,
                                     area.getCentreX(),
                                     area.getY(),
                                     bodyBottom,
                                     area.getCentreX(),
                                     area.getBottom(),
                                     false);
    graphics.setGradientFill (background);
    graphics.fillRoundedRectangle (area, cornerSize);

    auto innerArea = area.reduced (area.getHeight() * 0.08f, area.getHeight() * 0.12f);
    auto arrowArea = juce::Rectangle<float> (static_cast<float> (buttonX),
                                             static_cast<float> (buttonY),
                                             static_cast<float> (buttonWidth),
                                             static_cast<float> (buttonHeight))
                         .reduced (innerArea.getHeight() * 0.05f, innerArea.getHeight() * 0.08f);
    auto displayArea = innerArea.withTrimmedRight (arrowArea.getWidth() + innerArea.getWidth() * 0.05f);

    juce::ColourGradient displayGradient (juce::Colour (0xff95b1bc),
                                          displayArea.getCentreX(),
                                          displayArea.getY(),
                                          juce::Colour (0xff6f8d99),
                                          displayArea.getCentreX(),
                                          displayArea.getBottom(),
                                          false);
    graphics.setGradientFill (displayGradient);
    graphics.fillRoundedRectangle (displayArea, cornerSize * 0.75f);

    auto accentArea = displayArea.removeFromLeft (juce::jmax (6.0f, displayArea.getWidth() * 0.09f));
    graphics.setColour (juce::Colour (0xff2c3134));
    graphics.fillRoundedRectangle (accentArea, cornerSize * 0.6f);

    juce::Path sheen;
    sheen.startNewSubPath (displayArea.getX() + displayArea.getWidth() * 0.58f, displayArea.getY());
    sheen.lineTo (displayArea.getRight(), displayArea.getY());
    sheen.lineTo (displayArea.getRight() - displayArea.getWidth() * 0.16f, displayArea.getBottom());
    sheen.lineTo (displayArea.getX() + displayArea.getWidth() * 0.38f, displayArea.getBottom());
    sheen.closeSubPath();

    graphics.setColour (juce::Colour (0x1effffff));
    graphics.fillPath (sheen);

    juce::ColourGradient arrowGradient (juce::Colour (0xff2c2f31),
                                        arrowArea.getCentreX(),
                                        arrowArea.getY(),
                                        juce::Colour (0xff181a1b),
                                        arrowArea.getCentreX(),
                                        arrowArea.getBottom(),
                                        false);
    graphics.setGradientFill (arrowGradient);
    graphics.fillRoundedRectangle (arrowArea, cornerSize * 0.65f);

    graphics.setColour (juce::Colour (0x50000000));
    graphics.drawLine (displayArea.getRight() + innerArea.getWidth() * 0.025f,
                       innerArea.getY(),
                       displayArea.getRight() + innerArea.getWidth() * 0.025f,
                       innerArea.getBottom(),
                       1.0f);

    graphics.setColour (isHighlighted ? juce::Colour (0xffd0ddda) : juce::Colour (0x50ffffff));
    graphics.drawRoundedRectangle (area, cornerSize, 1.0f);

    juce::Path arrow;
    const auto arrowInset = arrowArea.getWidth() * 0.28f;
    const auto arrowTop = arrowArea.getY() + arrowArea.getHeight() * 0.28f;
    const auto arrowBottom = arrowArea.getBottom() - arrowArea.getHeight() * 0.28f;
    arrow.startNewSubPath (arrowArea.getX() + arrowInset, arrowTop);
    arrow.lineTo (arrowArea.getCentreX(), arrowBottom);
    arrow.lineTo (arrowArea.getRight() - arrowInset, arrowTop);

    graphics.setColour (juce::Colour (0xffd6d6d6));
    graphics.strokePath (arrow,
                         juce::PathStrokeType (static_cast<float> (height) * 0.055f,
                                               juce::PathStrokeType::JointStyle::curved,
                                               juce::PathStrokeType::EndCapStyle::rounded));
}

juce::Font FooterChoiceLookAndFeel::getComboBoxFont (juce::ComboBox& comboBox)
{
    return getVcrFont (static_cast<float> (comboBox.getHeight()) * 0.34f);
}

void FooterChoiceLookAndFeel::positionComboBoxText (juce::ComboBox& comboBox, juce::Label& label)
{
    label.setBounds (juce::roundToInt (static_cast<float> (comboBox.getHeight()) * 0.18f),
                     juce::roundToInt (static_cast<float> (comboBox.getHeight()) * 0.14f),
                     comboBox.getWidth() - juce::roundToInt (static_cast<float> (comboBox.getHeight()) * 1.08f),
                     comboBox.getHeight() - juce::roundToInt (static_cast<float> (comboBox.getHeight()) * 0.28f));
    label.setColour (juce::Label::textColourId, comboBox.findColour (juce::ComboBox::textColourId));
    label.setFont (getComboBoxFont (comboBox));
    label.setJustificationType (juce::Justification::centred);
}

void FooterToggleLookAndFeel::drawToggleButton (juce::Graphics& graphics,
                                                juce::ToggleButton& button,
                                                bool shouldDrawButtonAsHighlighted,
                                                bool shouldDrawButtonAsDown)
{
    auto area = button.getLocalBounds().toFloat().reduced (1.0f);
    const auto cornerSize = area.getHeight() * 0.28f;
    const auto isOn = button.getToggleState();
    const auto isHighlighted = shouldDrawButtonAsHighlighted || button.hasKeyboardFocus (true);
    const auto topColour = juce::Colour (isOn ? 0xff56676e : 0xff363a3d);
    const auto bottomColour = juce::Colour (isOn ? 0xff293035 : 0xff1a1c1d);

    graphics.setColour (juce::Colour (0x2d000000));
    graphics.fillRoundedRectangle (area.translated (0.0f, area.getHeight() * 0.08f), cornerSize);

    juce::ColourGradient background (topColour,
                                     area.getCentreX(),
                                     area.getY(),
                                     bottomColour,
                                     area.getCentreX(),
                                     area.getBottom(),
                                     false);
    graphics.setGradientFill (background);
    graphics.fillRoundedRectangle (area, cornerSize);

    auto innerArea = area.reduced (area.getHeight() * 0.14f, area.getHeight() * 0.14f);
    auto ledArea = innerArea.removeFromLeft (juce::jmax (12.0f, innerArea.getHeight() * 0.92f));
    innerArea.removeFromLeft (juce::jmax (6.0f, area.getWidth() * 0.03f));
    const auto indicatorColour = isOn ? juce::Colour (0xff9dc6cf) : juce::Colour (0xff3b4042);

    graphics.setColour (juce::Colour (0xff111314));
    graphics.fillEllipse (ledArea.reduced (ledArea.getWidth() * 0.08f));
    graphics.setColour (indicatorColour.withAlpha (isOn ? 0.95f : 0.55f));
    graphics.fillEllipse (ledArea.reduced (ledArea.getWidth() * 0.26f));

    graphics.setColour (isHighlighted ? juce::Colour (0xffc8d1ce) : juce::Colour (0x50ffffff));
    graphics.drawRoundedRectangle (area, cornerSize, 1.0f);

    auto textArea = innerArea;
    graphics.setColour (isOn ? juce::Colour (0xffedf4f6) : juce::Colour (0xffd5d5d5));
    graphics.setFont (getVcrFont (textArea.getHeight() * 0.54f));
    drawVcrFittedText (graphics,
                       button.getButtonText().isNotEmpty() ? button.getButtonText().toUpperCase() : "TOGGLE",
                       textArea.toNearestInt(),
                       juce::Justification::centredLeft,
                       1);

    if (isOn)
    {
        graphics.setColour (indicatorColour.withAlpha (0.22f));
        graphics.fillRoundedRectangle (area.reduced (area.getHeight() * 0.04f), cornerSize * 0.9f);
    }
}

void ModeButtonLookAndFeel::drawToggleButton (juce::Graphics& graphics,
                                              juce::ToggleButton& button,
                                              bool,
                                              bool)
{
    const auto area = button.getLocalBounds().toFloat();
    const auto isOn = button.getToggleState();
    const auto isOver = button.isMouseOver();
    const auto isDown = button.isMouseButtonDown();
    const auto image = getBackground (isOn, isOver, isDown);

    graphics.drawImage (image, area, juce::RectanglePlacement::stretchToFit);
    graphics.setFont (getVcrFont (area.getHeight() * (17.0f / 39.0f)));
    graphics.setColour (isOn ? juce::Colour (0xffcccccc) : juce::Colour (0xff111111));
    drawVcrText (graphics,
                 button.getName().toUpperCase(),
                 area.translated (area.getWidth() * 0.03f, 0.0f),
                 juce::Justification::centred);
}

juce::Image ModeButtonLookAndFeel::getBackground (bool isOn, bool isOver, bool isDown)
{
    if (isOn)
    {
        if (isDown)
            return juce::ImageCache::getFromMemory (BinaryData::Preset_On_Klick_png, BinaryData::Preset_On_Klick_pngSize);

        if (isOver)
            return juce::ImageCache::getFromMemory (BinaryData::Preset_On_Hover_png, BinaryData::Preset_On_Hover_pngSize);

        return juce::ImageCache::getFromMemory (BinaryData::Preset_On_Normal_png, BinaryData::Preset_On_Normal_pngSize);
    }

    if (isDown)
        return juce::ImageCache::getFromMemory (BinaryData::Preset_Off_Klick_png, BinaryData::Preset_Off_Klick_pngSize);

    if (isOver)
        return juce::ImageCache::getFromMemory (BinaryData::Preset_Off_Hover_png, BinaryData::Preset_Off_Hover_pngSize);

    return juce::ImageCache::getFromMemory (BinaryData::Preset_Off_Normal_png, BinaryData::Preset_Off_Normal_pngSize);
}

DropoutButtonLookAndFeel::DropoutButtonLookAndFeel()
{
    normalState = juce::ImageCache::getFromMemory (BinaryData::Dropout_Normal_png, BinaryData::Dropout_Normal_pngSize);
    hoverState = juce::ImageCache::getFromMemory (BinaryData::Dropout_Over_png, BinaryData::Dropout_Over_pngSize);
    clickState = juce::ImageCache::getFromMemory (BinaryData::Dropout_Click_png, BinaryData::Dropout_Click_pngSize);
}

void DropoutButtonLookAndFeel::drawToggleButton (juce::Graphics& graphics,
                                                 juce::ToggleButton& button,
                                                 bool,
                                                 bool)
{
    const auto area = button.getLocalBounds().toFloat();

    const auto& image = button.isMouseButtonDown() ? clickState
                                                   : button.isMouseOver() ? hoverState : normalState;

    if (image.isValid())
        graphics.drawImage (image, area, juce::RectanglePlacement::stretchToFit);
}

PercentValueDisplay::PercentValueDisplay (juce::Slider& sliderToTrack, juce::Colour textColour)
    : slider (sliderToTrack),
      valueTextColour (textColour)
{
    setInterceptsMouseClicks (false, false);
    lastValueText = currentValueText();
    lastHighlightState = shouldHighlight();
    startTimerHz (30);
}

PercentValueDisplay::~PercentValueDisplay() = default;

void PercentValueDisplay::paint (juce::Graphics& graphics)
{
    const auto area = getLocalBounds().toFloat();
    drawBackground (graphics, area);

    const auto textArea = area.translated (0.0f, static_cast<float> (getHeight()) * getValueVerticalOffsetScale());

    graphics.setColour (valueTextColour);
    graphics.setFont (getVcrFont (static_cast<float> (getHeight()) * getValueFontHeightScale()));
    drawVcrText (graphics, currentValueText(), textArea, juce::Justification::centred);
    drawVcrText (graphics,
                 "%",
                 textArea.reduced (static_cast<float> (getWidth()) * 0.09f, 0.0f),
                 juce::Justification::right);
}

void PercentValueDisplay::drawBackground (juce::Graphics&, juce::Rectangle<float>)
{
}

float PercentValueDisplay::getValueFontHeightScale() const noexcept
{
    return 0.64f;
}

float PercentValueDisplay::getValueVerticalOffsetScale() const noexcept
{
    return -0.06f;
}

bool PercentValueDisplay::shouldHighlight() const noexcept
{
    return isMouseOver (true) || slider.isMouseOverOrDragging();
}

void PercentValueDisplay::timerCallback()
{
    const auto valueText = currentValueText();
    const auto highlightState = shouldHighlight();

    if (valueText != lastValueText || highlightState != lastHighlightState)
    {
        lastValueText = valueText;
        lastHighlightState = highlightState;
        repaint();
    }
}

juce::String PercentValueDisplay::currentValueText() const
{
    return juce::String (juce::roundToInt (slider.getValue()));
}

AmountValueDisplay::AmountValueDisplay (juce::Slider& sliderToTrack)
    : PercentValueDisplay (sliderToTrack, juce::Colour (0xff00ff00))
{
    background = createDrawable (BinaryData::Amount_Field_svg, BinaryData::Amount_Field_svgSize);
    dots[0] = createDrawable (BinaryData::Amount_Dots_Normal_svg, BinaryData::Amount_Dots_Normal_svgSize);
    dots[1] = createDrawable (BinaryData::Amount_Dots_Hover_svg, BinaryData::Amount_Dots_Hover_svgSize);
}

void AmountValueDisplay::drawBackground (juce::Graphics& graphics, juce::Rectangle<float> area)
{
    if (background != nullptr)
        background->drawWithin (graphics, area, juce::RectanglePlacement::stretchToFit, 1.0f);

    const auto hoverIndex = shouldHighlight() ? 1 : 0;

    if (dots[static_cast<std::size_t> (hoverIndex)] != nullptr)
        dots[static_cast<std::size_t> (hoverIndex)]->drawWithin (graphics,
                                                                 area,
                                                                 juce::RectanglePlacement::stretchToFit,
                                                                 1.0f);
}

ChanceValueDisplay::ChanceValueDisplay (juce::Slider& sliderToTrack)
    : PercentValueDisplay (sliderToTrack, juce::Colour (0xff1a1a1a))
{
}

float ChanceValueDisplay::getValueFontHeightScale() const noexcept
{
    return 0.5f;
}

float ChanceValueDisplay::getValueVerticalOffsetScale() const noexcept
{
    return -0.12f;
}

MixValueDisplay::MixValueDisplay (juce::Slider& sliderToTrack)
    : slider (sliderToTrack),
      valueEditor (sliderToTrack)
{
    background = createDrawable (BinaryData::Mix_Background_svg, BinaryData::Mix_Background_svgSize);
    shadowOverlay = createSliderShadowOverlay (162.0f);

    setMouseCursor (juce::MouseCursor::NormalCursor);
    valueEditor.onEditingChanged = [this] (bool)
    {
        timerCallback();
        repaint();
    };
    valueEditor.setOutlineStyle (juce::Colour (0xff262b33),
                                 [this] (const juce::Path& valuePath)
                                 {
                                     const auto range = slider.getRange();
                                     const auto normalised = range.getLength() > 0.0
                                                                 ? static_cast<float> ((slider.getValue() - range.getStart()) / range.getLength())
                                                                 : 0.0f;
                                     const auto fillBoundaryInEditor = static_cast<float> (getWidth()) * normalised
                                                                        - static_cast<float> (valueEditor.getX());
                                     return fillBoundaryInEditor >= valuePath.getBounds().getX()
                                                ? static_cast<float> (getHeight()) / 30.0f
                                                : 0.0f;
                                 });
    addAndMakeVisible (valueEditor);
    startTimerHz (30);
}

void MixValueDisplay::paint (juce::Graphics& graphics)
{
    const auto area = getLocalBounds().toFloat();
    const auto range = slider.getRange();
    const auto mixNorm = range.getLength() > 0.0
                             ? static_cast<float> ((slider.getValue() - range.getStart()) / range.getLength())
                             : 0.0f;

    if (background != nullptr)
        background->drawWithin (graphics, area, juce::RectanglePlacement::stretchToFit, 1.0f);

    if (mixNorm > 0.0f)
    {
        juce::Graphics::ScopedSaveState save (graphics);
        graphics.reduceClipRegion (createCleanBarMask (area, 162.0f));
        graphics.reduceClipRegion (area.withWidth (area.getWidth() * mixNorm).toNearestInt());
        graphics.setColour (juce::Colour (0xff478546));
        graphics.fillRect (area);
    }

    if (shadowOverlay.isValid())
        graphics.drawImage (shadowOverlay, area, juce::RectanglePlacement::stretchToFit);

    const auto textArea = area.reduced (area.getWidth() * 0.04f, 0.0f);
    graphics.setFont (getVcrFont (area.getHeight() * (17.58f / 30.0f)));
    const auto namePath = createVcrTextPath (graphics.getCurrentFont(),
                                             "MIX",
                                             textArea,
                                             juce::Justification::centredLeft,
                                             false);
    const auto valuePath = createVcrTextPath (graphics.getCurrentFont(),
                                              juce::String (juce::roundToInt (slider.getValue())) + " %",
                                              textArea,
                                              juce::Justification::centredRight,
                                              false);
    const auto fillBoundary = area.getX() + area.getWidth() * mixNorm;
    const auto referenceScale = area.getHeight() / 30.0f;
    // Match the value readout's transition: begin drawing the dark outline as
    // soon as the fill reaches the title.  Where the fill has not reached yet,
    // the outline merges into the dark track; over the green fill it becomes
    // visible per glyph instead of popping on for the whole word at once.
    const auto nameNeedsOutline = fillBoundary >= namePath.getBounds().getX();
    const auto valueNeedsOutline = fillBoundary >= valuePath.getBounds().getX();
    const auto textGreen = juce::Colour::fromFloatRGBA (0.34802505f, 0.68999773f, 0.30270335f, 1.0f);
    const auto valueBoxAlpha = valueBoxVisibility.getAlpha (getValueBoxClockMs());

    drawVcrTextPath (graphics,
                     namePath,
                     textGreen,
                     juce::Colour (0xff262b33),
                     nameNeedsOutline ? referenceScale : 0.0f);
    if (! valueEditor.isEditing() && valueBoxAlpha > 0.0f)
        drawVcrTextPath (graphics,
                         valuePath,
                         textGreen.withMultipliedAlpha (valueBoxAlpha),
                         juce::Colour (0xff262b33).withMultipliedAlpha (valueBoxAlpha),
                         valueNeedsOutline ? referenceScale : 0.0f);
}

void MixValueDisplay::resized()
{
    const auto area = getLocalBounds();
    const auto inset = juce::roundToInt (static_cast<float> (area.getWidth()) * 0.04f);
    auto valueArea = area.reduced (inset, 0);
    valueArea.removeFromLeft (juce::roundToInt (static_cast<float> (valueArea.getWidth()) * 0.55f));
    valueEditor.setBounds (valueArea);
    valueEditor.setStyle (getVcrFont (static_cast<float> (area.getHeight()) * (17.58f / 30.0f)),
                          juce::Colour::fromFloatRGBA (0.34802505f, 0.68999773f, 0.30270335f, 1.0f),
                          juce::Colour (0xff262b33),
                          juce::Justification::centredRight,
                          " %");
}

void MixValueDisplay::mouseDown (const juce::MouseEvent& event)
{
    slider.mouseDown (event.getEventRelativeTo (&slider));
}

void MixValueDisplay::mouseDrag (const juce::MouseEvent& event)
{
    // Forward the complete gesture to the hidden slider so Mix uses the same
    // RotaryHorizontalVerticalDrag behaviour and sensitivity as Chance.
    slider.mouseDrag (event.getEventRelativeTo (&slider));
}

void MixValueDisplay::mouseUp (const juce::MouseEvent& event)
{
    slider.mouseUp (event.getEventRelativeTo (&slider));
}

void MixValueDisplay::mouseWheelMove (const juce::MouseEvent& event, const juce::MouseWheelDetails& wheel)
{
    slider.mouseWheelMove (event.getEventRelativeTo (&slider), wheel);
}

void MixValueDisplay::mouseDoubleClick (const juce::MouseEvent&)
{
    resetSliderToDefault (slider);
}

void MixValueDisplay::timerCallback()
{
    const auto nowMs = getValueBoxClockMs();
    valueBoxVisibility.setHeldOpen (isMouseOver (true)
                                        || isMouseButtonDown()
                                        || valueEditor.isEditing(),
                                    nowMs);

    const auto alpha = valueBoxVisibility.getAlpha (nowMs);
    const auto editorShouldBeInteractive = alpha > 0.0f || valueEditor.isEditing();

    if (editorShouldBeInteractive != valueEditorWasInteractive)
    {
        valueEditorWasInteractive = editorShouldBeInteractive;
        valueEditor.setDirectDoubleClickEnabled (editorShouldBeInteractive);
    }

    if (std::abs (alpha - lastValueBoxAlpha) > 0.001f)
    {
        lastValueBoxAlpha = alpha;
        repaint();
    }
}
} // namespace BA::PitchDropout::Ui
