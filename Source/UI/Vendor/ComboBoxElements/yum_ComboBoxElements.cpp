#include "yum_ComboBoxElements.h"


using namespace YumAudio;


//==========================================================================
//==========================================================================
ComboBoxRadioGroup::ComboBoxRadioGroup (ComboBox& box, const RadioGroupImagePosition& groupImagePos, Array<Drawable*> groupImages_)
:
box (box),
radioPos (groupImagePos)
{
    setName (box.getName ());
    box.addListener (this);

    jassert (groupImages_.size () == box.getNumItems());

    for (auto& g : groupImages_)
        groupImages.add (g);

}

void ComboBoxRadioGroup::setFont (Font f)
{
    font = f;
    repaint ();
}

void ComboBoxRadioGroup::setNormalFontHeight(float normalHeight)
{
    normalFontHeight = normalHeight;
    repaint ();
}

void ComboBoxRadioGroup::setTextColour(const Colour &c)
{
    textColour = c;
    repaint ();
}

void ComboBoxRadioGroup::setNormalTextPadding(float normalTextPadding_)
{
    normalTextPadding = normalTextPadding_;
    repaint ();
}

void ComboBoxRadioGroup::setNormalButtonPadding(float normalButtonPadding_)
{
    normalButtonPadding = normalButtonPadding_;
    repaint ();
}

void ComboBoxRadioGroup::comboBoxChanged (ComboBox *c)
{
    jassert (c == &box);

    repaint ();
}

void ComboBoxRadioGroup::setClickAnywhereCirclesOptions (bool state)
{
    clickAnywhereCircles = state;
}

void ComboBoxRadioGroup::mouseUp(const MouseEvent &e)
{
    if (clickAnywhereCircles)
    {
        auto current = box.getSelectedItemIndex();
        jassert (current >= 0);
        current = (current + 1) % box.getNumItems();
        box.setSelectedItemIndex (current);
    }
    else
    {
        for (auto& area : radioAreas)
        {
            if (area.contains (e.getPosition()))
            {
                auto index = radioAreas.indexOf (area);
                jassert (index >= 0);
                if (index >= 0)
                {
                    box.setSelectedItemIndex(index);
                    repaint ();
                }
                break;
            }
        }
    }

}

void ComboBoxRadioGroup::paint (Graphics& g)
{
    auto area = getLocalBounds ();

    for (int i = 0; i < box.getNumItems(); i++)
    {
        auto textArea = radioAreas[i].translated (0, radioAreas[i].getHeight() * normalButtonPadding * i);
        textArea.removeFromBottom(textArea.getHeight() * (normalButtonPadding));

        if (radioPos == Left)
        {
            textArea.removeFromLeft (groupImageArea.getWidth() + (getWidth() * normalTextPadding)).toFloat();
        }
        else if (radioPos == Right)
        {
            textArea.removeFromRight (groupImageArea.getWidth() + (getWidth() * normalTextPadding)).toFloat();
        }

        g.setColour (textColour);
        g.setFont  (font.withHeight(textArea.getHeight() * normalFontHeight));
        g.drawText (box.getItemText(i), textArea, radioPos == Left ? Justification::left : Justification::right);
    }

    auto selIndex = box.getSelectedItemIndex();
    if (selIndex >= 0)
    {
        auto groupImage = groupImages[selIndex];
        jassert (groupImage);

        if (groupImage)
            groupImage->drawWithin(g, groupImageArea, RectanglePlacement::centred, 1.0f);
    }
}

void ComboBoxRadioGroup::resized ()
{
    auto area = getLocalBounds();

    radioAreas.clear ();

    auto firstImage = groupImages[0];
    jassert (firstImage);
    if (firstImage)
    {
        auto numElements = groupImages.size ();
        auto elementHeight = getHeight () / (float)numElements;
        for (auto& img : groupImages)
            radioAreas.add (area.removeFromTop (elementHeight));

        area = getLocalBounds ();

        auto ratio = firstImage->getWidth() / (float)firstImage->getHeight();
        auto imgWidth = getHeight() * ratio;
        if (radioPos == Left)
            groupImageArea = area.removeFromLeft (imgWidth).toFloat();
        else if (radioPos == Right)
            groupImageArea = area.removeFromRight(imgWidth).toFloat();
        else jassertfalse; ///wut doing
    }
}

//==========================================================================
//==========================================================================
ComboBoxButtonList::ButtonLAF::ButtonLAF (Initializer& init)
: DrawableButtonLAF (std::move (init.offDisabled),
                     std::move (init.offNormal),
                     std::move (init.offHover),
                     std::move (init.offClick),
                     std::move (init.onDisabled),
                     std::move (init.onNormal),
                     std::move (init.onHover),
                     std::move (init.onClick))
{

}

