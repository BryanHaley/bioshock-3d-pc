// Loads and draws models made of meshes.

#include "bioshock.h"

Model *Model_Create(Model *model, Engine *engine) {
  if (model == NULL) {
    model = (Model *)operator_new(200);
    if (model == NULL) {
      model = NULL;
      return model;
    }
  }
  BoneNode_CreateDefault((BoneNode *)model);
  model->methods = (MethodOffsets *)Model_methods;
  model->engine = engine;
  model->resources = engine->resources;
  model->log = engine->log;
  model->scale_z = 0x10000;
  model->scale_y = 0x10000;
  model->scale_x = 0x10000;
  model->unknown_b8 = 0;
  model->angle_z = NULL;
  model->angle_x = NULL;
  model->angle_y = 0;
  model->unknown_c4 = 1;
  return model;
}

int Model_ApplyToAllParts(AnimatedModel *model, AnyData *value) {
  unsigned int i;

  for (i = 0; model->part_count > i; i++) {
    SkeletalModel_PlayAnimationById((SkeletalModel *)((int)model->parts + 123 * i * 4), (int)value, 1);
  }
  return 1;
}

int Model_ForwardCall(Holder3 *holder, int first, int second, int third) {
  return VCALL(holder->unknown_228, 40)(holder->unknown_228, first, second, third);
}

int Model_Load(ModelView *model, char *file_name) {
  char *file_data;

  file_data = ResourceManager_Load(model->unknown_94->resource_manager, (NameBuffer *)file_name, NULL);
  if (file_data != NULL) {
    ModelLoader_Parse((AnimatedModel *)model, file_data);
    ResourceManager_Unload(model->unknown_94->resource_manager, file_name);
  }
  return 1;
}

Model *Model_SetYaw(Model *model, int yaw) {
  AnimatedModel_SetKeyEventValue((AnimatedModel *)model, 2, yaw, 0);
  return (Model *)-1;
}

int Model_ToggleMeshFrames(AnimatedModel *model, int detail) {
  unsigned int i;
  Mesh *mesh;
  unsigned int frame;
  FrameEntry *frame_entry;
  FrameData *frame_data;
  int toggled;

  for (i = 0; model->part_count > i; i++) {
    mesh = (Mesh *)((int)model->parts + 123 * i * 4);
    frame = mesh->frame_3;
    if (detail != 1) {
      if (detail == 2) {
        frame = mesh->frame_2;
      } else if (detail == 4) {
        frame = mesh->frame;
      }
    }
    if (mesh->unknown_1a8 > frame && frame != -1) {
      frame_entry = (FrameEntry *)&mesh->unknown_1a4[frame];
      frame_data = frame_entry->frame_data;
      toggled = 1 - frame_data->toggled;
      if (1 < *(unsigned int *)&frame_data->toggled) {
        toggled = 0;
      }
      frame_data->toggled = toggled;
    }
  }
  return 1;
}

int Model_Update(AnimatedModel *model, int unused, int copy_transform) {
  unsigned int i;
  Meshes *meshes;
  int mesh_offset;

  Matrix_SetIdentity((Matrix *)&model->owner);
  Matrix_SetTranslation((Matrix *)&model->owner, (int)model->position, (int)model->position_y, (int)model->position_z);
  Matrix_SetRotation((Matrix *)&model->owner, model->pitch, model->yaw, model->roll);
  for (i = 0; model->part_count > i; i++) {
    if (copy_transform != 0) {
      meshes = (Meshes *)model->parts;
      Matrix_Assign((Matrix *)((int)meshes + 123 * i * 4 + 4), (Matrix *)&model->owner);
    }
    mesh_offset = 123 * i;
    SkeletalModel_Update((int)model->parts + mesh_offset * 4, mesh_offset);
  }
  return 1;
}

Matrix *Model_Destroy(Model *model, int should_free) {
  Matrix *result;

  model->methods = (MethodOffsets *)Model_methods;
  if (model->materials != NULL) {
    Array_Delete((int)model->materials, 84, (int)MaterialRecord_Destroy, 0);
  }
  model->materials = NULL;
  if (model->meshes != NULL) {
    Array_Delete((int)model->meshes, 492, (int)SkeletalModel_Destroy, 0);
  }
  model->meshes = NULL;
  result = BoneNode_Destroy((BoneNode *)model, 0);
  if (should_free != 0) {
    return (Matrix *)operator_delete((int)model);
  }
  return result;
}

