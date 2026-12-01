/* Keyboard and gamepad bindings. See input.h. */
#include <stdio.h>
#include <string.h>
#include "input.h"
#include "hw/genesis.h"

bindings g_bind;
static int layout_migrated;
#define LAYOUT_VERSION 2                /* controls.ini [options] layout: 2 = the 1.1 default gamepad layout */

static const char *act_names[ACT_COUNT] = {
    "up", "down", "left", "right", "a", "b", "c", "start",
    "save_state", "load_state", "fullscreen", "fast_forward", "pause", "menu",
    "objective_next", "objective_prev", "rewind",
    "strafe", "minimap_toggle",
    "guns", "hydra", "hellfire", "strafe_left", "strafe_right",
};

const char *action_name(action a) { return act_names[a]; }

/* Gamepad button names in controls.ini. Positional names (south = the
 * bottom face button: A on Xbox, Cross on PlayStation, B on Nintendo). */
static const struct { const char *name; int code; } pad_names[] = {
    { "south", SDL_GAMEPAD_BUTTON_SOUTH }, { "east", SDL_GAMEPAD_BUTTON_EAST },
    { "west", SDL_GAMEPAD_BUTTON_WEST },   { "north", SDL_GAMEPAD_BUTTON_NORTH },
    { "back", SDL_GAMEPAD_BUTTON_BACK },   { "guide", SDL_GAMEPAD_BUTTON_GUIDE },
    { "start", SDL_GAMEPAD_BUTTON_START },
    { "leftstick", SDL_GAMEPAD_BUTTON_LEFT_STICK }, { "rightstick", SDL_GAMEPAD_BUTTON_RIGHT_STICK },
    { "leftshoulder", SDL_GAMEPAD_BUTTON_LEFT_SHOULDER }, { "rightshoulder", SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER },
    { "dpup", SDL_GAMEPAD_BUTTON_DPAD_UP }, { "dpdown", SDL_GAMEPAD_BUTTON_DPAD_DOWN },
    { "dpleft", SDL_GAMEPAD_BUTTON_DPAD_LEFT }, { "dpright", SDL_GAMEPAD_BUTTON_DPAD_RIGHT },
    { "misc1", SDL_GAMEPAD_BUTTON_MISC1 }, { "touchpad", SDL_GAMEPAD_BUTTON_TOUCHPAD },
    { "+leftx", PAD_AXIS(SDL_GAMEPAD_AXIS_LEFTX, 1) },   { "-leftx", PAD_AXIS(SDL_GAMEPAD_AXIS_LEFTX, 0) },
    { "+lefty", PAD_AXIS(SDL_GAMEPAD_AXIS_LEFTY, 1) },   { "-lefty", PAD_AXIS(SDL_GAMEPAD_AXIS_LEFTY, 0) },
    { "+rightx", PAD_AXIS(SDL_GAMEPAD_AXIS_RIGHTX, 1) }, { "-rightx", PAD_AXIS(SDL_GAMEPAD_AXIS_RIGHTX, 0) },
    { "+righty", PAD_AXIS(SDL_GAMEPAD_AXIS_RIGHTY, 1) }, { "-righty", PAD_AXIS(SDL_GAMEPAD_AXIS_RIGHTY, 0) },
    { "lefttrigger", PAD_AXIS(SDL_GAMEPAD_AXIS_LEFT_TRIGGER, 1) },
    { "righttrigger", PAD_AXIS(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, 1) },
};
#define N_PAD_NAMES (int)(sizeof pad_names / sizeof pad_names[0])

static const char *pad_code_name(int code)
{
    for (int i = 0; i < N_PAD_NAMES; i++) if (pad_names[i].code == code) return pad_names[i].name;
    return 0;
}

static int pad_code_from_name(const char *s)
{
    for (int i = 0; i < N_PAD_NAMES; i++) if (!SDL_strcasecmp(pad_names[i].name, s)) return pad_names[i].code;
    return PAD_NONE;
}

static void set(bindings *b, action a, SDL_Scancode k0, SDL_Scancode k1, int p0, int p1)
{
    b->key[a][0] = k0; b->key[a][1] = k1;
    b->pad[a][0] = p0; b->pad[a][1] = p1;
}