void ComboBoxButtonList::addListener (Listener* l)
{
    listeners.add (l);
    initListener (l);
}

void ComboBoxButtonList::removeListener (Listener* l)
{
    listeners.remove (l);
}

void ComboBoxButtonList::initListener (Listener* l)
{
    if (isMouseOver ())
        l->onMouseEnter (*this);
    else
        l->onMouseExit (*this);
}

void ComboBoxButtonList::mouseEnter (const MouseEvent& e)
{
    listeners.call ([&](Listener& l) { l.onMouseEnter (*this); });
}

void ComboBoxButtonList::mouseExit (const MouseEvent& e)
{
    listeners.call ([&](Listener& l) { l.onMouseExit (*this); });
}

void ComboBoxButtonList::setAllCaps (const bool state)
{
    if (buttonLAF) buttonLAF->setAllCaps (state);
}

void ComboBoxButtonList::ButtonLAF::setAllCaps (const bool state)
{
    allCaps = state;
}

void ComboBoxButtonList::ButtonLAF::setButtonFont (Font f)
{
    buttonFont = f;
}

void ComboBoxButtonList::ButtonLAF::setTextTranslation (const TextPosTranslation& trans)
{
    textTranslation = trans;
}

void ComboBoxButtonList::ButtonLAF::setTextColours (Colour offColour, Colour onColour)
{
    fontInvisible = onColour.getAlpha () == 0.f && offColour.getAlpha () == 0.f;

    textColour[0] = offColour;
    textColour[1] = onColour;
}

ComboBoxButtonList::ButtonLAF::TextPosTranslation ComboBoxButtonList::ButtonLAF::getCurrentTextTranslation ()
{
	return textTranslation;
}

void ComboBoxButtonList::ButtonLAF::drawAdditionalStuff(Graphics &g, ToggleButton &b, bool over, bool down, Rectangle<float> area)
{
    if (! fontInvisible)
    {
        g.setFont ( buttonFont.withHeight (area.getHeight() * textTranslation.normalHeight) );
        const auto state { b.getToggleState() };
        const auto alpha { b.isEnabled() ? 1.0f : 0.5f };
        g.setColour (textColour[state].withAlpha (alpha));

        const auto xTranslation { area.getWidth() * textTranslation.x [state] [down ? 0 : over ? 1 : 2] };
        const auto yTranslation { area.getWidth() * textTranslation.y [state] [down ? 0 : over ? 1 : 2] };

        auto buttonText = b.getName ();
        if (allCaps)
            buttonText = buttonText.toUpperCase ();
        g.drawText (buttonText, area.translated (xTranslation, yTranslation), Justification::centred);
    }
}

//==========================================================================
ComboBoxButtonList::ComboBoxButtonList (ComboBox& box, ButtonLAF::Initializer init)
:
linkedComboBox (box)
{
   
	addChildComponent (linkedComboBox);

    setName (box.getName ());
    addMouseListener (this, true);
    box.addListener (this);
    for (int o = 0; o < box.getNumItems(); o++)
    {
        auto b = buttons.add (new YumAudio::ThreadSafeButton (box.getItemText(o)));
        addAndMakeVisible (b);
        b->setLookAndFeel (buttonLAF.get());
        b->onClick = [&,o]()
        {
            selectButton (o, sendNotification);
        };
    }

    if (box.onChange != nullptr) jassertfalse; //onChange is already set somewhere else
    box.onChange = [&]()
    {
        selectButton (box.getSelectedItemIndex (), sendNotification);
    };

	setButtonImages (init);

    WeakReference<ComboBoxButtonList> weakThis (this);
    MessageManager::callAsync ([&, weakThis]()
    {
        if (weakThis != nullptr)
            comboBoxChanged (&box);
    });

}

ComboBoxButtonList::~ComboBoxButtonList ()
{
    removeMouseListener (this);
	if (&linkedComboBox != nullptr)
	{
		removeChildComponent (&linkedComboBox);
		linkedComboBox.removeListener (this);
	}

    for (auto& b : buttons)
    {
        b->setLookAndFeel (nullptr);
    }
}

void ComboBoxButtonList::setEnabled (bool state)
{
    Component::setEnabled(state);
    for (auto& b : buttons)
        b->setEnabled(state);
}

void ComboBoxButtonList::comboBoxChanged(ComboBox *c)
{
    auto selIdx = c->getSelectedItemIndex();
    if (selIdx >= 0)
    {
        selectButton (selIdx, dontSendNotification);
    }
}

void ComboBoxButtonList::selectButton (const int index, NotificationType notification)
{
    for (int b = 0; b < buttons.size(); b++)
    {
        buttons[b]->setToggleState (b == index, dontSendNotification);
        buttons[b]->repaint ();
    }

    if (notification == sendNotification)
    {
        const auto current = linkedComboBox.getSelectedItemIndex ();
        linkedComboBox.setSelectedItemIndex (index, sendNotificationSync);
    }
}

