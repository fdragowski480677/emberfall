#include "Resources.h"

#include <array>
#include <filesystem>
#include <stdexcept>

Resources::Resources()
{
    // A bundled assets/font.ttf wins; otherwise fall back to fonts found on most systems.
    static constexpr std::array candidates{
        "assets/font.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
        "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf",
        "/usr/share/fonts/dejavu-sans-fonts/DejaVuSans-Bold.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf",
        "/usr/share/fonts/liberation-sans/LiberationSans-Bold.ttf",
        "/usr/share/fonts/truetype/noto/NotoSans-Bold.ttf",
        "/System/Library/Fonts/Supplemental/Arial Bold.ttf",
        "C:/Windows/Fonts/arialbd.ttf",
    };
    for (const char* path : candidates) {
        if (std::filesystem::exists(path) && font_.openFromFile(path))
            return;
    }
    throw std::runtime_error("no usable font found; put a .ttf at assets/font.ttf");
}
