// The phone that the game thinks it runs on: its screen, keys, files, clock and sounds.

#include "bioshock.h"
#include "phone.h"
#include "view.h"
#include "sound_output.h"

#include <SDL3/SDL.h>
#include <deque>
#include <filesystem>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <vector>

int AEEClsCreateInstance(int class_id, int shell, int module, AppletOut *applet_out);
int App_HandleEvent(App *app, int event, int key, int key_param);
void App_FreeData(App *app);

enum { OK = 0, FAILED = 1, UNSUPPORTED = 20 };

enum PhoneEvent {
  EVENT_START = 0,
  EVENT_SUSPEND = 2,
  EVENT_RESUME = 3,
  EVENT_KEY = 0x100,
  EVENT_KEY_PRESS = 0x101,
  EVENT_KEY_RELEASE = 0x102
};

enum ClassId {
  CLASS_GAME = 0x1090059,
  CLASS_HEAP = 0x1001002,
  CLASS_FILES = 0x1001003,
  CLASS_SOUND_PLAYER = 0x1002000,
  CLASS_MEDIA = 0x100550d,
  CLASS_MEMORY_STREAM = 0x100100c,
  CLASS_PNG_IMAGE = 0x1004004
};

// ---- Memory. The phone gives it out cleared.

static void *Allocate(size_t size) {
  void *block = calloc(1, size != 0 ? size : 1);
  if (block == NULL) {
    abort();
  }
  return block;
}

void *operator new(size_t size) { return Allocate(size); }
void *operator new[](size_t size) { return Allocate(size); }
void operator delete(void *block) noexcept { free(block); }
void operator delete[](void *block) noexcept { free(block); }
void operator delete(void *block, size_t) noexcept { free(block); }
void operator delete[](void *block, size_t) noexcept { free(block); }

// ---- The module's constants

const int MODULE_HEADER_SIZE = 0x200;
const int MODULE_DATA_SIZE = 0x12d420 + 0x240;
const int CLEARED_SIZE = 0xbfc;

alignas(8) unsigned char game_data[MODULE_DATA_SIZE + CLEARED_SIZE];

bool Phone_LoadModule(const std::string &path) {
  FILE *file = fopen(path.c_str(), "rb");
  if (file == NULL) {
    return false;
  }
  fseek(file, MODULE_HEADER_SIZE, SEEK_SET);
  bool is_complete = fread(game_data, 1, MODULE_DATA_SIZE, file) == MODULE_DATA_SIZE;
  fclose(file);
  return is_complete;
}

// ---- The phone's state

// Every phone object starts with its table of routines.
struct PhoneObject {
  const Function *routines;
};

struct PhoneTimer {
  unsigned int due;
  Function routine;
  int data;
};

struct SoundPlayerObject : PhoneObject {
  Function notify;
  int notify_data;
  const unsigned char *sound;
  int sound_size;
  int volume;
  bool is_playing;
};

struct SoundNews {
  SoundPlayerObject *player;
  int command;
  int status;
  unsigned short value;
};

// Laid out like the phone's own bitmaps, as the game reads its fields.
struct ScreenBitmap : PhoneObject {
  int palette_map;
  unsigned short *pixels;
  int palette;
  int transparent_colour;
  unsigned short width;
  unsigned short height;
  short pitch;
  unsigned short palette_size;
  unsigned char depth;
  unsigned char colour_scheme;
  char reserved_1e[6];
};

struct FileObject : PhoneObject {
  FILE *file;
};

static std::filesystem::path assets_folder;
static std::filesystem::path saves_folder;
static std::vector<PhoneTimer> timers;
static std::deque<SoundNews> sound_news;
static std::vector<SoundPlayerObject *> sound_players;
static unsigned int now;
static unsigned int random_state;
static bool has_ended;
static App *game_app;
static ScreenBitmap screen;
static int picture_count;

// ---- Helper functions

static int PhoneSprintf(char *output, const char *format, ...) {
  va_list arguments;
  va_start(arguments, format);
  int length = vsprintf(output, format, arguments);
  va_end(arguments);
  return length;
}

