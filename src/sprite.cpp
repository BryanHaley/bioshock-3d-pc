// Flat pictures, drawn on the screen or in the level.

#include "bioshock.h"

Quad::Quad(GameEngine *engine) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int colour;
    Vec3 corner;
  } together;
  auto &colour = together.colour;
  auto &corner = together.corner;
#else
  Vec3 corner;
  int colour;
#endif
  Vec3 *scale;
  int index;

  Array_Construct((int)&vertices, (int)&du, 12, (int)Vec3_Create);
  Array_Construct((int)&du, (int)&position, 16, (int)ColourSlot_Create);
  this->engine = engine;
  corner.x = -65536;
  corner.y = 0x10000;
  corner.z = 0;
  scale = &this->scale;
  vertices.Copy2(&corner);
  corner.x = -65536;
  corner.y = -65536;
  corner.z = 0;
  vertex_1.Copy2(&corner);
  corner.x = 0x10000;
  corner.y = 0x10000;
  corner.z = 0;
  vertex_2.Copy2(&corner);
  corner.y = -65536;
  corner.z = 0;
  corner.x = 0x10000;
  vertex_3.Copy2(&corner);
  corner.x = 0;
  corner.y = 0;
  corner.z = 0;
  position.Copy2(&corner);
  rotation_x = NULL;
  rotation_y = NULL;
  rotation_z = NULL;
  corner.x = 0x10000;
  corner.y = 0x10000;
  corner.z = 0x10000;
  scale->Copy2(&corner);
  unknown_a4 = 1;
  is_translate_first = 0;
  is_blended = 0;
  unknown_b0 = 0;
  index = 0;
  do {
    colour = 0x10000;
    corner.x = 0;
    corner.z = 0x10000;
    corner.y = 0;
    ((Rect *)(Destination *)((int)this + index * 16 + 52))->Copy((Colour *)&colour);
    index++;
  } while (index < 4);
  renderer = (SoftwareRenderer *)(Level *)this->engine->renderer;
}

Quad::Quad() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int colour;
    Vec3 corner;
  } together;
  auto &colour = together.colour;
  auto &corner = together.corner;
#else
  Vec3 corner;
  int colour;
#endif
  Vec3 *scale;
  int index;

  Array_Construct((int)&vertices, (int)&du, 12, (int)Vec3_Create);
  Array_Construct((int)&du, (int)&position, 16, (int)ColourSlot_Create);
  corner.x = -65536;
  corner.y = 0x10000;
  corner.z = 0;
  scale = &this->scale;
  vertices.Copy2(&corner);
  corner.x = -65536;
  corner.y = -65536;
  corner.z = 0;
  vertex_1.Copy2(&corner);
  corner.x = 0x10000;
  corner.y = 0x10000;
  corner.z = 0;
  vertex_2.Copy2(&corner);
  corner.y = -65536;
  corner.z = 0;
  corner.x = 0x10000;
  vertex_3.Copy2(&corner);
  corner.x = 0;
  corner.y = 0;
  corner.z = 0;
  position.Copy2(&corner);
  rotation_x = NULL;
  rotation_y = NULL;
  rotation_z = NULL;
  corner.x = 0x10000;
  corner.y = 0x10000;
  corner.z = 0x10000;
  scale->Copy2(&corner);
  unknown_a4 = 1;
  index = 0;
  do {
    colour = 0x10000;
    corner.x = 0;
    corner.z = 0x10000;
    corner.y = 0;
    ((Rect *)(Destination *)((int)this + index * 16 + 52))->Copy((Colour *)&colour);
    index++;
  } while (index < 4);
}

int TexturedQuad::ColourToByte(unsigned int value) {
  unsigned int byte_value;

  byte_value = value >> 8;
  if (byte_value >= 256) {
    byte_value = 255;
  }
  return byte_value & 255;
}

void Quad::Render() {
  SoftwareRenderer *renderer;
  int left;
  int scale_x;
  int offset_x;
  int top;
  int scale_y;
  int offset_y;
  int right;
  int bottom;
  int red;
  int green;
  int blue;
  int alpha_byte;
  int red_byte;
  int green_byte;
  int blue_byte;

  renderer = (SoftwareRenderer *)(RenderContext *)this->renderer;
  left = vertices.x;
  scale_x = scale.x;
  offset_x = position.x;
  top = vertices.y;
  scale_y = scale.y;
  offset_y = position.y;
  right = vertex_3.x;
  bottom = vertex_3.y;
  red = this->red;
  green = this->green;
  blue = this->blue;
  alpha_byte = du >> 8;
  if (alpha_byte > 255) {
    alpha_byte = 255;
  }
  red_byte = red >> 8;
  if (red_byte > 255) {
    red_byte = 255;
  }
  green_byte = green >> 8;
  if (green_byte > 255) {
    green_byte = 255;
  }
  blue_byte = blue >> 8;
  if (blue_byte > 255) {
    blue_byte = 255;
  }
  renderer->FillRect((int)((((long long)left >> 1) * ((long long)scale_x >> 1) >> 14) + (long long)offset_x >> 16),
                     (int)((((long long)top >> 1) * ((long long)scale_y >> 1) >> 14) + (long long)offset_y >> 16),
                     (int)((((long long)right >> 1) * ((long long)scale_x >> 1) >> 14) + (long long)offset_x >> 16),
                     (int)((((long long)bottom >> 1) * ((long long)scale_y >> 1) >> 14) + (long long)offset_y >> 16),
                     alpha_byte & 255, red_byte & 255, green_byte & 255, blue_byte & 255);
}

