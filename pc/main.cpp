// The PC version's window: shows the launcher or the game, and passes on keys.

#include "assets.h"
#include "interface.h"
#include "phone.h"
#include "replay.h"
#include "sound_output.h"
#include "view.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <filesystem>
#include <map>
#include <stdlib.h>
#include <string.h>

static const char GAME_NAME[] = "BioShock 3D";

// The phone managed about 15 pictures a second. The game's speed depends on it, so ours does the same.
const int TURNS_PER_SECOND = 15;
const Uint64 TURN_LENGTH = SDL_NS_PER_SECOND / TURNS_PER_SECOND;
const int NOTE_TURNS = 6 * TURNS_PER_SECOND;

const int LAUNCHER_WIDTH = 640;
const int LAUNCHER_HEIGHT = 520;

// ---- Keys. Some do something else in the menus than when playing.

struct KeyMeaning {
  int code;
  int playing;
  int in_menus;
};

static const KeyMeaning keyboard[] = {
    {SDL_SCANCODE_W, PHONE_2, PHONE_UP},
    {SDL_SCANCODE_S, PHONE_8, PHONE_DOWN},
    {SDL_SCANCODE_A, PHONE_7, PHONE_LEFT},
    {SDL_SCANCODE_D, PHONE_9, PHONE_RIGHT},
    {SDL_SCANCODE_UP, PHONE_UP, PHONE_UP},
    {SDL_SCANCODE_DOWN, PHONE_DOWN, PHONE_DOWN},
    {SDL_SCANCODE_LEFT, PHONE_4, PHONE_LEFT},
    {SDL_SCANCODE_RIGHT, PHONE_6, PHONE_RIGHT},
    {SDL_SCANCODE_SPACE, PHONE_5, PHONE_SELECT},
    {SDL_SCANCODE_E, PHONE_0, PHONE_0},
    {SDL_SCANCODE_Q, PHONE_1, PHONE_1},
    {SDL_SCANCODE_F, PHONE_3, PHONE_3},
    {SDL_SCANCODE_TAB, PHONE_LEFT, PHONE_LEFT},
    {SDL_SCANCODE_R, PHONE_SOFT_LEFT, PHONE_SOFT_LEFT},
    {SDL_SCANCODE_H, PHONE_SOFT_RIGHT, PHONE_SOFT_RIGHT},
    {SDL_SCANCODE_C, PHONE_SELECT, PHONE_SELECT},
    {SDL_SCANCODE_LCTRL, PHONE_SELECT, PHONE_SELECT},
    {SDL_SCANCODE_RETURN, PHONE_SELECT, PHONE_SELECT},
    {SDL_SCANCODE_KP_ENTER, PHONE_SELECT, PHONE_SELECT},
    {SDL_SCANCODE_ESCAPE, PHONE_CLEAR, PHONE_CLEAR},
    {SDL_SCANCODE_BACKSPACE, PHONE_CLEAR, PHONE_CLEAR},
    {SDL_SCANCODE_0, PHONE_0, PHONE_0},
    {SDL_SCANCODE_1, PHONE_1, PHONE_1},
    {SDL_SCANCODE_2, PHONE_2, PHONE_2},
    {SDL_SCANCODE_3, PHONE_3, PHONE_3},
    {SDL_SCANCODE_4, PHONE_4, PHONE_4},
    {SDL_SCANCODE_5, PHONE_5, PHONE_5},
    {SDL_SCANCODE_6, PHONE_6, PHONE_6},
    {SDL_SCANCODE_7, PHONE_7, PHONE_7},
    {SDL_SCANCODE_8, PHONE_8, PHONE_8},
    {SDL_SCANCODE_9, PHONE_9, PHONE_9},
    {SDL_SCANCODE_KP_0, PHONE_0, PHONE_0},
    {SDL_SCANCODE_KP_1, PHONE_1, PHONE_1},
    {SDL_SCANCODE_KP_2, PHONE_2, PHONE_2},
    {SDL_SCANCODE_KP_3, PHONE_3, PHONE_3},
    {SDL_SCANCODE_KP_4, PHONE_4, PHONE_4},
    {SDL_SCANCODE_KP_5, PHONE_5, PHONE_5},
    {SDL_SCANCODE_KP_6, PHONE_6, PHONE_6},
    {SDL_SCANCODE_KP_7, PHONE_7, PHONE_7},
    {SDL_SCANCODE_KP_8, PHONE_8, PHONE_8},
    {SDL_SCANCODE_KP_9, PHONE_9, PHONE_9},
    {SDL_SCANCODE_KP_MULTIPLY, PHONE_STAR, PHONE_STAR},
    {SDL_SCANCODE_KP_DIVIDE, PHONE_POUND, PHONE_POUND},
};

