#ifndef TRIANGLE_DRAWING_H
#define TRIANGLE_DRAWING_H

#include "common.h"

struct NewVertex {
  int methods;
  int unknown_4;
  int new_z;
  int unknown_c;
  int unknown_10;
  int unknown_14;
  int reserved_18;
};

struct NextRight {
  int methods;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
  int unknown_14;
  int reserved_18;
};

struct Block7 {
  Block14 *methods;
  int reserved_4[8];
};

struct Block14 {
  NewVertex *new_vertex;
  int reserved_4[2];
};

struct Block15 {
  NextTop *next_top;
};

struct Block16 {
  NewVertex *new_vertex;
};

struct Block17 {
  NextRight *next_right;
};

struct NextTop {
  int methods;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
  int unknown_14;
  int reserved_18;
};

struct Crossing {
  int crossing_x;
  int unknown_4;
  int unknown_8;
  int reserved_c[2];
  int unknown_14;
  int unknown_18;
  int reserved_1c[5];
};

struct Limit {
  int unknown_0;
  int limit_y;
  int reserved_8[10];
};

struct BlueEdge {
  int left_blue;
  int reserved_4[3];
  int left_depth;
};

struct Renderer9 {
  int reserved_0[5539];
  short see_through;
};

struct Palette2 {
  short unknown_0;
  char pad_2[510];
  unsigned char unknown_200;
};

struct LaterValues {
  int green;
  int reserved_4;
  int blue;
  int reserved_c[7];
  int left_depth;
};

struct ColourKey {
  int reserved_0[5539];
  short transparent_colour;
};

struct State3 {
  int reserved_0[5539];
  short transparent_colour;
};

struct Texture4 {
  int reserved_0[4];
  short *colours;
  signed char *alphas;
  int reserved_18[5];
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
};

struct Texture5 {
  int reserved_0[4];
  short *colours;
  unsigned char *alphas;
  int reserved_18[5];
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
};

struct Texture6 {
  int reserved_0[4];
  short *pixels;
  signed char *alpha_map;
  int reserved_18[5];
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
};

struct Texture7 {
  int reserved_0[4];
  short *texels;
  unsigned char *alpha_texels;
  int reserved_18[5];
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
};

struct Texture8 {
  int reserved_0[4];
  short *texels;
  signed char *alphas;
  int reserved_18[5];
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
};

struct Texture10 {
  int reserved_0[4];
  short *texels;
  signed char *alphas;
  int reserved_18[5];
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
};

struct Texture11 {
  int reserved_0[4];
  short *texels;
  unsigned char *alphas;
  int reserved_18[5];
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
};

struct Texture12 {
  int reserved_0[4];
  short *texels;
  signed char *alpha_texels;
  int reserved_18[5];
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
};

struct Texture13 {
  int reserved_0[4];
  short *texels;
  unsigned char *alphas;
  int reserved_18[5];
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
};

struct TriangleGradients {
  int area;
  int u0;
  int u1;
  int u2;
  int v0;
  int v1;
  int v2;
  unsigned char red0;
  unsigned char red1;
  unsigned char red2;
  unsigned char green0;
  unsigned char green1;
  unsigned char green2;
  unsigned char blue0;
  unsigned char blue1;
  unsigned char blue2;
  unsigned char unknown_25;
  unsigned char unknown_26;
  unsigned char unknown_27;
  int z0;
  int z1;
  int z2;
  int du_dx;
  int du_dy;
  int dv_dx;
  int dv_dy;
  int dred_dx;
  int dred_dy;
  int dgreen_dx;
  int dgreen_dy;
  int dblue_dx;
  int dblue_dy;
  int unknown_5c;
  int unknown_60;
  int dz_dx;
  int dz_dy;
  int reserved_6c[3];
  int u_over_z0;
  int u_over_z1;
  int u_over_z2;
  int v_over_z0;
  int v_over_z1;
  int v_over_z2;
  int perspective_dz_dx;
  int perspective_dz_dy;
  int du_over_z_dx;
  int du_over_z_dy;
  int dv_over_z_dx;
  int dv_over_z_dy;
  int reserved_a8[2];
  int z_step;
  int z_cross;
  int y1;
  int y0;
  int x0_from_x2;
  int x1_from_x2;
};

