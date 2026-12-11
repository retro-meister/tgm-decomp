/* The board's input ports, fed from the keyboard, gamepads and the test
 * mode's input scripts.
 *
 * The ZN board reads its controls from six active-low bytes, which the ZN
 * library (zn.c) combines the way the original does:
 *
 *   0x1FA00000 P1, 0x1FA00100 P2, 0x1FA10000 P3, 0x1FA10100 P4
 *       0x01 up, 0x02 down, 0x04 left, 0x08 right, 0x10/0x20/0x40 buttons
 *   0x1FA00200 SERVICE  0x01 test switch, 0x02 service coin
 *   0x1FA00300 SYSTEM   0x01-0x08 start 1-4, 0x10-0x80 coin 1-4
 *
 * The bytes are sampled once per vertical blank, after the frame limiter's
 * wait and before the game's blank handler reads them, so a frame number
 * names the same input on every run. The host's events are pumped right
 * before the read: PsyZ polls them before it waits, so a key pressed during
 * the wait would otherwise reach the game a blank later.
 *
 * Default bindings (F1 or right-click to configure):
 *   P1  arrows, Z X C (or Left Ctrl, Left Alt, Space) = A B C,
 *       Enter or 1 = start, 5 = coin
 *   P2  R F D G, A S Q = A B C, 2 = start, 6 = coin
 *   F2 test switch, 9 service coin (F5 and F7 save and load a state, see
 *   frame.c)
 * The first two gamepads are P1 and P2: d-pad or left stick, south/east/west
 * = A B C, Start, Back = coin.
 *
 * TGM_INPUT=file replays a script on top of the live controls, and
 * TGM_RECORD=file writes the live controls in the same form. A script line
 * is a frame (a vertical blank, counted from 1; "+n" is relative to the
 * previous line) and the controls held from then on:
 *
 *     # insert a coin, then start
 *     600 coin
 *     +6
 *     +60 start
 *     +6
 *     +100 left a
 *
 * Names: up down left right a b c start coin for P1, the same with "p2."
 * in front for P2, and test, service. A line with no names releases
 * everything. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>
#include <psyz.h>

#include "common.h"
#include "port_hw.h"
#include "port.h"
#include "bindings.h"

enum { IN_P1, IN_P2, IN_P3, IN_P4, IN_SERVICE, IN_SYSTEM, IN_COUNT };

static const u32 port_addr[IN_COUNT] = {
    0x1FA00000, 0x1FA00100, 0x1FA10000, 0x1FA10100, 0x1FA00200, 0x1FA00300,
};

#define B_UP 0x01
#define B_DOWN 0x02
#define B_LEFT 0x04
#define B_RIGHT 0x08
#define B_A 0x10
#define B_B 0x20
#define B_C 0x40

typedef struct {
    u8 b[IN_COUNT]; /* active high */
} Inputs;

typedef struct {
    const char *name;
    int port;
    u8 bit;
} Control;

static const Control controls[] = {
    {"up", IN_P1, B_UP},
    {"down", IN_P1, B_DOWN},
    {"left", IN_P1, B_LEFT},
    {"right", IN_P1, B_RIGHT},
    {"a", IN_P1, B_A},
    {"b", IN_P1, B_B},
    {"c", IN_P1, B_C},
    {"start", IN_SYSTEM, 0x01},
    {"coin", IN_SYSTEM, 0x10},
    {"p2.up", IN_P2, B_UP},
    {"p2.down", IN_P2, B_DOWN},
    {"p2.left", IN_P2, B_LEFT},
    {"p2.right", IN_P2, B_RIGHT},
    {"p2.a", IN_P2, B_A},
    {"p2.b", IN_P2, B_B},
    {"p2.c", IN_P2, B_C},
    {"p2.start", IN_SYSTEM, 0x02},
    {"p2.coin", IN_SYSTEM, 0x20},
    {"test", IN_SERVICE, 0x01},
    {"service", IN_SERVICE, 0x02},
};

_Static_assert(SDL_arraysize(controls) == BOARD_ACTIONS, "binding table mismatch");

typedef struct {
    long frame;
    Inputs in;
} ScriptStep;

static ScriptStep *script;
static int script_len;
static int script_pos;
static Inputs script_now;
static Inputs control_now;
static FILE *record;
static Inputs recorded;
static Uint64 key_down_ns[SDL_SCANCODE_COUNT];
static bool key_was_down[SDL_SCANCODE_COUNT];
static long lag_hist[8];
static long lag_count;
static long lag_missed;
static double lag_sum;
static double lag_max;
static long vblanks;

long PortVBlanks(void) { return vblanks; }

