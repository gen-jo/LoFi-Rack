/*  Copied from Yum-Audio/yum_ComboBoxElements (see Source/UI/SOURCE.md). RNBO-specific code removed. */
#pragma once

#include <juce_core/juce_core.h>
#include <juce_events/juce_events.h>
#include <juce_data_structures/juce_data_structures.h>
#include <juce_graphics/juce_graphics.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_gui_extra/juce_gui_extra.h>

#include <yum_LAFs/yum_LAFs.h>
#include <yum_ThreadSafeSlider/yum_ThreadSafeSlider.h>

using namespace juce;

namespace YumAudio
{
    //==========================================================================
    //==========================================================================
    class ComboBoxRadioGroup : public Component, public ComboBox::Listener
    {
    public:
        enum RadioGroupImagePosition
        {
            Left,
            Right
        };

        ComboBoxRadioGroup (ComboBox& box, const RadioGroupImagePosition& groupImagePos, Array<Drawable*> groupImages);

        void setFont (Font f);
        void setNormalFontHeight (float normalHeight);
        void setTextColour (const Colour& c);
        void setNormalTextPadding (float normalTextPadding);
        void setNormalButtonPadding (float normalButtonPadding);
        void setClickAnywhereCirclesOptions (bool state);

    private:
        ComboBox& box;
        OwnedArray<Drawable> groupImages;
        RadioGroupImagePosition radioPos;
        Font font;
        Colour textColour { Colour (0xFF333333) };
        float normalFontHeight { 0.45f };
        float normalTextPadding { 0.05f };
        float normalButtonPadding { 0.2f };
        bool clickAnywhereCircles = false;

        void comboBoxChanged (ComboBox* comboBoxThatHasChanged) override;
        void paint (Graphics& g) override;
        void resized () override;
        void mouseUp (const MouseEvent& e) override;