ModelHolder *ModelHolder_CreateFromFile(ModelHolder *holder, char *file_name) {
  AnimatedModel *model;

  if (holder == NULL) {
    holder = (ModelHolder *)operator_new(12);
    if (holder == NULL) {
      holder = NULL;
      return holder;
    }
  }
  holder->methods = (int)ModelHolder_methods;
  model = AnimatedModel_Create(NULL, GetApp()->game->engine);
  holder->model = model;
  if (file_name != NULL) {
    AnimatedModel_Load(model, file_name);
    ModelHolder_ResetPose(holder);
  }
  return holder;
}

ModelHolder *ModelHolder_CreateFromResource(ModelHolder *holder, int resource_id) {
  AnimatedModel *model;

  if (holder == NULL) {
    holder = (ModelHolder *)operator_new(12);
    if (holder == NULL) {
      holder = NULL;
      return holder;
    }
  }
  holder->methods = (int)ModelHolder_methods;
  model = AnimatedModel_Create(NULL, GetApp()->game->engine);
  holder->model = model;
  if (resource_id != -1) {
    AnimatedModel_LoadResource(model, (AnyData *)resource_id);
    ModelHolder_ResetPose(holder);
  }
  return holder;
}

int ModelHolder_ResetPose(ModelHolder *holder) {
  Vec3 axis;
  AnimatedModel *right_model;
  AnimatedModel *forward_model;
  AnimatedModel *up_model;

  right_model = holder->model;
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  Vec3_Copy(&right_model->right, &axis);
  forward_model = holder->model;
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  Vec3_Copy(&forward_model->forward, &axis);
  up_model = holder->model;
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  Vec3_Copy(&up_model->up, &axis);
  VCALL(holder->model, MODEL_SET_SCALE)(holder->model, 0, 0, 0);
  return VCALL(holder->model, MODEL_SET_ROTATION)(holder->model, 0xb40000, 0, 0);
}

AnimatedModel *ModelHolder_Destroy(ModelHolder *holder, int free_memory) {
  AnimatedModel *model;
  AnimatedModel *doomed_model;

  holder->methods = (int)ModelHolder_methods;
  model = holder->model;
  if (model != NULL) {
    doomed_model = model;
    VCALL(doomed_model, MODEL_DESTROY)(doomed_model, 1);
    holder->model = NULL;
    model = NULL;
  }
  if (free_memory != 0) {
    return (AnimatedModel *)operator_delete((int)holder);
  }
  return model;
}

MeshBuffers *MeshBuffers_Create(MeshBuffers *buffers) {
  if (buffers == NULL) {
    buffers = (MeshBuffers *)operator_new(12);
    if (buffers == NULL) {
      return buffers;
    }
  }
  buffers->positions = NULL;
  buffers->unknown_4 = NULL;
  buffers->mesh_buffers = NULL;
  return buffers;
}

MeshBuffers *MeshBuffers_Destroy(MeshBuffers *buffers, int free_memory) {
  MeshBuffers *result;

  if (buffers->positions != NULL) {
    Array_Delete((int)buffers->positions, 12, (int)PointSlot_Destroy, 0);
  }
  buffers->positions = NULL;
  if (buffers->unknown_4 != NULL) {
    operator_delete_array((int)buffers->unknown_4);
  }
  buffers->unknown_4 = NULL;
  result = buffers->mesh_buffers;
  if (result != NULL) {
    result = (MeshBuffers *)operator_delete_array((int)result);
  }
  if (free_memory != 0) {
    result = buffers;
  }
  buffers->mesh_buffers = NULL;
  if (free_memory != 0) {
    return (MeshBuffers *)operator_delete((int)result);
  }
  return result;
}

int DrawSingleModel(Holder *holder) {
  App *app;

  app = GetApp();
  VCALL(app->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app->game->renderer, holder->items, 1);
  return 0;
}