void Sprite::LoadTexture(String *name, int use_cache) {
  int name_copy;
  Texture *loaded;
  Texture *texture;
  ByteStream *width;
  int name_chars;

  String_CopyConstruct((String *)&name_copy, name);
  is_cached = use_cache;
  if (use_cache != 0) {
    loaded = engine->textures->Load((String *)&name_copy, 1, 1);
  } else {
    loaded = Texture_Create(NULL, engine, (String *)&name_copy, 1, 2);
  }
  this->texture = (Texture *)(Quad *)loaded;
  AT(int, this, 192) = 0;
  v_top = 0x10000;
  u_right = 0;
  v_bottom = 0;
  u_far_right = 0x10000;
  screen_width = 0x10000;
  value_h = 0;
  u_far_right_2 = 0x10000;
  texture = (Texture *)(int *)this->texture;
  width = NULL;
  if (texture != NULL) {
    height = ((int *)texture)[3];
    width = (ByteStream *)((int *)texture)[4];
    this->width = (int)width;
  }
  name_chars = name_copy;
  FREE(name_chars);
}

void Quad::MoveTo(Vec3 *point) {
  Vec3 corner;
  int x;
  int y;
  int top;
  int height;
  int corner_y;
  int far_height;
  int far_top;

  x = point->x;
  y = point->y;
  position.x = x;
  position.y = y;
  corner.x = x;
  corner.y = y;
  corner.z = 0;
  vertices.Copy2(&corner);
  top = position.y;
  height = AT(int, this, 240);
  corner.x = position.x;
  corner.y = top + height;
  corner.z = 0;
  vertex_1.Copy2(&corner);
  corner_y = position.y;
  corner.x = position.x + (int)AT(ByteStream *, this, 236);
  corner.y = corner_y;
  corner.z = 0;
  vertex_2.Copy2(&corner);
  far_height = AT(int, this, 240);
  far_top = position.y;
  corner.x = position.x + (int)AT(ByteStream *, this, 236);
  corner.y = far_top + far_height;
  corner.z = 0;
  vertex_3.Copy2(&corner);
}

void TexturedQuad::Render() {
  ByteTextureCoords texture_coords;
  TriangleIndex indices;
  SoftwareRenderer *renderer;
  int blend_result;
  SoftwareRenderer *blend_renderer;

  ((RenderState *)this)->PushMatrix();
  this->renderer->SetNormals(1);
  this->renderer->SetVertices(1);
  this->renderer->SetBlendMode(0);
  EnableClientState(1);
  if (is_translate_first == 0) {
    Render_Rotate((unsigned int)rotation_x, 0, 0x10000, 0);
    Render_Rotate((unsigned int)rotation_y, 0x10000, 0, 0);
    Render_Rotate((unsigned int)rotation_z, 0, 0, 0x10000);
    Render_Translate(position.x, position.y, position.z);
  } else {
    Render_Translate(position.x, position.y, position.z);
    Render_Rotate((unsigned int)rotation_x, 0, 0x10000, 0);
    Render_Rotate((unsigned int)rotation_y, 0x10000, 0, 0);
    Render_Rotate((unsigned int)rotation_z, 0, 0, 0x10000);
  }
  Renderer_Scale(scale.x, scale.y, scale.z);
  texture_coords.unknown_0 = (signed char)ColourToByte(AT(int, this, 192));
  texture_coords.unknown_1 = (signed char)ColourToByte(v_top);
  texture_coords.unknown_2 = (signed char)ColourToByte(u_right);
  texture_coords.unknown_3 = (signed char)ColourToByte(v_bottom);
  texture_coords.unknown_4 = (signed char)ColourToByte(u_far_right);
  texture_coords.unknown_5 = (signed char)ColourToByte(screen_width);
  texture_coords.unknown_6 = (signed char)ColourToByte(u_far_right_2);
  texture_coords.unknown_7 = (signed char)ColourToByte(value_h);
  Render_SetTexCoordPointer(2, 5120, 0, &texture_coords);
  Render_SetVertexCount(4);
  Render_SetVertexPointer(3, 5132, 0, &vertices);
  Render_SetColourPointer(4, 5132, 0, &du);
  this->renderer->SetTexture(texture->unknown_0);
  if (is_blended != 0) {
    renderer = this->renderer;
    renderer->SetDepthWrite(blend_mode);
  }
  Render_Disable(2884);
  *(short *)&indices = 0;
  indices.unknown_2 = 1;
  indices.unknown_4 = 2;
  indices.unknown_6 = 2;
  indices.unknown_8 = 3;
  indices.unknown_a = 1;
  Render_SetDrawMode(0);
  Render_DrawElements(6, 6, 5123, &indices);
  Renderer_Enable(2884);
  blend_result = is_blended;
  if (blend_result != 0) {
    blend_renderer = this->renderer;
    blend_result = blend_renderer->SetDepthWrite(0);
  }
  ((RenderState *)blend_result)->PopMatrix();
}

