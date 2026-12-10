#include "RackHeader.h"

#include "Theme.h"

namespace LofiRack::UI
{
namespace
{
using Points = std::initializer_list<std::initializer_list<juce::Point<float>>>;

/** Line icon in a 16 x 16 view box, stroke #6d7078 width 2 (mockup .pre svg). */
PressButton::Painter lineIcon (Points lines, float size = 16.0f)
{
    std::vector<std::vector<juce::Point<float>>> copy;

    for (const auto& line : lines)
        copy.emplace_back (line);

    return [copy, size] (juce::Graphics& g, juce::Rectangle<float> area, bool down, bool over)
    {
        const auto box = area.withSizeKeepingCentre (size, size);
        const auto s = size / 16.0f;
        juce::Path path;

        for (const auto& line : copy)
        {
            for (size_t i = 0; i < line.size(); ++i)
            {
                const juce::Point<float> p { box.getX() + line[i].x * s, box.getY() + line[i].y * s };

                if (i == 0)
                    path.startNewSubPath (p);
                else
                    path.lineTo (p);
            }
        }

        g.setColour (down ? juce::Colour (0xffc9cbd1) : over ? juce::Colour (0xff9a9ca3) : juce::Colour (0xff6d7078));
        g.strokePath (path, juce::PathStrokeType (2.0f * s, juce::PathStrokeType::mitered, juce::PathStrokeType::butt));
    };
}
} // namespace

RackHeader::RackHeader (RackPresets& presetsToUse)
    : presets (presetsToUse),
      logo (Theme::yumLogo())
{
    // export: M6 3H3v10h10v-3 M9 2h5v5 M14 2 7 9 / import: M8 2v8 M4 7l4 4 4-4 M3 14h10
    exportButton = std::make_unique<PressButton> (lineIcon ({ { { 6, 3 }, { 3, 3 }, { 3, 13 }, { 13, 13 }, { 13, 10 } }, { { 9, 2 }, { 14, 2 }, { 14, 7 } }, { { 14, 2 }, { 7, 9 } } }));
    importButton = std::make_unique<PressButton> (lineIcon ({ { { 8, 2 }, { 8, 10 } }, { { 4, 7 }, { 8, 11 }, { 12, 7 } }, { { 3, 14 }, { 13, 14 } } }));
    previousButton = std::make_unique<PressButton> (lineIcon ({ { { 10, 3 }, { 5, 8 }, { 10, 13 } } }));
    nextButton = std::make_unique<PressButton> (lineIcon ({ { { 6, 3 }, { 11, 8 }, { 6, 13 } } }));

    exportButton->onPress = [this] (bool down) { if (! down) exportPreset(); };
    importButton->onPress = [this] (bool down) { if (! down) importPreset(); };
    previousButton->onPress = [this] (bool down) { if (! down) presets.step (-1); };
    nextButton->onPress = [this] (bool down) { if (! down) presets.step (1); };

    for (auto* button : { exportButton.get(), importButton.get(), previousButton.get(), nextButton.get() })
        addAndMakeVisible (button);

    shownName = presets.getCurrentName();
    startTimerHz (10);
}

RackHeader::~RackHeader() = default;

void RackHeader::timerCallback()
{
    if (const auto name = presets.getCurrentName(); name != shownName)
    {
        shownName = name;
        repaint (barArea);
    }
}

void RackHeader::paint (juce::Graphics& g)
{
    const auto area = getLocalBounds().toFloat();
    g.setColour (Theme::header);
    g.fillRect (area);
    g.setColour (juce::Colours::black);
    g.fillRect (area.getX(), area.getBottom() - 1.0f, area.getWidth(), 1.0f);

    if (logo.isValid())
    {
        g.setColour (juce::Colour (0xffd5d6da));
        g.drawImage (logo, logoArea.toFloat(), juce::RectanglePlacement::xLeft | juce::RectanglePlacement::yMid, true);
    }

    const auto bar = barArea.toFloat();
    g.setColour (juce::Colour (0xff2a2c31));
    g.fillRoundedRectangle (bar.translated (0.0f, 1.0f), 6.0f);
    g.setColour (juce::Colour (0xff0d0e10));
    g.fillRoundedRectangle (bar, 6.0f);
    Theme::drawInsetShadow (g, bar, 6.0f);
    Theme::drawText (g, shownName.isEmpty() ? juce::String ("Presets") : shownName, nameArea.toFloat(), Theme::vcr (15.0f), juce::Colour (0xff9a9ca3));

    // .brand: LoFi 46 px / Rack 34 px, right aligned, line heights 26 and 22.
    auto brand = brandArea.toFloat();
    const auto top = brand.removeFromTop (26.0f);
    Theme::drawText (g, "LoFi", top.translated (0.0f, 2.0f), Theme::tracked (Theme::naomi (46.0f), 0.06f), juce::Colour (0xffe8e6e1), juce::Justification::centredRight);
    Theme::drawText (g, "Rack", brand.removeFromTop (22.0f).translated (0.0f, 1.0f), Theme::tracked (Theme::naomi (34.0f), 0.12f), juce::Colour (0xffa9a8a4), juce::Justification::centredRight);
}

void RackHeader::resized()
{
    auto area = getLocalBounds().reduced (18, 0);
    logoArea = area.removeFromLeft (200).withSizeKeepingCentre (200, 34);
    brandArea = area.removeFromRight (200).withSizeKeepingCentre (200, 48);

    auto pre = getLocalBounds().withSizeKeepingCentre (560, 32);
    nextButton->setBounds (pre.removeFromRight (24));
    pre.removeFromRight (10);
    previousButton->setBounds (pre.removeFromRight (24));
    pre.removeFromRight (10);
    barArea = pre;

    auto inside = barArea.reduced (12, 0);
    exportButton->setBounds (inside.removeFromLeft (16).withSizeKeepingCentre (24, 32).translated (0, 0));
    importButton->setBounds (inside.removeFromRight (16).withSizeKeepingCentre (24, 32));
    nameArea = inside.reduced (8, 0);
}

void RackHeader::mouseUp (const juce::MouseEvent& event)
{
    if (event.mouseWasClicked() && barArea.contains (event.getPosition()))
        showPresetMenu();
}

void RackHeader::showPresetMenu()
{
    juce::PopupMenu menu;
    const auto files = presets.list();
    const auto current = presets.getCurrentName();

    menu.addItem ("Init", [this] { presets.loadInit(); });

    if (! files.isEmpty())
        menu.addSeparator();

    for (const auto& file : files)
    {
        const auto name = file.getFileNameWithoutExtension();
        menu.addItem (name, true, name == current, [this, file] { presets.load (file); });
    }

    menu.addSeparator();
    menu.addItem ("Save As...", [this] { savePresetAs(); });
    menu.addItem ("Show Folder", [this]
    {
        presets.getDirectory().createDirectory();
        presets.getDirectory().revealToUser();
    });

    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (this).withTargetScreenArea (localAreaToGlobal (barArea)));
}

