// The engine's start-up, timing, logging and random numbers.

#include "bioshock.h"

Log::Log(GameEngine *engine) {
  this->engine = engine;
  unknown_0 = engine->files;
  unknown_c = 0;
  unknown_10 = 0;
  unknown_8 = 0;
}

void Log::Print(char *message, int flags) {}

void Log::PrintNumber(int value) {}

void Log::PrintString(int *message, int flags) {
  int copy;
  int old_text;

  copy = 0;
  String_CreateFromPrefix((PrefixString *)&copy, message, 0);
  old_text = copy;
  FREE(old_text);
}

void Log::PrintValue(int value) {}

Log::~Log() {
  unknown_0 = NULL;
  unknown_c = 0;
  unknown_8 = 0;
  unknown_10 = 0;
}

BaseEngine::BaseEngine() {
  camera = NULL;
  files = NULL;
  log = NULL;
  timer = NULL;
  resources = NULL;
  renderer = NULL;
  unknown_44 = 0;
  unknown_34 = 0;
  textures = NULL;
  input = NULL;
  unknown_4 = 0;
  images = NULL;
  strings = NULL;
  animations = NULL;
}

int GameEngine::Initialise(IShell *shell, IDisplay *display) {
  FileManager *clock;
  Log *log;
  Timer *timer;
  TextureManager *textures;
  InputManager *input;
  SoundManager *sounds;
  int channel;
  ImageLoader *images;
  StringManager *strings;
  AnimationManager *animations;
  IShell *shell_copy;
  InputManager *input_copy;

  this->shell = shell;
  this->display = display;
  shell_copy = shell;
  shell_copy->unknown_0->callback(shell_copy, 0x1001002, (int)this + 88);
  clock = (FileManager *)(int *)operator new(8);
  if (clock != NULL) {
    *(int *)clock = (int)FileManager_methods;
    this->shell->unknown_0->callback(this->shell, 0x1001003, &((int *)clock)[1]);
  }
  files = clock;
  log = new Log(this);
  this->log = log;
  log->PrintValue(unknown_44);
  this->log->PrintNumber(unknown_48);
  this->log->Print("> Initalising Timer...\n", 0);
  timer = (Timer *)(int *)operator new(12);
  if (timer != NULL) {
    *(int *)timer = (int)Timer_methods;
  }
  this->timer = timer;
  this->log->Print("> Initalising Renderer...\n", 0);
  renderer = (SoftwareRenderer *)(RenderContext *)GetInstance()->renderer;
  this->log->Print("> Initalising Renderer...\n", 0);
  if (renderer == NULL || renderer->Initialise() == 0) {
    this->log->Print("> ERROR: Failed to Initialise Renderer!\n", 0);
    return 0;
  }
  this->log->Print("> Initalised Renderer...\n", 0);
  this->log->Print("> Initalising Resource Manager...\n", 0);
  resources = new ResourceManager(this);
  this->log->Print("> Initalising Texture Manager...\n", 0);
  textures = (TextureManager *)operator new(32);
  if (textures != NULL) {
    textures->engine = (int)this;
    textures->textures.unknown_0 = (Block152 *)TextureManager_methods;
    AT(PointerList, &(*(IntList *)textures->textures.list), 4).items = 0;
    AT(PointerList, &(*(IntList *)textures->textures.list), 4).count = 16;
    AT(int, &(*(IntList *)textures->textures.list), 0) = (int)MALLOC(0);
    AT(PointerList, &(*(IntList *)textures->textures.list), 4).unknown_0 = 0;
    textures->total_bytes = 0;
  }
  this->textures = textures;
  this->log->Print("> Initalising Input Manager...\n", 0);
  input = (InputManager *)(int *)operator new(792);
  if (input != NULL) {
    *(int *)input = (int)InputManager_methods;
  }
  this->input = input;
  input_copy = input;
  input_copy->KeyPressed();
  this->log->Print("> Initalising Sound Manager...\n", 0);
  sounds = (SoundManager *)operator new(32);
  if (sounds != NULL) {
    AT(MethodOffsets2 *, sounds, 0) = (MethodOffsets2 *)SoundManager_methods;
    sounds->engine = this;
    sounds->media_factory = NULL;
    this->shell->unknown_0->callback(this->shell, 0x100550d, &sounds->media_factory);
    channel = 0;
    do {
      *(int *)((int)sounds + channel * 4 + 12) = 0;
      channel++;
    } while (channel < 4);
    sounds->resources = resources;
  }
  sound = sounds;
  this->log->Print("> Initalising UI Manager...\n", 0);
  this->log->Print("> Initalising 2D image ...\n", 0);
  images = (ImageLoader *)operator new(8);
  if (images != NULL) {
    AT(int, images, 0) = (int)table_5;
    images->engine = this;
  }
  this->images = (int *)images;
  this->log->Print("> Initalising Stringmanager ...\n", 0);
  strings = (StringManager *)operator new(2040);
  if (strings != NULL) {
    strings->unknown_0 = (int)StringManager_methods;
    strings->unknown_8 = (int)Array5_methods;
    strings->unknown_14 = 0;
    strings->unknown_18 = 16;
    strings->result = (String **)MALLOC(0);
    strings->count = 0;
    strings->engine = this;
  }
  this->strings = strings;
  this->log->Print("> Initalising Animation Manager ...\n", 0);
  animations = (AnimationManager *)operator new(24);
  if (animations != NULL) {
    AT(PointerList, animations, 4).unknown_0 = (int)AnimationManager_methods;
    AT(PointerList, animations, 4).capacity = 0;
    AT(PointerList, animations, 4).growth = 16;
    AT(PointerList, animations, 4).items = (int)MALLOC(0);
    AT(PointerList, animations, 4).count = 0;
    animations->engine = (int)this;
  }
  this->animations = animations;
  this->log->Print("> Engine Initialised!\n", 0);
  return 1;
}

