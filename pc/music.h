// Plays the game's MIDI music.
#ifndef MUSIC_H
#define MUSIC_H

const int MUSIC_RATE = 44100;

// How much is made at a time.
const int MUSIC_BLOCK = 64;

bool Music_IsMusic(const unsigned char *data, int size);

void Music_Start(const unsigned char *data, int size);

// Makes the next block, left and right taking turns. Returns false after the end.
bool Music_Continue(float *output);

#endif
