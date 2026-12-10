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
 * Keys (as in MAME where it has a default):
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

typedef struct {
    SDL_Scancode key;
    int port;
    u8 bit;
} KeyBind;

static const KeyBind keys[] = {
    {SDL_SCANCODE_UP, IN_P1, B_UP},
    {SDL_SCANCODE_DOWN, IN_P1, B_DOWN},
    {SDL_SCANCODE_LEFT, IN_P1, B_LEFT},
    {SDL_SCANCODE_RIGHT, IN_P1, B_RIGHT},
    {SDL_SCANCODE_Z, IN_P1, B_A},
    {SDL_SCANCODE_X, IN_P1, B_B},
    {SDL_SCANCODE_C, IN_P1, B_C},
    {SDL_SCANCODE_LCTRL, IN_P1, B_A},
    {SDL_SCANCODE_LALT, IN_P1, B_B},
    {SDL_SCANCODE_SPACE, IN_P1, B_C},
    {SDL_SCANCODE_RETURN, IN_SYSTEM, 0x01},
    {SDL_SCANCODE_1, IN_SYSTEM, 0x01},
    {SDL_SCANCODE_5, IN_SYSTEM, 0x10},
    {SDL_SCANCODE_R, IN_P2, B_UP},
    {SDL_SCANCODE_F, IN_P2, B_DOWN},
    {SDL_SCANCODE_D, IN_P2, B_LEFT},
    {SDL_SCANCODE_G, IN_P2, B_RIGHT},
    {SDL_SCANCODE_A, IN_P2, B_A},
    {SDL_SCANCODE_S, IN_P2, B_B},
    {SDL_SCANCODE_Q, IN_P2, B_C},
    {SDL_SCANCODE_2, IN_SYSTEM, 0x02},
    {SDL_SCANCODE_6, IN_SYSTEM, 0x20},
    {SDL_SCANCODE_F2, IN_SERVICE, 0x01},
    {SDL_SCANCODE_9, IN_SERVICE, 0x02},
};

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

static void AddGamepad(Inputs *in, SDL_Gamepad *pad, int port, u8 start,
                       u8 coin) {
    Sint16 x = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTX);
    Sint16 y = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTY);
    u8 b = 0;

    if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_DPAD_UP) || y < -0x4000) {
        b |= B_UP;
    }
    if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_DPAD_DOWN) || y > 0x4000) {
        b |= B_DOWN;
    }
    if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_DPAD_LEFT) || x < -0x4000) {
        b |= B_LEFT;
    }
    if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_DPAD_RIGHT) || x > 0x4000) {
        b |= B_RIGHT;
    }
    if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_SOUTH)) {
        b |= B_A;
    }
    if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_EAST)) {
        b |= B_B;
    }
    if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_WEST)) {
        b |= B_C;
    }
    in->b[port] |= b;
    if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_START)) {
        in->b[IN_SYSTEM] |= start;
    }
    if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_BACK)) {
        in->b[IN_SYSTEM] |= coin;
    }
}

static void ReadLive(Inputs *in) {
    const bool *kb = SDL_GetKeyboardState(NULL);
    SDL_JoystickID *ids;
    int n = 0;
    size_t i;

    memset(in, 0, sizeof(*in));
    if (kb != NULL) {
        for (i = 0; i < sizeof(keys) / sizeof(keys[0]); i++) {
            if (kb[keys[i].key]) {
                in->b[keys[i].port] |= keys[i].bit;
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
            AddGamepad(in, pad, i == 0 ? IN_P1 : IN_P2, i == 0 ? 0x01 : 0x02,
                       i == 0 ? 0x10 : 0x20);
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
    for (i = 0; i < sizeof(keys) / sizeof(keys[0]); i++) {
        if (keys[i].key == key) {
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
    if (key >= SDL_SCANCODE_COUNT || !IsBound(key)) {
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

    for (i = 0; kb != NULL && i < sizeof(keys) / sizeof(keys[0]); i++) {
        SDL_Scancode key = keys[i].key;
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
