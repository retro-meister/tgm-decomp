#include "bindings.h"
#include "renderer.h"
#include <psyz/overlay_sdl3.h>
#include "layout.h"
#include <algorithm>
#include <sstream>

// Read the board directory directly, without touching the running game's
// file reader or changing its ROM bank. PortHwInit retains the bank for us.
const Uint8* tutorial = nullptr;

void BindingsLoadArt(const Uint8* fixed, const Uint8* bank, size_t bankSize) {
    tutorial = nullptr;
    if (bankSize < 0x400000) return;
    auto read32 = [](const Uint8* p) {
        Uint32 word;
        SDL_memcpy(&word, p, sizeof word);
        return SDL_Swap32LE(word);
    };
    for (int i = 0; i < 512; ++i) {
        const Uint8* entry = fixed + 0x3f8000 + i * 32;
        if (SDL_memcmp(entry, "TIM/SOUSA.TIM", sizeof("TIM/SOUSA.TIM"))) continue;
        Uint32 offset = read32(entry + 24) - 0x1f400000u;
        Uint32 length = read32(entry + 28);
        if (offset > bankSize || length > bankSize - offset || length < 544 + 256 * 192) return;
        const Uint8* tim = bank + offset;
        if (read32(tim) == 16 && read32(tim + 4) == 9 && read32(tim + 8) == 524 &&
            read32(tim + 16) == (1u << 16 | 256) && read32(tim + 540) == (192u << 16 | 128))
            tutorial = tim;
        return;
    }
}

namespace {
const Rml::byte regular[] = {
#include "Regular.inc"
};
const Rml::byte bold[] = {
#include "Bold.inc"
};
const char* tabs[] = {"PLAYER 1", "PLAYER 2", "HOTKEYS"};
const char* labels[] = {"Move up",      "Move down",  "Move left",  "Move right",   "Button A",
                        "Button B",     "Button C",   "Start",      "Insert coin",  "Test switch",
                        "Service coin", "Save state", "Load state", "Fast forward", "Fullscreen",
                        "VRAM viewer",  "Quit game",  "Controls"};

const char* details[] = {"Open the arcade test menu",       "Add a service credit",
                         "Write the current state to disk", "Restore the saved state",
                         "Toggle the frame limiter",        "Switch display mode",
                         "Show or hide video memory",       "Exit the game",
                         "Open or close this menu"};

std::string Label(int action) {
    if (action < 2 * PLAYER_ACTIONS)
        return std::string(action < PLAYER_ACTIONS ? "P1 " : "P2 ") +
               labels[action % PLAYER_ACTIONS];
    return labels[action - PLAYER_ACTIONS];
}

std::string Name(const Binding& b, int col) {
    if (col < 2) {
        if (!b.key[col]) return "";
        if (b.key[col] == SDL_SCANCODE_RETURN) return "Enter";
        return SDL_GetScancodeName(b.key[col]);
    }
    const char* name = SDL_GetGamepadStringForButton(b.pad);
    if (!name) return "";
    std::string text(name);
    if (text.find("dp") == 0) text.replace(0, 2, "D-pad ");
    text[0] = char(SDL_toupper(text[0]));
    return text;
}

struct Cell {
    int action, col;
};

struct Editor {
    Layout draft;
    int page = 0, row = 0, col = 0;
    bool capture = false, done = false, reset = false;
    Cell conflict{-1, 0};
    std::string message;
    Rml::Element* panel;

    explicit Editor(Rml::Element* p) : panel(p) {
        std::copy_n(bindings, ACTION_COUNT, draft.begin());
    }

    int First() const { return page * PLAYER_ACTIONS; }
    int Rows() const { return page == 2 ? ACTION_COUNT - First() : PLAYER_ACTIONS; }
    int Columns() const { return page == 2 ? 1 : 3; }