/* The default gamepad layout (1.1, Dacoda's): the left stick flies, the
 * right stick strafes, RT fires the guns, LT the Hydras, RB (and A) a
 * Hellfire; B fast-forwards and X rewinds (held), Y and D-pad down show or
 * hide the minimap, LB and D-pad left / right step the objectives. The
 * right thumb is on the stick while strafing, so the face buttons hold what
 * isn't needed in a fight. The Genesis A B C rows are left for the game's
 * own menus' sake on nothing: A taps through Hellfire, B is on LT, C on RT. */
void input_layout_default(bindings *b)
{
    for (int a = 0; a < ACT_COUNT; a++) for (int i = 0; i < MAX_BINDS; i++) b->pad[a][i] = PAD_NONE;
    b->pad[ACT_UP][0] = PAD_AXIS(SDL_GAMEPAD_AXIS_LEFTY, 0);
    b->pad[ACT_DOWN][0] = PAD_AXIS(SDL_GAMEPAD_AXIS_LEFTY, 1);
    b->pad[ACT_LEFT][0] = PAD_AXIS(SDL_GAMEPAD_AXIS_LEFTX, 0);
    b->pad[ACT_RIGHT][0] = PAD_AXIS(SDL_GAMEPAD_AXIS_LEFTX, 1);
    b->pad[ACT_START][0] = SDL_GAMEPAD_BUTTON_START;
    b->pad[ACT_MENU][0] = SDL_GAMEPAD_BUTTON_BACK;
    b->pad[ACT_GUNS][0] = PAD_AXIS(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, 1);
    b->pad[ACT_HYDRA][0] = PAD_AXIS(SDL_GAMEPAD_AXIS_LEFT_TRIGGER, 1);
    b->pad[ACT_HELLFIRE][0] = SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER;  b->pad[ACT_HELLFIRE][1] = SDL_GAMEPAD_BUTTON_SOUTH;
    b->pad[ACT_STRAFE_LEFT][0] = PAD_AXIS(SDL_GAMEPAD_AXIS_RIGHTX, 0);
    b->pad[ACT_STRAFE_RIGHT][0] = PAD_AXIS(SDL_GAMEPAD_AXIS_RIGHTX, 1);
    b->pad[ACT_FAST_FORWARD][0] = SDL_GAMEPAD_BUTTON_EAST;
    b->pad[ACT_REWIND][0] = SDL_GAMEPAD_BUTTON_WEST;
    b->pad[ACT_MM_TOGGLE][0] = SDL_GAMEPAD_BUTTON_NORTH;  b->pad[ACT_MM_TOGGLE][1] = SDL_GAMEPAD_BUTTON_DPAD_DOWN;
    b->pad[ACT_MM_PREV][0] = SDL_GAMEPAD_BUTTON_LEFT_SHOULDER;  b->pad[ACT_MM_PREV][1] = SDL_GAMEPAD_BUTTON_DPAD_LEFT;
    b->pad[ACT_MM_NEXT][0] = SDL_GAMEPAD_BUTTON_DPAD_RIGHT;
}

/* Classic (up to 1.0): the Genesis A B C on west / south / east, Y strafes,
 * RT fast-forwards, LT rewinds, the bumpers step the objectives. */
