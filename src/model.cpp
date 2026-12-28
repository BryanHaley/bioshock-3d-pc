// Loads and draws models made of meshes.

#include "bioshock.h"

Model::Model(GameEngine *engine) {
  this->engine = engine;
  resources = engine->resources;
  log = engine->log;
  scale_z = 0x10000;
  scale_y = 0x10000;
  scale_x = 0x10000;
  scale_shift = 0;
  roll = NULL;
  yaw = NULL;
  pitch = NULL;
  animation_speed = 1;
}

int Model::ApplyToAllParts(AnyData *value) {
  unsigned int i;

  for (i = 0; part_count > i; i++) {
    ((SkeletalModel *)((int)meshes + 123 * i * 4))->PlayAnimationById((int)value, 1);
  }
  return 1;
}

int Model::ForwardCall(int first, int second, int third) {
  return VCALL(AT(int *, this, 552), 40)(AT(int *, this, 552), first, second, third);
}

int Model_Load(ModelView *model, char *file_name) {
  char *file_data;

  file_data = model->unknown_94->resource_manager->Load((NameBuffer *)file_name, NULL);
  if (file_data != NULL) {
    ((AnimatedModel *)model)->Parse(file_data);
    model->unknown_94->resource_manager->Unload(file_name);
  }
  return 1;
}

Model *Model::SetYaw3(int yaw) {
  ((AnimatedModel *)this)->SetKeyEventValue(2, yaw, 0);
  return (Model *)-1;
}

