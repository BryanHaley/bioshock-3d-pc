#ifndef SOFTWARE_RENDERER_H
#define SOFTWARE_RENDERER_H

#include "common.h"
#include "lists.h"
#include "matrices.h"

class RendererBase {
public:
  virtual ~RendererBase();
  virtual int Initialise();
  virtual int Shutdown();
  virtual void BeginFrame();
  virtual int EndFrame();
  virtual void DrawModel(Model *model, int apply_transform);
  virtual int Method6();
  virtual int DrawScaledModel(Model *model, int use_scale);
  virtual int DrawMesh(Mesh *mesh, int argument2, int argument3);
  virtual int Method9();
  virtual int GetWidth();
  virtual int GetHeight();
  virtual void DrawOpaqueMeshes();
  virtual void DrawBlendedMeshes();
  virtual void RenderNode();
  virtual int Begin2D();
  virtual RenderState *End2D();
  virtual int SetTexture(int argument1);
  virtual int SetDepthTest(int argument1, int argument2, int argument3, int argument4);
  virtual int SetDepthWrite(int argument1);
  virtual int SetLighting(int mode);
  virtual int SetNormals(int enabled);
  virtual int SetVertices(int argument1);
  virtual void SetMaterial(Material *material);
  virtual int SetBlendMode(int mode);
  virtual int SetCulling();
  virtual void ResetState();
  virtual int CreateBlankTexture(int *texture_id);
  virtual int Method28();
  virtual int GetModelMatrix();
  virtual int GetViewMatrix();
  virtual int Method31();

  int PartitionByDepth(SortedChild **items, int first, int last);
  void SortByDepth(SortedChild **items, int first, int last);
  void SortChildren(int skip_second_list);

  int reserved_4;
  int green_scale;
  int blue_scale;
  int alpha_scale;
  Log *log;
  GameEngine *engine;
  int triangle_count;
  int reserved_20[2];
  unsigned char offset;
  signed char old_mode;
  unsigned char mode;
  unsigned char enabled;
  unsigned char unknown_2c;
  char reserved_2d[3];
  int unknown_30;
  int unknown_34;
  int unknown_38;
  DrawNode **blended_draw_entries;
  DrawNode **opaque_draw_entries;
  unsigned short unknown_44;
  char reserved_46[2];
  ColourArray unknown_48;
  StringArray string_array_2;
  ItemArray item_array;
  ItemArray item_array_2;
  int reserved_ac[3];
  CameraNode *width;
  int height;
  int bytes_per_pixel;
  int bits_per_pixel;
};

class SoftwareRenderer : public RendererBase {
public:
  virtual ~SoftwareRenderer();
  virtual int Initialise();
  virtual int Shutdown();
  virtual void BeginFrame();
  virtual int EndFrame();
  virtual int GetWidth();
  virtual int GetHeight();
  virtual int Begin2D();
  virtual RenderState *End2D();
  virtual int SetTexture(int argument1);
  virtual int SetDepthTest(int argument1, int argument2, int argument3, int argument4);
  virtual int SetDepthWrite(int argument1);
  virtual int SetLighting(int mode);
  virtual int SetNormals(int enabled);
  virtual int SetVertices(int argument1);
  virtual void SetMaterial(Material *material);
  virtual int SetBlendMode(int mode);
  virtual int Method28();
  virtual int GetModelMatrix();
  virtual int GetViewMatrix();
  virtual int Method31();
#ifdef PC
  virtual int Method32(int x, int y, int colour);
#else
  virtual int Method32();
#endif

  void CreateFrameBuffer(int bits_per_pixel);
  void AddLevelMeshes(Model *level);
  void BuildDrawLists();
  void FreeLevel();
  void FillRect(int left, int top, int right, int bottom, int red, int green, int blue, int alpha);

  int frame_buffer;
  Display *display;
  DeviceBitmap *device_bitmap;
  CameraNode *screen_width;
  int screen_height;
  int reserved_dc;
  DeviceDib *device_dib;
  DepthSurface *depth_surface;
  ColourSurface *colour_surface;
};

struct Block3 {
  int reserved_0[318];
};

struct Axis {
  int axis_x;
  NegatedY *negated_y;
  SumLow *sum_low;
  TwoZSign *two_zsign;
  MethodOwner *direction_x;
  int unknown_14;
  int cosine;
  int two_y_sign;
  int two_y;
  int z_sign;
  int quat_z;
  int x_sign;
  int quat_x;
};

struct CopyData {
  int reserved_0[8509];
};

struct Rotation {
  int methods;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  Block3 *unknown_10;
  int unknown_14;
  int unknown_18;
  CopyData *copy;
  int unknown_20;
  int unknown_24;
  int unknown_28;
  int unknown_2c;
  CopyData *copy_2;
  int unknown_34;
  int unknown_38;
  int unknown_3c;
  int unknown_40;
  unsigned short unknown_44;
  char reserved_46[14];
};

struct Projection {
  int methods;
  int reserved_4[2];
  int unknown_c;
  int reserved_10;
  int unknown_14;
  int reserved_18;
  int unknown_1c;
  int right_scale;
  int reserved_24;
  int unknown_28;
  int right_offset;
  int left_extra;
  int reserved_34;
  int unknown_38;
  int left_w;
  int reserved_40[49];
};

struct LastRow2 {
  int methods;
  int reserved_4;
  int unknown_8;
};

struct LastRow3 {
  int methods;
  int reserved_4;
  int unknown_8;
};

struct Renderer3 {
  int reserved_0[3964];
  int unknown_3df0;
  int unknown_3df4;
  int unknown_3df8;
  int unknown_3dfc;
  int unknown_3e00;
  int reserved_3e04[3];
  int unknown_3e10;
  int unknown_3e14;
  int unknown_3e18;
  int unknown_3e1c;
  int unknown_3e20;
  int reserved_3e24[13];
  int unknown_3e58;
  int unknown_3e5c;
  int unknown_3e60;
  int unknown_3e64;
  int unknown_3e68;
  int unknown_3e6c;
  int reserved_3e70[5];
  int unknown_3e84;
  int unknown_3e88;
  int unknown_3e8c;
  int unknown_3e90;
};

struct Light {
  int reserved_0[3998];
  int unknown_3e78;
  int unknown_3e7c;
};

struct LightSettings {
  int unknown_0;
  int reserved_4[3];
  int unknown_10;
  int reserved_14[10];
  int unknown_3c;
  int reserved_40[3];
  int unknown_4c;
};

struct SlotA {
  int unknown_0;
};

