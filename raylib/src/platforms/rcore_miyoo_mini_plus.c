/**********************************************************************************************
 *
 * rcore_miyoo_mini_plus - GLES Hardware Backend (Usando API SDL_JOYSTICK)
 *
 * PLATFORM: MIYOO MINI PLUS: SDL (OpenGL ES 2.0)
 *
 **********************************************************************************************/

#include "SDL2/SDL.h"
#include <stdint.h>
#include <string.h>

//----------------------------------------------------------------------------------
// Types and Structures Definition
//----------------------------------------------------------------------------------
typedef struct {
  SDL_Window *window;
  SDL_GLContext context;
  SDL_Joystick *joystick;
} PlatformData;

//----------------------------------------------------------------------------------
// Global Variables Definition
//----------------------------------------------------------------------------------
extern CoreData CORE;
static PlatformData platform = {0};

//----------------------------------------------------------------------------------
// Module Internal Functions Declaration
//----------------------------------------------------------------------------------
int InitPlatform(void);
void ClosePlatform(void);

//----------------------------------------------------------------------------------
// Module Functions Definition: Window and Graphics Device
//----------------------------------------------------------------------------------
bool WindowShouldClose(void) { return CORE.Window.shouldClose; }
void SwapScreenBuffer(void) { SDL_GL_SwapWindow(platform.window); }

//----------------------------------------------------------------------------------
// Module Functions Definition: Inputs
//----------------------------------------------------------------------------------
static KeyboardKey ConvertScancodeToKey(SDL_Scancode sdlScancode) {
  switch (sdlScancode) {
  // D-Pad
  case SDL_SCANCODE_UP:
    return KEY_UP;
  case SDL_SCANCODE_DOWN:
    return KEY_DOWN;
  case SDL_SCANCODE_LEFT:
    return KEY_LEFT;
  case SDL_SCANCODE_RIGHT:
    return KEY_RIGHT;
  // Action Buttons (A, B, X, Y)
  case SDL_SCANCODE_SPACE:
    return KEY_SPACE; // A
  case SDL_SCANCODE_LCTRL:
    return KEY_LEFT_CONTROL; // B
  case SDL_SCANCODE_LSHIFT:
    return KEY_LEFT_SHIFT; // X
  case SDL_SCANCODE_LALT:
    return KEY_LEFT_ALT; // Y
  // Shoulder Buttons (L1, R1, L2, R2)
  case SDL_SCANCODE_E:
    return KEY_E; // L1
  case SDL_SCANCODE_T:
    return KEY_T; // R1
  case SDL_SCANCODE_TAB:
    return KEY_TAB; // L2
  case SDL_SCANCODE_BACKSPACE:
    return KEY_BACKSPACE; // R2
  // Menu Buttons
  case SDL_SCANCODE_RCTRL:
    return KEY_RIGHT_CONTROL; // Select
  case SDL_SCANCODE_RETURN:
    return KEY_ENTER; // Start
  case SDL_SCANCODE_ESCAPE:
    return KEY_ESCAPE; // Menu
  // Default
  default:
    return KEY_NULL;
  }
}

void PollInputEvents(void) {
  for (int i = 0; i < MAX_KEYBOARD_KEYS; i++) {
    CORE.Input.Keyboard.previousKeyState[i] =
        CORE.Input.Keyboard.currentKeyState[i];
  }
  SDL_Event event = {0};
  while (SDL_PollEvent(&event) != 0) {
    switch (event.type) {
    case SDL_QUIT:
      CORE.Window.shouldClose = true;
      break;
    case SDL_KEYDOWN: {
      KeyboardKey key = ConvertScancodeToKey(event.key.keysym.scancode);
      if (key != KEY_NULL && key < MAX_KEYBOARD_KEYS) {
        CORE.Input.Keyboard.currentKeyState[key] = 1;
      }
    } break;
    case SDL_KEYUP: {
      KeyboardKey key = ConvertScancodeToKey(event.key.keysym.scancode);
      if (key != KEY_NULL && key < MAX_KEYBOARD_KEYS) {
        CORE.Input.Keyboard.currentKeyState[key] = 0;
      }
    } break;
    default:
      break;
    }
  }
}