int Model::ToggleMeshFrames(int detail) {
  unsigned int i;
  Mesh *mesh;
  unsigned int frame;
  FrameEntry *frame_entry;
  FrameData *frame_data;
  int toggled;

  for (i = 0; part_count > i; i++) {
    mesh = (Mesh *)((int)meshes + 123 * i * 4);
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

int Model::Update(int unused, int copy_transform) {
  unsigned int i;
  Meshes *meshes;
  int mesh_offset;

  ((Matrix *)&owner)->SetIdentity();
  ((Matrix *)&owner)->SetTranslation((int)position, (int)position_y, (int)position_z);
  ((Matrix *)&owner)->SetRotation(pitch, yaw, roll);
  for (i = 0; part_count > i; i++) {
    if (copy_transform != 0) {
      meshes = (Meshes *)this->meshes;
      ((Matrix *)((int)meshes + 123 * i * 4 + 4))->Assign((Matrix *)&owner);
    }
    mesh_offset = 123 * i;
    SkeletalModel_Update((int)this->meshes + mesh_offset * 4, mesh_offset);
  }
  return 1;
}

Model::~Model() {
  if (materials != NULL) {
    Array_Delete((int)materials, 84, (int)MaterialRecord_Destroy, 0);
  }
  materials = NULL;
  if (meshes != NULL) {
    Array_Delete((int)meshes, 492, (int)SkeletalModel_Destroy, 0);
  }
  meshes = NULL;
}

ModelHolder::ModelHolder(char *file_name) {
  AnimatedModel *model;

  model = new AnimatedModel(GetApp()->game->engine);
  this->model = model;
  if (file_name != NULL) {
    model->Load(file_name);
    ResetPose();
  }
}

ModelHolder::ModelHolder(int resource_id) {
  AnimatedModel *model;

  model = new AnimatedModel(GetApp()->game->engine);
  this->model = model;
  if (resource_id != -1) {
    model->LoadResource((AnyData *)resource_id);
    ResetPose();
  }
}

int ModelHolder::ResetPose() {
  Vec3 axis;
  AnimatedModel *right_model;
  AnimatedModel *forward_model;
  AnimatedModel *up_model;

  right_model = model;
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  right_model->right.Copy2(&axis);
  forward_model = model;
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  forward_model->forward.Copy2(&axis);
  up_model = model;
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  up_model->up.Copy2(&axis);
  model->SetScale(0, 0, 0);
  return model->SetRotation(0xb40000, 0, 0);
}

ModelHolder::~ModelHolder() {
  AnimatedModel *model;
  AnimatedModel *doomed_model;

  model = this->model;
  if (model != NULL) {
    doomed_model = model;
    delete doomed_model;
    this->model = NULL;
    model = NULL;
  }
}

MeshBuffers::MeshBuffers() {
  positions = NULL;
  unknown_4 = NULL;
  mesh_buffers = NULL;
}

MeshBuffers::~MeshBuffers() {
  MeshBuffers *result;

  if (positions != NULL) {
    Array_Delete((int)positions, 12, (int)PointSlot_Destroy, 0);
  }
  positions = NULL;
  if (unknown_4 != NULL) {
    operator delete[]((void *)(int)unknown_4);
  }
  unknown_4 = NULL;
  result = mesh_buffers;
  if (result != NULL) {
    operator delete[]((void *)(int)result);
  }
  mesh_buffers = NULL;
}

int ListHolder::DrawSingleModel() {
  App *app;

  app = GetApp();
  app->game->renderer->DrawScaledModel((Model *)items, 1);
  return 0;
}

// Reads every mesh of a model file, with its vertices, triangles, bounds and animations.
int Model::LoadMeshes(char *data) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    Box2 box;
    NamePointer *name_pointer;
    int temp_name;
    int animation_name;
    alignas(4) unsigned char animation_length;
    alignas(4) unsigned char second_count;
    alignas(4) unsigned char count_byte;
    alignas(4) unsigned char red;
    alignas(4) signed char green;
    alignas(4) unsigned char blue;
    alignas(4) unsigned char alpha;
    alignas(4) unsigned char shared_length;
    alignas(4) unsigned char has_shared_name;
    alignas(4) short scale_z;
    alignas(4) short scale_y;
    alignas(4) short scale_x;
    UnusedVersion temp_z;
    UnusedVersion source_name;
    Holder2 holder;
    int skip_name[64];
    int mesh_name[64];
    alignas(4) unsigned char skip_count;
    alignas(4) unsigned char skip_length;
    Header3 header;
    Record2 record;
    Message2 message;
  } together;
  auto &box = together.box;
  auto &name_pointer = together.name_pointer;
  auto &temp_name = together.temp_name;
  auto &animation_name = together.animation_name;
  auto &animation_length = together.animation_length;
  auto &second_count = together.second_count;
  auto &count_byte = together.count_byte;
  auto &red = together.red;
  auto &green = together.green;
  auto &blue = together.blue;
  auto &alpha = together.alpha;
  auto &shared_length = together.shared_length;
  auto &has_shared_name = together.has_shared_name;
  auto &scale_z = together.scale_z;
  auto &scale_y = together.scale_y;
  auto &scale_x = together.scale_x;
  auto &temp_z = together.temp_z;
  auto &source_name = together.source_name;
  auto &holder = together.holder;
  auto &skip_name = together.skip_name;
  auto &mesh_name = together.mesh_name;
  auto &skip_count = together.skip_count;
  auto &skip_length = together.skip_length;
  auto &header = together.header;
  auto &record = together.record;
  auto &message = together.message;
#else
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
#endif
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

  ReadUint32((int)data, (Vec3 *)&part_count, (Position3 *)((int)this + 160));
  box.has_alpha = 0;
  mesh_index = 0;
  meshes = (Meshes2 *)Array_New(*(int *)&part_count, 492, 1, (int)SkeletalModel_CreateEmpty, box.has_alpha);
  for (; *&part_count > mesh_index; mesh_index = mesh_index + 1) {
    clear_offset = 123 * mesh_index;
    ((SkeletalModel *)((int)meshes + clear_offset * 4))->Clear();
    ((SkeletalModel *)((int)meshes + clear_offset * 4))->SetEngine(engine);
  }
  record.unknown_4 = 0;
  SPRINTF(&message, "> Loading model with %d meshes...\n", *(int *)&part_count);
  log->Print((char *)&message, 0);
  if ((flags & 8) != 0) {
    SPRINTF(&message, "\t> Models is skinned (has bones).\n");
    log->Print((char *)&message, 0);
  }
  header.has_normals = 0;
  message.blue = (int)&blue;
  message.green_2 = (int)&green;
  message.alpha = (int)&alpha;
  message.green = (int)&green;
  while (*&part_count > *(unsigned int *)&record.unknown_4) {
    mesh_offset = 123 * record.unknown_4;
    ReadInt16((int)data, (NodeId *)((int)meshes + mesh_offset * 4 + 328), (BufferedImage *)((int)this + 160));
    ReadBytes((int)data, (FileSignature *)&header, 1, (BufferedImage *)((int)this + 160));
    ReadCursor_ReadString((int)data, (char *)mesh_name, header.unknown_0, (BufferedImage *)((int)this + 160));
    ReadBytes((int)data, (FileSignature *)&skip_count, 1, (BufferedImage *)((int)this + 160));
    name_string = (String *)((int)meshes + mesh_offset * 4 + 128);
    temp_z.name = (int)mesh_name;
    source_name.name = 0;
    holder.old_skip_name = (int)mesh_name;
    length = (int)name_string->TextLength((char *)mesh_name);
    if (name_string->data == NULL || (unsigned int)name_string->Capacity() < (unsigned int)length) {
      old_data = (int *)name_string->data;
      FREE(old_data);
      if (name_string->Allocate(length) == NULL) {
        goto next_step;
      }
    }
    *(int *)name_string->data = length;
    name_string->CopyChars((char *)holder.old_skip_name);
  next_step:;
    if (source_name.name != 0) {
      operator delete[]((void *)temp_z.name);
    }
    skip_index = 0;
    for (; skip_index < skip_count; skip_index = skip_index + 1) {
      ReadBytes((int)data, (FileSignature *)&skip_length, 1, (BufferedImage *)((int)this + 160));
      ReadCursor_ReadString((int)data, (char *)skip_name, skip_length, (BufferedImage *)((int)this + 160));
      source_name.name = (int)skip_name;
      String_CreateFromTextRef((String *)&holder, (ImageSource *)&source_name, NULL);
      old_skip_name = holder.old_skip_name;
      FREE(old_skip_name);
    }
    header.unknown_8 = 0;
    SPRINTF(&message, "\t> Loading mesh %s...\n", mesh_name);
    log->Print((char *)&message, 0);
    ReadInt32((int)data, (OutValue *)((int)meshes + mesh_offset * 4 + 340), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)meshes + mesh_offset * 4 + 344), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)meshes + mesh_offset * 4 + 348), (BufferedImage *)((int)this + 160));
    ReadInt16((int)data, (NodeId *)&holder, (BufferedImage *)((int)this + 160));
    ReadInt16((int)data, (NodeId *)&source_name, (BufferedImage *)((int)this + 160));
    ReadInt16((int)data, (NodeId *)&temp_z, (BufferedImage *)((int)this + 160));
    *(int *)((int)meshes + mesh_offset * 4 + 352) = 360 * *(short *)&holder;
    *(int *)((int)meshes + mesh_offset * 4 + 356) = 360 * *(short *)&source_name;
    *(int *)((int)meshes + mesh_offset * 4 + 360) = 360 * *(short *)&temp_z;
    ReadInt16((int)data, (NodeId *)&scale_x, (BufferedImage *)((int)this + 160));
    ReadInt16((int)data, (NodeId *)&scale_y, (BufferedImage *)((int)this + 160));
    ReadInt16((int)data, (NodeId *)&scale_z, (BufferedImage *)((int)this + 160));
    *(int *)((int)meshes + mesh_offset * 4 + 364) = scale_x * 257;
    *(int *)((int)meshes + mesh_offset * 4 + 368) = scale_y * 257;
    *(int *)((int)meshes + mesh_offset * 4 + 372) = scale_z * 257;
    ReadBytes((int)data, (FileSignature *)&has_shared_name, 1, (BufferedImage *)((int)this + 160));
    if (has_shared_name != 0) {
      ReadBytes((int)data, (FileSignature *)&shared_length, 1, (BufferedImage *)((int)this + 160));
      ReadCursor_ReadString((int)data, (char *)&box, shared_length, (BufferedImage *)((int)this + 160));
      break;
    }
    ReadInt32((int)data, (OutValue *)&record, (BufferedImage *)((int)this + 160));
    properties = record.properties;
    if (properties == 0) {
      has_bad_mesh = 1;
      break;
    }
    if ((properties & 65280) != 0) {
      header.unknown_8 = 1;
      flags_colour = (int)meshes + mesh_offset * 4 + 337;
      *(signed char *)flags_colour = *(signed char *)flags_colour | 2;
    }
    has_colour = 0;
    if ((properties & 0xff0000) != 0) {
      flags_texture = (int)meshes + mesh_offset * 4 + 337;
      *(signed char *)flags_texture = *(signed char *)flags_texture | 4;
      has_colour = 1;
    }
    has_alpha = 0;
    if ((properties & 0xf000000) != 0) {
      flags_alpha = (int)meshes + mesh_offset * 4 + 337;
      *(signed char *)flags_alpha = *(signed char *)flags_alpha | 8;
      has_alpha = 1;
    }
    if ((properties & 1) != 0) {
      header.has_normals = 1;
      flags_normals = (int)meshes + mesh_offset * 4 + 337;
      *(signed char *)flags_normals = *(signed char *)flags_normals | 1;
    }
    ReadUint16((int)data, (OutValue *)&shared_length, (Position4 *)((int)this + 160));
    has_normals = header.has_normals;
    box.has_alpha = has_alpha;
    box.has_normals = has_normals;
    SPRINTF(&message, "\t\t> Properties: vertex colour =  %d, texture = %d, vertex alpha = %d, normals = %d\n",
            has_colour, header.unknown_8, box.has_alpha, box.has_normals);
    log->Print((char *)&message, 0);
    blend_bits = record.properties & -268435456;
    blend_mode = blend_bits >> 28;
    *(int *)((int)meshes + mesh_offset * 4 + 304) = blend_bits;
    *(int *)((int)meshes + mesh_offset * 4 + 304) = blend_mode;
    SPRINTF(&message, "\t\t> Blend Mode = %d\n", blend_mode);
    log->Print((char *)&message, 0);
    ReadInt32((int)data, (OutValue *)((int)meshes + mesh_offset * 4 + 296), (BufferedImage *)((int)this + 160));
    SPRINTF(&message, "\t\t> Number of vertices = %d\n", *(int *)((int)meshes + mesh_offset * 4 + 296));
    log->Print((char *)&message, 0);
    *(int *)((int)meshes + mesh_offset * 4 + 276) = (int)new MeshBuffers();
    box.has_alpha = 0;
    *(int *)*(int *)((int)meshes + mesh_offset * 4 + 276) =
        Array_New(*(int *)((int)meshes + mesh_offset * 4 + 296), 12, 1, (int)Vec3_Create, box.has_alpha);
    AT(int, *(int *)((int)meshes + mesh_offset * 4 + 276), 4) =
        (int)operator new[](*(int *)((int)meshes + mesh_offset * 4 + 296) * 4);
    AT(int, *(int *)((int)meshes + mesh_offset * 4 + 276), 8) =
        (int)operator new[](*(int *)((int)meshes + mesh_offset * 4 + 296) * 2);
    mesh = (SkeletalModel *)((int)meshes + mesh_offset * 4);
    MEMSET(mesh->base_mesh->unknown_4, 255, mesh->vertex_count * 4);
    copy_mesh = (SkeletalModel *)((int)meshes + mesh_offset * 4);
    copy_mesh->animated_mesh = copy_mesh->base_mesh;
    vertex = 0;
    for (; *(unsigned int *)&(vertex_mesh = (SkeletalModel *)((int)meshes + mesh_offset * 4))->vertex_count > vertex;
         vertex = vertex + 1) {
      ReadInt32((int)data, (OutValue *)&vertex_mesh->base_mesh->positions->offset[vertex],
                (BufferedImage *)((int)this + 160));
      ReadInt32((int)data, (OutValue *)(*(int *)*(int *)((int)meshes + mesh_offset * 4 + 276) + vertex * 12 + 4),
                (BufferedImage *)((int)this + 160));
      ReadInt32((int)data, (OutValue *)(*(int *)*(int *)((int)meshes + mesh_offset * 4 + 276) + vertex * 12 + 8),
                (BufferedImage *)((int)this + 160));
      vertex_buffers = (MeshBuffers *)*(int *)((int)meshes + mesh_offset * 4 + 276);
      vertex_buffers->positions->offset[vertex].x = vertex_buffers->positions->offset[vertex].x << scale_shift;
      vertex_y = (OutValue *)(*(int *)*(int *)((int)meshes + mesh_offset * 4 + 276) + vertex * 12);
      vertex_y->unknown_4 = vertex_y->unknown_4 << scale_shift;
      vertex_z = (OutValue *)(*(int *)*(int *)((int)meshes + mesh_offset * 4 + 276) + vertex * 12);
      vertex_z->unknown_8 = vertex_z->unknown_8 << scale_shift;
      if (header.has_normals != 0) {
        ReadInt16((int)data, (NodeId *)&red, (BufferedImage *)((int)this + 160));
        ReadInt16((int)data, (NodeId *)&count_byte, (BufferedImage *)((int)this + 160));
        ReadInt16((int)data, (NodeId *)&second_count, (BufferedImage *)((int)this + 160));
      }
      if (has_colour != 0) {
        ReadBytes((int)data, (FileSignature *)&red, 1, (BufferedImage *)((int)this + 160));
        ReadBytes((int)data, (FileSignature *)message.green_2, 1, (BufferedImage *)((int)this + 160));
        ReadBytes((int)data, (FileSignature *)message.blue, 1, (BufferedImage *)((int)this + 160));
        if (has_alpha == 0) {
          alpha = 0;
        } else {
          ReadBytes((int)data, (FileSignature *)message.alpha, 1, (BufferedImage *)((int)this + 160));
        }
        *(int *)(AT(int, *(int *)((int)meshes + mesh_offset * 4 + 276), 4) + vertex * 4) =
            (alpha << 24) | (blue << 16) | (unsigned char)green << 8 | red;
      }
      if (header.unknown_8 != 0) {
        ReadBytes((int)data, (FileSignature *)&red, 1, (BufferedImage *)((int)this + 160));
        ReadBytes((int)data, (FileSignature *)message.green, 1, (BufferedImage *)((int)this + 160));
        green_copy = green;
        *(unsigned char *)(AT(int, *(int *)((int)meshes + mesh_offset * 4 + 276), 8) + vertex * 2) = (signed char)red;
        *(signed char *)(AT(int, *(int *)((int)meshes + mesh_offset * 4 + 276), 8) + vertex * 2 + 1) = green_copy;
      }
    }
    ReadInt16((int)data, (NodeId *)((int)meshes + mesh_offset * 4 + 300), (BufferedImage *)((int)this + 160));
    triangle_count = *(short *)((int)meshes + mesh_offset * 4 + 300);
    *(int *)((int)meshes + mesh_offset * 4 + 288) = (int)operator new[](triangle_count * 6);
    SPRINTF(&message, "\t\t> Reading in %d indices...\n", *(short *)((int)meshes + mesh_offset * 4 + 300));
    log->Print((char *)&message, 0);
    index = 0;
    for (; index < (unsigned int)(triangle_count * 3); index = index + 1) {
      ReadUint16((int)data, (OutValue *)(*(int *)((int)meshes + mesh_offset * 4 + 288) + index * 2),
                 (Position4 *)((int)this + 160));
    }
    ReadInt32((int)data, (OutValue *)((int)meshes + mesh_offset * 4 + 236), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)meshes + mesh_offset * 4 + 240), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)meshes + mesh_offset * 4 + 244), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)meshes + mesh_offset * 4 + 248), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)meshes + mesh_offset * 4 + 252), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)meshes + mesh_offset * 4 + 256), (BufferedImage *)((int)this + 160));
    ((BoundingBox *)((int)meshes + mesh_offset * 4 + 140))->BuildCorners();
    box_mesh = (SkeletalModel *)((int)meshes + mesh_offset * 4);
    box_low_z = (int)box_mesh->unknown_8c.max_x;
    box_high_x = (int)box_mesh->unknown_8c.max_y;
    box_high_y = (int)box_mesh->unknown_8c.max_z;
    box.has_alpha = (int)box_mesh->unknown_8c.min_z;
    box.has_normals = box_low_z;
    box.box_high_x = box_high_x;
    box.box_high_y = box_high_y;
    SPRINTF(&message, "\t\t> Bounding Box (%d,%d,%d,%d,%d,%d)\n", box_mesh->unknown_8c.min_x,
            box_mesh->unknown_8c.min_y, box.has_alpha, box.has_normals, box.box_high_x, box.box_high_y);
    log->Print((char *)&message, 0);
    ReadInt32((int)data, (OutValue *)((int)meshes + mesh_offset * 4 + 260), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)meshes + mesh_offset * 4 + 264), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)meshes + mesh_offset * 4 + 268), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)meshes + mesh_offset * 4 + 272), (BufferedImage *)((int)this + 160));
    sphere_mesh = (SkeletalModel *)((int)meshes + mesh_offset * 4);
    sphere_radius = sphere_mesh->sphere_radius;
    box.has_alpha = sphere_mesh->clear_list.z;
    box.has_normals = sphere_radius;
    SPRINTF(&message, "\t\t> Bounding Sphere (%d,%d,%d,%d)\n", sphere_mesh->clear_list.x, sphere_mesh->clear_list.y,
            box.has_alpha, box.has_normals);
    log->Print((char *)&message, 0);
    ReadInt32((int)data, (OutValue *)((int)meshes + mesh_offset * 4 + 308), (BufferedImage *)((int)this + 160));
    ReadBytes((int)data, (FileSignature *)&red, 1, (BufferedImage *)((int)this + 160));
    extra_index = 0;
    while (extra_index < red) {
      ReadBytes((int)data, (FileSignature *)&count_byte, 1, (BufferedImage *)((int)this + 160));
      ReadCursor_ReadString((int)data, (char *)&message, count_byte, (BufferedImage *)((int)this + 160));
      extra_index = extra_index + 1;
      *(unsigned char *)((int)&message + count_byte) = 0;
    }
    ReadBytes((int)data, (FileSignature *)&count_byte, 1, (BufferedImage *)((int)this + 160));
    animation_index = 0;
    for (; animation_index < count_byte; animation_index = animation_index + 1) {
      ReadUint16((int)data, (OutValue *)&second_count, (Position4 *)((int)this + 160));
      ReadBytes((int)data, (FileSignature *)&animation_length, 1, (BufferedImage *)((int)this + 160));
      ReadCursor_ReadString((int)data, (char *)&message, animation_length, (BufferedImage *)((int)this + 160));
      *(unsigned char *)((int)&message + animation_length) = 0;
      name_pointer = (NamePointer *)&message;
      animation_name = 0;
      String_CreateFromTextRef((String *)&temp_name, (ImageSource *)&name_pointer, NULL);
      ((BoundingBox *)&animation_name)->StringAssign(&temp_name);
      old_name = temp_name;
      FREE(old_name);
      String_CreateLimited4((String *)&temp_name, ".ani", NULL);
      ((String *)&animation_name)->Append((String *)&temp_name);
      old_ending = temp_name;
      FREE(old_ending);
      engine->animations->Load((String *)&animation_name);
      ((SkeletalModel *)((int)meshes + mesh_offset * 4))->PlayAnimationByName((String *)&animation_name, 1);
      old_path = animation_name;
      FREE(old_path);
    }
    ReadBytes((int)data, (FileSignature *)&second_count, 1, (BufferedImage *)((int)this + 160));
    pivot_index = 0;
    for (; pivot_index < second_count; pivot_index = pivot_index + 1) {
      ReadBytes((int)data, (FileSignature *)&animation_length, 1, (BufferedImage *)((int)this + 160));
      ReadCursor_ReadString((int)data, (char *)&message, animation_length, (BufferedImage *)((int)this + 160));
      *(unsigned char *)((int)&message + animation_length) = 0;
      name_pointer = (NamePointer *)&message;
      animation_name = 0;
      String_CreateFromTextRef((String *)&temp_name, (ImageSource *)&name_pointer, NULL);
      ((BoundingBox *)&animation_name)->StringAssign(&temp_name);
      old_pivot_name = temp_name;
      FREE(old_pivot_name);
      String_CreateLimited4((String *)&temp_name, ".piv", NULL);
      ((String *)&animation_name)->Append((String *)&temp_name);
      old_pivot_ending = temp_name;
      FREE(old_pivot_ending);
      engine->animations->Load((String *)&animation_name);
      ((SkeletalModel *)((int)meshes + mesh_offset * 4))->PlayAnimationByName((String *)&animation_name, 1);
      old_pivot_path = animation_name;
      FREE(old_pivot_path);
    }
    SPRINTF(&message, "\t\t> Mesh material id %d.\n", *(int *)((int)meshes + mesh_offset * 4 + 308));
    log->Print((char *)&message, 0);
    record.unknown_4 = record.unknown_4 + 1;
  }
  return 1;
}

