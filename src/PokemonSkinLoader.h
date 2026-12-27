#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "PokemonSkinManager.h"

namespace PeterMaierPokemon {

class SkinOverlayButton : public juce::Component {
public:
    SkinOverlayButton() {
        addAndMakeVisible(button);
        button.setButtonText("SKINS");
        button.onClick = [this] {
            const auto& skin = switcher.next();
            auto file = juce::File::getSpecialLocation(juce::File::currentExecutableFile)
                            .getParentDirectory().getChildFile("res/gui")
                            .getChildFile(juce::String(skin.resourceFile.data()));
            if (file.existsAsFile()) {
                currentImage = juce::ImageFileFormat::loadFrom(file);
                if (auto* p = getParentComponent())
                    p->repaint();
            }
        };
    }

    void resized() override {
        button.setBounds(getLocalBounds());
    }

    const juce::Image& getCurrentImage() const noexcept { return currentImage; }

private:
    juce::TextButton button;
    SkinSwitcher switcher;
    juce::Image currentImage;
};

} // namespace PeterMaierPokemon
