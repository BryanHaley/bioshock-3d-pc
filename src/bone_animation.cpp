// Skeletons, and the animation files that move their bones.

#include "bioshock.h"

SkeletalModel *SkeletalModel_Create(SkeletalModel *model, BaseEngine *engine) {
  if (model == NULL) {
    model = (SkeletalModel *)operator new(492);
    if (model == NULL) {
      model = NULL;
      return model;
    }
  }
  CONSTRUCT(model, BoneNode, ());
  AT(int, model, 0) = (int)SkeletalModel_methods;
  Array_Construct((int)model + 140, (int)&model->unknown_8c.min_x, 12, (int)Vec3_Create);
  TrackList_Create(&model->tracks);
  BoneList_Create(&model->bones);
  model->engine = (GameEngine *)engine;
  return model;
}

int SkeletalModel::CreateAnimatedMesh(Sprite *ready_flag) {
  animated_mesh = new MeshBuffers();
  animated_mesh->positions = (TrackEntries *)Array_New(vertex_count, 12, 1, (int)Vec3_Create, 0);
  animated_mesh->unknown_4 = (int *)operator new[](vertex_count * 4);
  animated_mesh->mesh_buffers = (MeshBuffers *)operator new[](vertex_count * 2);
  has_animated_mesh = 1;
  MEMMOVE(animated_mesh->positions, base_mesh->positions, 12 * vertex_count);
  MEMMOVE(animated_mesh->unknown_4, base_mesh->unknown_4, vertex_count * 4);
  return MEMMOVE(animated_mesh->mesh_buffers, base_mesh->mesh_buffers, vertex_count * 2);
}

SkeletalModel *SkeletalModel_CreateCopy(SkeletalModel *model, Source5 *source) {
  Vec3 *bounds;

  if (model == NULL) {
    model = (SkeletalModel *)operator new(492);
    if (model == NULL) {
      model = NULL;
      return model;
    }
  }
  CONSTRUCT(model, BoneNode, ());
  AT(int, model, 0) = (int)SkeletalModel_methods;
  Array_Construct((int)model + 140, (int)&model->unknown_8c.min_x, 12, (int)Vec3_Create);
  bounds = &model->clear_list;
  TrackList_Create(&model->tracks);
  BoneList_Create(&model->bones);
  model->base_mesh = source->mesh_buffers;
  model->indices = source->target;
  model->vertex_count = source->unknown_128;
  model->node_id.node_id = source->unknown_12c;
  model->node_id.node_id_2 = (NodeId *)source->unknown_130;
  ((BoundingBox *)((int)model + 140))->Assign((BoundingBox *)((int)source + 140));
  bounds->Copy(&source->empty_list);
  AT(signed char, model, 337) = source->unknown_151;
  ((BoundingBox *)&model->name)->StringAssign((int *)((int)source + 128));
  return model;
}

SkeletalModel *SkeletalModel_CreateEmpty(SkeletalModel *model) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int empty_track[26];
    EmptyList empty_sphere;
  } together;
  auto &empty_track = together.empty_track;
  auto &empty_sphere = together.empty_sphere;
#else
  EmptyList empty_sphere;
  int empty_track[26];
#endif
  Vec3 *bounds;

  if (model == NULL) {
    model = (SkeletalModel *)operator new(492);
    if (model == NULL) {
      model = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    CONSTRUCT(model, BoneNode, ());
    AT(int, model, 0) = (int)SkeletalModel_methods;
    Array_Construct((int)model + 140, (int)&model->unknown_8c.min_x, 12, (int)Vec3_Create);
    bounds = &model->clear_list;
    TrackList_Create(&model->tracks);
    BoneList_Create(&model->bones);
    model->base_mesh = NULL;
    model->animated_mesh = NULL;
    model->indices = NULL;
    model->node_id.node_id = 0;
    model->vertex_count = 0;
    model->node_id.node_id_2 = NULL;
    BoundingBox_Create((BoundingBox *)empty_track, NULL, NULL, NULL, NULL, NULL, NULL);
    ((BoundingBox *)((int)model + 140))->Assign((BoundingBox *)empty_track);
    Array_Destruct((int)&empty_track[21], (int)empty_track - 12, -12, (int)PointSlot_Destroy);
    empty_sphere.unknown_0 = 0;
    empty_sphere.unknown_4 = 0;
    empty_sphere.unknown_8 = 0;
    empty_sphere.unknown_c = 0;
    bounds->Copy(&empty_sphere);
    model->name.AssignText((char *)empty_name);
    model->rest_positions = NULL;
    AT(unsigned char, model, 337) = 0;
    model->scale_z_2 = 0x10000;
    model->scale_y_2 = 0x10000;
    model->scale_x_2 = 0x10000;
    model->rotation_z = 0;
    model->rotation_y = 0;
    model->rotation_x = 0;
    model->position_z_2 = 0;
    model->position_y_2 = 0;
    model->position_x = 0;
    model->full_body_track = -1;
    model->has_animated_mesh = 0;
    model->upper_body_track = -1;
    model->lower_body_track = -1;
    model->full_body_controller = NULL;
    model->upper_body_controller = NULL;
    model->lower_body_controller = NULL;
    model->unknown_1e8 = 0;
    model->vertex_bindings = NULL;
  }
  return model;
}

int SkeletalModel::AttachBone(BoneTreeNode *root, Bone *bone, int parent_id) {
  Visited visited;
  unsigned int index;

  index = 0;
  do {
    *(unsigned char *)((int)&visited + index) = 0;
    index++;
  } while (index < 256);
  return AttachBoneSearch(root, bone, parent_id, (unsigned char *)&visited);
}

// Walks the skeleton looking for the parent bone and hangs the new bone under it.
int SkeletalModel::AttachBoneSearch(BoneTreeNode *node, Bone *bone, int parent_id, unsigned char *visited) {
  unsigned int i;
  Child *child;
  BoneTreeNode *parent;

  if (node->bone_id == parent_id) {
    parent = node;
    VCALL(parent, 4)(parent, bone);
    return 1;
  }
  visited[node->bone_id] = 1;
  for (i = 0; node->child_count > i; i++) {
    child = (Child *)&node->children[i];
    if (visited[child->bone_tree_node->bone_id] == 0 && AttachBone(child->bone_tree_node, bone, parent_id) != 0) {
      break;
    }
  }
  return 0;
}

void SkeletalModel::Clear() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int empty_track[26];
    EmptyList empty_list;
  } together;
  auto &empty_track = together.empty_track;
  auto &empty_list = together.empty_list;
#else
  EmptyList empty_list;
  int empty_track[26];
#endif

  base_mesh = NULL;
  animated_mesh = NULL;
  indices = NULL;
  node_id.node_id = 0;
  vertex_count = 0;
  node_id.node_id_2 = NULL;
  BoundingBox_Create((BoundingBox *)empty_track, NULL, NULL, NULL, NULL, NULL, NULL);
  ((BoundingBox *)((int)this + 140))->Assign((BoundingBox *)empty_track);
  Array_Destruct((int)&empty_track[21], (int)empty_track - 12, -12, (int)PointSlot_Destroy);
  empty_list.unknown_0 = 0;
  empty_list.unknown_4 = 0;
  empty_list.unknown_8 = 0;
  empty_list.unknown_c = 0;
  clear_list.Copy(&empty_list);
  name.AssignText((char *)empty_name);
  rest_positions = NULL;
  AT(unsigned char, this, 337) = 0;
  scale_z_2 = 0x10000;
  scale_y_2 = 0x10000;
  scale_x_2 = 0x10000;
  rotation_z = 0;
  rotation_y = 0;
  rotation_x = 0;
  position_z_2 = 0;
  position_y_2 = 0;
  position_x = 0;
  full_body_track = -1;
  has_animated_mesh = 0;
  upper_body_track = -1;
  lower_body_track = -1;
  full_body_controller = NULL;
  upper_body_controller = NULL;
  lower_body_controller = NULL;
  unknown_1e8 = 0;
  ((Matrix *)((int)this + 4))->SetIdentity();
}

void SkeletalModel::LoadBones(char *data, BufferedImage *cursor) {
  int bone_count;
  short bone_id;
  short parent_id;
  unsigned char name_length;
  char name_buffer[256];
  int name;
  char *name_text;
  int i;
  Bone *bone;
  int old_first_name;
  int old_name;

  ReadInt32((int)data, (OutValue *)&bone_count, cursor);
  this->bone_count = bone_count;
  for (i = 0; i < bone_count; i++) {
    ReadInt16((int)data, (NodeId *)&bone_id, cursor);
    ReadInt16((int)data, (NodeId *)&parent_id, cursor);
    ReadBytes((int)data, (FileSignature *)&name_length, 1, cursor);
    ReadCursor_ReadString((int)data, name_buffer, name_length, cursor);
    name_text = name_buffer;
    if (i == 0) {
      String_CreateFromTextRef((String *)&name, (ImageSource *)&name_text, NULL);
      bone = Bone_Create(NULL, bone_id, (String *)&name);
      old_first_name = name;
      FREE(old_first_name);
      ReadInt16((int)data, (NodeId *)((int)bone + 200), cursor);
      ReadInt16((int)data, (NodeId *)&AT(NodeId, bone, 200).unknown_2, cursor);
      bone->parent = 0;
    } else {
      String_CreateFromTextRef((String *)&name, (ImageSource *)&name_text, NULL);
      bone = Bone_Create(NULL, bone_id, (String *)&name);
      old_name = name;
      FREE(old_name);
      ReadInt16((int)data, (NodeId *)((int)bone + 200), cursor);
      ReadInt16((int)data, (NodeId *)&AT(NodeId, bone, 200).unknown_2, cursor);
      AttachBone((BoneTreeNode *)*(int *)bones.children, bone, parent_id);
    }
    bones.Append(bone);
  }
}