struct SlotB {
  int unknown_0;
};

struct SlotC {
  int unknown_0;
};

struct IDisplay {
  Block88 *unknown_0;
};

struct ClippedVertex {
  int unknown_0;
  int y_c;
  int word;
  int word_2;
  int word_3;
  int word_4;
  int word_5;
  int word_6;
};

struct LightValues {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
};

struct LinearLight {
  int reserved_0[3994];
  int unknown_3e68;
  int unknown_3e6c;
  int unknown_3e70;
  int unknown_3e74;
  int reserved_3e78[4];
  int unknown_3e88;
  int unknown_3e8c;
  int unknown_3e90;
  int unknown_3e94;
  int reserved_3e98[2];
  int unknown_3ea0;
  int unknown_3ea4;
  int unknown_3ea8;
  int value;
  int reserved_3eb0;
  int value_2;
  int value_3;
  int value_4;
};

class RenderContext {
public:
  RenderContext(GameEngine *engine, RenderContext *unused);
  ~RenderContext();

  SoftwareRenderer *renderer;
  RenderState *context;
};

struct Renderer4 {
  int reserved_0[13];
  int is_lighting_enabled;
  int reserved_38[5];
  ClipPoint *vertices;
  Vec3 *normals;
  int reserved_54[35];
  unsigned short vertex_count;
  char reserved_e2[15854];
  Matrix *matrix_stack;
  int matrix_depth;
};

