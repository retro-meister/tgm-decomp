/* Single-controller TCP lockstep. Commands are read between game updates. */
#ifdef _WIN32
#include <winsock2.h>
typedef SOCKET ControlSocket;
#define NO_SOCKET INVALID_SOCKET
#define CloseSocket closesocket
#else
#include <arpa/inet.h>
#include <errno.h>
#include <sys/select.h>
#include <unistd.h>
typedef int ControlSocket;
#define NO_SOCKET (-1)
#define CloseSocket close
#endif

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>

#ifdef _WIN32
// Winsock brings in Win32 names that overlap the PSY-Q declarations.
#pragma push_macro("s_addr")
#undef s_addr
#undef OpenEvent
#undef LoadImage
#define RECT PsyqRect
#endif
#include "game.h"
#ifdef _WIN32
#undef RECT
#pragma pop_macro("s_addr")
#endif
#include "port.h"

extern u8 g_piece_shapes[][4][4][4];

static ControlSocket listener = NO_SOCKET;
static ControlSocket client = NO_SOCKET;
static unsigned long long tick;
static int stepping;
static char received[512];
static int read_at, read_end;

int PortControlEnabled(void) { return listener != NO_SOCKET; }

int PortControlInit(void) {
    const char* setting = getenv("TGM_CONTROL_PORT");
    struct sockaddr_in address = {0};
    char* end;
    long port;

    if (setting == NULL || *setting == '\0') {
        return 0;
    }
    port = strtol(setting, &end, 10);
    if (*end != '\0' || port < 1 || port > 65535) {
        fprintf(stderr, "[control] TGM_CONTROL_PORT must be between 1 and 65535\n");
        return -1;
    }
#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        fprintf(stderr, "[control] Winsock startup failed\n");
        return -1;
    }
#endif
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = htons((unsigned short)port);
    listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener == NO_SOCKET || bind(listener, (const struct sockaddr*)&address,
        sizeof(address)) != 0 || listen(listener, 1) != 0) {
        if (listener != NO_SOCKET) {
            CloseSocket(listener);
            listener = NO_SOCKET;
        }
        fprintf(stderr, "[control] could not listen on 127.0.0.1:%ld\n", port);
        return -1;
    }
    fprintf(stderr, "[control] listening on 127.0.0.1:%ld\n", port);
    return 0;
}

/* Give the window a chance to close while the game is waiting on TCP. */
static int WaitReadable(ControlSocket socket_fd) {
    for (;;) {
        fd_set read_fds;
        struct timeval timeout = {0, 100000};
        int ready;

#ifndef _WIN32
        if (socket_fd >= FD_SETSIZE) {
            return 0;
        }
#endif
        FD_ZERO(&read_fds);
        FD_SET(socket_fd, &read_fds);
#ifdef _WIN32
        ready = select(0, &read_fds, NULL, NULL, &timeout);
#else
        ready = select(socket_fd + 1, &read_fds, NULL, NULL, &timeout);
        if (ready < 0 && errno == EINTR) {
            ready = 0;
        }
#endif
        if (ready != 0) {
            return ready > 0;
        }
        SDL_PumpEvents();
        if (SDL_HasEvent(SDL_EVENT_QUIT) || Psyz_QuitRequested()) {
            exit(0);
        }
    }
}

static void Disconnect(void) {
    CloseSocket(client);
    client = NO_SOCKET;
    read_at = read_end = 0;
    PortInputSetControlButtons(0);
}

static void Reply(const char* data) {
    size_t remaining = strlen(data);
    int flags = 0;
#ifdef MSG_NOSIGNAL
    flags = MSG_NOSIGNAL;
#endif
    while (remaining != 0) {
        int sent = send(client, data, (int)remaining, flags);
#ifndef _WIN32
        if (sent < 0 && errno == EINTR) {
            continue;
        }
#endif
        if (sent <= 0) {
            Disconnect();
            return;
        }
        data += sent;
        remaining -= (size_t)sent;
    }
}

/* A broken or oversized line is discarded through its newline. */
static int ReadLine(char* line, size_t capacity) {
    size_t length = 0;
    int invalid = 0;

    for (;;) {
        char c;
        if (read_at == read_end) {
            if (!WaitReadable(client)) {
                return 0;
            }
            read_end = recv(client, received, sizeof(received), 0);
            read_at = 0;
            if (read_end <= 0) {
                return 0;
            }
        }
        c = received[read_at++];
        if (c == '\n') {
            line[invalid ? 0 : length] = '\0';
            return 1;
        }
        if (c == '\0' || length + 1 >= capacity) {
            invalid = 1;
        } else if (!invalid) {
            line[length++] = c;
        }
    }
}