int SkeletalModel::PlayAnimationById(int animation_id, int flags) {
  int track_count;
  int index;
  AnimationTrack *track;
  int body_part;
  Slot *slot;
  Slot *slot_playing;
  Slot *slot_time;
  Slot *slot_loops;
  Slot *slot_events;

  track_count = tracks.count;
  index = 0;
  while (index < track_count) {
    slot = (Slot *)(tracks.items + index * 4);
    if ((*(List10 *)slot->track->list).duration != animation_id) {
      index++;
      continue;
    }
  next_step:;
    slot_playing = (Slot *)(tracks.items + index * 4);
    slot_playing->track->unknown_14 = 1;
    slot_time = (Slot *)(tracks.items + index * 4);
    (*(List10 *)slot_time->track->list).frame = 0;
    slot_loops = (Slot *)(tracks.items + index * 4);
    (*(List10 *)slot_loops->track->list_2).frame = 0;
    slot_events = (Slot *)(tracks.items + index * 4);
    (*(List10 *)slot_events->track->list_2).duration = 0;
    body_part = engine->animations->FindKindById((AnyData *)animation_id, unused_id.node_id);
  next_step_2:;
    switch (body_part) {
    case 4:
      full_body_track = index;
      full_body_controller = engine->animations->FindById((AnyData *)animation_id, unused_id.node_id);
      return 1;
    case 1:
      lower_body_track = index;
      lower_body_controller = engine->animations->FindById((AnyData *)animation_id, unused_id.node_id);
      return 1;
    case 2:
      upper_body_track = index;
      upper_body_controller = engine->animations->FindById((AnyData *)animation_id, unused_id.node_id);
    default:
      return 1;
    }
  }
  if (!1) {
    goto next_step;
  }
  track = new AnimationTrack();
  track->transform.Assign((Matrix *)((int)this + 4));
  track->animation_id = animation_id;
  ((BoundingBox *)&track->name)->StringAssign((int *)&name);
  AT(int, &track->transform, 92) = (int)&position_x;
  AT(AnyData *, &AT(Matrix, &track->transform, 96), 0) = (AnyData *)&rotation_x;
  AT(Matrix, &track->transform, 96).m = (int)(AnyData *)&scale_x_2;
  track->is_playing = 1;
  track->flags = flags;
  if (has_animated_mesh == 0) {
    CreateAnimatedMesh((Sprite *)&track->is_playing);
  }
  ((BoneList *)&AT(Matrix, &track->transform, 64).m_2)->CopyFrom((BoneListSource *)&bones);
  AT(AnyData *, &AT(Matrix, &track->transform, 64), 0) = (AnyData *)vertex_bindings;
  track->mesh = animated_mesh;
  body_part = engine->animations->FindKindById((AnyData *)animation_id, unused_id.node_id);
  track->body_part = body_part;
  tracks.Append(track);
  index = tracks.count - 1;
  goto next_step_2;
}

// Restarts the track if the model already has it, otherwise makes a new one, then gives it its body part.
int SkeletalModel::PlayAnimationByName(String *name, int flags) {
  int name_copy;
  int track_count;
  int index;
  AnimationTrack *track;
  int body_part;
  Slot *slot;
  Slot *slot_playing;
  Slot *slot_time;
  Slot *slot_loops;
  Slot *slot_events;
  int old_name;
  int result;

  String_CopyConstruct((String *)&name_copy, name);
  track_count = tracks.count;
  index = 0;
  while (index < track_count) {
    slot = (Slot *)(tracks.items + index * 4);
    if (slot->track->unknown_28.Equals((String *)&name_copy) == 0) {
      index++;
      continue;
    }
  next_step:;
    slot_playing = (Slot *)(tracks.items + index * 4);
    slot_playing->track->unknown_14 = 1;
    slot_time = (Slot *)(tracks.items + index * 4);
    (*(List10 *)slot_time->track->list).frame = 0;
    slot_loops = (Slot *)(tracks.items + index * 4);
    (*(List10 *)slot_loops->track->list_2).frame = 0;
    slot_events = (Slot *)(tracks.items + index * 4);
    (*(List10 *)slot_events->track->list_2).duration = 0;
    body_part = engine->animations->FindKindByName((String *)&name_copy, unused_id.node_id);
  next_step_2:;
    switch (body_part) {
    case 4:
      full_body_track = index;
      full_body_controller = engine->animations->FindByName2((String *)&name_copy, unused_id.node_id);
      old_name = name_copy;
      result = 1;
      FREE(old_name);
      return result;
    case 1:
      lower_body_track = index;
      lower_body_controller = engine->animations->FindByName2((String *)&name_copy, unused_id.node_id);
      old_name = name_copy;
      result = 1;
      FREE(old_name);
      return result;
    case 2:
      upper_body_track = index;
      upper_body_controller = engine->animations->FindByName2((String *)&name_copy, unused_id.node_id);
      old_name = name_copy;
      result = 1;
      FREE(old_name);
      return result;
    default:
      old_name = name_copy;
      result = 1;
      FREE(old_name);
      return result;
    }
  }
  if (!1) {
    goto next_step;
  }
  track = new AnimationTrack();
  track->transform.Assign((Matrix *)((int)this + 4));
  ((BoundingBox *)&track->name)->StringAssign(&name_copy);
  AT(int, &track->transform, 92) = (int)&position_x;
  AT(AnyData *, &AT(Matrix, &track->transform, 96), 0) = (AnyData *)&rotation_x;
  AT(Matrix, &track->transform, 96).m = (int)(AnyData *)&scale_x_2;
  track->is_playing = 1;
  track->flags = flags;
  if (has_animated_mesh == 0) {
    CreateAnimatedMesh((Sprite *)&track->is_playing);
  }
  track->animation_id = engine->resources->FindIdByName((NameBuffer *)((String *)&name_copy)->CStr());
  ((BoneList *)&AT(Matrix, &track->transform, 64).m_2)->CopyFrom((BoneListSource *)&bones);
  AT(AnyData *, &AT(Matrix, &track->transform, 64), 0) = (AnyData *)vertex_bindings;
  track->mesh = animated_mesh;
  body_part = engine->animations->FindKindByName((String *)&name_copy, unused_id.node_id);
  track->body_part = body_part;
  tracks.Append(track);
  index = tracks.count - 1;
  goto next_step_2;
}

void SkeletalModel::SetEngine(GameEngine *engine) { this->engine = engine; }

// Runs the playing animations, poses the bones and moves the mesh points to match.
int SkeletalModel_Update(int model, int unused) {
  int turn[16];
  int rest[16];
  int quarter_turn[16];
  int layer;
  unsigned int track_index;
  int *controller;
  Slot3 *slot;
  Slot3 *slot_bones;
  Slot3 *slot_vertices;
  Slot3 *slot_mesh;
  Slot3 *slot_apply;
  Slot3 *full_slot;
  FullTrack *full_track;
  unsigned int i;
  BoneSlot *bone_slot;
  BoneSlot *turn_slot;
  BoneSlot *turn_combine;
  BoneSlot *parent_slot;
  BoneSlot *parent_combine;
  BoneSlot *keep_slot;
  BoneSlot *kind_slot;
  BoneSlot *rest_slot;
  BoneSlot *base_slot;
  BoneSlot *pose_slot;
  BoneSlot *store_slot;
  BoneSlot *merge_slot;
  BoneSlot *spin_slot;
  BoneSlot *skin_slot;
  unsigned int j;
  int mesh_offset;
  BoneSlot *vertex_slot;
  Mesh *mesh;
  int k;
  BoneSlot *moved_slot;
  int *call_target;

  if (AT(int, model, 424) != 0) {
    layer = 0;
    track_index = 0;
    do {
      if (layer == 0) {
        track_index = AT(int, model, 444);
        controller = (int *)AT(int, model, 456);
      } else if (layer == 1) {
        track_index = AT(int, model, 436);
        AT(int, model, 412) = 0;
        controller = (int *)AT(int, model, 448);
      } else {
        controller = NULL;
        if (layer == 2) {
          track_index = AT(int, model, 440);
          controller = (int *)AT(int, model, 452);
        }
      }
      if (AT(unsigned int, model, 424) > track_index && track_index != -1) {
        if (layer == 1) {
          AT(int, model, 412) = 1;
        }
        slot = (Slot3 *)(AT(int, model, 420) + track_index * 4);
        if (slot->full_track->unknown_14 == 1 && controller != NULL) {
          ((Matrix *)slot->full_track->matrix)->Assign((Matrix *)(model + 4));
          slot_bones = (Slot3 *)(AT(int, model, 420) + track_index * 4);
          ((BoneList *)&AT(Matrix, &(*(Matrix *)slot_bones->full_track->matrix), 64).m_2)
              ->CopyFrom((BoneListSource *)(model + 464));
          slot_vertices = (Slot3 *)(AT(int, model, 420) + track_index * 4);
          AT(AnyData *, &AT(Matrix, &(*(Matrix *)slot_vertices->full_track->matrix), 64), 0) =
              (AnyData *)AT(int, model, 460);
          slot_mesh = (Slot3 *)(AT(int, model, 420) + track_index * 4);
          slot_mesh->full_track->unknown_2c = AT(int, model, 280);
          slot_apply = (Slot3 *)(AT(int, model, 420) + track_index * 4);
          call_target = controller;
          VCALL(call_target, ENTITY_HANDLE_MESSAGE)(call_target, model, slot_apply->full_track);
        }
      }
      layer++;
    } while (layer < 3);
    if (AT(unsigned int, model, 424) > AT(unsigned int, model, 444) && AT(int, model, 444) != -1) {
      full_slot = (Slot3 *)(AT(int, model, 420) + AT(int, model, 444) * 4);
      full_track = full_slot->full_track;
      if (full_track->unknown_14 == 1) {
        for (i = 0; AT(unsigned int, model, 472) > i; i++) {
          bone_slot = (BoneSlot *)(AT(Matrix, &(*(Matrix *)full_track->matrix), 64).w + i * 4);
          if (VCALL(bone_slot->node, 16)(bone_slot->node) == 3) {
            Matrix_Create((Matrix *)turn);
            ((Matrix *)turn)->SetIdentity();
            ((Matrix *)turn)->SetRotation((CameraNode *)0x5a0000, NULL, NULL);
            turn_slot = (BoneSlot *)(AT(Matrix, &(*(Matrix *)full_track->matrix), 64).w + i * 4);
            ((Matrix *)&turn_slot->node->one_child)->Assign((Matrix *)(turn_slot->node->unknown_84 + 4));
            turn_combine = (BoneSlot *)(AT(Matrix, &(*(Matrix *)full_track->matrix), 64).w + i * 4);
            ((Matrix *)&turn_combine->node->one_child)->Multiply((Matrix *)turn);
            parent_slot = (BoneSlot *)(AT(Matrix, &(*(Matrix *)full_track->matrix), 64).w + i * 4);
            parent_combine = (BoneSlot *)(AT(Matrix, &(*(Matrix *)full_track->matrix), 64).w + i * 4);
            ((Matrix *)(BoneNode_GetParent(parent_slot->node) + 4))->Assign((Matrix *)&parent_combine->node->one_child);
            keep_slot = (BoneSlot *)(AT(Matrix, &(*(Matrix *)full_track->matrix), 64).w + i * 4);
            ((Matrix *)keep_slot->node->unknown_90->matrix)->Assign((Matrix *)&keep_slot->node->one_child);
            Matrix_Destroy((Matrix *)turn, 0);
          }
          kind_slot = (BoneSlot *)(AT(Matrix, &(*(Matrix *)full_track->matrix), 64).w + i * 4);
          if (VCALL(kind_slot->node, 16)(kind_slot->node) == 2) {
            rest_slot = (BoneSlot *)(AT(Matrix, &(*(Matrix *)full_track->matrix), 64).w + i * 4);
            Matrix_CreateCopy((Matrix *)turn, (MatrixData *)&rest_slot->node->one_child);
            base_slot = (BoneSlot *)(AT(Matrix, &(*(Matrix *)full_track->matrix), 64).w + i * 4);
            Matrix_CreateCopy((Matrix *)rest, (MatrixData *)(base_slot->node->unknown_84 + 4));
            pose_slot = (BoneSlot *)(AT(Matrix, &(*(Matrix *)full_track->matrix), 64).w + i * 4);
            ((Matrix *)&pose_slot->node->one_child)->Assign((Matrix *)(pose_slot->node->unknown_84 + 4));
            store_slot = (BoneSlot *)(AT(Matrix, &(*(Matrix *)full_track->matrix), 64).w + i * 4);
            ((Matrix *)store_slot->node->unknown_90->matrix)->Assign((Matrix *)(store_slot->node->unknown_84 + 4));
            Matrix_Create((Matrix *)quarter_turn);
            ((Matrix *)quarter_turn)->SetIdentity();
            ((Matrix *)quarter_turn)->SetRotation((CameraNode *)0x5a0000, NULL, NULL);
            merge_slot = (BoneSlot *)(AT(Matrix, &(*(Matrix *)full_track->matrix), 64).w + i * 4);
            ((Matrix *)turn)->Assign((Matrix *)&merge_slot->node->one_child);
            spin_slot = (BoneSlot *)(AT(Matrix, &(*(Matrix *)full_track->matrix), 64).w + i * 4);
            ((Matrix *)&spin_slot->node->one_child)->Multiply((Matrix *)quarter_turn);
            for (j = 0; (skin_slot = (BoneSlot *)(AT(Matrix, &(*(Matrix *)full_track->matrix), 64).w + i * 4))
                            ->node->unknown_88 > j;
                 j++) {
              mesh_offset = 123 * j;
              for (k = 0;
                   (mesh = (Mesh *)((int)(vertex_slot =
                                              (BoneSlot *)(AT(Matrix, &(*(Matrix *)full_track->matrix), 64).w + i * 4))
                                        ->node->unknown_90 +
                                    mesh_offset * 4))
                       ->vertex_count > k;
                   k++) {
                ((Vec3 *)(mesh->vertex_data->unknown_0 + k * 12))->Copy2((Vec3 *)(*mesh->base_vertex_data + k * 12));
                moved_slot = (BoneSlot *)(AT(Matrix, &(*(Matrix *)full_track->matrix), 64).w + i * 4);
                ((Vec3 *)(*(int *)*(int *)((int)moved_slot->node->unknown_90 + mesh_offset * 4 + 280) + k * 12))
                    ->TransformPoint((Matrix5 *)&moved_slot->node->one_child);
              }
            }
            Matrix_Destroy((Matrix *)quarter_turn, 0);
            Matrix_Destroy((Matrix *)rest, 0);
            Matrix_Destroy((Matrix *)turn, 0);
          }
        }
      }
    }
  }
  return 1;
}