static const Control *FindControl(const char *name) {
    size_t i;
    for (i = 0; i < sizeof(controls) / sizeof(controls[0]); i++) {
        if (strcmp(controls[i].name, name) == 0) {
            return &controls[i];
        }
    }
    return NULL;
}

unsigned int PortInputControlButton(const char* name) {
    const Control* c = FindControl(name);
    if (c == NULL) {
        return 0;
    }
    if (c->port == IN_P1) {
        return c->bit;
    }
    if (c->port == IN_SYSTEM && (c->bit == 0x01 || c->bit == 0x10)) {
        return (unsigned int)c->bit << 8;
    }
    return 0;
}

void PortInputSetControlButtons(unsigned int buttons) {
    control_now.b[IN_P1] = (u8)buttons;
    control_now.b[IN_SYSTEM] = (u8)(buttons >> 8);
}

static void LoadScript(const char *path) {
    FILE *f = fopen(path, "r");
    char line[512];
    long frame = 0;
    int cap = 0;
    int line_no = 0;

    if (f == NULL) {
        fprintf(stderr, "[input] cannot open %s\n", path);
        exit(1);
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char *tok;
        char *hash = strchr(line, '#');
        ScriptStep step;

        line_no++;
        if (hash != NULL) {
            *hash = '\0';
        }
        tok = strtok(line, " \t\r\n");
        if (tok == NULL) {
            continue;
        }
        if (tok[0] == '+') {
            frame += atol(tok + 1);
        } else {
            frame = atol(tok);
        }
        memset(&step, 0, sizeof(step));
        step.frame = frame;
        while ((tok = strtok(NULL, " \t\r\n")) != NULL) {
            const Control *c = FindControl(tok);
            if (c == NULL) {
                fprintf(stderr, "[input] %s:%d: unknown control '%s'\n", path,
                        line_no, tok);
                exit(1);
            }
            step.in.b[c->port] |= c->bit;
        }
        if (script_len == cap) {
            cap = cap ? cap * 2 : 64;
            script = realloc(script, cap * sizeof(*script));
        }
        script[script_len++] = step;
    }
    fclose(f);
    fprintf(stderr, "[input] %d steps from %s\n", script_len, path);
}

static void AddGamepad(Inputs *in, SDL_Gamepad *pad, int player) {
    Sint16 x = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTX);
    Sint16 y = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTY);
    if (y < -0x4000) in->b[player] |= B_UP;
    if (y > 0x4000) in->b[player] |= B_DOWN;
    if (x < -0x4000) in->b[player] |= B_LEFT;
    if (x > 0x4000) in->b[player] |= B_RIGHT;
    for (int i = player * PLAYER_ACTIONS; i < (player + 1) * PLAYER_ACTIONS; ++i) {
        SDL_GamepadButton button = bindings[i].pad;
        if (button != SDL_GAMEPAD_BUTTON_INVALID && SDL_GetGamepadButton(pad, button))
            in->b[controls[i].port] |= controls[i].bit;
    }
}

static void ReadLive(Inputs *in) {
    const bool *kb = SDL_GetKeyboardState(NULL);
    SDL_JoystickID *ids;
    int n = 0;
    size_t i;

    memset(in, 0, sizeof(*in));
    if (kb != NULL) {
        for (i = 0; i < BOARD_ACTIONS; i++) {
            if (BindingDown(i, kb)) {
                in->b[controls[i].port] |= controls[i].bit;
            }
        }
    }
    ids = SDL_GetGamepads(&n);
    for (i = 0; ids != NULL && i < (size_t)n && i < 2; i++) {
        SDL_Gamepad *pad = SDL_GetGamepadFromID(ids[i]);
        if (pad == NULL) {
            pad = SDL_OpenGamepad(ids[i]);
        }
        if (pad != NULL) {
            AddGamepad(in, pad, (int)i);
        }
    }
    SDL_free(ids);
}

static void Record(const Inputs *in) {
    size_t i;
    if (memcmp(in, &recorded, sizeof(*in)) == 0) {
        return;
    }
    recorded = *in;
    fprintf(record, "%ld", vblanks);
    for (i = 0; i < sizeof(controls) / sizeof(controls[0]); i++) {
        if (in->b[controls[i].port] & controls[i].bit) {
            fprintf(record, " %s", controls[i].name);
        }
    }
    fprintf(record, "\n");
    fflush(record);
}

static void Store(const Inputs *in) {
    int i;
    for (i = 0; i < IN_COUNT; i++) {
        *HW_PTR(port_addr[i]) = (u8)~in->b[i];
    }
}

static bool IsBound(SDL_Scancode key) {
    size_t i;
    for (i = 0; i < BOARD_ACTIONS; i++) {
        if (bindings[i].key[0] == key || bindings[i].key[1] == key) {
            return true;
        }
    }
    return false;
}

