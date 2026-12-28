// How the picture is drawn. The game's own code uses these.
//
// The game lays everything out for the phone's screen of 240 by 320. We put that layout in the middle of a picture of
// any shape, let the 3D view and the backgrounds go on to the edges, and move parts of the HUD to the edge they belong
// to.
#ifndef VIEW_H
#define VIEW_H

const int SCREEN_WIDTH = 240;
const int SCREEN_HEIGHT = 320;

// How many times sharper than the phone's the picture is.
extern int picture_scale;

// The size of the whole picture, in dots.
extern int picture_width;
extern int picture_height;

// How much wider than normal the player sees, in degrees.
extern int extra_field_of_view;

// The size of a picture that fills the window, in dots.
void View_Measure(int scale, int window_width, int window_height, int *width, int *height);

void View_SetShape(int scale, int window_width, int window_height);

// Where the phone's screen starts inside the picture, in dots.
int View_GetLeft();
int View_GetTop();

// Turns a box on the phone's screen into dots. A box as wide or high as the screen goes on to the picture's edges.
void View_FitBox(int *left, int *top, int *right, int *bottom);

// Where a dot of the picture comes from in an image that goes on past its edges, there and back again.
int View_Mirror(int position, int size);

// How much of an image's left edge is repeated past both sides, on the phone's screen. 0 mirrors all of it.
extern int repeated_edge;

// How far the player's hands are moved, in dots, so that nobody sees where the arms end.
extern int hands_right;
extern int hands_down;
void View_PlaceHands(float smaller);

// While this exists, 3D models are drawn as the player's hands.
extern bool is_drawing_hands;

// How much larger pictures and boxes are drawn than their place on the phone's screen. Only the story's scenes use it.
extern float scene_zoom;

// Where a place on the phone's screen is in the picture, in dots.
int View_PlaceX(int x);
int View_PlaceY(int y);

// While this exists, the wide pictures of the story's scenes fill the window.
class SceneView {
public:
  SceneView();
  ~SceneView() { scene_zoom = 1; }
};

enum HudSide { HUD_MIDDLE, HUD_START, HUD_END };

struct HudPlace {
  HudSide across;
  HudSide down;
};

extern HudPlace hud_place;

// Everything drawn while this exists belongs to this side of the picture.
class HudAnchor {
public:
  HudAnchor(HudSide across, HudSide down) : old_place(hud_place) { hud_place = {across, down}; }
  ~HudAnchor() { hud_place = old_place; }

private:
  HudPlace old_place;
};

#endif