void ComboBoxButtonList::setButtonFont (Font f)
{
    if (buttonLAF) buttonLAF->setButtonFont (f);
}

void ComboBoxButtonList::setTextTranslation (const ComboBoxButtonList::ButtonLAF::TextPosTranslation& trans)
{
    if (buttonLAF) buttonLAF->setTextTranslation (trans);
}

ComboBoxButtonList::ButtonLAF::TextPosTranslation ComboBoxButtonList::getCurrentTextTranslation ()
{
	if (buttonLAF)
		return buttonLAF->getCurrentTextTranslation ();
	
	return {};
}


void ComboBoxButtonList::setTextColours (Colour offColour, Colour onColour)
{
    if (buttonLAF) buttonLAF->setTextColours (offColour, onColour);
}


void ComboBoxButtonList::paint (Graphics& g)
{
//    g.setColour(Colours::yellow.withAlpha (isEnabled() ? 1.f : 0.5f));
//    g.drawRect(getLocalBounds());
}

void ComboBoxButtonList::setJustification (const FlexBox::JustifyContent& just)
{
    justify = just;
    resized ();
}

void ComboBoxButtonList::setDirection (const FlexBox::Direction& dir)
{
    direction = dir;
    resized ();
}

void ComboBoxButtonList::setButtonImages ( ButtonLAF::Initializer& init)
{
    for (auto& b : buttons)
    {
        b->setLookAndFeel (nullptr);
    }

    buttonLAF = std::make_unique<ButtonLAF> (init);
    buttonLAF->setDisabledAlpha (0.7f);

    for (auto& b : buttons)
    {
        b->setLookAndFeel (buttonLAF.get());
    }
}

void ComboBoxButtonList::overwriteOrientation (bool shouldOverwrite, bool isHorizontal)
{
    shouldOverwriteAutoOrientation = shouldOverwrite;
    overwriteAutoOrientation_IsHorizontal = isHorizontal;
}

void ComboBoxButtonList::resized ()
{
    const auto area { getLocalBounds() };
	const auto horizontal = shouldOverwriteAutoOrientation ? overwriteAutoOrientation_IsHorizontal : getWidth() > getHeight ();
    const auto buttonBase { horizontal ? getHeight () : getWidth() };
	if (buttonLAF == nullptr) return;
	
    const auto buttonSecondary { buttonBase * (horizontal ? buttonLAF ? buttonLAF->getRatioWoH() :  0.35f : buttonLAF ? buttonLAF->getRatioHoW() :  0.35f) };

    FlexBox flex
    {
        direction,
        FlexBox::Wrap::noWrap,
        FlexBox::AlignContent::spaceAround,
        FlexBox::AlignItems::center,
        justify
    };

    for (auto& b : buttons)
	{
		if (horizontal)
			flex.items.add (FlexItem (*b).withHeight(buttonBase).withWidth(buttonSecondary));
		else
 			flex.items.add (FlexItem (*b).withHeight(buttonSecondary).withWidth(buttonBase));
	}
       

    flex.performLayout(area);
}

//==========================================================================
//==========================================================================
ComboBoxImageButtons::ComboBoxImageButtons (ComboBox& b, const Array<ComboBoxImageButtons::ImageInitializer>& images)
:
box (b)
{
	box.addListener (this);
	jassert (images.size () == box.getNumItems ());
	
	for (int o = 0; o < box.getNumItems (); o++)
	{
		auto b = buttons.add (new YumAudio::ThreadSafeButton (box.getItemText (o)));
		addAndMakeVisible (b);

		b->setLookAndFeel (buttonLAFs.add (new ImageButtonLAF 
		(
			images[o].offDisabled,
			images[o].offNormal,
			images[o].offHover,
			images[o].offClick,
			images[o].onDisabled,
			images[o].onNormal,
			images[o].onHover,
			images[o].onClick
		)));

		b->onClick = [&, o]()
		{
			selectButton (o, sendNotification);
		};
	}

    if (box.onChange != nullptr) jassertfalse; //onChange is already set somewhere else
    box.onChange = std::bind (&ComboBoxImageButtons::update, this);
    
	update ();
}

ComboBoxImageButtons::ComboBoxImageButtons (ComboBox& b, const Array<ComboBoxImageButtons::DrawableInitializer>& drawbales)
:
box (b)
{
    box.addListener (this);
    jassert (drawbales.size () == box.getNumItems ());

    for (int o = 0; o < box.getNumItems (); o++)
    {
        auto b = buttons.add (new YumAudio::ThreadSafeButton (box.getItemText (o)));
        addAndMakeVisible (b);

        b->setLookAndFeel (drawableButtonLAFs.add (new DrawableButtonLAF
        (
            std::move (drawbales[o].offDisabled),
            std::move (drawbales[o].offNormal),
            std::move (drawbales[o].offHover),
            std::move (drawbales[o].offClick),
            std::move (drawbales[o].onDisabled),
            std::move (drawbales[o].onNormal),
            std::move (drawbales[o].onHover),
            std::move (drawbales[o].onClick)
        )));

        b->onClick = [&, o]()
        {
            selectButton (o, sendNotification);
        };
    }

    if (box.onChange != nullptr) jassertfalse; //onChange is already set somewhere else
    box.onChange = std::bind (&ComboBoxImageButtons::update, this);

    update ();
}