void Quad::SetAlpha(int alpha) {
  int corner;

  corner = 0;
  do {
    *(int *)((int)this + corner * 16 + 64) = alpha;
    corner++;
  } while (corner < 4);
}

void Quad::SetColour(int red, int green, int blue, int alpha) {
  Colour colour;
  int corner;

  corner = 0;
  do {
    colour.alpha = alpha;
    colour.red = red;
    colour.green = green;
    colour.blue = blue;
    ((Rect *)(Destination *)((int)this + corner * 16 + 52))->Copy(&colour);
    corner++;
  } while (corner < 4);
}

void Quad::SetCorners(Vec3 *corner_a, Vec3 *corner_b, Vec3 *corner_c, Vec3 *corner_d) {
  Vec3 fourth;
  Vec3 third;
  Vec3 second;
  Vec3 first;

  first.x = corner_a->x;
  first.y = corner_a->y;
  first.z = corner_a->z;
  second.x = corner_b->x;
  second.y = corner_b->y;
  second.z = corner_b->z;
  third.x = corner_c->x;
  third.y = corner_c->y;
  third.z = corner_c->z;
  fourth.x = corner_d->x;
  fourth.y = corner_d->y;
  fourth.z = corner_d->z;
  vertices.Copy2(&first);
  vertex_1.Copy2(&second);
  vertex_2.Copy2(&third);
  vertex_3.Copy2(&fourth);
}

void Quad::SetRect(int x, int y, unsigned int width, unsigned int height) {
  Vec3 corner;
  int half_width;
  int half_height;
  int bottom_y;
  int top_y;
  int far_bottom_y;

  AT(ByteStream *, this, 236) = (ByteStream *)width;
  half_width = (int)(width + (width >> 31)) >> 1;
  position.x = x;
  position.y = y;
  AT(int, this, 240) = height;
  half_height = (int)(height + (height >> 31)) >> 1;
  corner.y = y - half_height;
  corner.z = 0;
  corner.x = x - half_width;
  vertices.Copy2(&corner);
  bottom_y = position.y;
  corner.x = position.x - half_width;
  corner.y = half_height + bottom_y;
  corner.z = 0;
  vertex_1.Copy2(&corner);
  top_y = position.y;
  corner.x = half_width + position.x;
  corner.y = top_y - half_height;
  corner.z = 0;
  vertex_2.Copy2(&corner);
  far_bottom_y = position.y;
  corner.x = half_width + position.x;
  corner.y = half_height + far_bottom_y;
  corner.z = 0;
  vertex_3.Copy2(&corner);
}

void Quad::SetScale(int x, int y, int z) {
  scale.x = x;
  scale.y = y;
  scale.z = z;
}

void Quad::SetTranslation(int x, int y, int z) {
  position.x = x;
  position.y = y;
  position.z = z;
}

void Quad::Transform(MatrixData *matrix) {
  int rotation[16];
  TransformedPoint point;

  Matrix_CreateCopy((Matrix *)rotation, matrix);
  ((Matrix *)rotation)->SetTranslation(0, 0, 0);
  ((Matrix *)&point)->TransformNormal((Matrix *)rotation, &vertices);
  vertices.Copy2((Vec3 *)&point);
  ((Matrix *)&point)->TransformNormal((Matrix *)rotation, &vertex_1);
  vertex_1.Copy2((Vec3 *)&point);
  ((Matrix *)&point)->TransformNormal((Matrix *)rotation, &vertex_2);
  vertex_2.Copy2((Vec3 *)&point);
  ((Matrix *)&point)->TransformNormal((Matrix *)rotation, &vertex_3);
  vertex_3.Copy2((Vec3 *)&point);
  position.x = matrix->unknown_30;
  position.y = matrix->unknown_34;
  position.z = matrix->unknown_38;
  Matrix_Destroy((Matrix *)rotation, 0);
}

void Quad::UpdateTextureCoords() {
  Quad *self_quad;

  self_quad = this;
  VCALL(self_quad, QUAD_SET_TEXTURE_COORDS)(self_quad, AT(int, this, 208), AT(int, this, 212), AT(int, this, 192),
                                            AT(int, this, 196), AT(int, this, 216), AT(int, this, 220),
                                            AT(int, this, 200), AT(int, this, 204));
}

