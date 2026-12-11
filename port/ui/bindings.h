#pragma once
#include <SDL3/SDL.h>

#ifdef __cplusplus
extern "C" {
#endif

// The first 20 rows follow the board controls in input.c.
enum {
    PLAYER_ACTIONS = 9,
    BOARD_ACTIONS = 20,
    SAVE_STATE = BOARD_ACTIONS,
    LOAD_STATE,
    FAST_FORWARD,
    FULLSCREEN,
    VRAM_VIEW,
    QUIT_GAME,
    TOGGLE_CONTROLS,
    ACTION_COUNT
};
typedef struct {
    SDL_Scancode key[2];
    SDL_GamepadButton pad;
} Binding;

extern Binding bindings[ACTION_COUNT];
void BindingsInit(void);
void PortRefreshTitle(void);
void BindingsLoadArt(const Uint8* fixed, const Uint8* bank, size_t bankSize);
bool BindingDown(int action, const bool* keyboard);
bool BindingsEditing(void);

#ifdef __cplusplus
}
#include <array>
#include <string>

using Layout = std::array<Binding, ACTION_COUNT>;
extern const Layout defaults;
bool SaveBindings(const Layout& layout);
void ShowControls(SDL_Window* window);
#endif
