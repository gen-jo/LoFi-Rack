#include "ModuleCard.h"

#include "Theme.h"

namespace LofiRack::UI
{
//==============================================================================
/** CSS filter: saturate(.15) brightness(.62), for a switched-off module. */
class ModuleCard::Desaturate final : public juce::ImageEffectFilter
{
public:
    void applyEffect (juce::Image& source, juce::Graphics& destination, float, float alpha) override
    {
        // Work on a software copy: the effect image can be a native image whose pixels are not writable here.
        auto image = juce::SoftwareImageType().convert (source).convertedToFormat (juce::Image::ARGB);

        {
            juce::Image::BitmapData data (image, juce::Image::BitmapData::readWrite);

            for (auto y = 0; y < data.height; ++y)
            {
                for (auto x = 0; x < data.width; ++x)
                {
                    const auto c = data.getPixelColour (x, y);
                    const auto r = c.getFloatRed();
                    const auto gr = c.getFloatGreen();
                    const auto b = c.getFloatBlue();
                    const auto luma = 0.2126f * r + 0.7152f * gr + 0.0722f * b;
                    const auto mix = [luma] (float v) { return juce::jlimit (0.0f, 1.0f, (luma + (v - luma) * 0.15f) * 0.62f); };
                    data.setPixelColour (x, y, juce::Colour::fromFloatRGBA (mix (r), mix (gr), mix (b), c.getFloatAlpha()));
                }
            }
        }

        destination.setOpacity (alpha);
        destination.drawImageAt (image, 0, 0);
    }
};

//==============================================================================
class ModuleCard::Body final : public juce::Component
{
public:
    explicit Body (ModuleCard& ownerToUse) : owner (ownerToUse)
    {
        setInterceptsMouseClicks (false, true);
    }

    void paint (juce::Graphics& g) override { owner.paintBodyDecor (g); }

private:
    ModuleCard& owner;
};

//==============================================================================
class ModuleCard::Grip final : public juce::Component
{
public:
    Grip (ModuleCard& ownerToUse, juce::Colour dotColour) : owner (ownerToUse), colour (dotColour)
    {
        setMouseCursor (juce::MouseCursor::DraggingHandCursor);
    }

    void paint (juce::Graphics& g) override
    {
        g.setColour (colour);
        const auto centre = getLocalBounds().toFloat().getCentre();

        for (auto row = 0; row < 3; ++row)
            for (auto column = 0; column < 2; ++column)
                g.fillEllipse (centre.x - 6.0f + static_cast<float> (column) * 8.0f,
                               centre.y - 9.0f + static_cast<float> (row) * 7.0f,
                               4.0f,
                               4.0f);
    }

    void mouseDown (const juce::MouseEvent& event) override
    {
        if (owner.onGripDown != nullptr)
            owner.onGripDown (event);
    }

    void mouseDrag (const juce::MouseEvent& event) override
    {
        if (owner.onGripDrag != nullptr)
            owner.onGripDrag (event);
    }

