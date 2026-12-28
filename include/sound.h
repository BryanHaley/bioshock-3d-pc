#ifndef SOUND_H
#define SOUND_H

#include "common.h"

class SoundManager : public SoundSystem {
public:
  virtual ~SoundManager();
  virtual int Load(String *path, int share_channel, int is_looping);
  virtual int LoadSoundFromPath(AnyData *path, int share_channel, int is_looping);
  virtual int Shutdown();
#ifdef PC
  virtual int SetVolume(int slot, int volume);
#else
  virtual int SetVolume();
#endif
  virtual int StopSlot(int slot);
  virtual int StopAll(int slot);
  virtual int Play(int sound_id);
  virtual int Stop();
  virtual int Method9();
  virtual int UnloadSound(int slot);
#ifdef PC
  virtual int Method11(int slot);
#else
  virtual int Method11();
#endif
  virtual int SkipSlotBytes(int slot, int byte_count);
  virtual int SetSlotData(int slot, int offset, int size);

  GameEngine *engine;
  MediaFactory *media_factory;
  Sound *sound;
  int reserved_10[3];
  ResourceManager *resources;
};

class SoundPlayer : public SoundSystem {
public:
  SoundPlayer(GameEngine *engine);
  virtual ~SoundPlayer();
  virtual int Load(String *path, int share_channel, int is_looping);
  virtual int LoadSoundFromPath(AnyData *path, int share_channel, int is_looping);
  virtual int Shutdown();
#ifdef PC
  virtual int SetVolume(int slot, int volume);
#else
  virtual int SetVolume();
#endif
  virtual int StopSlot(int slot);
  virtual int StopAll(int slot);
  virtual int Play(int sound_id);
  virtual int Stop();
  virtual int Method9();
  virtual int UnloadSound(int slot);
#ifdef PC
  virtual int Method11(int slot);
#else
  virtual int Method11();
#endif
  virtual int SkipSlotBytes(int slot, int byte_count);
  virtual int SetSlotData(int slot, int offset, int size);

  int CheckAudioDevice();
  int PlayById(unsigned int sound_id);
  void PlayFile(String *name);
  void SetUpMedia();
  int SetVolume2(int volume);
  void Stop2();

  Media *media;
  int reserved_8;
  int audio_device_ok;
  int is_playing;
  int reserved_14;
  unsigned short requested_sound;
  short current_sound;
  SoundBuffer *playing_buffer;
  SoundBuffer *music_buffer;
  int volume;
};

struct Name {
  Buffer *length;
  char *file_name;
};

struct MediaData3 {
  int unknown_0;
  char *unknown_4;
  AnyData *angle_x;
};

class Sound {
public:
  Sound(int manager);
  ~Sound();

  SoundName *sound_name;
  Media *media;
  int is_looping;
  unsigned char is_playing;
  char reserved_d[3];
  int reserved_10;
  GameEngine *manager;
  int id;
  char *data;
};

struct SoundName {
  int name_size;
  int unknown_4;
};

struct MediaData4 {
  int unknown_0;
  char *data;
  AnyData *angle_x;
};

class SoundBuffer {
public:
  SoundBuffer(GameEngine *engine);
  ~SoundBuffer();

  int volume;
  unsigned char unknown_4;
  char reserved_5[3];
  GameEngine *engine;
  int unknown_c;
  int data;
  int size;
};

struct MediaNotification {
  int reserved_0[2];
  int command;
  int reserved_c;
  int status;
};

struct Media {
  Block32 *unknown_0;
  Block117 *unknown_4;
  int reserved_8;
  unsigned char unknown_c;
  char reserved_d[3];
};

struct MediaData {
  unsigned char unknown_0;
  char pad_1[3];
  char *unknown_4;
  AnyData *angle_x;
};

struct MediaData2 {
  int unknown_0;
  char *source_data;
  unsigned int unknown_8;
};

struct Current {
  int unknown_0;
  unsigned char unknown_4;
  char reserved_5[3];
};

struct MediaOut {
  Media *media;
};

struct Shell {
  Block56 *unknown_0;
};

struct Block32 {
  int reserved_0;
  Function callback;
  int reserved_8[2];
  Function callback_2;
};

struct Block56 {
  int reserved_0[2];
  Function callback;
  int reserved_c[3];
  Function callback_2;
  int reserved_1c[5];
  Function callback_3;
  int reserved_34[31];
  Function callback_4;
};

struct MediaFactory {
  Block191 *unknown_0;
};

struct Block117 {
  Block195 *unknown_0;
};

struct Block191 {
  int reserved_0;
  Function callback;
  int reserved_8;
  Function callback_2;
};

struct Block195 {
  int reserved_0[6];
  Function callback;
};

#ifndef PC
extern const char SoundPlayer_methods[];
extern const char empty_message_buffer[];
#endif

void SoundPlayer_OnMediaEvent(SoundPlayer *, int, int, unsigned short *);
void SoundPlayer_OnMediaEvent2(SoundPlayer *, int, int, unsigned short *);
int Media_FindClass(Shell *, MediaData2 *, int *);
int Media_GetData(Media *, Vec3 *);
int Media_SetChannelShare(Media *, int);
int Media_SetData(Media *, Vec3 *);
void Sound_OnMediaNotify(Sound *, MediaNotification *);
int AEEMediaUtil_CreateMedia(Shell *, MediaData2 *, MediaOut *);

#endif