#ifdef PC
struct alignas(4) Indices2 {
#else
struct Indices2 {
#endif
  char reserved_0[1];
  unsigned char unknown_1;
  unsigned char unknown_2;
};

struct Renderer5 {
  int reserved_0[19];
  ClipPoint *vertices;
  int reserved_50[17];
  Indices4 *indices;
  int *culled;
  char reserved_9c[70];
  short index_count;
};

#ifdef PC
struct alignas(4) Indices4 {
#else
struct Indices4 {
#endif
  short first_index;
  unsigned short unknown_2;
  unsigned short unknown_4;
};

struct NormalArray {
  int pointer;
  int reserved_4[13];
  int type;
  int stride;
};

struct Ortho {
  int unknown_0;
  int reserved_4[4];
  int unknown_14;
  int reserved_18[4];
  int unknown_28;
  int reserved_2c;
  int unknown_30;
  int unknown_34;
  int unknown_38;
  int reserved_3c;
  int depth;
  int unknown_44;
  int height;
  int unknown_4c;
  int width;
  int two_low;
};

struct ViewRect {
  int reserved_0;
  int bottom;
  int reserved_8;
  int unknown_c;
};

struct Renderer6 {
  int reserved_0[11];
  int has_texcoords;
  int has_colors;
  int has_normals;
  int reserved_38;
  PositionSource *position_source;
  ColorSource *color_source;
  TexcoordSource *texcoord_source;
  Vec3 *normal_source;
  Positions *positions;
  Normals *normals;
  unsigned int unknown_54;
  int reserved_58;
  int unknown_5c;
  int reserved_60[2];
  int position_components;
  int reserved_6c;
  int position_stride;
  int unknown_74;
  int reserved_78;
  int custom_color_stride;
  int reserved_80;
  int custom_normal_stride;
  int texcoord_components;
  int reserved_8c;
  int custom_texcoord_stride;
  int reserved_94;
  int unknown_98;
  int unknown_9c;
  int reserved_a0[16];
  short vertex_count;
  char reserved_e2[15630];
  int unknown_3df0;
  int unknown_3df4;
  int unknown_3df8;
  int unknown_3dfc;
  int unknown_3e00;
};

struct PositionSource {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
};

struct ColorSource {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
};

struct Renderer7 {
  int reserved_0[13];
  int is_lighting_enabled;
  int reserved_38[5];
  Vertices2 *vertices;
  Vec3 *normals;
  int reserved_54[35];
  unsigned short vertex_count;
  char reserved_e2[15694];
  int unknown_3e30;
  int unknown_3e34;
  int unknown_3e38;
  int reserved_3e3c[5];
  int unknown_3e50;
  int unknown_3e54;
  int shininess;
  int reserved_3e5c[25];
  int unknown_3ec0;
  int unknown_3ec4;
  int unknown_3ec8;
};

struct TexcoordSource {
  int unknown_0;
  int unknown_4;
};

struct Positions {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int alpha_bits;
  int unknown_14;
  int unknown_18;
  int reserved_1c[5];
};

struct Normals {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int reserved_10[8];
};

struct VertexPipeline {
  int reserved_0[11];
  int has_texcoord;
  int has_colour;
  int unused_flag;
  int reserved_38;
  Position2 *position;
  Colour2 *colour;
  Texcoord *texcoord;
  int reserved_48;
  Output *output;
  int reserved_50;
  unsigned int unknown_54;
  int reserved_58;
  int unknown_5c;
  int reserved_60[2];
  int short_size;
  int position_type;
  int position_stride;
  int colour_size;
  int colour_type;
  int colour_stride;
  int reserved_80[2];
  int texcoord_short_size;
  int texcoord_type;
  int texcoord_stride;
  int reserved_94;
  int unknown_98;
  int unknown_9c;
  int reserved_a0[16];
  short vertex_count;
  char reserved_e2[15642];
  int unknown_3dfc;
  int unknown_3e00;
};

struct Position2 {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
};

struct Colour2 {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
};

struct Lighting {
  int unknown_0;
  int unknown_4;
  int new_z;
  int reserved_c;
  int unknown_10;
  int unknown_14;
  int unknown_18;
  int unknown_1c;
  int unknown_20;
};

struct Texcoord {
  int unknown_0;
  int unknown_4;
};

struct Output {
  int unknown_0;
  int unknown_4;
  int byte_z;
  int byte_w;
  int red;
  int unknown_14;
  int unknown_18;
  int reserved_1c[5];
};

struct Renderer8 {
  int reserved_0[19];
  Vec3 *vertices;
  int reserved_50[36];
  unsigned short unknown_e0;
  char reserved_e2[15862];
  Projection2 *projection;
  int unknown_3edc;
};

struct Projection2 {
  int scale_x;
  int reserved_4[4];
  int scale_y;
  int reserved_18[2];
  int skew_x;
  int skew_y;
  int scale_z;
  int unknown_2c;
  OffsetX *offset_x;
  OffsetY *offset_y;
  OffsetZ *offset_z;
  S5373 *unknown_3c;
};

struct AmbientLight {
  int reserved_0[3994];
  int unknown_3e68;
  int unknown_3e6c;
  int unknown_3e70;
  int reserved_3e74[5];
  int unknown_3e88;
  int unknown_3e8c;
  int unknown_3e90;
  int unknown_3e94;
  int reserved_3e98[2];
  int unknown_3ea0;
  int unknown_3ea4;
  int unknown_3ea8;
};

struct Coordinates {
  int screen_y;
  int reserved_4;
  int unknown_8;
};

struct Vertices2 {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int reserved_c;
  unsigned char vertex_color;
  unsigned char second_clamped;
  unsigned char third_clamped;
  char reserved_13[29];
};

struct Mesh {
  Octree *octree;
  int reserved_4[3];
  SecondPoint *second_point;
  int reserved_14[13];
  int *texture;
  Vec3 *points;
  int reserved_50[2];
  Corners *corners;
  int *visible_flags;
  int reserved_60[13];
  Indices2 *indices;
  int *hidden;
  char reserved_9c[10];
  unsigned short unknown_a6;
  char reserved_a8[58];
  short index_count;
  int reserved_e4[12];
  int *base_vertex_data;
  VertexData *vertex_data;
  int reserved_11c;
  TriangleIndex *indices_2;
  int reserved_124;
  int vertex_count;
  short triangle_count;
  char reserved_12e[2];
  int blend_mode;
  int reserved_134;
  CameraNode *scroll_speed_u;
  int scroll_speed_v;
  CameraNode *scroll_u;
  int scroll_v;
  int reserved_148;
  int texture_2;
  char reserved_150[1];
  unsigned char render_flags;
  char reserved_152[38];
  CameraNode *position_x;
  char *position_y;
  char *position_z;
  CameraNode *rotation_x;
  CameraNode *rotation_y;
  CameraNode *rotation_z;
  char *scale_x;
  char *scale_y;
  char *scale_z;
  int is_always_drawn;
  int reserved_1a0;
  Block131 **unknown_1a4;
  unsigned int unknown_1a8;
  int reserved_1ac[2];
  int frame;
  int frame_2;
  int frame_3;
};

struct Bitmap2 {
  int reserved_0[46];
  int pitch;
};

struct Renderer10 {
  int reserved_0[5539];
  short key_colour;
};

struct Bitmap3 {
  int reserved_0[46];
  int pitch;
};

struct Settings {
  int reserved_0[5539];
  short key_color;
};

#ifdef PC
struct alignas(4) Texels {
#else
struct Texels {
#endif
  short unknown_0;
  char pad_2[510];
  unsigned char unknown_200;
};

struct UvStart {
  int unknown_0;
  int reserved_4;
  int unknown_8;
};

struct Texture9 {
  int reserved_0[4];
  short *texels;
  unsigned char *alphas;
  int reserved_18[5];
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
};

struct Bitmap4 {
  int reserved_0[46];
  int pitch;
};

struct TriangleGradientSetup {
  int area;
  int reserved_4[6];
  unsigned char unknown_1c;
  unsigned char unknown_1d;
  unsigned char unknown_1e;
  unsigned char unknown_1f;
  unsigned char unknown_20;
  unsigned char unknown_21;
  signed char unknown_22;
  unsigned char unknown_23;
  unsigned char unknown_24;
  unsigned char unknown_25;
  unsigned char unknown_26;
  unsigned char unknown_27;
  int first_z;
  int second_z;
  int third_z;
  int unknown_34;
  int unknown_38;
  int unknown_3c;
  int unknown_40;
  int unknown_44;
  int unknown_48;
  int unknown_4c;
  int unknown_50;
  int unknown_54;
  int unknown_58;
  int unknown_5c;
  int unknown_60;
  int z_step_x;
  int z_step_y;
  int reserved_6c[3];
  int unknown_78;
  int unknown_7c;
  int unknown_80;
  int unknown_84;
  int unknown_88;
  int third_u_over_w;
  int z_step_x_2;
  int z_step_y_2;
  int unknown_98;
  int unknown_9c;
  int unknown_a0;
  int unknown_a4;
};

struct SetupTriangle {
  int first_x;
  int unknown_4;
  int first_z;
  int reserved_c[2];
  int unknown_14;
  int second_u;
  int reserved_1c[5];
  int second_x;
  int unknown_34;
  int second_z;
  int reserved_3c[2];
  int unknown_44;
  int first_u;
  int reserved_4c[5];
  int third_x;
  int unknown_64;
  int third_z;
  int reserved_6c[2];
  int unknown_74;
  int third_u;
};

struct Vertex2 {
  int reserved_0[2];
  int inverse_w;
  int reserved_c;
  int unknown_10;
  int unknown_14;
  int unknown_18;
  int reserved_1c[5];
};

struct OutCorner {
  int reserved_0[27];
  int inverse_w;
  int reserved_70[2];
  int unknown_78;
  int reserved_7c[2];
  int unknown_84;
};

struct Texture19 {
  int reserved_0[4];
  short *texels;
  unsigned char *alphas;
  int reserved_18[5];
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
};

struct Bitmap5 {
  int reserved_0[46];
  int pitch;
};

struct Texture20 {
  int reserved_0[4];
  short *texels;
  signed char *alpha_map;
  int reserved_18[5];
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
};

struct Texture23 {
  int reserved_0[4];
  short *texels;
  unsigned char *alpha_map;
  int reserved_18[5];
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
};

struct Texture25 {
  int reserved_0[4];
  short *texels;
  unsigned char *alpha_map;
  int reserved_18[5];
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
};

struct Bitmap6 {
  int reserved_0[46];
  int pitch;
};

struct EdgeCoordinates {
  int edge_u;
  int reserved_4;
  int edge_v;
};

struct Bitmap {
  Block140 *unknown_0;
  int reserved_4;
  int pixels;
  int reserved_c[4];
  unsigned char unknown_1c;
  unsigned char unknown_1d;
  char reserved_1e[2];
};

struct DepthRange {
  int unknown_0;
  int unknown_4;
};

struct DepthPointer {
  int unknown_0;
};

struct Renderer12 {
  int reserved_0[4];
  int unknown_10;
  int unknown_14;
  int reserved_18[17];
  int unknown_5c;
  int unknown_60;
  int matrix[160856];
};

struct Dib {
  Block155 *unknown_0;
  int reserved_4;
  unsigned short *unknown_8;
  int reserved_c[2];
  short unknown_14;
  short unknown_16;
};

struct TransformedVertex {
  int x;
  int y;
  int z;
  int reserved_c[4];
  int clip_flags;
  int reserved_20[4];
};

struct TriangleCorner {
  int unknown_0;
  int word;
  int word_2;
  int word_3;
  int word_4;
  int word_5;
  int word_6;
  int word_7;
};

struct StackData {
  int unknown_0;
};

struct ModelVertex {
  short unknown_0;
  short unknown_2;
  short unknown_4;
  char reserved_6[2];
  int unknown_8;
};

struct Entry2 {
  int reserved_0;
  SecondCorner2 *second_corner;
  ThirdCorner *third_corner;
};

struct SecondCorner2 {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
  int reserved_14;
  unsigned char unknown_18;
  unsigned char unknown_19;
  unsigned char unknown_1a;
  char reserved_1b[1];
};

struct ThirdCorner {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
  int reserved_14;
  unsigned char unknown_18;
  unsigned char unknown_19;
  unsigned char unknown_1a;
  char reserved_1b[1];
};

struct ShadedDrawWork {
  int x;
  int third_word;
  int third_word_2;
  int third_word_3;
  int third_word_4;
  int third_word_5;
  int third_word_6;
  int third_word_7;
  int colour_copy;
  int colour_copy_2;
  int colour_copy_3;
  int unknown_2c;
  int x_2;
  int colour_copy_4;
  int colour_copy_5;
  int unknown_3c;
  int unknown_40;
  int depth_of_c;
  int depth_of_b;
  int depth_a;
  int unknown_50;
  int position;
  CameraNode *camera_node;
  CameraNode *camera_node_2;
  long long unknown_60;
  long long unknown_68;
  int reserved_70;
  Vertex *vertex;
  CameraNode *camera_node_3;
  unsigned int *x_pointer;
  char *unknown_80;
  CameraNode *camera_node_4;
};

struct SecondCorner {
  int second_target;
  int second_word;
  int second_word_2;
  int second_word_3;
  int second_word_4;
  int second_word_5;
  int second_word_6;
  int second_word_7;
};

struct SecondCopy {
  unsigned int unknown_0[1];
  int unknown_4;
  int unknown_8;
  int unknown_c;
  Vertex *vertex;
  int unknown_14;
  int unknown_18;
  int unknown_1c;
};

struct Vertex {
  int unknown_0;
  int y;
  int unknown_8;
  int reserved_c[4];
  int flags;
  int reserved_20[4];
};

struct ThirdCopy {
  int unknown_0;
  int third_word;
  int third_word_2;
  int third_word_3;
  int third_word_4;
  int third_word_5;
  int third_word_6;
  int third_word_7;
  int reserved_20[16];
};

#ifdef PC
struct alignas(4) Vertex4 {
#else
struct Vertex4 {
#endif
  short unknown_0;
  short unknown_2;
  short unknown_4;
};

struct ModePair {
  int flat_mode;
  int reserved_4;
  int shift;
};

#ifdef PC
struct alignas(4) Texcoords {
#else
struct Texcoords {
#endif
  char reserved_0[2];
};

struct Renderer13 {
  int reserved_0[19];
  Block205 *unknown_4c;
  int reserved_50[4];
  int unknown_60;
  int reserved_64[12];
  WideIndices *wide_indices;
  int *hidden_flag;
  char reserved_9c[70];
  short index_count;
  int reserved_e4[1951];
  Scratch2 *scratch;
};

#ifdef PC
struct alignas(4) WideIndices {
#else
struct WideIndices {
#endif
  short first_vertex;
  char reserved_2[2];
  unsigned short unknown_4;
};

struct Scratch2 {
  short unknown_0;
  char reserved_2[2];
  short unknown_4;
  char reserved_6[2];
  short unknown_8;
  char reserved_a[2];
};

struct SortedMesh {
  int reserved_0[19];
  ClipPoint *vertices;
  int reserved_50[4];
  int index_type;
  int reserved_64[12];
  Indices3 *indices;
  int *is_solid;
  char reserved_9c[70];
  unsigned short index_count;
};

#ifdef PC
struct alignas(4) Indices3 {
#else
struct Indices3 {
#endif
  unsigned short unknown_0;
  unsigned short unknown_2;
  unsigned short unknown_4;
};

struct ShadedClipWork {
  ClipPoint *vertices;
  int unknown_4;
  int unknown_8;
  int x_product_a;
  int x_high_a;
  int unknown_14;
  int unknown_18;
};

struct Item4 {
  int reserved_0[19];
};

struct Polygon2 {
  ClipPoint *vertices;
  int first_product;
  int unknown_8;
  int z;
  int z_2;
  int z_3;
  int y0_above;
  int x;
  int x_2;
  int base_position;
  long long unknown_28;
  int view_depth;
  long long unknown_34;
  long long unknown_3c;
  int unknown_44;
  int unknown_48;
  char *unknown_4c;
  CameraNode *camera_node;
  int unknown_54;
};

struct Polygon {
  ClipPoint *vertices;
  int cross_low;
  int cross_high;
  int y_product_b;
  int unknown_10;
  int x_product_a;
  int x_high_a;
  int unknown_1c;
  int unknown_20;
};

struct Display {
  Block166 *unknown_0;
};

struct DeviceBitmap {
  Block167 *unknown_0;
};

struct DeviceDib {
  Block168 *unknown_0;
};

struct ColourSurface {
  Block169 *unknown_0;
};

struct DepthSurface {
  Block170 *unknown_0;
};

struct Block41 {
  int unknown_0;
  int reserved_4[17];
  int *unknown_48;
};

struct Block42 {
  int unknown_0;
  int reserved_4[17];
  int *unknown_48;
};

struct Stack {
  int reserved_0;
};

struct RowW {
  int reserved_0[16];
};

struct RowLast {
  int reserved_0[16];
};

struct OffsetX {
  int reserved_0[16];
};

struct OffsetY {
  int reserved_0[16];
};

struct OffsetZ {
  int reserved_0[16];
};

struct Block140 {
  int reserved_0;
  Function callback;
};

struct FirstPoint {
  int first_x;
  int unknown_4;
  int unknown_8;
  int unset_w;
};

struct Corners {
  char reserved_0[1];
  signed char second_index;
  signed char third_index;
};

struct SecondPoint {
  AnyData *angle_x;
  AnyData *angle_x_2;
  int third_z;
  int unknown_c;
  int reserved_10[8];
};

struct Indices5 {
  unsigned short unknown_0;
  short second_index;
  short third_index;
};

struct Block155 {
  int reserved_0;
  Function callback;
};

struct Block166 {
  int reserved_0[7];
  Function callback;
  int reserved_20[9];
};

struct Block167 {
  int reserved_0;
  Function callback;
  Function callback_2;
  int reserved_c[9];
  Function callback_3;
};

struct Block168 {
  int reserved_0;
  Function callback;
};

struct Block169 {
  int reserved_0;
  Function callback;
};

struct Block170 {
  int reserved_0;
  Function callback;
};

struct LevelMesh {
  int reserved_0[76];
  int blend_mode;
  int texture_id;
  int reserved_138[5];
  int texture;
};

struct Block205 {
  int reserved_0[2];
  int unknown_8;
  int reserved_c[9];
};

struct Texture2 {
  int reserved_0[4034];
  int texture;
  signed char type;
  signed char format;
  short height;
  short width;
  char reserved_3f12[2];
  short *pixels;
  int palette;
  int alpha;
  short size_class;
  unsigned char value;
  signed char value_2;
  signed char value_3;
  char reserved_3f25[7];
  MipData *mip_data;
  int reserved_3f30;
  int unknown_3f34;
  Texture2 *texture_2;
  int area_mask;
  int size_mask;
};

struct CachedTexture {
  Block41 *unknown_0;
};

struct OpaqueCachedTexture {
  Block42 *unknown_0;
};

struct TriangleIndex {
  unsigned short unknown_0;
  short unknown_2;
  short unknown_4;
  short unknown_6;
  short unknown_8;
  short unknown_a;
};

struct Renderer2 {
  int reserved_0[12];
  int has_vertex_colors;
  int reserved_34[4];
  TextureCoordinates *texture_coordinates;
  int reserved_48;
  ClipPoint *vertices;
  int reserved_50[4];
  int index_type;
  int reserved_64[12];
  Indices6 *indices;
  int *culled_triangles;
  char reserved_9c[70];
  unsigned short index_count;
  int reserved_e4[3967];
  int viewport_left;
  int viewport_width;
  int viewport_top;
  int viewport_height;
  int reserved_3ef0[1506];
  unsigned short current_texture;
  char reserved_567a[42];
  Function draw_spans;
  int reserved_56a8[128];
  Function set_up_edge;
  int reserved_58ac[128];
  Function advance_edge;
};

struct ThirdVertex {
  int unknown_0;
  int third_word;
  int third_word_2;
  int third_word_3;
  int byte_third_word;
  int third_word_4;
  int third_word_5;
  int third_word_6;
  int byte_third_word_2;
  int third_word_7;
  int third_word_8;
  int third_word_9;
};

struct SecondVertex {
  int unknown_0;
  int second_word;
  int second_word_2;
  int second_word_3;
  int byte_second_word;
  int second_word_4;
  int second_word_5;
  int second_word_6;
  int byte_second_word_2;
  int second_word_7;
  int second_word_8;
  int second_word_9;
};

struct DrawStateData {
  int unknown_0;
  int last_word;
  int last_word_2;
  int last_word_3;
  int last_word_4;
  int unknown_14;
  int last_word_5;
  int last_word_6;
  int last_word_7;
  int last_word_8;
  int unknown_28;
  int last_word_9;
  int unknown_30;
  int unknown_34;
  int unknown_38;
  int unknown_3c;
  Indices6 *indices;
  int unknown_44;
};

struct PieceSecond {
  int unknown_0;
  int middle_word;
  int middle_word_2;
  int middle_word_3;
  int unknown_10;
  int middle_word_4;
  int middle_word_5;
  int middle_word_6;
  int unknown_20;
  int middle_word_7;
  int middle_word_8;
  int middle_word_9;
};

struct Indices6 {
  unsigned short unknown_0;
  unsigned short unknown_2;
  unsigned short unknown_4;
};

struct ClipPoint {
  ClipVertex *x;
  int y;
  int z;
  int w;
  int colour;
  int u;
  int v;
  int first_word;
  int byte_first_word;
  int first_word_2;
  int first_word_3;
  int first_word_4;
};

struct DrawSettings {
  char reserved_0[5];
  unsigned char blend_mode;
};

struct IDisplay_app {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int top_height;
  int reserved_10[20];
};

struct SecondSaved {
  int unknown_0;
  int saved_second_word;
  int saved_second_word_2;
  int saved_second_word_3;
  int saved_second_word_4;
  int unknown_14;
  int saved_second_word_5;
  int saved_second_word_6;
  int saved_second_word_7;
  int saved_second_word_8;
  int unknown_28;
  int saved_second_word_9;
};

struct ThirdSaved {
  int unknown_0;
  int saved_third_word;
  int saved_third_word_2;
  int saved_third_word_3;
  int saved_third_word_4;
  int unknown_14;
  int saved_third_word_5;
  int saved_third_word_6;
  int saved_third_word_7;
  int saved_third_word_8;
  int unknown_28;
  int saved_third_word_9;
};

class BlitImage {
public:
  void Draw();
  int LockScreen();
  void SetPosition(int x, int y);
  void SetScale(int scale_x, int scale_y);
  void SetSize(int width, int height);
  void SetSourceRect(int left, int top, int right, int bottom);

