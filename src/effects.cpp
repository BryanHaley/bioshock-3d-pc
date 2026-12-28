// Explosions, sparks, smoke, muzzle flashes and other short-lived effects.

#include "bioshock.h"

// Starts a new effect of the given kind at a spot, taking a free slot.
int RecordTable::Add(int kind, Vec3 *position, int particle_count, Entity *owner) {
  Vec3 spot;
  int one;
  int index;
  short free_slot;
  unsigned int special_kind;
  int i;
  EffectModel **big_daddy_shocks;
  int model_index;
  EffectModel **first_entry;
  EffectModel **camera_shocks;
  EffectModel **bot_shocks;
  EffectModel **turret_shocks;
  EffectModel **splicer_shocks;
  int removed;
  Entity *owner_object;

  spot.x = position->x;
  one = 1;
  spot.y = position->y;
  spot.z = position->z;
  this->free_slot = 20;
  index = 0;
  do {
    if (*(unsigned short *)((int)this + index * 2 + 2) != 0) {
      index = (short)(index + 1);
      continue;
    }
    this->free_slot = index;
    *(short *)((int)this + index * 2 + 2) = 1;
    break;
  } while (index < 20);
  free_slot = this->free_slot;
  if (free_slot >= 20) {
    if (kind == 7 || kind == 30) {
      removed = GetApp()->game->level->collision->RemoveFromSector(owner);
      if (owner != NULL) {
        owner_object = owner;
        delete owner_object;
        RETURN_NOTHING;
      }
      return removed;
    }
    return free_slot;
  }
  active_count = (signed char)(active_count + 1);
  *(short *)((int)this + free_slot * 28 + 60) = kind;
  *(short *)((int)this + this->free_slot * 28 + 62) = particle_count;
  *(int *)((int)this + this->free_slot * 28 + 64) = (int)owner;
  ((Vec3 *)((int)this + this->free_slot * 28 + 68))->Copy2(&spot);
  *(int *)((int)this + this->free_slot * 28 + 84) = 0;
  special_kind = kind - 17;
  switch (special_kind) {
  default:
    return special_kind;
  case 3:
    AT(int, *water_bolts, 8) = (int)this;
    return 0;
  case 12:
    (*water_sparks)->slot = this->free_slot;
    (*water_sparks)->time_left = 60;
    for (i = 0; (*water_sparks)->spark[34] > i; i++) {
      ((AnimatedModel *)(*water_sparks)->spark)->SetKeyEventValue(1, 8, i);
    }
    return 0;
  case 9:
    bot_shocks = this->bot_shocks;
    model_index = 0;
    do {
      if (bot_shocks[model_index]->is_free == 1) {
        bot_shocks[model_index]->is_free = 0;
        this->bot_shocks[model_index]->model->PlayAnimationSlot(0, 1);
        this->bot_shocks[model_index]->slot = this->free_slot;
        this->bot_shocks[model_index]->time_left = 30;
        *(int *)((int)this + this->free_slot * 28 + 84) = (int)this->bot_shocks[model_index];
        break;
      }
      model_index = (short)(model_index + 1);
    } while (model_index < 1);
    if (model_index != 1) {
      break;
    }
    (*this->bot_shocks)->is_free = 0;
    (*this->bot_shocks)->model->PlayAnimationSlot(0, 1);
    (*this->bot_shocks)->slot = this->free_slot;
    (*this->bot_shocks)->time_left = 30;
    first_entry = this->bot_shocks;
    *(int *)((int)this + this->free_slot * 28 + 84) = (int)*first_entry;
    break;
  case 11:
    big_daddy_shocks = this->big_daddy_shocks;
    model_index = 0;
    do {
      if (big_daddy_shocks[model_index]->is_free == 1) {
        big_daddy_shocks[model_index]->is_free = 0;
        this->big_daddy_shocks[model_index]->model->PlayAnimationSlot(0, 1);
        this->big_daddy_shocks[model_index]->slot = this->free_slot;
        this->big_daddy_shocks[model_index]->time_left = 30;
        *(int *)((int)this + this->free_slot * 28 + 84) = (int)this->big_daddy_shocks[model_index];
        break;
      }
      model_index = (short)(model_index + 1);
    } while (model_index < 1);
    if (model_index != 1) {
      break;
    }
    (*this->big_daddy_shocks)->is_free = 0;
    (*this->big_daddy_shocks)->model->PlayAnimationSlot(0, 1);
    (*this->big_daddy_shocks)->slot = this->free_slot;
    (*this->big_daddy_shocks)->time_left = 30;
    first_entry = this->big_daddy_shocks;
    *(int *)((int)this + this->free_slot * 28 + 84) = (int)*first_entry;
    break;
  case 0:
    splicer_shocks = this->splicer_shocks;
    model_index = 0;
    do {
      if (splicer_shocks[model_index]->is_free != 1) {
        model_index = (short)(model_index + 1);
        continue;
      }
      splicer_shocks[model_index]->is_free = 0;
      this->splicer_shocks[model_index]->model->PlayAnimationSlot(0, 1);
      this->splicer_shocks[model_index]->slot = this->free_slot;
      this->splicer_shocks[model_index]->time_left = 30;
      *(int *)((int)this + this->free_slot * 28 + 84) = (int)this->splicer_shocks[model_index];
      break;
    } while (model_index < 3);
    if (model_index != 3) {
      break;
    }
    (*this->splicer_shocks)->is_free = 0;
    (*this->splicer_shocks)->model->PlayAnimationSlot(0, 1);
    (*this->splicer_shocks)->slot = this->free_slot;
    (*this->splicer_shocks)->time_left = 30;
    first_entry = this->splicer_shocks;
    *(int *)((int)this + this->free_slot * 28 + 84) = (int)*first_entry;
    break;
  case 10:
    camera_shocks = this->camera_shocks;
    model_index = 0;
    do {
      if (camera_shocks[model_index]->is_free == 1) {
        camera_shocks[model_index]->is_free = 0;
        this->camera_shocks[model_index]->model->PlayAnimationSlot(0, 1);
        AT(AnimatedModel *, owner, 320)
            ->AttachToBone(AT(AnimatedModel *, owner, 320)->GetBone(0),
                           (Attachment *)this->camera_shocks[model_index]->model, 1);
        this->camera_shocks[model_index]->slot = this->free_slot;
        this->camera_shocks[model_index]->time_left = 30;
        *(int *)((int)this + this->free_slot * 28 + 84) = (int)this->camera_shocks[model_index];
        break;
      }
      model_index = (short)(model_index + 1);
    } while (model_index < 1);
    if (model_index != 2) {
      break;
    }
    (*this->camera_shocks)->is_free = 0;
    (*this->camera_shocks)->model->PlayAnimationSlot(0, 1);
    (*this->camera_shocks)->slot = this->free_slot;
    (*this->camera_shocks)->time_left = 30;
    first_entry = this->camera_shocks;
    *(int *)((int)this + this->free_slot * 28 + 84) = (int)*first_entry;
    break;
  case 8:
    turret_shocks = this->turret_shocks;
    model_index = 0;
    do {
      if (turret_shocks[model_index]->is_free == 1) {
        turret_shocks[model_index]->is_free = 0;
        this->turret_shocks[model_index]->model->PlayAnimationSlot(0, 1);
        this->turret_shocks[model_index]->slot = this->free_slot;
        this->turret_shocks[model_index]->time_left = 30;
        *(int *)((int)this + this->free_slot * 28 + 84) = (int)this->turret_shocks[model_index];
        break;
      }
      model_index = (short)(model_index + 1);
    } while (model_index < 2);
    if (model_index != 2) {
      break;
    }
    (*this->turret_shocks)->is_free = 0;
    (*this->turret_shocks)->model->PlayAnimationSlot(0, 1);
    (*this->turret_shocks)->slot = this->free_slot;
    (*this->turret_shocks)->time_left = 30;
    first_entry = this->turret_shocks;
    *(int *)((int)this + this->free_slot * 28 + 84) = (int)*first_entry;
    break;
  case 2:
    owner->is_triggered = one;
    return special_kind;
  case 1:
  case 4:
  case 5:
  case 6:
  case 7:
    return special_kind;
  }
  return model_index & 255;
}

void RecordTable::FreeSlot(int slot_index) {
  Slot2 *slot;

  slot = (Slot2 *)((int)this + slot_index * 28);
  slot->kind = 0;
  slot->owner = NULL;
  active_count = (signed char)(active_count - 1);
  *(short *)((int)this + slot_index * 2 + 2) = 0;
}

void Effects_SetFadeAmount(int mode, unsigned int amount, int unused) {
  RenderState *graphics;

  graphics = ((GameEngine *)NULL)->GetInstance()->context;
  graphics->mode_3 = (signed char)mode;
  graphics->unknown_3e1d = (signed char)(0x3fc00 * (amount >> 6) >> 10 >> 10);
}

void Effects_SetFadeColor(int red, int green, int blue, int alpha) {
  ((GameEngine *)NULL)->GetInstance()->context->colour =
      (0x3fc00 * (alpha >> 6) >> 20) << 24 | (0x3fc00 * (red >> 6) >> 20) << 16 |
      (0x3fc00 * (green >> 6) >> 10) * 64 >> 16 << 8 | (0x3fc00 * (blue >> 6) >> 10) * 64 >> 16;
}

void RecordTable::SetQuadTextureRect(TexturedQuad *quad, int left, int top, int right, int bottom) {
  int corners[8];
  int u_left;
  int u_right;
  int v_top;
  int v_bottom;
  int last_v;
  int left_v;
  int right_v;
  TexturedQuad *target_quad;

  u_left = (int)(left * 0x10000 + ((unsigned int)((short)left >> 15) >> 24)) >> 8;
  u_right = (int)(right * 0x10000 + ((unsigned int)((short)right >> 15) >> 24)) >> 8;
  Array_Construct((int)corners, (int)&corners[8], 8, (int)TextureCoord_Create);
  v_top = 0x10000 - ((int)(top * 0x10000 + ((unsigned int)((short)top >> 15) >> 24)) >> 8);
  corners[1] = v_top;
  corners[5] = v_top;
  *corners = u_left;
  v_bottom = 0x10000 - ((int)(bottom * 0x10000 + ((unsigned int)((short)bottom >> 15) >> 24)) >> 8);
  corners[3] = v_bottom;
  corners[4] = u_right;
  corners[7] = v_bottom;
  last_v = corners[7];
  corners[6] = u_right;
  left_v = corners[3];
  right_v = corners[5];
  corners[2] = u_left;
  target_quad = quad;
  target_quad->SetEightValues(*corners, corners[1], corners[2], left_v, u_right, right_v, u_right, last_v);
  Array_Destruct((int)&corners[6], (int)corners - 8, -8, (int)TextureCoord_Destroy);
}

// Sorts the live effects so the farthest is drawn first.
void RecordTable::SortByDistance() {
  EffectSlot temp_slot;
  Vec3 eye;
  int swapped;
  App *app;
  char *eye_x;
  Vec3 *camera_offset;
  int offset_x;
  int offset_y;
  char *eye_y;
  int i;
  Slot2 *slot;
  int j;
  Slot2 *current;
  short *current_data;
  RecordTable *entry;
  short saved_frame;
  int *saved_sprite;
  EffectSlot *next_data;
  int pass;

  swapped = 1;
  app = GetApp();
  eye_x = (char *)app->game->level->camera->position.x;
  camera_offset = (Vec3 *)((int)app->game->level->camera + 256);
  offset_x = camera_offset->x;
  offset_y = camera_offset->y;
  eye_y = (char *)app->game->level->camera->position.y;
  eye.z = app->game->level->camera->position.z + camera_offset->z;
  eye.x = (int)&eye_x[offset_x];
  eye.y = (int)&eye_y[offset_y];
  i = 0;
  do {
    slot = (Slot2 *)((int)this + i * 28);
    if (*(unsigned short *)&slot->kind == 0) {
      slot->distance = 0x15e0000;
    } else {
      slot->distance = (int)GetApp()->game->level->collision->tree->GetDistance(&slot->position, &eye);
    }
    i++;
  } while (i < 20);
  pass = 1;
  do {
    if (swapped == 0) {
      break;
    }
    j = 0;
    swapped = 0;
    do {
      current = (Slot2 *)((int)this + j * 28);
      if ((unsigned int)current->effect_slot.unknown_14 > (unsigned int)current->distance) {
        current_data = &current->kind;
        EffectSlot_Copy(&temp_slot, (EffectSlot *)current_data);
        entry = (RecordTable *)((int)this + j * 2);
        saved_frame = entry->saved_frame;
        saved_sprite = (int *)*(int *)((int)sprites + j * 4);
        next_data = &current->effect_slot;
        EffectSlot_Copy((EffectSlot *)current_data, next_data);
        entry->saved_frame = entry->saved_frame_2;
        *(int *)((int)sprites + j * 4) = *(int *)((int)sprites + j * 4 + 4);
        EffectSlot_Copy(next_data, &temp_slot);
        entry->saved_frame_2 = saved_frame;
        *(int *)((int)sprites + j * 4 + 4) = (int)saved_sprite;
        swapped = 1;
      }
      j++;
    } while (j < 19);
    pass++;
  } while (pass < 20);
}

