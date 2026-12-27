// Skeletons, and the animation files that move their bones.

#include "bioshock.h"

SkeletalModel *SkeletalModel_Create(SkeletalModel *model, Engine *engine) {
  if (model == NULL) {
    model = (SkeletalModel *)operator_new(492);
    if (model == NULL) {
      model = NULL;
      return model;
    }
  }
  BoneNode_CreateDefault((BoneNode *)model);
  model->methods = (int)SkeletalModel_methods;
  Array_Construct((int)model + 140, (int)&model->unknown_ec, 12, (int)Vec3_Create);
  TrackList_Create(&model->tracks);
  BoneList_Create(&model->bones);
  model->engine = engine;
  return model;
}

int SkeletalModel_CreateAnimatedMesh(SkeletalModel *model, int *ready_flag) {
  model->animated_mesh = MeshBuffers_Create(NULL);
  model->animated_mesh->positions = (TrackEntries *)Array_New(model->vertex_count, 12, 1, (int)Vec3_Create, 0);
  model->animated_mesh->unknown_4 = (int *)operator_new_array(model->vertex_count * 4);
  model->animated_mesh->mesh_buffers = (MeshBuffers *)operator_new_array(model->vertex_count * 2);
  model->has_animated_mesh = 1;
  MEMMOVE(model->animated_mesh->positions, model->base_mesh->positions, 12 * model->vertex_count);
  MEMMOVE(model->animated_mesh->unknown_4, model->base_mesh->unknown_4, model->vertex_count * 4);
  return MEMMOVE(model->animated_mesh->mesh_buffers, model->base_mesh->mesh_buffers, model->vertex_count * 2);
}

SkeletalModel *SkeletalModel_CreateCopy(SkeletalModel *model, Source5 *source) {
  int *bounds;

  if (model == NULL) {
    model = (SkeletalModel *)operator_new(492);
    if (model == NULL) {
      model = NULL;
      return model;
    }
  }
  BoneNode_CreateDefault((BoneNode *)model);
  model->methods = (int)SkeletalModel_methods;
  Array_Construct((int)model + 140, (int)&model->unknown_ec, 12, (int)Vec3_Create);
  bounds = &model->clear_list;
  TrackList_Create(&model->tracks);
  BoneList_Create(&model->bones);
  model->base_mesh = source->mesh_buffers;
  model->indices = source->target;
  model->vertex_count = source->unknown_128;
  model->node_id.node_id = source->unknown_12c;
  model->node_id.node_id_2 = (NodeId *)source->unknown_130;
  BoundingBox_Assign((BoundingBox *)((int)model + 140), (BoundingBox *)((int)source + 140));
  BoundingSphere_Copy((Sphere *)bounds, &source->empty_list);
  AT(signed char, model, 337) = source->unknown_151;
  String_Assign((BoundingBox *)&model->name, (int *)((int)source + 128));
  return model;
}

SkeletalModel *SkeletalModel_CreateEmpty(SkeletalModel *model) {
  EmptyList empty_sphere;
  int empty_track[26];
  int *bounds;

  if (model == NULL) {
    model = (SkeletalModel *)operator_new(492);
    if (model == NULL) {
      model = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    BoneNode_CreateDefault((BoneNode *)model);
    model->methods = (int)SkeletalModel_methods;
    Array_Construct((int)model + 140, (int)&model->unknown_ec, 12, (int)Vec3_Create);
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
    BoundingBox_Assign((BoundingBox *)((int)model + 140), (BoundingBox *)empty_track);
    Array_Destruct((int)&empty_track[21], (int)empty_track - 12, -12, (int)PointSlot_Destroy);
    empty_sphere.unknown_0 = 0;
    empty_sphere.unknown_4 = 0;
    empty_sphere.unknown_8 = 0;
    empty_sphere.unknown_c = 0;
    BoundingSphere_Copy((Sphere *)bounds, &empty_sphere);
    String_AssignText(&model->name, (char *)empty_name);
    model->rest_positions = NULL;
    AT(unsigned char, model, 337) = 0;
    model->scale_z = 0x10000;
    model->scale_y = 0x10000;
    model->scale_x = 0x10000;
    model->rotation_z = 0;
    model->rotation_y = 0;
    model->rotation_x = 0;
    model->position_z = 0;
    model->position_y = 0;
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

int SkeletalModel_AttachBone(SkeletalModel *model, BoneTreeNode *root, Bone *bone, int parent_id) {
  Visited visited;
  unsigned int index;

  index = 0;
  do {
    *(unsigned char *)((int)&visited + index) = 0;
    index++;
  } while (index < 256);
  return SkeletalModel_AttachBoneSearch(model, root, bone, parent_id, (unsigned char *)&visited);
}

// Walks the skeleton looking for the parent bone and hangs the new bone under it.
int SkeletalModel_AttachBoneSearch(SkeletalModel *model, BoneTreeNode *node, Bone *bone, int parent_id,
                                   unsigned char *visited) {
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
    if (visited[child->bone_tree_node->bone_id] == 0 &&
        SkeletalModel_AttachBone(model, child->bone_tree_node, bone, parent_id) != 0) {
      break;
    }
  }
  return 0;
}

void SkeletalModel_Clear(SkeletalModel *model) {
  EmptyList empty_list;
  int empty_track[26];

  model->base_mesh = NULL;
  model->animated_mesh = NULL;
  model->indices = NULL;
  model->node_id.node_id = 0;
  model->vertex_count = 0;
  model->node_id.node_id_2 = NULL;
  BoundingBox_Create((BoundingBox *)empty_track, NULL, NULL, NULL, NULL, NULL, NULL);
  BoundingBox_Assign((BoundingBox *)((int)model + 140), (BoundingBox *)empty_track);
  Array_Destruct((int)&empty_track[21], (int)empty_track - 12, -12, (int)PointSlot_Destroy);
  empty_list.unknown_0 = 0;
  empty_list.unknown_4 = 0;
  empty_list.unknown_8 = 0;
  empty_list.unknown_c = 0;
  BoundingSphere_Copy((Sphere *)&model->clear_list, &empty_list);
  String_AssignText(&model->name, (char *)empty_name);
  model->rest_positions = NULL;
  AT(unsigned char, model, 337) = 0;
  model->scale_z = 0x10000;
  model->scale_y = 0x10000;
  model->scale_x = 0x10000;
  model->rotation_z = 0;
  model->rotation_y = 0;
  model->rotation_x = 0;
  model->position_z = 0;
  model->position_y = 0;
  model->position_x = 0;
  model->full_body_track = -1;
  model->has_animated_mesh = 0;
  model->upper_body_track = -1;
  model->lower_body_track = -1;
  model->full_body_controller = NULL;
  model->upper_body_controller = NULL;
  model->lower_body_controller = NULL;
  model->unknown_1e8 = 0;
  Matrix_SetIdentity((Matrix *)((int)model + 4));
}

void SkeletalModel_LoadBones(SkeletalModel *model, char *data, PngImage *cursor) {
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
  model->bone_count = bone_count;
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
      ReadInt16((int)data, &bone->vertex_range, cursor);
      ReadInt16((int)data, (NodeId *)&bone->vertex_range.unknown_2, cursor);
      bone->unknown_84 = 0;
    } else {
      String_CreateFromTextRef((String *)&name, (ImageSource *)&name_text, NULL);
      bone = Bone_Create(NULL, bone_id, (String *)&name);
      old_name = name;
      FREE(old_name);
      ReadInt16((int)data, &bone->vertex_range, cursor);
      ReadInt16((int)data, (NodeId *)&bone->vertex_range.unknown_2, cursor);
      SkeletalModel_AttachBone(model, (BoneTreeNode *)*(int *)model->bones.items, bone, parent_id);
    }
    BoneList_Append((BoneList2 *)&model->bones, bone);
  }
}

int SkeletalModel_PlayAnimationById(SkeletalModel *model, int animation_id, int flags) {
  int track_count;
  int index;
  AnimationTrack *track;
  int body_part;
  Slot *slot;
  Slot *slot_playing;
  Slot *slot_time;
  Slot *slot_loops;
  Slot *slot_events;

  track_count = model->tracks.count;
  index = 0;
  while (index < track_count) {
    slot = (Slot *)(model->tracks.items + index * 4);
    if (slot->track->list.duration != animation_id) {
      index++;
      continue;
    }
  next_step:;
    slot_playing = (Slot *)(model->tracks.items + index * 4);
    slot_playing->track->unknown_14 = 1;
    slot_time = (Slot *)(model->tracks.items + index * 4);
    slot_time->track->list.frame = 0;
    slot_loops = (Slot *)(model->tracks.items + index * 4);
    slot_loops->track->list_2.frame = 0;
    slot_events = (Slot *)(model->tracks.items + index * 4);
    slot_events->track->list_2.duration = 0;
    body_part =
        AnimationManager_FindKindById(model->engine->animations, (AnyData *)animation_id, model->unused_id.node_id);
  next_step_2:;
    switch (body_part) {
    case 4:
      model->full_body_track = index;
      model->full_body_controller =
          AnimationManager_FindById(model->engine->animations, (AnyData *)animation_id, model->unused_id.node_id);
      return 1;
    case 1:
      model->lower_body_track = index;
      model->lower_body_controller =
          AnimationManager_FindById(model->engine->animations, (AnyData *)animation_id, model->unused_id.node_id);
      return 1;
    case 2:
      model->upper_body_track = index;
      model->upper_body_controller =
          AnimationManager_FindById(model->engine->animations, (AnyData *)animation_id, model->unused_id.node_id);
    default:
      return 1;
    }
  }
  if (!1) {
    goto next_step;
  }
  track = AnimationTrack_Create(NULL);
  Matrix_Assign(&track->transform, (Matrix *)((int)model + 4));
  track->animation_id = animation_id;
  String_Assign((BoundingBox *)&track->name, (int *)&model->name);
  track->transform.unknown_5c = (int)&model->position_x;
  track->transform.vector_2.x = (AnyData *)&model->rotation_x;
  track->transform.vector_2.y = (AnyData *)&model->scale_x;
  track->is_playing = 1;
  track->flags = flags;
  if (model->has_animated_mesh == 0) {
    SkeletalModel_CreateAnimatedMesh(model, &track->is_playing);
  }
  BoneList_CopyFrom((BoneList2 *)&track->transform.vector.z, (BoneListSource *)&model->bones);
  track->transform.vector.x = (AnyData *)model->vertex_bindings;
  track->mesh = model->animated_mesh;
  body_part =
      AnimationManager_FindKindById(model->engine->animations, (AnyData *)animation_id, model->unused_id.node_id);
  track->body_part = body_part;
  TrackList_Append((TrackList *)&model->tracks, track);
  index = model->tracks.count - 1;
  goto next_step_2;
}

