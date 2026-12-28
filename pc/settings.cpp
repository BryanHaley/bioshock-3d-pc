// Keeps the player's settings in a text file.

#include "settings.h"

#include <algorithm>
#include <stdio.h>
#include <string.h>

struct SettingName {
  const char *name;
  int PlayerSettings::*value;
  int lowest;
  int highest;
};

static const SettingName names[] = {
    {"window_width", &PlayerSettings::window_width, 240, 16384},
    {"window_height", &PlayerSettings::window_height, 320, 16384},
    {"fullscreen", &PlayerSettings::is_fullscreen, 0, 1},
    {"picture_scale", &PlayerSettings::picture_scale, 1, SHARPEST_PICTURE},
    {"smooth", &PlayerSettings::is_smooth, 0, 1},
    {"field_of_view", &PlayerSettings::field_of_view, NORMAL_FIELD_OF_VIEW, WIDEST_FIELD_OF_VIEW},
    {"volume", &PlayerSettings::volume, 0, 100},
};

PlayerSettings Settings_Load(const std::string &path) {
  PlayerSettings settings;
  char name[64];
  int value;

  FILE *file = fopen(path.c_str(), "r");
  if (file == NULL) {
    return settings;
  }
  while (fscanf(file, " %63[^= ] = %d", name, &value) == 2) {
    for (const SettingName &setting : names) {
      if (strcmp(setting.name, name) == 0) {
        settings.*setting.value = std::clamp(value, setting.lowest, setting.highest);
      }
    }
  }
  fclose(file);
  return settings;
}

bool Settings_Save(const std::string &path, const PlayerSettings &settings) {
  FILE *file = fopen(path.c_str(), "w");
  if (file == NULL) {
    return false;
  }
  for (const SettingName &setting : names) {
    fprintf(file, "%s = %d\n", setting.name, settings.*setting.value);
  }
  return fclose(file) == 0;
}