/* Only the small request schema below is needed. Its names are plain ASCII. */
static void SkipSpace(const char** cursor) {
    while (**cursor == ' ' || **cursor == '\t' || **cursor == '\r') {
        ++*cursor;
    }
}

static int Take(const char** cursor, char token) {
    SkipSpace(cursor);
    if (**cursor != token) {
        return 0;
    }
    ++*cursor;
    return 1;
}

static int ReadName(const char** cursor, char name[16]) {
    size_t count = 0;
    if (!Take(cursor, '"')) {
        return 0;
    }
    while (**cursor >= 'a' && **cursor <= 'z' && count < 15) {
        name[count++] = *(*cursor)++;
    }
    name[count] = '\0';
    if (**cursor != '"') {
        return 0;
    }
    ++*cursor;
    return count != 0;
}

static int ReadTick(const char** cursor, unsigned long long* value) {
    const char* start;
    SkipSpace(cursor);
    start = *cursor;
    while (**cursor >= '0' && **cursor <= '9') {
        unsigned int digit = (unsigned int)(*(*cursor)++ - '0');
        if (*value > (ULLONG_MAX - digit) / 10) {
            return 0;
        }
        *value = *value * 10 + digit;
    }
    return *cursor != start && (*start != '0' || *cursor == start + 1);
}

static int ReadButtons(const char** cursor, unsigned int* buttons) {
    if (!Take(cursor, '[')) {
        return 0;
    }
    if (Take(cursor, ']')) {
        return 1;
    }
    do {
        char name[16];
        unsigned int button;
        if (!ReadName(cursor, name)) {
            return 0;
        }
        button = PortInputControlButton(name);
        if (button == 0) {
            return 0;
        }
        *buttons |= button;
        if (Take(cursor, ']')) {
            return 1;
        }
    } while (Take(cursor, ','));
    return 0;
}

enum { BAD_COMMAND, OBSERVE, STEP };

static int Parse(const char* cursor, unsigned long long* expected, unsigned int* buttons) {
    enum { HAS_COMMAND = 1, HAS_TICK = 2, HAS_BUTTONS = 4 };
    unsigned int fields = 0;
    int command = BAD_COMMAND;

    if (!Take(&cursor, '{')) {
        return BAD_COMMAND;
    }
    do {
        char key[16];
        if (!ReadName(&cursor, key) || !Take(&cursor, ':')) {
            return BAD_COMMAND;
        }
        if (strcmp(key, "cmd") == 0 && !(fields & HAS_COMMAND)) {
            char name[16];
            if (!ReadName(&cursor, name)) {
                return BAD_COMMAND;
            }
            if (strcmp(name, "observe") == 0) {
                command = OBSERVE;
            } else if (strcmp(name, "step") == 0) {
                command = STEP;
            }
            fields |= HAS_COMMAND;
        } else if (strcmp(key, "tick") == 0 && !(fields & HAS_TICK) && ReadTick(&cursor, expected)) {
            fields |= HAS_TICK;
        } else if (strcmp(key, "buttons") == 0 && !(fields & HAS_BUTTONS) && ReadButtons(&cursor, buttons)) {
            fields |= HAS_BUTTONS;
        } else {
            return BAD_COMMAND;
        }
    } while (Take(&cursor, ','));
    if (!Take(&cursor, '}')) {
        return BAD_COMMAND;
    }
    SkipSpace(&cursor);
    if (*cursor == '\0' &&
        ((command == OBSERVE && fields == HAS_COMMAND) ||
        (command == STEP && fields == (HAS_COMMAND | HAS_TICK | HAS_BUTTONS)))) {
        return command;
    }
    return BAD_COMMAND;
}

static const char* Phase(const PlayerState* player) {
    if (g_sys.attract || player->mode < 2) {
        return "menu";
    }
    if (player->mode < 4) {
        return "ready";
    }
    if (player->phase >= 0x6E || (player->flags & 0x100000)) {
        return "finished";
    }
    switch (player->phase) {
    case 0x14: return "active";
    case 0x1E: return "locking";
    case 0x28:
    case 0x32: return "clear";
    case 0x0A:
    case 0x3C:
    case 0x64: return player->piece_count == 0 ? "ready" : "entry";
    default: return "ready";
    }
}