void RackHeader::savePresetAs()
{
    auto* window = new juce::AlertWindow ("Save Preset", {}, juce::MessageBoxIconType::NoIcon, this);
    window->addTextEditor ("name", presets.getCurrentName());
    window->addButton ("Save", 1, juce::KeyPress (juce::KeyPress::returnKey));
    window->addButton ("Cancel", 0, juce::KeyPress (juce::KeyPress::escapeKey));
    window->enterModalState (true,
                             juce::ModalCallbackFunction::create ([this, window] (int result)
                             {
                                 if (result == 1)
                                     presets.save (window->getTextEditorContents ("name"));
                             }),
                             true);
}

void RackHeader::exportPreset()
{
    chooser = std::make_unique<juce::FileChooser> ("Export Preset",
                                                   presets.getDirectory().getChildFile ((presets.getCurrentName().isEmpty() ? juce::String ("Preset") : presets.getCurrentName()) + RackPresets::fileExtension),
                                                   juce::String ("*") + RackPresets::fileExtension);
    chooser->launchAsync (juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::warnAboutOverwriting,
                          [this] (const juce::FileChooser& fc)
                          {
                              const auto file = fc.getResult();

                              if (file != juce::File())
                                  presets.saveTo (file.withFileExtension (RackPresets::fileExtension));
                          });
}

void RackHeader::importPreset()
{
    chooser = std::make_unique<juce::FileChooser> ("Import Preset", presets.getDirectory(), juce::String ("*") + RackPresets::fileExtension);
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                          [this] (const juce::FileChooser& fc)
                          {
                              const auto file = fc.getResult();

                              if (file.existsAsFile())
                                  presets.importFile (file);
                          });
}
} // namespace LofiRack::UI