    void Draw() {
        std::ostringstream out;
        out << "<div class='row tabs'>";
        for (int i = 0; i < 3; ++i)
            out << "<div id='tab" << i << "' class='tab" << (page == i ? " active" : "") << "'>"
                << tabs[i] << "</div>";
        out << "</div><div class='row small'><div class='label'><span>ACTION</span></div>"
            << "<div class='column'>" << (page == 2 ? "SHORTCUT" : "PRIMARY") << "</div>";
        if (page != 2)
            out << "<div class='column'>ALTERNATE</div><div class='column'>GAMEPAD</div>";
        else
            out << "<div class='detail'>FUNCTION</div>";
        out << "</div><div class='list'>";
        for (int r = 0; r < Rows(); ++r) {
            out << "<div class='row" << (row == r ? " current" : "") << "'><div class='label'>";
            if (page != 2)
                out << "<img class='icon' src='icon" << r << "'/>";
            else
                out << "<span class='number'>0" << r + 1 << "</span>";
            out << "<span>" << labels[(page == 2 ? PLAYER_ACTIONS : 0) + r] << "</span></div>";
            for (int c = 0; c < Columns(); ++c) {
                bool focus = row == r && col == c;
                auto name = Name(draft[First() + r], c);
                out << "<div id='key" << r << c << "' class='key" << (name.empty() ? " empty" : "")
                    << (focus ? " focus" : "") << (focus && capture ? " capture" : "") << "'>";
                if (focus && conflict.action >= 0)
                    out << Rml::StringUtilities::EncodeRml(
                        Name(draft[conflict.action], conflict.col));
                else if (focus && capture)
                    out << (c == 2 ? "Press button" : "Press key");
                else
                    out << (name.empty() ? "Unbound" : Rml::StringUtilities::EncodeRml(name));
                out << "</div>";
            }
            if (page == 2) out << "<div class='detail'>" << details[r] << "</div>";
            out << "</div>";
        }
        out << "</div><div class='note" << (message.empty() ? "" : " alert") << "'>"
            << (message.empty() ? "Click or Enter to bind   /   Right-click to clear   /   Tab to "
                                  "switch   /   Esc to cancel"
                                : Rml::StringUtilities::EncodeRml(message))
            << "</div>";
        panel->SetInnerRML(out.str());
        auto* doc = panel->GetOwnerDocument();
        doc->GetElementById("save")->SetInnerRML(reset                  ? "Reset all"
                                                 : conflict.action >= 0 ? "Swap"
                                                                        : "Save changes");
        doc->GetElementById("cancel")->SetInnerRML(capture || reset ? "Back" : "Cancel");
    }

    void CancelPrompt() {
        reset = capture = false;
        conflict.action = -1;
        message.clear();
    }

    void Save() {
        if (SaveBindings(draft))
            done = true;
        else
            message = "Could not save controls.cfg. Check that the preferences folder is writable.";
    }

    void Clear() {
        auto& b = draft[First() + row];
        if (col == 2)
            b.pad = SDL_GAMEPAD_BUTTON_INVALID;
        else
            b.key[col] = SDL_SCANCODE_UNKNOWN;
        CancelPrompt();
    }

    void Assign(int value) {
        int action = First() + row;
        auto& target = draft[action];
        for (int i = 0; i < ACTION_COUNT; ++i) {
            if (col == 2) {
                if (i != action && i / PLAYER_ACTIONS == page && draft[i].pad == value)
                    conflict = {i, 2};
            } else {
                for (int j = 0; j < 2; ++j)
                    if ((i != action || j != col) && draft[i].key[j] == value) conflict = {i, j};
            }
        }
        if (conflict.action >= 0) {
            message = "Used by " + Label(conflict.action) + ". Enter to swap, Esc to cancel.";
            return;
        }
        if (col == 2)
            target.pad = SDL_GamepadButton(value);
        else
            target.key[col] = SDL_Scancode(value);
        CancelPrompt();
    }

    void Confirm() {
        if (reset)
            draft = defaults;
        else {
            auto& a = draft[First() + row];
            auto& b = draft[conflict.action];
            if (col == 2)
                std::swap(a.pad, b.pad);
            else
                std::swap(a.key[col], b.key[conflict.col]);
        }
        CancelPrompt();
    }

    void Start() {
        capture = true;
        message = col == 2 ? "Press a gamepad button. Esc cancels."
                           : "Press a key for " + Label(First() + row) + ". Esc cancels.";
    }

    void Page(int p) {
        page = p;
        row = col = 0;
    }

    void Click(const std::string& id, bool right) {
        if (id.empty() || (right && id.find("key") != 0)) return;
        if (id == "cancel" && (reset || capture)) {
            CancelPrompt();
            return;
        }
        if (id == "save" && (reset || conflict.action >= 0)) {
            Confirm();
            return;
        }
        CancelPrompt();
        if (id == "cancel")
            done = true;
        else if (id == "save")
            Save();
        else if (id == "reset") {
            reset = true;
            message = "Restore both players and all hotkeys? Enter to reset, Esc to cancel.";
        } else if (id.find("tab") == 0)
            Page(id[3] - '0');
        else if (id.find("key") == 0) {
            row = id[3] - '0';
            col = id[4] - '0';
            if (right)
                Clear();
            else
                Start();
        }
    }