// Animates and draws every live effect, and applies burn damage and follow-on bursts.
void RecordTable::UpdateAndRender() {
  Vec3 position;
  Vec3 direction;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    TargetTransform target_transform;
    int damage;
  } together;
  auto &target_transform = together.target_transform;
  auto &damage = together.damage;
#else
  int damage;
  TargetTransform target_transform;
#endif
  Vec3 frame_args;
  int slot_index;
  Slot2 *slot;
  short bolt_time;
  int bolt_phase;
  TexturedQuad *bolt_quad;
  int bolt_scale_x;
  int bolt_scale_y;
  int bolt_scale_z;
  int bolt_left;
  int bolt_top;
  int bolt_right;
  OwnerObject *bolt_target;
  BrewHelpers *helpers;
  char *bolt_roll;
  CameraNode *bolt_pitch;
  int bolt_yaw;
  OwnerObject *vanishing_target;
  short sparkle_time0;
  short sparkle_time1;
  short sparkle_time2;
  short sparkle_time3;
  short sparkle_time4;
  short sparkle_time5;
  short sparkle_time6;
  short sparkle_time7;
  TexturedQuad *sparkle_quad;
  int sparkle_left;
  int sparkle_right;
  char *sparkle_roll;
  CameraNode *sparkle_pitch;
  int water_time;
  EffectModel **water_spark_list;
  Model *spark_model;
  Model *spark_draw;
  char *spark_roll;
  CameraNode *spark_pitch;
  App *app;
  EffectModel **big_daddy_list;
  EffectModel *big_daddy_wanted;
  int list_index;
  int *big_daddy_timer;
  OwnerObject *big_daddy_owner;
  int big_daddy_dead;
  OwnerObject *big_daddy_body;
  EffectModel *big_daddy_entry;
  App *app2;
  EffectModel **freed_list;
  EffectModel *camera_wanted;
  EffectModel **camera_list;
  int *camera_timer;
  OwnerObject *camera_owner;
  EffectModel *camera_entry;
  App *app3;
  EffectModel **bot_list;
  EffectModel *bot_wanted;
  int *bot_timer;
  OwnerObject *bot_owner;
  EffectModel *bot_entry;
  App *app4;
  EffectModel **turret_list;
  EffectModel *turret_wanted;
  int *turret_timer;
  OwnerObject *turret_owner;
  EffectModel *turret_entry;
  App *app5;
  CameraNode *fixed_pitch;
  CameraNode *carried_pitch;
  OwnerObject *carried_owner;
  int carried_z;
  short flash_time;
  int flash_phase;
  char *flash_roll1;
  CameraNode *flash_pitch1;
  char *flash_roll2;
  CameraNode *flash_pitch2;
  char *flash_roll3;
  CameraNode *flash_pitch3;
  char *flash_roll4;
  CameraNode *flash_pitch4;
  char *flash_roll5;
  CameraNode *flash_pitch5;
  char *flash_roll6;
  CameraNode *flash_pitch6;
  char *flash_roll7;
  CameraNode *flash_pitch7;
  char *flash_roll8;
  CameraNode *flash_pitch8;
  short burn_time;
  int *vertex_picks;
  unsigned short burn_counter;
  int i;
  CameraNode *flicker_pitch;
  int small_index;
  CameraNode *small_pitch;
  int *old_picks;
  OwnerObject *burn_target;
  int pick_index;
  CameraNode *first_pitch;
  int water_bolt_time;
  OwnerObject *water_target;
  int water_target_gone;
  PlayerView19 *water_player;
  int player_gone;
  OwnerObject *water_body;
  int *water_height;
  int water_new_height;
  App *app6;
  OwnerObject *fire_target;
  int target_dead;
  short fire_time;
  int fire_stop;
  int fire_phase;
  TexturedQuad *fire_quad;
  int fire_left;
  int fire_right;
  char *fire_roll;
  CameraNode *fire_pitch;
  OwnerObject *fire_body;
  int bone_index;
  int body_y;
  int target_y;
  int body_z;
  int target_z;
  unsigned int flame_size;
  unsigned int flame_index;
  int big_daddy_dir_x;
  int big_daddy_dir_z;
  int big_daddy_z;
  unsigned int steinman_index;
  int steinman_dir_x;
  int steinman_dir_z;
  int steinman_z;
  unsigned int kind_offset;
  int body_dir_z;
  int head_dir_x;
  int head_dir_z;
  unsigned int sister_index;
  int sister_dir_x;
  int sister_dir_z;
  int sister_z;
  unsigned short damage_tick;
  OwnerObject *burn_victim;
  OwnerObject *bread_splicer;
  int splicer_kind;
  BrewHelpers *helpers2;
  App *app7;
  int level_damage;
  OwnerObject *jane_splicer;
  int entity_manager;
  EffectModel **splicer_list;
  EffectModel *splicer_wanted;
  int *splicer_timer;
  OwnerObject *splicer_owner;
  int splicer_dead;
  OwnerObject *splicer_body;
  EffectModel *splicer_entry;
  App *app8;
  short burst_time;
  int burst_phase;
  TexturedQuad *burst_quad;
  TexturedQuad *burst_scale_quad;
  int burst_scale_x;
  int burst_scale_y;
  int burst_scale_z;
  int burst_left;
  int burst_top;
  int burst_right;
  OwnerObject *burst_target;
  BrewHelpers *helpers3;
  char *burst_roll;
  CameraNode *burst_pitch;
  int burst_yaw;
  unsigned short blast_time;
  TexturedQuad *blast_quad;
  int blast_left;
  int blast_right;
  char *blast_roll;
  CameraNode *blast_pitch;
  char *mist_roll;
  CameraNode *mist_pitch;
  OwnerObject *attached_target;
  int attached_x;
  int attached_y;
  int attached_bone;
  AnimatedModel *attached_skeleton;
  unsigned short puff_time;
  TexturedQuad *puff_quad;
  int puff_left;
  int puff_right;
  char *puff_roll;
  CameraNode *puff_pitch;
  unsigned short hit_time;
  TexturedQuad *hit_quad;
  int hit_scale_x;
  int hit_scale_y;
  int hit_scale_z;
  char *hit_roll;
  int roll_jitter;
  CameraNode *hit_pitch;
  unsigned short dust_time;
  TexturedQuad *dust_quad;
  int dust_left;
  int dust_right;
  char *dust_roll;
  CameraNode *dust_pitch;
  OwnerObject *dropped_target;
  TexturedQuad *stream_quad;
  int stream_left;
  int stream_right;
  char *stream_roll;
  CameraNode *stream_pitch;
  short muzzle_time;
  int muzzle_first_x;
  int muzzle_first_y;
  int muzzle_first_z;
  TexturedQuad *muzzle_quad;
  int muzzle_phase;
  unsigned short muzzle_counter;
  TexturedQuad *muzzle_scale_quad;
  int muzzle_second_x;
  int muzzle_second_y;
  int muzzle_second_z;
  int muzzle_third_x;
  int muzzle_third_y;
  int muzzle_third_z;
  int muzzle_left;
  int muzzle_top;
  int muzzle_right;
  char *muzzle_roll;
  CameraNode *muzzle_pitch;
  short shell_time;
  OwnerObject *shell_target;
  unsigned int target_kind;
  int shell_splicer_kind;
  BrewHelpers *helpers4;
  App *app9;
  RecordTable *burst_owner;
  OwnerObject *burst_victim;
  int burst_damage;
  Vec3 *spawn_position;
  int burst_type;
  char *shell_size;
  char *shell_roll;
  CameraNode *shell_pitch;
  int shell_x;
  char *shell_y;
  int shell_z;
  TexturedQuad *shell_quad;
  OwnerObject *shell_body_x;
  OwnerObject *shell_body_z;
  OwnerObject *shell_body_height;
  unsigned short spark_burst_time;
  TexturedQuad *spark_burst_quad;
  int spark_burst_left;
  int spark_burst_right;
  char *spark_burst_roll;
  CameraNode *spark_burst_pitch;
  short shell_damage;
  OwnerObject *removed_target;
  OwnerObject *big_daddy_virtual;
  OwnerObject *carried_virtual;
  OwnerObject *water_virtual;
  OwnerObject *fire_virtual;
  OwnerObject *bread_virtual;
  OwnerObject *jane_virtual;
  OwnerObject *splicer_virtual;
  OwnerObject *dropped_virtual;
  OwnerObject *shell_virtual_x;
  OwnerObject *shell_virtual_z;
  OwnerObject *shell_virtual_height;

  if (active_count >= 2) {
    SortByDistance();
  }
  slot_index = 0;
  do {
    slot = (Slot2 *)((int)this + slot_index * 28);
    switch (slot->kind - 2) {
    default:
      goto next_step_8;
    case 13:
      if (slot->time_left > 0) {
        blast_time = slot->time_left;
        if (blast_time == 3) {
          particle_quad->SetScale(0x90000, 0x90000, 0x90000);
          frame_args.x = 197;
          blast_quad = particle_quad;
          blast_left = 150;
          blast_right = 180;
          SetQuadTextureRect(blast_quad, blast_left, 167, blast_right, frame_args.x);
        } else if (blast_time == 2) {
          particle_quad->SetScale(0x90000, 0x90000, 0x90000);
          frame_args.x = 197;
          blast_quad = particle_quad;
          blast_left = 180;
          blast_right = 210;
          SetQuadTextureRect(blast_quad, blast_left, 167, blast_right, frame_args.x);
        } else if (blast_time == 1) {
          particle_quad->SetScale(0x90000, 0x90000, 0x90000);
          frame_args.x = 197;
          blast_quad = particle_quad;
          blast_left = 210;
          blast_right = 240;
          SetQuadTextureRect(blast_quad, blast_left, 167, blast_right, frame_args.x);
        }
        particle_quad->blend_mode = 1;
        blast_roll = GetApp()->game->level->camera->UpdateRoll();
        blast_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
        ((Sprite *)particle_quad)->SetPosition(GetApp()->game->level->camera->GetYaw(), blast_pitch, blast_roll);
        particle_quad->SetTranslation(slot->position.x, slot->position.y, slot->position.z);
        particle_quad->Render();
        slot->time_left = *(unsigned short *)&slot->time_left - 1;
      } else {
      next_step:;
        FreeSlot(slot_index);
      }
      goto next_step_8;
    case 17:
      fire_target = slot->owner;
      fire_stop = 0;
      if (fire_target->bone_index == 15) {
        if (fire_target->unknown_3b0 != 0) {
          target_dead = fire_target->target_dead;
          if (target_dead != 0) {
            fire_stop = 1;
          }
        }
      }
      fire_time = slot->time_left;
      if (fire_time <= 0 || fire_stop != 0) {
        fire_target->one = 0;
        goto next_step;
      }
      if (fire_target->unknown_3c != 0) {
        fire_phase = fire_time % 6;
        if (fire_phase == 0) {
          frame_args.x = 106;
          fire_quad = particle_quad;
          fire_left = 0;
          fire_right = 41;
          SetQuadTextureRect(fire_quad, fire_left, 69, fire_right, frame_args.x);
        } else if (fire_phase == 1) {
          frame_args.x = 106;
          fire_quad = particle_quad;
          fire_left = 42;
          fire_right = 82;
          SetQuadTextureRect(fire_quad, fire_left, 69, fire_right, frame_args.x);
        } else if (fire_phase == 2) {
          frame_args.x = 106;
          fire_quad = particle_quad;
          fire_left = 83;
          fire_right = 125;
          SetQuadTextureRect(fire_quad, fire_left, 69, fire_right, frame_args.x);
        } else if (fire_phase == 3) {
          frame_args.x = 106;
          fire_quad = particle_quad;
          fire_left = 126;
          fire_right = 169;
          SetQuadTextureRect(fire_quad, fire_left, 69, fire_right, frame_args.x);
        } else if (fire_phase == 4) {
          frame_args.x = 106;
          fire_quad = particle_quad;
          fire_left = 170;
          fire_right = 212;
          SetQuadTextureRect(fire_quad, fire_left, 69, fire_right, frame_args.x);
        } else if (fire_phase == 5) {
          frame_args.x = 106;
          fire_quad = particle_quad;
          fire_left = 213;
          fire_right = 254;
          SetQuadTextureRect(fire_quad, fire_left, 69, fire_right, frame_args.x);
        }
        particle_quad->blend_mode = 1;
        fire_roll = GetApp()->game->level->camera->UpdateRoll();
        fire_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
        ((Sprite *)particle_quad)->SetPosition(GetApp()->game->level->camera->GetYaw(), fire_pitch, fire_roll);
        fire_body = slot->owner;
        bone_index = fire_body->bone_index;
        fire_virtual = fire_body;
        GET_POSITION(fire_virtual, (Vec3 *)&target_transform);
        position.Copy2((Vec3 *)&target_transform);
        GET_POSITION(player, (Vec3 *)&target_transform);
        body_y = position.y;
        target_y = target_transform.target_y;
        body_z = position.z;
        target_z = damage;
        frame_args.x = target_transform.unknown_0 - position.x;
        frame_args.y = target_y - body_y;
        frame_args.z = target_z - body_z;
        direction.Copy2(&frame_args);
        direction.Normalize();
        flame_size = bone_index - 14;
        if (flame_size < 3) {
          flame_index = 0;
          do {
            if (flame_index != 4) {
              flame_size = 2;
            }
            switch (flame_index) {
            default:
              break;
            case 4:
              bone_index = 6;
              break;
            case 1:
              flame_size = 3;
              bone_index = 7;
              break;
            case 2:
              bone_index = 15;
              break;
            case 3:
              flame_size = 3;
              bone_index = 20;
              break;
            case 0:
              flame_size = 4;
              bone_index = 2;
              break;
            }
            particle_quad->SetScale(flame_size * 0x10000, flame_size * 0x10000, flame_size * 0x10000);
            position.x = slot->owner->animated_model_4->GetBone(bone_index)->world_x;
            position.y = slot->owner->animated_model_4->GetBone(bone_index)->world_y;
            big_daddy_dir_x = direction.x;
            position.z = slot->owner->animated_model_4->GetBone(bone_index)->world_z;
            big_daddy_dir_z = direction.z;
            position.x += (big_daddy_dir_x * 16 >> 10) * 64;
            big_daddy_z = position.z + (big_daddy_dir_z * 16 >> 10) * 64;
            position.z = big_daddy_z;
            particle_quad->SetTranslation(position.x, position.y, big_daddy_z);
            particle_quad->Render();
            flame_size = flame_index + 1;
            flame_index = flame_size & 255;
          } while (flame_index < 5);
        } else if (bone_index == 2) {
          steinman_index = 0;
          do {
            switch (steinman_index) {
            default:
              break;
            case 4:
              flame_size = 5;
              bone_index = 7;
              break;
            case 1:
              flame_size = 5;
              bone_index = 11;
              break;
            case 2:
              flame_size = 7;
              bone_index = 2;
              break;
            case 3:
              flame_size = 6;
              bone_index = 4;
              break;
            case 0:
              flame_size = 5;
              bone_index = 15;
              break;
            }
            particle_quad->SetScale(flame_size * 0x10000, flame_size * 0x10000, flame_size * 0x10000);
            position.x = slot->owner->animated_model_4->GetBone(bone_index)->world_x;
            position.y = slot->owner->animated_model_4->GetBone(bone_index)->world_y;
            steinman_dir_x = direction.x;
            position.z = slot->owner->animated_model_4->GetBone(bone_index)->world_z;
            steinman_dir_z = direction.z;
            position.x += (steinman_dir_x * 16 >> 10) * 64;
            steinman_z = position.z + (steinman_dir_z * 16 >> 10) * 64;
            position.z = steinman_z;
            particle_quad->SetTranslation(position.x, position.y, steinman_z);
            particle_quad->Render();
            flame_size = steinman_index + 1;
            steinman_index = flame_size & 255;
          } while (steinman_index < 5);
        } else {
          kind_offset = bone_index - 2;
          if (kind_offset < 5) {
            body_dir_z = direction.z;
            position.x += (direction.x * 16 >> 10) * 64;
            position.z += (body_dir_z * 16 >> 10) * 64;
            position.y += 0x30000;
            particle_quad->SetScale(0x80000, 0x80000, 0x80000);
            particle_quad->SetTranslation(position.x, position.y, position.z);
            particle_quad->Render();
            position.x = slot->owner->animated_model->GetBone(0)->world_x;
            position.y = slot->owner->animated_model->GetBone(0)->world_y;
            head_dir_x = direction.x;
            position.z = slot->owner->animated_model->GetBone(0)->world_z;
            head_dir_z = direction.z;
            position.x += (head_dir_x * 16 >> 10) * 64;
            position.z += (head_dir_z * 16 >> 10) * 64;
            particle_quad->SetScale(0x60000, 0x60000, 0x60000);
            particle_quad->SetTranslation(position.x, position.y, position.z);
            particle_quad->Render();
          } else if (bone_index == 10) {
            sister_index = 0;
            do {
              if (sister_index != 4) {
                kind_offset = 2;
              }
              switch (sister_index) {
              default:
                break;
              case 4:
                bone_index = 6;
                break;
              case 1:
                kind_offset = 3;
                bone_index = 7;
                break;
              case 2:
                bone_index = 15;
                break;
              case 3:
                kind_offset = 3;
                bone_index = 20;
                break;
              case 0:
                kind_offset = 4;
                bone_index = 2;
                break;
              }
              particle_quad->SetScale(kind_offset * 0x10000, kind_offset * 0x10000, kind_offset * 0x10000);
              position.x = slot->owner->animated_model_3->GetBone(bone_index)->world_x;
              position.y = slot->owner->animated_model_3->GetBone(bone_index)->world_y;
              sister_dir_x = direction.x;
              position.z = slot->owner->animated_model_3->GetBone(bone_index)->world_z;
              sister_dir_z = direction.z;
              position.x += (sister_dir_x * 16 >> 10) * 64;
              sister_z = position.z + (sister_dir_z * 16 >> 10) * 64;
              position.z = sister_z;
              particle_quad->SetTranslation(position.x, position.y, sister_z);
              particle_quad->Render();
              kind_offset = sister_index + 1;
              sister_index = kind_offset & 255;
            } while (sister_index < 5);
          }
        }
        if (slot->owner->target_dead == 0) {
          if (slot->time_left % 10 != 0) {
            damage_tick = slot->time_left;
            if (damage_tick != 70) {
              slot->time_left = *(unsigned short *)&slot->time_left - 1;
              goto next_step_8;
            }
          }
          damage = 15;
          burn_victim = slot->owner;
          switch (burn_victim->bone_index - 2) {
          default:
            break;
          case 0:
            level_damage = AT(unsigned char, GetApp()->game->level->values, 80);
          next_step_2:;
            damage = level_damage;
            break;
          case 2:
            level_damage = AT(unsigned char, GetApp()->game->level->values, 122);
            goto next_step_2;
          case 4:
            level_damage = AT(unsigned char, GetApp()->game->level->values, 101);
            goto next_step_2;
          case 3:
            level_damage = AT(unsigned char, GetApp()->game->level->values, 143);
            goto next_step_2;
          case 8:
            level_damage = AT(unsigned char, GetApp()->game->level->values, 164);
            goto next_step_2;
          case 9:
            app7 = GetApp();
            level_damage = AT(unsigned char, app7->game->level->values, 185);
            goto next_step_2;
          case 12:
            damage = AT(unsigned char, GetApp()->game->level->values, 17);
            jane_splicer = slot->owner;
            jane_virtual = jane_splicer;
            if (STRCMP(VCALL(jane_virtual, 24)(jane_virtual), "Splicer_BabyJane_5") != 0 ||
                GetApp()->game->level_number != 3) {
              break;
            }
          next_step_3:;
            level_damage = damage * 2;
            goto next_step_2;
          case 14:
            damage = AT(unsigned char, GetApp()->game->level->values, 38);
            bread_splicer = slot->owner;
            bread_virtual = bread_splicer;
            if (STRCMP(VCALL(bread_virtual, 24)(bread_virtual), "Splicer_Bread_8") != 0) {
              break;
            }
            if (GetApp()->game->level_number == 3) {
              goto next_step_3;
            }
            break;
          case 13:
            splicer_kind = burn_victim->splicer_kind;
            helpers2 = (BrewHelpers *)GET_HELPER();
            if (splicer_kind == 4) {
              app7 = helpers2->GetAppInstance();
              level_damage = AT(unsigned char, app7->game->level->values, 185);
            } else {
              level_damage = AT(unsigned char, helpers2->GetAppInstance()->game->level->values, 59);
            }
            goto next_step_2;
          case 1:
          case 5:
          case 6:
          case 7:
          case 10:
          case 11:
            break;
          }
          entity_manager = (int)GetApp()->game->dispatcher;
          frame_args.x = (int)&damage;
          SendEntityEvent(entity_manager, (Entity *)player, (Entity *)slot->owner, 0, 54, (char *)frame_args.x);
        }
        slot->time_left = *(unsigned short *)&slot->time_left - 1;
      }
      goto next_step_8;
    case 20:
      flash_time = slot->time_left;
      if (flash_time > 0) {
        flash_phase = flash_time % 3;
        if (flash_phase == 0) {
          frame_args.x = 190;
          SetQuadTextureRect(particle_quad, 0, 160, 75, frame_args.x);
          flash_roll1 = GetApp()->game->level->camera->UpdateRoll();
          flash_pitch1 = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
          ((Sprite *)particle_quad)
              ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, flash_pitch1, flash_roll1);
          particle_quad->SetScale(0x20000, 0x20000, 0x20000);
          particle_quad->SetTranslation(slot->position.x, slot->position.y - 0x40000, slot->position.z);
          particle_quad->Render();
          frame_args.x = 220;
          SetQuadTextureRect(particle_quad, 0, 191, 75, frame_args.x);
          flash_roll2 = GetApp()->game->level->camera->UpdateRoll();
          flash_pitch2 = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
          ((Sprite *)particle_quad)
              ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, flash_pitch2, flash_roll2);
          particle_quad->SetScale(0x20000, 0x20000, 0x20000);
          particle_quad->SetTranslation(slot->position.x, slot->position.y, slot->position.z);
          particle_quad->Render();
          frame_args.x = 250;
          SetQuadTextureRect(particle_quad, 0, 221, 75, frame_args.x);
          flash_roll3 = GetApp()->game->level->camera->UpdateRoll();
          flash_pitch3 = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
          ((Sprite *)particle_quad)
              ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, flash_pitch3, flash_roll3);
          particle_quad->SetScale(0x20000, 0x20000, 0x20000);
          particle_quad->SetTranslation(slot->position.x, slot->position.y + 0x20000, slot->position.z);
          particle_quad->Render();
        } else if (flash_phase == 1) {
          frame_args.x = 190;
          SetQuadTextureRect(particle_quad, 0, 160, 75, frame_args.x);
          flash_roll4 = GetApp()->game->level->camera->UpdateRoll();
          flash_pitch4 = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
          ((Sprite *)particle_quad)
              ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, flash_pitch4, flash_roll4);
          particle_quad->SetScale(0x20000, 0x20000, 0x20000);
          particle_quad->SetTranslation(slot->position.x, slot->position.y - 0x30000, slot->position.z);
          particle_quad->Render();
          frame_args.x = 250;
          SetQuadTextureRect(particle_quad, 0, 221, 75, frame_args.x);
          flash_roll5 = GetApp()->game->level->camera->UpdateRoll();
          flash_pitch5 = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
          ((Sprite *)particle_quad)
              ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, flash_pitch5, flash_roll5);
          particle_quad->SetScale(0x20000, 0x20000, 0x20000);
          particle_quad->SetTranslation(slot->position.x, slot->position.y + 0x10000, slot->position.z);
          particle_quad->Render();
        } else if (flash_phase == 2) {
          frame_args.x = 250;
          SetQuadTextureRect(particle_quad, 0, 221, 75, frame_args.x);
          flash_roll6 = GetApp()->game->level->camera->UpdateRoll();
          flash_pitch6 = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
          ((Sprite *)particle_quad)
              ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, flash_pitch6, flash_roll6);
          particle_quad->SetScale(0x20000, 0x20000, 0x20000);
          particle_quad->SetTranslation(slot->position.x, slot->position.y - 0x40000, slot->position.z);
          particle_quad->Render();
          frame_args.x = 190;
          SetQuadTextureRect(particle_quad, 0, 160, 75, frame_args.x);
          flash_roll7 = GetApp()->game->level->camera->UpdateRoll();
          flash_pitch7 = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
          ((Sprite *)particle_quad)
              ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, flash_pitch7, flash_roll7);
          particle_quad->SetScale(0x20000, 0x20000, 0x20000);
          particle_quad->SetTranslation(slot->position.x, slot->position.y, slot->position.z);
          particle_quad->Render();
          frame_args.x = 250;
          SetQuadTextureRect(particle_quad, 0, 221, 75, frame_args.x);
          flash_roll8 = GetApp()->game->level->camera->UpdateRoll();
          flash_pitch8 = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
          ((Sprite *)particle_quad)
              ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, flash_pitch8, flash_roll8);
          particle_quad->SetScale(0x20000, 0x20000, 0x20000);
          particle_quad->SetTranslation(slot->position.x, slot->position.y + 0x20000, slot->position.z);
          particle_quad->Render();
        }
        slot->time_left = *(unsigned short *)&slot->time_left - 1;
      } else {
        goto next_step;
      }
      goto next_step_8;
    case 19:
      burn_time = slot->time_left;
      if (burn_time <= 0) {
        FreeSlot(slot_index);
        vertex_picks = (int *)*(int *)((int)sprites + slot_index * 4);
        if (vertex_picks != NULL) {
          operator delete((void *)(int)vertex_picks);
          *(int *)((int)sprites + slot_index * 4) = 0;
        }
      } else {
        if ((70 - burn_time) % 3 != 0) {
          burn_counter = slot->time_left;
          if (burn_counter != 70) {
            small_index = 0;
            if ((69 - burn_time) % 3 == 0) {
              for (i = 0; i < slot->owner->unknown_1ec >> 1; i = (i + 1) & 255) {
                position.Copy2(
                    (Vec3 *)&slot->owner->unknown_1e8[*(int *)(*(int *)((int)sprites + slot_index * 4) + i * 4)]);
                position.y -= 0x20000;
                frame_args.x = 234;
                SetQuadTextureRect(particle_quad, 0, 215, 42, frame_args.x);
                direction.z = (int)GetApp()->game->level->camera->UpdateRoll();
                flicker_pitch =
                    (CameraNode *)((int)((PlayerCamera *)GetApp()->game->level->camera)->GetPitch() + 0xa0000);
                ((Sprite *)particle_quad)
                    ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, flicker_pitch,
                                  (char *)direction.z);
                particle_quad->SetScale(0x40000, 0x30000, 0x40000);
                particle_quad->SetTranslation(position.x, position.y, position.z);
                particle_quad->Render();
              }
            } else {
              for (; small_index < slot->owner->unknown_1ec >> 1; small_index = (small_index + 1) & 255) {
                position.Copy2((Vec3 *)&slot->owner
                                   ->unknown_1e8[*(int *)(*(int *)((int)sprites + slot_index * 4) + small_index * 4)]);
                position.y -= 0x20000;
                frame_args.x = 250;
                SetQuadTextureRect(particle_quad, 0, 235, 42, frame_args.x);
                direction.z = (int)GetApp()->game->level->camera->UpdateRoll();
                small_pitch =
                    (CameraNode *)((int)((PlayerCamera *)GetApp()->game->level->camera)->GetPitch() + 0xa0000);
                ((Sprite *)particle_quad)
                    ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, small_pitch, (char *)direction.z);
                particle_quad->SetScale(0x50000, 0x30000, 0x50000);
                particle_quad->SetTranslation(position.x, position.y, position.z);
                particle_quad->Render();
              }
            }
            slot->time_left = *(unsigned short *)&slot->time_left - 1;
            goto next_step_8;
          }
        }
        if (*(unsigned short *)&slot->time_left == 70) {
          old_picks = (int *)*(int *)((int)sprites + slot_index * 4);
          if (old_picks != NULL) {
            operator delete((void *)(int)old_picks);
            *(int *)((int)sprites + slot_index * 4) = 0;
          }
          *(int *)((int)sprites + slot_index * 4) = (int)operator new[]((slot->owner->unknown_1ec >> 1) * 4);
        }
        pick_index = 0;
        for (;;) {
          burn_target = slot->owner;
          if (pick_index >= burn_target->unknown_1ec >> 1) {
            break;
          }
          *(int *)(*(int *)((int)sprites + slot_index * 4) + pick_index * 4) =
              RandomFixedInRange(0, burn_target->unknown_1ec * 0x10000) >> 16;
          position.Copy2(
              (Vec3 *)&slot->owner->unknown_1e8[*(int *)(*(int *)((int)sprites + slot_index * 4) + pick_index * 4)]);
          position.y -= 0x20000;
          frame_args.x = 210;
          SetQuadTextureRect(particle_quad, 0, 197, 42, frame_args.x);
          direction.z = (int)GetApp()->game->level->camera->UpdateRoll();
          first_pitch = (CameraNode *)((int)((PlayerCamera *)GetApp()->game->level->camera)->GetPitch() + 0xa0000);
          ((Sprite *)particle_quad)
              ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, first_pitch, (char *)direction.z);
          particle_quad->SetScale(0x30000, 0x30000, 0x30000);
          particle_quad->SetTranslation(position.x, position.y, position.z);
          particle_quad->Render();
          pick_index = (pick_index + 1) & 255;
        }
        slot->time_left = *(unsigned short *)&slot->time_left - 1;
      }
      goto next_step_8;
    case 4:
      muzzle_time = slot->time_left;
      if (muzzle_time > 0) {
        if ((muzzle_time & 3) == 0) {
          if (*(unsigned short *)&slot->time_left != 8) {
            muzzle_first_x = 0x80000;
            muzzle_first_y = 0x80000;
            muzzle_first_z = 0x80000;
          } else {
            muzzle_first_x = 0xd0000;
            muzzle_first_y = 0xd0000;
            muzzle_first_z = 0xd0000;
          }
          particle_quad->SetScale(muzzle_first_x, muzzle_first_y, muzzle_first_z);
          frame_args.x = 106;
          muzzle_quad = particle_quad;
          muzzle_left = 83;
          muzzle_top = 62;
          muzzle_right = 124;
          SetQuadTextureRect(muzzle_quad, muzzle_left, muzzle_top, muzzle_right, frame_args.x);
        } else {
          muzzle_phase = muzzle_time & -2147483645;
          if (muzzle_phase == 1) {
            muzzle_counter = slot->time_left;
            if (muzzle_counter == 7) {
              muzzle_scale_quad = particle_quad;
              muzzle_second_x = 0xb0000;
              muzzle_second_y = 0xb0000;
              muzzle_second_z = 0xb0000;
            } else {
              muzzle_scale_quad = particle_quad;
              if (muzzle_counter != 5) {
                muzzle_second_x = 0x50000;
                muzzle_second_y = 0x50000;
                muzzle_second_z = 0x50000;
              } else {
                muzzle_second_x = 0x80000;
                muzzle_second_y = 0x80000;
                muzzle_second_z = 0x80000;
              }
            }
            muzzle_scale_quad->SetScale(muzzle_second_x, muzzle_second_y, muzzle_second_z);
            frame_args.x = 106;
            muzzle_quad = particle_quad;
            muzzle_left = 126;
            muzzle_top = 62;
            muzzle_right = 165;
            SetQuadTextureRect(muzzle_quad, muzzle_left, muzzle_top, muzzle_right, frame_args.x);
          } else if (muzzle_phase == 2) {
            if (*(unsigned short *)&slot->time_left != 6) {
              muzzle_third_x = 0x70000;
              muzzle_third_y = 0x70000;
              muzzle_third_z = 0x70000;
            } else {
              muzzle_third_x = 0x90000;
              muzzle_third_y = 0x90000;
              muzzle_third_z = 0x90000;
            }
            particle_quad->SetScale(muzzle_third_x, muzzle_third_y, muzzle_third_z);
            frame_args.x = 106;
            muzzle_quad = particle_quad;
            muzzle_left = 173;
            muzzle_top = 57;
            muzzle_right = 207;
            SetQuadTextureRect(muzzle_quad, muzzle_left, muzzle_top, muzzle_right, frame_args.x);
          } else if (muzzle_phase == 3) {
            particle_quad->SetScale(0x80000, 0x80000, 0x80000);
            frame_args.x = 106;
            muzzle_quad = particle_quad;
            muzzle_left = 215;
            muzzle_top = 57;
            muzzle_right = 251;
            SetQuadTextureRect(muzzle_quad, muzzle_left, muzzle_top, muzzle_right, frame_args.x);
          }
        }
        particle_quad->SetTranslation(slot->position.x, slot->position.y, slot->position.z);
        muzzle_roll = GetApp()->game->level->camera->UpdateRoll();
        muzzle_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
        ((Sprite *)particle_quad)
            ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, muzzle_pitch, muzzle_roll);
        particle_quad->Render();
        slot->time_left = *(unsigned short *)&slot->time_left - 1;
      } else {
        goto next_step;
      }
      goto next_step_8;
    case 14:
      burst_time = slot->time_left;
      if (burst_time > 0) {
        burst_phase = burst_time % 6;
        if (burst_phase == 0) {
          particle_quad->SetScale(0xa0000, 0xa0000, 0xa0000);
          frame_args.x = 55;
          burst_quad = particle_quad;
          burst_left = 0;
          burst_top = 16;
          burst_right = 50;
          SetQuadTextureRect(burst_quad, burst_left, burst_top, burst_right, frame_args.x);
        } else if (burst_phase == 1) {
          particle_quad->SetScale(0xa0000, 0xa0000, 0xa0000);
          frame_args.x = 55;
          burst_quad = particle_quad;
          burst_left = 51;
          burst_top = 16;
          burst_right = 101;
          SetQuadTextureRect(burst_quad, burst_left, burst_top, burst_right, frame_args.x);
        } else if (burst_phase == 2) {
          burst_scale_quad = particle_quad;
          burst_scale_x = 0xa0000;
          burst_scale_y = 0xa0000;
          burst_scale_z = 0xa0000;
        next_step_4:;
          burst_scale_quad->SetScale(burst_scale_x, burst_scale_y, burst_scale_z);
          frame_args.x = 55;
          burst_quad = particle_quad;
          burst_left = 102;
          burst_top = 16;
          burst_right = 153;
          SetQuadTextureRect(burst_quad, burst_left, burst_top, burst_right, frame_args.x);
        } else {
          if (burst_phase == 3) {
            burst_scale_quad = particle_quad;
            burst_scale_x = 0xc0000;
            burst_scale_y = 0xc0000;
            burst_scale_z = 0xc0000;
            goto next_step_4;
          }
          if (burst_phase == 4) {
            particle_quad->SetScale(0xa0000, 0xa0000, 0xa0000);
            frame_args.x = 55;
            burst_quad = particle_quad;
            burst_left = 154;
            burst_top = 5;
            burst_right = 204;
            SetQuadTextureRect(burst_quad, burst_left, burst_top, burst_right, frame_args.x);
          } else if (burst_phase == 5) {
            particle_quad->SetScale(0xa0000, 0xa0000, 0xa0000);
            frame_args.x = 55;
            SetQuadTextureRect(particle_quad, 205, 16, 251, frame_args.x);
            burst_target = slot->owner;
            if (burst_target != NULL && burst_target->bone_index == 30 && burst_target->animated_model_2 != NULL) {
              burst_target->animated_model_2->ResumeAnimation(1, 0);
            }
          }
        }
        particle_quad->blend_mode = 1;
        helpers3 = (BrewHelpers *)GET_HELPER();
        if (slot->time_left % 6 == 3) {
          burst_roll = helpers3->GetAppInstance()->game->level->camera->UpdateRoll();
          burst_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
          burst_yaw = GetApp()->game->level->camera->GetYaw() - 0xb40000;
        } else {
          burst_roll = helpers3->GetAppInstance()->game->level->camera->UpdateRoll();
          burst_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
          burst_yaw = GetApp()->game->level->camera->GetYaw();
        }
        ((Sprite *)particle_quad)->SetPosition(burst_yaw, burst_pitch, burst_roll);
        particle_quad->SetTranslation(slot->position.x, slot->position.y, slot->position.z);
        particle_quad->Render();
        slot->time_left = *(unsigned short *)&slot->time_left - 1;
      } else {
        goto next_step;
      }
      goto next_step_8;
    case 29:
      bolt_time = slot->time_left;
      if (bolt_time > 0) {
        bolt_phase = bolt_time % 6;
        if (bolt_phase == 0) {
          particle_quad->SetScale(0x280000, 0x280000, 0x280000);
          frame_args.x = 55;
          bolt_quad = particle_quad;
          bolt_left = 0;
          bolt_top = 16;
          bolt_right = 50;
          SetQuadTextureRect(bolt_quad, bolt_left, bolt_top, bolt_right, frame_args.x);
        } else if (bolt_phase == 1) {
          particle_quad->SetScale(0x280000, 0x280000, 0x280000);
          frame_args.x = 55;
          bolt_quad = particle_quad;
          bolt_left = 51;
          bolt_top = 16;
          bolt_right = 101;
          SetQuadTextureRect(bolt_quad, bolt_left, bolt_top, bolt_right, frame_args.x);
        } else if (bolt_phase == 2) {
          bolt_scale_x = 0x280000;
          bolt_scale_y = 0x280000;
          bolt_scale_z = 0x280000;
        next_step_5:;
          particle_quad->SetScale(bolt_scale_x, bolt_scale_y, bolt_scale_z);
          frame_args.x = 55;
          bolt_quad = particle_quad;
          bolt_left = 102;
          bolt_top = 16;
          bolt_right = 153;
          SetQuadTextureRect(bolt_quad, bolt_left, bolt_top, bolt_right, frame_args.x);
        } else {
          if (bolt_phase == 3) {
            bolt_scale_x = 0x300000;
            bolt_scale_y = 0x300000;
            bolt_scale_z = 0x300000;
            goto next_step_5;
          }
          if (bolt_phase == 4) {
            particle_quad->SetScale(0x280000, 0x280000, 0x280000);
            frame_args.x = 55;
            bolt_quad = particle_quad;
            bolt_left = 154;
            bolt_top = 5;
            bolt_right = 204;
            SetQuadTextureRect(bolt_quad, bolt_left, bolt_top, bolt_right, frame_args.x);
          } else if (bolt_phase == 5) {
            particle_quad->SetScale(0x280000, 0x280000, 0x280000);
            frame_args.x = 55;
            SetQuadTextureRect(particle_quad, 205, 16, 251, frame_args.x);
            bolt_target = slot->owner;
            if (bolt_target != NULL && bolt_target->bone_index == 30 && bolt_target->animated_model_2 != NULL) {
              bolt_target->animated_model_2->ResumeAnimation(1, 0);
            }
          }
        }
        particle_quad->blend_mode = 1;
        helpers = (BrewHelpers *)GET_HELPER();
        if (slot->time_left % 6 == 3) {
          bolt_roll = helpers->GetAppInstance()->game->level->camera->UpdateRoll();
          bolt_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
          bolt_yaw = GetApp()->game->level->camera->GetYaw() - 0xb40000;
        } else {
          bolt_roll = helpers->GetAppInstance()->game->level->camera->UpdateRoll();
          bolt_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
          bolt_yaw = GetApp()->game->level->camera->GetYaw();
        }
        ((Sprite *)particle_quad)->SetPosition(bolt_yaw, bolt_pitch, bolt_roll);
        particle_quad->SetTranslation(slot->position.x, slot->position.y, slot->position.z);
        particle_quad->Render();
        slot->time_left = *(unsigned short *)&slot->time_left - 1;
      } else {
        goto next_step;
      }
      goto next_step_8;
    case 28:
      if (slot->time_left <= 0 && GetApp()->game->level_number != 0) {
        if (slot->owner != NULL) {
          GetApp()->game->level->collision->RemoveFromSector((Entity *)slot->owner);
          vanishing_target = slot->owner;
          if (vanishing_target != NULL) {
            removed_target = vanishing_target;
            VCALL(removed_target, OBJECT_DESTROY)(removed_target, 1);
          next_step_6:;
            slot->owner = NULL;
          }
        }
        goto next_step;
      }
      if (slot->owner->unknown_3c != 0) {
        sparkle_time0 = slot->time_left;
        if (AbsInt(sparkle_time0 - ((int)(sparkle_time0 + ((unsigned int)(sparkle_time0 >> 31) >> 29)) >> 3) * 8) !=
            0) {
          sparkle_time1 = slot->time_left;
          if (AbsInt(sparkle_time1 - ((int)(sparkle_time1 + ((unsigned int)(sparkle_time1 >> 31) >> 29)) >> 3) * 8) !=
              1) {
            sparkle_time2 = slot->time_left;
            if (AbsInt(sparkle_time2 - ((int)(sparkle_time2 + ((unsigned int)(sparkle_time2 >> 31) >> 29)) >> 3) * 8) !=
                2) {
              sparkle_time3 = slot->time_left;
              if (AbsInt(sparkle_time3 -
                         ((int)(sparkle_time3 + ((unsigned int)(sparkle_time3 >> 31) >> 29)) >> 3) * 8) != 3) {
                sparkle_time4 = slot->time_left;
                if (AbsInt(sparkle_time4 -
                           ((int)(sparkle_time4 + ((unsigned int)(sparkle_time4 >> 31) >> 29)) >> 3) * 8) != 4) {
                  sparkle_time5 = slot->time_left;
                  if (AbsInt(sparkle_time5 -
                             ((int)(sparkle_time5 + ((unsigned int)(sparkle_time5 >> 31) >> 29)) >> 3) * 8) != 5) {
                    sparkle_time6 = slot->time_left;
                    if (AbsInt(sparkle_time6 -
                               ((int)(sparkle_time6 + ((unsigned int)(sparkle_time6 >> 31) >> 29)) >> 3) * 8) != 6) {
                      sparkle_time7 = slot->time_left;
                      if (AbsInt(sparkle_time7 -
                                 ((int)(sparkle_time7 + ((unsigned int)(sparkle_time7 >> 31) >> 29)) >> 3) * 8) != 7) {
                        goto next_step_7;
                      }
                    }
                    particle_quad->SetScale(0xa0000, 0x80000, 0xa0000);
                    frame_args.x = 255;
                    sparkle_quad = particle_quad;
                    sparkle_left = 201;
                    sparkle_right = 255;
                    SetQuadTextureRect(sparkle_quad, sparkle_left, 226, sparkle_right, frame_args.x);
                    goto next_step_7;
                  }
                }
                particle_quad->SetScale(0xa0000, 0x80000, 0xa0000);
                frame_args.x = 255;
                sparkle_quad = particle_quad;
                sparkle_left = 150;
                sparkle_right = 200;
                SetQuadTextureRect(sparkle_quad, sparkle_left, 226, sparkle_right, frame_args.x);
                goto next_step_7;
              }
            }
            particle_quad->SetScale(0xa0000, 0x80000, 0xa0000);
            frame_args.x = 255;
            sparkle_quad = particle_quad;
            sparkle_left = 100;
            sparkle_right = 150;
            SetQuadTextureRect(sparkle_quad, sparkle_left, 226, sparkle_right, frame_args.x);
            goto next_step_7;
          }
        }
        particle_quad->SetScale(0xa0000, 0x80000, 0xa0000);
        frame_args.x = 255;
        sparkle_quad = particle_quad;
        sparkle_left = 50;
        sparkle_right = 100;
        SetQuadTextureRect(sparkle_quad, sparkle_left, 226, sparkle_right, frame_args.x);
      next_step_7:;
        particle_quad->blend_mode = 1;
        sparkle_roll = GetApp()->game->level->camera->UpdateRoll();
        sparkle_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
        ((Sprite *)particle_quad)->SetPosition(GetApp()->game->level->camera->GetYaw(), sparkle_pitch, sparkle_roll);
        particle_quad->SetTranslation(slot->position.x, slot->position.y + 0x60000, slot->position.z);
        particle_quad->Render();
        slot->time_left = *(unsigned short *)&slot->time_left - 1;
      }
      goto next_step_8;
    case 5:
      if (slot->time_left <= 0 && GetApp()->game->level_number != 0 && GetApp()->game->level_number != 6) {
        if (slot->owner != NULL) {
          GetApp()->game->level->collision->RemoveFromSector((Entity *)slot->owner);
          dropped_target = slot->owner;
          if (dropped_target != NULL) {
            dropped_virtual = dropped_target;
            VCALL(dropped_virtual, OBJECT_DESTROY)(dropped_virtual, 1);
            goto next_step_6;
          }
        }
        goto next_step;
      }
      if (slot->owner->unknown_3c != 0) {
        if (AbsInt(slot->time_left % 6) == 0) {
          particle_quad->SetScale(0xa0000, 0x120000, 0xa0000);
          frame_args.x = 106;
          stream_quad = particle_quad;
          stream_left = 0;
          stream_right = 41;
        } else if (AbsInt(slot->time_left % 6) == 1) {
          particle_quad->SetScale(0xa0000, 0x120000, 0xa0000);
          frame_args.x = 106;
          stream_quad = particle_quad;
          stream_left = 42;
          stream_right = 84;
        } else if (AbsInt(slot->time_left % 6) == 2) {
          particle_quad->SetScale(0xa0000, 0x120000, 0xa0000);
          frame_args.x = 106;
          stream_quad = particle_quad;
          stream_left = 84;
          stream_right = 125;
        } else if (AbsInt(slot->time_left % 6) == 3) {
          particle_quad->SetScale(0xa0000, 0x120000, 0xa0000);
          frame_args.x = 106;
          stream_quad = particle_quad;
          stream_left = 126;
          stream_right = 167;
        } else if (AbsInt(slot->time_left % 6) == 4) {
          particle_quad->SetScale(0xa0000, 0x120000, 0xa0000);
          frame_args.x = 106;
          stream_quad = particle_quad;
          stream_left = 172;
          stream_right = 209;
        } else {
          particle_quad->SetScale(0xa0000, 0x120000, 0xa0000);
          frame_args.x = 106;
          stream_quad = particle_quad;
          stream_left = 215;
          stream_right = 252;
        }
        SetQuadTextureRect(stream_quad, stream_left, 57, stream_right, frame_args.x);
        particle_quad->blend_mode = 1;
        stream_roll = GetApp()->game->level->camera->UpdateRoll();
        stream_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
        ((Sprite *)particle_quad)
            ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, stream_pitch, stream_roll);
        particle_quad->SetTranslation(slot->position.x, slot->position.y, slot->position.z);
        particle_quad->Render();
      }
      slot->time_left = *(unsigned short *)&slot->time_left - 1;
      goto next_step_8;
    case 3:
      shell_time = slot->time_left;
      if (shell_time <= 0) {
        shell_target = slot->owner;
        if (shell_target != NULL) {
          if (shell_target->one == 0) {
            target_kind = shell_target->bone_index - 2;
            if (target_kind <= 14) {
              shell_damage = 15;
              switch (target_kind) {
              case 0:
                shell_damage = AT(unsigned char, GetApp()->game->level->values, 81);
                break;
              case 2:
                shell_damage = AT(unsigned char, GetApp()->game->level->values, 123);
                break;
              case 4:
                shell_damage = AT(unsigned char, GetApp()->game->level->values, 102);
                break;
              case 3:
                shell_damage = AT(unsigned char, GetApp()->game->level->values, 144);
                break;
              case 8:
                shell_damage = AT(unsigned char, GetApp()->game->level->values, 165);
                break;
              case 9:
                app9 = GetApp();
                shell_damage = AT(unsigned char, app9->game->level->values, 186);
                break;
              case 12:
                shell_damage = AT(unsigned char, GetApp()->game->level->values, 18);
                break;
              case 14:
                shell_damage = AT(unsigned char, GetApp()->game->level->values, 39);
                break;
              case 13:
                shell_splicer_kind = shell_target->splicer_kind;
                helpers4 = (BrewHelpers *)GET_HELPER();
                if (shell_splicer_kind == 4) {
                  app9 = helpers4->GetAppInstance();
                  shell_damage = AT(unsigned char, app9->game->level->values, 186);
                } else {
                  shell_damage = AT(unsigned char, helpers4->GetAppInstance()->game->level->values, 60);
                }
              case 1:
              case 5:
              case 6:
              case 7:
              case 10:
              case 11:
                break;
              }
            } else {
              shell_damage = 15;
            }
            burst_type = 19;
            burst_owner = GetApp()->game->level->effects;
            position.x = 0;
            position.y = 0;
            position.z = 0;
            burst_victim = slot->owner;
            burst_damage = shell_damage;
            spawn_position = &position;
            burst_owner->Add(burst_type, spawn_position, burst_damage, (Entity *)burst_victim);
          }
        } else {
          burst_victim = NULL;
          spawn_position = &slot->position;
          burst_owner = GetApp()->game->level->effects;
          burst_type = 6;
          burst_damage = 8;
          burst_owner->Add(burst_type, spawn_position, burst_damage, (Entity *)burst_victim);
        }
        goto next_step;
      }
      if (shell_time <= 3) {
        shell_size = (char *)((10 - (3 - shell_time) * 2) << 16);
        particle_quad->SetScale((int)shell_size, (int)shell_size, (int)shell_size);
        frame_args.x = 184;
        SetQuadTextureRect(particle_quad, 10, 157, 38, frame_args.x);
      }
      shell_roll = GetApp()->game->level->camera->UpdateRoll();
      shell_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
      ((Sprite *)particle_quad)
          ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, shell_pitch, shell_roll);
      if (slot->owner == NULL) {
        shell_x = slot->position.x;
        shell_y = (char *)slot->position.y;
        shell_z = slot->position.z;
      } else {
        shell_body_x = slot->owner;
        shell_virtual_x = shell_body_x;
        GET_POSITION(shell_virtual_x, (Vec3 *)&target_transform);
        shell_z = damage;
        shell_body_z = slot->owner;
        shell_virtual_z = shell_body_z;
        GET_POSITION(shell_virtual_z, &direction);
        shell_body_height = slot->owner;
        shell_y = (char *)(direction.y + (shell_body_height->unknown_90 >> 1));
        shell_virtual_height = shell_body_height;
        GET_POSITION(shell_virtual_height, &position);
        shell_x = position.x;
      }
      shell_quad = particle_quad;
      shell_quad->SetTranslation(shell_x, (int)shell_y, shell_z);
      particle_quad->Render();
      slot->time_left = *(unsigned short *)&slot->time_left - 1;
      goto next_step_8;
    case 7:
      if (slot->time_left > 0) {
        hit_time = slot->time_left;
        if (hit_time == 2) {
          frame_args.x = 157;
          SetQuadTextureRect(particle_quad, 150, 110, 200, frame_args.x);
          hit_quad = particle_quad;
          hit_scale_x = 0x40000;
          hit_scale_y = 0x40000;
          hit_scale_z = 0x40000;
          hit_quad->SetScale(hit_scale_x, hit_scale_y, hit_scale_z);
        } else if (hit_time == 1) {
          frame_args.x = 157;
          SetQuadTextureRect(particle_quad, 201, 110, 255, frame_args.x);
          hit_quad = particle_quad;
          hit_scale_x = 0x80000;
          hit_scale_y = 0x80000;
          hit_scale_z = 0x80000;
          hit_quad->SetScale(hit_scale_x, hit_scale_y, hit_scale_z);
        }
        hit_roll = GetApp()->game->level->camera->UpdateRoll();
        roll_jitter = RandomFixedInRange(0xa0000, 0x320000);
        hit_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
        ((Sprite *)particle_quad)
            ->SetPosition(GetApp()->game->level->camera->GetYaw(), hit_pitch, &hit_roll[roll_jitter]);
        particle_quad->SetTranslation(slot->position.x, slot->position.y, slot->position.z);
        particle_quad->Render();
        slot->time_left = *(unsigned short *)&slot->time_left - 1;
      } else {
        goto next_step;
      }
      goto next_step_8;
    case 6:
      if (slot->time_left > 0) {
        particle_quad->SetScale(0x40000, 0x40000, 0x40000);
        dust_time = slot->time_left;
        if (dust_time == 3) {
          frame_args.x = 150;
          dust_quad = particle_quad;
          dust_left = 0;
          dust_right = 50;
          SetQuadTextureRect(dust_quad, dust_left, 110, dust_right, frame_args.x);
        } else if (dust_time == 2) {
          frame_args.x = 150;
          SetQuadTextureRect(particle_quad, 50, 110, 100, frame_args.x);
          particle_quad->SetScale(0x60000, 0x60000, 0x60000);
        } else {
          frame_args.x = 150;
          dust_quad = particle_quad;
          dust_left = 100;
          dust_right = 150;
          SetQuadTextureRect(dust_quad, dust_left, 110, dust_right, frame_args.x);
        }
        dust_roll = GetApp()->game->level->camera->UpdateRoll();
        dust_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
        ((Sprite *)particle_quad)
            ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, dust_pitch, dust_roll);
        particle_quad->SetTranslation(slot->position.x, slot->position.y, slot->position.z);
        particle_quad->Render();
        slot->time_left = *(unsigned short *)&slot->time_left - 1;
      } else {
        goto next_step;
      }
      goto next_step_8;
    case 8:
      if (slot->time_left > 0) {
        particle_quad->SetScale(0x70000, 0x70000, 0x70000);
        puff_time = slot->time_left;
        if (puff_time == 3) {
          frame_args.x = 150;
          puff_quad = particle_quad;
          puff_left = 0;
          puff_right = 50;
          SetQuadTextureRect(puff_quad, puff_left, 110, puff_right, frame_args.x);
        } else if (puff_time == 2) {
          frame_args.x = 150;
          SetQuadTextureRect(particle_quad, 50, 110, 100, frame_args.x);
          particle_quad->SetScale(0x50000, 0x50000, 0x50000);
        } else {
          frame_args.x = 150;
          puff_quad = particle_quad;
          puff_left = 100;
          puff_right = 150;
          SetQuadTextureRect(puff_quad, puff_left, 110, puff_right, frame_args.x);
        }
        puff_roll = GetApp()->game->level->camera->UpdateRoll();
        puff_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
        ((Sprite *)particle_quad)
            ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, puff_pitch, puff_roll);
        particle_quad->SetTranslation(slot->position.x, slot->position.y, slot->position.z);
        particle_quad->Render();
        slot->time_left = *(unsigned short *)&slot->time_left - 1;
        goto next_step_8;
      }
      FreeSlot(slot_index);
      return;
    case 9:
      if (slot->time_left > 0) {
        attached_target = slot->owner;
        if (attached_target->bone_index == 16) {
          attached_x = attached_target->animated_model_4->GetBone(slot->position.x)->world_x;
          attached_y = slot->owner->animated_model_4->GetBone(slot->position.x)->world_y;
          attached_bone = slot->position.x;
          attached_skeleton = slot->owner->animated_model_4;
        } else {
          attached_x = attached_target->animated_model_3->GetBone(slot->position.x)->world_x;
          attached_y = slot->owner->animated_model_3->GetBone(slot->position.x)->world_y;
          attached_bone = slot->position.x;
          attached_skeleton = slot->owner->animated_model_3;
        }
        position.z = attached_skeleton->GetBone(attached_bone)->world_z;
        particle_quad->SetScale(0x30000, 0x30000, 0x30000);
        frame_args.x = 203;
        SetQuadTextureRect(particle_quad, 94, 165, 130, frame_args.x);
        position.y = (int)GetApp()->game->level->camera->UpdateRoll();
        position.x = (int)((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
        ((Sprite *)particle_quad)
            ->SetPosition(GetApp()->game->level->camera->GetYaw(), (CameraNode *)position.x, (char *)position.y);
        particle_quad->SetTranslation(attached_x, attached_y + 0x10000, position.z);
        particle_quad->Render();
        slot->time_left = *(unsigned short *)&slot->time_left - 1;
      } else {
        goto next_step;
      }
      goto next_step_8;
    case 10:
      if (slot->time_left > 0) {
        frame_args.x = 199;
        SetQuadTextureRect(particle_quad, 90, 168, 134, frame_args.x);
        mist_roll = GetApp()->game->level->camera->UpdateRoll();
        mist_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
        ((Sprite *)particle_quad)
            ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, mist_pitch, mist_roll);
        particle_quad->SetScale(0x1c000, 0x1c000, 0x1c000);
        particle_quad->SetTranslation(slot->position.x, slot->position.y, slot->position.z);
        particle_quad->Render();
        slot->time_left = *(unsigned short *)&slot->time_left - 1;
      } else {
        goto next_step;
      }
      goto next_step_8;
    case 21:
      if (slot->time_left > 0) {
        frame_args.x = 199;
        SetQuadTextureRect(particle_quad, 90, 168, 134, frame_args.x);
        position.z = (int)GetApp()->game->level->camera->UpdateRoll();
        carried_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
        ((Sprite *)particle_quad)
            ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, carried_pitch, (char *)position.z);
        particle_quad->SetScale(49152, 49152, 49152);
        carried_owner = slot->owner;
        carried_virtual = carried_owner;
        GET_POSITION(carried_virtual, &position);
        Entity_GetFacing(&direction, (Entity *)slot->owner);
        position.x += ((direction.x >> 6) * 2048 >> 10) * 64;
        Entity_GetFacing(&direction, (Entity *)slot->owner);
        position.y += ((direction.y >> 6) * 2048 >> 10) * 64;
        Entity_GetFacing(&direction, (Entity *)slot->owner);
        carried_z = position.z + ((direction.z >> 6) * 2048 >> 10) * 64;
        position.z = carried_z;
        particle_quad->SetTranslation(position.x, position.y + 0x30000, carried_z);
        particle_quad->Render();
        slot->time_left = *(unsigned short *)&slot->time_left - 1;
      } else {
        goto next_step;
      }
      goto next_step_8;
    case 22:
      if (slot->time_left > 0) {
        frame_args.x = 199;
        SetQuadTextureRect(particle_quad, 90, 168, 134, frame_args.x);
        position.z = (int)GetApp()->game->level->camera->UpdateRoll();
        fixed_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
        ((Sprite *)particle_quad)
            ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, fixed_pitch, (char *)position.z);
        particle_quad->SetScale(49152, 49152, 49152);
        particle_quad->SetTranslation(slot->position.x, slot->position.y + 0x30000, slot->position.z);
        particle_quad->Render();
        slot->time_left = *(unsigned short *)&slot->time_left - 1;
      } else {
        goto next_step;
      }
      goto next_step_8;
    case 27:
      water_time = *(unsigned short *)&slot->time_left - 1;
      slot->time_left = water_time;
      water_spark_list = water_sparks;
      if ((short)water_time <= 0) {
        (*water_spark_list)->time_left = 0;
        goto next_step;
      }
      VCALL((*water_spark_list)->spark, 44)((*water_spark_list)->spark, &slot->position);
      spark_model = (Model *)(*water_sparks)->spark;
      spark_model->scale_x = 0x30000;
      spark_model->scale_y = 0x30000;
      spark_model->scale_z = 0x30000;
      spark_draw = (Model *)(*water_sparks)->spark;
      spark_roll = GetApp()->game->level->camera->UpdateRoll();
      spark_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
      spark_draw->SetRotation(GetApp()->game->level->camera->GetYaw(), (int)spark_pitch, (int)spark_roll);
      VCALL((*water_sparks)->spark, 20)((*water_sparks)->spark, 0, 1);
      app = GetApp();
      app->game->renderer->DrawModel((Model *)(*water_sparks)->spark, 1);
      goto next_step_8;
    case 18:
      water_bolt_time = *(unsigned short *)&slot->time_left - 1;
      slot->time_left = water_bolt_time;
      water_target = slot->owner;
      if (water_target->target_dead == 0) {
        water_target_gone = water_target->water_target_gone;
        if (water_target_gone == 0) {
          water_player = player;
          player_gone = water_player->player_gone;
          if (player_gone == 0 && ((int)water_target != (int)water_player || (short)water_bolt_time > 0)) {
            water_body = slot->owner;
            water_virtual = water_body;
            GET_POSITION(water_virtual, &position);
            ((Vec3 *)&(*water_bolts)->unknown_0[17])->Copy2(&position);
            water_height = &(*water_bolts)->unknown_0[18];
            if ((int)slot->owner == (int)player) {
              water_new_height = *water_height + 0x90000;
            } else {
              water_new_height = *water_height + 0x28000;
            }
            *water_height = water_new_height;
            VCALL((*water_bolts)->unknown_0, 20)((*water_bolts)->unknown_0, 0, 1);
            app6 = GetApp();
            app6->game->renderer->DrawModel((Model *)(*water_bolts)->unknown_0, 1);
            goto next_step_8;
          }
        }
      }
      AT(int, *water_bolts, 12) = 0;
      goto next_step;
    case 26:
      big_daddy_list = big_daddy_shocks;
      big_daddy_wanted = slot->model;
      list_index = 0;
      do {
        if (big_daddy_list[list_index] != big_daddy_wanted) {
          list_index = (short)(list_index + 1);
          continue;
        }
        break;
      } while (list_index < 1);
      list_index = 1;
      if (list_index < 1) {
        big_daddy_timer = &big_daddy_list[list_index]->time_left;
        (*big_daddy_timer)--;
        big_daddy_owner = slot->owner;
        if (big_daddy_owner->water_target_gone == 0) {
          big_daddy_dead = big_daddy_owner->target_dead;
          if (big_daddy_dead == 0 && big_daddy_owner->unknown_84 != 0 && player->player_gone == 0) {
            big_daddy_shocks[list_index]->model->SetAnimationSpeed(1);
            big_daddy_body = slot->owner;
            big_daddy_virtual = big_daddy_body;
            GET_POSITION(big_daddy_virtual, &position);
            ((Vec3 *)&big_daddy_shocks[list_index]->model->position)->Copy2(&position);
            big_daddy_entry = big_daddy_shocks[list_index];
            big_daddy_entry->model->Update(0, 1);
            app2 = GetApp();
            app2->game->renderer->DrawScaledModel(big_daddy_shocks[list_index]->model, 1);
            goto next_step_8;
          }
        }
        big_daddy_shocks[list_index]->time_left = 0;
        FreeSlot(slot_index);
        freed_list = big_daddy_shocks;
        freed_list[list_index]->is_free = 1;
      }
      goto next_step_8;
    case 15:
      splicer_list = splicer_shocks;
      splicer_wanted = slot->model;
      list_index = 0;
      do {
        if (splicer_list[list_index] != splicer_wanted) {
          list_index = (short)(list_index + 1);
          continue;
        }
        break;
      } while (list_index < 3);
      list_index = 3;
      if (list_index < 3) {
        splicer_timer = &splicer_list[list_index]->time_left;
        (*splicer_timer)--;
        splicer_owner = slot->owner;
        if (splicer_owner->water_target_gone == 0) {
          splicer_dead = splicer_owner->target_dead;
          if (splicer_dead == 0 && splicer_owner->unknown_84 != 0 && player->player_gone == 0) {
            splicer_shocks[list_index]->model->SetAnimationSpeed(1);
            splicer_body = slot->owner;
            splicer_virtual = splicer_body;
            GET_POSITION(splicer_virtual, &position);
            ((Vec3 *)&splicer_shocks[list_index]->model->position)->Copy2(&position);
            splicer_entry = splicer_shocks[list_index];
            splicer_entry->model->Update(0, 1);
            app8 = GetApp();
            app8->game->renderer->DrawScaledModel(splicer_shocks[list_index]->model, 1);
            goto next_step_8;
          }
        }
        splicer_shocks[list_index]->time_left = 0;
        FreeSlot(slot_index);
        freed_list = splicer_shocks;
        freed_list[list_index]->is_free = 1;
      }
      goto next_step_8;
    case 23:
      turret_list = turret_shocks;
      turret_wanted = slot->model;
      list_index = 0;
      do {
        if (turret_list[list_index] != turret_wanted) {
          list_index = (short)(list_index + 1);
          continue;
        }
        break;
      } while (list_index < 2);
      list_index = 2;
      if (list_index < 2) {
        turret_timer = &turret_list[list_index]->time_left;
        (*turret_timer)--;
        turret_owner = slot->owner;
        if (turret_owner->water_target_gone != 0 || turret_owner->unknown_84 == 0 || player->player_gone != 0) {
          turret_shocks[list_index]->time_left = 0;
          FreeSlot(slot_index);
          freed_list = turret_shocks;
          freed_list[list_index]->is_free = 1;
        } else {
          position.x = slot->owner->animated_model->GetBone(0)->world_x;
          position.y = slot->owner->animated_model->GetBone(0)->world_y;
          position.z = slot->owner->animated_model->GetBone(0)->world_z;
          ((Vec3 *)&turret_shocks[list_index]->model->position)->Copy2(&position);
          turret_entry = turret_shocks[list_index];
          turret_entry->model->Update(0, 1);
          app5 = GetApp();
          app5->game->renderer->DrawScaledModel(turret_shocks[list_index]->model, 1);
        }
      }
      goto next_step_8;
    case 24:
      bot_list = bot_shocks;
      bot_wanted = slot->model;
      list_index = 0;
      do {
        if (bot_list[list_index] != bot_wanted) {
          list_index = (short)(list_index + 1);
          continue;
        }
        break;
      } while (list_index < 1);
      list_index = 1;
      if (list_index < 1) {
        bot_timer = &bot_list[list_index]->time_left;
        (*bot_timer)--;
        bot_owner = slot->owner;
        if (bot_owner->water_target_gone != 0 || bot_owner->unknown_84 == 0 || player->player_gone != 0) {
          bot_shocks[list_index]->time_left = 0;
          FreeSlot(slot_index);
          freed_list = bot_shocks;
          freed_list[list_index]->is_free = 1;
        } else {
          position.x = slot->owner->animated_model->GetBone(0)->world_x;
          position.y = slot->owner->animated_model->GetBone(0)->world_y;
          position.z = slot->owner->animated_model->GetBone(0)->world_z;
          ((Vec3 *)&bot_shocks[list_index]->model->position)->Copy2(&position);
          bot_entry = bot_shocks[list_index];
          bot_entry->model->Update(0, 1);
          app4 = GetApp();
          app4->game->renderer->DrawScaledModel(bot_shocks[list_index]->model, 1);
        }
      }
      goto next_step_8;
    case 25:
      camera_wanted = slot->model;
      camera_list = camera_shocks;
      list_index = 0;
      do {
        if (camera_list[list_index] != camera_wanted) {
          list_index = (short)(list_index + 1);
          continue;
        }
        break;
      } while (list_index < 1);
      list_index = 1;
      if (list_index < 1) {
        camera_timer = &camera_list[list_index]->time_left;
        (*camera_timer)--;
        camera_owner = slot->owner;
        if (camera_owner->water_target_gone != 0 || camera_owner->unknown_84 == 0 || player->player_gone != 0) {
          camera_shocks[list_index]->time_left = 0;
          FreeSlot(slot_index);
          freed_list = camera_shocks;
          freed_list[list_index]->is_free = 1;
        } else {
          camera_entry = camera_shocks[list_index];
          camera_entry->model->Update(0, 0);
          app3 = GetApp();
          app3->game->renderer->DrawScaledModel(camera_shocks[list_index]->model, 1);
        }
      }
      goto next_step_8;
    case 0:
      if (slot->time_left <= 0) {
        FreeSlot(slot_index);
        return;
      }
      particle_quad->SetScale(0x30000, 0x30000, 0x30000);
      spark_burst_time = slot->time_left;
      if (spark_burst_time == 3) {
        frame_args.x = 150;
        spark_burst_quad = particle_quad;
        spark_burst_left = 0;
        spark_burst_right = 50;
        SetQuadTextureRect(spark_burst_quad, spark_burst_left, 110, spark_burst_right, frame_args.x);
      } else if (spark_burst_time == 2) {
        frame_args.x = 150;
        SetQuadTextureRect(particle_quad, 50, 110, 100, frame_args.x);
        particle_quad->SetScale(0x50000, 0x50000, 0x50000);
      } else {
        frame_args.x = 150;
        spark_burst_quad = particle_quad;
        spark_burst_left = 100;
        spark_burst_right = 150;
        SetQuadTextureRect(spark_burst_quad, spark_burst_left, 110, spark_burst_right, frame_args.x);
      }
      spark_burst_roll = GetApp()->game->level->camera->UpdateRoll();
      spark_burst_pitch = ((PlayerCamera *)GetApp()->game->level->camera)->GetPitch();
      ((Sprite *)particle_quad)
          ->SetPosition(GetApp()->game->level->camera->GetYaw() + 0xb40000, spark_burst_pitch, spark_burst_roll);
      particle_quad->SetTranslation(slot->position.x, slot->position.y, slot->position.z);
      particle_quad->Render();
      slot->time_left = *(unsigned short *)&slot->time_left - 1;
    case 1:
    case 2:
    case 11:
    case 12:
    case 16:
      goto next_step_8;
    }
  next_step_8:;
    slot_index = (short)(slot_index + 1);
  } while (slot_index < 20);
}