        Rectangle<float> groupImageArea;
        Array<Rectangle<int>> radioAreas;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ComboBoxRadioGroup)
    };

    //==========================================================================
    //==========================================================================
    class ComboBoxButtonList : public Component, public ComboBox::Listener
    {
    public:
        class ButtonLAF : public DrawableButtonLAF
        {
        public:
            struct Initializer
            {
                Initializer (std::unique_ptr<Drawable> offDisabled = nullptr,
                             std::unique_ptr<Drawable> offNormal = nullptr,
                             std::unique_ptr<Drawable> offHover = nullptr,
                             std::unique_ptr<Drawable> offClick = nullptr,
                             std::unique_ptr<Drawable> onDisabled = nullptr,
                             std::unique_ptr<Drawable> onNormal = nullptr,
                             std::unique_ptr<Drawable> onHover = nullptr,
                             std::unique_ptr<Drawable> onClick = nullptr)
                :
                offDisabled (std::move(offDisabled)),
                offNormal (std::move(offNormal)),
                offHover (std::move(offHover)),
                offClick (std::move(offClick)),
                onDisabled (std::move(onDisabled)),
                onNormal (std::move(onNormal)),
                onHover (std::move(onHover)),
                onClick (std::move(onClick)) 
				{
					
				}

				// LoFi Rack: the original moved each member into itself (undefined behaviour);
				// this takes the drawables from other, which is what the original meant.
				Initializer (const Initializer& other)
				:
				offDisabled (std::move (const_cast<Initializer&> (other).offDisabled)),
				offNormal (std::move (const_cast<Initializer&> (other).offNormal)),
				offHover (std::move (const_cast<Initializer&> (other).offHover)),
				offClick (std::move (const_cast<Initializer&> (other).offClick)),
				onDisabled (std::move (const_cast<Initializer&> (other).onDisabled)),
				onNormal (std::move (const_cast<Initializer&> (other).onNormal)),
				onHover (std::move (const_cast<Initializer&> (other).onHover)),
				onClick (std::move (const_cast<Initializer&> (other).onClick))
				{
					
				}
			
                std::unique_ptr<Drawable> offDisabled;
                std::unique_ptr<Drawable> offNormal;
                std::unique_ptr<Drawable> offHover;
                std::unique_ptr<Drawable> offClick;
                std::unique_ptr<Drawable> onDisabled;
                std::unique_ptr<Drawable> onNormal;
                std::unique_ptr<Drawable> onHover;
                std::unique_ptr<Drawable> onClick;
            };
            struct TextPosTranslation
            {
                float x [2][3] {{0.f, 0.f, 0.f}, { 0.f, 0.f, 0.f }}; ///[on , off ] [down, hover, normal]
                float y [2][3] {{0.f, 0.f, 0.f}, { 0.f, 0.f, 0.f }};
                float normalHeight = 0.55f;
            };
            ButtonLAF (Initializer& init);

            void setButtonFont (Font f);
            void setTextTranslation (const TextPosTranslation& trans);
			TextPosTranslation getCurrentTextTranslation ();

            void setTextColours (Colour offColour, Colour onColour);
            void setAllCaps (const bool state);

        private:
            Font buttonFont;
            TextPosTranslation textTranslation;
            Colour textColour[2]; //off / on

            void drawAdditionalStuff (Graphics& g, ToggleButton& b, bool over, bool down, Rectangle<float> area) override;

            float ratioWoH { 1.f };

            bool allCaps { false };
            bool fontInvisible { false };
            
            JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ButtonLAF)
        };

        ComboBoxButtonList (ComboBox& box, ButtonLAF::Initializer init = {});
        ~ComboBoxButtonList ();
		ComboBox& linkedComboBox;

        void setEnabled (bool state);

        void setButtonFont (Font f);
        void setTextTranslation (const ButtonLAF::TextPosTranslation& trans);
		ComboBoxButtonList::ButtonLAF::TextPosTranslation getCurrentTextTranslation ();
        void setTextColours (Colour offColour, Colour onColour);
        void setAllCaps (const bool state);
        void setJustification (const FlexBox::JustifyContent& align);
        void setDirection (const FlexBox::Direction& direction);
        void setButtonImages ( ButtonLAF::Initializer& init);
        
        void overwriteOrientation (bool shouldOverwrite, bool isHorizontal = false);
        
        struct Listener 
        {
            virtual void onMouseEnter (ComboBoxButtonList& list) {}
            virtual void onMouseExit (ComboBoxButtonList& list) {}
        };
        void addListener (Listener* l);
        void removeListener (Listener* l);

    private:
        
        OwnedArray<YumAudio::ThreadSafeButton> buttons;

        void selectButton (const int index, NotificationType notification);

        void comboBoxChanged (ComboBox* comboBoxThatHasChanged) override;

        void resized () override;
        void paint (Graphics& g) override;
        void mouseEnter (const MouseEvent& e) override;
        void mouseExit (const MouseEvent& e) override;

        std::unique_ptr<ButtonLAF> buttonLAF;

        FlexBox::Direction direction { FlexBox::Direction::column };
        FlexBox::JustifyContent justify { FlexBox::JustifyContent::spaceAround };
        
        bool shouldOverwriteAutoOrientation = false;
        bool overwriteAutoOrientation_IsHorizontal = false;
        
        ListenerList<Listener> listeners;
        void initListener(Listener* l);
        
        std::function<void(const double)>* yummyRNboComboBoxCallback = nullptr;
        
        JUCE_DECLARE_WEAK_REFERENCEABLE (ComboBoxButtonList)
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ComboBoxButtonList)
    };
	
	//==========================================================================
	//==========================================================================
	class ComboBoxImageButtons : public Component, public ComboBox::Listener, private AsyncUpdater
	{
	public:
		struct ImageInitializer
		{
			Image offDisabled, offNormal, offHover, offClick;
			Image onDisabled, onNormal, onHover, onClick;
		};
        struct DrawableInitializer
        {   
            DrawableInitializer () = default;
            DrawableInitializer (DrawableInitializer& o) : offDisabled (o.offDisabled ? o.offDisabled->createCopy () : nullptr), offNormal (o.offNormal ? o.offNormal->createCopy () : nullptr), offHover (o.offHover ? o.offHover->createCopy () : nullptr), offClick (o.offClick ? o.offClick->createCopy () : nullptr), onDisabled (o.onDisabled ? o.onDisabled->createCopy () : nullptr), onNormal (o.onNormal ? o.onNormal->createCopy () : nullptr), onHover (o.onHover ? o.onHover->createCopy () : nullptr), onClick (o.onClick ? o.onClick->createCopy () : nullptr) {}
            DrawableInitializer (std::unique_ptr<Drawable> _offDisabled, std::unique_ptr<Drawable> _offNormal, std::unique_ptr<Drawable> _offHover, std::unique_ptr<Drawable> _offClick, std::unique_ptr<Drawable> _onDisabled, std::unique_ptr<Drawable> _onNormal, std::unique_ptr<Drawable> _onHover, std::unique_ptr<Drawable> _onClick) : offDisabled (std::move(_offDisabled)), offNormal (std::move(_offNormal)), offHover (std::move(_offHover)), offClick (std::move(_offClick)), onDisabled (std::move(_onDisabled)), onNormal (std::move(_onNormal)), onHover (std::move(_onHover)), onClick (std::move(_onClick)) {}
    
            //make fully copyable
            DrawableInitializer (const DrawableInitializer& o) : offDisabled (o.offDisabled ? o.offDisabled->createCopy () : nullptr), offNormal (o.offNormal ? o.offNormal->createCopy () : nullptr), offHover (o.offHover ? o.offHover->createCopy () : nullptr), offClick (o.offClick ? o.offClick->createCopy () : nullptr), onDisabled (o.onDisabled ? o.onDisabled->createCopy () : nullptr), onNormal (o.onNormal ? o.onNormal->createCopy () : nullptr), onHover (o.onHover ? o.onHover->createCopy () : nullptr), onClick (o.onClick ? o.onClick->createCopy () : nullptr) {}
            DrawableInitializer (DrawableInitializer&& o) : offDisabled (std::move(o.offDisabled)), offNormal (std::move(o.offNormal)), offHover (std::move(o.offHover)), offClick (std::move(o.offClick)), onDisabled (std::move(o.onDisabled)), onNormal (std::move(o.onNormal)), onHover (std::move(o.onHover)), onClick (std::move(o.onClick)) {}

            std::unique_ptr<Drawable> offDisabled, offNormal, offHover, offClick;
            std::unique_ptr<Drawable> onDisabled, onNormal, onHover, onClick;
        };
		ComboBoxImageButtons (ComboBox& box, const Array<ImageInitializer>& images);
        ComboBoxImageButtons (ComboBox& box, const Array<DrawableInitializer>& drawables);
		~ComboBoxImageButtons ();

        void update ();
		void selectButton (const int index, NotificationType notification);

		void setJustification (const FlexBox::JustifyContent& align);

        Array<YumAudio::ThreadSafeButton*> getButtons ();
        
	private:
		ComboBox& box;
		OwnedArray<YumAudio::ThreadSafeButton> buttons;
		OwnedArray<ImageButtonLAF> buttonLAFs;
        OwnedArray<DrawableButtonLAF> drawableButtonLAFs;

        FlexBox::JustifyContent justify { FlexBox::JustifyContent::spaceAround };
	
		void comboBoxChanged (ComboBox* comboBoxThatHasChanged) override;
		void resized () override;
        void handleAsyncUpdate () override;

        JUCE_DECLARE_WEAK_REFERENCEABLE (ComboBoxImageButtons)
		JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ComboBoxImageButtons)
	};

	//==========================================================================
	//==========================================================================
	class ComboBoxValueDisplay : public Component, public ComboBox::Listener, private AsyncUpdater
	{
	public:
		ComboBoxValueDisplay (ComboBox& box);
		~ComboBoxValueDisplay ();

		void setBgDrawable (std::unique_ptr<Drawable> d);
		void setFont (Font f);
		void setFontHeightNormal (float h);
		void setFontColour (Colour c);

	private:
		ComboBox& box;
		std::unique_ptr<Drawable> bg;
		Font font;
		float fontHeightNormal { 0.8f };
		Colour fontColour { Colours::white };
		
		void paint (Graphics& g) override;
		void comboBoxChanged (ComboBox* comboBoxThatHasChanged) override;
        void handleAsyncUpdate () override;
        
		JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ComboBoxValueDisplay)
	};


}; //end namespace YumAudio

