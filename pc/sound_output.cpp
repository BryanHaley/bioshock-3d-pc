// Plays the game's sounds through SDL.

#include "sound_output.h"
#include "music.h"
#include "speech.h"

#include <SDL3/SDL.h>

static SDL_AudioStream *output;
static bool is_music_playing;
static int game_volume = 100;
static int master_volume = 100;

static void ApplyVolume() { SDL_SetAudioStreamGain(output, game_volume * master_volume / 10000.0f); }

// SDL asks for more sound from another thread, with the stream locked.
static void SDLCALL ContinueMusic(void *, SDL_AudioStream *stream, int needed, int) {
  float block[MUSIC_BLOCK * 2];
  while (is_music_playing && needed > 0) {
    if (Music_Continue(block)) {
      SDL_PutAudioStreamData(stream, block, sizeof(block));
      needed -= (int)sizeof(block);
    } else {
      is_music_playing = false;
      SDL_FlushAudioStream(stream);
    }
  }
}

bool SoundOutput_Open() {
  SDL_AudioSpec format = {SDL_AUDIO_F32, 2, MUSIC_RATE};
  output = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &format, ContinueMusic, NULL);
  if (output == NULL) {
    return false;
  }
  ApplyVolume();
  return SDL_ResumeAudioStreamDevice(output);
}

void SoundOutput_Close() {
  SDL_DestroyAudioStream(output);
  output = NULL;
}

void SoundOutput_Play(const unsigned char *data, int size) {
  if (output == NULL) {
    return;
  }
  SoundOutput_Stop();
  if (Speech_IsSpeech(data, size)) {
    SDL_AudioSpec format = {SDL_AUDIO_S16, 1, SPEECH_RATE};
    std::vector<short> samples = Speech_Decode(data, size);
    SDL_SetAudioStreamFormat(output, &format, NULL);
    SDL_PutAudioStreamData(output, samples.data(), (int)(samples.size() * sizeof(samples[0])));
    SDL_FlushAudioStream(output);
  } else if (Music_IsMusic(data, size)) {
    SDL_AudioSpec format = {SDL_AUDIO_F32, 2, MUSIC_RATE};
    SDL_LockAudioStream(output);
    SDL_SetAudioStreamFormat(output, &format, NULL);
    Music_Start(data, size);
    is_music_playing = true;
    SDL_UnlockAudioStream(output);
  }
}

void SoundOutput_Stop() {
  if (output != NULL) {
    SDL_LockAudioStream(output);
    is_music_playing = false;
    SDL_ClearAudioStream(output);
    SDL_UnlockAudioStream(output);
  }
}

void SoundOutput_Pause(bool is_paused) {
  if (output != NULL) {
    is_paused ? SDL_PauseAudioStreamDevice(output) : SDL_ResumeAudioStreamDevice(output);
  }
}

// Without a sound card, every sound is over at once.
bool SoundOutput_IsFinished() {
  if (output == NULL) {
    return true;
  }
  SDL_LockAudioStream(output);
  bool is_finished = !is_music_playing && SDL_GetAudioStreamAvailable(output) <= 0;
  SDL_UnlockAudioStream(output);
  return is_finished;
}

void SoundOutput_SetGameVolume(int volume) {
  game_volume = volume;
  ApplyVolume();
}

void SoundOutput_SetMasterVolume(int volume) {
  master_volume = volume;
  ApplyVolume();
}