void RecordTable::Destroy(int free_memory) {
  int i;
  EffectModel *electrified;
  int j;
  EffectModel *spark;
  int k;
  WaterBolts *water_bolt;
  int m;
  EffectModel *water_spark;
  int n;
  EffectModel *turret_shock;
  int p;
  EffectModel *bot_shock;
  int q;
  EffectModel *camera_shock;
  int slot;
  int *slot_data;
  Quad *result;

  if (particle_quad != NULL) {
    delete particle_quad;
    particle_quad = NULL;
  }
  if (big_daddy_shocks != NULL) {
    i = 0;
    do {
      electrified = big_daddy_shocks[i];
      if (electrified != NULL) {
        EffectModel_Destroy(electrified, 1);
        big_daddy_shocks[i] = NULL;
      }
      i = (short)(i + 1);
    } while (i < 1);
    operator delete[]((void *)(int)big_daddy_shocks);
    big_daddy_shocks = NULL;
  }
  if (splicer_shocks != NULL) {
    j = 0;
    do {
      spark = splicer_shocks[j];
      if (spark != NULL) {
        EffectModel_Destroy(spark, 1);
        splicer_shocks[j] = NULL;
      }
      j = (short)(j + 1);
    } while (j < 3);
    operator delete[]((void *)(int)splicer_shocks);
    splicer_shocks = NULL;
  }
  if (water_bolts != NULL) {
    k = 0;
    do {
      water_bolt = water_bolts[k];
      if (water_bolt != NULL) {
        if (water_bolt->unknown_0 != NULL) {
          VCALL(water_bolt->unknown_0, OBJECT_DESTROY)(water_bolt->unknown_0, 1);
          water_bolt->unknown_0 = NULL;
        }
        operator delete((void *)(int)water_bolt);
        water_bolts[k] = NULL;
      }
      k = (short)(k + 1);
    } while (k < 1);
    operator delete[]((void *)(int)water_bolts);
    water_bolts = NULL;
  }
  if (water_sparks != NULL) {
    m = 0;
    do {
      water_spark = water_sparks[m];
      if (water_spark != NULL) {
        EffectModel_Destroy(water_spark, 1);
        water_sparks[m] = NULL;
      }
      m = (short)(m + 1);
    } while (m < 1);
    operator delete[]((void *)(int)water_sparks);
    water_sparks = NULL;
  }
  if (turret_shocks != NULL) {
    n = 0;
    do {
      turret_shock = turret_shocks[n];
      if (turret_shock != NULL) {
        EffectModel_Destroy(turret_shock, 1);
        turret_shocks[n] = NULL;
      }
      n = (short)(n + 1);
    } while (n < 2);
    operator delete[]((void *)(int)turret_shocks);
    turret_shocks = NULL;
  }
  if (bot_shocks != NULL) {
    p = 0;
    do {
      bot_shock = bot_shocks[p];
      if (bot_shock != NULL) {
        EffectModel_Destroy(bot_shock, 1);
        bot_shocks[p] = NULL;
      }
      p = (short)(p + 1);
    } while (p < 1);
    operator delete[]((void *)(int)bot_shocks);
    bot_shocks = NULL;
  }
  if (camera_shocks != NULL) {
    q = 0;
    do {
      camera_shock = camera_shocks[q];
      if (camera_shock != NULL) {
        EffectModel_Destroy(camera_shock, 1);
        camera_shocks[q] = NULL;
      }
      q = (short)(q + 1);
    } while (q < 1);
    operator delete[]((void *)(int)camera_shocks);
    camera_shocks = NULL;
  }
  slot = 0;
  do {
    slot_data = (int *)*(int *)((int)sprites + slot * 4);
    if (slot_data != NULL) {
      operator delete((void *)(int)slot_data);
      *(int *)((int)sprites + slot * 4) = 0;
    }
    slot = (short)(slot + 1);
  } while (slot < 20);
  if (sprites != NULL) {
    operator delete[]((void *)(int)sprites);
    sprites = NULL;
  }
  result = (Quad *)Array_Destruct((int)this + 592, (int)this + 32, -28, (int)EffectSlot_Destroy);
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

Flame::Flame(Vec3 *position) : Entity("fire") {
  Vec3 *own_position;

  own_position = &own_position_4;
  own_position->Copy2(position);
  radius = 0x80000;
  this->position = (Vec3 *)(int)own_position;
  SetType(21);
  sector = 65535;
  right = (Vec3 *)(int)own_position;
  facing = (Vec3 *)(int)own_position;
  player = (int *)GetApp()->game->FindEntityByName("player");
  Flame::Update(NULL);
}

// Burns enemies standing in the fire and can set off a hanging object.
int Flame::Update(BaseEngine *unused) {
  Vec3 target_position;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int push_x;
    int no_direction;
    int blast_position[2];
    int damage;
  } together;
  auto &push_x = together.push_x;
  auto &no_direction = together.no_direction;
  auto &blast_position = together.blast_position;
  auto &damage = together.damage;
#else
  int damage;
  int blast_position[2];
  int no_direction;
  int push_x;
#endif
  Vec3 player_position;
  int message[3];
  int is_in_water;
  int entity_total;
  unsigned int index;
  EntityEntry *entry;
  Entity *target;
  unsigned char target_type;
  int target_y;
  int target_z;
  int is_target_active;
  unsigned int human_index;
  CollisionWorld *collision;
  CollisionWorld *collision_again;
  int is_in_range;
  RecordTable *effects;
  int events;
  unsigned int i;
  Group *group;
  unsigned int j;
  Group *current_group;
  GroupEntry *group_entry;
  Entity *object;
  unsigned char prop_kind;
  CollisionWorld *prop_collision;
  int is_prop_in_range;
  int object_y;
  int player_y;
  int object_z;
  int player_z;
  int push_z;
  RecordTable *blast_effects;
  App *app;
  Entity *self_first;
  Entity *self_second;
  Entity *self_prop;
  Entity *prop_again;

  is_in_water = GetApp()->game->IsEntityInWater(this);
  is_active = is_in_water;
  if (is_in_water == 0) {
    return 0;
  }
  if (GetApp()->game->level->frame % 5 == 0) {
    index = 0;
    entity_total = (*(PendingSectorList *)&GetApp()->game->list_2).count;
    for (; index < (unsigned int)(entity_total & 255); index = (index + 1) & 255) {
      entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[index];
      target = entry->entity;
      target_type = *(signed char *)&target->type;
      if (target->position->x != 0) {
        target_y = target->position->y;
        if (target_y != 0) {
          target_z = target->position->z;
          if (target_z != 0) {
            is_target_active = target->is_solid;
            if (is_target_active != 0 && target->is_dead == NULL && target->is_active_2 != 0) {
              human_index = target_type - 14;
              if (human_index < 3 || target_type == 0 || (unsigned int)(target_type - 10) < 2) {
                collision = GetApp()->game->level->collision;
                self_first = target;
                GET_POSITION(self_first, &target_position);
                collision->tree->GetDistance(&target_position, position);
                collision_again = GetApp()->game->level->collision;
                self_second = target;
                GET_POSITION(self_second, &target_position);
                if ((int)collision_again->tree->GetDistance(&target_position, position) <= radius + 0x70000) {
                  is_in_range = 1;
                } else {
                  is_in_range = 0;
                }
                if (is_in_range != 0) {
                  damage = 3;
                  no_direction = -1;
                  *blast_position = -1;
                  blast_position[1] = -1;
                  if (human_index < 3 && target->is_triggered == 0) {
                    effects = GetApp()->game->level->effects;
                    *message = (int)target;
                    effects->Add(19, (Vec3 *)&no_direction, 84, (Entity *)(OwnerObject *)*message);
                  } else if ((GetApp()->game->level->frame & 1) == 0) {
                    events = (int)GetApp()->game->dispatcher;
                    *message = 17;
                    message[1] = (int)&damage;
                    SendEntityEvent(events, this, target, 0, *message, (char *)message[1]);
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  if (GetApp()->game->level_number == 3 && GetApp()->game->level->unknown_8c == NULL) {
    for (i = 0; *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_4).count > i; i = (i + 1) & 255) {
      for (j = 0; (group = (Group *)&(*(Sectors *)&GetApp()->game->list_4).items[i])->area->entity_count > j;
           j = (j + 1) & 255) {
        current_group = (Group *)&(*(Sectors *)&GetApp()->game->list_4).items[i];
        group_entry = (GroupEntry *)&current_group->area->entities[j];
        object = group_entry->entity;
        if (object->type == 30 && object->is_solid != 0) {
          prop_kind = AT(signed char, object, 344);
          if (prop_kind == 5 && AT(SpriteSheet *, object, 572)->unknown_74 != 0) {
            prop_collision = GetApp()->game->level->collision;
            self_prop = object;
            GET_POSITION(self_prop, &target_position);
            if ((int)prop_collision->tree->GetDistance(&target_position, position) <= radius + 0xf0000) {
              is_prop_in_range = 1;
            } else {
              is_prop_in_range = 0;
            }
            if (is_prop_in_range != 0) {
              prop_again = object;
              GET_POSITION(prop_again, &player_position);
              ((Vec3 *)blast_position)->Copy2(&player_position);
              GET_POSITION(player, &player_position);
              object_y = blast_position[1];
              player_y = player_position.y;
              object_z = damage;
              player_z = player_position.z;
              *message = player_position.x - *blast_position;
              message[1] = player_y - object_y;
              message[2] = player_z - object_z;
              ((Vec3 *)&push_x)->Copy2((Vec3 *)message);
              ((Vec3 *)&push_x)->Normalize();
              push_z = no_direction;
              *blast_position += (40960 * (push_x >> 6) >> 10) * 64;
              damage += (40960 * (push_z >> 6) >> 10) * 64;
              blast_effects = GetApp()->game->level->effects;
              *message = (int)object;
              blast_effects->Add(16, (Vec3 *)blast_position, 6, (Entity *)(OwnerObject *)*message);
              AT(SpriteSheet *, object, 572)->unknown_74 = 0;
              object->is_solid = 0;
              GetApp()->game->level->player->StopVoiceLine();
              app = GetApp();
              app->game->sound->Play(9);
              GetApp()->game->level->unknown_8c = (Block171 *)1;
              break;
            }
          } else if (prop_kind == 5) {
            GetApp()->game->level->unknown_8c = (Block171 *)1;
          }
        }
      }
    }
  }
  return 1;
}

Flame::~Flame() {}

EffectSprites::EffectSprites() {
  int file_name;
  int name_parts[3];
  GameEngine *engine;
  Sprite *sprite;
  int old_name;

  engine = GetApp()->engine;
  sprite = new Sprite(engine);
  textured_quad = sprite;
  file_name = 0;
  name_parts[1] = (int)"sprite_effects.png";
  name_parts[2] = 0;
  *name_parts = (int)"sprite_effects.png";
  ((String *)&file_name)->AssignLimited((ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator delete[]((void *)name_parts[1]);
  }
  sprite->LoadTexture((String *)&file_name, 1);
  old_name = file_name;
  FREE(old_name);
  textured_quad->is_blended = 1;
  textured_quad->blend_mode = 1;
}

EffectSprites::~EffectSprites() {
  Sprite *sprite;
  Sprite *doomed;

  sprite = textured_quad;
  if (sprite != NULL) {
    doomed = sprite;
    delete doomed;
    textured_quad = NULL;
    sprite = NULL;
  }
}

void Effect_Reset(Effect *effect, int kind) {
  effect->unknown_74 = 0;
  effect->kind = (signed char)kind;
  effect->unknown_40 = 0;
  if (effect->unknown_4c != NULL) {
    VCALL(effect->unknown_4c, OBJECT_DESTROY)(effect->unknown_4c, 1);
    effect->unknown_4c = NULL;
  }
}

void EffectModel_Destroy(EffectModel *effect, int free_memory) {
  int *sprite;
  int *sprite_object;

  if (effect->model != NULL) {
    delete effect->model;
    effect->model = NULL;
  }
  sprite = effect->spark;
  if (sprite != NULL) {
    sprite_object = sprite;
    sprite = (int *)VCALL(sprite_object, QUAD_DESTROY)(sprite_object, 1);
    effect->spark = NULL;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)effect);
    return;
  }
  return;
}

EffectSlot *EffectSlot_Copy(EffectSlot *destination, EffectSlot *source) {
  int owner;
  int sprite;

  owner = source->owner;
  destination->unknown_0 = source->unknown_0;
  destination->owner = owner;
  destination->offset.Copy2(&source->offset);
  sprite = source->sprite;
  destination->unknown_14 = source->unknown_14;
  destination->sprite = sprite;
  return destination;
}

// Loads the crackling effect that fits whatever got hit by the electric power.
ElectroEffect::ElectroEffect(unsigned int target_kind) {
  int file_name;
  int name_parts[3];
  AnimatedModel *daddy_model;
  int old_name;
  AnimatedModel *camera_model;
  int old_name2;
  AnimatedModel *bot_model;
  int old_name3;
  Model *spark_model;
  AnimatedModel *turret_model;
  int old_name4;
  AnimatedModel *splicer_model;
  int old_name5;

  switch (target_kind) {
  default:
    break;
  case 1:
    splicer_model = new AnimatedModel(GetApp()->game->engine);
    animation = splicer_model;
    splicer_model->Load("splicer_hurt_electrobolt.m3d");
    file_name = 0;
    name_parts[1] = (int)"splicer_hurt_electrobolt.a3d";
    name_parts[2] = 0;
    *name_parts = (int)"splicer_hurt_electrobolt.a3d";
    ((String *)&file_name)->AssignLimited((ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator delete[]((void *)name_parts[1]);
    }
    animation->AddAnimationName((String *)&file_name);
    old_name5 = file_name;
    FREE(old_name5);
    break;
  case 2:
    turret_model = new AnimatedModel(GetApp()->game->engine);
    animation = turret_model;
    turret_model->Load("turret_hurt_electrobolt.m3d");
    String_CreateFromChars((String *)&file_name, "turret_hurt_electrobolt.a3d", NULL);
    animation->AddAnimationName((String *)&file_name);
    old_name4 = file_name;
    FREE(old_name4);
    break;
  case 4:
    bot_model = new AnimatedModel(GetApp()->game->engine);
    animation = bot_model;
    bot_model->Load("securitybot_hurt_electrobolt.m3d");
    file_name = 0;
    name_parts[1] = (int)"securitybot_hurt_electrobolt.a3d";
    name_parts[2] = 0;
    *name_parts = (int)"securitybot_hurt_electrobolt.a3d";
    ((String *)&file_name)->AssignLimited((ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator delete[]((void *)name_parts[1]);
    }
    animation->AddAnimationName((String *)&file_name);
    old_name3 = file_name;
    FREE(old_name3);
    break;
  case 5:
    camera_model = new AnimatedModel(GetApp()->game->engine);
    animation = camera_model;
    camera_model->Load("camera_hurt_electrobolt.m3d");
    String_CreateFromChars((String *)&file_name, "camera_hurt_electrobolt.a3d", NULL);
    animation->AddAnimationName((String *)&file_name);
    old_name2 = file_name;
    FREE(old_name2);
    break;
  case 6:
    daddy_model = new AnimatedModel(GetApp()->game->engine);
    animation = daddy_model;
    daddy_model->Load("bigdaddy_hurt_electrobolt.m3d");
    file_name = 0;
    name_parts[1] = (int)"bigdaddy_hurt_electrobolt.a3d";
    name_parts[2] = 0;
    *name_parts = (int)"bigdaddy_hurt_electrobolt.a3d";
    ((String *)&file_name)->AssignLimited((ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator delete[]((void *)name_parts[1]);
    }
    animation->AddAnimationName((String *)&file_name);
    old_name = file_name;
    FREE(old_name);
    break;
  case 3:
    spark_model = new Model(GetApp()->game->engine);
    this->spark_model = spark_model;
    Model_Load((ModelView *)spark_model, "bioshock_spark.m3d");
  case 0:
    break;
  }
  time_left = 60;
}

void Projectile_Launch(Projectile *projectile, Vec3 *start, Vec3 *direction, int owner, int damage) {
  Vec3 direction_copy;
  Vec3 start_copy;

  start_copy.x = start->x;
  start_copy.y = start->y;
  start_copy.z = start->z;
  direction_copy.x = direction->x;
  direction_copy.y = direction->y;
  direction_copy.z = direction->z;
  projectile->offset.Copy2(&direction_copy);
  projectile->offset_2.Copy2(&start_copy);
  projectile->unknown_160 = 0;
  projectile->owner = owner;
  projectile->unknown_16a = 0;
  projectile->unknown_1b8 = 1;
  projectile->unknown_a0 = 0x20000;
  projectile->damage = damage;
  projectile->offset_3.Copy2(&start_copy);
  projectile->unknown_68 = (int)&projectile->offset_3;
}

int Model::ReadTexturedRecordList(char *data) {
  char texture_name[256];
  unsigned char name_length;
  int name;
  char *name_pointer;
  unsigned int index;
  int base;
  int name_chars;

  ReadUint32((int)data, (Vec3 *)((int)this + 164), (Position3 *)(BufferedImage *)((int)this + 160));
  name_pointer = NULL;
  index = 0;
  materials = (Block119 *)Array_New(*(int *)&resource_count, 84, 1, (int)MaterialRecord_Create, (int)name_pointer);
  for (; resource_count > index; index++) {
    base = 21 * index;
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4 + 40), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4 + 44), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4 + 48), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4 + 52), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4 + 8), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4 + 12), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4 + 16), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4 + 20), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4 + 24), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4 + 28), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4 + 32), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4 + 36), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4 + 56), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4 + 60), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4 + 64), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4 + 68), (BufferedImage *)((int)this + 160));
    ReadInt32((int)data, (OutValue *)((int)materials + base * 4 + 4), (BufferedImage *)((int)this + 160));
    ReadBytes((int)data, (FileSignature *)&name_length, 1, (BufferedImage *)((int)this + 160));
    ReadBytes((int)data, (FileSignature *)texture_name, name_length, (BufferedImage *)((int)this + 160));
    texture_name[name_length] = 0;
    name_pointer = texture_name;
    String_CreateFromTextRef((String *)&name, (ImageSource *)&name_pointer, NULL);
    *(int *)((int)materials + base * 4 + 72) = (int)engine->textures->Load((String *)&name, 0, 1);
    name_chars = name;
    FREE(name_chars);
  }
  return 1;
}