    void mouseUp (const juce::MouseEvent& event) override
    {
        if (owner.onGripUp != nullptr)
            owner.onGripUp (event);
    }

private:
    ModuleCard& owner;
    juce::Colour colour;
};

//==============================================================================
ModuleCard::ModuleCard (const ModuleInfo& infoToUse, juce::AudioProcessorValueTreeState& stateToUse, Sources sources)
    : state (stateToUse),
      info (infoToUse),
      desaturate (std::make_unique<Desaturate>()),
      body (std::make_unique<Body> (*this)),
      scope (infoToUse.id, sources.history, sources.pitchDropout),
      grip (std::make_unique<Grip> (*this, Theme::styleFor (infoToUse.id).grip))
{
    addAndMakeVisible (*body);
    body->addAndMakeVisible (scope);
    addAndMakeVisible (*grip);

    const auto accent = Theme::styleFor (info.id).accent;
    auto* powerParameter = dynamic_cast<juce::RangedAudioParameter*> (state.getParameter (powerParameterId (info)));
    jassert (powerParameter != nullptr);

    power = std::make_unique<ParamWidget> (*powerParameter,
                                           ParamWidget::Gesture::toggle,
                                           [accent] (juce::Graphics& g, juce::Rectangle<float> area, const ParamWidget& widget)
                                           {
                                               const auto circle = area.withSizeKeepingCentre (24.0f, 24.0f);
                                               g.setColour (juce::Colour (0x66000000));
                                               g.fillEllipse (circle);
                                               g.setColour (juce::Colour (0x22ffffff));
                                               g.drawEllipse (circle.translated (0.0f, 0.5f).reduced (0.25f), 0.5f);
                                               g.setColour (juce::Colour (0xaa000000));
                                               g.drawEllipse (circle.reduced (0.5f), 1.0f);

                                               // 14 px icon in a 14 x 14 view box: stem and open ring.
                                               const auto icon = circle.withSizeKeepingCentre (14.0f, 14.0f);
                                               const auto c = icon.getCentre();
                                               juce::Path symbol;
                                               symbol.startNewSubPath (c.x, icon.getY() + 1.5f);
                                               symbol.lineTo (c.x, icon.getY() + 6.5f);
                                               symbol.addCentredArc (c.x, icon.getY() + 6.9f, 4.6f, 4.6f, 0.0f,
                                                                     juce::degreesToRadians (44.0f), juce::degreesToRadians (316.0f), true);
                                               g.setColour (widget.isOn() ? accent : juce::Colour (0xff77777c));
                                               g.strokePath (symbol, juce::PathStrokeType (2.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
                                           });
    power->onChange = [this] { updatePower(); };
    addAndMakeVisible (*power);

    expand = std::make_unique<PressButton> ([] (juce::Graphics& g, juce::Rectangle<float> area, bool, bool over)
    {
        g.setColour (juce::Colours::black.withAlpha (over ? 0.8f : 0.67f));
        g.fillRoundedRectangle (area, 6.0f);
        const auto icon = area.withSizeKeepingCentre (12.0f, 12.0f);
        const auto s = icon.getWidth() / 14.0f;
        const auto p = [icon, s] (float x, float y) { return juce::Point<float> (icon.getX() + x * s, icon.getY() + y * s); };
        juce::Path path;
        path.startNewSubPath (p (8.5f, 1.5f)); path.lineTo (p (12.5f, 1.5f)); path.lineTo (p (12.5f, 5.5f));
        path.startNewSubPath (p (12.5f, 1.5f)); path.lineTo (p (8.0f, 6.0f));
        path.startNewSubPath (p (5.5f, 12.5f)); path.lineTo (p (1.5f, 12.5f)); path.lineTo (p (1.5f, 8.5f));
        path.startNewSubPath (p (1.5f, 12.5f)); path.lineTo (p (6.0f, 8.0f));
        g.setColour (juce::Colours::white);
        g.strokePath (path, juce::PathStrokeType (2.0f * s, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    });
    expand->onPress = [this] (bool down)
    {
        if (! down && onOpen != nullptr)
            onOpen();
    };
    addChildComponent (*expand);

    updatePower();
}

ModuleCard::~ModuleCard()
{
    body->setComponentEffect (nullptr);
}

bool ModuleCard::isPoweredOn() const noexcept
{
    return power == nullptr || power->isOn();
}

void ModuleCard::updatePower()
{
    const auto on = isPoweredOn();
    body->setComponentEffect (on ? nullptr : desaturate.get());
    scope.setPoweredOn (on);
    body->repaint();
}

void ModuleCard::setHovered (bool hovered)
{
    expand->setVisible (hovered);
}

juce::RangedAudioParameter& ModuleCard::parameter (const juce::String& key)
{
    auto* p = dynamic_cast<juce::RangedAudioParameter*> (state.getParameter (info.prefix + key));
    jassert (p != nullptr);
    return *p;
}

ParamWidget& ModuleCard::addWidget (const juce::String& key, ParamWidget::Gesture gesture, ParamWidget::Painter painter)
{
    auto* widget = new ParamWidget (parameter (key), gesture, std::move (painter));
    controls.add (widget);
    body->addAndMakeVisible (widget);
    return *widget;
}

PressButton& ModuleCard::addPress (PressButton::Painter painter)
{
    auto* button = new PressButton (std::move (painter));
    controls.add (button);
    body->addAndMakeVisible (button);
    return *button;
}

void ModuleCard::repaintBody()
{
    body->repaint();
}

void ModuleCard::radialGlow (juce::Graphics& g, juce::Rectangle<float> area, float cx, float cy, juce::Colour colour, float stop)
{
    // Work in unit space so the circle becomes the card-shaped ellipse of CSS.
    juce::Graphics::ScopedSaveState saved (g);
    g.addTransform (juce::AffineTransform::scale (area.getWidth(), area.getHeight()).translated (area.getX(), area.getY()));
    const auto far = std::hypot (juce::jmax (cx, 1.0f - cx), juce::jmax (cy, 1.0f - cy));
    juce::ColourGradient gradient (colour, cx, cy, colour.withAlpha (0.0f), cx + far * stop, cy, true);
    g.setGradientFill (gradient);
    g.fillRect (0.0f, 0.0f, 1.0f, 1.0f);
}

void ModuleCard::paint (juce::Graphics& g)
{
    const auto card = getLocalBounds().toFloat();

    {
        juce::Graphics::ScopedSaveState saved (g);
        juce::Path clip;
        clip.addRoundedRectangle (card, 12.0f);
        g.reduceClipRegion (clip);
        paintBackground (g, card);

        // inset 0 1px 0 #ffffff22
        g.setColour (juce::Colour (0x22ffffff));
        g.fillRect (card.getX() + 6.0f, card.getY(), card.getWidth() - 12.0f, 1.0f);
    }

    g.setColour (juce::Colour (0x66000000));
    g.drawRoundedRectangle (card.expanded (0.5f), 12.5f, 1.0f);

    // Long names may run under the power button and grip columns, as in the mockup (nowrap).
    paintName (g, card.withHeight (static_cast<float> (topHeight)));
}

void ModuleCard::resized()
{
    power->setBounds (6 + 17 - 14, topHeight / 2 - 14, 28, 28);
    grip->setBounds (getWidth() - 6 - 17 - 12, topHeight / 2 - 14, 24, 28);

    auto bodyArea = getLocalBounds().withTrimmedTop (topHeight);
    body->setBounds (bodyArea);

    const auto ring = ScopeView::ringSize;
    const juce::Rectangle<int> screen ((cardWidth - 188) / 2, scopeTopMargin(), 188, 92);
    scope.setBounds (screen.expanded (ring));
    expand->setBounds (screen.getRight() - 6 - 24, topHeight + screen.getY() + 6, 24, 24);

    auto local = body->getLocalBounds();
    local.removeFromTop (screen.getBottom());
    const auto secondary = local.removeFromBottom (secondaryHeight());
    layoutBody (local, secondary);
}

void ModuleCard::mouseUp (const juce::MouseEvent& event)
{
    if (event.mouseWasClicked() && onOpen != nullptr)
        onOpen();
}
} // namespace LofiRack::UI