void input_layout_classic(bindings *b)
{
    for (int a = 0; a < ACT_COUNT; a++) for (int i = 0; i < MAX_BINDS; i++) b->pad[a][i] = PAD_NONE;
    b->pad[ACT_UP][0] = SDL_GAMEPAD_BUTTON_DPAD_UP;       b->pad[ACT_UP][1] = PAD_AXIS(SDL_GAMEPAD_AXIS_LEFTY, 0);
    b->pad[ACT_DOWN][0] = SDL_GAMEPAD_BUTTON_DPAD_DOWN;   b->pad[ACT_DOWN][1] = PAD_AXIS(SDL_GAMEPAD_AXIS_LEFTY, 1);
    b->pad[ACT_LEFT][0] = SDL_GAMEPAD_BUTTON_DPAD_LEFT;   b->pad[ACT_LEFT][1] = PAD_AXIS(SDL_GAMEPAD_AXIS_LEFTX, 0);
    b->pad[ACT_RIGHT][0] = SDL_GAMEPAD_BUTTON_DPAD_RIGHT; b->pad[ACT_RIGHT][1] = PAD_AXIS(SDL_GAMEPAD_AXIS_LEFTX, 1);
    /* Genesis A B C sit left to right, like west / south / east on a modern pad */
    b->pad[ACT_A][0] = SDL_GAMEPAD_BUTTON_WEST;
    b->pad[ACT_B][0] = SDL_GAMEPAD_BUTTON_SOUTH;
    b->pad[ACT_C][0] = SDL_GAMEPAD_BUTTON_EAST;
    b->pad[ACT_START][0] = SDL_GAMEPAD_BUTTON_START;
    b->pad[ACT_FAST_FORWARD][0] = PAD_AXIS(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, 1);
    b->pad[ACT_MENU][0] = SDL_GAMEPAD_BUTTON_BACK;
    b->pad[ACT_MM_NEXT][0] = SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER;
    b->pad[ACT_MM_PREV][0] = SDL_GAMEPAD_BUTTON_LEFT_SHOULDER;
    b->pad[ACT_REWIND][0] = PAD_AXIS(SDL_GAMEPAD_AXIS_LEFT_TRIGGER, 1);
    b->pad[ACT_STRAFE][0] = SDL_GAMEPAD_BUTTON_NORTH;
    b->pad[ACT_STRAFE_LEFT][0] = PAD_AXIS(SDL_GAMEPAD_AXIS_RIGHTX, 0);   /* Right Stick Strafe was on by default */
    b->pad[ACT_STRAFE_RIGHT][0] = PAD_AXIS(SDL_GAMEPAD_AXIS_RIGHTX, 1);
}

void input_defaults(bindings *b)
{
    memset(b->key, 0, sizeof b->key);
    set(b, ACT_UP,    SDL_SCANCODE_UP,    SDL_SCANCODE_W, PAD_NONE, PAD_NONE);
    set(b, ACT_DOWN,  SDL_SCANCODE_DOWN,  SDL_SCANCODE_S, PAD_NONE, PAD_NONE);
    set(b, ACT_LEFT,  SDL_SCANCODE_LEFT,  SDL_SCANCODE_A, PAD_NONE, PAD_NONE);
    set(b, ACT_RIGHT, SDL_SCANCODE_RIGHT, SDL_SCANCODE_D, PAD_NONE, PAD_NONE);
    set(b, ACT_A, SDL_SCANCODE_J, SDL_SCANCODE_Z, PAD_NONE, PAD_NONE);
    set(b, ACT_B, SDL_SCANCODE_K, SDL_SCANCODE_X, PAD_NONE, PAD_NONE);
    set(b, ACT_C, SDL_SCANCODE_L, SDL_SCANCODE_C, PAD_NONE, PAD_NONE);
    set(b, ACT_START, SDL_SCANCODE_RETURN, SDL_SCANCODE_UNKNOWN, PAD_NONE, PAD_NONE);
    set(b, ACT_SAVE_STATE, SDL_SCANCODE_F5, SDL_SCANCODE_UNKNOWN, PAD_NONE, PAD_NONE);
    set(b, ACT_LOAD_STATE, SDL_SCANCODE_F7, SDL_SCANCODE_UNKNOWN, PAD_NONE, PAD_NONE);
    set(b, ACT_FULLSCREEN, SDL_SCANCODE_F11, SDL_SCANCODE_UNKNOWN, PAD_NONE, PAD_NONE);
    set(b, ACT_FAST_FORWARD, SDL_SCANCODE_TAB, SDL_SCANCODE_UNKNOWN, PAD_NONE, PAD_NONE);
    set(b, ACT_PAUSE, SDL_SCANCODE_P, SDL_SCANCODE_PAUSE, PAD_NONE, PAD_NONE);
    set(b, ACT_MENU, SDL_SCANCODE_ESCAPE, SDL_SCANCODE_UNKNOWN, PAD_NONE, PAD_NONE);
    set(b, ACT_MM_NEXT, SDL_SCANCODE_E, SDL_SCANCODE_UNKNOWN, PAD_NONE, PAD_NONE);
    set(b, ACT_MM_PREV, SDL_SCANCODE_Q, SDL_SCANCODE_UNKNOWN, PAD_NONE, PAD_NONE);
    set(b, ACT_REWIND, SDL_SCANCODE_BACKSPACE, SDL_SCANCODE_UNKNOWN, PAD_NONE, PAD_NONE);
    set(b, ACT_STRAFE, SDL_SCANCODE_LSHIFT, SDL_SCANCODE_UNKNOWN, PAD_NONE, PAD_NONE);
    set(b, ACT_MM_TOGGLE, SDL_SCANCODE_M, SDL_SCANCODE_UNKNOWN, PAD_NONE, PAD_NONE);
    /* the new actions start without keys (J K L are the Genesis A B C) */
    input_layout_default(b);
    b->stick_deadzone = 12000;
}