void SkeletalModel_Destroy(SkeletalModel *model, int free_memory) {
  MeshBuffers *base;
  int track_count;
  int i;
  int *methods;
  int destructor_offset;
  Matrix *result;
  Slot *slot;
  Track *track;
  Slot *clear_slot;

  AT(int, model, 0) = (int)SkeletalModel_methods;
  if (model->indices != NULL) {
    operator delete[]((void *)(int)model->indices);
  }
  model->indices = NULL;
  base = model->base_mesh;
  if (base == model->animated_mesh) {
    delete base;
    model->base_mesh = NULL;
  } else {
    delete base;
    model->base_mesh = NULL;
    delete model->animated_mesh;
    model->animated_mesh = NULL;
  }
  if (model->rest_positions != NULL) {
    Array_Delete((int)model->rest_positions, 12, (int)PointSlot_Destroy, 0);
  }
  model->rest_positions = NULL;
  track_count = model->tracks.count;
  for (i = 0; i < track_count; i++) {
    slot = (Slot *)(model->tracks.items + i * 4);
    track = slot->track;
    if (track != NULL) {
      track->unknown_80 = 0;
      ((BoneList *)track->bone_list)->Destroy(0);
      Matrix_Destroy((Matrix *)((int)track + 48), 0);
      String_Destroy(&track->unknown_28, 0);
      operator delete((void *)(int)track);
    }
    clear_slot = (Slot *)(model->tracks.items + i * 4);
    clear_slot->track = NULL;
  }
  model->tracks.count = 0;
  if (model->vertex_bindings != NULL) {
    operator delete[]((void *)(int)model->vertex_bindings);
  }
  model->vertex_bindings = NULL;
  if (model->bones.count != 0) {
    if (*(int *)model->bones.children != 0) {
      methods = (int *)*(int *)*(int *)model->bones.children;
      destructor_offset = *methods;
      METHOD(METHOD_ADDRESS(destructor_offset, methods))(*(int *)model->bones.children, 1);
    }
    *(int *)model->bones.children = 0;
  }
  model->bones.count = 0;
  model->bones.Destroy(0);
  AT(int, &model->tracks, 0) = (int)TrackList_methods;
  if (model->tracks.items != 0) {
    FREE(model->tracks.items);
    model->tracks.items = 0;
  }
  Array_Destruct((int)model + 224, (int)&model->name, -12, (int)PointSlot_Destroy);
  model->BoneNode::~BoneNode();
  if (free_memory != 0) {
    operator delete((void *)(int)model);
    return;
  }
  return;
}

BoneAnimator::BoneAnimator(BaseEngine *engine) {
  this->engine = engine;
  unknown_54 = -1;
  unknown_58 = -1;
  ((String *)((int)this + 8))->AssignText((char *)unnamed_bone_animation);
  channel_flags = 0;
  vector_channel = NULL;
  byte_channel = NULL;
  packed_channel = NULL;
}

BoneAnimator::BoneAnimator() {
  unknown_54 = -1;
  unknown_58 = -1;
  ((String *)((int)this + 8))->AssignText((char *)unnamed_bone_animation);
  channel_flags = 0;
  vector_channel = NULL;
  byte_channel = NULL;
  packed_channel = NULL;
}

int BoneAnimator::LoadById(AnyData *resource_id) {
  char message[256];
  char *data;

  SPRINTF(message, "\t>\tLoad animation %d...\n", resource_id);
  data = engine->resources->LoadById(resource_id, NULL);
  if (data != NULL) {
    Parse((NameBuffer *)unnamed_bone_animation, resource_id, data);
    engine->resources->UnloadById(resource_id);
    return 1;
  }
  return 0;
}

char *BoneAnimator::LoadByName(NameBuffer *name) {
  char message[256];
  char *data;

  SPRINTF(message, "\t>\tLoad animation %s...\n", name);
  data = engine->resources->Load(name, NULL);
  if (data != NULL) {
    Parse(name, (AnyData *)engine->resources->FindIdByName(name), data);
    engine->resources->Unload((char *)name);
    return (char *)1;
  }
  return data;
}

// Reads up to three kinds of key channels per bone, sharing one node per bone id.
int BoneAnimator::Parse(NameBuffer *name, AnyData *resource_id, char *data) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char *fill_value;
    UnusedVersion segment_loop;
    alignas(4) short segment_end;
    UnusedVersion segment_start;
    alignas(4) unsigned char text_length;
    alignas(4) unsigned char byte_blue;
    alignas(4) unsigned char byte_green;
    alignas(4) signed char byte_alpha;
    alignas(4) char first_byte[1];
    alignas(4) signed char second_byte;
    alignas(4) short node_id;
    UnusedVersion channel_index;
    alignas(4) short channel_count;
    alignas(4) unsigned char name_length;
    int nodes[256];
    int node_ids[256];
    alignas(4) signed char format;
    int version;
    UnusedVersion unused_value2;
    UnusedVersion unused_value;
    int offset;
    Text2 text;
  } together;
  auto &fill_value = together.fill_value;
  auto &segment_loop = together.segment_loop;
  auto &segment_end = together.segment_end;
  auto &segment_start = together.segment_start;
  auto &text_length = together.text_length;
  auto &byte_blue = together.byte_blue;
  auto &byte_green = together.byte_green;
  auto &byte_alpha = together.byte_alpha;
  auto &first_byte = together.first_byte;
  auto &second_byte = together.second_byte;
  auto &node_id = together.node_id;
  auto &channel_index = together.channel_index;
  auto &channel_count = together.channel_count;
  auto &name_length = together.name_length;
  auto &nodes = together.nodes;
  auto &node_ids = together.node_ids;
  auto &format = together.format;
  auto &version = together.version;
  auto &unused_value2 = together.unused_value2;
  auto &unused_value = together.unused_value;
  auto &offset = together.offset;
  auto &text = together.text;
#else
  Text2 text;
  int offset;
  UnusedVersion unused_value;
  UnusedVersion unused_value2;
  int version;
  signed char format;
  int node_ids[256];
  int nodes[256];
  unsigned char name_length;
  short channel_count;
  UnusedVersion channel_index;
  short node_id;
  signed char second_byte;
  char first_byte[1];
  signed char byte_alpha;
  unsigned char byte_green;
  unsigned char byte_blue;
  unsigned char text_length;
  UnusedVersion segment_start;
  short segment_end;
  UnusedVersion segment_loop;
  char *fill_value;
