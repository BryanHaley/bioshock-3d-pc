// Plays a recorded game without a window, to compare it with the original.

#include "replay.h"

#include "phone.h"

#include <stdio.h>

// The recordings were made with this start of the random numbers.
const unsigned int RECORDED_SEED = 0x12345678;

static unsigned long long GetChecksum(const PhonePicture &picture) {
  unsigned long long checksum = 0xcbf29ce484222325ull;
  const unsigned char *data = (const unsigned char *)picture.pixels;
  for (int i = 0; i < picture.width * picture.height * 2; i++) {
    checksum = (checksum ^ data[i]) * 0x100000001b3ull;
  }
  return checksum;
}

int Replay_Run(const char *assets, const char *saves, const char *script, const char *result, int scale, int width,
               int height) {
  // The phone that made the recordings needed this long for a turn and for each picture.
  const int TURN_MICROSECONDS = 1000;
  const int PICTURE_MICROSECONDS = 33333;
  long long clock = 0;
  int step_count;
  unsigned long long last = 0;

  Phone_SetView(scale, width, height, 0);
  FILE *input = fopen(script, "r");
  FILE *output = fopen(result, "w");
  if (input == NULL || output == NULL || fscanf(input, "%d", &step_count) != 1 ||
      !Phone_LoadModule(std::string(assets) + "/bio3d.mod") || !Phone_Start(assets, saves, RECORDED_SEED)) {
    return 1;
  }
  int key_step = -1;
  int key;
  int is_down;
  bool has_key = fscanf(input, "%d %d %d", &key_step, &key, &is_down) == 3;
  bool is_running = true;
  for (int step = 0; step < step_count && is_running; step++) {
    while (has_key && key_step <= step) {
      Phone_SetKey(key, is_down != 0);
      has_key = fscanf(input, "%d %d %d", &key_step, &key, &is_down) == 3;
    }
    int old_count = Phone_GetPictureCount();
    is_running = Phone_Run((unsigned int)(clock / 1000));
    clock += TURN_MICROSECONDS + (Phone_GetPictureCount() - old_count) * PICTURE_MICROSECONDS;
    unsigned long long checksum = GetChecksum(Phone_GetPicture());
    if (checksum != last || step == 0) {
      fprintf(output, "%d %016llx\n", step, checksum);
      last = checksum;
    }
  }
  fclose(input);
  fclose(output);
  return 0;
}
