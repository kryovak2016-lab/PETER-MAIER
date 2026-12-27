#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "BinaryData.h"

namespace PeterMaierPokemon {

class SkinOverlayButton : public juce::TextButton {
public:
    SkinOverlayButton() : juce::TextButton("SKINS") {
        setColour(juce::TextButton::buttonColourId, juce::Colour(0xff1b2a38));
        setColour(juce::TextButton::textColourOffId, juce::Colours::white);
        onClick = [this] { nextSkin(); };
        loadFromBinaryData();
    }

    const juce::Image& getCurrentImage() const noexcept {
        if (currentIndex >= 0 && currentIndex < images.size())
            return images.getReference(currentIndex);
        static const juce::Image empty;
        return empty;
    }

    void nextSkin() {
        if (images.isEmpty())
            loadFromBinaryData();
        if (images.isEmpty())
            return;
        currentIndex = (currentIndex + 1) % (images.size() + 1); // last step = default skin
        if (currentIndex == images.size())
            currentIndex = -1;
        if (auto* p = getParentComponent())
            p->repaint();
    }

private:
    void loadFromBinaryData() {
        images.clear();
        for (int i = 0; i < BinaryData::namedResourceListSize; ++i) {
            const juce::String name(BinaryData::namedResourceList[i]);
            if (name.endsWithIgnoreCase("_jpg") || name.endsWithIgnoreCase("_jpeg") || name.endsWithIgnoreCase("_png")) {
                int size = 0;
                if (const char* data = BinaryData::getNamedResource(BinaryData::namedResourceList[i], size)) {
                    auto img = juce::ImageFileFormat::loadFrom(data, (size_t)size);
                    if (img.isValid())
                        images.add(img);
                }
            }
        }
    }

    juce::Array<juce::Image> images;
    int currentIndex = -1;
};

} // namespace PeterMaierPokemon