#endif
  BoneAnimator *byte_node;
  int node_count;
  int set_index;
  int i;
  int segment;
  int loop_value;
  Vec3 *loop_flags;
  ByteKeys *byte_keys;
  TrackEntries *byte_holder;
  unsigned int byte_needed;
  unsigned int byte_capacity;
  int byte_slot;
  int key;
  signed char second_copy;
  int j;
  BoneAnimator *packed_node;
  int packed_set;
  int k;
  int packed_segment;
  int packed_loop;
  PackedLoopFlags *packed_loop_flags;
  PackedKeys *packed_keys;
  TrackEntries *packed_holder;
  unsigned int packed_needed;
  unsigned int packed_capacity;
  NodeId **packed_slot;
  int packed_key;
  unsigned char top_byte;
  int shifted_top;
  OutValue *target0;
  OutValue *target1;
  int merged_two;
  int shifted_two;
  OutValue *target2;
  OutValue *target3;
  int merged_three;
  int shifted_three;
  OutValue *target4;
  OutValue *target5;
  int m;
  int n;
  BoneAnimator *vector_node;
  int vector_set;
  int p;
  int vector_segment;
  int vector_loop;
  Vec3 *vector_loop_flags;
  VectorKeys *vector_keys;
  TrackEntries *vector_holder;
  unsigned int vector_needed;
  unsigned int vector_capacity;
  int vector_slot;
  int vector_key;

  offset = 0;
  node_count = 0;
  ReadBytes((int)data, (FileSignature *)&name_length, 1, (BufferedImage *)&offset);
  ReadCursor_ReadString((int)data, (char *)&text, name_length, (BufferedImage *)&offset);
  *(unsigned char *)((int)&text + name_length) = 0;
  ReadBytes((int)data, (FileSignature *)&format, 1, (BufferedImage *)&offset);
  ReadInt16((int)data, (NodeId *)&unused_value, (BufferedImage *)&offset);
  ReadBytes((int)data, (FileSignature *)&name_length, 1, (BufferedImage *)&offset);
  ReadCursor_ReadString((int)data, (char *)&text, name_length, (BufferedImage *)&offset);
  *(unsigned char *)((int)&text + name_length) = 0;
  ReadBytes((int)data, (FileSignature *)&version, 1, (BufferedImage *)&offset);
  ReadInt16((int)data, (NodeId *)&channel_flags, (BufferedImage *)&offset);
  ReadInt16((int)data, (NodeId *)&unused_value2, (BufferedImage *)&offset);
  if ((*(unsigned short *)&channel_flags & 1) != 0) {
    ReadInt16((int)data, (NodeId *)&channel_count, (BufferedImage *)&offset);
    channel_index.name = 0;
    while (channel_index.name < channel_count) {
      byte_node = new BoneAnimator(engine);
      *(signed char *)&byte_node->format = format;
      ((String *)((int)byte_node + 8))->AssignText((char *)name);
      byte_node->group = group;
      byte_node->channel_flags |= 1;
      ReadInt16((int)data, (NodeId *)&byte_node->node_id, (BufferedImage *)&offset);
      node_ids[node_count] = (*(NodeId *)&byte_node->node_id).node_id;
      nodes[node_count] = (int)byte_node;
      node_count++;
      ReadBytes((int)data, (FileSignature *)&name_length, 1, (BufferedImage *)&offset);
      ReadCursor_ReadString((int)data, (char *)&text, name_length, (BufferedImage *)&offset);
      *(unsigned char *)((int)&text + name_length) = 0;
      ReadInt16((int)data, (NodeId *)&node_id, (BufferedImage *)&offset);
      fill_value = NULL;
      set_index = 0;
      byte_node->byte_channel = (TrackEntries *)Array_New(1, 60, 1, (int)ListOwner_Create, (int)fill_value);
      for (; set_index < node_id; set_index++) {
        byte_keys = new ByteKeys();
        byte_holder = byte_node->byte_channel;
        byte_needed = byte_holder->byte_slot + 1;
        if (*(unsigned int *)&byte_holder->byte_capacity < byte_needed) {
          byte_capacity = byte_holder->byte_capacity + byte_holder->unknown_38;
          byte_holder->byte_capacity = byte_capacity;
          if (byte_capacity < byte_needed) {
            byte_holder->byte_capacity = byte_needed;
          }
          byte_holder->node_id_3 = (NodeId **)REALLOC(byte_holder->node_id_3, byte_holder->byte_capacity * 4);
        }
        byte_slot = byte_holder->byte_slot;
        byte_holder->byte_slot = byte_slot + 1;
        byte_holder->node_id_3[byte_slot] = (NodeId *)byte_keys;
        ReadInt16((int)data, (NodeId *)byte_keys, (BufferedImage *)&offset);
        ReadInt16((int)data, (NodeId *)&byte_keys->unknown_2, (BufferedImage *)&offset);
        byte_keys->node_id_2 = (int)(NodeId *)operator new[](byte_keys->unknown_2 * 2);
        key = 0;
        byte_keys->byte_keys = (Block96 *)operator new[](byte_keys->unknown_2 * 2);
        for (; byte_keys->unknown_2 > key; key++) {
          ReadInt16((int)data, (NodeId *)((int)byte_keys->node_id_2 + key * 2), (BufferedImage *)&offset);
          ReadBytes((int)data, (FileSignature *)first_byte, 1, (BufferedImage *)&offset);
          ReadBytes((int)data, (FileSignature *)&second_byte, 1, (BufferedImage *)&offset);
          second_copy = second_byte;
          *(signed char *)((int)byte_keys->byte_keys + key * 2) = *(signed char *)first_byte;
          *(signed char *)((int)byte_keys->byte_keys + key * 2 + 1) = second_copy;
        }
      }
      ReadBytes((int)data, (FileSignature *)&byte_node->byte_channel->node_id.unknown_c, 1, (BufferedImage *)&offset);
      for (i = 0; AT(unsigned char, byte_node->byte_channel, 24) > i; i++) {
        ReadBytes((int)data, (FileSignature *)first_byte, 1, (BufferedImage *)&offset);
        ReadBytes((int)data, (FileSignature *)&text_length, 1, (BufferedImage *)&offset);
        ReadCursor_ReadString((int)data, (char *)&text, text_length, (BufferedImage *)&offset);
        *(unsigned char *)((int)&text + text_length) = 0;
        ReadInt16((int)data, &byte_node->byte_channel->node_id, (BufferedImage *)&offset);
        byte_node->byte_channel->node_id.unknown_10 =
            (Block98 *)operator new[](byte_node->byte_channel->node_id.node_id * 4);
        byte_node->byte_channel->offset_2 = (Vec3 *)operator new[](byte_node->byte_channel->node_id.node_id * 2);
        segment = 0;
        byte_node->byte_channel->unknown_24 = (short *)operator new[](byte_node->byte_channel->node_id.node_id * 2);
        for (; byte_node->byte_channel->node_id.node_id > segment; segment++) {
          ReadInt16((int)data, (NodeId *)&segment_end, (BufferedImage *)&offset);
          ReadInt16((int)data, (NodeId *)&segment_start, (BufferedImage *)&offset);
          ReadBytes((int)data, (FileSignature *)&segment_loop, 1, (BufferedImage *)&offset);
          if (AT(short, byte_node->byte_channel, 10) < segment_end) {
            AT(short, byte_node->byte_channel, 10) = segment_end;
          }
          *(short *)((int)byte_node->byte_channel->offset_2 + segment * 2) = segment_end;
          byte_node->byte_channel->unknown_24[segment] = *(short *)&segment_start;
          loop_value = *(unsigned char *)&segment_loop;
          loop_flags = (Vec3 *)byte_node->byte_channel->node_id.unknown_10;
          if (loop_value != 0) {
            loop_value = 1;
          }
          *(int *)((int)loop_flags + segment * 4) = loop_value;
        }
      }
      ((PointerList *)((int)engine->animations + 4))->Append(byte_node);
      channel_index.name++;
    }
  }
  if ((*(unsigned short *)&channel_flags & 2) != 0) {
    ReadInt16((int)data, (NodeId *)&channel_count, (BufferedImage *)&offset);
    channel_index.name = 0;
    text.byte_alpha = (int)&byte_alpha;
    text.byte_green = (int)&byte_green;
    while (channel_index.name < channel_count) {
      ReadInt16((int)data, (NodeId *)&node_id, (BufferedImage *)&offset);
      for (j = 0; j < node_count && node_ids[j] != node_id; j++) {
      }
      if (j != node_count) {
        packed_node = (BoneAnimator *)nodes[j];
      } else {
        packed_node = new BoneAnimator(engine);
        node_ids[node_count] = node_id;
        nodes[node_count] = (int)packed_node;
        node_count++;
        ((PointerList *)((int)engine->animations + 4))->Append(packed_node);
      }
      *(signed char *)&packed_node->format = format;
      ((String *)((int)packed_node + 8))->AssignText((char *)name);
      packed_node->group = group;
      (*(NodeId *)&packed_node->node_id).node_id = node_id;
      packed_node->channel_flags |= 2;
      ReadBytes((int)data, (FileSignature *)&name_length, 1, (BufferedImage *)&offset);
      ReadCursor_ReadString((int)data, (char *)&text, name_length, (BufferedImage *)&offset);
      *(unsigned char *)((int)&text + name_length) = 0;
      ReadInt16((int)data, (NodeId *)first_byte, (BufferedImage *)&offset);
      fill_value = NULL;
      packed_set = 0;
      packed_node->packed_channel = (TrackEntries *)Array_New(1, 56, 1, (int)EntityList_Create, (int)fill_value);
      for (; packed_set < *(short *)first_byte; packed_set++) {
        packed_keys = new PackedKeys();
        packed_holder = packed_node->packed_channel;
        packed_needed = (int)packed_holder->node_id_3 + 1;
        if (*(unsigned int *)&packed_holder->byte_slot < packed_needed) {
          packed_capacity = packed_holder->byte_slot + packed_holder->byte_capacity;
          packed_holder->byte_slot = packed_capacity;
          if (packed_capacity < packed_needed) {
            packed_holder->byte_slot = packed_needed;
          }
          packed_holder->node_id_2 = (NodeId **)REALLOC(packed_holder->node_id_2, packed_holder->byte_slot * 4);
        }
        packed_slot = packed_holder->node_id_3;
        packed_holder->node_id_3 = (NodeId **)((int)packed_slot + 1);
        packed_holder->node_id_2[(int)packed_slot] = (NodeId *)packed_keys;
        ReadInt16((int)data, (NodeId *)packed_keys, (BufferedImage *)&offset);
        ReadInt16((int)data, (NodeId *)&packed_keys->unknown_2, (BufferedImage *)&offset);
        packed_keys->node_id_2 = (int)(NodeId *)operator new[](packed_keys->unknown_2 * 2);
        packed_key = 0;
        packed_keys->packed_keys = (Block96 *)operator new[](packed_keys->unknown_2 * 4);
        while (packed_keys->unknown_2 > packed_key) {
          ReadInt16((int)data, (NodeId *)((int)packed_keys->node_id_2 + packed_key * 2), (BufferedImage *)&offset);
          ReadBytes((int)data, (FileSignature *)&text_length, 1, (BufferedImage *)&offset);
          ReadBytes((int)data, (FileSignature *)&byte_blue, 1, (BufferedImage *)&offset);
          ReadBytes((int)data, (FileSignature *)text.byte_green, 1, (BufferedImage *)&offset);
          ReadBytes((int)data, (FileSignature *)text.byte_alpha, 1, (BufferedImage *)&offset);
          top_byte = byte_alpha;
          *(int *)((int)packed_keys->packed_keys + packed_key * 4) = top_byte;
          shifted_top = top_byte << 8;
          target0 = (OutValue *)((int)packed_keys->packed_keys + packed_key * 4);
          target0->shifted_top = shifted_top;
          target1 = (OutValue *)((int)packed_keys->packed_keys + packed_key * 4);
          merged_two = shifted_top | byte_green;
          target1->shifted_top = merged_two;
          shifted_two = merged_two << 8;
          target2 = (OutValue *)((int)packed_keys->packed_keys + packed_key * 4);
          target2->shifted_top = shifted_two;
          target3 = (OutValue *)((int)packed_keys->packed_keys + packed_key * 4);
          merged_three = shifted_two | byte_blue;
          target3->shifted_top = merged_three;
          shifted_three = merged_three << 8;
          target4 = (OutValue *)((int)packed_keys->packed_keys + packed_key * 4);
          target4->shifted_top = shifted_three;
          target5 = (OutValue *)((int)packed_keys->packed_keys + packed_key * 4);
          packed_key++;
          target5->shifted_top = shifted_three | text_length;
        }
      }
      ReadBytes((int)data, (FileSignature *)&packed_node->packed_channel->node_id.unknown_8, 1,
                (BufferedImage *)&offset);
      for (k = 0; AT(unsigned char, packed_node->packed_channel, 20) > k; k++) {
        ReadBytes((int)data, (FileSignature *)&text_length, 1, (BufferedImage *)&offset);
        ReadBytes((int)data, (FileSignature *)&segment_start, 1, (BufferedImage *)&offset);
        ReadCursor_ReadString((int)data, (char *)&text, *(unsigned char *)&segment_start, (BufferedImage *)&offset);
        *(unsigned char *)((int)&text + *(unsigned char *)&segment_start) = 0;
        ReadInt16((int)data, &packed_node->packed_channel->node_id, (BufferedImage *)&offset);
        packed_node->packed_channel->node_id.unknown_c =
            (Block97 *)operator new[](packed_node->packed_channel->node_id.node_id * 4);
        packed_node->packed_channel->node_id.unknown_10 =
            (Block98 *)operator new[](packed_node->packed_channel->node_id.node_id * 2);
        packed_segment = 0;
        packed_node->packed_channel->offset_2 =
            (Vec3 *)operator new[](packed_node->packed_channel->node_id.node_id * 2);
        for (; packed_node->packed_channel->node_id.node_id > packed_segment; packed_segment++) {
          ReadInt16((int)data, (NodeId *)&segment_loop, (BufferedImage *)&offset);
          ReadInt16((int)data, (NodeId *)&segment_end, (BufferedImage *)&offset);
          ReadBytes((int)data, (FileSignature *)&fill_value, 1, (BufferedImage *)&offset);
          if (AT(short, packed_node->packed_channel, 10) < *(short *)&segment_loop) {
            AT(short, packed_node->packed_channel, 10) = *(short *)&segment_loop;
          }
          *(short *)((int)packed_node->packed_channel->node_id.unknown_10 + packed_segment * 2) =
              *(short *)&segment_loop;
          *(short *)((int)packed_node->packed_channel->offset_2 + packed_segment * 2) = segment_end;
          packed_loop = *(unsigned char *)&fill_value;
          packed_loop_flags = (PackedLoopFlags *)packed_node->packed_channel->node_id.unknown_c;
          if (packed_loop != 0) {
            packed_loop = 1;
          }
          *(int *)((int)packed_loop_flags + packed_segment * 4) = packed_loop;
        }
      }
      channel_index.name++;
    }
  }
  if ((*(unsigned short *)&channel_flags & 4) != 0) {
    ReadInt16((int)data, (NodeId *)&channel_count, (BufferedImage *)&offset);
    for (m = 0; m < channel_count; m++) {
      ReadInt16((int)data, (NodeId *)&channel_index, (BufferedImage *)&offset);
      for (n = 0; n < node_count && node_ids[n] != *(short *)&channel_index; n++) {
      }
      if (n != node_count) {
        vector_node = (BoneAnimator *)nodes[n];
      } else {
        vector_node = new BoneAnimator(engine);
        node_ids[node_count] = *(short *)&channel_index;
        nodes[node_count] = (int)vector_node;
        node_count++;
        ((PointerList *)((int)engine->animations + 4))->Append(vector_node);
      }
      *(signed char *)&vector_node->format = format;
      ((String *)((int)vector_node + 8))->AssignText((char *)name);
      vector_node->group = group;
      (*(NodeId *)&vector_node->node_id).node_id = *(short *)&channel_index;
      vector_node->channel_flags |= 4;
      ReadBytes((int)data, (FileSignature *)&name_length, 1, (BufferedImage *)&offset);
      ReadCursor_ReadString((int)data, (char *)&text, name_length, (BufferedImage *)&offset);
      *(unsigned char *)((int)&text + name_length) = 0;
      ReadInt16((int)data, (NodeId *)&node_id, (BufferedImage *)&offset);
      fill_value = NULL;
      vector_set = 0;
      vector_node->vector_channel = (TrackEntries *)Array_New(1, 60, 1, (int)BoneTrack_Create, (int)fill_value);
      for (; vector_set < node_id; vector_set++) {
        vector_keys = new VectorKeys();
        vector_holder = vector_node->vector_channel;
        vector_needed = vector_holder->byte_slot + 1;
        if (*(unsigned int *)&vector_holder->byte_capacity < vector_needed) {
          vector_capacity = vector_holder->byte_capacity + vector_holder->unknown_38;
          vector_holder->byte_capacity = vector_capacity;
          if (vector_capacity < vector_needed) {
            vector_holder->byte_capacity = vector_needed;
          }
          vector_holder->node_id_3 = (NodeId **)REALLOC(vector_holder->node_id_3, vector_holder->byte_capacity * 4);
        }
        vector_slot = vector_holder->byte_slot;
        vector_holder->byte_slot = vector_slot + 1;
        vector_holder->node_id_3[vector_slot] = (NodeId *)vector_keys;
        ReadInt16((int)data, (NodeId *)vector_keys, (BufferedImage *)&offset);
        ReadInt16((int)data, (NodeId *)&vector_keys->unknown_2, (BufferedImage *)&offset);
        vector_keys->node_id_2 = (int)(NodeId *)operator new[](vector_keys->unknown_2 * 2);
        vector_keys->unknown_8 = (int)(Block96 *)operator new[](vector_keys->unknown_2 * 4);
        vector_keys->unknown_c = (int)(Block97 *)operator new[](vector_keys->unknown_2 * 4);
        vector_key = 0;
        vector_keys->vector_keys = (Block98 *)operator new[](vector_keys->unknown_2 * 4);
        for (; vector_keys->unknown_2 > vector_key; vector_key++) {
          ReadInt16((int)data, (NodeId *)((int)vector_keys->node_id_2 + vector_key * 2), (BufferedImage *)&offset);
          ReadInt32((int)data, (OutValue *)((int)vector_keys->unknown_8 + vector_key * 4), (BufferedImage *)&offset);
          ReadInt32((int)data, (OutValue *)((int)vector_keys->unknown_c + vector_key * 4), (BufferedImage *)&offset);
          ReadInt32((int)data, (OutValue *)((int)vector_keys->vector_keys + vector_key * 4), (BufferedImage *)&offset);
        }
      }
      ReadBytes((int)data, (FileSignature *)&vector_node->vector_channel->node_id.unknown_c, 1,
                (BufferedImage *)&offset);
      for (p = 0; AT(unsigned char, vector_node->vector_channel, 24) > p; p++) {
        ReadBytes((int)data, (FileSignature *)first_byte, 1, (BufferedImage *)&offset);
        ReadBytes((int)data, (FileSignature *)&text_length, 1, (BufferedImage *)&offset);
        ReadCursor_ReadString((int)data, (char *)&text, text_length, (BufferedImage *)&offset);
        *(unsigned char *)((int)&text + text_length) = 0;
        ReadInt16((int)data, &vector_node->vector_channel->node_id, (BufferedImage *)&offset);
        vector_node->vector_channel->node_id.unknown_10 =
            (Block98 *)operator new[](vector_node->vector_channel->node_id.node_id * 4);
        vector_node->vector_channel->offset_2 =
            (Vec3 *)operator new[](vector_node->vector_channel->node_id.node_id * 2);
        vector_segment = 0;
        vector_node->vector_channel->unknown_24 =
            (short *)operator new[](vector_node->vector_channel->node_id.node_id * 2);
        for (; vector_node->vector_channel->node_id.node_id > vector_segment; vector_segment++) {
          ReadInt16((int)data, (NodeId *)&segment_end, (BufferedImage *)&offset);
          ReadInt16((int)data, (NodeId *)&segment_start, (BufferedImage *)&offset);
          ReadBytes((int)data, (FileSignature *)&segment_loop, 1, (BufferedImage *)&offset);
          if (AT(short, vector_node->vector_channel, 10) < segment_end) {
            AT(short, vector_node->vector_channel, 10) = segment_end;
          }
          *(short *)((int)vector_node->vector_channel->offset_2 + vector_segment * 2) = segment_end;
          vector_node->vector_channel->unknown_24[vector_segment] = *(short *)&segment_start;
          vector_loop = *(unsigned char *)&segment_loop;
          vector_loop_flags = (Vec3 *)vector_node->vector_channel->node_id.unknown_10;
          if (vector_loop != 0) {
            vector_loop = 1;
          }
          *(int *)((int)vector_loop_flags + vector_segment * 4) = vector_loop;
        }
      }
    }
  }
  return 1;
}