static int PhonePrint(const char *, ...) { return OK; }

static int StringToWide(const char *text, unsigned short *output, int size) {
  int i = 0;
  for (; text[i] != 0 && (i + 1) * 2 < size; i++) {
    output[i] = (unsigned char)text[i];
  }
  output[i] = 0;
  return (int)output;
}

// The game only asks for powers.
static double Calculate(double left, double right, int operation) { return operation == 9 ? pow(left, right) : 0; }

static int GetRandom(unsigned char *output, int count) {
  for (int i = 0; i < count; i++) {
    random_state = random_state * 1103515245 + 12345;
    output[i] = (unsigned char)(random_state >> 16);
  }
  return OK;
}

static int GetTime() { return now; }

static int GetDate(int, unsigned short *date) {
  time_t seconds = time(NULL);
  tm *today = localtime(&seconds);
  unsigned short parts[] = {(unsigned short)(today->tm_year + 1900),
                            (unsigned short)(today->tm_mon + 1),
                            (unsigned short)today->tm_mday,
                            (unsigned short)today->tm_hour,
                            (unsigned short)today->tm_min,
                            (unsigned short)today->tm_sec,
                            (unsigned short)((today->tm_wday + 6) % 7)};
  memcpy(date, parts, sizeof(parts));
  return OK;
}

static App *GetInstance() { return game_app; }
static int IsNotThere() { return UNSUPPORTED; }

static BrewHelpers MakeHelpers() {
  BrewHelpers helpers;
  Function *entries = (Function *)&helpers;
  for (size_t i = 0; i < sizeof(helpers) / sizeof(Function); i++) {
    entries[i] = (Function)IsNotThere;
  }
  helpers.memmove = (Function)(void *(*)(void *, const void *, size_t))memmove;
  helpers.memset = (Function)(void *(*)(void *, int, size_t))memset;
  helpers.strcpy = (Function)(char *(*)(char *, const char *))strcpy;
  helpers.strcat = (Function)(char *(*)(char *, const char *))strcat;
  helpers.strcmp = (Function)(int (*)(const char *, const char *))strcmp;
  helpers.strlen = (Function)(size_t (*)(const char *))strlen;
  helpers.strchr = (Function)(const char *(*)(const char *, int))strchr;
  helpers.strrchr = (Function)(const char *(*)(const char *, int))strrchr;
  helpers.strstr = (Function)(const char *(*)(const char *, const char *))strstr;
  helpers.memcmp = (Function)(int (*)(const void *, const void *, size_t))memcmp;
  helpers.sprintf = (Function)PhoneSprintf;
  helpers.strtowstr = (Function)StringToWide;
  helpers.malloc = (void *(*)(...))Allocate;
  helpers.free = (Function)(void (*)(void *))free;
  helpers.realloc = (void *(*)(...))(void *(*)(void *, size_t))realloc;
  helpers.atoi = (Function)(int (*)(const char *))atoi;
  helpers.f_op = (Function)Calculate;
  helpers.dbgprintf = (Function)PhonePrint;
  helpers.aee_GetRand = (Function)GetRandom;
  helpers.aee_GetTimeMS = (Function)GetTime;
  helpers.aee_GetUpTimeMS = (Function)GetTime;
  helpers.aee_GetJulianDate = (Function)GetDate;
  helpers.GetAppInstance = (App * (*)(...)) GetInstance;
  return helpers;
}

static BrewHelpers phone_helpers;
char *game_start_area[2] = {(char *)&phone_helpers, NULL};

// ---- Files. The game's own are only read; what it writes goes to the folder for saves.

static bool FindFile(const char *name, std::filesystem::path *path) {
  *path = saves_folder / name;
  if (std::filesystem::is_regular_file(*path)) {
    return true;
  }
  *path = assets_folder / name;
  return std::filesystem::is_regular_file(*path);
}

// The game sometimes closes a file twice, so the object itself is kept.
static int File_Release(FileObject *file) {
  if (file->file != NULL) {
    fclose(file->file);
    file->file = NULL;
  }
  return 0;
}

