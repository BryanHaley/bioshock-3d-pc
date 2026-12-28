#ifndef APP_H
#define APP_H

#include "common.h"

class App {
public:
  void Close();
  int InitData();

  int reserved_0[3];
  Shell *shell;
  int reserved_10;
  IDisplay *display;
  int reserved_18[2];
  Game *game;
  GameEngine *engine;
  int reserved_28;
  int frame_time;
  Block90 *unknown_30;
  int unknown_34;
  int is_closing;
};

struct AppletOut {
  App *app_data;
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

class HandleHolder {
public:
  HandleHolder(int handle);

  int reserved_0[8];
};

class InputManager {
public:
  virtual ~InputManager() {}
  virtual int IsKeyDown(int argument1);
  virtual int ClearKey(unsigned short argument1);
  virtual int ClearAllKeys();
  virtual int KeyPressed();
  virtual int KeyReleased(int argument1, int argument2, int argument3);
#ifdef PC
  virtual int Method6(int mask);
#else
  virtual int Method6();
#endif
  virtual int Method7(int argument1, int argument2, int argument3);
  virtual int GetLastKey();
  virtual int Method9();
  virtual int IsAnyKeyDown(int argument1);

  int reserved_4[197];
};

#ifndef PC
extern const char BaseEngine_methods[];
#endif

void App_FreeData(App *);
int App_HandleEvent(App *, int, int, int);
int App_StartGame(App *);
int App_Tick(App *);
int AEEClsCreateInstance(int, int, int, AppletOut *);
int Interface_Release(ImageSource *);
int Overlay_Restart(Overlay *);
int Stream_Peek(ImageSource *, int, int, int);

#endif