  int x;
  int y;
  int source_x;
  int source_y;
  unsigned short source_width;
  unsigned short source_height;
  int scale_x;
  int scale_y;
  int width;
  int height;
  unsigned short *screen_pixels;
  short screen_width;
  unsigned short screen_height;
  int texture;
  int texture_width;
  int texture_height;
};

struct Texture30 {
  short unknown_0;
  char pad_2[510];
  unsigned char unknown_200;
};

struct EdgeStepper {
  int unknown_0;
  int x_step;
  int top_y;
  int height;
  int reserved_10[14];
  int unknown_48;
  int unknown_4c;
  int unknown_50;
  int unknown_54;
  int unknown_58;
  int unknown_5c;
};

struct TopAttributes {
  int reserved_0[27];
  int unknown_6c;
  int reserved_70[2];
  int unknown_78;
  int reserved_7c[2];
  int unknown_84;
};

class Color {
public:
  int red;
  int green;
  int blue;
  int alpha;
};

struct Slot26 {
  Textures *textures;
};

struct PlanePoint {
  int unknown_0;
  int right_y;
  int left_z;
  int unknown_c;
};

struct CutPoint {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int reserved_c;
  int alpha;
  int unknown_14;
  int unknown_18;
  int reserved_1c[5];
  int unknown_30;
};

struct Indices {
  char reserved_0[1];
  unsigned char unknown_1;
  unsigned char unknown_2;
  char reserved_3[1];
  unsigned short unknown_4;
};

struct FirstCorner {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
  int unknown_14;
  int unknown_18;
  int unknown_1c;
  int unknown_20;
};

struct Work2 {
  int reserved_0[36];
  Indices *indices;
};

struct ClippedPoints {
  int unknown_0;
  int unknown_4;
  int unknown_8;
};

struct DepthLimits {
  int reserved_0[960];
  int unknown_f00;
  int reserved_f04;
};

struct NextPoint {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
  int unknown_14;
  int unknown_18;
  int unknown_1c;
  int unknown_20;
  int unknown_24;
  int unknown_28;
  int unknown_2c;
  int unknown_30;
  int unknown_34;
  int unknown_38;
  int unknown_3c;
  int unknown_40;
  int unknown_44;
  int unknown_48;
};

struct Renderer {
  int reserved_0[19];
  ClipPoint *vertices;
  int reserved_50;
  int vertex_capacity;
  int reserved_58[3];
  int index_capacity;
  int reserved_68[11];
  Indices *indices;
  int *triangle_flags;
  int *vertex_flags;
  int reserved_a0[16];
  unsigned short vertex_count;
  short index_count;
  int reserved_e4[3975];
  int near_depth;
  int far_depth;
};

class TriangleBuffer {
public:
  int ResetLighting();
  void Destroy2(int should_free);