static int File_Read(FileObject *file, void *data, unsigned int size) {
  fseek(file->file, 0, SEEK_CUR);
  return (int)fread(data, 1, size, file->file);
}

static int File_Write(FileObject *file, const void *data, unsigned int size) {
  fseek(file->file, 0, SEEK_CUR);
  return (int)fwrite(data, 1, size, file->file);
}

static int File_GetInfo(FileObject *file, unsigned int *info) {
  long position = ftell(file->file);
  // The game only leaves room for the start of what a phone would tell.
  memset(info, 0, 12);
  fseek(file->file, 0, SEEK_END);
  info[2] = ftell(file->file);
  fseek(file->file, position, SEEK_SET);
  return OK;
}

// Moving by nothing from where it is tells the position.
static int File_Seek(FileObject *file, int origin, int distance) {
  const int origins[] = {SEEK_SET, SEEK_END, SEEK_CUR};
  if (origin == 2 && distance == 0) {
    return ftell(file->file);
  }
  return fseek(file->file, distance, origins[origin]) == 0 ? OK : FAILED;
}

static const Function file_routines[] = {(Function)IsNotThere,   (Function)File_Release, (Function)IsNotThere,
                                         (Function)File_Read,    (Function)IsNotThere,   (Function)File_Write,
                                         (Function)File_GetInfo, (Function)File_Seek,    (Function)IsNotThere};

static FileObject *Files_Open(PhoneObject *, const char *name, int mode) {
  enum { READ = 1, READ_WRITE = 2, CREATE = 4, APPEND = 8 };
  std::filesystem::path path;
  bool is_there = FindFile(name, &path);
  const char *how = "rb";

  if (mode & CREATE) {
    if (is_there) {
      return NULL;
    }
    path = saves_folder / name;
    how = "w+b";
  } else if (!is_there) {
    return NULL;
  } else if (mode & (READ_WRITE | APPEND)) {
    // Something it changes is changed in our copy.
    if (path.parent_path() == assets_folder) {
      std::error_code problem;
      std::filesystem::copy_file(path, saves_folder / name, problem);
      path = saves_folder / name;
    }
    how = "r+b";
  }
  FILE *file = fopen(path.string().c_str(), how);
  if (file == NULL) {
    return NULL;
  }
  if (mode & APPEND) {
    fseek(file, 0, SEEK_END);
  }
  FileObject *object = new FileObject();
  object->routines = file_routines;
  object->file = file;
  return object;
}

static int Files_Remove(PhoneObject *, const char *name) {
  std::error_code problem;
  return std::filesystem::remove(saves_folder / name, problem) ? OK : FAILED;
}

static int Files_Test(PhoneObject *, const char *name) {
  std::filesystem::path path;
  return FindFile(name, &path) ? OK : FAILED;
}

static int Files_GetFreeSpace(PhoneObject *, unsigned int *total) {
  const unsigned int plenty = 64 * 1024 * 1024;
  if (total != NULL) {
    *total = plenty;
  }
  return plenty;
}

static int Release(PhoneObject *) { return 0; }
static int DoNothing(PhoneObject *) { return OK; }

static const Function files_routines[] = {(Function)DoNothing,  (Function)Release,      (Function)Files_Open,
                                          (Function)IsNotThere, (Function)Files_Remove, (Function)DoNothing,
                                          (Function)DoNothing,  (Function)Files_Test,   (Function)Files_GetFreeSpace,
                                          (Function)DoNothing,  (Function)IsNotThere,   (Function)IsNotThere,
                                          (Function)IsNotThere, (Function)IsNotThere};

const int LOUDEST = 100;

// ---- Sound. The game hears later, on its next turn, how a sound is doing.

enum SoundCommand { SOUND_STATUS = 1, SOUND_VOLUME = 4 };
enum SoundStatus { SOUND_STARTED = 1, SOUND_STOPPED = 12, SOUND_FINISHED = 14 };

static void TellGame(SoundPlayerObject *player, int command, int status, int value) {
  SoundNews news = {player, command, status, (unsigned short)value};
  if (player->notify != NULL) {
    sound_news.push_back(news);
  }
}