RenderContext *GameEngine::Shutdown() {
  FileManager *graphics;

  log->Print("\n> Shutting down engine...\n", 0);
  if (renderer != NULL) {
    log->Print("\t> Purging renderer...\n", 0);
    VCALL(renderer, RENDERER_SHUTDOWN)(renderer);
    if (renderer != NULL) {
      VCALL(renderer, 0)(renderer, 1);
    }
    renderer = NULL;
  }
  if (textures != NULL) {
    log->Print("\t> Purging texture manager...\n", 0);
    if (textures != NULL) {
      TextureManager_Destroy2((Textures *)textures, 1);
    }
  }
  if (resources != NULL) {
    log->Print("\t> Purging resource manager...\n", 0);
    if (resources != NULL) {
      resources->Destroy(1);
    }
  }
  if (timer != NULL) {
    log->Print("\t> Purging timer ...\n", 0);
    if (timer != NULL) {
      VCALL(timer, 0)(timer, 1);
    }
  }
  if (input != NULL) {
    log->Print("\t> Purging input man ...\n", 0);
    if (input != NULL) {
      VCALL(input, 0)(input, 1);
    }
  }
  if (sound != NULL) {
    log->Print("\t> Purging sound man ...\n", 0);
    if (sound != NULL) {
      VCALL(sound, 0)(sound, 1);
    }
  }
  if (unknown_30 != 0) {
    log->Print("\t> Purging joystick man ...\n", 0);
    operator delete((void *)unknown_30);
  }
  if (images != NULL) {
    VCALL(images, OBJECT_DESTROY)(images, 1);
    images = NULL;
  }
  if (strings != NULL) {
    VCALL(strings, OBJECT_DESTROY)(strings, 1);
    strings = NULL;
  }
  if (animations != NULL) {
    animations->Delete(1);
    animations = NULL;
  }
  if (log != NULL) {
    log->Print("\t> Purging log man ...\n", 0);
    delete log;
  }
  graphics = files;
  if (graphics != NULL) {
    graphics = (FileManager *)VCALL(graphics, 0)(graphics, 1);
  }
  graphics->DestroyInstance();
}

int CameraNode::Update() {}

int SecurityCamera::CheckDestroyed() { return 0; }

QuitConfirmScreen::QuitConfirmScreen() { unknown_8 = 1; }

GameEngine::~GameEngine() {
  GameEngine::Shutdown();
  if (unknown_58 != NULL) {
    unknown_58->unknown_0->callback(unknown_58);
    unknown_58 = NULL;
  }
}

void BrewHelpers_ForwardCall(int arg_a, int arg_b, int arg_c, int arg_d, int arg_e, int arg_f, int arg_g, int arg_h) {
  ((Function)AT(int, *(int *)*&text_game_requires_you_to, 60))(arg_a, arg_b, arg_c, arg_d, arg_e, arg_f, arg_g, arg_h);
}

int Prop::CheckZeroKeyPress() {
  App *app;
  int can_use;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_0) == 0) {
    return 0;
  }
  can_use = is_in_reach.x;
  if (can_use == 0) {
    return 0;
  }
  if (is_usable == 0) {
    GetApp()->game->QueueKeyRelease(KEY_0);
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

void IntList::DrawEntityNames() {
  unsigned int i;
  EntitySlot *slot;
  char *name;

  for (i = 0; *(unsigned int *)&AT(PointerList, this, 4).count > i; i++) {
    slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
    name = slot->entity->GetName();
    GetApp()->game->screens->DrawSystemText(name, 0, i * 20 + 40, 1, 0);
  }
}

void SceneNode::MoveAlongDirection(char *) {}

void Profiler_EndTiming(Profiler *profiler, int slot) {
  App *app;
  Entry7 *entry;

  app = GetApp();
  entry = (Entry7 *)((int)profiler + slot * 12);
  entry->unknown_a0 = app->game->engine->timer->Method6() - entry->unknown_a8 + entry->unknown_a0;
  entry->unknown_a4++;
}

int RandomFixedInRange(int low, int high) {
  unsigned char random_byte;

  random_byte = 0;
  AEE_GETRAND(&random_byte, 1);
  return low + (((int)((unsigned int)(random_byte * 0x100000) / 4080) >> 6) * ((high - low) >> 6) >> 10) * 64;
}

int SoundPlayer::Shutdown() { return 0; }

int FileManager::GetFreeSpace() {
  int high_part;
  int low_part;

  low_part = AT(Block183 *, file_manager, 0)->callback(file_manager, &high_part);
  if ((low_part | high_part) == 0) {
    return 0;
  }
  return low_part;
}

void TimerSlots_Start(Slots3 *slots, int slot) {
  App *app;

  app = GetApp();
  *(int *)((int)slots + slot * 12 + 168) = app->game->engine->timer->Method6();
}