int input_layout_migrated(void) { int r = layout_migrated; layout_migrated = 0; return r; }

/* ---------------- controls.ini ---------------- */
static char *trim(char *s)
{
    while (*s == ' ' || *s == '\t') s++;
    char *e = s + strlen(s);
    while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r' || e[-1] == '\n')) *--e = 0;
    return s;
}

int input_load(const char *path)
{
    input_defaults(&g_bind);
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    int seen_mm = 0, layout = 1;
    char line[512], section[32] = "";
    while (fgets(line, sizeof line, f)) {
        char *s = trim(line);
        if (!*s || *s == '#' || *s == ';') continue;
        if (*s == '[') {
            char *e = strchr(s, ']');
            if (e) { *e = 0; SDL_strlcpy(section, s + 1, sizeof section); }
            continue;
        }
        char *eq = strchr(s, '=');
        if (!eq) continue;
        *eq = 0;
        char *key = trim(s), *val = trim(eq + 1);
        if (!strcmp(section, "options")) {
            if (!strcmp(key, "stick_deadzone")) g_bind.stick_deadzone = SDL_atoi(val);
            if (!strcmp(key, "layout")) layout = SDL_atoi(val);
            continue;
        }
        int a = -1;
        for (int i = 0; i < ACT_COUNT; i++) if (!strcmp(key, act_names[i])) a = i;
        if (a < 0) continue;
        if (a == ACT_MM_NEXT || a == ACT_MM_PREV) seen_mm = 1;
        int is_kb = !strcmp(section, "keyboard"), is_pad = !strcmp(section, "gamepad");
        if (!is_kb && !is_pad) continue;
        /* a listed action replaces its defaults; an empty value unbinds it */
        for (int i = 0; i < MAX_BINDS; i++) {
            if (is_kb) g_bind.key[a][i] = SDL_SCANCODE_UNKNOWN; else g_bind.pad[a][i] = PAD_NONE;
        }
        int n = 0;
        char *save = 0;
        for (char *tok = SDL_strtok_r(val, ",", &save); tok && n < MAX_BINDS; tok = SDL_strtok_r(0, ",", &save)) {
            tok = trim(tok);
            if (!*tok) continue;
            if (is_kb) {
                SDL_Scancode sc = SDL_GetScancodeFromName(tok);
                if (sc != SDL_SCANCODE_UNKNOWN) g_bind.key[a][n++] = sc;
            } else {
                int c = pad_code_from_name(tok);
                if (c != PAD_NONE) g_bind.pad[a][n++] = c;
            }
        }
    }
    fclose(f);
    /* Files from before the minimap had LB / RB as second A / C buttons;
     * they now step through the objectives. */
    if (!seen_mm) {
        for (int a = ACT_A; a <= ACT_C; a++)
            for (int i = 0; i < MAX_BINDS; i++)
                if (g_bind.pad[a][i] == SDL_GAMEPAD_BUTTON_LEFT_SHOULDER || g_bind.pad[a][i] == SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)
                    g_bind.pad[a][i] = PAD_NONE;
    }
    /* Files from before 1.1: the gamepad moves to the new default layout once
     * (the keyboard stays); Controls > Classic Layout brings the old one back. */
    if (layout < LAYOUT_VERSION) { input_layout_default(&g_bind); layout_migrated = 1; }
    return 1;
}