// Reads every mesh of a model file, with its vertices, triangles, bounds and animations.
int ModelFile_LoadMeshes(ModelFile *model_file, char *data) {
  Message2 message;
  Record2 record;
  Header3 header;
  unsigned char skip_length;
  unsigned char skip_count;
  int mesh_name[64];
  int skip_name[64];
  Holder2 holder;
  UnusedVersion source_name;
  UnusedVersion temp_z;
  short scale_x;
  short scale_y;
  short scale_z;
  unsigned char has_shared_name;
  unsigned char shared_length;
  unsigned char alpha;
  unsigned char blue;
  signed char green;
  unsigned char red;
  unsigned char count_byte;
  unsigned char second_count;
  unsigned char animation_length;
  int animation_name;
  int temp_name;
  NamePointer *name_pointer;
  Box2 box;
  unsigned int mesh_index;
  int mesh_offset;
  String *name_string;
  int length;
  int *old_data;
  unsigned int skip_index;
  int properties;
  int flags_colour;
  int flags_texture;
  int flags_alpha;
  int flags_normals;
  int has_normals;
  int has_alpha;
  int has_colour;
  int blend_bits;
  int blend_mode;
  SkeletalModel *mesh;
  SkeletalModel *copy_mesh;
  SkeletalModel *vertex_mesh;
  unsigned int vertex;
  short triangle_count;
  unsigned int index;
  SkeletalModel *box_mesh;
  int box_low_z;
  int box_high_x;
  int box_high_y;
  SkeletalModel *sphere_mesh;
  int sphere_radius;
  unsigned int extra_index;
  unsigned int animation_index;
  unsigned int pivot_index;
  int old_pivot_name;
  int old_pivot_ending;
  int old_pivot_path;
  int old_name;
  int old_ending;
  int old_path;
  MeshBuffers *vertex_buffers;
  OutValue *vertex_y;
  OutValue *vertex_z;
  signed char green_copy;
  int old_skip_name;
  int clear_offset;

  ReadUint32((int)data, (Label *)&model_file->mesh_count, (Position3 *)((int)model_file + 160));
  box.has_alpha = 0;
  mesh_index = 0;
  model_file->meshes =
      (Meshes2 *)Array_New(model_file->mesh_count, 492, 1, (int)SkeletalModel_CreateEmpty, box.has_alpha);
  for (; *(unsigned int *)&model_file->mesh_count > mesh_index; mesh_index = mesh_index + 1) {
    clear_offset = 123 * mesh_index;
    SkeletalModel_Clear((SkeletalModel *)((int)model_file->meshes + clear_offset * 4));
    SkeletalModel_SetEngine((SkeletalModel *)((int)model_file->meshes + clear_offset * 4), model_file->engine);
  }
  record.unknown_4 = 0;
  SPRINTF(&message, "> Loading model with %d meshes...\n", model_file->mesh_count);
  Log_Print(model_file->log, (char *)&message, 0);
  if ((model_file->flags & 8) != 0) {
    SPRINTF(&message, "\t> Models is skinned (has bones).\n");
    Log_Print(model_file->log, (char *)&message, 0);
  }
  header.has_normals = 0;
  message.blue = (int)&blue;
  message.green_2 = (int)&green;
  message.alpha = (int)&alpha;
  message.green = (int)&green;
  while (*(unsigned int *)&model_file->mesh_count > *(unsigned int *)&record.unknown_4) {
    mesh_offset = 123 * record.unknown_4;
    ReadInt16((int)data, (NodeId *)((int)model_file->meshes + mesh_offset * 4 + 328),
              (PngImage *)((int)model_file + 160));
    ReadBytes((int)data, (FileSignature *)&header, 1, (PngImage *)((int)model_file + 160));
    ReadCursor_ReadString((int)data, (char *)mesh_name, header.unknown_0, (PngImage *)((int)model_file + 160));
    ReadBytes((int)data, (FileSignature *)&skip_count, 1, (PngImage *)((int)model_file + 160));
    name_string = (String *)((int)model_file->meshes + mesh_offset * 4 + 128);
    temp_z.name = (int)mesh_name;
    source_name.name = 0;
    holder.old_skip_name = (int)mesh_name;
    length = (int)String_TextLength(name_string, (char *)mesh_name);
    if (name_string->data == NULL || (unsigned int)String_Capacity(name_string) < (unsigned int)length) {
      old_data = (int *)name_string->data;
      FREE(old_data);
      if (String_Allocate(name_string, length) == NULL) {
        goto next_step;
      }
    }
    *(int *)name_string->data = length;
    String_CopyChars(name_string, (char *)holder.old_skip_name);
  next_step:;
    if (source_name.name != 0) {
      operator_delete_array(temp_z.name);
    }
    skip_index = 0;
    for (; skip_index < skip_count; skip_index = skip_index + 1) {
      ReadBytes((int)data, (FileSignature *)&skip_length, 1, (PngImage *)((int)model_file + 160));
      ReadCursor_ReadString((int)data, (char *)skip_name, skip_length, (PngImage *)((int)model_file + 160));
      source_name.name = (int)skip_name;
      String_CreateFromTextRef((String *)&holder, (ImageSource *)&source_name, NULL);
      old_skip_name = holder.old_skip_name;
      FREE(old_skip_name);
    }
    header.unknown_8 = 0;
    SPRINTF(&message, "\t> Loading mesh %s...\n", mesh_name);
    Log_Print(model_file->log, (char *)&message, 0);
    ReadInt32((int)data, (OutValue *)((int)model_file->meshes + mesh_offset * 4 + 340),
              (PngImage *)((int)model_file + 160));
    ReadInt32((int)data, (OutValue *)((int)model_file->meshes + mesh_offset * 4 + 344),
              (PngImage *)((int)model_file + 160));
    ReadInt32((int)data, (OutValue *)((int)model_file->meshes + mesh_offset * 4 + 348),
              (PngImage *)((int)model_file + 160));
    ReadInt16((int)data, (NodeId *)&holder, (PngImage *)((int)model_file + 160));
    ReadInt16((int)data, (NodeId *)&source_name, (PngImage *)((int)model_file + 160));
    ReadInt16((int)data, (NodeId *)&temp_z, (PngImage *)((int)model_file + 160));
    *(int *)((int)model_file->meshes + mesh_offset * 4 + 352) = 360 * *(short *)&holder;
    *(int *)((int)model_file->meshes + mesh_offset * 4 + 356) = 360 * *(short *)&source_name;
    *(int *)((int)model_file->meshes + mesh_offset * 4 + 360) = 360 * *(short *)&temp_z;
    ReadInt16((int)data, (NodeId *)&scale_x, (PngImage *)((int)model_file + 160));
    ReadInt16((int)data, (NodeId *)&scale_y, (PngImage *)((int)model_file + 160));
    ReadInt16((int)data, (NodeId *)&scale_z, (PngImage *)((int)model_file + 160));
    *(int *)((int)model_file->meshes + mesh_offset * 4 + 364) = scale_x * 257;
    *(int *)((int)model_file->meshes + mesh_offset * 4 + 368) = scale_y * 257;
    *(int *)((int)model_file->meshes + mesh_offset * 4 + 372) = scale_z * 257;
    ReadBytes((int)data, (FileSignature *)&has_shared_name, 1, (PngImage *)((int)model_file + 160));
    if (has_shared_name != 0) {
      ReadBytes((int)data, (FileSignature *)&shared_length, 1, (PngImage *)((int)model_file + 160));
      ReadCursor_ReadString((int)data, (char *)&box, shared_length, (PngImage *)((int)model_file + 160));
      break;
    }
    ReadInt32((int)data, (OutValue *)&record, (PngImage *)((int)model_file + 160));
    properties = record.properties;
    if (properties == 0) {
      model_file->has_bad_mesh = 1;
      break;
    }
    if ((properties & 65280) != 0) {
      header.unknown_8 = 1;
      flags_colour = (int)model_file->meshes + mesh_offset * 4 + 337;
      *(signed char *)flags_colour = *(signed char *)flags_colour | 2;
    }
    has_colour = 0;
    if ((properties & 0xff0000) != 0) {
      flags_texture = (int)model_file->meshes + mesh_offset * 4 + 337;
      *(signed char *)flags_texture = *(signed char *)flags_texture | 4;
      has_colour = 1;
    }
    has_alpha = 0;
    if ((properties & 0xf000000) != 0) {
      flags_alpha = (int)model_file->meshes + mesh_offset * 4 + 337;
      *(signed char *)flags_alpha = *(signed char *)flags_alpha | 8;
      has_alpha = 1;
    }
    if ((properties & 1) != 0) {
      header.has_normals = 1;
      flags_normals = (int)model_file->meshes + mesh_offset * 4 + 337;
      *(signed char *)flags_normals = *(signed char *)flags_normals | 1;
    }
    ReadUint16((int)data, (OutValue *)&shared_length, (Position4 *)((int)model_file + 160));
    has_normals = header.has_normals;
    box.has_alpha = has_alpha;
    box.has_normals = has_normals;
    SPRINTF(&message, "\t\t> Properties: vertex colour =  %d, texture = %d, vertex alpha = %d, normals = %d\n",
            has_colour, header.unknown_8, box.has_alpha, box.has_normals);
    Log_Print(model_file->log, (char *)&message, 0);
    blend_bits = record.properties & -268435456;
    blend_mode = blend_bits >> 28;
    *(int *)((int)model_file->meshes + mesh_offset * 4 + 304) = blend_bits;
    *(int *)((int)model_file->meshes + mesh_offset * 4 + 304) = blend_mode;
    SPRINTF(&message, "\t\t> Blend Mode = %d\n", blend_mode);
    Log_Print(model_file->log, (char *)&message, 0);
    ReadInt32((int)data, (OutValue *)((int)model_file->meshes + mesh_offset * 4 + 296),
              (PngImage *)((int)model_file + 160));
    SPRINTF(&message, "\t\t> Number of vertices = %d\n", *(int *)((int)model_file->meshes + mesh_offset * 4 + 296));
    Log_Print(model_file->log, (char *)&message, 0);
    *(int *)((int)model_file->meshes + mesh_offset * 4 + 276) = (int)MeshBuffers_Create(NULL);
    box.has_alpha = 0;
    *(int *)*(int *)((int)model_file->meshes + mesh_offset * 4 + 276) =
        Array_New(*(int *)((int)model_file->meshes + mesh_offset * 4 + 296), 12, 1, (int)Vec3_Create, box.has_alpha);
    AT(int, *(int *)((int)model_file->meshes + mesh_offset * 4 + 276), 4) =
        (int)operator_new_array(*(int *)((int)model_file->meshes + mesh_offset * 4 + 296) * 4);
    AT(int, *(int *)((int)model_file->meshes + mesh_offset * 4 + 276), 8) =
        (int)operator_new_array(*(int *)((int)model_file->meshes + mesh_offset * 4 + 296) * 2);
    mesh = (SkeletalModel *)((int)model_file->meshes + mesh_offset * 4);
    MEMSET(mesh->base_mesh->unknown_4, 255, mesh->vertex_count * 4);
    copy_mesh = (SkeletalModel *)((int)model_file->meshes + mesh_offset * 4);
    copy_mesh->animated_mesh = copy_mesh->base_mesh;
    vertex = 0;
    for (;
         *(unsigned int *)&(vertex_mesh = (SkeletalModel *)((int)model_file->meshes + mesh_offset * 4))->vertex_count >
         vertex;
         vertex = vertex + 1) {
      ReadInt32((int)data, (OutValue *)&vertex_mesh->base_mesh->positions->offset[vertex],
                (PngImage *)((int)model_file + 160));
      ReadInt32((int)data,
                (OutValue *)(*(int *)*(int *)((int)model_file->meshes + mesh_offset * 4 + 276) + vertex * 12 + 4),
                (PngImage *)((int)model_file + 160));
      ReadInt32((int)data,
                (OutValue *)(*(int *)*(int *)((int)model_file->meshes + mesh_offset * 4 + 276) + vertex * 12 + 8),
                (PngImage *)((int)model_file + 160));
      vertex_buffers = (MeshBuffers *)*(int *)((int)model_file->meshes + mesh_offset * 4 + 276);
      vertex_buffers->positions->offset[vertex].x = vertex_buffers->positions->offset[vertex].x
                                                    << model_file->scale_shift;
      vertex_y = (OutValue *)(*(int *)*(int *)((int)model_file->meshes + mesh_offset * 4 + 276) + vertex * 12);
      vertex_y->unknown_4 = vertex_y->unknown_4 << model_file->scale_shift;
      vertex_z = (OutValue *)(*(int *)*(int *)((int)model_file->meshes + mesh_offset * 4 + 276) + vertex * 12);
      vertex_z->unknown_8 = vertex_z->unknown_8 << model_file->scale_shift;
      if (header.has_normals != 0) {
        ReadInt16((int)data, (NodeId *)&red, (PngImage *)((int)model_file + 160));
        ReadInt16((int)data, (NodeId *)&count_byte, (PngImage *)((int)model_file + 160));
        ReadInt16((int)data, (NodeId *)&second_count, (PngImage *)((int)model_file + 160));
      }
      if (has_colour != 0) {
        ReadBytes((int)data, (FileSignature *)&red, 1, (PngImage *)((int)model_file + 160));
        ReadBytes((int)data, (FileSignature *)message.green_2, 1, (PngImage *)((int)model_file + 160));
        ReadBytes((int)data, (FileSignature *)message.blue, 1, (PngImage *)((int)model_file + 160));
        if (has_alpha == 0) {
          alpha = 0;
        } else {
          ReadBytes((int)data, (FileSignature *)message.alpha, 1, (PngImage *)((int)model_file + 160));
        }
        *(int *)(AT(int, *(int *)((int)model_file->meshes + mesh_offset * 4 + 276), 4) + vertex * 4) =
            (alpha << 24) | (blue << 16) | (unsigned char)green << 8 | red;
      }
      if (header.unknown_8 != 0) {
        ReadBytes((int)data, (FileSignature *)&red, 1, (PngImage *)((int)model_file + 160));
        ReadBytes((int)data, (FileSignature *)message.green, 1, (PngImage *)((int)model_file + 160));
        green_copy = green;
        *(unsigned char *)(AT(int, *(int *)((int)model_file->meshes + mesh_offset * 4 + 276), 8) + vertex * 2) =
            (signed char)red;
        *(signed char *)(AT(int, *(int *)((int)model_file->meshes + mesh_offset * 4 + 276), 8) + vertex * 2 + 1) =
            green_copy;
      }
    }
    ReadInt16((int)data, (NodeId *)((int)model_file->meshes + mesh_offset * 4 + 300),
              (PngImage *)((int)model_file + 160));
    triangle_count = *(short *)((int)model_file->meshes + mesh_offset * 4 + 300);
    *(int *)((int)model_file->meshes + mesh_offset * 4 + 288) = (int)operator_new_array(triangle_count * 6);
    SPRINTF(&message, "\t\t> Reading in %d indices...\n", *(short *)((int)model_file->meshes + mesh_offset * 4 + 300));
    Log_Print(model_file->log, (char *)&message, 0);
    index = 0;
    for (; index < (unsigned int)(triangle_count * 3); index = index + 1) {
      ReadUint16((int)data, (OutValue *)(*(int *)((int)model_file->meshes + mesh_offset * 4 + 288) + index * 2),
                 (Position4 *)((int)model_file + 160));
    }
    ReadInt32((int)data, (OutValue *)((int)model_file->meshes + mesh_offset * 4 + 236),
              (PngImage *)((int)model_file + 160));
    ReadInt32((int)data, (OutValue *)((int)model_file->meshes + mesh_offset * 4 + 240),
              (PngImage *)((int)model_file + 160));
    ReadInt32((int)data, (OutValue *)((int)model_file->meshes + mesh_offset * 4 + 244),
              (PngImage *)((int)model_file + 160));
    ReadInt32((int)data, (OutValue *)((int)model_file->meshes + mesh_offset * 4 + 248),
              (PngImage *)((int)model_file + 160));
    ReadInt32((int)data, (OutValue *)((int)model_file->meshes + mesh_offset * 4 + 252),
              (PngImage *)((int)model_file + 160));
    ReadInt32((int)data, (OutValue *)((int)model_file->meshes + mesh_offset * 4 + 256),
              (PngImage *)((int)model_file + 160));
    BoundingBox_BuildCorners((BoundingBox *)((int)model_file->meshes + mesh_offset * 4 + 140));
    box_mesh = (SkeletalModel *)((int)model_file->meshes + mesh_offset * 4);
    box_low_z = box_mesh->box_low_z;
    box_high_x = box_mesh->box_high_x;
    box_high_y = box_mesh->box_high_y;
    box.has_alpha = box_mesh->unknown_f4;
    box.has_normals = box_low_z;
    box.box_high_x = box_high_x;
    box.box_high_y = box_high_y;
    SPRINTF(&message, "\t\t> Bounding Box (%d,%d,%d,%d,%d,%d)\n", box_mesh->unknown_ec, box_mesh->unknown_f0,
            box.has_alpha, box.has_normals, box.box_high_x, box.box_high_y);
    Log_Print(model_file->log, (char *)&message, 0);
    ReadInt32((int)data, (OutValue *)((int)model_file->meshes + mesh_offset * 4 + 260),
              (PngImage *)((int)model_file + 160));
    ReadInt32((int)data, (OutValue *)((int)model_file->meshes + mesh_offset * 4 + 264),
              (PngImage *)((int)model_file + 160));
    ReadInt32((int)data, (OutValue *)((int)model_file->meshes + mesh_offset * 4 + 268),
              (PngImage *)((int)model_file + 160));
    ReadInt32((int)data, (OutValue *)((int)model_file->meshes + mesh_offset * 4 + 272),
              (PngImage *)((int)model_file + 160));
    sphere_mesh = (SkeletalModel *)((int)model_file->meshes + mesh_offset * 4);
    sphere_radius = sphere_mesh->sphere_radius;
    box.has_alpha = sphere_mesh->unknown_10c;
    box.has_normals = sphere_radius;
    SPRINTF(&message, "\t\t> Bounding Sphere (%d,%d,%d,%d)\n", sphere_mesh->clear_list, sphere_mesh->unknown_108,
            box.has_alpha, box.has_normals);
    Log_Print(model_file->log, (char *)&message, 0);
    ReadInt32((int)data, (OutValue *)((int)model_file->meshes + mesh_offset * 4 + 308),
              (PngImage *)((int)model_file + 160));
    ReadBytes((int)data, (FileSignature *)&red, 1, (PngImage *)((int)model_file + 160));
    extra_index = 0;
    while (extra_index < red) {
      ReadBytes((int)data, (FileSignature *)&count_byte, 1, (PngImage *)((int)model_file + 160));
      ReadCursor_ReadString((int)data, (char *)&message, count_byte, (PngImage *)((int)model_file + 160));
      extra_index = extra_index + 1;
      *(unsigned char *)((int)&message + count_byte) = 0;
    }
    ReadBytes((int)data, (FileSignature *)&count_byte, 1, (PngImage *)((int)model_file + 160));
    animation_index = 0;
    for (; animation_index < count_byte; animation_index = animation_index + 1) {
      ReadUint16((int)data, (OutValue *)&second_count, (Position4 *)((int)model_file + 160));
      ReadBytes((int)data, (FileSignature *)&animation_length, 1, (PngImage *)((int)model_file + 160));
      ReadCursor_ReadString((int)data, (char *)&message, animation_length, (PngImage *)((int)model_file + 160));
      *(unsigned char *)((int)&message + animation_length) = 0;
      name_pointer = (NamePointer *)&message;
      animation_name = 0;
      String_CreateFromTextRef((String *)&temp_name, (ImageSource *)&name_pointer, NULL);
      String_Assign((BoundingBox *)&animation_name, &temp_name);
      old_name = temp_name;
      FREE(old_name);
      String_CreateLimited4((String *)&temp_name, ".ani", NULL);
      String_Append((String *)&animation_name, (String *)&temp_name);
      old_ending = temp_name;
      FREE(old_ending);
      AnimationManager_Load(model_file->engine->animations, (String *)&animation_name);
      SkeletalModel_PlayAnimationByName((SkeletalModel *)((int)model_file->meshes + mesh_offset * 4),
                                        (String *)&animation_name, 1);
      old_path = animation_name;
      FREE(old_path);
    }
    ReadBytes((int)data, (FileSignature *)&second_count, 1, (PngImage *)((int)model_file + 160));
    pivot_index = 0;
    for (; pivot_index < second_count; pivot_index = pivot_index + 1) {
      ReadBytes((int)data, (FileSignature *)&animation_length, 1, (PngImage *)((int)model_file + 160));
      ReadCursor_ReadString((int)data, (char *)&message, animation_length, (PngImage *)((int)model_file + 160));
      *(unsigned char *)((int)&message + animation_length) = 0;
      name_pointer = (NamePointer *)&message;
      animation_name = 0;
      String_CreateFromTextRef((String *)&temp_name, (ImageSource *)&name_pointer, NULL);
      String_Assign((BoundingBox *)&animation_name, &temp_name);
      old_pivot_name = temp_name;
      FREE(old_pivot_name);
      String_CreateLimited4((String *)&temp_name, ".piv", NULL);
      String_Append((String *)&animation_name, (String *)&temp_name);
      old_pivot_ending = temp_name;
      FREE(old_pivot_ending);
      AnimationManager_Load(model_file->engine->animations, (String *)&animation_name);
      SkeletalModel_PlayAnimationByName((SkeletalModel *)((int)model_file->meshes + mesh_offset * 4),
                                        (String *)&animation_name, 1);
      old_pivot_path = animation_name;
      FREE(old_pivot_path);
    }
    SPRINTF(&message, "\t\t> Mesh material id %d.\n", *(int *)((int)model_file->meshes + mesh_offset * 4 + 308));
    Log_Print(model_file->log, (char *)&message, 0);
    record.unknown_4 = record.unknown_4 + 1;
  }
  return 1;
}

