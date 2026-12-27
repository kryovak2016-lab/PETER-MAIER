#pragma once
#include <array>
#include <string_view>
#include <juce_gui_basics/juce_gui_basics.h>

namespace PeterMaierPokemon {

struct SkinDef {
    std::string_view name;
    std::string_view resourceFile;
};

inline constexpr std::array<SkinDef, 3> kPokemonSkins {{
    {"OCEANIC CERULEAN", "skin_pokemon_oceanic.jpeg"},
    {"DARK ABYSSAL NEON", "skin_pokemon_abyssal.jpeg"},
    {"CRYSTAL REEF PEARL", "skin_pokemon_crystal.jpeg"},
}};

class SkinSwitcher {
public:
    int getIndex() const noexcept { return index; }
    const SkinDef& current() const noexcept { return kPokemonSkins[static_cast<size_t>(index)]; }
    const SkinDef& next() noexcept {
        index = (index + 1) % static_cast<int>(kPokemonSkins.size());
        return current();
    }
private:
    int index = 0;
};

} // namespace PeterMaierPokemon