int input_save(const char *path)
{
    FILE *f = fopen(path, "w");
    if (!f) return 0;
    fprintf(f, "# Desert Strike HD controls. Several bindings per action, comma separated.\n"
               "# Key names are SDL key names (Up, Return, Left Shift, F5, ...).\n"
               "# Gamepad names are positional: south/east/west/north face buttons,\n"
               "# dpup..dpright, leftshoulder, lefttrigger, +leftx/-leftx, +rightx/-rightx, start, back.\n"
               "# guns / hydra / hellfire fire the weapons (Hellfire as a short tap of A);\n"
               "# a / b / c are the raw Genesis buttons (A held strafes).\n\n");
    fprintf(f, "[keyboard]\n");
    for (int a = 0; a < ACT_COUNT; a++) {
        fprintf(f, "%s = ", act_names[a]);
        int first = 1;
        for (int i = 0; i < MAX_BINDS; i++) if (g_bind.key[a][i] != SDL_SCANCODE_UNKNOWN) {
            fprintf(f, "%s%s", first ? "" : ", ", SDL_GetScancodeName(g_bind.key[a][i]));
            first = 0;
        }
        fprintf(f, "\n");
    }
    fprintf(f, "\n[gamepad]\n");
    for (int a = 0; a < ACT_COUNT; a++) {
        fprintf(f, "%s = ", act_names[a]);
        int first = 1;
        for (int i = 0; i < MAX_BINDS; i++) if (g_bind.pad[a][i] != PAD_NONE) {
            const char *n = pad_code_name(g_bind.pad[a][i]);
            if (n) { fprintf(f, "%s%s", first ? "" : ", ", n); first = 0; }
        }
        fprintf(f, "\n");
    }
    fprintf(f, "\n[options]\nstick_deadzone = %d\nlayout = %d\n", g_bind.stick_deadzone, LAYOUT_VERSION);
    fclose(f);
    return 1;
}

/* ---------------- runtime state ---------------- */
#define MAX_PADS 8
static SDL_Gamepad *pads[MAX_PADS];
static int pressed[ACT_COUNT];

void input_init(void)
{
    int n = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&n);
    for (int i = 0; i < n && i < MAX_PADS; i++) pads[i] = SDL_OpenGamepad(ids[i]);
    SDL_free(ids);
}

static void pad_added(SDL_JoystickID id)
{
    for (int i = 0; i < MAX_PADS; i++) if (pads[i] && SDL_GetGamepadID(pads[i]) == id) return;
    for (int i = 0; i < MAX_PADS; i++) if (!pads[i]) { pads[i] = SDL_OpenGamepad(id); return; }
}

static void pad_removed(SDL_JoystickID id)
{
    for (int i = 0; i < MAX_PADS; i++)
        if (pads[i] && SDL_GetGamepadID(pads[i]) == id) { SDL_CloseGamepad(pads[i]); pads[i] = 0; }
}

static int pad_input_down(SDL_Gamepad *p, int code)
{
    if (code == PAD_NONE) return 0;
    if (code < PAD_AXIS_BASE) return SDL_GetGamepadButton(p, (SDL_GamepadButton)code);
    int axis = (code - PAD_AXIS_BASE) / 2, pos = (code - PAD_AXIS_BASE) & 1;
    int v = SDL_GetGamepadAxis(p, (SDL_GamepadAxis)axis);
    int dz = g_bind.stick_deadzone;
    if (axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) dz = 8000;
    return pos ? v > dz : v < -dz;
}

/* Keys held by the tests (--key T:+Name / -Name): pushed events don't
 * reach SDL's keyboard state. */
static bool test_keys[SDL_SCANCODE_COUNT];
void input_test_key(int scancode, int down) { if (scancode > 0 && scancode < SDL_SCANCODE_COUNT) test_keys[scancode] = down != 0; }

