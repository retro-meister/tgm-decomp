#ifndef PSYZ_OVERLAY_SDL3_H
#define PSYZ_OVERLAY_SDL3_H
#include <SDL3/SDL.h>

#ifdef __cplusplus
extern "C" {
#endif

// SDL_SCANCODE_UNKNOWN disables the corresponding shortcut.
void Psyz_SetShortcutKeys(SDL_Scancode fullscreen, SDL_Scancode vram, SDL_Scancode quit);

// Re-present the paused game with a panel in window pixels. Supply a
// sampler texture for SDL_GPU or an RGBA32 surface for OpenGL.
typedef struct {
    SDL_GPUTexture* texture;
    SDL_Surface* surface;
    int width, height;
    SDL_Rect destination;
    int pixel_art_height; // Top rows to scale with nearest sampling, in source pixels.
} PsyzOverlayPanel;

// Pass NULL to restore the game and release the overlay resources.
void Psyz_PresentOverlay(const PsyzOverlayPanel* panel);

// Forward hotplug events while the overlay owns the event loop.
void Psyz_HandleGamepadEvent(const SDL_Event* event);

// Called for each SDL3 input event.
// Use this to forward events to overlay input handling (e.g., ImGui).
typedef void (*PsyzOverlayEventCB_SDL3)(const SDL_Event* event);

// Register the SDL3 event callback.
// Returns the previous callback, or NULL if none was set.
PsyzOverlayEventCB_SDL3 Psyz_OverlayEvent_SDL3(PsyzOverlayEventCB_SDL3 cb);

#ifdef __cplusplus
}
#endif

#endif // PSYZ_OVERLAY_SDL3_H