// Restarts the track if the model already has it, otherwise makes a new one, then gives it its body part.
int SkeletalModel_PlayAnimationByName(SkeletalModel *model, String *name, int flags) {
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
  track_count = model->tracks.count;
  index = 0;
  while (index < track_count) {
    slot = (Slot *)(model->tracks.items + index * 4);
    if (String_Equals(&slot->track->unknown_28, (String *)&name_copy) == 0) {
      index++;
      continue;
    }
  next_step:;
    slot_playing = (Slot *)(model->tracks.items + index * 4);
    slot_playing->track->unknown_14 = 1;
    slot_time = (Slot *)(model->tracks.items + index * 4);
    slot_time->track->list.frame = 0;
    slot_loops = (Slot *)(model->tracks.items + index * 4);
    slot_loops->track->list_2.frame = 0;
    slot_events = (Slot *)(model->tracks.items + index * 4);
    slot_events->track->list_2.duration = 0;
    body_part =
        AnimationManager_FindKindByName(model->engine->animations, (String *)&name_copy, model->unused_id.node_id);
  next_step_2:;
    switch (body_part) {
    case 4:
      model->full_body_track = index;
      model->full_body_controller =
          AnimationManager_FindByName2(model->engine->animations, (String *)&name_copy, model->unused_id.node_id);
      old_name = name_copy;
      result = 1;
      FREE(old_name);
      return result;
    case 1:
      model->lower_body_track = index;
      model->lower_body_controller =
          AnimationManager_FindByName2(model->engine->animations, (String *)&name_copy, model->unused_id.node_id);
      old_name = name_copy;
      result = 1;
      FREE(old_name);
      return result;
    case 2:
      model->upper_body_track = index;
      model->upper_body_controller =
          AnimationManager_FindByName2(model->engine->animations, (String *)&name_copy, model->unused_id.node_id);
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
  track = AnimationTrack_Create(NULL);
  Matrix_Assign(&track->transform, (Matrix *)((int)model + 4));
  String_Assign((BoundingBox *)&track->name, &name_copy);
  track->transform.unknown_5c = (int)&model->position_x;
  track->transform.vector_2.x = (AnyData *)&model->rotation_x;
  track->transform.vector_2.y = (AnyData *)&model->scale_x;
  track->is_playing = 1;
  track->flags = flags;
  if (model->has_animated_mesh == 0) {
    SkeletalModel_CreateAnimatedMesh(model, &track->is_playing);
  }
  track->animation_id =
      ResourceManager_FindIdByName(model->engine->resources, (NameBuffer *)String_CStr((String *)&name_copy));
  BoneList_CopyFrom((BoneList2 *)&track->transform.vector.z, (BoneListSource *)&model->bones);
  track->transform.vector.x = (AnyData *)model->vertex_bindings;
  track->mesh = model->animated_mesh;
  body_part =
      AnimationManager_FindKindByName(model->engine->animations, (String *)&name_copy, model->unused_id.node_id);
  track->body_part = body_part;
  TrackList_Append((TrackList *)&model->tracks, track);
  index = model->tracks.count - 1;
  goto next_step_2;
}

void SkeletalModel_SetEngine(SkeletalModel *model, Engine *engine) { model->engine = engine; }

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
          Matrix_Assign(&slot->full_track->matrix, (Matrix *)(model + 4));
          slot_bones = (Slot3 *)(AT(int, model, 420) + track_index * 4);
          BoneList_CopyFrom((BoneList2 *)&slot_bones->full_track->matrix.vector.z, (BoneListSource *)(model + 464));
          slot_vertices = (Slot3 *)(AT(int, model, 420) + track_index * 4);
          slot_vertices->full_track->matrix.vector.x = (AnyData *)AT(int, model, 460);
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
          bone_slot = (BoneSlot *)(full_track->matrix.vector.w + i * 4);
          if (VCALL(bone_slot->node, 16)(bone_slot->node) == 3) {
            Matrix_Create((Matrix *)turn);
            Matrix_SetIdentity((Matrix *)turn);
            Matrix_SetRotation((Matrix *)turn, (CameraNode *)0x5a0000, NULL, NULL);
            turn_slot = (BoneSlot *)(full_track->matrix.vector.w + i * 4);
            Matrix_Assign((Matrix *)&turn_slot->node->one_child, (Matrix *)(turn_slot->node->unknown_84 + 4));
            turn_combine = (BoneSlot *)(full_track->matrix.vector.w + i * 4);
            Matrix_Multiply((Matrix *)&turn_combine->node->one_child, (Matrix *)turn);
            parent_slot = (BoneSlot *)(full_track->matrix.vector.w + i * 4);
            parent_combine = (BoneSlot *)(full_track->matrix.vector.w + i * 4);
            Matrix_Assign((Matrix *)(BoneNode_GetParent(parent_slot->node) + 4),
                          (Matrix *)&parent_combine->node->one_child);
            keep_slot = (BoneSlot *)(full_track->matrix.vector.w + i * 4);
            Matrix_Assign(&keep_slot->node->unknown_90->matrix, (Matrix *)&keep_slot->node->one_child);
            Matrix_Destroy((Matrix *)turn, 0);
          }
          kind_slot = (BoneSlot *)(full_track->matrix.vector.w + i * 4);
          if (VCALL(kind_slot->node, 16)(kind_slot->node) == 2) {
            rest_slot = (BoneSlot *)(full_track->matrix.vector.w + i * 4);
            Matrix_CreateCopy((Matrix *)turn, (MatrixData *)&rest_slot->node->one_child);
            base_slot = (BoneSlot *)(full_track->matrix.vector.w + i * 4);
            Matrix_CreateCopy((Matrix *)rest, (MatrixData *)(base_slot->node->unknown_84 + 4));
            pose_slot = (BoneSlot *)(full_track->matrix.vector.w + i * 4);
            Matrix_Assign((Matrix *)&pose_slot->node->one_child, (Matrix *)(pose_slot->node->unknown_84 + 4));
            store_slot = (BoneSlot *)(full_track->matrix.vector.w + i * 4);
            Matrix_Assign(&store_slot->node->unknown_90->matrix, (Matrix *)(store_slot->node->unknown_84 + 4));
            Matrix_Create((Matrix *)quarter_turn);
            Matrix_SetIdentity((Matrix *)quarter_turn);
            Matrix_SetRotation((Matrix *)quarter_turn, (CameraNode *)0x5a0000, NULL, NULL);
            merge_slot = (BoneSlot *)(full_track->matrix.vector.w + i * 4);
            Matrix_Assign((Matrix *)turn, (Matrix *)&merge_slot->node->one_child);
            spin_slot = (BoneSlot *)(full_track->matrix.vector.w + i * 4);
            Matrix_Multiply((Matrix *)&spin_slot->node->one_child, (Matrix *)quarter_turn);
            for (j = 0; (skin_slot = (BoneSlot *)(full_track->matrix.vector.w + i * 4))->node->unknown_88 > j; j++) {
              mesh_offset = 123 * j;
              for (k = 0; (mesh = (Mesh *)((int)(vertex_slot = (BoneSlot *)(full_track->matrix.vector.w + i * 4))
                                               ->node->unknown_90 +
                                           mesh_offset * 4))
                              ->vertex_count > k;
                   k++) {
                Vec3_Copy((Vec3 *)(mesh->vertex_data->unknown_0 + k * 12), (Vec3 *)(*mesh->base_vertex_data + k * 12));
                moved_slot = (BoneSlot *)(full_track->matrix.vector.w + i * 4);
                Matrix_TransformPoint(
                    (Vec3 *)(*(int *)*(int *)((int)moved_slot->node->unknown_90 + mesh_offset * 4 + 280) + k * 12),
                    (Matrix5 *)&moved_slot->node->one_child);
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

Matrix *SkeletalModel_Destroy(SkeletalModel *model, int free_memory) {
  MeshBuffers *base;
  int track_count;
  int i;
  int *methods;
  int destructor_offset;
  Matrix *result;
  Slot *slot;
  Track *track;
  Slot *clear_slot;

  model->methods = (int)SkeletalModel_methods;
  if (model->indices != NULL) {
    operator_delete_array((int)model->indices);
  }
  model->indices = NULL;
  base = model->base_mesh;
  if (base == model->animated_mesh) {
    if (base != NULL) {
      MeshBuffers_Destroy(base, 1);
    }
    model->base_mesh = NULL;
  } else {
    if (base != NULL) {
      MeshBuffers_Destroy(base, 1);
    }
    model->base_mesh = NULL;
    if (model->animated_mesh != NULL) {
      MeshBuffers_Destroy(model->animated_mesh, 1);
    }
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
      BoneList_Destroy(&track->bone_list, 0);
      Matrix_Destroy((Matrix *)((int)track + 48), 0);
      String_Destroy(&track->unknown_28, 0);
      operator_delete((int)track);
    }
    clear_slot = (Slot *)(model->tracks.items + i * 4);
    clear_slot->track = NULL;
  }
  model->tracks.count = 0;
  if (model->vertex_bindings != NULL) {
    operator_delete_array((int)model->vertex_bindings);
  }
  model->vertex_bindings = NULL;
  if (model->bones.count != 0) {
    if (*(int *)model->bones.items != 0) {
      methods = (int *)*(int *)*(int *)model->bones.items;
      destructor_offset = *methods;
      ((Function)(destructor_offset + (int)methods))(*(int *)model->bones.items, 1);
    }
    *(int *)model->bones.items = 0;
  }
  model->bones.count = 0;
  BoneList_Destroy((BoneList *)&model->bones, 0);
  model->tracks.methods = (int)TrackList_methods;
  if (model->tracks.items != 0) {
    FREE(model->tracks.items);
    model->tracks.items = 0;
  }
  Array_Destruct((int)model + 224, (int)&model->name, -12, (int)PointSlot_Destroy);
  result = BoneNode_Destroy((BoneNode *)model, 0);
  if (free_memory != 0) {
    return (Matrix *)operator_delete((int)model);
  }
  return result;
}

BoneAnimator *BoneAnimator_Create(BoneAnimator *animator, Engine *engine) {
  if (animator == NULL) {
    animator = (BoneAnimator *)operator_new(104);
    if (animator == NULL) {
      animator = NULL;
      return animator;
    }
  }
  Animator_Create((Animator *)animator);
  animator->methods = (int)BoneAnimator_methods;
  animator->engine = engine;
  animator->unknown_54 = -1;
  animator->unknown_58 = -1;
  String_AssignText((String *)((int)animator + 8), (char *)unnamed_bone_animation);
  animator->channel_flags = 0;
  animator->vector_channel = NULL;
  animator->byte_channel = NULL;
  animator->packed_channel = NULL;
  return animator;
}

BoneAnimator *BoneAnimator_CreateDefault(BoneAnimator *animator) {
  if (animator == NULL) {
    animator = (BoneAnimator *)operator_new(104);
    if (animator == NULL) {
      animator = NULL;
      return animator;
    }
  }
  Animator_Create((Animator *)animator);
  animator->methods = (int)BoneAnimator_methods;
  animator->unknown_54 = -1;
  animator->unknown_58 = -1;
  String_AssignText((String *)((int)animator + 8), (char *)unnamed_bone_animation);
  animator->channel_flags = 0;
  animator->vector_channel = NULL;
  animator->byte_channel = NULL;
  animator->packed_channel = NULL;
  return animator;
}

int BoneAnimator_LoadById(BoneAnimator *animator, AnyData *resource_id) {
  char message[256];
  char *data;

  SPRINTF(message, "\t>\tLoad animation %d...\n", resource_id);
  data = ResourceManager_LoadById(animator->engine->resources, resource_id, NULL);
  if (data != NULL) {
    BoneAnimator_Parse(animator, (NameBuffer *)unnamed_bone_animation, resource_id, data);
    ResourceManager_UnloadById(animator->engine->resources, resource_id);
    return 1;
  }
  return 0;
}

char *BoneAnimator_LoadByName(BoneAnimator *animator, NameBuffer *name) {
  char message[256];
  char *data;

  SPRINTF(message, "\t>\tLoad animation %s...\n", name);
  data = ResourceManager_Load(animator->engine->resources, name, NULL);
  if (data != NULL) {
    BoneAnimator_Parse(animator, name, (AnyData *)ResourceManager_FindIdByName(animator->engine->resources, name),
                       data);
    ResourceManager_Unload(animator->engine->resources, (char *)name);
    return (char *)1;
  }
  return data;
}

// Reads up to three kinds of key channels per bone, sharing one node per bone id.
int BoneAnimator_Parse(BoneAnimator *animator, NameBuffer *name, AnyData *resource_id, char *data) {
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
  BoneAnimator *byte_node;
  int node_count;
  int set_index;
  int i;
  int segment;
  int loop_value;
  Vec3 *loop_flags;
  NodeId *byte_keys;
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
  NodeId *packed_keys;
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
  NodeId *vector_keys;
  TrackEntries *vector_holder;
  unsigned int vector_needed;
  unsigned int vector_capacity;
  int vector_slot;
  int vector_key;

  offset = 0;
  node_count = 0;
  ReadBytes((int)data, (FileSignature *)&name_length, 1, (PngImage *)&offset);
  ReadCursor_ReadString((int)data, (char *)&text, name_length, (PngImage *)&offset);
  *(unsigned char *)((int)&text + name_length) = 0;
  ReadBytes((int)data, (FileSignature *)&format, 1, (PngImage *)&offset);
  ReadInt16((int)data, (NodeId *)&unused_value, (PngImage *)&offset);
  ReadBytes((int)data, (FileSignature *)&name_length, 1, (PngImage *)&offset);
  ReadCursor_ReadString((int)data, (char *)&text, name_length, (PngImage *)&offset);
  *(unsigned char *)((int)&text + name_length) = 0;
  ReadBytes((int)data, (FileSignature *)&version, 1, (PngImage *)&offset);
  ReadInt16((int)data, (NodeId *)&animator->channel_flags, (PngImage *)&offset);
  ReadInt16((int)data, (NodeId *)&unused_value2, (PngImage *)&offset);
  if ((*(unsigned short *)&animator->channel_flags & 1) != 0) {
    ReadInt16((int)data, (NodeId *)&channel_count, (PngImage *)&offset);
    channel_index.name = 0;
    while (channel_index.name < channel_count) {
      byte_node = BoneAnimator_Create(NULL, animator->engine);
      *(signed char *)&byte_node->format = format;
      String_AssignText((String *)((int)byte_node + 8), (char *)name);
      byte_node->group = animator->group;
      byte_node->channel_flags |= 1;
      ReadInt16((int)data, &byte_node->node_id, (PngImage *)&offset);
      node_ids[node_count] = byte_node->node_id.node_id;
      nodes[node_count] = (int)byte_node;
      node_count++;
      ReadBytes((int)data, (FileSignature *)&name_length, 1, (PngImage *)&offset);
      ReadCursor_ReadString((int)data, (char *)&text, name_length, (PngImage *)&offset);
      *(unsigned char *)((int)&text + name_length) = 0;
      ReadInt16((int)data, (NodeId *)&node_id, (PngImage *)&offset);
      fill_value = NULL;
      set_index = 0;
      byte_node->byte_channel = (TrackEntries *)Array_New(1, 60, 1, (int)ListOwner_Create, (int)fill_value);
      for (; set_index < node_id; set_index++) {
        byte_keys = ByteKeys_Create(NULL);
        byte_holder = byte_node->byte_channel;
        byte_needed = byte_holder->byte_slot + 1;
        if (*(unsigned int *)&byte_holder->byte_capacity < byte_needed) {
          byte_capacity = byte_holder->byte_capacity + byte_holder->unknown_38;
          byte_holder->byte_capacity = byte_capacity;
          if (byte_capacity < byte_needed) {
            byte_holder->byte_capacity = byte_needed;
          }
          byte_holder->node_id_3 = REALLOC(byte_holder->node_id_3, byte_holder->byte_capacity * 4);
        }
        byte_slot = byte_holder->byte_slot;
        byte_holder->byte_slot = byte_slot + 1;
        byte_holder->node_id_3[byte_slot] = byte_keys;
        ReadInt16((int)data, byte_keys, (PngImage *)&offset);
        ReadInt16((int)data, (NodeId *)&byte_keys->unknown_2, (PngImage *)&offset);
        byte_keys->node_id_2 = (NodeId *)operator_new_array(byte_keys->unknown_2 * 2);
        key = 0;
        byte_keys->unknown_8 = (Block96 *)operator_new_array(byte_keys->unknown_2 * 2);
        for (; byte_keys->unknown_2 > key; key++) {
          ReadInt16((int)data, (NodeId *)((int)byte_keys->node_id_2 + key * 2), (PngImage *)&offset);
          ReadBytes((int)data, (FileSignature *)first_byte, 1, (PngImage *)&offset);
          ReadBytes((int)data, (FileSignature *)&second_byte, 1, (PngImage *)&offset);
          second_copy = second_byte;
          *(signed char *)((int)byte_keys->unknown_8 + key * 2) = *(signed char *)&*first_byte;
          *(signed char *)((int)byte_keys->unknown_8 + key * 2 + 1) = second_copy;
        }
      }
      ReadBytes((int)data, (FileSignature *)&byte_node->byte_channel->node_id.unknown_c, 1, (PngImage *)&offset);
      for (i = 0; AT(unsigned char, byte_node->byte_channel, 24) > i; i++) {
        ReadBytes((int)data, (FileSignature *)first_byte, 1, (PngImage *)&offset);
        ReadBytes((int)data, (FileSignature *)&text_length, 1, (PngImage *)&offset);
        ReadCursor_ReadString((int)data, (char *)&text, text_length, (PngImage *)&offset);
        *(unsigned char *)((int)&text + text_length) = 0;
        ReadInt16((int)data, &byte_node->byte_channel->node_id, (PngImage *)&offset);
        byte_node->byte_channel->node_id.unknown_10 =
            (Block98 *)operator_new_array(byte_node->byte_channel->node_id.node_id * 4);
        byte_node->byte_channel->offset_2 = (Vec3 *)operator_new_array(byte_node->byte_channel->node_id.node_id * 2);
        segment = 0;
        byte_node->byte_channel->unknown_24 = (short *)operator_new_array(byte_node->byte_channel->node_id.node_id * 2);
        for (; byte_node->byte_channel->node_id.node_id > segment; segment++) {
          ReadInt16((int)data, (NodeId *)&segment_end, (PngImage *)&offset);
          ReadInt16((int)data, (NodeId *)&segment_start, (PngImage *)&offset);
          ReadBytes((int)data, (FileSignature *)&segment_loop, 1, (PngImage *)&offset);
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
      PointerList_Append(&animator->engine->animations->animations, (VertexAnimator *)byte_node);
      channel_index.name++;
    }
  }
  if ((*(unsigned short *)&animator->channel_flags & 2) != 0) {
    ReadInt16((int)data, (NodeId *)&channel_count, (PngImage *)&offset);
    channel_index.name = 0;
    text.byte_alpha = (int)&byte_alpha;
    text.byte_green = (int)&byte_green;
    while (channel_index.name < channel_count) {
      ReadInt16((int)data, (NodeId *)&node_id, (PngImage *)&offset);
      for (j = 0; j < node_count && node_ids[j] != node_id; j++) {
      }
      if (j != node_count) {
        packed_node = (BoneAnimator *)nodes[j];
      } else {
        packed_node = BoneAnimator_Create(NULL, animator->engine);
        node_ids[node_count] = node_id;
        nodes[node_count] = (int)packed_node;
        node_count++;
        PointerList_Append(&animator->engine->animations->animations, (VertexAnimator *)packed_node);
      }
      *(signed char *)&packed_node->format = format;
      String_AssignText((String *)((int)packed_node + 8), (char *)name);
      packed_node->group = animator->group;
      packed_node->node_id.node_id = node_id;
      packed_node->channel_flags |= 2;
      ReadBytes((int)data, (FileSignature *)&name_length, 1, (PngImage *)&offset);
      ReadCursor_ReadString((int)data, (char *)&text, name_length, (PngImage *)&offset);
      *(unsigned char *)((int)&text + name_length) = 0;
      ReadInt16((int)data, (NodeId *)first_byte, (PngImage *)&offset);
      fill_value = NULL;
      packed_set = 0;
      packed_node->packed_channel = (TrackEntries *)Array_New(1, 56, 1, (int)EntityList_Create, (int)fill_value);
      for (; packed_set < *(short *)first_byte; packed_set++) {
        packed_keys = PackedKeys_Create(NULL);
        packed_holder = packed_node->packed_channel;
        packed_needed = (int)packed_holder->node_id_3 + 1;
        if (*(unsigned int *)&packed_holder->byte_slot < packed_needed) {
          packed_capacity = packed_holder->byte_slot + packed_holder->byte_capacity;
          packed_holder->byte_slot = packed_capacity;
          if (packed_capacity < packed_needed) {
            packed_holder->byte_slot = packed_needed;
          }
          packed_holder->node_id_2 = REALLOC(packed_holder->node_id_2, packed_holder->byte_slot * 4);
        }
        packed_slot = packed_holder->node_id_3;
        packed_holder->node_id_3 = (NodeId **)((int)packed_slot + 1);
        packed_holder->node_id_2[(int)packed_slot] = packed_keys;
        ReadInt16((int)data, packed_keys, (PngImage *)&offset);
        ReadInt16((int)data, (NodeId *)&packed_keys->unknown_2, (PngImage *)&offset);
        packed_keys->node_id_2 = (NodeId *)operator_new_array(packed_keys->unknown_2 * 2);
        packed_key = 0;
        packed_keys->unknown_8 = (Block96 *)operator_new_array(packed_keys->unknown_2 * 4);
        while (packed_keys->unknown_2 > packed_key) {
          ReadInt16((int)data, (NodeId *)((int)packed_keys->node_id_2 + packed_key * 2), (PngImage *)&offset);
          ReadBytes((int)data, (FileSignature *)&text_length, 1, (PngImage *)&offset);
          ReadBytes((int)data, (FileSignature *)&byte_blue, 1, (PngImage *)&offset);
          ReadBytes((int)data, (FileSignature *)text.byte_green, 1, (PngImage *)&offset);
          ReadBytes((int)data, (FileSignature *)text.byte_alpha, 1, (PngImage *)&offset);
          top_byte = byte_alpha;
          *(int *)((int)packed_keys->unknown_8 + packed_key * 4) = top_byte;
          shifted_top = top_byte << 8;
          target0 = (OutValue *)((int)packed_keys->unknown_8 + packed_key * 4);
          target0->shifted_top = shifted_top;
          target1 = (OutValue *)((int)packed_keys->unknown_8 + packed_key * 4);
          merged_two = shifted_top | byte_green;
          target1->shifted_top = merged_two;
          shifted_two = merged_two << 8;
          target2 = (OutValue *)((int)packed_keys->unknown_8 + packed_key * 4);
          target2->shifted_top = shifted_two;
          target3 = (OutValue *)((int)packed_keys->unknown_8 + packed_key * 4);
          merged_three = shifted_two | byte_blue;
          target3->shifted_top = merged_three;
          shifted_three = merged_three << 8;
          target4 = (OutValue *)((int)packed_keys->unknown_8 + packed_key * 4);
          target4->shifted_top = shifted_three;
          target5 = (OutValue *)((int)packed_keys->unknown_8 + packed_key * 4);
          packed_key++;
          target5->shifted_top = shifted_three | text_length;
        }
      }
      ReadBytes((int)data, (FileSignature *)&packed_node->packed_channel->node_id.unknown_8, 1, (PngImage *)&offset);
      for (k = 0; AT(unsigned char, packed_node->packed_channel, 20) > k; k++) {
        ReadBytes((int)data, (FileSignature *)&text_length, 1, (PngImage *)&offset);
        ReadBytes((int)data, (FileSignature *)&segment_start, 1, (PngImage *)&offset);
        ReadCursor_ReadString((int)data, (char *)&text, *(unsigned char *)&segment_start, (PngImage *)&offset);
        *(unsigned char *)((int)&text + *(unsigned char *)&segment_start) = 0;
        ReadInt16((int)data, &packed_node->packed_channel->node_id, (PngImage *)&offset);
        packed_node->packed_channel->node_id.unknown_c =
            (Block97 *)operator_new_array(packed_node->packed_channel->node_id.node_id * 4);
        packed_node->packed_channel->node_id.unknown_10 =
            (Block98 *)operator_new_array(packed_node->packed_channel->node_id.node_id * 2);
        packed_segment = 0;
        packed_node->packed_channel->offset_2 =
            (Vec3 *)operator_new_array(packed_node->packed_channel->node_id.node_id * 2);
        for (; packed_node->packed_channel->node_id.node_id > packed_segment; packed_segment++) {
          ReadInt16((int)data, (NodeId *)&segment_loop, (PngImage *)&offset);
          ReadInt16((int)data, (NodeId *)&segment_end, (PngImage *)&offset);
          ReadBytes((int)data, (FileSignature *)&fill_value, 1, (PngImage *)&offset);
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
  if ((*(unsigned short *)&animator->channel_flags & 4) != 0) {
    ReadInt16((int)data, (NodeId *)&channel_count, (PngImage *)&offset);
    for (m = 0; m < channel_count; m++) {
      ReadInt16((int)data, (NodeId *)&channel_index, (PngImage *)&offset);
      for (n = 0; n < node_count && node_ids[n] != *(short *)&channel_index; n++) {
      }
      if (n != node_count) {
        vector_node = (BoneAnimator *)nodes[n];
      } else {
        vector_node = BoneAnimator_Create(NULL, animator->engine);
        node_ids[node_count] = *(short *)&channel_index;
        nodes[node_count] = (int)vector_node;
        node_count++;
        PointerList_Append(&animator->engine->animations->animations, (VertexAnimator *)vector_node);
      }
      *(signed char *)&vector_node->format = format;
      String_AssignText((String *)((int)vector_node + 8), (char *)name);
      vector_node->group = animator->group;
      vector_node->node_id.node_id = *(short *)&channel_index;
      vector_node->channel_flags |= 4;
      ReadBytes((int)data, (FileSignature *)&name_length, 1, (PngImage *)&offset);
      ReadCursor_ReadString((int)data, (char *)&text, name_length, (PngImage *)&offset);
      *(unsigned char *)((int)&text + name_length) = 0;
      ReadInt16((int)data, (NodeId *)&node_id, (PngImage *)&offset);
      fill_value = NULL;
      vector_set = 0;
      vector_node->vector_channel = (TrackEntries *)Array_New(1, 60, 1, (int)BoneTrack_Create, (int)fill_value);
      for (; vector_set < node_id; vector_set++) {
        vector_keys = VectorKeys_Create(NULL);
        vector_holder = vector_node->vector_channel;
        vector_needed = vector_holder->byte_slot + 1;
        if (*(unsigned int *)&vector_holder->byte_capacity < vector_needed) {
          vector_capacity = vector_holder->byte_capacity + vector_holder->unknown_38;
          vector_holder->byte_capacity = vector_capacity;
          if (vector_capacity < vector_needed) {
            vector_holder->byte_capacity = vector_needed;
          }
          vector_holder->node_id_3 = REALLOC(vector_holder->node_id_3, vector_holder->byte_capacity * 4);
        }
        vector_slot = vector_holder->byte_slot;
        vector_holder->byte_slot = vector_slot + 1;
        vector_holder->node_id_3[vector_slot] = vector_keys;
        ReadInt16((int)data, vector_keys, (PngImage *)&offset);
        ReadInt16((int)data, (NodeId *)&vector_keys->unknown_2, (PngImage *)&offset);
        vector_keys->node_id_2 = (NodeId *)operator_new_array(vector_keys->unknown_2 * 2);
        vector_keys->unknown_8 = (Block96 *)operator_new_array(vector_keys->unknown_2 * 4);
        vector_keys->unknown_c = (Block97 *)operator_new_array(vector_keys->unknown_2 * 4);
        vector_key = 0;
        vector_keys->unknown_10 = (Block98 *)operator_new_array(vector_keys->unknown_2 * 4);
        for (; vector_keys->unknown_2 > vector_key; vector_key++) {
          ReadInt16((int)data, (NodeId *)((int)vector_keys->node_id_2 + vector_key * 2), (PngImage *)&offset);
          ReadInt32((int)data, (OutValue *)((int)vector_keys->unknown_8 + vector_key * 4), (PngImage *)&offset);
          ReadInt32((int)data, (OutValue *)((int)vector_keys->unknown_c + vector_key * 4), (PngImage *)&offset);
          ReadInt32((int)data, (OutValue *)((int)vector_keys->unknown_10 + vector_key * 4), (PngImage *)&offset);
        }
      }
      ReadBytes((int)data, (FileSignature *)&vector_node->vector_channel->node_id.unknown_c, 1, (PngImage *)&offset);
      for (p = 0; AT(unsigned char, vector_node->vector_channel, 24) > p; p++) {
        ReadBytes((int)data, (FileSignature *)first_byte, 1, (PngImage *)&offset);
        ReadBytes((int)data, (FileSignature *)&text_length, 1, (PngImage *)&offset);
        ReadCursor_ReadString((int)data, (char *)&text, text_length, (PngImage *)&offset);
        *(unsigned char *)((int)&text + text_length) = 0;
        ReadInt16((int)data, &vector_node->vector_channel->node_id, (PngImage *)&offset);
        vector_node->vector_channel->node_id.unknown_10 =
            (Block98 *)operator_new_array(vector_node->vector_channel->node_id.node_id * 4);
        vector_node->vector_channel->offset_2 =
            (Vec3 *)operator_new_array(vector_node->vector_channel->node_id.node_id * 2);
        vector_segment = 0;
        vector_node->vector_channel->unknown_24 =
            (short *)operator_new_array(vector_node->vector_channel->node_id.node_id * 2);
        for (; vector_node->vector_channel->node_id.node_id > vector_segment; vector_segment++) {
          ReadInt16((int)data, (NodeId *)&segment_end, (PngImage *)&offset);
          ReadInt16((int)data, (NodeId *)&segment_start, (PngImage *)&offset);
          ReadBytes((int)data, (FileSignature *)&segment_loop, 1, (PngImage *)&offset);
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

int BoneAnimator_Destroy(BoneAnimator *animator, int free_memory) {
  int result;

  animator->methods = (int)BoneAnimator_methods;
  if (animator->byte_channel != NULL) {
    Array_Delete((int)animator->byte_channel, 60, (int)ByteChannel_Destroy, 0);
  }
  animator->byte_channel = NULL;
  if (animator->packed_channel != NULL) {
    Array_Delete((int)animator->packed_channel, 56, (int)PackedChannel_Destroy, 0);
  }
  animator->packed_channel = NULL;
  if (animator->vector_channel != NULL) {
    Array_Delete((int)animator->vector_channel, 60, (int)VectorChannel_Destroy, 0);
  }
  animator->vector_channel = NULL;
  result = Animator_Destroy((Animator *)animator, 0);
  if (free_memory != 0) {
    return operator_delete((int)animator);
  }
  return result;
}

// Advances a skeleton animation one frame and moves the mesh's points to match.
int BoneAnimation_Apply(BoneAnimationData *animation, Mesh *mesh, AnimationState *state) {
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
    state->time = animation->unknown_5a;
  }
  is_finished = &state->is_finished;
  *is_finished = 0;
  if (state->time >= animation->unknown_5a) {
    state->is_finished = 1;
    if (state->is_looping != 0) {
      state->time = 0;
    }
  }
  BoneAnimation_FireFrameEvents(animation, state, 0);
  state->unknown_4 = animation->unknown_5a;
  if (state->unknown_24 != 0) {
    root_matrix = (Matrix *)((int)animation + 128);
    MEMSET(root_matrix, 0, 64);
    animation->unknown_bc = 0x10000;
    animation->unknown_a8 = 0x10000;
    animation->unknown_94 = 0x10000;
    root_matrix->scale_x = 0x10000;
    for (i = 0; animation->unknown_64 > i; i++) {
      track = (BoneTrack *)((int)animation->unknown_68 + i * 40);
      frame = state->time;
      point.x = 1;
      BoneTrack_GetMatrix(track, root_matrix, frame, animation->unknown_5a);
      bone = (BoneSlot *)(state->matrix.vector.w + track->unknown_2 * 4);
      if (bone->node->unknown_84 == 0) {
        bone_matrix = (Matrix *)&bone->node->one_child;
        Matrix_Assign(bone_matrix, &state->matrix);
        if (animation->unknown_60 != 0) {
        combine_with_parent:;
          Matrix_Multiply(bone_matrix, root_matrix);
        }
      } else {
        bone_matrix = (Matrix *)&bone->node->one_child;
        Matrix_Assign(bone_matrix, (Matrix *)(bone->node->unknown_84 + 4));
        goto combine_with_parent;
      }
    }
    for (j = 0; *(unsigned int *)&mesh->vertex_count > j; j++) {
      weights = (Weights *)state->matrix.vector.x;
      vertex = &(*state->target)[j];
      point.x = vertex->x;
      point.y = vertex->y;
      point.z = vertex->z;
      bone_slot = (BoneSlot *)(state->matrix.vector.w + weights[j].unknown_4 * 4);
      Matrix_TransformPoint(&point, (Matrix5 *)&bone_slot->node->one_child);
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

int BoneAnimation_FireFrameEvents(BoneAnimationData *animation, AnimationState *state, int unused) {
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

  event_count = animation->event_count;
  for (i = 0; i < event_count; i++) {
    event_slot = (EventSlot *)&animation->event[i];
    event = event_slot->event;
    if (event != NULL && event->unknown_14 == state->time) {
      for (j = 0; animation->unknown_48 > j; j++) {
        handler_slot = (HandlerSlot *)&animation->handler_name[j];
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
            handler = &animation->unknown_1c[j];
            context = &animation->unknown_30[j];
            ((Function)*handler)(*context, event);
            break;
          }
        }
      }
    }
  }
  return 1;
}

int BoneAnimation_Load(BoneAnimation *animation, int *path) {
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
  if (String_Allocate((String *)&load_state, length) != NULL) {
    *load_state.failed_name = length;
    path_data = *path;
    String_CopyChars((String *)&load_state, (char *)(path_data + 8));
  }
  AT(int, message, 256) = 0;
  position = 0;
  SPRINTF(message, "\t>\tLoad animation %s...\n", String_GetText((String *)&load_state));
  Log_Print(animation->engine->log, message, 0);
  file = ResourceManager_Load(animation->engine->resources, (NameBuffer *)String_GetText((String *)&load_state), NULL);
  if (file == NULL) {
    Log_Print(animation->engine->log, "\t> ERROR: Failed to open file!\n", 0);
    failed_name = load_state.failed_name;
    is_loaded = 0;
    FREE(failed_name);
  } else {
    clip = BoneClip_Create(NULL);
    clip->unknown_e = AT(short, animation, 112);
    ReadBytes((int)file, (FileSignature *)&name_length, 1, (PngImage *)&position);
    ReadCursor_ReadString((int)file, message, name_length, (PngImage *)&position);
    String_AssignText((String *)&clip->name, message);
    ReadInt32((int)file, (OutValue *)&track_count, (PngImage *)&position);
    clip->frames_per_second = (signed char)track_count;
    ReadUint16((int)file, (OutValue *)&clip->frame_count, (Position4 *)&position);
    frames_per_second = *(signed char *)&clip->frames_per_second;
    clip->duration = (int)((float)(clip->frame_count / frames_per_second) * 1000.0f);
    frame_time = (int)(1000.0f / (float)frames_per_second);
    ReadInt32((int)file, (OutValue *)value, (PngImage *)&position);
    track_count = *(signed char *)value;
    load_state.bone_track_list = (BoneTrackList *)&clip->tracks;
    load_state.bone_marker_list = (BoneMarkerList *)&clip->markers;
    for (i = 0; i < track_count; i++) {
      track = (BoneTrack2 *)operator_new(64);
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
      String_AssignText((String *)&track->name, "AnimTrack");
      track->unknown_2 = 0;
      ReadInt32((int)file, (OutValue *)((int)animation->bone_matrix.vector.x->unknown_68 + 256), (PngImage *)&position);
      ReadUint16((int)file, (OutValue *)value, (Position4 *)&position);
      load_state.unknown_8 = (int)&track->rotation_keys;
      for (j = 0; j < *(unsigned short *)value; j++) {
        rotation_key = BoneKey_Create(NULL);
        String_AssignText((String *)rotation_key, "rotationFrame");
        ReadUint16((int)file, (OutValue *)&rotation_key->frame, (Position4 *)&position);
        if (rotation_key->frame == 0) {
          rotation_time = 0;
        } else {
          rotation_time = rotation_key->frame * frame_time;
        }
        rotation_key->time = rotation_time;
        if (AT(int, message, 256) != 0) {
          ReadInt16((int)file, (NodeId *)&rotation_x, (PngImage *)&position);
          ReadInt16((int)file, (NodeId *)&rotation_y, (PngImage *)&position);
          ReadInt16((int)file, (NodeId *)&rotation_z, (PngImage *)&position);
          ReadInt16((int)file, (NodeId *)&rotation_w, (PngImage *)&position);
          rotation_key->x_field = rotation_x * 2;
          rotation_key->target.shifted_top = rotation_y * 2;
          rotation_key->target.unknown_4 = rotation_z * 2;
          rotation_key->target.unknown_8 = rotation_w * 2;
        } else {
          ReadInt32((int)file, (OutValue *)&rotation_key->x_field, (PngImage *)&position);
          ReadInt32((int)file, &rotation_key->target, (PngImage *)&position);
          ReadInt32((int)file, (OutValue *)&rotation_key->target.unknown_4, (PngImage *)&position);
          ReadInt32((int)file, (OutValue *)&rotation_key->target.unknown_8, (PngImage *)&position);
        }
        BoneKeyList_Append((List *)load_state.unknown_8, rotation_key);
      }
      ReadUint16((int)file, (OutValue *)value, (Position4 *)&position);
      load_state.unknown_4 = (int)&track->translation_keys;
      for (k = 0; k < *(unsigned short *)value; k++) {
        translation_key = BoneKey_Create(NULL);
        String_AssignText((String *)translation_key, "TranslationFrame");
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
        ReadInt32((int)file, (OutValue *)&translation_key->target.unknown_c, (PngImage *)&position);
        ReadInt32((int)file, (OutValue *)((int)translation_key + 32), (PngImage *)&position);
        ReadInt32((int)file, (OutValue *)((int)translation_key + 36), (PngImage *)&position);
        BoneKeyList_Append((List *)load_state.unknown_4, translation_key);
      }
      tracks = load_state.bone_track_list;
      needed_tracks = tracks->track_index + 1;
      if (*(unsigned int *)&tracks->new_track_capacity < needed_tracks) {
        new_track_capacity = tracks->new_track_capacity + tracks->unknown_10;
        tracks->new_track_capacity = new_track_capacity;
        if (new_track_capacity < needed_tracks) {
          tracks->new_track_capacity = needed_tracks;
        }
        tracks->bone_track = REALLOC(tracks->bone_track, tracks->new_track_capacity * 4);
      }
      track_index = tracks->track_index;
      tracks->track_index = track_index + 1;
      tracks->bone_track[track_index] = track;
      ReadUint16((int)file, (OutValue *)value, (Position4 *)&position);
      marker_number = 0;
      while (marker_number < *(unsigned short *)value) {
        marker = (OutValue *)operator_new(12);
        if (marker != NULL) {
          *(short *)&*marker = 0;
          marker->unknown_4 = 0;
          marker->unknown_8 = 0;
        }
        ReadUint16((int)file, marker, (Position4 *)&position);
        if (*(unsigned short *)&*marker != 0) {
          marker->unknown_4 = *(unsigned short *)&*marker * frame_time;
        } else {
          marker->unknown_4 = 0;
        }
        ReadInt32((int)file, (OutValue *)&marker->unknown_8, (PngImage *)&position);
        markers = load_state.bone_marker_list;
        needed_markers = markers->marker_index + 1;
        if (*(unsigned int *)&markers->new_marker_capacity < needed_markers) {
          new_marker_capacity = markers->new_marker_capacity + markers->unknown_10;
          markers->new_marker_capacity = new_marker_capacity;
          if (new_marker_capacity < needed_markers) {
            markers->new_marker_capacity = needed_markers;
          }
          markers->target = REALLOC(markers->target, markers->new_marker_capacity * 4);
        }
        marker_index = markers->marker_index;
        marker_number++;
        markers->marker_index = marker_index + 1;
        markers->target[marker_index] = marker;
      }
    }
    needed_clips = animation->bone_matrix.vector.w + 1;
    if (*(unsigned int *)&animation->bone_matrix.new_clip_capacity < needed_clips) {
      new_clip_capacity = (int)animation->bone_matrix.new_clip_capacity + animation->bone_matrix.unknown_54;
      animation->bone_matrix.new_clip_capacity = (unsigned int *)new_clip_capacity;
      if (new_clip_capacity < needed_clips) {
        animation->bone_matrix.new_clip_capacity = (unsigned int *)needed_clips;
      }
      animation->bone_matrix.vector.z =
          (int)REALLOC(animation->bone_matrix.vector.z, (int)animation->bone_matrix.new_clip_capacity * 4);
    }
    clip_index = animation->bone_matrix.vector.w;
    animation->bone_matrix.vector.w = clip_index + 1;
    *(int *)(animation->bone_matrix.vector.z + clip_index * 4) = (int)clip;
    ResourceManager_Unload(animation->engine->resources, (char *)String_GetText((String *)&load_state));
    name_text = load_state.failed_name;
    is_loaded = 1;
    FREE(name_text);
  }
  return is_loaded;
}

void BoneAnimation_Update(BoneAnimation *animation, int elapsed) {
  int old_time;
  int running;
  int time;
  Slot16 *slot;
  Clip *clip;
  unsigned int i;
  Bone *bone;

  old_time = animation->time;
  running = 1 - animation->is_paused;
  if (1 < *(unsigned int *)&animation->is_paused) {
    running = 0;
  }
  time = elapsed * running + old_time;
  animation->time = time;
  animation->is_finished = 0;
  slot = (Slot16 *)(animation->bone_matrix.vector.z + animation->clip_index * 4);
  clip = slot->clip;
  if (time >= clip->unknown_4) {
    animation->is_finished = 1;
    if (animation->is_looping != 0) {
      animation->time = 0;
      clip->unknown_18 = 0;
    }
  } else if (time < 0) {
    animation->is_finished = 1;
    if (animation->is_looping != 0) {
      animation->time = clip->unknown_4;
      clip->unknown_18 = clip->unknown_38;
    }
  }
  for (i = 0; clip->unknown_24 > i; i++) {
    bone = (Bone *)((int)clip->unknown_20 + i * 4);
    animation->is_finished = BoneTrack_Step((BoneTrack3 *)bone->methods, &animation->bone_matrix, 1);
    Matrix_Assign((Matrix *)&animation->bone_matrix.vector.x[1], &animation->bone_matrix);
  }
}

int *BoneAnimation_Destroy(BoneAnimation *animation, int free_memory) {
  unsigned int i;
  Entry *entry;
  int *methods;
  int destroy_offset;

  animation->methods = (int *)BoneAnimation_methods;
  for (i = 0; *(unsigned int *)&animation->bone_matrix.vector.w > i; i++) {
    entry = (Entry *)(animation->bone_matrix.vector.z + i * 4);
    if (entry->message != NULL) {
      methods = (int *)entry->message->unknown_0;
      destroy_offset = *methods;
      ((Function)(destroy_offset + (int)methods))(entry->message, 1);
    }
  }
  animation->bone_matrix.vector.w = 0;
  animation->bone_matrix.vector.y = (AnyData *)List13_methods;
  if (animation->bone_matrix.vector.z != 0) {
    FREE(animation->bone_matrix.vector.z);
    animation->bone_matrix.vector.z = 0;
  }
  Matrix_Destroy(&animation->bone_matrix, 0);
  animation->methods = (int *)table_7;
  if (free_memory != 0) {
    return (int *)operator_delete((int)animation);
  }
  return (int *)table_7;
}

BoneTrack *BoneTrack_Create(BoneTrack *track) {
  if (track == NULL) {
    track = (BoneTrack *)operator_new(60);
    if (track == NULL) {
      track = NULL;
      return track;
    }
  }
  track->unknown_4 = 0;
  track->name_methods = (int)VectorChannel_array_methods;
  track->unknown_38 = 16;
  track->unknown_34 = 0;
  track->unknown_2c = (int)MALLOC(0);
  track->unknown_30 = 0;
  track->rotation_keys = NULL;
  track->position_key_count = 0;
  track->position_keys = NULL;
  *(short *)&track->rotation_key_count = 0;
  track->key_index = 0;
  track->unknown_20 = 0;
  track->unknown_24 = 0;
  return track;
}

int BoneTrack_GetMatrix(BoneTrack *track, Matrix *matrix, unsigned int frame, int unused) {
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

  position_count = track->position_key_count;
  if (track->rotation_key_count != 0) {
    last_key = track->rotation_key_count - 1;
    for (i = 0; i < last_key; i++) {
      key = (Key *)((int)track->rotation_keys + i * 8);
      key_time = key->key_time;
      if (key_time >= frame || key->unknown_8 > frame) {
        break;
      }
    }
    track->key_index = i;
    value.x = 360 * *(short *)((int)track->rotation_keys + track->key_index * 8 + 2);
    value.y = 360 * *(short *)((int)track->rotation_keys + track->key_index * 8 + 4);
    key_index = track->key_index;
    value.z = 360 * *(short *)((int)track->rotation_keys + key_index * 8 + 6);
    Matrix_SetRotationFromAngles(matrix, &value, key_index, last_key);
  }
  if (position_count != 0) {
    for (j = 0; j < (unsigned int)(position_count - 1); j++) {
      position_key = (PositionKey *)((int)track->position_keys + j * 16);
      position_time = position_key->position_time;
      if (position_time >= frame || position_key->unknown_10 > frame) {
        break;
      }
    }
    track->unknown_20 = j;
    value.x = *(int *)((int)track->position_keys + track->unknown_20 * 16 + 4);
    value.y = *(int *)((int)track->position_keys + track->unknown_20 * 16 + 8);
    key_data = (KeyData *)&track->position_keys;
    value.z = key_data->unknown_0[key_data->unknown_c].unknown_c;
    Matrix_SetTranslationFromVector(matrix, &value);
  }
  return 1;
}

// Sets a bone's matrix from its next rotation and position keys.
int BoneTrack_Step(BoneTrack3 *track, Matrix *transform, int unused_value) {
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

  rotation_index = track->rotation_index;
  rotation_count = track->rotation_count;
  position_count = track->position_count;
  if (rotation_count != 0) {
    if (rotation_index != rotation_count) {
      rotation_key = (RotationKey *)&track->rotation_keys[rotation_index];
    } else {
      rotation_keys = track->rotation_keys;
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
    transform->scale_x = 0x10000 - (products.x + zz);
    zw = (two_z * cosine >> 10) * 64;
    transform->m = products.z - zw;
    transform->m_2 = products.y + yw;
    transform->unknown_c = 0;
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
    transform->unknown_2c = 0;
    transform->x = 0;
    transform->m_5 = 0;
    transform->unknown_3c = 0x10000;
    transform->z = 0;
  }
  next_rotation = rotation_index + 1;
  has_wrapped = 0;
  if (next_rotation > rotation_count) {
    next_rotation = 0;
    has_wrapped = 1;
  }
  track->rotation_index = next_rotation;
  position_index = track->position_index;
  if (position_count != 0) {
    if (position_index == position_count) {
      last_position = position_count - 1;
      last_key_x = (LastKeyX *)&track->position_keys[last_position];
      products.x = last_key_x->position_keys->unknown_1c;
      last_key_y = (LastKeyX *)&track->position_keys[last_position];
      products.y = last_key_y->position_keys->unknown_20;
      chosen_key = (LastKeyX *)&track->position_keys[last_position];
    } else {
      key_x = (LastKeyX *)&track->position_keys[position_index];
      products.x = key_x->position_keys->unknown_1c;
      key_y = (LastKeyX *)&track->position_keys[position_index];
      products.y = key_y->position_keys->unknown_20;
      chosen_key = (LastKeyX *)&track->position_keys[position_index];
    }
    products.z = chosen_key->position_keys->unknown_24;
    Matrix_SetTranslationFromVector(transform, &products);
  }
  next_position = position_index + 1;
  if (next_position > position_count) {
    next_position = 0;
  }
  track->position_index = next_position;
  return has_wrapped;
}

Bone *Bone_Create(Bone *bone, int bone_id, String *name) {
  int name_copy;
  int old_text;

  String_CopyConstruct((String *)&name_copy, name);
  if (bone == NULL) {
    bone = (Bone *)operator_new(204);
  }
  if (bone != NULL) {
    BoneNode_Create((BoneNode *)bone, bone_id, (String *)&name_copy);
    bone->methods = (int)Bone_methods;
    Matrix_Create((Matrix *)((int)bone + 136));
    old_text = name_copy;
    FREE(old_text);
  }
  return bone;
}

Matrix *Bone_Destroy(Bone *bone, int free_memory) {
  Matrix *result;

  bone->methods = (int)Bone_methods;
  Matrix_Destroy((Matrix *)((int)bone + 136), 0);
  result = BoneNode_Destroy((BoneNode *)bone, 0);
  if (free_memory != 0) {
    return (Matrix *)operator_delete((int)bone);
  }
  return result;
}

BoneClip *BoneClip_Create(BoneClip *clip) {
  if (clip == NULL) {
    clip = (BoneClip *)operator_new(68);
    if (clip == NULL) {
      clip = NULL;
      return clip;
    }
  }
  clip->methods = (int *)Clip_methods;
  clip->name = 0;
  clip->duration = 0;
  clip->unknown_c = 0;
  clip->methods = (int *)BoneClip_methods;
  clip->unknown_10 = 0;
  clip->unknown_18 = 0;
  clip->tracks = (int)List11_methods;
  clip->unknown_28 = 0;
  clip->unknown_2c = 16;
  clip->track = MALLOC(0);
  clip->unknown_24 = 0;
  clip->markers = (int)Buffer_methods;
  clip->unknown_3c = 0;
  clip->unknown_40 = 16;
  clip->unknown_34 = MALLOC(0);
  clip->unknown_38 = 0;
  return clip;
}

int BoneClip_Destroy(BoneClip *clip, int free_memory) {
  unsigned int i;
  unsigned int m;
  int result;
  int *marker;
  TrackSlot *track_slot;
  Track *track;
  unsigned int j;
  unsigned int k;
  TranslationSlot *translation_slot;
  RotationSlot *rotation_slot;

  clip->methods = (int *)BoneClip_methods;
  for (i = 0; *(unsigned int *)&clip->unknown_24 > i; i++) {
    track_slot = (TrackSlot *)&clip->track[i];
    track = track_slot->track;
    if (track != NULL) {
      for (j = 0; *(unsigned int *)&track->unknown_10 > j; j++) {
        rotation_slot = (RotationSlot *)(track->list.duration + j * 4);
        if (rotation_slot->unknown_0 != NULL) {
          String_DestroyAndFree(rotation_slot->unknown_0, 1);
        }
      }
      track->unknown_10 = 0;
      for (k = 0; *(unsigned int *)&track->unknown_24 > k; k++) {
        translation_slot = (TranslationSlot *)(track->list_2.duration + k * 4);
        if (translation_slot->unknown_0 != NULL) {
          String_DestroyAndFree(translation_slot->unknown_0, 1);
        }
      }
      track->unknown_24 = 0;
      String_AssignText(&track->unknown_34, (char *)text_used_d);
      String_Destroy(&track->unknown_34, 0);
      BoneKeyList_Destroy(&track->list_2, 0);
      BoneKeyList_Destroy(&track->list, 0);
      operator_delete((int)track);
    }
  }
  for (m = 0; *(unsigned int *)&clip->unknown_38 > m; m++) {
    marker = &clip->unknown_34[m];
    if (*marker != 0) {
      operator_delete(*marker);
    }
  }
  clip->unknown_24 = 0;
  clip->unknown_38 = 0;
  clip->markers = (int)Buffer_methods;
  if (clip->unknown_34 != NULL) {
    FREE(clip->unknown_34);
    clip->unknown_34 = NULL;
  }
  clip->tracks = (int)List11_methods;
  if (clip->track != NULL) {
    FREE(clip->track);
    clip->track = NULL;
  }
  result = BoneClipBase_Destroy((Clip *)clip, 0);
  if (free_memory != 0) {
    return operator_delete((int)clip);
  }
  return result;
}

NodeId *ByteKeys_Create(NodeId *keys) {
  if (keys == NULL) {
    keys = (NodeId *)operator_new(12);
    if (keys == NULL) {
      return keys;
    }
  }
  keys->node_id_2 = NULL;
  keys->unknown_8 = NULL;
  return keys;
}

ByteKeys *ByteKeys_Destroy(ByteKeys *keys, int free_self) {
  ByteKeys *result;

  if (keys->unknown_4 != 0) {
    operator_delete_array(keys->unknown_4);
  }
  keys->unknown_4 = 0;
  result = keys->byte_keys;
  if (result != NULL) {
    result = (ByteKeys *)operator_delete_array((int)result);
  }
  if (free_self != 0) {
    result = keys;
  }
  keys->byte_keys = NULL;
  if (free_self != 0) {
    return (ByteKeys *)operator_delete((int)result);
  }
  return result;
}

NodeId *PackedKeys_Create(NodeId *keys) {
  if (keys == NULL) {
    keys = (NodeId *)operator_new(12);
    if (keys == NULL) {
      return keys;
    }
  }
  keys->node_id_2 = NULL;
  keys->unknown_8 = NULL;
  return keys;
}

PackedKeys *PackedKeys_Destroy(PackedKeys *keys, int free_self) {
  PackedKeys *result;

  if (keys->unknown_4 != 0) {
    operator_delete_array(keys->unknown_4);
  }
  keys->unknown_4 = 0;
  result = keys->packed_keys;
  if (result != NULL) {
    result = (PackedKeys *)operator_delete_array((int)result);
  }
  if (free_self != 0) {
    result = keys;
  }
  keys->packed_keys = NULL;
  if (free_self != 0) {
    return (PackedKeys *)operator_delete((int)result);
  }
  return result;
}

NodeId *VectorKeys_Create(NodeId *keys) {
  if (keys == NULL) {
    keys = (NodeId *)operator_new(20);
    if (keys == NULL) {
      return keys;
    }
  }
  keys->node_id_2 = NULL;
  keys->unknown_8 = NULL;
  keys->unknown_c = NULL;
  keys->unknown_10 = NULL;
  return keys;
}

VectorKeys *VectorKeys_Destroy(VectorKeys *keys, int free_self) {
  VectorKeys *result;

  if (keys->unknown_4 != 0) {
    operator_delete_array(keys->unknown_4);
  }
  keys->unknown_4 = 0;
  if (keys->unknown_8 != 0) {
    operator_delete_array(keys->unknown_8);
  }
  keys->unknown_8 = 0;
  if (keys->unknown_c != 0) {
    operator_delete_array(keys->unknown_c);
  }
  keys->unknown_c = 0;
  result = keys->vector_keys;
  if (result != NULL) {
    result = (VectorKeys *)operator_delete_array((int)result);
  }
  if (free_self != 0) {
    result = keys;
  }
  keys->vector_keys = NULL;
  if (free_self != 0) {
    return (VectorKeys *)operator_delete((int)result);
  }
  return result;
}

int BoneClipBase_Destroy(Clip *clip, int free_memory) {
  int empty_text;
  int name_text;
  int result;

  clip->methods = (int *)Clip_methods;
  empty_text = (int)text_rker;
  StringBuffer_Assign((String3 *)&clip->name_text, &empty_text);
  if (!1) {
    operator_delete_array((int)text_rker);
  }
  name_text = clip->name_text;
  FREE(name_text);
  if (free_memory != 0) {
    return operator_delete((int)clip);
  }
  return result;
}

BoneKey *BoneKey_Create(BoneKey *key) {
  int *x_field;
  int *y_field;

  if (key == NULL) {
    key = (BoneKey *)operator_new(40);
    if (key == NULL) {
      return key;
    }
  }
  key->unknown_0 = 0;
  x_field = &key->x_field;
  *x_field = 0;
  y_field = (int *)&key->target;
  *y_field = 0;
  key->target.unknown_4 = 0;
  key->target.unknown_8 = 0x10000;
  *(short *)&key->frame = 0;
  key->time = 0;
  key->target.unknown_c = 0;
  AT(int, key, 32) = 0;
  AT(int, key, 36) = 0;
  return key;
}

Sphere *BoundingSphere_Copy(Sphere *sphere, EmptyList *source) {
  Vec3_Copy((Vec3 *)sphere, (Vec3 *)source);
  sphere->unknown_c = source->unknown_c;
  return sphere;
}

int ByteChannel_Destroy(ByteChannel *channel, int free_self) {
  int track_total;
  int i;
  int result;
  Track *track;

  track_total = channel->track_total;
  for (i = 0; i < track_total; i++) {
    track = (Track *)((int)channel->unknown_2c + i * 4);
    if (track->byte_keys != NULL) {
      ByteKeys_Destroy(track->byte_keys, 1);
    }
  }
  channel->track_total = 0;
  if (channel->unknown_1c != 0) {
    operator_delete_array(channel->unknown_1c);
  }
  channel->unknown_1c = 0;
  if (channel->unknown_20 != 0) {
    operator_delete_array(channel->unknown_20);
  }
  channel->unknown_20 = 0;
  if (channel->unknown_24 != 0) {
    operator_delete_array(channel->unknown_24);
  }
  channel->unknown_24 = 0;
  channel->unknown_28 = (int)ByteChannel_array_methods;
  if (channel->unknown_2c != NULL) {
    FREE(channel->unknown_2c);
    channel->unknown_2c = NULL;
  }
  result = String_Destroy(&channel->unknown_4, 0);
  if (free_self != 0) {
    return operator_delete((int)channel);
  }
  return result;
}

int PackedChannel_Destroy(PackedChannel *channel, int free_self) {
  int track_total;
  int i;
  int result;
  Track *track;

  track_total = channel->track_total;
  for (i = 0; i < track_total; i++) {
    track = (Track *)((int)channel->unknown_28 + i * 4);
    if (track->byte_keys != NULL) {
      PackedKeys_Destroy((PackedKeys *)track->byte_keys, 1);
    }
  }
  channel->track_total = 0;
  if (channel->unknown_18 != 0) {
    operator_delete_array(channel->unknown_18);
  }
  channel->unknown_18 = 0;
  if (channel->unknown_1c != 0) {
    operator_delete_array(channel->unknown_1c);
  }
  channel->unknown_1c = 0;
  if (channel->unknown_20 != 0) {
    operator_delete_array(channel->unknown_20);
  }
  channel->unknown_20 = 0;
  channel->unknown_24 = (int)PackedChannel_array_methods;
  if (channel->unknown_28 != NULL) {
    FREE(channel->unknown_28);
    channel->unknown_28 = NULL;
  }
  result = String_Destroy(&channel->unknown_4, 0);
  if (free_self != 0) {
    return operator_delete((int)channel);
  }
  return result;
}

int Skeleton_Destroy(Tree *skeleton, int free_memory) {
  int result;

  if (skeleton->entries_3 != NULL) {
    Array_Delete((int)skeleton->entries_3, 40, (int)SkeletonNode_Destroy, 0);
    skeleton->entries_3 = NULL;
  }
  if (skeleton->entries != NULL) {
    Array_Delete((int)skeleton->entries, 12, (int)PointSlot_Destroy, 0);
    skeleton->entries = NULL;
  }
  if (skeleton->entries_2 != NULL) {
    Array_Delete((int)skeleton->entries_2, 24, (int)SkeletonEntry_Destroy, 0);
    skeleton->entries_2 = NULL;
  }
  if (skeleton->unknown_18 != 0) {
    Bytes_Delete(skeleton->unknown_18, 1);
    skeleton->unknown_18 = 0;
  }
  result = skeleton->result;
  if (result != 0) {
    result = Bytes_Delete(result, 1);
    skeleton->result = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)skeleton);
  }
  return result;
}

int SkeletonNode_Destroy(Node *node, int free_memory) {
  int result;

  if (node->one_child != NULL) {
    operator_delete_array((int)node->one_child);
    node->one_child = NULL;
  }
  if (node->symbol != 0) {
    operator_delete(node->symbol);
    node->symbol = 0;
  }
  if (node->z != 0) {
    operator_delete_array(node->z);
  }
  node->unknown_18 = 0;
  node->unknown_10 = (int)List4_methods;
  result = node->result;
  if (result != 0) {
    result = FREE(result);
    node->result = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)node);
  }
  return result;
}

Item2 *SkeletonSet_Destroy(CollisionWorld *set, int free_memory) {
  int index;
  Item2 *item;
  int *method_table;
  int method_offset;

  if (set->tree != NULL) {
    Skeleton_Destroy(set->tree, 1);
    set->tree = NULL;
  }
  if (set->unknown_34 != NULL) {
    VCALL(set->unknown_34, OBJECT_DESTROY)(set->unknown_34, 1);
    set->unknown_34 = NULL;
  }
  index = 0;
  do {
    item = (Item2 *)*(int *)((int)set + index * 4 + 4);
    if (item != NULL) {
      method_table = item->method_table;
      method_offset = *method_table;
      item = (Item2 *)((Function)(method_offset + (int)method_table))(item, 1);
    }
    index++;
  } while (index < 12);
  if (free_memory != 0) {
    return (Item2 *)operator_delete((int)set);
  }
  return item;
}

int VectorChannel_Destroy(VectorChannel *channel, int free_self) {
  int track_total;
  int i;
  int result;
  Track *track;

  track_total = channel->track_total;
  for (i = 0; i < track_total; i++) {
    track = (Track *)((int)channel->unknown_2c + i * 4);
    if (track->byte_keys != NULL) {
      VectorKeys_Destroy((VectorKeys *)track->byte_keys, 1);
    }
  }
  channel->track_total = 0;
  if (channel->unknown_1c != 0) {
    operator_delete_array(channel->unknown_1c);
  }
  channel->unknown_1c = 0;
  if (channel->unknown_20 != 0) {
    operator_delete_array(channel->unknown_20);
  }
  channel->unknown_20 = 0;
  if (channel->unknown_24 != 0) {
    operator_delete_array(channel->unknown_24);
  }
  channel->unknown_24 = 0;
  channel->unknown_28 = (int)VectorChannel_array_methods;
  if (channel->unknown_2c != NULL) {
    FREE(channel->unknown_2c);
    channel->unknown_2c = NULL;
  }
  result = String_Destroy(&channel->unknown_4, 0);
  if (free_self != 0) {
    return operator_delete((int)channel);
  }
  return result;
}