int input_held(action a)
{
    const bool *ks = SDL_GetKeyboardState(0);
    for (int i = 0; i < MAX_BINDS; i++) {
        SDL_Scancode k = g_bind.key[a][i];
        if (k != SDL_SCANCODE_UNKNOWN && (ks[k] || test_keys[k])) return 1;
    }
    for (int p = 0; p < MAX_PADS; p++) {
        if (!pads[p]) continue;
        for (int i = 0; i < MAX_BINDS; i++) if (pad_input_down(pads[p], g_bind.pad[a][i])) return 1;
    }
    return 0;
}

static int cap_active, cap_pad, cap_result, cap_code;
static uint64_t cap_start;

void input_capture_start(int pad)
{
    cap_active = 1; cap_pad = pad; cap_result = 0; cap_code = 0;
    cap_start = SDL_GetTicksNS();
}

int input_capturing(void) { return cap_active; }

int input_capture_poll(int *code)
{
    if (cap_active && cap_pad && SDL_GetTicksNS() - cap_start > 6000000000ull) { cap_active = 0; cap_result = -1; }
    if (cap_active || !cap_result) return 0;
    int r = cap_result;
    *code = cap_code;
    cap_result = 0;
    return r;
}

static void capture_event(const SDL_Event *e)
{
    uint64_t dt = SDL_GetTicksNS() - cap_start;
    if (dt < 150000000ull) return;                     /* ignore the press that started it */
    if (e->type == SDL_EVENT_KEY_DOWN && !e->key.repeat) {
        SDL_Scancode k = e->key.scancode;
        if (k == SDL_SCANCODE_ESCAPE) { cap_result = -1; cap_active = 0; return; }
        if (k == SDL_SCANCODE_DELETE || k == SDL_SCANCODE_BACKSPACE) { cap_result = 2; cap_active = 0; return; }
        if (!cap_pad) { cap_code = k; cap_result = 1; cap_active = 0; }
        return;
    }
    if (!cap_pad) return;
    if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        cap_code = e->gbutton.button; cap_result = 1; cap_active = 0;
    } else if (e->type == SDL_EVENT_GAMEPAD_AXIS_MOTION) {
        int v = e->gaxis.value;
        if (v > 24000 || v < -24000) {
            int trig = e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || e->gaxis.axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER;
            cap_code = PAD_AXIS(e->gaxis.axis, trig ? 1 : v > 0);
            cap_result = 1; cap_active = 0;
        }
    }
}

void input_event(const SDL_Event *e)
{
    if (cap_active) {
        if (e->type == SDL_EVENT_GAMEPAD_ADDED) pad_added(e->gdevice.which);
        else if (e->type == SDL_EVENT_GAMEPAD_REMOVED) pad_removed(e->gdevice.which);
        else capture_event(e);
        return;
    }
    switch (e->type) {
    case SDL_EVENT_GAMEPAD_ADDED: pad_added(e->gdevice.which); break;
    case SDL_EVENT_GAMEPAD_REMOVED: pad_removed(e->gdevice.which); break;
    case SDL_EVENT_KEY_DOWN:
        if (e->key.repeat) break;
        for (int a = ACT_PAD_COUNT; a < ACT_COUNT; a++)
            for (int i = 0; i < MAX_BINDS; i++)
                if (g_bind.key[a][i] == e->key.scancode) pressed[a] = 1;
        break;
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        for (int a = ACT_PAD_COUNT; a < ACT_COUNT; a++)
            for (int i = 0; i < MAX_BINDS; i++)
                if (g_bind.pad[a][i] == e->gbutton.button) pressed[a] = 1;
        break;
    default: break;
    }
}

int input_pressed(action a)
{
    /* stick directions and triggers have no press event: their edges are
     * found here (the host asks once a frame) */
    static int axis_was[ACT_COUNT];
    int axis_now = 0;
    for (int p = 0; p < MAX_PADS; p++)
        if (pads[p]) for (int i = 0; i < MAX_BINDS; i++)
            if (g_bind.pad[a][i] >= PAD_AXIS_BASE && pad_input_down(pads[p], g_bind.pad[a][i])) axis_now = 1;
    if (axis_now && !axis_was[a]) pressed[a] = 1;
    axis_was[a] = axis_now;
    int r = pressed[a];
    pressed[a] = 0;
    return r;
}

void input_clear_pressed(void) { memset(pressed, 0, sizeof pressed); }

