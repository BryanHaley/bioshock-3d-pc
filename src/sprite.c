// Flat pictures, drawn on the screen or in the level.

#include "bioshock.h"

Quad *Quad_Create(Quad *quad, Engine *engine) {
  Vec3 corner;
  int colour;
  Vec3 *scale;
  int index;

  if (quad == NULL) {
    quad = (Quad *)operator_new(192);
    if (quad == NULL) {
      quad = NULL;
    } else {
      goto next_step;
    }
  } else {
  next_step:;
    quad->methods = (int)Quad_methods;
    Array_Construct((int)&quad->vertices, (int)&quad->unknown_34, 12, (int)Vec3_Create);
    Array_Construct((int)&quad->unknown_34, (int)&quad->position, 16, (int)ColourSlot_Create);
    quad->engine = engine;
    corner.x = -65536;
    corner.y = 0x10000;
    corner.z = 0;
    scale = &quad->scale;
    Vec3_Copy(&quad->vertices, &corner);
    corner.x = -65536;
    corner.y = -65536;
    corner.z = 0;
    Vec3_Copy(&quad->vertex_1, &corner);
    corner.x = 0x10000;
    corner.y = 0x10000;
    corner.z = 0;
    Vec3_Copy(&quad->vertex_2, &corner);
    corner.y = -65536;
    corner.z = 0;
    corner.x = 0x10000;
    Vec3_Copy(&quad->vertex_3, &corner);
    corner.x = 0;
    corner.y = 0;
    corner.z = 0;
    Vec3_Copy(&quad->position, &corner);
    quad->rotation_x = NULL;
    quad->rotation_y = NULL;
    quad->rotation_z = NULL;
    corner.x = 0x10000;
    corner.y = 0x10000;
    corner.z = 0x10000;
    Vec3_Copy(scale, &corner);
    quad->unknown_a4 = 1;
    quad->is_translate_first = 0;
    quad->is_blended = 0;
    quad->unknown_b0 = 0;
    index = 0;
    do {
      colour = 0x10000;
      corner.x = 0;
      corner.z = 0x10000;
      corner.y = 0;
      Rect_Copy((Destination *)((int)quad + index * 16 + 52), (Colour *)&colour);
      index++;
    } while (index < 4);
    quad->renderer = (LevelView *)quad->engine->renderer;
  }
  return quad;
}

Quad *Quad_CreateWithoutEngine(Quad *quad) {
  Vec3 corner;
  int colour;
  Vec3 *scale;
  int index;

  if (quad == NULL) {
    quad = (Quad *)operator_new(192);
    if (quad == NULL) {
      quad = NULL;
      return quad;
    }
  }
  quad->methods = (int)Quad_methods;
  Array_Construct((int)&quad->vertices, (int)&quad->unknown_34, 12, (int)Vec3_Create);
  Array_Construct((int)&quad->unknown_34, (int)&quad->position, 16, (int)ColourSlot_Create);
  corner.x = -65536;
  corner.y = 0x10000;
  corner.z = 0;
  scale = &quad->scale;
  Vec3_Copy(&quad->vertices, &corner);
  corner.x = -65536;
  corner.y = -65536;
  corner.z = 0;
  Vec3_Copy(&quad->vertex_1, &corner);
  corner.x = 0x10000;
  corner.y = 0x10000;
  corner.z = 0;
  Vec3_Copy(&quad->vertex_2, &corner);
  corner.y = -65536;
  corner.z = 0;
  corner.x = 0x10000;
  Vec3_Copy(&quad->vertex_3, &corner);
  corner.x = 0;
  corner.y = 0;
  corner.z = 0;
  Vec3_Copy(&quad->position, &corner);
  quad->rotation_x = NULL;
  quad->rotation_y = NULL;
  quad->rotation_z = NULL;
  corner.x = 0x10000;
  corner.y = 0x10000;
  corner.z = 0x10000;
  Vec3_Copy(scale, &corner);
  quad->unknown_a4 = 1;
  index = 0;
  do {
    colour = 0x10000;
    corner.x = 0;
    corner.z = 0x10000;
    corner.y = 0;
    Rect_Copy((Destination *)((int)quad + index * 16 + 52), (Colour *)&colour);
    index++;
  } while (index < 4);
  return quad;
}

int Quad_ColourToByte(Quad *quad, unsigned int value) {
  unsigned int byte_value;

  byte_value = value >> 8;
  if (byte_value >= 256) {
    byte_value = 255;
  }
  return byte_value & 255;
}

