// Plays the game's sounds: speech-coded effects and MIDI music, one at a time as on the phone.
#ifndef SOUND_OUTPUT_H
#define SOUND_OUTPUT_H

bool SoundOutput_Open();
void SoundOutput_Close();

void SoundOutput_Play(const unsigned char *data, int size);
void SoundOutput_Stop();
void SoundOutput_Pause(bool is_paused);
bool SoundOutput_IsFinished();

// The volume that the game asks for and the one from our own settings, both 0 to 100.
void SoundOutput_SetGameVolume(int volume);
void SoundOutput_SetMasterVolume(int volume);

#endif