int ModelLoader_Parse(AnimatedModel *loader, char *data) {
  char message[256];
  unsigned char major;
  unsigned char minor;
  int vertex;
  Resource *resource;
  AnimatedModel *loader_for_mesh;
  AnimatedModel *loader_for_frames;

  SPRINTF(message, "> Loading Resource _id %d...\n", loader->file_name);
  Log_Print(loader->log, message, 0);
  major = *(signed char *)&*data;
  minor = *(signed char *)&data[1];
  SPRINTF(message, "> Model format version = %d.%d\n", major, minor);
  Log_Print(loader->log, message, 0);
  if (major != 2 || minor != 0) {
    Log_Print(loader->log, "> ERROR: This model file version doesn't match version expected by game! Aborting.\n", 0);
    return 0;
  }
  loader->unknown_a0 = 4;
  ReadBytes((int)data, (FileSignature *)&loader->unknown_bc, 1, (PngImage *)&loader->unknown_a0);
  loader_for_mesh = loader;
  VCALL(loader_for_mesh, MODEL_LOAD_MESHES)(loader_for_mesh, data);
  loader_for_frames = loader;
  VCALL(loader_for_frames, MODEL_READ_RECORDS)(loader_for_frames, data);
  if ((loader->unknown_bc & 8) != 0) {
    vertex = 0;
    loader->parts->vertex_bindings = (VertexBindings *)operator_new_array(loader->parts->vertex_count * 8);
    for (; loader->parts->vertex_count > vertex; vertex++) {
      ReadBytes((int)data, (FileSignature *)((int)loader->parts->vertex_bindings + vertex * 8 + 4), 1,
                (PngImage *)&loader->unknown_a0);
      ReadBytes((int)data, (FileSignature *)((int)loader->parts->vertex_bindings + vertex * 8 + 5), 1,
                (PngImage *)&loader->unknown_a0);
      ReadUint16((int)data, (OutValue *)((int)loader->parts->vertex_bindings + vertex * 8 + 6),
                 (Position4 *)&loader->unknown_a0);
    }
    SkeletalModel_LoadBones(loader->parts, data, (PngImage *)&loader->unknown_a0);
    if (loader->parts->has_animated_mesh == 0) {
      SkeletalModel_CreateAnimatedMesh(loader->parts, (int *)loader->parts->has_animated_mesh);
    }
  }
  resource = (Resource *)((int)loader + 152);
  ResourceManager_UnloadById(resource->resource_manager, resource->angle_x);
  return 1;
}

