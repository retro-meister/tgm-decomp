#pragma once
#include "bindings.h"
#include <SDL3/SDL.h>
#include <vector>

// Pixel art for the marquee and the nine controls.
struct Sprite {
    int width, height;
    std::vector<SDL_Color> pixels;

    Sprite(int w, int h) : width(w), height(h), pixels(w * h) {}

    void Rect(int x, int y, int w, int h, unsigned rgb) {
        SDL_Color color{Uint8(rgb >> 16), Uint8(rgb >> 8), Uint8(rgb), 255};
        for (int j = y; j < y + h; ++j)
            for (int i = x; i < x + w; ++i)
                pixels[j * width + i] = color;
    }
};

inline Sprite Marquee() {
    // Draw at panel resolution so the GPU's linear sampler never has to
    // enlarge the pixel lettering. The marquee occupies 720 x 72 dp.
    constexpr int scale = 4;
    Sprite art(360 * scale, 36 * scale);
    auto rect = [&](int x, int y, int w, int h, unsigned color) {
        art.Rect(x * scale, y * scale, w * scale, h * scale, color);
    };
    for (int y = 0; y < 36; ++y) {
        rect(0, y, 360, 1, y % 2 ? 0x102457 : 0x10204a);
        for (int x = 200; x < 360; ++x)
            if ((x + y) % 12 < 5) rect(x, y, 1, 1, 0x16316a);
    }

    // A sloped, two-tone bitmap wordmark with an extruded edge.
    const char* type[] = {"11111 01111 10001  01111 01110 10001 11111 11110 01110 10000 01111",
                          "11111 11000 11011  11000 11011 11001 11111 11011 11011 11000 11000",
                          "00100 11000 11111  11000 11011 11101 00100 11011 11011 11000 11000",
                          "00100 11011 10101  11000 11011 11111 00100 11110 11011 11000 01110",
                          "00100 11001 10001  11000 11011 10111 00100 11110 11011 11000 00011",
                          "00100 11001 10001  11000 11011 10011 00100 11011 11011 11000 00011",
                          "00100 01111 10001  01111 01110 10001 00100 11011 01110 11111 11110"};
    for (int shadow = 3; shadow >= 0; --shadow) {
        for (int y = 0; y < 21; ++y) {
            for (int x = 0; type[y / 3][x]; ++x) {
                if (type[y / 3][x] != '1') continue;
                bool gold = x < 18;
                unsigned color = gold ? (y < 2    ? 0xfff9be
                                         : y < 10 ? 0xffe75b
                                                  : 0xffa51b)
                                      : (y < 10 ? 0xffffff : 0xa5dfff);
                if (shadow) color = shadow == 3 ? 0x040924 : gold ? 0xa93318 : 0x355ab0;
                rect(14 + x * 3 + (20 - y) / 4, 6 + y + shadow, 3, 1, color);
            }
        }
    }

    // Each letter is a colour index into the block palette.
    const char* stack[] = {
        "             b", "        p    b", "       ppp  bb", "   cc  yy gg o", "  cc   yygg oo",
    };
    const unsigned palette[] = {0x3981ff, 0xffcd25, 0x20cce7, 0x4dd769,
                                0xbd68fc, 0xfc4656, 0xff8c32};
    const char* colors = "bycgpro";
    for (int y = 0; y < 5; ++y) {
        for (int x = 0; stack[y][x]; ++x) {
            if (stack[y][x] == ' ') continue;
            unsigned face = palette[SDL_strchr(colors, stack[y][x]) - colors];
            int u = 248 + x * 7, v = 1 + y * 7;
            rect(u, v, 7, 7, 0x040d2d);
            rect(u, v, 6, 6, (face >> 1) & 0x7f7f7f);
            rect(u, v, 5, 5, face | 0x909090);
            rect(u + 1, v + 1, 4, 4, face);
            rect(u + 1, v + 1, 1, 1, 0xffffff);
        }
    }
    return art;
}

inline Sprite ControlIcon(int row) {
    struct Icon {
        const Uint8* data;
        size_t size;
    };
#include "icons.inc"
    static_assert(SDL_arraysize(icons) == PLAYER_ACTIONS);
    const auto& icon = icons[row];
    // Two pixels per dp. The artwork uses only fully opaque or transparent pixels.
    Sprite image(84, 76);
    auto* surface = SDL_LoadPNG_IO(SDL_IOFromConstMem(icon.data, icon.size), true);
    if (!surface || surface->w != image.width || surface->h != image.height ||
        !SDL_ConvertPixels(image.width, image.height, surface->format, surface->pixels,
                           surface->pitch, SDL_PIXELFORMAT_RGBA32, image.pixels.data(),
                           image.width * sizeof(SDL_Color))) {
        SDL_Log("Failed to load control icon %d: %s", row, SDL_GetError());
    }
    SDL_DestroySurface(surface);
    return image;
}