void Quad_DrawSolid(Quad *quad) {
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

  renderer = (SoftwareRenderer *)quad->renderer;
  left = quad->vertices.x;
  scale_x = quad->scale.x;
  offset_x = quad->position.x;
  top = quad->vertices.y;
  scale_y = quad->scale.y;
  offset_y = quad->position.y;
  right = quad->vertex_3.x;
  bottom = quad->vertex_3.y;
  red = quad->red;
  green = quad->green;
  blue = quad->blue;
  alpha_byte = quad->unknown_34 >> 8;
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
  SoftwareRenderer_FillRect(
      renderer, (int)((((long long)left >> 1) * ((long long)scale_x >> 1) >> 14) + (long long)offset_x >> 16),
      (int)((((long long)top >> 1) * ((long long)scale_y >> 1) >> 14) + (long long)offset_y >> 16),
      (int)((((long long)right >> 1) * ((long long)scale_x >> 1) >> 14) + (long long)offset_x >> 16),
      (int)((((long long)bottom >> 1) * ((long long)scale_y >> 1) >> 14) + (long long)offset_y >> 16), alpha_byte & 255,
      red_byte & 255, green_byte & 255, blue_byte & 255);
}

void Quad_LoadTexture(Quad *quad, String *name, int use_cache) {
  int name_copy;
  int *loaded;
  int *texture;
  ByteStream *width;
  int name_chars;

  String_CopyConstruct((String *)&name_copy, name);
  quad->is_cached = use_cache;
  if (use_cache != 0) {
    loaded = TextureManager_Load(quad->engine->textures, (String *)&name_copy, 1, 1);
  } else {
    loaded = Texture_Create(NULL, quad->engine, (String *)&name_copy, 1, 2);
  }
  quad->texture = (Quad *)loaded;
  quad->texture_coords = 0;
  quad->v_top = 0x10000;
  quad->u_right = 0;
  quad->v_bottom = 0;
  quad->u_far_right = 0x10000;
  quad->unknown_d4 = 0x10000;
  quad->unknown_dc = 0;
  quad->u_far_right_2 = 0x10000;
  texture = (int *)quad->texture;
  width = NULL;
  if (texture != NULL) {
    quad->height = texture[3];
    width = (ByteStream *)texture[4];
    quad->width = width;
  }
  name_chars = name_copy;
  FREE(name_chars);
}

void Quad_MoveTo(Quad *quad, Vec3 *point) {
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
  quad->position.x = x;
  quad->position.y = y;
  corner.x = x;
  corner.y = y;
  corner.z = 0;
  Vec3_Copy(&quad->vertices, &corner);
  top = quad->position.y;
  height = quad->height;
  corner.x = quad->position.x;
  corner.y = top + height;
  corner.z = 0;
  Vec3_Copy(&quad->vertex_1, &corner);
  corner_y = quad->position.y;
  corner.x = quad->position.x + (int)quad->width;
  corner.y = corner_y;
  corner.z = 0;
  Vec3_Copy(&quad->vertex_2, &corner);
  far_height = quad->height;
  far_top = quad->position.y;
  corner.x = quad->position.x + (int)quad->width;
  corner.y = far_top + far_height;
  corner.z = 0;
  Vec3_Copy(&quad->vertex_3, &corner);
}

