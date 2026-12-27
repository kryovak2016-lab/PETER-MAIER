#pragma once
#include <array>
#include <string_view>

namespace PeterMaierPresets {

struct PanFlutePreset {
    std::string_view name;
    float edge;
    float air;
    float wood;
    float warm;
    float life;
    float gliss;
    float vib;
    float rate;
    float room;
    float size;
    float volume;
};

inline constexpr std::array<PanFlutePreset, 12> kTurtlePresets {{
    {"CLAY TURTLE FLUTE",                                      0.28f, 0.45f, 0.72f, 0.80f, 0.55f, 0.25f, 0.30f, 0.42f, 0.48f, 0.55f, 0.80f},
    {"ALASUM CERAMIC TURTLE OCARINA INSTRUMENT",               0.22f, 0.38f, 0.65f, 0.85f, 0.48f, 0.18f, 0.25f, 0.40f, 0.52f, 0.60f, 0.80f},
    {"CERAMIC TURTLE OCARINA",                                 0.25f, 0.42f, 0.68f, 0.82f, 0.52f, 0.20f, 0.28f, 0.44f, 0.50f, 0.58f, 0.80f},
    {"FOREST FLUTE",                                           0.35f, 0.58f, 0.88f, 0.75f, 0.70f, 0.32f, 0.38f, 0.48f, 0.65f, 0.72f, 0.78f},
    {"CEDAR TURTLE NATIVE AMERICAN FLUTE",                     0.30f, 0.52f, 0.92f, 0.88f, 0.65f, 0.35f, 0.40f, 0.45f, 0.60f, 0.68f, 0.80f},
    {"COOPHYA 2PCS CERAMIC TURTLE SHAPED OCARINA 6 HOLES",     0.24f, 0.40f, 0.60f, 0.80f, 0.50f, 0.22f, 0.26f, 0.42f, 0.46f, 0.54f, 0.80f},
    {"SIX HOLE TURTLE OCARINA",                                0.26f, 0.44f, 0.64f, 0.78f, 0.54f, 0.24f, 0.29f, 0.43f, 0.48f, 0.56f, 0.80f},
    {"CUTE CERAMIC WIND FLUTE",                                0.20f, 0.50f, 0.58f, 0.84f, 0.60f, 0.28f, 0.32f, 0.46f, 0.54f, 0.62f, 0.78f},
    {"ALTO C",                                                 0.32f, 0.46f, 0.70f, 0.76f, 0.56f, 0.20f, 0.30f, 0.44f, 0.50f, 0.58f, 0.82f},
    {"SEA SHELL FLUTE 01",                                     0.40f, 0.68f, 0.35f, 0.65f, 0.72f, 0.40f, 0.36f, 0.50f, 0.70f, 0.78f, 0.78f},
    {"SEA SHELL FLUTE 02",                                     0.36f, 0.72f, 0.30f, 0.68f, 0.75f, 0.45f, 0.40f, 0.52f, 0.75f, 0.82f, 0.78f},
    {"SEA SHELL FLUTE 03",                                     0.44f, 0.64f, 0.38f, 0.62f, 0.68f, 0.38f, 0.34f, 0.48f, 0.68f, 0.74f, 0.78f},
}};

} // namespace PeterMaierPresets