int input_pad_connected(void)
{
    for (int i = 0; i < MAX_PADS; i++) if (pads[i]) return 1;
    return 0;
}

static SDL_GamepadType pad_type(void)
{
    for (int i = 0; i < MAX_PADS; i++) if (pads[i]) return SDL_GetGamepadType(pads[i]);
    return SDL_GAMEPAD_TYPE_XBOXONE;
}

static int is_ps(SDL_GamepadType t)
{
    return t == SDL_GAMEPAD_TYPE_PS3 || t == SDL_GAMEPAD_TYPE_PS4 || t == SDL_GAMEPAD_TYPE_PS5;
}

static int is_nin(SDL_GamepadType t)
{
    return t == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO || t == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR ||
           t == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT || t == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT;
}

const char *input_key_name(SDL_Scancode k)
{
    const char *n = SDL_GetScancodeName(k);
    return n && *n ? n : "?";
}

const char *input_pad_name(int code)
{
    SDL_GamepadType t = pad_type();
    int ps = is_ps(t), nin = is_nin(t);
    switch (code) {
    case SDL_GAMEPAD_BUTTON_SOUTH: return ps ? "Cross" : nin ? "B" : "A";
    case SDL_GAMEPAD_BUTTON_EAST:  return ps ? "Circle" : nin ? "A" : "B";
    case SDL_GAMEPAD_BUTTON_WEST:  return ps ? "Square" : nin ? "Y" : "X";
    case SDL_GAMEPAD_BUTTON_NORTH: return ps ? "Triangle" : nin ? "X" : "Y";
    case SDL_GAMEPAD_BUTTON_BACK:  return ps ? "Share" : nin ? "Minus" : "View";
    case SDL_GAMEPAD_BUTTON_START: return ps ? "Options" : nin ? "Plus" : "Menu";
    case SDL_GAMEPAD_BUTTON_GUIDE: return "Guide";
    case SDL_GAMEPAD_BUTTON_LEFT_STICK: return ps ? "L3" : "LS click";
    case SDL_GAMEPAD_BUTTON_RIGHT_STICK: return ps ? "R3" : "RS click";
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return ps ? "L1" : nin ? "L" : "LB";
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return ps ? "R1" : nin ? "R" : "RB";
    case SDL_GAMEPAD_BUTTON_DPAD_UP: return "D-pad Up";
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return "D-pad Down";
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return "D-pad Left";
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return "D-pad Right";
    case SDL_GAMEPAD_BUTTON_TOUCHPAD: return "Touchpad";
    case SDL_GAMEPAD_BUTTON_MISC1: return "Capture";
    case PAD_AXIS(SDL_GAMEPAD_AXIS_LEFTX, 0): return "L-stick Left";
    case PAD_AXIS(SDL_GAMEPAD_AXIS_LEFTX, 1): return "L-stick Right";
    case PAD_AXIS(SDL_GAMEPAD_AXIS_LEFTY, 0): return "L-stick Up";
    case PAD_AXIS(SDL_GAMEPAD_AXIS_LEFTY, 1): return "L-stick Down";
    case PAD_AXIS(SDL_GAMEPAD_AXIS_RIGHTX, 0): return "R-stick Left";
    case PAD_AXIS(SDL_GAMEPAD_AXIS_RIGHTX, 1): return "R-stick Right";
    case PAD_AXIS(SDL_GAMEPAD_AXIS_RIGHTY, 0): return "R-stick Up";
    case PAD_AXIS(SDL_GAMEPAD_AXIS_RIGHTY, 1): return "R-stick Down";
    case PAD_AXIS(SDL_GAMEPAD_AXIS_LEFT_TRIGGER, 1): return ps ? "L2" : nin ? "ZL" : "LT";
    case PAD_AXIS(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, 1): return ps ? "R2" : nin ? "ZR" : "RT";
    }
    return "?";
}

const char *input_pad_confirm_label(void) { return input_pad_name(SDL_GAMEPAD_BUTTON_SOUTH); }
const char *input_pad_back_label(void) { return input_pad_name(SDL_GAMEPAD_BUTTON_EAST); }