static const KeyMeaning gamepad[] = {
    {SDL_GAMEPAD_BUTTON_DPAD_UP, PHONE_2, PHONE_UP},
    {SDL_GAMEPAD_BUTTON_DPAD_DOWN, PHONE_8, PHONE_DOWN},
    {SDL_GAMEPAD_BUTTON_DPAD_LEFT, PHONE_4, PHONE_LEFT},
    {SDL_GAMEPAD_BUTTON_DPAD_RIGHT, PHONE_6, PHONE_RIGHT},
    {SDL_GAMEPAD_BUTTON_SOUTH, PHONE_0, PHONE_SELECT},
    {SDL_GAMEPAD_BUTTON_EAST, PHONE_SELECT, PHONE_CLEAR},
    {SDL_GAMEPAD_BUTTON_WEST, PHONE_SOFT_LEFT, PHONE_SOFT_LEFT},
    {SDL_GAMEPAD_BUTTON_NORTH, PHONE_SOFT_RIGHT, PHONE_SOFT_RIGHT},
    {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, PHONE_1, PHONE_1},
    {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, PHONE_3, PHONE_3},
    {SDL_GAMEPAD_BUTTON_BACK, PHONE_LEFT, PHONE_LEFT},
    {SDL_GAMEPAD_BUTTON_START, PHONE_CLEAR, PHONE_CLEAR},
};

// Sticks and triggers count as keys when they are far enough from rest.
struct StickMeaning {
  int axis;
  int direction;
  int playing;
  int in_menus;
};

static const StickMeaning sticks[] = {
    {SDL_GAMEPAD_AXIS_LEFTY, -1, PHONE_2, PHONE_UP},       {SDL_GAMEPAD_AXIS_LEFTY, 1, PHONE_8, PHONE_DOWN},
    {SDL_GAMEPAD_AXIS_LEFTX, -1, PHONE_7, PHONE_LEFT},     {SDL_GAMEPAD_AXIS_LEFTX, 1, PHONE_9, PHONE_RIGHT},
    {SDL_GAMEPAD_AXIS_RIGHTY, -1, PHONE_UP, PHONE_UP},     {SDL_GAMEPAD_AXIS_RIGHTY, 1, PHONE_DOWN, PHONE_DOWN},
    {SDL_GAMEPAD_AXIS_RIGHTX, -1, PHONE_4, PHONE_LEFT},    {SDL_GAMEPAD_AXIS_RIGHTX, 1, PHONE_6, PHONE_RIGHT},
    {SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, 1, PHONE_5, PHONE_5}, {SDL_GAMEPAD_AXIS_LEFT_TRIGGER, 1, PHONE_5, PHONE_5},
};

const int STICK_FAR_ENOUGH = 14000;

enum KeySource { FROM_KEYBOARD = 0, FROM_MOUSE = 1000, FROM_GAMEPAD = 2000, FROM_STICK = 3000 };

// Which phone key each key of ours is holding down, so that the same one is let go.
static std::map<int, int> held_keys;

static bool IsHeldElsewhere(int source, int phone_key) {
  for (const auto &held : held_keys) {
    if (held.first != source && held.second == phone_key) {
      return true;
    }
  }
  return false;
}

static void PressKey(int source, int playing, int in_menus) {
  if (held_keys.count(source) == 0) {
    int phone_key = Phone_IsPlaying() ? playing : in_menus;
    if (!IsHeldElsewhere(source, phone_key)) {
      Phone_SetKey(phone_key, true);
    }
    held_keys[source] = phone_key;
  }
}

static void ReleaseKey(int source) {
  auto held = held_keys.find(source);
  if (held != held_keys.end()) {
    if (!IsHeldElsewhere(source, held->second)) {
      Phone_SetKey(held->second, false);
    }
    held_keys.erase(held);
  }
}

static void ReleaseAllKeys() {
  while (!held_keys.empty()) {
    ReleaseKey(held_keys.begin()->first);
  }
}

static void PassOnKey(const KeyMeaning *meanings, size_t count, int code, int source, bool is_down) {
  for (size_t i = 0; i < count; i++) {
    if (meanings[i].code == code) {
      is_down ? PressKey(source + code, meanings[i].playing, meanings[i].in_menus) : ReleaseKey(source + code);
    }
  }
}

