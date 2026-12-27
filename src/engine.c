// The engine's start-up, timing, logging and random numbers.

#include "bioshock.h"

Log *Log_Create(Log *log, Engine *engine) {
  if (log == NULL) {
    log = (Log *)operator_new(20);
    if (log == NULL) {
      return log;
    }
  }
  log->engine = engine;
  log->unknown_0 = engine->files;
  log->unknown_c = 0;
  log->unknown_10 = 0;
  log->unknown_8 = 0;
  return log;
}

void Log_Print(Log *log, char *message, int flags) {}

void Log_PrintNumber(Log *log, int value) {}

void Log_PrintString(Log *log, int *message, int flags) {
  int copy;
  int old_text;

  copy = 0;
  String_CreateFromPrefix((PrefixString *)&copy, message, 0);
  old_text = copy;
  FREE(old_text);
}

void Log_PrintValue(Log *log, int value) {}

Log *Log_Destroy(Log *log, int free_memory) {
  log->unknown_0 = NULL;
  log->unknown_c = 0;
  log->unknown_8 = 0;
  log->unknown_10 = 0;
  if (free_memory == 0) {
    return log;
  }
  return (Log *)operator_delete((int)log);
}

void Engine_Create(Engine *engine) {
  if (engine == NULL) {
    engine = (Engine *)operator_new(80);
  }
  if (engine != NULL) {
    engine->methods = (int)Engine_methods;
    engine->camera = NULL;
    engine->files = NULL;
    engine->log = NULL;
    engine->timer = NULL;
    engine->resources = NULL;
    engine->renderer = NULL;
    engine->unknown_44 = 0;
    engine->unknown_34 = 0;
    engine->textures = NULL;
    engine->input = NULL;
    engine->unknown_4 = 0;
    engine->images = NULL;
    engine->strings = NULL;
    engine->animations = NULL;
  }
}

int Engine_Initialise(Engine *engine, IShell *shell, IDisplay *display) {
  int *clock;
  Log *log;
  int *timer;
  TextureManager *textures;
  int *input;
  Sounds *sounds;
  int channel;
  ImageLoader *images;
  StringManager *strings;
  AnimationManager *animations;
  IShell *shell_copy;
  int *input_copy;

  engine->shell = shell;
  engine->display = display;
  shell_copy = shell;
  shell_copy->unknown_0->callback(shell_copy, 0x1001002, (int)engine + 88);
  clock = (int *)operator_new(8);
  if (clock != NULL) {
    *clock = (int)FileManager_methods;
    engine->shell->unknown_0->callback(engine->shell, 0x1001003, &clock[1]);
  }
  engine->files = clock;
  log = Log_Create(NULL, engine);
  engine->log = log;
  Log_PrintValue(log, engine->unknown_44);
  Log_PrintNumber(engine->log, engine->unknown_48);
  Log_Print(engine->log, "> Initalising Timer...\n", 0);
  timer = (int *)operator_new(12);
  if (timer != NULL) {
    *timer = (int)Timer_methods;
  }
  engine->timer = timer;
  Log_Print(engine->log, "> Initalising Renderer...\n", 0);
  engine->renderer = (SoftwareRenderer *)Graphics_GetInstance(engine)->renderer;
  Log_Print(engine->log, "> Initalising Renderer...\n", 0);
  if (engine->renderer == NULL || VCALL(engine->renderer, RENDERER_INITIALISE)(engine->renderer) == 0) {
    Log_Print(engine->log, "> ERROR: Failed to Initialise Renderer!\n", 0);
    return 0;
  }
  Log_Print(engine->log, "> Initalised Renderer...\n", 0);
  Log_Print(engine->log, "> Initalising Resource Manager...\n", 0);
  engine->resources = ResourceManager_Create(NULL, engine);
  Log_Print(engine->log, "> Initalising Texture Manager...\n", 0);
  textures = (TextureManager *)operator_new(32);
  if (textures != NULL) {
    textures->engine = (int)engine;
    textures->textures.unknown_0 = (Block152 *)TextureManager_methods;
    textures->textures.list.items.items = 0;
    textures->textures.list.items.count = 16;
    textures->textures.list.methods = (int)MALLOC(0);
    textures->textures.list.items.methods = 0;
    textures->total_bytes = 0;
  }
  engine->textures = textures;
  Log_Print(engine->log, "> Initalising Input Manager...\n", 0);
  input = (int *)operator_new(792);
  if (input != NULL) {
    *input = (int)InputManager_methods;
  }
  engine->input = input;
  input_copy = input;
  VCALL(input_copy, INPUT_KEY_PRESSED)(input_copy);
  Log_Print(engine->log, "> Initalising Sound Manager...\n", 0);
  sounds = (Sounds *)operator_new(32);
  if (sounds != NULL) {
    sounds->method_table = (MethodOffsets2 *)SoundManager_methods;
    sounds->engine = engine;
    sounds->unknown_8 = 0;
    engine->shell->unknown_0->callback(engine->shell, 0x100550d, &sounds->unknown_8);
    channel = 0;
    do {
      *(int *)((int)sounds + channel * 4 + 12) = 0;
      channel++;
    } while (channel < 4);
    sounds->resource_manager = engine->resources;
  }
  engine->sounds = sounds;
  Log_Print(engine->log, "> Initalising UI Manager...\n", 0);
  Log_Print(engine->log, "> Initalising 2D image ...\n", 0);
  images = (ImageLoader *)operator_new(8);
  if (images != NULL) {
    images->methods = (int)table_5;
    images->engine = engine;
  }
  engine->images = images;
  Log_Print(engine->log, "> Initalising Stringmanager ...\n", 0);
  strings = (StringManager *)operator_new(2040);
  if (strings != NULL) {
    strings->methods = (int)StringManager_methods;
    strings->unknown_8 = (int)Array5_methods;
    strings->unknown_14 = 0;
    strings->unknown_18 = 16;
    strings->result = MALLOC(0);
    strings->count = 0;
    strings->engine = engine;
  }
  engine->strings = strings;
  Log_Print(engine->log, "> Initalising Animation Manager ...\n", 0);
  animations = (AnimationManager *)operator_new(24);
  if (animations != NULL) {
    animations->animations.methods = (int)AnimationManager_methods;
    animations->animations.capacity = 0;
    animations->animations.growth = 16;
    animations->animations.items = (int)MALLOC(0);
    animations->animations.count = 0;
    animations->engine = (int)engine;
  }
  engine->animations = animations;
  Log_Print(engine->log, "> Engine Initialised!\n", 0);
  return 1;
}