static bool SDLCALL WatchKeys(void *userdata, SDL_Event *event) {
    SDL_Scancode key;
    (void)userdata;
    if (event->type != SDL_EVENT_KEY_DOWN && event->type != SDL_EVENT_KEY_UP) {
        return true;
    }
    key = event->key.scancode;
    if (BindingsEditing() || !key || key >= SDL_SCANCODE_COUNT || !IsBound(key)) {
        return true;
    }
    if (event->type == SDL_EVENT_KEY_DOWN) {
        if (!event->key.repeat && key_down_ns[key] == 0) {
            key_down_ns[key] = event->common.timestamp;
        }
    } else if (key_down_ns[key] != 0) {
        lag_missed++;
        key_down_ns[key] = 0;
    }
    return true;
}

static void MeasureLag(void) {
    static const double limits[7] = {4, 8, 12, 17, 25, 34, 50};
    const bool *kb = SDL_GetKeyboardState(NULL);
    Uint64 now = SDL_GetTicksNS();
    size_t i;
    int b;

    for (i = 0; kb != NULL && i < BOARD_ACTIONS * 2; i++) {
        SDL_Scancode key = bindings[i / 2].key[i % 2];
        if (!key) continue;
        if (kb[key] && !key_was_down[key] && key_down_ns[key] != 0 &&
            now >= key_down_ns[key]) {
            double ms = (double)(now - key_down_ns[key]) / 1e6;
            lag_count++;
            lag_sum += ms;
            if (ms > lag_max) {
                lag_max = ms;
            }
            for (b = 0; b < 7 && ms >= limits[b]; b++) {
            }
            lag_hist[b]++;
        }
        if (kb[key]) {
            key_down_ns[key] = 0;
        }
        key_was_down[key] = kb[key];
    }
}

void PortInputPrintStats(void) {
    static const char *const names[8] = {"<4",    "4-8",   "8-12", "12-17",
                                         "17-25", "25-34", "34-50", ">50"};
    int b;
    if (lag_count == 0) {
        return;
    }
    fprintf(stderr,
            "[stats] input: %ld presses read %.2f ms after the key event on "
            "average, at most %.2f ms; %ld taps released before a read\n"
            "[stats] input lag ms:",
            lag_count, lag_sum / lag_count, lag_max, lag_missed);
    for (b = 0; b < 8; b++) {
        fprintf(stderr, " %s %ld", names[b], lag_hist[b]);
    }
    fprintf(stderr, "\n");
}

static void Sample(void) {
    Inputs live;
    Inputs in;
    int i;

    vblanks++;
    if (PortRunAheadActive()) {
        return;
    }
    PortStatsVBlank();
    PortMusicVBlank();
    PortSoundVBlank();
    SDL_PumpEvents();
    if (PortControlEnabled()) {
        Store(&control_now);
        if (record != NULL) {
            Record(&control_now);
        }
        return;
    }
    ReadLive(&live);
    MeasureLag();
    if (record != NULL) {
        Record(&live);
    }
    while (script_pos < script_len && script[script_pos].frame <= vblanks) {
        script_now = script[script_pos++].in;
    }
    for (i = 0; i < IN_COUNT; i++) {
        in.b[i] = live.b[i] | script_now.b[i];
    }
    Store(&in);
}

void PortInputInit(void) {
    const char *s;
    Inputs none;

    memset(&none, 0, sizeof(none));
    Store(&none);
    SDL_InitSubSystem(SDL_INIT_GAMEPAD);
    if (!PortControlEnabled() && (s = getenv("TGM_INPUT")) != NULL && *s) {
        LoadScript(s);
    }
    if ((s = getenv("TGM_RECORD")) != NULL && *s) {
        record = fopen(s, "w");
        if (record == NULL) {
            fprintf(stderr, "[input] cannot write %s\n", s);
        } else {
            fprintf(record, "# recorded by tgmj; frames are vertical blanks\n");
        }
    }
    BindingsInit();
    SDL_AddEventWatch(WatchKeys, NULL);
    Psyz_SetVSyncCb(Sample);
}

typedef struct {
    long vblanks;
    int script_pos;
    Inputs script_now;
} PortInputState;

size_t PortInputStateSize(void) { return sizeof(PortInputState); }

void PortInputSaveState(void* dst) {
    PortInputState s;
    memset(&s, 0, sizeof(s));
    s.vblanks = vblanks;
    s.script_pos = script_pos;
    s.script_now = script_now;
    memcpy(dst, &s, sizeof(s));
}

void PortInputLoadState(const void* src) {
    PortInputState s;
    memcpy(&s, src, sizeof(s));
    vblanks = s.vblanks;
    script_pos = s.script_pos;
    script_now = s.script_now;
}