void Sprite_BlendSpanRows(Sprite *step_u, Edge *edge, EdgeRight *edge_right, Texture3 *texture,
                          unsigned short *frame_buffer, int clip_width, int clip_height, Surface *surface) {
  int pitch;
  short *colors;
  unsigned char *transparency;
  int left_step;
  int left_x;
  int row_offset;
  int row_width;
  int right_x;
  int du;
  int dv;
  int row_du;
  int row_dv;
  int row_u;
  int row_v;
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
  int rows_left;
  unsigned short *pixel;
  int next_width;
  int pixels_left;
  int v;
  int u;
  int texel;
  unsigned int alpha;
  unsigned short color;
  int source_red;
  int alpha5;
  int source_green;
  int source_blue;

  pitch = surface->pitch;
  colors = texture->colors;
  transparency = texture->transparency;
  left_step = edge->x_step;
  left_x = edge->left_x;
  row_offset = edge->top_y * pitch;
  row_width = edge_right->unknown_0 - left_x;
  right_x = edge_right->right_x;
  du = step_u->du;
  dv = step_u->green;
  row_du = edge->row_du;
  row_dv = edge->row_dv;
  row_u = edge->row_u;
  row_v = edge->row_v;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  rows_left = edge->height - 1;
  if (rows_left == -1) {
    return;
  }
  do {
    pixel = &frame_buffer[row_offset + (left_x >> 16)];
    next_width = row_width + (right_x - left_step);
    pixels_left = ((row_width + 65535) >> 16) - 1;
    v = row_v;
    u = row_u;
    while (pixels_left != -1) {
      pixels_left--;
      texel = (v_mask & (v >> v_shift)) + ((u >> 16 >> u_shift) & u_mask);
      alpha = 255 - transparency[texel];
      color = colors[texel];
      source_red = (unsigned int)color >> 11;
      alpha5 = alpha >> 3;
      source_green = (unsigned int)(color * 0x200000) >> 26;
      source_blue = color & 31;
      *(short *)pixel =
          (short)(((unsigned int)*pixel >> 11) * alpha5 + (source_red * 32 - source_red) >> 5 << 11) |
          (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (alpha >> 2) + (source_green * 64 - source_green) >>
                  6 << 5) |
          (short)((unsigned int)((*pixel & 31) * alpha5 + (source_blue * 32 - source_blue)) >> 5);
      u += du;
      v += dv;
      pixel = &pixel[1];
    }
    left_x += left_step;
    row_offset += pitch;
    row_u += row_du;
    row_v += row_dv;
    rows_left--;
    row_width = next_width;
  } while (rows_left != -1);
}

void Sprite_GetPosition(Position *position, Sprite *sprite) {
  Vec3 *source;

  source = (Vec3 *)(ImageSource *)((int)sprite + 116);
  position->x = source->x;
  position->y = source->y;
  position->z = (char *)source->z;
}

void TexturedQuad::LoadTexture(String *name, int use_cache) {
  int name_copy;
  Texture *texture;
  int name_chars;

  String_CopyConstruct((String *)&name_copy, name);
  is_cached = use_cache;
  if (use_cache != 0) {
    texture = engine->textures->Load((String *)&name_copy, 0, 1);
  } else {
    texture = Texture_Create(NULL, engine, (String *)&name_copy, 0, 1);
  }
  this->texture = texture;
  if (texture != NULL) {
    unknown_e4 = 1;
  }
  AT(int, this, 192) = 0;
  v_top = 0;
  u_right = 0;
  v_bottom = 0x10000;
  screen_width = 0;
  u_far_right = 0x10000;
  u_far_right_2 = 0x10000;
  value_h = 0x10000;
  blend_mode = 1;
  name_chars = name_copy;
  FREE(name_chars);
}

// Draws a sprite as a textured square, spinning it first if asked.
Texture *Quad::SpriteRender(int rotate) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    BlitImage texture_matrix;
    ByteTextureCoords byte_texture_coords;
    int texture_coords[8];
    int indices[3];
  } together;
  auto &texture_matrix = together.texture_matrix;
  auto &byte_texture_coords = together.byte_texture_coords;
  auto &texture_coords = together.texture_coords;
  auto &indices = together.indices;
#else
  int indices[3];
  int texture_coords[8];
  ByteTextureCoords byte_texture_coords;
  BlitImage texture_matrix;
