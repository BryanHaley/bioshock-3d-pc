#ifndef CUTSCENE_H
#define CUTSCENE_H

#include "common.h"

struct Cutscene {
  int methods;
  Images **images;
  int images_size;
  int images_capacity;
  int images_grow_by;
  int reserved_14;
  int image_count;
  unsigned char scene_index;
  char reserved_1d[3];
  Scenes2 *scenes;
  int is_finished;
  Cutscene *scene_frame;
  int is_scene_done;
  int reserved_30[68];
  unsigned char scene_count;
  char reserved_141[3];
  int shake_counter;
  int shake_strength;
  int sprite_width;
  int unknown_150;
  int reserved_154;
  int unknown_158;
  int reserved_15c[18];
  int is_scrolling_down;
  int is_scrolling_up;
  int reserved_1ac[6];
  int fade_alpha;
  int reserved_1c8[100];
  int unknown_358;
  int reserved_35c[92];
  Quad *top_bar;
  Quad *bottom_bar;
  Quad *overlay;
  Quad *background;
  Background *background_2;
  int reserved_4e0[3];
  int is_overlay_visible;
  int is_resizing;
  int unknown_4f4;
  int brightness;
  CameraNode *draw_x;
  char *draw_y;
  int reserved_504;
  unsigned char cutscene_number;
  char reserved_509[3];
};

struct Tenenbaum {
  int methods;
  int reserved_4[14];
  int is_active;
  int reserved_40[10];
  int position;
  int right;
  int facing;
  int is_solid;
  int reserved_78[50];
  int is_visible;
  int is_playing;
  AnimatedModel *scene_model;
  AnimatedModel *animated_model;
};

struct Entry4 {
  int reserved_0[107];
  int unknown_1ac;
  int reserved_1b0[99];
  int unknown_33c;
};

struct Background {
  int reserved_0[46];
  int unknown_b8;
};

struct ImageSlot {
  Images *images;
};

struct Actor {
  int reserved_0;
  int scale_y;
  int reserved_8;
  unsigned char action_count;
  char reserved_d[3];
  Images *sprite;
  int reserved_14[5];
  Actions *actions;
};

struct Images {
  int reserved_0[30];
  int unknown_78;
  int reserved_7c[15];
  int unknown_b8;
};

struct TextBox {
  int unknown_0;
  int reserved_4[9];
  int unknown_28;
};

struct Video {
  int reserved_0;
  Block115 *unknown_4;
  int reserved_8[5];
  Block116 *unknown_1c;
};

struct CutsceneActor {
  int x;
  int y;
  int reserved_8;
  unsigned char action_count;
  char reserved_d[3];
  Quad *sprite;
  int reserved_14[5];
  CutsceneAction *actions;
};

struct CutsceneAction {
  int start_frame;
  int end_frame;
  unsigned char type;
  char reserved_9[3];
  int finish_frame;
  int resets_position;
  int is_new;
  int scroll_limit;
  int scroll_speed;
  int reserved_20;
  int target_alpha;
  int fade_step;
  int start_alpha;
  int reserved_30[4];
  int size_limit;
  int size_step;
  int width;
  char *height;
  CameraNode *origin_x;
  char *origin_y;
  int shake_strength;
  int shake_decay;
  unsigned char shake_mode;
  char reserved_61[3];
  int is_steady_shake;
  int repeats_shake;
  int is_moving_forward;
  int is_moving_back;
  int forward_speed;
  int forward_distance;
  int back_speed;
  int back_distance;
  int moved_distance;
  unsigned char frame_count;
  char reserved_89[3];
  Frames *frames;
  int unknown_90;
};

struct PositionY {
  int y;
  int reserved_4[2];
  Block145 *unknown_c;
};

struct Scale {
  int unknown_0;
  int reserved_4[2];
  Block147 *unknown_c;
};

struct Block115 {
  Block194 *unknown_0;
};

struct Block116 {
  int reserved_0;
  unsigned char unknown_4;
};

struct Block145 {
  int reserved_0[30];
  int y;
};

struct PositionDown {
  int reserved_0[16384];
};

struct Block147 {
  int reserved_0[30];
  int unknown_78;
};

struct Block181 {
  TrackEntries *entries;
  unsigned char unknown_4;
  char reserved_5[3];
};

struct Scenes {
  S5486 *unknown_0;
  unsigned char unknown_4;
  char reserved_5[3];
};