unsigned input_pad_state(void)
{
    static const unsigned bits[ACT_PAD_COUNT] = { GB_UP, GB_DOWN, GB_LEFT, GB_RIGHT, GB_A, GB_B, GB_C, GB_START };
    unsigned s = 0;
    for (int a = 0; a < ACT_PAD_COUNT; a++) if (input_held((action)a)) s |= bits[a];
    /* The weapons by name: guns = C, Hydra = B, held as long as the input is. */
    if (input_held(ACT_GUNS)) s |= GB_C;
    if (input_held(ACT_HYDRA)) s |= GB_B;
    /* Strafe: all three games strafe while A is held (Urban: its strafe
     * button, A by default), and a tap of A (released within 15 frames)
     * fires a Hellfire on the release. The strafe button holds A for at
     * least 16 frames, so it never fires. A Hellfire (the Hellfire action, or
     * the raw A button while strafing) is a tap: while strafing, A is let go
     * for a frame, held for 3 (the release fires), let go for a frame, then
     * held again, so the strafe carries on (issue #9); otherwise A is held for
     * 3 frames from the press, however long the button is held. */
    static uint64_t strafe_from, tap_at;
    static int strafing, tapping, a_was, hf_was, solo;
    int a_now = input_held(ACT_A), hf_now = input_held(ACT_HELLFIRE);
    /* strafe left / right (the right stick by default): A with that direction */
    int rdir = input_held(ACT_STRAFE_RIGHT) ? 1 : input_held(ACT_STRAFE_LEFT) ? -1 : 0;
    if (rdir) { s &= ~(unsigned)(GB_LEFT | GB_RIGHT); s |= rdir > 0 ? GB_RIGHT : GB_LEFT; }
    int hf_press = hf_now && !hf_was;
    if (input_held(ACT_STRAFE) || rdir) {
        if (!strafing) { strafing = 1; strafe_from = g_frame; tapping = 0; }
        solo = 0;
        if (((a_now && !a_was) || hf_press) && !tapping) { tapping = 1; tap_at = g_frame; }
        if (tapping) {
            uint64_t t = g_frame - tap_at;
            if (t == 0 || t == 4) s &= ~(unsigned)GB_A;           /* let go: no fire after a long hold */
            else if (t < 4) s |= GB_A;                            /* the tap */
            else { tapping = 0; strafe_from = g_frame; s |= GB_A; } /* hold again */
        } else s |= GB_A;
    } else if (strafing) {                                       /* the strafe just ended */
        if (hf_press && !tapping) { tapping = 1; tap_at = g_frame; }
        if (tapping) {                                            /* a Hellfire right after: let go, tap, done */
            uint64_t t = g_frame - tap_at;
            if (t == 0 || t >= 4) s &= ~(unsigned)GB_A;
            else s |= GB_A;
            if (t >= 4) { tapping = 0; strafing = 0; }
        } else if (g_frame - strafe_from < 16) s |= GB_A;
        else strafing = 0;
    }
    if (!strafing) {                                              /* a Hellfire on its own */
        if (hf_press && !solo) { solo = 1; tap_at = g_frame; }
        if (solo) {
            uint64_t t = g_frame - tap_at;
            if (t < 3) s |= GB_A;
            else if (t == 3) s &= ~(unsigned)GB_A;                /* the release fires */
            else solo = 0;
        }
    }
    hf_was = hf_now;
    a_was = a_now;
    /* a pad cannot press opposite directions at once */
    if ((s & (GB_UP | GB_DOWN)) == (GB_UP | GB_DOWN)) s &= ~(unsigned)(GB_UP | GB_DOWN);
    if ((s & (GB_LEFT | GB_RIGHT)) == (GB_LEFT | GB_RIGHT)) s &= ~(unsigned)(GB_LEFT | GB_RIGHT);
    return s;
}

void input_rumble(float lo, float hi, int ms)
{
    if (lo < 0) lo = 0;
    if (lo > 1) lo = 1;
    if (hi < 0) hi = 0;
    if (hi > 1) hi = 1;
    for (int i = 0; i < MAX_PADS; i++)
        if (pads[i]) SDL_RumbleGamepad(pads[i], (Uint16)(lo * 65535), (Uint16)(hi * 65535), (Uint32)ms);
}