#endif
  CameraNode *centre_x;
  char *centre_y;
  SoftwareRenderer *renderer;
  int blend_result;
  SoftwareRenderer *blend_renderer;

  if (AT(Quad *, this, 224) == NULL) {
    return (Texture *)AT(Quad *, this, 224);
  }
  memcpy(indices, (void *)table_52, 12);
  ((RenderState *)Array_Construct((int)texture_coords, (int)&texture_coords[8], 8, (int)TextureCoord_Create))
      ->PushMatrix();
  *texture_coords = AT(int, this, 192);
  texture_coords[2] = AT(int, this, 200);
  texture_coords[4] = AT(int, this, 208);
  texture_coords[6] = AT(int, this, 216);
  texture_coords[1] = 0x10000 - AT(int, this, 196);
  texture_coords[3] = 0x10000 - AT(int, this, 204);
  texture_coords[5] = 0x10000 - AT(int, this, 212);
  texture_coords[7] = 0x10000 - AT(int, this, 220);
  this->renderer->SetNormals(1);
  this->renderer->SetVertices(1);
  this->renderer->SetBlendMode(0);
  if (rotate != 0) {
    centre_x = (CameraNode *)(position.x + ((int)AT(ByteStream *, this, 236) >> 1));
    centre_y = (char *)(position.y + (AT(int, this, 240) >> 1));
    Render_Translate((int)centre_x, (int)centre_y, 0);
    Render_Rotate((unsigned int)rotation_z, 0, 0, 0x10000);
    Render_Translate(-(int)centre_x, -(int)centre_y, 0);
  }
  EnableClientState(1);
  Render_SetVertexPointer(3, 5132, 0, &vertices);
  this->renderer->SetTexture(AT(int, AT(Quad *, this, 224), 0));
  Render_SetVertexCount(4);
  byte_texture_coords.unknown_0 = (signed char)((TexturedQuad *)this)->ColourToByte(*texture_coords);
  byte_texture_coords.unknown_1 = (signed char)(255 - ((TexturedQuad *)this)->ColourToByte(texture_coords[1]));
  byte_texture_coords.unknown_2 = (signed char)((TexturedQuad *)this)->ColourToByte(texture_coords[2]);
  byte_texture_coords.unknown_3 = (signed char)(255 - ((TexturedQuad *)this)->ColourToByte(texture_coords[3]));
  byte_texture_coords.unknown_4 = (signed char)((TexturedQuad *)this)->ColourToByte(texture_coords[4]);
  byte_texture_coords.unknown_5 = (signed char)(255 - ((TexturedQuad *)this)->ColourToByte(texture_coords[5]));
  byte_texture_coords.unknown_6 = (signed char)((TexturedQuad *)this)->ColourToByte(texture_coords[6]);
  byte_texture_coords.unknown_7 = (signed char)(255 - ((TexturedQuad *)this)->ColourToByte(texture_coords[7]));
  BlitImage_Create(&texture_matrix);
  texture_matrix.SetSourceRect(AT(int, this, 192), 0x10000 - AT(int, this, 196), AT(int, this, 216),
                               0x10000 - AT(int, this, 220));
  texture_matrix.SetScale(0x10000, 0x10000);
  texture_matrix.SetSize((int)AT(ByteStream *, this, 236) >> 16, AT(int, this, 240) >> 16);
  texture_matrix.SetPosition(position.x >> 16, position.y >> 16);
  Render_SetTexCoordPointer(2, 5120, 0, &byte_texture_coords);
  Render_SetColourPointer(4, 5132, 0, &du);
  if (is_blended != 0) {
    renderer = this->renderer;
    renderer->SetDepthWrite(blend_mode);
  }
  Render_Disable(2884);
  Render_SetDrawMode(1);
  texture_matrix.Draw();
  Renderer_Enable(2884);
  blend_result = is_blended;
  if (blend_result != 0) {
    blend_renderer = this->renderer;
    blend_result = blend_renderer->SetDepthWrite(0);
  }
  ((RenderState *)blend_result)->PopMatrix();
  return (Texture *)(Quad *)Array_Destruct((int)&texture_coords[6], (int)texture_coords - 8, -8,
                                           (int)TextureCoord_Destroy);
}

void Quad::RenderAnimated() {
  TriangleIndex indices;
  Frame *frame;
  unsigned int next_frame;

  frame = (Frame *)&((int **)((int)AT(CameraNode *, this, 244) + 0))[AT(int, this, 260)];
  engine->renderer->SetTexture(*frame->unknown_0);
  next_frame = AT(int, this, 260) + 1;
  AT(int, this, 260) = next_frame;
  if (*(unsigned int *)(int *)((int)this + 248) <= next_frame) {
    AT(int, this, 260) = 0;
  }
  ((RenderState *)memcpy(&indices, (void *)empty_text_2, 12))->PushMatrix();
  EnableClientState(1);
  renderer->SetVertices(1);
  renderer->SetNormals(1);
  if (is_translate_first == 0) {
    Render_Rotate((unsigned int)rotation_x, 0, 0x10000, 0);
    Render_Rotate((unsigned int)rotation_y, 0x10000, 0, 0);
    Render_Rotate((unsigned int)rotation_z, 0, 0, 0x10000);
    Render_Translate(position.x, position.y, position.z);
  } else {
    Render_Translate(position.x, position.y, position.z);
    Render_Rotate((unsigned int)rotation_x, 0, 0x10000, 0);
    Render_Rotate((unsigned int)rotation_y, 0x10000, 0, 0);
    Render_Rotate((unsigned int)rotation_z, 0, 0, 0x10000);
  }
  Renderer_Scale(scale.x, scale.y, scale.z);
  Render_SetVertexPointer(3, 5132, 0, &vertices);
  Render_SetColourPointer(4, 5132, 0, &du);
  Render_SetTexCoordPointer(2, 5132, 0, (ByteTextureCoords *)(int *)((int)this + 192));
  renderer->SetDepthWrite(1);
  Render_Disable(2884);
  Render_DrawElements(6, 6, 5123, &indices);
  Renderer_Enable(2884);
  renderer->SetDepthWrite(0);
  Render_DisableClientState(1)->PopMatrix();
}