void Quad_Render(Quad *quad) {
  ByteTextureCoords texture_coords;
  TriangleIndex indices;
  LevelView *renderer;
  MethodTable *method_table;
  int method_offset;
  int blend_result;
  LevelView *blend_renderer;
  MethodTable *blend_table;
  int blend_offset;

  Renderer_PushMatrix((RenderContext *)quad);
  VCALL(quad->renderer, RENDERER_SET_NORMALS)(quad->renderer, 1);
  VCALL(quad->renderer, RENDERER_SET_VERTICES)(quad->renderer, 1);
  VCALL(quad->renderer, RENDERER_SET_BLEND_MODE)(quad->renderer, 0);
  EnableClientState(1);
  if (quad->is_translate_first == 0) {
    Render_Rotate((unsigned int)quad->rotation_x, 0, 0x10000, 0);
    Render_Rotate((unsigned int)quad->rotation_y, 0x10000, 0, 0);
    Render_Rotate((unsigned int)quad->rotation_z, 0, 0, 0x10000);
    Render_Translate(quad->position.x, quad->position.y, quad->position.z);
  } else {
    Render_Translate(quad->position.x, quad->position.y, quad->position.z);
    Render_Rotate((unsigned int)quad->rotation_x, 0, 0x10000, 0);
    Render_Rotate((unsigned int)quad->rotation_y, 0x10000, 0, 0);
    Render_Rotate((unsigned int)quad->rotation_z, 0, 0, 0x10000);
  }
  Renderer_Scale(quad->scale.x, quad->scale.y, quad->scale.z);
  texture_coords.unknown_0 = (signed char)Quad_ColourToByte(quad, quad->texture_coords);
  texture_coords.unknown_1 = (signed char)Quad_ColourToByte(quad, quad->v_top);
  texture_coords.unknown_2 = (signed char)Quad_ColourToByte(quad, quad->u_right);
  texture_coords.unknown_3 = (signed char)Quad_ColourToByte(quad, quad->v_bottom);
  texture_coords.unknown_4 = (signed char)Quad_ColourToByte(quad, quad->u_far_right);
  texture_coords.unknown_5 = (signed char)Quad_ColourToByte(quad, quad->unknown_d4);
  texture_coords.unknown_6 = (signed char)Quad_ColourToByte(quad, quad->u_far_right_2);
  texture_coords.unknown_7 = (signed char)Quad_ColourToByte(quad, quad->unknown_dc);
  Render_SetTexCoordPointer(2, 5120, 0, &texture_coords);
  Render_SetVertexCount(4);
  Render_SetVertexPointer(3, 5132, 0, &quad->vertices);
  Render_SetColourPointer(4, 5132, 0, &quad->unknown_34);
  VCALL(quad->renderer, RENDERER_SET_TEXTURE)(quad->renderer, quad->texture->methods);
  if (quad->is_blended != 0) {
    renderer = quad->renderer;
    method_table = (MethodTable *)renderer->engine;
    method_offset = method_table->method_offset;
    ((Function)(method_offset + (int)method_table))(renderer, quad->blend_mode);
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
  blend_result = quad->is_blended;
  if (blend_result != 0) {
    blend_renderer = quad->renderer;
    blend_table = (MethodTable *)blend_renderer->engine;
    blend_offset = blend_table->method_offset;
    blend_result = ((Function)(blend_offset + (int)blend_table))(blend_renderer, 0);
  }
  Renderer_PopMatrix((RenderContext *)blend_result);
}

void Quad_SetAlpha(Quad *quad, int alpha) {
  int corner;

  corner = 0;
  do {
    *(int *)((int)quad + corner * 16 + 64) = alpha;
    corner++;
  } while (corner < 4);
}

void Quad_SetColour(Quad *quad, int red, int green, int blue, int alpha) {
  Colour colour;
  int corner;

  corner = 0;
  do {
    colour.alpha = alpha;
    colour.red = red;
    colour.green = green;
    colour.blue = blue;
    Rect_Copy((Destination *)((int)quad + corner * 16 + 52), &colour);
    corner++;
  } while (corner < 4);
}

void Quad_SetCorners(Quad *quad, Vec3 *corner_a, Vec3 *corner_b, Vec3 *corner_c, Vec3 *corner_d) {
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
  Vec3_Copy(&quad->vertices, &first);
  Vec3_Copy(&quad->vertex_1, &second);
  Vec3_Copy(&quad->vertex_2, &third);
  Vec3_Copy(&quad->vertex_3, &fourth);
}

void Quad_SetRect(Quad *quad, int x, int y, unsigned int width, unsigned int height) {
  Vec3 corner;
  int half_width;
  int half_height;
  int bottom_y;
  int top_y;
  int far_bottom_y;

  quad->width = (ByteStream *)width;
  half_width = (int)(width + (width >> 31)) >> 1;
  quad->position.x = x;
  quad->position.y = y;
  quad->height = height;
  half_height = (int)(height + (height >> 31)) >> 1;
  corner.y = y - half_height;
  corner.z = 0;
  corner.x = x - half_width;
  Vec3_Copy(&quad->vertices, &corner);
  bottom_y = quad->position.y;
  corner.x = quad->position.x - half_width;
  corner.y = half_height + bottom_y;
  corner.z = 0;
  Vec3_Copy(&quad->vertex_1, &corner);
  top_y = quad->position.y;
  corner.x = half_width + quad->position.x;
  corner.y = top_y - half_height;
  corner.z = 0;
  Vec3_Copy(&quad->vertex_2, &corner);
  far_bottom_y = quad->position.y;
  corner.x = half_width + quad->position.x;
  corner.y = half_height + far_bottom_y;
  corner.z = 0;
  Vec3_Copy(&quad->vertex_3, &corner);
}

void Quad_SetScale(Quad *quad, int x, int y, int z) {
  quad->scale.x = x;
  quad->scale.y = y;
  quad->scale.z = z;
}

void Quad_SetTranslation(Quad *quad, int x, int y, int z) {
  quad->position.x = x;
  quad->position.y = y;
  quad->position.z = z;
}

void Quad_Transform(Quad *quad, MatrixData *matrix) {
  int rotation[16];
  TransformedPoint point;

  Matrix_CreateCopy((Matrix *)rotation, matrix);
  Matrix_SetTranslation((Matrix *)rotation, 0, 0, 0);
  Matrix_TransformNormal(&point, (Matrix *)rotation, &quad->vertices);
  Vec3_Copy(&quad->vertices, (Vec3 *)&point);
  Matrix_TransformNormal(&point, (Matrix *)rotation, &quad->vertex_1);
  Vec3_Copy(&quad->vertex_1, (Vec3 *)&point);
  Matrix_TransformNormal(&point, (Matrix *)rotation, &quad->vertex_2);
  Vec3_Copy(&quad->vertex_2, (Vec3 *)&point);
  Matrix_TransformNormal(&point, (Matrix *)rotation, &quad->vertex_3);
  Vec3_Copy(&quad->vertex_3, (Vec3 *)&point);
  quad->position.x = matrix->unknown_30;
  quad->position.y = matrix->unknown_34;
  quad->position.z = matrix->unknown_38;
  Matrix_Destroy((Matrix *)rotation, 0);
}

void Quad_UpdateTextureCoords(Quad *quad) {
  Quad *self_quad;

  self_quad = quad;
  VCALL(self_quad, QUAD_SET_TEXTURE_COORDS)(self_quad, quad->u_far_right, quad->unknown_d4, quad->texture_coords,
                                            quad->v_top, quad->u_far_right_2, quad->unknown_dc, quad->u_right,
                                            quad->v_bottom);
}

Quad *Quad_Destroy(Quad *quad, int free_memory) {
  Quad *result;

  quad->methods = (int)Quad_methods;
  Array_Destruct((int)quad + 100, (int)&quad->vertex_2.z, -16, (int)ColourSlot_Destroy);
  result = (Quad *)Array_Destruct((int)&quad->vertex_3, (int)quad - 8, -12, (int)PointSlot_Destroy);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)quad);
  }
  return result;
}