struct DepthSpanGradients {
  int reserved_0[13];
  int u_step;
  int reserved_38;
  int v_step;
  int reserved_40[9];
  int depth_step;
};

struct Texture14 {
  int reserved_0[4];
  short *colours;
  signed char *alphas;
  int reserved_18[5];
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
};

struct ScreenTriangle {
  int x0;
  int y0;
  int z0;
  int reserved_c;
  int unknown_10;
  int u0;
  int v0;
  int reserved_1c[2];
  int red0;
  int green0;
  int blue0;
  int x1;
  int y1;
  int z1;
  int reserved_3c;
  int unknown_40;
  int u1;
  int v1;
  int reserved_4c[2];
  int red1;
  int green1;
  int blue1;
  int x2;
  int y2;
  int z2;
  int reserved_6c;
  int unknown_70;
  int u2;
  int v2;
  int reserved_7c;
  int first_product;
  int red2;
  int green2;
  int blue2;
};

struct Triangle2D {
  int first_x;
  int unknown_4;
  int first_depth;
  int reserved_c[9];
  int second_x;
  int unknown_34;
  int second_depth;
  int reserved_3c[9];
  int third_x;
  int unknown_64;
  int third_depth;
};

struct State4 {
  int reserved_0[5539];
  short transparent_colour;
};

struct LeftStart {
  int left_green;
  int reserved_4;
  int left_blue;
};

struct Texture15 {
  int reserved_0[4];
  short *texels;
  unsigned char *alpha_texels;
  int reserved_18[5];
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
};

struct Texture16 {
  int reserved_0[4];
  short *texels;
  signed char *alphas;
  int reserved_18[5];
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
};

struct Texture17 {
  int reserved_0[4];
  short *texels;
  unsigned char *alpha_map;
  int reserved_18[5];
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
};

struct SpanGradients {
  int reserved_0[36];
  int w_step;
  int reserved_94;
  int u_step;
  int reserved_9c;
  int v_step;
};

struct SpanEdge {
  int left_x;
  int left_step;
  int unknown_8;
  int unknown_c;
  int left_u;
  int left_u_step;
  int left_v;
  int left_v_step;
  int tint_red;
  int reserved_24;
  int tint_green;
  int reserved_2c;
  int tint_blue;
  int reserved_34[3];
  int left_depth;
  int left_depth_step;
  int left_w;
  int left_w_step;
  int left_u_2;
  int left_u_step_2;
  int left_v_2;
  int left_v_step_2;
};

struct Texture18 {
  int reserved_0[4];
  short *colours;
  signed char *alphas;
  int reserved_18[5];
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
};

struct ScreenVertex {
  int reserved_0[2];
  int z;
  int reserved_c[2];
  int u;
  int v;
  int reserved_1c[5];
};

struct Column {
  int reserved_0[27];
  int z;
  int reserved_70[2];
  int u_over_z;
  int reserved_7c[2];
  int v_over_z;
};

struct Texture21 {
  int reserved_0[4];
  short *pixels;
  unsigned char *alpha_map;
  int reserved_18[5];
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
};

struct Texture22 {
  int reserved_0[4];
  short *texels;
  signed char *alpha_texels;
  int reserved_18[5];
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
};

struct Steps {
  int reserved_0[13];
  int u_step;
  int reserved_38;
  int v_step;
  int reserved_40;
  int red_dx;
  int reserved_48;
  int green_dx;
  int reserved_50;
  int blue_dx;
  int reserved_58;
  int alpha_dx;
  int reserved_60;
  int depth_dx;
  int reserved_68[10];
  int w_step;
  int reserved_94;
  int u_step_2;
  int reserved_9c;
  int v_step_2;
};

struct Texture24 {
  int reserved_0[4];
  short *pixels;
  signed char *alpha_map;
  int reserved_18[5];
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
};