struct Scenes2 {
  CutsceneActor *actors;
  unsigned char actor_count;
  char reserved_5[3];
};

struct Block194 {
  int reserved_0[8];
  Function callback;
};

struct CutsceneData {
  int reserved_0;
  Images **images;
  int unknown_8;
  int reserved_c[2];
  int unknown_14;
  int unknown_18;
  unsigned char unknown_1c;
  char reserved_1d[3];
  Block181 *unknown_20;
  int unknown_24;
  int unknown_28;
  int unknown_2c;
  int reserved_30[68];
  unsigned char unknown_140;
  char reserved_141[907];
  int *unknown_4cc;
  int *unknown_4d0;
  int *unknown_4d4;
  int *unknown_4d8;
  int *unknown_4dc;
  int reserved_4e0[2];
  int *unknown_4e8;
};

struct Layer {
  int reserved_0[3];
  unsigned char unknown_c;
  char reserved_d[27];
  Commands *commands;
  int reserved_2c[67];
};

struct Commands {
  int reserved_0;
};

struct Command {
  int reserved_0[2];
  unsigned char unknown_8;
  char reserved_9[131];
  TrackEntries *entries;
};

struct Point2 {
  AnyData *angle_x;
  AnyData *angle_x_2;
  int z;
};

struct Copy2 {
  AnyData *angle_x;
  AnyData *angle_x_2;
  int z;
};

struct TrackData {
  int reserved_0[34];
  Vec3 *offset;
  int count;
  int capacity;
  int unknown_94;
  Entity *unknown_98;
  short unknown_9c;
  short mode;
};

struct Cinematic {
  int reserved_0[7];
  unsigned char scene_id;
  char reserved_1d[3];
  Scenes *scenes;
  int reserved_24;
  int frame;
  int reserved_2c[72];
  char *unknown_14c;
  int reserved_150[21];
  int scroll_up;
  int scroll_down;
  int reserved_1ac[4];
  int shimmer;
  int reserved_1c0[195];
  Quad *fade_quad;
  Quad *bar_quad;
  Quad *box_quad;
  Quad *border_sprite;
  int reserved_4dc;
  int blink_counter;
  int box_y;
  int reserved_4e8;
  int unknown_4ec;
  int unknown_4f0;
  int unknown_4f4;
  int unknown_4f8;
  CameraNode *camera_node;
  char *unknown_500;
  int reserved_504;
  unsigned char phase;
  char reserved_509[3];
  int unknown_50c;
  int blink_count;
};

struct SubtitleBlock {
  int reserved_0[34];
  unsigned char unknown_88;
  char reserved_89[3];
  S4428 *unknown_8c;
  int reserved_90;
};

struct Line2 {
  int reserved_0[2];
  int alpha;
  char *source;
  short is_shown;
  short end_frame;
  int unknown_14;
  int is_shown_2;
};

extern const char Cutscene_methods[];
extern const char Tenenbaum_methods[];

Cutscene *Cutscene_Create(Cutscene *);
void Cutscene_Load(Cutscene *, char *);
Cutscene *Cutscene_PlaySounds(Cutscene *, AnyData *);
void Cutscene_Update(Cutscene *, unsigned int);
void Cutscene_UpdateAction(Cutscene *, CutsceneActor *, CutsceneAction *);
Images **Cutscene_Destroy(Cutscene *, int);
Images **Cutscene_DestroyImageList(Cutscene *, int);
Tenenbaum *Tenenbaum_Create(Tenenbaum *, char *);
int Tenenbaum_HandleMessage(Tenenbaum *, EntityMessage *);
int Tenenbaum_Render(Tenenbaum *);
int Tenenbaum_Reset(void);
int Tenenbaum_Update(Tenenbaum *);
void Tenenbaum_UpdateFloorHeight(void);
Quad *Tenenbaum_Destroy(Tenenbaum *, int);
void Cinematic_DrawSubtitles(Cinematic *, SubtitleBlock *, int);
void Cinematic_Render(Cinematic *, AnyData *);
Vec3 *CutscenePath_AddPoint(Path *, Point2 *, int);
void CutscenePath_SetTrackTarget(Path *, char *, int, int);
Quad *CutsceneCue_Destroy(int, int);
void CutsceneData_Free(CutsceneData *);
BoundingBox *CutsceneStep_Create(BoundingBox *);
int CutsceneText_Destroy(int, int);
int Video_Pause(Video *);

#endif
