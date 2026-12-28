// Fits the phone's upright screen into a picture of any shape.

#include "view.h"

#include <algorithm>

int picture_scale = 1;
int picture_width = SCREEN_WIDTH;
int picture_height = SCREEN_HEIGHT;
int extra_field_of_view = 0;
float scene_zoom = 1;
int repeated_edge = 0;
int hands_right = 0;
int hands_down = 0;
bool is_drawing_hands = false;
HudPlace hud_place = {HUD_MIDDLE, HUD_MIDDLE};

void View_Measure(int scale, int window_width, int window_height, int *width, int *height) {
  // More than this would only make strips that nobody can play in.
  const int LONGEST = 4;
  window_height = std::max(window_height, 1);
  window_width = std::clamp(window_width, 1, window_height * LONGEST);
  window_height = std::min(window_height, window_width * LONGEST);

  *width = SCREEN_WIDTH * scale;
  *height = SCREEN_HEIGHT * scale;
  if (window_width * SCREEN_HEIGHT > window_height * SCREEN_WIDTH) {
    *width = std::max(*width, *height * window_width / window_height & ~1);
  } else {
    *height = std::max(*height, *width * window_height / window_width & ~1);
  }
}

void View_SetShape(int scale, int window_width, int window_height) {
  picture_scale = scale;
  View_Measure(scale, window_width, window_height, &picture_width, &picture_height);
}

static int GetStart(HudSide side, int room) { return side == HUD_START ? 0 : side == HUD_END ? room : room / 2; }

int View_GetLeft() { return GetStart(hud_place.across, picture_width - SCREEN_WIDTH * picture_scale); }
int View_GetTop() { return GetStart(hud_place.down, picture_height - SCREEN_HEIGHT * picture_scale); }

int View_PlaceX(int x) {
  if (scene_zoom != 1) {
    return (int)(picture_width / 2 + (x - SCREEN_WIDTH / 2) * picture_scale * scene_zoom);
  }
  return View_GetLeft() + x * picture_scale;
}

int View_PlaceY(int y) {
  const float SCENE_MIDDLE = 133.5f;
  if (scene_zoom != 1) {
    return (int)(picture_height / 2 + (y - SCENE_MIDDLE) * picture_scale * scene_zoom);
  }
  return View_GetTop() + y * picture_scale;
}

SceneView::SceneView() {
  const float SCENE_HEIGHT = 125;
  const float MOST_CUT_OFF = 1.15f;
  float wide_zoom = (float)picture_width / (SCREEN_WIDTH * picture_scale);
  float high_zoom = picture_height / (SCENE_HEIGHT * picture_scale);
  if (wide_zoom > 1) {
    scene_zoom = std::min(std::max(wide_zoom, high_zoom), wide_zoom * std::min(MOST_CUT_OFF, wide_zoom));
  }
}

void View_FitBox(int *left, int *top, int *right, int *bottom) {
  bool is_wide = *left <= 0 && *right >= SCREEN_WIDTH;
  bool is_high = *top <= 0 && *bottom >= SCREEN_HEIGHT;
  bool reaches_top = is_wide && *top <= 0 && *bottom > 0;
  bool reaches_bottom = is_wide && *bottom >= SCREEN_HEIGHT && *top < SCREEN_HEIGHT;
  bool reaches_left = is_high && *left <= 0 && *right > 0;
  bool reaches_right = is_high && *right >= SCREEN_WIDTH && *left < SCREEN_WIDTH;

  *left = is_wide || reaches_left ? 0 : View_PlaceX(*left);
  *right = is_wide || reaches_right ? picture_width : View_PlaceX(*right);
  *top = is_high || reaches_top ? 0 : View_PlaceY(*top);
  *bottom = is_high || reaches_bottom ? picture_height : View_PlaceY(*bottom);
}

void View_PlaceHands(float smaller) {
  // The arms end this far from the middle of the phone's screen.
  const float ARM_LENGTH = 212;
  float across = picture_width / 2 - ARM_LENGTH * picture_scale * smaller;
  float down = picture_height / 2 - SCREEN_HEIGHT / 2 * picture_scale * smaller;
  hands_right = std::max(0, (int)across);
  hands_down = std::max(0, (int)down);
}

static int Mirror(int position, int size) {
  int place = position % (size * 2);
  if (place < 0) {
    place += size * 2;
  }
  return place < size ? place : size * 2 - 1 - place;
}

int View_Mirror(int position, int size) {
  if (position >= 0 && position < size) {
    return position;
  } else if (repeated_edge > 0) {
    return Mirror(position < 0 ? position : position - size, repeated_edge * picture_scale);
  }
  // Leaves out the outermost dot, which is often a frame that would show as a line.
  int place = Mirror(position, size);
  return std::clamp(place, picture_scale, std::max(picture_scale, size - 1 - picture_scale));
}
