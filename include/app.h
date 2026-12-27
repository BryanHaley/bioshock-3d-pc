#ifndef APP_H
#define APP_H

#include "common.h"

struct App {
  int reserved_0[3];
  Shell *shell;
  int reserved_10;
  IDisplay *display;
  int reserved_18[2];
  Game *game;
  Engine *engine;
  int reserved_28[2];
  Block33 *unknown_30;
  int unknown_34;
  int is_closing;
};

struct AppletOut {
  AppData *app_data;
};

struct AppData {
  int reserved_0[3];
  Block106 *unknown_c;
  int reserved_10;
  Block105 *unknown_14;
  int reserved_18[2];
  Game *game;
  Block104 *engine;
  int reserved_28;
  int unknown_2c;
  Block90 *unknown_30;
  int unknown_34;
  int unknown_38;
};

struct Overlay {
  int reserved_0;
  Block128 *unknown_4;
  int reserved_8[5];
  Block129 *unknown_1c;
};

struct Stream {
  Block186 *unknown_0;
};

struct Block88 {
  int reserved_0[9];
  Function callback;
};

struct Block90 {
  Block187 *unknown_0;
};

struct Input {
  int *press_methods;
};

struct Block104 {
  int reserved_0[7];
  int *unknown_1c;
};

struct Block105 {
  Block192 *unknown_0;
};

struct Block106 {
  Block193 *unknown_0;
};

struct Block128 {
  Block196 *unknown_0;
};

struct Block129 {
  int reserved_0;
  unsigned char unknown_4;
};

struct Block187 {
  int reserved_0[7];
  Function callback;
};

struct Block192 {
  int reserved_0[7];
  Function callback;
  int reserved_20;
  Function callback_2;
};

struct Block193 {
  int reserved_0[11];
  Function callback;
};

struct Block196 {
  int reserved_0[9];
  Function callback;
};

struct App2 {
  int reserved_0[3];
  IShell *shell;
  int reserved_10;
  IDisplay *display;
  int reserved_18[2];
  Game *game;
  Engine *engine;
  int reserved_28;
  int frame_time;
};

struct PressMethods {
  int reserved_0[5];
  int press_offset;
  int reserved_18;
  int release_offset;
};

extern const char BaseEngine_methods[];

void App_Close(App *);
void App_FreeData(AppData *);
int App_HandleEvent(AppData *, int, int, int);
int App_InitData(AppData *);
int App_StartGame(App2 *);
int App_Tick(AppData *);
int AEEClsCreateInstance(int, int, int, AppletOut *);
int AlwaysSucceed(void);
int DefaultEventHandler_Accept(void);
void DoNothing(void);
void DoNothing2(void);
void HandleHolder_Create(int *, int);
int Interface_Release(ImageSource *);
void Object_RefreshCachedValue(Entity *);
int Overlay_Restart(Overlay *);
int Stream_Peek(ImageSource *, int, int, int);

#endif