    void Key(const SDL_KeyboardEvent& event) {
        SDL_Scancode k = event.scancode;
        if (k == SDL_SCANCODE_ESCAPE) {
            if (!capture && !reset) done = true;
            CancelPrompt();
        } else if (reset || conflict.action >= 0) {
            if (k == SDL_SCANCODE_RETURN) Confirm();
        } else if (capture) {
            if (col == 2) return;
            if (k && *SDL_GetScancodeName(k)) Assign(k);
        } else if (k && k == bindings[TOGGLE_CONTROLS].key[0]) {
            done = true;
        } else if (k == SDL_SCANCODE_S && (event.mod & (SDL_KMOD_CTRL | SDL_KMOD_GUI)))
            Save();
        else if (k == SDL_SCANCODE_TAB)
            Page((page + (event.mod & SDL_KMOD_SHIFT ? 2 : 1)) % 3);
        else if (k == SDL_SCANCODE_BACKSPACE || k == SDL_SCANCODE_DELETE)
            Clear();
        else if (k == SDL_SCANCODE_RETURN || k == SDL_SCANCODE_SPACE)
            Start();
        else if (k == SDL_SCANCODE_UP || k == SDL_SCANCODE_DOWN) {
            row = (row + (k == SDL_SCANCODE_UP ? -1 : 1) + Rows()) % Rows();
        } else if (k == SDL_SCANCODE_LEFT || k == SDL_SCANCODE_RIGHT)
            col = (col + (k == SDL_SCANCODE_LEFT ? -1 : 1) + Columns()) % Columns();
    }
};

// The panel scales uniformly with the game, including in fullscreen.
// RmlUi and its hit tests share a fixed coordinate system.
SDL_Rect PanelRect(SDL_Window* window) {
    int w, h;
    SDL_GetWindowSizeInPixels(window, &w, &h);
    float scale = std::min(w / 720.f, h / 660.f) * 0.94f;
    int width = std::max(1, int(720 * scale)), height = std::max(1, int(660 * scale));
    return {(w - width) / 2, (h - height) / 2, width, height};
}

void Run(SDL_Window* window, Renderer& renderer, Rml::Context* context) {
    context->SetDensityIndependentPixelRatio(renderer.panel.width / 720.f);
    auto* doc = context->LoadDocumentFromMemory(document);
    if (!doc) return;
    doc->Show();
    Editor editor(doc->GetElementById("panel"));
    editor.Draw();

    bool dirty = true;
    bool changed = false;
    while (!editor.done) {
        if (changed) {
            editor.Draw();
            changed = false;
            dirty = true;
        }
        if (dirty) {
            context->Update();
            renderer.Draw(context);
            renderer.panel.destination = PanelRect(window);
            Psyz_PresentOverlay(&renderer.panel);
            dirty = false;
        }
        SDL_Event event;
        if (!SDL_WaitEvent(&event)) break;
        // Drain the current input batch before presenting. In particular, don't
        // make clicks wait behind a separate frame for every hover transition.
        do {
            if (event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
                event.type = SDL_EVENT_QUIT;
                SDL_PushEvent(&event);
                return;
            }
            if (event.type == SDL_EVENT_GAMEPAD_ADDED || event.type == SDL_EVENT_GAMEPAD_REMOVED)
                Psyz_HandleGamepadEvent(&event);
            if (event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN &&
                event.gbutton.button < SDL_GAMEPAD_BUTTON_COUNT && editor.capture &&
                editor.col == 2 && editor.conflict.action < 0)
                editor.Assign(event.gbutton.button);
            else if (SDL_GetWindowFromEvent(&event) != window)
                continue;
            else if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.repeat) continue;
                editor.Key(event.key);
            } else if (event.type == SDL_EVENT_MOUSE_MOTION ||
                       event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                int w, h, px, py;
                SDL_GetWindowSize(window, &w, &h);
                SDL_GetWindowSizeInPixels(window, &px, &py);
                if (w <= 0 || h <= 0) continue;
                auto dest = PanelRect(window);
                bool motion = event.type == SDL_EVENT_MOUSE_MOTION;
                float x = motion ? event.motion.x : event.button.x;
                float y = motion ? event.motion.y : event.button.y;
                x = (x * px / w - dest.x) * renderer.panel.width / dest.w;
                y = (y * py / h - dest.y) * renderer.panel.height / dest.h;
                if (motion) {
                    auto* previous = context->GetHoverElement();
                    context->ProcessMouseMove(int(x), int(y), 0);
                    dirty |= previous != context->GetHoverElement();
                    continue;
                }
                // A preceding Tab or arrow may have changed the click target.
                if (changed) {
                    editor.Draw();
                    context->Update();
                    changed = false;
                    dirty = true;
                }
                auto* el = context->GetElementAtPoint({x, y});
                while (el && el->GetId().empty())
                    el = el->GetParentNode();
                if (!el || el->GetId() == "panel") continue;
                editor.Click(el->GetId(), event.button.button == SDL_BUTTON_RIGHT);
            } else {
                if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED ||
                    event.type == SDL_EVENT_WINDOW_EXPOSED ||
                    event.type == SDL_EVENT_WINDOW_RESTORED)
                    dirty = true;
                continue;
            }
            changed = true;
        } while (!editor.done && SDL_PollEvent(&event));
    }
}
} // namespace

void ShowControls(SDL_Window* window) {
    if (!window) return;
    Renderer renderer(window);
    if (renderer.Ready()) {
        Rml::SetRenderInterface(&renderer);
        if (Rml::Initialise()) {
            Rml::LoadFontFace({regular, sizeof regular}, "Lato", Rml::Style::FontStyle::Normal,
                              Rml::Style::FontWeight::Normal);
            Rml::LoadFontFace({bold, sizeof bold}, "Lato", Rml::Style::FontStyle::Normal,
                              Rml::Style::FontWeight::Bold);
            if (auto* context =
                    Rml::CreateContext("controls", {renderer.panel.width, renderer.panel.height}))
                Run(window, renderer, context);
            Rml::Shutdown();
        }
    } else
        SDL_Log("Controls renderer: %s", SDL_GetError());
    Psyz_PresentOverlay(nullptr);
}
