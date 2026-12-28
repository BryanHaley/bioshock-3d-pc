#ifndef SPRITE_H
#define SPRITE_H

#include "common.h"
#include "texture.h"

class Quad {
public:
  Quad(GameEngine *engine);
  Quad();
  virtual ~Quad() {
    Quad *result;

    Array_Destruct((int)this + 100, (int)&vertex_2.z, -16, (int)ColourSlot_Destroy);
    result = (Quad *)Array_Destruct((int)&vertex_3, (int)this - 8, -12, (int)PointSlot_Destroy);
  }

  virtual int Initialise(BaseEngine *argument1);
  virtual void Render();

  void MoveTo(Vec3 *point);
  void SetAlpha(int alpha);
  void SetColour(int red, int green, int blue, int alpha);
  void SetCorners(Vec3 *corner_a, Vec3 *corner_b, Vec3 *corner_c, Vec3 *corner_d);
  void SetRect(int x, int y, unsigned int width, unsigned int height);
  void SetScale(int x, int y, int z);
  void SetTranslation(int x, int y, int z);
  void Transform(MatrixData *matrix);
  void UpdateTextureCoords();
  Texture *SpriteRender(int rotate);
  void RenderAnimated();
  void RenderScrolling();
  void SetSize(int x, int y, int width, int height);
  void SetTextureRect(int left, int top, int right, int bottom);

  Vec3 vertices;
  Vec3 vertex_1;
  Vec3 vertex_2;
  Vec3 vertex_3;
  int du;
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
  Vec3 position_2;
  Vec3 scale;
  int unknown_a4;
  GameEngine *engine;
  SoftwareRenderer *renderer;
  int unknown_b0;
  int is_translate_first;
  int is_blended;
  unsigned char blend_mode;
  char reserved_bd[3];
};

class TexturedQuad : public Quad {
public:
  TexturedQuad(GameEngine *engine);
  TexturedQuad();
  virtual ~TexturedQuad();
  virtual void Render();
  virtual void LoadTexture(String *name, int use_cache);
  virtual void SetEightValues(int value_a, int value_b, int value_c, int value_d, int value_e, int value_f, int value_g,
                              int value_h);

  int ColourToByte(unsigned int value);
  void SetPosition(int x, CameraNode *y, char *z);

  int reserved_c0;
  int v_top;
  int u_right;
  int v_bottom;
  int u_far_right;
  int screen_width;
  int u_far_right_2;
  int value_h;
  Texture *texture;
  int unknown_e4;
  int is_cached;
};

class Sprite : public TexturedQuad {
public:
  Sprite(GameEngine *engine) : TexturedQuad(engine) { unknown_a4 = 1; }

  virtual ~Sprite();
  virtual void LoadTexture(String *name, int use_cache);

  int width;
  int height;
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
  BaseEngine *engine;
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

#ifndef PC
extern const char Quad_methods[];
extern const char TexturedQuad_methods[];
extern const char empty_text_2[];
extern const char empty_text_3[];
extern const char table_52[];
#endif

void Sprite_BlendSpanRows(Sprite *, Edge *, EdgeRight *, Texture3 *, unsigned short *, int, int, Surface *);
void Sprite_GetPosition(Position *, Sprite *);
Vec3 *Sprite_SetPosition(Quad *, int, int);
void AnimatedSprite_Load(AnimatedSprite *, AnyData *);
void SpriteSheet_SelectRect(SpriteSheet *, Quad *, int, int, int, int);

#endif
