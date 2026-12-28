// What the player can change about the PC version.
#ifndef SETTINGS_H
#define SETTINGS_H

#include <string>

const int NORMAL_FIELD_OF_VIEW = 60;
const int WIDEST_FIELD_OF_VIEW = 100;
const int SHARPEST_PICTURE = 6;

struct PlayerSettings {
  int window_width = 1280;
  int window_height = 720;
  int is_fullscreen = 0;
  int picture_scale = 3;
  int is_smooth = 0;
  int field_of_view = NORMAL_FIELD_OF_VIEW;
  int volume = 80;
};

PlayerSettings Settings_Load(const std::string &path);
bool Settings_Save(const std::string &path, const PlayerSettings &settings);

#endif