void SpawnFlame(int unused, Vec3 *position, int is_exact) {
  Vec3 flame_position;
  int jitter;
  int jitter_units;
  int x;
  int new_z;
  int choice;
  int base_x;
  int new_x;
  int base_z;
  Flame *flame;

  flame_position.x = position->x;
  flame_position.y = position->y;
  flame_position.z = position->z;
  if (is_exact == 0) {
    jitter = RandomFixedInRange(-327680, 0x50000);
    jitter_units = jitter >> 16;
    if (jitter_units % 5 == 0) {
      x = flame_position.x;
      flame_position.x = x + jitter * 2;
      new_z = flame_position.z - jitter;
    } else {
      choice = jitter_units % 3;
      base_x = flame_position.x;
      if (choice == 0) {
        new_x = base_x - jitter;
      } else {
        new_x = base_x + jitter * 2;
      }
      flame_position.x = new_x;
      base_z = flame_position.z;
      if (choice == 0) {
        new_z = base_z + jitter * 2;
      } else {
        new_z = base_z - jitter * 2;
      }
    }
    flame_position.z = new_z;
  }
  flame = new Flame(&flame_position);
  GetApp()->game->level->effects->Add(7, &flame_position, 50, flame);
}

void Level::StartScreenFlash(Color *color, unsigned int duration) {
  fade_quad->blend_mode = 1;
  fade_quad->is_blended = 1;
  fade_position->red = color->red;
  fade_position->green = color->green;
  fade_position->blue = color->blue;
  fade_delta = 10;
  fade_mode = 0;
  ChangeState(18, duration);
  fade_step = 510 / duration;
}