static void PassOnEvent(const SDL_Event &event) {
  switch (event.type) {
  case SDL_EVENT_KEY_DOWN:
  case SDL_EVENT_KEY_UP:
    if (!event.key.repeat) {
      PassOnKey(keyboard, SDL_arraysize(keyboard), event.key.scancode, FROM_KEYBOARD, event.key.down);
    }
    break;
  case SDL_EVENT_MOUSE_BUTTON_DOWN:
    if (event.button.button == SDL_BUTTON_LEFT) {
      PressKey(FROM_MOUSE, PHONE_5, PHONE_SELECT);
    }
    break;
  case SDL_EVENT_MOUSE_BUTTON_UP:
    if (event.button.button == SDL_BUTTON_LEFT) {
      ReleaseKey(FROM_MOUSE);
    }
    break;
  case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
  case SDL_EVENT_GAMEPAD_BUTTON_UP:
    PassOnKey(gamepad, SDL_arraysize(gamepad), event.gbutton.button, FROM_GAMEPAD, event.gbutton.down);
    break;
  case SDL_EVENT_GAMEPAD_AXIS_MOTION:
    for (int i = 0; i < (int)SDL_arraysize(sticks); i++) {
      if (sticks[i].axis == event.gaxis.axis) {
        bool is_far = event.gaxis.value * sticks[i].direction > STICK_FAR_ENOUGH;
        is_far ? PressKey(FROM_STICK + i, sticks[i].playing, sticks[i].in_menus) : ReleaseKey(FROM_STICK + i);
      }
    }
    break;
  }
}

// ---- The window

struct Program {
  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_Texture *picture;
  std::string settings_path;
  std::string assets;
  std::string saves;
  PlayerSettings settings;
};

static Uint32 file_chosen_event;

// May be called from another thread, so the choice travels as an event.
static void SDLCALL FileChosen(void *, const char *const *list, int) {
  if (list != NULL && list[0] != NULL) {
    SDL_Event event = {};
    event.type = file_chosen_event;
    event.user.data1 = SDL_strdup(list[0]);
    SDL_PushEvent(&event);
  }
}

// Shows the launcher until the game's files are here. Returns false if the player gives up.
static bool RunLauncher(Program *program, std::string chosen) {
  static const SDL_DialogFileFilter filters[] = {{"The game (bio3d.mod)", "mod"}, {"All files", "*"}};
  std::string message;
  bool is_dragging = false;

  while (!Assets_AreHere(program->assets)) {
    SDL_Event event;
    if (SDL_WaitEventTimeout(&event, 100)) {
      do {
        Interface_ProcessEvent(&event);
        if (event.type == SDL_EVENT_QUIT) {
          return false;
        } else if (event.type == SDL_EVENT_DROP_BEGIN || event.type == SDL_EVENT_DROP_COMPLETE) {
          is_dragging = event.type == SDL_EVENT_DROP_BEGIN;
        } else if (event.type == SDL_EVENT_DROP_FILE) {
          chosen = event.drop.data;
        } else if (event.type == file_chosen_event) {
          chosen = (const char *)event.user.data1;
          SDL_free(event.user.data1);
        }
      } while (SDL_PollEvent(&event));
    }
    if (!chosen.empty()) {
      Assets_Import(chosen, program->assets, &message);
      chosen.clear();
    }
    Interface_Begin();
    if (Interface_DrawLauncher(message, is_dragging)) {
      SDL_ShowOpenFileDialog(FileChosen, NULL, program->window, filters, SDL_arraysize(filters), NULL, false);
    }
    SDL_SetRenderDrawColor(program->renderer, 0, 0, 0, 255);
    SDL_RenderClear(program->renderer);
    Interface_End(program->renderer);
    SDL_RenderPresent(program->renderer);
  }
  return true;
}

static void ApplyWindow(Program *program) {
  const PlayerSettings &settings = program->settings;
  SDL_SetWindowFullscreen(program->window, settings.is_fullscreen != 0);
  if (!settings.is_fullscreen) {
    int width;
    int height;
    SDL_GetWindowSize(program->window, &width, &height);
    if (width != settings.window_width || height != settings.window_height) {
      SDL_SetWindowSize(program->window, settings.window_width, settings.window_height);
    }
  }
}

// Makes the picture fill the window.
static void ApplyView(Program *program) {
  const PlayerSettings &settings = program->settings;
  int width;
  int height;
  if (SDL_GetRenderOutputSize(program->renderer, &width, &height) && width > 0 && height > 0) {
    Phone_SetView(settings.picture_scale, width, height, settings.field_of_view - NORMAL_FIELD_OF_VIEW);
  }
}

