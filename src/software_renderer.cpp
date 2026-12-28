// Draws the 3D scene: state, clipping, lighting and the choice of drawing routine.

#include "bioshock.h"

int RendererBase::CreateBlankTexture(int *texture_id) {
  short *pixels;

  pixels = (short *)operator new[](0x40000);
  MEMSET(pixels, 0, 0x40000);
  Renderer_GenerateTextureIds(1, (Texture *)texture_id);
  Renderer_BindTexture(1, *texture_id);
  Renderer_SetTextureImage(1, 0, 4, 128, 128, 0, 1, 5121, pixels);
  Renderer_SetTextureParameter(1, 1, 1);
  Renderer_SetTextureParameter(1, 0, 1);
  operator delete[]((void *)(int)pixels);
}

void SoftwareRenderer::CreateFrameBuffer(int bits_per_pixel) {
  int bit_count;

  this->bits_per_pixel = bits_per_pixel;
  ((GameEngine *)NULL)->GetInstance()->context->bits_per_pixel = (signed char)bits_per_pixel;
  bit_count = (int)width * height * this->bits_per_pixel;
  frame_buffer = (int)MALLOC((int)(bit_count + ((unsigned int)(bit_count >> 31) >> 29)) >> 3);
}

// Sorts the level's meshes into the renderer's blended and opaque lists, loading each texture only once.
void SoftwareRenderer::AddLevelMeshes(Model *level) {
  StringArray *blended_list;
  StringArray *opaque_list;
  unsigned int mesh_index;
  int mesh_offset;
  LevelMesh *mesh;
  unsigned int blended_texture_count;
  unsigned int cache_index;
  unsigned int resource_count;
  unsigned int i;
  int resource_id;
  int texture_id;
  int resource_offset;
  CachedTexture *cached_texture;
  CachedTexture *found_texture;
  LevelMesh *added_mesh;
  unsigned int opaque_texture_count;
  unsigned int opaque_cache_index;
  unsigned int opaque_resource_count;
  unsigned int j;
  int opaque_resource_id;
  int opaque_texture_id;
  int opaque_resource_offset;
  OpaqueCachedTexture *opaque_cached_texture;
  OpaqueCachedTexture *opaque_found_texture;
  StringArray *target_list;

  blended_list = &unknown_48.unknown_14;
  opaque_list = &string_array_2;
  mesh_index = 0;
next_mesh:;
  while (level->part_count > mesh_index) {
    mesh_offset = 123 * mesh_index;
    mesh = (LevelMesh *)((int)level->meshes + mesh_offset * 4);
    if (mesh->blend_mode != 0) {
      blended_texture_count = item_array_2.index;
      cache_index = 0;
      while (blended_texture_count > cache_index) {
        cached_texture = (CachedTexture *)&((Item4 **)item_array_2.item)[cache_index];
        if (cached_texture->unknown_0->unknown_0 != mesh->texture_id) {
          cache_index++;
          continue;
        }
        found_texture = (CachedTexture *)&((Item4 **)item_array_2.item)[cache_index];
        mesh->texture = *found_texture->unknown_0->unknown_48;
      add_to_blended:;
        added_mesh = (LevelMesh *)((int)level->meshes + mesh_offset * 4);
        target_list = blended_list;
        goto append_mesh;
      }
      if (!0) {
        resource_count = *(int *)&level->resource_count;
        for (i = 0; resource_count > i; i++) {
          resource_id = *(int *)((int)level->materials + 21 * i * 4);
          texture_id = mesh->texture_id;
          if (resource_id == texture_id) {
            resource_offset = 21 * i;
            item_array_2.Append((Item4 *)((int)level->materials + resource_offset * 4), resource_id, texture_id);
            *(int *)((int)level->meshes + mesh_offset * 4 + 332) =
                *(int *)*(int *)((int)level->materials + resource_offset * 4 + 72);
            break;
          }
        }
      }
      goto add_to_blended;
    }
    opaque_texture_count = item_array.index;
    opaque_cache_index = 0;
    while (opaque_texture_count > opaque_cache_index) {
      opaque_cached_texture = (OpaqueCachedTexture *)&((Item4 **)item_array.item)[opaque_cache_index];
      if (opaque_cached_texture->unknown_0->unknown_0 != mesh->texture_id) {
        opaque_cache_index++;
        continue;
      }
      opaque_found_texture = (OpaqueCachedTexture *)&((Item4 **)item_array.item)[opaque_cache_index];
      mesh->texture = *opaque_found_texture->unknown_0->unknown_48;
    add_to_opaque:;
      added_mesh = (LevelMesh *)((int)level->meshes + mesh_offset * 4);
      target_list = opaque_list;
    append_mesh:;
      target_list->Add(added_mesh);
      mesh_index++;
      triangle_count = *(short *)((int)level->meshes + mesh_offset * 4 + 300) + triangle_count;
      goto next_mesh;
    }
    if (!0) {
      opaque_resource_count = *(int *)&level->resource_count;
      for (j = 0; opaque_resource_count > j; j++) {
        opaque_resource_id = *(int *)((int)level->materials + 21 * j * 4);
        opaque_texture_id = mesh->texture_id;
        if (opaque_resource_id == opaque_texture_id) {
          opaque_resource_offset = 21 * j;
          item_array.Append((Item4 *)((int)level->materials + opaque_resource_offset * 4), opaque_resource_id,
                            opaque_texture_id);
          *(int *)((int)level->meshes + mesh_offset * 4 + 332) =
              *(int *)*(int *)((int)level->materials + opaque_resource_offset * 4 + 72);
          break;
        }
      }
    }
    goto add_to_opaque;
  }
}

void Renderer_BindTexture(int target, int texture_id) {
  RenderState *renderer;
  unsigned int slot;
  unsigned int free_slot;
  short slot_index;

  renderer = ((GameEngine *)NULL)->GetInstance()->context;
  slot = 0;
  do {
    slot_index = (short)slot;
    if (*(int *)((int)renderer + slot * 60 + 16136) == texture_id) {
    select_slot:;
      *(short *)&renderer->current_texture = slot_index;
      return;
    }
    slot++;
  } while (slot < 100);
  if (0) {
    return;
  }
  free_slot = 0;
  do {
    slot_index = (short)free_slot;
    if (*(int *)((int)renderer + free_slot * 60 + 16136) != -1) {
      free_slot++;
      continue;
    }
    *(int *)((int)renderer + free_slot * 60 + 16136) = texture_id;
    goto select_slot;
  } while (free_slot < 100);
}

void SoftwareRenderer::BuildDrawLists() {
  TransformedPoint view_position;
  Matrix *camera_matrix;
  unsigned int i;
  DrawNode *old_entry;
  unsigned int j;
  DrawNode *old_second_entry;
  unsigned int new_index;
  unsigned int new_second_index;
  unsigned int k;
  unsigned int m;
  int *second_mesh;
  int *first_mesh;

  camera_matrix = (Matrix *)((int)engine->camera + 4);
  if (blended_draw_entries != NULL) {
    for (i = 0; *&unknown_48.unknown_14.opaque_mesh_count > i; i++) {
      old_entry = blended_draw_entries[i];
      if (old_entry != NULL) {
        old_entry->Free(1);
        blended_draw_entries[i] = NULL;
      }
    }
    operator delete[]((void *)(int)blended_draw_entries);
    blended_draw_entries = NULL;
  }
  if (opaque_draw_entries != NULL) {
    for (j = 0; string_array_2.opaque_mesh_count > j; j++) {
      old_second_entry = opaque_draw_entries[j];
      if (old_second_entry != NULL) {
        old_second_entry->Free(1);
        opaque_draw_entries[j] = NULL;
      }
    }
    operator delete[]((void *)(int)opaque_draw_entries);
    opaque_draw_entries = NULL;
  }
  new_index = 0;
  blended_draw_entries = (DrawNode **)operator new[](*(int *)&unknown_48.unknown_14.opaque_mesh_count * 4);
  for (; *&unknown_48.unknown_14.opaque_mesh_count > new_index; new_index++) {
    blended_draw_entries[new_index] = new DrawNode();
  }
  new_second_index = 0;
  opaque_draw_entries = (DrawNode **)operator new[](*(int *)&string_array_2.opaque_mesh_count * 4);
  for (; string_array_2.opaque_mesh_count > new_second_index; new_second_index++) {
    opaque_draw_entries[new_second_index] = new DrawNode();
  }
  for (k = 0; *&unknown_48.unknown_14.opaque_mesh_count > k; k++) {
    first_mesh = (int *)&((LevelMesh **)unknown_48.unknown_14.level_mesh)[k];
    blended_draw_entries[k]->mesh = *first_mesh;
    ((Matrix *)&view_position)->TransformDepthPoint(camera_matrix, (Vec3 *)(blended_draw_entries[k]->mesh + 260));
    blended_draw_entries[k]->view_position.Copy2((Vec3 *)&view_position);
  }
  for (m = 0; string_array_2.opaque_mesh_count > m; m++) {
    second_mesh = (int *)(string_array_2.level_mesh + m * 4);
    opaque_draw_entries[m]->mesh = *second_mesh;
    ((Matrix *)&view_position)->TransformDepthPoint(camera_matrix, (Vec3 *)(opaque_draw_entries[m]->mesh + 260));
    opaque_draw_entries[m]->view_position.Copy2((Vec3 *)&view_position);
  }
}

int Renderer_ClearBuffers(int clear_flags) {
  SoftwareRenderer *level;
  unsigned int row_count;
  unsigned int row;

  level = (SoftwareRenderer *)(Level *)((GameEngine *)NULL)->GetInstance()->renderer;
  row = 0;
  row_count = ((GameEngine *)NULL)->GetInstance()->context->texture_height;
  for (; row_count > row; row++) {
  }
  if ((clear_flags & 1) != 0) {
    row = level->Method28();
  }
  if ((clear_flags & 2) != 0) {
    return level->Method31();
  }
  return row;
}

void SoftwareRenderer::BeginFrame() {
  RectData rect;
  Bitmap *bitmap;

  Renderer_ClearBuffers(3);
  rect.unknown_0 = 0;
  rect.unknown_2 = 0;
  rect.unknown_4 = AT(short, this, 184);
  rect.unknown_6 = AT(short, this, 188);
  ((Function)AT(int, engine->display->unknown_0, 64))(engine->display, &bitmap);
  ((Function)AT(int, bitmap->unknown_0, 36))(bitmap, &rect, 0, 7);
  bitmap->unknown_0->callback(bitmap);
}

void Renderer_CullTriangles(Renderer5 *renderer) {
  unsigned short index_count;
  Indices4 *indices;
  int *culled;
  int index;
  Indices4 *triangle;
  unsigned short first_index;
  ClipPoint *vertices;
  int x;
  int *after_right;
  int *after_left;
  int y;
  int *after_top;
  int *after_bottom;

  index_count = renderer->index_count;
  indices = renderer->indices;
  culled = renderer->culled;
  if (index_count <= 0) {
    return;
  }
  index = 0;
  do {
    triangle = (Indices4 *)((int)indices + index * 2);
    first_index = triangle->first_index;
    vertices = renderer->vertices;
    x = (int)vertices[first_index].x;
    if ((x > 0x10000 && (int)vertices[triangle->unknown_2].x > 0x10000 &&
         (int)vertices[triangle->unknown_4].x > 0x10000) ||
        *culled != 0) {
      after_right = &culled[1];
      *culled = 1;
      culled = after_right;
    } else if (x < -65536 && (int)vertices[triangle->unknown_2].x < -65536 &&
               (int)vertices[triangle->unknown_4].x < -65536) {
      after_left = &culled[1];
      *culled = 1;
      culled = after_left;
    } else {
      y = vertices[first_index].y;
      if (y > 0x10000 && vertices[triangle->unknown_2].y > 0x10000 && vertices[triangle->unknown_4].y > 0x10000) {
        after_top = &culled[1];
        *culled = 1;
        culled = after_top;
      } else if (y < -65536 && vertices[triangle->unknown_2].y < -65536 && vertices[triangle->unknown_4].y < -65536) {
        after_bottom = &culled[1];
        *culled = 1;
        culled = after_bottom;
      } else {
        culled = &culled[1];
      }
    }
    index += 3;
  } while (index < index_count);
}

void Renderer_DeleteTextures(unsigned int count, Texture *texture_ids) {
  RenderState *render_state;
  unsigned int id_index;
  unsigned int slot;
  Texture2 *texture;
  MipData *mip_data;
  short *pixels;
  BrewHelpers *helpers;
  int palette;
  BrewHelpers *helpers2;
  int alpha;
  BrewHelpers *helpers3;

  id_index = 0;
  render_state = ((GameEngine *)NULL)->GetInstance()->context;
  for (; id_index < count; id_index++) {
    slot = 0;
    do {
      texture = (Texture2 *)((int)render_state + slot * 60);
      if (texture->texture == ((int *)texture_ids)[id_index]) {
        texture->texture = -1;
        mip_data = texture->mip_data;
        if (mip_data != NULL) {
          operator delete((void *)(int)mip_data->pixels);
          operator delete((void *)(int)texture->mip_data);
          texture->mip_data = NULL;
        }
        pixels = texture->pixels;
        if (pixels != NULL) {
          helpers = (BrewHelpers *)GET_HELPER();
          helpers->free(pixels);
        }
        texture->pixels = NULL;
        palette = texture->palette;
        if (palette != 0) {
          helpers2 = (BrewHelpers *)GET_HELPER();
          helpers2->free(palette);
        }
        texture->palette = 0;
        alpha = texture->alpha;
        if (alpha != 0) {
          helpers3 = (BrewHelpers *)GET_HELPER();
          helpers3->free(alpha);
        }
        texture->alpha = 0;
      }
      slot++;
    } while (slot < 100);
  }
}

void RendererBase::DrawBlendedMeshes() {
  unsigned int i;
  Mesh *mesh;
  int is_always_drawn;
  RendererBase *self_renderer;
  RendererBase *end_renderer;
  RendererBase *texture_renderer;
  RendererBase *draw_renderer;

  if (*(int *)&unknown_48.unknown_14.opaque_mesh_count != 0) {
    ((RenderState *)*(int *)&unknown_48.unknown_14.opaque_mesh_count)->PushMatrix();
    EnableClientState(1);
    self_renderer = this;
    self_renderer->SetLighting(0);
    Render_Disable(2884);
    for (i = 0; *&unknown_48.unknown_14.opaque_mesh_count > i; i++) {
      mesh = (Mesh *)blended_draw_entries[i]->mesh;
      if (engine->camera->TestBox((Vec3 *)((int)mesh + 140)) == 0) {
        is_always_drawn = mesh->is_always_drawn;
        if (is_always_drawn == 0) {
          goto next_mesh;
        }
      }
      texture_renderer = this;
      texture_renderer->SetTexture(mesh->texture_2);
      draw_renderer = this;
      draw_renderer->DrawMesh(mesh, 0, 1);
    next_mesh:;
    }
    Renderer_Enable(2884);
    end_renderer = this;
    ((RenderState *)end_renderer->SetDepthWrite(0))->PopMatrix();
  }
}

// Draws one level mesh with its own depth, blending and scrolling texture settings.
int RendererBase::DrawMesh(Mesh *mesh, int, int) {
  int set_depth_test;
  int set_depth_write;
  int is_blended;
  int set_blend;
  CameraNode *scroll_speed_u;
  CameraNode *scroll_u;
  int scroll_speed_v;
  int scroll_v;
  int blend_mode;
  int flags;
  RendererBase *depth_renderer;
  RendererBase *no_depth_renderer;
  RendererBase *opaque_renderer;
  RendererBase *additive_renderer;
  RendererBase *additive_depth_renderer;
  RendererBase *alpha_renderer;
  RendererBase *alpha_depth_renderer;
  RendererBase *restore_renderer;
  RendererBase *restore_blend_renderer;

  Render_SetDrawMode(0);
  set_depth_test = METHOD_ADDRESS(AT(int, AT(MethodTable *, this, 0), 88), AT(MethodTable *, this, 0));
  if ((mesh->render_flags & 4) != 0) {
    METHOD(set_depth_test)(this, 1);
    depth_renderer = this;
    depth_renderer->SetBlendMode(0);
  } else {
    METHOD(set_depth_test)(this, 0);
    no_depth_renderer = this;
    no_depth_renderer->SetBlendMode(1);
  }
  set_depth_write = METHOD_ADDRESS(AT(int, AT(MethodTable *, this, 0), 84), AT(MethodTable *, this, 0));
  if ((mesh->render_flags & 2) != 0) {
    METHOD(set_depth_write)(this, 1);
  } else {
    METHOD(set_depth_write)(this, 0);
  }
  if (mesh->blend_mode == 0) {
    is_blended = 0;
    opaque_renderer = this;
    opaque_renderer->SetDepthWrite(0);
  } else {
    set_blend = METHOD_ADDRESS(AT(MethodTable *, this, 0)->method_offset, AT(MethodTable *, this, 0));
    if (mesh->blend_mode == 1) {
      is_blended = 1;
      METHOD(set_blend)(this, 5);
      additive_renderer = this;
      additive_renderer->SetVertices(0);
      additive_depth_renderer = this;
      additive_depth_renderer->SetBlendMode(1);
    } else {
      is_blended = 1;
      METHOD(set_blend)(this, 1);
      alpha_renderer = this;
      alpha_renderer->SetVertices(0);
      alpha_depth_renderer = this;
      alpha_depth_renderer->SetBlendMode(1);
    }
  }
  Render_SetVertexPointer(3, 5132, 12, (Vec3 *)mesh->vertex_data->unknown_0);
  Render_SetVertexCount(mesh->vertex_count);
  Render_SetColourPointer(4, 5121, 4, (int *)mesh->vertex_data->unknown_4);
  Render_SetTexCoordPointer(2, 5120, 2, mesh->vertex_data->byte_texture_coords);
  if ((mesh->render_flags & 16) != 0) {
    Renderer_SetMatrixMode(3);
    scroll_speed_u = mesh->scroll_speed_u;
    scroll_u = (CameraNode *)((int)mesh->scroll_u + (int)scroll_speed_u);
    mesh->scroll_u = scroll_u;
    if ((int)scroll_u > 0x10000) {
      mesh->scroll_u = scroll_speed_u;
    }
    scroll_speed_v = mesh->scroll_speed_v;
    scroll_v = mesh->scroll_v + scroll_speed_v;
    mesh->scroll_v = scroll_v;
    if (scroll_v > 0x10000) {
      mesh->scroll_v = scroll_speed_v;
    }
    Render_Translate((int)mesh->scroll_u, mesh->scroll_v, 0);
  }
  Renderer_SetMatrixMode(0)->PushMatrix();
  Render_Translate((int)mesh->position_x, (int)mesh->position_y, (int)mesh->position_z);
  Render_Rotate((unsigned int)mesh->rotation_z, 0, 0, 0x10000);
  Render_Rotate((unsigned int)mesh->rotation_y, 0, 0x10000, 0);
  Render_Rotate((unsigned int)mesh->rotation_x, 0x10000, 0, 0);
  Renderer_Scale((int)mesh->scale_x, (int)mesh->scale_y, (int)mesh->scale_z);
  if (is_blended != 0) {
    blend_mode = mesh->blend_mode;
    if (blend_mode != 0) {
      Render_Disable(2884);
      Render_DrawElements(6, mesh->triangle_count * 3, 5123, mesh->indices_2);
      Renderer_Enable(2884);
      restore_renderer = this;
      restore_renderer->SetDepthWrite(4);
      restore_blend_renderer = this;
      restore_blend_renderer->SetDepthWrite(0);
    } else {
      Render_DrawElements(6, mesh->triangle_count * 3, 5123, mesh->indices_2);
    }
  } else {
    Render_DrawElements(6, mesh->triangle_count * 3, 5123, mesh->indices_2);
  }
  flags = mesh->render_flags;
  if ((flags & 16) != 0) {
    ((RenderState *)flags)->LoadIdentity();
    flags = (int)Renderer_SetMatrixMode(0);
  }
  ((RenderState *)flags)->PopMatrix();
}

void RendererBase::DrawModel(Model *model, int apply_transform) {
  unsigned int i;
  int material_offset;
  unsigned int j;
  int mesh_offset;
  RendererBase *self_renderer;
  RendererBase *blend_renderer;
  RendererBase *draw_renderer;

  ((RenderState *)this)->PushMatrix();
  if (apply_transform != 0) {
    Render_Translate((int)model->position, (int)model->position_y, (int)model->position_z);
    Render_Rotate(-(int)model->yaw, 0, 0x10000, 0);
    Render_Rotate(-(int)model->pitch, 0x10000, 0, 0);
    Render_Rotate((unsigned int)model->roll, 0, 0, 0x10000);
    Renderer_Scale(model->scale_x, model->scale_y, model->scale_z);
  }
  EnableClientState(1);
  for (i = 0; model->resource_count > i; i++) {
    material_offset = 21 * i;
    self_renderer = this;
    self_renderer->SetMaterial((Material *)((int)model->materials + material_offset * 4));
    for (j = 0; model->part_count > j; j++) {
      mesh_offset = 123 * j;
      if (*(int *)((int)model->meshes + mesh_offset * 4 + 308) ==
          *(int *)((int)model->materials + material_offset * 4)) {
        blend_renderer = this;
        blend_renderer->SetNormals(1);
        Renderer_SetShadeMode(0, 1);
        draw_renderer = this;
        draw_renderer->DrawMesh((Mesh *)((int)model->meshes + mesh_offset * 4), apply_transform, 0);
      }
    }
  }
  ((RenderState *)*(int *)&model->resource_count)->PopMatrix();
}

void RendererBase::DrawOpaqueMeshes() {
  unsigned int i;
  Mesh *mesh;
  int is_always_drawn;
  RendererBase *self_renderer;
  RendererBase *texture_renderer;
  RendererBase *draw_renderer;

  if (*(int *)&string_array_2.opaque_mesh_count != 0) {
    EnableClientState(1);
    self_renderer = this;
    ((RenderState *)self_renderer->SetLighting(0))->PushMatrix();
    for (i = 0; string_array_2.opaque_mesh_count > i; i++) {
      mesh = (Mesh *)opaque_draw_entries[i]->mesh;
      if (engine->camera->TestBox((Vec3 *)((int)mesh + 140)) == 0) {
        is_always_drawn = mesh->is_always_drawn;
        if (is_always_drawn == 0) {
          goto next_mesh;
        }
      }
      texture_renderer = this;
      texture_renderer->SetTexture(mesh->texture_2);
      draw_renderer = this;
      draw_renderer->DrawMesh(mesh, 0, 0);
    next_mesh:;
    }
    ((RenderState *)*(int *)&string_array_2.opaque_mesh_count)->PopMatrix();
    return;
  }
}

int RendererBase::DrawScaledModel(Model *model, int use_scale) {
  RendererBase *texture_target;
  RendererBase *state_target;
  RendererBase *draw_target;

  ((RenderState *)this)->PushMatrix();
  if (use_scale != 0) {
    Renderer_Scale((int)model->scale_x, (int)model->scale_y, (int)model->scale_z);
  }
  EnableClientState(1);
  texture_target = this;
  texture_target->SetMaterial((Material *)model->materials);
  state_target = this;
  state_target->SetNormals(1);
  Renderer_SetShadeMode(0, 0);
  draw_target = this;
  ((RenderState *)draw_target->DrawMesh((Mesh *)model->meshes, use_scale, 0))->PopMatrix();
}

// Draws the current mesh with per-corner colours, clipping each triangle before filling it.
void RenderState::DrawShadedTriangles(int vertex_total, int unused, RenderContext *software_renderer) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    ScreenTriangle triangle;
    ShadedClipWork clip_work;
    ClippedVertex clipped;
    SecondCopy second_copy;
    ThirdCopy third_copy;
    TriangleCorner first_corner;
    SecondCorner second_corner;
    ShadedDrawWork work;
    int scale[16];
    int model_view[32];
  } together;
  auto &triangle = together.triangle;
  auto &clip_work = together.clip_work;
  auto &clipped = together.clipped;
  auto &second_copy = together.second_copy;
  auto &third_copy = together.third_copy;
  auto &first_corner = together.first_corner;
  auto &second_corner = together.second_corner;
  auto &work = together.work;
  auto &scale = together.scale;
  auto &model_view = together.model_view;
#else
  int model_view[32];
  int scale[16];
  ShadedDrawWork work;
  SecondCorner second_corner;
  TriangleCorner first_corner;
  ThirdCopy third_copy;
  SecondCopy second_copy;
  ClippedVertex clipped;
  ShadedClipWork clip_work;
  ScreenTriangle triangle;
#endif
  int colour_source;
  int buffers_word;
  int source;
  int shift;
  int buffers;
  int offset_x;
  int model_x;
  int model_y;
  int model_z;
  long long x_z_product;
  long long y_z_product;
  int x_high;
  int sum_low;
  long long z_z_product;
  int z_sum;
  int z_offset;
  unsigned int x_low;
  unsigned int *x_pointer;
  unsigned int vertex;
  int depth;
  Vertex *out_vertices;
  int near_flags;
  int buffers_again;
  CameraNode *texture_width;
  int texture_pixels;
  int texture_height;
  CameraNode *index_total;
  unsigned short index0;
  Vertex *vertex0;
  int flags0;
  int y0;
  int position;
  int z0;
  unsigned short index1;
  Vertex *vertex1;
  int x1;
  int y1;
  int z1;
  unsigned short index2;
  Vertex *vertex2;
  int all_flags;
  int x2;
  int y2;
  unsigned int *indices;
  int z2;
  int has_colour;
  int colours;
  unsigned short colour_index0;
  unsigned short colour_index1;
  unsigned short colour_index2;
  int colour_copy0;
  int colour_copy1;
  int colour_copy2;
  int colour_copy3;
  int colour_copy4;
  int near_enabled;
  int corner_count;
  int word1;
  int word2;
  int word3;
  int word4;
  int word5;
  int word6;
  int word7;
  SecondCorner *second_source;
  unsigned int *second_target;
  int second_word1;
  int second_word2;
  int second_word3;
  int second_word4;
  int second_word5;
  int second_word6;
  int second_word7;
  ShadedDrawWork *third_source;
  ThirdCopy *third_target;
  int third_word1;
  int third_word2;
  int third_word3;
  int third_word4;
  int third_word5;
  int third_word6;
  int third_word7;
  int slot;
  ClippedVertex *corner_a;
  int x_a;
  int y_a;
  int colour_on;
  ClippedVertex *corner_b;
  int x_b;
  int y_b;
  ClippedVertex *corner_c;
  int x_c;
  int y_c;
  int focal;
  long long x_product_a;
  long long y_product_a;
  int x_high_a;
  unsigned int *table;
  int depth_a;
  int inverse_a;
  long long scaled_x_a;
  long long y_wide_a;
  long long scaled_y_a;
  int focal_b;
  long long x_product_b;
  long long y_product_b;
  int x_high_b;
  int inverse_b;
  long long scaled_x_b;
  long long y_wide_b;
  long long scaled_y_b;
  int focal_c;
  long long x_product_c;
  long long y_product_c;
  int x_high_c;
  int inverse_c;
  long long scaled_x_c;
  long long y_wide_c;
  long long scaled_y_c;
  int long_dy;
  int long_dx;
  long long first_product;
  ClipPoint *short_dy;
  int short_dx;
  long long second_product;
  int cross_high;
  unsigned char borrow;
  int top_limit;
  int bottom_limit;
  int left_limit;
  int flags_a;
  int right_limit;
  int top_b;
  int bottom_b;
  int flags_b;
  int top_c;
  int bottom_c;
  int flags_c;
  int depth_of_a;
  int depth_of_b;
  int depth_of_c;
  int polygon_count;
  int fan_count;
  ClipPoint *polygon;
  int i;
  Entry2 *entry;
  CameraNode *texture_data;
  RenderContext *renderer_for_data;
  RenderContext *renderer_for_palette;

  model_view[31] = (int)this + 20480;
  near_limit = 8;
  model_view[17] = (int)this + 60;
  model_view[30] = (int)this + 22016;
  if (*(int *)((int)this + current_texture * 60 + 16152) == 0) {
    return;
  }
  model_view[16] = 0;
  if (draw_enabled != 0) {
    colour_source = AT(int, model_view[17], 4);
    if (colour_source != 0) {
      model_view[16] = 1;
    }
  }
  if (model_view[16] == 0) {
    return;
  }
  AT(short, model_view[17], 164) = vertex_total;
  Matrix_Create((Matrix *)model_view);
  Matrix_Create((Matrix *)scale);
  Matrix_Copy((int)model_view, (Matrix *)((int)modelview_stack.modelview_stack + modelview_stack.stack_data * 64));
  MEMSET(scale, 0, 64);
  scale[15] = 0x10000;
  scale[10] = 0x10000;
  scale[5] = 0x10000;
  *scale = 0x10000;
  *scale = AT(int, model_view[31], 1672);
  buffers_word = model_view[17];
  scale[5] = AT(int, model_view[31], 1672);
  if (AT(unsigned short, buffers_word, 164) > AT(unsigned int, buffers_word, 24)) {
    Matrix_Destroy((Matrix *)scale, 0);
    Matrix_Destroy((Matrix *)model_view, 0);
    return;
  }
  source = *(int *)model_view[17];
  work.camera_node_4 = (CameraNode *)(short)(*(unsigned int *)&this->texture_width >> 1);
  work.unknown_80 = (char *)(short)(*(unsigned int *)&this->texture_height >> 1);
#ifdef PC
  if (is_drawing_hands) {
    work.camera_node_4 = (CameraNode *)((int)work.camera_node_4 + hands_right);
    work.unknown_80 += hands_down;
  }
#endif
  shift = AT(int, model_view[31], 1696);
  buffers = model_view[17];
  offset_x = model_view[12];
  if ((AT(int, model_view[31], 1688) | shift) == 0) {
    shift = 3;
  }
  model_view[12] = offset_x << shift;
  model_view[13] <<= shift;
  model_view[14] <<= shift;
  if (AT(unsigned short, buffers, 164) != 0) {
    model_view[29] = 16 - shift;
    vertex = 0;
    do {
      model_x = *(int *)source >> model_view[29];
      model_y = AT(int, source, 4) >> model_view[29];
      model_z = AT(int, source, 8) >> model_view[29];
      work.unknown_60 = (long long)model_x * (long long)*model_view;
      work.unknown_68 = (long long)model_y * (long long)model_view[4] + work.unknown_60;
      AT(long long, &work, 120) =
          (long long)model_z * (long long)model_view[8] + work.unknown_68 + (long long)model_view[12];
      work.unknown_60 = (long long)model_x * (long long)model_view[1];
      work.unknown_68 = (long long)model_y * (long long)model_view[5] + work.unknown_60;
      AT(long long, &work, 112) =
          (long long)model_z * (long long)model_view[9] + work.unknown_68 + (long long)model_view[13];
      x_z_product = (long long)model_x * (long long)model_view[2];
      AT(int, &work, 108) = x_z_product >> 32;
      y_z_product = (long long)model_y * (long long)model_view[6];
      x_high = AT(int, &work, 108);
      sum_low = (int)y_z_product + (int)x_z_product;
      z_z_product = (long long)model_z * (long long)model_view[10];
      z_sum = (int)z_z_product + sum_low;
      z_offset = model_view[14];
      x_low = (unsigned int)work.camera_node_3;
      x_pointer = work.x_pointer;
      work.x_pointer = (unsigned int *)((int)x_pointer >> 16);
      AT(long long, &work, 112) >>= 16;
      *(int *)(AT(int, model_view[17], 16) + vertex * 48) = (x_low >> 16) | (int)x_pointer << 16;
      *(int *)(AT(int, model_view[17], 16) + vertex * 48 + 4) = -AT(int, &work, 112);
      depth = -((int)(z_z_product >> 32) +
                        ((int)(y_z_product >> 32) + x_high +
                         ((unsigned int)((int)y_z_product + (int)x_z_product) < (unsigned int)y_z_product)) +
                        ((unsigned int)((int)z_z_product + sum_low) < (unsigned int)z_z_product) + (z_offset >> 31) +
                        ((unsigned int)(z_sum + z_offset) < (unsigned int)z_sum)
                    << 16 |
                (unsigned int)(z_sum + z_offset) >> 16);
      *(int *)(AT(int, model_view[17], 16) + vertex * 48 + 8) = depth;
      out_vertices = (Vertex *)AT(int, model_view[17], 16);
      if (depth <= AT(int, model_view[31], 3264)) {
        near_flags = 1;
      } else {
        near_flags = 0;
        if (depth >= 32767) {
          near_flags = 1;
        }
      }
      out_vertices[vertex].flags = near_flags;
      vertex++;
      source += 12;
    } while (AT(unsigned short, model_view[17], 164) > vertex);
  }
  model_view[12] >>= shift;
  model_view[13] >>= shift;
  model_view[14] >>= shift;
  buffers_again = model_view[17];
  work.x_pointer = (unsigned int *)AT(int, buffers_again, 88);
  work.camera_node_3 = (CameraNode *)AT(unsigned short, buffers_again, 166);
  work.vertex = (Vertex *)AT(int, buffers_again, 16);
  texture_width = this->texture_width;
  texture_pixels = clip_top;
  texture_height = this->texture_height;
  AT(int, &work, 100) = clip_left;
  AT(int, &work, 104) = (int)texture_width;
  AT(int, &work, 108) = texture_pixels;
  AT(int, &work, 112) = texture_height;
  AT(int, &work, 96) = (int)this + AT(unsigned short, model_view[30], 120) * 60 + 16136;
  renderer_for_data = software_renderer;
  work.camera_node_2 = (CameraNode *)VCALL(renderer_for_data, RENDERER_GET_VIEW_MATRIX)(renderer_for_data);
  renderer_for_palette = software_renderer;
  work.camera_node = (CameraNode *)VCALL(renderer_for_palette, RENDERER_GET_MODEL_MATRIX)(renderer_for_palette);
  index_total = work.camera_node_3;
  work.position = 0;
  if ((int)index_total > 0) {
    model_view[28] = (int)&third_copy;
    model_view[27] = (int)&work;
    model_view[26] = (int)&second_copy;
    model_view[24] = (int)screen_corner2;
    model_view[25] = (int)&second_corner;
    model_view[23] = (int)screen_corner1;
    model_view[22] = shift + 16;
    do {
      index0 = *(short *)((int)work.x_pointer + work.position * 2);
      vertex0 = &work.vertex[index0];
      flags0 = vertex0->flags;
      work.unknown_50 = work.vertex[index0].unknown_0;
      y0 = vertex0->y;
      position = work.position;
      z0 = work.vertex[*(unsigned short *)((int)work.x_pointer + position * 2)].unknown_8;
      index1 = *(short *)((int)work.x_pointer + (position + 1) * 2);
      vertex1 = &work.vertex[index1];
      x1 = work.vertex[index1].unknown_0;
      y1 = vertex1->y;
      z1 = work.vertex[*(unsigned short *)((int)work.x_pointer + (position + 1) * 2)].unknown_8;
      index2 = *(short *)((int)work.x_pointer + (position + 2) * 2);
      vertex2 = &work.vertex[index2];
      all_flags = vertex2->flags | (vertex1->flags | flags0);
      x2 = work.vertex[index2].unknown_0;
      y2 = vertex2->y;
      indices = work.x_pointer;
      work.position = position + 3;
      z2 = work.vertex[*(unsigned short *)((int)indices + (position + 2) * 2)].unknown_8;
      if ((all_flags & 8) != 0) {
        continue;
      }
      has_colour = model_view[16];
      if (has_colour != 0) {
        colours = AT(int, model_view[17], 4);
        colour_index0 = *(short *)((int)work.x_pointer + position * 2);
        work.unknown_40 = *(unsigned char *)(colours + colour_index0 * 8);
        work.unknown_3c = *(unsigned char *)(colours + colour_index0 * 16);
        work.colour_copy_5 = *(unsigned char *)(colours + colour_index0 * 32);
        colour_index1 = *(short *)((int)work.x_pointer + (position + 1) * 2);
        work.colour_copy_4 = *(unsigned char *)(colours + colour_index1 * 8);
        work.x_2 = *(unsigned char *)(colours + colour_index1 * 16);
        work.unknown_2c = *(unsigned char *)(colours + colour_index1 * 32);
        colour_index2 = *(short *)((int)work.x_pointer + (position + 2) * 2);
        work.colour_copy_3 = *(unsigned char *)(colours + colour_index2 * 8);
        work.colour_copy_2 = *(unsigned char *)(colours + colour_index2 * 16);
        work.colour_copy = *(unsigned char *)(colours + colour_index2 * 32);
      }
      first_corner.unknown_0 = work.unknown_50;
      first_corner.word = y0;
      second_corner.second_target = x1;
      second_corner.second_word = y1;
      second_corner.second_word_2 = z1;
      work.third_word = y2;
      work.third_word_2 = z2;
      first_corner.word_2 = z0;
      work.x = x2;
      if (has_colour != 0) {
        colour_copy0 = work.colour_copy_3;
        first_corner.word_5 = work.unknown_40;
        colour_copy1 = work.colour_copy_4;
        first_corner.word_6 = work.unknown_3c;
        second_corner.second_word_5 = colour_copy1;
        colour_copy2 = work.colour_copy_5;
        work.third_word_5 = colour_copy0;
        x1 = work.x_2;
        colour_copy3 = work.colour_copy_2;
        first_corner.word_7 = colour_copy2;
        second_corner.second_word_6 = x1;
        work.third_word_6 = colour_copy3;
        colour_copy4 = work.colour_copy;
        second_corner.second_word_7 = work.unknown_2c;
        work.third_word_7 = colour_copy4;
      }
      clip_work.unknown_18 = 0;
      near_enabled = 1 - AT(int, model_view[31], 1688);
      if (1 < AT(unsigned int, model_view[31], 1688)) {
        near_enabled = 0;
      }
      if ((near_enabled & all_flags) != 0) {
        corner_count = ClipTriangleNear((int)&first_corner, &clipped, (CameraNode *)x1);
        if (corner_count != 0) {
          if (corner_count > 4) {
            corner_count = 4;
          }
        clip_corners:;
          clip_work.unknown_14 = 1;
          slot = 0;
          if (corner_count > 3) {
            clip_work.unknown_14 = 2;
          }
          for (;;) {
            corner_a = (ClippedVertex *)((int)&clipped + slot * 32);
            x_a = *(int *)((int)&clipped + slot * 32);
            y_a = corner_a->y_c;
            work.depth_a = corner_a->word;
            colour_on = model_view[16];
            if (colour_on != 0) {
              work.unknown_40 = corner_a->word_4;
              work.unknown_3c = corner_a->word_5;
              work.colour_copy_5 = corner_a->word_6;
            }
            corner_b = (ClippedVertex *)((int)&clipped + (slot + 1) * 32);
            x_b = *(int *)((int)&clipped + (slot + 1) * 32);
            y_b = corner_b->y_c;
            work.depth_of_b = corner_b->word;
            if (colour_on != 0) {
              work.colour_copy_4 = corner_b->word_4;
              work.x_2 = corner_b->word_5;
              work.unknown_2c = corner_b->word_6;
            }
            slot += 2;
            if (slot >= 4) {
              slot = 0;
            }
            corner_c = (ClippedVertex *)((int)&clipped + slot * 32);
            x_c = *(int *)((int)&clipped + slot * 32);
            y_c = corner_c->y_c;
            work.depth_of_c = corner_c->word;
            if (model_view[16] != 0) {
              work.colour_copy_3 = corner_c->word_4;
              work.colour_copy_2 = corner_c->word_5;
              work.colour_copy = corner_c->word_6;
            }
            clip_work.unknown_18++;
            if (AT(int, model_view[31], 1688) == 0) {
              focal = focal_length;
              x_product_a = (long long)x_a * (long long)focal;
              clip_work.x_high_a = x_product_a >> 32;
              y_product_a = (long long)y_a * (long long)focal;
              x_high_a = clip_work.x_high_a;
              model_view[21] = focal;
              clip_work.x_product_a = x_product_a;
              clip_work.x_product_a = (unsigned int)x_product_a >> 16 | (x_high_a << 16);
              clip_work.x_high_a = x_high_a >> 16;
              clip_work.unknown_4 = y_product_a >> 16;
              clip_work.unknown_8 = (int)(y_product_a >> 32) >> 16;
              table = (unsigned int *)reciprocal_table;
              depth_a = work.depth_a;
              model_view[20] = (int)table;
              inverse_a = table[depth_a] >> 15;
              work.depth_a = inverse_a << shift;
              scaled_x_a = (unsigned long long)*(unsigned int *)&clip_work.x_product_a *
                           (unsigned long long)(unsigned int)inverse_a;
              x_a = ((clip_work.x_product_a * (inverse_a >> 31) +
                      (clip_work.x_high_a * inverse_a + (int)(scaled_x_a >> 32)))
                         << 16 |
                     (unsigned int)scaled_x_a >> 16) +
                    (int)work.camera_node_4;
              y_wide_a = AT(long long, &clip_work, 4) << shift;
              scaled_y_a = (unsigned long long)(unsigned int)y_wide_a * (unsigned long long)(unsigned int)inverse_a;
              y_a = (int)&work
                        .unknown_80[(int)(((long long)((int)y_wide_a * (inverse_a >> 31) +
                                                       ((int)(y_wide_a >> 32) * inverse_a + (int)(scaled_y_a >> 32)))
                                               << 32 |
                                           (unsigned int)scaled_y_a) >>
                                          model_view[22])];
              focal_b = model_view[21];
              x_product_b = (long long)x_b * (long long)focal_b;
              clip_work.x_high_a = x_product_b >> 32;
              y_product_b = (long long)y_b * (long long)focal_b;
              x_high_b = clip_work.x_high_a;
              clip_work.x_product_a = x_product_b;
              clip_work.x_product_a = (unsigned int)x_product_b >> 16 | (x_high_b << 16);
              clip_work.x_high_a = x_high_b >> 16;
              clip_work.unknown_4 = y_product_b >> 16;
              clip_work.unknown_8 = (int)(y_product_b >> 32) >> 16;
              inverse_b = *(unsigned int *)(model_view[20] + work.depth_of_b * 4) >> 15;
              work.depth_of_b = inverse_b << shift;
              scaled_x_b = (unsigned long long)*(unsigned int *)&clip_work.x_product_a *
                           (unsigned long long)(unsigned int)inverse_b;
              x_b = ((clip_work.x_product_a * (inverse_b >> 31) +
                      (clip_work.x_high_a * inverse_b + (int)(scaled_x_b >> 32)))
                         << 16 |
                     (unsigned int)scaled_x_b >> 16) +
                    (int)work.camera_node_4;
              y_wide_b = AT(long long, &clip_work, 4) << shift;
              scaled_y_b = (unsigned long long)(unsigned int)y_wide_b * (unsigned long long)(unsigned int)inverse_b;
              y_b = (int)&work
                        .unknown_80[(int)(((long long)((int)y_wide_b * (inverse_b >> 31) +
                                                       ((int)(y_wide_b >> 32) * inverse_b + (int)(scaled_y_b >> 32)))
                                               << 32 |
                                           (unsigned int)scaled_y_b) >>
                                          model_view[22])];
              focal_c = model_view[21];
              x_product_c = (long long)x_c * (long long)focal_c;
              clip_work.x_high_a = x_product_c >> 32;
              y_product_c = (long long)y_c * (long long)focal_c;
              x_high_c = clip_work.x_high_a;
              clip_work.x_product_a = x_product_c;
              clip_work.x_product_a = (unsigned int)x_product_c >> 16 | (x_high_c << 16);
              clip_work.x_high_a = x_high_c >> 16;
              clip_work.unknown_4 = y_product_c >> 16;
              clip_work.unknown_8 = (int)(y_product_c >> 32) >> 16;
              inverse_c = *(unsigned int *)(model_view[20] + work.depth_of_c * 4) >> 15;
              work.depth_of_c = inverse_c << shift;
              scaled_x_c = (unsigned long long)*(unsigned int *)&clip_work.x_product_a *
                           (unsigned long long)(unsigned int)inverse_c;
              x_c = ((clip_work.x_product_a * (inverse_c >> 31) +
                      (clip_work.x_high_a * inverse_c + (int)(scaled_x_c >> 32)))
                         << 16 |
                     (unsigned int)scaled_x_c >> 16) +
                    (int)work.camera_node_4;
              y_wide_c = AT(long long, &clip_work, 4) << shift;
              scaled_y_c = (unsigned long long)(unsigned int)y_wide_c * (unsigned long long)(unsigned int)inverse_c;
              y_c = (int)&work
                        .unknown_80[(int)(((long long)((int)y_wide_c * (inverse_c >> 31) +
                                                       ((int)(y_wide_c >> 32) * inverse_c + (int)(scaled_y_c >> 32)))
                                               << 32 |
                                           (unsigned int)scaled_y_c) >>
                                          model_view[22])];
            }
            if (unknown_c != 0) {
              clip_work.vertices = (ClipPoint *)(y_a - y_c);
              triangle.blue2 = x_b - x_c;
              triangle.green2 = y_b - y_c;
              long_dy = triangle.green2;
              long_dx = x_a - x_c;
              first_product = (unsigned long long)(unsigned int)long_dx * (unsigned long long)(unsigned int)long_dy;
              short_dy = clip_work.vertices;
              short_dx = triangle.blue2;
              triangle.first_product = first_product;
              triangle.red2 = long_dx * (long_dy >> 31) + ((long_dx >> 31) * long_dy + (int)(first_product >> 32));
              second_product = (unsigned long long)(unsigned int)short_dy * (unsigned long long)(unsigned int)short_dx;
              cross_high = triangle.red2 - ((short_dx >> 31) * (int)short_dy +
                                            (((int)short_dy >> 31) * short_dx + (int)(second_product >> 32)) +
                                            (*(unsigned int *)&triangle.first_product < (unsigned int)second_product));
              borrow = (unsigned int)(triangle.first_product - (int)second_product) < *&backface_low_shaded;
              if (cross_high - (*&backface_high_shaded + borrow) < 0 ==
                  (cross_high < *&backface_high_shaded != cross_high - *&backface_high_shaded < 0 !=
                   (cross_high - *&backface_high_shaded < borrow !=
                    cross_high - *&backface_high_shaded - borrow < 0))) {
                break;
              }
            }
            top_limit = ::clip_top;
            model_view[19] = top_limit;
            bottom_limit = clip_bottom;
            flags_a = 0;
            if (y_a < top_limit) {
              flags_a = 1;
            }
            model_view[18] = bottom_limit;
            left_limit = ::clip_left;
            if (y_a > bottom_limit) {
              flags_a |= 2;
            }
            right_limit = clip_right;
            if (x_a < left_limit) {
              flags_a |= 4;
            }
            top_b = model_view[19];
            if (x_a > right_limit) {
              flags_a |= 8;
            }
            bottom_b = model_view[18];
            flags_b = 0;
            if (y_b < top_b) {
              flags_b = 1;
            }
            if (y_b > bottom_b) {
              flags_b |= 2;
            }
            if (x_b < left_limit) {
              flags_b |= 4;
            }
            top_c = model_view[19];
            if (x_b > right_limit) {
              flags_b |= 8;
            }
            bottom_c = model_view[18];
            flags_c = 0;
            if (y_c < top_c) {
              flags_c = 1;
            }
            if (y_c > bottom_c) {
              flags_c |= 2;
            }
            if (x_c < left_limit) {
              flags_c |= 4;
            }
            if (x_c > right_limit) {
              flags_c |= 8;
            }
            if ((flags_a & flags_b & flags_c) != 0) {
              if (clip_work.unknown_18 < clip_work.unknown_14) {
                continue;
              }
              break;
            }
            *(int *)screen_corner0 = x_a;
            table_66 = y_a;
            depth_of_a = work.depth_a;
            table_70 = flags_a;
            *(int *)screen_corner1 = x_b;
            table_72 = y_b;
            table_67 = depth_of_a;
            depth_of_b = work.depth_of_b;
            table_76 = flags_b;
            table_78 = y_c;
            *(int *)screen_corner2 = x_c;
            table_73 = depth_of_b;
            depth_of_c = work.depth_of_c;
            table_81 = flags_c;
            table_79 = depth_of_c;
            if (model_view[16] != 0) {
              *(signed char *)&table_71 = AT(signed char, &work, 64);
              *(signed char *)&empty_text_6 = AT(signed char, &work, 60);
              *(signed char *)&empty_text_7 = AT(signed char, &work, 56);
              *(signed char *)&table_77 = AT(signed char, &work, 52);
              *(signed char *)&empty_text_8 = AT(signed char, &work, 48);
              *(signed char *)&empty_text_9 = AT(signed char, &work, 44);
              *(signed char *)&table_82 = AT(signed char, &work, 40);
              *(signed char *)&empty_text_11 = AT(signed char, &work, 36);
              *(signed char *)&empty_text_12 = AT(signed char, &work, 32);
            }
            if ((flags_a | flags_b | flags_c) != 0) {
              polygon_count = ClipTriangleToScreen(&clip_work, (ClipVertex *)screen_corner0, flags_c);
              if (polygon_count < 3) {
                if (clip_work.unknown_18 < clip_work.unknown_14) {
                  continue;
                }
                break;
              }
            draw_fan:;
              fan_count = polygon_count - 2;
              polygon = clip_work.vertices;
              triangle.x0 = polygon->x->x;
              triangle.y0 = polygon->x->y;
              triangle.z0 = polygon->x->z;
              triangle.red0 = polygon->x->red;
              triangle.green0 = polygon->x->green;
              triangle.blue0 = polygon->x->blue;
              for (i = 0; i < fan_count; i++) {
                entry = (Entry2 *)((int)clip_work.vertices + i * 4);
                triangle.x1 = entry->second_corner->unknown_0;
                triangle.y1 = entry->second_corner->unknown_4;
                triangle.z1 = entry->second_corner->unknown_8;
                triangle.red1 = entry->second_corner->unknown_18;
                triangle.green1 = entry->second_corner->unknown_19;
                triangle.blue1 = entry->second_corner->unknown_1a;
                triangle.x2 = entry->third_corner->unknown_0;
                triangle.y2 = entry->third_corner->unknown_4;
                triangle.z2 = entry->third_corner->unknown_8;
                triangle.red2 = entry->third_corner->unknown_18;
                triangle.green2 = entry->third_corner->unknown_19;
                texture_data = work.camera_node;
                triangle.blue2 = entry->third_corner->unknown_1a;
                DrawTriangle(&triangle, (int)this, (SoftwareRenderer *)software_renderer, work.camera_node_2,
                             texture_data, (DrawSettings *)AT(int, &work, 96));
              }
              if (clip_work.unknown_18 >= clip_work.unknown_14) {
                break;
              }
              continue;
            }
            *(int *)clip_polygon = (int)screen_corner0;
            *(int *)clip_polygon_next = model_view[23];
            clip_polygon_third = model_view[24];
            clip_work.vertices = (ClipPoint *)clip_polygon;
            polygon_count = 3;
            goto draw_fan;
          }
        }
      } else {
        word1 = first_corner.word;
        word2 = first_corner.word_2;
        word3 = first_corner.word_3;
        word4 = first_corner.word_4;
        word5 = first_corner.word_5;
        word6 = first_corner.word_6;
        word7 = first_corner.word_7;
        clipped.unknown_0 = first_corner.unknown_0;
        clipped.y_c = word1;
        clipped.word = word2;
        clipped.word_2 = word3;
        clipped.word_3 = word4;
        clipped.word_4 = word5;
        clipped.word_5 = word6;
        clipped.word_6 = word7;
        second_source = (SecondCorner *)model_view[25];
        second_target = (unsigned int *)model_view[26];
        second_word1 = second_source->second_word;
        second_word2 = second_source->second_word_2;
        second_word3 = second_source->second_word_3;
        second_word4 = second_source->second_word_4;
        second_word5 = second_source->second_word_5;
        second_word6 = second_source->second_word_6;
        second_word7 = second_source->second_word_7;
        *(int *)second_target = second_source->second_target;
        *(int *)&second_target[1] = second_word1;
        *(int *)&second_target[2] = second_word2;
        *(int *)&second_target[3] = second_word3;
        *(int *)&second_target[4] = second_word4;
        *(int *)&second_target[5] = second_word5;
        *(int *)&second_target[6] = second_word6;
        *(int *)&second_target[7] = second_word7;
        third_source = (ShadedDrawWork *)model_view[27];
        third_target = (ThirdCopy *)model_view[28];
        third_word1 = third_source->third_word;
        third_word2 = third_source->third_word_2;
        third_word3 = third_source->third_word_3;
        third_word4 = third_source->third_word_4;
        third_word5 = third_source->third_word_5;
        third_word6 = third_source->third_word_6;
        third_word7 = third_source->third_word_7;
        third_target->unknown_0 = third_source->x;
        third_target->third_word = third_word1;
        third_target->third_word_2 = third_word2;
        third_target->third_word_3 = third_word3;
        third_target->third_word_4 = third_word4;
        third_target->third_word_5 = third_word5;
        third_target->third_word_6 = third_word6;
        third_target->third_word_7 = third_word7;
        corner_count = 3;
        if (AT(int, model_view[31], 1688) != 0) {
          clipped.y_c = -clipped.y_c;
          second_copy.unknown_4 = -second_copy.unknown_4;
          third_copy.third_word = -third_copy.third_word;
        }
        goto clip_corners;
      }
    } while (work.position < (int)work.camera_node_3);
  }
  Matrix_Destroy((Matrix *)scale, 0);
  Matrix_Destroy((Matrix *)model_view, 0);
}

// Turns the model's points into screen points, clips each triangle and hands it to the filler.
void RenderState::DrawTexturedShadedTriangles(int unused, int unused2, RenderContext *software_renderer) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    ScreenTriangle triangle;
    Polygon2 work;
    int scale[16];
    int model_view[22];
  } together;
  auto &triangle = together.triangle;
  auto &work = together.work;
  auto &scale = together.scale;
  auto &model_view = together.model_view;
#else
  int model_view[22];
  int scale[16];
  Polygon2 work;
  ScreenTriangle triangle;
#endif
  int *buffers;
  unsigned short vertex_count;
  int default_stride;
  int stride;
  ModelVertex *source;
  unsigned int vertex;
  TransformedVertex *out_x;
  TransformedVertex *out_y;
  TransformedVertex *out_vertices;
  int scale_value;
  int y_value;
  unsigned int negated_scale;
  long long y_product;
  TransformedVertex *projected;
  int depth;
  int depth_flags;
  int reciprocal;
  TransformedVertex *screen_vertex;
  unsigned int *shift_count;
  int source_y;
  int source_z;
  long long y_row_product;
  int z_row_low;
  long long z_row_product;
  int z_row_sum;
  CameraNode *z_row_high;
  int z_offset;
  int focal;
  long long x_product;
  unsigned int negated_focal;
  long long y_focal_product;
  unsigned int fixed_index;
  int view_depth;
  TransformedVertex *fixed_vertices;
  int near_flags;
  TransformedVertex *screen_slot;
  int inverse_depth;
  TransformedVertex *screen_y;
  TriangleIndex *indices;
  TransformedVertex *vertices;
  CameraNode *texture_width;
  int texture_pixels;
  int texture_height;
  int position;
  int next_position;
  int first;
  unsigned short index0;
  unsigned short index1;
  int y1;
  unsigned short index2;
  int x2;
  int y2;
  int x0;
  int dx02;
  int x1;
  int dy12;
  long long first_product;
  ClipPoint *dy02;
  int dx12;
  long long second_product;
  int cross_high;
  unsigned char borrow;
  int y0_above;
  int top_limit;
  int y0_below;
  int bottom_limit;
  int x0_before;
  int left_limit;
  int flags0;
  int x0_after;
  int right_limit;
  int top_again;
  int bottom_again;
  int x1_before;
  int flags1;
  int x1_after;
  int top_third;
  int bottom_third;
  int flags2;
  int z0;
  int x1_copy;
  int z1;
  int z2;
  TriangleIndex *index_entry;
  int texel0;
  unsigned char high0;
  unsigned int color0;
  int base_position;
  TriangleIndex *second_entry;
  int texel1;
  unsigned char high1;
  unsigned int color1;
  TriangleIndex *third_entry;
  int texel2;
  unsigned char high2;
  unsigned int color2;
  unsigned char v2;
  int corner_count;
  int fan_count;
  ClipPoint *polygon;
  int i;
  Entry2 *entry;
  SecondCorner2 *second_corner;
  ThirdCorner *third_corner;
  int *settings;
  RenderContext *renderer_for_palette;
  RenderContext *renderer_for_texture;

  buffers = (int *)((int)this + 60);
  Matrix_Create((Matrix *)model_view);
  Matrix_Create((Matrix *)scale);
  Matrix_Copy((int)model_view, (Matrix *)((int)modelview_stack.modelview_stack + modelview_stack.stack_data * 64));
  MEMSET(scale, 0, 64);
  scale[15] = 0x10000;
  scale[10] = 0x10000;
  scale[5] = 0x10000;
  *scale = 0x10000;
  model_view[21] = (int)this + 20480;
  *scale = fixed_scale;
  scale[5] = AT(int, model_view[21], 1672);
  vertex_count = *(short *)&unknown_3c.count;
  if (vertex_count > unknown_3c.max_vertices) {
    Matrix_Destroy((Matrix *)scale, 0);
    Matrix_Destroy((Matrix *)model_view, 0);
    return;
  }
  default_stride = (unsigned int)(unknown_3c.size * 0x4000000) >> 24;
  stride = unknown_3c.stride;
  if (stride == 0) {
    stride = default_stride;
  }
  work.unknown_54 = stride & 255;
  source = (ModelVertex *)(*buffers - work.unknown_54);
  work.camera_node = (CameraNode *)(short)(*(unsigned int *)&this->texture_width >> 1);
  work.unknown_4c = (char *)(short)(*(unsigned int *)&this->texture_height >> 1);
#ifdef PC
  if (is_drawing_hands) {
    work.camera_node = (CameraNode *)((int)work.camera_node + hands_right);
    work.unknown_4c += hands_down;
  }
#endif
  if (work.unknown_54 == 6) {
    vertex = 0;
    if (vertex_count != 0) {
      do {
        source = (ModelVertex *)((int)source + work.unknown_54);
        unknown_3c.transformed_vertex[vertex].x =
            source->unknown_4 * model_view[8] + (source->unknown_2 * model_view[4] + source->unknown_0 * *model_view) +
            model_view[12];
        unknown_3c.transformed_vertex[vertex].y =
            source->unknown_4 * model_view[9] +
            (source->unknown_2 * model_view[5] + source->unknown_0 * model_view[1]) + model_view[13];
        unknown_3c.transformed_vertex[vertex].z =
            source->unknown_4 * model_view[10] +
            (source->unknown_2 * model_view[6] + source->unknown_0 * model_view[2]) + model_view[14];
        unknown_3c.transformed_vertex[vertex].x = unknown_3c.transformed_vertex[vertex].x >> 16;
        out_x = &unknown_3c.transformed_vertex[vertex];
        out_x->y = out_x->y >> 16;
        out_y = &unknown_3c.transformed_vertex[vertex];
        out_y->z = -(out_y->z >> 16);
        out_vertices = unknown_3c.transformed_vertex;
        scale_value = AT(int, model_view[21], 1672);
        AT(long long, &work, 68) = (long long)out_vertices[vertex].x * (long long)scale_value;
        y_value = out_vertices[vertex].y;
        negated_scale = -scale_value;
        y_product = (unsigned long long)negated_scale * (unsigned long long)(unsigned int)y_value;
        AT(int, &work, 64) =
            negated_scale * (y_value >> 31) +
            (-((scale_value >> 31) + (0 < (unsigned int)scale_value)) * y_value + (int)(y_product >> 32));
        out_vertices[vertex].x = (unsigned int)work.unknown_44 >> 16 | (work.unknown_48 << 16);
        unknown_3c.transformed_vertex[vertex].y = (unsigned int)y_product >> 16 | (AT(int, &work, 64) << 16);
        projected = &unknown_3c.transformed_vertex[vertex];
        depth = projected->z;
        if (depth <= 1) {
          depth_flags = 15;
        } else {
          depth_flags = 0;
          if (depth >= 32767) {
            depth_flags = 240;
          }
        }
        projected->clip_flags = depth_flags;
        if (depth_flags == 0) {
          reciprocal = *(unsigned int *)(reciprocal_table + unknown_3c.transformed_vertex[vertex].z * 4) >> 15;
          unknown_3c.transformed_vertex[vertex].x =
              (int)work.camera_node + (unknown_3c.transformed_vertex[vertex].x * reciprocal >> 16);
          screen_vertex = &unknown_3c.transformed_vertex[vertex];
          screen_vertex->y = (int)&work.unknown_4c[screen_vertex->y * reciprocal >> 16];
        }
        vertex = vertex + 1;
      } while (unknown_3c.count > vertex);
    }
  } else {
    work.unknown_48 = 3;
    model_view[12] = model_view[12] * 8;
    model_view[13] = model_view[13] * 8;
    model_view[14] = model_view[14] * 8;
    if (unknown_3c.count != 0) {
      model_view[20] = 16 - work.unknown_48;
      fixed_index = 0;
      do {
        source = (ModelVertex *)((int)source + work.unknown_54);
        shift_count = (unsigned int *)model_view[20];
        work.unknown_44 = *(int *)source >> (int)shift_count;
        source_y = AT(int, source, 4) >> (int)shift_count;
        source_z = source->unknown_8 >> (int)shift_count;
        AT(long long, &work, 32) = (long long)work.unknown_44 * (long long)*model_view;
        work.unknown_28 = (long long)source_y * (long long)model_view[4] + AT(long long, &work, 32);
        work.unknown_3c = (long long)source_z * (long long)model_view[8] + work.unknown_28 + (long long)model_view[12];
        AT(long long, &work, 32) = (long long)work.unknown_44 * (long long)model_view[1];
        work.unknown_28 = (long long)source_y * (long long)model_view[5] + AT(long long, &work, 32);
        work.unknown_34 = (long long)source_z * (long long)model_view[9] + work.unknown_28 + (long long)model_view[13];
        AT(long long, &work, 36) = (long long)work.unknown_44 * (long long)model_view[2];
        y_row_product = (long long)source_y * (long long)model_view[6];
        z_row_low = (int)y_row_product + work.base_position;
        AT(int, &work, 44) = (int)(y_row_product >> 32) + AT(int, &work, 40) +
                             ((unsigned int)((int)y_row_product + work.base_position) < (unsigned int)y_row_product);
        z_row_product = (long long)source_z * (long long)model_view[10];
        z_row_sum = (int)z_row_product + z_row_low;
        z_row_high = (CameraNode *)AT(int, &work, 44);
        z_offset = model_view[14];
        work.unknown_3c = work.unknown_3c >> 16;
        work.unknown_34 = work.unknown_34 >> 16;
        work.view_depth = (int)(z_row_product >> 32) + (int)z_row_high +
                                  ((unsigned int)((int)z_row_product + z_row_low) < (unsigned int)z_row_product) +
                                  (z_offset >> 31) + ((unsigned int)(z_row_sum + z_offset) < (unsigned int)z_row_sum)
                              << 16 |
                          (unsigned int)(z_row_sum + z_offset) >> 16;
        focal = focal_length;
        x_product = (unsigned long long)AT(unsigned int, &work, 60) * (unsigned long long)(unsigned int)focal;
        AT(int, &work, 64) = AT(int, &work, 60) * (focal >> 31) + (AT(int, &work, 64) * focal + (int)(x_product >> 32));
        negated_focal = -focal;
        AT(int, &work, 60) = x_product;
        y_focal_product = (unsigned long long)negated_focal * (unsigned long long)AT(unsigned int, &work, 52);
        AT(int, &work, 56) =
            negated_focal * AT(int, &work, 56) +
            (-((focal >> 31) + (0 < (unsigned int)focal)) * AT(int, &work, 52) + (int)(y_focal_product >> 32));
        AT(int, &work, 52) = y_focal_product;
        unknown_3c.transformed_vertex[fixed_index].x = (AT(unsigned int, &work, 60) >> 16) | (AT(int, &work, 64) << 16);
        unknown_3c.transformed_vertex[fixed_index].y = (AT(unsigned int, &work, 52) >> 16) | (AT(int, &work, 56) << 16);
        view_depth = -work.view_depth;
        unknown_3c.transformed_vertex[fixed_index].z = view_depth;
        fixed_vertices = unknown_3c.transformed_vertex;
        if (view_depth <= 2) {
          near_flags = 1;
        } else {
          near_flags = 0;
          if (view_depth >= 32767) {
            near_flags = 1;
          }
        }
        fixed_vertices[fixed_index].clip_flags = near_flags;
        if (near_flags == 0) {
          screen_slot = &unknown_3c.transformed_vertex[fixed_index];
          inverse_depth = *(unsigned int *)(reciprocal_table + screen_slot->z * 4) >> 15;
          screen_slot->z = inverse_depth >> work.unknown_48;
          unknown_3c.transformed_vertex[fixed_index].x =
              (int)((long long)unknown_3c.transformed_vertex[fixed_index].x * (long long)inverse_depth >> 16) +
              (int)work.camera_node;
          screen_y = &unknown_3c.transformed_vertex[fixed_index];
          screen_y->y = (int)&work.unknown_4c[(int)((long long)screen_y->y * (long long)inverse_depth >> 16)];
        }
        fixed_index = fixed_index + 1;
      } while (unknown_3c.count > fixed_index);
    }
    model_view[12] = model_view[12] >> work.unknown_48;
    model_view[13] = model_view[13] >> work.unknown_48;
    model_view[14] = model_view[14] >> work.unknown_48;
  }
  indices = unknown_3c.triangle_index;
  work.unknown_48 = unknown_3c.count_2;
  vertices = unknown_3c.transformed_vertex;
  texture_width = this->texture_width;
  texture_pixels = clip_top;
  texture_height = this->texture_height;
  AT(int, &work, 52) = clip_left;
  AT(int, &work, 56) = (int)texture_width;
  AT(int, &work, 60) = texture_pixels;
  AT(int, &work, 64) = texture_height;
  work.view_depth = (int)this + current_texture * 60 + 16136;
  renderer_for_palette = software_renderer;
  AT(int, &work, 44) = VCALL(renderer_for_palette, RENDERER_GET_VIEW_MATRIX)(renderer_for_palette);
  renderer_for_texture = software_renderer;
  AT(int, &work, 40) = VCALL(renderer_for_texture, RENDERER_GET_MODEL_MATRIX)(renderer_for_texture);
  work.unknown_44 = unknown_3c.clip_flags - 4;
  if (work.unknown_48 > 0) {
    model_view[19] = (int)screen_corner2;
    model_view[18] = (int)screen_corner1;
    position = 0;
    do {
      work.base_position = position;
      next_position = position + 3;
      if ((vertices[*(unsigned short *)((int)indices + position * 2)].clip_flags |
           vertices[*(unsigned short *)((int)indices + (position + 1) * 2)].clip_flags |
           vertices[*(unsigned short *)((int)indices + (position + 2) * 2)].clip_flags) != 0) {
        position = next_position;
        if ((*(int *)work.unknown_44 & 240) == 0) {
          position = position;
        }
      } else {
        first = next_position - 3;
        index0 = *(short *)((int)indices + first * 2);
        work.x_2 = vertices[index0].x;
        work.y0_above = vertices[index0].y;
        work.z_3 = vertices[*(unsigned short *)((int)indices + first * 2)].z;
        index1 = *(short *)((int)indices + (first + 1) * 2);
        work.x = vertices[index1].x;
        y1 = vertices[index1].y;
        position = first + 3;
        work.z_2 = vertices[*(unsigned short *)((int)indices + (first + 1) * 2)].z;
        index2 = *(short *)((int)indices + (first + 2) * 2);
        x2 = vertices[index2].x;
        y2 = vertices[index2].y;
        x0 = work.x_2;
        work.z = vertices[*(unsigned short *)((int)indices + (first + 2) * 2)].z;
        dx02 = x0 - x2;
        x1 = work.x;
        work.vertices = (ClipPoint *)(work.y0_above - y2);
        triangle.blue2 = x1 - x2;
        triangle.green2 = y1 - y2;
        dy12 = triangle.green2;
        first_product = (unsigned long long)(unsigned int)dx02 * (unsigned long long)(unsigned int)dy12;
        dy02 = work.vertices;
        dx12 = triangle.blue2;
        work.first_product = first_product;
        work.unknown_8 = dx02 * (dy12 >> 31) + ((dx02 >> 31) * dy12 + (int)(first_product >> 32));
        second_product = (unsigned long long)(unsigned int)dy02 * (unsigned long long)(unsigned int)dx12;
        cross_high =
            work.unknown_8 - ((dx12 >> 31) * (int)dy02 + (((int)dy02 >> 31) * dx12 + (int)(second_product >> 32)) +
                              (*(unsigned int *)&work.first_product < (unsigned int)second_product));
        borrow = (unsigned int)(work.first_product - (int)second_product) < *&backface_limit_low;
        if (cross_high - (*&backface_limit_high + borrow) < 0 !=
            (cross_high < *&backface_limit_high != cross_high - *&backface_limit_high < 0 !=
             (cross_high - *&backface_limit_high < borrow != cross_high - *&backface_limit_high - borrow < 0))) {
          y0_above = work.y0_above;
          top_limit = ::clip_top;
          y0_below = work.y0_above;
          model_view[17] = top_limit;
          bottom_limit = clip_bottom;
          flags0 = 0;
          if (y0_above < top_limit) {
            flags0 = 1;
          }
          x0_before = work.x_2;
          model_view[16] = bottom_limit;
          left_limit = ::clip_left;
          if (y0_below > bottom_limit) {
            flags0 = flags0 | 2;
          }
          x0_after = work.x_2;
          right_limit = clip_right;
          if (x0_before < left_limit) {
            flags0 = flags0 | 4;
          }
          top_again = model_view[17];
          if (x0_after > right_limit) {
            flags0 = flags0 | 8;
          }
          bottom_again = model_view[16];
          flags1 = 0;
          if (y1 < top_again) {
            flags1 = 1;
          }
          x1_before = work.x;
          if (y1 > bottom_again) {
            flags1 = flags1 | 2;
          }
          x1_after = work.x;
          if (x1_before < left_limit) {
            flags1 = flags1 | 4;
          }
          top_third = model_view[17];
          if (x1_after > right_limit) {
            flags1 = flags1 | 8;
          }
          bottom_third = model_view[16];
          flags2 = 0;
          if (y2 < top_third) {
            flags2 = 1;
          }
          if (y2 > bottom_third) {
            flags2 = flags2 | 2;
          }
          if (x2 < left_limit) {
            flags2 = flags2 | 4;
          }
          if (x2 > right_limit) {
            flags2 = flags2 | 8;
          }
          if ((flags0 & flags1 & flags2) == 0) {
            *(int *)screen_corner0 = work.x_2;
            table_66 = work.y0_above;
            z0 = work.z_3;
            table_70 = flags0;
            table_67 = z0;
            x1_copy = work.x;
            table_72 = y1;
            *(int *)screen_corner1 = x1_copy;
            z1 = work.z_2;
            table_76 = flags1;
            table_73 = z1;
            *(int *)screen_corner2 = x2;
            table_78 = y2;
            z2 = work.z;
            table_81 = flags2;
            table_79 = z2;
            index_entry = (TriangleIndex *)((int)indices + work.base_position * 2);
            texel0 = index_entry->unknown_0 * 2;
            high0 = unknown_3c.array[texel0 + 1];
            color0 = *(unsigned char *)&unknown_3c.array[texel0] | (high0 << 8);
            table_71 = high0 & -8;
            empty_text_6 = (signed char)(color0 >> 3) & -4;
            empty_text_7 = (signed char)(color0 * 8);
            table_68 = *(unsigned char *)((int)unknown_3c.texcoords + index_entry->unknown_0 * 2);
            base_position = work.base_position;
            second_entry = (TriangleIndex *)((int)indices + (base_position + 1) * 2);
            table_69 = *(unsigned char *)((int)unknown_3c.texcoords +
                                          *(unsigned short *)((int)indices + base_position * 2) * 2 + 1);
            texel1 = second_entry->unknown_0 * 2;
            high1 = unknown_3c.array[texel1 + 1];
            color1 = *(unsigned char *)&unknown_3c.array[texel1] | (high1 << 8);
            table_77 = high1 & -8;
            empty_text_8 = (signed char)(color1 >> 3) & -4;
            empty_text_9 = (signed char)(color1 * 8);
            table_74 = *(unsigned char *)((int)unknown_3c.texcoords + second_entry->unknown_0 * 2);
            third_entry = (TriangleIndex *)((int)indices + (base_position + 2) * 2);
            table_75 = *(unsigned char *)((int)unknown_3c.texcoords +
                                          *(unsigned short *)((int)indices + (base_position + 1) * 2) * 2 + 1);
            texel2 = third_entry->unknown_0 * 2;
            high2 = unknown_3c.array[texel2 + 1];
            color2 = *(unsigned char *)&unknown_3c.array[texel2] | (high2 << 8);
            table_82 = high2 & -8;
            empty_text_11 = (signed char)(color2 >> 3) & -4;
            empty_text_12 = (signed char)(color2 * 8);
            table_80 = *(unsigned char *)((int)unknown_3c.texcoords + third_entry->unknown_0 * 2);
            v2 = *(signed char *)((int)unknown_3c.texcoords +
                                  *(unsigned short *)((int)indices + (base_position + 2) * 2) * 2 + 1);
            empty_text_10 = v2;
            if ((flags0 | flags1 | flags2) != 0) {
              corner_count = ClipTrianglePerspectiveShaded(&work, (ClipVertex *)screen_corner0, flags2, v2);
              if (corner_count >= 3) {
              draw_fan:;
                fan_count = corner_count - 2;
                polygon = work.vertices;
                triangle.x0 = polygon->x->x;
                triangle.y0 = polygon->x->y;
                triangle.z0 = polygon->x->z;
                triangle.u0 = polygon->x->u;
                triangle.v0 = polygon->x->v;
                triangle.unknown_10 = polygon->x->red | (polygon->x->green << 8) | (polygon->x->blue << 16);
                for (i = 0; i < fan_count; i = i + 1) {
                  entry = (Entry2 *)((int)work.vertices + i * 4);
                  triangle.x1 = entry->second_corner->unknown_0;
                  triangle.y1 = entry->second_corner->unknown_4;
                  triangle.z1 = entry->second_corner->unknown_8;
                  triangle.u1 = entry->second_corner->unknown_c;
                  triangle.v1 = entry->second_corner->unknown_10;
                  second_corner = entry->second_corner;
                  triangle.unknown_40 =
                      second_corner->unknown_18 | (second_corner->unknown_19 << 8) | (second_corner->unknown_1a << 16);
                  triangle.x2 = entry->third_corner->unknown_0;
                  triangle.y2 = entry->third_corner->unknown_4;
                  triangle.z2 = entry->third_corner->unknown_8;
                  triangle.u2 = entry->third_corner->unknown_c;
                  triangle.v2 = entry->third_corner->unknown_10;
                  third_corner = entry->third_corner;
                  settings = (int *)work.view_depth;
                  triangle.unknown_70 =
                      third_corner->unknown_18 | (third_corner->unknown_19 << 8) | (third_corner->unknown_1a << 16);
                  DrawTriangle(&triangle, (int)this, (SoftwareRenderer *)software_renderer,
                               (CameraNode *)AT(int, &work, 44), (CameraNode *)AT(int, &work, 40),
                               (DrawSettings *)settings);
                }
              }
            } else {
              *(int *)clip_polygon = (int)screen_corner0;
              *(int *)clip_polygon_next = model_view[18];
              clip_polygon_third = model_view[19];
              work.vertices = (ClipPoint *)clip_polygon;
              corner_count = 3;
              goto draw_fan;
            }
          }
        }
      }
    } while (position < work.unknown_48);
  }
  Matrix_Destroy((Matrix *)scale, 0);
  Matrix_Destroy((Matrix *)model_view, 0);
  return;
}

// Draws the current mesh with its texture, clipping each triangle before filling it.
void Renderer_DrawTexturedTriangles(RenderState *renderer, int unused, TriangleIndex *unused2,
                                    SoftwareRenderer *software_renderer) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    ScreenTriangle triangle;
    Polygon clip_work;
    ClippedVertex clipped;
    SecondCopy second_copy;
    ThirdCopy third_copy;
    TriangleCorner first_corner;
    int second_x;
    int second_corner[7];
    int work[38];
    int scale[16];
    int model_view[25];
  } together;
  auto &triangle = together.triangle;
  auto &clip_work = together.clip_work;
  auto &clipped = together.clipped;
  auto &second_copy = together.second_copy;
  auto &third_copy = together.third_copy;
  auto &first_corner = together.first_corner;
  auto &second_x = together.second_x;
  auto &second_corner = together.second_corner;
  auto &work = together.work;
  auto &scale = together.scale;
  auto &model_view = together.model_view;
#else
  int model_view[25];
  int scale[16];
  int work[38];
  int second_corner[7];
  int second_x;
  TriangleCorner first_corner;
  ThirdCopy third_copy;
  SecondCopy second_copy;
  ClippedVertex clipped;
  Polygon clip_work;
  ScreenTriangle triangle;
#endif
  TriangleBuffer *buffers;
  unsigned short vertex_count;
  int default_stride;
  int stride_setting;
  int stride;
  int source;
  TransformedVertex *out_vertices;
  Vertex4 *vertex;
  int state_tail;
  ModePair *mode_pair;
  int flat_mode;
  int shift;
  int stride_again;
  unsigned int vertex_index;
  TransformedVertex *out_y;
  TransformedVertex *out_z;
  TransformedVertex *out_first;
  int scale_value;
  int y_value;
  unsigned int negated_scale;
  long long y_product;
  TransformedVertex *projected;
  int depth;
  int depth_flags;
  int reciprocal;
  TransformedVertex *screen_vertex;
  CameraNode *texture_width;
  int texture_pixels;
  int texture_height;
  int index_total;
  int position;
  TriangleIndex *indices;
  unsigned short index0;
  TransformedVertex *vertex0;
  int flags0;
  int position_again;
  TriangleIndex *indices_again;
  int z0;
  unsigned short index1;
  TransformedVertex *vertex1;
  int flags1;
  int z1;
  unsigned short index2;
  TransformedVertex *vertex2;
  int all_flags;
  TriangleIndex *indices_third;
  int z2;
  Texcoords *texcoords;
  unsigned char v0;
  unsigned char u0;
  unsigned char u1;
  unsigned char v1;
  unsigned char u2;
  unsigned char v2;
  int x2;
  int y2;
  int render_state;
  int near_enabled;
  int corner_count;
  int word1;
  int word2;
  int word3;
  int word4;
  int word5;
  int word6;
  int word7;
  int second_source;
  unsigned int *second_target;
  int second_word1;
  int second_word2;
  int second_word3;
  Vertex *second_word4;
  int second_word5;
  int second_word6;
  int second_word7;
  int third_source;
  ThirdCopy *third_target;
  int third_word1;
  int third_word2;
  int third_word3;
  int third_word4;
  int third_word5;
  int third_word6;
  int third_word7;
  int slot;
  ClippedVertex *corner_a;
  ClippedVertex *corner_b;
  int v_of_b;
  ClippedVertex *corner_c;
  int x_c;
  int y_c;
  int focal;
  long long x_product_a;
  long long y_product_a;
  int x_high_a;
  unsigned int *table;
  int inverse_a;
  long long scaled_x_a;
  long long y_wide_a;
  long long scaled_y_a;
  int x_of_b;
  long long y_product_b;
  int inverse_b;
  long long scaled_x_b;
  long long y_wide_b;
  long long scaled_y_b;
  long long x_product_c;
  long long y_product_c;
  long long x_shifted_c;
  int inverse_c;
  long long scaled_x_c;
  long long y_wide_c;
  long long scaled_y_c;
  int short_dx;
  int short_dy;
  int long_dx;
  long long first_product;
  long long second_product;
  int cross_high;
  unsigned char borrow;
  int top_limit;
  int top_y;
  int bottom_limit;
  int left_x;
  int left_limit;
  int flags_a;
  int right_x;
  int right_limit;
  int top_b;
  int bottom_b;
  int left_b;
  int flags_b;
  int right_b;
  int flags_c;
  int u_of_a;
  int v_of_a;
  int u_of_b;
  int v_of_b_copy;
  int u_of_c;
  int v_of_c;
  int texture_cross;
  int cross_sign;
  int negated_cross;
  int cross_low;
  long long remainder;
  int polygon_count;
  int fan_count;
  ClipPoint *polygon;
  int i;
  Entry2 *entry;
  int *settings;
  SoftwareRenderer *renderer_for_data;
  SoftwareRenderer *renderer_for_palette;

  buffers = (TriangleBuffer *)(int *)((int)renderer + 60);
  model_view[24] = (int)renderer + 22016;
  if (*(int *)((int)renderer + renderer->current_texture * 60 + 16152) == 0) {
    return;
  }
  renderer->draw_enabled != 0;
  Matrix_Create((Matrix *)model_view);
  Matrix_Create((Matrix *)scale);
  Matrix_Copy((int)model_view,
              (Matrix *)((int)renderer->modelview_stack.modelview_stack + renderer->modelview_stack.stack_data * 64));
  MEMSET(scale, 0, 64);
  scale[15] = 0x10000;
  scale[10] = 0x10000;
  scale[5] = 0x10000;
  *scale = 0x10000;
  model_view[23] = (int)renderer + 20480;
  *scale = renderer->fixed_scale;
  scale[5] = AT(int, model_view[23], 1672);
  vertex_count = *(short *)&renderer->unknown_3c.count;
  if (vertex_count > renderer->unknown_3c.max_vertices) {
    Matrix_Destroy((Matrix *)scale, 0);
    Matrix_Destroy((Matrix *)model_view, 0);
    return;
  }
  default_stride = (unsigned int)(renderer->unknown_3c.size * 0x4000000) >> 24;
  stride_setting = renderer->unknown_3c.stride;
  if (stride_setting == 0) {
    stride_setting = default_stride;
  }
  stride = stride_setting & 255;
  work[37] = stride;
  source = *(int *)buffers;
  out_vertices = renderer->unknown_3c.transformed_vertex;
  vertex = (Vertex4 *)(source - stride);
  work[36] = (short)(*(unsigned int *)&renderer->texture_width >> 1);
  state_tail = model_view[23];
  work[35] = (short)(*(unsigned int *)&renderer->texture_height >> 1);
#ifdef PC
  if (is_drawing_hands) {
    work[36] += hands_right;
    work[35] += hands_down;
  }
#endif
  mode_pair = (ModePair *)(state_tail + 1688);
  flat_mode = mode_pair->flat_mode;
  shift = mode_pair->shift;
  if ((flat_mode | shift) == 0) {
    shift = 3;
  }
  AT(int, model_view[23], 3264) = 20;
  stride_again = work[37];
  if (flat_mode != 0) {
    shift = 0;
  }
  if (stride_again == 6) {
    vertex_index = 0;
    if (vertex_count != 0) {
      do {
        vertex = (Vertex4 *)((int)vertex + work[37]);
        renderer->unknown_3c.transformed_vertex[vertex_index].x =
            vertex->unknown_4 * model_view[8] + (vertex->unknown_2 * model_view[4] + vertex->unknown_0 * *model_view) +
            model_view[12];
        renderer->unknown_3c.transformed_vertex[vertex_index].y =
            vertex->unknown_4 * model_view[9] +
            (vertex->unknown_2 * model_view[5] + vertex->unknown_0 * model_view[1]) + model_view[13];
        renderer->unknown_3c.transformed_vertex[vertex_index].z =
            vertex->unknown_4 * model_view[10] +
            (vertex->unknown_2 * model_view[6] + vertex->unknown_0 * model_view[2]) + model_view[14];
        renderer->unknown_3c.transformed_vertex[vertex_index].x =
            renderer->unknown_3c.transformed_vertex[vertex_index].x >> 16;
        out_y = &renderer->unknown_3c.transformed_vertex[vertex_index];
        out_y->y = out_y->y >> 16;
        out_z = &renderer->unknown_3c.transformed_vertex[vertex_index];
        out_z->z = -(out_z->z >> 16);
        out_first = renderer->unknown_3c.transformed_vertex;
        scale_value = AT(int, model_view[23], 1672);
        AT(long long, work, 132) = (long long)out_first[vertex_index].x * (long long)scale_value;
        y_value = out_first[vertex_index].y;
        negated_scale = -scale_value;
        y_product = (unsigned long long)negated_scale * (unsigned long long)(unsigned int)y_value;
        work[32] = negated_scale * (y_value >> 31) +
                   (-((scale_value >> 31) + (0 < (unsigned int)scale_value)) * y_value + (int)(y_product >> 32));
        out_first[vertex_index].x = (*(unsigned int *)&work[33] >> 16) | (work[34] << 16);
        renderer->unknown_3c.transformed_vertex[vertex_index].y = (unsigned int)y_product >> 16 | (work[32] << 16);
        projected = &renderer->unknown_3c.transformed_vertex[vertex_index];
        depth = projected->z;
        if (depth <= 1) {
          depth_flags = 15;
        } else {
          depth_flags = 0;
          if (depth >= 32767) {
            depth_flags = 240;
          }
        }
        projected->clip_flags = depth_flags;
        if (depth_flags == 0) {
          reciprocal =
              *(unsigned int *)(reciprocal_table + renderer->unknown_3c.transformed_vertex[vertex_index].z * 4) >> 15;
          renderer->unknown_3c.transformed_vertex[vertex_index].x =
              work[36] + (renderer->unknown_3c.transformed_vertex[vertex_index].x * reciprocal >> 16);
          screen_vertex = &renderer->unknown_3c.transformed_vertex[vertex_index];
          screen_vertex->y = work[35] + (screen_vertex->y * reciprocal >> 16);
        }
        vertex_index = vertex_index + 1;
      } while (renderer->unknown_3c.count > vertex_index);
    }
  } else {
    renderer->TransformVertices((Vec3 *)source, vertex_count, out_vertices, shift, (Matrix *)model_view);
  }
  work[34] = (int)renderer->unknown_3c.triangle_index;
  work[33] = renderer->unknown_3c.count_2;
  work[32] = (int)renderer->unknown_3c.transformed_vertex;
  texture_width = renderer->texture_width;
  texture_pixels = renderer->clip_top;
  texture_height = renderer->texture_height;
  work[28] = renderer->clip_left;
  work[29] = (int)texture_width;
  work[30] = texture_pixels;
  work[31] = texture_height;
  work[27] = (int)renderer + AT(unsigned short, model_view[24], 120) * 60 + 16136;
  renderer_for_data = software_renderer;
  work[26] = renderer_for_data->GetViewMatrix();
  renderer_for_palette = software_renderer;
  work[25] = renderer_for_palette->GetModelMatrix();
  index_total = work[33];
  work[24] = 0;
  if (index_total > 0) {
    model_view[22] = (int)&third_copy;
    model_view[21] = (int)work;
    model_view[20] = (int)&second_copy;
    model_view[18] = (int)screen_corner1;
    model_view[19] = (int)&second_x;
    model_view[17] = (int)screen_corner2;
    model_view[16] = shift + 16;
    do {
      position = work[24];
      indices = (TriangleIndex *)work[34];
      work[23] = work[27];
      index0 = *(short *)((int)indices + position * 2);
      vertex0 = (TransformedVertex *)(work[32] + index0 * 48);
      flags0 = vertex0->clip_flags;
      work[22] = *(int *)(work[32] + index0 * 48);
      position_again = work[24];
      indices_again = (TriangleIndex *)work[34];
      work[19] = vertex0->y;
      z0 = *(int *)(work[32] + *(unsigned short *)((int)indices_again + position_again * 2) * 48 + 8);
      index1 = *(short *)((int)indices_again + (position_again + 1) * 2);
      vertex1 = (TransformedVertex *)(work[32] + index1 * 48);
      flags1 = vertex1->clip_flags;
      work[21] = *(int *)(work[32] + index1 * 48);
      work[18] = vertex1->y;
      z1 = *(int *)(work[32] + *(unsigned short *)(work[34] + (position_again + 1) * 2) * 48 + 8);
      index2 = *(short *)(work[34] + (position_again + 2) * 2);
      vertex2 = (TransformedVertex *)(work[32] + index2 * 48);
      all_flags = vertex2->clip_flags | (flags1 | flags0);
      work[20] = *(int *)(work[32] + index2 * 48);
      indices_third = (TriangleIndex *)work[34];
      work[17] = vertex2->y;
      work[24] = position_again + 3;
      z2 = *(int *)(work[32] + *(unsigned short *)((int)indices_third + (position_again + 2) * 2) * 48 + 8);
      if ((all_flags & 8) != 0) {
        continue;
      }
      texcoords = renderer->unknown_3c.texcoords;
      v0 = *(signed char *)((int)texcoords + *(unsigned short *)(work[34] + position_again * 2) * 2 + 1);
      u0 = *(signed char *)((int)texcoords + *(unsigned short *)(work[34] + position_again * 2) * 2);
      u1 = *(signed char *)((int)texcoords + *(unsigned short *)(work[34] + (position_again + 1) * 2) * 2);
      v1 = *(signed char *)((int)texcoords + *(unsigned short *)(work[34] + (position_again + 1) * 2) * 2 + 1);
      u2 = *(signed char *)((int)texcoords + *(unsigned short *)(work[34] + (position_again + 2) * 2) * 2);
      v2 = *(signed char *)((int)texcoords + *(unsigned short *)(work[34] + (position_again + 2) * 2) * 2 + 1);
      first_corner.unknown_0 = work[22];
      first_corner.word = work[19];
      first_corner.word_2 = z0;
      first_corner.word_3 = u0;
      first_corner.word_4 = v0;
      second_x = work[21];
      *second_corner = work[18];
      second_corner[1] = z1;
      second_corner[2] = u1;
      second_corner[3] = v1;
      x2 = work[20];
      work[4] = v2;
      clip_work.unknown_20 = 0;
      y2 = work[17];
      *work = x2;
      work[1] = y2;
      work[2] = z2;
      render_state = model_view[23];
      work[3] = u2;
      near_enabled = 1 - AT(int, render_state, 1688);
      if (1 < AT(unsigned int, render_state, 1688)) {
        near_enabled = 0;
      }
      if ((near_enabled & all_flags) != 0) {
        corner_count = renderer->ClipTriangleNear((int)&first_corner, &clipped, (CameraNode *)second_corner);
        if (corner_count != 0) {
          if (corner_count > 4) {
            corner_count = 4;
          }
        clip_corners:;
          clip_work.unknown_1c = 1;
          slot = 0;
          if (corner_count > 3) {
            clip_work.unknown_1c = 2;
          }
          for (;;) {
            work[22] = *(int *)((int)&clipped + slot * 32);
            corner_a = (ClippedVertex *)((int)&clipped + slot * 32);
            work[19] = corner_a->y_c;
            work[16] = corner_a->word;
            work[13] = corner_a->word_2;
            work[12] = corner_a->word_3;
            corner_b = (ClippedVertex *)((int)&clipped + (slot + 1) * 32);
            work[21] = *(int *)((int)&clipped + (slot + 1) * 32);
            slot = slot + 2;
            work[18] = corner_b->y_c;
            work[15] = corner_b->word;
            v_of_b = corner_b->word_2;
            if (slot >= 4) {
              slot = 0;
            }
            work[11] = v_of_b;
            corner_c = (ClippedVertex *)((int)&clipped + slot * 32);
            work[10] = corner_b->word_3;
            x_c = *(int *)((int)&clipped + slot * 32);
            y_c = corner_c->y_c;
            work[14] = corner_c->word;
            work[9] = corner_c->word_2;
            work[8] = corner_c->word_3;
            clip_work.unknown_20 = clip_work.unknown_20 + 1;
            if (AT(int, model_view[23], 1688) == 0) {
              focal = focal_length;
              x_product_a = (long long)work[22] * (long long)focal;
              clip_work.x_high_a = x_product_a >> 32;
              y_product_a = (long long)work[19] * (long long)focal;
              x_high_a = clip_work.x_high_a;
              clip_work.x_product_a = x_product_a;
              clip_work.x_product_a = (unsigned int)x_product_a >> 16 | (x_high_a << 16);
              clip_work.x_high_a = x_high_a >> 16;
              clip_work.y_product_b = y_product_a >> 16;
              clip_work.unknown_10 = (int)(y_product_a >> 32) >> 16;
              table = (unsigned int *)reciprocal_table;
              inverse_a = table[work[16]] >> 15;
              work[16] = inverse_a << shift;
              scaled_x_a = (unsigned long long)*(unsigned int *)&clip_work.x_product_a *
                           (unsigned long long)(unsigned int)inverse_a;
              work[22] = ((clip_work.x_product_a * (inverse_a >> 31) +
                           (clip_work.x_high_a * inverse_a + (int)(scaled_x_a >> 32)))
                              << 16 |
                          (unsigned int)scaled_x_a >> 16) +
                         work[36];
              y_wide_a = AT(long long, &clip_work, 12) << shift;
              scaled_y_a = (unsigned long long)(unsigned int)y_wide_a * (unsigned long long)(unsigned int)inverse_a;
              x_of_b = work[21];
              work[19] = (int)(((long long)((int)y_wide_a * (inverse_a >> 31) +
                                            ((int)(y_wide_a >> 32) * inverse_a + (int)(scaled_y_a >> 32)))
                                    << 32 |
                                (unsigned int)scaled_y_a) >>
                               model_view[16]) +
                         work[35];
              AT(long long, &clip_work, 20) = (long long)x_of_b * (long long)focal;
              y_product_b = (long long)work[18] * (long long)focal;
              clip_work.y_product_b = y_product_b;
              AT(long long, &clip_work, 20) = AT(long long, &clip_work, 20) >> 16;
              clip_work.y_product_b = (int)(y_product_b >> 32) << 16 | (*(unsigned int *)&clip_work.y_product_b >> 16);
              clip_work.unknown_10 = (int)(y_product_b >> 32) >> 16;
              inverse_b = table[work[15]] >> 15;
              work[15] = inverse_b << shift;
              scaled_x_b = (unsigned long long)*(unsigned int *)&clip_work.x_product_a *
                           (unsigned long long)(unsigned int)inverse_b;
              work[21] = ((clip_work.x_product_a * (inverse_b >> 31) +
                           (clip_work.x_high_a * inverse_b + (int)(scaled_x_b >> 32)))
                              << 16 |
                          (unsigned int)scaled_x_b >> 16) +
                         work[36];
              y_wide_b = AT(long long, &clip_work, 12) << shift;
              scaled_y_b = (unsigned long long)(unsigned int)y_wide_b * (unsigned long long)(unsigned int)inverse_b;
              x_product_c = (long long)x_c * (long long)focal;
              work[18] = (int)(((long long)((int)y_wide_b * (inverse_b >> 31) +
                                            ((int)(y_wide_b >> 32) * inverse_b + (int)(scaled_y_b >> 32)))
                                    << 32 |
                                (unsigned int)scaled_y_b) >>
                               model_view[16]) +
                         work[35];
              y_product_c = (long long)y_c * (long long)focal;
              x_shifted_c = x_product_c >> 16;
              inverse_c = table[work[14]] >> 15;
              work[14] = inverse_c << shift;
              scaled_x_c = (unsigned long long)(unsigned int)x_shifted_c * (unsigned long long)(unsigned int)inverse_c;
              x_c = ((int)x_shifted_c * (inverse_c >> 31) +
                             (((int)(x_product_c >> 32) >> 16) * inverse_c + (int)(scaled_x_c >> 32))
                         << 16 |
                     (unsigned int)scaled_x_c >> 16) +
                    work[36];
              y_wide_c = ((long long)((int)(y_product_c >> 32) >> 16) << 32 | (unsigned int)(y_product_c >> 16))
                         << shift;
              scaled_y_c = (unsigned long long)(unsigned int)y_wide_c * (unsigned long long)(unsigned int)inverse_c;
              y_c = (int)(((long long)((int)y_wide_c * (inverse_c >> 31) +
                                       ((int)(y_wide_c >> 32) * inverse_c + (int)(scaled_y_c >> 32)))
                               << 32 |
                           (unsigned int)scaled_y_c) >>
                          model_view[16]) +
                    work[35];
            }
            if (renderer->unknown_c != 0) {
              short_dx = work[21] - x_c;
              short_dy = work[18] - y_c;
              long_dx = work[22] - x_c;
              clip_work.vertices = (ClipPoint *)(work[19] - y_c);
              first_product = (unsigned long long)(unsigned int)long_dx * (unsigned long long)(unsigned int)short_dy;
              second_product =
                  (unsigned long long)(unsigned int)clip_work.vertices * (unsigned long long)(unsigned int)short_dx;
              cross_high = long_dx * (short_dy >> 31) + ((long_dx >> 31) * short_dy + (int)(first_product >> 32)) -
                           ((short_dx >> 31) * (int)clip_work.vertices +
                            (((int)clip_work.vertices >> 31) * short_dx + (int)(second_product >> 32)) +
                            ((unsigned int)first_product < (unsigned int)second_product));
              clip_work.cross_low = (int)first_product - (int)second_product;
              clip_work.cross_high = cross_high;
              borrow = *(unsigned int *)&clip_work.cross_low < *(unsigned int *)zero_low;
              if (cross_high - (*&zero_high + borrow) < 0 ==
                  (cross_high < *&zero_high != cross_high - *&zero_high < 0 !=
                   (cross_high - *&zero_high < borrow != cross_high - *&zero_high - borrow < 0))) {
                break;
              }
            }
            top_limit = clip_top;
            top_y = work[19];
            bottom_limit = clip_bottom;
            flags_a = 0;
            if (work[19] < top_limit) {
              flags_a = 1;
            }
            left_x = work[22];
            left_limit = clip_left;
            if (top_y > bottom_limit) {
              flags_a = flags_a | 2;
            }
            right_x = work[22];
            right_limit = clip_right;
            if (left_x < left_limit) {
              flags_a = flags_a | 4;
            }
            top_b = work[18];
            if (right_x > right_limit) {
              flags_a = flags_a | 8;
            }
            bottom_b = work[18];
            flags_b = 0;
            if (top_b < top_limit) {
              flags_b = 1;
            }
            left_b = work[21];
            if (bottom_b > bottom_limit) {
              flags_b = flags_b | 2;
            }
            right_b = work[21];
            if (left_b < left_limit) {
              flags_b = flags_b | 4;
            }
            if (right_b > right_limit) {
              flags_b = flags_b | 8;
            }
            flags_c = 0;
            if (y_c < top_limit) {
              flags_c = 1;
            }
            if (y_c > bottom_limit) {
              flags_c = flags_c | 2;
            }
            if (x_c < left_limit) {
              flags_c = flags_c | 4;
            }
            if (x_c > right_limit) {
              flags_c = flags_c | 8;
            }
            if ((flags_a & flags_b & flags_c) != 0) {
              if (clip_work.unknown_20 < clip_work.unknown_1c) {
                continue;
              }
              break;
            }
            *(int *)screen_corner0 = work[22];
            table_66 = work[19];
            table_67 = work[16];
            table_70 = flags_a;
            *(int *)screen_corner1 = work[21];
            table_72 = work[18];
            table_73 = work[15];
            table_76 = flags_b;
            table_78 = y_c;
            *(int *)screen_corner2 = x_c;
            table_79 = work[14];
            table_81 = flags_c;
            u_of_a = work[13];
            table_68 = u_of_a;
            v_of_a = work[12];
            table_69 = v_of_a;
            u_of_b = work[11];
            table_74 = u_of_b;
            v_of_b_copy = work[10];
            table_75 = v_of_b_copy;
            u_of_c = work[9];
            table_80 = u_of_c;
            v_of_c = work[8];
            empty_text_10 = v_of_c;
            if (AT(int, work[23], 36) != 0) {
              texture_cross = (u_of_b - u_of_a) * (v_of_c - v_of_a) - (v_of_b_copy - v_of_a) * (u_of_c - u_of_a);
              cross_sign = texture_cross >> 31;
              if ((long long)texture_cross < *(long long *)zero_low) {
                negated_cross = -texture_cross;
                cross_sign = -(cross_sign + (0 < (unsigned int)texture_cross));
                texture_cross = negated_cross;
              }
              v_of_a = *(int *)zero_low;
              u_of_b = *&zero_high;
              cross_low = clip_work.cross_low;
              if (clip_work.cross_high != u_of_b || cross_low != v_of_a) {
                remainder = ((long long)((cross_sign << 16) | (unsigned int)texture_cross >> 16) << 32 |
                             (unsigned int)(texture_cross * 0x10000)) %
                            AT(long long, &clip_work, 4);
                v_of_a = (int)remainder;
                u_of_b = (int)(remainder >> 32);
              }
            }
            if ((flags_a | flags_b | flags_c) != 0) {
              if (AT(int, model_view[23], 1688) != 0) {
                polygon_count = ClipTriangleAffine(&clip_work, (ClipVertex *)screen_corner0, v_of_a, u_of_b);
              } else {
                polygon_count = ClipTrianglePerspective(&clip_work, (ClipVertex *)screen_corner0, v_of_a, u_of_b);
              }
              if (polygon_count < 3) {
                if (clip_work.unknown_20 < clip_work.unknown_1c) {
                  continue;
                }
                break;
              }
            draw_fan:;
              fan_count = polygon_count - 2;
              polygon = clip_work.vertices;
              triangle.x0 = polygon->x->x;
              triangle.y0 = polygon->x->y;
              triangle.z0 = polygon->x->z;
              triangle.u0 = polygon->x->u;
              triangle.v0 = polygon->x->v;
              for (i = 0; i < fan_count; i = i + 1) {
                entry = (Entry2 *)((int)clip_work.vertices + i * 4);
                triangle.x1 = entry->second_corner->unknown_0;
                triangle.y1 = entry->second_corner->unknown_4;
                triangle.z1 = entry->second_corner->unknown_8;
                triangle.u1 = entry->second_corner->unknown_c;
                triangle.v1 = entry->second_corner->unknown_10;
                triangle.x2 = entry->third_corner->unknown_0;
                triangle.y2 = entry->third_corner->unknown_4;
                triangle.z2 = entry->third_corner->unknown_8;
                triangle.u2 = entry->third_corner->unknown_c;
                settings = (int *)work[23];
                triangle.v2 = entry->third_corner->unknown_10;
                DrawTriangle(&triangle, (int)renderer, software_renderer, (CameraNode *)work[26],
                             (CameraNode *)work[25], (DrawSettings *)settings);
              }
              if (clip_work.unknown_20 >= clip_work.unknown_1c) {
                break;
              }
              continue;
            }
            *(int *)clip_polygon = (int)screen_corner0;
            *(int *)clip_polygon_next = model_view[18];
            clip_polygon_third = model_view[17];
            clip_work.vertices = (ClipPoint *)clip_polygon;
            polygon_count = 3;
            goto draw_fan;
          }
        }
      } else {
        word1 = first_corner.word;
        word2 = first_corner.word_2;
        word3 = first_corner.word_3;
        word4 = first_corner.word_4;
        word5 = first_corner.word_5;
        word6 = first_corner.word_6;
        word7 = first_corner.word_7;
        clipped.unknown_0 = first_corner.unknown_0;
        clipped.y_c = word1;
        clipped.word = word2;
        clipped.word_2 = word3;
        clipped.word_3 = word4;
        clipped.word_4 = word5;
        clipped.word_5 = word6;
        clipped.word_6 = word7;
        second_source = model_view[19];
        second_target = (unsigned int *)model_view[20];
        second_word1 = AT(int, second_source, 4);
        second_word2 = AT(int, second_source, 8);
        second_word3 = AT(int, second_source, 12);
        second_word4 = (Vertex *)AT(int, second_source, 16);
        second_word5 = AT(int, second_source, 20);
        second_word6 = AT(int, second_source, 24);
        second_word7 = AT(int, second_source, 28);
        *(int *)second_target = *(int *)second_source;
        *(int *)&second_target[1] = second_word1;
        *(int *)&second_target[2] = second_word2;
        *(int *)&second_target[3] = second_word3;
        *(int *)&second_target[4] = (int)second_word4;
        *(int *)&second_target[5] = second_word5;
        *(int *)&second_target[6] = second_word6;
        *(int *)&second_target[7] = second_word7;
        third_source = model_view[21];
        third_target = (ThirdCopy *)model_view[22];
        third_word1 = AT(int, third_source, 4);
        third_word2 = AT(int, third_source, 8);
        third_word3 = AT(int, third_source, 12);
        third_word4 = AT(int, third_source, 16);
        third_word5 = AT(int, third_source, 20);
        third_word6 = AT(int, third_source, 24);
        third_word7 = AT(int, third_source, 28);
        third_target->unknown_0 = *(int *)third_source;
        third_target->third_word = third_word1;
        third_target->third_word_2 = third_word2;
        third_target->third_word_3 = third_word3;
        third_target->third_word_4 = third_word4;
        third_target->third_word_5 = third_word5;
        third_target->third_word_6 = third_word6;
        third_target->third_word_7 = third_word7;
        corner_count = 3;
        if (AT(int, model_view[23], 1688) != 0) {
          clipped.y_c = -clipped.y_c;
          second_copy.unknown_4 = -second_copy.unknown_4;
          third_copy.third_word = -third_copy.third_word;
        }
        goto clip_corners;
      }
    } while (work[24] < work[33]);
  }
  Matrix_Destroy((Matrix *)scale, 0);
  Matrix_Destroy((Matrix *)model_view, 0);
}

RenderState *Renderer_Enable(int capability) {
  RenderState *state;
  RenderState *light_slot;
  int value;

  state = ((GameEngine *)NULL)->GetInstance()->context;
  if (capability == 8) {
    state->unknown_10 = 1;
    value = 8;
  } else {
    if (capability > 8) {
      if (capability - 2048 == 836) {
        state->unknown_c = 1;
        return state;
      }
      if (capability == 2896) {
        state->unknown_1c = 1;
      }
      return state;
    }
    if (capability == 0) {
      light_slot = (RenderState *)((int)state + capability * 4);
      light_slot->unknown_18 = 1;
      return light_slot;
    }
    if (capability == 1) {
      state->smooth = 1;
      value = 1;
    } else {
      if (capability != 4) {
        return state;
      }
      state->unknown_4 = 1;
      value = 0;
    }
  }
  return state->SelectRoutines(value, 1);
}

RenderState *SoftwareRenderer::End2D() {
  ((RenderState *)this)->PopMatrix();
  Renderer_SetMatrixMode(1)->PopMatrix();
  Renderer_SetMatrixMode(0);
  return Renderer_Enable(8);
}

void SoftwareRenderer::FreeLevel() {
  unsigned int i;
  unsigned int j;
  DrawNode *entry;
  unsigned int k;
  DrawNode *second_entry;
  Slot26 *slot;
  int *method_table;
  int method_offset;

  for (i = 0; unknown_48.unknown_8 > i; i++) {
    slot = (Slot26 *)&((Textures **)unknown_48.textures)[i];
    if (slot->textures != NULL) {
      method_table = (int *)slot->textures->unknown_0;
      method_offset = *method_table;
      METHOD(METHOD_ADDRESS(method_offset, method_table))(slot->textures, 1);
    }
  }
  if (blended_draw_entries != NULL) {
    for (j = 0; *&unknown_48.unknown_14.opaque_mesh_count > j; j++) {
      entry = blended_draw_entries[j];
      if (entry != NULL) {
        entry->Free(1);
      }
      blended_draw_entries[j] = NULL;
    }
    operator delete[]((void *)(int)blended_draw_entries);
    blended_draw_entries = NULL;
  }
  if (opaque_draw_entries != NULL) {
    for (k = 0; string_array_2.opaque_mesh_count > k; k++) {
      second_entry = opaque_draw_entries[k];
      if (second_entry != NULL) {
        second_entry->Free(1);
      }
      opaque_draw_entries[k] = NULL;
    }
    operator delete[]((void *)(int)opaque_draw_entries);
    opaque_draw_entries = NULL;
  }
  *(int *)&unknown_48.unknown_14.opaque_mesh_count = 0;
  *(int *)&string_array_2.opaque_mesh_count = 0;
  item_array.index = 0;
  item_array_2.index = 0;
}

void Renderer_GenerateTextureIds(unsigned int count, Texture *texture_ids) {
  RenderState *renderer;
  int first_id;
  unsigned int i;

  renderer = ((GameEngine *)NULL)->GetInstance()->context;
  first_id = renderer->first_id;
  for (i = 0; i < count; i++) {
    ((int *)texture_ids)[i] = first_id + i;
  }
  renderer->first_id += count;
}

void RenderState::InitEdgeRoutines() {
  RenderState *selected;

  unknown_58b4 = (int)EdgeStepper_Setup;
  unknown_58b0 = (int)PivotAnimation_SetupSegment;
  unknown_58ac = (int)TriangleEdge_SetupShaded;
  unknown_58c0 = (int)AffineEdge_Setup;
  unknown_58c4 = (int)Triangle_SetUpEdge;
  unknown_58c8 = (int)AffineEdge_Setup;
  unknown_58bc = (int)TriangleEdge_SetupShaded;
  unknown_58cc = (int)ShadedEdge_Setup;
  unknown_58d0 = (int)TriangleEdge_SetupTextured;
  unknown_58d4 = (int)TexturedEdge_Setup;
  unknown_58d8 = (int)TriangleEdge_SetupTextured;
  unknown_58dc = (int)ShadedEdge_Setup;
  unknown_58e0 = (int)TriangleEdge_SetupShadedTextured;
  unknown_58e4 = (int)TriangleEdge_Initialise;
  unknown_58e8 = (int)TriangleEdge_SetupShadedTextured;
  unknown_5ab0 = (int)EdgeStepper_AdvanceColour;
  unknown_5ab4 = (int)EdgeStepper_AdvanceDepth;
  unknown_5ab8 = (int)EdgeStepper_AdvancePerspectiveDepth;
  unknown_5abc = (int)EdgeStepper_AdvanceDepth;
  unknown_5ac0 = (int)EdgeStepper_AdvanceColour;
  unknown_5ac4 = (int)EdgeStepper_AdvanceColourDepth;
  unknown_5ac8 = (int)EdgeStepper_AdvanceColourDepth2;
  unknown_58b8 = (int)PivotAnimation_SetupSegment;
  unknown_5acc = (int)EdgeStepper_AdvanceColourDepth;
  unknown_5ad0 = (int)EdgeStepper_AdvanceColourAndUv;
  unknown_5ad4 = (int)EdgeStepper_AdvanceDepthAlpha;
  unknown_5ae0 = (int)EdgeStepper_AdvanceColourAndUv;
  unknown_5ad8 = (int)EdgeStepper_AdvancePerspective;
  unknown_5adc = (int)EdgeStepper_AdvanceDepthAlpha;
  unknown_5ae8 = (int)EdgeStepper_AdvanceAll2;
  unknown_5ae4 = (int)EdgeStepper_AdvanceAll;
  unknown_5aec = (int)EdgeStepper_AdvanceAll;
  selected = (RenderState *)((int)this + edge_set * 4);
  edge_routine = (Function)selected->unknown_58ac;
  step_routine = (Function)selected->unknown_5ab0;
}

void RenderState::InitSpanRoutines() {
  SlotA *slot_a;
  SlotB *slot_b;
  SlotC *slot_c;

  render_context = (RenderState *)Span_DrawFlatColour;
  unknown_56ac = (int)Triangle_FillKeyed;
  unknown_56b0 = (int)TriangleDrawer_FillPerspective;
  unknown_56b4 = (int)Triangle_FillKeyed;
  unknown_56b8 = (int)Span_DrawFlatColour;
  unknown_56bc = (int)Triangle_FillTinted;
  unknown_56c0 = (int)SoftwareRenderer_DrawSpansPerspective;
  unknown_56c4 = (int)Triangle_FillTinted;
  unknown_56c8 = (int)Triangle_FillGradient;
  unknown_56cc = (int)SoftwareRenderer_DrawSpansTinted;
  unknown_56d0 = (int)DrawSpans_PerspectiveTexturedShaded;
  unknown_56d4 = (int)SoftwareRenderer_DrawSpansTinted;
  unknown_56d8 = (int)Span_DrawFlatColour;
  unknown_56dc = (int)Triangle_FillTinted;
  unknown_56e0 = (int)SoftwareRenderer_DrawSpansPerspective;
  unknown_56e4 = (int)Triangle_FillTinted;
  unknown_56e8 = (int)Raster_DrawFlatSpans;
  unknown_56ec = (int)FillTriangle_TexturedInverseDepth;
  unknown_56f0 = (int)Raster_DrawPerspectiveKeyedSpans;
  unknown_56f4 = (int)FillTriangle_TexturedInverseDepth;
  unknown_56f8 = (int)Raster_DrawFlatSpans;
  unknown_56fc = (int)FillTriangle_ShadedTexturedDepth;
  unknown_5700 = (int)Span_DrawPerspectiveDepthTinted;
  unknown_5704 = (int)FillTriangle_ShadedTexturedDepth;
  unknown_5708 = (int)DrawSpans_ShadedDepth;
  unknown_570c = (int)FillTriangle_ShadedTexturedInverseDepth;
  unknown_5710 = (int)TriangleDrawer_FillPerspectiveShadedDepth;
  unknown_5714 = (int)FillTriangle_ShadedTexturedInverseDepth;
  unknown_5718 = (int)Raster_DrawFlatSpans;
  unknown_571c = (int)FillTriangle_ShadedTexturedDepth;
  unknown_5720 = (int)Span_DrawPerspectiveDepthTinted;
  unknown_5724 = (int)FillTriangle_ShadedTexturedDepth;
  unknown_5728 = (int)SoftwareRenderer_FillSpans;
  unknown_572c = (int)Sprite_BlendSpanRows;
  unknown_5730 = (int)TriangleDrawer_FillPerspectiveAlpha;
  unknown_5734 = (int)Sprite_BlendSpanRows;
  unknown_5738 = (int)SoftwareRenderer_FillSpans;
  unknown_5740 = (int)FillTriangle_PerspectiveBlended;
  unknown_573c = (int)Span_DrawAlphaTinted;
  unknown_5744 = (int)Span_DrawAlphaTinted;
  unknown_5748 = (int)DrawSpans_ShadedAlpha;
  unknown_574c = (int)SoftwareRenderer_DrawColoredSpans;
  unknown_5750 = (int)Triangle_FillLitAlpha;
  unknown_5754 = (int)SoftwareRenderer_DrawColoredSpans;
  unknown_5758 = (int)SoftwareRenderer_FillSpans;
  unknown_5760 = (int)FillTriangle_PerspectiveBlended;
  unknown_575c = (int)Span_DrawAlphaTinted;
  unknown_5764 = (int)Span_DrawAlphaTinted;
  unknown_5768 = (int)DrawSpans_FlatAlphaDepth;
  unknown_576c = (int)Raster_DrawBlendedSpans;
  unknown_5770 = (int)SoftwareRenderer_DrawSpansAlphaSolid;
  unknown_5774 = (int)Raster_DrawBlendedSpans;
  unknown_5778 = (int)DrawSpans_FlatAlphaDepth;
  unknown_5780 = (int)SoftwareRenderer_DrawTintedAlphaSpans;
  unknown_577c = (int)TriangleDrawer_FillShadedPremultipliedDepth;
  unknown_5784 = (int)TriangleDrawer_FillShadedPremultipliedDepth;
  unknown_5788 = (int)SoftwareRenderer_DrawFlatColorSpans;
  unknown_5790 = (int)SoftwareRenderer_DrawSpansLitAlpha;
  unknown_578c = (int)DrawSpans_TexturedShadedAlphaDepth;
  unknown_57a0 = (int)SoftwareRenderer_DrawTintedAlphaSpans;
  unknown_579c = (int)TriangleDrawer_FillShadedPremultipliedDepth;
  unknown_5794 = (int)DrawSpans_TexturedShadedAlphaDepth;
  unknown_5798 = (int)DrawSpans_FlatAlphaDepth;
  unknown_57a4 = (int)TriangleDrawer_FillShadedPremultipliedDepth;
  unknown_57a8 = (int)Triangle_FillBlended;
  unknown_57ac = (int)Span_DrawAlpha;
  unknown_57b0 = (int)Raster_DrawPerspectiveAlphaSpans;
  unknown_57b4 = (int)Span_DrawAlpha;
  unknown_57b8 = (int)Triangle_FillBlended;
  unknown_57c0 = (int)Span_DrawPerspectiveAlphaTinted;
  unknown_57bc = (int)Triangle_FillTintedAlpha;
  unknown_57c4 = (int)Triangle_FillTintedAlpha;
  unknown_57c8 = (int)FillTriangle_ShadedBlend;
  unknown_57cc = (int)DrawSpans_TexturedShadedAlpha;
  unknown_57d0 = (int)TriangleDrawer_FillPerspectiveShadedAlpha;
  unknown_57d4 = (int)DrawSpans_TexturedShadedAlpha;
  unknown_57e0 = (int)Span_DrawPerspectiveAlphaTinted;
  unknown_57dc = (int)Triangle_FillTintedAlpha;
  unknown_57d8 = (int)Triangle_FillBlended;
  unknown_57e4 = (int)Triangle_FillTintedAlpha;
  unknown_57e8 = (int)FillTriangle_ShadedBlendDepth;
  unknown_57ec = (int)Span_DrawAlphaDepth;
  unknown_57f0 = (int)Triangle_FillAlphaDepth;
  unknown_57f4 = (int)Span_DrawAlphaDepth;
  unknown_5800 = (int)SoftwareRenderer_DrawSpansAlpha;
  unknown_57fc = (int)Raster_DrawTintedSpans;
  unknown_57f8 = (int)FillTriangle_ShadedBlendDepth;
  unknown_5804 = (int)Raster_DrawTintedSpans;
  unknown_5808 = (int)TriangleDrawer_FillColourFadeDepth;
  unknown_580c = (int)TriangleDrawer_FillShadedAlphaDepth;
  unknown_581c = (int)Raster_DrawTintedSpans;
  unknown_5820 = (int)SoftwareRenderer_DrawSpansAlpha;
  unknown_5818 = (int)FillTriangle_ShadedBlendDepth;
  unknown_5810 = (int)Triangle_FillLitAlphaDepth;
  unknown_5814 = (int)TriangleDrawer_FillShadedAlphaDepth;
  unknown_5824 = (int)Raster_DrawTintedSpans;
  unknown_5828 = (int)SoftwareRenderer_FillSpans;
  unknown_582c = (int)Sprite_BlendSpanRows;
  unknown_5830 = (int)TriangleDrawer_FillPerspectiveAlpha;
  unknown_5834 = (int)Sprite_BlendSpanRows;
  unknown_5838 = (int)SoftwareRenderer_FillSpans;
  unknown_5840 = (int)FillTriangle_PerspectiveBlended;
  unknown_583c = (int)Span_DrawAlphaTinted;
  unknown_5844 = (int)Span_DrawAlphaTinted;
  unknown_5848 = (int)DrawSpans_ShadedAlpha;
  unknown_584c = (int)SoftwareRenderer_DrawColoredSpans;
  unknown_5850 = (int)Triangle_FillLitAlpha;
  unknown_5854 = (int)SoftwareRenderer_DrawColoredSpans;
  unknown_5858 = (int)SoftwareRenderer_FillSpans;
  unknown_5860 = (int)FillTriangle_PerspectiveBlended;
  unknown_585c = (int)Span_DrawAlphaTinted;
  unknown_5864 = (int)Span_DrawAlphaTinted;
  unknown_5868 = (int)DrawSpans_FlatAlphaDepth;
  unknown_5870 = (int)Raster_DrawBlendedSpans;
  unknown_586c = (int)SoftwareRenderer_DrawSpansAlphaSolid;
  unknown_5880 = (int)SoftwareRenderer_DrawTintedAlphaSpans;
  slot_a = (SlotA *)((int)this + 22652);
  slot_a->unknown_0 = (int)TriangleDrawer_FillShadedPremultipliedDepth;
  AT(int, slot_a, -4) = (int)DrawSpans_FlatAlphaDepth;
  unknown_5890 = (int)SoftwareRenderer_DrawSpansLitAlpha;
  slot_b = (SlotB *)((int)this + 22668);
  slot_b->unknown_0 = (int)DrawSpans_TexturedShadedAlphaDepth;
  AT(int, slot_b, -4) = (int)SoftwareRenderer_DrawFlatColorSpans;
  unknown_5884 = (int)TriangleDrawer_FillShadedPremultipliedDepth;
  unknown_58a0 = (int)SoftwareRenderer_DrawTintedAlphaSpans;
  slot_c = (SlotC *)((int)this + 22684);
  slot_c->unknown_0 = (int)TriangleDrawer_FillShadedPremultipliedDepth;
  AT(int, slot_c, -4) = (int)DrawSpans_FlatAlphaDepth;
  unknown_5894 = (int)DrawSpans_TexturedShadedAlphaDepth;
  unknown_58a4 = (int)TriangleDrawer_FillShadedPremultipliedDepth;
  span_routine = (Function) * (int *)((int)this + span_set * 4 + 22184);
}

int SoftwareRenderer::Initialise() {
  GameEngine *engine;
  SoftwareRenderer *self_renderer;
  int *depth;

  bytes_per_pixel = 2;
  engine = this->engine;
  display = (Display *)engine->display;
  if (((Function)AT(int, engine->display->unknown_0, 64))(engine->display, &device_bitmap) != 0) {
    return 0;
  }
  device_bitmap->unknown_0->callback_2(device_bitmap, 0x1001045, &device_dib);
  if (device_bitmap->unknown_0->callback_3(device_bitmap, &screen_width, 12) != 0) {
    return 0;
  }
  width = screen_width;
  height = screen_height;
  device_dib->unknown_0->callback(device_dib);
  depth = &bits_per_pixel;
  *depth = 16;
  CreateFrameBuffer(16);
  ((GameEngine *)NULL)->GetInstance();
  Effects_SetFadeColor(0x800000, 0x800000, 0x800000, 0x10000);
  Renderer_SetShadeModel(3);
  Renderer_Enable(8);
  Renderer_Enable(2884);
  self_renderer = this;
  self_renderer->ResetState();
  Renderer_SetShadeMode(0, 1);
  Renderer_SetClipRect(0, 0, (int)width, height);
  Renderer_SetMatrixMode(1)->LoadIdentity();
  Renderer_SetFrustum(-327680, 0x50000, -327680, 0x50000, 0xa0000, 0x3e80000);
  Renderer_SetMatrixMode(0)->LoadIdentity();
  return 1;
}

void RenderState::LoadIdentity() {
  RenderContext *context;

  context = ((GameEngine *)NULL)->GetInstance();
  ((Matrix *)(*(int *)context->context->matrix_stack + context->context->matrix_stack->stack_data * 64))->SetIdentity();
}

// Applies a matrix to the current stack and, for the projection, works out the visible box again.
void Matrix::MultMatrix() {
  RenderState *state;
  Matrix *copy;
  Projection *projection;
  long long near_distance;
  long long left_product;
  int left_w;
  int left_sum;
  int left_extra;
  unsigned int left_total;
  unsigned int left_negated;
  int right_scale;
  int right_offset;
  int right_high;
  long long right_product;
  int right_w;
  unsigned int right_sum;
  int right_extra;
  unsigned int right_total;
  unsigned int right_negated;
  long long bottom_product;
  int bottom_w;
  int bottom_sum;
  int bottom_extra;
  unsigned int bottom_total;
  unsigned int bottom_negated;
  int top_scale;
  int top_offset;
  int top_high;
  long long top_product;
  int top_w;
  unsigned int top_sum;
  int top_extra;
  unsigned int top_total;
  unsigned int top_negated;
  LastRow2 *last_row;
  long long top_shifted;
  long long bottom_shifted;
  long long right_shifted;
  long long left_shifted;

  state = ((RenderContext *)(int)((GameEngine *)(BaseEngine *)0)->GetInstance())->context;
  copy = (Matrix *)(CopyData *)(int)Matrix_Create((Matrix *)0);
  ((void (*)(int, int, int)) * (int *)*(int *)((int)game_start - 4))((int)copy, (int)this, 64);
  ((Matrix *)((int)state->matrix_stack->modelview_stack + (int)state->matrix_stack->stack_data * 64))->Multiply(copy);
  if (state->matrix_mode == 1) {
    projection = (Projection *)((int)state->matrix_stack->modelview_stack + state->unknown_3ed8.stack_data * 64);
    near_distance = (long long)-(projection->unknown_38 + projection->left_w) * 65536LL /
                    (long long)(projection->unknown_28 + projection->right_offset);
    state->near_z = near_distance;
    state->far_z = (long long)-(projection->left_w - projection->unknown_38) * 65536LL /
                   (long long)(projection->right_offset - projection->unknown_28);
    left_product = ((long long)(int)near_distance >> 1) *
                   ((long long)projection->right_scale + (long long)projection->right_offset >> 1);
    left_shifted = left_product >> 14;
    left_w = projection->left_w;
    left_sum = (int)left_shifted + left_w;
    left_extra = projection->left_extra;
    left_total = left_sum + left_extra;
    left_negated = -left_total;
    state->view_left =
        -(int)(((long long)((-(((int)(left_product >> 32) >> 14) + (left_w >> 31) +
                               ((unsigned int)((int)left_shifted + left_w) < (unsigned int)left_shifted) +
                               (left_extra >> 31) + ((unsigned int)(left_sum + left_extra) < (unsigned int)left_sum) +
                               (0 < left_total))
                             << 16) |
                            (left_negated >> 16))
                    << 32 |
                left_negated * 0x10000) /
               (long long)(projection->unknown_c + projection->methods));
    right_scale = projection->right_scale;
    right_offset = projection->right_offset;
    right_high =
        (right_offset >> 31) - ((right_scale >> 31) + ((unsigned int)right_offset < (unsigned int)right_scale));
    right_product =
        ((long long)(int)near_distance >> 1) *
        ((long long)(right_high >> 1) << 32 | ((unsigned int)(right_offset - right_scale) >> 1 | (right_high << 31)));
    right_shifted = right_product >> 14;
    right_w = projection->left_w;
    right_sum = (int)right_shifted + right_w;
    right_extra = projection->left_extra;
    right_total = right_sum - right_extra;
    right_negated = -right_total;
    state->view_right =
        -(int)(((long long)((-(((int)(right_product >> 32) >> 14) + (right_w >> 31) +
                               ((unsigned int)((int)right_shifted + right_w) < (unsigned int)right_shifted) -
                               ((right_extra >> 31) + (right_sum < (unsigned int)right_extra)) + (0 < right_total))
                             << 16) |
                            (right_negated >> 16))
                    << 32 |
                right_negated * 0x10000) /
               (long long)(projection->unknown_c - projection->methods));
    bottom_product = ((long long)(int)near_distance >> 1) *
                     ((long long)projection->right_scale + (long long)projection->right_offset >> 1);
    bottom_shifted = bottom_product >> 14;
    bottom_w = projection->left_w;
    bottom_sum = (int)bottom_shifted + bottom_w;
    bottom_extra = projection->left_extra;
    bottom_total = bottom_sum + bottom_extra;
    bottom_negated = -bottom_total;
    state->view_bottom =
        -(int)(((long long)((-(((int)(bottom_product >> 32) >> 14) + (bottom_w >> 31) +
                               ((unsigned int)((int)bottom_shifted + bottom_w) < (unsigned int)bottom_shifted) +
                               (bottom_extra >> 31) +
                               ((unsigned int)(bottom_sum + bottom_extra) < (unsigned int)bottom_sum) +
                               (0 < bottom_total))
                             << 16) |
                            (bottom_negated >> 16))
                    << 32 |
                bottom_negated * 0x10000) /
               (long long)(projection->unknown_1c + projection->unknown_14));
    top_scale = projection->right_scale;
    top_offset = projection->right_offset;
    top_high = (top_offset >> 31) - ((top_scale >> 31) + ((unsigned int)top_offset < (unsigned int)top_scale));
    top_product = ((long long)(int)near_distance >> 1) *
                  ((long long)(top_high >> 1) << 32 | ((unsigned int)(top_offset - top_scale) >> 1 | (top_high << 31)));
    top_shifted = top_product >> 14;
    top_w = projection->left_w;
    top_sum = (int)top_shifted + top_w;
    top_extra = projection->left_extra;
    top_total = top_sum - top_extra;
    top_negated = -top_total;
    last_row = (LastRow2 *)((int)projection + 20);
    state->view_top =
        -(int)(((long long)((-(((int)(top_product >> 32) >> 14) + (top_w >> 31) +
                               ((unsigned int)((int)top_shifted + top_w) < (unsigned int)top_shifted) -
                               ((top_extra >> 31) + (top_sum < (unsigned int)top_extra)) + (0 < top_total))
                             << 16) |
                            (top_negated >> 16))
                    << 32 |
                top_negated * 0x10000) /
               (long long)(last_row->unknown_8 - last_row->methods));
  }
  if ((int)copy != 0) {
    Matrix_Destroy(copy, 1);
    return;
  }
  return;
}

// Goes back to the previous matrix and, for the projection, works out the visible box again.
void RenderState::PopMatrix() {
  RenderState *state;
  int *depth_pointer;
  int depth;
  Projection *projection;
  long long near_distance;
  long long left_product;
  int left_w;
  int left_sum;
  int left_extra;
  unsigned int left_total;
  unsigned int left_negated;
  int right_scale;
  int right_offset;
  int right_high;
  long long right_product;
  int right_w;
  unsigned int right_sum;
  int right_extra;
  unsigned int right_total;
  unsigned int right_negated;
  long long bottom_product;
  int bottom_w;
  int bottom_sum;
  int bottom_extra;
  unsigned int bottom_total;
  unsigned int bottom_negated;
  int top_scale;
  int top_offset;
  int top_high;
  long long top_product;
  int top_w;
  unsigned int top_sum;
  int top_extra;
  unsigned int top_total;
  unsigned int top_negated;
  LastRow3 *last_row;
  long long top_shifted;
  long long bottom_shifted;
  long long right_shifted;
  long long left_shifted;

  state = ((RenderContext *)(int)((GameEngine *)(BaseEngine *)0)->GetInstance())->context;
  if ((int)state->matrix_stack->stack_data > 0) {
    depth_pointer = (int *)((int)state->matrix_stack + 4);
    depth = *depth_pointer;
    *depth_pointer = depth - 1;
  }
  if (state->matrix_mode == 1) {
    projection = (Projection *)((int)state->matrix_stack->modelview_stack + state->unknown_3ed8.stack_data * 64);
    near_distance = (long long)-(projection->unknown_38 + projection->left_w) * 65536LL /
                    (long long)(projection->unknown_28 + projection->right_offset);
    state->near_z = near_distance;
    state->far_z = (long long)-(projection->left_w - projection->unknown_38) * 65536LL /
                   (long long)(projection->right_offset - projection->unknown_28);
    left_product = ((long long)(int)near_distance >> 1) *
                   ((long long)projection->right_scale + (long long)projection->right_offset >> 1);
    left_shifted = left_product >> 14;
    left_w = projection->left_w;
    left_sum = (int)left_shifted + left_w;
    left_extra = projection->left_extra;
    left_total = left_sum + left_extra;
    left_negated = -left_total;
    state->view_left =
        -(int)(((long long)((-(((int)(left_product >> 32) >> 14) + (left_w >> 31) +
                               ((unsigned int)((int)left_shifted + left_w) < (unsigned int)left_shifted) +
                               (left_extra >> 31) + ((unsigned int)(left_sum + left_extra) < (unsigned int)left_sum) +
                               (0 < left_total))
                             << 16) |
                            (left_negated >> 16))
                    << 32 |
                left_negated * 0x10000) /
               (long long)(projection->unknown_c + projection->methods));
    right_scale = projection->right_scale;
    right_offset = projection->right_offset;
    right_high =
        (right_offset >> 31) - ((right_scale >> 31) + ((unsigned int)right_offset < (unsigned int)right_scale));
    right_product =
        ((long long)(int)near_distance >> 1) *
        ((long long)(right_high >> 1) << 32 | ((unsigned int)(right_offset - right_scale) >> 1 | (right_high << 31)));
    right_shifted = right_product >> 14;
    right_w = projection->left_w;
    right_sum = (int)right_shifted + right_w;
    right_extra = projection->left_extra;
    right_total = right_sum - right_extra;
    right_negated = -right_total;
    state->view_right =
        -(int)(((long long)((-(((int)(right_product >> 32) >> 14) + (right_w >> 31) +
                               ((unsigned int)((int)right_shifted + right_w) < (unsigned int)right_shifted) -
                               ((right_extra >> 31) + (right_sum < (unsigned int)right_extra)) + (0 < right_total))
                             << 16) |
                            (right_negated >> 16))
                    << 32 |
                right_negated * 0x10000) /
               (long long)(projection->unknown_c - projection->methods));
    bottom_product = ((long long)(int)near_distance >> 1) *
                     ((long long)projection->right_scale + (long long)projection->right_offset >> 1);
    bottom_shifted = bottom_product >> 14;
    bottom_w = projection->left_w;
    bottom_sum = (int)bottom_shifted + bottom_w;
    bottom_extra = projection->left_extra;
    bottom_total = bottom_sum + bottom_extra;
    bottom_negated = -bottom_total;
    state->view_bottom =
        -(int)(((long long)((-(((int)(bottom_product >> 32) >> 14) + (bottom_w >> 31) +
                               ((unsigned int)((int)bottom_shifted + bottom_w) < (unsigned int)bottom_shifted) +
                               (bottom_extra >> 31) +
                               ((unsigned int)(bottom_sum + bottom_extra) < (unsigned int)bottom_sum) +
                               (0 < bottom_total))
                             << 16) |
                            (bottom_negated >> 16))
                    << 32 |
                bottom_negated * 0x10000) /
               (long long)(projection->unknown_1c + projection->unknown_14));
    top_scale = projection->right_scale;
    top_offset = projection->right_offset;
    top_high = (top_offset >> 31) - ((top_scale >> 31) + ((unsigned int)top_offset < (unsigned int)top_scale));
    top_product = ((long long)(int)near_distance >> 1) *
                  ((long long)(top_high >> 1) << 32 | ((unsigned int)(top_offset - top_scale) >> 1 | (top_high << 31)));
    top_shifted = top_product >> 14;
    top_w = projection->left_w;
    top_sum = (int)top_shifted + top_w;
    top_extra = projection->left_extra;
    top_total = top_sum - top_extra;
    top_negated = -top_total;
    last_row = (LastRow3 *)((int)projection + 20);
    state->view_top =
        -(int)(((long long)((-(((int)(top_product >> 32) >> 14) + (top_w >> 31) +
                               ((unsigned int)((int)top_shifted + top_w) < (unsigned int)top_shifted) -
                               ((top_extra >> 31) + (top_sum < (unsigned int)top_extra)) + (0 < top_total))
                             << 16) |
                            (top_negated >> 16))
                    << 32 |
                top_negated * 0x10000) /
               (long long)(last_row->unknown_8 - last_row->methods));
  }
}

int SoftwareRenderer::EndFrame() { return display->unknown_0->callback(display, 0); }

void Renderer_ProjectVertices(Renderer8 *renderer) {
  Vec3 *vertices;
  Projection2 *projection;
  int vertex_index;
  Vec3 *vertex;
  int z;
  int w;
  int x;
  int scale_x;
  int skew_x;
  OffsetX *offset_x;
  int divisor_x;
  int screen_x;
  int y;
  int scale_y;
  int skew_y;
  OffsetY *offset_y;
  int divisor_y;
  int screen_y;
  int scale_z;
  OffsetZ *offset_z;
  Coordinates *coordinates;

  vertices = renderer->vertices;
  projection = &renderer->projection[renderer->unknown_3edc];
  vertex_index = 0;
  if (renderer->unknown_e0 == 0) {
    return;
  }
  do {
    vertex = (Vec3 *)((int)vertices + vertex_index * 48);
    z = vertex->z >> 6;
    w = (int)&projection->unknown_3c[z * (projection->unknown_2c >> 6) >> 10];
    if (w == 0) {
      screen_x = 0x10000;
      screen_y = 0x10000;
    } else {
      x = *(int *)((int)vertices + vertex_index * 48);
      scale_x = projection->scale_x;
      skew_x = projection->skew_x;
      offset_x = projection->offset_x;
      if (w < 4096) {
        divisor_x = 4096;
      } else {
        divisor_x = w;
      }
      screen_x = (int)&offset_x[((x >> 6) * (scale_x >> 6) >> 10) + (z * (skew_x >> 6) >> 10)] * 16 / (divisor_x >> 12);
      y = vertex->y;
      scale_y = projection->scale_y;
      skew_y = projection->skew_y;
      offset_y = projection->offset_y;
      if (w < 4096) {
        divisor_y = 4096;
      } else {
        divisor_y = w;
      }
      screen_y = (int)&offset_y[((y >> 6) * (scale_y >> 6) >> 10) + (z * (skew_y >> 6) >> 10)] * 16 / (divisor_y >> 12);
    }
    scale_z = projection->scale_z;
    offset_z = projection->offset_z;
    if (w == 0) {
      w = 1;
    }
    *(int *)((int)vertices + vertex_index * 48) = screen_x;
    vertex->z = (long long)(int)&offset_z[z * (scale_z >> 6) >> 10] * 65536LL / (long long)w;
    coordinates = (Coordinates *)&vertex->y;
    coordinates->screen_y = screen_y;
    coordinates->unknown_8 = 0x10000;
    vertex_index++;
  } while (renderer->unknown_e0 > vertex_index);
}

RenderState *RenderState::PushMatrix() {
  RenderState *state;
  Matrix *top;
  RenderState *depth_pointer;

  state = ((GameEngine *)NULL)->GetInstance()->context;
  if (state->matrix_stack->stack_data < 15) {
    top = (Matrix *)(*(int *)state->matrix_stack + state->matrix_stack->stack_data * 64);
    ((Matrix *)((int)top + 64))->Assign(top);
    depth_pointer = (RenderState *)((int)state->matrix_stack + 4);
    depth_pointer->unknown_0++;
    return depth_pointer;
  }
  return (RenderState *)state->matrix_stack->stack_data;
}

int TriangleBuffer::ResetLighting() {
  int light_index;
  Light *light;
  LightSettings *light_settings;

  MEMSET((int)this + 15912, 0, 92);
  MEMSET((int)this + 15844, 0, 68);
  AT(int, this, 16004) = 13107;
  AT(int, this, 16008) = 13107;
  AT(int, this, 16016) = 0x10000;
  AT(int, this, 16012) = 13107;
  light_index = 0;
  do {
    light = (Light *)((int)this + 23 * light_index * 4);
    light->unknown_3e7c = 0;
    light->unknown_3e78 = 0x10000;
    light_settings = (LightSettings *)((int)light + 15924);
    light_settings->unknown_0 = 0x10000;
    light_settings->unknown_10 = -65536;
    light_settings->unknown_3c = 0xb40000;
    light_settings->unknown_4c = 0;
    if (light_index == 0) {
      AT(int, this, 15972) = 0x10000;
      AT(int, this, 15976) = 0x10000;
      AT(int, this, 15980) = 0x10000;
      AT(int, this, 15960) = 0x10000;
      AT(int, this, 15964) = 0x10000;
      AT(int, this, 15968) = 0x10000;
    }
    light_index++;
  } while (light_index < 1);
  AT(int, this, 15860) = 13107;
  AT(int, this, 15864) = 13107;
  AT(int, this, 15872) = 0x10000;
  AT(int, this, 15868) = 13107;
  AT(int, this, 15892) = 52429;
  AT(int, this, 15896) = 52429;
  AT(int, this, 15904) = 0x10000;
  AT(int, this, 15900) = 52429;
  AT(int, this, 15888) = 0x10000;
  AT(int, this, 15856) = 0x10000;
  return (int)this + 12288;
}

void CameraNode::Rotate(CameraNode *angle_y, CameraNode *angle_z) {
  RenderState *state;
  Matrix *rotation;
  int cos_x;
  int sin_x;
  int cos_y;
  int sin_y;
  int cos_z;
  int sin_z;

  state = ((GameEngine *)NULL)->GetInstance()->context;
  rotation = Matrix_Create(NULL);
  cos_x = (int)((CameraNode *)(0x5a0000 - (int)this))->FixedSin();
  sin_x = (int)FixedSin();
  cos_y = (int)((CameraNode *)(0x5a0000 - (int)angle_y))->FixedSin();
  sin_y = (int)angle_y->FixedSin();
  cos_z = (int)((CameraNode *)(0x5a0000 - (int)angle_z))->FixedSin();
  sin_z = (int)angle_z->FixedSin();
  rotation->SetIdentity();
  rotation->scale_y = cos_x;
  rotation->sin_x = sin_x;
  rotation->m_4 = -sin_x;
  rotation->depth_scale = cos_x;
  ((Matrix *)(*(int *)state->matrix_stack + state->matrix_stack->stack_data * 64))->Multiply(rotation);
  rotation->SetIdentity();
  rotation->m_2 = -sin_y;
  AT(int, rotation, 0) = cos_y;
  rotation->last_row = sin_y;
  rotation->depth_scale = cos_y;
  ((Matrix *)(*(int *)state->matrix_stack + state->matrix_stack->stack_data * 64))->Multiply(rotation);
  rotation->SetIdentity();
  AT(int, rotation, 0) = cos_z;
  rotation->m = sin_z;
  rotation->m_3 = -sin_z;
  rotation->scale_y = cos_z;
  ((Matrix *)(*(int *)state->matrix_stack + state->matrix_stack->stack_data * 64))->Multiply(rotation);
  if (rotation != NULL) {
    Matrix_Destroy(rotation, 1);
    return;
  }
  return;
}

void Renderer_Scale(int scale_x, int scale_y, int scale_z) {
  RenderState *state;
  Matrix *scaling;

  state = ((GameEngine *)NULL)->GetInstance()->context;
  scaling = Matrix_Create(NULL);
  scaling->SetIdentity();
  AT(int, scaling, 0) = scale_x;
  scaling->scale_y = scale_y;
  scaling->depth_scale = scale_z;
  ((Matrix *)(*(int *)state->matrix_stack + state->matrix_stack->stack_data * 64))->Multiply(scaling);
  if (scaling != NULL) {
    Matrix_Destroy(scaling, 1);
    return;
  }
  return;
}

// Picks the drawing routines that match the current settings.
RenderState *RenderState::SelectRoutines(int capability, int value) {
  unsigned char blend;
  int smooth;
  unsigned char format;
  int flag;
  int flag_on;
  int plain_on;
  int edge_flag;
  int edge_on;
  int depth_on;
  int texture_on;
  int last_on;

  blend = blend_mode;
  if (blend == 1) {
    smooth = this->smooth;
    if (smooth == 1) {
      SetSpanFlag(4, 0);
      SetSpanFlag(8, 0);
      SetSpanFlag(2, 0);
      SetEdgeFlag(2, 0);
      SetSpanFlag(1, 1);
      SetEdgeFlag(1, 1);
      edge_on = 0;
      edge_flag = 4;
    } else {
      goto general_case;
    }
  } else {
  general_case:;
    format = *(signed char *)&texture_format;
    if (blend == 2 && this->smooth == 1) {
      if (format == 4) {
        SetSpanFlag(8, 1);
        flag = 4;
        flag_on = 0;
      } else {
        SetSpanFlag(8, 0);
        flag = 8;
        flag_on = 1;
      }
      SetSpanFlag(flag, flag_on);
      SetEdgeFlag(4, 1);
      SetSpanFlag(2, 0);
      SetEdgeFlag(2, 0);
      SetSpanFlag(1, 1);
      edge_flag = 1;
      edge_on = 1;
    } else {
      if (format == 4) {
        SetSpanFlag(8, 1);
        plain_on = 0;
      } else {
        SetSpanFlag(8, 0);
        plain_on = 1;
      }
      SetSpanFlag(4, plain_on);
      SetSpanFlag(2, 0);
      SetSpanFlag(1, 0);
      SetEdgeFlag(2, 0);
      SetEdgeFlag(1, 0);
      edge_on = 1;
      edge_flag = 4;
    }
  }
  SetEdgeFlag(edge_flag, edge_on);
  if (unknown_10 == 1) {
    SetSpanFlag(16, 1);
    depth_on = 1;
  } else {
    SetSpanFlag(16, 0);
    depth_on = 0;
  }
  SetEdgeFlag(8, depth_on);
  if (unknown_4 != 1) {
    texture_on = 0;
    SetSpanFlag(32, texture_on);
    last_on = 0;
  } else if (blend_source == 6) {
    SetSpanFlag(32, 0);
    last_on = 1;
  } else {
    texture_on = 1;
    SetSpanFlag(32, texture_on);
    last_on = 0;
  }
  return SetSpanFlag(64, last_on);
}

int SoftwareRenderer::Begin2D() {
  int height;
  SoftwareRenderer *matrix_target;
  SoftwareRenderer *height_target;
  SoftwareRenderer *width_target;

  Render_Disable(8);
  matrix_target = this;
  matrix_target->SetLighting(0);
  Renderer_SetMatrixMode(1)->PushMatrix()->LoadIdentity();
  height_target = this;
  height = height_target->GetHeight();
  width_target = this;
  Renderer_SetOrtho(0, width_target->GetWidth() * 0x10000, height * 0x10000, 0, -65536, 0x10000);
  Renderer_SetMatrixMode(0)->PushMatrix()->LoadIdentity();
}

int SoftwareRenderer::SetBlendMode(int mode) {
  unsigned char old_mode;
  int enable;

  old_mode = this->old_mode;
  if (old_mode == mode) {
    RETURN_NOTHING;
  }
  *(unsigned char *)&this->old_mode = (signed char)mode;
  switch (mode) {
  case 1:
    Renderer_SetDepthTest(2, mode, old_mode);
    enable = 1;
    Renderer_SetState(0, 0, enable);
    break;
  case 0:
    Renderer_SetDepthTest(4, mode, old_mode);
    enable = 2;
    Renderer_SetState(0, 0, enable);
    break;
  }
}

void Renderer_SetClipRect(int left, int top, int width, int height) {
  RenderState *render_state;

  render_state = ((GameEngine *)NULL)->GetInstance()->context;
  render_state->clip_left = left;
  render_state->texture_width = (CameraNode *)(left + width);
  render_state->clip_top = top;
  render_state->texture_height = top + height;
  clip_left = left;
  clip_right = width;
  clip_bottom = height;
  clip_top = top;
}

void Renderer_SetClipRect2(int left, int top, int width, int height) {
  RenderState *context;

  context = ((GameEngine *)NULL)->GetInstance()->context;
  context->clip_left = left;
  context->texture_width = (CameraNode *)(left + width);
  context->clip_top = top;
  context->texture_height = top + height;
  clip_right = width;
  clip_bottom = height;
}

void Renderer_SetColour(int red, int green, int blue, int alpha) {
  ((GameEngine *)NULL)->GetInstance()->context->unknown_3dec =
      (0x3fc00 * (red >> 6) >> 20) << 24 | (0x3fc00 * (green >> 6) >> 20) << 16 |
      (0x3fc00 * (blue >> 6) >> 10) * 64 >> 16 << 8 | (0x3fc00 * (alpha >> 6) >> 10) * 64 >> 16;
}

void Renderer_SetColourKey(int value) { ((GameEngine *)NULL)->GetInstance()->context->value_3 = value; }

void Renderer_SetDepthTest(int mode, int new_mode, int old_mode) {
  RenderState *renderer;
  int enable;

  renderer = ((GameEngine *)NULL)->GetInstance()->context;
  renderer->texture_format = (signed char)mode;
  switch (mode) {
  case 4:
    renderer->SelectRoutines(4, 1);
    enable = 0;
    renderer->SelectRoutines(2, enable);
    break;
  case 2:
    renderer->SelectRoutines(4, 0);
    enable = 1;
    renderer->SelectRoutines(2, enable);
    break;
  }
}

void Renderer_SetDrawOption(int enabled) {
  ((GameEngine *)NULL)->GetInstance()->context->enabled = (signed char)enabled;
}

void Renderer_SetEffectMode(int mode) { ((GameEngine *)NULL)->GetInstance()->context->mode_4 = mode; }

void Renderer_SetFrustum(int left, int right, int top, int bottom, int near_z, int far_z) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int scratch[16];
    int frustum[25];
  } together;
  auto &scratch = together.scratch;
  auto &frustum = together.frustum;
#else
  int frustum[25];
  int scratch[16];
#endif
  RenderState *state;
  int two;
  int near_sign;
  long long near_product;
  int width;
  int two_high;
  long long near_product_again;
  int height;
  int depth;
  long long far_product;
  RenderState *state_again;
  StackData *stack_data;

  state = ((GameEngine *)NULL)->GetInstance()->context;
  frustum[16] = (int)state;
  state->is_2d = 0;
  two = 0x20000;
  memcpy(frustum, (void *)frustum_template, 48);
  frustum[12] = 0;
  frustum[13] = 0;
  frustum[14] = 0;
  frustum[15] = 0;
  frustum[23] = 0;
  frustum[24] = two;
  scratch[12] = 0x10000;
  scratch[13] = 0;
  near_sign = near_z >> 31;
  near_product = AT(long long, scratch, 48) * ((long long)near_z >> 1);
  scratch[14] =
      ((scratch[12] * ((unsigned int)near_z >> 1 | (near_sign << 31)) >> 14) | (int)(near_product >> 32) << 18) *
      0x10000;
  scratch[15] = (unsigned long long)(near_product >> 14) >> 16;
  width = right - left;
  frustum[21] = width >> 31;
  frustum[22] = width;
  *frustum = AT(long long, scratch, 56) / (long long)width;
  two_high = frustum[23];
  scratch[12] = (*(unsigned int *)&frustum[24] >> 1) | (two_high << 31);
  scratch[13] = two_high >> 1;
  near_product_again = AT(long long, scratch, 48) * ((long long)near_z >> 1);
  scratch[14] =
      ((scratch[12] * ((unsigned int)near_z >> 1 | (near_sign << 31)) >> 14) | (int)(near_product_again >> 32) << 18) *
      0x10000;
  scratch[15] = (unsigned long long)(near_product_again >> 14) >> 16;
  height = top - bottom;
  frustum[19] = height >> 31;
  frustum[20] = height;
  frustum[5] = AT(long long, scratch, 56) / (long long)height;
  frustum[8] = (long long)(right + left) * 65536LL / ((long long)frustum[21] << 32 | *(unsigned int *)&frustum[22]);
  frustum[9] = (long long)(top + bottom) * 65536LL / ((long long)frustum[19] << 32 | *(unsigned int *)&frustum[20]);
  AT(long long, scratch, 56) = (long long)-(far_z + near_z) * 65536LL;
  depth = far_z - near_z;
  frustum[17] = depth >> 31;
  frustum[18] = depth;
  frustum[10] = AT(long long, scratch, 56) / (long long)depth;
  scratch[12] = -65536;
  scratch[13] = -1;
  far_product = AT(long long, scratch, 48) * ((long long)far_z >> 1);
  scratch[14] = far_product >> 14 >> 1;
  scratch[15] = (int)(far_product >> 32) >> 14 >> 1;
  frustum[14] = (AT(long long, scratch, 56) * ((long long)near_z >> 1) >> 14) * 65536LL /
                ((long long)frustum[17] << 32 | *(unsigned int *)&frustum[18]);
  Matrix_Create((Matrix *)scratch);
  MEMMOVE(scratch, frustum, 64);
  state_again = (RenderState *)frustum[16];
  stack_data = (StackData *)&state_again->unknown_3ed8.stack_data;
  ((Matrix *)(AT(int, stack_data, -4) + stack_data->unknown_0 * 64))->PreMultiply((Matrix *)scratch);
  state_again->near_z = -near_z;
  state_again->view_left = left;
  state_again->view_right = right;
  state_again->view_top = top;
  state_again->view_bottom = bottom;
  state_again->far_z = -far_z;
  Matrix_Destroy((Matrix *)scratch, 0);
}

void Renderer_SetHint(int target, int mode) {}

RenderState *Renderer_SetLight(unsigned int light_index, int parameter, int value) {
  RenderState *state;
  LinearLight *attenuation_light;
  LinearLight *linear_light;
  LinearLight *constant_light;
  LinearLight *cutoff_light;
  LinearLight *wide_cutoff_light;
  LinearLight *position_light;
  LinearLight *diffuse_light;
  LinearLight *ambient_light;

  state = ((GameEngine *)NULL)->GetInstance()->context;
  if (light_index >= 1) {
    return state;
  }
  switch (parameter - 4608) {
  default:
    return state;
  case 0:
    ambient_light = (LinearLight *)((int)state + light_index * 92);
    ambient_light->unknown_3e88 = ((unsigned int)value >> 8 & 0xff0000) / 255;
    ambient_light->unknown_3e8c = (unsigned int)(value & 0xff0000) / 255;
    ambient_light->unknown_3e90 = (unsigned int)((value & 65280) * 256) / 255;
    ambient_light->unknown_3e94 = (unsigned int)(value * 0x1000000) / 65280;
    return (RenderState *)((int)ambient_light + 12288);
  case 1:
    diffuse_light = (LinearLight *)((int)state + light_index * 92);
    diffuse_light->unknown_3ea0 = ((unsigned int)value >> 8 & 0xff0000) / 255;
    diffuse_light->unknown_3ea4 = (unsigned int)(value & 0xff0000) / 255;
    diffuse_light->unknown_3ea8 = (unsigned int)((value & 65280) * 256) / 255;
    diffuse_light->value = (unsigned int)(value * 0x1000000) / 65280;
    return (RenderState *)((int)diffuse_light + 12288);
  case 3:
    position_light = (LinearLight *)((int)state + light_index * 92);
    position_light->unknown_3e68 = ((unsigned int)value >> 24) * 0x10000;
    position_light->unknown_3e6c = ((unsigned int)(value * 256) >> 24) * 0x10000;
    position_light->unknown_3e70 = ((unsigned int)(value * 0x10000) >> 24) * 0x10000;
    position_light->unknown_3e74 = (unsigned int)(value * 0x1000000) >> 8;
    return (RenderState *)((int)position_light + 12288);
  case 6:
    if (value > 0x5a0000 || value < 0) {
      wide_cutoff_light = (LinearLight *)((int)state + light_index * 92);
      wide_cutoff_light->value = 0xb40000;
      return (RenderState *)((int)wide_cutoff_light + 12288);
    }
    cutoff_light = (LinearLight *)((int)state + light_index * 92);
    cutoff_light->value = value;
    return (RenderState *)((int)cutoff_light + 12288);
  case 7:
    constant_light = (LinearLight *)((int)state + light_index * 92);
    constant_light->value_2 = value;
    return (RenderState *)((int)constant_light + 12288);
  case 8:
    linear_light = (LinearLight *)((int)state + light_index * 92);
    linear_light->value_3 = value;
    return (RenderState *)((int)linear_light + 12288);
  case 9:
    attenuation_light = (LinearLight *)((int)state + light_index * 92);
    attenuation_light->value_4 = value;
    return (RenderState *)((int)attenuation_light + 12288);
  case 2:
  case 4:
  case 5:
    return state;
  }
}

RenderState *Renderer_SetLightValues(unsigned int light, int parameter, LightValues *values) {
  RenderState *renderer;
  LinearLight *quadratic_light;
  LinearLight *linear_light;
  LinearLight *constant_light;
  LinearLight *cutoff_light;
  LinearLight *wide_light;
  LinearLight *position_light;
  LinearLight *diffuse_light;
  LinearLight *ambient_light;

  renderer = ((GameEngine *)NULL)->GetInstance()->context;
  if (light >= 1) {
    return renderer;
  }
  switch (parameter - 4608) {
  default:
    return renderer;
  case 0:
    ambient_light = (LinearLight *)((int)renderer + light * 92);
    ambient_light->unknown_3e88 = values->unknown_0;
    ambient_light->unknown_3e8c = values->unknown_4;
    ambient_light->unknown_3e90 = values->unknown_8;
    ambient_light->unknown_3e94 = values->unknown_c;
    return (RenderState *)((int)ambient_light + 12288);
  case 1:
    diffuse_light = (LinearLight *)((int)renderer + light * 92);
    diffuse_light->unknown_3ea0 = values->unknown_0;
    diffuse_light->unknown_3ea4 = values->unknown_4;
    diffuse_light->unknown_3ea8 = values->unknown_8;
    diffuse_light->value = values->unknown_c;
    return (RenderState *)((int)diffuse_light + 12288);
  case 3:
    position_light = (LinearLight *)((int)renderer + light * 92);
    position_light->unknown_3e68 = values->unknown_0;
    position_light->unknown_3e6c = values->unknown_4;
    position_light->unknown_3e70 = values->unknown_8;
    position_light->unknown_3e74 = values->unknown_c;
    return (RenderState *)((int)position_light + 12288);
  case 6:
    if (values->unknown_0 > 0x5a0000 || values->unknown_0 < 0) {
      wide_light = (LinearLight *)((int)renderer + light * 92);
      wide_light->value = 0xb40000;
      return (RenderState *)((int)wide_light + 12288);
    }
    cutoff_light = (LinearLight *)((int)renderer + light * 92);
    cutoff_light->value = values->unknown_0;
    return (RenderState *)((int)cutoff_light + 12288);
  case 7:
    constant_light = (LinearLight *)((int)renderer + light * 92);
    constant_light->value_2 = values->unknown_0;
    return (RenderState *)((int)constant_light + 12288);
  case 8:
    linear_light = (LinearLight *)((int)renderer + light * 92);
    linear_light->value_3 = values->unknown_0;
    return (RenderState *)((int)linear_light + 12288);
  case 9:
    quadratic_light = (LinearLight *)((int)renderer + light * 92);
    quadratic_light->value_4 = values->unknown_0;
    return (RenderState *)((int)quadratic_light + 12288);
  case 2:
  case 4:
  case 5:
    return renderer;
  }
}

int SoftwareRenderer::SetLighting(int mode) {
  int capability;

  if (this->mode == mode) {
    RETURN_NOTHING;
  }
  this->mode = (signed char)mode;
  switch (mode) {
  case 1:
    EnableClientState(4);
    capability = 2896;
    Renderer_Enable(capability);
    break;
  case 0:
    Render_Disable(2896);
    Render_DisableClientState(4);
    capability = 2884;
    Renderer_Enable(capability);
    break;
  }
}

void SoftwareRenderer::SetMaterial(Material *material) {
  if (unknown_30 != *material->unknown_48) {
    unknown_30 = *material->unknown_48;
    Renderer_SetMaterialVector(2, 5634, (int)material + 8);
    Renderer_BindTexture(1, unknown_30);
    return;
  }
}

RenderState *Renderer_SetMaterialColour(int face, int name, unsigned int colour) {
  RenderState *renderer;
  unsigned int alpha;
  unsigned int green;
  unsigned int red;
  unsigned int blue;

  renderer = ((GameEngine *)NULL)->GetInstance()->context;
  if (name == 5632) {
    return renderer;
  }
  if (name <= 5632) {
    alpha = colour * 0x1000000;
    green = colour & 0xff0000;
    red = (colour >> 8) & 0xff0000;
    blue = (colour & 65280) * 256;
    switch (name) {
    default:
      return renderer;
    case 4609:
      renderer->unknown_3e50 = red / 255;
      renderer->unknown_3e54 = green / 255;
      renderer->unknown_3e58 = blue / 255;
      renderer->unknown_3e5c = alpha / 65280;
      return (RenderState *)((int)renderer + 12288);
    case 4608:
      renderer->unknown_3e30 = red / 255;
      renderer->unknown_3e34 = green / 255;
      renderer->unknown_3e38 = blue / 255;
      renderer->unknown_3e3c = alpha / 65280;
      return (RenderState *)((int)renderer + 12288);
    }
  }
  if (name - 5632 == 1) {
    renderer->unknown_3e60 = colour * 32768 >> 15;
    return (RenderState *)((int)renderer + 12288);
  }
  return renderer;
}

void Renderer_SetMaterialVector(int face, int name, int values) {}

RenderState *Renderer_SetMatrixMode(int mode) {
  RenderState *state;
  Stack **stack;

  state = ((GameEngine *)NULL)->GetInstance()->context;
  if (mode == 0) {
    stack = (Stack **)&state->modelview_stack;
  } else {
    if (mode != 1) {
      return state;
    }
    stack = (Stack **)((int)state + 16088);
  }
  state->matrix_stack = (MatrixStack *)(int)stack;
  state->matrix_mode = mode;
  return (RenderState *)((int)state + 12288);
}

void Renderer_SetNormalPointer(int type, int stride, int pointer) {
  RenderContext *context;
  RenderState *state;
  NormalArray *normal_array;

  context = ((GameEngine *)NULL)->GetInstance();
  state = context->context;
  if (!(type == 5120 || (type == 5122 || type - 5120 == 12))) {
    return;
  }
  if (stride >= 0) {
    normal_array = (NormalArray *)((int)state + 72);
    normal_array->pointer = pointer;
    normal_array->type = type;
    normal_array->stride = stride;
  }
}

int SoftwareRenderer::SetNormals(int enabled) {
  if (this->enabled == enabled) {
    RETURN_NOTHING;
  }
  this->enabled = (signed char)enabled;
  switch (enabled) {
  case 1:
    EnableClientState(8);
    Renderer_Enable(1);
    break;
  case 0:
    Render_DisableClientState(8);
    Render_Disable(1);
    break;
  }
}

void Renderer_SetOrtho(int left, int right, int bottom, int top, int near_z, int far_z) {
  Ortho ortho;
  int scratch[16];
  RenderState *state;
  int two;
  int width;
  unsigned int two_low;
  int height;
  int numerator_high;
  int depth;
  StackData *stack_data;
  ViewRect *view_rect;

  state = ((GameEngine *)NULL)->GetInstance()->context;
  state->is_2d = 1;
#ifdef PC
  // The menus are laid out for the phone's screen, whatever the size of the picture.
  clip_left = 0;
  clip_right = picture_width;
  clip_top = 0;
  clip_bottom = picture_height;
  int margin_x = (int)((picture_width - SCREEN_WIDTH * picture_scale) * 32768LL / picture_scale);
  int margin_y = (int)((picture_height - SCREEN_HEIGHT * picture_scale) * 32768LL / picture_scale);
  left -= margin_x;
  right += margin_x;
  top -= margin_y;
  bottom += margin_y;
#else
  clip_left = left >> 16;
  clip_right = right >> 16;
  clip_top = top >> 16;
  clip_bottom = bottom >> 16;
#endif
  two = 0x20000;
  memcpy(&ortho, (void *)ortho_template, 64);
  ortho.two_low = two;
  scratch[14] = 0;
  scratch[15] = 2;
  width = right - left;
  ortho.unknown_4c = width >> 31;
  ortho.width = width;
  ortho.unknown_0 = AT(long long, scratch, 56) / (long long)width;
  two_low = ortho.two_low;
  height = top - bottom;
  scratch[15] = two_low >> 16;
  ortho.unknown_44 = height >> 31;
  numerator_high = scratch[15];
  ortho.height = height;
  ortho.unknown_14 = ((long long)numerator_high << 32 | two_low * 0x10000) / (long long)height;
  scratch[14] = 0;
  scratch[15] = -2;
  depth = far_z - near_z;
  ortho.depth = depth;
  ortho.unknown_28 = AT(long long, scratch, 56) / (long long)depth;
  ortho.unknown_30 =
      -(int)((long long)(right + left) * 65536LL / ((long long)ortho.unknown_4c << 32 | *(unsigned int *)&ortho.width));
  ortho.unknown_34 = -(int)((long long)(top + bottom) * 65536LL /
                            ((long long)ortho.unknown_44 << 32 | *(unsigned int *)&ortho.height));
  ortho.unknown_38 =
      -(int)((long long)(far_z + near_z) * 65536LL / ((long long)(depth >> 31) << 32 | *(unsigned int *)&ortho.depth));
  Matrix_Create((Matrix *)scratch);
  MEMMOVE(scratch, &ortho, 64);
  stack_data = (StackData *)&state->unknown_3ed8.stack_data;
  ((Matrix *)(AT(int, stack_data, -4) + stack_data->unknown_0 * 64))->PreMultiply((Matrix *)scratch);
  state->near_z = -near_z;
  state->view_left = left;
  state->view_right = right;
  state->view_top = top;
  view_rect = (ViewRect *)&state->view_top;
  view_rect->bottom = bottom;
  view_rect->unknown_c = -far_z;
  Matrix_Destroy((Matrix *)scratch, 0);
}

void Renderer_SetPackedColour(int colour) { ((GameEngine *)NULL)->GetInstance()->context->colour = colour; }

void Renderer_SetShadeMode(int renderer, int mode) {
  RenderState *state;

  state = ((GameEngine *)NULL)->GetInstance()->context;
  if (mode == 0) {
    state->shade_mode = 0;
  } else {
    if (mode != 1) {
      return;
    }
    state->shade_mode = 1;
  }
}

void Renderer_SetShadeModel(int mode) { ((GameEngine *)NULL)->GetInstance()->context->mode_2 = (signed char)mode; }

RenderState *Renderer_SetState(int unused_value, int setting, int value) {
  RenderState *renderer;
  int enable;

  renderer = ((GameEngine *)NULL)->GetInstance()->context;
  switch ((unsigned int)setting) {
  case 1:
    renderer->value_2 = value;
    return (RenderState *)((int)renderer + 20480);
  case 0:
    break;
  default:
    return renderer;
  }
  *(unsigned char *)&renderer->blend_mode = (signed char)value;
  if (value == 1) {
    enable = 1;
  } else {
    enable = 0;
  }
  return renderer->SelectRoutines(1, enable);
}

// Stores the pixels and size of the current texture for the drawing code.
int Renderer_SetTextureImage(int target, int level, int internal_format, int width, int height, int border, int format,
                             int type, short *pixels) {
  RenderContext *context;
  Texture2 *slot;
  int *texture;
  Texture2 *size_class;
  int size_mask;
  int area_mask;

  if (pixels == NULL) {
    return target;
  }
  context = ((GameEngine *)NULL)->GetInstance();
  slot = (Texture2 *)((int)context->context + context->context->current_texture * 60);
  texture = &slot->texture;
  slot->width = width;
  slot->height = height;
  slot->type = type;
  slot->format = format;
  if (format == 0) {
    size_class = (Texture2 *)3;
    slot->size_class = (int)size_class;
  } else {
    size_class = slot;
    if (format == 1) {
      size_class = (Texture2 *)4;
      slot->size_class = (int)size_class;
    }
  }
  if (width == 64) {
    size_class = (Texture2 *)2;
  }
  slot->pixels = pixels;
  if (width != 64) {
    if (width <= 64) {
      if (width == 16) {
        size_class = (Texture2 *)4;
      } else if (width == 32) {
        size_class = (Texture2 *)3;
      }
    } else if (width == 128) {
      size_class = (Texture2 *)1;
    } else if (width == 256) {
      size_class = NULL;
    }
  }
  slot->texture_2 = size_class;
  slot->unknown_3f34 = (int)size_class * 2 + 8;
  size_mask = width - 1;
  area_mask = width * size_mask;
  slot->size_mask = size_mask;
  slot->area_mask = area_mask;
  TextureData_ConvertTo16Bit((Texture29 *)texture, area_mask);
  if (*(unsigned char *)&slot->format == 3 && slot->value != 0) {
    slot->mip_data = ((Texture *)texture)->CreateSmallCopy();
  }
  slot->pixels = NULL;
  return 0;
}

int *Renderer_SetTextureParameter(int target, int name, int value) {
  RenderContext *context;
  Texture2 *slot;

  context = ((GameEngine *)NULL)->GetInstance();
  slot = (Texture2 *)((int)context->context + context->context->current_texture * 60);
  if (name == 0) {
    *(signed char *)&slot->value = value;
  } else if (name == 2) {
    slot->value_2 = value;
  } else if (name == 3) {
    slot->value_3 = value;
  }
  return &slot->texture;
}

void Renderer_SetUserData(int unused_value, int unused_value_2, int unused_value_3, TransformedVertex *value) {
  ((GameEngine *)NULL)->GetInstance()->context->unknown_3c.transformed_vertex = value;
}

int Renderer_SetViewSize(int width, int height) {
  RenderState *render_state;

  render_state = ((GameEngine *)NULL)->GetInstance()->context;
  render_state->near_limit = width;
  render_state->height = height;
  if (width < 3) {
    render_state->near_limit = 3;
  }
  return (int)render_state + 20480;
}

int SoftwareRenderer::Shutdown() {
  FreeLevel();
  if (device_bitmap != NULL) {
    device_bitmap->unknown_0->callback(device_bitmap);
    device_bitmap = NULL;
  }
  if (colour_surface != NULL) {
    colour_surface->unknown_0->callback(colour_surface);
    colour_surface = NULL;
  }
  if (depth_surface != NULL) {
    depth_surface->unknown_0->callback(depth_surface);
    depth_surface = NULL;
  }
}

void Renderer_SortTrianglesByDepth(Renderer13 *renderer) {
  Scratch2 *scratch;
  int *hidden_flag;
  int *order;
  int triangle_count;
  int *depths;
  WideIndices *wide_indices;
  int read_index;
  int visible_count;
  int i;
  WideIndices *source;
  unsigned short first_vertex;
  Vec3 *copy;
  int first_depth;
  int two_depths;
  int last_visible;
  int pivot;
  int *flags;
  int write_count;
  int chosen;
  int write_index;
  WideIndices *destination;
  Scratch2 *sorted;
  short index_count;
  int read_offset;
  short next_offset;
  int offset;
  int triangle_index;
  Vec3 *triple;
  int vertex_depth;
  int pair_depth;
  int byte_pivot;
  int *byte_flags;
  int byte_write_count;
  int byte_chosen;
  Scratch2 *byte_sorted;
  int byte_index;
  short byte_index_count;

  scratch = renderer->scratch;
  hidden_flag = renderer->hidden_flag;
  order = (int *)((int)renderer + 8036);
  triangle_count =
      (unsigned int)((unsigned long long)*(unsigned short *)&renderer->index_count * 2863311531LL >> 32) >> 1;
  depths = (int *)((int)renderer + 232);
  switch (renderer->unknown_60) {
  default:
    return;
  case 5123:
    wide_indices = renderer->wide_indices;
    visible_count = 0;
    read_index = 0;
    for (i = 0; i < triangle_count; i++) {
      if (*hidden_flag != 0) {
        read_index = (short)(read_index + 3);
        hidden_flag = &hidden_flag[1];
      } else {
        order[visible_count] = i;
        source = (WideIndices *)((int)wide_indices + read_index * 2);
        first_vertex = source->first_vertex;
        copy = (Vec3 *)((int)scratch + read_index * 4);
        hidden_flag = &hidden_flag[1];
        *(int *)((int)scratch + read_index * 4) = first_vertex;
        copy->y = AT(unsigned short, source, 2);
        read_index = (short)(read_index + 3);
        copy->z = source->unknown_4;
        first_depth = renderer->unknown_4c[first_vertex].unknown_8;
        depths[visible_count] = first_depth;
        two_depths = renderer->unknown_4c[copy->y].unknown_8 + first_depth;
        depths[visible_count] = two_depths;
        depths[visible_count] = renderer->unknown_4c[copy->z].unknown_8 + two_depths;
        visible_count++;
      }
    }
    last_visible = visible_count - 1;
    if (last_visible > 0) {
      pivot = Triangles_PartitionByDepth(0, last_visible, depths, order);
      Triangles_QuickSort(0, pivot - 1, depths, order);
      Triangles_QuickSort(pivot + 1, last_visible, depths, order);
    }
    flags = renderer->hidden_flag;
    index_count = 0;
    write_count = 0;
    write_index = 0;
    while (write_count < visible_count) {
      chosen = order[write_count];
      destination = (WideIndices *)((int)wide_indices + write_index * 2);
      sorted = &scratch[chosen];
      destination->first_vertex = scratch[chosen].unknown_0;
      AT(short, destination, 2) = sorted->unknown_4;
      write_count++;
      *(short *)&destination->unknown_4 = sorted->unknown_8;
      *flags = 0;
      index_count = (short)(write_index + 3);
      write_index = index_count;
      flags = &flags[1];
    }
    renderer->index_count = index_count;
    if (visible_count >= triangle_count) {
      return;
    }
    do {
      visible_count++;
      *flags = 1;
      flags = &flags[1];
    } while (visible_count < triangle_count);
    return;
  case 5121:
    break;
  }
  read_offset = 0;
  triangle_index = 0;
  while (triangle_index < triangle_count) {
    next_offset = (short)read_offset;
    offset = read_offset;
    while (*hidden_flag != 0) {
      hidden_flag = &hidden_flag[1];
      next_offset = (short)((unsigned short)next_offset + 3);
      offset = next_offset;
      triangle_index++;
    }
    *order = triangle_index;
    triangle_index++;
    *(int *)((int)scratch + offset * 4) = *(unsigned char *)((int)renderer->wide_indices + offset);
    triple = (Vec3 *)((int)scratch + offset * 4);
    triple->y = *(unsigned char *)((int)renderer->wide_indices + offset + 1);
    triple->z = *(unsigned char *)((int)renderer->wide_indices + offset + 2);
    vertex_depth = renderer->unknown_4c[*(unsigned char *)((int)renderer->wide_indices + offset)].unknown_8;
    *depths = vertex_depth;
    pair_depth =
        renderer->unknown_4c[*(unsigned char *)((int)renderer->wide_indices + offset + 1)].unknown_8 + vertex_depth;
    *depths = pair_depth;
    read_offset = (short)(offset + 3);
    *depths = renderer->unknown_4c[*(unsigned char *)((int)renderer->wide_indices + offset + 2)].unknown_8 + pair_depth;
  }
  if (!1) {
    byte_pivot = Triangles_PartitionByDepth(0, -1, depths, order);
    Triangles_QuickSort(0, byte_pivot - 1, depths, order);
    Triangles_QuickSort(byte_pivot + 1, -1, depths, order);
  }
  byte_flags = renderer->hidden_flag;
  byte_index_count = 0;
  byte_write_count = 0;
  byte_index = 0;
  if (!1) {
    do {
      byte_chosen = order[byte_write_count];
      byte_sorted = &scratch[byte_chosen];
      *(signed char *)((int)renderer->wide_indices + byte_index) = *(signed char *)&scratch[byte_chosen];
      *(signed char *)((int)renderer->wide_indices + byte_index + 1) = AT(signed char, byte_sorted, 4);
      *(signed char *)((int)renderer->wide_indices + byte_index + 2) = AT(signed char, byte_sorted, 8);
      byte_write_count++;
      *byte_flags = 0;
      byte_index_count = (short)(byte_index + 3);
      byte_index = byte_index_count;
      byte_flags = &byte_flags[1];
    } while (byte_write_count < 0);
  }
  renderer->index_count = byte_index_count;
}

int RenderState::TransformVertices(Vec3 *positions, unsigned int count, TransformedVertex *out, int scale_shift,
                                   Matrix *matrix) {
  int down_shift;
  int x;
  int y;
  int z;
  int m1;
  int m5;
  int m9;
  int m13;
  int m2;
  int m6;
  int m10;
  int m14;
  unsigned int index;
  TransformedVertex *vertex;
  int depth;
  int clipped;

  matrix->x <<= scale_shift;
  matrix->m_5 <<= scale_shift;
  matrix->z <<= scale_shift;
  if (count != 0) {
    down_shift = 16 - scale_shift;
    index = 0;
    do {
      x = positions->x >> down_shift;
      y = positions->y >> down_shift;
      z = positions->z >> down_shift;
      m1 = matrix->m;
      m5 = matrix->scale_y;
      m9 = matrix->m_4;
      m13 = matrix->m_5;
      m2 = matrix->m_2;
      m6 = matrix->sin_x;
      m10 = matrix->depth_scale;
      m14 = matrix->z;
      out[index].x = (long long)z * (long long)matrix->last_row +
                         ((long long)y * (long long)matrix->m_3 + (long long)x * (long long)AT(int, matrix, 0)) +
                         (long long)matrix->x >>
                     16;
      vertex = &out[index];
      vertex->y = -(int)((long long)z * (long long)m9 + ((long long)y * (long long)m5 + (long long)x * (long long)m1) +
                             (long long)m13 >>
                         16);
      depth = -(int)((long long)z * (long long)m10 + ((long long)y * (long long)m6 + (long long)x * (long long)m2) +
                         (long long)m14 >>
                     16);
      vertex->z = depth;
      if (depth <= near_limit) {
        clipped = 1;
      } else {
        clipped = 0;
        if (depth >= 32767) {
          clipped = 1;
        }
      }
      vertex->clip_flags = clipped;
      index++;
      positions = &positions[1];
    } while (index < count);
  }
  matrix->x >>= scale_shift;
  matrix->m_5 >>= scale_shift;
  matrix->z >>= scale_shift;
  return 1;
}

int *SoftwareRenderer_AddTriangleByteIndexed(Renderer *renderer, int x_first, int y_first, int z_first, int w_first,
                                             int colour_first, int u_first, int v_first, int extra_a_first,
                                             int extra_b_first, int extra_c_first, int extra_d_first, int extra_e_first,
                                             int x_second, int y_second, int z_second, int w_second, int colour_second,
                                             int u_second, int v_second, int extra_a_second, int extra_b_second,
                                             int extra_c_second, int extra_d_second, int extra_e_second, int x_third,
                                             int y_third, int z_third, int w_third, int colour_third, int u_third,
                                             int v_third) {
  unsigned short first_index;
  unsigned short first_vertex;
  unsigned short second_index;
  unsigned short second_vertex;
  unsigned short third_index;
  int *triangle_flags;

  if (renderer->vertex_count >= (unsigned int)(renderer->vertex_capacity - 3)) {
    return (int *)((int)renderer + 60);
  }
  if (*(unsigned short *)&renderer->index_count >= (unsigned int)(renderer->index_capacity - 3)) {
    return (int *)((int)renderer + 60);
  }
  renderer->vertices[renderer->vertex_count].x = (ClipVertex *)x_first;
  renderer->vertices[renderer->vertex_count].y = y_first;
  renderer->vertices[renderer->vertex_count].z = z_first;
  renderer->vertices[renderer->vertex_count].w = 0x10000;
  renderer->vertices[renderer->vertex_count].colour = colour_first;
  renderer->vertices[renderer->vertex_count].u = u_first;
  renderer->vertices[renderer->vertex_count].v = v_first;
  first_index = renderer->index_count;
  renderer->index_count = first_index + 1;
  *(signed char *)((int)renderer->indices + first_index) = AT(signed char, renderer, 224);
  first_vertex = *(short *)&renderer->vertex_count;
  *(short *)&renderer->vertex_count = first_vertex + 1;
  renderer->vertices[(first_vertex + 1) & -65537].x = (ClipVertex *)x_second;
  renderer->vertices[renderer->vertex_count].y = y_second;
  renderer->vertices[renderer->vertex_count].z = z_second;
  renderer->vertices[renderer->vertex_count].w = 0x10000;
  renderer->vertices[renderer->vertex_count].colour = colour_second;
  renderer->vertices[renderer->vertex_count].u = u_second;
  renderer->vertices[renderer->vertex_count].v = v_second;
  second_index = renderer->index_count;
  renderer->index_count = second_index + 1;
  *(signed char *)((int)renderer->indices + second_index) = AT(signed char, renderer, 224);
  second_vertex = *(short *)&renderer->vertex_count;
  *(short *)&renderer->vertex_count = second_vertex + 1;
  renderer->vertices[(second_vertex + 1) & -65537].x = (ClipVertex *)x_third;
  renderer->vertices[renderer->vertex_count].y = y_third;
  renderer->vertices[renderer->vertex_count].z = z_third;
  renderer->vertices[renderer->vertex_count].w = 0x10000;
  renderer->vertices[renderer->vertex_count].colour = colour_third;
  renderer->vertices[renderer->vertex_count].u = u_third;
  renderer->vertices[renderer->vertex_count].v = v_third;
  third_index = renderer->index_count;
  renderer->index_count = third_index + 1;
  *(signed char *)((int)renderer->indices + third_index) = AT(signed char, renderer, 224);
  *(short *)&renderer->vertex_count = renderer->vertex_count + 1;
  triangle_flags = renderer->triangle_flags;
  triangle_flags[(*(unsigned short *)&renderer->index_count - 1) / 3] = 0;
  return triangle_flags;
}

int *SoftwareRenderer_AddTriangleShortIndexed(Renderer *renderer, int x_first, int y_first, int z_first, int w_first,
                                              int colour_first, int u_first, int v_first, int extra_a_first,
                                              int extra_b_first, int extra_c_first, int extra_d_first,
                                              int extra_e_first, int x_second, int y_second, int z_second, int w_second,
                                              int colour_second, int u_second, int v_second, int extra_a_second,
                                              int extra_b_second, int extra_c_second, int extra_d_second,
                                              int extra_e_second, int x_third, int y_third, int z_third, int w_third,
                                              int colour_third, int u_third, int v_third) {
  unsigned short first_index;
  unsigned short first_vertex;
  unsigned short second_index;
  unsigned short second_vertex;
  unsigned short third_index;
  int *triangle_flags;

  if (renderer->vertex_count >= (unsigned int)(renderer->vertex_capacity - 3)) {
    return (int *)((int)renderer + 60);
  }
  if (*(unsigned short *)&renderer->index_count >= (unsigned int)(renderer->index_capacity - 3)) {
    return (int *)((int)renderer + 60);
  }
  renderer->vertices[renderer->vertex_count].x = (ClipVertex *)x_first;
  renderer->vertices[renderer->vertex_count].y = y_first;
  renderer->vertices[renderer->vertex_count].z = z_first;
  renderer->vertices[renderer->vertex_count].w = 0x10000;
  renderer->vertices[renderer->vertex_count].colour = colour_first;
  renderer->vertices[renderer->vertex_count].u = u_first;
  renderer->vertices[renderer->vertex_count].v = v_first;
  first_index = renderer->index_count;
  renderer->index_count = first_index + 1;
  *(short *)((int)renderer->indices + first_index * 2) = *(short *)&renderer->vertex_count;
  first_vertex = *(short *)&renderer->vertex_count;
  *(short *)&renderer->vertex_count = first_vertex + 1;
  renderer->vertices[(first_vertex + 1) & -65537].x = (ClipVertex *)x_second;
  renderer->vertices[renderer->vertex_count].y = y_second;
  renderer->vertices[renderer->vertex_count].z = z_second;
  renderer->vertices[renderer->vertex_count].w = 0x10000;
  renderer->vertices[renderer->vertex_count].colour = colour_second;
  renderer->vertices[renderer->vertex_count].u = u_second;
  renderer->vertices[renderer->vertex_count].v = v_second;
  second_index = renderer->index_count;
  renderer->index_count = second_index + 1;
  *(short *)((int)renderer->indices + second_index * 2) = *(short *)&renderer->vertex_count;
  second_vertex = *(short *)&renderer->vertex_count;
  *(short *)&renderer->vertex_count = second_vertex + 1;
  renderer->vertices[(second_vertex + 1) & -65537].x = (ClipVertex *)x_third;
  renderer->vertices[renderer->vertex_count].y = y_third;
  renderer->vertices[renderer->vertex_count].z = z_third;
  renderer->vertices[renderer->vertex_count].w = 0x10000;
  renderer->vertices[renderer->vertex_count].colour = colour_third;
  renderer->vertices[renderer->vertex_count].u = u_third;
  renderer->vertices[renderer->vertex_count].v = v_third;
  third_index = renderer->index_count;
  renderer->index_count = third_index + 1;
  *(short *)((int)renderer->indices + third_index * 2) = *(short *)&renderer->vertex_count;
  *(short *)&renderer->vertex_count = renderer->vertex_count + 1;
  triangle_flags = renderer->triangle_flags;
  triangle_flags[(*(unsigned short *)&renderer->index_count - 1) / 3] = 0;
  return triangle_flags;
}

// Cuts off the parts of triangles that reach past the near limit.
void SoftwareRenderer_ClipDepthByteIndexed(Renderer *renderer, int mode) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    CutPoint cut_point;
    PlanePoint plane_point;
    int plane_normal[6];
  } together;
  auto &cut_point = together.cut_point;
  auto &plane_point = together.plane_point;
  auto &plane_normal = together.plane_normal;
#else
  int plane_normal[6];
  PlanePoint plane_point;
  CutPoint cut_point;
#endif
  ClippedPoints *clipped_points;
  int index;
  Indices *corners;
  unsigned char vertex_index;
  Indices *corners_again;
  Indices *indices;
  ClipPoint *vertices;
  int triangle_start;
  int depth;
  int near_depth;
  Indices *corner_entry;
  unsigned char first_vertex;
  Indices *corner_recheck;
  Indices *outside_corner;
  int first_result;
  Indices *second_edge;
  int second_result;
  int point_count;
  int outside_edges;
  int is_clipped;
  int last_point;
  int i;
  NextPoint *next_point;
  FirstCorner *first_corner;

  clipped_points = (ClippedPoints *)operator new[](192);
  cut_point.unknown_30 = *(unsigned short *)&renderer->index_count;
  switch (mode) {
  case 32:
    if (cut_point.unknown_30 <= 0) {
      break;
    }
    index = 0;
    do {
      if (renderer->vertices[*(unsigned char *)((int)renderer->indices + index)].z >= renderer->far_depth) {
        corners = (Indices *)((int)renderer->indices + index);
        if (renderer->vertices[corners->unknown_1].z >= renderer->far_depth &&
            renderer->vertices[corners->unknown_2].z >= renderer->far_depth &&
            renderer->triangle_flags[index / 3] == 0) {
          goto next_far_triangle;
        }
      }
      renderer->triangle_flags[index / 3] = 1;
      vertex_index = *(signed char *)((int)renderer->indices + index);
      if (renderer->vertices[vertex_index].z >= renderer->far_depth) {
        corners_again = (Indices *)((int)renderer->indices + index);
        if (renderer->vertices[corners_again->unknown_1].z >= renderer->far_depth &&
            renderer->vertices[corners_again->unknown_2].z >= renderer->far_depth) {
          goto next_far_triangle;
        }
      }
      renderer->vertex_flags[vertex_index] = 1;
      renderer->vertex_flags[*(unsigned char *)((int)renderer->indices + index + 1)] = 1;
      renderer->vertex_flags[*(unsigned char *)((int)renderer->indices + index + 2)] = 1;
    next_far_triangle:;
      index += 3;
    } while (index < cut_point.unknown_30);
    break;
  case 16:
    if (cut_point.unknown_30 <= 0) {
      break;
    }
    plane_normal[4] = (int)&clipped_points[4];
    plane_normal[5] = (int)&clipped_points[1];
    triangle_start = 0;
    do {
      indices = renderer->indices;
      vertices = renderer->vertices;
      depth = vertices[*(unsigned char *)((int)indices + triangle_start)].z;
      near_depth = renderer->near_depth;
      if (depth > near_depth) {
        corner_entry = (Indices *)((int)indices + triangle_start);
        if (vertices[corner_entry->unknown_1].z > near_depth && vertices[corner_entry->unknown_2].z > near_depth) {
        reject_vertices:;
          renderer->triangle_flags[triangle_start / 3] = 1;
          first_vertex = *(signed char *)((int)renderer->indices + triangle_start);
          if (renderer->vertices[first_vertex].z > renderer->near_depth) {
            corner_recheck = (Indices *)((int)renderer->indices + triangle_start);
            if (renderer->vertices[corner_recheck->unknown_1].z > renderer->near_depth &&
                renderer->vertices[corner_recheck->unknown_2].z > renderer->near_depth) {
              renderer->vertex_flags[first_vertex] = 1;
              renderer->vertex_flags[*(unsigned char *)((int)renderer->indices + triangle_start + 1)] = 1;
              renderer->vertex_flags[*(unsigned char *)((int)renderer->indices + triangle_start + 2)] = 1;
            }
          }
          goto next_triangle;
        }
      }
      if (renderer->triangle_flags[triangle_start / 3] != 0) {
        goto reject_vertices;
      }
      if (depth <= near_depth) {
        outside_corner = (Indices *)((int)indices + triangle_start);
        if (vertices[outside_corner->unknown_1].z <= near_depth &&
            vertices[outside_corner->unknown_2].z <= near_depth) {
          goto next_triangle;
        }
      }
      plane_normal[1] = 0;
      plane_normal[2] = -65536;
      plane_normal[3] = 0x10000;
      *plane_normal = 0;
      plane_point.unknown_0 = 0;
      plane_point.right_y = 0;
      plane_point.left_z = renderer->near_depth;
      plane_point.unknown_c = 0x10000;
      MEMSET(&cut_point, 0, 48);
      first_result = SoftwareRenderer_ClipEdge(
          renderer, &renderer->vertices[*(unsigned char *)((int)renderer->indices + triangle_start)],
          &renderer->vertices[*(unsigned char *)((int)renderer->indices + triangle_start + 1)],
          (LeftSpanEdge *)plane_normal, &plane_point, &cut_point);
      switch ((unsigned int)first_result) {
      case 4:
        outside_edges = 0;
        MEMMOVE(clipped_points, &cut_point, 48);
        MEMMOVE(plane_normal[4], &renderer->vertices[*(unsigned char *)((int)renderer->indices + triangle_start + 1)],
                48);
        renderer->vertex_flags[*(unsigned char *)((int)renderer->indices + triangle_start)] = 1;
        point_count = 2;
        is_clipped = 1;
        break;
      case 0:
        outside_edges = 0;
        is_clipped = 0;
        MEMMOVE(clipped_points, &renderer->vertices[*(unsigned char *)((int)renderer->indices + triangle_start)], 48);
        MEMMOVE(plane_normal[4], &renderer->vertices[*(unsigned char *)((int)renderer->indices + triangle_start + 1)],
                48);
        point_count = 2;
        break;
      case 1:
        renderer->vertex_flags[*(unsigned char *)((int)renderer->indices + triangle_start)] = 1;
        renderer->vertex_flags[*(unsigned char *)((int)renderer->indices + triangle_start + 1)] = 1;
        point_count = 0;
        outside_edges = 1;
        is_clipped = 0;
        break;
      case 2:
        outside_edges = 0;
        MEMMOVE(clipped_points, &renderer->vertices[*(unsigned char *)((int)renderer->indices + triangle_start)], 48);
        MEMMOVE(plane_normal[4], &cut_point, 48);
        renderer->vertex_flags[*(unsigned char *)((int)renderer->indices + triangle_start + 1)] = 1;
        point_count = 2;
        is_clipped = 1;
        break;
      default:
        point_count = 0;
        outside_edges = 0;
        is_clipped = 0;
        break;
      }
      second_edge = (Indices *)((int)renderer->indices + triangle_start);
      second_result = SoftwareRenderer_ClipEdge(renderer, &renderer->vertices[second_edge->unknown_1],
                                                &renderer->vertices[second_edge->unknown_2],
                                                (LeftSpanEdge *)plane_normal, &plane_point, &cut_point);
      switch ((unsigned int)second_result) {
      case 4:
        MEMMOVE((int)clipped_points + point_count * 48, &cut_point, 48);
        MEMMOVE((int)clipped_points + (point_count + 1) * 48,
                &renderer->vertices[*(unsigned char *)((int)renderer->indices + triangle_start + 2)], 48);
        point_count += 2;
        renderer->vertex_flags[*(unsigned char *)((int)renderer->indices + triangle_start + 1)] = 1;
        is_clipped = 1;
        break;
      case 0:
        MEMMOVE((int)clipped_points + point_count * 48,
                &renderer->vertices[*(unsigned char *)((int)renderer->indices + triangle_start + 2)], 48);
        point_count++;
        break;
      case 1:
        outside_edges |= 2;
        renderer->vertex_flags[*(unsigned char *)((int)renderer->indices + triangle_start + 1)] = 1;
        renderer->vertex_flags[*(unsigned char *)((int)renderer->indices + triangle_start + 2)] = 1;
        break;
      case 2:
        MEMMOVE((int)clipped_points + point_count * 48, &cut_point, 48);
        point_count++;
        renderer->vertex_flags[*(unsigned char *)((int)renderer->indices + triangle_start + 2)] = 1;
        is_clipped = 1;
        break;
      }
      switch (SoftwareRenderer_ClipEdge(
          renderer, &renderer->vertices[*(unsigned char *)((int)renderer->indices + triangle_start + 2)],
          &renderer->vertices[*(unsigned char *)((int)renderer->indices + triangle_start)],
          (LeftSpanEdge *)plane_normal, &plane_point, &cut_point)) {
      case 4:
        MEMMOVE((int)clipped_points + point_count * 48, &cut_point, 48);
        point_count++;
        renderer->vertex_flags[*(unsigned char *)((int)renderer->indices + triangle_start + 2)] = 1;
        is_clipped = 1;
        break;
      case 1:
        outside_edges |= 4;
        renderer->vertex_flags[*(unsigned char *)((int)renderer->indices + triangle_start)] = 1;
        renderer->vertex_flags[*(unsigned char *)((int)renderer->indices + triangle_start + 2)] = 1;
        break;
      case 2:
        MEMMOVE((int)clipped_points + point_count * 48, &cut_point, 48);
        point_count++;
        renderer->vertex_flags[*(unsigned char *)((int)renderer->indices + triangle_start)] = 1;
        is_clipped = 1;
        break;
      }
      if ((~outside_edges & 7) == 0) {
        renderer->triangle_flags[triangle_start / 3] = 1;
      }
      if (is_clipped != 0) {
        last_point = point_count - 1;
        renderer->triangle_flags[triangle_start / 3] = 1;
        for (i = 1; i < last_point; i++) {
          next_point = (NextPoint *)((int)clipped_points + i * 48);
          first_corner = (FirstCorner *)plane_normal[5];
          SoftwareRenderer_AddTriangleByteIndexed(
              renderer, clipped_points->unknown_0, clipped_points->unknown_4, clipped_points->unknown_8,
              first_corner->unknown_0, first_corner->unknown_4, first_corner->unknown_8, first_corner->unknown_c,
              first_corner->unknown_10, first_corner->unknown_14, first_corner->unknown_18, first_corner->unknown_1c,
              first_corner->unknown_20, next_point->unknown_0, next_point->unknown_4, next_point->unknown_8,
              next_point->unknown_c, next_point->unknown_10, next_point->unknown_14, next_point->unknown_18,
              next_point->unknown_1c, next_point->unknown_20, next_point->unknown_24, next_point->unknown_28,
              next_point->unknown_2c, next_point->unknown_30, next_point->unknown_34, next_point->unknown_38,
              next_point->unknown_3c, next_point->unknown_40, next_point->unknown_44, next_point->unknown_48);
        }
      }
    next_triangle:;
      triangle_start += 3;
    } while (triangle_start < cut_point.unknown_30);
    break;
  }
  operator delete[]((void *)(int)clipped_points);
}

void SoftwareRenderer_ClipDepthShortIndexed(Renderer *renderer, int mode) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    CutPoint cut_point;
    ClippedPoints clipped_points;
    FirstCorner first_corner;
    Work2 work;
    PlanePoint plane_point;
    int plane_normal[7];
  } together;
  auto &cut_point = together.cut_point;
  auto &clipped_points = together.clipped_points;
  auto &first_corner = together.first_corner;
  auto &work = together.work;
  auto &plane_point = together.plane_point;
  auto &plane_normal = together.plane_normal;
#else
  int plane_normal[7];
  PlanePoint plane_point;
  Work2 work;
  FirstCorner first_corner;
  ClippedPoints clipped_points;
  CutPoint cut_point;
#endif
  int *triangle_flags;
  int index;
  Indices *corners;
  Indices *corners_again;
  Indices *marked_corners;
  ClipPoint *vertices;
  int triangle_start;
  Indices *indices;
  int depth;
  int near_depth;
  int *next_flag;
  DepthLimits *depth_limits;
  int first_result;
  int second_result;
  int point_count;
  int outside_edges;
  int is_clipped;
  int last_point;
  int i;
  NextPoint *next_point;
  FirstCorner *first_vertex_copy;

  work.indices = renderer->indices;
  triangle_flags = renderer->triangle_flags;
  cut_point.unknown_30 = *(unsigned short *)&renderer->index_count;
  MEMSET(&cut_point, 0, 48);
  if (mode <= 8) {
    return;
  }
  plane_normal[6] = (int)renderer + 12288;
  switch (mode) {
  default:
    return;
  case 32:
    if (cut_point.unknown_30 <= 0) {
      return;
    }
    index = 0;
    do {
      if (renderer->vertices[*(unsigned char *)((int)renderer->indices + index)].z < AT(int, plane_normal[6], 3844)) {
        corners = (Indices *)((int)renderer->indices + index);
        if (renderer->vertices[corners->unknown_1].z < AT(int, plane_normal[6], 3844) &&
            renderer->vertices[corners->unknown_2].z < AT(int, plane_normal[6], 3844) && *triangle_flags == 0) {
          *triangle_flags = 1;
          if (renderer->vertices[*(unsigned char *)((int)renderer->indices + index)].z <
              AT(int, plane_normal[6], 3844)) {
            corners_again = (Indices *)((int)renderer->indices + index);
            if (renderer->vertices[corners_again->unknown_1].z < AT(int, plane_normal[6], 3844) &&
                renderer->vertices[corners_again->unknown_2].z < AT(int, plane_normal[6], 3844)) {
              marked_corners = (Indices *)((int)work.indices + index * 2);
              renderer->vertex_flags[*(unsigned short *)marked_corners] = 1;
              renderer->vertex_flags[AT(unsigned short, marked_corners, 2)] = 1;
              renderer->vertex_flags[marked_corners->unknown_4] = 1;
            }
          }
          triangle_flags = &triangle_flags[1];
        }
      }
      index += 3;
    } while (index < cut_point.unknown_30);
    return;
  case 16:
    if (cut_point.unknown_30 <= 0) {
      return;
    }
    plane_normal[5] = (int)&first_corner;
    plane_normal[4] = (int)&work;
    triangle_start = 0;
    do {
      vertices = renderer->vertices;
      indices = (Indices *)((int)work.indices + triangle_start * 2);
      depth = vertices[*(unsigned short *)indices].z;
      near_depth = AT(int, plane_normal[6], 3840);
      if (depth <= near_depth || vertices[AT(unsigned short, indices, 2)].z <= near_depth ||
          vertices[indices->unknown_4].z <= near_depth) {
        if (*triangle_flags != 0) {
          next_flag = &triangle_flags[1];
          *triangle_flags = 1;
          triangle_flags = next_flag;
        } else {
          if (depth > near_depth || vertices[AT(unsigned short, indices, 2)].z > near_depth ||
              vertices[indices->unknown_4].z > near_depth) {
            *plane_normal = 0;
            plane_normal[1] = 0;
            plane_normal[2] = -65536;
            plane_point.unknown_0 = 0;
            plane_point.right_y = 0;
            depth_limits = (DepthLimits *)plane_normal[6];
            plane_normal[3] = 0x10000;
            plane_point.left_z = depth_limits->unknown_f00;
            plane_point.unknown_c = 0x10000;
            first_result = SoftwareRenderer_ClipEdge(renderer, &renderer->vertices[*(unsigned short *)indices],
                                                     &renderer->vertices[AT(unsigned short, indices, 2)],
                                                     (LeftSpanEdge *)plane_normal, &plane_point, &cut_point);
            switch ((unsigned int)first_result) {
            case 4:
              outside_edges = 0;
              MEMMOVE(&clipped_points, &cut_point, 48);
              MEMMOVE(plane_normal[4], &renderer->vertices[AT(unsigned short, indices, 2)], 48);
              renderer->vertex_flags[*(unsigned short *)indices] = 1;
              point_count = 2;
              is_clipped = 1;
              break;
            case 0:
              outside_edges = 0;
              is_clipped = 0;
              MEMMOVE(&clipped_points, &renderer->vertices[*(unsigned short *)indices], 48);
              MEMMOVE(plane_normal[4], &renderer->vertices[AT(unsigned short, indices, 2)], 48);
              point_count = 2;
              break;
            case 1:
              renderer->vertex_flags[*(unsigned short *)indices] = 1;
              renderer->vertex_flags[AT(unsigned short, indices, 2)] = 1;
              point_count = 0;
              outside_edges = 1;
              is_clipped = 0;
              break;
            case 2:
              outside_edges = 0;
              MEMMOVE(&clipped_points, &renderer->vertices[*(unsigned short *)indices], 48);
              MEMMOVE(plane_normal[4], &cut_point, 48);
              renderer->vertex_flags[AT(unsigned short, indices, 2)] = 1;
              point_count = 2;
              is_clipped = 1;
              break;
            default:
              point_count = 0;
              outside_edges = 0;
              is_clipped = 0;
              break;
            }
            second_result = SoftwareRenderer_ClipEdge(renderer, &renderer->vertices[AT(unsigned short, indices, 2)],
                                                      &renderer->vertices[indices->unknown_4],
                                                      (LeftSpanEdge *)plane_normal, &plane_point, &cut_point);
            switch ((unsigned int)second_result) {
            case 4:
              MEMMOVE((int)&clipped_points + point_count * 48, &cut_point, 48);
              MEMMOVE((int)&clipped_points + (point_count + 1) * 48, &renderer->vertices[indices->unknown_4], 48);
              point_count += 2;
              renderer->vertex_flags[AT(unsigned short, indices, 2)] = 1;
              is_clipped = 1;
              break;
            case 0:
              MEMMOVE((int)&clipped_points + point_count * 48, &renderer->vertices[indices->unknown_4], 48);
              point_count++;
              break;
            case 1:
              outside_edges |= 2;
              renderer->vertex_flags[AT(unsigned short, indices, 2)] = 1;
              renderer->vertex_flags[indices->unknown_4] = 1;
              break;
            case 2:
              MEMMOVE((int)&clipped_points + point_count * 48, &cut_point, 48);
              point_count++;
              renderer->vertex_flags[indices->unknown_4] = 1;
              is_clipped = 1;
              break;
            }
            switch (SoftwareRenderer_ClipEdge(renderer, &renderer->vertices[indices->unknown_4],
                                              &renderer->vertices[*(unsigned short *)indices],
                                              (LeftSpanEdge *)plane_normal, &plane_point, &cut_point)) {
            case 4:
              MEMMOVE((int)&clipped_points + point_count * 48, &cut_point, 48);
              point_count++;
              renderer->vertex_flags[indices->unknown_4] = 1;
              is_clipped = 1;
              break;
            case 1:
              outside_edges |= 4;
              renderer->vertex_flags[*(unsigned short *)indices] = 1;
              renderer->vertex_flags[indices->unknown_4] = 1;
              break;
            case 2:
              MEMMOVE((int)&clipped_points + point_count * 48, &cut_point, 48);
              point_count++;
              renderer->vertex_flags[*(unsigned short *)indices] = 1;
              is_clipped = 1;
              break;
            }
            if ((~outside_edges & 7) == 0) {
              *triangle_flags = 1;
            }
            if (is_clipped != 0) {
              last_point = point_count - 1;
              *triangle_flags = 1;
              for (i = 1; i < last_point; i++) {
                next_point = (NextPoint *)((int)&clipped_points + i * 48);
                first_vertex_copy = (FirstCorner *)plane_normal[5];
                SoftwareRenderer_AddTriangleShortIndexed(
                    renderer, clipped_points.unknown_0, clipped_points.unknown_4, clipped_points.unknown_8,
                    first_vertex_copy->unknown_0, first_vertex_copy->unknown_4, first_vertex_copy->unknown_8,
                    first_vertex_copy->unknown_c, first_vertex_copy->unknown_10, first_vertex_copy->unknown_14,
                    first_vertex_copy->unknown_18, first_vertex_copy->unknown_1c, first_vertex_copy->unknown_20,
                    next_point->unknown_0, next_point->unknown_4, next_point->unknown_8, next_point->unknown_c,
                    next_point->unknown_10, next_point->unknown_14, next_point->unknown_18, next_point->unknown_1c,
                    next_point->unknown_20, next_point->unknown_24, next_point->unknown_28, next_point->unknown_2c,
                    next_point->unknown_30, next_point->unknown_34, next_point->unknown_38, next_point->unknown_3c,
                    next_point->unknown_40, next_point->unknown_44, next_point->unknown_48);
              }
            }
          }
          triangle_flags = &triangle_flags[1];
        }
      } else {
        if (*triangle_flags == 0) {
          renderer->vertex_flags[*(unsigned short *)indices] = 1;
          renderer->vertex_flags[AT(unsigned short, indices, 2)] = 1;
          renderer->vertex_flags[indices->unknown_4] = 1;
        }
        next_flag = &triangle_flags[1];
        *triangle_flags = 1;
        triangle_flags = next_flag;
      }
      triangle_start += 3;
    } while (triangle_start < cut_point.unknown_30);
    return;
  }
}

// Works out where a triangle edge crosses the cutting plane and what colour it is there.
int SoftwareRenderer_ClipEdge(Renderer *renderer, ClipPoint *from, ClipPoint *to, LeftSpanEdge *plane_normal,
                              PlanePoint *plane_point, CutPoint *cut_point) {
  PlanePoint from_copy;
  PlanePoint to_copy;
  FirstPoint offset;
  FirstPoint edge;
  int from_side;
  int to_side;
  int from_distance;
  long long fraction;
  int fraction_high;
  unsigned int fraction_half;
  int dx;
  int dx_high;
  unsigned int dx_half;
  long long x_product;
  unsigned int fraction_half_y;
  int dy;
  int dy_high;
  unsigned int dy_half;
  long long y_product;
  int alpha;
  unsigned int from_shifted;
  int alpha_red;
  unsigned int from_shifted_green;
  int alpha_red_green;
  int from_blue;
  int to_distance;
  long long back_fraction;
  int back_fraction_high;
  unsigned int back_fraction_half;
  int back_dx;
  int back_dx_high;
  unsigned int back_dx_half;
  long long back_x_product;
  unsigned int back_fraction_half_y;
  int back_dy;
  int back_dy_high;
  unsigned int back_dy_half;
  long long back_y_product;
  int back_alpha;
  unsigned int back_shifted;
  int back_alpha_red;
  unsigned int back_shifted_green;
  int back_alpha_red_green;
  int back_blue;

  from_copy.unknown_0 = (int)from->x;
  from_copy.right_y = from->y;
  from_copy.left_z = from->z;
  from_copy.unknown_c = from->w;
  to_copy.unknown_0 = (int)to->x;
  to_copy.right_y = to->y;
  to_copy.left_z = to->z;
  to_copy.unknown_c = to->w;
  Vec4_Subtract(&offset, plane_point, &from_copy);
  from_side = Vec4_Dot(plane_normal, &offset);
  Vec4_Subtract(&offset, plane_point, &to_copy);
  to_side = Vec4_Dot(plane_normal, &offset);
  if (from_side <= 0) {
    if (to_side <= 0) {
      return 0;
    }
    Vec4_Subtract(&offset, &from_copy, plane_point);
    from_distance = Vec4_Dot(plane_normal, &offset);
    Vec4_Subtract(&edge, &from_copy, &to_copy);
    fraction = (long long)from_distance * 65536LL / (long long)Vec4_Dot(plane_normal, &edge);
    fraction_high = (int)fraction >> 31;
    fraction_half = (unsigned int)fraction >> 1 | (fraction_high << 31);
    offset.unset_w = fraction_high >> 1;
    dx = to_copy.unknown_0 - from_copy.unknown_0;
    dx_high = dx >> 31;
    dx_half = (unsigned int)dx >> 1 | (dx_high << 31);
    x_product = (unsigned long long)dx_half * (unsigned long long)fraction_half;
    cut_point->unknown_0 =
        ((dx_half * offset.unset_w + ((dx_high >> 1) * fraction_half + (int)(x_product >> 32))) << 18 |
         (unsigned int)x_product >> 14) +
        from_copy.unknown_0;
    fraction_half_y = (unsigned int)fraction >> 1 | (fraction_high << 31);
    dy = to_copy.right_y - from_copy.right_y;
    dy_high = dy >> 31;
    dy_half = (unsigned int)dy >> 1 | (dy_high << 31);
    y_product = (unsigned long long)dy_half * (unsigned long long)fraction_half_y;
    cut_point->unknown_4 =
        ((dy_half * (fraction_high >> 1) + ((dy_high >> 1) * fraction_half_y + (int)(y_product >> 32))) << 18 |
         (unsigned int)y_product >> 14) +
        from_copy.right_y;
    cut_point->unknown_8 = plane_point->left_z;
    cut_point->unknown_14 = from->u + ((to->u - from->u) * (int)fraction >> 16);
    cut_point->unknown_18 = from->v + ((to->v - from->v) * (int)fraction >> 16);
    alpha = (((*(unsigned int *)&to->colour >> 24) - (*(unsigned int *)&from->colour >> 24)) * (int)fraction >> 16) +
                (*(unsigned int *)&from->colour >> 24)
            << 24;
    cut_point->alpha = alpha;
    from_shifted = from->colour * 256;
    alpha_red =
        alpha |
        ((((unsigned int)(to->colour * 256) >> 24) - (from_shifted >> 24)) * (int)fraction >> 16) + (from_shifted >> 24)
            << 16;
    cut_point->alpha = alpha_red;
    from_shifted_green = from->colour * 0x10000;
    alpha_red_green =
        alpha_red | ((((unsigned int)(to->colour * 0x10000) >> 24) - (from_shifted_green >> 24)) * (int)fraction >>
                     16) + (from_shifted_green >> 24)
                        << 8;
    cut_point->alpha = alpha_red_green;
    from_blue = from->colour & 255;
    cut_point->alpha =
        (from_blue + ((unsigned int)(((to->colour & 255) - from_blue) * (int)fraction) >> 16)) | alpha_red_green;
    return 2;
  }
  if (to_side > 0) {
    return 1;
  }
  Vec4_Subtract(&offset, &to_copy, plane_point);
  to_distance = Vec4_Dot(plane_normal, &offset);
  Vec4_Subtract(&edge, &to_copy, &from_copy);
  back_fraction = (long long)to_distance * 65536LL / (long long)Vec4_Dot(plane_normal, &edge);
  back_fraction_high = (int)back_fraction >> 31;
  back_fraction_half = (unsigned int)back_fraction >> 1 | (back_fraction_high << 31);
  offset.unset_w = back_fraction_high >> 1;
  back_dx = from_copy.unknown_0 - to_copy.unknown_0;
  back_dx_high = back_dx >> 31;
  back_dx_half = (unsigned int)back_dx >> 1 | (back_dx_high << 31);
  back_x_product = (unsigned long long)back_dx_half * (unsigned long long)back_fraction_half;
  cut_point->unknown_0 =
      ((back_dx_half * offset.unset_w + ((back_dx_high >> 1) * back_fraction_half + (int)(back_x_product >> 32)))
           << 18 |
       (unsigned int)back_x_product >> 14) +
      to_copy.unknown_0;
  back_fraction_half_y = (unsigned int)back_fraction >> 1 | (back_fraction_high << 31);
  back_dy = from_copy.right_y - to_copy.right_y;
  back_dy_high = back_dy >> 31;
  back_dy_half = (unsigned int)back_dy >> 1 | (back_dy_high << 31);
  back_y_product = (unsigned long long)back_dy_half * (unsigned long long)back_fraction_half_y;
  cut_point->unknown_4 = ((back_dy_half * (back_fraction_high >> 1) +
                           ((back_dy_high >> 1) * back_fraction_half_y + (int)(back_y_product >> 32)))
                              << 18 |
                          (unsigned int)back_y_product >> 14) +
                         to_copy.right_y;
  cut_point->unknown_8 = plane_point->left_z;
  cut_point->unknown_14 = to->u + ((from->u - to->u) * (int)back_fraction >> 16);
  cut_point->unknown_18 = to->v + ((from->v - to->v) * (int)back_fraction >> 16);
  back_alpha =
      (((*(unsigned int *)&from->colour >> 24) - (*(unsigned int *)&to->colour >> 24)) * (int)back_fraction >> 16) +
          (*(unsigned int *)&to->colour >> 24)
      << 24;
  cut_point->alpha = back_alpha;
  back_shifted = to->colour * 256;
  back_alpha_red =
      back_alpha | ((((unsigned int)(from->colour * 256) >> 24) - (back_shifted >> 24)) * (int)back_fraction >> 16) +
                           (back_shifted >> 24)
                       << 16;
  cut_point->alpha = back_alpha_red;
  back_shifted_green = to->colour * 0x10000;
  back_alpha_red_green =
      back_alpha_red |
      ((((unsigned int)(from->colour * 0x10000) >> 24) - (back_shifted_green >> 24)) * (int)back_fraction >> 16) +
              (back_shifted_green >> 24)
          << 8;
  cut_point->alpha = back_alpha_red_green;
  back_blue = to->colour & 255;
  cut_point->alpha = (back_blue + ((unsigned int)(((from->colour & 255) - back_blue) * (int)back_fraction) >> 16)) |
                     back_alpha_red_green;
  return 4;
}

void SoftwareRenderer_DrawColoredSpans(TriangleGradients *gradients, LeftEdge *left_edge, RightEdge *right_edge,
                                       Texture9 *texture, unsigned short *pixels, int renderer, int depth_buffer,
                                       Bitmap4 *bitmap) {
  int pitch;
  short *texels;
  unsigned char *alphas;
  int x_step;
  int x;
  int row;
  int width;
  int right_x_step;
  int u_step;
  int v_step;
  int red_step;
  int green_step;
  int blue_step;
  int u_edge_step;
  int v_edge_step;
  int red_edge_step;
  int green_edge_step;
  int blue_edge_step;
  int edge_u;
  int edge_v;
  int edge_red;
  int edge_green;
  int edge_blue;
  int u_shift;
  int lines_left;
  int v_shift;
  int u_mask;
  int v_mask;
  unsigned short *pixel;
  int next_width;
  int pixel_count;
  int v;
  int u;
  int texel_index;
  int red;
  int green;
  int blue;
  unsigned short texel;
  int shaded_green;
  int shaded_red;
  unsigned int inverse_alpha;
  int coarse_inverse_alpha;
  int shaded_blue;

  pitch = bitmap->pitch;
  texels = texture->texels;
  alphas = texture->alphas;
  x_step = left_edge->left_x_step;
  x = left_edge->left_x;
  row = left_edge->unknown_8 * pitch;
  width = right_edge->unknown_0 - x;
  right_x_step = right_edge->right_x_step;
  u_step = gradients->u_step;
  v_step = gradients->v_step;
  red_step = gradients->red_step;
  green_step = gradients->green_step;
  blue_step = gradients->blue_step;
  u_edge_step = left_edge->left_u_step;
  v_edge_step = left_edge->left_v_step;
  red_edge_step = left_edge->left_red_step;
  green_edge_step = left_edge->left_green_step;
  blue_edge_step = left_edge->left_blue_step;
  edge_u = left_edge->left_u;
  edge_v = left_edge->left_v;
  edge_red = left_edge->left_red;
  edge_green = left_edge->left_green;
  edge_blue = left_edge->left_blue;
  u_shift = texture->u_shift;
  lines_left = left_edge->unknown_c - 1;
  v_shift = texture->v_shift;
  u_mask = texture->u_mask;
  v_mask = texture->v_mask;
  if (lines_left == -1) {
    return;
  }
  do {
    pixel = &pixels[row + (x >> 16)];
    next_width = width + (right_x_step - x_step);
    pixel_count = ((width + 65535) >> 16) - 1;
    v = edge_v;
    u = edge_u;
    red = edge_red;
    green = edge_green;
    blue = edge_blue;
    while (pixel_count != -1) {
      pixel_count--;
      texel_index = (u_mask & (v >> u_shift)) + ((u >> 16 >> v_shift) & v_mask);
      texel = texels[texel_index];
      shaded_green = ((unsigned int)((green + 32767) << 8) >> 26) * ((unsigned int)(texel * 0x200000) >> 26) >> 6;
      shaded_red = ((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5;
      inverse_alpha = 255 - alphas[texel_index];
      coarse_inverse_alpha = inverse_alpha >> 3;
      shaded_blue = ((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5;
      *(short *)pixel =
          (short)(((unsigned int)*pixel >> 11) * coarse_inverse_alpha + (shaded_red * 32 - shaded_red) >> 5 << 11) |
          (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                      (shaded_green * 64 - shaded_green) >>
                  6 << 5) |
          (short)((unsigned int)((*pixel & 31) * coarse_inverse_alpha + (shaded_blue * 32 - shaded_blue)) >> 5);
      u += u_step;
      v += v_step;
      red += red_step;
      green += green_step;
      blue += blue_step;
      pixel = &pixel[1];
    }
    x += x_step;
    row += pitch;
    edge_u += u_edge_step;
    edge_v += v_edge_step;
    edge_red += red_edge_step;
    edge_green += green_edge_step;
    edge_blue += blue_edge_step;
    lines_left--;
    width = next_width;
  } while (lines_left != -1);
}

// Draws a list of triangles from vertex indices.
void SoftwareRenderer_DrawElements(Renderer2 *renderer, int *bitmap) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int piece[12];
    PieceSecond piece_second;
    DrawStateData draw_state;
    int triangle[12];
    SecondVertex second_vertex;
    ThirdVertex third_vertex;
    int clipped_count;
    int clip_bounds[24];
    int clipped_vertices[92];
  } together;
  auto &piece = together.piece;
  auto &piece_second = together.piece_second;
  auto &draw_state = together.draw_state;
  auto &triangle = together.triangle;
  auto &second_vertex = together.second_vertex;
  auto &third_vertex = together.third_vertex;
  auto &clipped_count = together.clipped_count;
  auto &clip_bounds = together.clip_bounds;
  auto &clipped_vertices = together.clipped_vertices;
#else
  int clipped_vertices[92];
  int clip_bounds[24];
  int clipped_count;
  ThirdVertex third_vertex;
  SecondVertex second_vertex;
  int triangle[12];
  DrawStateData draw_state;
  PieceSecond piece_second;
  int piece[12];
#endif
  int viewport_width;
  int viewport_top;
  int viewport_height;
  ClipPoint *vertices;
  int *culled_flags;
  int index;
  Indices6 *short_indices;
  ClipPoint *first_source;
  int first_word_1;
  int first_word_2;
  int first_word_3;
  int first_word_5;
  int first_word_6;
  int first_word_7;
  int first_word_9;
  int first_word_10;
  int first_word_11;
  SecondVertex *second_slot;
  ClipPoint *second_source;
  int second_word_1;
  int second_word_2;
  int second_word_3;
  int second_word_5;
  int second_word_6;
  int second_word_7;
  int second_word_9;
  int second_word_10;
  int second_word_11;
  ThirdVertex *third_slot;
  ClipPoint *third_source;
  int third_word_1;
  int third_word_2;
  int third_word_3;
  int third_word_5;
  int third_word_6;
  int third_word_7;
  int third_word_9;
  int third_word_10;
  int third_word_11;
  ClipPoint *byte_source;
  int byte_first_word_1;
  int byte_first_word_2;
  int byte_first_word_3;
  int byte_first_word_4;
  int byte_first_word_5;
  int byte_first_word_7;
  int byte_first_word_8;
  int byte_first_word_9;
  int byte_first_word_10;
  int byte_first_word_11;
  Indices6 *byte_indices;
  SecondVertex *byte_second_slot;
  ClipPoint *byte_second_source;
  int byte_second_word_1;
  int byte_second_word_2;
  int byte_second_word_3;
  int byte_second_word_4;
  int byte_second_word_6;
  int byte_second_word_7;
  int byte_second_word_8;
  int byte_second_word_9;
  int byte_second_word_11;
  ThirdVertex *byte_third_slot;
  ClipPoint *byte_third_source;
  int byte_third_word_1;
  int byte_third_word_2;
  int byte_third_word_3;
  int byte_third_word_4;
  int byte_third_word_5;
  int byte_third_word_7;
  int byte_third_word_8;
  int byte_third_word_9;
  int byte_third_word_10;
  int byte_third_word_11;
  int fan_word_1;
  int fan_word_2;
  int fan_word_3;
  int fan_word_4;
  int fan_word_6;
  int fan_word_7;
  int fan_word_8;
  int fan_word_9;
  int fan_word_11;
  int i;
  ImageSource *fan_triangle;
  PieceSecond *middle_slot;
  int middle_word_1;
  int middle_word_2;
  int middle_word_3;
  int middle_word_5;
  int middle_word_6;
  int middle_word_7;
  int middle_word_9;
  int middle_word_10;
  int middle_word_11;
  DrawStateData *last_slot;
  int last_word_1;
  int last_word_2;
  int last_word_3;
  int last_word_4;
  int last_word_6;
  int last_word_7;
  int last_word_8;
  int last_word_9;
  int last_word_11;
  int *target;
  int *pitch_target;

  viewport_width = renderer->viewport_width;
  viewport_top = renderer->viewport_top;
  viewport_height = renderer->viewport_height;
  clipped_vertices[84] = renderer->viewport_left;
  clipped_vertices[85] = viewport_width;
  clipped_vertices[86] = viewport_top;
  clipped_vertices[87] = viewport_height;
  *clip_bounds = clipped_vertices[84];
  clip_bounds[1] = clipped_vertices[86];
  clip_bounds[12] = clipped_vertices[85] - 1;
  clip_bounds[13] = clipped_vertices[87] - 1;
  draw_state.unknown_44 = renderer->index_count;
  vertices = renderer->vertices;
  draw_state.indices = renderer->indices;
  culled_flags = renderer->culled_triangles;
  draw_state.unknown_3c = renderer->index_type;
  draw_state.unknown_38 = (int)renderer + renderer->current_texture * 60 + 16136;
  target = bitmap;
  draw_state.unknown_34 = VCALL(target, 120)(target);
  pitch_target = bitmap;
  draw_state.unknown_30 = VCALL(pitch_target, 116)(pitch_target);
  if (draw_state.unknown_44 <= 0) {
    return;
  }
  clipped_vertices[91] = (int)&third_vertex;
  clipped_vertices[88] = (int)&piece_second;
  clipped_vertices[89] = (int)&draw_state;
  clipped_vertices[90] = (int)&second_vertex;
  index = 0;
  do {
    if (*culled_flags == 0) {
      switch (draw_state.unknown_3c) {
      case 5123:
        short_indices = (Indices6 *)((int)draw_state.indices + index * 2);
        first_source = &vertices[short_indices->unknown_0];
        first_word_1 = first_source->y;
        first_word_2 = first_source->z;
        first_word_3 = first_source->w;
        *triangle = (int)first_source->x;
        triangle[1] = first_word_1;
        triangle[2] = first_word_2;
        triangle[3] = first_word_3;
        first_word_5 = first_source->u;
        first_word_6 = first_source->v;
        first_word_7 = first_source->first_word;
        triangle[4] = first_source->colour;
        triangle[5] = first_word_5;
        triangle[6] = first_word_6;
        triangle[7] = first_word_7;
        first_word_9 = first_source->first_word_2;
        first_word_10 = first_source->first_word_3;
        first_word_11 = first_source->first_word_4;
        triangle[8] = first_source->byte_first_word;
        triangle[9] = first_word_9;
        triangle[10] = first_word_10;
        triangle[11] = first_word_11;
        second_slot = (SecondVertex *)clipped_vertices[90];
        second_source = &vertices[short_indices->unknown_2];
        second_word_1 = second_source->y;
        second_word_2 = second_source->z;
        second_word_3 = second_source->w;
        second_slot->unknown_0 = (int)second_source->x;
        second_slot->second_word = second_word_1;
        second_slot->second_word_2 = second_word_2;
        second_slot->second_word_3 = second_word_3;
        second_word_5 = second_source->u;
        second_word_6 = second_source->v;
        second_word_7 = second_source->first_word;
        second_slot->byte_second_word = second_source->colour;
        second_slot->second_word_4 = second_word_5;
        second_slot->second_word_5 = second_word_6;
        second_slot->second_word_6 = second_word_7;
        second_word_9 = second_source->first_word_2;
        second_word_10 = second_source->first_word_3;
        second_word_11 = second_source->first_word_4;
        second_slot->byte_second_word_2 = second_source->byte_first_word;
        second_slot->second_word_7 = second_word_9;
        second_slot->second_word_8 = second_word_10;
        second_slot->second_word_9 = second_word_11;
        third_slot = (ThirdVertex *)clipped_vertices[91];
        third_source = &vertices[short_indices->unknown_4];
        third_word_1 = third_source->y;
        third_word_2 = third_source->z;
        third_word_3 = third_source->w;
        third_slot->unknown_0 = (int)third_source->x;
        third_slot->third_word = third_word_1;
        third_slot->third_word_2 = third_word_2;
        third_slot->third_word_3 = third_word_3;
        third_word_5 = third_source->u;
        third_word_6 = third_source->v;
        third_word_7 = third_source->first_word;
        third_slot->byte_third_word = third_source->colour;
        third_slot->third_word_4 = third_word_5;
        third_slot->third_word_5 = third_word_6;
        third_slot->third_word_6 = third_word_7;
        third_word_9 = third_source->first_word_2;
        third_word_10 = third_source->first_word_3;
        third_word_11 = third_source->first_word_4;
        third_slot->byte_third_word_2 = third_source->byte_first_word;
        third_slot->third_word_7 = third_word_9;
        third_slot->third_word_8 = third_word_10;
        third_slot->third_word_9 = third_word_11;
        triangle[5] = *(unsigned char *)((int)renderer->texture_coordinates + short_indices->unknown_0 * 2);
        triangle[6] = *(unsigned char *)((int)renderer->texture_coordinates + short_indices->unknown_0 * 2 + 1);
        second_vertex.second_word_4 =
            *(unsigned char *)((int)renderer->texture_coordinates + short_indices->unknown_2 * 2);
        second_vertex.second_word_5 =
            *(unsigned char *)((int)renderer->texture_coordinates + short_indices->unknown_2 * 2 + 1);
        third_vertex.third_word_4 =
            *(unsigned char *)((int)renderer->texture_coordinates + short_indices->unknown_4 * 2);
        third_vertex.third_word_5 =
            *(unsigned char *)((int)renderer->texture_coordinates + short_indices->unknown_4 * 2 + 1);
      project_vertices:;
        *triangle >>= 16;
        second_vertex.unknown_0 >>= 16;
        third_vertex.unknown_0 >>= 16;
        triangle[1] >>= 16;
        second_vertex.second_word >>= 16;
        third_vertex.third_word >>= 16;
        triangle[2] = (triangle[2] + 0x10000) >> 1;
        second_vertex.second_word_2 = (second_vertex.second_word_2 + 0x10000) >> 1;
        third_vertex.third_word_2 = (third_vertex.third_word_2 + 0x10000) >> 1;
        if (ClipTriangle((Bounds *)clip_bounds, (Triangle *)triangle, (Triangle *)clipped_vertices, &clipped_count) !=
            0) {
          for (i = 0; i < clipped_count - 2; i++) {
            fan_word_1 = clipped_vertices[1];
            fan_word_2 = clipped_vertices[2];
            fan_word_3 = clipped_vertices[3];
            fan_word_4 = clipped_vertices[4];
            *piece = *clipped_vertices;
            piece[1] = fan_word_1;
            piece[2] = fan_word_2;
            piece[3] = fan_word_3;
            piece[4] = fan_word_4;
            fan_word_6 = clipped_vertices[6];
            fan_word_7 = clipped_vertices[7];
            fan_word_8 = clipped_vertices[8];
            fan_word_9 = clipped_vertices[9];
            piece[5] = clipped_vertices[5];
            piece[6] = fan_word_6;
            piece[7] = fan_word_7;
            piece[8] = fan_word_8;
            piece[9] = fan_word_9;
            fan_word_11 = clipped_vertices[11];
            piece[10] = clipped_vertices[10];
            piece[11] = fan_word_11;
            fan_triangle = (ImageSource *)((int)clipped_vertices + i * 48);
            middle_slot = (PieceSecond *)clipped_vertices[88];
            middle_word_1 = fan_triangle->middle_word;
            middle_word_2 = fan_triangle->middle_word_2;
            middle_word_3 = fan_triangle->middle_word_3;
            middle_slot->unknown_0 = fan_triangle->unknown_30;
            middle_slot->middle_word = middle_word_1;
            middle_slot->middle_word_2 = middle_word_2;
            middle_slot->middle_word_3 = middle_word_3;
            middle_word_5 = fan_triangle->middle_word_4;
            middle_word_6 = fan_triangle->middle_word_5;
            middle_word_7 = fan_triangle->middle_word_6;
            middle_slot->unknown_10 = fan_triangle->unknown_40;
            middle_slot->middle_word_4 = middle_word_5;
            middle_slot->middle_word_5 = middle_word_6;
            middle_slot->middle_word_6 = middle_word_7;
            middle_word_9 = fan_triangle->middle_word_7;
            middle_word_10 = fan_triangle->middle_word_8;
            middle_word_11 = fan_triangle->middle_word_9;
            middle_slot->unknown_20 = fan_triangle->unknown_50;
            middle_slot->middle_word_7 = middle_word_9;
            middle_slot->middle_word_8 = middle_word_10;
            middle_slot->middle_word_9 = middle_word_11;
            last_slot = (DrawStateData *)clipped_vertices[89];
            last_word_1 = fan_triangle->last_word;
            last_word_2 = fan_triangle->last_word_2;
            last_word_3 = fan_triangle->last_word_3;
            last_word_4 = fan_triangle->last_word_4;
            last_slot->unknown_0 = fan_triangle->unknown_60;
            last_slot->last_word = last_word_1;
            last_slot->last_word_2 = last_word_2;
            last_slot->last_word_3 = last_word_3;
            last_slot->last_word_4 = last_word_4;
            last_word_6 = fan_triangle->last_word_5;
            last_word_7 = fan_triangle->last_word_6;
            last_word_8 = fan_triangle->last_word_7;
            last_word_9 = fan_triangle->last_word_8;
            last_slot->unknown_14 = fan_triangle->unknown_74;
            last_slot->last_word_5 = last_word_6;
            last_slot->last_word_6 = last_word_7;
            last_slot->last_word_7 = last_word_8;
            last_slot->last_word_8 = last_word_9;
            last_word_11 = fan_triangle->last_word_9;
            last_slot->unknown_28 = fan_triangle->unknown_88;
            last_slot->last_word_9 = last_word_11;
            SoftwareRenderer_DrawTriangle((Triangle *)piece, renderer, bitmap, draw_state.unknown_34,
                                          draw_state.unknown_30, draw_state.unknown_38);
          }
        } else {
          SoftwareRenderer_DrawTriangle((Triangle *)triangle, renderer, bitmap, draw_state.unknown_34,
                                        draw_state.unknown_30, draw_state.unknown_38);
        }
        break;
      case 5121:
        byte_source = &vertices[*(unsigned char *)((int)draw_state.indices + index)];
        byte_first_word_1 = byte_source->y;
        byte_first_word_2 = byte_source->z;
        byte_first_word_3 = byte_source->w;
        byte_first_word_4 = byte_source->colour;
        byte_first_word_5 = byte_source->u;
        *triangle = (int)byte_source->x;
        triangle[1] = byte_first_word_1;
        triangle[2] = byte_first_word_2;
        triangle[3] = byte_first_word_3;
        triangle[4] = byte_first_word_4;
        triangle[5] = byte_first_word_5;
        byte_first_word_7 = byte_source->first_word;
        byte_first_word_8 = byte_source->byte_first_word;
        byte_first_word_9 = byte_source->first_word_2;
        byte_first_word_10 = byte_source->first_word_3;
        byte_first_word_11 = byte_source->first_word_4;
        triangle[6] = byte_source->v;
        triangle[7] = byte_first_word_7;
        triangle[8] = byte_first_word_8;
        triangle[9] = byte_first_word_9;
        triangle[10] = byte_first_word_10;
        triangle[11] = byte_first_word_11;
        byte_indices = (Indices6 *)((int)draw_state.indices + index);
        byte_second_slot = (SecondVertex *)clipped_vertices[90];
        byte_second_source = &vertices[AT(unsigned char, byte_indices, 1)];
        byte_second_word_1 = byte_second_source->y;
        byte_second_word_2 = byte_second_source->z;
        byte_second_word_3 = byte_second_source->w;
        byte_second_word_4 = byte_second_source->colour;
        byte_second_slot->unknown_0 = (int)byte_second_source->x;
        byte_second_slot->second_word = byte_second_word_1;
        byte_second_slot->second_word_2 = byte_second_word_2;
        byte_second_slot->second_word_3 = byte_second_word_3;
        byte_second_slot->byte_second_word = byte_second_word_4;
        byte_second_word_6 = byte_second_source->v;
        byte_second_word_7 = byte_second_source->first_word;
        byte_second_word_8 = byte_second_source->byte_first_word;
        byte_second_word_9 = byte_second_source->first_word_2;
        byte_second_slot->second_word_4 = byte_second_source->u;
        byte_second_slot->second_word_5 = byte_second_word_6;
        byte_second_slot->second_word_6 = byte_second_word_7;
        byte_second_slot->byte_second_word_2 = byte_second_word_8;
        byte_second_slot->second_word_7 = byte_second_word_9;
        byte_second_word_11 = byte_second_source->first_word_4;
        byte_second_slot->second_word_8 = byte_second_source->first_word_3;
        byte_second_slot->second_word_9 = byte_second_word_11;
        byte_third_slot = (ThirdVertex *)clipped_vertices[91];
        byte_third_source = &vertices[AT(unsigned char, byte_indices, 2)];
        byte_third_word_1 = byte_third_source->y;
        byte_third_word_2 = byte_third_source->z;
        byte_third_word_3 = byte_third_source->w;
        byte_third_word_4 = byte_third_source->colour;
        byte_third_word_5 = byte_third_source->u;
        byte_third_slot->unknown_0 = (int)byte_third_source->x;
        byte_third_slot->third_word = byte_third_word_1;
        byte_third_slot->third_word_2 = byte_third_word_2;
        byte_third_slot->third_word_3 = byte_third_word_3;
        byte_third_slot->byte_third_word = byte_third_word_4;
        byte_third_slot->third_word_4 = byte_third_word_5;
        byte_third_word_7 = byte_third_source->first_word;
        byte_third_word_8 = byte_third_source->byte_first_word;
        byte_third_word_9 = byte_third_source->first_word_2;
        byte_third_word_10 = byte_third_source->first_word_3;
        byte_third_word_11 = byte_third_source->first_word_4;
        byte_third_slot->third_word_5 = byte_third_source->v;
        byte_third_slot->third_word_6 = byte_third_word_7;
        byte_third_slot->byte_third_word_2 = byte_third_word_8;
        byte_third_slot->third_word_7 = byte_third_word_9;
        byte_third_slot->third_word_8 = byte_third_word_10;
        byte_third_slot->third_word_9 = byte_third_word_11;
        goto project_vertices;
      }
    }
    index += 3;
    culled_flags = &culled_flags[1];
  } while (index < draw_state.unknown_44);
}

void SoftwareRenderer_DrawFlatColorSpans(TriangleGradients *gradients, LeftEdge *left_edge, RightEdge *right_edge,
                                         unsigned short *pixels, int renderer, unsigned short *depth_buffer,
                                         Bitmap2 *bitmap) {
  int pitch;
  int x_step;
  int x;
  int row;
  int width;
  int right_x_step;
  int depth_step;
  int red_step;
  int green_step;
  int blue_step;
  int alpha_step;
  int red_edge_step;
  int green_edge_step;
  int blue_edge_step;
  int alpha_edge_step;
  int depth_edge_step;
  int edge_red;
  int edge_green;
  int edge_blue;
  int edge_alpha;
  int edge_depth;
  int lines_left;
  int offset;
  unsigned short *pixel;
  unsigned short *depth_pixel;
  int next_width;
  int pixel_count;
  int depth;
  int red;
  int red_level;
  int green;
  int green_level;
  int blue;
  int blue_level;
  int alpha;
  unsigned int inverse_alpha;
  int coarse_inverse_alpha;

  pitch = bitmap->pitch;
  x_step = left_edge->left_x_step;
  x = left_edge->left_x;
  row = left_edge->unknown_8 * pitch;
  width = right_edge->unknown_0 - x;
  right_x_step = right_edge->right_x_step;
  depth_step = gradients->depth_step;
  red_step = gradients->red_step;
  green_step = gradients->green_step;
  blue_step = gradients->blue_step;
  alpha_step = gradients->alpha_step;
  red_edge_step = left_edge->left_red_step;
  green_edge_step = left_edge->left_green_step;
  blue_edge_step = left_edge->left_blue_step;
  alpha_edge_step = left_edge->alpha_edge_step;
  depth_edge_step = left_edge->left_depth_step;
  edge_red = left_edge->left_red;
  edge_green = left_edge->left_green;
  edge_blue = left_edge->left_blue;
  edge_alpha = left_edge->alpha_value;
  edge_depth = left_edge->left_depth;
  lines_left = left_edge->unknown_c - 1;
  if (lines_left == -1) {
    return;
  }
  do {
    offset = row + (x >> 16);
    pixel = &pixels[offset];
    depth_pixel = &depth_buffer[offset];
    next_width = width + (right_x_step - x_step);
    pixel_count = ((width + 65535) >> 16) - 1;
    depth = edge_depth;
    red = edge_red;
    green = edge_green;
    blue = edge_blue;
    alpha = edge_alpha;
    for (; pixel_count != -1; pixel_count--) {
      if (*depth_pixel > depth) {
        red_level = (unsigned int)((red + 32767) << 8) >> 27;
        green_level = (unsigned int)((green + 32767) << 8) >> 26;
        blue_level = (unsigned int)((blue + 32767) << 8) >> 27;
        inverse_alpha = 255 - ((alpha + 32767) >> 16);
        coarse_inverse_alpha = inverse_alpha >> 3;
        *(short *)pixel =
            (short)(((unsigned int)*pixel >> 11) * coarse_inverse_alpha + (red_level * 32 - red_level) >> 5 << 11) |
            (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                        (green_level * 64 - green_level) >>
                    6 << 5) |
            (short)((unsigned int)((*pixel & 31) * coarse_inverse_alpha + (blue_level * 32 - blue_level)) >> 5);
        *(short *)depth_pixel = depth;
      }
      pixel = &pixel[1];
      red += red_step;
      depth_pixel = &depth_pixel[1];
      green += green_step;
      blue += blue_step;
      alpha += alpha_step;
      depth += depth_step;
    }
    x += x_step;
    row += pitch;
    edge_red += red_edge_step;
    edge_green += green_edge_step;
    edge_blue += blue_edge_step;
    edge_alpha += alpha_edge_step;
    edge_depth += depth_edge_step;
    lines_left--;
    width = next_width;
  } while (lines_left != -1);
}

void SoftwareRenderer_DrawSpansAlpha(RenderContext *renderer, LeftEdge *left_edge, RightEdge *right_edge,
                                     Texture20 *texture, unsigned short *pixels, int unused,
                                     unsigned short *depth_buffer, Entity *target) {
  int stride;
  short *texels;
  signed char *alpha_map;
  int left_step;
  int left_x;
  int row_offset;
  int span_width;
  int right_step;
  int depth_step;
  int u_step;
  int v_step;
  int w_step;
  int u_row_step;
  int v_row_step;
  int w_row_step;
  int depth_row_step;
  int u_start;
  int v_start;
  int w_start;
  int red;
  int green;
  int blue;
  int depth_start;
  int v_shift;
  int rows_left;
  int u_shift;
  int v_mask;
  int u_mask;
  int offset;
  unsigned short *pixel;
  unsigned short *depth_pixel;
  int next_width;
  int pixels_left;
  int u;
  int w;
  int v;
  int texel_index;
  int depth;
  unsigned short texel;
  unsigned char alpha;
  unsigned int inverse_alpha;
  int alpha_blend;
  int blend;

  stride = target->state_id;
  texels = texture->texels;
  alpha_map = texture->alpha_map;
  left_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * stride;
  span_width = right_edge->unknown_0 - left_x;
  right_step = right_edge->right_x_step;
  depth_step = *(int *)&AT(StringArray, renderer, 92).opaque_mesh_count;
  u_step = *(int *)(ItemArray *)((int)renderer + 152);
  v_step = AT(ItemArray, renderer, 152).index;
  w_step = AT(ItemArray, renderer, 132).new_capacity;
  u_row_step = left_edge->u_row_step;
  v_row_step = left_edge->v_row_step;
  w_row_step = left_edge->left_inv_w_step;
  depth_row_step = left_edge->left_depth_step;
  u_start = left_edge->left_u_over_w;
  v_start = left_edge->left_v_over_w;
  w_start = left_edge->left_inv_w;
  red = left_edge->left_red;
  green = left_edge->left_green;
  blue = left_edge->left_blue;
  depth_start = left_edge->left_depth;
  v_shift = texture->v_shift;
  rows_left = left_edge->unknown_c - 1;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    offset = row_offset + (left_x >> 16);
    pixel = &pixels[offset];
    depth_pixel = &depth_buffer[offset];
    next_width = span_width + (right_step - left_step);
    pixels_left = ((span_width + 65535) >> 16) - 1;
    u = u_start;
    w = w_start;
    v = v_start;
    depth = depth_start;
    for (; pixels_left != -1; pixels_left--) {
      texel_index = ((v / w * 0x10000 >> v_shift) & v_mask) + ((short)(u / w) >> u_shift & u_mask);
      if (*depth_pixel > depth) {
        texel = texels[texel_index];
        alpha = alpha_map[texel_index];
        inverse_alpha = 255 - alpha;
        if (alpha != 0) {
          alpha_blend = (unsigned int)alpha >> 3;
          blend = inverse_alpha >> 3;
          *(short *)pixel =
              (short)(((unsigned int)*pixel >> 11) * blend +
                          alpha_blend *
                              (((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5) >>
                      5 << 11) |
              (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                          ((unsigned int)alpha >> 2) * (((unsigned int)((green + 32767) << 8) >> 26) *
                                                            ((unsigned int)(texel * 0x200000) >> 26) >>
                                                        6) >>
                      6 << 5) |
              (short)((*pixel & 31) * blend +
                          alpha_blend * (((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5) >>
                      5);
        }
        *(short *)depth_pixel = depth;
      }
      pixel = &pixel[1];
      u += u_step;
      depth_pixel = &depth_pixel[1];
      v += v_step;
      w += w_step;
      depth += depth_step;
    }
    left_x += left_step;
    row_offset += stride;
    u_start += u_row_step;
    v_start += v_row_step;
    w_start += w_row_step;
    depth_start += depth_row_step;
    rows_left--;
    span_width = next_width;
  } while (rows_left != -1);
}

void SoftwareRenderer_DrawSpansAlphaSolid(RenderContext *renderer, LeftEdge *left_edge, RightEdge *right_edge,
                                          Texture25 *texture, unsigned short *pixels, int unused,
                                          unsigned short *depth_buffer, Entity *target) {
  int stride;
  short *texels;
  unsigned char *alpha_map;
  int left_step;
  int left_x;
  int row_offset;
  int span_width;
  int right_step;
  int depth_step;
  int u_step;
  int v_step;
  int w_step;
  int u_row_step;
  int v_row_step;
  int w_row_step;
  int depth_row_step;
  int u_start;
  int rows_left;
  int v_start;
  int w_start;
  int depth_start;
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
  int offset;
  unsigned short *pixel;
  unsigned short *depth_pixel;
  int next_width;
  int pixels_left;
  int u;
  int w;
  int v;
  int texel_index;
  int depth;
  unsigned int inverse_alpha;
  unsigned short texel;
  int red;
  int green;
  int blend;
  int blue;

  stride = target->state_id;
  texels = texture->texels;
  alpha_map = texture->alpha_map;
  left_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * stride;
  span_width = right_edge->unknown_0 - left_x;
  right_step = right_edge->right_x_step;
  depth_step = *(int *)&AT(StringArray, renderer, 92).opaque_mesh_count;
  u_step = *(int *)(ItemArray *)((int)renderer + 152);
  v_step = AT(ItemArray, renderer, 152).index;
  w_step = AT(ItemArray, renderer, 132).new_capacity;
  u_row_step = left_edge->u_row_step;
  v_row_step = left_edge->v_row_step;
  w_row_step = left_edge->left_inv_w_step;
  depth_row_step = left_edge->left_depth_step;
  u_start = left_edge->left_u_over_w;
  rows_left = left_edge->unknown_c - 1;
  v_start = left_edge->left_v_over_w;
  w_start = left_edge->left_inv_w;
  depth_start = left_edge->left_depth;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    offset = row_offset + (left_x >> 16);
    pixel = &pixels[offset];
    depth_pixel = &depth_buffer[offset];
    next_width = span_width + (right_step - left_step);
    pixels_left = ((span_width + 65535) >> 16) - 1;
    u = u_start;
    w = w_start;
    v = v_start;
    depth = depth_start;
    for (; pixels_left != -1; pixels_left--) {
      texel_index = ((v / w * 0x10000 >> v_shift) & v_mask) + ((short)(u / w) >> u_shift & u_mask);
      if (*depth_pixel > depth) {
        inverse_alpha = 255 - alpha_map[texel_index];
        texel = texels[texel_index];
        red = (unsigned int)texel >> 11;
        green = (unsigned int)(texel * 0x200000) >> 26;
        blend = inverse_alpha >> 3;
        blue = texel & 31;
        *(short *)pixel =
            (short)(((unsigned int)*pixel >> 11) * blend + (red * 32 - red) >> 5 << 11) |
            (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) + (green * 64 - green) >> 6 << 5) |
            (short)((unsigned int)((*pixel & 31) * blend + (blue * 32 - blue)) >> 5);
        *(short *)depth_pixel = depth;
      }
      pixel = &pixel[1];
      u += u_step;
      depth_pixel = &depth_pixel[1];
      v += v_step;
      w += w_step;
      depth += depth_step;
    }
    left_x += left_step;
    row_offset += stride;
    u_start += u_row_step;
    v_start += v_row_step;
    w_start += w_row_step;
    depth_start += depth_row_step;
    rows_left--;
    span_width = next_width;
  } while (rows_left != -1);
}

void SoftwareRenderer_DrawSpansKeyed(RenderContext *renderer, LeftEdge *left_edge, RightEdge *right_edge,
                                     Pistol *texture, Pixels *pixels, Settings *settings, DepthBuffer *depth_buffer,
                                     Entity *target) {
  int stride;
  Texels *texels;
  int left_step;
  int span_width;
  int right_step;
  int depth_step;
  int u_step;
  int v_step;
  int u_row_step;
  int v_row_step;
  int w_row_step;
  int *w_start;
  UvStart *uv_start;
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
  unsigned short key_color;
  int left_x;
  int row_offset;
  int u;
  int v;
  int w;
  int rows_left;
  int offset;
  int pixels_left;
  int reciprocal;
  int texture_u;
  int texture_v;
  int count;
  int pixel;
  int depth_pixel;
  int depth;
  unsigned int depth_value;
  unsigned short texel;

  stride = target->state_id;
  texels = (Texels *)texture->texels;
  left_step = left_edge->left_x_step;
  span_width = right_edge->unknown_0 - left_edge->left_x;
  right_step = right_edge->right_x_step;
  depth_step = *(int *)&AT(StringArray, renderer, 92).opaque_mesh_count;
  u_step = AT(int, renderer, 52);
  v_step = (int)AT(DrawNode **, renderer, 60);
  u_row_step = left_edge->u_row_step;
  v_row_step = left_edge->v_row_step;
  w_row_step = left_edge->left_depth_step;
  w_start = &left_edge->left_depth;
  uv_start = (UvStart *)&w_start[4];
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  key_color = settings->key_color;
  left_x = left_edge->left_x - left_step;
  row_offset = left_edge->unknown_8 * stride - stride;
  u = uv_start->unknown_0 - u_row_step;
  v = uv_start->unknown_8 - v_row_step;
  w = *w_start - w_row_step;
  rows_left = left_edge->unknown_c - 1;
  if (rows_left == -1) {
    return;
  }
  do {
    left_x += left_step;
    row_offset += stride;
    u += u_row_step;
    v += v_row_step;
    w += w_row_step;
    offset = row_offset + (left_x >> 16);
    pixels_left = (span_width + 65535) >> 16;
    reciprocal = *(int *)(reciprocal_table + (w >> 16) * 4);
    span_width += right_step - left_step;
    if (pixels_left != 0) {
      texture_u = (int)((long long)u * (long long)reciprocal >> 15) - u_step;
      texture_v = (int)((long long)v * (long long)reciprocal >> 15) - v_step;
      count = pixels_left - 1;
      pixel = (int)pixels + offset * 2 + -2;
      depth_pixel = (int)depth_buffer + offset * 2 + -2;
      depth = w - depth_step;
      do {
        texture_u += u_step;
        texture_v += v_step;
        depth_value = (unsigned int)((depth >> 16) * 0x10000) >> 16;
        depth += depth_step;
        depth_pixel += 2;
        pixel += 2;
        if (*(unsigned short *)depth_pixel < depth_value) {
          texel = *(short *)((int)texels + *(unsigned char *)((int)texels +
                                                              ((v_mask & (texture_v >> v_shift)) +
                                                               ((texture_u >> 16 >> u_shift) & u_mask)) +
                                                              512) *
                                               2);
          if (texel != key_color) {
            *(unsigned short *)pixel = texel;
            *(short *)depth_pixel = depth_value;
          }
        }
        count--;
      } while (count != -1);
    }
    rows_left--;
  } while (rows_left != -1);
}

void SoftwareRenderer_DrawSpansLitAlpha(RenderContext *renderer, LeftEdge *left_edge, RightEdge *right_edge,
                                        Texture23 *texture, unsigned short *pixels, int unused,
                                        unsigned short *depth_buffer, Entity *target) {
  int stride;
  short *texels;
  unsigned char *alpha_map;
  int left_step;
  int left_x;
  int row_offset;
  int span_width;
  int right_step;
  int depth_step;
  int u_step;
  int v_step;
  int w_step;
  int red_step;
  int green_step;
  int blue_step;
  int u_row_step;
  int v_row_step;
  int w_row_step;
  int depth_row_step;
  int red_row_step;
  int green_row_step;
  int blue_row_step;
  int u_start;
  int v_start;
  int rows_left;
  int w_start;
  int depth_start;
  int red_start;
  int green_start;
  int blue_start;
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
  int offset;
  unsigned short *pixel;
  unsigned short *depth_pixel;
  int pixels_left;
  int w;
  int u;
  int v;
  int texel_index;
  int depth;
  int blue;
  int red;
  unsigned short texel;
  int green;
  int blue_part;
  int red_part;
  unsigned int inverse_alpha;
  int blend;
  int green_part;

  stride = target->state_id;
  texels = texture->texels;
  alpha_map = texture->alpha_map;
  left_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * stride;
  span_width = right_edge->unknown_0 - left_x;
  right_step = right_edge->right_x_step;
  depth_step = *(int *)&AT(StringArray, renderer, 92).opaque_mesh_count;
  u_step = *(int *)(ItemArray *)((int)renderer + 152);
  v_step = AT(ItemArray, renderer, 152).index;
  w_step = AT(ItemArray, renderer, 132).new_capacity;
  red_step = AT(int, renderer, 68);
  green_step = (int)AT(Textures **, renderer, 76);
  blue_step = AT(int, renderer, 84);
  u_row_step = left_edge->u_row_step;
  v_row_step = left_edge->v_row_step;
  w_row_step = left_edge->left_inv_w_step;
  depth_row_step = left_edge->left_red_step;
  red_row_step = left_edge->left_green_step;
  green_row_step = left_edge->left_blue_step;
  blue_row_step = left_edge->left_depth_step;
  u_start = left_edge->left_u_over_w;
  v_start = left_edge->left_v_over_w;
  rows_left = left_edge->unknown_c - 1;
  w_start = left_edge->left_inv_w;
  depth_start = left_edge->left_red;
  red_start = left_edge->left_green;
  green_start = left_edge->left_blue;
  blue_start = left_edge->left_depth;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    offset = row_offset + (left_x >> 16);
    pixel = &pixels[offset];
    depth_pixel = &depth_buffer[offset];
    pixels_left = ((span_width + 65535) >> 16) - 1;
    span_width += right_step - left_step;
    w = w_start;
    u = u_start;
    v = v_start;
    depth = blue_start;
    blue = green_start;
    red = depth_start;
    green = red_start;
    for (; pixels_left != -1; pixels_left--) {
      texel_index = ((v / w * 0x10000 >> v_shift) & v_mask) + ((short)(u / w) >> u_shift & u_mask);
      if (*depth_pixel > depth) {
        texel = texels[texel_index];
        blue_part = ((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5;
        red_part = ((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5;
        inverse_alpha = 255 - alpha_map[texel_index];
        blend = inverse_alpha >> 3;
        green_part = ((unsigned int)((green + 32767) << 8) >> 26) * ((unsigned int)(texel * 0x200000) >> 26) >> 6;
        *(short *)pixel =
            (short)(((unsigned int)*pixel >> 11) * blend + (red_part * 32 - red_part) >> 5 << 11) |
            (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) + (green_part * 64 - green_part) >>
                    6 << 5) |
            (short)((unsigned int)((*pixel & 31) * blend + (blue_part * 32 - blue_part)) >> 5);
        *(short *)depth_pixel = depth;
      }
      pixel = &pixel[1];
      u += u_step;
      depth_pixel = &depth_pixel[1];
      v += v_step;
      w += w_step;
      red += red_step;
      green += green_step;
      blue += blue_step;
      depth += depth_step;
    }
    left_x += left_step;
    row_offset += stride;
    u_start += u_row_step;
    v_start += v_row_step;
    w_start += w_row_step;
    depth_start += depth_row_step;
    red_start += red_row_step;
    green_start += green_row_step;
    blue_start += blue_row_step;
    rows_left--;
  } while (rows_left != -1);
}

void SoftwareRenderer_DrawSpansPalettedKeyed(TriangleGradients *gradients, LeftEdge *left_edge, RightEdge *right_edge,
                                             Pistol *texture, unsigned short *pixels, Renderer10 *renderer,
                                             int depth_buffer, Bitmap3 *bitmap) {
  int pitch;
  int lines_left;
  Texels *texels;
  int x_step;
  int x;
  int row;
  int right_x_step;
  int width;
  int u_step;
  int v_step;
  int u_edge_step;
  int v_edge_step;
  EdgeCoordinates *edge_coordinates;
  int edge_u;
  int edge_v;
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
  unsigned short key_colour;
  unsigned short *pixel;
  int pixel_count;
  int u;
  int v;
  unsigned short colour;

  pitch = bitmap->pitch;
  lines_left = left_edge->unknown_c - 1;
  texels = (Texels *)texture->texels;
  x_step = left_edge->left_x_step;
  x = left_edge->left_x;
  row = left_edge->unknown_8 * pitch;
  right_x_step = right_edge->right_x_step;
  width = right_edge->unknown_0 - x;
  u_step = gradients->u_step;
  v_step = gradients->v_step;
  u_edge_step = left_edge->left_u_step;
  v_edge_step = left_edge->left_v_step;
  edge_coordinates = (EdgeCoordinates *)&left_edge->left_u;
  edge_u = edge_coordinates->edge_u;
  edge_v = edge_coordinates->edge_v;
  u_shift = texture->v_shift;
  v_shift = texture->u_shift;
  u_mask = texture->v_mask;
  v_mask = texture->u_mask;
  key_colour = renderer->key_colour;
  if (lines_left == -1) {
    return;
  }
  do {
    pixel = &pixels[row + (x >> 16)];
    pixel_count = ((width + 65535) >> 16) - 1;
    width += right_x_step - x_step;
    u = edge_u;
    v = edge_v;
    for (; pixel_count != -1; pixel_count--) {
      colour = *(short *)((int)texels +
                          *(unsigned char *)((int)texels +
                                             ((u_mask & (v >> u_shift)) + ((u >> 16 >> v_shift) & v_mask)) + 512) *
                              2);
      if (colour != key_colour) {
        *pixel = colour;
      }
      pixel = &pixel[1];
      u += u_step;
      v += v_step;
    }
    lines_left--;
    x += x_step;
    row += pitch;
    edge_u += u_edge_step;
    edge_v += v_edge_step;
  } while (lines_left != -1);
}

void SoftwareRenderer_DrawSpansPerspective(RenderContext *renderer, LeftEdge *left_edge, RightEdge *right_edge,
                                           Pistol *texture, short *pixels, int unused, int unused_depth,
                                           Entity *target) {
  int stride;
  short *texels;
  int left_step;
  int left_x;
  int row_offset;
  int span_width;
  int right_step;
  int u_step;
  int v_step;
  int w_step;
  int u_row_step;
  int v_row_step;
  int w_row_step;
  int u_start;
  int v_start;
  int red;
  int w_start;
  int green;
  int blue;
  int v_shift;
  int rows_left;
  int u_shift;
  int v_mask;
  int u_mask;
  short *pixel;
  int next_width;
  int pixels_left;
  int u;
  int w;
  int v;
  unsigned short texel;

  stride = target->state_id;
  texels = (short *)texture->texels;
  left_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * stride;
  span_width = right_edge->unknown_0 - left_x;
  right_step = right_edge->right_x_step;
  u_step = *(int *)(ItemArray *)((int)renderer + 152);
  v_step = AT(ItemArray, renderer, 152).index;
  w_step = AT(ItemArray, renderer, 132).new_capacity;
  u_row_step = left_edge->u_row_step;
  v_row_step = left_edge->v_row_step;
  w_row_step = left_edge->left_inv_w_step;
  u_start = left_edge->left_u_over_w;
  v_start = left_edge->left_v_over_w;
  red = left_edge->left_red;
  w_start = left_edge->left_inv_w;
  green = left_edge->left_green;
  blue = left_edge->left_blue;
  v_shift = texture->v_shift;
  rows_left = left_edge->unknown_c - 1;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    pixel = &pixels[row_offset + (left_x >> 16)];
    next_width = span_width + (right_step - left_step);
    pixels_left = ((span_width + 65535) >> 16) - 1;
    u = u_start;
    w = w_start;
    v = v_start;
    while (pixels_left != -1) {
      texel = texels[((v / w * 0x10000 >> v_shift) & v_mask) + ((short)(u / w) >> u_shift & u_mask)];
      pixels_left--;
      *pixel =
          (short)(((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5 << 11) |
          (short)(((unsigned int)((green + 32767) << 8) >> 26) * ((unsigned int)(texel * 0x200000) >> 26) >> 6 << 5) |
          (short)(((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5);
      u += u_step;
      v += v_step;
      w += w_step;
      pixel = &pixel[1];
    }
    left_x += left_step;
    row_offset += stride;
    u_start += u_row_step;
    v_start += v_row_step;
    w_start += w_row_step;
    rows_left--;
    span_width = next_width;
  } while (rows_left != -1);
}

void SoftwareRenderer_DrawSpansTinted(RenderContext *renderer, LeftEdge *left_edge, RightEdge *right_edge,
                                      Pistol *texture, short *pixels, int unused, int unused_depth, Entity *target) {
  int stride;
  short *texels;
  int left_step;
  int left_x;
  int row_offset;
  int span_width;
  int right_step;
  int u_step;
  int v_step;
  int red_step;
  int green_step;
  int blue_step;
  int u_row_step;
  int v_row_step;
  int red_row_step;
  int green_row_step;
  int blue_row_step;
  int u_start;
  int v_start;
  int red_start;
  int green_start;
  int blue_start;
  int v_shift;
  int u_shift;
  int rows_left;
  int v_mask;
  int u_mask;
  short *pixel;
  int next_width;
  int pixels_left;
  int v;
  int u;
  int red;
  int green;
  int blue;
  unsigned short texel;

  stride = target->state_id;
  texels = (short *)texture->texels;
  left_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * stride;
  span_width = right_edge->unknown_0 - left_x;
  right_step = right_edge->right_x_step;
  u_step = AT(int, renderer, 52);
  v_step = (int)AT(DrawNode **, renderer, 60);
  red_step = AT(int, renderer, 68);
  green_step = (int)AT(Textures **, renderer, 76);
  blue_step = AT(int, renderer, 84);
  u_row_step = left_edge->left_u_step;
  v_row_step = left_edge->left_v_step;
  red_row_step = left_edge->left_red_step;
  green_row_step = left_edge->left_green_step;
  blue_row_step = left_edge->left_blue_step;
  u_start = left_edge->left_u;
  v_start = left_edge->left_v;
  red_start = left_edge->left_red;
  green_start = left_edge->left_green;
  blue_start = left_edge->left_blue;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  rows_left = left_edge->unknown_c - 1;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    pixel = &pixels[row_offset + (left_x >> 16)];
    next_width = span_width + (right_step - left_step);
    pixels_left = ((span_width + 65535) >> 16) - 1;
    v = v_start;
    u = u_start;
    red = red_start;
    green = green_start;
    blue = blue_start;
    while (pixels_left != -1) {
      pixels_left--;
      texel = texels[(v_mask & (v >> v_shift)) + ((u >> 16 >> u_shift) & u_mask)];
      *pixel =
          (short)(((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5 << 11) |
          (short)(((unsigned int)((green + 32767) << 8) >> 26) * ((unsigned int)(texel * 0x200000) >> 26) >> 6 << 5) |
          (short)(((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5);
      u += u_step;
      v += v_step;
      red += red_step;
      green += green_step;
      blue += blue_step;
      pixel = &pixel[1];
    }
    left_x += left_step;
    row_offset += stride;
    u_start += u_row_step;
    v_start += v_row_step;
    red_start += red_row_step;
    green_start += green_row_step;
    blue_start += blue_row_step;
    rows_left--;
    span_width = next_width;
  } while (rows_left != -1);
}

void SoftwareRenderer_DrawSplitTriangle(Triangle *triangle, Renderer2 *renderer, int *bitmap, int pixels,
                                        int depth_buffer, int texture) {
  int piece[38];
  int first_word_1;
  int first_word_2;
  int first_word_3;
  int first_word_4;
  int first_word_5;
  int first_word_6;
  int first_word_8;
  int first_word_9;
  int first_word_10;
  int first_word_11;
  Triangle *source;
  int second_word_1;
  int second_word_2;
  int second_word_3;
  int second_word_4;
  int second_word_6;
  int second_word_7;
  int second_word_8;
  int second_word_9;
  int second_word_11;
  SecondSaved *second_saved;
  int saved_second_word_1;
  int saved_second_word_2;
  int saved_second_word_3;
  int saved_second_word_4;
  int saved_second_word_6;
  int saved_second_word_7;
  int saved_second_word_8;
  int saved_second_word_9;
  int saved_second_word_11;
  int third_word_1;
  int third_word_2;
  int third_word_3;
  int third_word_4;
  int third_word_6;
  int third_word_7;
  int third_word_8;
  int third_word_9;
  int third_word_11;
  ThirdSaved *third_saved;
  int saved_third_word_1;
  int saved_third_word_2;
  int saved_third_word_3;
  int saved_third_word_4;
  int saved_third_word_6;
  int saved_third_word_7;
  int saved_third_word_8;
  int saved_third_word_9;
  int saved_third_word_11;
  int corner_word_1;
  int corner_word_2;
  int corner_word_3;
  int corner_word_4;
  int corner_word_5;
  int corner_word_6;
  int corner_word_8;
  int corner_word_9;
  int corner_word_10;
  int corner_word_11;

  *piece = (triangle->unknown_0 + triangle->unknown_30 + triangle->unknown_60) * 21845 >> 16;
  piece[1] = (triangle->first_y + triangle->second_y + triangle->third_y) * 21845 >> 16;
  piece[2] = (triangle->first_word + triangle->second_word + triangle->third_word) * 21845 >> 16;
  piece[5] = (triangle->corner_b.z + triangle->second_u + triangle->third_u) * 21845 >> 16;
  piece[6] = (triangle->corner_c.x + triangle->second_word_4 + triangle->third_word_4) * 21845 >> 16;
  first_word_1 = triangle->first_y;
  first_word_2 = triangle->first_word;
  first_word_3 = triangle->corner_b.x;
  first_word_4 = triangle->corner_b.y;
  first_word_5 = triangle->corner_b.z;
  first_word_6 = triangle->corner_c.x;
  piece[12] = triangle->unknown_0;
  piece[13] = first_word_1;
  piece[14] = first_word_2;
  piece[15] = first_word_3;
  piece[16] = first_word_4;
  piece[17] = first_word_5;
  piece[18] = first_word_6;
  first_word_8 = triangle->corner_c.z;
  first_word_9 = triangle->normal.x;
  first_word_10 = triangle->normal.y;
  first_word_11 = triangle->normal.z;
  piece[19] = triangle->corner_c.y;
  piece[20] = first_word_8;
  piece[21] = first_word_9;
  piece[22] = first_word_10;
  piece[23] = first_word_11;
  source = triangle;
  piece[37] = (int)&source->unknown_30;
  second_word_1 = source->second_y;
  second_word_2 = source->second_word;
  second_word_3 = source->second_word_2;
  second_word_4 = source->second_word_3;
  piece[24] = source->unknown_30;
  piece[25] = second_word_1;
  piece[26] = second_word_2;
  piece[27] = second_word_3;
  piece[28] = second_word_4;
  second_word_6 = source->second_word_4;
  second_word_7 = source->second_word_5;
  second_word_8 = source->second_word_6;
  second_word_9 = source->second_word_7;
  piece[29] = source->second_u;
  piece[30] = second_word_6;
  piece[31] = second_word_7;
  piece[32] = second_word_8;
  piece[33] = second_word_9;
  second_word_11 = source->second_word_8;
  piece[34] = source->unknown_58;
  piece[35] = second_word_11;
  SoftwareRenderer_DrawTriangle((Triangle *)piece, renderer, bitmap, pixels, depth_buffer, texture);
  second_saved = (SecondSaved *)piece[37];
  saved_second_word_1 = second_saved->saved_second_word;
  saved_second_word_2 = second_saved->saved_second_word_2;
  saved_second_word_3 = second_saved->saved_second_word_3;
  saved_second_word_4 = second_saved->saved_second_word_4;
  piece[12] = second_saved->unknown_0;
  piece[13] = saved_second_word_1;
  piece[14] = saved_second_word_2;
  piece[15] = saved_second_word_3;
  piece[16] = saved_second_word_4;
  saved_second_word_6 = second_saved->saved_second_word_5;
  saved_second_word_7 = second_saved->saved_second_word_6;
  saved_second_word_8 = second_saved->saved_second_word_7;
  saved_second_word_9 = second_saved->saved_second_word_8;
  piece[17] = second_saved->unknown_14;
  piece[18] = saved_second_word_6;
  piece[19] = saved_second_word_7;
  piece[20] = saved_second_word_8;
  piece[21] = saved_second_word_9;
  saved_second_word_11 = second_saved->saved_second_word_9;
  piece[22] = second_saved->unknown_28;
  piece[23] = saved_second_word_11;
  piece[36] = (int)&source->unknown_60;
  third_word_1 = source->third_y;
  third_word_2 = source->third_word;
  third_word_3 = source->third_word_2;
  third_word_4 = source->third_word_3;
  piece[24] = source->unknown_60;
  piece[25] = third_word_1;
  piece[26] = third_word_2;
  piece[27] = third_word_3;
  piece[28] = third_word_4;
  third_word_6 = source->third_word_4;
  third_word_7 = source->third_word_5;
  third_word_8 = source->third_word_6;
  third_word_9 = source->third_word_7;
  piece[29] = source->third_u;
  piece[30] = third_word_6;
  piece[31] = third_word_7;
  piece[32] = third_word_8;
  piece[33] = third_word_9;
  third_word_11 = source->third_word_8;
  piece[34] = source->unknown_88;
  piece[35] = third_word_11;
  SoftwareRenderer_DrawTriangle((Triangle *)piece, renderer, bitmap, pixels, depth_buffer, texture);
  third_saved = (ThirdSaved *)piece[36];
  saved_third_word_1 = third_saved->saved_third_word;
  saved_third_word_2 = third_saved->saved_third_word_2;
  saved_third_word_3 = third_saved->saved_third_word_3;
  saved_third_word_4 = third_saved->saved_third_word_4;
  piece[12] = third_saved->unknown_0;
  piece[13] = saved_third_word_1;
  piece[14] = saved_third_word_2;
  piece[15] = saved_third_word_3;
  piece[16] = saved_third_word_4;
  saved_third_word_6 = third_saved->saved_third_word_5;
  saved_third_word_7 = third_saved->saved_third_word_6;
  saved_third_word_8 = third_saved->saved_third_word_7;
  saved_third_word_9 = third_saved->saved_third_word_8;
  piece[17] = third_saved->unknown_14;
  piece[18] = saved_third_word_6;
  piece[19] = saved_third_word_7;
  piece[20] = saved_third_word_8;
  piece[21] = saved_third_word_9;
  saved_third_word_11 = third_saved->saved_third_word_9;
  piece[22] = third_saved->unknown_28;
  piece[23] = saved_third_word_11;
  corner_word_1 = source->first_y;
  corner_word_2 = source->first_word;
  corner_word_3 = source->corner_b.x;
  corner_word_4 = source->corner_b.y;
  corner_word_5 = source->corner_b.z;
  corner_word_6 = source->corner_c.x;
  piece[24] = source->unknown_0;
  piece[25] = corner_word_1;
  piece[26] = corner_word_2;
  piece[27] = corner_word_3;
  piece[28] = corner_word_4;
  piece[29] = corner_word_5;
  piece[30] = corner_word_6;
  corner_word_8 = source->corner_c.z;
  corner_word_9 = source->normal.x;
  corner_word_10 = source->normal.y;
  corner_word_11 = source->normal.z;
  piece[31] = source->corner_c.y;
  piece[32] = corner_word_8;
  piece[33] = corner_word_9;
  piece[34] = corner_word_10;
  piece[35] = corner_word_11;
  SoftwareRenderer_DrawTriangle((Triangle *)piece, renderer, bitmap, pixels, depth_buffer, texture);
}

void SoftwareRenderer_DrawTintedAlphaSpans(TriangleGradients *gradients, LeftEdge *left_edge, RightEdge *right_edge,
                                           Texture19 *texture, unsigned short *pixels, int renderer,
                                           unsigned short *depth_buffer, Bitmap5 *bitmap) {
  int pitch;
  short *texels;
  unsigned char *alphas;
  int x_step;
  int x;
  int row;
  int width;
  int right_x_step;
  int depth_step;
  int u_step;
  int v_step;
  int w_step;
  int u_edge_step;
  int v_edge_step;
  int w_edge_step;
  int depth_edge_step;
  int edge_u;
  int edge_v;
  int edge_w;
  int tint_red;
  int tint_green;
  int tint_blue;
  int edge_depth;
  int u_shift;
  int lines_left;
  int v_shift;
  int u_mask;
  int v_mask;
  int offset;
  unsigned short *pixel;
  unsigned short *depth_pixel;
  int next_width;
  int pixel_count;
  int u;
  int w;
  int v;
  int texel_index;
  int depth;
  unsigned short texel;
  int green;
  int red;
  unsigned int inverse_alpha;
  int coarse_inverse_alpha;
  int blue;

  pitch = bitmap->pitch;
  texels = texture->texels;
  alphas = texture->alphas;
  x_step = left_edge->left_x_step;
  x = left_edge->left_x;
  row = left_edge->unknown_8 * pitch;
  width = right_edge->unknown_0 - x;
  right_x_step = right_edge->right_x_step;
  depth_step = gradients->depth_step;
  u_step = gradients->u_over_w_step;
  v_step = gradients->v_over_w_step;
  w_step = gradients->inv_w_step;
  u_edge_step = left_edge->u_row_step;
  v_edge_step = left_edge->v_row_step;
  w_edge_step = left_edge->left_inv_w_step;
  depth_edge_step = left_edge->left_depth_step;
  edge_u = left_edge->left_u_over_w;
  edge_v = left_edge->left_v_over_w;
  edge_w = left_edge->left_inv_w;
  tint_red = left_edge->left_red;
  tint_green = left_edge->left_green;
  tint_blue = left_edge->left_blue;
  edge_depth = left_edge->left_depth;
  u_shift = texture->u_shift;
  lines_left = left_edge->unknown_c - 1;
  v_shift = texture->v_shift;
  u_mask = texture->u_mask;
  v_mask = texture->v_mask;
  if (lines_left == -1) {
    return;
  }
  do {
    offset = row + (x >> 16);
    pixel = &pixels[offset];
    depth_pixel = &depth_buffer[offset];
    next_width = width + (right_x_step - x_step);
    pixel_count = ((width + 65535) >> 16) - 1;
    u = edge_u;
    w = edge_w;
    v = edge_v;
    depth = edge_depth;
    for (; pixel_count != -1; pixel_count--) {
      texel_index = ((v / w * 0x10000 >> u_shift) & u_mask) + ((short)(u / w) >> v_shift & v_mask);
      if (*depth_pixel > depth) {
        texel = texels[texel_index];
        green = ((unsigned int)((tint_green + 32767) << 8) >> 26) * ((unsigned int)(texel * 0x200000) >> 26) >> 6;
        red = ((unsigned int)((tint_red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5;
        inverse_alpha = 255 - alphas[texel_index];
        coarse_inverse_alpha = inverse_alpha >> 3;
        blue = ((unsigned int)((tint_blue + 32767) << 8) >> 27) * (texel & 31) >> 5;
        *(short *)pixel =
            (short)(((unsigned int)*pixel >> 11) * coarse_inverse_alpha + (red * 32 - red) >> 5 << 11) |
            (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) + (green * 64 - green) >> 6 << 5) |
            (short)((unsigned int)((*pixel & 31) * coarse_inverse_alpha + (blue * 32 - blue)) >> 5);
        *(short *)depth_pixel = depth;
      }
      pixel = &pixel[1];
      u += u_step;
      depth_pixel = &depth_pixel[1];
      v += v_step;
      w += w_step;
      depth += depth_step;
    }
    x += x_step;
    row += pitch;
    edge_u += u_edge_step;
    edge_v += v_edge_step;
    edge_w += w_edge_step;
    edge_depth += depth_edge_step;
    lines_left--;
    width = next_width;
  } while (lines_left != -1);
}

void TriangleGradients::DrawTranslucentSpans(LeftEdge *left_edge, RightEdge *right_edge, Pistol *texture,
                                             Pixels *pixels, int renderer, DepthBuffer *depth_buffer, Bitmap6 *bitmap) {
  int pitch;
  short *texels;
  int x_step;
  int width;
  int right_x_step;
  int u_step;
  int depth_step;
  int v_step;
  int u_edge_step;
  int v_edge_step;
  int depth_edge_step;
  int *edge_depth;
  EdgeCoordinates *edge_coordinates;
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
  int x;
  int row;
  int edge_u;
  int edge_v;
  int span_depth;
  int lines_left;
  int offset;
  DepthBuffer *depth_row;
  int next_width;
  int pixel_count;
  unsigned short last_depth;
  int half_count;
  unsigned short middle_depth;
  int is_visible;
  unsigned short *depth_pixel;
  int remaining;
  int u;
  int pixel_address;
  int depth;
  int v;
  unsigned int new_depth;
  int reciprocal;
  unsigned short texel;
  int red;
  int green;
  int blue;

  pitch = bitmap->pitch;
  texels = (short *)texture->texels;
  x_step = left_edge->left_x_step;
  width = right_edge->unknown_0 - left_edge->left_x;
  right_x_step = right_edge->right_x_step;
  u_step = u_over_w_step;
  depth_step = this->depth_step;
  v_step = v_over_w_step;
  u_edge_step = left_edge->u_row_step;
  v_edge_step = left_edge->v_row_step;
  depth_edge_step = left_edge->left_depth_step;
  edge_depth = &left_edge->left_depth;
  edge_coordinates = (EdgeCoordinates *)&edge_depth[4];
  u_shift = texture->v_shift;
  v_shift = texture->u_shift;
  u_mask = texture->v_mask;
  v_mask = texture->u_mask;
  x = left_edge->left_x - x_step;
  row = left_edge->unknown_8 * pitch - pitch;
  edge_u = edge_coordinates->edge_u - u_edge_step;
  edge_v = edge_coordinates->edge_v - v_edge_step;
  span_depth = *edge_depth - depth_edge_step;
  lines_left = left_edge->unknown_c - 1;
  if (lines_left == -1) {
    return;
  }
  do {
    x += x_step;
    row += pitch;
    edge_u += u_edge_step;
    edge_v += v_edge_step;
    span_depth += depth_edge_step;
    offset = row + (x >> 16);
    depth_row = (DepthBuffer *)((int)depth_buffer + offset * 2);
    next_width = width + (right_x_step - x_step);
    pixel_count = (width + 65535) >> 16;
    if (pixel_count != 0) {
      if (pixel_count > 3) {
        last_depth = *(short *)((int)depth_row + pixel_count * 2 - 2);
        is_visible = 0;
        if (depth_row->unknown_0 <= span_depth >> 16) {
          is_visible = 1;
        }
        half_count = pixel_count >> 1;
        middle_depth = *(short *)((int)depth_row + half_count * 2 - 2);
        if (last_depth <= (depth_step * pixel_count + span_depth) >> 16) {
          is_visible = 1;
        }
        if (middle_depth > (depth_step * half_count + span_depth) >> 16 && is_visible == 0) {
          goto next_line;
        }
      }
      depth_pixel = (unsigned short *)((int)depth_row - 2);
      remaining = pixel_count - 1;
      u = edge_u - u_step;
      pixel_address = (int)pixels + offset * 2 - 2;
      depth = span_depth - depth_step;
      v = edge_v - v_step;
      do {
        new_depth = (unsigned int)((depth >> 16) * 0x10000) >> 16;
        u += u_step;
        depth += depth_step;
        v += v_step;
        depth_pixel = &depth_pixel[1];
        pixel_address += 2;
        if (*depth_pixel < new_depth) {
          reciprocal = *(int *)(reciprocal_table + new_depth * 4);
          texel = texels[((int)((long long)v * (long long)reciprocal >> 15) >> u_shift & u_mask) +
                         ((int)((long long)u * (long long)reciprocal >> 15) >> 16 >> v_shift & v_mask)];
          red = (unsigned int)texel >> 8 & 0xfffff8;
          green = (unsigned int)texel >> 3 & 248;
          blue = (unsigned int)(texel * 0x8000000) >> 24;
          *(short *)pixel_address =
              (short)(((int)(((unsigned int)*(unsigned short *)pixel_address >> 8 & 0xfffff8) * 128 +
                             (red * 128 - red)) >>
                           8 &
                       248)
                      << 8) |
              (short)(((int)(((unsigned int)*(unsigned short *)pixel_address >> 3 & 248) * 128 +
                             (green * 128 - green)) >>
                           8 &
                       248)
                      << 3) |
              (short)((unsigned int)((int)(((unsigned int)(*(unsigned short *)pixel_address * 0x8000000) >> 24) * 128 +
                                           (blue * 128 - blue)) >>
                                     8) >>
                      3) &
                  31;
          *(short *)depth_pixel = new_depth;
        }
        remaining--;
      } while (remaining != -1);
    }
  next_line:;
    lines_left--;
    width = next_width;
  } while (lines_left != -1);
}

// Splits one triangle into two halves of left and right edges and fills the lines between them.
void SoftwareRenderer_DrawTriangle(Triangle *triangle, Renderer2 *renderer, int *bitmap, int pixels, int depth_buffer,
                                   int texture) {
  Gradients gradients;
  IDisplay_app long_edge;
  IDisplay_app top_edge;
  IDisplay_app bottom_edge;
  int first_y;
  int third_y;
  int second_y;
  int area;
  int top_index;
  int bottom_index;
  int middle_index;
  int top_height;
  IDisplay_app *left_edge;
  IDisplay_app *right_edge;
  int is_long_edge_right;
  int bottom_height;
  IDisplay_app *lower_left_edge;
  IDisplay_app *lower_right_edge;

  first_y = triangle->first_y;
  third_y = triangle->third_y;
  second_y = triangle->second_y;
  area = (triangle->unknown_30 - triangle->unknown_60) * (first_y - third_y) -
         (triangle->unknown_0 - triangle->unknown_60) * (second_y - third_y);
  if (area == 0) {
    return;
  }
  TriangleGradients_Create((TriangleGradients *)&gradients, triangle, renderer);
  if (first_y < second_y) {
    if (third_y < first_y) {
      top_index = 1;
      bottom_index = 2;
      middle_index = 0;
    } else {
      if (second_y >= third_y) {
        area = -area;
        top_index = 1;
        middle_index = 2;
      } else {
        top_index = 2;
        middle_index = 1;
      }
      bottom_index = 0;
    }
  } else if (third_y < second_y) {
    area = -area;
    top_index = 0;
    bottom_index = 2;
    middle_index = 1;
  } else {
    if (first_y >= third_y) {
      top_index = 0;
      middle_index = 2;
    } else {
      area = -area;
      top_index = 2;
      middle_index = 0;
    }
    bottom_index = 1;
  }
  renderer->set_up_edge(&long_edge, &gradients, triangle, bottom_index, top_index);
  renderer->set_up_edge(&top_edge, &gradients, triangle, bottom_index, middle_index);
  renderer->set_up_edge(&bottom_edge, &gradients, triangle, middle_index, top_index);
  if (area < 0) {
    left_edge = &long_edge;
    right_edge = &top_edge;
    is_long_edge_right = 0;
  } else {
    left_edge = &top_edge;
    right_edge = &long_edge;
    is_long_edge_right = 1;
  }
  top_height = top_edge.top_height;
  left_edge->top_height = top_height;
  if (top_height != 0) {
    renderer->draw_spans(&gradients, left_edge, right_edge, texture, pixels, renderer, depth_buffer, bitmap);
  }
  long_edge.unknown_0 = long_edge.unknown_4 * top_height + long_edge.unknown_0;
  long_edge.unknown_8 += top_height;
  renderer->advance_edge(&long_edge, top_height);
  bottom_height = bottom_edge.top_height;
  if (is_long_edge_right == 0) {
    lower_left_edge = &long_edge;
    lower_right_edge = &bottom_edge;
  } else {
    lower_left_edge = &bottom_edge;
    lower_right_edge = &long_edge;
  }
  lower_left_edge->top_height = bottom_height;
  if (bottom_height == 0) {
    return;
  }
  renderer->draw_spans(&gradients, lower_left_edge, lower_right_edge, texture, pixels, renderer, depth_buffer, bitmap);
}

void SoftwareRenderer::FillRect(int left, int top, int right, int bottom, int red, int green, int blue, int alpha) {
  int box[4];
  SoftwareRenderer *self_renderer;

#ifdef PC
  View_FitBox(&left, &top, &right, &bottom);
  Box_FromCorners((Box *)box, left, top, right, bottom);
#else
  Box_FromCorners((Box *)box, left, top, right, bottom);
#endif
  self_renderer = this;
  BlendRect((signed char)alpha << 24 |
                (unsigned int)((unsigned char)blue << 16 |
                               (unsigned short)((short)(signed char)green << 8 | (unsigned char)red)),
            (unsigned short *)self_renderer->GetViewMatrix(), (int)width, height, *box, box[1], box[2], box[3]);
}

void SoftwareRenderer_FillSpans(int unused, LeftEdge *left_edge, RightEdge *right_edge, unsigned short *pixels,
                                int unused_a, int unused_b, Entity *target) {
  int stride;
  int rows_left;
  int left_step;
  int left_x;
  int row_offset;
  int right_step;
  int span_width;
  int red_value;
  int green_value;
  int blue_value;
  int alpha_value;
  unsigned short *pixel;
  int pixels_left;
  unsigned int inverse_alpha;
  int blue;
  int green;
  int red;
  int blend;

  stride = target->state_id;
  rows_left = left_edge->unknown_c - 1;
  left_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * stride;
  right_step = right_edge->right_x_step;
  span_width = right_edge->unknown_0 - left_x;
  red_value = left_edge->left_red;
  green_value = left_edge->left_green;
  blue_value = left_edge->left_blue;
  alpha_value = left_edge->alpha_value;
  if (rows_left == -1) {
    return;
  }
  do {
    pixel = &pixels[row_offset + (left_x >> 16)];
    pixels_left = ((span_width + 65535) >> 16) - 1;
    span_width += right_step - left_step;
    inverse_alpha = 255 - ((alpha_value + 32767) >> 16);
    blue = (unsigned int)((blue_value + 32767) << 8) >> 27;
    green = (unsigned int)((green_value + 32767) << 8) >> 26;
    red = (unsigned int)((red_value + 32767) << 8) >> 27;
    blend = inverse_alpha >> 3;
    while (pixels_left != -1) {
      pixels_left--;
      *(short *)pixel =
          (short)(((unsigned int)*pixel >> 11) * blend + (red * 32 - red) >> 5 << 11) |
          (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) + (green * 64 - green) >> 6 << 5) |
          (short)((unsigned int)((*pixel & 31) * blend + (blue * 32 - blue)) >> 5);
      pixel = &pixel[1];
    }
    rows_left--;
    left_x += left_step;
    row_offset += stride;
  } while (rows_left != -1);
}

// Works out how brightly each vertex is lit.
int SoftwareRenderer_LightVertices(Renderer7 *renderer) {
  Lighting lighting;
  unsigned int ambient_light_index;
  AmbientLight *ambient_light;
  unsigned int color_index;
  int first_emission;
  int first_byte;
  unsigned char *color;
  int second_emission;
  int second_byte;
  int third_emission;
  int third_byte;
  int first_ambient;
  int second_ambient;
  int third_ambient;
  unsigned int vertex_index;
  unsigned int light_index;
  Vertices2 *vertex;
  unsigned char *vertex_color;
  AmbientLight *light;
  int scaled_x;
  int scaled_y;
  int scaled_z;
  int distance_squared;
  int tenth_high;
  unsigned int tenth;
  unsigned int attenuation;
  unsigned int attenuation_scaled;
  int inverse_remainder;
  unsigned int inverse_attenuation;
  Vec3 *normal;
  int facing;
  int shininess;
  int half_facing;
  int scaled_attenuation;
  int first_diffuse;
  int first_sum;
  int second_diffuse;
  int second_sum;
  int third_diffuse;
  int third_sum;
  signed char first_clamped;
  signed char second_clamped;
  signed char third_clamped;

  lighting.unknown_10 = 0;
  lighting.unknown_14 = 0;
  lighting.unknown_18 = 0;
  lighting.unknown_1c = 0;
  ambient_light_index = 0;
  for (;;) {
    if (*(int *)((int)renderer + ambient_light_index * 4 + 24) != 0) {
      ambient_light = (AmbientLight *)((int)renderer + ambient_light_index * 92);
      lighting.unknown_18 = (unsigned int)((lighting.unknown_10 + ambient_light->unknown_3e88) * 32768) >> 15;
      lighting.unknown_14 = (unsigned int)((lighting.unknown_14 + ambient_light->unknown_3e8c) * 32768) >> 15;
      lighting.unknown_10 = (unsigned int)((lighting.unknown_18 + ambient_light->unknown_3e90) * 32768) >> 15;
      lighting.unknown_1c = (unsigned int)((lighting.unknown_1c + ambient_light->unknown_3e94) * 32768) >> 15;
    }
    if (ambient_light_index < 0xffffffff) {
      break;
    }
    ambient_light_index++;
  }
  color_index = 0;
  if (renderer->vertex_count != 0) {
    do {
      first_emission = (renderer->unknown_3ec0 >> 1) * (renderer->unknown_3e38 >> 1) >> 14;
      first_byte = (unsigned int)(first_emission * 65280) >> 24;
      color = &renderer->vertices[color_index].vertex_color;
      *color = (signed char)first_byte;
      second_emission = (renderer->unknown_3ec4 >> 1) * (renderer->unknown_3e34 >> 1) >> 14;
      second_byte = (unsigned int)(second_emission * 65280) >> 24;
      color[1] = (signed char)second_byte;
      third_emission = (renderer->unknown_3ec8 >> 1) * (renderer->unknown_3e30 >> 1) >> 14;
      third_byte = (unsigned int)(third_emission * 65280) >> 24;
      color[2] = (signed char)third_byte;
      first_ambient = (lighting.unknown_10 >> 1) * (renderer->unknown_3e38 >> 1) >> 14;
      *color = (signed char)first_byte | (signed char)((first_ambient * 256 - first_ambient) >> 16);
      second_ambient = (lighting.unknown_14 >> 1) * (renderer->unknown_3e34 >> 1) >> 14;
      color[1] = (signed char)second_byte | (signed char)((second_ambient * 256 - second_ambient) >> 16);
      third_ambient = (lighting.unknown_18 >> 1) * (renderer->unknown_3e30 >> 1) >> 14;
      color[2] = (signed char)third_byte | (signed char)((third_ambient * 256 - third_ambient) >> 16);
      color_index++;
    } while (renderer->vertex_count > color_index);
  }
  if (renderer->is_lighting_enabled == 0) {
    return renderer->is_lighting_enabled;
  }
  if (renderer->vertex_count == 0) {
    return 64;
  }
  lighting.unknown_20 = 1;
  vertex_index = 0;
  do {
    light_index = 0;
    for (;;) {
      if (*(int *)((int)renderer + light_index * 4 + 24) != 0) {
        vertex = &renderer->vertices[vertex_index];
        vertex_color = &vertex->vertex_color;
        light = (AmbientLight *)((int)renderer + light_index * 92);
        lighting.unknown_0 = light->unknown_3e68 - renderer->vertices[vertex_index].unknown_0;
        lighting.unknown_4 = light->unknown_3e6c - renderer->vertices[vertex_index].unknown_4;
        lighting.new_z = light->unknown_3e70 - renderer->vertices[vertex_index].unknown_8;
        scaled_x = lighting.unknown_0 >> 6;
        scaled_y = lighting.unknown_4 >> 6;
        scaled_z = lighting.new_z >> 6;
        distance_squared =
            ((scaled_x * scaled_x >> 10) + (scaled_y * scaled_y >> 10) + (scaled_z * scaled_z >> 10)) * 64;
        tenth_high = (int)(1717986919LL * (long long)distance_squared >> 32) >> 2;
        tenth = distance_squared / 10;
        if (tenth_high == tenth_high >> 31) {
          tenth = 1;
        }
        attenuation = (lighting.unknown_20 * (tenth >> 6) >> 10) * 64 + 0x10000;
        if (attenuation == 0) {
          inverse_attenuation = 0x10000;
          inverse_remainder = 0x10000;
        } else {
          if (attenuation < 4096) {
            attenuation = 4096;
          }
          attenuation_scaled = attenuation >> 12;
          inverse_remainder = 0x100000 % attenuation_scaled;
          inverse_attenuation = 0x100000 / attenuation_scaled;
        }
        Vector_Normalize(&lighting, inverse_remainder);
        normal = (Vec3 *)((int)renderer->normals + vertex_index * 48);
        facing = ((*(int *)((int)renderer->normals + vertex_index * 48) >> 1) * (lighting.unknown_0 >> 1) >> 14) +
                 ((normal->y >> 1) * (lighting.unknown_4 >> 1) >> 14) +
                 ((normal->z >> 1) * (lighting.new_z >> 1) >> 14);
        shininess = renderer->shininess;
        if (facing < 0) {
          facing = 0;
        }
        half_facing = facing >> 1;
        scaled_attenuation = inverse_attenuation >> 6;
        first_diffuse = ((unsigned int)(scaled_attenuation *
                                        ((half_facing * (shininess >> 1) >> 15) * (light->unknown_3ea8 >> 1) >> 20)) >>
                         10) *
                        64;
        first_sum = *vertex_color + ((first_diffuse * 256 - first_diffuse) >> 16);
        first_clamped = (signed char)first_sum;
        if (first_sum > 255) {
          first_clamped = -1;
        }
        *(signed char *)vertex_color = first_clamped;
        second_diffuse =
            ((unsigned int)(scaled_attenuation *
                            ((half_facing * (renderer->unknown_3e54 >> 1) >> 15) * (light->unknown_3ea4 >> 1) >> 20)) >>
             10) *
            64;
        second_sum = vertex->second_clamped + ((second_diffuse * 256 - second_diffuse) >> 16);
        second_clamped = (signed char)second_sum;
        if (second_sum > 255) {
          second_clamped = -1;
        }
        *(signed char *)&vertex->second_clamped = second_clamped;
        third_diffuse =
            ((unsigned int)(scaled_attenuation *
                            ((half_facing * (renderer->unknown_3e50 >> 1) >> 15) * (light->unknown_3ea0 >> 1) >> 20)) >>
             10) *
            64;
        third_sum = vertex->third_clamped + ((third_diffuse * 256 - third_diffuse) >> 16);
        third_clamped = (signed char)third_sum;
        if (third_sum > 255) {
          third_clamped = -1;
        }
        *(signed char *)&vertex->third_clamped = third_clamped;
      }
      if (light_index < 0xffffffff) {
        break;
      }
      light_index++;
    }
    vertex_index++;
  } while (renderer->vertex_count > vertex_index);
  return renderer->vertex_count;
}

// Unpacks vertex arrays into positions, colours, texture coordinates and normals
Renderer6 *SoftwareRenderer_LoadVertices(Renderer6 *renderer, int index_count, int index_type,
                                         unsigned short *indices) {
  int i;
  unsigned int short_index;
  unsigned int max_index;
  unsigned int byte_index;
  unsigned int vertex_count;
  int position_components;
  int default_position_stride;
  int has_colors;
  int color_stride;
  int has_normals;
  int has_texcoords;
  int texcoord_components;
  int texcoord_stride;
  int position_stride;
  int custom_normal_stride;
  int normal_stride;
  int custom_color_stride;
  int custom_texcoord_stride;
  PositionSource *position_source;
  ColorSource *color_source;
  TexcoordSource *texcoord_source;
  Vec3 *normal_source;
  Positions *positions;
  int type_offset;
  int type_check;
  signed char is_supported_type;
  Normals *normals;
  unsigned int vertex_number;
  Positions *vertex;
  int alpha_bits;
  int red_bits;
  int green_bits;
  Normals *normal;
  Normals *default_normal;
  TexcoordSource *next_texcoord;

  i = index_count - 1;
  switch (index_type) {
  case 5123:
    max_index = 0;
    if (i < 0) {
      break;
    }
    do {
      short_index = indices[i];
      if (short_index > max_index) {
        max_index = short_index;
      }
      i--;
    } while (i >= 0);
    break;
  case 5121:
    max_index = 0;
    if (i < 0) {
      break;
    }
    do {
      byte_index = *(unsigned char *)((int)indices + i);
      if (byte_index > max_index) {
        max_index = byte_index;
      }
      i--;
    } while (i >= 0);
    break;
  default:
    max_index = 0;
    break;
  }
  if (max_index >= renderer->unknown_54 >> 1) {
    return renderer;
  }
  vertex_count = (max_index + 1) << 16 >> 16;
  renderer->vertex_count = vertex_count;
  position_components = renderer->position_components;
  default_position_stride = position_components * 4 & 255;
  has_colors = renderer->has_colors;
  color_stride = 0;
  if (has_colors != 0) {
    color_stride = (unsigned int)(renderer->unknown_74 * 0x4000000) >> 24;
  }
  has_normals = renderer->has_normals;
  normal_stride = 0;
  if (has_normals != 0) {
    normal_stride = 12;
  }
  has_texcoords = renderer->has_texcoords;
  texcoord_stride = 0;
  if (has_texcoords != 0) {
    texcoord_components = renderer->texcoord_components;
    texcoord_stride = (unsigned int)(texcoord_components * 0x4000000) >> 24;
  }
  position_stride = renderer->position_stride;
  if (position_stride == 0) {
    position_stride = default_position_stride;
  }
  if (has_normals != 0) {
    custom_normal_stride = renderer->custom_normal_stride;
    if (custom_normal_stride == 0) {
      custom_normal_stride = normal_stride;
    }
    normal_stride = custom_normal_stride & 255;
  }
  if (has_colors != 0) {
    custom_color_stride = renderer->custom_color_stride;
    if (custom_color_stride == 0) {
      custom_color_stride = color_stride;
    }
    color_stride = custom_color_stride & 255;
  }
  if (has_texcoords != 0) {
    custom_texcoord_stride = renderer->custom_texcoord_stride;
    if (custom_texcoord_stride == 0) {
      custom_texcoord_stride = texcoord_stride;
    }
    texcoord_stride = custom_texcoord_stride & 255;
  }
  position_source = renderer->position_source;
  color_source = renderer->color_source;
  texcoord_source = renderer->texcoord_source;
  normal_source = renderer->normal_source;
  positions = renderer->positions;
  type_offset = index_type - 5120;
  type_check = type_offset - 1;
  is_supported_type = type_check == 0;
  normals = renderer->normals;
  if (type_check != 0) {
    type_check = index_type - 5120;
  }
  if (type_offset != 1) {
    is_supported_type = type_check == 3;
  }
  if (!is_supported_type) {
    return renderer;
  }
  if (vertex_count != 0) {
    vertex_number = 0;
    do {
      positions[vertex_number].unknown_0 = position_source->unknown_0;
      vertex = &positions[vertex_number];
      vertex->unknown_4 = position_source->unknown_4;
      if (position_components == 4) {
        vertex->unknown_8 = position_source->unknown_8;
        vertex->unknown_c = position_source->unknown_c;
      } else if (position_components == 3) {
        vertex->unknown_8 = position_source->unknown_8;
        vertex->unknown_c = 0x10000;
      } else {
        vertex->unknown_8 = 0;
        vertex->unknown_c = 0x10000;
      }
      position_source = (PositionSource *)((int)position_source + (position_stride & 255));
      if (renderer->has_colors == 0) {
        vertex->alpha_bits = -1;
      } else {
        alpha_bits = (color_source->unknown_0 * 256 - color_source->unknown_0) >> 16 << 16;
        vertex->alpha_bits = alpha_bits;
        red_bits = alpha_bits | (color_source->unknown_4 * 256 - color_source->unknown_4) >> 16 << 8;
        vertex->alpha_bits = red_bits;
        green_bits = red_bits | (color_source->unknown_8 * 256 - color_source->unknown_8) >> 16;
        vertex->alpha_bits = green_bits;
        vertex->alpha_bits = green_bits | (color_source->unknown_c * 256 - color_source->unknown_c) >> 16 << 24;
        color_source = (ColorSource *)((int)color_source + color_stride);
      }
      if (renderer->has_normals != 0) {
        normals[vertex_number].unknown_0 = normal_source->x;
        normal = &normals[vertex_number];
        normal->unknown_4 = normal_source->y;
        normal->unknown_8 = normal_source->z;
        normal->unknown_c = 0x10000;
        normal_source = (Vec3 *)((int)normal_source + normal_stride);
      } else {
        normals[vertex_number].unknown_0 = renderer->unknown_3df0;
        default_normal = &normals[vertex_number];
        default_normal->unknown_4 = renderer->unknown_3df4;
        default_normal->unknown_8 = renderer->unknown_3df8;
        default_normal->unknown_c = 0x10000;
      }
      if (renderer->has_texcoords != 0) {
        vertex->unknown_14 = (texcoord_source->unknown_0 * 256 - texcoord_source->unknown_0) >> 16;
        next_texcoord = (TexcoordSource *)((int)texcoord_source + texcoord_stride);
        vertex->unknown_18 = (texcoord_source->unknown_4 * 256 - texcoord_source->unknown_4) >> 16;
        texcoord_source = next_texcoord;
      } else {
        vertex->unknown_14 = renderer->unknown_3dfc;
        vertex->unknown_18 = renderer->unknown_3e00;
      }
      vertex_number++;
    } while (vertex_number < vertex_count);
  }
  MEMSET(renderer->unknown_98, 0, renderer->unknown_5c * 4);
  return (Renderer6 *)MEMSET(renderer->unknown_9c, 0, *(int *)&renderer->unknown_54 * 4);
}

void TexturedQuad::SetEightValues(int value_a, int value_b, int value_c, int value_d, int value_e, int value_f,
                                  int value_g, int value_h) {
  AT(int, this, 192) = value_a;
  v_top = value_b;
  u_right = value_c;
  v_bottom = (int)(Display *)value_d;
  u_far_right = (int)(DeviceBitmap *)value_e;
  screen_width = (int)(CameraNode *)value_f;
  u_far_right_2 = value_g;
  this->value_h = value_h;
}

void SoftwareRenderer_TransformVertices(Renderer4 *renderer) {
  Matrix *matrix;
  int vertex_index;
  int x;
  ClipPoint *vertex;
  int y;
  int z;
  int row_y_of_x;
  int row_y_of_y;
  int row_y_of_z;
  RowW *row_w;
  int row_z_of_x;
  int row_z_of_y;
  int row_z_of_z;
  RowLast *row_last;
  unsigned short vertex_count;
  unsigned int normal_index;
  int normal_x;
  Vec3 *normal;
  int normal_y;
  int normal_z;
  int normal_y_of_x;
  int normal_y_of_y;
  int normal_y_of_z;
  int normal_z_of_x;
  int normal_z_of_y;
  int normal_z_of_z;

  matrix = &renderer->matrix_stack[renderer->matrix_depth];
  if (renderer->vertex_count != 0) {
    vertex_index = 0;
    do {
      x = (int)renderer->vertices[vertex_index].x >> 6;
      vertex = &renderer->vertices[vertex_index];
      y = vertex->y >> 6;
      z = vertex->z >> 6;
      row_y_of_x = matrix->m;
      row_y_of_y = matrix->scale_y;
      row_y_of_z = matrix->m_4;
      row_w = (RowW *)matrix->m_5;
      row_z_of_x = matrix->m_2;
      row_z_of_y = matrix->sin_x;
      row_z_of_z = matrix->depth_scale;
      row_last = (RowLast *)matrix->z;
      renderer->vertices[vertex_index].x =
          (ClipVertex *)&((S5363 *)matrix->x)[(x * ((int)AT(TrackEntries *, matrix, 0) >> 6) >> 10) +
                                              (y * (matrix->m_3 >> 6) >> 10) + (z * (matrix->last_row >> 6) >> 10)];
      renderer->vertices[vertex_index].y =
          (int)&row_w[(x * (row_y_of_x >> 6) >> 10) + (y * (row_y_of_y >> 6) >> 10) + (z * (row_y_of_z >> 6) >> 10)];
      renderer->vertices[vertex_index].z =
          (int)&row_last[(x * (row_z_of_x >> 6) >> 10) + (y * (row_z_of_y >> 6) >> 10) + (z * (row_z_of_z >> 6) >> 10)];
      renderer->vertices[vertex_index].w = 0x10000;
      vertex_index++;
    } while (renderer->vertex_count > vertex_index);
  }
  if (renderer->is_lighting_enabled != 0) {
    vertex_count = *(short *)&renderer->vertex_count;
    normal_index = 0;
    if (vertex_count != 0) {
      do {
        normal_x = *(int *)((int)renderer->normals + normal_index * 48) >> 6;
        normal = (Vec3 *)((int)renderer->normals + normal_index * 48);
        normal_y = normal->y >> 6;
        normal_z = normal->z >> 6;
        normal_y_of_x = matrix->m;
        normal_y_of_y = matrix->scale_y;
        normal_y_of_z = matrix->m_4;
        normal_z_of_x = matrix->m_2;
        normal_z_of_y = matrix->sin_x;
        normal_z_of_z = matrix->depth_scale;
        *(int *)((int)renderer->normals + normal_index * 48) =
            ((normal_x * ((int)AT(TrackEntries *, matrix, 0) >> 6) >> 10) + (normal_y * (matrix->m_3 >> 6) >> 10) +
             (normal_z * (matrix->last_row >> 6) >> 10)) *
            64;
        *(int *)((int)renderer->normals + normal_index * 48 + 4) =
            ((normal_x * (normal_y_of_x >> 6) >> 10) + (normal_y * (normal_y_of_y >> 6) >> 10) +
             (normal_z * (normal_y_of_z >> 6) >> 10)) *
            64;
        *(int *)((int)renderer->normals + normal_index * 48 + 8) =
            ((normal_x * (normal_z_of_x >> 6) >> 10) + (normal_y * (normal_z_of_y >> 6) >> 10) +
             (normal_z * (normal_z_of_z >> 6) >> 10)) *
            64;
        normal_index++;
      } while (renderer->vertex_count > normal_index);
      return;
    }
  }
}

void SoftwareRenderer_Destroy(SoftwareRenderer *renderer, int free_memory) {
  BrewHelpers *unused_result;
  Textures **textures;
  Textures **cleared;

  AT(MethodTable *, renderer, 0) = (MethodTable *)SoftwareRenderer_methods;
  if (renderer->frame_buffer != 0) {
    unused_result = (BrewHelpers *)GET_HELPER();
    unused_result->free(renderer->frame_buffer);
  }
  AT(MethodTable *, renderer, 0) = (MethodTable *)RendererBase_methods;
  renderer->item_array_2.Destroy(0);
  renderer->item_array.Destroy(0);
  renderer->string_array_2.Destroy(0);
  renderer->unknown_48.unknown_14.Destroy(0);
  renderer->unknown_48.unknown_0 = (int)ColourArray_methods;
  textures = (Textures **)renderer->unknown_48.textures;
  cleared = NULL;
  if (textures != NULL) {
    textures = (Textures **)FREE(textures);
    renderer->unknown_48.textures = (int)cleared;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)renderer);
    return;
  }
  return;
}

void TriangleBuffer::Destroy2(int should_free) {
  Matrix *matrices;

  if (transformed_vertex != NULL) {
    operator delete[](transformed_vertex);
  }
  if (unknown_14 != 0) {
    operator delete[]((void *)unknown_14);
  }
  if (unknown_60 != 0) {
    operator delete[]((void *)unknown_60);
  }
  if (clip_flags != 0) {
    operator delete[]((void *)clip_flags);
  }
  Matrix_Destroy(&unknown_64, 0);
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

RenderState *Render_Disable(int capability) {
  RenderState *context;
  RenderState *entry;
  int state_index;

  context = ((GameEngine *)NULL)->GetInstance()->context;
  if (capability == 8) {
    context->unknown_10 = 0;
    state_index = 8;
  } else {
    if (capability > 8) {
      if (capability - 2048 == 836) {
        context->unknown_c = 0;
        return context;
      }
      if (capability == 2896) {
        context->unknown_1c = 0;
      }
      return context;
    }
    if (capability == 0) {
      entry = (RenderState *)((int)context + capability * 4);
      entry->unknown_18 = 0;
      return entry;
    }
    if (capability == 1) {
      context->smooth = 0;
      state_index = 1;
    } else {
      if (capability != 4) {
        return context;
      }
      context->unknown_4 = 0;
      state_index = 0;
    }
  }
  return context->SelectRoutines(state_index, 0);
}

RenderState *Render_DisableClientState(int capability) {
  RenderState *context;

  context = ((GameEngine *)NULL)->GetInstance()->context;
  if (capability == 1) {
    context->unknown_28 = 0;
  } else if (capability == 2) {
    context->draw_enabled = 0;
  } else if (capability == 4) {
    context->unknown_34 = 0;
  } else if (capability == 8) {
    context->unknown_2c = 0;
  }
  return context;
}

void Render_DrawElements(int mode, int count, int type, TriangleIndex *indices) {
  RenderState *context;
  SoftwareRenderer *renderer;
  unsigned int vertex_count;

  context = ((GameEngine *)NULL)->GetInstance()->context;
  renderer = (SoftwareRenderer *)(Level *)((GameEngine *)NULL)->GetInstance()->renderer;
  if (context->unknown_28 == 0) {
    return;
  }
  if (type - 5120 != 1) {
    if (type - 5120 != 3) {
      return;
    }
  }
  vertex_count = context->unknown_3c.vertex_count;
  context->unknown_3c.type = type;
  if (vertex_count < (unsigned int)count) {
    count = vertex_count;
  }
  context->unknown_3c.mode = mode;
  context->unknown_3c.unknown_20 = count / 3;
  *(short *)&context->unknown_3c.count_2 = count;
  context->unknown_3c.triangle_index = indices;
  if (context->unknown_2c == 0) {
    return;
  }
  Renderer_DrawTexturedTriangles(context, count, indices, (SoftwareRenderer *)(RenderContext *)renderer);
}

int Render_IsTextureName(int name) {
  RenderState *context;
  unsigned int index;

  context = ((GameEngine *)NULL)->GetInstance()->context;
  index = 0;
  do {
    if (*(int *)((int)context + index * 60 + 16136) != name) {
      index++;
      continue;
    }
    return 1;
  } while (index < 100);
  return 0;
}

void Render_Rotate(unsigned int angle, int axis_x, int axis_y, int axis_z) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    Rotation rotation;
    Axis axis;
  } together;
  auto &rotation = together.rotation;
  auto &axis = together.axis;
#else
  Axis axis;
  Rotation rotation;
#endif
  int half_angle;
  int sine;
  int x_sign;
  unsigned int x_shifted;
  int two_x;
  int z_sign;
  int two_y;
  int two_y_sign;
  int cosine;
  MethodOwner *two_z;
  MethodOwner *two_z_copy;
  TwoZSign *two_z_sign;
  RenderContext *graphics;
  long long yz;
  long long xw;
  long long xx;
  long long zz;
  long long zw;
  long long yw;
  long long yy;
  long long z_half;
  long long y_half;
  long long quat_z;
  long long quat_y;
  long long quat_x;

  axis.axis_x = axis_x;
  axis.negated_y = (NegatedY *)axis_y;
  axis.sum_low = (SumLow *)axis_z;
  ((Vec3 *)&axis)->Normalize();
  half_angle = (int)(angle + (angle >> 31)) >> 1;
  sine = (int)((CameraNode *)half_angle)->FixedSin();
  *(int *)((int)&rotation + 80) = (int)((CameraNode *)half_angle)->FixedCos();
  quat_x = ((long long)axis.axis_x >> 1) * ((long long)sine >> 1) >> 14;
  quat_y = ((long long)(int)axis.negated_y >> 1) * ((long long)sine >> 1) >> 14;
  quat_z = ((long long)(int)axis.sum_low >> 1) * ((long long)sine >> 1) >> 14;
  x_sign = (int)quat_x >> 31;
  axis.x_sign = x_sign;
  axis.quat_x = quat_x;
  x_shifted = (unsigned int)quat_x >> 1 | (x_sign << 31);
  two_x = (x_shifted * 0x10000 >> 14) | (0x10000 * (x_sign >> 1) + x_shifted / 0x10000) << 18;
  y_half = (long long)(int)quat_y >> 1;
  z_sign = (int)quat_z >> 31;
  axis.z_sign = z_sign;
  axis.quat_z = quat_z;
  *(int *)((int)&rotation + 76) = (0x10000 * ((int)quat_y >> 31 >> 1) + (unsigned int)y_half / 0x10000) << 18 |
                                  (unsigned int)((int)y_half * 0x10000) >> 14;
  z_half = (long long)(int)quat_z >> 1;
  *(int *)((int)&rotation + 72) =
      (unsigned int)((int)z_half * 0x10000) >> 14 | (0x10000 * (z_sign >> 1) + (unsigned int)z_half / 0x10000) << 18;
  *(int *)&rotation.unknown_44 = ((long long)two_x >> 1) * ((long long)(int)quat_y >> 1) >> 14;
  rotation.unknown_40 = ((long long)two_x >> 1) * ((long long)(int)quat_z >> 1) >> 14;
  two_y = *(int *)((int)&rotation + 76);
  two_y_sign = two_y >> 31;
  axis.two_y = two_y;
  axis.two_y_sign = two_y_sign;
  *(long long *)&rotation.unknown_38 = (long long)two_y >> 1;
  yy = *(long long *)&rotation.unknown_38 * ((long long)(int)quat_y >> 1) >> 14;
  cosine = *(int *)((int)&rotation + 80);
  rotation.unknown_3c = two_y_sign >> 1;
  axis.cosine = cosine;
  axis.unknown_14 = cosine >> 31;
  yw = ((long long)rotation.unknown_3c << 32 | ((unsigned int)two_y >> 1 | (two_y_sign << 31))) *
           ((long long)cosine >> 1) >>
       14;
  two_z = (MethodOwner *)*(int *)((int)&rotation + 72);
  axis.direction_x = two_z;
  axis.two_zsign = (TwoZSign *)((int)two_z >> 31);
  *(long long *)&rotation.unknown_38 = (long long)(int)two_z >> 1;
  zw = *(long long *)&rotation.unknown_38 * ((long long)cosine >> 1) >> 14;
  two_z_copy = axis.direction_x;
  two_z_sign = axis.two_zsign;
  rotation.unknown_3c = (int)two_z_sign >> 1;
  zz = ((long long)rotation.unknown_3c << 32 | ((unsigned int)two_z_copy >> 1 | (int)two_z_sign << 31)) *
           ((long long)(int)quat_z >> 1) >>
       14;
  Matrix_Create((Matrix *)(CopyData *)&rotation);
  rotation.methods = 0x10000 - ((int)yy + (int)zz);
  rotation.unknown_4 = *(int *)&rotation.unknown_44 - (int)zw;
  rotation.unknown_8 = rotation.unknown_40 + (int)yw;
  rotation.unknown_c = 0;
  xx = ((long long)two_x >> 1) *
           ((long long)(axis.x_sign >> 1) << 32 | ((*(unsigned int *)&axis.quat_x >> 1) | (axis.x_sign << 31))) >>
       14;
  xw = ((long long)two_x >> 1) * ((long long)(axis.unknown_14 >> 1) << 32 |
                                  ((*(unsigned int *)&axis.cosine >> 1) | (axis.unknown_14 << 31))) >>
       14;
  yz = ((long long)(axis.two_y_sign >> 1) << 32 | ((*(unsigned int *)&axis.two_y >> 1) | (axis.two_y_sign << 31))) *
           ((long long)(axis.z_sign >> 1) << 32 | ((*(unsigned int *)&axis.quat_z >> 1) | (axis.z_sign << 31))) >>
       14;
  rotation.unknown_10 = (Block3 *)(*(int *)&rotation.unknown_44 + (int)zw);
  rotation.unknown_14 = 0x10000 - ((int)xx + (int)zz);
  rotation.unknown_18 = (int)yz - (int)xw;
  rotation.copy = NULL;
  rotation.unknown_20 = rotation.unknown_40 - (int)yw;
  rotation.unknown_24 = (int)yz + (int)xw;
  rotation.unknown_28 = 0x10000 - ((int)xx + (int)yy);
  rotation.unknown_2c = 0;
  rotation.unknown_3c = 0x10000;
  rotation.copy_2 = NULL;
  rotation.unknown_34 = 0;
  rotation.unknown_38 = 0;
  graphics = (RenderContext *)(int)((GameEngine *)(BaseEngine *)0)->GetInstance();
  ((Matrix *)((int)graphics->context->matrix_stack->modelview_stack +
              (int)graphics->context->matrix_stack->stack_data * 64))
      ->Multiply((Matrix *)&rotation);
  Matrix_Destroy((Matrix *)(CopyData *)&rotation, 0);
}

RenderState *Render_SetBlendFunction(int source, int destination, int unused_value) {
  RenderState *context;

  context = ((GameEngine *)NULL)->GetInstance()->context;
  context->blend_source = (signed char)source;
  context->blend_destination = (signed char)destination;
  return context->SelectRoutines(0, 0);
}

void Render_SetColourPointer(int size, int type, int stride, int *data) {
  RenderState *context;
  Array *array;

  context = ((GameEngine *)NULL)->GetInstance()->context;
  if (size != 4) {
    return;
  }
  if (type - 5120 != 1) {
    if (type - 5120 != 12) {
      return;
    }
  }
  if (stride < 0) {
    return;
  }
  array = (Array *)&context->unknown_3c.array;
  AT(int, array, 0) = (int)data;
  AT(int, array, 52) = size;
  AT(int, array, 56) = type;
  AT(int, array, 60) = stride;
}

void Render_SetDrawMode(int mode) { ((GameEngine *)NULL)->GetInstance()->context->is_2d = mode; }

void Render_SetTexCoordPointer(int size, int type, int stride, ByteTextureCoords *data) {
  RenderState *context;
  Array *array;

  context = ((GameEngine *)NULL)->GetInstance()->context;
  if (size < 2) {
    return;
  }
  if (size > 4) {
    return;
  }
  if (type != 5120) {
    if (type != 5122) {
      if (type - 5120 != 12) {
        return;
      }
    }
  }
  if (stride < 0) {
    return;
  }
  array = (Array *)&context->unknown_3c.texcoords;
  AT(int, array, 0) = (int)data;
  AT(int, array, 68) = size;
  AT(int, array, 72) = type;
  AT(int, array, 76) = stride;
}

void Render_SetVertexCount(int count) {
  *(short *)&((GameEngine *)NULL)->GetInstance()->context->unknown_3c.count = count;
}

void Render_SetVertexPointer(int size, int type, int stride, Vec3 *data) {
  RenderState *context;
  TriangleBuffer *array;

  context = ((GameEngine *)NULL)->GetInstance()->context;
  if (size < 2) {
    return;
  }
  if (size > 4) {
    return;
  }
  if (type != 5120) {
    if (type != 5122) {
      if (type - 5120 != 12) {
        return;
      }
    }
  }
  if (stride < 0) {
    return;
  }
  array = (TriangleBuffer *)((int)context + 60);
  array->data = (Vec3 *)(int)data;
  array->size = size;
  array->type_2 = type;
  array->stride = stride;
}

void Render_Translate(int x, int y, int z) {
  RenderState *context;
  Matrix *translation;

  context = ((GameEngine *)NULL)->GetInstance()->context;
  translation = Matrix_Create(NULL);
  translation->SetIdentity();
  translation->x = x;
  translation->m_5 = y;
  translation->z = z;
  ((Matrix *)(*(int *)context->matrix_stack + context->matrix_stack->stack_data * 64))->Multiply(translation);
  if (translation != NULL) {
    Matrix_Destroy(translation, 1);
    return;
  }
  return;
}

void Graphics_CallDriver(int first, int second, int third, int fourth, int fifth) {
  ((Function)AT(int, *(int *)*&text_game_requires_you_to, 212))(first, second, third, fourth, fifth);
}

void Graphics_CallDriverFive(int first, int second, int third, int fourth, int fifth) {
  ((Function)AT(int, *(int *)*&text_e_requires_you_to, 40))(first, second, third, fourth, fifth);
}

void Graphics_CallDriverSix(int first, int second, int third, int fourth, int fifth, int sixth) {
  ((Function)AT(int, *(int *)*&text_game_requires_you_to, 224))(first, second, third, fourth, fifth, sixth);
}

void Graphics_CopyTextureImage(int target, int level, int internal_format, int x, int y, int width, int height,
                               int border) {
  ((Function)AT(int, *(int *)*&text_game_requires_you_to, 68))(target, level, internal_format, x, y, width, height,
                                                               border);
}

void Graphics_DrawWithNineArguments(int first, int second, int third, int fourth, int fifth, int sixth, int seventh,
                                    int eighth, int ninth) {
  ((Function)AT(int, *(int *)*&text_game_requires_you_to, 64))(first, second, third, fourth, fifth, sixth, seventh,
                                                               eighth, ninth);
}

void Graphics_DrawWithSixArguments(int first, int second, int third, int fourth, int fifth, int sixth) {
  ((Function)AT(int, *(int *)*&text_game_requires_you_to, 140))(first, second, third, fourth, fifth, sixth);
}

RenderContext *GameEngine::GetInstance() {
  if (graphics_instance == 0) {
    graphics_instance = (int)new RenderContext(this, (RenderContext *)graphics_instance);
  }
  return (RenderContext *)graphics_instance;
}

void Graphics_ReadPixels(int x, int y, int width, int height, int format, int type, int pixels) {
  ((Function)AT(int, *(int *)*&text_game_requires_you_to, 248))(x, y, width, height, format, type, pixels);
}

void Graphics_SetColourKey(int red, int green, unsigned int blue, int unused) {
  ((GameEngine *)NULL)->GetInstance()->context->unknown_568c =
      (short)((red & 248) << 8) | (short)((green & 252) << 3) | (short)(blue >> 3) & 31;
}

void Graphics_UpdateTextureImage(int target, int level, int offset_x, int offset_y, int width, int height, int format,
                                 int type, int pixels) {
  ((Function)AT(int, *(int *)*&text_game_requires_you_to, 304))(target, level, offset_x, offset_y, width, height,
                                                                format, type, pixels);
}

void FileManager::DestroyInstance() {
  RenderContext *graphics;

  graphics = ((GameEngine *)NULL)->GetInstance();
  if (graphics != NULL) {
    delete graphics;
    return;
  }
  return;
}

BlitImage *BlitImage_Create(BlitImage *image) {
  RenderContext *graphics;
  Texture2 *texture;
  unsigned short width;
  unsigned short height;

  if (image == NULL) {
    image = (BlitImage *)operator new(56);
    if (image == NULL) {
      image = NULL;
      return image;
    }
  }
  graphics = ((GameEngine *)NULL)->GetInstance();
  texture = (Texture2 *)((int)graphics->context + graphics->context->current_texture * 60);
  image->texture = (int)&texture->texture;
  width = texture->width;
  image->texture_width = width;
  height = texture->height;
  image->texture_height = height;
  image->SetSourceRect(0, 0, width, height);
#ifdef PC
  image->SetScale(0x10000, 0x10000);
#else
  image->scale_x = 0x10000;
  image->scale_y = 0x10000;
#endif
  image->width = image->texture_width;
  image->height = image->texture_height;
  image->x = 0;
  image->y = 0;
  return image;
}

// Draws a scaled, palette-based picture onto the screen, skipping the see-through colour.
#ifdef PC
// Whether the image being drawn goes on to the picture's edges, mirrored where it ends.
static bool goes_past_sides;
static bool goes_past_top;
static bool goes_past_bottom;
#endif

void BlitImage::Draw() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int visible[4];
    int image_box[4];
    int screen_box[6];
  } together;
  auto &visible = together.visible;
  auto &image_box = together.image_box;
  auto &screen_box = together.screen_box;
#else
  int screen_box[6];
  int image_box[4];
  int visible[4];
#endif
  Texture30 *texture;
  int scaled_width;
  int scaled_height;
  int half_height;
  int left;
  int y;
  int step_x;
  int step_y;
  int start_u;
  int v;
  int half_width;
  int center_x;
  int x;
  int u;
  int next_u;
  unsigned short colour;
  unsigned short pitch;
  unsigned short *pixels;

  if (LockScreen() != 0) {
    texture = (Texture30 *)AT(int, this->texture, 16);
    if (texture != NULL) {
      scaled_width = (unsigned int)(width * scale_x) >> 16;
      scaled_height = (unsigned int)(height * scale_y) >> 16;
      if (scaled_width != 0 && scaled_height != 0) {
        Box_FromCorners((Box *)image_box, this->x, this->y, this->x + scaled_width, this->y + scaled_height);
        Box_FromCorners((Box *)screen_box, 0, 0, *(unsigned short *)&screen_width, screen_height);
        Box_Intersect((Box *)visible, *screen_box, screen_box[1], screen_box[2], screen_box[3], *image_box,
                      image_box[1], image_box[2], image_box[3]);
        if (visible[2] >= 0) {
          half_height = visible[3];
          if (half_height >= 0) {
            left = *visible - visible[2];
            screen_box[5] = left;
            y = visible[1] - visible[3];
            step_x = source_width * 0x10000 / scaled_width;
            step_y = source_height * 0x10000 / scaled_height;
#ifdef PC
            if (goes_past_sides || goes_past_top || goes_past_bottom) {
              int first_x = goes_past_sides ? 0 : *image_box - image_box[2];
              int last_x = goes_past_sides ? picture_width : *image_box + image_box[2];
              int first_y = goes_past_top ? 0 : image_box[1] - image_box[3];
              int last_y = goes_past_bottom ? picture_height : image_box[1] + image_box[3];
              first_x = first_x < 0 ? 0 : first_x;
              first_y = first_y < 0 ? 0 : first_y;
              last_x = last_x > picture_width ? picture_width : last_x;
              last_y = last_y > picture_height ? picture_height : last_y;
              for (y = first_y; y < last_y; y++) {
                v = View_Mirror(y - this->y, scaled_height) * step_y + source_y * 0x10000;
                for (x = first_x; x < last_x; x++) {
                  u = View_Mirror(x - this->x, scaled_width) * step_x + source_x * 0x10000;
                  colour =
                      *(short *)((int)texture +
                                 *(unsigned char *)((int)texture +
                                                    (texture_width * (texture_height - 1 - (v >> 16)) + (u >> 16)) +
                                                    512) *
                                     2);
                  if (colour - 63488 != 31) {
                    screen_pixels[y * picture_width + x] = colour;
                  }
                }
              }
              return;
            }
#endif
            start_u = (left - this->x) * step_x + source_x * 0x10000;
            v = (y - this->y) * step_y + source_y * 0x10000;
            half_width = visible[2];
            center_x = *visible;
            screen_box[4] = visible[1] + visible[3];
            for (; screen_box[4] > y; y++) {
              x = screen_box[5];
              u = start_u;
              while (center_x + half_width > x) {
                next_u = u + step_x;
                colour = *(short *)((int)texture +
                                    *(unsigned char *)((int)texture +
                                                       (texture_width * (texture_height - 1 - (v >> 16)) + (u >> 16)) +
                                                       512) *
                                        2);
                if (colour - 63488 != 31) {
                  pitch = screen_width;
                  pixels = screen_pixels;
                  pixels[y * pitch + x] = colour;
                }
                x++;
                u = next_u;
              }
              v += step_y;
            }
          }
        }
      }
    }
  }
}

int BlitImage::LockScreen() {
  Bitmap *bitmap;
  Dib *dib;
  App *app;
  Dib *screen_bitmap;
  int result;

  app = GetApp();
  ((Function)AT(int, app->display->unknown_0, 64))(app->display, &bitmap);
  if (bitmap == NULL) {
    return 0;
  }
  bitmap->unknown_0->callback(bitmap);
  ((Function)AT(int, bitmap->unknown_0, 8))(bitmap, 0x1001045, &dib);
  if (dib == NULL) {
    return 0;
  }
  dib->unknown_0->callback(dib);
  screen_bitmap = dib;
  screen_width = screen_bitmap->unknown_14;
  *(short *)&screen_height = screen_bitmap->unknown_16;
  screen_pixels = screen_bitmap->unknown_8;
  result = 1;
  return result;
}

void BlitImage::SetPosition(int x, int y) {
#ifdef PC
  goes_past_sides = x <= 0 && x + width >= SCREEN_WIDTH;
  goes_past_top = (goes_past_sides && y <= 0) || (y <= 0 && y + height >= SCREEN_HEIGHT);
  goes_past_bottom = y + height >= SCREEN_HEIGHT && (goes_past_sides || y <= 0);
  goes_past_sides = goes_past_sides && picture_width > SCREEN_WIDTH * picture_scale;
  goes_past_top = goes_past_top && picture_height > SCREEN_HEIGHT * picture_scale;
  goes_past_bottom = goes_past_bottom && picture_height > SCREEN_HEIGHT * picture_scale;
  goes_past_sides = goes_past_sides && scene_zoom == 1;
  this->x = View_PlaceX(x);
  this->y = View_PlaceY(y);
#else
  this->x = x;
  this->y = y;
#endif
}

void BlitImage::SetScale(int scale_x, int scale_y) {
#ifdef PC
  this->scale_x = (int)(scale_x * picture_scale * scene_zoom);
  this->scale_y = (int)(scale_y * picture_scale * scene_zoom);
#else
  this->scale_x = scale_x;
  this->scale_y = scale_y;
#endif
}

void BlitImage::SetSize(int width, int height) {
  this->width = width;
  this->height = height;
}

void BlitImage::SetSourceRect(int left, int top, int right, int bottom) {
  int width;
  int height;
  int x0;
  int y0;
  int x1;
  int y1;
  unsigned short end_y;
  unsigned short end_x;

  width = texture_width;
  height = texture_height;
  x0 = width * left >> 16;
  y0 = height * top >> 16;
  if (x0 < 0) {
    x0 = 0;
  }
  if (width <= x0) {
    x0 = width - 1;
  }
  x1 = width * right >> 16;
  if (y0 < 0) {
    y0 = 0;
  }
  if (height <= y0) {
    y0 = height - 1;
  }
  y1 = height * bottom >> 16;
  if (x1 < 0) {
    x1 = 0;
  }
  end_x = (short)x1;
  if (y1 < 0) {
    y1 = 0;
  }
  end_y = (short)y1;
  if (width <= x1) {
    end_x = (short)(width - 1);
  }
  if (height <= y1) {
    end_y = (short)(height - 1);
  }
  source_y = y0;
  source_x = x0;
  *(short *)&source_width = end_x - x0;
  *(short *)&source_height = end_y - y0;
}

void Display_CallBlit(int first, int second, int third, int fourth, int fifth, int sixth, int seventh, int eighth,
                      int ninth) {
  ((Function)AT(int, *(int *)*&text_game_requires_you_to, 296))(first, second, third, fourth, fifth, sixth, seventh,
                                                                eighth, ninth);
}

void Display_ClearToBlack(Display *display) {
  Bitmap *bitmap;
  int raster_operation;
  int height;
  int width;
  Bitmap *new_bitmap;
  int pixels;
  Bitmap *filled_bitmap;
  Display *target;

  bitmap = NULL;
  raster_operation = 10;
  height = 320;
  width = 240;
  target = display;
  if (((Function)AT(int, target->unknown_0, 52))(target, &bitmap, 24, 240, 320) == 0) {
    new_bitmap = bitmap;
    new_bitmap->unknown_1c = 24;
    new_bitmap->unknown_1d = 24;
    pixels = (int)MALLOC(0x38400);
    filled_bitmap = bitmap;
    filled_bitmap->pixels = pixels;
    ((Function)AT(int, display->unknown_0, 24))(display, 0, 0, width, height, filled_bitmap, 0, 0, raster_operation);
    display->unknown_0->callback(display, 1);
    FREE(pixels);
  }
  bitmap->unknown_0->callback(bitmap);
}

int Display_DrawText(IDisplay *display, int font, int text, int length, int x, int y, int clip, int flags) {
  return ((Function)AT(int, display->unknown_0, 16))(display, font, text, length, x, y, clip, flags);
}

int Display_SetColor(IDisplay *display, int item, int colour) {
  return ((Function)AT(int, display->unknown_0, 40))(display, item, colour);
}

void Mesh_FindFrontFaces(Mesh *mesh) {
  FirstPoint first_point;
  int normal[4];
  int index;
  Corners *corners;
  unsigned char second_index;
  unsigned char third_index;
  int second_x;
  SecondPoint *second_point;
  int third_x;
  SecondPoint *third_point;
  int third_y;
  int third_z;
  int first_x;
  int to_third_y;
  int edge_y;
  int to_third_z;
  int edge_z;
  int edge_x;
  int to_third_x;
  int *visible_flags;
  int is_front;

  if (mesh->unknown_a6 <= 0) {
    return;
  }
  index = 0;
  do {
    first_point.first_x = (int)mesh->second_point[*(unsigned char *)((int)mesh->corners + index)].angle_x;
    first_point.unknown_4 = (int)mesh->second_point[*(unsigned char *)((int)mesh->corners + index)].angle_x_2;
    first_point.unknown_8 = mesh->second_point[*(unsigned char *)((int)mesh->corners + index)].third_z;
    first_point.unset_w = mesh->second_point[*(unsigned char *)((int)mesh->corners + index)].unknown_c;
    corners = (Corners *)((int)mesh->corners + index);
    second_index = corners->second_index;
    third_index = corners->third_index;
    second_x = (int)mesh->second_point[second_index].angle_x;
    second_point = &mesh->second_point[second_index];
    third_x = (int)mesh->second_point[third_index].angle_x;
    third_point = &mesh->second_point[third_index];
    third_y = (int)third_point->angle_x_2;
    third_z = third_point->third_z;
    first_x = first_point.first_x;
    to_third_y = (third_y - first_point.unknown_4) >> 6;
    edge_y = (third_y - (int)second_point->angle_x_2) >> 6;
    to_third_z = (third_z - first_point.unknown_8) >> 6;
    edge_z = (third_z - second_point->third_z) >> 6;
    *normal = (to_third_y * edge_z >> 10) * 64 - (to_third_z * edge_y >> 10) * 64;
    edge_x = (third_x - second_x) >> 6;
    to_third_x = (third_x - first_x) >> 6;
    normal[2] = (to_third_x * edge_y >> 10) * 64 - (to_third_y * edge_x >> 10) * 64;
    normal[1] = (to_third_z * edge_x >> 10) * 64 - (to_third_x * edge_z >> 10) * 64;
    visible_flags = mesh->visible_flags;
    if (Vec4_Dot((LeftSpanEdge *)normal, &first_point) > 0) {
      is_front = 1;
    } else {
      is_front = 0;
    }
    visible_flags[index / 3] = is_front;
    index += 3;
  } while (mesh->unknown_a6 > index);
}

// Marks which triangles of a model face the viewer.
void Mesh_FindFrontFacesLargeIndexed(Mesh *mesh) {
  Indices5 *indices;
  int *out_flags;
  Vec3 *points;
  int index;
  Indices5 *corner;
  unsigned short third_index;
  int third_x;
  Vec3 *third_point;
  int first_x;
  Vec3 *first_point;
  int edge_x;
  int third_y;
  int first_y;
  int third_z;
  int first_z;
  int edge_y;
  unsigned short second_index;
  int edge_z;
  Vec3 *second_point;
  int side_z;
  int edge_y_high;
  unsigned int edge_y_half;
  int side_z_high;
  int side_x;
  int side_y;
  unsigned int side_z_half;
  long long product_a;
  int edge_z_high;
  unsigned int edge_z_half;
  int side_y_high;
  unsigned int side_y_half;
  long long product_b;
  int normal_x;
  unsigned int edge_z_half_again;
  int side_x_high;
  unsigned int side_x_half;
  long long product_c;
  int edge_x_high;
  unsigned int edge_x_half;
  unsigned int side_z_half_again;
  long long product_d;
  int normal_y;
  unsigned int edge_x_half_again;
  unsigned int side_y_half_again;
  long long product_e;
  unsigned int edge_y_half_again;
  unsigned int side_x_half_again;
  long long product_f;
  int normal_z;
  int normal_x_high;
  unsigned int normal_x_half;
  int first_x_high;
  unsigned int first_x_half;
  long long product_x;
  int dot_x_high;
  int dot_x;
  int normal_y_high;
  unsigned int normal_y_half;
  int first_y_high;
  unsigned int first_y_half;
  long long product_y;
  int dot_y_high;
  int dot_y;
  int dot_sum_low;
  int normal_z_high;
  unsigned int normal_z_half;
  int first_z_high;
  unsigned int first_z_half;
  long long product_z;
  int dot_z_high;
  int dot_z;
  int dot_high;
  unsigned char borrow;
  int is_front;

  indices = (Indices5 *)mesh->corners;
  out_flags = mesh->visible_flags;
  index = 0;
  if (mesh->unknown_a6 <= 0) {
    return;
  }
  do {
    points = (Vec3 *)mesh->second_point;
    corner = (Indices5 *)((int)indices + index * 2);
    third_index = corner->third_index;
    third_x = *(int *)((int)points + third_index * 48);
    third_point = (Vec3 *)((int)points + third_index * 48);
    first_x = *(int *)((int)points + corner->unknown_0 * 48);
    first_point = (Vec3 *)((int)points + corner->unknown_0 * 48);
    edge_x = third_x - first_x;
    third_y = third_point->y;
    first_y = first_point->y;
    third_z = third_point->z;
    first_z = first_point->z;
    edge_y = third_y - first_y;
    second_index = corner->second_index;
    edge_z = third_z - first_z;
    second_point = (Vec3 *)((int)points + second_index * 48);
    side_z = third_z - second_point->z;
    edge_y_high = edge_y >> 31;
    edge_y_half = (unsigned int)edge_y >> 1 | (edge_y_high << 31);
    side_z_high = side_z >> 31;
    side_x = third_x - *(int *)((int)points + second_index * 48);
    side_y = third_y - second_point->y;
    side_z_half = (unsigned int)side_z >> 1 | (side_z_high << 31);
    product_a = (unsigned long long)side_z_half * (unsigned long long)edge_y_half;
    edge_z_high = edge_z >> 31;
    edge_z_half = (unsigned int)edge_z >> 1 | (edge_z_high << 31);
    side_y_high = side_y >> 31;
    side_y_half = (unsigned int)side_y >> 1 | (side_y_high << 31);
    product_b = (unsigned long long)side_y_half * (unsigned long long)edge_z_half;
    normal_x = ((side_z_half * (edge_y_high >> 1) + ((side_z_high >> 1) * edge_y_half + (int)(product_a >> 32))) << 18 |
                (unsigned int)product_a >> 14) -
               ((side_y_half * (edge_z_high >> 1) + ((side_y_high >> 1) * edge_z_half + (int)(product_b >> 32))) << 18 |
                (unsigned int)product_b >> 14);
    edge_z_half_again = (unsigned int)edge_z >> 1 | (edge_z_high << 31);
    side_x_high = side_x >> 31;
    side_x_half = (unsigned int)side_x >> 1 | (side_x_high << 31);
    product_c = (unsigned long long)side_x_half * (unsigned long long)edge_z_half_again;
    edge_x_high = edge_x >> 31;
    edge_x_half = (unsigned int)edge_x >> 1 | (edge_x_high << 31);
    side_z_half_again = (unsigned int)side_z >> 1 | (side_z_high << 31);
    product_d = (unsigned long long)side_z_half_again * (unsigned long long)edge_x_half;
    normal_y =
        ((side_x_half * (edge_z_high >> 1) + ((side_x_high >> 1) * edge_z_half_again + (int)(product_c >> 32))) << 18 |
         (unsigned int)product_c >> 14) -
        ((side_z_half_again * (edge_x_high >> 1) + ((side_z_high >> 1) * edge_x_half + (int)(product_d >> 32))) << 18 |
         (unsigned int)product_d >> 14);
    edge_x_half_again = (unsigned int)edge_x >> 1 | (edge_x_high << 31);
    side_y_half_again = (unsigned int)side_y >> 1 | (side_y_high << 31);
    product_e = (unsigned long long)side_y_half_again * (unsigned long long)edge_x_half_again;
    edge_y_half_again = (unsigned int)edge_y >> 1 | (edge_y_high << 31);
    side_x_half_again = (unsigned int)side_x >> 1 | (side_x_high << 31);
    product_f = (unsigned long long)side_x_half_again * (unsigned long long)edge_y_half_again;
    normal_z =
        ((side_y_half_again * (edge_x_high >> 1) + ((side_y_high >> 1) * edge_x_half_again + (int)(product_e >> 32)))
             << 18 |
         (unsigned int)product_e >> 14) -
        ((side_x_half_again * (edge_y_high >> 1) + ((side_x_high >> 1) * edge_y_half_again + (int)(product_f >> 32)))
             << 18 |
         (unsigned int)product_f >> 14);
    normal_x_high = normal_x >> 31;
    normal_x_half = (unsigned int)normal_x >> 1 | (normal_x_high << 31);
    first_x_high = first_x >> 31;
    first_x_half = (unsigned int)first_x >> 1 | (first_x_high << 31);
    product_x = (unsigned long long)first_x_half * (unsigned long long)normal_x_half;
    dot_x_high = first_x_half * (normal_x_high >> 1) + ((first_x_high >> 1) * normal_x_half + (int)(product_x >> 32));
    dot_x = (unsigned int)product_x >> 14 | (dot_x_high << 18);
    normal_y_high = normal_y >> 31;
    normal_y_half = (unsigned int)normal_y >> 1 | (normal_y_high << 31);
    first_y_high = first_y >> 31;
    first_y_half = (unsigned int)first_y >> 1 | (first_y_high << 31);
    product_y = (unsigned long long)first_y_half * (unsigned long long)normal_y_half;
    dot_y_high = first_y_half * (normal_y_high >> 1) + ((first_y_high >> 1) * normal_y_half + (int)(product_y >> 32));
    dot_y = (unsigned int)product_y >> 14 | (dot_y_high << 18);
    dot_sum_low = dot_y + dot_x;
    normal_z_high = normal_z >> 31;
    normal_z_half = (unsigned int)normal_z >> 1 | (normal_z_high << 31);
    first_z_high = first_z >> 31;
    first_z_half = (unsigned int)first_z >> 1 | (first_z_high << 31);
    product_z = (unsigned long long)first_z_half * (unsigned long long)normal_z_half;
    dot_z_high = first_z_half * (normal_z_high >> 1) + ((first_z_high >> 1) * normal_z_half + (int)(product_z >> 32));
    dot_z = (unsigned int)product_z >> 14 | (dot_z_high << 18);
    dot_high = (dot_x_high >> 14) + (dot_y_high >> 14) + ((unsigned int)(dot_y + dot_x) < (unsigned int)dot_y) +
               (dot_z_high >> 14) + ((unsigned int)(dot_z + dot_sum_low) < (unsigned int)dot_z);
    borrow = *&face_area_threshold_low < (unsigned int)(dot_z + dot_sum_low);
    if (*&face_area_threshold_high - (dot_high + borrow) < 0 !=
        (*&face_area_threshold_high < dot_high != *&face_area_threshold_high - dot_high < 0 !=
         (*&face_area_threshold_high - dot_high < borrow != *&face_area_threshold_high - dot_high - borrow < 0))) {
      is_front = 1;
    } else {
      is_front = 0;
    }
    *out_flags = is_front;
    index += 3;
    out_flags = &out_flags[1];
  } while (mesh->unknown_a6 > index);
}

void Mesh_MarkOffscreenTriangles(Mesh *mesh) {
  Indices2 *indices;
  unsigned short index_count;
  int index;
  unsigned char vertex_index;
  Vec3 *points;
  int point_x;
  Indices2 *x_corners;
  int *hidden;
  Indices2 *left_corners;
  int point_y;
  Indices2 *y_corners;
  Indices2 *top_corners;

  indices = mesh->indices;
  index_count = mesh->index_count;
  if (index_count <= 0) {
    return;
  }
  index = 0;
  do {
    vertex_index = *(signed char *)((int)indices + index);
    points = mesh->points;
    point_x = *(int *)((int)points + vertex_index * 48);
    if (point_x > 0x10000) {
      x_corners = (Indices2 *)((int)indices + index);
      if (*(int *)((int)points + x_corners->unknown_1 * 48) > 0x10000 &&
          *(int *)((int)points + x_corners->unknown_2 * 48) > 0x10000) {
        mesh->hidden[index / 3] = 1;
        goto next_triangle;
      }
    }
    hidden = mesh->hidden;
    if (hidden[index / 3] != 0) {
      mesh->hidden[index / 3] = 1;
    } else {
      if (point_x < -65536) {
        left_corners = (Indices2 *)((int)indices + index);
        if (*(int *)((int)points + left_corners->unknown_1 * 48) < -65536 &&
            *(int *)((int)points + left_corners->unknown_2 * 48) < -65536) {
          hidden[index / 3] = 1;
          goto next_triangle;
        }
      }
      point_y = *(int *)((int)points + vertex_index * 48 + 4);
      if (point_y > 0x10000) {
        y_corners = (Indices2 *)((int)indices + index);
        if (*(int *)((int)points + y_corners->unknown_1 * 48 + 4) > 0x10000 &&
            *(int *)((int)points + y_corners->unknown_2 * 48 + 4) > 0x10000) {
          hidden[index / 3] = 1;
          goto next_triangle;
        }
      }
      if (hidden[index / 3] != 0) {
        hidden[index / 3] = 1;
      } else if (point_y < -65536) {
        top_corners = (Indices2 *)((int)indices + index);
        if (*(int *)((int)points + top_corners->unknown_1 * 48 + 4) < -65536 &&
            *(int *)((int)points + top_corners->unknown_2 * 48 + 4) < -65536) {
          hidden[index / 3] = 1;
        }
      }
    }
  next_triangle:;
    index += 3;
  } while (index < index_count);
}

// Reorders the see-through triangles of a mesh so they draw from far to near.
void Mesh_SortTrianglesByDepth(SortedMesh *mesh) {
  int swap[2];
  int swap_bytes;
  int first;
  int second;
  Indices3 *first_triangle;
  ClipPoint *vertices;
  Indices3 *second_triangle;
  int first_byte;
  int second_byte;
  ClipPoint *vertex_table;
  Indices3 *first_corners;
  Indices3 *second_corners;

  switch (mesh->index_type) {
  default:
    return;
  case 5123:
    if (mesh->index_count - 3 <= 0) {
      return;
    }
    first = 0;
    do {
      if (mesh->is_solid[first / 3] == 0) {
        for (second = first + 3; mesh->index_count > second; second += 3) {
          if (mesh->is_solid[second / 3] == 0) {
            first_triangle = (Indices3 *)((int)mesh->indices + first * 2);
            vertices = mesh->vertices;
            second_triangle = (Indices3 *)((int)mesh->indices + second * 2);
            if (vertices[first_triangle->unknown_0].z + vertices[first_triangle->unknown_2].z +
                    vertices[first_triangle->unknown_4].z >=
                vertices[second_triangle->unknown_0].z + vertices[second_triangle->unknown_2].z +
                    vertices[second_triangle->unknown_4].z) {
              MEMMOVE(swap, second_triangle, 6);
              MEMMOVE((int)mesh->indices + second * 2, (int)mesh->indices + first * 2, 6);
              MEMMOVE((int)mesh->indices + first * 2, swap, 6);
            }
          }
        }
      }
      first += 3;
    } while (mesh->index_count - 3 > first);
    return;
  case 5121:
    if (mesh->index_count - 3 <= 0) {
      return;
    }
    first_byte = 0;
    do {
      if (mesh->is_solid[first_byte / 3] == 0) {
        for (second_byte = first_byte + 3; mesh->index_count > second_byte; second_byte += 3) {
          if (mesh->is_solid[second_byte / 3] == 0) {
            vertex_table = mesh->vertices;
            first_corners = (Indices3 *)((int)mesh->indices + first_byte);
            second_corners = (Indices3 *)((int)mesh->indices + second_byte);
            if (vertex_table[*(unsigned char *)((int)mesh->indices + first_byte)].z +
                    vertex_table[AT(unsigned char, first_corners, 1)].z +
                    vertex_table[AT(unsigned char, first_corners, 2)].z >=
                vertex_table[*(unsigned char *)((int)mesh->indices + second_byte)].z +
                    vertex_table[AT(unsigned char, second_corners, 1)].z +
                    vertex_table[AT(unsigned char, second_corners, 2)].z) {
              MEMMOVE(&swap_bytes, second_corners, 3);
              MEMMOVE((int)mesh->indices + second_byte, (int)mesh->indices + first_byte, 3);
              MEMMOVE((int)mesh->indices + first_byte, &swap_bytes, 3);
            }
          }
        }
      }
      first_byte += 3;
    } while (mesh->index_count - 3 > first_byte);
    return;
  }
}

DrawNode::DrawNode() {}

void DrawNode::Free(int should_free) {
  if (should_free == 0) {
    return;
  }
  operator delete((void *)(int)this);
  return;
}

RenderContext::RenderContext(GameEngine *engine, RenderContext *unused) {
  SoftwareRenderer *renderer;

  engine->log->Print("> Initalising Context...\n", 0);
  context = RenderState_Create(NULL);
  engine->log->Print("> Initalising SWRenderer...\n", 0);
  renderer = (SoftwareRenderer *)(Level *)operator new(240);
  if (renderer != NULL) {
    RendererBase_Create(renderer, engine);
    AT(BaseEngine *, renderer, 0) = (BaseEngine *)SoftwareRenderer_methods;
  }
  this->renderer = renderer;
  engine->log->Print("> Initalised FrameWorkContext...\n", 0);
}

RenderContext::~RenderContext() {
  RenderState *state;
  RenderState *cleared;
  RenderContext *result;

  state = context;
  result = this;
  if (state != NULL) {
    if (reciprocal_table != 0) {
      operator delete[]((void *)reciprocal_table);
    }
    ((MatrixStack *)((int)state + 16088))->Destroy(0);
    state->modelview_stack.Destroy(0);
    ((TriangleBuffer *)(Renderer12 *)((int)state + 60))->Destroy2(0);
    cleared = NULL;
    operator delete((void *)(int)state);
    context = cleared;
  }
}

RendererBase *RendererBase_Create(RendererBase *renderer, GameEngine *engine) {
  int *colour_scale;

  if (renderer == NULL) {
    renderer = (RendererBase *)operator new(200);
    if (renderer == NULL) {
      renderer = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    AT(MethodTable *, renderer, 0) = (MethodTable *)RendererBase_methods;
    renderer->engine = engine;
    colour_scale = (int *)((int)renderer + 4);
    renderer->unknown_48.unknown_0 = (int)ColourArray_methods;
    renderer->unknown_48.unknown_10 = 16;
    renderer->unknown_48.unknown_c = 0;
    renderer->unknown_48.textures = (int)MALLOC(0);
    *(int *)&renderer->unknown_48.unknown_8 = 0;
    StringArray_Create(&renderer->unknown_48.unknown_14);
    StringArray_Create(&renderer->string_array_2);
    ItemArray_Create(&renderer->item_array);
    ItemArray_Create(&renderer->item_array_2);
    renderer->log = renderer->engine->log;
    *colour_scale = 0x10000;
    renderer->green_scale = 0x10000;
    renderer->blue_scale = 0x10000;
    renderer->alpha_scale = 0x10000;
    renderer->opaque_draw_entries = NULL;
    renderer->blended_draw_entries = NULL;
    renderer->triangle_count = 0;
    renderer->unknown_2c = 255;
    renderer->enabled = 255;
    renderer->mode = 255;
    *(unsigned char *)&renderer->old_mode = 255;
    renderer->offset = 255;
    renderer->unknown_30 = 0;
    renderer->unknown_34 = 0;
  }
  return renderer;
}

RendererBase::~RendererBase() {
  int result;
  int zero;

  item_array_2.Destroy(0);
  item_array.Destroy(0);
  string_array_2.Destroy(0);
  unknown_48.unknown_14.Destroy(0);
  unknown_48.unknown_0 = (int)ColourArray_methods;
  result = unknown_48.textures;
  zero = 0;
  if (result != 0) {
    result = FREE(result);
    unknown_48.textures = zero;
  }
}

int Triangles_PartitionByDepth(int first, int last, int *depths, int *indices) {
  int low;
  int pivot;
  int high;
  int high_depth;
  int swap_depth;
  int swap_index;
  int last_swap_depth;
  int last_swap_index;

  low = first;
  high = last;
  if (first <= last) {
    do {
      pivot = depths[last];
      for (; depths[low] < pivot; low++) {
      }
      for (; high >= first; high--) {
        high_depth = depths[high];
        if (high_depth < pivot) {
          break;
        }
      }
      if (low >= high) {
        continue;
      }
      swap_depth = depths[low];
      depths[low] = depths[high];
      depths[high] = swap_depth;
      swap_index = indices[low];
      indices[low] = indices[high];
      indices[high] = swap_index;
      low++;
    } while (low <= high);
    first = low;
  }
  if (first == last) {
    return first;
  }
  last_swap_depth = depths[first];
  depths[first] = depths[last];
  depths[last] = last_swap_depth;
  last_swap_index = indices[first];
  indices[first] = indices[last];
  indices[last] = last_swap_index;
  return first;
}

void Triangles_QuickSort(int first, int last, int *depths, int *indices) {
  int start;
  int pivot;

  start = first;
  while (start < last) {
    pivot = Triangles_PartitionByDepth(start, last, depths, indices);
    Triangles_QuickSort(start, pivot - 1, depths, indices);
    start = pivot + 1;
  }
}

void BlendRect(int colour, unsigned short *pixels, int screen_width, int screen_height, int center_x, int center_y,
               int half_width, int half_height) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int visible[4];
    int screen_box[4];
  } together;
  auto &visible = together.visible;
  auto &screen_box = together.screen_box;
#else
  int screen_box[4];
  int visible[4];
#endif
  int half_rows;
  int left;
  int top;
  int columns;
  int rows;
  int alpha;
  unsigned int inverse_alpha;
  int inverse_alpha_small;
  int i;
  int column;
  unsigned short *pixel;

  Box_FromCorners((Box *)screen_box, 0, 0, screen_width, screen_height);
  Box_Intersect((Box *)visible, *screen_box, screen_box[1], screen_box[2], screen_box[3], center_x, center_y,
                half_width, half_height);
  if (visible[2] >= 0) {
    half_rows = visible[3];
    if (half_rows >= 0) {
      left = *visible - visible[2];
      top = visible[1] - visible[3];
      columns = visible[2];
      rows = visible[3];
      alpha = (unsigned int)(unsigned char)(colour >> 24) >> 3;
      inverse_alpha = 255 - (unsigned char)(colour >> 24);
      inverse_alpha_small = inverse_alpha >> 3;
      for (i = top; i < top + rows * 2; i++) {
        column = left;
        while (column < left + columns * 2) {
          pixel = &pixels[i * screen_width + column];
          column++;
          *(short *)pixel = (short)(((unsigned int)*pixel >> 11) * inverse_alpha_small +
                                        alpha * ((unsigned int)(unsigned char)colour >> 3) >>
                                    5 << 11) |
                            (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                                        ((unsigned int)(unsigned char)(colour >> 24) >> 2) *
                                            ((unsigned int)(unsigned char)(colour >> 8) >> 2) >>
                                    6 << 5) |
                            (short)((*pixel & 31) * inverse_alpha_small +
                                        alpha * ((unsigned int)(unsigned char)(colour >> 16) >> 3) >>
                                    5);
        }
      }
    }
  }
}

void CallDisplayMethod(int first, int second, int third, int fourth, int fifth, int sixth, int seventh, int eighth) {
  ((Function)AT(int, *(int *)*&text_game_requires_you_to, 72))(first, second, third, fourth, fifth, sixth, seventh,
                                                               eighth);
}

Color *Color_Create(Color *color, int red, int green, int blue, int alpha) {
  if (color == NULL) {
    color = (Color *)operator new(16);
    if (color == NULL) {
      return color;
    }
  }
  color->alpha = alpha;
  color->red = red;
  color->green = green;
  color->blue = blue;
  return color;
}

void EdgeStepper_Setup(EdgeStepper *edge, Attributes *attributes, ClipPoint *vertices, int top_index,
                       int bottom_index) {
  ClipPoint *top;
  int top_y;
  ClipPoint *bottom;
  int height;
  int end_y;
  int start_y;
  int start_x;
  int end_x;
  int x_step;
  TopAttributes *top_attributes;
  int small_step;

  top = &vertices[top_index];
  top_y = top->y;
  bottom = &vertices[bottom_index];
  edge->top_y = top_y;
  height = bottom->y - top_y;
  edge->height = height;
  if (height == 0) {
    return;
  }
  end_y = bottom->y;
  start_y = top->y;
  start_x = (int)vertices[top_index].x;
  end_x = (int)vertices[bottom_index].x;
  edge->unknown_0 = start_x * 0x10000;
  x_step = (end_x - start_x) * 0x10000 / (end_y - start_y);
  top_attributes = (TopAttributes *)((int)attributes + top_index * 4);
  edge->x_step = x_step;
  small_step = x_step >> 6;
  edge->unknown_50 = top_attributes->unknown_78;
  edge->unknown_54 = (int)&attributes->unknown_9c[small_step * (attributes->unknown_98 >> 6) >> 10];
  edge->unknown_58 = top_attributes->unknown_84;
  edge->unknown_5c = (int)&attributes->unknown_a4[small_step * (attributes->unknown_a0 >> 6) >> 10];
  edge->unknown_48 = top_attributes->unknown_6c;
  edge->unknown_4c = (int)&attributes->unknown_94[small_step * (attributes->unknown_90 >> 6) >> 10];
}

RenderState *EnableClientState(int capability) {
  RenderState *context;
  int value;

  context = ((GameEngine *)NULL)->GetInstance()->context;
  if (capability == 1) {
    context->unknown_28 = 1;
    return (RenderState *)1;
  }
  if (capability != 2) {
    if (capability == 4) {
      context->unknown_34 = 1;
      return (RenderState *)1;
    }
    if (capability == 8) {
      context->unknown_2c = 1;
    }
    return (RenderState *)1;
  }
  context->draw_enabled = 1;
  if (context->texture_format == 2) {
    context->SelectRoutines(4, 0);
    value = 1;
  } else {
    context->SelectRoutines(4, 1);
    value = 0;
  }
  return context->SelectRoutines(2, value);
}

// Sets up everything the software renderer keeps between frames.
RenderState *RenderState_Create(RenderState *state) {
  int buffers;
  DepthRange *depth_range;
  int slot;
  DepthPointer *depth_pointer;
  unsigned int *table;
  int divisor;

  if (state == NULL) {
    state = (RenderState *)operator new(23752);
    if (state == NULL) {
      state = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    state->unknown_0 = 0;
    state->unknown_4 = 0;
    state->unknown_8 = 1;
    state->unknown_c = 1;
    state->unknown_10 = 1;
    state->unknown_1c = 0;
    state->value = 1;
    state->unknown_20 = 0;
    state->unknown_28 = 0;
    state->unknown_2c = 0;
    state->draw_enabled = 0;
    state->unknown_34 = 0;
    state->shade_mode = 1;
    MEMSET(&state->unknown_18, 0, 4);
    MEMSET(&state->smooth, 0, 4);
    buffers = (int)state + 60;
    TriangleBuffer_Create((TriangleBuffer *)buffers);
    state->unknown_3dec = -1426063361;
    state->texture_format = 2;
    state->mode_2 = 1;
    state->unknown_3e08 = 0;
    state->colour = 0;
    state->blend_source = 0;
    state->blend_destination = 0;
    state->mode_3 = 4;
    state->unknown_3e1d = 0;
    state->enabled = 0;
    state->unknown_3e1f = 0;
    MEMSET((int)state + 15836, 0, 16);
    MEMSET((int)state + 15856, 0, 12);
    MEMSET((int)state + 15868, 0, 8);
    ((TriangleBuffer *)(Renderer3 *)buffers)->ResetLighting();
    CONSTRUCT((MatrixStack *)(Matrix *)&state->modelview_stack, MatrixStack, ());
    CONSTRUCT((MatrixStack *)(Matrix *)((int)state + 16088), MatrixStack, ());
    state->clip_left = 0;
    state->clip_top = 0;
    state->texture_width = NULL;
    state->texture_height = 0;
    state->view_right = 0x10000;
    state->view_left = 0;
    state->view_bottom = 0x10000;
    state->view_top = 0;
    depth_range = (DepthRange *)&state->near_z;
    depth_range->unknown_0 = 0;
    depth_range->unknown_4 = 0x10000;
    Array_Construct((int)state + 16136, (int)&state->current_texture, 60, (int)RenderTexture_Initialise);
    state->first_id = 0;
    slot = 0;
    do {
      *(int *)((int)state + slot * 60 + 16136) = -1;
      slot++;
    } while (slot < 100);
    state->value_3 = 1;
    state->mode_4 = 0;
    ((Matrix *)((int)state->modelview_stack.modelview_stack + state->modelview_stack.stack_data * 64))->SetIdentity();
    depth_pointer = (DepthPointer *)&state->unknown_3ed8.stack_data;
    ((Matrix *)(AT(int, depth_pointer, -4) + depth_pointer->unknown_0 * 64))->SetIdentity();
    state->matrix_stack = (MatrixStack *)(int)&state->modelview_stack;
    state->bits_per_pixel = 16;
    state->span_set = 0;
    state->edge_set = 0;
    state->InitSpanRoutines();
    state->InitEdgeRoutines();
#ifdef PC
    // Rounding at the edge of a wide triangle can ask for any 16-bit depth, so there has to be an answer for each.
    table = (unsigned int *)operator new[](0x40000);
    for (int depth = 32767; depth < 0x10000; depth++) {
      table[depth] = (unsigned int)(*&reciprocal_one / 32767);
    }
#else
    table = (unsigned int *)operator new[](0x20004);
#endif
    reciprocal_table = (int)table;
    state->is_2d = 0;
    *(int *)table = 0x80000000;
    state->table = table;
    divisor = 1;
    do {
      *(int *)(reciprocal_table + divisor * 4) = *&reciprocal_one / (long long)divisor;
      divisor++;
    } while (divisor < 32767);
    state->fixed_scale = 0x1824630;
  }
  return state;
}

void RenderTexture_Initialise(RenderTexture *texture) {
  if (texture == NULL) {
    texture = (RenderTexture *)operator new(60);
  }
  if (texture != NULL) {
    texture->unknown_c = 0;
    texture->unknown_10 = 0;
    texture->unknown_14 = 0;
    texture->unknown_2c = 8;
    texture->unknown_30 = 0;
    texture->key_colour = 65280;
    texture->unknown_38 = 0xffffff;
  }
}

void SetScreenQuadCorners(int quad) {
  Vec3 corner;

  corner.x = -65536;
  corner.y = 0x10000;
  corner.z = 0;
  ((Vec3 *)(quad + 4))->Copy2(&corner);
  corner.x = -65536;
  corner.y = -65536;
  corner.z = 0;
  ((Vec3 *)(quad + 16))->Copy2(&corner);
  corner.x = 0x10000;
  corner.z = 0;
  corner.y = 0x10000;
  ((Vec3 *)(quad + 28))->Copy2(&corner);
  corner.y = -65536;
  corner.z = 0;
  corner.x = 0x10000;
  ((Vec3 *)(quad + 40))->Copy2(&corner);
}

void SetSharedDrawValue(int value) { ((GameEngine *)NULL)->GetInstance()->context->value = value; }

// Works out how depth, texture position and colour change across a triangle.
void TriangleGradientSetup_Compute(TriangleGradientSetup *setup, SetupTriangle *triangle) {
  int area;
  int first_u;
  int second_u;
  int third_u;
  int first_dv;
  int second_dv;
  int negated_area;
  int first_du;
  int second_du;
  int first_z;
  int second_z;
  int third_z;
  int second_dz;
  int first_dz;
  int third_x;
  int first_x;
  int second_x;
  long long z_step_x;
  long long z_step_y;
  int corner;
  Vertex2 *vertex;
  int inverse_w;
  OutCorner *out_corner;
  int first_dw;
  int second_dw;
  int x_of_third;
  int x_of_first;
  int x_of_second;
  int third_u_over_w;
  int first_du_over_w;
  int third_x_b;
  int first_x_b;
  int second_x_b;
  int colour_corner;
  Vertex2 *colour_vertex;
  TriangleGradientSetup *colour_target;
  int first_red;
  int second_red;
  int first_green;
  int second_green;
  int first_blue;
  int second_blue;
  int first_alpha;
  int second_alpha;

  area = (triangle->second_x - triangle->third_x) * (triangle->unknown_4 - triangle->unknown_64) -
         (triangle->first_x - triangle->third_x) * (triangle->unknown_34 - triangle->unknown_64);
  setup->area = area;
  if (area == 0) {
    return;
  }
  first_u = triangle->first_u;
  second_u = triangle->second_u;
  third_u = triangle->third_u;
  first_dv = triangle->unknown_44 - triangle->unknown_74;
  second_dv = triangle->unknown_14 - triangle->unknown_74;
  negated_area = -area;
  setup->unknown_34 = (first_dv * (triangle->unknown_4 - triangle->unknown_64) -
                       second_dv * (triangle->unknown_34 - triangle->unknown_64)) *
                      4096 / area * 16;
  setup->unknown_38 =
      (first_dv * (triangle->first_x - triangle->third_x) - second_dv * (triangle->second_x - triangle->third_x)) *
      4096 / negated_area * 16;
  first_du = first_u - third_u;
  second_du = second_u - third_u;
  setup->unknown_3c = (first_du * (triangle->unknown_4 - triangle->unknown_64) -
                       second_du * (triangle->unknown_34 - triangle->unknown_64)) *
                      4096 / area * 16;
  setup->unknown_40 =
      (first_du * (triangle->first_x - triangle->third_x) - second_du * (triangle->second_x - triangle->third_x)) *
      4096 / negated_area * 16;
  first_z = triangle->first_z;
  setup->first_z = first_z;
  second_z = triangle->second_z;
  setup->second_z = second_z;
  third_z = triangle->third_z;
  setup->third_z = third_z;
  second_dz = second_z - third_z;
  first_dz = first_z - third_z;
  third_x = triangle->third_x;
  first_x = triangle->first_x;
  second_x = triangle->second_x;
  z_step_x = (long long)(second_dz * (triangle->unknown_4 - triangle->unknown_64) -
                         first_dz * (triangle->unknown_34 - triangle->unknown_64)) *
             65536LL / (long long)area;
  setup->z_step_x = z_step_x;
  z_step_y = (long long)(second_dz * (first_x - third_x) - first_dz * (second_x - third_x)) * 65536LL /
             (long long)negated_area;
  setup->z_step_y = z_step_y;
  setup->z_step_y_2 = z_step_y;
  setup->z_step_x_2 = z_step_x;
  corner = 0;
  do {
    vertex = (Vertex2 *)((int)triangle + corner * 48);
    inverse_w = vertex->inverse_w;
    out_corner = (OutCorner *)((int)setup + corner * 4);
    out_corner->inverse_w = inverse_w;
    corner++;
    out_corner->unknown_78 = vertex->unknown_14 * inverse_w;
    out_corner->unknown_84 = vertex->unknown_18 * inverse_w;
  } while (corner < 3);
  first_dw = setup->unknown_7c - setup->unknown_80;
  second_dw = setup->unknown_78 - setup->unknown_80;
  x_of_third = triangle->third_x;
  x_of_first = triangle->first_x;
  x_of_second = triangle->second_x;
  setup->unknown_98 = (first_dw * (triangle->unknown_4 - triangle->unknown_64) -
                       second_dw * (triangle->unknown_34 - triangle->unknown_64)) /
                      area;
  setup->unknown_9c = (first_dw * (x_of_first - x_of_third) - second_dw * (x_of_second - x_of_third)) / negated_area;
  third_u_over_w = setup->third_u_over_w;
  first_du_over_w = setup->unknown_88 - third_u_over_w;
  third_x_b = triangle->third_x;
  first_x_b = triangle->first_x;
  second_x_b = triangle->second_x;
  setup->unknown_a0 = (first_du_over_w * (triangle->unknown_4 - triangle->unknown_64) -
                       (area - negated_area) * (triangle->unknown_34 - triangle->unknown_64)) /
                      area;
  setup->unknown_a4 =
      (first_du_over_w * (first_x_b - third_x_b) - (setup->unknown_84 - third_u_over_w) * (second_x_b - third_x_b)) /
      negated_area;
  colour_corner = 0;
  do {
    colour_vertex = (Vertex2 *)((int)triangle + colour_corner * 48);
    colour_target = (TriangleGradientSetup *)((int)setup + colour_corner);
    colour_target->unknown_25 = (signed char)(*(unsigned int *)&colour_vertex->unknown_10 >> 24);
    colour_corner++;
    colour_target->unknown_1c = (signed char)((unsigned int)(colour_vertex->unknown_10 * 256) >> 24);
    colour_target->unknown_1f = (signed char)((unsigned int)(colour_vertex->unknown_10 * 0x10000) >> 24);
    colour_target->unknown_22 = AT(signed char, colour_vertex, 16);
  } while (colour_corner < 3);
  first_red = setup->unknown_1d - setup->unknown_1e;
  second_red = setup->unknown_1c - setup->unknown_1e;
  setup->unknown_44 = (first_red * (triangle->unknown_4 - triangle->unknown_64) -
                       second_red * (triangle->unknown_34 - triangle->unknown_64)) *
                      4096 / area * 16;
  setup->unknown_48 =
      (first_red * (triangle->first_x - triangle->third_x) - second_red * (triangle->second_x - triangle->third_x)) *
      4096 / negated_area * 16;
  first_green = setup->unknown_20 - setup->unknown_21;
  second_green = setup->unknown_1f - setup->unknown_21;
  setup->unknown_4c = (first_green * (triangle->unknown_4 - triangle->unknown_64) -
                       second_green * (triangle->unknown_34 - triangle->unknown_64)) *
                      4096 / area * 16;
  setup->unknown_50 = (first_green * (triangle->first_x - triangle->third_x) -
                       second_green * (triangle->second_x - triangle->third_x)) *
                      4096 / negated_area * 16;
  first_blue = setup->unknown_23 - setup->unknown_24;
  second_blue = *(unsigned char *)&setup->unknown_22 - setup->unknown_24;
  setup->unknown_54 = (first_blue * (triangle->unknown_4 - triangle->unknown_64) -
                       second_blue * (triangle->unknown_34 - triangle->unknown_64)) *
                      4096 / area * 16;
  setup->unknown_58 =
      (first_blue * (triangle->first_x - triangle->third_x) - second_blue * (triangle->second_x - triangle->third_x)) *
      4096 / negated_area * 16;
  first_alpha = setup->unknown_26 - setup->unknown_27;
  second_alpha = setup->unknown_25 - setup->unknown_27;
  setup->unknown_5c = (first_alpha * (triangle->unknown_4 - triangle->unknown_64) -
                       second_alpha * (triangle->unknown_34 - triangle->unknown_64)) *
                      4096 / area * 16;
  setup->unknown_60 = (first_alpha * (triangle->first_x - triangle->third_x) -
                       second_alpha * (triangle->second_x - triangle->third_x)) *
                      4096 / negated_area * 16;
}

// Copies indexed positions, colours and texture coordinates into one vertex array, converting number types.
VertexPipeline *VertexPipeline_FetchVertices(VertexPipeline *pipeline, int index_count, int index_type,
                                             unsigned short *indices) {
  int last;
  unsigned int value;
  unsigned int highest;
  unsigned int byte_value;
  unsigned int vertex_count;
  int position_type;
  int position_bytes;
  int short_size;
  int fixed_size;
  int has_colour;
  int colour_bytes;
  int colour_size;
  int unused_flag;
  int has_texcoord;
  int texcoord_bytes;
  int texcoord_short_size;
  int texcoord_fixed_size;
  int position_stride;
  int colour_stride;
  int texcoord_stride;
  Position2 *position;
  Colour2 *colour;
  Output *output;
  Texcoord *texcoord;
  int colour_type;
  int index_kind;
  int texcoord_type;
  unsigned int vertex;
  Output *fixed_vertex;
  Output *short_vertex;
  int short_z;
  int short_w;
  Output *byte_vertex;
  int byte_z;
  int byte_w;
  int red;
  Output *fixed_colour;
  int red_green;
  int red_green_blue;
  int first_channel;
  Output *byte_colour;
  int two_channels;
  int three_channels;
  Output *fixed_uv;
  Output *short_uv;
  Output *byte_uv;
  Output *default_uv;

  last = index_count - 1;
  switch (index_type) {
  case 5123:
    highest = 0;
    if (last < 0) {
      break;
    }
    do {
      value = indices[last];
      if (value > highest) {
        highest = value;
      }
      last--;
    } while (last >= 0);
    break;
  case 5121:
    highest = 0;
    if (last < 0) {
      break;
    }
    do {
      byte_value = *(unsigned char *)((int)indices + last);
      if (byte_value > highest) {
        highest = byte_value;
      }
      last--;
    } while (last >= 0);
    break;
  default:
    highest = 0;
    break;
  }
  if (highest >= pipeline->unknown_54 >> 1) {
    return pipeline;
  }
  vertex_count = (highest + 1) << 16 >> 16;
  pipeline->vertex_count = vertex_count;
  position_type = pipeline->position_type;
  if (position_type == 5120) {
    position_bytes = pipeline->short_size & 255;
  } else if (position_type - 5120 == 2) {
    short_size = pipeline->short_size;
    position_bytes = (unsigned int)(short_size * 0x2000000) >> 24;
  } else {
    position_bytes = 0;
    if (position_type - 5120 == 12) {
      fixed_size = pipeline->short_size;
      position_bytes = (unsigned int)(fixed_size * 0x4000000) >> 24;
    }
  }
  has_colour = pipeline->has_colour;
  colour_bytes = 0;
  if (has_colour != 0) {
    if (pipeline->colour_type - 5120 == 1) {
      colour_bytes = pipeline->colour_size & 255;
    } else if (pipeline->colour_type - 5120 == 12) {
      colour_size = pipeline->colour_size;
      colour_bytes = (unsigned int)(colour_size * 0x4000000) >> 24;
    }
  }
  unused_flag = pipeline->unused_flag;
  has_texcoord = pipeline->has_texcoord;
  texcoord_bytes = 0;
  if (has_texcoord != 0) {
    if (pipeline->texcoord_type == 5120) {
      texcoord_bytes = pipeline->texcoord_short_size & 255;
    } else if (pipeline->texcoord_type - 5120 == 2) {
      texcoord_short_size = pipeline->texcoord_short_size;
      texcoord_bytes = (unsigned int)(texcoord_short_size * 0x2000000) >> 24;
    } else if (pipeline->texcoord_type - 5120 == 12) {
      texcoord_fixed_size = pipeline->texcoord_short_size;
      texcoord_bytes = (unsigned int)(texcoord_fixed_size * 0x4000000) >> 24;
    }
  }
  position_stride = pipeline->position_stride;
  if (position_stride == 0) {
    position_stride = position_bytes;
  }
  if (has_colour != 0) {
    colour_stride = pipeline->colour_stride;
    if (colour_stride == 0) {
      colour_stride = colour_bytes;
    }
    colour_bytes = colour_stride & 255;
  }
  if (has_texcoord != 0) {
    texcoord_stride = pipeline->texcoord_stride;
    if (texcoord_stride == 0) {
      texcoord_stride = texcoord_bytes;
    }
    texcoord_bytes = texcoord_stride & 255;
  }
  position = pipeline->position;
  colour = pipeline->colour;
  output = pipeline->output;
  texcoord = pipeline->texcoord;
  colour_type = pipeline->colour_type;
  index_kind = index_type - 5120;
  texcoord_type = pipeline->texcoord_type;
  if (!(index_kind == 1 || index_type - 5120 == 3)) {
    return pipeline;
  }
  if (vertex_count != 0) {
    vertex = 0;
    do {
      switch (position_type) {
      case 5132:
        output[vertex].unknown_0 = position->unknown_0;
        fixed_vertex = &output[vertex];
        fixed_vertex->unknown_4 = position->unknown_4;
        fixed_vertex->byte_z = position->unknown_8;
        fixed_vertex->byte_w = position->unknown_c;
        break;
      case 5120:
        output[vertex].unknown_0 = *(unsigned char *)position;
        byte_vertex = &output[vertex];
        byte_vertex->unknown_4 = AT(unsigned char, position, 1);
        if (pipeline->short_size < 3) {
          byte_z = 0;
        } else {
          byte_z = AT(unsigned char, position, 2);
        }
        byte_vertex->byte_z = byte_z;
        if (pipeline->short_size < 4) {
          byte_w = 0x10000;
        } else {
          byte_w = AT(unsigned char, position, 3);
        }
        byte_vertex->byte_w = byte_w;
        break;
      case 5122:
        output[vertex].unknown_0 = *(short *)position;
        short_vertex = &output[vertex];
        short_vertex->unknown_4 = AT(short, position, 2);
        if (pipeline->short_size < 3) {
          short_z = 0;
        } else {
          short_z = AT(short, position, 4);
        }
        short_vertex->byte_z = short_z;
        if (pipeline->short_size < 4) {
          short_w = 0x10000;
        } else {
          short_w = AT(short, position, 6);
        }
        short_vertex->byte_w = short_w;
        break;
      }
      position = (Position2 *)((int)position + (position_stride & 255));
      if (pipeline->has_colour != 0) {
        switch (colour_type) {
        case 5132:
          red = colour->unknown_0 * 256 - colour->unknown_0;
          fixed_colour = &output[vertex];
          fixed_colour->red = red;
          red_green = red | (colour->unknown_4 * 256 - colour->unknown_4) >> 8;
          fixed_colour->red = red_green;
          red_green_blue = red_green | (colour->unknown_8 * 256 - colour->unknown_8) >> 16;
          fixed_colour->red = red_green_blue;
          fixed_colour->red = red_green_blue | (colour->unknown_c * 256 - colour->unknown_c) << 8;
          break;
        case 5121:
          first_channel = *(unsigned char *)colour << 16;
          byte_colour = &output[vertex];
          byte_colour->red = first_channel;
          two_channels = first_channel | (AT(unsigned char, colour, 1) << 8);
          byte_colour->red = two_channels;
          three_channels = two_channels | AT(unsigned char, colour, 2);
          byte_colour->red = three_channels;
          byte_colour->red = three_channels | (AT(unsigned char, colour, 3) << 24);
          break;
        }
        colour = (Colour2 *)((int)colour + colour_bytes);
      } else {
        output[vertex].red = -1;
      }
      if (pipeline->has_texcoord != 0) {
        switch (texcoord_type) {
        case 5132:
          fixed_uv = &output[vertex];
          fixed_uv->unknown_14 = (texcoord->unknown_0 * 256 - texcoord->unknown_0) >> 16;
          fixed_uv->unknown_18 = (texcoord->unknown_4 * 256 - texcoord->unknown_4) >> 16;
          break;
        case 5120:
          byte_uv = &output[vertex];
          byte_uv->unknown_14 = *(unsigned char *)texcoord;
          byte_uv->unknown_18 = AT(unsigned char, texcoord, 1);
          break;
        case 5122:
          short_uv = &output[vertex];
          short_uv->unknown_14 = *(short *)texcoord >> 8;
          short_uv->unknown_18 = AT(short, texcoord, 2) >> 8;
          break;
        }
        texcoord = (Texcoord *)((int)texcoord + texcoord_bytes);
      } else {
        default_uv = &output[vertex];
        default_uv->unknown_14 = pipeline->unknown_3dfc;
        default_uv->unknown_18 = pipeline->unknown_3e00;
      }
      vertex++;
    } while (vertex < vertex_count);
  }
  MEMSET(pipeline->unknown_98, 0, pipeline->unknown_5c * 4);
  return (VertexPipeline *)MEMSET(pipeline->unknown_9c, 0, *(int *)&pipeline->unknown_54 * 4);
}