BoneAnimator::~BoneAnimator() {
  if (byte_channel != NULL) {
    Array_Delete((int)byte_channel, 60, (int)ByteChannel_Destroy, 0);
  }
  byte_channel = NULL;
  if (packed_channel != NULL) {
    Array_Delete((int)packed_channel, 56, (int)PackedChannel_Destroy, 0);
  }
  packed_channel = NULL;
  if (vector_channel != NULL) {
    Array_Delete((int)vector_channel, 60, (int)VectorChannel_Destroy, 0);
  }
  vector_channel = NULL;
}

// Advances a skeleton animation one frame and moves the mesh's points to match.
int PivotAnimator::Apply(Mesh *mesh, AnimationState *state) {
  Vec3 point;
  Matrix *root_matrix;
  unsigned int i;
  unsigned int j;
  Weights *weights;
  Vec3 *vertex;
  BoneSlot *bone_slot;
  Vec3 *target_vertex;
  BoneTrack *track;
  int frame;
  BoneSlot *bone;
  Matrix *bone_matrix;
  int old_frame;
  int step;
  int *is_finished;

  MEMMOVE(mesh->vertex_data->unknown_0, *mesh->base_vertex_data, 12 * mesh->vertex_count);
  if (state->is_finished != 0 && state->is_looping == 0) {
    state->time = frame_count;
  }
  is_finished = &state->is_finished;
  *is_finished = 0;
  if (state->time >= frame_count) {
    state->is_finished = 1;
    if (state->is_looping != 0) {
      state->time = 0;
    }
  }
  FireFrameEvents(state, 0);
  state->unknown_4 = frame_count;
  if (state->unknown_24 != 0) {
    root_matrix = (Matrix *)((int)this + 128);
    MEMSET(root_matrix, 0, 64);
    unknown_80.camera_node_2 = 0x10000;
    unknown_80.depth_scale = 0x10000;
    unknown_80.scale_y = 0x10000;
    AT(int, root_matrix, 0) = 0x10000;
    for (i = 0; track_count > i; i++) {
      track = (BoneTrack *)((int)tracks + i * 40);
      frame = state->time;
      point.x = 1;
      track->GetMatrix(root_matrix, frame, frame_count);
      bone = (BoneSlot *)(AT(Matrix, &(*(Matrix *)state->matrix), 64).w + track->unknown_2 * 4);
      if (bone->node->unknown_84 == 0) {
        bone_matrix = (Matrix *)&bone->node->one_child;
        bone_matrix->Assign((Matrix *)state->matrix);
        if (is_loaded != 0) {
        combine_with_parent:;
          bone_matrix->Multiply(root_matrix);
        }
      } else {
        bone_matrix = (Matrix *)&bone->node->one_child;
        bone_matrix->Assign((Matrix *)(bone->node->unknown_84 + 4));
        goto combine_with_parent;
      }
    }
    for (j = 0; *(unsigned int *)&mesh->vertex_count > j; j++) {
      weights = (Weights *)AT(AnyData *, &AT(Matrix, &(*(Matrix *)state->matrix), 64), 0);
      vertex = &(*state->target)[j];
      point.x = vertex->x;
      point.y = vertex->y;
      point.z = vertex->z;
      bone_slot = (BoneSlot *)(AT(Matrix, &(*(Matrix *)state->matrix), 64).w + weights[j].unknown_4 * 4);
      point.TransformPoint((Matrix5 *)&bone_slot->node->one_child);
      target_vertex = &(*state->target)[j];
      target_vertex->x = point.x;
      target_vertex->y = point.y;
      target_vertex->z = point.z;
    }
  }
  old_frame = state->time;
  step = 1 - state->is_paused;
  if (1 < *(unsigned int *)&state->is_paused) {
    step = 0;
  }
  state->time = old_frame + step;
  return 1;
}