SoftwareRenderer *Engine_Shutdown(BaseEngine *engine) {
  int *renderer_table;
  int renderer_offset;
  int *timer_table;
  int timer_offset;
  int *input_table;
  int input_offset;
  int *sound_table;
  int sound_offset;
  Graphics *graphics;
  int *graphics_table;
  int graphics_offset;

  Log_Print(engine->log, "\n> Shutting down engine...\n", 0);
  if (engine->renderer != NULL) {
    Log_Print(engine->log, "\t> Purging renderer...\n", 0);
    VCALL(engine->renderer, RENDERER_SHUTDOWN)(engine->renderer);
    if (engine->renderer != NULL) {
      renderer_table = (int *)engine->renderer->renderer;
      renderer_offset = *renderer_table;
      ((Function)(renderer_offset + (int)renderer_table))(engine->renderer, 1);
    }
    engine->renderer = NULL;
  }
  if (engine->textures != NULL) {
    Log_Print(engine->log, "\t> Purging texture manager...\n", 0);
    if (engine->textures != NULL) {
      TextureManager_Destroy2(engine->textures, 1);
    }
  }
  if (engine->resources != NULL) {
    Log_Print(engine->log, "\t> Purging resource manager...\n", 0);
    if (engine->resources != NULL) {
      SlotTable_Destroy(engine->resources, 1);
    }
  }
  if (engine->timer != NULL) {
    Log_Print(engine->log, "\t> Purging timer ...\n", 0);
    if (engine->timer != NULL) {
      timer_table = engine->timer->unknown_0;
      timer_offset = *timer_table;
      ((Function)(timer_offset + (int)timer_table))(engine->timer, 1);
    }
  }
  if (engine->input != NULL) {
    Log_Print(engine->log, "\t> Purging input man ...\n", 0);
    if (engine->input != NULL) {
      input_table = engine->input->press_methods;
      input_offset = *input_table;
      ((Function)(input_offset + (int)input_table))(engine->input, 1);
    }
  }
  if (engine->sound != NULL) {
    Log_Print(engine->log, "\t> Purging sound man ...\n", 0);
    if (engine->sound != NULL) {
      sound_table = (int *)engine->sound->sound_name;
      sound_offset = *sound_table;
      ((Function)(sound_offset + (int)sound_table))(engine->sound, 1);
    }
  }
  if (engine->unknown_30 != 0) {
    Log_Print(engine->log, "\t> Purging joystick man ...\n", 0);
    operator_delete(engine->unknown_30);
  }
  if (engine->unknown_38 != NULL) {
    VCALL(engine->unknown_38, OBJECT_DESTROY)(engine->unknown_38, 1);
    engine->unknown_38 = NULL;
  }
  if (engine->unknown_3c != NULL) {
    VCALL(engine->unknown_3c, OBJECT_DESTROY)(engine->unknown_3c, 1);
    engine->unknown_3c = NULL;
  }
  if (engine->animation_manager != NULL) {
    AnimationManager_Delete(engine->animation_manager, 1);
    engine->animation_manager = NULL;
  }
  if (engine->log != NULL) {
    Log_Print(engine->log, "\t> Purging log man ...\n", 0);
    if (engine->log != NULL) {
      Log_Destroy(engine->log, 1);
    }
  }
  graphics = engine->graphics;
  if (graphics != NULL) {
    graphics_table = graphics->graphics_table;
    graphics_offset = *graphics_table;
    graphics = (Graphics *)((Function)(graphics_offset + (int)graphics_table))(graphics, 1);
  }
  return Graphics_DestroyInstance(graphics);
}