static int Sound_Stop(SoundPlayerObject *player) {
  if (player->is_playing) {
    player->is_playing = false;
    SoundOutput_Stop();
    TellGame(player, SOUND_STATUS, SOUND_STOPPED, 0);
  }
  return OK;
}

static int Sound_Release(SoundPlayerObject *player) {
  Sound_Stop(player);
  for (size_t i = sound_news.size(); i-- > 0;) {
    if (sound_news[i].player == player) {
      sound_news.erase(sound_news.begin() + i);
    }
  }
  for (size_t i = sound_players.size(); i-- > 0;) {
    if (sound_players[i] == player) {
      sound_players.erase(sound_players.begin() + i);
    }
  }
  delete player;
  return 0;
}

static int Sound_RegisterNotify(SoundPlayerObject *player, Function notify, int data) {
  player->notify = notify;
  player->notify_data = data;
  return OK;
}

static int Sound_Play(SoundPlayerObject *player) {
  if (player->sound == NULL) {
    return FAILED;
  }
  SoundOutput_Play(player->sound, player->sound_size);
  player->is_playing = true;
  TellGame(player, SOUND_STATUS, SOUND_STARTED, 0);
  return OK;
}

static int Sound_SetVolume(SoundPlayerObject *player, int volume) {
  player->volume = volume & 0xffff;
  SoundOutput_SetGameVolume(player->volume);
  return OK;
}

static int Sound_GetVolume(SoundPlayerObject *player) {
  TellGame(player, SOUND_VOLUME, 1, player->volume);
  return OK;
}

static int Sound_SetInfo(SoundPlayerObject *player, MediaData *info) {
  Sound_Stop(player);
  player->sound = (const unsigned char *)info->unknown_4;
  player->sound_size = (int)info->angle_x;
  return player->sound != NULL ? OK : FAILED;
}

static const Function sound_routines[] = {
    (Function)DoNothing,       (Function)Sound_Release,   (Function)Sound_RegisterNotify, (Function)IsNotThere,
    (Function)Sound_Play,      (Function)Sound_Stop,      (Function)IsNotThere,           (Function)IsNotThere,
    (Function)IsNotThere,      (Function)IsNotThere,      (Function)IsNotThere,           (Function)IsNotThere,
    (Function)Sound_SetVolume, (Function)Sound_GetVolume, (Function)IsNotThere,           (Function)IsNotThere,
    (Function)IsNotThere,      (Function)Sound_SetInfo};

static void DeliverSoundNews() {
  for (size_t i = 0; i < sound_players.size(); i++) {
    SoundPlayerObject *player = sound_players[i];
    if (player->is_playing && SoundOutput_IsFinished()) {
      player->is_playing = false;
      TellGame(player, SOUND_STATUS, SOUND_FINISHED, 0);
    }
  }
  for (size_t count = sound_news.size(); count > 0 && !sound_news.empty(); count--) {
    SoundNews news = sound_news.front();
    sound_news.pop_front();
    news.player->notify(news.player->notify_data, news.command, news.status,
                        news.command == SOUND_VOLUME ? &news.value : NULL);
  }
}

// ---- The screen

static int Bitmap_GetInterface(ScreenBitmap *bitmap, int, ScreenBitmap **result) {
  *result = bitmap;
  return OK;
}

// The game only fills with black.
static int Bitmap_FillRect(ScreenBitmap *bitmap, short *rect, int colour, int) {
  for (int y = rect[1]; y < rect[1] + rect[3] && y < bitmap->height; y++) {
    for (int x = rect[0]; x < rect[0] + rect[2] && x < bitmap->width; x++) {
      bitmap->pixels[y * bitmap->width + x] = (unsigned short)colour;
    }
  }
  return OK;
}

static int Bitmap_GetInfo(ScreenBitmap *bitmap, int *info, int) {
  info[0] = bitmap->width;
  info[1] = bitmap->height;
  info[2] = bitmap->depth;
  return OK;
}

