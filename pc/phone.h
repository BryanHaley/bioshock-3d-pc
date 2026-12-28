// The phone that the game thinks it runs on: its screen, keys, files, clock and sounds.
#ifndef PHONE_H
#define PHONE_H

#include <string>

// The screen size the game's menus were made for.

// The phone's key codes.
enum PhoneKey {
  PHONE_0 = 0xe021,
  PHONE_1,
  PHONE_2,
  PHONE_3,
  PHONE_4,
  PHONE_5,
  PHONE_6,
  PHONE_7,
  PHONE_8,
  PHONE_9,
  PHONE_STAR,
  PHONE_POUND,
  PHONE_CLEAR = 0xe030,
  PHONE_UP,
  PHONE_DOWN,
  PHONE_LEFT,
  PHONE_RIGHT,
  PHONE_SELECT,
  PHONE_SOFT_LEFT,
  PHONE_SOFT_RIGHT
};

// Reads the game's constants out of its module.
bool Phone_LoadModule(const std::string &path);

// Turns the phone on and starts the game. Set the view first.
bool Phone_Start(const std::string &assets, const std::string &saves, unsigned int random_seed);

// Gives the game its turn, with the time in milliseconds. Returns false once the game has ended.
bool Phone_Run(unsigned int time);

// Changes how sharp the picture is, its shape, and how wide the player sees, at any time between turns.
void Phone_SetView(int scale, int window_width, int window_height, int extra_degrees);

bool Phone_IsPlaying();

void Phone_SetKey(int key, bool is_down);
void Phone_Pause(bool is_paused);

// Saves the game before the program closes.
void Phone_End();

// What's on the screen, 16 bits per dot.
struct PhonePicture {
  const unsigned short *pixels;
  int width;
  int height;
};
PhonePicture Phone_GetPicture();

// How often the game has shown a new picture.
int Phone_GetPictureCount();

#endif