void Stub_DoNothing(void) {}

int Stub_ReturnZero(void) { return 0; }

Object2 *ActiveObject_Create(Object2 *object) {
  if (object == NULL) {
    object = (Object2 *)operator_new(12);
    if (object == NULL) {
      return object;
    }
  }
  object->methods = (int)Object2_methods;
  object->unknown_8 = 1;
  return object;
}

int BaseEngine_Destroy(BaseEngine *engine, int should_free) {
  engine->methods = (int)BaseEngine_methods;
  Engine_Shutdown(engine);
  if (engine->unknown_58 != NULL) {
    engine->unknown_58->unknown_0->callback(engine->unknown_58);
    engine->unknown_58 = NULL;
  }
  engine->methods = (int)Engine_methods;
  if (should_free != 0) {
    return operator_delete((int)engine);
  }
  return (int)Engine_methods;
}

void BrewHelpers_ForwardCall(int arg_a, int arg_b, int arg_c, int arg_d, int arg_e, int arg_f, int arg_g, int arg_h) {
  ((Function)AT(int, *(int *)*(const int *)&text_game_requires_you_to, 60))(arg_a, arg_b, arg_c, arg_d, arg_e, arg_f,
                                                                            arg_g, arg_h);
}

int CheckZeroKeyPress(Owner2 *owner) {
  App *app;
  int can_use;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_0) == 0) {
    return 0;
  }
  can_use = owner->can_use;
  if (can_use == 0) {
    return 0;
  }
  if (owner->unknown_284 == 0) {
    Game_QueueKeyRelease(GetApp()->game, KEY_0);
  }
  return 1;
}

int CompareLeadingZeros(int unused, int first, int second) {
  unsigned int first_zeros;
  unsigned int second_zeros;
  unsigned int i;

  first_zeros = CountLeadingZeros(first);
  second_zeros = CountLeadingZeros(second);
  if (first_zeros < second_zeros) {
    second_zeros = first_zeros;
  }
  for (i = 0; i < 31 - second_zeros; i++) {
  }
  return 1;
}

void DrawEntityNames(List *list) {
  unsigned int i;
  EntitySlot *slot;
  char *name;

  for (i = 0; *(unsigned int *)&list->items.count > i; i++) {
    slot = (EntitySlot *)&GetApp()->game->entities[i];
    name = (char *)VCALL(slot->entity, ENTITY_GET_NAME)(slot->entity);
    ScreenManager_DrawSystemText(GetApp()->game->screens, name, 0, i * 20 + 40, 1, 0);
  }
}

void EmptyStub(void) {}

void Profiler_EndTiming(Profiler *profiler, int slot) {
  App *app;
  Entry7 *entry;

  app = GetApp();
  entry = (Entry7 *)((int)profiler + slot * 12);
  entry->unknown_a0 =
      VCALL(app->game->engine->timer, 24)(app->game->engine->timer) - entry->unknown_a8 + entry->unknown_a0;
  entry->unknown_a4++;
}

int RandomFixedInRange(int low, int high) {
  unsigned char random_byte;

  random_byte = 0;
  AEE_GETRAND(&random_byte, 1);
  return low + (((int)((unsigned int)(random_byte * 0x100000) / 4080) >> 6) * ((high - low) >> 6) >> 10) * 64;
}

int ReturnZeroStub(void) { return 0; }

int Timer_GetTicks(Timer2 *timer) {
  int high_part;
  int low_part;

  low_part = timer->unknown_4->unknown_0->callback(timer->unknown_4, &high_part);
  if ((low_part | high_part) == 0) {
    return 0;
  }
  return low_part;
}

void TimerSlots_Start(Slots3 *slots, int slot) {
  App *app;

  app = GetApp();
  *(int *)((int)slots + slot * 12 + 168) = VCALL(app->game->engine->timer, 24)(app->game->engine->timer);
}