static const Function bitmap_routines[] = {
    (Function)DoNothing,     (Function)Release,         (Function)Bitmap_GetInterface, (Function)IsNotThere,
    (Function)IsNotThere,    (Function)IsNotThere,      (Function)IsNotThere,          (Function)IsNotThere,
    (Function)IsNotThere,    (Function)Bitmap_FillRect, (Function)IsNotThere,          (Function)IsNotThere,
    (Function)Bitmap_GetInfo};

static int Display_Update(PhoneObject *) {
  picture_count++;
  return OK;
}

static int Display_GetDeviceBitmap(PhoneObject *, ScreenBitmap **result) {
  *result = &screen;
  return OK;
}

// The phone's own font is only used for messages that can't come up on a PC.
static const Function display_routines[] = {(Function)DoNothing,
                                            (Function)Release,
                                            (Function)IsNotThere,
                                            (Function)IsNotThere,
                                            (Function)DoNothing,
                                            (Function)DoNothing,
                                            (Function)DoNothing,
                                            (Function)Display_Update,
                                            (Function)DoNothing,
                                            (Function)DoNothing,
                                            (Function)DoNothing,
                                            (Function)IsNotThere,
                                            (Function)DoNothing,
                                            (Function)IsNotThere,
                                            (Function)IsNotThere,
                                            (Function)IsNotThere,
                                            (Function)Display_GetDeviceBitmap};

// ---- Pictures, which the game's texts are drawn with

struct PhoneStream : PhoneObject {
  const void *data;
  int size;
};

struct PhoneImage : PhoneObject {
  SDL_Surface *picture;
  int source_x;
  int source_y;
  int width;
  int height;
};

const int WHOLE = 0x7fffffff;

static int Stream_Release(PhoneStream *stream) {
  free((void *)stream->data);
  delete stream;
  return 0;
}

// The stream looks after the data from now on.
static int Stream_Set(PhoneStream *stream, const void *data, int size, int offset, int) {
  free((void *)stream->data);
  stream->data = data;
  stream->size = size - offset;
  return OK;
}

static int Image_Release(PhoneImage *image) {
  SDL_DestroySurface(image->picture);
  delete image;
  return 0;
}

static int Image_SetStream(PhoneImage *image, PhoneStream *stream) {
  SDL_DestroySurface(image->picture);
  SDL_Surface *loaded = SDL_LoadPNG_IO(SDL_IOFromConstMem(stream->data, stream->size), true);
  image->picture = SDL_ConvertSurface(loaded, SDL_PIXELFORMAT_RGBA32);
  SDL_DestroySurface(loaded);
  return OK;
}

static int Image_GetInfo(PhoneImage *image, short *info) {
  memset(info, 0, 10);
  if (image->picture != NULL) {
    info[0] = (short)image->picture->w;
    info[1] = (short)image->picture->h;
  }
  return OK;
}

static int Image_SetParameter(PhoneImage *image, int parameter, int first, int second) {
  if (parameter == 0) {
    image->width = first;
    image->height = second;
  } else if (parameter == 1) {
    image->source_x = first;
    image->source_y = second;
  }
  return OK;
}

static unsigned short BlendPixel(unsigned short below, const unsigned char *colour) {
  int alpha = colour[3];
  int red = ((colour[0] >> 3) * alpha + (below >> 11) * (255 - alpha) + 127) / 255;
  int green = ((colour[1] >> 2) * alpha + (below >> 5 & 63) * (255 - alpha) + 127) / 255;
  int blue = ((colour[2] >> 3) * alpha + (below & 31) * (255 - alpha) + 127) / 255;
  return (unsigned short)(red << 11 | green << 5 | blue);
}

static int Image_Draw(PhoneImage *image, int x, int y) {
  if (image->picture == NULL) {
    return FAILED;
  }
  int width = SDL_min(image->width, image->picture->w - image->source_x) * picture_scale;
  int height = SDL_min(image->height, image->picture->h - image->source_y) * picture_scale;
  int left = View_GetLeft() + x * picture_scale;
  int top = View_GetTop() + y * picture_scale;
  for (int row = SDL_max(0, -top); row < height && top + row < screen.height; row++) {
    const unsigned char *source = (const unsigned char *)image->picture->pixels +
                                  (image->source_y + row / picture_scale) * image->picture->pitch + image->source_x * 4;
    unsigned short *output = screen.pixels + (top + row) * screen.width + left;
    for (int column = SDL_max(0, -left); column < width && left + column < screen.width; column++) {
      output[column] = BlendPixel(output[column], source + column / picture_scale * 4);
    }
  }
  return OK;
}