//----------------------------------------------------------------------------------
// Module Internal Functions Definition
//----------------------------------------------------------------------------------

int InitPlatform(void) {
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_EVENTS) < 0) {
    TRACELOG(LOG_FATAL, "PLATFORM: Failed to initialize SDL: %s",
             SDL_GetError());
    return -1;
  }
  const int width = 640;
  const int height = 480;
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
  SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 0);
  platform.window = SDL_CreateWindow(CORE.Window.title, 0, 0, width, height,
                                     SDL_WINDOW_OPENGL);
  if (platform.window == NULL) {
    TRACELOG(LOG_FATAL, "PLATFORM: Failed to create SDL window: %s",
             SDL_GetError());
    SDL_Quit();
    return -1;
  }
  platform.context = SDL_GL_CreateContext(platform.window);
  if (platform.context == NULL) {
    TRACELOG(LOG_FATAL, "PLATFORM: Failed to create GLES context: %s",
             SDL_GetError());
    SDL_DestroyWindow(platform.window);
    SDL_Quit();
    return -1;
  }
  glViewport(0, 0, width, height);
  CORE.Time.previous = GetTime();
  TRACELOG(LOG_INFO, "PLATFORM: MIYOO Initialized successfully");
  return 0;
}

void ClosePlatform(void) {
  if (platform.joystick)
    SDL_JoystickClose(platform.joystick);
  if (platform.context)
    SDL_GL_DeleteContext(platform.context);
  if (platform.window)
    SDL_DestroyWindow(platform.window);
  SDL_Quit();
}

double GetTime(void) {
  unsigned int ms = SDL_GetTicks();
  double time = (double)ms / 1000;
  return time;
}

void ToggleFullscreen(void) {}
void ToggleBorderlessWindowed(void) {}
void MaximizeWindow(void) {}
void MinimizeWindow(void) {}
void RestoreWindow(void) {}
void SetWindowState(unsigned int flags) {}
void ClearWindowState(unsigned int flags) {}
void SetWindowIcon(Image image) {}
void SetWindowIcons(Image *images, int count) {}
void SetWindowTitle(const char *title) {
  if (platform.window)
    SDL_SetWindowTitle(platform.window, title);
}
void SetWindowPosition(int x, int y) {}
void SetWindowMonitor(int monitor) {}
void SetWindowMinSize(int width, int height) {}
void SetWindowMaxSize(int width, int height) {}
void SetWindowSize(int width, int height) {}
void SetWindowOpacity(float opacity) {}
void SetWindowFocused(void) {}
void *GetWindowHandle(void) { return (void *)platform.window; }
int GetMonitorCount(void) { return 1; }
int GetCurrentMonitor(void) { return 0; }
Vector2 GetMonitorPosition(int monitor) { return (Vector2){0.0f, 0.0f}; }
int GetMonitorWidth(int monitor) { return CORE.Window.display.width; }
int GetMonitorHeight(int monitor) { return CORE.Window.display.height; }
int GetMonitorPhysicalWidth(int monitor) { return 0; }
int GetMonitorPhysicalHeight(int monitor) { return 0; }
int GetMonitorRefreshRate(int monitor) { return 60; }
const char *GetMonitorName(int monitor) { return "Default"; }
Vector2 GetWindowPosition(void) { return (Vector2){0.0f, 0.0f}; }
Vector2 GetWindowScaleDPI(void) { return (Vector2){1.0f, 1.0f}; }
void SetClipboardText(const char *text) {}
const char *GetClipboardText(void) { return NULL; }
void ShowCursor(void) {}
void HideCursor(void) {}
void EnableCursor(void) {}
void DisableCursor(void) {}
void OpenURL(const char *url) {}
int SetGamepadMappings(const char *mappings) { return 0; }
void SetMousePosition(int x, int y) {}
void SetMouseCursor(int cursor) {}
const char *GetKeyName(int key) { return NULL; }
