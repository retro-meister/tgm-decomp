#pragma once
#include <SDL3/SDL.h>
#include <vector>

// Pixel art for the marquee and the nine controls. Compose at native resolution
// and let SDL nearest-sample the resulting sprites at the display's scale.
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
    Sprite art(360, 36);
    for (int y = 0; y < 36; ++y) {
        art.Rect(0, y, 360, 1, y % 2 ? 0x102457 : 0x10204a);
        for (int x = 200; x < 360; ++x)
            if ((x + y) % 12 < 5) art.Rect(x, y, 1, 1, 0x16316a);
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
                art.Rect(14 + x * 3 + (20 - y) / 4, 6 + y + shadow, 3, 1, color);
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
            art.Rect(u, v, 7, 7, 0x040d2d);
            art.Rect(u, v, 6, 6, (face >> 1) & 0x7f7f7f);
            art.Rect(u, v, 5, 5, face | 0x909090);
            art.Rect(u + 1, v + 1, 4, 4, face);
            art.Rect(u + 1, v + 1, 1, 1, 0xffffff);
        }
    }
    return art;
}

extern const Uint8* tutorial;

namespace cabinet {
// SOUSA.TIM uses 8-bit indices and a 256-entry PSX BGR555 palette.
inline SDL_Color Texel(int x, int y) {
    int index = tutorial[544 + y * 256 + x];
    Uint16 color = tutorial[20 + index * 2] | (tutorial[21 + index * 2] << 8);
    if (!(color & 0x7fff)) return {};
    auto expand = [](int n) { return Uint8((n & 31) * 255 / 31); };
    return {expand(color), expand(color >> 5), expand(color >> 10), 255};
}

inline SDL_Color RGB(unsigned c) { return {Uint8(c >> 16), Uint8(c >> 8), Uint8(c), 255}; }

inline float Square(float x) { return x * x; }

inline SDL_Color Lever(int row, float x, float y) {
    // The four fully tilted ball tops from the tutorial. Keep the perspective
    // change from the smaller rear pose to the larger forward pose.
    struct Pose {
        int u, v;
        float radius, dx, dy;
    };
    constexpr Pose poses[] = {
        {19, 107, 6, 0, 8}, {19, 10, 9, 0, 16}, {9, 75, 7.5f, -11, 12}, {29, 43, 7.5f, 11, 12}};
    auto p = poses[row];
    float bx = x - p.dx, by = y - p.dy;
    if (Square(bx) + Square(by) < Square(p.radius + 0.5f)) {
        if (tutorial) {
            float scale = (p.radius - 0.5f) / (p.radius + 0.5f);
            auto ball = Texel(int(p.u + bx * scale), int(p.v + by * scale));
            if (ball.a) return ball;
        }
        return RGB(0x86170d);
    }

    // Foreshorten the gate, and slide the shaft within its opening.
    float pivot = row == 0 ? 28 : row == 1 ? 32 : 30;
    float distance = x - p.dx * (pivot - y) / (pivot - p.dy);
    if (y >= p.dy && y < pivot && SDL_fabsf(distance) < 2.2f) {
        if (distance < -1.4f || distance > 1.5f) return RGB(0x080b12);
        if (distance < -0.6f) return RGB(0x586073);
        return RGB(distance < 0.35f ? 0xfff4d8 : 0xa69783);
    }
    float r = Square(x / 13) + Square((y - 30) / 5.5f);
    if (r < .28f) return RGB(0x02040a);
    if (r < .40f) return RGB(y > 30 ? 0x8392a6 : 0x111724);
    if (r < .77f) return RGB(y < 29 ? 0x4c5361 : 0x252a37);
    if (r < 1) return RGB(y < 29 ? 0xb1b8c1 : 0x535f74);
    if (Square(x / 13.5f) + Square((y - 31) / 6.2f) < 1) return RGB(0x040712);
    return {};
}

inline SDL_Color Button(int row, float x, float y) {
    // Use the same housing as A/B/C for a pearl Start button with a
    // one-player silhouette stamped on its face.
    if (!tutorial) {
        if (Square(x / 14) + Square((y - 19) / 9) > 1) return {};
        return RGB(row == 7 ? 0xd4d7db : 0x319042);
    }
    SDL_Color c = Texel(int(150 + x / 1.8f), int(136 + (y - 20) / 1.8f));
    if (row != 7 || !c.a) return c;
    if (Square(x) + Square(y - 12.7f) < 4 || (SDL_fabsf(x) < 4 && y > 15 && y < 17.5f) ||
        (SDL_fabsf(x) < 2.6f && y >= 17 && y < 21 && (y < 19 || SDL_fabsf(x) > .6f)))
        return RGB(0x121824);
    int white = SDL_min(255, int(c.g) * 3 / 2);
    return {Uint8(white * 0.94f), Uint8(white * 0.98f), Uint8(white), 255};
}

inline SDL_Color Coin(float x, float y) {
    // Milled edge, raised rim and a recessed numeral on a brass token.
    y -= 19;
    float u = (x + .18f * y) / .85f;
    float r = Square(u) + Square(y);
    if (r > 13 * 13) {
        if (Square(u - 2.4f) + Square(y - 1) > 13 * 13) return {};
        return RGB(int(y + 15) % 3 ? 0x904509 : 0x542502);
    }
    if (r > 12 * 12) return RGB(u + y < 0 ? 0xfff4a4 : 0xb5640a);
    if (r > 10 * 10) return RGB(0xffc442);
    if (r > 9 * 9) return RGB(u + y < 0 ? 0x9e5207 : 0xffec91);
    if ((u > -1.4f && u < 1.8f && SDL_fabsf(y) < 6) ||
        (u > -4 && u < 0 && y > -6 - u * .65f && y < -3 - u * .65f) ||
        (SDL_fabsf(u) < 4 && y > 4 && y < 6))
        return RGB(0x814004);
    return RGB(y + u < -4 ? 0xffe17a : y + u < 6 ? 0xf6b42c : 0xe68a0c);
}
} // namespace cabinet

inline Sprite ControlIcon(int row) {
    // Cover each output pixel with four samples and retain premultiplied
    // alpha for RmlUi. All nine icons share a 42 x 38 dp canvas.
    Sprite image(84, 76);
    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            int r = 0, g = 0, b = 0, a = 0;
            for (int s = 0; s < 4; ++s) {
                float u = (x + .25f + .5f * (s % 2)) * .5f - 21;
                float v = (y + .25f + .5f * (s / 2)) * .5f;
                SDL_Color c = row < 4   ? cabinet::Lever(row, u, v)
                              : row < 8 ? cabinet::Button(row, u, v)
                                        : cabinet::Coin(u, v);
                r += c.r;
                g += c.g;
                b += c.b;
                a += c.a;
            }
            image.pixels[y * image.width + x] = {Uint8(r / 4), Uint8(g / 4), Uint8(b / 4),
                                                 Uint8(a / 4)};
        }
    }
    return image;
}