static const Function stream_routines[] = {(Function)DoNothing,  (Function)Stream_Release, (Function)IsNotThere,
                                           (Function)IsNotThere, (Function)IsNotThere,     (Function)Stream_Set};
static const Function image_routines[] = {(Function)DoNothing,  (Function)Image_Release, (Function)Image_Draw,
                                          (Function)IsNotThere, (Function)Image_GetInfo, (Function)Image_SetParameter,
                                          (Function)IsNotThere, (Function)IsNotThere,    (Function)Image_SetStream,
                                          (Function)IsNotThere, (Function)IsNotThere};

// ---- The shell: makes objects, and calls the game back when a time is up.

static const Function heap_routines[] = {(Function)DoNothing,  (Function)Release,    (Function)IsNotThere,
                                         (Function)IsNotThere, (Function)IsNotThere, (Function)IsNotThere,
                                         (Function)IsNotThere, (Function)DoNothing};
static const Function media_routines[] = {(Function)DoNothing, (Function)Release, (Function)IsNotThere,
                                          (Function)IsNotThere};

static PhoneObject file_manager = {files_routines};
static PhoneObject heap = {heap_routines};
static PhoneObject media_factory = {media_routines};
static PhoneObject display = {display_routines};

static int Shell_CreateInstance(PhoneObject *, int class_id, PhoneObject **result) {
  *result = NULL;
  switch (class_id) {
  case CLASS_FILES:
    *result = &file_manager;
    return OK;
  case CLASS_HEAP:
    *result = &heap;
    return OK;
  case CLASS_MEDIA:
    *result = &media_factory;
    return OK;
  case CLASS_SOUND_PLAYER: {
    SoundPlayerObject *player = new SoundPlayerObject();
    player->routines = sound_routines;
    player->volume = LOUDEST;
    sound_players.push_back(player);
    *result = player;
    return OK;
  }
  case CLASS_MEMORY_STREAM: {
    PhoneStream *stream = new PhoneStream();
    stream->routines = stream_routines;
    *result = stream;
    return OK;
  }
  case CLASS_PNG_IMAGE: {
    PhoneImage *image = new PhoneImage();
    image->routines = image_routines;
    image->width = image->height = WHOLE;
    *result = image;
    return OK;
  }
  }
  // Anything else, such as the phone's network, isn't there.
  return UNSUPPORTED;
}

static int Shell_CancelTimer(PhoneObject *, Function routine, int data) {
  for (size_t i = timers.size(); i-- > 0;) {
    if ((routine == NULL || timers[i].routine == routine) && timers[i].data == data) {
      timers.erase(timers.begin() + i);
    }
  }
  return OK;
}

static int Shell_SetTimer(PhoneObject *shell, int delay, Function routine, int data) {
  PhoneTimer timer = {now + delay, routine, data};
  Shell_CancelTimer(shell, routine, data);
  timers.push_back(timer);
  return OK;
}

static int Shell_CloseGame(PhoneObject *, int) {
  has_ended = true;
  return OK;
}

static Function shell_routines[64];
static PhoneObject shell = {shell_routines};

int AEEApplet_New(int size, int class_id, int shell_object, int module, int result, int, int) {
  App *app = (App *)Allocate(size);
  AT(int, app, 4) = class_id;
  AT(int, app, 12) = shell_object;
  AT(int, app, 16) = module;
  AT(PhoneObject *, app, 20) = &display;
  AT(App *, result, 0) = app;
  game_app = app;
  return 1;
}

// ---- Turning it on and off

