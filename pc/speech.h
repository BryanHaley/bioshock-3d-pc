// Decodes the game's sound effects.
#ifndef SPEECH_H
#define SPEECH_H

#include <vector>

const int SPEECH_RATE = 8000;

bool Speech_IsSpeech(const unsigned char *data, int size);
std::vector<short> Speech_Decode(const unsigned char *data, int size);

#endif