static char PieceName(int piece) {
    static const char names[] = "IZSJLOT";
    int kind = (piece & 15) - 2;
    return kind >= 0 && kind < 7 ? names[kind] : '\0';
}

static void ActivePiece(char result[128], const PlayerState* player, int active) {
    int kind = player->piece & 15;
    int length;
    const char* separator = "";

    strcpy(result, "null");
    if (!active || !PieceName(kind) || (player->piece & 0x400) || (player->piece & 0xF0) == 0x50) {
        return;
    }
    length = snprintf(result, 128, "{\"number\":%u,\"kind\":\"%c\",\"cells\":[",
                      (unsigned int)player->piece_count, PieceName(kind));
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            if (g_piece_shapes[kind][row][player->rot & 3][col]) {
                length += snprintf(result + length, 128 - length, "%s[%d,%d]", separator,
                                   player->x.w.hi + col - 1, 20 - player->y.w.hi + row);
                separator = ",";
            }
        }
    }
    snprintf(result + length, 128 - length, "]}");
}

static void Observe(void) {
    const PlayerState* player = &g_players[0];
    const char* phase = Phase(player);
    int in_game = strcmp(phase, "menu") != 0;
    const char* mode = "null";
    static const char* const grades[] = {
        "9", "8", "7", "6", "5", "4", "3", "2", "1",
        "S1", "S2", "S3", "S4", "S5", "S6", "S7", "S8", "S9", "GM",
    };
    const char* grade = player->grade < sizeof(grades) / sizeof(grades[0]) ? grades[player->grade] : "9";
    char board[100], active[128], next[5] = "null", response[768];
    int length = 0;

    if (in_game) {
        mode = (player->flags & 0x800000) ? "\"20g\"" : "\"normal\"";
        if ((player->flags & 1) && PieceName(player->next_piece)) {
            snprintf(next, sizeof(next), "\"%c\"", PieceName(player->next_piece));
        }
    }
    for (int row = 20; row > 0; row--) {
        unsigned int mask = 0;
        if (in_game) {
            for (int col = 1; col <= 10; col++) {
                mask |= (unsigned int)(player->field[row][col] != 0) << (col - 1);
            }
        }
        length += snprintf(board + length, sizeof(board) - length, "%s%u", row == 20 ? "" : ",", mask);
    }
    ActivePiece(active, player, strcmp(phase, "active") == 0 || strcmp(phase, "locking") == 0);
    snprintf(response, sizeof(response),
        "{\"version\":1,\"ok\":true,\"tick\":%llu,\"clock_frames\":%u,\"mode\":%s,"
        "\"phase\":\"%s\",\"board_rows\":[%s],\"active\":%s,\"next\":%s,"
        "\"level\":%u,\"score\":%u,\"grade\":\"%s\"}\n", tick,
        in_game ? (unsigned int)player->time : 0, mode, phase, board, active, next,
        in_game ? (unsigned int)player->level : 0, in_game ? (unsigned int)player->score : 0,
        in_game ? grade : "9");
    Reply(response);
}

void PortControlBeforeBlank(void) {
    if (!PortControlEnabled()) {
        return;
    }
    if (stepping) {
        stepping = 0;
        tick++;
        Observe();
    }
    for (;;) {
        char line[512];
        unsigned long long expected = 0;
        unsigned int buttons = 0;
        int command;

        if (client == NO_SOCKET) {
            if (!WaitReadable(listener)) {
                fprintf(stderr, "[control] listener failed\n");
                exit(1);
            }
            client = accept(listener, NULL, NULL);
            if (client == NO_SOCKET) {
                continue;
            }
#ifdef SO_NOSIGPIPE
            const int enabled = 1;
            setsockopt(client, SOL_SOCKET, SO_NOSIGPIPE, &enabled, sizeof(enabled));
#endif
        }
        if (!ReadLine(line, sizeof(line))) {
            Disconnect();
            continue;
        }
        command = Parse(line, &expected, &buttons);
        if (command == STEP && expected == tick) {
            PortInputSetControlButtons(buttons);
            stepping = 1;
            return;
        }
        if (command == OBSERVE) {
            Observe();
        } else {
            char response[128];
            snprintf(response, sizeof(response),
                "{\"version\":1,\"ok\":false,\"error\":\"%s\",\"tick\":%llu}\n",
                command == STEP ? "stale_tick" : "bad_request", tick);
            Reply(response);
        }
    }
}