Sprite *Sprite_Create(Sprite *sprite, Engine *engine) {
  if (sprite == NULL) {
    sprite = (Sprite *)operator_new(244);
    if (sprite == NULL) {
      sprite = NULL;
      return sprite;
    }
  }
  TexturedQuad_Create((TexturedQuad *)sprite, engine);
  sprite->methods = (int)Sprite_methods;
  sprite->unknown_a4 = 1;
  return sprite;
}

void Sprite_BlendSpanRows(StepU *step_u, Edge *edge, EdgeRight *edge_right, Texture3 *texture,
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
  dv = step_u->dv;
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
      *(short *)&*pixel =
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

void Sprite_GetPosition(Position *position, AdamSprite *sprite) {
  ImageSource *source;

  source = (ImageSource *)((int)sprite + 116);
  position->x = source->chars;
  position->y = source->source_depth;
  position->z = (char *)source->source_palette;
}

void Sprite_LoadTexture(Sprite *sprite, String *name, int use_cache) {
  int name_copy;
  int *texture;
  int name_chars;

  String_CopyConstruct((String *)&name_copy, name);
  sprite->is_cached = use_cache;
  if (use_cache != 0) {
    texture = TextureManager_Load(sprite->engine->textures, (String *)&name_copy, 0, 1);
  } else {
    texture = Texture_Create(NULL, sprite->engine, (String *)&name_copy, 0, 1);
  }
  sprite->texture = texture;
  if (texture != NULL) {
    sprite->unknown_e4 = 1;
  }
  sprite->unknown_c0 = 0;
  sprite->unknown_c4 = 0;
  sprite->unknown_c8 = 0;
  sprite->unknown_cc = 0x10000;
  sprite->unknown_d4 = 0;
  sprite->unknown_d0 = 0x10000;
  sprite->unknown_d8 = 0x10000;
  sprite->unknown_dc = 0x10000;
  sprite->unknown_bc = 1;
  name_chars = name_copy;
  FREE(name_chars);
}

// Draws a sprite as a textured square, spinning it first if asked.
Quad *Sprite_Render(Quad *quad, int rotate) {
  int indices[3];
  int texture_coords[8];
  ByteTextureCoords byte_texture_coords;
  BlitImage texture_matrix;
  CameraNode *centre_x;
  char *centre_y;
  LevelView *renderer;
  MethodTable *method_table;
  int method_offset;
  int blend_result;
  LevelView *blend_renderer;
  MethodTable *blend_table;
  int blend_offset;

  if (quad->texture == NULL) {
    return quad->texture;
  }
  memcpy(indices, table_52, 12);
  Renderer_PushMatrix(
      (RenderContext *)Array_Construct((int)texture_coords, (int)&texture_coords[8], 8, (int)TextureCoord_Create));
  *texture_coords = quad->texture_coords;
  texture_coords[2] = quad->u_right;
  texture_coords[4] = quad->u_far_right;
  texture_coords[6] = quad->u_far_right_2;
  texture_coords[1] = 0x10000 - quad->v_top;
  texture_coords[3] = 0x10000 - quad->v_bottom;
  texture_coords[5] = 0x10000 - quad->unknown_d4;
  texture_coords[7] = 0x10000 - quad->unknown_dc;
  VCALL(quad->renderer, RENDERER_SET_NORMALS)(quad->renderer, 1);
  VCALL(quad->renderer, RENDERER_SET_VERTICES)(quad->renderer, 1);
  VCALL(quad->renderer, RENDERER_SET_BLEND_MODE)(quad->renderer, 0);
  if (rotate != 0) {
    centre_x = (CameraNode *)(quad->position.x + ((int)quad->width >> 1));
    centre_y = (char *)(quad->position.y + (quad->height >> 1));
    Render_Translate((int)centre_x, (int)centre_y, 0);
    Render_Rotate((unsigned int)quad->rotation_z, 0, 0, 0x10000);
    Render_Translate(-(int)centre_x, -(int)centre_y, 0);
  }
  EnableClientState(1);
  Render_SetVertexPointer(3, 5132, 0, &quad->vertices);
  VCALL(quad->renderer, RENDERER_SET_TEXTURE)(quad->renderer, quad->texture->methods);
  Render_SetVertexCount(4);
  byte_texture_coords.unknown_0 = (signed char)Quad_ColourToByte(quad, *texture_coords);
  byte_texture_coords.unknown_1 = (signed char)(255 - Quad_ColourToByte(quad, texture_coords[1]));
  byte_texture_coords.unknown_2 = (signed char)Quad_ColourToByte(quad, texture_coords[2]);
  byte_texture_coords.unknown_3 = (signed char)(255 - Quad_ColourToByte(quad, texture_coords[3]));
  byte_texture_coords.unknown_4 = (signed char)Quad_ColourToByte(quad, texture_coords[4]);
  byte_texture_coords.unknown_5 = (signed char)(255 - Quad_ColourToByte(quad, texture_coords[5]));
  byte_texture_coords.unknown_6 = (signed char)Quad_ColourToByte(quad, texture_coords[6]);
  byte_texture_coords.unknown_7 = (signed char)(255 - Quad_ColourToByte(quad, texture_coords[7]));
  BlitImage_Create(&texture_matrix);
  BlitImage_SetSourceRect(&texture_matrix, quad->texture_coords, 0x10000 - quad->v_top, quad->u_far_right_2,
                          0x10000 - quad->unknown_dc);
  BlitImage_SetScale(&texture_matrix, 0x10000, 0x10000);
  BlitImage_SetSize(&texture_matrix, (int)quad->width >> 16, quad->height >> 16);
  BlitImage_SetPosition(&texture_matrix, quad->position.x >> 16, quad->position.y >> 16);
  Render_SetTexCoordPointer(2, 5120, 0, &byte_texture_coords);
  Render_SetColourPointer(4, 5132, 0, &quad->unknown_34);
  if (quad->is_blended != 0) {
    renderer = quad->renderer;
    method_table = (MethodTable *)renderer->engine;
    method_offset = method_table->method_offset;
    ((Function)(method_offset + (int)method_table))(renderer, quad->blend_mode);
  }
  Render_Disable(2884);
  Render_SetDrawMode(1);
  BlitImage_Draw(&texture_matrix);
  Renderer_Enable(2884);
  blend_result = quad->is_blended;
  if (blend_result != 0) {
    blend_renderer = quad->renderer;
    blend_table = (MethodTable *)blend_renderer->engine;
    blend_offset = blend_table->method_offset;
    blend_result = ((Function)(blend_offset + (int)blend_table))(blend_renderer, 0);
  }
  Renderer_PopMatrix((RenderContext *)blend_result);
  return (Quad *)Array_Destruct((int)&texture_coords[6], (int)texture_coords - 8, -8, (int)TextureCoord_Destroy);
}

void Sprite_RenderAnimated(Quad *sprite) {
  TriangleIndex indices;
  Frame *frame;
  unsigned int next_frame;

  frame = (Frame *)&sprite->camera_node->methods[sprite->next_frame];
  VCALL(sprite->engine->renderer, RENDERER_SET_TEXTURE)(sprite->engine->renderer, *frame->unknown_0);
  next_frame = sprite->next_frame + 1;
  sprite->next_frame = next_frame;
  if (*(unsigned int *)&sprite->scroll_v <= next_frame) {
    sprite->next_frame = 0;
  }
  Renderer_PushMatrix(memcpy(&indices, empty_text_2, 12));
  EnableClientState(1);
  VCALL(sprite->renderer, RENDERER_SET_VERTICES)(sprite->renderer, 1);
  VCALL(sprite->renderer, RENDERER_SET_NORMALS)(sprite->renderer, 1);
  if (sprite->is_translate_first == 0) {
    Render_Rotate((unsigned int)sprite->rotation_x, 0, 0x10000, 0);
    Render_Rotate((unsigned int)sprite->rotation_y, 0x10000, 0, 0);
    Render_Rotate((unsigned int)sprite->rotation_z, 0, 0, 0x10000);
    Render_Translate(sprite->position.x, sprite->position.y, sprite->position.z);
  } else {
    Render_Translate(sprite->position.x, sprite->position.y, sprite->position.z);
    Render_Rotate((unsigned int)sprite->rotation_x, 0, 0x10000, 0);
    Render_Rotate((unsigned int)sprite->rotation_y, 0x10000, 0, 0);
    Render_Rotate((unsigned int)sprite->rotation_z, 0, 0, 0x10000);
  }
  Renderer_Scale(sprite->scale.x, sprite->scale.y, sprite->scale.z);
  Render_SetVertexPointer(3, 5132, 0, &sprite->vertices);
  Render_SetColourPointer(4, 5132, 0, &sprite->unknown_34);
  Render_SetTexCoordPointer(2, 5132, 0, (ByteTextureCoords *)&sprite->texture_coords);
  VCALL(sprite->renderer, RENDERER_SET_DEPTH_WRITE)(sprite->renderer, 1);
  Render_Disable(2884);
  Render_DrawElements(6, 6, 5123, &indices);
  Renderer_Enable(2884);
  VCALL(sprite->renderer, RENDERER_SET_DEPTH_WRITE)(sprite->renderer, 0);
  Renderer_PopMatrix(Render_DisableClientState(1));
}

void Sprite_RenderScrolling(Quad *sprite) {
  TriangleIndex indices;
  CameraNode *scroll_u;
  int scroll_v;
  LevelView *renderer;
  MethodTable *method_table;
  int method_offset;
  LevelView *blend_renderer;
  MethodTable *blend_table;
  int blend_offset;

  scroll_u = (CameraNode *)((int)sprite->camera_node + (int)sprite->width);
  sprite->camera_node = scroll_u;
  if ((int)scroll_u > 0x10000) {
    sprite->camera_node = (CameraNode *)0x10000;
  }
  scroll_v = sprite->scroll_v + sprite->height;
  sprite->scroll_v = scroll_v;
  if (scroll_v > 0x10000) {
    sprite->scroll_v = 0x10000;
  }
  Renderer_PushMatrix((RenderContext *)scroll_v);
  memcpy(&indices, empty_text_3, 12);
  EnableClientState(1);
  VCALL(sprite->renderer, RENDERER_SET_VERTICES)(sprite->renderer, 1);
  VCALL(sprite->renderer, RENDERER_SET_NORMALS)(sprite->renderer, 1);
  if (sprite->is_translate_first == 0) {
    Render_Rotate((unsigned int)sprite->rotation_x, 0, 0x10000, 0);
    Render_Rotate((unsigned int)sprite->rotation_y, 0x10000, 0, 0);
    Render_Rotate((unsigned int)sprite->rotation_z, 0, 0, 0x10000);
    Render_Translate(sprite->position.x, sprite->position.y, sprite->position.z);
  } else {
    Render_Translate(sprite->position.x, sprite->position.y, sprite->position.z);
    Render_Rotate((unsigned int)sprite->rotation_x, 0, 0x10000, 0);
    Render_Rotate((unsigned int)sprite->rotation_y, 0x10000, 0, 0);
    Render_Rotate((unsigned int)sprite->rotation_z, 0, 0, 0x10000);
  }
  Renderer_Scale(sprite->scale.x, sprite->scale.y, sprite->scale.z);
  Render_SetVertexPointer(3, 5132, 0, &sprite->vertices);
  Render_SetColourPointer(4, 5132, 0, &sprite->unknown_34);
  Render_SetTexCoordPointer(2, 5132, 0, (ByteTextureCoords *)&sprite->texture_coords);
  VCALL(sprite->engine->renderer, RENDERER_SET_TEXTURE)(sprite->engine->renderer, sprite->texture->methods);
  if (sprite->is_blended != 0) {
    renderer = sprite->renderer;
    method_table = (MethodTable *)renderer->engine;
    method_offset = method_table->method_offset;
    ((Function)(method_offset + (int)method_table))(renderer, 1);
  }
  Renderer_SetMatrixMode(3);
  Render_Translate((int)sprite->camera_node, sprite->scroll_v, 0);
  Render_Disable(2884);
  Render_DrawElements(6, 6, 5123, &indices);
  Renderer_Enable(2884);
  if (sprite->is_blended != 0) {
    blend_renderer = sprite->renderer;
    blend_table = (MethodTable *)blend_renderer->engine;
    blend_offset = blend_table->method_offset;
    ((Function)(blend_offset + (int)blend_table))(blend_renderer, 0);
  }
  Renderer_LoadIdentity(Render_DisableClientState(1));
  Renderer_PopMatrix(Renderer_SetMatrixMode(0));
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
  Vec3_Copy(&quad->vertices, &corner);
  top = quad->position.y;
  height = quad->height;
  corner.x = quad->position.x;
  corner.y = top + height;
  corner.z = 0;
  Vec3_Copy(&quad->vertex_1, &corner);
  corner_y = quad->position.y;
  corner.x = quad->position.x + (int)quad->width;
  corner.y = corner_y;
  corner.z = 0;
  Vec3_Copy(&quad->vertex_2, &corner);
  far_height = quad->height;
  far_top = quad->position.y;
  corner.x = quad->position.x + (int)quad->width;
  corner.y = far_top + far_height;
  corner.z = 0;
  return Vec3_Copy(&quad->vertex_3, &corner);
}

void Sprite_SetSize(Quad *quad, int x, int y, int width, int height) {
  Vec3 corner;
  int bottom_top;
  int right_top;
  int far_top;

  quad->position.x = x;
  quad->position.y = y;
  quad->width = (ByteStream *)width;
  quad->height = height;
  corner.x = x;
  corner.y = y;
  corner.z = 0;
  Vec3_Copy(&quad->vertices, &corner);
  bottom_top = quad->position.y;
  corner.x = quad->position.x;
  corner.y = bottom_top + height;
  corner.z = 0;
  Vec3_Copy(&quad->vertex_1, &corner);
  right_top = quad->position.y;
  corner.x = quad->position.x + width;
  corner.y = right_top;
  corner.z = 0;
  Vec3_Copy(&quad->vertex_2, &corner);
  far_top = quad->position.y;
  corner.x = quad->position.x + width;
  corner.y = far_top + height;
  corner.z = 0;
  Vec3_Copy(&quad->vertex_3, &corner);
}

void Sprite_SetTextureRect(Quad *quad, int left, int top, int right, int bottom) {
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

  if (quad->texture != NULL) {
    scaled_left = left * 16;
    texture_width = quad->texture->vertex_1.x * 0x10000;
    texture_height = quad->texture->vertices.z * 0x10000;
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
    quad->texture_coords = u_left;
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
    quad->v_top = v_top;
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
    quad->u_right = u_right;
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
    quad->v_bottom = v_bottom;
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
    quad->u_far_right = u_far_right;
    if (texture_height != 0) {
      if (texture_height < 4096) {
        safe_height_3 = 4096;
      } else {
        safe_height_3 = texture_height;
      }
      CheckDivisor(safe_height_3 >> 12);
    }
    quad->unknown_d4 = work[4];
    if (texture_width != 0) {
      if (texture_width < 4096) {
        texture_width = 4096;
      }
      CheckDivisor(texture_width >> 12);
    }
    quad->u_far_right_2 = u_far_right;
    if (texture_height != 0) {
      if (texture_height < 4096) {
        texture_height = 4096;
      }
      CheckDivisor(texture_height >> 12);
    }
    quad->unknown_dc = work[3];
    top_left_y = quad->position.y;
    *work = quad->position.x + left;
    work[1] = top_left_y + top;
    work[2] = 0;
    Vec3_Copy(&quad->vertices, (Vec3 *)work);
    bottom_left_y = quad->position.y;
    *work = quad->position.x + left;
    work[1] = bottom_left_y + bottom;
    work[2] = 0;
    Vec3_Copy(&quad->vertex_1, (Vec3 *)work);
    top_right_y = quad->position.y;
    *work = quad->position.x + right;
    work[1] = top_right_y + top;
    work[2] = 0;
    Vec3_Copy(&quad->vertex_2, (Vec3 *)work);
    bottom_right_y = quad->position.y;
    *work = quad->position.x + right;
    work[1] = bottom_right_y + bottom;
    work[2] = 0;
    Vec3_Copy(&quad->vertex_3, (Vec3 *)work);
  }
}

Quad *Sprite_Destroy(Sprite *sprite, int free_memory) {
  Quad *result;

  sprite->methods = (int)Sprite_methods;
  if (sprite->is_cached == 0 && sprite->texture != NULL) {
    Texture_Destroy(sprite->texture, 1);
    sprite->texture = NULL;
  }
  result = TexturedQuad_Destroy((TexturedQuad *)sprite, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)sprite);
  }
  return result;
}