ComboBoxImageButtons::~ComboBoxImageButtons ()
{
	box.removeListener (this);

	for (auto& b : buttons)
	{
		b->setLookAndFeel (nullptr);
	}
}

Array<YumAudio::ThreadSafeButton*> ComboBoxImageButtons::getButtons ()
{
    Array<YumAudio::ThreadSafeButton*> buts;
    for (auto& b : buttons)
        buts.add (b);
    return buts;
}

void ComboBoxImageButtons::update ()
{
    const auto itemIdx = box.getSelectedItemIndex ();
    if (itemIdx >= 0)
    {
        selectButton (box.getSelectedItemIndex (), dontSendNotification);
    }
    else 
    {
        WeakReference<ComboBoxImageButtons> weakThis (this);
        MessageManager::callAsync ([weakThis]()
        {
            if (weakThis != nullptr)
                weakThis->update ();
        });
    }
}

void ComboBoxImageButtons::handleAsyncUpdate ()
{
    repaint ();
    for (auto& b : buttons)
        b->repaint ();
}

void ComboBoxImageButtons::comboBoxChanged (ComboBox* c)
{
	auto selIdx = c->getSelectedItemIndex ();
	if (selIdx >= 0)
	{
		selectButton (selIdx, dontSendNotification);
	}
}

void ComboBoxImageButtons::selectButton (const int index, NotificationType notification)
{
	for (int b = 0; b < buttons.size (); b++)
	{
		buttons[b]->setToggleState (b == index, dontSendNotification);
	}

	if (notification == sendNotification)
	{
		box.setSelectedItemIndex (index);
	}

    triggerAsyncUpdate ();
}

void ComboBoxImageButtons::setJustification (const FlexBox::JustifyContent& just)
{
	justify = just;
	resized ();
}

void ComboBoxImageButtons::resized ()
{
	const auto area { getLocalBounds () };
	const auto horizontal = getWidth () > getHeight ();
	const auto buttonBase{ horizontal ? getHeight () : getWidth () };
	const auto buttonSecondary{ buttonBase * (horizontal ? 1.f : 1.f) };

	FlexBox flex
	{
		horizontal ? FlexBox::Direction::row : FlexBox::Direction::column,
		FlexBox::Wrap::noWrap,
		FlexBox::AlignContent::spaceAround,
		FlexBox::AlignItems::center,
		justify
	};

	for (auto& b : buttons)
	{
		if (horizontal)
			flex.items.add (FlexItem (*b).withHeight (buttonBase).withWidth (buttonSecondary));
		else
			flex.items.add (FlexItem (*b).withHeight (buttonSecondary).withWidth (buttonBase));
	}

	flex.performLayout (area);
}

//==========================================================================
//==========================================================================
ComboBoxValueDisplay::ComboBoxValueDisplay (ComboBox& b)
:
box (b)
{
	box.addListener (this);
}

ComboBoxValueDisplay::~ComboBoxValueDisplay ()
{
	box.removeListener (this);
}

void ComboBoxValueDisplay::handleAsyncUpdate ()
{
    repaint ();
}

void ComboBoxValueDisplay::comboBoxChanged (ComboBox* c)
{
	triggerAsyncUpdate ();
}

void ComboBoxValueDisplay::setBgDrawable (std::unique_ptr<Drawable> d)
{
	bg = std::move (d);
	repaint ();
}

void ComboBoxValueDisplay::setFont (Font f)
{
	font = f;
	repaint ();
}

void ComboBoxValueDisplay::setFontHeightNormal (float h)
{
	fontHeightNormal = h;
	repaint ();
}

void ComboBoxValueDisplay::setFontColour (Colour c)
{
	fontColour = c;
	repaint ();
}

void ComboBoxValueDisplay::paint (Graphics& g)
{
	const auto area = getLocalBounds ().toFloat ();
	if (bg != nullptr)
	{
		bg->drawWithin (g, area, RectanglePlacement::stretchToFit, 1.f);
	}
	else
	{
		g.setColour (Colours::white);
		g.drawRect (area);
	}

	g.setColour (fontColour);
	g.setFont (font.withHeight (fontHeightNormal * area.getHeight ()));
	g.drawText (box.getText (), area, Justification::centred);
}