void Quad::RenderScrolling() {
  TriangleIndex indices;
  CameraNode *scroll_u;
  int scroll_v;
  Level *renderer;
  MethodTable *method_table;
  int method_offset;
  Level *blend_renderer;
  MethodTable *blend_table;
  int blend_offset;

  scroll_u = (CameraNode *)((int)AT(CameraNode *, this, 244) + (int)AT(ByteStream *, this, 236));
  AT(CameraNode *, this, 244) = scroll_u;
  if ((int)scroll_u > 0x10000) {
    AT(CameraNode *, this, 244) = (CameraNode *)0x10000;
  }
  scroll_v = AT(int, this, 248) + AT(int, this, 240);
  AT(int, this, 248) = scroll_v;
  if (scroll_v > 0x10000) {
    AT(int, this, 248) = 0x10000;
  }
  ((RenderState *)scroll_v)->PushMatrix();
  memcpy(&indices, (void *)empty_text_3, 12);
  EnableClientState(1);
  this->renderer->SetVertices(1);
  this->renderer->SetNormals(1);
  if (is_translate_first == 0) {
    Render_Rotate((unsigned int)rotation_x, 0, 0x10000, 0);
    Render_Rotate((unsigned int)rotation_y, 0x10000, 0, 0);
    Render_Rotate((unsigned int)rotation_z, 0, 0, 0x10000);
    Render_Translate(position.x, position.y, position.z);
  } else {
    Render_Translate(position.x, position.y, position.z);
    Render_Rotate((unsigned int)rotation_x, 0, 0x10000, 0);
    Render_Rotate((unsigned int)rotation_y, 0x10000, 0, 0);
    Render_Rotate((unsigned int)rotation_z, 0, 0, 0x10000);
  }
  Renderer_Scale(scale.x, scale.y, scale.z);
  Render_SetVertexPointer(3, 5132, 0, &vertices);
  Render_SetColourPointer(4, 5132, 0, &du);
  Render_SetTexCoordPointer(2, 5132, 0, (ByteTextureCoords *)(int *)((int)this + 192));
  engine->renderer->SetTexture(AT(int, AT(Quad *, this, 224), 0));
  if (is_blended != 0) {
    renderer = (Level *)this->renderer;
    method_table = (MethodTable *)renderer->engine;
    method_offset = method_table->method_offset;
    METHOD(METHOD_ADDRESS(method_offset, method_table))(renderer, 1);
  }
  Renderer_SetMatrixMode(3);
  Render_Translate((int)AT(CameraNode *, this, 244), AT(int, this, 248), 0);
  Render_Disable(2884);
  Render_DrawElements(6, 6, 5123, &indices);
  Renderer_Enable(2884);
  if (is_blended != 0) {
    blend_renderer = (Level *)this->renderer;
    blend_table = (MethodTable *)blend_renderer->engine;
    blend_offset = blend_table->method_offset;
    METHOD(METHOD_ADDRESS(blend_offset, blend_table))(blend_renderer, 0);
  }
  Render_DisableClientState(1)->LoadIdentity();
  Renderer_SetMatrixMode(0)->PopMatrix();
}

Vec3 *Sprite_SetPosition(Quad *quad, int x, int y) {
  Vec3 corner;
  int top;
  int height;
  int corner_y;
  int far_height;
  int far_top;

  quad->position.x = x;
  quad->position.y = y;
  corner.x = x;
  corner.y = y;
  corner.z = 0;
  quad->vertices.Copy2(&corner);
  top = quad->position.y;
  height = AT(int, quad, 240);
  corner.x = quad->position.x;
  corner.y = top + height;
  corner.z = 0;
  quad->vertex_1.Copy2(&corner);
  corner_y = quad->position.y;
  corner.x = quad->position.x + (int)AT(ByteStream *, quad, 236);
  corner.y = corner_y;
  corner.z = 0;
  quad->vertex_2.Copy2(&corner);
  far_height = AT(int, quad, 240);
  far_top = quad->position.y;
  corner.x = quad->position.x + (int)AT(ByteStream *, quad, 236);
  corner.y = far_top + far_height;
  corner.z = 0;
  return quad->vertex_3.Copy2(&corner);
}

void Quad::SetSize(int x, int y, int width, int height) {
  Vec3 corner;
  int bottom_top;
  int right_top;
  int far_top;

  position.x = x;
  position.y = y;
  AT(ByteStream *, this, 236) = (ByteStream *)width;
  AT(int, this, 240) = height;
  corner.x = x;
  corner.y = y;
  corner.z = 0;
  vertices.Copy2(&corner);
  bottom_top = position.y;
  corner.x = position.x;
  corner.y = bottom_top + height;
  corner.z = 0;
  vertex_1.Copy2(&corner);
  right_top = position.y;
  corner.x = position.x + width;
  corner.y = right_top;
  corner.z = 0;
  vertex_2.Copy2(&corner);
  far_top = position.y;
  corner.x = position.x + width;
  corner.y = far_top + height;
  corner.z = 0;
  vertex_3.Copy2(&corner);
}