TexturedQuad *TexturedQuad_Create(TexturedQuad *quad, Engine *engine) {
  if (quad == NULL) {
    quad = (TexturedQuad *)operator_new(236);
    if (quad == NULL) {
      quad = NULL;
      return quad;
    }
  }
  Quad_Create((Quad *)quad, engine);
  quad->methods = (int)TexturedQuad_methods;
  Array_Construct((int)&quad->coder, (int)&quad->coder.offset.z, 8, (int)TextureCoord_Create);
  Quad_SetColour((Quad *)quad, 0x10000, 0x10000, 0x10000, 0x10000);
  quad->coder.offset.z = 0;
  quad->coder.low = 0;
  quad->coder.range = 0;
  quad->coder.range_step = 0;
  quad->coder.link.x = 0x10000;
  quad->coder.link.z = 0;
  quad->coder.link.y = 0x10000;
  quad->coder.offset.x = 0x10000;
  quad->coder.offset.y = 0x10000;
  quad->unknown_bc = 1;
  return quad;
}

TexturedQuad *TexturedQuad_CreateEmpty(TexturedQuad *quad) {
  if (quad == NULL) {
    quad = (TexturedQuad *)operator_new(236);
    if (quad == NULL) {
      quad = NULL;
      return quad;
    }
  }
  Quad_CreateWithoutEngine((Quad *)quad);
  quad->methods = (int)TexturedQuad_methods;
  Array_Construct((int)&quad->coder, (int)&quad->coder.offset.z, 8, (int)TextureCoord_Create);
  quad->coder.offset.z = 0;
  quad->coder.offset_2.x = 0;
  quad->coder.low = 0;
  quad->coder.range = 0;
  quad->coder.range_step = 0;
  quad->coder.link.x = 0x10000;
  quad->coder.link.z = 0;
  quad->coder.link.y = 0x10000;
  quad->coder.offset.x = 0x10000;
  quad->coder.offset.y = 0x10000;
  quad->unknown_bc = 1;
  return quad;
}

