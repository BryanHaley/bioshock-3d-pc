#ifndef ENGINE_H
#define ENGINE_H

#include "common.h"

struct BaseEngine {
  int methods;
  int reserved_4;
  Graphics *graphics;
  Log *log;
  Timer2 *timer;
  SlotTable *resources;
  SoftwareRenderer *renderer;
  Input *input;
  int reserved_20;
  Textures *textures;
  int reserved_28;
  Sound *sound;
  int unknown_30;
  int reserved_34;
  int *unknown_38;
  int *unknown_3c;
  AnimationManager *animation_manager;
  int reserved_44[5];
  Block92 *unknown_58;
};

struct Engine {
  int methods;
  int unknown_4;
  int *files;
  Log *log;
  int *timer;
  ResourceManager *resources;
  SoftwareRenderer *renderer;
  int *input;
  Camera *camera;
  TextureManager *textures;
  int reserved_28;
  Sounds *sounds;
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

struct Object2 {
  int methods;
  int reserved_4;
  int unknown_8;
};

struct IShell {
  Block87 *unknown_0;
};

struct Log {
  int *unknown_0;
  Engine *engine;
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

struct Sounds {
  MethodOffsets2 *method_table;
  Engine *engine;
  int unknown_8;
  int reserved_c[4];
  ResourceManager *resource_manager;
};

struct Owner2 {
  int reserved_0[161];
  int unknown_284;
  int reserved_288[4];
  int can_use;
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

struct Block76 {
  Block183 *unknown_0;
};

struct Block87 {
  int reserved_0[2];
  Function callback;
  int reserved_c[8];
  Function callback_2;
};

struct Timer2 {
  int *unknown_0;
  Block76 *unknown_4;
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

extern const char StringManager_methods[];
extern const char FileManager_methods[];
extern const char InputManager_methods[];
extern const char SoundManager_methods[];
extern const char table_5[];
extern const char Engine_methods[];
extern const char Object2_methods[];
extern const char Timer_methods[];

Log *Log_Create(Log *, Engine *);
void Log_Print(Log *, char *, int);
void Log_PrintNumber(Log *, int);
void Log_PrintString(Log *, int *, int);
void Log_PrintValue(Log *, int);
Log *Log_Destroy(Log *, int);
void Engine_Create(Engine *);
int Engine_Initialise(Engine *, IShell *, IDisplay *);
SoftwareRenderer *Engine_Shutdown(BaseEngine *);
void Stub_DoNothing(void);
int Stub_ReturnZero(void);
Object2 *ActiveObject_Create(Object2 *);
int BaseEngine_Destroy(BaseEngine *, int);
void BrewHelpers_ForwardCall(int, int, int, int, int, int, int, int);
int CheckZeroKeyPress(Owner2 *);
int CompareLeadingZeros(int, int, int);
void DrawEntityNames(List *);
void EmptyStub(void);
void Profiler_EndTiming(Profiler *, int);
int RandomFixedInRange(int, int);
int ReturnZeroStub(void);
int Timer_GetTicks(Timer2 *);
void TimerSlots_Start(Slots3 *, int);

#endif