static void ApplySettings(Program *program) {
  const PlayerSettings &settings = program->settings;
  ApplyWindow(program);
  SoundOutput_SetMasterVolume(settings.volume);
  ApplyView(program);
}

static void UpdatePicture(Program *program) {
  PhonePicture picture = Phone_GetPicture();
  if (program->picture == NULL || program->picture->w != picture.width || program->picture->h != picture.height) {
    SDL_DestroyTexture(program->picture);
    program->picture = SDL_CreateTexture(program->renderer, SDL_PIXELFORMAT_RGB565, SDL_TEXTUREACCESS_STREAMING,
                                         picture.width, picture.height);
  }
  SDL_UpdateTexture(program->picture, NULL, picture.pixels, picture.width * 2);
}

// The picture has the window's shape, except just after a change of size. Then we cut off what's too much.
static void DrawPicture(Program *program) {
  int width;
  int height;
  SDL_GetRenderOutputSize(program->renderer, &width, &height);
  float scale = SDL_max((float)width / program->picture->w, (float)height / program->picture->h);
  SDL_FRect place;
  place.w = program->picture->w * scale;
  place.h = program->picture->h * scale;
  place.x = (width - place.w) / 2;
  place.y = (height - place.h) / 2;
  SDL_SetRenderDrawColor(program->renderer, 0, 0, 0, 255);
  SDL_RenderClear(program->renderer);
  SDL_SetTextureScaleMode(program->picture, program->settings.is_smooth ? SDL_SCALEMODE_LINEAR : SDL_SCALEMODE_NEAREST);
  SDL_RenderTexture(program->renderer, program->picture, NULL, &place);
}

static void RunGame(Program *program) {
  PlayerSettings &settings = program->settings;
  bool is_running = true;
  bool are_options_open = false;
  bool is_hidden = false;
  Uint64 turn_count = 0;
  Uint64 next_turn = SDL_GetTicksNS();

  ApplySettings(program);
  while (is_running) {
    // Sleep until the next turn, unless the player does something.
    Uint64 now = SDL_GetTicksNS();
    int wait = next_turn > now ? (int)((next_turn - now) / SDL_NS_PER_MS) : 0;
    SDL_Event event;
    bool has_event = SDL_WaitEventTimeout(&event, are_options_open ? 16 : wait);
    for (; has_event; has_event = SDL_PollEvent(&event)) {
      bool are_options_toggled = false;
      Interface_ProcessEvent(&event);
      if (event.type == SDL_EVENT_QUIT) {
        is_running = false;
      } else if (event.type == SDL_EVENT_GAMEPAD_ADDED) {
        SDL_OpenGamepad(event.gdevice.which);
      } else if (event.type == SDL_EVENT_WINDOW_FOCUS_LOST) {
        ReleaseAllKeys();
      } else if (event.type == SDL_EVENT_WINDOW_MINIMIZED || event.type == SDL_EVENT_WINDOW_RESTORED) {
        is_hidden = event.type == SDL_EVENT_WINDOW_MINIMIZED;
        SoundOutput_Pause(is_hidden || are_options_open);
      } else if (event.type == SDL_EVENT_WINDOW_RESIZED && !settings.is_fullscreen) {
        settings.window_width = event.window.data1;
        settings.window_height = event.window.data2;
      } else if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat && event.key.scancode == SDL_SCANCODE_F1) {
        are_options_toggled = true;
      } else if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat && event.key.scancode == SDL_SCANCODE_ESCAPE &&
                 are_options_open) {
        are_options_toggled = true;
      } else if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat &&
                 (event.key.scancode == SDL_SCANCODE_F11 ||
                  (event.key.scancode == SDL_SCANCODE_RETURN && (event.key.mod & SDL_KMOD_ALT) != 0))) {
        settings.is_fullscreen = !settings.is_fullscreen;
        ApplyWindow(program);
      } else if (!are_options_open) {
        PassOnEvent(event);
      }
      if (are_options_toggled) {
        are_options_open = !are_options_open;
        ReleaseAllKeys();
        SoundOutput_Pause(are_options_open);
      }
    }

    now = SDL_GetTicksNS();
    bool is_paused = are_options_open || is_hidden;
    if (is_paused) {
      next_turn = now + TURN_LENGTH;
    } else if (now >= next_turn) {
      ApplyView(program);
      is_running = Phone_Run((unsigned int)(turn_count * 1000 / TURNS_PER_SECOND)) && is_running;
      turn_count++;
      next_turn += TURN_LENGTH;
      if (next_turn + TURN_LENGTH * 4 < now) {
        next_turn = now;
      }
      UpdatePicture(program);
    } else {
      continue;
    }
    if (is_hidden) {
      SDL_Delay(50);
      continue;
    }

    DrawPicture(program);
    Interface_Begin();
    if (are_options_open) {
      OptionsAnswer answer = Interface_DrawOptions(&settings);
      if (answer == OPTIONS_CHANGED) {
        ApplySettings(program);
      } else if (answer == OPTIONS_CLOSE) {
        are_options_open = false;
        SoundOutput_Pause(false);
      } else if (answer == OPTIONS_QUIT) {
        is_running = false;
      }
    } else if (turn_count < NOTE_TURNS) {
      Interface_DrawNote("F1: options and keys", SDL_min(1.0f, (NOTE_TURNS - turn_count) / 15.0f));
    }
    Interface_End(program->renderer);
    SDL_RenderPresent(program->renderer);
  }
  ReleaseAllKeys();
  Phone_End();
  Settings_Save(program->settings_path, settings);
}