int PivotAnimator::FireFrameEvents(AnimationState *state, int unused) {
  int event_count;
  int i;
  EventSlot *event_slot;
  Event *event;
  unsigned int j;
  HandlerSlot *handler_slot;
  HandlerName *handler_name;
  EventName *event_name;
  int name_length;
  OtherName *other_name;
  int other_length;
  int *handler;
  int *context;

  event_count = event_array.count;
  for (i = 0; i < event_count; i++) {
    event_slot = (EventSlot *)&((Event **)event_array.entity)[i];
    event = event_slot->event;
    if (event != NULL && event->unknown_14 == state->time) {
      for (j = 0; *(unsigned int *)&event_name_count > j; j++) {
        handler_slot = (HandlerSlot *)&items[j];
        handler_name = handler_slot->handler_name;
        event_name = event->event_name;
        if (event_name != NULL && event_name->unknown_8 != NULL) {
          name_length = event_name->name_length;
          other_name = handler_name->other_name;
          other_length = 0;
          if (other_name != NULL) {
            other_length = other_name->other_length;
          }
          if (name_length == other_length && STRCMP(event_name->unknown_8, other_name->unknown_8, GET_HELPER()) == 0) {
            handler = &event_callbacks[j];
            context = &((int *)unknown_2c.children)[j];
            ((Function)*handler)(*context, event);
            break;
          }
        }
      }
    }
  }
  return 1;
}

int BoneAnimation::Load(int *path) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    alignas(4) short rotation_z;
    alignas(4) short rotation_y;
    alignas(4) short rotation_x;
    alignas(4) short rotation_w;
    int value[1];
    alignas(4) unsigned char track_count;
    alignas(4) unsigned char name_length;
    int position;
    char message[260];
    LoadState load_state;
  } together;
  auto &rotation_z = together.rotation_z;
  auto &rotation_y = together.rotation_y;
  auto &rotation_x = together.rotation_x;
  auto &rotation_w = together.rotation_w;
  auto &value = together.value;
  auto &track_count = together.track_count;
  auto &name_length = together.name_length;
  auto &position = together.position;
  auto &message = together.message;
  auto &load_state = together.load_state;
#else
  LoadState load_state;
  char message[260];
  int position;
  unsigned char name_length;
  unsigned char track_count;
  int value[1];
  short rotation_w;
  short rotation_x;
  short rotation_y;
  short rotation_z;
#endif
  int length;
  int path_data;
  char *file;
  int *failed_name;
  int is_loaded;
  BoneClip *clip;
  unsigned char frames_per_second;
  int frame_time;
  unsigned int i;
  unsigned int needed_clips;
  unsigned int new_clip_capacity;
  int clip_index;
  int *name_text;
  BoneTrack2 *track;
  unsigned int j;
  unsigned int k;
  BoneTrackList *tracks;
  unsigned int needed_tracks;
  unsigned int new_track_capacity;
  int track_index;
  unsigned int marker_number;
  OutValue *marker;
  BoneMarkerList *markers;
  unsigned int needed_markers;
  unsigned int new_marker_capacity;
  int marker_index;
  BoneKey *translation_key;
  int translation_time;
  BoneKey *rotation_key;
  int rotation_time;

  load_state.failed_name = NULL;
  length = *path;
  if (length != 0) {
    length = *(int *)length;
  }
  if (((String *)&load_state)->Allocate(length) != NULL) {
    *load_state.failed_name = length;
    path_data = *path;
    ((String *)&load_state)->CopyChars((char *)(path_data + 8));
  }
  AT(int, message, 256) = 0;
  position = 0;
  SPRINTF(message, "\t>\tLoad animation %s...\n", ((String *)&load_state)->GetText());
  engine->log->Print(message, 0);
  file = engine->resources->Load((NameBuffer *)((String *)&load_state)->GetText(), NULL);
  if (file == NULL) {
    engine->log->Print("\t> ERROR: Failed to open file!\n", 0);
    failed_name = load_state.failed_name;
    is_loaded = 0;
    FREE(failed_name);
  } else {
    clip = BoneClip_Create(NULL);
    AT(short, clip, 14) = AT(short, this, 112);
    ReadBytes((int)file, (FileSignature *)&name_length, 1, (BufferedImage *)&position);
    ReadCursor_ReadString((int)file, message, name_length, (BufferedImage *)&position);
    ((String *)&clip->name_text)->AssignText(message);
    ReadInt32((int)file, (OutValue *)&track_count, (BufferedImage *)&position);
    AT(unsigned char, clip, 8) = (signed char)track_count;
    ReadUint16((int)file, (OutValue *)(unsigned short *)((int)clip + 10), (Position4 *)&position);
    frames_per_second = *(signed char *)(unsigned char *)((int)clip + 8);
    clip->duration = (int)((float)(AT(unsigned short, clip, 10) / frames_per_second) * 1000.0f);
    frame_time = (int)(1000.0f / (float)frames_per_second);
    ReadInt32((int)file, (OutValue *)value, (BufferedImage *)&position);
    track_count = *(signed char *)value;
    load_state.bone_track_list = (BoneTrackList *)(int *)((int)clip + 28);
    load_state.bone_marker_list = (BoneMarkerList *)(int *)((int)clip + 48);
    for (i = 0; i < track_count; i++) {
      track = (BoneTrack2 *)operator new(64);
      if (track != NULL) {
        BoneKeyList_Create(&track->rotation_keys);
        BoneKeyList_Create(&track->translation_keys);
        track->name = 0;
        track->clip = clip;
        track->unknown_3c = 0;
        track->unknown_38 = 0;
        track->unknown_2 = 0;
        track->unknown_30 = 1;
      }
      track->index = i;
      track->unknown_30 = 0;
      ((String *)&track->name)->AssignText("AnimTrack");
      track->unknown_2 = 0;
      ReadInt32((int)file, (OutValue *)((int)AT(AnyData *, &AT(Matrix, &bone_matrix, 64), 0)->unknown_68 + 256),
                (BufferedImage *)&position);
      ReadUint16((int)file, (OutValue *)value, (Position4 *)&position);
      load_state.unknown_8 = (int)&track->rotation_keys;
      for (j = 0; j < *(unsigned short *)value; j++) {
        rotation_key = new BoneKey();
        ((String *)rotation_key)->AssignText("rotationFrame");
        ReadUint16((int)file, (OutValue *)&rotation_key->frame, (Position4 *)&position);
        if (rotation_key->frame == 0) {
          rotation_time = 0;
        } else {
          rotation_time = rotation_key->frame * frame_time;
        }
        rotation_key->time = rotation_time;
        if (AT(int, message, 256) != 0) {
          ReadInt16((int)file, (NodeId *)&rotation_x, (BufferedImage *)&position);
          ReadInt16((int)file, (NodeId *)&rotation_y, (BufferedImage *)&position);
          ReadInt16((int)file, (NodeId *)&rotation_z, (BufferedImage *)&position);
          ReadInt16((int)file, (NodeId *)&rotation_w, (BufferedImage *)&position);
          rotation_key->x_field = rotation_x * 2;
          AT(OutValue, rotation_key, 16).shifted_top = rotation_y * 2;
          AT(OutValue, rotation_key, 16).unknown_4 = rotation_z * 2;
          AT(OutValue, rotation_key, 16).unknown_8 = rotation_w * 2;
        } else {
          ReadInt32((int)file, (OutValue *)&rotation_key->x_field, (BufferedImage *)&position);
          ReadInt32((int)file, (OutValue *)((int)rotation_key + 16), (BufferedImage *)&position);
          ReadInt32((int)file, (OutValue *)&AT(OutValue, rotation_key, 16).unknown_4, (BufferedImage *)&position);
          ReadInt32((int)file, (OutValue *)&AT(OutValue, rotation_key, 16).unknown_8, (BufferedImage *)&position);
        }
        ((BoneKeyList *)(IntList *)load_state.unknown_8)->Append(rotation_key);
      }
      ReadUint16((int)file, (OutValue *)value, (Position4 *)&position);
      load_state.unknown_4 = (int)&track->translation_keys;
      for (k = 0; k < *(unsigned short *)value; k++) {
        translation_key = new BoneKey();
        ((String *)translation_key)->AssignText("TranslationFrame");
        ReadUint16((int)file, (OutValue *)&translation_key->frame, (Position4 *)&position);
        if (translation_key->frame == 0) {
          translation_time = 0;
        } else {
          translation_time = translation_key->frame * frame_time;
        }
        translation_key->time = translation_time;
        if (clip->duration < translation_time) {
          clip->duration = translation_time;
        }
        ReadInt32((int)file, (OutValue *)&AT(OutValue, translation_key, 16).unknown_c, (BufferedImage *)&position);
        ReadInt32((int)file, (OutValue *)((int)translation_key + 32), (BufferedImage *)&position);
        ReadInt32((int)file, (OutValue *)((int)translation_key + 36), (BufferedImage *)&position);
        ((BoneKeyList *)(IntList *)load_state.unknown_4)->Append(translation_key);
      }
      tracks = load_state.bone_track_list;
      needed_tracks = tracks->track_index + 1;
      if (*(unsigned int *)&tracks->new_track_capacity < needed_tracks) {
        new_track_capacity = tracks->new_track_capacity + tracks->unknown_10;
        tracks->new_track_capacity = new_track_capacity;
        if (new_track_capacity < needed_tracks) {
          tracks->new_track_capacity = needed_tracks;
        }
        tracks->bone_track = (BoneTrack2 **)REALLOC(tracks->bone_track, tracks->new_track_capacity * 4);
      }
      track_index = tracks->track_index;
      tracks->track_index = track_index + 1;
      tracks->bone_track[track_index] = track;
      ReadUint16((int)file, (OutValue *)value, (Position4 *)&position);
      marker_number = 0;
      while (marker_number < *(unsigned short *)value) {
        marker = (OutValue *)operator new(12);
        if (marker != NULL) {
          *(short *)marker = 0;
          marker->unknown_4 = 0;
          marker->unknown_8 = 0;
        }
        ReadUint16((int)file, marker, (Position4 *)&position);
        if (*(unsigned short *)marker != 0) {
          marker->unknown_4 = *(unsigned short *)marker * frame_time;
        } else {
          marker->unknown_4 = 0;
        }
        ReadInt32((int)file, (OutValue *)&marker->unknown_8, (BufferedImage *)&position);
        markers = load_state.bone_marker_list;
        needed_markers = markers->marker_index + 1;
        if (*(unsigned int *)&markers->new_marker_capacity < needed_markers) {
          new_marker_capacity = markers->new_marker_capacity + markers->unknown_10;
          markers->new_marker_capacity = new_marker_capacity;
          if (new_marker_capacity < needed_markers) {
            markers->new_marker_capacity = needed_markers;
          }
          markers->target = (OutValue **)REALLOC(markers->target, markers->new_marker_capacity * 4);
        }
        marker_index = markers->marker_index;
        marker_number++;
        markers->marker_index = marker_index + 1;
        markers->target[marker_index] = marker;
      }
    }
    needed_clips = AT(Matrix, &bone_matrix, 64).w + 1;
    if (*(unsigned int *)(unsigned int **)((int)&bone_matrix + 80) < needed_clips) {
      new_clip_capacity = (int)AT(unsigned int *, &bone_matrix, 80) + AT(int, &bone_matrix, 84);
      AT(unsigned int *, &bone_matrix, 80) = (unsigned int *)new_clip_capacity;
      if (new_clip_capacity < needed_clips) {
        AT(unsigned int *, &bone_matrix, 80) = (unsigned int *)needed_clips;
      }
      AT(Matrix, &bone_matrix, 64).m_2 =
          (int)REALLOC(AT(Matrix, &bone_matrix, 64).m_2, (int)AT(unsigned int *, &bone_matrix, 80) * 4);
    }
    clip_index = AT(Matrix, &bone_matrix, 64).w;
    AT(Matrix, &bone_matrix, 64).w = clip_index + 1;
    *(int *)(AT(Matrix, &bone_matrix, 64).m_2 + clip_index * 4) = (int)clip;
    engine->resources->Unload((char *)((String *)&load_state)->GetText());
    name_text = load_state.failed_name;
    is_loaded = 1;
    FREE(name_text);
  }
  return is_loaded;
}