void Quad::SetTextureRect(int left, int top, int right, int bottom) {
  int work[5];
  int scaled_left;
  int texture_width;
  int texture_height;
  int safe_width_1;
  int u_left;
  int safe_height_1;
  int v_from_top;
  int v_top;
  int safe_width_2;
  int u_right;
  int safe_height_2;
  int v_from_bottom;
  int v_bottom;
  int safe_width_3;
  int u_far_right;
  int safe_height_3;
  int top_left_y;
  int bottom_left_y;
  int top_right_y;
  int bottom_right_y;

  if (AT(Quad *, this, 224) != NULL) {
    scaled_left = left * 16;
    texture_width = AT(Quad *, this, 224)->vertex_1.x * 0x10000;
    texture_height = AT(Quad *, this, 224)->vertices.z * 0x10000;
    if (texture_width == 0) {
      u_left = 0x10000;
    } else {
      if (texture_width < 4096) {
        safe_width_1 = 4096;
      } else {
        safe_width_1 = texture_width;
      }
      u_left = scaled_left / (safe_width_1 >> 12);
    }
    AT(int, this, 192) = u_left;
    if (texture_height == 0) {
      v_from_top = 0x10000;
    } else {
      if (texture_height < 4096) {
        safe_height_1 = 4096;
      } else {
        safe_height_1 = texture_height;
      }
      v_from_top = top * 16 / (safe_height_1 >> 12);
    }
    v_top = 0x10000 - v_from_top;
    work[4] = v_top;
    AT(int, this, 196) = v_top;
    if (texture_width == 0) {
      u_right = 0x10000;
    } else {
      if (texture_width < 4096) {
        safe_width_2 = 4096;
      } else {
        safe_width_2 = texture_width;
      }
      u_right = scaled_left / (safe_width_2 >> 12);
    }
    AT(int, this, 200) = u_right;
    if (texture_height == 0) {
      v_from_bottom = 0x10000;
    } else {
      if (texture_height < 4096) {
        safe_height_2 = 4096;
      } else {
        safe_height_2 = texture_height;
      }
      v_from_bottom = bottom * 16 / (safe_height_2 >> 12);
    }
    v_bottom = 0x10000 - v_from_bottom;
    work[3] = v_bottom;
    AT(int, this, 204) = v_bottom;
    if (texture_width == 0) {
      u_far_right = 0x10000;
    } else {
      if (texture_width < 4096) {
        safe_width_3 = 4096;
      } else {
        safe_width_3 = texture_width;
      }
      u_far_right = right * 16 / (safe_width_3 >> 12);
    }
    AT(int, this, 208) = u_far_right;
    if (texture_height != 0) {
      if (texture_height < 4096) {
        safe_height_3 = 4096;
      } else {
        safe_height_3 = texture_height;
      }
      CheckDivisor(safe_height_3 >> 12);
    }
    AT(int, this, 212) = work[4];
    if (texture_width != 0) {
      if (texture_width < 4096) {
        texture_width = 4096;
      }
      CheckDivisor(texture_width >> 12);
    }
    AT(int, this, 216) = u_far_right;
    if (texture_height != 0) {
      if (texture_height < 4096) {
        texture_height = 4096;
      }
      CheckDivisor(texture_height >> 12);
    }
    AT(int, this, 220) = work[3];
    top_left_y = position.y;
    *work = position.x + left;
    work[1] = top_left_y + top;
    work[2] = 0;
    vertices.Copy2((Vec3 *)work);
    bottom_left_y = position.y;
    *work = position.x + left;
    work[1] = bottom_left_y + bottom;
    work[2] = 0;
    vertex_1.Copy2((Vec3 *)work);
    top_right_y = position.y;
    *work = position.x + right;
    work[1] = top_right_y + top;
    work[2] = 0;
    vertex_2.Copy2((Vec3 *)work);
    bottom_right_y = position.y;
    *work = position.x + right;
    work[1] = bottom_right_y + bottom;
    work[2] = 0;
    vertex_3.Copy2((Vec3 *)work);
  }
}

Sprite::~Sprite() {
  if (is_cached == 0 && texture != NULL) {
    delete texture;
    texture = NULL;
  }
}

TexturedQuad::TexturedQuad(GameEngine *engine) : Quad(engine) {
  Array_Construct((int)(BoundingBox *)((int)this + 192), (int)&AT(BoundingBox, this, 192).offset.z, 8,
                  (int)TextureCoord_Create);
  SetColour(0x10000, 0x10000, 0x10000, 0x10000);
  AT(BoundingBox, this, 192).offset.z = 0;
  AT(BoundingBox, this, 192).low = NULL;
  AT(BoundingBox, this, 192).range = 0;
  AT(BoundingBox, this, 192).range_step = 0;
  AT(BoundingBox, this, 192).link.x = 0x10000;
  AT(BoundingBox, this, 192).link.z = 0;
  AT(BoundingBox, this, 192).link.y = 0x10000;
  AT(BoundingBox, this, 192).offset.x = 0x10000;
  AT(BoundingBox, this, 192).offset.y = 0x10000;
  blend_mode = 1;
}