Quad *TexturedQuad_Destroy(TexturedQuad *quad, int free_memory) {
  int *zero;
  int *texture;
  Quad *result;

  zero = NULL;
  quad->methods = (int)TexturedQuad_methods;
  if (quad->coder.offset_2.y == 0 && quad->coder.offset_2.x != 0) {
    texture = (int *)quad->coder.offset.z;
    if (texture != NULL) {
      Texture_Destroy(texture, 1);
      quad->coder.offset.z = (int)zero;
    }
  }
  Array_Destruct((int)&quad->coder.offset, (int)&quad->unknown_b8, -8, (int)TextureCoord_Destroy);
  quad->methods = (int)Quad_methods;
  Array_Destruct((int)quad + 100, (int)quad + 36, -16, (int)ColourSlot_Destroy);
  result = (Quad *)Array_Destruct((int)quad + 40, (int)quad - 8, -12, (int)PointSlot_Destroy);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)quad);
  }
  return result;
}

void AnimatedSprite_Load(AnimatedSprite *sprite, AnyData *path) {
  char prefix[32];
  char number_text[32];
  char frame_name[32];
  int position;
  Name *name;
  char *text;
  int frame;
  BrewHelpers *helpers;
  FormatFunction *format_function;
  NameBuffer *name_length;
  int *texture;
  Name *name_chars;

  position = 0;
  MEMSET(prefix, 0, 32);
  text = ResourceManager_LoadById(sprite->engine->resources, path, NULL);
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
      helpers = GET_HELPER();
      format_function = (FormatFunction *)helpers->sprintf;
      ((Function)format_function)(number_text, "0%d", frame);
    }
    STRCPY(frame_name, prefix);
    STRCAT(frame_name, number_text);
    name = NULL;
    name_length = (NameBuffer *)STRLEN(frame_name);
    if (String_Allocate((String *)&name, (int)name_length) != NULL) {
      name->length = (Buffer *)name_length;
      String_CopyChars((String *)&name, frame_name);
    }
    if (!1) {
      operator_delete_array((int)frame_name);
    }
    texture = Texture_Create(NULL, sprite->engine, (String *)&name, 0, 1);
    name_chars = name;
    FREE(name_chars);
    PtrList_Append(&sprite->frames, texture);
  }
  ResourceManager_UnloadById(sprite->engine->resources, path);
}

void AnimatedSprite_SetPosition(Sprite *sprite, int x, CameraNode *y, char *z) {
  Position6 position;

  position.x = x;
  position.camera_node = y;
  position.z = z;
  sprite->x = x;
  sprite->camera_node = y;
  sprite->z = z;
  Vec3_Copy(&sprite->position, (Vec3 *)&position);
}

void SpriteSheet_SelectRect(SpriteSheet *sheet, Quad *sprite, int left, int top, int right, int bottom) {
  Sprite_SetSize(sprite, 0, 0, (right - left) * 0x10000, (bottom - top) * 0x10000);
  Sprite_SetTextureRect(sprite, left * 0x10000, top * 0x10000, right * 0x10000, bottom * 0x10000);
}
