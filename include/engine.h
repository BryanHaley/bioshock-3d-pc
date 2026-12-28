#ifndef ENGINE_H
#define ENGINE_H

#include "common.h"
#include "menu_screens.h"

class BaseEngine {
public:
  BaseEngine();
  virtual ~BaseEngine() {}
  virtual RenderContext *Shutdown();
  virtual int Method2();
  virtual int Method3();

  int unknown_4;
  FileManager *files;
  Log *log;
  Timer *timer;
  ResourceManager *resources;
  SoftwareRenderer *renderer;
  InputManager *input;
  Camera *camera;
  TextureManager *textures;
  int reserved_28;
  SoundManager *sound;
  int unknown_30;
  int unknown_34;
  int *images;
  StringManager *strings;
  AnimationManager *animations;
  int unknown_44;
  int unknown_48;
  int unknown_4c;
};

struct Engine {
  int methods;
  int unknown_4;
  int *files;
  Log *log;
  int *timer;
  ResourceManager *resources;
  RenderContext *renderer;
  int *input;
  Camera *camera;
  TextureManager *textures;
  int reserved_28;
  SoundManager *sounds;
  int reserved_30;
  int unknown_34;
  ImageLoader *images;
  StringManager *strings;
  AnimationManager *animations;
  int unknown_44;
  int unknown_48;
  int unknown_4c;
  IShell *shell;
  IDisplay *display;
};

struct IShell {
  Block87 *unknown_0;
};

class Log {
public:
  Log(GameEngine *engine);
  ~Log();

  void Print(char *message, int flags);
  void PrintNumber(int value);
  void PrintString(int *message, int flags);
  void PrintValue(int value);

  FileManager *unknown_0;
  GameEngine *engine;
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

struct Slots3 {
  int reserved_0;
};

struct Manager {
  int reserved_0;
  int unknown_4;
  int unknown_8;
  Log *log;
  int unknown_10;
  int unknown_14;
};

struct Block87 {
  int reserved_0[2];
  Function callback;
  int reserved_c[8];
  Function callback_2;
};

struct Block92 {
  Block189 *unknown_0;
};

struct Block152 {
  int reserved_0[3];
  Log *log;
};

struct Block183 {
  int reserved_0[8];
  Function callback;
};

struct Block189 {
  int reserved_0;
  Function callback;
};

struct Profiler {
  int reserved_0;
};

struct Entry7 {
  int reserved_0[40];
  int unknown_a0;
  int unknown_a4;
  int unknown_a8;
};

class GameEngine : public BaseEngine {
public:
  GameEngine() {}
  virtual ~GameEngine();
  virtual RenderContext *Shutdown();
  virtual int Method3();

  int Initialise(IShell *shell, IDisplay *display);
  RenderContext *GetInstance();

  IShell *shell;
  IDisplay *display;
  Block92 *unknown_58;
};

class QuitConfirmScreen : public Screen {
public:
  QuitConfirmScreen();
  virtual ~QuitConfirmScreen() {}
  virtual int Update(int argument1);
  virtual int Render();

  int unknown_4;
  int unknown_8;
};

#ifndef PC
extern const char StringManager_methods[];
extern const char FileManager_methods[];
extern const char InputManager_methods[];
extern const char SoundManager_methods[];
extern const char table_5[];
extern const char Engine_methods[];
extern const char Object2_methods[];
extern const char Timer_methods[];
#endif

void BrewHelpers_ForwardCall(int, int, int, int, int, int, int, int);
int CompareLeadingZeros(int, int, int);
void Profiler_EndTiming(Profiler *, int);
int RandomFixedInRange(int, int);
void TimerSlots_Start(Slots3 *, int);

#endif
