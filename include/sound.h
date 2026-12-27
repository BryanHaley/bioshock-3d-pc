#ifndef SOUND_H
#define SOUND_H

#include "common.h"

struct SoundManager {
  MethodOffsets2 *method_table;
  int engine;
  MediaFactory *media_factory;
  Sound *sound;
  int reserved_10[3];
  ResourceManager *resources;
};

struct SoundPlayer {
  MethodOffsets2 *method_table;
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

struct Sound {
  SoundName *sound_name;
  Media *media;
  int is_looping;
  unsigned char is_playing;
  char reserved_d[7];
  Manager *manager;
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

struct SoundBuffer {
  int volume;
  unsigned char unknown_4;
  char reserved_5[3];
  Engine *engine;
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

struct SoundPlayer2 {
  int reserved_0;
};

struct PlayerView6 {
  int reserved_0;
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

struct Sounds2 {
  int reserved_0;
};

struct Sounds3 {
  int reserved_0;
};

struct Current {
  int unknown_0;
  unsigned char unknown_4;
  char reserved_5[3];
};

struct Clip2 {
  int unknown_0;
  unsigned char unknown_4;
  char reserved_5[3];
};

struct Track3 {
  int reserved_0;
  unsigned char unknown_4;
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

extern const char SoundPlayer_methods[];
extern const char empty_message_buffer[];

SoundPlayer *SoundPlayer_Create(SoundPlayer *, Engine *);
int SoundPlayer_CheckAudioDevice(SoundPlayer *);
int SoundPlayer_LoadSound(SoundPlayer *, String *, int, int);
AnyData *SoundPlayer_LoadSoundBuffer(SoundPlayer *, AnyData *, int, int);
void SoundPlayer_OnMediaEvent(Player *, int, int, unsigned short *);
void SoundPlayer_OnMediaEvent2(SoundPlayer *, int, int, unsigned short *);
int SoundPlayer_Play(SoundPlayer *, int);
int SoundPlayer_PlayById(SoundPlayer *, unsigned int);
void SoundPlayer_PlayFile(SoundPlayer *, String *);
void SoundPlayer_SetUpMedia(SoundPlayer *);
int SoundPlayer_SetVolume(SoundPlayer *, int);
void SoundPlayer_Stop(Player *);
void SoundPlayer_Stop2(SoundPlayer *);
int SoundPlayer_StopSlot(SoundPlayer2 *, int);
int SoundPlayer_StopSlot2(PlayerView6 *, int);
void SoundPlayer_StopSound(SoundPlayer *, int);
MethodOffsets2 *SoundPlayer_Destroy(SoundPlayer *, int);
int SoundManager_LoadSound(SoundManager *, String *, int, int);
int SoundManager_LoadSoundFromPath(SoundManager *, AnyData *, int, int);
int SoundManager_StopSound(SoundManager *, int);
void SoundManager_UnloadSound(SoundManager *, int);
MethodOffsets2 *SoundManager_Destroy(SoundManager *, int);
int Media_FindClass(Shell *, MediaData2 *, int *);
int Media_GetData(Media *, Vec3 *);
int Media_SetChannelShare(Media *, int);
int Media_SetData(Media *, Vec3 *);
Sound *Sound_Create(Sound *, int);
void Sound_OnMediaNotify(Sound *, MediaNotification *);
int Sound_Destroy(Sound *, int);
int SoundBank_SetSlotData(Sounds2 *, int, int, int);
int SoundBank_SkipSlotBytes(Sounds3 *, int, int);
SoundBuffer *SoundBuffer_Create(SoundBuffer *, Engine *);
int SoundBuffer_Destroy(SoundBuffer *, int);
int AEEMediaUtil_CreateMedia(Shell *, MediaData2 *, MediaOut *);
Entity *PlayAlertSound(Entity *);

#endif
