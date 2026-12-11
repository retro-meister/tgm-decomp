#include "bindings.h"
#include <psyz/overlay_sdl3.h>
#include <algorithm>
#include <sstream>

Binding bindings[ACTION_COUNT];
static bool editing;
static std::string path;

#define BUTTON(k, alt, b) {{SDL_SCANCODE_##k, SDL_SCANCODE_##alt}, SDL_GAMEPAD_BUTTON_##b}
#define KEY(k) BUTTON(k, UNKNOWN, INVALID)
const Layout defaults = {{BUTTON(UP, UNKNOWN, DPAD_UP),
                          BUTTON(DOWN, UNKNOWN, DPAD_DOWN),
                          BUTTON(LEFT, UNKNOWN, DPAD_LEFT),
                          BUTTON(RIGHT, UNKNOWN, DPAD_RIGHT),
                          BUTTON(Z, LCTRL, SOUTH),
                          BUTTON(X, LALT, EAST),
                          BUTTON(C, SPACE, WEST),
                          BUTTON(RETURN, 1, START),
                          BUTTON(5, UNKNOWN, BACK),
                          BUTTON(R, UNKNOWN, DPAD_UP),
                          BUTTON(F, UNKNOWN, DPAD_DOWN),
                          BUTTON(D, UNKNOWN, DPAD_LEFT),
                          BUTTON(G, UNKNOWN, DPAD_RIGHT),
                          BUTTON(A, UNKNOWN, SOUTH),
                          BUTTON(S, UNKNOWN, EAST),
                          BUTTON(Q, UNKNOWN, WEST),
                          BUTTON(2, UNKNOWN, START),
                          BUTTON(6, UNKNOWN, BACK),
                          KEY(F2),
                          KEY(9),
                          KEY(F5),
                          KEY(F7),
                          KEY(TAB),
                          KEY(F4),
                          KEY(F6),
                          KEY(ESCAPE),
                          KEY(F1)}};
#undef BUTTON
#undef KEY

bool BindingDown(int action, const bool* keyboard) {
    const auto& b = bindings[action];
    return keyboard && ((b.key[0] && keyboard[b.key[0]]) || (b.key[1] && keyboard[b.key[1]]));
}

bool BindingsEditing() { return editing; }

static void Apply(const Layout& layout) {
    std::copy(layout.begin(), layout.end(), bindings);
    Psyz_SetShortcutKeys(bindings[FULLSCREEN].key[0], bindings[VRAM_VIEW].key[0],
                         bindings[QUIT_GAME].key[0]);
    PortRefreshTitle();
}

static bool ReadLayout(std::istream& file, Layout& result) {
    std::string header;
    if (!(file >> header)) return false;
    const bool legacy = header == "tgm-controls-v1";
    if (!legacy && header != "tgm-controls-v2") return false;
    result = defaults;
    bool keys[SDL_SCANCODE_COUNT] = {};
    bool pads[2][SDL_GAMEPAD_BUTTON_COUNT] = {};
    if (legacy) keys[SDL_SCANCODE_F1] = true;
    for (int i = 0; i < (legacy ? TOGGLE_CONTROLS : ACTION_COUNT); ++i) {
        int first, second, button;
        if (!(file >> first >> second >> button)) return false;
        for (int key : {first, second}) {
            if (!key) continue;
            if (key < 0 || key >= SDL_SCANCODE_COUNT || keys[key] ||
                !*SDL_GetScancodeName(SDL_Scancode(key)))
                return false;
            keys[key] = true;
        }
        if (i >= 2 * PLAYER_ACTIONS && second) return false;
        if (button != SDL_GAMEPAD_BUTTON_INVALID) {
            if (i >= 2 * PLAYER_ACTIONS || button < 0 || button >= SDL_GAMEPAD_BUTTON_COUNT ||
                pads[i / PLAYER_ACTIONS][button])
                return false;
            pads[i / PLAYER_ACTIONS][button] = true;
        }
        result[i] = {{SDL_Scancode(first), SDL_Scancode(second)}, SDL_GamepadButton(button)};
    }
    return !(file >> header);
}

bool SaveBindings(const Layout& layout) {
    if (path.empty()) return false;
    std::ostringstream file;
    file << "tgm-controls-v2\n";
    for (auto& b : layout)
        file << b.key[0] << ' ' << b.key[1] << ' ' << b.pad << '\n';
    auto data = file.str();
    auto tmp = path + ".tmp";
    if (!SDL_SaveFile(tmp.c_str(), data.data(), data.size()) ||
        !SDL_RenamePath(tmp.c_str(), path.c_str()))
        return false;
    Apply(layout);
    return true;
}

static void OnEvent(const SDL_Event* e) {
    if ((e->type == SDL_EVENT_KEY_DOWN && !e->key.repeat && e->key.scancode &&
         e->key.scancode == bindings[TOGGLE_CONTROLS].key[0]) ||
        (e->type == SDL_EVENT_MOUSE_BUTTON_DOWN && e->button.button == SDL_BUTTON_RIGHT)) {
        editing = true;
        ShowControls(SDL_GetWindowFromEvent(e));
        SDL_ResetKeyboard();
        editing = false;
    }
}

void BindingsInit() {
    Apply(defaults);
    if (char* dir = SDL_GetPrefPath("", "tgm")) {
        path = std::string(dir) + "controls.cfg";
        SDL_free(dir);
        if (auto data = static_cast<char*>(SDL_LoadFile(path.c_str(), nullptr))) {
            std::istringstream file(data);
            SDL_free(data);
            Layout layout;
            if (ReadLayout(file, layout))
                Apply(layout);
            else
                SDL_Log("Ignoring invalid controls file %s", path.c_str());
        }
    }
    Psyz_OverlayEvent_SDL3(OnEvent);
}