int AnimatedModel::Parse(char *data) {
  char message[256];
  unsigned char major;
  unsigned char minor;
  int vertex;
  Resource *resource;
  AnimatedModel *loader_for_mesh;
  AnimatedModel *loader_for_frames;

  SPRINTF(message, "> Loading Resource _id %d...\n", file_name);
  log->Print(message, 0);
  major = *(signed char *)data;
  minor = *(signed char *)&data[1];
  SPRINTF(message, "> Model format version = %d.%d\n", major, minor);
  log->Print(message, 0);
  if (major != 2 || minor != 0) {
    log->Print("> ERROR: This model file version doesn't match version expected by game! Aborting.\n", 0);
    return 0;
  }
  AT(int, this, 160) = 4;
  ReadBytes((int)data, (FileSignature *)&flags, 1, (BufferedImage *)(int *)((int)this + 160));
  loader_for_mesh = this;
  loader_for_mesh->LoadMeshes(data);
  loader_for_frames = this;
  loader_for_frames->ReadTexturedRecordList(data);
  if ((flags & 8) != 0) {
    vertex = 0;
    ((SkeletalModel *)meshes)->vertex_bindings =
        (VertexBindings *)operator new[](((SkeletalModel *)meshes)->vertex_count * 8);
    for (; ((SkeletalModel *)meshes)->vertex_count > vertex; vertex++) {
      ReadBytes((int)data, (FileSignature *)((int)((SkeletalModel *)meshes)->vertex_bindings + vertex * 8 + 4), 1,
                (BufferedImage *)(int *)((int)this + 160));
      ReadBytes((int)data, (FileSignature *)((int)((SkeletalModel *)meshes)->vertex_bindings + vertex * 8 + 5), 1,
                (BufferedImage *)(int *)((int)this + 160));
      ReadUint16((int)data, (OutValue *)((int)((SkeletalModel *)meshes)->vertex_bindings + vertex * 8 + 6),
                 (Position4 *)(int *)((int)this + 160));
    }
    ((SkeletalModel *)meshes)->LoadBones(data, (BufferedImage *)(int *)((int)this + 160));
    if (((SkeletalModel *)meshes)->has_animated_mesh == 0) {
      ((SkeletalModel *)meshes)->CreateAnimatedMesh((Sprite *)(int *)((SkeletalModel *)meshes)->has_animated_mesh);
    }
  }
  resource = (Resource *)((int)this + 152);
  resource->resource_manager->UnloadById(resource->angle_x);
  return 1;
}

void Model::UpdateTransform() {
  unsigned int mesh_count;
  unsigned int i;

  ((Matrix *)&owner)->SetIdentity();
  ((Matrix *)&owner)
      ->SetTranslation((int)AT(AnyData *, &AT(Matrix, &(*(Matrix *)&owner), 64), 0),
                       (int)AT(Matrix, &(*(Matrix *)&owner), 64).m, AT(Matrix, &(*(Matrix *)&owner), 64).m_2);
  ((Matrix *)&owner)
      ->SetRotation((CameraNode *)AT(Matrix, &(*(Matrix *)&owner), 160).w,
                    (CameraNode *)AT(Matrix, &(*(Matrix *)&owner), 160).m_2, roll);
  mesh_count = (unsigned int)AT(Matrix, &(*(Matrix *)&owner), 128).m;
  for (i = 0; mesh_count > i; i++) {
  }
}

void Vec3::ComputeCoords(int *coords, int count, ReflectionMatrix *matrix) {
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
    normal = (Vec3 *)((int)this + index * 16);
    x = *(int *)((int)this + index * 16) >> 6;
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