  Vec3 *data;
  signed char *array;
  Texcoords *texcoords;
  int reserved_c;
  TransformedVertex *transformed_vertex;
  int unknown_14;
  unsigned int max_vertices;
  int mode;
  int unknown_20;
  int type;
  int vertex_count;
  int size;
  int type_2;
  int stride;
  int reserved_38[8];
  TriangleIndex *triangle_index;
  int clip_flags;
  int unknown_60;
  Matrix unknown_64;
  unsigned short count;
  unsigned short count_2;
  int reserved_a8[3902];
};

struct Copy {
  int reserved_0[8509];
};

class DrawNode {
public:
  DrawNode();

  void Free(int should_free);

  int mesh;
  Vec3 view_position;
};

struct DrawState {
  int unknown_0;
  int last_word;
  int last_word_2;
  int last_word_3;
  int last_word_4;
  int unknown_14;
  int last_word_5;
  int last_word_6;
  int last_word_7;
  int last_word_8;
  int unknown_28;
  int last_word_9;
  int unknown_30;
  int unknown_34;
  int unknown_38;
  int unknown_3c;
  Indices6 *indices;
  int unknown_44;
};

class RenderState {
public:
  void DrawShadedTriangles(int vertex_total, int unused, RenderContext *software_renderer);
  void DrawTexturedShadedTriangles(int unused, int unused2, RenderContext *software_renderer);
  void InitEdgeRoutines();
  void InitSpanRoutines();
  void LoadIdentity();
  void PopMatrix();
  RenderState *PushMatrix();
  RenderState *SelectRoutines(int capability, int value);
  int TransformVertices(Vec3 *positions, unsigned int count, TransformedVertex *out, int scale_shift, Matrix *matrix);
  void SetEdgeFlag(int flag, int enable);
  RenderState *SetSpanFlag(int flag, int enable);
  int ClipEdgeNear(ClipEdge *edge, ClippedCorner *out, int near_depth);
  int ClipTriangleNear(int corners, ClippedVertex *out, CameraNode *unused);

  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
  int value;
  int unknown_18;
  int unknown_1c;
  int unknown_20;
  int smooth;
  int unknown_28;
  int unknown_2c;
  int draw_enabled;
  int unknown_34;
  int shade_mode;
  TriangleBuffer unknown_3c;
  int reserved_3ddc[4];
  int unknown_3dec;
  int reserved_3df0[5];
  unsigned char texture_format;
  unsigned char mode_2;
  char reserved_3e06[2];
  int unknown_3e08;
  int colour;
  unsigned char blend_source;
  unsigned char blend_destination;
  char reserved_3e12[2];
  MatrixStack *matrix_stack;
  int matrix_mode;
  unsigned char mode_3;
  unsigned char unknown_3e1d;
  unsigned char enabled;
  unsigned char unknown_3e1f;
  int reserved_3e20[4];
  int unknown_3e30;
  int unknown_3e34;
  int unknown_3e38;
  int unknown_3e3c;
  int reserved_3e40[4];
  int unknown_3e50;
  int unknown_3e54;
  int unknown_3e58;
  int unknown_3e5c;
  int unknown_3e60;
  int reserved_3e64[27];
  MatrixStack modelview_stack;
  MatrixStack unknown_3ed8;
  int clip_left;
  CameraNode *texture_width;
  int clip_top;
  int texture_height;
  int view_left;
  int view_right;
  int view_top;
  int view_bottom;
  int near_z;
  int far_z;
  int reserved_3f08[1500];
  unsigned short current_texture;
  char reserved_567a[2];
  int first_id;
  signed char blend_mode;
  char reserved_5681[3];
  int value_2;
  int fixed_scale;
  short unknown_568c;
  char reserved_568e[2];
  unsigned int *table;
  int reserved_5694;
  int is_2d;
  int value_3;
  int mode_4;
  Function span_routine;
  RenderState *render_context;
  int unknown_56ac;
  int unknown_56b0;
  int unknown_56b4;
  int unknown_56b8;
  int unknown_56bc;
  int unknown_56c0;
  int unknown_56c4;
  int unknown_56c8;
  int unknown_56cc;
  int unknown_56d0;
  int unknown_56d4;
  int unknown_56d8;
  int unknown_56dc;
  int unknown_56e0;
  int unknown_56e4;
  int unknown_56e8;
  int unknown_56ec;
  int unknown_56f0;
  int unknown_56f4;
  int unknown_56f8;
  int unknown_56fc;
  int unknown_5700;
  int unknown_5704;
  int unknown_5708;
  int unknown_570c;
  int unknown_5710;
  int unknown_5714;
  int unknown_5718;
  int unknown_571c;
  int unknown_5720;
  int unknown_5724;
  int unknown_5728;
  int unknown_572c;
  int unknown_5730;
  int unknown_5734;
  int unknown_5738;
  int unknown_573c;
  int unknown_5740;
  int unknown_5744;
  int unknown_5748;
  int unknown_574c;
  int unknown_5750;
  int unknown_5754;
  int unknown_5758;
  int unknown_575c;
  int unknown_5760;
  int unknown_5764;
  int unknown_5768;
  int unknown_576c;
  int unknown_5770;
  int unknown_5774;
  int unknown_5778;
  int unknown_577c;
  int unknown_5780;
  int unknown_5784;
  int unknown_5788;
  int unknown_578c;
  int unknown_5790;
  int unknown_5794;
  int unknown_5798;
  int unknown_579c;
  int unknown_57a0;
  int unknown_57a4;
  int unknown_57a8;
  int unknown_57ac;
  int unknown_57b0;
  int unknown_57b4;
  int unknown_57b8;
  int unknown_57bc;
  int unknown_57c0;
  int unknown_57c4;
  int unknown_57c8;
  int unknown_57cc;
  int unknown_57d0;
  int unknown_57d4;
  int unknown_57d8;
  int unknown_57dc;
  int unknown_57e0;
  int unknown_57e4;
  int unknown_57e8;
  int unknown_57ec;
  int unknown_57f0;
  int unknown_57f4;
  int unknown_57f8;
  int unknown_57fc;
  int unknown_5800;
  int unknown_5804;
  int unknown_5808;
  int unknown_580c;
  int unknown_5810;
  int unknown_5814;
  int unknown_5818;
  int unknown_581c;
  int unknown_5820;
  int unknown_5824;
  int unknown_5828;
  int unknown_582c;
  int unknown_5830;
  int unknown_5834;
  int unknown_5838;
  int unknown_583c;
  int unknown_5840;
  int unknown_5844;
  int unknown_5848;
  int unknown_584c;
  int unknown_5850;
  int unknown_5854;
  int unknown_5858;
  int unknown_585c;
  int unknown_5860;
  int unknown_5864;
  int unknown_5868;
  int unknown_586c;
  int unknown_5870;
  int reserved_5874[3];
  int unknown_5880;
  int unknown_5884;
  int reserved_5888[2];
  int unknown_5890;
  int unknown_5894;
  int reserved_5898[2];
  int unknown_58a0;
  int unknown_58a4;
  Function edge_routine;
  int unknown_58ac;
  int unknown_58b0;
  int unknown_58b4;
  int unknown_58b8;
  int unknown_58bc;
  int unknown_58c0;
  int unknown_58c4;
  int unknown_58c8;
  int unknown_58cc;
  int unknown_58d0;
  int unknown_58d4;
  int unknown_58d8;
  int unknown_58dc;
  int unknown_58e0;
  int unknown_58e4;
  int unknown_58e8;
  int reserved_58ec[112];
  Function step_routine;
  int unknown_5ab0;
  int unknown_5ab4;
  int unknown_5ab8;
  int unknown_5abc;
  int unknown_5ac0;
  int unknown_5ac4;
  int unknown_5ac8;
  int unknown_5acc;
  int unknown_5ad0;
  int unknown_5ad4;
  int unknown_5ad8;
  int unknown_5adc;
  int unknown_5ae0;
  int unknown_5ae4;
  int unknown_5ae8;
  int unknown_5aec;
  int reserved_5af0[113];
  int span_set;
  int edge_set;
  unsigned char bits_per_pixel;
  char reserved_5cbd[3];
  int near_limit;
  int height;
};

class RenderTexture {
public:
  int reserved_0[3];
  int unknown_c;
  int unknown_10;
  int unknown_14;
  int reserved_18[5];
  int unknown_2c;
  int unknown_30;
  int key_colour;
  int unknown_38;
};

#ifndef PC
extern const char SoftwareRenderer_methods[];
extern const char ColourArray_methods[];
extern const char RendererBase_methods[];
extern const unsigned int face_area_threshold_low;
extern const int face_area_threshold_high;
extern const long long reciprocal_one;
extern const unsigned int backface_limit_low;
extern const int backface_limit_high;
extern const unsigned int backface_low_shaded;
extern const int backface_high_shaded;
extern const char zero_low[];
extern const int zero_high;
extern const char ortho_template[];
extern const char frustum_template[];
extern const int text_game_requires_you_to;
extern const int text_e_requires_you_to;
extern int reciprocal_table;
extern int focal_length;
extern char screen_corner0[];
extern int table_66;
extern int table_67;
extern int table_68;
extern int table_69;
extern int table_70;
extern unsigned char table_71;
extern unsigned char empty_text_6;
extern unsigned char empty_text_7;
extern char screen_corner1[];
extern int table_72;
extern int table_73;
extern int table_74;
extern int table_75;
extern int table_76;
extern unsigned char table_77;
extern unsigned char empty_text_8;
extern unsigned char empty_text_9;
extern char screen_corner2[];
extern int table_78;
extern int table_79;
extern int table_80;
extern int empty_text_10;
extern int table_81;
extern unsigned char table_82;
extern unsigned char empty_text_11;
extern unsigned char empty_text_12;
extern int graphics_instance;
#endif

void Renderer_BindTexture(int, int);
int Renderer_ClearBuffers(int);
void Renderer_CullTriangles(Renderer5 *);
void Renderer_DeleteTextures(unsigned int, Texture *);
void Renderer_DrawTexturedTriangles(RenderState *, int, TriangleIndex *, SoftwareRenderer *);
RenderState *Renderer_Enable(int);
void Renderer_GenerateTextureIds(unsigned int, Texture *);
void Renderer_ProjectVertices(Renderer8 *);
void Renderer_Scale(int, int, int);
void Renderer_SetClipRect(int, int, int, int);
void Renderer_SetClipRect2(int, int, int, int);
void Renderer_SetColour(int, int, int, int);
void Renderer_SetColourKey(int);
void Renderer_SetDepthTest(int, int, int);
void Renderer_SetDrawOption(int);
void Renderer_SetEffectMode(int);
void Renderer_SetFrustum(int, int, int, int, int, int);
void Renderer_SetHint(int, int);
RenderState *Renderer_SetLight(unsigned int, int, int);
RenderState *Renderer_SetLightValues(unsigned int, int, LightValues *);
RenderState *Renderer_SetMaterialColour(int, int, unsigned int);
void Renderer_SetMaterialVector(int, int, int);
RenderState *Renderer_SetMatrixMode(int);
void Renderer_SetNormalPointer(int, int, int);
void Renderer_SetOrtho(int, int, int, int, int, int);
void Renderer_SetPackedColour(int);
void Renderer_SetShadeMode(int, int);
void Renderer_SetShadeModel(int);
RenderState *Renderer_SetState(int, int, int);
int Renderer_SetTextureImage(int, int, int, int, int, int, int, int, short *);
int *Renderer_SetTextureParameter(int, int, int);
void Renderer_SetUserData(int, int, int, TransformedVertex *);
int Renderer_SetViewSize(int, int);
void Renderer_SortTrianglesByDepth(Renderer13 *);
int *SoftwareRenderer_AddTriangleByteIndexed(Renderer *, int, int, int, int, int, int, int, int, int, int, int, int,
                                             int, int, int, int, int, int, int, int, int, int, int, int, int, int, int,
                                             int, int, int, int);
int *SoftwareRenderer_AddTriangleShortIndexed(Renderer *, int, int, int, int, int, int, int, int, int, int, int, int,
                                              int, int, int, int, int, int, int, int, int, int, int, int, int, int, int,
                                              int, int, int, int);
void SoftwareRenderer_ClipDepthByteIndexed(Renderer *, int);
void SoftwareRenderer_ClipDepthShortIndexed(Renderer *, int);
int SoftwareRenderer_ClipEdge(Renderer *, ClipPoint *, ClipPoint *, LeftSpanEdge *, PlanePoint *, CutPoint *);
void SoftwareRenderer_DrawColoredSpans(TriangleGradients *, LeftEdge *, RightEdge *, Texture9 *, unsigned short *, int,
                                       int, Bitmap4 *);
void SoftwareRenderer_DrawElements(Renderer2 *, int *);
void SoftwareRenderer_DrawFlatColorSpans(TriangleGradients *, LeftEdge *, RightEdge *, unsigned short *, int,
                                         unsigned short *, Bitmap2 *);
void SoftwareRenderer_DrawSpansAlpha(RenderContext *, LeftEdge *, RightEdge *, Texture20 *, unsigned short *, int,
                                     unsigned short *, Entity *);
void SoftwareRenderer_DrawSpansAlphaSolid(RenderContext *, LeftEdge *, RightEdge *, Texture25 *, unsigned short *, int,
                                          unsigned short *, Entity *);
void SoftwareRenderer_DrawSpansKeyed(RenderContext *, LeftEdge *, RightEdge *, Pistol *, Pixels *, Settings *,
                                     DepthBuffer *, Entity *);
void SoftwareRenderer_DrawSpansLitAlpha(RenderContext *, LeftEdge *, RightEdge *, Texture23 *, unsigned short *, int,
                                        unsigned short *, Entity *);
void SoftwareRenderer_DrawSpansPalettedKeyed(TriangleGradients *, LeftEdge *, RightEdge *, Pistol *, unsigned short *,
                                             Renderer10 *, int, Bitmap3 *);
void SoftwareRenderer_DrawSpansPerspective(RenderContext *, LeftEdge *, RightEdge *, Pistol *, short *, int, int,
                                           Entity *);
void SoftwareRenderer_DrawSpansTinted(RenderContext *, LeftEdge *, RightEdge *, Pistol *, short *, int, int, Entity *);
void SoftwareRenderer_DrawSplitTriangle(Triangle *, Renderer2 *, int *, int, int, int);
void SoftwareRenderer_DrawTintedAlphaSpans(TriangleGradients *, LeftEdge *, RightEdge *, Texture19 *, unsigned short *,
                                           int, unsigned short *, Bitmap5 *);
void SoftwareRenderer_DrawTriangle(Triangle *, Renderer2 *, int *, int, int, int);
void SoftwareRenderer_FillSpans(int, LeftEdge *, RightEdge *, unsigned short *, int, int, Entity *);
int SoftwareRenderer_LightVertices(Renderer7 *);
Renderer6 *SoftwareRenderer_LoadVertices(Renderer6 *, int, int, unsigned short *);
void SoftwareRenderer_TransformVertices(Renderer4 *);
void SoftwareRenderer_Destroy(SoftwareRenderer *, int);
RenderState *Render_Disable(int);
RenderState *Render_DisableClientState(int);
void Render_DrawElements(int, int, int, TriangleIndex *);
int Render_IsTextureName(int);
void Render_Rotate(unsigned int, int, int, int);
RenderState *Render_SetBlendFunction(int, int, int);
void Render_SetColourPointer(int, int, int, int *);
void Render_SetDrawMode(int);
void Render_SetTexCoordPointer(int, int, int, ByteTextureCoords *);
void Render_SetVertexCount(int);
void Render_SetVertexPointer(int, int, int, Vec3 *);
void Render_Translate(int, int, int);
void Graphics_CallDriver(int, int, int, int, int);
void Graphics_CallDriverFive(int, int, int, int, int);
void Graphics_CallDriverSix(int, int, int, int, int, int);
void Graphics_CopyTextureImage(int, int, int, int, int, int, int, int);
void Graphics_DrawWithNineArguments(int, int, int, int, int, int, int, int, int);
void Graphics_DrawWithSixArguments(int, int, int, int, int, int);
void Graphics_ReadPixels(int, int, int, int, int, int, int);
void Graphics_SetColourKey(int, int, unsigned int, int);
void Graphics_UpdateTextureImage(int, int, int, int, int, int, int, int, int);
BlitImage *BlitImage_Create(BlitImage *);
void Display_CallBlit(int, int, int, int, int, int, int, int, int);
void Display_ClearToBlack(Display *);
int Display_DrawText(IDisplay *, int, int, int, int, int, int, int);
int Display_SetColor(IDisplay *, int, int);
void Mesh_FindFrontFaces(Mesh *);
void Mesh_FindFrontFacesLargeIndexed(Mesh *);
void Mesh_MarkOffscreenTriangles(Mesh *);
void Mesh_SortTrianglesByDepth(SortedMesh *);
RendererBase *RendererBase_Create(RendererBase *, GameEngine *);
int Triangles_PartitionByDepth(int, int, int *, int *);
void Triangles_QuickSort(int, int, int *, int *);
void BlendRect(int, unsigned short *, int, int, int, int, int, int);
void CallDisplayMethod(int, int, int, int, int, int, int, int);
Color *Color_Create(Color *, int, int, int, int);
void EdgeStepper_Setup(EdgeStepper *, Attributes *, ClipPoint *, int, int);
RenderState *EnableClientState(int);
RenderState *RenderState_Create(RenderState *);
void RenderTexture_Initialise(RenderTexture *);
void SetScreenQuadCorners(int);
void SetSharedDrawValue(int);
void TriangleGradientSetup_Compute(TriangleGradientSetup *, SetupTriangle *);
VertexPipeline *VertexPipeline_FetchVertices(VertexPipeline *, int, int, unsigned short *);

#endif