void BoneAnimation::Update(int elapsed) {
  int old_time;
  int running;
  int time;
  Slot16 *slot;
  BoneClipBase *clip;
  unsigned int i;
  Bone *bone;

  old_time = this->time;
  running = 1 - is_paused;
  if (1 < *(unsigned int *)&is_paused) {
    running = 0;
  }
  time = elapsed * running + old_time;
  this->time = time;
  is_finished = 0;
  slot = (Slot16 *)(AT(Matrix, &bone_matrix, 64).m_2 + clip_index * 4);
  clip = slot->clip;
  if (time >= clip->duration) {
    is_finished = 1;
    if (is_looping != 0) {
      this->time = 0;
      clip->unknown_18 = 0;
    }
  } else if (time < 0) {
    is_finished = 1;
    if (is_looping != 0) {
      this->time = clip->duration;
      clip->unknown_18 = clip->unknown_38;
    }
  }
  for (i = 0; clip->unknown_24 > i; i++) {
    bone = (Bone *)((int)clip->track + i * 4);
    is_finished = ((BoneTrack *)AT(int, bone, 0))->Step(&bone_matrix, 1);
    ((Matrix *)&AT(AnyData *, &AT(Matrix, &bone_matrix, 64), 0)[1])->Assign(&bone_matrix);
  }
}

BoneAnimation::~BoneAnimation() {
  unsigned int i;
  Entry *entry;
  int *methods;
  int destroy_offset;

  for (i = 0; *(unsigned int *)&AT(Matrix, &bone_matrix, 64).w > i; i++) {
    entry = (Entry *)(AT(Matrix, &bone_matrix, 64).m_2 + i * 4);
    if (entry->message != NULL) {
      methods = (int *)entry->message->unknown_0;
      destroy_offset = *methods;
      METHOD(METHOD_ADDRESS(destroy_offset, methods))(entry->message, 1);
    }
  }
  AT(Matrix, &bone_matrix, 64).w = 0;
  AT(Matrix, &bone_matrix, 64).m = (int)(AnyData *)List13_methods;
  if (AT(Matrix, &bone_matrix, 64).m_2 != 0) {
    FREE(AT(Matrix, &bone_matrix, 64).m_2);
    AT(Matrix, &bone_matrix, 64).m_2 = 0;
  }
  Matrix_Destroy(&bone_matrix, 0);
  AT(int *, this, 0) = (int *)table_7;
}

BoneTrack *BoneTrack_Create(BoneTrack *track) {
  if (track == NULL) {
    track = (BoneTrack *)operator new(60);
    if (track == NULL) {
      track = NULL;
      return track;
    }
  }
  track->unknown_4 = 0;
  track->name_methods = (int)VectorChannel_array_methods;
  track->rotation_index = 16;
  track->unknown_34 = 0;
  track->unknown_2c = (int)MALLOC(0);
  track->unknown_30 = 0;
  track->rotation_keys = NULL;
  track->position_key_count = 0;
  track->position_keys = NULL;
  *(short *)&track->rotation_key_count = 0;
  track->key_index = 0;
  track->position_keys_2 = NULL;
  track->position_count = 0;
  return track;
}

int BoneTrack::GetMatrix(Matrix *matrix, unsigned int frame, int unused) {
  Vec3 value;
  unsigned short position_count;
  unsigned int last_key;
  unsigned int i;
  Key *key;
  unsigned short key_time;
  int key_index;
  unsigned int j;
  PositionKey *position_key;
  unsigned short position_time;
  KeyData *key_data;

  position_count = position_key_count;
  if (rotation_key_count != 0) {
    last_key = rotation_key_count - 1;
    for (i = 0; i < last_key; i++) {
      key = (Key *)((int)rotation_keys + i * 8);
      key_time = key->key_time;
      if (key_time >= frame || key->unknown_8 > frame) {
        break;
      }
    }
    this->key_index = i;
    value.x = 360 * *(short *)((int)rotation_keys + this->key_index * 8 + 2);
    value.y = 360 * *(short *)((int)rotation_keys + this->key_index * 8 + 4);
    key_index = this->key_index;
    value.z = 360 * *(short *)((int)rotation_keys + key_index * 8 + 6);
    matrix->SetRotationFromAngles(&value, key_index, last_key);
  }
  if (position_count != 0) {
    for (j = 0; j < (unsigned int)(position_count - 1); j++) {
      position_key = (PositionKey *)((int)position_keys + j * 16);
      position_time = position_key->position_time;
      if (position_time >= frame || position_key->unknown_10 > frame) {
        break;
      }
    }
    position_keys_2 = (PositionKeys3 **)j;
    value.x = *(int *)((int)position_keys + (int)position_keys_2 * 16 + 4);
    value.y = *(int *)((int)position_keys + (int)position_keys_2 * 16 + 8);
    key_data = (KeyData *)&position_keys;
    value.z = key_data->unknown_0[key_data->unknown_c].unknown_c;
    matrix->SetTranslationFromVector(&value);
  }
  return 1;
}

// Sets a bone's matrix from its next rotation and position keys.
int BoneTrack::Step(Matrix *transform, int unused_value) {
  Vec3 products;
  int rotation_index;
  unsigned int rotation_count;
  unsigned int position_count;
  RotationKey *rotation_key;
  RotationKeys3 **rotation_keys;
  int quat_x;
  int quat_y;
  int two_x;
  int quat_w;
  int quat_z;
  int two_y;
  int cosine;
  int yw;
  int two_z;
  int zz;
  int zw;
  int xx;
  int xw;
  int yz;
  int xz;
  unsigned int next_rotation;
  int position_index;
  int last_position;
  LastKeyX *last_key_x;
  LastKeyX *last_key_y;
  LastKeyX *chosen_key;
  LastKeyX *key_x;
  LastKeyX *key_y;
  unsigned int next_position;
  int has_wrapped;

  rotation_index = this->rotation_index;
  rotation_count = (unsigned int)this->rotation_keys;
  position_count = this->position_count;
  if (rotation_count != 0) {
    if (rotation_index != rotation_count) {
      rotation_key = (RotationKey *)&(*(RotationKeys3 ***)&position_key_count)[rotation_index];
    } else {
      rotation_keys = *(RotationKeys3 ***)&position_key_count;
      rotation_key = (RotationKey *)&rotation_keys[rotation_count - 1];
    }
    quat_x = rotation_key->rotation_keys->unknown_c >> 6;
    quat_y = rotation_key->rotation_keys->unknown_10 >> 6;
    two_x = (quat_x * 2048 >> 10) * 64 >> 6;
    quat_w = rotation_key->rotation_keys->unknown_18;
    quat_z = rotation_key->rotation_keys->unknown_14 >> 6;
    products.z = (two_x * quat_y >> 10) * 64;
    products.y = (two_x * quat_z >> 10) * 64;
    two_y = (quat_y * 2048 >> 10) * 64 >> 6;
    cosine = quat_w >> 6;
    yw = (two_y * cosine >> 10) * 64;
    two_z = (quat_z * 2048 >> 10) * 64 >> 6;
    products.x = (two_y * quat_y >> 10) * 64;
    zz = (two_z * quat_z >> 10) * 64;
    AT(int, transform, 0) = 0x10000 - (products.x + zz);
    zw = (two_z * cosine >> 10) * 64;
    transform->m = products.z - zw;
    transform->m_2 = products.y + yw;
    transform->w = 0;
    transform->m_3 = products.z + zw;
    xx = (two_x * quat_x >> 10) * 64;
    transform->scale_y = 0x10000 - (xx + zz);
    xw = (two_x * cosine >> 10) * 64;
    yz = (two_y * quat_z >> 10) * 64;
    transform->unknown_1c = 0;
    transform->sin_x = yz - xw;
    xz = products.y;
    transform->m_4 = yz + xw;
    transform->last_row = xz - yw;
    transform->depth_scale = 0x10000 - (xx + products.x);
    transform->camera_node = 0;
    transform->x = 0;
    transform->m_5 = 0;
    transform->camera_node_2 = 0x10000;
    transform->z = 0;
  }
  next_rotation = rotation_index + 1;
  has_wrapped = 0;
  if (next_rotation > rotation_count) {
    next_rotation = 0;
    has_wrapped = 1;
  }
  this->rotation_index = next_rotation;
  position_index = AT(int, this, 60);
  if (position_count != 0) {
    if (position_index == position_count) {
      last_position = position_count - 1;
      last_key_x = (LastKeyX *)&position_keys_2[last_position];
      products.x = last_key_x->position_keys->unknown_1c;
      last_key_y = (LastKeyX *)&position_keys_2[last_position];
      products.y = last_key_y->position_keys->unknown_20;
      chosen_key = (LastKeyX *)&position_keys_2[last_position];
    } else {
      key_x = (LastKeyX *)&position_keys_2[position_index];
      products.x = key_x->position_keys->unknown_1c;
      key_y = (LastKeyX *)&position_keys_2[position_index];
      products.y = key_y->position_keys->unknown_20;
      chosen_key = (LastKeyX *)&position_keys_2[position_index];
    }
    products.z = chosen_key->position_keys->unknown_24;
    transform->SetTranslationFromVector(&products);
  }
  next_position = position_index + 1;
  if (next_position > position_count) {
    next_position = 0;
  }
  AT(int, this, 60) = next_position;
  return has_wrapped;
}

Bone *Bone_Create(Bone *bone, int bone_id, String *name) {
  int name_copy;
  int old_text;

  String_CopyConstruct((String *)&name_copy, name);
  if (bone == NULL) {
    bone = (Bone *)operator new(204);
  }
  if (bone != NULL) {
    BoneNode_Create(bone, bone_id, (String *)&name_copy);
    AT(int, bone, 0) = (int)Bone_methods;
    Matrix_Create((Matrix *)((int)bone + 136));
    old_text = name_copy;
    FREE(old_text);
  }
  return bone;
}

Bone::~Bone() { Matrix_Destroy((Matrix *)((int)this + 136), 0); }