struct LeftEdge {
  int left_x;
  int left_x_step;
  int unknown_8;
  int unknown_c;
  int left_u;
  int left_u_step;
  int left_v;
  int left_v_step;
  int left_red;
  int left_red_step;
  int left_green;
  int left_green_step;
  int left_blue;
  int left_blue_step;
  int alpha_value;
  int alpha_edge_step;
  int left_depth;
  int left_depth_step;
  int left_inv_w;
  int left_inv_w_step;
  int left_u_over_w;
  int u_row_step;
  int left_v_over_w;
  int v_row_step;
};

struct LeftSpanEdge {
  int left_x;
  int left_step;
  int unknown_8;
  int row_count;
  int row_u;
  FirstCorner *first_corner;
  int row_v;
  int v_row_step;
  int left_red;
  int red_step;
  int left_green;
  int green_step;
  int left_blue;
  int blue_step;
  int left_alpha;
  int alpha_step;
  int row_depth;
  int depth_step;
  int row_w;
  int w_row_step;
  int row_u_2;
  int u_row_step;
  int row_v_2;
  int v_row_step_2;
};

struct Texture26 {
  int reserved_0[4];
  short *pixels;
  signed char *alpha_map;
  int reserved_18[5];
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
};

struct Pixels2 {
  short unknown_0;
};

struct DepthBuffer {
  unsigned short unknown_0;
};

struct ColourBuffer {
  int reserved_0;
};

struct Renderer11 {
  int reserved_0[5539];
  short key_colour;
};

struct EdgeValues {
  int unknown_0;
  int reserved_4;
  int unknown_8;
};

struct RightEdge {
  int unknown_0;
  int right_x_step;
};

struct TriangleBuffer {
  int reserved_0[4];
  int vertices;
  int reserved_14;
  int max_vertices;
  int reserved_1c;
  int unknown_20;
  int reserved_24;
  int unknown_28;
  int reserved_2c[12];
  int clip_flags;
  int reserved_60[17];
  short vertex_count;
  short index_count;
};

struct ClipEdge {
  int unknown_0;
  int y;
  int unknown_8;
  int u;
  int v;
  int red;
  int green;
  int reserved_1c;
  int unknown_20;
  int y_2;
  int unknown_28;
  int u_2;
  int v_2;
  int red_2;
  int green_2;
};

struct Tail {
  int blue;
  int reserved_4[7];
  int blue_2;
};

struct ClippedCorner {
  int unknown_0;
  int unknown_4;
  int near_depth;
  int corner_tail;
  int reserved_10[4];
};

