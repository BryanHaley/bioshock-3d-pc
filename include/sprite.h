#ifndef SPRITE_H
#define SPRITE_H

#include "common.h"
#include "collision.h"
#include "texture.h"

struct Sprite {
  int methods;
  int reserved_4[31];
  int x;
  CameraNode *camera_node;
  char *z;
  Vec3 position;
  int reserved_98[3];
  int unknown_a4;
  Engine *engine;
  int reserved_ac[4];
  unsigned char unknown_bc;
  char reserved_bd[3];
  int unknown_c0;
  int unknown_c4;
  int unknown_c8;
  int unknown_cc;
  int unknown_d0;
  int unknown_d4;
  int unknown_d8;
  int unknown_dc;
  int *texture;
  int unknown_e4;
  int is_cached;
  int reserved_ec;
};

struct Quad {
  int methods;
  Vec3 vertices;
  Vec3 vertex_1;
  Vec3 vertex_2;
  Vec3 vertex_3;
  int unknown_34;
  int red;
  int green;
  int blue;
  int reserved_44[3];
  int unknown_50;
  int reserved_54[3];
  int unknown_60;
  int reserved_64[3];
  int unknown_70;
  Vec3 position;
  CameraNode *rotation_x;
  CameraNode *rotation_y;
  CameraNode *rotation_z;
  int reserved_8c[3];
  Vec3 scale;
  int unknown_a4;
  Engine *engine;
  LevelView *renderer;
  int unknown_b0;
  int is_translate_first;
  int is_blended;
  unsigned char blend_mode;
  char reserved_bd[3];
  int texture_coords;
  int v_top;
  int u_right;
  int v_bottom;
  int u_far_right;
  int unknown_d4;
  int u_far_right_2;
  int unknown_dc;
  Quad *texture;
  int reserved_e4;
  int is_cached;
  ByteStream *width;
  int height;
  CameraNode *camera_node;
  int scroll_v;
  int reserved_fc[2];
  int next_frame;
};

struct TexturedQuad {
  int methods;
  int reserved_4[40];
  int unknown_a4;
  int reserved_a8[3];
  int unknown_b4;
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
  BoundingBox coder;
};

struct ByteTextureCoords {
  unsigned char unknown_0;
  unsigned char unknown_1;
  unsigned char unknown_2;
  unsigned char unknown_3;
  unsigned char unknown_4;
  unsigned char unknown_5;
  unsigned char unknown_6;
  unsigned char unknown_7;
};

struct Frame {
  int *unknown_0;
};

struct StepU {
  int reserved_0[13];
  int du;
  int reserved_38;
  int dv;
};

struct EdgeRight {
  int unknown_0;
  int right_x;
};

struct Texture3 {
  int reserved_0[4];
  short *colors;
  unsigned char *transparency;
  int reserved_18[5];
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
};

struct Surface {
  int reserved_0[46];
  int pitch;
};

struct Colour {
  int red;
  int green;
  int blue;
  int alpha;
};

struct Position6 {
  int x;
  CameraNode *camera_node;
  char *z;
};

struct SpriteSheet {
  Quad *sprite;
  int reserved_4[28];
  int unknown_74;
  int reserved_78[61];
  int unknown_16c;
};

struct MethodTable {
  int reserved_0[19];
  int method_offset;
  int reserved_50[8];
  int colour_offset;
  int reserved_74[2];
  int depth_offset;
};

struct AnimatedSprite {
  int reserved_0[29];
  int unknown_74;
  int unknown_78;
  int unknown_7c;
  int reserved_80[10];
  Engine *engine;
  int reserved_ac[5];
  int unknown_c0;
  int unknown_c4;
  int unknown_c8;
  int unknown_cc;
  int unknown_d0;
  int unknown_d4;
  int unknown_d8;
  int unknown_dc;
  int reserved_e0[3];
  int frame_count;
  Textures frames;
};

extern const char Quad_methods[];
extern const char TexturedQuad_methods[];
extern const char empty_text_2[];
extern const char empty_text_3[];
extern const char table_52[];

Quad *Quad_Create(Quad *, Engine *);
Quad *Quad_CreateWithoutEngine(Quad *);
int Quad_ColourToByte(Quad *, unsigned int);
void Quad_DrawSolid(Quad *);
void Quad_LoadTexture(Quad *, String *, int);
void Quad_MoveTo(Quad *, Vec3 *);
void Quad_Render(Quad *);
void Quad_SetAlpha(Quad *, int);
void Quad_SetColour(Quad *, int, int, int, int);
void Quad_SetCorners(Quad *, Vec3 *, Vec3 *, Vec3 *, Vec3 *);
void Quad_SetRect(Quad *, int, int, unsigned int, unsigned int);
void Quad_SetScale(Quad *, int, int, int);
void Quad_SetTranslation(Quad *, int, int, int);
void Quad_Transform(Quad *, MatrixData *);
void Quad_UpdateTextureCoords(Quad *);
Quad *Quad_Destroy(Quad *, int);
Sprite *Sprite_Create(Sprite *, Engine *);
void Sprite_BlendSpanRows(StepU *, Edge *, EdgeRight *, Texture3 *, unsigned short *, int, int, Surface *);
void Sprite_GetPosition(Position *, AdamSprite *);
void Sprite_LoadTexture(Sprite *, String *, int);
Quad *Sprite_Render(Quad *, int);
void Sprite_RenderAnimated(Quad *);
void Sprite_RenderScrolling(Quad *);
Vec3 *Sprite_SetPosition(Quad *, int, int);
void Sprite_SetSize(Quad *, int, int, int, int);
void Sprite_SetTextureRect(Quad *, int, int, int, int);
Quad *Sprite_Destroy(Sprite *, int);
TexturedQuad *TexturedQuad_Create(TexturedQuad *, Engine *);
TexturedQuad *TexturedQuad_CreateEmpty(TexturedQuad *);
Quad *TexturedQuad_Destroy(TexturedQuad *, int);
void AnimatedSprite_Load(AnimatedSprite *, AnyData *);
void AnimatedSprite_SetPosition(Sprite *, int, CameraNode *, char *);
void SpriteSheet_SelectRect(SpriteSheet *, Quad *, int, int, int, int);

#endif