BoneClip *BoneClip_Create(BoneClip *clip) {
  if (clip == NULL) {
    clip = (BoneClip *)operator new(68);
    if (clip == NULL) {
      clip = NULL;
      return clip;
    }
  }
  AT(int *, clip, 0) = (int *)Clip_methods;
  clip->name_text = 0;
  clip->duration = 0;
  AT(short, clip, 12) = 0;
  AT(int *, clip, 0) = (int *)BoneClip_methods;
  AT(int, clip, 16) = 0;
  clip->unknown_18 = 0;
  AT(int, clip, 28) = (int)List11_methods;
  AT(int, clip, 40) = 0;
  AT(int, clip, 44) = 16;
  clip->track = (S4966 *)MALLOC(0);
  *(int *)&clip->unknown_24 = 0;
  AT(int, clip, 48) = (int)Buffer_methods;
  AT(int, clip, 60) = 0;
  AT(int, clip, 64) = 16;
  AT(int *, clip, 52) = (int *)MALLOC(0);
  clip->unknown_38 = 0;
  return clip;
}

BoneClip::~BoneClip() {
  unsigned int i;
  unsigned int m;
  int *marker;
  TrackSlot *track_slot;
  Track *track;
  unsigned int j;
  unsigned int k;
  TranslationSlot *translation_slot;
  RotationSlot *rotation_slot;

  for (i = 0; *&unknown_24 > i; i++) {
    track_slot = (TrackSlot *)&((Track **)this->track)[i];
    track = track_slot->track;
    if (track != NULL) {
      for (j = 0; *(unsigned int *)&track->unknown_10 > j; j++) {
        rotation_slot = (RotationSlot *)((*(List10 *)track->list).duration + j * 4);
        if (rotation_slot->unknown_0 != NULL) {
          String_DestroyAndFree(rotation_slot->unknown_0, 1);
        }
      }
      track->unknown_10 = 0;
      for (k = 0; *(unsigned int *)&track->unknown_24 > k; k++) {
        translation_slot = (TranslationSlot *)((*(List10 *)track->list_2).duration + k * 4);
        if (translation_slot->unknown_0 != NULL) {
          String_DestroyAndFree(translation_slot->unknown_0, 1);
        }
      }
      track->unknown_24 = 0;
      track->unknown_34.AssignText((char *)text_used_d);
      String_Destroy(&track->unknown_34, 0);
      ((List10 *)track->list_2)->Destroy(0);
      ((List10 *)track->list)->Destroy(0);
      operator delete((void *)(int)track);
    }
  }
  for (m = 0; *(unsigned int *)&unknown_38 > m; m++) {
    marker = &AT(int *, this, 52)[m];
    if (*marker != 0) {
      operator delete((void *)*marker);
    }
  }
  *(int *)&unknown_24 = 0;
  unknown_38 = 0;
  AT(int, this, 48) = (int)Buffer_methods;
  if (AT(int *, this, 52) != NULL) {
    FREE(AT(int *, this, 52));
    AT(int *, this, 52) = NULL;
  }
  AT(int, this, 28) = (int)List11_methods;
  if (this->track != NULL) {
    FREE(this->track);
    this->track = NULL;
  }
}

ByteKeys::ByteKeys() {
  node_id_2 = 0;
  byte_keys = NULL;
}

ByteKeys::~ByteKeys() {
  ByteKeys *result;

  if (node_id_2 != 0) {
    operator delete[]((void *)node_id_2);
  }
  node_id_2 = 0;
  result = (ByteKeys *)byte_keys;
  if (result != NULL) {
    operator delete[]((void *)(int)result);
  }
  byte_keys = NULL;
}

PackedKeys::PackedKeys() {
  node_id_2 = 0;
  packed_keys = NULL;
}

PackedKeys::~PackedKeys() {
  PackedKeys *result;

  if (node_id_2 != 0) {
    operator delete[]((void *)node_id_2);
  }
  node_id_2 = 0;
  result = (PackedKeys *)packed_keys;
  if (result != NULL) {
    operator delete[]((void *)(int)result);
  }
  packed_keys = NULL;
}

VectorKeys::VectorKeys() {
  node_id_2 = 0;
  unknown_8 = 0;
  unknown_c = 0;
  vector_keys = NULL;
}

VectorKeys::~VectorKeys() {
  VectorKeys *result;

  if (node_id_2 != 0) {
    operator delete[]((void *)node_id_2);
  }
  node_id_2 = 0;
  if (unknown_8 != 0) {
    operator delete[]((void *)unknown_8);
  }
  unknown_8 = 0;
  if (unknown_c != 0) {
    operator delete[]((void *)unknown_c);
  }
  unknown_c = 0;
  result = (VectorKeys *)vector_keys;
  if (result != NULL) {
    operator delete[]((void *)(int)result);
  }
  vector_keys = NULL;
}

BoneClipBase::~BoneClipBase() {
  int empty_text;
  int name_text;

  empty_text = (int)text_rker;
  StringBuffer_Assign((String3 *)&this->name_text, &empty_text);
  if (!1) {
    operator delete[]((void *)(int)text_rker);
  }
  name_text = this->name_text;
  FREE(name_text);
}

BoneKey::BoneKey() {
  int *x_field;
  int *y_field;

  unknown_0 = 0;
  x_field = &this->x_field;
  *x_field = 0;
  y_field = (int *)(OutValue *)((int)this + 16);
  *y_field = 0;
  AT(OutValue, this, 16).unknown_4 = 0;
  AT(OutValue, this, 16).unknown_8 = 0x10000;
  *(short *)&frame = 0;
  time = 0;
  AT(OutValue, this, 16).unknown_c = 0;
  AT(int, this, 32) = 0;
  AT(int, this, 36) = 0;
}

Vec3 *Vec3::Copy(EmptyList *source) {
  Copy2((Vec3 *)source);
  AT(int, this, 12) = source->unknown_c;
  return this;
}

void ByteChannel_Destroy(ByteChannel *channel, int free_self) {
  int track_total;
  int i;
  int result;
  Track *track;

  track_total = channel->track_total;
  for (i = 0; i < track_total; i++) {
    track = (Track *)((int)channel->unknown_2c + i * 4);
    delete track->byte_keys;
  }
  channel->track_total = 0;
  if (channel->unknown_1c != 0) {
    operator delete[]((void *)channel->unknown_1c);
  }
  channel->unknown_1c = 0;
  if (channel->unknown_20 != 0) {
    operator delete[]((void *)channel->unknown_20);
  }
  channel->unknown_20 = 0;
  if (channel->unknown_24 != 0) {
    operator delete[]((void *)channel->unknown_24);
  }
  channel->unknown_24 = 0;
  channel->unknown_28 = (int)ByteChannel_array_methods;
  if (channel->unknown_2c != NULL) {
    FREE(channel->unknown_2c);
    channel->unknown_2c = NULL;
  }
  String_Destroy(&channel->unknown_4, 0);
  if (free_self != 0) {
    operator delete((void *)(int)channel);
    return;
  }
  return;
}

void PackedChannel_Destroy(PackedChannel *channel, int free_self) {
  int track_total;
  int i;
  int result;
  Track *track;

  track_total = channel->track_total;
  for (i = 0; i < track_total; i++) {
    track = (Track *)((int)channel->unknown_28 + i * 4);
    if (track->byte_keys != NULL) {
      delete (PackedKeys *)track->byte_keys;
    }
  }
  channel->track_total = 0;
  if (channel->unknown_18 != 0) {
    operator delete[]((void *)channel->unknown_18);
  }
  channel->unknown_18 = 0;
  if (channel->unknown_1c != 0) {
    operator delete[]((void *)channel->unknown_1c);
  }
  channel->unknown_1c = 0;
  if (channel->unknown_20 != 0) {
    operator delete[]((void *)channel->unknown_20);
  }
  channel->unknown_20 = 0;
  channel->unknown_24 = (int)PackedChannel_array_methods;
  if (channel->unknown_28 != NULL) {
    FREE(channel->unknown_28);
    channel->unknown_28 = NULL;
  }
  String_Destroy(&channel->unknown_4, 0);
  if (free_self != 0) {
    operator delete((void *)(int)channel);
    return;
  }
  return;
}

void Octree::Destroy(int free_memory) {
  int result;

  if (sectors != NULL) {
    Array_Delete((int)sectors, 40, (int)SkeletonNode_Destroy, 0);
    sectors = NULL;
  }
  if (vertices != NULL) {
    Array_Delete((int)vertices, 12, (int)PointSlot_Destroy, 0);
    vertices = NULL;
  }
  if (triangles != NULL) {
    Array_Delete((int)triangles, 24, (int)SkeletonEntry_Destroy, 0);
    triangles = NULL;
  }
  if (trace_hit != NULL) {
    Bytes_Delete((int)trace_hit, 1);
    trace_hit = NULL;
  }
  result = (int)slide_hit;
  if (result != 0) {
    result = Bytes_Delete(result, 1);
    slide_hit = NULL;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void SkeletonNode_Destroy(Node *node, int free_memory) {
  int result;

  if (node->one_child != NULL) {
    operator delete[]((void *)(int)node->one_child);
    node->one_child = NULL;
  }
  if (node->symbol != 0) {
    operator delete((void *)node->symbol);
    node->symbol = 0;
  }
  if (node->z != 0) {
    operator delete[]((void *)node->z);
  }
  node->unknown_18 = 0;
  node->unknown_10 = (int)List4_methods;
  result = node->result;
  if (result != 0) {
    result = FREE(result);
    node->result = 0;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)node);
    return;
  }
  return;
}

void CollisionWorld::Destroy(int free_memory) {
  int index;
  Item2 *item;
  int *method_table;
  int method_offset;

  if (tree != NULL) {
    tree->Destroy(1);
    tree = NULL;
  }
  if (quad != NULL) {
    delete quad;
    quad = NULL;
  }
  index = 0;
  do {
    item = (Item2 *)*(int *)((int)this + index * 4 + 4);
    if (item != NULL) {
      method_table = item->method_table;
      method_offset = *method_table;
      item = (Item2 *)METHOD(METHOD_ADDRESS(method_offset, method_table))(item, 1);
    }
    index++;
  } while (index < 12);
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void VectorChannel_Destroy(VectorChannel *channel, int free_self) {
  int track_total;
  int i;
  int result;
  Track *track;

  track_total = channel->track_total;
  for (i = 0; i < track_total; i++) {
    track = (Track *)((int)channel->unknown_2c + i * 4);
    if (track->byte_keys != NULL) {
      delete (VectorKeys *)track->byte_keys;
    }
  }
  channel->track_total = 0;
  if (channel->unknown_1c != 0) {
    operator delete[]((void *)channel->unknown_1c);
  }
  channel->unknown_1c = 0;
  if (channel->unknown_20 != 0) {
    operator delete[]((void *)channel->unknown_20);
  }
  channel->unknown_20 = 0;
  if (channel->unknown_24 != 0) {
    operator delete[]((void *)channel->unknown_24);
  }
  channel->unknown_24 = 0;
  channel->unknown_28 = (int)VectorChannel_array_methods;
  if (channel->unknown_2c != NULL) {
    FREE(channel->unknown_2c);
    channel->unknown_2c = NULL;
  }
  String_Destroy(&channel->unknown_4, 0);
  if (free_self != 0) {
    operator delete((void *)(int)channel);
    return;
  }
  return;
}