void ModelNode_UpdateTransform(ModelNode *node) {
  unsigned int mesh_count;
  unsigned int i;

  Matrix_SetIdentity(&node->transform);
  Matrix_SetTranslation(&node->transform, (int)node->transform.vector.x, (int)node->transform.vector.y,
                        node->transform.vector.z);
  Matrix_SetRotation(&node->transform, (CameraNode *)node->transform.vector_4.w,
                     (CameraNode *)node->transform.vector_4.z, (CameraNode *)AT(int, node, 180));
  mesh_count = (unsigned int)node->transform.vector_3.y;
  for (i = 0; mesh_count > i; i++) {
  }
}

void ReflectionMatrix_ComputeCoords(Vec3 *normals, int *coords, int count, ReflectionMatrix *matrix) {
  int m11;
  int m12;
  int m20;
  int m21;
  int m01;
  int m02;
  int m00;
  int m10;
  int m22;
  int index;
  Vec3 *normal;
  int x;
  int y;
  int z;
  int written;
  int next_written;

  m11 = matrix->m_5;
  m12 = matrix->m_6;
  m20 = matrix->m_7;
  m21 = matrix->m_8;
  m01 = matrix->m_2;
  m02 = matrix->m_3;
  m00 = matrix->m;
  m10 = matrix->m_4;
  m22 = matrix->m_9;
  index = 0;
  written = 0;
  for (; index < count; index++) {
    normal = (Vec3 *)((int)normals + index * 16);
    x = *(int *)((int)normals + index * 16) >> 6;
    y = normal->y >> 6;
    z = normal->z >> 6;
    if (((z * (m22 >> 6) >> 10) + ((y * (m12 >> 6) >> 10) + (x * (m02 >> 6) >> 10))) * 64 <= 0) {
      coords[written] =
          ((z * (m20 >> 6) >> 10) + ((y * (m10 >> 6) >> 10) + (x * (m00 >> 6) >> 10))) * 64 + 0x10000 >> 1;
      next_written = written + 2;
      coords[written + 1] =
          (0x10000 - ((z * (m21 >> 6) >> 10) + ((y * (m11 >> 6) >> 10) + (x * (m01 >> 6) >> 10))) * 64) >> 1;
      written = next_written;
    }
  }
}
