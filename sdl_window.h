#pragma once

// Adapt SDL events to the desktop loop. Positions are in framebuffer pixels,
// while relative motion stays in mouse units at every display density.
namespace plat {
static SDL_Window *win;
static SDL_GLContext context;
static SDL_Gamepad *pad;
static bool stickDown[4];
static void (*tell)(const Event &);

[[noreturn]] static void sdlFail(const char *what) {
  fprintf(stderr, "%s: %s\n", what, SDL_GetError());
  exit(1);
}

void open(const char *title, void (*fn)(const Event &)) {
  tell = fn;
  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) sdlFail("SDL");
  if (!TTF_Init()) sdlFail("SDL_ttf");
  FontFace *test = fontOpen(F_HELV, 16);
  if (!test) {
    fprintf(stderr, "No usable font. Set GRIDLOCK_FONT_DIR to the directory containing DejaVuSans-Bold.ttf.\n");
    exit(1);
  }
  fontClose(test);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
  SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
  SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
  int w = 1280, h = 720;
  if (const SDL_DisplayMode *m = SDL_GetCurrentDisplayMode(SDL_GetPrimaryDisplay())) {
    w = std::min(1440, (int)(m->w * .92));
    h = std::min(w * 9 / 16, (int)(m->h * .9));
    w = h * 16 / 9;
  }
  win = SDL_CreateWindow(title, w, h, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
  if (!win) sdlFail("SDL window");
  SDL_SetWindowMinimumSize(win, 640, 360);
  context = SDL_GL_CreateContext(win);
  if (!context) sdlFail("OpenGL 4.1");
#ifdef _WIN32
#define X(name, type) if (!(name = (type)SDL_GL_GetProcAddress(#name))) sdlFail(#name);
  PLAT_GL(X)
#undef X
#endif
  SDL_GL_SetSwapInterval(1);
}

void closeWindow() {
  if (pad) SDL_CloseGamepad(pad);
  SDL_GL_DestroyContext(context);
  SDL_DestroyWindow(win);
  TTF_Quit();
  SDL_Quit();
}

void show() { SDL_ShowWindow(win); }
void hide() { SDL_HideWindow(win); }
void swap() { SDL_GL_SwapWindow(win); }
void size(int &w, int &h) {
  if (!SDL_GetWindowSizeInPixels(win, &w, &h)) w = h = 0;
}
float dots() { return SDL_GetWindowPixelDensity(win); }
double hertz() {
  const SDL_DisplayMode *m = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(win));
  return m ? m->refresh_rate : 60;
}
bool active() { return SDL_GetWindowFlags(win) & SDL_WINDOW_INPUT_FOCUS; }
bool seen() { return !(SDL_GetWindowFlags(win) & (SDL_WINDOW_HIDDEN | SDL_WINDOW_MINIMIZED | SDL_WINDOW_OCCLUDED)); }
bool full() { return SDL_GetWindowFlags(win) & SDL_WINDOW_FULLSCREEN; }
void toggleFull() { SDL_SetWindowFullscreen(win, !full()); }
void grab(bool on) {
  if (SDL_GetWindowRelativeMouseMode(win) != on) SDL_SetWindowRelativeMouseMode(win, on);
}
bool pointer(int &x, int &y) {
  float px, py;
  SDL_GetMouseState(&px, &py);
  x = (int)(px * dots());
  y = (int)(py * dots());
  return SDL_GetMouseFocus() == win;
}
double now() { return SDL_GetTicksNS() * 1e-9; }
void nap(double seconds) { SDL_DelayPrecise((Uint64)(seconds * 1e9)); }

void labels(char *out) {
  for (int i = 0; i < 26; i++) {
    auto key = SDL_GetKeyFromScancode((SDL_Scancode)(SDL_SCANCODE_A + i), SDL_KMOD_NONE, false);
    out[i] = key > 32 && key < 127 ? (char)toupper((int)key) : (char)('A' + i);
  }
}

// The game and IFONE both use physical Mac positions, independent of layout.
static int keyPosition(SDL_Scancode sc) {
  static constexpr int letters[] = {0, 11, 8, 2, 14, 3, 5, 4, 34, 38, 40, 37, 46, 45, 31, 35, 12, 15, 1, 17, 32, 9, 13, 7, 16, 6};
  static constexpr int digits[] = {18, 19, 20, 21, 23, 22, 26, 28, 25, 29};
  if (sc >= SDL_SCANCODE_A && sc <= SDL_SCANCODE_Z) return letters[sc - SDL_SCANCODE_A];
  if (sc >= SDL_SCANCODE_1 && sc <= SDL_SCANCODE_0) return digits[sc - SDL_SCANCODE_1];
  switch (sc) {
    case SDL_SCANCODE_MINUS: return 27;
    case SDL_SCANCODE_EQUALS: return 24;
    case SDL_SCANCODE_LEFTBRACKET: return 33;
    case SDL_SCANCODE_RIGHTBRACKET: return 30;
    case SDL_SCANCODE_BACKSLASH: return 42;
    case SDL_SCANCODE_SEMICOLON: return 41;
    case SDL_SCANCODE_APOSTROPHE: return 39;
    case SDL_SCANCODE_GRAVE: return 50;
    case SDL_SCANCODE_COMMA: return 43;
    case SDL_SCANCODE_PERIOD: return 47;
    case SDL_SCANCODE_SLASH: return 44;
    case SDL_SCANCODE_RETURN: return 36;
    case SDL_SCANCODE_KP_ENTER: return 76;
    case SDL_SCANCODE_ESCAPE: return 53;
    case SDL_SCANCODE_TAB: return 48;
    case SDL_SCANCODE_BACKSPACE: return 51;
    case SDL_SCANCODE_SPACE: return 49;
    case SDL_SCANCODE_LEFT: return 123;
    case SDL_SCANCODE_RIGHT: return 124;
    case SDL_SCANCODE_DOWN: return 125;
    case SDL_SCANCODE_UP: return 126;
    case SDL_SCANCODE_LCTRL: return SRC_CTRL;
    case SDL_SCANCODE_RCTRL: return SRC_RCTRL;
    case SDL_SCANCODE_LSHIFT: return SRC_SHIFT;
    case SDL_SCANCODE_RSHIFT: return SRC_RSHIFT;
    case SDL_SCANCODE_F2: return 120;
    case SDL_SCANCODE_F3: return 99;
    default: return -1;
  }
}

