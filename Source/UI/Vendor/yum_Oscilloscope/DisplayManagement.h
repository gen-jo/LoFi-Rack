#pragma once

namespace YumAudio::Oscilloscope
{
    class DisplayManagement : AsyncUpdater
    {
    public:
        class Listener
        {
        public:
            virtual ~Listener() = default;
            virtual void numDisplaysChanged (int numDisplays, int indexOfThisInstance) = 0;
        };

        void registerDisplay (Listener* display)
        {
            displays.add (display);
            updateListeners();
        }

        void unregisterDisplay (Listener* display)
        {
            displays.removeFirstMatchingValue (display);
            updateListeners();
        }

        int getNumDisplays() const
        {
            return displays.size();
        }

        int getIndexOf(Listener* display)
        {
            return displays.indexOf(display);
        }

        const static inline int MaximumNumberOfDisplays{ 4 };

    private:
        Array<Listener*> displays;

        void updateListeners()
        {
            triggerAsyncUpdate();
        }

        void handleAsyncUpdate() override
        {
            for (int i = 0; i < displays.size(); i++)
                displays[i]->numDisplaysChanged(displays.size(), i);
        }
    };
}