struct CornerTail {
  int reserved_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

struct Triangle {
  int unknown_0;
  int first_y;
  int first_word;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 normal;
  int unknown_30;
  int second_y;
  int second_word;
  int second_word_2;
  int second_word_3;
  int second_u;
  int second_word_4;
  int second_word_5;
  int second_word_6;
  int second_word_7;
  int unknown_58;
  int second_word_8;
  int unknown_60;
  int third_y;
  int third_word;
  int third_word_2;
  int third_word_3;
  int third_u;
  int third_word_4;
  int third_word_5;
  int third_word_6;
  int third_word_7;
  int unknown_88;
  int third_word_8;
  int reserved_90[56];
};

struct EdgeState {
  int reserved_0[8];
  int edge_storage;
  EdgeState *edge_state;
};

struct TestArguments {
  Bounds *bounds;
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
  int edge;
  Bounds *bounds_2;
};

struct EdgeArguments {
  Triangle *triangle;
  Bounds *bounds;
  int unknown_8;
  int unknown_c;
  int unknown_10;
  int unknown_14;
  int unknown_18;
  int unknown_1c;
  int edge;
};

struct ClipVertex {
  int x;
  int y;
  int z;
  int u;
  int v;
  int clip_flags;
  unsigned char red;
  unsigned char green;
  unsigned char blue;
  char reserved_1b[1];
};

struct NextClipVertex {
  int x;
  int y;
  int z;
  int u;
  int v;
  int clip_flags;
  unsigned char red;
  unsigned char green;
  unsigned char blue;
  char reserved_1b[1];
};

struct ClipEdgeVertex {
  int x;
  int y;
  int z;
  int u;
  int v;
  int clip_flags;
  unsigned char red;
  unsigned char green;
  unsigned char blue;
  char reserved_1b[1];
};

struct Test {
  Triangle *triangle;
  Bounds *bounds;
  int unknown_8;
  int unknown_c;
  int unknown_10;
  int unknown_14;
  int unknown_18;
  int unknown_1c;
  int unknown_20;
  Bounds *bounds_2;
  int reserved_28;
};

struct Block68 {
  int reserved_0[16];
};

struct Block70 {
  int reserved_0[16];
};

struct EdgePoint {
  int unknown_0;
  int top_y;
  int unknown_8;
};

struct TriangleEdge {
  int x;
  int x_step;
  int y;
  int height;
  int reserved_10[15];
  int area_low;
  int area_high;
  int long_dy;
  int long_dx;
  int draw_mode;
};

struct Gradients {
  int area;
  int first_u;
  int second_u;
  int third_u;
  int first_v;
  int second_v;
  int third_v;
  unsigned char first_red;
  unsigned char second_red;
  unsigned char third_red;
  unsigned char first_green;
  unsigned char second_green;
  unsigned char third_green;
  unsigned char first_blue_word;
  unsigned char second_blue_word;
  signed char unknown_24;
  unsigned char unknown_25;
  char reserved_26[2];
  int unknown_28;
  int unknown_2c;
  int unknown_30;
  int u_step;
  Block68 *unknown_38;
  int v_step;
  Block70 *unknown_40;
  int red_step;
  int unknown_48;
  int green_step;
  int unknown_50;
  int blue_step;
  int unknown_58;
  int alpha_step;
  S4464 *unknown_60;
  int depth_step;
  int unknown_68;
  int reserved_6c[9];
  int inv_w_step;
  int unknown_94;
  int u_over_w_step;
  int unknown_9c;
  int v_over_w_step;
  int unknown_a4;
  int reserved_a8[2];
};

struct ShadedEdge {
  int unknown_0;
  int step_x;
  int top_y;
  int rows;
  int reserved_10[4];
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
};

struct Edge {
  int left_x;
  int x_step;
  int top_y;
  int height;
  int row_u;
  int row_du;
  int row_v;
  int row_dv;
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
  int unknown_4c;
  int unknown_50;
  int unknown_54;
  int unknown_58;
  int unknown_5c;
};

struct Triangle2 {
  int reserved_0[7];
  unsigned char unknown_1c;
  char reserved_1d[2];
  unsigned char unknown_1f;
  char reserved_20[2];
  unsigned char unknown_22;
  char reserved_23[2];
  unsigned char unknown_25;
  char reserved_26[30];
  int unknown_44;
  S4488 *unknown_48;
  int unknown_4c;
  S4489 *unknown_50;
  int unknown_54;
  S4490 *unknown_58;
  int unknown_5c;
  S4491 *unknown_60;
  int unknown_64;
  int unknown_68;
  int reserved_6c[9];
  int unknown_90;
  S4487 *unknown_94;
  int unknown_98;
  S4485 *unknown_9c;
  int unknown_a0;
  S4486 *unknown_a4;
};

struct TopVertex {
  int reserved_0[10];
  int unknown_28;
  int reserved_2c[16];
  int unknown_6c;
  int reserved_70[2];
  int unknown_78;
  int reserved_7c[2];
  int unknown_84;
};

struct Triangle3 {
  int reserved_0[7];
  unsigned char unknown_1c;
  char reserved_1d[2];
  unsigned char unknown_1f;
  char reserved_20[2];
  unsigned char unknown_22;
  char reserved_23[2];
  unsigned char unknown_25;
  char reserved_26[30];
  int unknown_44;
  S4503 *unknown_48;
  int unknown_4c;
  S4504 *unknown_50;
  int unknown_54;
  S4505 *unknown_58;
  int unknown_5c;
  S4506 *unknown_60;
  int reserved_64[11];
  int unknown_90;
  S4502 *unknown_94;
  int unknown_98;
  S4500 *unknown_9c;
  int unknown_a0;
  S4501 *unknown_a4;
};

struct TexturedEdge {
  int unknown_0;
  int step_x;
  int top_y;
  int rows;
  int reserved_10[4];
  int unknown_20;
  int unknown_24;
  int unknown_28;
  int unknown_2c;
  int unknown_30;
  int unknown_34;
  int reserved_38[2];
  int unknown_40;
  int unknown_44;
  int unknown_48;
  int unknown_4c;
  int unknown_50;
  int unknown_54;
  int unknown_58;
  int unknown_5c;
};

struct TopValues {
  int reserved_0;
  int unknown_4;
  int reserved_8[2];
  int unknown_10;
  int reserved_14[5];
  int unknown_28;
  int reserved_2c[16];
  int unknown_6c;
  int reserved_70[2];
  int unknown_78;
  int reserved_7c[2];
  int unknown_84;
};

struct Attributes {
  int reserved_0;
  int unknown_4;
  int reserved_8[2];
  int unknown_10;
  int reserved_14[5];
  int unknown_28;
  int reserved_2c[25];
  int unknown_90;
  S4523 *unknown_94;
  int unknown_98;
  S4521 *unknown_9c;
  int unknown_a0;
  S4522 *unknown_a4;
};

extern const unsigned int sign_limit_low;
extern const int sign_limit_high;
extern const unsigned int affine_area_limit_low;
extern const int affine_area_limit_high;
extern const short table_50;
extern int text_ure_s_already_loaded;
extern int clip_top;
extern int clip_bottom;
extern int clip_left;
extern int clip_right;
extern char clip_polygon[];
extern char clip_polygon_next[];
extern int clip_polygon_third;
extern int clip_polygon_first;
extern char clip_output[];
extern char clip_output_next[];

int Triangle_ContainsPoint(int, int, int, int, int, int, int, int);
void Triangle_FillAlphaDepth(Steps *, LeftEdge *, RightEdge *, Texture26 *, unsigned short *, int, unsigned short *,
                             SoftwareRenderer *);
void Triangle_FillBlended(int, LeftEdge *, RightEdge *, unsigned short *, int, int, SoftwareRenderer *);
void Triangle_FillGradient(Steps *, LeftEdge *, RightEdge *, short *, int, int, SoftwareRenderer *);
void Triangle_FillKeyed(Steps *, LeftEdge *, RightEdge *, Pistol *, unsigned short *, State4 *, int,
                        SoftwareRenderer *);
void Triangle_FillKeyedDepth(Steps *, LeftEdge *, RightEdge *, Pistol *, Screen *, State3 *, DepthBuffer *,
                             SoftwareRenderer *);
void Triangle_FillLitAlpha(Steps *, LeftEdge *, RightEdge *, Texture21 *, unsigned short *, int, int,
                           SoftwareRenderer *);
void Triangle_FillLitAlphaDepth(Steps *, LeftEdge *, RightEdge *, Texture24 *, unsigned short *, int, unsigned short *,
                                SoftwareRenderer *);
void Triangle_FillTinted(Steps *, LeftEdge *, RightEdge *, Pistol *, short *, int, int, SoftwareRenderer *);
void Triangle_FillTintedAlpha(Steps *, LeftEdge *, RightEdge *, Texture6 *, unsigned short *, int, int,
                              SoftwareRenderer *);
int Triangle_IsFrontFacing(int);
void Triangle_Render(Triangle *);
void Triangle_SetUpEdge(Edge *, Triangle3 *, ClipPoint *, int, int);
void TriangleDrawer_FillColourFadeDepth(Gradients *, LeftEdge *, RightEdge *, unsigned short *, int, unsigned short *,
                                        Entity *);
void TriangleDrawer_FillHalfTransparentDepth(Gradients *, LeftEdge *, RightEdge *, Pistol *, Pixels *, ColourKey *,
                                             DepthBuffer *, Entity *);
void TriangleDrawer_FillPerspective(Gradients *, LeftEdge *, RightEdge *, Pistol *, short *, int, int, Entity *);
void TriangleDrawer_FillPerspectiveAlpha(Gradients *, LeftEdge *, RightEdge *, Texture15 *, unsigned short *, int, int,
                                         Entity *);
void TriangleDrawer_FillPerspectiveShadedAlpha(Gradients *, LeftEdge *, RightEdge *, Texture22 *, unsigned short *, int,
                                               int, Entity *);
void TriangleDrawer_FillPerspectiveShadedDepth(Gradients *, LeftEdge *, RightEdge *, Pistol *, short *, int,
                                               unsigned short *, Entity *);
void TriangleDrawer_FillPerspectiveTextured(Gradients *, LeftEdge *, RightEdge *, Pistol *, Pixels2 *, int,
                                            DepthBuffer *, Entity *);
void TriangleDrawer_FillShadedAlphaDepth(Gradients *, LeftEdge *, RightEdge *, Texture12 *, unsigned short *, int,
                                         unsigned short *, Entity *);
void TriangleDrawer_FillShadedPremultipliedDepth(Gradients *, LeftEdge *, RightEdge *, Texture7 *, unsigned short *,
                                                 int, unsigned short *, Entity *);
void DrawSpans_FlatAlphaDepth(Steps *, LeftSpanEdge *, Vec3 *, unsigned short *, int, unsigned short *, Entity *);
void DrawSpans_PerspectiveTexturedShaded(Steps *, LeftSpanEdge *, Vec3 *, Pistol *, short *, int, int, Entity *);
void DrawSpans_ShadedAlpha(Steps *, LeftSpanEdge *, Vec3 *, unsigned short *, int, int, Entity *);
void DrawSpans_ShadedDepth(Steps *, LeftSpanEdge *, Vec3 *, short *, int, unsigned short *, Entity *);
void DrawSpans_TexturedDepth(Steps *, LeftSpanEdge *, Vec3 *, Pistol *, Screen *, int, DepthBuffer *, Entity *);
void DrawSpans_TexturedShadedAlpha(Steps *, LeftSpanEdge *, Vec3 *, Texture10 *, unsigned short *, int, int, Entity *);
void DrawSpans_TexturedShadedAlphaDepth(Steps *, LeftSpanEdge *, Vec3 *, Texture11 *, unsigned short *, int,
                                        unsigned short *, Entity *);
void Span_DrawAlpha(Gradients *, LeftEdge *, RightEdge *, Texture4 *, unsigned short *, int, int, Entity *);
void Span_DrawAlphaDepth(DepthSpanGradients *, SpanEdge *, RightEdge *, Texture14 *, unsigned short *, int,
                         unsigned short *, Entity *);
void Span_DrawAlphaTinted(Gradients *, LeftEdge *, RightEdge *, Texture5 *, unsigned short *, int, int, Entity *);
void Span_DrawFlatColour(int, LeftEdge *, RightEdge *, short *, int, int, Entity *);
void Span_DrawPalettedDepthKeyed(Gradients *, LeftEdge *, RightEdge *, Pistol *, Pixels *, Renderer9 *, DepthBuffer *,
                                 Entity *);
void Span_DrawPerspectiveAlphaTinted(SpanGradients *, SpanEdge *, RightEdge *, Texture18 *, unsigned short *, int, int,
                                     Entity *);
void Span_DrawPerspectiveDepthTinted(Gradients *, LeftEdge *, RightEdge *, Pistol *, short *, int, unsigned short *,
                                     Entity *);
void FillTriangle_PerspectiveBlended(Gradients *, LeftSpanEdge *, Vec3 *, Texture17 *, unsigned short *, int, int,
                                     SoftwareRenderer *);
int FillTriangle_ShadedBlend(Gradients *, LeftSpanEdge *, Vec3 *, unsigned short *, int, int, SoftwareRenderer *);
void FillTriangle_ShadedBlendDepth(Gradients *, LeftSpanEdge *, Vec3 *, unsigned short *, int, unsigned short *,
                                   SoftwareRenderer *);
void FillTriangle_ShadedTexturedDepth(Gradients *, LeftSpanEdge *, Vec3 *, Pistol *, short *, int, unsigned short *,
                                      SoftwareRenderer *);
void FillTriangle_ShadedTexturedInverseDepth(Gradients *, LeftSpanEdge *, Vec3 *, Pistol *, Pixels *, int,
                                             DepthBuffer *, SoftwareRenderer *);
void FillTriangle_TexturedInverseDepth(Gradients *, LeftSpanEdge *, Vec3 *, Pistol *, Pixels *, int, DepthBuffer *,
                                       SoftwareRenderer *);
Gradients *TriangleGradients_Create(Gradients *, Triangle *, Renderer2 *);
void TriangleGradients_Setup(TriangleGradients *, Triangle2D *);
void TriangleGradients_SetupAffine(TriangleGradients *, ScreenTriangle *, RenderContext *, int);
void TriangleGradients_SetupPerspective(TriangleGradients *, ScreenTriangle *, RenderContext *, int);
void TriangleGradients_SetupPerspectiveWithArea(TriangleGradients *, ScreenTriangle *, RenderContext *, int);
void TriangleGradients_SetupShaded(TriangleGradients *, ScreenTriangle *, RenderContext *, int);
void Raster_DrawBlendedSpans(Gradients *, LeftEdge *, RightEdge *, Texture13 *, unsigned short *, int, unsigned short *,
                             SoftwareRenderer *);
void Raster_DrawFlatSpans(Gradients *, LeftEdge *, RightEdge *, short *, int, unsigned short *, SoftwareRenderer *);
void Raster_DrawPerspectiveAlphaSpans(Gradients *, LeftEdge *, RightEdge *, Texture16 *, unsigned short *, int, int,
                                      SoftwareRenderer *);
void Raster_DrawPerspectiveKeyedSpans(Gradients *, LeftEdge *, RightEdge *, Pistol *, ColourBuffer *, Renderer11 *,
                                      DepthBuffer *, Entity *);
void Raster_DrawTintedSpans(Gradients *, LeftEdge *, RightEdge *, Texture8 *, unsigned short *, int, unsigned short *,
                            SoftwareRenderer *);
void TriangleEdge_Initialise(Edge *, Triangle2 *, EdgePoint *, int, int);
void TriangleEdge_SetupShaded(Edge *, Gradients *, EdgePoint *, int, int);
void TriangleEdge_SetupShadedTextured(Edge *, Gradients *, EdgePoint *, int, int);
void TriangleEdge_SetupTextured(Edge *, Gradients *, EdgePoint *, int, int);
void Renderer_SetEdgeFlag(RenderContext *, int, int);
RenderContext *Renderer_SetSpanFlag(RenderContext *, int, int);
void AffineEdge_Setup(Edge *, Gradients *, EdgePoint *, int, int);
void AppendClippedEdge(ClippedVertex *, ClippedCorner *, int, int *);
int ClipEdgeNear(RenderContext *, ClipEdge *, ClippedCorner *, int);
int ClipPolygonToEdge(int, int, int *, int, Triangle *, Bounds *);
int ClipTriangle(Bounds *, Triangle *, Triangle *, int *);
int ClipTriangleAffine(Polygon *, ClipVertex *, int, int);
int ClipTriangleNear(RenderContext *, int, ClippedVertex *, CameraNode *);
int ClipTrianglePerspective(Polygon *, ClipVertex *, int, int);
int ClipTrianglePerspectiveShaded(Polygon2 *, ClipVertex *, int, int);
int ClipTriangleToScreen(ShadedClipWork *, ClipVertex *, int);
void DrawTriangle(ScreenTriangle *, int, SoftwareRenderer *, CameraNode *, CameraNode *, DrawSettings *);
void IntersectClipEdge(int, int, int, int, Triangle *, Bounds *, int, int, int, int, int, int, int, int, int, int, int,
                       int, int, int, int, int, int, int, int, int, Bounds *);
int IsInsideClipEdge(int, int, int, int, Triangle *, Bounds *, int, int, int, int, int, int, unsigned int, Bounds *);
void ShadedEdge_Setup(ShadedEdge *, Gradients *, EdgePoint *, int, int);
void TexturedEdge_Setup(TexturedEdge *, Gradients *, EdgePoint *, int, int);
TriangleBuffer *TriangleBuffer_Create(TriangleBuffer *);

#endif