// Tells a renderer that has already started about a new size.
static void ResizePicture(SoftwareRenderer *renderer) {
  free(screen.pixels);
  screen.width = (unsigned short)picture_width;
  screen.height = (unsigned short)picture_height;
  screen.pitch = (short)(screen.width * 2);
  screen.pixels = (unsigned short *)Allocate(screen.width * (screen.height + 1) * 2);
  if (renderer != NULL && renderer->frame_buffer != 0) {
    AT(int, renderer, 184) = screen.width;
    AT(int, renderer, 188) = screen.height;
    free((void *)renderer->frame_buffer);
    renderer->CreateFrameBuffer(16);
    Renderer_SetClipRect(0, 0, screen.width, screen.height);
  }
}

bool Phone_Start(const std::string &assets, const std::string &saves, unsigned int random_seed) {
  AppletOut result;

  assets_folder = assets;
  saves_folder = saves;
  random_state = random_seed;
  screen.routines = bitmap_routines;
  screen.depth = 16;
  screen.colour_scheme = 16;
  ResizePicture(NULL);
  phone_helpers = MakeHelpers();
  for (int i = 0; i < 64; i++) {
    shell_routines[i] = (Function)IsNotThere;
  }
  shell_routines[0] = (Function)DoNothing;
  shell_routines[1] = (Function)Release;
  shell_routines[2] = (Function)Shell_CreateInstance;
  shell_routines[6] = (Function)Shell_CloseGame;
  shell_routines[11] = (Function)Shell_SetTimer;
  shell_routines[12] = (Function)Shell_CancelTimer;
  if (AEEClsCreateInstance(CLASS_GAME, (int)&shell, 0, &result) != OK) {
    return false;
  }
  return App_HandleEvent(game_app, EVENT_START, 0, 0) != 0;
}

bool Phone_Run(unsigned int time) {
  now = time;
  int first = -1;
  for (size_t i = 0; i < timers.size(); i++) {
    if ((int)(timers[i].due - now) <= 0 && (first < 0 || (int)(timers[i].due - timers[first].due) < 0)) {
      first = (int)i;
    }
  }
  if (first >= 0) {
    PhoneTimer timer = timers[first];
    timers.erase(timers.begin() + first);
    timer.routine(timer.data);
  }
  DeliverSoundNews();
  return !has_ended;
}

void Phone_SetKey(int key, bool is_down) {
  if (is_down) {
    App_HandleEvent(game_app, EVENT_KEY_PRESS, key, 0);
    App_HandleEvent(game_app, EVENT_KEY, key, 0);
  } else {
    App_HandleEvent(game_app, EVENT_KEY_RELEASE, key, 0);
  }
}

void Phone_Pause(bool is_paused) { App_HandleEvent(game_app, is_paused ? EVENT_SUSPEND : EVENT_RESUME, 0, 0); }

// The phone's game also gave back all its memory here, which Windows does for us.
void Phone_End() {
  Game *game = game_app->game;
  if (game != NULL && game->save != NULL && game->is_out_of_space == 0) {
    game->save->CreateFile();
  }
}

void Phone_SetView(int scale, int window_width, int window_height, int extra_degrees) {
  int old_width = picture_width;
  int old_height = picture_height;
  View_SetShape(scale, window_width, window_height);
  bool is_resized = picture_width != old_width || picture_height != old_height;
  if (!is_resized && extra_degrees == extra_field_of_view) {
    return;
  }
  extra_field_of_view = extra_degrees;
  if (game_app == NULL) {
    return;
  }
  Game *game = game_app->game;
  if (is_resized) {
    ResizePicture(game != NULL ? game->renderer : NULL);
  }
  if (game != NULL && game->engine != NULL && game->engine->camera != NULL) {
    Camera_RefreshPerspective(game->engine->camera);
  }
}

// Whether the player is walking around, rather than in a menu.
bool Phone_IsPlaying() {
  const int GAME_RUNNING = 2;
  const int LEVEL_PLAYING = 35;
  Game *game = game_app->game;
  return game != NULL && game->state == GAME_RUNNING && game->level != NULL && game->level->state == LEVEL_PLAYING;
}

int Phone_GetPictureCount() { return picture_count; }

PhonePicture Phone_GetPicture() {
  PhonePicture picture = {screen.pixels, screen.width, screen.height};
  return picture;
}