// Next to the program if we may write there, else in the player's own folder.
static std::string FindDataFolder() {
  const char *base = SDL_GetBasePath();
  std::string folder = base != NULL ? base : "";
  std::string test = folder + "write-test.tmp";
  SDL_IOStream *file = SDL_IOFromFile(test.c_str(), "w");
  if (file != NULL) {
    SDL_CloseIO(file);
    SDL_RemovePath(test.c_str());
    return folder;
  }
  char *own_folder = SDL_GetPrefPath(NULL, GAME_NAME);
  folder = own_folder != NULL ? own_folder : "";
  SDL_free(own_folder);
  return folder;
}

int main(int argument_count, char **arguments) {
  if (argument_count >= 6 && strcmp(arguments[1], "--replay") == 0) {
    int scale = argument_count > 6 ? atoi(arguments[6]) : 1;
    int width = argument_count > 8 ? atoi(arguments[7]) : SCREEN_WIDTH;
    int height = argument_count > 8 ? atoi(arguments[8]) : SCREEN_HEIGHT;
    return Replay_Run(arguments[2], arguments[3], arguments[4], arguments[5], scale, width, height);
  }

  Program program = {};
  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, GAME_NAME, SDL_GetError(), NULL);
    return 1;
  }
  SDL_InitSubSystem(SDL_INIT_AUDIO);
  file_chosen_event = SDL_RegisterEvents(1);
  std::string folder = FindDataFolder();
  program.assets = folder + "assets";
  program.saves = folder + "saves";
  program.settings_path = folder + "settings.ini";
  program.settings = Settings_Load(program.settings_path);
  SDL_CreateDirectory(program.saves.c_str());

  bool has_assets = Assets_AreHere(program.assets);
  int width = has_assets ? program.settings.window_width : LAUNCHER_WIDTH;
  int height = has_assets ? program.settings.window_height : LAUNCHER_HEIGHT;
  if (!SDL_CreateWindowAndRenderer(GAME_NAME, width, height, SDL_WINDOW_RESIZABLE, &program.window,
                                   &program.renderer)) {
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, GAME_NAME, SDL_GetError(), NULL);
    return 1;
  }
  SDL_SetWindowMinimumSize(program.window, SCREEN_WIDTH, SCREEN_HEIGHT);
  SDL_SetRenderVSync(program.renderer, 1);
  Interface_Open(program.window, program.renderer);

  int result = 0;
  // A file dropped on the program itself comes as an argument.
  if (RunLauncher(&program, argument_count > 1 ? arguments[1] : "")) {
    if (!has_assets) {
      SDL_SetWindowSize(program.window, program.settings.window_width, program.settings.window_height);
      SDL_SetWindowPosition(program.window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    }
    SoundOutput_Open();
    unsigned int seed = (unsigned int)SDL_GetPerformanceCounter();
    ApplyView(&program);
    if (Phone_LoadModule(program.assets + "/bio3d.mod") && Phone_Start(program.assets, program.saves, seed)) {
      RunGame(&program);
    } else {
      SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, GAME_NAME, "The game couldn't start.", program.window);
      result = 1;
    }
    SoundOutput_Close();
  }
  Interface_Close();
  SDL_Quit();
  return result;
}