static void sticks() {
  if (!pad || !active()) return;
  auto axis = [](SDL_GamepadAxis a) { return SDL_GetGamepadAxis(pad, a) / 32768.f; };
  auto direction = [](int i, bool down) {
    if (down == stickDown[i]) return;
    stickDown[i] = down;
    tell({Do::KEY, SRC_PAD_AXIS + i, down});
  };
  for (int i = 0; i < 2; i++) {
    const float v = axis(i ? SDL_GAMEPAD_AXIS_LEFTY : SDL_GAMEPAD_AXIS_LEFTX);
    direction(2 * i, v < -.35f);
    direction(2 * i + 1, v > .35f);
  }
  if (game.mode == Game::TITLE || game.mode == Game::PAUSE) return;
  float x = axis(SDL_GAMEPAD_AXIS_RIGHTX), y = axis(SDL_GAMEPAD_AXIS_RIGHTY);
  if (fabsf(x) < .18f) x = 0;
  if (fabsf(y) < .18f) y = 0;
  if (x || y) tell({Do::TURN, 0, false, false, x * 16, y * 16});
}

void pump() {
  SDL_Event e;
  while (SDL_PollEvent(&e)) {
    switch (e.type) {
      case SDL_EVENT_QUIT:
        tell({Do::CLOSE, 0, true});
        break;
      case SDL_EVENT_KEY_DOWN: case SDL_EVENT_KEY_UP: {
        const auto sc = e.key.scancode;
        if (sc == SDL_SCANCODE_F11 || (sc == SDL_SCANCODE_RETURN && (e.key.mod & SDL_KMOD_ALT)) ||
            (sc == SDL_SCANCODE_F && (e.key.mod & SDL_KMOD_GUI))) {
          if (e.key.down && !e.key.repeat) toggleFull();
        } else {
          tell({Do::KEY, keyPosition(sc), e.key.down, e.key.repeat});
        }
        break;
      }
      case SDL_EVENT_MOUSE_MOTION:
        if (SDL_GetWindowRelativeMouseMode(win)) tell({Do::TURN, 0, false, false, e.motion.xrel, e.motion.yrel});
        else tell({Do::POINT, 0, false, false, e.motion.x * dots(), e.motion.y * dots()});
        break;
      case SDL_EVENT_MOUSE_BUTTON_DOWN: case SDL_EVENT_MOUSE_BUTTON_UP:
        if (e.button.button == SDL_BUTTON_LEFT || e.button.button == SDL_BUTTON_RIGHT)
          tell({Do::BUTTON, e.button.button == SDL_BUTTON_RIGHT, e.button.down, false, e.button.x * dots(), e.button.y * dots()});
        break;
      case SDL_EVENT_MOUSE_WHEEL:
        tell({Do::WHEEL, 0, false, false, 0, e.wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -e.wheel.y : e.wheel.y});
        break;
      case SDL_EVENT_GAMEPAD_ADDED:
        if (!pad) pad = SDL_OpenGamepad(e.gdevice.which);
        break;
      case SDL_EVENT_GAMEPAD_REMOVED:
        if (pad && SDL_GetGamepadID(pad) == e.gdevice.which) {
          SDL_CloseGamepad(pad);
          pad = nullptr;
          memset(stickDown, 0, sizeof stickDown);
          for (int i = SRC_PAD; i < SRC_N; i++) tell({Do::KEY, i, false});
        }
        break;
      case SDL_EVENT_GAMEPAD_BUTTON_DOWN: case SDL_EVENT_GAMEPAD_BUTTON_UP:
        if (pad && SDL_GetGamepadID(pad) == e.gbutton.which && active())
          tell({Do::KEY, SRC_PAD + e.gbutton.button, e.gbutton.down});
        break;
      case SDL_EVENT_WINDOW_FOCUS_LOST: case SDL_EVENT_WINDOW_MINIMIZED: case SDL_EVENT_WINDOW_HIDDEN:
        memset(stickDown, 0, sizeof stickDown);
        tell({Do::AWAY});
        break;
      case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED: case SDL_EVENT_WINDOW_DISPLAY_CHANGED:
      case SDL_EVENT_WINDOW_RESTORED: case SDL_EVENT_WINDOW_SHOWN:
        tell({Do::PLACE});
        break;
    }
  }
  sticks();
}
}  // namespace plat