TexturedQuad::TexturedQuad() {
  Array_Construct((int)(BoundingBox *)((int)this + 192), (int)&AT(BoundingBox, this, 192).offset.z, 8,
                  (int)TextureCoord_Create);
  AT(BoundingBox, this, 192).offset.z = 0;
  AT(BoundingBox, this, 192).offset_2.x = 0;
  AT(BoundingBox, this, 192).low = NULL;
  AT(BoundingBox, this, 192).range = 0;
  AT(BoundingBox, this, 192).range_step = 0;
  AT(BoundingBox, this, 192).link.x = 0x10000;
  AT(BoundingBox, this, 192).link.z = 0;
  AT(BoundingBox, this, 192).link.y = 0x10000;
  AT(BoundingBox, this, 192).offset.x = 0x10000;
  AT(BoundingBox, this, 192).offset.y = 0x10000;
  blend_mode = 1;
}

TexturedQuad::~TexturedQuad() {
  int *zero;
  Texture *texture;

  zero = NULL;
  if (AT(BoundingBox, this, 192).offset_2.y == 0 && AT(BoundingBox, this, 192).offset_2.x != 0) {
    texture = (Texture *)(int *)AT(BoundingBox, this, 192).offset.z;
    if (texture != NULL) {
      delete texture;
      AT(BoundingBox, this, 192).offset.z = (int)zero;
    }
  }
  Array_Destruct((int)&AT(BoundingBox, this, 192).offset, (int)&is_blended, -8, (int)TextureCoord_Destroy);
}

void AnimatedSprite_Load(AnimatedSprite *sprite, AnyData *path) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    Name *name;
    int position;
    char frame_name[32];
    char number_text[32];
    char prefix[32];
  } together;
  auto &name = together.name;
  auto &position = together.position;
  auto &frame_name = together.frame_name;
  auto &number_text = together.number_text;
  auto &prefix = together.prefix;
#else
  char prefix[32];
  char number_text[32];
  char frame_name[32];
  int position;
  Name *name;
#endif
  char *text;
  int frame;
  BrewHelpers *helpers;
  RayHit *format_function;
  NameBuffer *name_length;
  Texture *texture;
  Name *name_chars;

  position = 0;
  MEMSET(prefix, 0, 32);
  text = sprite->engine->resources->LoadById(path, NULL);
  sprite->frame_count = ParseNextInt(text, &position);
  sprite->unknown_74 = ParseNextInt(text, &position);
  sprite->unknown_78 = ParseNextInt(text, &position);
  sprite->unknown_7c = ParseNextInt(text, &position);
  sprite->unknown_c4 = 0x10000;
  sprite->unknown_c0 = 0;
  sprite->unknown_c8 = 0;
  sprite->unknown_d0 = 0x10000;
  sprite->unknown_cc = 0;
  sprite->unknown_d4 = 0x10000;
  sprite->unknown_d8 = 0x10000;
  sprite->unknown_dc = 0;
  ParseNextField(text, prefix, &position, &sprite->unknown_d8);
  frame = 0;
  while (sprite->frame_count > frame) {
    frame++;
    if (frame < 10) {
      SPRINTF(number_text, "000%d", frame);
    } else if (frame < 100) {
      SPRINTF(number_text, "00%d", frame);
    } else if (frame < 1000) {
      helpers = (BrewHelpers *)GET_HELPER();
      format_function = (RayHit *)helpers->sprintf;
      ((Function)format_function)(number_text, "0%d", frame);
    }
    STRCPY(frame_name, prefix);
    STRCAT(frame_name, number_text);
    name = NULL;
    name_length = (NameBuffer *)STRLEN(frame_name);
    if (((String *)&name)->Allocate((int)name_length) != NULL) {
      name->length = (Buffer *)name_length;
      ((String *)&name)->CopyChars(frame_name);
    }
    if (!1) {
      operator delete[]((void *)(int)frame_name);
    }
    texture = Texture_Create(NULL, (GameEngine *)sprite->engine, (String *)&name, 0, 1);
    name_chars = name;
    FREE(name_chars);
    ((PtrList *)&sprite->frames)->Append(texture);
  }
  sprite->engine->resources->UnloadById(path);
}

void TexturedQuad::SetPosition(int x, CameraNode *y, char *z) {
  Position6 position;

  position.x = x;
  position.camera_node = y;
  position.z = z;
  rotation_x = (CameraNode *)x;
  rotation_y = y;
  rotation_z = (CameraNode *)z;
  position_2.Copy2((Vec3 *)&position);
}

void SpriteSheet_SelectRect(SpriteSheet *sheet, Quad *sprite, int left, int top, int right, int bottom) {
  sprite->SetSize(0, 0, (right - left) * 0x10000, (bottom - top) * 0x10000);
  sprite->SetTextureRect(left * 0x10000, top * 0x10000, right * 0x10000, bottom * 0x10000);
}
