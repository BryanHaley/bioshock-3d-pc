// The player: moving, aiming, attacking, using things and getting hurt.

#include "bioshock.h"

Player *Player_Create(Player *player, char *name) {
  Vec3 up;
  Vec3 *floor_normal;
  Vec3 *previous_floor_normal;
  Camera *camera;
  SlotScreen *slot_screen;

  if (player == NULL) {
    player = (Player *)operator_new(1080);
    if (player == NULL) {
      player = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    EntityBase_Create((EntityBase *)player, name);
    GeneSlots_Create((GeneSlots *)&player->inventory);
    player->methods = (int)Player_methods;
    player->inventory = (int)table_18;
    floor_normal = &player->floor_normal;
    previous_floor_normal = &player->previous_floor_normal;
    player->is_auto_aim_on = 1;
    Log_Print(GetApp()->game->engine->log, (char *)empty_text3, 1);
    player->is_active = 1;
    Log_Print(GetApp()->game->engine->log, (char *)empty_text3, 1);
    Player_CreateHands(player);
    Log_Print(GetApp()->game->engine->log, (char *)empty_text3, 1);
    Player_CreateCamera(player);
    camera = player->camera;
    player->position = &camera->position;
    player->facing = &camera->forward;
    player->right = (int)camera + 244;
    Log_Print(GetApp()->game->engine->log, (char *)empty_text3, 1);
    Log_Print(GetApp()->game->engine->log, (char *)empty_text3, 1);
    Player_CreateStateMachine(player);
    if (GetApp()->game->level->slot_screen == NULL) {
      slot_screen = (SlotScreen *)GeneBankScreen_Create(NULL, player);
      GetApp()->game->level->slot_screen = slot_screen;
    }
    Log_Print(GetApp()->game->engine->log, (char *)empty_text3, 1);
    Player_CreateArsenal(player);
    Steinman_SetPreviousPosition((Steinman *)player, player->position);
    player->radius = 0x50000;
    player->sector = 65535;
    player->unknown_134 = 0;
    player->is_walking = 0;
    Log_Print(GetApp()->game->engine->log, (char *)empty_text3, 1);
    player->loot_target = NULL;
    player->aim_lock = NULL;
    up.y = 0x10000;
    up.x = 0;
    up.z = 0;
    Vec3_Copy(floor_normal, &up);
    Vec3_Copy(previous_floor_normal, floor_normal);
    Player_CreateAttachments(player);
    StateMachine_ChangeStateById(player->hands, 1);
    player->unknown_274 = 0;
    player->is_active = 1;
    player->is_ammo_type_changed = 0;
    player->needs_axis_update = 1;
    player->is_look_key_held = 1;
    player->tip_delay = 360;
    player->is_tip_pending = 0;
    player->tip_timer = 0;
    *(unsigned char *)&player->pending_tip = 255;
    player->unknown_238 = 0;
    player->is_controls_locked = 0;
    player->is_active_2 = 1;
    player->forced_movement = 0;
    player->low_health_timer = 0;
    player->shock_hit_count = 0;
    player->unknown_1f0 = 32768;
    player->unknown_1f4 = 0x3200000;
  }
  return player;
}

// Gives the player the weapons and plasmids that belong to this level.
void Player_CreateArsenal(Player *player) {
  App *app;
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  BrewHelpers *helpers3;
  App *app2;
  Model *plasmid_model;
  unsigned int slot;
  SlotEntry *slot_entry;
  Weapon *weapon;
  LevelView *level_number;
  WeaponSlot *weapon_to_take;
  unsigned short *tonic_count;
  WeaponSlot *last_weapon;
  unsigned short *second_tonic_count;
  unsigned short *third_tonic_count;
  BrewHelpers *helpers4;
  BrewHelpers *helpers5;
  BrewHelpers *helpers6;
  Weapon *initialised_weapon;

  player->hud_images = EffectSprites_Create(NULL);
  app = GetApp();
  switch (app->game->level_number) {
  default:
    break;
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
    helpers = (BrewHelpers *)Incinerate_Create(NULL);
    player->incinerate = helpers;
    helpers4 = helpers;
    VCALL(helpers4, 4)(helpers4);
    helpers2 = (BrewHelpers *)Telekinesis_Create(NULL);
    player->telekinesis = helpers2;
    helpers5 = helpers2;
    VCALL(helpers5, 4)(helpers5);
  case 0:
  case 1:
    helpers3 = (BrewHelpers *)Electrobolt_Create(NULL);
    player->electrobolt = helpers3;
    helpers6 = helpers3;
    VCALL(helpers6, 4)(helpers6);
    break;
  }
  app2 = GetApp();
  switch (app2->game->level_number) {
  default:
    break;
  case 4:
  case 5:
  case 6:
    player->grenade_launcher = GrenadeLauncher_Create(NULL);
  case 2:
  case 3:
    player->shotgun = (WeaponSlot *)Shotgun_Create(NULL);
    if (GetApp()->game->level_number == 3) {
      plasmid_model = Model_Create(NULL, GetApp()->game->engine);
      player->cutscene_plasmid_model = plasmid_model;
      Model_Load((ModelView *)plasmid_model, "tennenbaum_cut_scene_plasmid.m3d");
      VCALL(player->cutscene_plasmid_model, MODEL_SET_SCALE)(player->cutscene_plasmid_model, 0, 0, 0);
      VCALL(player->cutscene_plasmid_model, MODEL_SET_ROTATION)(player->cutscene_plasmid_model, 0, 0, 0);
      AnimatedModel_AttachToBone(player->hand_model, AnimatedModel_GetBone(player->hand_model, 0),
                                 (Attachment *)player->cutscene_plasmid_model, 32);
    }
    player->machine_gun = (WeaponSlot *)MachineGun_Create(NULL);
  case 1:
    player->pistol = (WeaponSlot *)Pistol_Create(NULL);
  case 0:
    player->wrench = Wrench_Create(NULL);
    break;
  }
  Log_Print(GetApp()->game->engine->log, (char *)empty_text3, 1);
  slot = 0;
  do {
    slot_entry = (SlotEntry *)((int)player + slot * 4);
    weapon = slot_entry->weapon;
    if (weapon != NULL) {
      initialised_weapon = weapon;
      VCALL(initialised_weapon, WEAPON_LOAD)(initialised_weapon);
      Weapon_AttachToHand(slot_entry->weapon, (PlayerView21 *)player);
    }
    slot = (slot + 1) & 255;
  } while (slot < 5);
  player->plasmid_index = 0;
  player->weapon_index = 0;
  player->active_hand = 0;
  player->pending_index = 0;
  player->pending_hand = 1;
  if (GetApp()->game->level_number != 0) {
    level_number = (LevelView *)GetApp()->game->level_number;
    if (level_number != NULL) {
      if ((int)level_number == 1) {
        player->active_hand = 1;
        AT(unsigned char, player->electrobolt, 86) = 1;
        player->wrench->unknown_5b = 1;
        weapon_to_take = player->pistol;
        weapon_to_take->is_owned = 0;
      } else if ((int)level_number != 2) {
        player->active_hand = 1;
        AT(unsigned char, player->electrobolt, 86) = 1;
        tonic_count = (unsigned short *)&(*player->tonic_list)->max_value;
        *(short *)&*tonic_count = *tonic_count + 1;
        *(*player->tonic_list)->tonic_id = 17;
        if ((int)level_number == 3) {
          AT(unsigned char, player->incinerate, 86) = 0;
          AT(unsigned char, player->telekinesis, 86) = 0;
          player->wrench->unknown_5b = 1;
          player->pistol->is_owned = 1;
          last_weapon = player->machine_gun;
        } else {
          second_tonic_count = (unsigned short *)&(*player->tonic_list)->max_value;
          *(short *)&*second_tonic_count = *second_tonic_count + 1;
          (*player->tonic_list)->tonic_id[1] = 18;
          if (GetApp()->game->level->slot_screen != NULL) {
            SlotScreen_AddItem(GetApp()->game->level->slot_screen, 0, 19);
          }
          AT(unsigned char, player->incinerate, 86) = 1;
          AT(unsigned char, player->telekinesis, 86) = 0;
          player->wrench->unknown_5b = 1;
          player->pistol->is_owned = 1;
          player->machine_gun->is_owned = 1;
          last_weapon = player->shotgun;
        }
        last_weapon->is_owned = 1;
      } else {
        player->active_hand = 1;
        AT(unsigned char, player->electrobolt, 86) = 1;
        third_tonic_count = (unsigned short *)&(*player->tonic_list)->max_value;
        *(short *)&*third_tonic_count = *third_tonic_count + 1;
        *(*player->tonic_list)->tonic_id = 17;
        player->wrench->unknown_5b = 1;
        player->pistol->is_owned = 1;
        weapon_to_take = player->machine_gun;
        weapon_to_take->is_owned = 0;
      }
    }
  }
  player->swing_count = 0;
}

void Player_CreateAttachments(Player *player) {
  player->weapon_wheel = WeaponWheel_Create(NULL, player);
  player->ammo_panel = AmmoPanel_Create(NULL, player);
}

void Player_CreateCamera(Player *player) {
  Camera *camera;
  Camera *new_camera;
  App *app;
  int height;
  App *app2;

  camera = (Camera *)PlayerCamera_Create(NULL, GetApp()->game->engine);
  player->camera = camera;
  PlayerCamera_SetPosition((PlayerCamera *)camera, 0, 0, 0);
  PlayerCamera_SetRotation((PlayerCamera *)player->camera, 0, 0, 0);
  new_camera = player->camera;
  app = GetApp();
  height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
  app2 = GetApp();
  VCALL(new_camera, CAMERA_SET_PERSPECTIVE)(
      new_camera, VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer) * 0x10000, height * 0x10000,
      0x3c0000, 32768, 0x3200000);
}

int Player_CreateHands(Player *player) {
  Log_Print(GetApp()->game->engine->log, (char *)empty_text3, 1);
  player->hand_model = AnimatedModel_Create(NULL, GetApp()->game->engine);
  Log_Print(GetApp()->game->engine->log, (char *)empty_text3, 1);
  AnimatedModel_Load(player->hand_model, "hand_alert.m3d");
  Player_PlaceHandModel((PlayerView16 *)player, 1);
  Log_Print(GetApp()->game->engine->log, (char *)empty_text3, 1);
  Player_LoadHandAnimations(player);
  player->heading = NULL;
  player->height = 0x90000;
  player->control_mode = 1;
  return 1;
}

// Sets up what the hands can be doing and how one leads to another.
int Player_CreateStateMachine(Player *player) {
  StateTable **state_table;
  Player *machine;
  NewState *new_state;
  unsigned int index;
  AttackState *equip_state;
  AttackState *attack_state;
  AttackHandlers *attack_handlers;
  State2 *cast_state;
  CastHandlers *cast_handlers;
  GrabState *grab_state;
  GrabHandlers *grab_handlers;
  AttackState *lower_state;
  AttackState *raise_state;
  ThrowState *throw_state;
  ThrowHandlers *throw_handlers;
  AttackState *reload_state;
  StateTable *first_state;
  FirstHandlers *first_handlers;
  State2 *idle_state;

  Log_Print(GetApp()->game->engine->log, (char *)empty_text3, 1);
  state_table = &player->state_table;
  machine = (Player *)operator_new(20);
  if (machine != NULL) {
    machine->methods = (int)StateMachine_methods;
    machine->type = player;
    machine->name = (Function)0;
    machine->exit = (int)state_table;
    machine->update = (Function)0;
  }
  player->hands = machine;
  index = 0;
  do {
    new_state = (NewState *)operator_new(188);
    if (new_state != NULL) {
      new_state->unknown_0 = (int)State_methods;
      new_state->index = (signed char)index;
      new_state->player = player;
      new_state->unknown_b4 = 0;
    }
    *(int *)((int)player + index * 4 + 452) = (int)new_state;
    index = (index + 1) & 255;
  } while (index < 10);
  equip_state = player->idle_state;
  equip_state->unknown_8 = (int)Player_EnterIdleState;
  equip_state->attack_handlers = (int)Player_UpdateIdleState;
  equip_state->unknown_10 = (int)Player_LeaveState;
  attack_state = player->attack_state;
  attack_state->unknown_8 = (int)Player_EnterAttackState;
  attack_handlers = (AttackHandlers *)&attack_state->attack_handlers;
  attack_handlers->unknown_0 = (int)Player_UpdateAttack;
  attack_handlers->unknown_4 = (int)Player_LeaveState;
  cast_state = player->state_4;
  cast_state->unknown_8 = (int)Trigger_SetLevelFlag;
  cast_handlers = (CastHandlers *)&cast_state->cast_handlers;
  cast_handlers->unknown_0 = (int)Player_UpdateCasting;
  cast_handlers->unknown_4 = (int)Player_LeaveState;
  grab_state = player->grab_state;
  grab_state->unknown_8 = (int)Player_StartGrab;
  grab_handlers = (GrabHandlers *)((int)grab_state + 12);
  grab_handlers->unknown_0 = (int)Player_UpdateGrab;
  grab_handlers->unknown_4 = (int)Player_LeaveState;
  lower_state = player->lower_state;
  lower_state->unknown_8 = (int)Player_StartLowering;
  lower_state->attack_handlers = (int)Player_LeaveState;
  lower_state->unknown_10 = (int)Player_OnWeaponHidden;
  raise_state = player->raise_state;
  raise_state->unknown_8 = (int)Player_StartRaising;
  raise_state->attack_handlers = (int)Player_LeaveState;
  raise_state->unknown_10 = (int)Player_LeaveRaise;
  throw_state = player->throw_state;
  throw_state->unknown_8 = (int)Player_UpdateDeath;
  throw_handlers = (ThrowHandlers *)((int)throw_state + 12);
  throw_handlers->unknown_0 = (int)Player_WaitForAnimationEnd;
  throw_handlers->unknown_4 = (int)Player_LeaveState;
  reload_state = player->reload_state;
  reload_state->unknown_8 = (int)Player_StartAttackAnimation;
  reload_state->attack_handlers = (int)Player_LeaveState;
  reload_state->unknown_10 = (int)Player_LeaveReloadState;
  first_state = player->state_table;
  first_state->unknown_8 = (int)Player_EnterGrenadeMode;
  first_handlers = (FirstHandlers *)((int)first_state + 12);
  first_handlers->unknown_0 = (int)Enemy_ResumeStateAfterAnimation;
  first_handlers->unknown_4 = (int)Player_LeaveState;
  idle_state = player->state_5;
  idle_state->unknown_8 = (int)Player_SwitchToWeapon;
  idle_state->cast_handlers = (int)Player_FinishSwitchWeapon;
  idle_state->unknown_10 = (int)Enemy_FireDeathTrigger;
  PlayerState_AddTransition(player->attack_state, (int)Player_IsAnimationFinished, player->idle_state);
  PlayerState_AddTransition(player->lower_state, (int)LittleSister_IsActionFinished, player->raise_state);
  PlayerState_AddTransition(player->raise_state, (int)LittleSister_IsActionFinished, player->idle_state);
  PlayerState_AddTransition(player->reload_state, (int)Player_IsAnimationFinished, player->idle_state);
  player->unknown_290 = 8;
  return 8;
}

LevelView *Player_AddEve(PlayerView5 *player, int amount) {
  BrewHelpers *helpers;
  unsigned short eve_hypos;
  App *app;
  App *app2;
  Entity *trigger;
  Entity *tubes;
  int message_id;
  int unused;
  int unused2;

  player->eve = *(unsigned short *)&player->eve + amount;
  helpers = GET_HELPER();
  if (GetApp()->game->level->has_eve_upgrade != 0) {
    if (helpers->GetAppInstance()->game->level->values->max_eve_upgraded < player->eve) {
      Player_ClampEve((PlayerView10 *)player);
    }
  } else if (helpers->GetAppInstance()->game->level->values->max_eve < player->eve) {
    Player_ClampEve((PlayerView10 *)player);
  }
  if (player->eve <= 23) {
    eve_hypos = player->eve_hypos;
    if (eve_hypos == 0) {
      app = GetApp();
      if (app->game->level_number == 0) {
        app2 = GetApp();
        if (app2->game->level->unknown_74 != 0) {
          trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_18");
          if (trigger != NULL) {
            unused = 0;
            message_id = 38;
            SendEntityEvent(GetApp()->game->dispatcher, trigger, trigger, 0, 38, NULL);
          }
          tubes = Game_FindEntityByName(GetApp()->game, "Prop_Pnemo_Tubes_1");
          if (tubes != NULL) {
            return Entity_SetupTutorialLoot(tubes, message_id, unused, unused2);
          }
          return NULL;
        }
        return (LevelView *)app2->game->level->unknown_74;
      }
      return (LevelView *)app->game->level_number;
    }
    return (LevelView *)eve_hypos;
  }
  return (LevelView *)player->eve;
}

// Smoothly swings the view round until it sits level with the floor.
void Player_AlignViewToFloor(Player *player, int unused) {
  Vec3 vector;
  Vec3 sum;
  Vec3 *up_axis;
  int progress;
  int step;
  char *direction_x;
  int direction_y;
  char *direction_z;
  Camera *camera;
  char *old_x;

  if (player->is_turn_starting != 0) {
    Camera_GetDirection(&vector, player->camera);
    Vec3_Copy((Vec3 *)&player->turn_from_x, &vector);
    up_axis = &player->camera->up;
    vector.x = up_axis->x;
    vector.y = up_axis->y;
    vector.z = up_axis->z;
    Vec3_Copy(&player->turn_up_axis, &vector);
    Camera_GetDirection(&sum, player->camera);
    Vec3_Cross(&vector, &player->floor_normal, &sum);
    Vec3_Cross(&sum, &player->floor_normal, &vector);
    Vec3_Normalize(&sum);
    player->turn_to_x = -sum.x;
    player->turn_to_y = -sum.y;
    player->turn_to_z = -sum.z;
    Vec3_Copy(&player->turn_floor_normal, &player->floor_normal);
    player->turn_progress = 0;
    player->is_turn_starting = 0;
  next_step:;
    progress = player->turn_progress + 16384;
    player->turn_progress = progress;
    step = progress >> 6;
    direction_x =
        (char *)((int)player->turn_from_x + (((player->turn_to_x - (int)player->turn_from_x) >> 6) * step >> 10) * 64);
    player->turn_x = direction_x;
    direction_y = (int)player->turn_from_y + (((player->turn_to_y - (int)player->turn_from_y) >> 6) * step >> 10) * 64;
    player->turn_y = direction_y;
    direction_z =
        (char *)((int)player->turn_from_z + (((player->turn_to_z - (int)player->turn_from_z) >> 6) * step >> 10) * 64);
    player->turn_z = direction_z;
    if (direction_y < 15000) {
      if (direction_y > 0) {
        Camera_SetForward(player->camera, (int)direction_x, direction_y, (int)direction_z);
      }
      if (player->turn_y < 0 && player->turn_y > -15000) {
        camera = player->camera;
        old_x = player->turn_x;
        Camera_SetForward(camera, (int)old_x, player->turn_y, (int)player->turn_z);
      }
    }
    Camera_UpdateAxes(player->camera, 2);
  } else if (player->turn_progress < 0x10000) {
    goto next_step;
  }
  if (player->turn_progress > 65530) {
    player->is_turning_view = 0;
  }
}

int Player_ApplyVelocity(Player *player) {
  Vec3 vector;

  Vec3_Add(&vector, &player->move_velocity, player->position);
  Vec3_Copy(player->position, &vector);
  vector.x = 0;
  vector.y = 0;
  vector.z = 0;
  Vec3_Copy(&player->move_velocity, &vector);
  return 1;
}

// Picks the closest enemy near the crosshair and turns the view onto it.
CameraNode *Player_AutoAim(Player *player) {
  Candidates candidates;
  int distances[5];
  Vec3 camera_position;
  Vec3 target_position;
  Vec3 offset;
  Vec3 direction;
  Vec3 eye_position;
  unsigned int index;
  int last_candidate;
  int i;
  int j;
  Pair *pair;
  int next_distance;
  int distance;
  MovedCandidate *moved_candidate;
  SwapSlot *swap_slot;
  AimTarget *target;
  int target_y;
  int target_height;
  unsigned char variant;
  int raised_y;
  BrewHelpers *helpers;
  Game *game;
  int turn_key;
  Slot14 *slot;
  MovedCandidate *entity;
  int target_distance;
  unsigned char type;
  unsigned char boss_state;
  int max_distance;
  int max_angle;
  App *app;
  unsigned char right_ticks;
  AimTarget *aimed_target;
  MovedCandidate *located_entity;
  MovedCandidate *checked_entity;

  index = 0;
  last_candidate = -1;
  for (; *(unsigned int *)&GetApp()->game->pending_sector_list_2.count > index; index++) {
    slot = (Slot14 *)&GetApp()->game->pending_sector_list_2.items[index];
    entity = slot->moved_candidate;
    located_entity = entity;
    VCALL(located_entity, ENTITY_GET_POSITION)(&offset, located_entity);
    Vec3_Copy(&target_position, &offset);
    target_position.y += entity->unknown_90;
    if (entity->unknown_7c != 0 && entity->unknown_78 == 0 && entity->unknown_74 != 0) {
      target_distance = (int)CollisionMap_GetDistance((CollisionMap *)GetApp()->game->level->collision->tree,
                                                      player->position, &target_position);
      type = entity->type;
      max_distance = 0xfa0000;
      if (player->active_hand == 1 && player->weapon_index == 0) {
        max_distance = 0x230000;
      }
      if (type == 31) {
        max_distance = 0x2d0000;
      }
      max_angle = 15;
      if (type == 25) {
        boss_state = entity->boss_state;
        if (boss_state == 46) {
          max_distance = 0x12c0000;
          max_angle = 35;
        }
        if (boss_state == 40) {
          max_distance = 0x3c0000;
        }
      }
      if (target_distance <= max_distance) {
        checked_entity = entity;
        VCALL(checked_entity, ENTITY_GET_POSITION)(&direction, checked_entity);
        Vec3_Subtract(&offset, &direction, player->position);
        offset.x >>= 8;
        offset.z >>= 8;
        Entity_GetFacing(&direction, (Entity *)player);
        offset.y = 0;
        direction.y = 0;
        Vec3_Normalize(&offset);
        Vec3_Normalize(&direction);
        if ((int)ArcCos((int)Vec3_Dot(&offset, &direction)) >> 16 < max_angle) {
          app = GetApp();
          Vec3_Add(&eye_position, &app->game->level->camera->position, &app->game->level->camera->eye_offset);
          Vec3_Copy(&camera_position, &eye_position);
          if (CollisionMap_HasLineOfSight((CollisionMap *)GetApp()->game->level->collision->tree, &camera_position,
                                          (Target3 *)entity) != 0) {
            if (player->left_turn_ticks == 0 || player->left_turn_ticks >= 6) {
              if (player->right_turn_ticks == 0 || player->right_turn_ticks >= 6) {
                goto add_candidate;
              }
            }
            if ((int)player->aim_target == (int)entity) {
              if (player->left_turn_ticks <= 2) {
                right_ticks = *(signed char *)&player->right_turn_ticks;
                if (right_ticks <= 2) {
                  return NULL;
                }
              }
            no_target:;
              player->aim_target = NULL;
              return NULL;
            }
          add_candidate:;
            if (last_candidate < 3) {
              last_candidate = (short)(last_candidate + 1);
            }
            *(int *)((int)&candidates + last_candidate * 4) = (int)entity;
            distances[last_candidate] = target_distance;
          }
        }
      }
    }
  }
  if (last_candidate <= -1) {
    goto no_target;
  }
  if (last_candidate > 0) {
    for (i = 0; i < last_candidate; i = (i + 1) & 255) {
      for (j = 0; last_candidate - i > j; j = (j + 1) & 255) {
        pair = (Pair *)&distances[j];
        next_distance = pair->next_distance;
        distance = distances[j];
        if (next_distance < distance) {
          moved_candidate = (MovedCandidate *)*(int *)((int)&candidates + j * 4);
          distances[j] = next_distance;
          swap_slot = (SwapSlot *)((int)&candidates + j * 4);
          *(int *)((int)&candidates + j * 4) = (int)swap_slot->moved_candidate_2;
          pair->next_distance = distance;
          swap_slot->moved_candidate_2 = moved_candidate;
        }
      }
    }
  }
  target = candidates.aim_target;
  player->aim_target = target;
  aimed_target = target;
  VCALL(aimed_target, ENTITY_GET_POSITION)(&direction, aimed_target);
  Vec3_Copy(&target_position, &direction);
  switch (player->aim_target->unknown_4) {
  case 2:
  case 6:
  case 10:
  case 14:
  case 15:
  case 16:
    target_y = target_position.y;
    target_height = player->height;
    target_position.y = target_y + target_height;
    break;
  }
  if (*(unsigned char *)&player->aim_target->unknown_4 == 30 && GetApp()->game->level_number == 0) {
    variant = player->aim_target->unknown_158;
    if (variant == 1) {
      raised_y = target_position.y;
      target_position.y = raised_y + 0x70000;
    }
  }
  Vec3_Subtract(&direction, &target_position, &camera_position);
  Vec3_Copy(&offset, &direction);
  Vec3_Normalize(&offset);
  Camera_SetForward(player->camera, offset.x, offset.y, offset.z);
  Camera_UpdateAxes(player->camera, 1);
  helpers = GET_HELPER();
  if (player->left_turn_ticks != 0) {
    game = helpers->GetAppInstance()->game;
    turn_key = KEY_4;
  } else {
    game = helpers->GetAppInstance()->game;
    turn_key = KEY_6;
  }
  Game_QueueKeyRelease(game, turn_key);
  return (CameraNode *)1;
}

WeaponSlot **Player_CanStandUp(Player *player) {
  Vec3 from;
  Vec3 to;
  int hit_type;

  Vec3_Copy(&from, player->position);
  Vec3_Copy(&to, player->position);
  from.y += 0x30000;
  to.y += 0xf0000;
  hit_type =
      CollisionWorld_TraceMovement(GetApp()->game->level->collision, &from, &to, (Entity *)player, NULL)->kind - 1;
  if (hit_type != 0) {
    return (WeaponSlot **)1;
  }
  return NULL;
}

// Adds or takes health; at zero with no med kits the player dies.
int Player_ChangeHealth(PlayerView4 *player, int amount, int is_boosted) {
  int kind;
  unsigned short change;
  BrewHelpers *helpers;
  short med_kits;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  Color *black;
  int result;
  short change_copy;

  if (is_boosted != 0) {
    kind = player->kind;
    if (kind != 0 && (kind == 1 || kind == 2)) {
      amount = (short)(GetApp()->game->level->values->unknown_d9 + amount);
    }
  }
  change = (short)amount;
  change_copy = (short)amount;
  if (amount < 0) {
    change = change_copy;
    if (player->has_armor_tonic != 0) {
      change = (short)(GetApp()->game->level->values->unknown_d6 * amount / 100 + amount);
    }
  }
  player->health = *(unsigned short *)&player->health + change;
  helpers = GET_HELPER();
  if (GetApp()->game->level->has_health_upgrade != 0) {
    if (helpers->GetAppInstance()->game->level->values->max_health_upgraded < player->health) {
      Player_ClampHealth(player);
    }
  } else if (helpers->GetAppInstance()->game->level->values->max_health < player->health) {
    Player_ClampHealth(player);
  }
  if (player->health <= 0) {
    player->health = 0;
    med_kits = player->med_kits;
    if (med_kits <= 0) {
      app = GetApp();
      if (app->game->level->state != 14) {
        app2 = GetApp();
        if (app2->game->level->state != 18) {
          GetApp()->game->level->player->is_dead = 1;
          app3 = GetApp();
          VCALL(app3->game->sound, SOUND_STOP)(app3->game->sound);
          app4 = GetApp();
          VCALL(app4->game->sound, SOUND_PLAY)(app4->game->sound, 5);
          app5 = GetApp();
          if (app5->game->level->state != 6) {
            Level_ChangeState(GetApp()->game->level, 14, 10);
            Camera_StartShake(GetApp()->game->level->camera, 6);
            black = (Color *)operator_new(16);
            if (black != NULL) {
              black->red = 0;
              black->green = 0;
              black->blue = 0;
              black->alpha = 0;
            }
            result = (int)Level_StartFade((LevelView4 *)GetApp()->game->level, black, 25);
            if (black != NULL) {
              return operator_delete((int)black);
            }
            return result;
          }
          return app5->game->level->state;
        }
        return app2->game->level->state;
      }
      return app->game->level->state;
    }
    return med_kits;
  }
  return player->health;
}

int Player_CheckDeathCamera(Player *player) {
  CameraStateMachine *machine;

  if (player->bonus_item_count <= 0) {
    player->bonus_item_count = 0;
    machine = player->camera_state_machine;
    CameraStateMachine_ForceState(machine, 7);
  }
  return 0;
}

void Player_CheckNewAmmoTips(Player *player) {
  short pistol_piercing;
  short machine_gun_piercing;
  short shotgun_third;

  if (player->pistol_special_ammo < 1) {
    pistol_piercing = player->pistol_piercing_ammo;
    if (pistol_piercing < 1) {
      goto check_machine_gun;
    }
  }
  if (GetApp()->game->level->is_pistol_ammo_tip_shown == 0) {
    Level_ChangeState(GetApp()->game->level, 24, 10);
    GetApp()->game->level->is_pistol_ammo_tip_shown = 1;
  }
check_machine_gun:;
  if (player->machine_gun_piercing_rounds < 1) {
    machine_gun_piercing = player->machine_gun_antipersonnel_rounds;
    if (machine_gun_piercing < 1) {
      goto check_shotgun;
    }
  }
  if (GetApp()->game->level->is_machine_gun_ammo_tip_shown == 0) {
    Level_ChangeState(GetApp()->game->level, 24, 10);
    GetApp()->game->level->is_machine_gun_ammo_tip_shown = 1;
  }
check_shotgun:;
  if (player->shotgun_second_ammo < 1) {
    shotgun_third = player->shotgun_third_ammo;
    if (shotgun_third < 1) {
      return;
    }
  }
  if (GetApp()->game->level->is_shotgun_ammo_tip_shown == 0) {
    Level_ChangeState(GetApp()->game->level, 24, 10);
    GetApp()->game->level->is_shotgun_ammo_tip_shown = 1;
    return;
  }
}

void Player_ClampEve(PlayerView10 *player) {
  BrewHelpers *helpers;
  short max_eve;

  helpers = GET_HELPER();
  if (GetApp()->game->level->has_eve_upgrade != 0) {
    max_eve = helpers->GetAppInstance()->game->level->values->max_eve_upgraded;
  } else {
    max_eve = helpers->GetAppInstance()->game->level->values->max_eve;
  }
  player->eve = max_eve;
}

void Player_ClampHealth(PlayerView4 *player) {
  unsigned short health;
  BrewHelpers *helpers;
  short max_health;

  health = player->health;
  player->health = health + 70;
  if (player->unknown_38 != 0) {
    player->health = (short)(health + 70) + 14;
  }
  helpers = GET_HELPER();
  if (GetApp()->game->level->has_health_upgrade != 0) {
    if (helpers->GetAppInstance()->game->level->values->max_health_upgraded >= player->health) {
      return;
    }
    max_health = GetApp()->game->level->values->max_health_upgraded;
  } else {
    if (helpers->GetAppInstance()->game->level->values->max_health >= player->health) {
      return;
    }
    max_health = GetApp()->game->level->values->max_health;
  }
  player->health = max_health;
}

int Player_CollideWithEntity(Player *player, EventSender *other) {
  Vec3 offset;
  int difference[3];
  int distance;
  int overlap;
  int velocity_x;
  int scale;

  offset.x = 0;
  offset.y = 0;
  offset.z = 0;
  if (other != NULL) {
    Vec3_Subtract((Vec3 *)difference, other->offset, player->position);
    Vec3_Copy(&offset, (Vec3 *)difference);
    offset.y = 0;
    distance = Vec3_Length(&offset);
    if (other->radius <= distance) {
      overlap = player->radius + other->radius + 0x50000 - distance;
      velocity_x = player->move_velocity.x;
      if (overlap < 0) {
        overlap = 0;
      }
      scale = overlap >> 6;
      player->move_velocity.x = (scale * (velocity_x >> 6) >> 10) * 64;
      player->move_velocity.z = (scale * (player->move_velocity.z >> 6) >> 10) * 64;
      return 1;
    }
    Vec3_Normalize(&offset);
    if ((unsigned int)(((int)ArcCos((int)Vec3_Dot(player->facing, &offset)) >> 16) - 151) < 49) {
      return 1;
    }
  }
  return 0;
}

void Player_CycleCameraView(Player *player) {
  Vec3 camera_position;
  Vec3 camera_position_y;
  Vec3 camera_position_z;
  int yes;
  App *app;
  int view;
  int z;
  int new_y;
  PlayerCamera *camera;

  yes = 1;
  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_UP) != 0) {
    player->is_changing_view = yes;
  next_view:;
    view = player->camera_view + 1;
    player->camera_view = view;
    if (view >= 4) {
      player->camera_view = 0;
      player->is_changing_view = 0;
    } else {
      if (view < 1) {
        Camera_GetPosition(&camera_position_z, (PlayerCamera *)player->camera);
        z = camera_position_z.z;
        Camera_GetPosition(&camera_position_y, (PlayerCamera *)player->camera);
        new_y = camera_position_y.y - 435000;
      } else if (view < 2) {
        Camera_GetPosition(&camera_position_z, (PlayerCamera *)player->camera);
        z = camera_position_z.z;
        Camera_GetPosition(&camera_position_y, (PlayerCamera *)player->camera);
        new_y = camera_position_y.y + 435000;
      } else {
        camera = (PlayerCamera *)player->camera;
        if (view < 3) {
          Camera_GetPosition(&camera_position_z, camera);
          z = camera_position_z.z;
          Camera_GetPosition(&camera_position_y, (PlayerCamera *)player->camera);
          new_y = camera_position_y.y - 290000;
        } else {
          Camera_GetPosition(&camera_position_z, camera);
          z = camera_position_z.z;
          Camera_GetPosition(&camera_position_y, (PlayerCamera *)player->camera);
          new_y = camera_position_y.y + 290000;
        }
      }
      Camera_GetPosition(&camera_position, (PlayerCamera *)player->camera);
      PlayerCamera_SetPosition((PlayerCamera *)player->camera, camera_position.x, new_y, z);
    }
  } else if (player->is_changing_view != 0) {
    goto next_view;
  }
}

void Player_CycleWeapons(Player *player) {
  int next_weapon;
  unsigned char step;
  unsigned int weapon;

  next_weapon = player->cycle_timer + 1;
  player->cycle_timer = next_weapon;
  player->unknown_430 = 0;
  if ((next_weapon & 3) != 0) {
    return;
  }
  step = *(signed char *)&player->weapon_cycle_step;
  if (step > player->owned_weapon_count) {
    player->pending_index = 0;
    StateMachine_RequestState(player->hands, 6, 0);
  } else if (player->active_hand == 1) {
    weapon = player->weapon_index;
    switch (weapon) {
    default:
      break;
    case 1:
      player->weapon_cycle_step = (signed char)(step + 1);
      next_weapon = 2;
      break;
    case 2:
      player->weapon_cycle_step = (signed char)(step + 1);
      next_weapon = 3;
      break;
    case 3:
      player->weapon_cycle_step = (signed char)(step + 1);
      if (player->grenade_launcher->is_owned != 0) {
        next_weapon = 4;
      } else {
        goto use_pistol;
      }
      break;
    case 0:
    use_pistol:;
      next_weapon = 1;
      break;
    case 4:
      player->weapon_cycle_step = (signed char)(step + 1);
      goto use_pistol;
    }
    if (weapon == next_weapon) {
      return;
    }
    if (AT(unsigned char, *(int *)((int)player + next_weapon * 4 + 504), 91) != 0) {
      player->pending_hand = 1;
      player->pending_index = (signed char)next_weapon;
      StateMachine_RequestState(player->hands, 6, 0);
    } else {
      player->switch_press_count = 0;
    }
  } else {
    player->pending_hand = 1;
    *(signed char *)&player->pending_index = AT(signed char, player, 540);
    StateMachine_RequestState(player->hands, 6, 0);
    player->switch_press_count = 0;
  }
}

// Starts an attack: casts the chosen plasmid, swings the wrench or fires the gun, or reloads.
int Player_EnterAttackState(Player *player) {
  AnimatedModel *arms;
  Enemy *animation;
  LastWeapon *last_weapon;
  AnimatedModel *weapon_arms;
  LastWeapon *shotgun;
  LastWeapon *machine_gun;
  LastWeapon *pistol;
  int animation_id;
  int is_looping;
  LastWeapon *last_self;
  LastWeapon *shotgun_self;
  LastWeapon *machine_gun_self;
  LastWeapon *pistol_self;

  switch (player->active_hand) {
  case 2:
    if (Inventory_IsOutOfEve((Inventory *)&player->inventory) == 0) {
      if (player->plasmid_index == 0) {
        arms = player->hand_model;
        animation = (Enemy *)2;
      } else if (player->plasmid_index == 1) {
        arms = player->hand_model;
        animation = (Enemy *)5;
      } else {
        if (player->plasmid_index != 2) {
          return 0;
        }
        arms = player->hand_model;
        animation = (Enemy *)32;
      }
      AnimatedModel_PlayAnimationSlot(arms, (int)animation, 1);
    } else if ((GetApp()->game->level_number != 0 || GetApp()->game->level->unknown_74 == 0) &&
               TutorialBox_GetPageNumber(GetApp()->game->level->tutorial) != 5) {
      TutorialBox_Show(GetApp()->game->level->tutorial, 60, 2);
    }
    break;
  case 1:
    player->unknown_134 = 0;
    switch (player->weapon_index) {
    default:
      break;
    case 0:
      player->unknown_134 = 1;
      weapon_arms = player->hand_model;
      if (player->swing_count != 0) {
        animation_id = 35;
        is_looping = 0;
        AnimatedModel_PlayAnimationSlot(weapon_arms, animation_id, is_looping);
      clear_swing:;
        player->swing_count = 0;
      } else {
        AnimatedModel_PlayAnimationSlot(weapon_arms, 34, 0);
        player->swing_count = 40;
      }
      break;
    case 1:
      if (VCALL(player->pistol, WEAPON_SET_AMMO)(player->pistol) != 0) {
        return 0;
      }
      pistol = (LastWeapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
      pistol_self = pistol;
      if (VCALL(pistol_self, WEAPON_GET_AMMO)(pistol_self, 1) == 0) {
        weapon_arms = player->hand_model;
        animation_id = 21;
        is_looping = 0;
        AnimatedModel_PlayAnimationSlot(weapon_arms, animation_id, is_looping);
        goto clear_swing;
      }
      StateMachine_ChangeStateById(player->hands, 3);
      break;
    case 3:
      if (VCALL(player->shotgun, WEAPON_SET_AMMO)(player->shotgun) != 0) {
        return 0;
      }
      shotgun = (LastWeapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
      shotgun_self = shotgun;
      if (VCALL(shotgun_self, WEAPON_GET_AMMO)(shotgun_self, 1) == 0) {
        AnimatedModel_PlayAnimationSlot(player->hand_model, 24, 0);
        weapon_arms = (AnimatedModel *)AT(int, *(int *)((int)player + player->weapon_index * 4 + 504), 4);
        animation_id = 1;
        is_looping = 0;
        AnimatedModel_PlayAnimationSlot(weapon_arms, animation_id, is_looping);
        goto clear_swing;
      }
      StateMachine_ChangeStateById(player->hands, 3);
      break;
    case 2:
      if (VCALL(player->machine_gun, WEAPON_SET_AMMO)(player->machine_gun) != 0) {
        return 0;
      }
      machine_gun = (LastWeapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
      machine_gun_self = machine_gun;
      if (VCALL(machine_gun_self, WEAPON_GET_AMMO)(machine_gun_self, 1) == 0) {
        if (AnimatedModel_GetAnimationSlot(player->hand_model) != 12) {
          weapon_arms = player->hand_model;
          animation_id = 12;
          is_looping = 1;
          AnimatedModel_PlayAnimationSlot(weapon_arms, animation_id, is_looping);
        }
        goto clear_swing;
      }
      StateMachine_ChangeStateById(player->hands, 3);
      break;
    case 4:
      if (VCALL(player->grenade_launcher, WEAPON_SET_AMMO)(player->grenade_launcher) != 0) {
        return 0;
      }
      last_weapon = (LastWeapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
      last_self = last_weapon;
      if (VCALL(last_self, WEAPON_GET_AMMO)(last_self, 1) != 0) {
        StateMachine_ChangeStateById(player->hands, 3);
      } else {
        if (AnimatedModel_GetAnimationSlot(player->hand_model) != 16) {
          weapon_arms = player->hand_model;
          animation_id = 16;
          is_looping = 0;
          AnimatedModel_PlayAnimationSlot(weapon_arms, animation_id, is_looping);
        }
        goto clear_swing;
      }
      break;
    }
    break;
  }
  return 0;
}

Enemy *Player_EnterGrenadeMode(PlayerView11 *player) {
  player->unknown_230 = 3;
  Player_PlaceHandModel((PlayerView16 *)player, 3);
  return AnimatedModel_PlayAnimationSlot(player->animated_model, 51, 0);
}

int Player_EnterIdleState(Player *player) {
  AnimatedModel *hand_model;
  int animation;

  player->needs_axis_update = 1;
  if (player->is_ammo_type_changed != 0) {
    StateMachine_ChangeStateById(player->hands, 3);
    player->is_ammo_type_changed = 0;
  } else {
    player->is_grabbing = 0;
    switch (player->active_hand) {
    case 2:
      if (player->plasmid_index == 0) {
        hand_model = player->hand_model;
        animation = 0;
      } else if (player->plasmid_index == 1) {
        hand_model = player->hand_model;
        animation = 4;
      } else {
        if (player->plasmid_index != 2) {
          return 0;
        }
        if (player->held_object != NULL) {
          animation = 29;
        } else {
          animation = 27;
        }
        hand_model = player->hand_model;
      }
      AnimatedModel_PlayAnimationSlot(hand_model, animation, 1);
      break;
    case 1:
      player->unknown_134 = 0;
      switch (player->weapon_index) {
      default:
        break;
      case 0:
        hand_model = player->hand_model;
        animation = 33;
        AnimatedModel_PlayAnimationSlot(hand_model, animation, 1);
        break;
      case 1:
        hand_model = player->hand_model;
        animation = 19;
        AnimatedModel_PlayAnimationSlot(hand_model, animation, 1);
        break;
      case 3:
        hand_model = player->hand_model;
        animation = 23;
        AnimatedModel_PlayAnimationSlot(hand_model, animation, 1);
        break;
      case 2:
        hand_model = player->hand_model;
        animation = 11;
        AnimatedModel_PlayAnimationSlot(hand_model, animation, 1);
        break;
      case 4:
        hand_model = player->hand_model;
        animation = 15;
        AnimatedModel_PlayAnimationSlot(hand_model, animation, 1);
        break;
      }
      break;
    }
  }
  return 0;
}

// Picks the enemy the player should lock onto, or switches to the next one when turning.
int Player_FindAimTarget(Player *player, int turn_direction) {
  AimDirection aim_direction;
  Scratch camera_position;
  Scratch target_position;
  Scratch to_target;
  Scratch eye_position;
  Scratch scratch;
  unsigned int index;
  int is_found;
  TwoZSign *best_angle;
  Slot11 *slot;
  EntityView3 *entity;
  int health;
  NegatedY *target_y;
  NegatedY *camera_y;
  int height_difference;
  TwoZSign *angle;
  int lost_frames;
  int new_lost_frames;
  EntityView3 *target_self;
  ((void (*)(MethodOwner *, Block1 *))Camera_GetDirection)((MethodOwner *)&aim_direction,
                                                           ((Block12 *)player)->unknown_2b8);
  aim_direction.negated_y = 0;
  ((void (*)(MethodOwner *, Block1 *))Camera_GetPosition)((MethodOwner *)&camera_position,
                                                          ((Block12 *)player)->unknown_2b8);
  ((Block12 *)player)->entity_view = 0;
  aim_direction.two_zsign = (TwoZSign *)-1966080;
  index = 0;
  is_found = 0;
  best_angle = (TwoZSign *)0x2710000;
  for (; *(unsigned int *)(*(int *)(((int (*)()) * (int *)(*(int *)((int)game_start - 4) + 192))() + 32) + 12) > index;
       index = index + 1) {
    slot = (Slot11 *)(*(int *)(*(int *)(((int (*)()) * (int *)(*(int *)((int)game_start - 4) + 192))() + 32) + 8) +
                      index * 4);
    entity = slot->entity_view;
    ((void (*)(MethodOwner *, Block1 *))Camera_GetPosition)((MethodOwner *)&eye_position,
                                                            ((Block12 *)player)->unknown_2b8);
    if (entity->unknown_4 != 0) {
      health = entity->health;
      if (health != 0 && (int)entity->entity_view == 0 && entity->unknown_4 < 22 &&
          ((int (*)(Block5 *, MethodOwner *, EntityView3 *))CollisionWorld_CanSeeEntity)(
              (Block5 *)*(
                  int *)(*(int *)(*(int *)(((int (*)()) * (int *)(*(int *)((int)game_start - 4) + 192))() + 32) + 492) +
                         44),
              (MethodOwner *)&eye_position, entity) != 0) {
        target_self = entity;
        ((void (*)(int, int))(target_self->methods->unknown_1c + (int)target_self->methods))((int)&scratch,
                                                                                             (int)target_self);
        ((void (*)(MethodOwner *, MethodOwner *))Vec3_Copy)((MethodOwner *)&target_position, (MethodOwner *)&scratch);
        ((void (*)(MethodOwner *, MethodOwner *, MethodOwner *))Vec3_Subtract)(
            (MethodOwner *)&scratch, (MethodOwner *)&target_position, (MethodOwner *)&camera_position);
        ((void (*)(MethodOwner *, MethodOwner *))Vec3_Copy)((MethodOwner *)&to_target, (MethodOwner *)&scratch);
        target_y = target_position.negated_y;
        camera_y = camera_position.negated_y;
        to_target.negated_y = 0;
        height_difference = (int)target_y - (int)camera_y;
        if (height_difference <= 50000 && height_difference >= -50000 &&
            ((int (*)(MethodOwner *, MethodOwner *))Vec3_Dot)((MethodOwner *)&to_target,
                                                              (MethodOwner *)&aim_direction) >= 0) {
          ((long long (*)(MethodOwner *))Vec3_Normalize)((MethodOwner *)&to_target);
          ((long long (*)(MethodOwner *))Vec3_Normalize)((MethodOwner *)&aim_direction);
          ((void (*)(MethodOwner *, MethodOwner *, MethodOwner *))Vec3_Cross)(
              (MethodOwner *)&scratch, (MethodOwner *)&to_target, (MethodOwner *)&aim_direction);
          angle = (TwoZSign *)(57 * ((int (*)(MethodOwner *))Vec3_Length)((MethodOwner *)&scratch));
          lost_frames = ((Block12 *)player)->new_lost_frames;
          if ((int)scratch.negated_y > 0) {
            angle = (TwoZSign *)-(int)angle;
          }
          new_lost_frames = lost_frames + 1;
          ((Block12 *)player)->new_lost_frames = new_lost_frames;
          if ((int)(TwoZSign *)turn_direction > 0) {
            if ((int)angle < 0x1e0000) {
              if ((int)angle > 0) {
                if ((int)angle < (int)best_angle) {
                take_target:;
                  ;
                  ((Block12 *)player)->unknown_3d8 = 1;
                  ((Block12 *)player)->entity_view = entity;
                  ((Block12 *)player)->new_lost_frames = 0;
                  is_found = 1;
                  best_angle = angle;
                }
                goto next_entity;
              }
            }
          check_lost:;
            ;
            if (new_lost_frames <= 3) {
              goto next_entity;
            }
          } else {
            if ((int)(TwoZSign *)turn_direction >= 0 || (int)angle <= (int)aim_direction.two_zsign || (int)angle >= 0) {
              goto check_lost;
            }
            if ((int)angle > -(int)best_angle) {
              goto take_target;
            }
            goto next_entity;
          }
        }
        ((Block12 *)player)->unknown_3d8 = 0;
      }
    }
  next_entity:;
    ;
  }
  if (is_found == 0 || (int)best_angle == 0) {
    ((Block12 *)player)->entity_view = 0;
    return (int)(TwoZSign *)turn_direction;
  }
  return (int)best_angle;
}

int Player_FinishSwitchWeapon(PlayerView14 *player) {
  App *app;
  Machine *machine;
  NextState *next_state;
  int next_owner;
  NextState *previous_state;
  int exit_handler;
  int exit_owner;
  int enter_owner;

  if (AnimatedModel_IsAnimationFinished(player->animated_model, 1, 0) == 0) {
    return 0;
  }
  if (player->unknown_2c4 == 1) {
    player->unknown_21c = player->unknown_2c6;
    player->unknown_230 = 1;
    Player_PlaceHandModel((PlayerView16 *)player, 1);
    app = GetApp();
    Game_QueueKeyRelease(app->game, KEY_5);
  } else if (player->unknown_2c4 == 2) {
    player->unknown_220 = player->unknown_2c6;
    player->unknown_230 = 2;
    Player_PlaceHandModel((PlayerView16 *)player, 2);
    app = GetApp();
    Game_QueueKeyRelease(app->game, KEY_5);
  }
  machine = player->machine;
  next_state = (NextState *)machine->previous_state;
  if (next_state != NULL) {
    next_owner = machine->owner;
    if (next_owner != 0) {
      previous_state = (NextState *)machine->current_state;
      machine->previous_state = (NewState *)previous_state;
      if (previous_state != NULL) {
        exit_handler = previous_state->exit;
        if (exit_handler != 0) {
          exit_owner = machine->owner;
          ((Function)exit_handler)(exit_owner);
        }
      }
      machine->current_state = (NewState *)next_state;
      if (next_state->enter != NULL) {
        enter_owner = machine->owner;
        next_state->enter(enter_owner);
      }
    }
  }
  return 0;
}

// Reacts to the keys: crouching, changing weapons and plasmids, firing, reloading and healing.
int Player_HandleInput(Player *player) {
  Vec3 position;
  Vec3 ceiling;
  int *inventory;
  short medkits;
  App *app;
  App *app2;
  int is_busy;
  unsigned char *ammo_type_ref;
  unsigned char old_ammo_type;
  Weapon *weapon_item;
  Weapon *checked_weapon;
  unsigned char *next_ammo_type_ref;
  Weapon *next_weapon_item;
  Weapon *next_checked_weapon;
  int weapon_index;
  App *app3;
  unsigned char hand;
  unsigned char press_count;
  int release_dispatcher;
  unsigned char weapon_hand;
  int weapon;
  unsigned int weapon_tries;
  int next_weapon;
  int slot_index;
  Weapon *candidate;
  unsigned char is_owned;
  App *app4;
  unsigned char hand_for_plasmid;
  unsigned char plasmid_presses;
  unsigned char plasmid_hand;
  unsigned int plasmid_tries;
  int next_plasmid;
  int plasmid;
  Plasmid *current_plasmid_item;
  unsigned char has_plasmid;
  Plasmid *next_plasmid_item;
  unsigned char has_next_plasmid;
  int drop_dispatcher;
  App *app5;
  int self_dispatcher;
  Entity *lock;
  int lock_dispatcher;
  App *app6;
  Player *hands;
  unsigned char hands_state;
  unsigned char active_hand;
  App *app7;
  int throw_state;
  int busy_flag;
  App *app8;
  Weapon *reload_weapon;
  App *app9;
  short health;
  BrewHelpers *helpers;
  App *app10;
  App *app11;
  short eve;
  BrewHelpers *helpers2;
  Weapon *ammo_weapon;
  Weapon *ammo_weapon_again;
  Weapon *reloading_weapon;

  inventory = &player->inventory;
  if (player->is_dead != 0) {
    Player_ChangeHealth((PlayerView4 *)inventory, -10, 0);
    player->is_dead = 1;
    return 0;
  }
  if (PlayerStats_Get((int)inventory, 5) <= 0) {
    medkits = player->medkit_count;
    if (medkits <= 0) {
      Player_ChangeHealth((PlayerView4 *)inventory, -10, 0);
      player->is_dead = 1;
      return 0;
    }
  }
  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_SELECT) != 0 &&
      (GetApp()->game->level->state == 35 || GetApp()->game->level->state == 5 || GetApp()->game->level->state == 22 ||
       GetApp()->game->level->state == 20 || GetApp()->game->level->state == 19) &&
      player->is_input_locked == 0) {
    if (player->height >= 0xb0000) {
      player->height = 0x30000;
      if (player->is_tip_pending == 0) {
        if (Player_CanStandUp(player) != NULL) {
          Player_StartVoiceLine((PlayerView9 *)player, 13, 0);
        }
      }
    } else {
      Vec3_Copy(&position, player->position);
      Vec3_Copy(&ceiling, player->position);
      position.y += 0x30000;
      ceiling.y += 0xf0000;
      if (CollisionWorld_TraceMovement(GetApp()->game->level->collision, &position, &ceiling, (Entity *)player, NULL)
              ->kind != 1) {
        player->height = 0xb0000;
        Player_StopVoiceLine((PlayerView8 *)player);
        TutorialBox_Clear(GetApp()->game->level->tutorial);
      }
    }
    position.x = 0;
    position.y = 0;
    position.z = 0;
    Camera_SetVelocity(player->camera, &position);
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_LEFT) != 0 && player->active_hand == 1) {
    is_busy = player->is_input_locked;
    if (is_busy == 0) {
      if (player->weapon_index != 0 && player->weapon_index != 4) {
        ammo_type_ref = (unsigned char *)(*(int *)((int)player + player->weapon_index * 4 + 504) + 148);
        old_ammo_type = *(signed char *)&*ammo_type_ref;
        *ammo_type_ref = (signed char)(*ammo_type_ref + 1);
        weapon_item = (Weapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
        if (weapon_item->ammo_type >= 3) {
          weapon_item->ammo_type = 0;
        }
        checked_weapon = (Weapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
        ammo_weapon = checked_weapon;
        if (VCALL(ammo_weapon, WEAPON_SET_AMMO)(ammo_weapon) != 0) {
          next_ammo_type_ref = (unsigned char *)(*(int *)((int)player + player->weapon_index * 4 + 504) + 148);
          *next_ammo_type_ref = (signed char)(*next_ammo_type_ref + 1);
          next_weapon_item = (Weapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
          if (next_weapon_item->ammo_type >= 3) {
            next_weapon_item->ammo_type = 0;
          }
          next_checked_weapon = (Weapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
          ammo_weapon_again = next_checked_weapon;
          if (VCALL(ammo_weapon_again, WEAPON_SET_AMMO)(ammo_weapon_again) != 0) {
            weapon_index = player->weapon_index;
            AT(unsigned char, *(int *)((int)player + weapon_index * 4 + 504), 148) = old_ammo_type;
          }
        }
        if (AT(unsigned char, *(int *)((int)player + player->weapon_index * 4 + 504), 148) != old_ammo_type) {
          player->is_ammo_type_changed = 1;
          if (TutorialBox_GetPageNumber(GetApp()->game->level->tutorial) == 3 ||
              TutorialBox_GetPageNumber(GetApp()->game->level->tutorial) == 4) {
            TutorialBox_Clear(GetApp()->game->level->tutorial);
          }
        }
      }
      Game_QueueKeyRelease(GetApp()->game, KEY_LEFT);
    }
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_3) != 0) {
    hand = *(signed char *)&player->active_hand;
    if (hand != 0 && player->is_input_locked == 0) {
      if (AT(unsigned char, player->hands->name, 184) == 3) {
        return 0;
      }
      press_count = *(signed char *)&player->switch_press_count;
      player->switch_press_count = (signed char)(press_count + 1);
      if ((unsigned int)((press_count + 1) & 255) <= 1) {
        if (player->held_object != NULL) {
          release_dispatcher = GetApp()->game->dispatcher;
          ceiling.x = 0;
          SendEntityEvent(release_dispatcher, (Entity *)player, player->held_object, 0, 22, (char *)ceiling.x);
        }
        weapon_hand = *(signed char *)&player->active_hand;
        weapon = player->weapon_index;
        weapon_tries = 0;
        do {
          if (weapon_hand == 1) {
            next_weapon = (int)(weapon + weapon_tries + 1) % 5;
            slot_index = next_weapon & 255;
            if (weapon != slot_index) {
              candidate = (Weapon *)*(int *)((int)player + slot_index * 4 + 504);
              if (candidate != NULL) {
                is_owned = *(signed char *)&candidate->is_owned;
                if (is_owned != 0) {
                  player->pending_hand = 1;
                  player->pending_index = (signed char)next_weapon;
                  StateMachine_RequestState(player->hands, 6, 0);
                  break;
                }
              }
              player->switch_press_count = 0;
            }
          } else {
            player->pending_hand = 1;
            player->pending_index = (signed char)weapon;
            StateMachine_RequestState(player->hands, 6, 0);
            player->switch_press_count = 0;
            player->unknown_42c = 1;
            break;
          }
          weapon_tries = (weapon_tries + 1) & 255;
        } while (weapon_tries < 5);
      }
    }
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_1) != 0) {
    hand_for_plasmid = *(signed char *)&player->active_hand;
    if (hand_for_plasmid != 0 && player->is_input_locked == 0) {
      if (Inventory_IsOutOfEve((Inventory *)inventory) != 0) {
        Player_StopVoiceLine((PlayerView8 *)player);
        TutorialBox_Clear(GetApp()->game->level->tutorial);
        TutorialBox_Show(GetApp()->game->level->tutorial, 60, 5);
      }
      plasmid_presses = *(signed char *)&player->switch_press_count;
      player->switch_press_count = (signed char)(plasmid_presses + 1);
      if ((unsigned int)((plasmid_presses + 1) & 255) <= 1) {
        plasmid_hand = *(signed char *)&player->active_hand;
        plasmid_tries = 0;
        do {
          if (plasmid_hand == 2) {
            next_plasmid = (int)(player->plasmid_index + plasmid_tries + 1) % 3 & 255;
          try_plasmid:;
            if (player->plasmid_index != next_plasmid) {
              next_plasmid_item = (Plasmid *)*(int *)((int)player + next_plasmid * 4 + 524);
              if (next_plasmid_item != NULL) {
                has_next_plasmid = *(signed char *)&next_plasmid_item->is_owned;
                if (has_next_plasmid != 0) {
                  if (player->plasmid_index == 2 && player->held_object != NULL) {
                    drop_dispatcher = GetApp()->game->dispatcher;
                    ceiling.x = 0;
                    SendEntityEvent(drop_dispatcher, (Entity *)player, player->held_object, 0, 22, (char *)ceiling.x);
                    player->held_object = NULL;
                  }
                  player->pending_hand = 2;
                  player->pending_index = (signed char)next_plasmid;
                  StateMachine_RequestState(player->hands, 6, 0);
                  break;
                }
              }
              player->switch_press_count = 0;
            }
          } else {
            plasmid = player->plasmid_index;
            next_plasmid = plasmid & 255;
            current_plasmid_item = (Plasmid *)*(int *)((int)player + next_plasmid * 4 + 524);
            if (current_plasmid_item != NULL) {
              has_plasmid = *(signed char *)&current_plasmid_item->is_owned;
              if (has_plasmid != 0) {
                player->pending_hand = 2;
                player->pending_index = (signed char)plasmid;
                StateMachine_RequestState(player->hands, 6, 0);
                player->unknown_42c = 1;
                player->switch_press_count = 0;
                break;
              }
            }
            player->plasmid_index = plasmid + 1;
            if (plasmid + 1 >= 3) {
              player->plasmid_index = 0;
            }
            player->switch_press_count = 0;
            goto try_plasmid;
          }
          plasmid_tries = (plasmid_tries + 1) & 255;
        } while (plasmid_tries < 3);
      }
    }
  }
  app5 = GetApp();
  if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_0) != 0 && player->is_input_locked == 0 &&
      GetApp()->game->level->can_override != 0) {
    player->has_used_override = 1;
    self_dispatcher = GetApp()->game->dispatcher;
    ceiling.x = 0;
    SendEntityEvent(self_dispatcher, (Entity *)player, (Entity *)player, 0, 45, (char *)ceiling.x);
    lock = Game_FindEntityByName(GetApp()->game, "Lock_1");
    lock_dispatcher = GetApp()->game->dispatcher;
    ceiling.x = 0;
    SendEntityEvent(lock_dispatcher, (Entity *)player, lock, 0, 17, (char *)ceiling.x);
    GetApp()->game->level->can_override = 0;
    Game_QueueKeyRelease(GetApp()->game, KEY_0);
  } else {
    app6 = GetApp();
    if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_5) == 0) {
    other_keys:;
      if (GetApp()->game->level->state != 1 && GetApp()->game->level->state != 3 && GetApp()->game->level->state != 4 &&
          player->is_controls_locked == 0) {
        busy_flag = player->is_input_locked;
        if (busy_flag == 0) {
          app8 = GetApp();
          if (VCALL(app8->game->input, INPUT_IS_KEY_DOWN)(app8->game->input, KEY_SOFT_LEFT) != 0 &&
              player->active_hand == 1) {
            if (player->weapon_index > 0) {
              reload_weapon = (Weapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
              reloading_weapon = reload_weapon;
              if (VCALL(reloading_weapon, WEAPON_GET_AMMO)(reloading_weapon, 0) != 0) {
                StateMachine_ChangeStateById(player->hands, 3);
              }
            }
            Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
          }
          app9 = GetApp();
          if (VCALL(app9->game->input, INPUT_IS_KEY_DOWN)(app9->game->input, KEY_SOFT_RIGHT) != 0) {
            health = player->health;
            helpers = GET_HELPER();
            if (GetApp()->game->level->has_health_upgrade != 0) {
              if (health >= helpers->GetAppInstance()->game->level->values->max_health_upgraded) {
                if (player->medkit_count > 0) {
                  app10 = GetApp();
                  TutorialBox_Show(app10->game->level->tutorial, 15, 19);
                }
              } else {
                Player_UseMedKit(inventory);
              }
            } else if (health < helpers->GetAppInstance()->game->level->values->max_health) {
              Player_UseMedKit(inventory);
            } else if (player->medkit_count > 0) {
              app10 = GetApp();
              TutorialBox_Show(app10->game->level->tutorial, 15, 19);
            }
            Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
          }
          app11 = GetApp();
          if (VCALL(app11->game->input, INPUT_IS_KEY_DOWN)(app11->game->input, KEY_SOFT_LEFT) != 0 &&
              player->active_hand == 2) {
            eve = player->eve;
            helpers2 = GET_HELPER();
            if (GetApp()->game->level->has_eve_upgrade != 0) {
              if (eve < helpers2->GetAppInstance()->game->level->values->max_eve_upgraded) {
                Player_UseEveHypo(inventory);
              }
            } else if (eve < helpers2->GetAppInstance()->game->level->values->max_eve) {
              Player_UseEveHypo(inventory);
            }
            Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
          }
        }
      }
      if (player->unknown_274 == 0) {
        Player_UpdateMovement(player);
      }
      return 0;
    }
    hands = player->hands;
    hands_state = AT(signed char, hands->name, 184);
    if (hands_state == 2 || hands_state == 9) {
      goto other_keys;
    }
    active_hand = *(signed char *)&player->active_hand;
    if (active_hand == 0 || player->is_input_locked != 0) {
      goto other_keys;
    }
    if (hands_state == 3 || hands_state == 5) {
      return 0;
    }
    switch (active_hand) {
    case 2:
      if (player->plasmid_index == 2) {
        if (hands_state == 8 && player->grab_timer > 5) {
          throw_state = 9;
        } else {
          app7 = GetApp();
          VCALL(app7->game->sound, SOUND_PLAY)(app7->game->sound, 70);
          hands = player->hands;
          throw_state = 8;
        }
        StateMachine_ChangeStateById(hands, throw_state);
      } else {
        StateMachine_ChangeStateById(hands, 2);
        if (TutorialBox_GetPageNumber(GetApp()->game->level->tutorial) != 2) {
          Player_StopVoiceLine((PlayerView8 *)player);
          TutorialBox_Clear(GetApp()->game->level->tutorial);
        }
      }
      break;
    case 1:
      switch (player->weapon_index) {
      default:
        break;
      case 0:
        StateMachine_ChangeStateById(hands, 2);
        return 0;
      case 1:
      case 2:
      case 3:
      case 4:
        player->swing_count = 0;
        break;
      }
      if (player->swing_count > 5) {
        return 1;
      }
      throw_state = 2;
      StateMachine_ChangeStateById(hands, throw_state);
      break;
    }
  }
  return 1;
}

// The player's message handler: touching things, picking up items, taking damage and scripted events.
int Player_HandleMessage(Player *player, Message6 *message, int extra) {
  Vec3 point;
  int damage;
  unsigned char message_id;
  BrewHelpers *helpers;
  int *inventory;
  Vec3 *destination;
  Vec3 *source;
  FloorSlot *floor_slot;
  int floor;
  EventSender *other;
  unsigned char sender_type;
  LevelView *level;
  EventSender *container;
  int is_solid;
  EventSender *item;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  TutorialBox *tutorial;
  short health_at_super_hypo;
  BrewHelpers *helpers2;
  App *app6;
  int heal_amount;
  short health_at_large_hypo;
  BrewHelpers *helpers3;
  short health_at_small_hypo;
  BrewHelpers *helpers4;
  short health_now;
  short eve_now;
  short health_now_upgraded;
  short eve_now_upgraded;
  short eve_again;
  App *(*get_app)();
  App *app7;
  EventSender *pickup;
  unsigned short dollars_total;
  unsigned short dollars_before;
  char *item_name;
  int wallet_total;
  App *app8;
  LevelView *current_level;
  int tip_number;
  LevelView *state_level;
  App *app9;
  unsigned char attacker_type;
  unsigned char hit_count;
  App *app10;
  unsigned char turret_hit_count;
  short medkits;
  App *app11;
  Player *hands;
  unsigned char step_count;
  int i;
  int next_state;
  App *app12;
  short medkits_left;
  int duration;
  int tip;
  EventSender *reward_source;
  BrewHelpers *helpers5;
  RewardDialog *dialog;
  App *app13;
  App *app14;
  FirstTrigger *first_trigger;
  Entity *second_trigger;
  App *app15;
  int hands_state_id;
  int weapon_slot;
  unsigned short owned_count;
  short ammo_amount;

  message_id = message->id;
  helpers = GET_HELPER();
  inventory = &player->inventory;
  if (message_id == 41) {
    player->control_mode = 1;
  } else if (message_id <= 41) {
    if (message_id != 17) {
      if (message_id <= 17) {
        destination = &player->floor_normal;
        if (message_id == 4) {
          source = (Vec3 *)((int)message->data + 8);
        copy_point:;
          Vec3_Copy(destination, source);
        } else if (message_id <= 4) {
          switch (message_id) {
          case 3:
            player->unknown_320 = 1;
            floor_slot = (FloorSlot *)&player->floor_height;
            floor = floor_slot->floor;
            floor_slot->unknown_21c->floor = floor;
          default:
            break;
          case 1:
            Vec3_Copy(&player->previous_floor_normal, destination);
            player->camera->position.y = message->data->unknown_c + 0x10000;
            source = (Vec3 *)((int)message->data + 20);
            goto copy_point;
          case 2:
            other = message->sender;
            sender_type = other->sender_type;
            if (sender_type != 14) {
              if (sender_type <= 14) {
                switch (sender_type) {
                default:
                  break;
                case 2:
                  player->attacker = other;
                  Player_UpdateHitAngle(player, other, sender_type);
                  if (message->sender->is_dead == 1) {
                    if (message->sender->is_active != 0) {
                      if (GetApp()->game->level->state == 5 && player->loot_target != message->sender) {
                        Player_SetUseTarget((PlayerView20 *)player, 0, (UseTarget *)player->loot_target);
                      }
                      player->loot_target = message->sender;
                      Level_ChangeState(GetApp()->game->level, 5, 10);
                      if (message->sender->loot_container_2.is_open != 0) {
                        message->sender->loot_container_2.is_open = 0;
                      }
                    } else {
                      goto handled;
                    }
                  }
                  if (message->sender->is_dead != 0 || Player_CollideWithEntity(player, message->sender) != 0) {
                    break;
                  }
                restore_position:;
                  Entity_GetPreviousPosition(&point, (Entity *)player);
                  destination = &player->camera->position;
                  source = &point;
                  Vec3_Copy(destination, source);
                  break;
                case 10:
                  if (other->unknown_3c == 0) {
                    break;
                  }
                  if (other->is_dead == 0) {
                    Entity_GetPreviousPosition(&point, (Entity *)player);
                    Vec3_Copy(&player->camera->position, &point);
                    if (message->sender->is_dead == 0) {
                      goto handled;
                    }
                  }
                  if (message->sender->is_dead != 1 || message->sender->is_active == 0) {
                    break;
                  }
                  if (GetApp()->game->level->state == 5 && player->loot_target != message->sender) {
                    Player_SetUseTarget((PlayerView20 *)player, 0, (UseTarget *)player->loot_target);
                  }
                  player->loot_target = message->sender;
                  Level_ChangeState(GetApp()->game->level, 5, 10);
                  if (message->sender->loot_container.is_open != 0) {
                    message->sender->loot_container.is_open = 0;
                  }
                  break;
                case 8:
                  if (other->is_dead != 0) {
                    if (helpers->GetAppInstance()->game->level->state == 5 && player->loot_target != message->sender) {
                      Player_SetUseTarget((PlayerView20 *)player, 0, (UseTarget *)player->loot_target);
                      level = GetApp()->game->level;
                      if (level->state == 6 && level->hacking != NULL) {
                        HackingGame_Destroy(level->hacking, 1);
                        level->hacking = NULL;
                      }
                      *(signed char *)&level->state = *(signed char *)&level->previous_state;
                      level->state_timer = level->saved_state_timer;
                    }
                    player->loot_target = message->sender;
                    message->sender->radius = 0xf0000;
                    if (Player_CollideWithEntity(player, message->sender) != 0) {
                      goto handled;
                    }
                  }
                case 0:
                  goto restore_position;
                case 4:
                  if (AT(unsigned char, other, 329) != 2) {
                    goto restore_position;
                  }
                  break;
                case 6:
                  if (other->is_dead != 0) {
                    if (other->is_active != 0) {
                      if (helpers->GetAppInstance()->game->level->state == 5 &&
                          player->loot_target != message->sender) {
                        Player_SetUseTarget((PlayerView20 *)player, 0, (UseTarget *)player->loot_target);
                      }
                      player->loot_target = message->sender;
                      Level_ChangeState(GetApp()->game->level, 5, 10);
                      if (message->sender->loot_container_3.is_open != 0) {
                        message->sender->loot_container_3.is_open = 0;
                      }
                    }
                  } else {
                    goto restore_position;
                  }
                case 1:
                case 3:
                case 5:
                case 7:
                case 9:
                  break;
                }
              } else {
                if (sender_type == 21) {
                  return 0;
                }
                if (sender_type <= 21) {
                  switch (sender_type) {
                  case 16:
                    if (other->is_dead == 0 && other->is_active != 0) {
                      Entity_GetPreviousPosition(&point, (Entity *)player);
                      Vec3_Copy(&player->camera->position, &point);
                    }
                    if (message->sender->unknown_3c == 0 || message->sender->is_dead != 1 ||
                        message->sender->is_active == 0) {
                      return 0;
                    }
                    if (GetApp()->game->level->state == 5 && player->loot_target != message->sender) {
                      Player_SetUseTarget((PlayerView20 *)player, 0, (UseTarget *)player->loot_target);
                    }
                    player->loot_target = message->sender;
                    Level_ChangeState(GetApp()->game->level, 5, 10);
                    container = message->sender;
                    if (container->loot_container_2.is_open == 0) {
                      return 0;
                    }
                    container->loot_container_2.is_open = 0;
                    break;
                  case 15:
                    if (other->is_dead == 0 && other->is_active != 0) {
                      Entity_GetPreviousPosition(&point, (Entity *)player);
                      Vec3_Copy(&player->camera->position, &point);
                    }
                    if (message->sender->unknown_3c == 0 || message->sender->is_dead != 1 ||
                        message->sender->is_active == 0) {
                      return 0;
                    }
                    if (GetApp()->game->level->state == 5 && player->loot_target != message->sender) {
                      Player_SetUseTarget((PlayerView20 *)player, 0, (UseTarget *)player->loot_target);
                    }
                    player->loot_target = message->sender;
                    Level_ChangeState(GetApp()->game->level, 5, 10);
                    container = message->sender;
                    if (container->loot_container_2.is_open == 0) {
                      return 0;
                    }
                    container->loot_container_2.is_open = 0;
                    break;
                  }
                } else if (sender_type == 23) {
                  other->unknown_1f8 = 1;
                  if (message->sender->unknown_1ec != 0) {
                    goto restore_position;
                  }
                }
              }
            } else {
              if (other->is_dead == 0) {
                if (other->is_active != 0) {
                  is_solid = other->is_solid;
                  if (is_solid != 0) {
                    if (Player_CollideWithEntity(player, other) == 0) {
                      Entity_GetPreviousPosition(&point, (Entity *)player);
                      Vec3_Copy(&player->camera->position, &point);
                    }
                  } else {
                    goto check_wrench_hit;
                  }
                } else {
                  goto check_wrench_hit;
                }
              }
              if (message->sender->is_dead == 1 && message->sender->is_active != 0) {
                if (GetApp()->game->level->state == 5 && player->loot_target != message->sender) {
                  Player_SetUseTarget((PlayerView20 *)player, 0, (UseTarget *)player->loot_target);
                }
                player->loot_target = message->sender;
                Level_ChangeState(GetApp()->game->level, 5, 10);
                if (message->sender->loot_container_2.is_open != 0) {
                  message->sender->loot_container_2.is_open = 0;
                }
              }
            check_wrench_hit:;
              if (AT(unsigned char, player->hands->name, 184) == 2) {
                SendEntityEvent(GetApp()->game->dispatcher, (Entity *)player, (Entity *)message->sender, 0, 17, NULL);
                if (player->weapon_index == 0) {
                  VCALL(message->sender, 28)(&point, message->sender);
                  point.y += 0xb0000;
                  VCALL(player->wrench, WEAPON_START_FIRING)(player->wrench, 0, &point);
                }
              }
            }
            break;
          }
        } else {
          switch (message_id) {
          case 16:
            Entity_SetPosition((EntityPosition *)player, (Vec3 *)message->data);
          default:
            break;
          case 8:
            item = message->sender;
            switch (item->item_kind - 2) {
            default:
              break;
            case 0:
              Player_ChangeHealth((PlayerView4 *)inventory, 10, 0);
              Player_AddEve((PlayerView5 *)inventory, -5);
              break;
            case 1:
              if (Inventory_AddFirstAidKit((Inventory *)inventory) != 0) {
                app8 = GetApp();
                VCALL(app8->game->sound, SOUND_PLAY)(app8->game->sound, 2);
                Loot_Collect((Loot *)message->sender, 1);
                if (GetApp()->game->level_number == 0) {
                  tip = 26;
                  tutorial = GetApp()->game->level->tutorial;
                show_tip:;
                  duration = 15;
                send_tip:;
                  TutorialBox_Show(tutorial, duration, tip);
                }
              } else {
                tip = 14;
                tutorial = GetApp()->game->level->tutorial;
                goto show_tip;
              }
              break;
            case 3:
              if (Inventory_AddDollars((Inventory *)inventory, item->amount) != 0) {
                dollars_total = player->dollars;
                dollars_before = player->wallet;
                item_name = (char *)Loot_GetName((Loot2 *)message->sender, message->sender->item_kind);
                PickupMessages_Add(GetApp()->game->level->messages, item_name, (short)(dollars_total - dollars_before));
                SendEntityEvent(GetApp()->game->dispatcher, NULL, (Entity *)player, 0, 52, NULL);
              } else {
                TutorialBox_Show(GetApp()->game->level->tutorial, 15, 20);
              }
              pickup = message->sender;
              wallet_total = player->wallet + pickup->amount;
              if (wallet_total > 500) {
                pickup->amount = wallet_total - 500;
              } else {
              take_pickup:;
                Loot_Collect((Loot *)pickup, 1);
              }
              break;
            case 5:
              get_app = GET_HELPER()->GetAppInstance;
              if (Inventory_AddEveHypo((Inventory *)inventory) != 0) {
                app7 = get_app();
                VCALL(app7->game->sound, SOUND_PLAY)(app7->game->sound, 2);
              finish_pickup:;
                pickup = message->sender;
                goto take_pickup;
              }
              tip = 18;
              tutorial = get_app()->game->level->tutorial;
              goto show_tip;
            case 6:
              if (helpers->GetAppInstance()->game->level->has_health_upgrade != 0 ||
                  GetApp()->game->level->has_eve_upgrade != 0) {
                health_now_upgraded = player->health;
                if (health_now_upgraded >= GetApp()->game->level->values->max_health_upgraded) {
                  if (GetApp()->game->level->has_eve_upgrade != 0) {
                    eve_now_upgraded = player->eve;
                    if (eve_now_upgraded < GetApp()->game->level->values->max_eve_upgraded) {
                      goto use_station;
                    }
                  }
                  eve_again = player->eve;
                  if (eve_again >= GetApp()->game->level->values->max_eve) {
                  already_full:;
                    app6 = GetApp();
                  show_full_tip:;
                    tutorial = app6->game->level->tutorial;
                    tip = 19;
                  show_long_tip:;
                    duration = 60;
                    goto send_tip;
                  }
                }
              use_station:;
                TutorialBox_Show(GetApp()->game->level->tutorial, 15, 8);
                Player_ChangeHealth((PlayerView4 *)inventory, GetApp()->game->level->values->meal_health_amount, 1);
                Player_AddEve((PlayerView5 *)inventory, GetApp()->game->level->values->meal_eve_amount);
                goto finish_pickup;
              }
              health_now = player->health;
              if (health_now >= GetApp()->game->level->values->max_health) {
                eve_now = player->eve;
                if (eve_now >= GetApp()->game->level->values->max_eve) {
                  goto already_full;
                }
              }
              goto use_station;
            case 25:
              health_at_super_hypo = player->health;
              helpers2 = GET_HELPER();
              if (helpers->GetAppInstance()->game->level->has_health_upgrade != 0) {
                if (health_at_super_hypo >= helpers2->GetAppInstance()->game->level->values->max_health_upgraded) {
                large_full:;
                  app6 = GetApp();
                  goto show_full_tip;
                }
              use_large_hypo:;
                TutorialBox_Show(GetApp()->game->level->tutorial, 60, 7);
                Loot_Collect((Loot *)message->sender, 1);
                heal_amount = GetApp()->game->level->values->large_hypo_amount;
                Player_ChangeHealth((PlayerView4 *)inventory, heal_amount, 1);
              } else {
                if (health_at_super_hypo >= helpers2->GetAppInstance()->game->level->values->max_health) {
                  goto large_full;
                }
                goto use_large_hypo;
              }
              break;
            case 24:
              health_at_large_hypo = player->health;
              helpers3 = GET_HELPER();
              if (helpers->GetAppInstance()->game->level->has_health_upgrade != 0) {
                if (health_at_large_hypo >= helpers3->GetAppInstance()->game->level->values->max_health_upgraded) {
                medium_full:;
                  app6 = GetApp();
                  goto show_full_tip;
                }
              use_medium_hypo:;
                TutorialBox_Show(GetApp()->game->level->tutorial, 60, 10);
                Loot_Collect((Loot *)message->sender, 1);
                heal_amount = GetApp()->game->level->values->medium_hypo_amount;
                Player_ChangeHealth((PlayerView4 *)inventory, heal_amount, 1);
              } else {
                if (health_at_large_hypo >= helpers3->GetAppInstance()->game->level->values->max_health) {
                  goto medium_full;
                }
                goto use_medium_hypo;
              }
              break;
            case 19:
              health_at_small_hypo = player->health;
              helpers4 = GET_HELPER();
              if (helpers->GetAppInstance()->game->level->has_health_upgrade != 0) {
                if (health_at_small_hypo >= helpers4->GetAppInstance()->game->level->values->max_health_upgraded) {
                small_full:;
                  app6 = GetApp();
                  goto show_full_tip;
                }
              use_small_hypo:;
                TutorialBox_Show(GetApp()->game->level->tutorial, 60, 9);
                Loot_Collect((Loot *)message->sender, 1);
                heal_amount = GetApp()->game->level->values->small_hypo_amount;
                Player_ChangeHealth((PlayerView4 *)inventory, heal_amount, 1);
              } else {
                if (health_at_small_hypo >= helpers4->GetAppInstance()->game->level->values->max_health) {
                  goto small_full;
                }
                goto use_small_hypo;
              }
              break;
            case 29:
              if (player->pistol->is_owned == 0) {
                if (player->held_object != NULL) {
                  SendEntityEvent(helpers->GetAppInstance()->game->dispatcher, (Entity *)player, player->held_object, 0,
                                  22, NULL);
                }
                Loot_Collect((Loot *)message->sender, 1);
                player->pistol->is_owned = 1;
                player->active_hand = 1;
                player->switch_press_count = 0;
                player->weapon_index = 1;
                player->pending_index = 1;
                StateMachine_RequestState(player->hands, 7, 0);
                player->pistol_ammo =
                    GetApp()->game->level->values->pistol_ammo_pickup + *(unsigned short *)&player->pistol_ammo;
                if (GetApp()->game->level->values->pistol_ammo_max < player->pistol->clip + player->pistol_ammo) {
                  player->pistol_ammo =
                      GetApp()->game->level->values->pistol_ammo_max - *(unsigned short *)&player->pistol->clip;
                }
                Player_UpdateWeapons(GetApp()->game->level->player);
                VCALL(player->pistol, WEAPON_RELOAD)(player->pistol);
              } else {
                player->pistol_ammo = helpers->GetAppInstance()->game->level->values->pistol_ammo_pickup +
                                      *(unsigned short *)&player->pistol_ammo;
                if (GetApp()->game->level->values->pistol_ammo_max < player->pistol->clip + player->pistol_ammo) {
                  player->pistol_ammo =
                      GetApp()->game->level->values->pistol_ammo_max - *(unsigned short *)&player->pistol->clip;
                }
                Player_UpdateWeapons(GetApp()->game->level->player);
                app4 = GetApp();
              refill_pistol:;
                ammo_amount = app4->game->level->values->pistol_ammo_pickup;
              set_amount:;
                message->sender->amount = ammo_amount;
                goto finish_pickup;
              }
              break;
            case 31:
              if (item->amount > 0) {
                if (helpers->GetAppInstance()->game->level->values->pistol_ammo_max >
                    player->pistol->clip + player->pistol_ammo) {
                  player->pistol_ammo += *(unsigned short *)&message->sender->amount;
                  if (GetApp()->game->level->values->pistol_ammo_max < player->pistol->clip + player->pistol_ammo) {
                    player->pistol_ammo =
                        GetApp()->game->level->values->pistol_ammo_max - *(unsigned short *)&player->pistol->clip;
                  }
                  app = GetApp();
                refresh_hud:;
                  Player_UpdateWeapons(app->game->level->player);
                  goto finish_pickup;
                }
              } else {
                if (helpers->GetAppInstance()->game->level->values->pistol_ammo_max >
                    player->pistol->clip + player->pistol_ammo) {
                  player->pistol_ammo =
                      GetApp()->game->level->values->pistol_ammo_pickup + *(unsigned short *)&player->pistol_ammo;
                  if (GetApp()->game->level->values->pistol_ammo_max < player->pistol->clip + player->pistol_ammo) {
                    player->pistol_ammo =
                        GetApp()->game->level->values->pistol_ammo_max - *(unsigned short *)&player->pistol->clip;
                  }
                  Player_UpdateWeapons(GetApp()->game->level->player);
                  app4 = GetApp();
                  goto refill_pistol;
                }
                app3 = GetApp();
              show_no_room:;
                tutorial = app3->game->level->tutorial;
                tip = 20;
                goto show_tip;
              }
              break;
            case 33:
              if (item->amount > 0) {
                if (helpers->GetAppInstance()->game->level->values->pistol_piercing_ammo_max >
                    player->pistol->second_clip + player->pistol_piercing_ammo) {
                  player->pistol_piercing_ammo += *(unsigned short *)&message->sender->amount;
                  if (GetApp()->game->level->values->pistol_piercing_ammo_max <
                      player->pistol->second_clip + player->pistol_piercing_ammo) {
                    player->pistol_piercing_ammo = GetApp()->game->level->values->pistol_piercing_ammo_max -
                                                   *(unsigned short *)&player->pistol->second_clip;
                  }
                  app = GetApp();
                  goto refresh_hud;
                }
              } else {
                if (helpers->GetAppInstance()->game->level->values->pistol_piercing_ammo_max >
                    player->pistol->second_clip + player->pistol_piercing_ammo) {
                  player->pistol_piercing_ammo = GetApp()->game->level->values->pistol_ammo_pickup +
                                                 *(unsigned short *)&player->pistol_piercing_ammo;
                  if (GetApp()->game->level->values->pistol_piercing_ammo_max <
                      player->pistol->second_clip + player->pistol_piercing_ammo) {
                    player->pistol_piercing_ammo = GetApp()->game->level->values->pistol_piercing_ammo_max -
                                                   *(unsigned short *)&player->pistol->clip;
                  }
                  Player_UpdateWeapons(GetApp()->game->level->player);
                  app4 = GetApp();
                  goto refill_pistol;
                }
                app3 = GetApp();
                goto show_no_room;
              }
              break;
            case 32:
              if (item->amount > 0) {
                if (helpers->GetAppInstance()->game->level->values->pistol_special_ammo_max >
                    player->pistol->third_clip + player->pistol_special_ammo) {
                  player->pistol_special_ammo += *(unsigned short *)&message->sender->amount;
                  if (GetApp()->game->level->values->pistol_special_ammo_max <
                      player->pistol->third_clip + player->pistol_special_ammo) {
                    player->pistol_special_ammo = GetApp()->game->level->values->pistol_special_ammo_max -
                                                  *(unsigned short *)&player->pistol->third_clip;
                  }
                  app = GetApp();
                  goto refresh_hud;
                }
              } else {
                if (helpers->GetAppInstance()->game->level->values->pistol_special_ammo_max >
                    player->pistol->third_clip + player->pistol_special_ammo) {
                  player->pistol_special_ammo = GetApp()->game->level->values->pistol_ammo_pickup +
                                                *(unsigned short *)&player->pistol_special_ammo;
                  if (GetApp()->game->level->values->pistol_special_ammo_max <
                      player->pistol->third_clip + player->pistol_special_ammo) {
                    player->pistol_special_ammo = GetApp()->game->level->values->pistol_special_ammo_max -
                                                  *(unsigned short *)&player->pistol->third_clip;
                  }
                  Player_UpdateWeapons(GetApp()->game->level->player);
                  app4 = GetApp();
                  goto refill_pistol;
                }
                app3 = GetApp();
                goto show_no_room;
              }
              break;
            case 27:
              if (player->machine_gun->is_owned == 0) {
                if (player->held_object != NULL) {
                  SendEntityEvent(helpers->GetAppInstance()->game->dispatcher, (Entity *)player, player->held_object, 0,
                                  22, NULL);
                }
                Loot_Collect((Loot *)message->sender, 1);
                player->machine_gun->is_owned = 1;
                player->active_hand = 1;
                player->switch_press_count = 0;
                player->weapon_index = 2;
                player->pending_index = 2;
                StateMachine_RequestState(player->hands, 7, 0);
                player->machine_gun_ammo = GetApp()->game->level->values->machine_gun_ammo_pickup +
                                           *(unsigned short *)&player->machine_gun_ammo;
                if (GetApp()->game->level->values->machine_gun_ammo_max <
                    player->machine_gun->clip + player->machine_gun_ammo) {
                  player->machine_gun_ammo = GetApp()->game->level->values->machine_gun_ammo_max -
                                             *(unsigned short *)&player->machine_gun->clip;
                }
                Player_UpdateWeapons(GetApp()->game->level->player);
                VCALL(player->machine_gun, WEAPON_RELOAD)(player->machine_gun);
              } else {
                player->machine_gun_ammo = helpers->GetAppInstance()->game->level->values->machine_gun_ammo_pickup +
                                           *(unsigned short *)&player->machine_gun_ammo;
                if (GetApp()->game->level->values->machine_gun_ammo_max <
                    player->machine_gun->clip + player->machine_gun_ammo) {
                  player->machine_gun_ammo = GetApp()->game->level->values->machine_gun_ammo_max -
                                             *(unsigned short *)&player->machine_gun->clip;
                }
                Player_UpdateWeapons(GetApp()->game->level->player);
                app5 = GetApp();
              refill_machine_gun:;
                ammo_amount = app5->game->level->values->machine_gun_ammo_pickup;
                goto set_amount;
              }
              break;
            case 30:
              if (item->amount > 0) {
                if (helpers->GetAppInstance()->game->level->values->machine_gun_ammo_max >
                    player->machine_gun->clip + player->machine_gun_ammo) {
                  player->machine_gun_ammo += *(unsigned short *)&message->sender->amount;
                  if (GetApp()->game->level->values->machine_gun_ammo_max <
                      player->machine_gun->clip + player->machine_gun_ammo) {
                    player->machine_gun_ammo = GetApp()->game->level->values->machine_gun_ammo_max -
                                               *(unsigned short *)&player->machine_gun->clip;
                  }
                  app = GetApp();
                  goto refresh_hud;
                }
              } else {
                if (helpers->GetAppInstance()->game->level->values->machine_gun_ammo_max >
                    player->machine_gun->clip + player->machine_gun_ammo) {
                  player->machine_gun_ammo = GetApp()->game->level->values->machine_gun_ammo_pickup +
                                             *(unsigned short *)&player->machine_gun_ammo;
                  if (GetApp()->game->level->values->machine_gun_ammo_max <
                      player->machine_gun->clip + player->machine_gun_ammo) {
                    player->machine_gun_ammo = GetApp()->game->level->values->machine_gun_ammo_max -
                                               *(unsigned short *)&player->machine_gun->clip;
                  }
                  Player_UpdateWeapons(GetApp()->game->level->player);
                  app5 = GetApp();
                  goto refill_machine_gun;
                }
                app3 = GetApp();
                goto show_no_room;
              }
              break;
            case 26:
              if (player->shotgun->is_owned == 0) {
                if (player->held_object != NULL) {
                  SendEntityEvent(helpers->GetAppInstance()->game->dispatcher, (Entity *)player, player->held_object, 0,
                                  22, NULL);
                }
                Loot_Collect((Loot *)message->sender, 1);
                player->shotgun->is_owned = 1;
                player->active_hand = 1;
                player->switch_press_count = 0;
                player->weapon_index = 3;
                player->pending_index = 3;
                StateMachine_RequestState(player->hands, 7, 0);
                player->shotgun_ammo =
                    GetApp()->game->level->values->shotgun_ammo_pickup + *(unsigned short *)&player->shotgun_ammo;
                if (GetApp()->game->level->values->shotgun_ammo_max < player->shotgun->clip + player->shotgun_ammo) {
                  player->shotgun_ammo =
                      GetApp()->game->level->values->shotgun_ammo_max - *(unsigned short *)&player->shotgun->clip;
                }
                Player_UpdateWeapons(GetApp()->game->level->player);
                VCALL(player->shotgun, WEAPON_RELOAD)(player->shotgun);
              } else {
                player->shotgun_ammo = helpers->GetAppInstance()->game->level->values->shotgun_ammo_pickup +
                                       *(unsigned short *)&player->shotgun_ammo;
                if (GetApp()->game->level->values->shotgun_ammo_max < player->shotgun->clip + player->shotgun_ammo) {
                  player->shotgun_ammo =
                      GetApp()->game->level->values->shotgun_ammo_max - *(unsigned short *)&player->shotgun->clip;
                }
                Player_UpdateWeapons(GetApp()->game->level->player);
                app2 = GetApp();
              refill_shotgun:;
                ammo_amount = app2->game->level->values->shotgun_ammo_pickup;
                goto set_amount;
              }
              break;
            case 34:
              if (item->amount > 0) {
                if (helpers->GetAppInstance()->game->level->values->shotgun_ammo_max >
                    player->shotgun->clip + player->shotgun_ammo) {
                  player->shotgun_ammo += *(unsigned short *)&message->sender->amount;
                  if (GetApp()->game->level->values->shotgun_ammo_max < player->shotgun->clip + player->shotgun_ammo) {
                    player->shotgun_ammo =
                        GetApp()->game->level->values->shotgun_ammo_max - *(unsigned short *)&player->shotgun->clip;
                  }
                  app = GetApp();
                  goto refresh_hud;
                }
              } else {
                if (helpers->GetAppInstance()->game->level->values->shotgun_ammo_max >
                    player->shotgun->clip + player->shotgun_ammo) {
                  player->shotgun_ammo =
                      GetApp()->game->level->values->shotgun_ammo_pickup + *(unsigned short *)&player->shotgun_ammo;
                  if (GetApp()->game->level->values->shotgun_ammo_max < player->shotgun->clip + player->shotgun_ammo) {
                    player->shotgun_ammo =
                        GetApp()->game->level->values->shotgun_ammo_max - *(unsigned short *)&player->shotgun->clip;
                  }
                  Player_UpdateWeapons(GetApp()->game->level->player);
                  app2 = GetApp();
                  goto refill_shotgun;
                }
                app3 = GetApp();
                goto show_no_room;
              }
              break;
            case 35:
              if (item->amount > 0) {
                if (helpers->GetAppInstance()->game->level->values->shotgun_second_ammo_max >
                    player->shotgun->second_clip + player->shotgun_second_ammo) {
                  player->shotgun_second_ammo += *(unsigned short *)&message->sender->amount;
                  if (GetApp()->game->level->values->shotgun_second_ammo_max <
                      player->shotgun->second_clip + player->shotgun_second_ammo) {
                    player->shotgun_second_ammo = GetApp()->game->level->values->shotgun_second_ammo_max -
                                                  *(unsigned short *)&player->shotgun->second_clip;
                  }
                  app = GetApp();
                  goto refresh_hud;
                }
              } else {
                if (helpers->GetAppInstance()->game->level->values->shotgun_second_ammo_max >
                    player->shotgun->second_clip + player->shotgun_second_ammo) {
                  player->shotgun_second_ammo = GetApp()->game->level->values->shotgun_ammo_pickup +
                                                *(unsigned short *)&player->shotgun_second_ammo;
                  if (GetApp()->game->level->values->shotgun_second_ammo_max <
                      player->shotgun->second_clip + player->shotgun_second_ammo) {
                    player->shotgun_second_ammo = GetApp()->game->level->values->shotgun_second_ammo_max -
                                                  *(unsigned short *)&player->shotgun->second_clip;
                  }
                  Player_UpdateWeapons(GetApp()->game->level->player);
                  app2 = GetApp();
                  goto refill_shotgun;
                }
                app3 = GetApp();
                goto show_no_room;
              }
              break;
            case 36:
              if (item->amount > 0) {
                if (helpers->GetAppInstance()->game->level->values->shotgun_third_ammo_max >
                    player->shotgun->third_clip + player->shotgun_third_ammo) {
                  player->shotgun_third_ammo += *(unsigned short *)&message->sender->amount;
                  if (GetApp()->game->level->values->shotgun_third_ammo_max <
                      player->shotgun->third_clip + player->shotgun_third_ammo) {
                    player->shotgun_third_ammo = GetApp()->game->level->values->shotgun_third_ammo_max -
                                                 *(unsigned short *)&player->shotgun->third_clip;
                  }
                  app = GetApp();
                  goto refresh_hud;
                }
              } else {
                if (helpers->GetAppInstance()->game->level->values->shotgun_third_ammo_max >
                    player->shotgun->third_clip + player->shotgun_third_ammo) {
                  player->shotgun_third_ammo = GetApp()->game->level->values->shotgun_ammo_pickup +
                                               *(unsigned short *)&player->shotgun_third_ammo;
                  if (GetApp()->game->level->values->shotgun_third_ammo_max <
                      player->shotgun->third_clip + player->shotgun_third_ammo) {
                    player->shotgun_third_ammo = GetApp()->game->level->values->shotgun_third_ammo_max -
                                                 *(unsigned short *)&player->shotgun->third_clip;
                  }
                  Player_UpdateWeapons(GetApp()->game->level->player);
                  app2 = GetApp();
                  goto refill_shotgun;
                }
                app3 = GetApp();
                goto show_no_room;
              }
              break;
            case 28:
              if (player->grenade_launcher->is_owned == 0) {
                if (player->held_object != NULL) {
                  SendEntityEvent(helpers->GetAppInstance()->game->dispatcher, (Entity *)player, player->held_object, 0,
                                  22, NULL);
                }
                Loot_Collect((Loot *)message->sender, 1);
                player->grenade_launcher->is_owned = 1;
                player->active_hand = 1;
                player->switch_press_count = 0;
                player->weapon_index = 4;
                player->pending_index = 4;
                StateMachine_RequestState(player->hands, 7, 0);
                player->grenade_ammo =
                    GetApp()->game->level->values->grenade_ammo_pickup + *(unsigned short *)&player->grenade_ammo;
                if (GetApp()->game->level->values->grenade_ammo_max <
                    player->grenade_launcher->loaded_ammo + player->grenade_ammo) {
                  player->grenade_ammo = GetApp()->game->level->values->grenade_ammo_max;
                }
                Player_UpdateWeapons(GetApp()->game->level->player);
                VCALL(player->grenade_launcher, WEAPON_RELOAD)(player->grenade_launcher);
              } else {
                player->grenade_ammo = helpers->GetAppInstance()->game->level->values->grenade_ammo_pickup +
                                       *(unsigned short *)&player->grenade_ammo;
                if (GetApp()->game->level->values->grenade_ammo_max <
                    player->grenade_launcher->loaded_ammo + player->grenade_ammo) {
                  player->grenade_ammo = GetApp()->game->level->values->grenade_ammo_max;
                }
                Player_UpdateWeapons(GetApp()->game->level->player);
                ammo_amount = GetApp()->game->level->values->grenade_ammo_pickup;
                goto set_amount;
              }
              break;
            case 37:
              player->bonus_item_count = *(unsigned short *)&player->bonus_item_count + 1;
              Loot_Collect((Loot *)message->sender, 1);
              if (GetApp()->game->level->is_bonus_tip_shown == 0) {
                TutorialBox_Show(GetApp()->game->level->tutorial, 60, 21);
                GetApp()->game->level->is_bonus_tip_shown = 1;
              }
            case 2:
            case 4:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 20:
            case 21:
            case 22:
            case 23:
              break;
            }
          case 11:
            break;
          }
        }
      } else if (message_id != 34) {
        if (message_id <= 34) {
          switch (message_id) {
          case 32:
            helpers->GetAppInstance()->game->level->event_sender = message->sender;
            player->switch_press_count = 0;
            current_level = GetApp()->game->level;
            GetApp();
            Level_StartCutscene((LevelView6 *)current_level, 1);
            break;
          case 31:
            player->wrench->unknown_5b = 1;
            player->active_hand = 1;
            player->switch_press_count = 0;
            player->weapon_index = 0;
            Player_PlaceHandModel((PlayerView16 *)player, 1);
            StateMachine_RequestState(player->hands, 7, 0);
            TutorialBox_Clear(GetApp()->game->level->tutorial);
            tip_number = GetApp()->game->level->tutorial->text_page + 2;
            TutorialBox_Show(GetApp()->game->level->tutorial, 60, tip_number);
            Player_StartVoiceLine((PlayerView9 *)player, 51, 0);
            STRCPY(GetApp()->game->level->message_text, empty_text3);
            break;
          }
        } else {
          switch (message_id) {
          case 39:
            player->control_mode = 0;
          default:
            break;
          case 36:
            player->attacker = message->sender;
            Player_UpdateHitAngle(player, (EventSender *)message_id, extra);
            break;
          }
        }
      } else {
        state_level = helpers->GetAppInstance()->game->level;
        next_state = 2;
        Level_ChangeState(state_level, next_state, 10);
      }
    } else {
      if (player->invulnerable_timer > 1) {
        return 0;
      }
      player->attacker = message->sender;
      Player_UpdateHitAngle(player, (EventSender *)message_id, extra);
      if (message->data != NULL) {
        Player_ChangeHealth((PlayerView4 *)inventory, (short)-message->data->unknown_0, 0);
        player->hurt_timer = 10;
        app9 = GetApp();
        VCALL(app9->game->sound, SOUND_PLAY)(app9->game->sound, 54);
      }
      attacker_type = player->attacker->sender_type;
      if (attacker_type == 2 && player->has_shock_tonic != 0) {
        if (player->attacker->unknown_270 == 1) {
          damage = GetApp()->game->level->values->shock_tonic_damage;
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)player, (Entity *)player->attacker, 0, 17,
                          (char *)&damage);
          hit_count = *(signed char *)&player->shock_hit_count;
          player->shock_hit_count = (signed char)(hit_count + 1);
          if (((hit_count + 1) & 3) == 0) {
            SendEntityEvent(GetApp()->game->dispatcher, (Entity *)player, (Entity *)player->attacker, 0, 18, NULL);
            app10 = GetApp();
            Effects_Add(app10->game->level->effects, 20, &point, 10, (OwnerObject *)player);
          }
        }
      } else if (attacker_type == 14 && player->has_shock_tonic != 0) {
        damage = GetApp()->game->level->values->shock_tonic_damage;
        SendEntityEvent(GetApp()->game->dispatcher, (Entity *)player, (Entity *)player->attacker, 0, 17,
                        (char *)&damage);
        turret_hit_count = *(signed char *)&player->shock_hit_count;
        player->shock_hit_count = (signed char)(turret_hit_count + 1);
        if (((turret_hit_count + 1) & 3) == 0) {
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)player, (Entity *)player->attacker, 0, 18, NULL);
          app10 = GetApp();
          Effects_Add(app10->game->level->effects, 20, &point, 10, (OwnerObject *)player);
        }
      }
      if (player->health <= 20) {
        medkits = player->medkit_count;
        if (medkits <= 0) {
          app11 = GetApp();
        warn_low_health:;
          tutorial = app11->game->level->tutorial;
          tip = 6;
          goto show_long_tip;
        }
      }
    }
  } else {
    switch (message_id - 42) {
    default:
      break;
    case 7:
      reward_source = message->sender;
      AT(short, &point, 8) = reward_source->unknown_388;
      AT(short, &point, 10) = reward_source->unknown_389;
      helpers->GetAppInstance()->game->level->event_sender = message->sender;
      point.y = (int)Shop_TranslateItemCode(GetApp()->game->level->shop, point.z);
      helpers5 = GET_HELPER();
      if (GetApp()->game->level->reward_dialog == NULL) {
        helpers5->GetAppInstance()->game->unknown_22c = 1;
        dialog = RewardDialog_Create(NULL, AT(short, &point, 4), AT(short, &point, 6));
        app13 = GetApp();
      } else {
        if (helpers5->GetAppInstance()->game->level->reward_dialog != NULL) {
          app14 = GetApp();
          if (app14->game->level->reward_dialog != NULL) {
            RewardDialog_Destroy(app14->game->level->reward_dialog, 1);
          }
          GetApp()->game->level->reward_dialog = NULL;
        }
        GetApp()->game->unknown_22c = 1;
        dialog = RewardDialog_Create(NULL, AT(short, &point, 4), AT(short, &point, 6));
        app13 = GetApp();
      }
      app13->game->level->reward_dialog = dialog;
      Level_ChangeState(GetApp()->game->level, 8, 10);
      if (AT(unsigned short, &point, 8) != 1) {
        break;
      }
      if (AT(short, &point, 10) == 1) {
        player->switch_press_count = 0;
      } else {
        switch (AT(short, &point, 10)) {
        case 3:
          if (AT(unsigned char, player->telekinesis, 86) != 0) {
            Player_SelectPlasmid((Arms *)player, 1, 2);
          }
          first_trigger = (FirstTrigger *)Game_FindEntityByName(GetApp()->game, "zTRIGGER_10");
          second_trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_20");
          if (second_trigger != NULL && first_trigger->unknown_74 == 0) {
            SendEntityEvent(GetApp()->game->dispatcher, (Entity *)player, second_trigger, 0, 38, NULL);
          }
          if (first_trigger->unknown_74 == 1) {
            first_trigger->unknown_74 = 0;
          }
          break;
        case 2:
          if (AT(unsigned char, player->incinerate, 86) == 0) {
            break;
          }
          Player_SelectPlasmid((Arms *)player, 1, 1);
          break;
        }
      }
      player->tip_delay = 310;
      break;
    case 3:
      app15 = helpers->GetAppInstance();
      VCALL(app15->game->sound, SOUND_PLAY)(app15->game->sound, 49);
      if (player->held_object != NULL) {
        SendEntityEvent(GetApp()->game->dispatcher, (Entity *)player, player->held_object, 0, 22, NULL);
        StateMachine_ChangeStateById(player->hands, 1);
      }
      hands = player->hands;
      hands_state_id = 5;
      StateMachine_ChangeStateById(hands, hands_state_id);
      break;
    case 18:
      player->unknown_1ec = *(short *)&*message->data;
      if (*(unsigned short *)&player->unknown_1ec != 5) {
        player->is_controls_locked = 1;
      }
      if (player->held_object == NULL) {
        return 0;
      }
      SendEntityEvent(GetApp()->game->dispatcher, (Entity *)player, player->held_object, 0, 22, NULL);
      player->held_object = NULL;
      hands = player->hands;
      hands_state_id = 1;
      StateMachine_ChangeStateById(hands, hands_state_id);
      break;
    case 19:
      player->is_controls_locked = 0;
      break;
    case 0:
      if (player->held_object != NULL) {
        SendEntityEvent(helpers->GetAppInstance()->game->dispatcher, (Entity *)player, player->held_object, 0, 22,
                        NULL);
      }
      player->weapon_cycle_step = 0;
      weapon_slot = 1;
      do {
        if (AT(unsigned char, *(int *)((int)player + weapon_slot * 4 + 504), 91) != 0) {
          owned_count = player->owned_weapon_count;
          player->owned_weapon_count = owned_count + 1;
        }
        weapon_slot = (short)(weapon_slot + 1);
      } while (weapon_slot < 5);
      player->is_input_locked = 1;
      break;
    case 15:
      if (player->held_object != NULL) {
        SendEntityEvent(helpers->GetAppInstance()->game->dispatcher, (Entity *)player, player->held_object, 0, 22,
                        NULL);
      }
      player->is_unwinding_weapons = 1;
      step_count = *(signed char *)&player->weapon_cycle_step;
      for (i = 0; step_count > i; i = (short)(i + 1)) {
      }
      break;
    case 1:
      if (helpers->GetAppInstance()->game->level_number == 1) {
        Game_SetPauseOverride(GetApp()->game);
      }
      *(signed char *)&player->pending_hand = *(signed char *)&player->active_hand;
      player->active_hand = 0;
      break;
    case 2:
      if (helpers->GetAppInstance()->game->level_number == 1) {
        Game_ClearPauseOverride(GetApp()->game);
      }
      *(signed char *)&player->active_hand = *(signed char *)&player->pending_hand;
      StateMachine_RequestState(player->hands, 7, 0);
      break;
    case 20:
      player->control_mode = 2;
      break;
    case 9:
      if (message->sender->is_active == 0) {
        return 0;
      }
      player->loot_target = message->sender;
      next_state = 19;
      state_level = GetApp()->game->level;
      Level_ChangeState(state_level, next_state, 10);
      break;
    case 8:
      app12 = helpers->GetAppInstance();
      VCALL(app12->game->sound, SOUND_PLAY)(app12->game->sound, 54);
      Player_ChangeHealth((PlayerView4 *)inventory, -5, 0);
      player->is_stunned = 1;
      if (player->health > 20) {
        break;
      }
      medkits_left = player->medkit_count;
      if (medkits_left > 0) {
        break;
      }
      app11 = GetApp();
      goto warn_low_health;
    case 10:
      helpers->GetAppInstance()->game->level->loot_window->show_dollars = 1;
      break;
    case 11:
      helpers->GetAppInstance()->game->level->loot_window->show_adam = (AdamSprite *)1;
      break;
    case 13:
      if (AT(unsigned char, message->sender, 329) == 2) {
        player->attacker = NULL;
      }
    case 4:
    case 5:
    case 6:
    case 12:
    case 14:
    case 16:
    case 17:
      break;
    }
  }
handled:;
  return 0;
}

int Player_HandleWindowInput(PlayerView *player) {
  unsigned char level_state;
  App *app;
  App *app2;
  int next_weapon;
  Weapon *weapon;
  PlayerView *weapon_owner;
  int skipped_weapon;
  int first_weapon_slot;
  int is_weapon_owned;
  App *app3;
  App *app4;
  int previous_weapon;
  Weapon *earlier_weapon;
  int skipped_previous_weapon;
  int last_weapon_slot;
  int is_earlier_weapon_owned;
  App *app5;
  App *app6;
  int select_key;
  App *app7;
  App *app8;
  App *app9;
  int next_plasmid;
  Plasmid *plasmid;
  PlayerView *plasmid_owner;
  int skipped_plasmid;
  int first_plasmid_slot;
  int is_plasmid_owned;
  BasePointer *base_pointer;
  App *app10;
  App *app11;
  int previous_key;
  int previous_plasmid;
  int last_plasmid_slot;
  int right_key;
  InputApp *input_app;
  SecondInputApp *second_input_app;
  int skipped_previous_plasmid;
  App *app12;
  Camera *panel;
  MethodOffsets *methods;
  int method_offset;
  PlayerView *hack_player;
  PlayerView *container_player;
  PlayerView *loot_player;
  PlayerView *body_player;

  level_state = *(signed char *)&GetApp()->game->level->state;
  if (level_state == 14) {
    return 1;
  }
  if (level_state <= 14) {
    switch (level_state) {
    default:
      break;
    case 5:
      if (player->unknown_254 == NULL) {
        return 1;
      }
      if (player->unknown_254->unknown_4 == 6) {
        LootContainer_Update(&player->unknown_254->loot_container);
        hack_player = player;
        VCALL(hack_player, ENTITY_UPDATE)(hack_player, 0);
        if (player->unknown_54 == 0 && player->unknown_2c8->unknown_74 != 0) {
          return 1;
        }
        app12 = GetApp();
      } else {
        LootContainer_Update(&player->unknown_2c8->loot_container_2);
        container_player = player;
        VCALL(container_player, ENTITY_UPDATE)(container_player, 0);
        if (player->unknown_54 == 0 && player->unknown_2c8->unknown_74 != 0) {
          return 1;
        }
        app12 = GetApp();
      }
      Level_ChangeState(app12->game->level, 35, 0);
      break;
    case 3:
    case 4:
      VCALL(player->unknown_434, ENTITY_UPDATE)(player->unknown_434, 0);
      player->unknown_434->unknown_3c = 1;
      if (player->unknown_54 == 0 && player->unknown_434->unknown_74 != 0) {
        return 1;
      }
      app12 = GetApp();
      Level_ChangeState(app12->game->level, 35, 0);
      break;
    case 9:
      if (player->unknown_230 == 1) {
        app = GetApp();
        if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_LEFT) == 0) {
          select_key = KEY_5;
          app2 = GetApp();
          weapon_owner = player;
          if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_4) == 0) {
            goto next_step_2;
          }
        }
        next_weapon = player->next_weapon + 1;
        player->next_weapon = next_weapon;
        if (next_weapon > 4) {
          player->next_weapon = 0;
        }
        weapon = (Weapon *)*(int *)((int)player + player->next_weapon * 4 + 504);
        weapon_owner = player;
        first_weapon_slot = 0;
        select_key = KEY_5;
        if (weapon != NULL) {
          weapon_owner = player;
          if (weapon->is_owned != 0) {
            weapon_owner = player;
            is_weapon_owned = 1;
          } else {
            is_weapon_owned = 0;
          }
        } else {
          do {
          next_step:;
            skipped_weapon = weapon_owner->next_weapon + 1;
            weapon_owner->next_weapon = skipped_weapon;
            if (skipped_weapon <= 4) {
              continue;
            }
            weapon_owner->next_weapon = first_weapon_slot;
          } while (*(int *)((int)weapon_owner + weapon_owner->next_weapon * 4 + 504) == 0);
          if (AT(unsigned char, *(int *)((int)weapon_owner + weapon_owner->next_weapon * 4 + 504), 91) != 0) {
            is_weapon_owned = 1;
          } else {
            is_weapon_owned = 0;
          }
        }
        if (is_weapon_owned == 0) {
          goto next_step;
        }
        Game_QueueKeyRelease(GetApp()->game, KEY_LEFT);
        Game_QueueKeyRelease(GetApp()->game, KEY_4);
      next_step_2:;
        app3 = GetApp();
        if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_RIGHT) == 0) {
          app4 = GetApp();
          if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_6) == 0) {
            goto next_step_4;
          }
        }
        previous_weapon = player->next_weapon - 1;
        player->next_weapon = previous_weapon;
        if (previous_weapon < 0 || previous_weapon > 4) {
          player->next_weapon = 4;
        }
        earlier_weapon = (Weapon *)*(int *)((int)player + player->next_weapon * 4 + 504);
        last_weapon_slot = 4;
        if (earlier_weapon != NULL) {
          if (earlier_weapon->is_owned != 0) {
            is_earlier_weapon_owned = 1;
          } else {
            is_earlier_weapon_owned = 0;
          }
        } else {
          do {
          next_step_3:;
            skipped_previous_weapon = weapon_owner->next_weapon - 1;
            weapon_owner->next_weapon = skipped_previous_weapon;
            if (skipped_previous_weapon >= 0 && skipped_previous_weapon <= 4) {
              continue;
            }
            weapon_owner->next_weapon = last_weapon_slot;
          } while (*(int *)((int)weapon_owner + weapon_owner->next_weapon * 4 + 504) == 0);
          if (AT(unsigned char, *(int *)((int)weapon_owner + weapon_owner->next_weapon * 4 + 504), 91) != 0) {
            is_earlier_weapon_owned = 1;
          } else {
            is_earlier_weapon_owned = 0;
          }
        }
        if (is_earlier_weapon_owned == 0) {
          goto next_step_3;
        }
        Game_QueueKeyRelease(GetApp()->game, KEY_RIGHT);
        Game_QueueKeyRelease(GetApp()->game, KEY_6);
      next_step_4:;
        player->unknown_22d = AT(signed char, player, 540);
        app5 = GetApp();
        if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SELECT) == 0) {
          app6 = GetApp();
          if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_5) == 0) {
            goto done_2;
          }
        }
        if (TutorialBox_GetPageNumber(GetApp()->game->level->tutorial) == 3 ||
            TutorialBox_GetPageNumber(GetApp()->game->level->tutorial) == 4) {
          TutorialBox_Clear(GetApp()->game->level->tutorial);
        }
        StateMachine_ChangeStateById(player->player, 7);
        Level_ChangeState(GetApp()->game->level, 12, 50);
        app7 = GetApp();
        Game_QueueKeyRelease(app7->game, select_key);
      } else {
        if (player->unknown_230 != 2) {
          return 1;
        }
        app8 = GetApp();
        if (VCALL(app8->game->input, INPUT_IS_KEY_DOWN)(app8->game->input, KEY_LEFT) == 0) {
          base_pointer = (BasePointer *)0x60100000;
          previous_key = KEY_6;
          select_key = KEY_5;
          app9 = GetApp();
          plasmid_owner = player;
          if (VCALL(app9->game->input, INPUT_IS_KEY_DOWN)(app9->game->input, KEY_4) == 0) {
            goto next_step_6;
          }
        }
        next_plasmid = player->next_plasmid + 1;
        player->next_plasmid = next_plasmid;
        if (next_plasmid > 2) {
          player->next_plasmid = 0;
        }
        plasmid = (Plasmid *)*(int *)((int)player + player->next_plasmid * 4 + 524);
        plasmid_owner = player;
        first_plasmid_slot = 0;
        base_pointer = (BasePointer *)0x60100000;
        previous_key = KEY_6;
        select_key = KEY_5;
        if (plasmid != NULL) {
          plasmid_owner = player;
          if (plasmid->is_owned != 0) {
            plasmid_owner = player;
            is_plasmid_owned = 1;
          } else {
            is_plasmid_owned = 0;
          }
        } else {
          do {
          next_step_5:;
            skipped_plasmid = plasmid_owner->next_plasmid + 1;
            plasmid_owner->next_plasmid = skipped_plasmid;
            if (skipped_plasmid <= 2) {
              continue;
            }
            plasmid_owner->next_plasmid = first_plasmid_slot;
          } while (*(int *)((int)plasmid_owner + plasmid_owner->next_plasmid * 4 + 524) == 0);
          if (AT(unsigned char, *(int *)((int)plasmid_owner + plasmid_owner->next_plasmid * 4 + 524), 86) != 0) {
            is_plasmid_owned = 1;
          } else {
            is_plasmid_owned = 0;
          }
        }
        if (is_plasmid_owned == 0) {
          goto next_step_5;
        }
        Game_QueueKeyRelease(GetApp()->game, KEY_LEFT);
        Game_QueueKeyRelease(GetApp()->game, KEY_4);
      next_step_6:;
        app10 = GetApp();
        if (VCALL(app10->game->input, INPUT_IS_KEY_DOWN)(app10->game->input, KEY_RIGHT) == 0) {
          app11 = GetApp();
          if (VCALL(app11->game->input, INPUT_IS_KEY_DOWN)(app11->game->input, KEY_6) == 0) {
            goto next_step_7;
          }
        }
        previous_plasmid = player->next_plasmid - 1;
        player->next_plasmid = previous_plasmid;
        if (previous_plasmid < 0) {
          player->next_plasmid = 2;
        }
        last_plasmid_slot = 2;
        right_key = KEY_RIGHT;
        if (*(int *)((int)player + player->next_plasmid * 4 + 524) != 0) {
        done:;
        }
        do {
          if (AT(unsigned char, *(int *)((int)plasmid_owner + plasmid_owner->next_plasmid * 4 + 524), 86) != 0) {
            Game_QueueKeyRelease((Game *)AT(int, ((Function)AT(int, AT(int, base_pointer, -4), 192))(), 32), right_key);
            Game_QueueKeyRelease((Game *)AT(int, ((Function)AT(int, AT(int, base_pointer, -4), 192))(), 32),
                                 previous_key);
          next_step_7:;
            plasmid_owner->unknown_22d = AT(signed char, plasmid_owner, 544);
            input_app = (InputApp *)((Function)AT(int, AT(int, base_pointer, -4), 192))();
            if (VCALL(input_app->unknown_20->unknown_1c8, 4)(input_app->unknown_20->unknown_1c8, KEY_SELECT) == 0) {
              second_input_app = (SecondInputApp *)((Function)AT(int, AT(int, base_pointer, -4), 192))();
              if (VCALL(second_input_app->unknown_20->unknown_1c8, 4)(second_input_app->unknown_20->unknown_1c8,
                                                                      select_key) == 0) {
                return 1;
              }
            }
            StateMachine_ChangeStateById(plasmid_owner->player, 7);
            Level_ChangeState(
                (LevelView *)AT(int, AT(int, ((Function)AT(int, AT(int, base_pointer, -4), 192))(), 32), 492), 12, 50);
            app7 = (App *)((Function)AT(int, AT(int, base_pointer, -4), 192))();
            Game_QueueKeyRelease(app7->game, select_key);
            return 1;
          }
          skipped_previous_plasmid = plasmid_owner->next_plasmid - 1;
          plasmid_owner->next_plasmid = skipped_previous_plasmid;
          if (skipped_previous_plasmid >= 0) {
            continue;
          }
          plasmid_owner->next_plasmid = last_plasmid_slot;
        } while (*(int *)((int)plasmid_owner + plasmid_owner->next_plasmid * 4 + 524) == 0);
        goto done;
      }
    case 0:
    case 1:
    case 2:
    case 6:
    case 7:
    case 8:
      break;
    }
  } else {
    switch (level_state) {
    case 35:
      if (AT(unsigned char, player->player->name, 184) != 8) {
        StateMachine_ChangeStateById(player->player, 1);
      }
      break;
    case 20:
      LootContainer_Update(&player->unknown_2c8->loot_container);
      loot_player = player;
      VCALL(loot_player, ENTITY_UPDATE)(loot_player, 0);
      if (player->unknown_54 == 0 && player->unknown_2c8->unknown_74 != 0) {
        return 1;
      }
      app12 = GetApp();
      Level_ChangeState(app12->game->level, 35, 0);
      break;
    case 19:
      LootContainer_Update(&player->unknown_2c8->loot_container);
      body_player = player;
      VCALL(body_player, ENTITY_UPDATE)(body_player, 0);
      if (player->unknown_54 == 0 && player->unknown_2c8->unknown_74 != 0) {
        return 1;
      }
      app12 = GetApp();
      Level_ChangeState(app12->game->level, 35, 0);
      break;
    case 18:
      if (GetApp()->game->level->previous_state != 14) {
        break;
      }
      panel = player->camera;
      methods = panel->methods;
      method_offset = (int)methods->method_offset;
      ((Function)(method_offset + (int)methods))(panel, 0);
      break;
    }
  }
done_2:;
  return 1;
}

int Player_IsFacingTarget(PlayerView3 *player, Target2 *target) {
  Vec3 player_position;
  Vec3 target_position;
  Vec3 forward;
  Vec3 to_target;
  Vec3 point;
  Vec3 player_point;
  Vec3 target_point;
  CollisionWorld *collision;
  App *app;
  int facing_dot;
  int distance;
  Target2 *seen;
  PlayerView3 *looker;
  Target2 *looked_at;

  Vec3_Copy(&player_position, player->offset);
  seen = target;
  VCALL(seen, ENTITY_GET_POSITION)(&point, seen);
  Vec3_Copy(&target_position, &point);
  Vec3_Subtract(&point, &target_position, &player_position);
  Vec3_Copy(&to_target, &point);
  Vec3_Normalize(&to_target);
  if (target->unknown_4 != 25) {
    collision = GetApp()->game->level->collision;
    app = GetApp();
    Vec3_Add(&point, &app->game->level->camera->position, &app->game->level->camera->eye_offset);
    if (1 != CollisionMap_HasLineOfSight((CollisionMap *)collision->tree, &point, (Target3 *)target)) {
      return 0;
    }
  }
  Entity_GetFacing(&point, (Entity *)player);
  Vec3_Copy(&forward, &point);
  facing_dot = (int)Vec3_Dot(&forward, &to_target);
  distance = (int)CollisionMap_GetDistance((CollisionMap *)GetApp()->game->level->collision->tree, player->offset,
                                           &target_position);
  if (facing_dot > 0 && distance < 0x1e0000) {
    looker = player;
    VCALL(looker, ENTITY_GET_POSITION)(&player_point, looker);
    looked_at = target;
    VCALL(looked_at, ENTITY_GET_POSITION)(&target_point, looked_at);
    Vec3_Subtract(&point, &player_point, &target_point);
    Entity_GetFacing(&player_point, (Entity *)player);
    point.y = 0;
    player_point.y = 0;
    Vec3_Normalize(&point);
    Vec3_Normalize(&player_point);
    if ((unsigned int)(((int)ArcCos((int)Vec3_Dot(&point, &player_point)) >> 16) - 161) < 39) {
      return 1;
    }
  }
  return 0;
}

int Player_LeaveReloadState(Player *player) {
  Weapon *weapon;
  MethodOffsets *methods;
  int method_offset;

  if (player->weapon_index != 0) {
    weapon = (Weapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
    methods = (MethodOffsets *)weapon->methods;
    method_offset = methods->method_offset_2;
    ((Function)(method_offset + (int)methods))(weapon);
  }
  return 0;
}

void Player_LoadHandAnimations(Player *player) {
  char anim_hand_slug[200];
  char anim_tennenbaum_cut_scene_hand[100];
  char anim_wrench_exit[100];
  char anim_wrench_enter[100];
  char anim_telekinesis_exit[100];
  char anim_telekinesis_enter[100];
  char anim_shotgun_exit[100];
  char anim_shotgun_enter[100];
  char anim_revolver_exit[100];
  char anim_revolver_enter[100];
  char anim_machinegun_exit[100];
  char anim_machinegun_enter[100];
  char anim_grenadelauncher_exit[100];
  char anim_grenadelauncher_enter[100];
  char anim_electrobolt_exit[100];
  char anim_electrobolt_enter[100];
  char anim_wrench_walk[100];
  char anim_wrench_swing_attack_2[100];
  char anim_wrench_swing_attack_1[100];
  char anim_wrench_alert[100];
  char anim_telekinesis_shoot[100];
  char anim_telekinesis_grab_walk[100];
  char anim_telekinesis_walk[100];
  char anim_telekinesis_grab_idle[100];
  char anim_telekinesis_alert_to_grab[100];
  char anim_telekinesis_idle[100];
  char anim_shotgun_walk[100];
  char anim_shotgun_reload[100];
  char anim_shotgun_shoot[100];
  char anim_shotgun_alert[100];
  char anim_revolver_walk[100];
  char anim_revolver_shoot[100];
  char anim_revolver_reload[100];
  char anim_revolver_alert[100];
  char anim_grenadelauncher_reload[100];
  char anim_grenadelauncher_walk[100];
  char anim_grenadelauncher_shoot[100];
  char anim_grenadelauncher_alert[100];
  char anim_machinegun_reload[100];
  char anim_machinegun_walk[100];
  char anim_machinegun_shoot[100];
  char anim_machinegun_alert[100];
  char anim_littlesister_rescue[100];
  char anim_littlesister_harvest[100];
  char anim_incinerate_exit[100];
  char anim_incinerate_walk[100];
  char anim_incinerate_enter[100];
  char anim_incinerate_shoot[100];
  char anim_incinerate_idle[100];
  char anim_electrobolt_walk_2[100];
  char anim_electrobolt_attack[100];
  char anim_electrobolt_walk[100];
  char anim_electrobolt_alert[100];
  unsigned int slot;
  BrewHelpers *helpers;
  Function copy_text;
  unsigned int index;
  char *file_name;

  slot = 0;
  do {
    STRCPY((int)anim_electrobolt_alert + 25 * slot * 4, empty_text3);
    slot = (slot + 1) & 255;
  } while (slot < 54);
  STRCPY(anim_electrobolt_alert, "hand_electrobolt_alert.a3d");
  STRCPY(anim_electrobolt_walk, "hand_electrobolt_walk.a3d");
  STRCPY(anim_electrobolt_attack, "hand_electrobolt_attack.a3d");
  STRCPY(anim_electrobolt_walk_2, "hand_electrobolt_walk.a3d");
  STRCPY(anim_wrench_alert, "hand_wrench_alert.a3d");
  STRCPY(anim_wrench_swing_attack_1, "hand_wrench_swing_attack_1.a3d");
  STRCPY(anim_wrench_swing_attack_2, "hand_wrench_swing_attack_2.a3d");
  STRCPY(anim_wrench_walk, "hand_wrench_walk.a3d");
  STRCPY(anim_electrobolt_enter, "hand_electrobolt_enter.a3d");
  STRCPY(anim_electrobolt_exit, "hand_electrobolt_exit.a3d");
  STRCPY(anim_wrench_enter, "hand_wrench_enter.a3d");
  STRCPY(anim_wrench_exit, "hand_wrench_exit.a3d");
  STRCPY(anim_revolver_alert, "hand_revolver_alert.a3d");
  STRCPY(anim_revolver_reload, "hand_revolver_reload.a3d");
  STRCPY(anim_revolver_shoot, "hand_revolver_shoot.a3d");
  STRCPY(anim_revolver_walk, "hand_revolver_walk.a3d");
  STRCPY(anim_revolver_enter, "hand_revolver_enter.a3d");
  STRCPY(anim_revolver_exit, "hand_revolver_exit.a3d");
  if (GetApp()->game->level_number != 0 && GetApp()->game->level_number != 1) {
    STRCPY(anim_incinerate_idle, "hand_incinerate_idle.a3d");
    STRCPY(anim_incinerate_shoot, "hand_incinerate_shoot.a3d");
    STRCPY(anim_incinerate_enter, "hand_incinerate_enter.a3d");
    STRCPY(anim_incinerate_walk, "hand_incinerate_walk.a3d");
    STRCPY(anim_incinerate_exit, "hand_incinerate_exit.a3d");
    STRCPY(anim_littlesister_harvest, "hand_littlesister_harvest.a3d");
    STRCPY(anim_littlesister_rescue, "hand_littlesister_rescue.a3d");
    STRCPY(anim_shotgun_alert, "hand_shotgun_alert.a3d");
    STRCPY(anim_shotgun_shoot, "hand_shotgun_shoot.a3d");
    STRCPY(anim_shotgun_reload, "hand_shotgun_reload.a3d");
    STRCPY(anim_shotgun_walk, "hand_shotgun_walk.a3d");
    STRCPY(anim_machinegun_alert, "hand_machinegun_alert.a3d");
    STRCPY(anim_machinegun_shoot, "hand_machinegun_shoot.a3d");
    STRCPY(anim_machinegun_walk, "hand_machinegun_walk.a3d");
    STRCPY(anim_machinegun_reload, "hand_machinegun_reload.a3d");
    STRCPY(anim_grenadelauncher_alert, "hand_grenadelauncher_alert.a3d");
    STRCPY(anim_grenadelauncher_shoot, "hand_grenadelauncher_shoot.a3d");
    STRCPY(anim_grenadelauncher_walk, "hand_grenadelauncher_walk.a3d");
    STRCPY(anim_grenadelauncher_reload, "hand_grenadelauncher_reload.a3d");
    STRCPY(anim_grenadelauncher_enter, "hand_grenadelauncher_enter.a3d");
    STRCPY(anim_grenadelauncher_exit, "hand_grenadelauncher_exit.a3d");
    STRCPY(anim_telekinesis_idle, "hand_telekinesis_idle.a3d");
    STRCPY(anim_telekinesis_alert_to_grab, "hand_telekinesis_alert_to_grab.a3d");
    STRCPY(anim_telekinesis_grab_idle, "hand_telekinesis_grab_idle.a3d");
    STRCPY(anim_telekinesis_walk, "hand_telekinesis_walk.a3d");
    STRCPY(anim_telekinesis_grab_walk, "hand_telekinesis_grab_walk.a3d");
    STRCPY(anim_telekinesis_shoot, "hand_telekinesis_shoot.a3d");
    STRCPY(anim_machinegun_enter, "hand_machinegun_enter.a3d");
    STRCPY(anim_machinegun_exit, "hand_machinegun_exit.a3d");
    STRCPY(anim_shotgun_enter, "hand_shotgun_enter.a3d");
    STRCPY(anim_shotgun_exit, "hand_shotgun_exit.a3d");
    STRCPY(anim_telekinesis_enter, "hand_telekinesis_enter.a3d");
    STRCPY(anim_telekinesis_exit, "hand_telekinesis_exit.a3d");
    STRCPY(anim_hand_slug, "hand_hand_slug.a3d");
    if (GetApp()->game->level_number == 3) {
      helpers = GET_HELPER();
      copy_text = helpers->strcpy;
      copy_text(anim_tennenbaum_cut_scene_hand, "tennenbaum_cut_scene_hand.a3d");
    }
  }
  index = 0;
  do {
    file_name = (char *)((int)anim_electrobolt_alert + 25 * index * 4);
    if (file_name != NULL && STRCMP(file_name, empty_text3) != 0) {
      AnimatedModel_SetAnimationName(player->hand_model, file_name, index);
    }
    index = (index + 1) & 255;
  } while (index < 54);
}

int Player_OnWeaponHidden(PlayerView15 *player) {
  unsigned char pickup_slot;
  Entity *trigger;
  App *app;
  unsigned char mode;
  unsigned char weapon;
  unsigned char plasmid;
  int next_plasmid;
  int new_mode;

  if (player->unknown_298 != 0) {
    pickup_slot = player->pickup_slot;
    if (pickup_slot != 0) {
      *(signed char *)(pickup_slot + (int)player + 603) = AT(signed char, player, 540);
      AT(unsigned char, *(int *)((int)player + player->weapon * 4 + 504), 91) = 0;
      if (*(unsigned char *)&player->pickup_slot > player->unknown_2a4) {
        player->unknown_298 = 0;
        player->unknown_2a0 = 0;
        SendEntityEvent(GetApp()->game->dispatcher, (Entity *)player, (Entity *)player, 0, 41, NULL);
        if (GetApp()->game->level_number == 4) {
          trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_24");
          if (trigger != NULL) {
            SendEntityEvent(GetApp()->game->dispatcher, (Entity *)player, trigger, 0, 38, NULL);
          }
          Game_ClearPauseOverride(GetApp()->game);
        }
      }
    }
  }
  if (player->unknown_22e > 2 && player->mode == player->unknown_22f) {
    player->unknown_22e = 0;
    if (player->weapon != 0) {
      player->weapon--;
    }
    app = GetApp();
    VCALL(app->game->sound, SOUND_STOP)(app->game->sound);
    Level_ChangeState(GetApp()->game->level, 9, 10);
  } else {
    player->unknown_22e = 0;
    mode = *(signed char *)&player->unknown_22f;
    player->mode = mode;
    if (mode == 1) {
      weapon = *(signed char *)&player->next_plasmid_2;
      player->weapon = weapon;
      new_mode = 1;
    } else {
      if (mode != 2) {
        return 0;
      }
      plasmid = *(signed char *)&player->next_plasmid_2;
      player->next_plasmid = plasmid;
      if (plasmid >= 3) {
        if (player->unknown_20c->unknown_56 != 0) {
          player->next_plasmid_2 = 0;
          player->next_plasmid = 0;
        } else if (player->unknown_210->unknown_56 != 0) {
          next_plasmid = 1;
          player->next_plasmid_2 = (signed char)next_plasmid;
          player->next_plasmid = next_plasmid;
        } else if (player->unknown_214->unknown_56 != 0) {
          next_plasmid = 2;
          player->next_plasmid_2 = (signed char)next_plasmid;
          player->next_plasmid = next_plasmid;
        }
      }
      new_mode = 2;
    }
    Player_PlaceHandModel((PlayerView16 *)player, new_mode);
  }
  return 0;
}

PlayerView16 *Player_PlaceHandModel(PlayerView16 *player, int mode) {
  switch (mode) {
  case 3:
    VCALL(player->unknown_2a8, 48)(player->unknown_2a8, 0, 0, 0);
    return (PlayerView16 *)VCALL(player->unknown_2a8, 36)(player->unknown_2a8, 0, 0, 0);
  case 1:
    switch ((int)player->player_view) {
    default:
      return player->player_view;
    case 0:
      VCALL(player->unknown_2a8, 48)(player->unknown_2a8, 0x1c000, -884736, -65536);
      return (PlayerView16 *)VCALL(player->unknown_2a8, 36)(player->unknown_2a8, 0xb40000, 0x20000, 0);
    case 1:
      VCALL(player->unknown_2a8, 48)(player->unknown_2a8, 0x24000, -851968, -65536);
      return (PlayerView16 *)VCALL(player->unknown_2a8, 36)(player->unknown_2a8, 0xbe0000, 0x20000, 0);
    case 2:
      VCALL(player->unknown_2a8, 48)(player->unknown_2a8, 0x20000, -851968, -32768);
      return (PlayerView16 *)VCALL(player->unknown_2a8, 36)(player->unknown_2a8, 0xb40000, 0x20000, 0);
    case 3:
      VCALL(player->unknown_2a8, 48)(player->unknown_2a8, 0x20000, -868352, 32768);
      return (PlayerView16 *)VCALL(player->unknown_2a8, 36)(player->unknown_2a8, 0xb40000, 0x20000, 0);
    case 4:
      VCALL(player->unknown_2a8, 48)(player->unknown_2a8, 0x24000, -851968, 0x40000000);
      return (PlayerView16 *)VCALL(player->unknown_2a8, 36)(player->unknown_2a8, 0xb40000, 0x20000, 0);
    }
  case 2:
    switch ((unsigned int)player->player_view_2) {
    case 2:
      VCALL(player->unknown_2a8, 48)(player->unknown_2a8, 16384, -851968, -65536);
      return (PlayerView16 *)VCALL(player->unknown_2a8, 36)(player->unknown_2a8, 0xb40000, 0x20000, 0);
    case 0:
      VCALL(player->unknown_2a8, 48)(player->unknown_2a8, 16384, -851968, -65536);
      return (PlayerView16 *)VCALL(player->unknown_2a8, 36)(player->unknown_2a8, 0xb40000, 0x20000, 0);
    case 1:
      VCALL(player->unknown_2a8, 48)(player->unknown_2a8, 16384, -851968, -81920);
      return (PlayerView16 *)VCALL(player->unknown_2a8, 36)(player->unknown_2a8, 0xb40000, 0x20000, 0);
    default:
      return player->player_view_2;
    }
  default:
    return player;
  }
}

int Player_PlayDefaultAnimation(Player *player) {
  AnimatedModel_PauseAnimation((AnimatedModel *)player->inventory, 1, 0);
  return 0;
}

void Player_PlayHandAnimation(Player *player, Enemy *animation, int only_if_changed) {
  if (only_if_changed == 0 || AnimatedModel_GetAnimationSlot(player->hand_model) != (int)animation) {
    AnimatedModel_PlayAnimationSlot(player->hand_model, (int)animation, 1);
  }
}

int Player_PlayWalkAnimation(Player *player) {
  int animation;

  switch (player->active_hand) {
  case 2:
    if (player->plasmid_index == 0) {
      animation = 3;
    } else if (player->plasmid_index == 1) {
      animation = 7;
    } else {
      if (player->plasmid_index != 2) {
        return 1;
      }
      if (player->held_object != NULL) {
        animation = 31;
      } else {
        animation = 30;
      }
    }
    Player_PlayHandAnimation(player, (Enemy *)animation, 1);
    break;
  case 1:
    player->unknown_134 = 0;
    switch (player->weapon_index) {
    default:
      break;
    case 0:
      animation = 36;
      Player_PlayHandAnimation(player, (Enemy *)animation, 1);
      break;
    case 1:
      animation = 22;
      Player_PlayHandAnimation(player, (Enemy *)animation, 1);
      break;
    case 3:
      animation = 26;
      Player_PlayHandAnimation(player, (Enemy *)animation, 1);
      break;
    case 2:
      animation = 13;
      Player_PlayHandAnimation(player, (Enemy *)animation, 1);
      break;
    case 4:
      animation = 17;
      Player_PlayHandAnimation(player, (Enemy *)animation, 1);
      break;
    }
    break;
  }
  return 1;
}

int Player_Render(Player *player) {
  int result;
  App *app;
  Plasmid *plasmid;
  App *app2;
  App *app3;
  App *app4;
  Weapon *weapon;
  App *app5;
  App *app6;
  GrenadeLauncher *launcher;
  unsigned char second_shell;
  unsigned char third_shell;
  unsigned char fourth_shell;
  Plasmid *drawn_plasmid;
  Weapon *drawn_weapon;

  if (GetApp()->game->level->state == 3 || GetApp()->game->level->state == 4 || GetApp()->game->level->state == 9 ||
      GetApp()->game->level->state == 12 || GetApp()->game->level->state == 18) {
    return 0;
  }
  Render_Disable(8);
  if (player->unknown_274 == 0) {
    Renderer_LoadIdentity(Renderer_PushMatrix(Renderer_SetMatrixMode(0)));
    if (player->guide_arrow != NULL && player->is_controls_locked == 0) {
      GuideArrow_Render(player->guide_arrow, player->is_controls_locked);
    }
  }
  Renderer_Enable(8);
  result = player->active_hand;
  switch (result) {
  case 2:
    if (player->plasmid_index == 0) {
      app = GetApp();
      VCALL(app->game->renderer, RENDERER_BEGIN_2D)(app->game->renderer);
      plasmid = (Plasmid *)*(int *)((int)player + player->plasmid_index * 4 + 524);
      drawn_plasmid = plasmid;
      VCALL(drawn_plasmid, 16)(drawn_plasmid);
      app2 = GetApp();
      VCALL(app2->game->renderer, RENDERER_END_2D)(app2->game->renderer);
    }
    app3 = GetApp();
    result = VCALL(app3->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app3->game->renderer, player->hand_model, 1);
    break;
  case 1:
    app4 = GetApp();
    VCALL(app4->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app4->game->renderer, player->hand_model, 1);
    if (player->weapon_index != 3) {
      weapon = (Weapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
      drawn_weapon = weapon;
      result = VCALL(drawn_weapon, WEAPON_RENDER_ICON)(drawn_weapon);
    } else {
      result = (int)WeaponSlot_Draw(player->shotgun);
    }
    break;
  }
  Renderer_PopMatrix((RenderContext *)result);
  switch (player->active_hand) {
  case 3:
    app5 = GetApp();
    VCALL(app5->game->renderer, RENDERER_DRAW_MODEL)(app5->game->renderer, player->cutscene_plasmid_model, 1);
    app6 = GetApp();
    VCALL(app6->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app6->game->renderer, player->hand_model, 0);
    break;
  case 1:
    if (player->weapon_index == 4) {
      GrenadeLauncher_RenderGrenades(player->grenade_launcher);
    }
    launcher = player->grenade_launcher;
    if (launcher == NULL) {
      return 0;
    }
    if (launcher->is_grenade_active == 0) {
      second_shell = *(signed char *)&launcher->unknown_149;
      if (second_shell == 0) {
        third_shell = *(signed char *)&launcher->unknown_14a;
        if (third_shell == 0) {
          fourth_shell = *(signed char *)&launcher->unknown_14b;
          if (fourth_shell == 0) {
            goto done;
          }
        }
      }
    }
    GrenadeLauncher_RenderGrenades(launcher);
  done:;
    break;
  }
  return 0;
}

int Player_Reset(Player *player) {
  Vec3 velocity;
  Vec3 rotation;

  player->needs_axis_update = 1;
  player->is_dead = 0;
  if (player->held_object != NULL) {
    AnimatedModel_PlayAnimationSlot(player->hand_model, 32, 0);
    AT(unsigned char, player->telekinesis, 87) = 2;
    Telekinesis_Use((int)player->telekinesis);
    player->is_grabbing = 1;
  }
  StateMachine_ChangeStateById(player->hands, 1);
  velocity.x = 0;
  velocity.y = 0;
  velocity.z = 0;
  rotation.x = 0;
  rotation.y = 0;
  rotation.z = 0;
  Camera_Move(player->camera, &velocity, &rotation);
  Camera_ResetForward(player->camera, 0);
  Camera_ResetUp(player->camera, 0);
  Camera_StartShake(player->camera, 0);
  Player_StopVoiceLine((PlayerView8 *)player);
  TutorialBox_Clear(GetApp()->game->level->tutorial);
  player->height = 0xb0000;
  player->security_camera = NULL;
  player->aim_target = NULL;
  player->hurt_timer = 0;
  player->unknown_238 = 0;
  return 0;
}

Arms *Player_SelectPlasmid(Arms *arms, int event, unsigned int slot) {
  if (event == 0) {
    return arms;
  }
  if (event != 1) {
    return arms;
  }
  if (slot >= 3) {
    return arms;
  }
  if (AT(unsigned char, *(int *)((int)arms + slot * 4 + 524), 86) == 0) {
    return arms;
  }
  arms->slot = slot;
  arms->unknown_22f = 2;
  arms->unknown_230 = 2;
  arms->unknown_22e = 0;
  arms->slot_2 = (signed char)slot;
  return (Arms *)StateMachine_RequestState(arms->player, 7, 0);
}

// Decides which nearby object the use keys act on.
int Player_SetUseTarget(PlayerView20 *player, int wants_use, UseTarget *target) {
  UseTarget *current;
  unsigned char target_type;
  int held_target;
  unsigned char current_type;

  if (GetApp()->game->level_number == 4 && GetApp()->game->level->can_override != 0) {
    return 0;
  }
  if (player->use_target != NULL && (player->use_target->unknown_74 == 0 ||
                                     (player->use_target->unknown_4 == 4 && player->use_target->unknown_78 != 0))) {
    player->use_target = NULL;
  }
  if (wants_use == 0 || player->use_target != NULL) {
    current = player->use_target;
    if (current == target) {
      if (wants_use == 0) {
        player->use_target = NULL;
      }
    } else if (wants_use != 0) {
      target_type = *(signed char *)&target->unknown_4;
      if ((target_type >= 19 || target_type == 4 || (current->unknown_4 <= 17 && current->unknown_4 != 4)) &&
          (target_type != 23 || current->unknown_4 <= 17)) {
        if (target_type != 25) {
          return 0;
        }
        held_target = player->held_target;
        if (held_target != (int)target) {
          return 0;
        }
        current_type = *(signed char *)&current->unknown_4;
        if (current_type != 25) {
          return 0;
        }
      }
      player->use_target = target;
    } else {
      wants_use = 0;
    }
  } else {
    player->use_target = target;
  }
  return wants_use;
}

int Player_StartAttackAnimation(Player *player) {
  AnimatedModel *arms_model;
  int animation;
  int is_looping;

  if (player->active_hand != 1) {
    return 0;
  }
  switch (player->weapon_index) {
  default:
    break;
  case 1:
    arms_model = player->hand_model;
    animation = 20;
    is_looping = 1;
    AnimatedModel_PlayAnimationSlot(arms_model, animation, is_looping);
    break;
  case 3:
    AnimatedModel_PlayAnimationSlot(player->hand_model, 25, 1);
    arms_model = (AnimatedModel *)AT(int, *(int *)((int)player + player->weapon_index * 4 + 504), 4);
    animation = 2;
    is_looping = 0;
    AnimatedModel_PlayAnimationSlot(arms_model, animation, is_looping);
    break;
  case 2:
    arms_model = player->hand_model;
    animation = 14;
    is_looping = 1;
    AnimatedModel_PlayAnimationSlot(arms_model, animation, is_looping);
    break;
  case 4:
    arms_model = player->hand_model;
    animation = 18;
    is_looping = 1;
    AnimatedModel_PlayAnimationSlot(arms_model, animation, is_looping);
  case 0:
    break;
  }
  return 0;
}

int Player_StartGrab(Player *player) {
  Entity *held_object;
  int grabbing;

  if (Inventory_IsOutOfEve((Inventory *)&player->inventory) == 0) {
    Player_PlayHandAnimation(player, (Enemy *)28, 1);
    if (player->is_grabbing == 0) {
      held_object = player->held_object;
      if (held_object == NULL) {
        grabbing = 1;
        AT(unsigned char, player->telekinesis, 87) = 1;
        Telekinesis_Use((int)player->telekinesis);
        player->is_grabbing = grabbing;
        if (player->held_object != NULL) {
          player->grab_timer = 0;
        }
      }
    }
  } else {
    if ((TutorialBox_GetPageNumber(GetApp()->game->level->tutorial) != 5 &&
         TutorialBox_GetPageNumber(GetApp()->game->level->tutorial) != 2) ||
        GetApp()->game->level->tutorial->show_timer == 0) {
      TutorialBox_Show(GetApp()->game->level->tutorial, 60, 2);
    }
    StateMachine_ChangeStateById(player->hands, 1);
  }
  return 0;
}

int Player_StartLowering(Entity *player, Entity *unused) {
  AnimatedModel *model;
  int animation;

  switch (player->unknown_230) {
  case 2:
    if (player->chosen == 0) {
      model = player->animated_model_2;
      animation = 38;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
    } else if (player->chosen == 1) {
      model = player->animated_model_2;
      animation = 8;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
    } else if (player->chosen == 2) {
      model = player->animated_model_2;
      animation = 48;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
    }
    break;
  case 1:
    switch (player->unknown_21c) {
    default:
      break;
    case 0:
      model = player->animated_model_2;
      animation = 50;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
      break;
    case 1:
      model = player->animated_model_2;
      animation = 44;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
      break;
    case 3:
      model = player->animated_model_2;
      animation = 46;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
      break;
    case 2:
      model = player->animated_model_2;
      animation = 42;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
      break;
    case 4:
      model = player->animated_model_2;
      animation = 40;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
      break;
    }
    break;
  }
  return 0;
}

int Player_StartRaising(Entity *player) {
  unsigned char pending_plasmid;
  int chosen;
  int hand;
  AnimatedModel *model;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  int animation;

  switch (player->unknown_230) {
  case 2:
    pending_plasmid = *(signed char *)&player->chosen_2;
    player->chosen = pending_plasmid;
    if (pending_plasmid >= 3) {
      if (AT(unsigned char, player->unknown_20c, 86) != 0) {
        chosen = 0;
        player->chosen_2 = (signed char)chosen;
        player->chosen = chosen;
      } else if (player->unknown_210->unknown_56 != 0) {
        chosen = 1;
        player->chosen_2 = (signed char)chosen;
        player->chosen = chosen;
      } else if (AT(unsigned char, AT(int, player, 532), 86) != 0) {
        chosen = 2;
        player->chosen_2 = (signed char)chosen;
        player->chosen = chosen;
      }
    }
    hand = 2;
    Player_PlaceHandModel((PlayerView16 *)player, hand);
    break;
  case 1:
    player->unknown_21c = player->chosen_2;
    if (TutorialBox_GetPageNumber(GetApp()->game->level->tutorial) == 3 ||
        TutorialBox_GetPageNumber(GetApp()->game->level->tutorial) == 4) {
      TutorialBox_Clear(GetApp()->game->level->tutorial);
    }
    hand = 1;
    Player_PlaceHandModel((PlayerView16 *)player, hand);
    break;
  }
  switch (player->unknown_230) {
  case 2:
    if (player->chosen == 0) {
      model = player->animated_model_2;
      animation = 37;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
    } else if (player->chosen == 1) {
      model = player->animated_model_2;
      animation = 6;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
    } else if (player->chosen == 2) {
      model = player->animated_model_2;
      animation = 47;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
    }
    break;
  case 1:
    switch (player->unknown_21c) {
    default:
      break;
    case 0:
      model = player->animated_model_2;
      animation = 49;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
      break;
    case 1:
      app4 = GetApp();
      VCALL(app4->game->sound, SOUND_PLAY)(app4->game->sound, 61);
      model = player->animated_model_2;
      animation = 43;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
      break;
    case 3:
      app2 = GetApp();
      VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 61);
      model = player->animated_model_2;
      animation = 45;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
      break;
    case 2:
      app3 = GetApp();
      VCALL(app3->game->sound, SOUND_PLAY)(app3->game->sound, 61);
      model = player->animated_model_2;
      animation = 41;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
      break;
    case 4:
      app = GetApp();
      VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 61);
      model = player->animated_model_2;
      animation = 39;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
      break;
    }
    break;
  }
  return 0;
}

PlayerView9 *Player_StartVoiceLine(PlayerView9 *player, int line_id, int start_time) {
  player->voice_line = (signed char)line_id;
  player->is_voice_playing = 1;
  player->voice_length = 360;
  player->voice_timer = start_time;
  return player;
}

void Player_StopVoiceLine(PlayerView8 *player) {
  player->is_voice_playing = 0;
  player->voice_length = 360;
  player->voice_timer = 0;
}

Enemy *Player_SwitchToWeapon(PlayerView13 *player) {
  if (player->unknown_230 == 1) {
    player->unknown_2c6 = player->unknown_21c;
    player->unknown_2c4 = 1;
  } else if (player->unknown_230 == 2) {
    player->unknown_2c6 = player->unknown_220;
    player->unknown_2c4 = 2;
  }
  player->unknown_230 = 1;
  AT(int, player, 540) = 0;
  player->unknown_22d = 0;
  Player_PlaceHandModel((PlayerView16 *)player, 1);
  return AnimatedModel_PlayAnimationSlot(player->animated_model, 34, 0);
}

int Player_TakeEveHypo(PlayerView22 *player) {
  if (player->eve_hypos > 0) {
    player->eve_hypos--;
    return 1;
  }
  return 0;
}

int Player_TakeMedKit(PlayerView5 *player) {
  if (player->med_kits <= 0) {
    return 0;
  }
  player->med_kits--;
  if (player->has_med_eve_tonic != 0) {
    Player_AddEve(player, GetApp()->game->level->values->unknown_d8);
  }
  return 1;
}

int Player_TickAttackCooldown(PlayerView12 *player) {
  int ticks;
  LeadheadStateMachine *machine;

  ticks = player->ticks - 1;
  player->ticks = ticks;
  if (ticks <= 0) {
    player->ticks = 0;
    machine = player->leadhead_state_machine;
    StateMachine_HandleEvent(machine, 5);
  }
  return 0;
}

void Player_UnwindWeaponCycle(Player *player) {
  int timer;
  int plasmid;
  unsigned char weapon;

  timer = player->cycle_timer + 1;
  player->cycle_timer = timer;
  if ((timer & 3) != 0) {
    return;
  }
  if (player->active_hand == 1) {
    if (player->weapon_cycle_step >= 1) {
      player->weapon_cycle_step = (signed char)(player->weapon_cycle_step - 1);
    } else {
      player->is_unwinding_weapons = 0;
      SendEntityEvent(GetApp()->game->dispatcher, (Entity *)player, (Entity *)player, 0, 41, NULL);
      if (player->unknown_430 == 0) {
        player->pending_index = 0;
        StateMachine_RequestState(player->hands, 6, 0);
      } else {
        player->pending_index = 0;
        plasmid = player->plasmid_index;
        if (AT(unsigned char, *(int *)((int)player + (plasmid & 255) * 4 + 524), 86) != 0) {
          player->pending_hand = 2;
          player->pending_index = (signed char)plasmid;
          StateMachine_RequestState(player->hands, 6, 0);
          player->unknown_42c = 1;
        }
        player->switch_press_count = 0;
      }
    }
    weapon = *(signed char *)(player->weapon_cycle_step + (int)player + 604);
    player->weapon_index = weapon;
    if (weapon != 0) {
      AT(unsigned char, *(int *)((int)player + weapon * 4 + 504), 91) = 1;
      StateMachine_RequestState(player->hands, 6, 0);
    }
  } else {
    if (player->active_hand != 2) {
      return;
    }
    player->pending_hand = 1;
    *(signed char *)&player->pending_index = AT(signed char, player, 540);
    StateMachine_RequestState(player->hands, 6, 0);
    player->switch_press_count = 0;
    player->unknown_42c = 1;
    player->unknown_430 = 1;
  }
}

// Runs the player once per tick: supplies, tips, hands, keys, movement and animation.
int Player_Update(Player *player) {
  Vec3 old_position;
  Vec3 position;
  int is_locked;
  int sound_timer;
  App *app;
  int invulnerable;
  int target_dead;
  StoryTrigger *story_trigger;
  Door *door;
  int message;
  int plasmid;
  Plasmid *plasmid_item;
  AnimatedModel *model;
  int first_part;
  int last_part;
  Weapon *weapon;
  GrenadeLauncher *launcher;
  unsigned char second_shell;
  unsigned char third_shell;
  unsigned char fourth_shell;
  LauncherMethods *launcher_methods;
  int launcher_offset;
  Camera *camera;
  MethodOffsets *camera_methods;
  int camera_offset;
  int hands;
  Player *hands_state;
  int i;
  int auto_aim;
  int walk_started;
  int walk_delay;
  signed char is_still_walking;
  Player *located_player;
  Plasmid *updated_plasmid;
  Weapon *updated_weapon;
  Player *acting_player;
  Player *moved_player;

  Player_CheckNewAmmoTips(player);
  if (PlayerStats_Get((int)&player->inventory, 5) <= 20 && player->medkit_count > 0) {
    Player_UseMedKit(&player->inventory);
  }
  if (GetBalanceValue((int)&player->inventory, 5) <= 25 && player->eve_hypo_count > 0) {
    Player_UseEveHypo(&player->inventory);
  }
  if (PlayerStats_Get((int)&player->inventory, 5) <= 20) {
    is_locked = player->is_controls_locked;
    if (is_locked == 0) {
      if (player->low_health_timer >= 100) {
        player->low_health_timer = 0;
      }
      sound_timer = player->low_health_timer;
      player->low_health_timer = sound_timer + 1;
      if (sound_timer == 0) {
        app = GetApp();
        VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 71);
      }
    }
  }
  invulnerable = player->invulnerable_timer - 1;
  player->invulnerable_timer = invulnerable;
  if (invulnerable <= 0) {
    player->invulnerable_timer = 0;
  }
  if (player->aim_target != NULL) {
    if (player->aim_target->unknown_8c == 0) {
      target_dead = player->aim_target->unknown_78;
      if (target_dead == 0) {
        goto check_story;
      }
    }
    player->aim_lock = NULL;
  }
check_story:;
  if (GetApp()->game->level_number == 0) {
    story_trigger = (StoryTrigger *)Game_FindEntityByName(GetApp()->game, "zTRIGGER_13");
    door = (Door *)Game_FindEntityByName(GetApp()->game, "Prop_door_square_2");
    if (door != NULL) {
      if (story_trigger->unknown_74 == 0) {
        if (door->is_locked != NULL) {
          if (GetApp()->game->level->unknown_74 != 0 && player->is_tip_pending == 0 &&
              Inventory_IsOutOfEve((Inventory *)&player->inventory) == 0) {
            Player_StartVoiceLine((PlayerView9 *)player, 52, 0);
            GetApp()->game->level->is_door_tip_ready = 1;
          }
        } else {
          goto update_body;
        }
      }
      if (door->is_locked != NULL && GetApp()->game->level->is_door_tip_ready != 0 && player->active_hand == 1 &&
          GetApp()->game->level->tutorial->show_timer == 0) {
        message = GetApp()->game->level->tutorial->text_page + 7;
        TutorialBox_Show(GetApp()->game->level->tutorial, 60, message);
        GetApp()->game->level->is_door_tip_ready = 0;
      }
    }
  }
update_body:;
  Player_UpdatePendingTip(player);
  located_player = player;
  VCALL(located_player, ENTITY_GET_POSITION)(&old_position, located_player);
  Player_ApplyVelocity(player);
  if (player->active_hand != 0) {
    VCALL(player->hand_model, MODEL_UPDATE)(player->hand_model, 0, 1);
    switch (player->active_hand) {
    case 1:
      player->swing_count = (signed char)(player->swing_count - 1);
      weapon = (Weapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
      updated_weapon = weapon;
      VCALL(updated_weapon, WEAPON_UPDATE)(updated_weapon);
      launcher = player->grenade_launcher;
      if (launcher != NULL) {
        if (launcher->is_grenade_active == 0) {
          second_shell = *(signed char *)&launcher->unknown_149;
          if (second_shell == 0) {
            third_shell = *(signed char *)&launcher->unknown_14a;
            if (third_shell == 0) {
              fourth_shell = *(signed char *)&launcher->unknown_14b;
              if (fourth_shell == 0) {
                goto clear_held;
              }
            }
          }
        }
        launcher_methods = launcher->launcher_methods;
        launcher_offset = launcher_methods->launcher_offset;
        ((Function)(launcher_offset + (int)launcher_methods))(launcher);
      }
    clear_held:;
      AnimatedModel_WrapFrameToRange(player->hand_model, 0, 0);
      player->held_object = NULL;
      break;
    case 2:
      plasmid = player->plasmid_index;
      if (plasmid != 2) {
        player->held_object = NULL;
      }
      plasmid_item = (Plasmid *)*(int *)((int)player + plasmid * 4 + 524);
      updated_plasmid = plasmid_item;
      VCALL(updated_plasmid, 8)(updated_plasmid);
      if (player->plasmid_index == 0) {
        model = player->hand_model;
        first_part = 1;
        last_part = 4;
      } else if (player->plasmid_index == 1) {
        model = player->hand_model;
        first_part = 5;
        last_part = 7;
      } else {
        model = player->hand_model;
        first_part = 0;
        last_part = 0;
      }
    draw_model:;
      AnimatedModel_WrapFrameToRange(model, first_part, last_part);
      break;
    case 3:
      model = player->hand_model;
      first_part = 0;
      last_part = 0;
      goto draw_model;
    }
  }
  if (player->unknown_274 == 0) {
    camera = player->camera;
    camera_methods = camera->methods;
    camera_offset = (int)camera_methods->method_offset;
    ((Function)(camera_offset + (int)camera_methods))(camera, 0);
  }
  hands = (int)player->hands;
  if (AT(int, hands, 4) != 0) {
    hands_state = (Player *)AT(int, hands, 8);
    if (hands_state != NULL) {
      if (hands_state->update != NULL) {
        hands_state->update(AT(int, hands, 4));
        if (AT(int, hands, 8) == 0) {
          goto after_hands;
        }
      }
      for (i = 0; AT(int, AT(int, hands, 8), 180) > i; i = (i + 1) & 255) {
        if (((Function) * (int *)(AT(int, hands, 8) + i * 8 + 20))(AT(int, hands, 4)) != 0) {
          StateMachine_SwitchToState((Player *)hands, (Player *)*(int *)(AT(int, hands, 8) + i * 8 + 24));
          break;
        }
      }
    }
  }
after_hands:;
  if (player->is_ammo_type_changed != 0) {
    StateMachine_ChangeStateById(player->hands, 3);
    player->is_ammo_type_changed = 0;
  } else {
    if (player->is_input_locked != 0) {
      Player_CycleWeapons(player);
    }
    if (player->is_unwinding_weapons != 0) {
      Player_UnwindWeaponCycle(player);
    }
    Player_HandleInput(player);
    acting_player = player;
    VCALL(acting_player, ENTITY_UPDATE_FLOOR_HEIGHT)(acting_player);
    if (player->active_hand != 0) {
      auto_aim = player->is_auto_aim_on;
      if (auto_aim != 0) {
        player->aim_lock = Player_AutoAim(player);
        goto after_aim;
      }
    }
    player->aim_lock = NULL;
  after_aim:;
    moved_player = player;
    VCALL(moved_player, ENTITY_GET_POSITION)(&position, moved_player);
    if (1 != Vec3_Equals(&old_position, &position)) {
      if (AT(unsigned char, player->hands->name, 184) == 1) {
        walk_started = player->is_walking;
        if (walk_started == 0) {
          player->is_walking = 1;
          Player_PlayWalkAnimation(player);
        }
      }
      Steinman_SetPreviousPosition((Steinman *)player, &old_position);
      player->is_moving = 1;
      player->walk_stop_delay = 1;
    } else {
      is_still_walking = player->is_walking >= 0;
      if (player->is_walking != 0) {
        walk_delay = *(unsigned short *)&player->walk_stop_delay - 1;
        player->walk_stop_delay = walk_delay;
        is_still_walking = (short)walk_delay >= 0;
      }
      if (!is_still_walking) {
        StateMachine_ChangeStateById(player->hands, 1);
        player->walk_stop_delay = 0;
        player->is_walking = 0;
      }
      player->is_moving = 0;
    }
    player->unknown_2c0 = 0;
    if (player->guide_arrow != NULL) {
      GuideArrow_Update(player->guide_arrow, player->position);
    }
  }
  return 0;
}

// Plays the sound for the current attack and launches it at the right moment of the animation.
int Player_UpdateAttack(Player *player) {
  int *attack_state;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  App *app6;
  App *app7;
  App *app8;
  int yes;
  Shot *shot;
  int *fourth_plasmid_slot;
  int shot_id;
  int *third_plasmid_slot;
  int *second_plasmid_slot;
  int *first_plasmid_slot;
  int *fourth_plasmid;
  int *third_plasmid;
  int *second_plasmid;
  int *first_plasmid;

  attack_state = &player->inventory;
  if (AnimatedModel_GetCurrentFrame(player->hand_model, 1, 0) == 1) {
    switch (player->active_hand) {
    case 2:
      if (Inventory_IsOutOfEve((Inventory *)attack_state) != 0) {
        break;
      }
      switch ((unsigned int)player->plasmid_index) {
      case 2:
        app = GetApp();
        VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 70);
        break;
      case 0:
        app3 = GetApp();
        VCALL(app3->game->sound, SOUND_PLAY)(app3->game->sound, 10);
        break;
      case 1:
        app2 = GetApp();
        VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 12);
        break;
      }
      break;
    case 1:
      switch (player->weapon_index) {
      default:
        break;
      case 0:
        app8 = GetApp();
        VCALL(app8->game->sound, SOUND_PLAY)(app8->game->sound, 56);
        break;
      case 1:
        if (VCALL(player->pistol, WEAPON_SET_AMMO)(player->pistol) != 0) {
          break;
        }
        app7 = GetApp();
        VCALL(app7->game->sound, SOUND_PLAY)(app7->game->sound, 14);
        break;
      case 3:
        if (VCALL(player->shotgun, WEAPON_SET_AMMO)(player->shotgun) != 0) {
          break;
        }
        app5 = GetApp();
        VCALL(app5->game->sound, SOUND_PLAY)(app5->game->sound, 13);
        break;
      case 2:
        if (VCALL(player->machine_gun, WEAPON_SET_AMMO)(player->machine_gun) != 0) {
          break;
        }
        app6 = GetApp();
        VCALL(app6->game->sound, SOUND_PLAY)(app6->game->sound, 53);
        break;
      case 4:
        if (VCALL(player->grenade_launcher, WEAPON_SET_AMMO)(player->grenade_launcher) != 0) {
          break;
        }
        app4 = GetApp();
        VCALL(app4->game->sound, SOUND_PLAY)(app4->game->sound, 15);
        break;
      }
      break;
    }
  }
  yes = 1;
  switch (player->active_hand) {
  case 2:
    if (Inventory_IsOutOfEve((Inventory *)attack_state) != 0) {
      return 0;
    }
    switch ((unsigned int)player->plasmid_index) {
    case 2:
      if (player->is_grabbing == 0) {
        if (player->held_object == NULL) {
          shot = (Shot *)player->telekinesis;
        mark_fired:;
          shot->unknown_57 = 1;
        } else {
        mark_charged:;
          AT(unsigned char, player->telekinesis, 87) = 2;
        }
        player->is_grabbing = yes;
      } else {
        if (player->held_object == NULL || player->is_grabbing != 0) {
          return 0;
        }
        goto mark_charged;
      }
      break;
    case 0:
      if (player->is_grabbing != 0) {
        break;
      }
      if (AnimatedModel_GetCurrentFrame(player->hand_model, 1, 0) == 2) {
        shot = (Shot *)player->electrobolt;
        goto mark_fired;
      }
      break;
    case 1:
      if (player->is_grabbing != 0) {
        break;
      }
      shot = (Shot *)player->incinerate;
      goto mark_fired;
    }
    break;
  case 1:
    switch (player->weapon_index) {
    default:
      break;
    case 0:
      if (player->is_grabbing == 0) {
        player->wrench->hit_pending = 1;
        player->is_grabbing = yes;
      }
      break;
    case 1:
      if (player->is_grabbing != 0 || VCALL(player->pistol, WEAPON_SET_AMMO)(player->pistol) != 0) {
        break;
      }
      first_plasmid_slot = (int *)*(int *)((int)player + player->weapon_index * 4 + 504);
      first_plasmid = first_plasmid_slot;
      shot_id = VCALL(first_plasmid, 44)(first_plasmid);
    remember_shot:;
      player->is_ammo_type_changed = shot_id;
      player->is_grabbing = yes;
      break;
    case 3:
      if (player->is_grabbing != 0 || VCALL(player->shotgun, WEAPON_SET_AMMO)(player->shotgun) != 0) {
        break;
      }
      third_plasmid_slot = (int *)*(int *)((int)player + player->weapon_index * 4 + 504);
      third_plasmid = third_plasmid_slot;
      shot_id = VCALL(third_plasmid, 44)(third_plasmid);
      goto remember_shot;
    case 2:
      if (player->is_grabbing != 0 || VCALL(player->machine_gun, WEAPON_SET_AMMO)(player->machine_gun) != 0) {
        break;
      }
      second_plasmid_slot = (int *)*(int *)((int)player + player->weapon_index * 4 + 504);
      second_plasmid = second_plasmid_slot;
      shot_id = VCALL(second_plasmid, 44)(second_plasmid);
      goto remember_shot;
    case 4:
      if (player->is_grabbing != 0 || VCALL(player->grenade_launcher, WEAPON_SET_AMMO)(player->grenade_launcher) != 0) {
        break;
      }
      fourth_plasmid_slot = (int *)*(int *)((int)player + player->weapon_index * 4 + 504);
      fourth_plasmid = fourth_plasmid_slot;
      shot_id = VCALL(fourth_plasmid, 44)(fourth_plasmid);
      goto remember_shot;
    }
    break;
  }
  return 0;
}

char *Player_UpdateCameraAxes(Player *player) {
  Vec3 world_up;
  Vec3 right;

  world_up.y = 0x10000;
  world_up.x = 0;
  world_up.z = 0;
  Vec3_Cross(&right, &player->camera->forward, &world_up);
  Vec3_Copy(&player->camera->right_2, &right);
  Vec3_Normalize(&player->camera->right_2);
  Vec3_Cross(&world_up, &player->camera->right_2, &player->camera->forward);
  Vec3_Copy(&player->camera->up, &world_up);
  return (char *)Vec3_Normalize(&player->camera->up);
}

int Player_UpdateDeath(Player *player) {
  int first_state;
  int second_state;

  if (Inventory_IsOutOfEve((Inventory *)&player->inventory) != 0) {
    first_state = TutorialBox_GetPageNumber(GetApp()->game->level->tutorial);
    if (first_state != 5) {
      second_state = TutorialBox_GetPageNumber(GetApp()->game->level->tutorial);
      if (second_state != 2) {
        return TutorialBox_Show(GetApp()->game->level->tutorial, 60, 2);
      }
      return second_state;
    }
    return first_state;
  }
  if (player->held_object != NULL) {
    AnimatedModel_PlayAnimationSlot(player->hand_model, 32, 0);
    AT(unsigned char, player->telekinesis, 87) = 2;
    Telekinesis_Use((int)player->telekinesis);
    player->is_grabbing = 1;
  }
  return 0;
}

void Player_UpdateFloorHeight(Player *player) { player->floor_height = player->camera->position.y - 0x30000; }

Player *Player_UpdateGrab(Player *player) {
  if (Inventory_IsOutOfEve((Inventory *)&player->inventory) == 0) {
    if (player->grab_timer <= 20) {
      player->grab_timer++;
    }
    if (player->held_object == NULL && AnimatedModel_IsAnimationFinished(player->hand_model, 1, 0) != 0) {
      StateMachine_ChangeStateById(player->hands, 1);
    } else {
      Player_PlayHandAnimation(player, (Enemy *)29, 1);
    }
    return NULL;
  }
  if ((TutorialBox_GetPageNumber(GetApp()->game->level->tutorial) != 5 &&
       TutorialBox_GetPageNumber(GetApp()->game->level->tutorial) != 2) ||
      GetApp()->game->level->tutorial->show_timer == 0) {
    TutorialBox_Show(GetApp()->game->level->tutorial, 60, 2);
  }
  return StateMachine_ChangeStateById(player->hands, 1);
}

void Player_UpdateHitAngle(Player *player, EventSender *unused_entity, int unused_value) {
  Vec3 to_attacker;
  Vec3 vector;
  Vec3 player_position;
  int facing_z;
  int attacker_x;
  int facing_x;
  int attacker_z;
  char *cosine;
  int side;
  Player *located_player;

  player->needs_axis_update = 0;
  player->hit_angle = NULL;
  VCALL(player->attacker, ENTITY_GET_POSITION)(&vector, player->attacker);
  located_player = player;
  VCALL(located_player, ENTITY_GET_POSITION)(&player_position, located_player);
  Vec3_Subtract(&to_attacker, &vector, &player_position);
  to_attacker.y = 0;
  Vec3_Normalize(&to_attacker);
  Entity_GetFacing(&vector, (Entity *)player);
  facing_z = vector.z;
  attacker_x = to_attacker.x;
  facing_x = vector.x;
  attacker_z = to_attacker.z;
  vector.y = 0;
  if (((facing_z >> 6) * (attacker_x >> 6) >> 10) * 64 - ((facing_x >> 6) * (attacker_z >> 6) >> 10) * 64 >= 0) {
    side = 1;
  } else {
    side = -1;
  }
  cosine = Vec3_Dot(&vector, &to_attacker);
  player->hit_angle = cosine;
  player->hit_angle = (char *)((int)ArcCos((int)cosine) * side);
}

int Player_UpdateIdleState(Player *player) {
  if (player->is_ammo_type_changed != 0) {
    StateMachine_ChangeStateById(player->hands, 3);
    player->is_ammo_type_changed = 0;
  }
  return 0;
}

CameraNode *Player_UpdateLooking(Player *player) {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  int index;
  App *app5;
  App *app6;
  App *app7;
  App *app8;
  CameraNode *pitch;
  Camera *camera;
  MethodOffsets *methods;
  int offset;
  App *app9;
  int is_down;
  int speed;
  CameraNode *down_pitch;
  Camera *down_camera;
  MethodOffsets *down_methods;
  int down_offset;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_4) == 0) {
    app2 = GetApp();
    if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_6) == 0) {
      app3 = GetApp();
      if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_UP) == 0) {
        app4 = GetApp();
        if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_DOWN) == 0) {
          if (player->is_look_key_held != 0) {
            player->is_look_key_held = 0;
            index = 0;
            do {
              *(unsigned char *)((int)player + index + 1000) = 3;
              index = (index + 1) & 255;
            } while (index < 7);
          }
          goto apply;
        }
      }
    }
  }
  player->is_look_key_held = 1;
apply:;
  app5 = GetApp();
  if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_4) != 0) {
    player->left_turn_ticks = (signed char)(player->left_turn_ticks + 1);
    app6 = GetApp();
    VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_SELECT);
    player->heading = (AnyData *)((int)player->heading + 0xa0000);
    return (CameraNode *)VCALL(player->camera, CAMERA_UPDATE_VIEW)(player->camera, -1310720);
  }
  player->left_turn_ticks = 0;
  app7 = GetApp();
  if (VCALL(app7->game->input, INPUT_IS_KEY_DOWN)(app7->game->input, KEY_6) != 0) {
    player->right_turn_ticks = (signed char)(player->right_turn_ticks + 1);
    player->heading = (AnyData *)((int)player->heading - 0xa0000);
    return (CameraNode *)VCALL(player->camera, CAMERA_UPDATE_VIEW)(player->camera, 0x140000);
  }
  player->right_turn_ticks = 0;
  app8 = GetApp();
  if (VCALL(app8->game->input, INPUT_IS_KEY_DOWN)(app8->game->input, KEY_UP) != 0 && player->aim_lock == NULL) {
    pitch = Camera_GetPitch(player->camera);
    if ((int)pitch > -1638400) {
      camera = player->camera;
      methods = camera->methods;
      offset = methods->remove;
      return (CameraNode *)((Function)(offset + (int)methods))(camera, -393216);
    }
    return pitch;
  }
  app9 = GetApp();
  is_down = VCALL(app9->game->input, INPUT_IS_KEY_DOWN)(app9->game->input, KEY_DOWN);
  if (is_down != 0) {
    if (player->aim_lock == NULL) {
      speed = 0x60000;
      down_pitch = Camera_GetPitch(player->camera);
      if ((int)down_pitch < 0x190000) {
        down_camera = player->camera;
        down_methods = down_camera->methods;
        down_offset = down_methods->remove;
        return (CameraNode *)((Function)(down_offset + (int)down_methods))(down_camera, speed);
      }
      return down_pitch;
    }
    return player->aim_lock;
  }
  return NULL;
}

int Player_UpdateMovement(Player *player) {
  App *app;
  App *app2;
  App *app3;
  App *app4;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_2) == 0) {
    app2 = GetApp();
    if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_8) == 0) {
      app3 = GetApp();
      if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_6) == 0) {
        app4 = GetApp();
        if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_4) == 0) {
          goto after_walk;
        }
      }
    }
  }
  Player_UpdateViewSlope(player);
after_walk:;
  if (player->control_mode == 1) {
    Player_UpdateWalking(player);
  }
  if (player->control_mode != 2 && player->control_mode != 3) {
    Player_UpdateLooking(player);
  }
  if (player->needs_axis_update != 0) {
    Player_UpdateCameraAxes(player);
  }
  return 1;
}

// Once a short delay has passed, shows the tip that is waiting for this level.
int Player_UpdatePendingTip(Player *player) {
  int timer;
  App *app;
  int weapon_name_four;
  App *app2;
  int weapon_name_three;
  int message;
  App *app3;
  int weapon_name_two;
  int weapon_name_one;
  signed char tip;
  int weapon_name_zero;
  TutorialBox *box;
  unsigned short first_page;
  unsigned short second_page;
  Vec3 *position;
  LevelView *level;
  int duration;

  if (player->is_tip_pending == 0) {
    return player->is_tip_pending;
  }
  timer = player->tip_timer + 1;
  player->tip_timer = timer;
  if (timer < player->tip_delay) {
    return timer;
  }
  player->tip_timer = 0;
  app = GetApp();
  switch (app->game->level_number) {
  default:
    return (int)&player->machine_gun;
  case 0:
    tip = player->pending_tip;
    if (tip != 50) {
      if (tip <= 50) {
        switch (tip) {
        case 14:
        check_zone:;
          position = player->position;
          level = GetApp()->game->level;
          if (position->x < level->tip_zone_min_x) {
            return (int)&level->unknown_90;
          }
          if (position->x > level->tip_zone_max_x) {
            return (int)&level->unknown_90;
          }
          if (position->y < level->tip_zone_min_y) {
            return (int)&level->unknown_90;
          }
          if (position->y > level->tip_zone_max_y) {
            return (int)&level->unknown_90;
          }
          if (position->z < level->tip_zone_min_z) {
            return (int)&level->unknown_90;
          }
          if (position->z > level->tip_zone_max_z) {
            return level->tip_zone_max_z;
          }
          if (player->height <= 0x30000) {
            return player->height;
          }
          message = GetApp()->game->level->tutorial->text_page + 12;
          duration = 30;
          box = GetApp()->game->level->tutorial;
          break;
        case 13:
          weapon_name_zero = (int)Player_CanStandUp(player);
          if (weapon_name_zero == 0) {
            return weapon_name_zero;
          }
          app2 = GetApp();
          box = app2->game->level->tutorial;
          message = 13;
        show_long:;
          duration = 60;
          break;
        default:
          return tip;
        }
      } else {
        switch (tip) {
        case 52:
          first_page = GetApp()->game->level->tutorial->text_page;
          TutorialBox_QueueTip(GetApp()->game->level->tutorial, (short)(first_page + 5));
          second_page = GetApp()->game->level->tutorial->text_page;
          TutorialBox_QueueTip(GetApp()->game->level->tutorial, (short)(second_page + 6));
          goto check_zone;
        case 51:
          message = GetApp()->game->level->tutorial->text_page + 3;
          app3 = GetApp();
          box = app3->game->level->tutorial;
          goto show_long;
        default:
          return tip;
        }
      }
    } else {
      if (player->wrench->unknown_5b != 0) {
        return player->wrench->unknown_5b;
      }
      message = GetApp()->game->level->tutorial->text_page + 1;
      app3 = GetApp();
      box = app3->game->level->tutorial;
      goto show_long;
    }
    break;
  case 1:
    switch (player->pending_tip) {
    case 53:
      message = GetApp()->game->level->tutorial->text_page;
      app3 = GetApp();
      box = app3->game->level->tutorial;
      break;
    case 13:
      weapon_name_one = (int)Player_CanStandUp(player);
      if (weapon_name_one == 0) {
        return weapon_name_one;
      }
      app2 = GetApp();
      box = app2->game->level->tutorial;
      message = 13;
      break;
    default:
      return player->pending_tip;
    }
    goto show_long;
  case 2:
    if (player->pending_tip != 13) {
      return player->pending_tip;
    }
    weapon_name_two = (int)Player_CanStandUp(player);
    if (weapon_name_two == 0) {
      return weapon_name_two;
    }
    app2 = GetApp();
    box = app2->game->level->tutorial;
    message = 13;
    goto show_long;
  case 3:
    switch (player->pending_tip) {
    case 13:
      weapon_name_three = (int)Player_CanStandUp(player);
      if (weapon_name_three == 0) {
        return weapon_name_three;
      }
      app2 = GetApp();
      box = app2->game->level->tutorial;
      message = 13;
      break;
    case 1:
      message = GetApp()->game->level->tutorial->text_page;
      app3 = GetApp();
      box = app3->game->level->tutorial;
      break;
    case 2:
      message = GetApp()->game->level->tutorial->text_page + 1;
      app3 = GetApp();
      box = app3->game->level->tutorial;
      break;
    default:
      return player->pending_tip;
    }
    goto show_long;
  case 4:
    switch (player->pending_tip) {
    case 13:
      break;
    case 1:
      return player->pending_tip;
    default:
      return player->pending_tip;
    }
    weapon_name_four = (int)Player_CanStandUp(player);
    if (weapon_name_four == 0) {
      return weapon_name_four;
    }
    app2 = GetApp();
    box = app2->game->level->tutorial;
    message = 13;
    goto show_long;
  }
  return TutorialBox_Show(box, duration, message);
}

// Jolts the view from side to side for a few frames.
void Player_UpdateViewShake(Player *player) {
  Vec3 position_x;
  Vec3 position_y;
  Vec3 position_z;
  unsigned int step;
  signed char is_early;
  Camera *camera;
  int right_x;
  int right_z;
  int last_z;
  int last_y;
  int sideways_z;
  int strength;
  int offset_x;
  int base_z;
  int base_y;
  Camera *shaken_camera;
  int eye_height;

  step = (player->shake_step + 1) & 255;
  player->shake_step = (signed char)(player->shake_step + 1);
  if (step >= 1) {
    is_early = step < 2;
    camera = player->camera;
    strength = 156;
    if (!(!is_early && step >= 3)) {
    shake_right:;
      sideways_z = camera->right_2.z;
      offset_x = ((camera->right_2.x >> 6) * strength >> 10) * 64;
    apply_shake:;
      Camera_GetPosition(&position_z, (PlayerCamera *)player->camera);
      base_z = position_z.z;
      Camera_GetPosition(&position_y, (PlayerCamera *)player->camera);
      base_y = position_y.y;
      Camera_GetPosition(&position_x, (PlayerCamera *)player->camera);
      PlayerCamera_SetPosition((PlayerCamera *)player->camera, position_x.x + offset_x, base_y,
                               base_z + ((sideways_z >> 6) * strength >> 10) * 64);
      switch (player->shake_step) {
      case 1:
      case 2:
      case 5:
      case 6:
        shaken_camera = player->camera;
        eye_height = shaken_camera->eye_offset.y + 30000;
        break;
      default:
        shaken_camera = player->camera;
        eye_height = shaken_camera->eye_offset.y - 30000;
        break;
      }
    } else {
      if (step >= 4) {
        if (step >= 5) {
          if (step >= 6) {
            strength = 578;
            if (step >= 7) {
              if (step >= 8) {
                right_x = camera->right_2.x;
                right_z = camera->right_2.z;
                Camera_GetPosition(&position_z, (PlayerCamera *)player->camera);
                last_z = position_z.z;
                Camera_GetPosition(&position_y, (PlayerCamera *)player->camera);
                last_y = position_y.y;
                Camera_GetPosition(&position_x, (PlayerCamera *)player->camera);
                PlayerCamera_SetPosition((PlayerCamera *)player->camera,
                                         position_x.x + (578 * (right_x >> 6) >> 10) * 64, last_y,
                                         last_z + (578 * (right_z >> 6) >> 10) * 64);
                player->shake_step = 0;
                shaken_camera = player->camera;
                eye_height = shaken_camera->eye_offset.y - 30000;
              } else {
                goto shake_right;
              }
              goto set_height;
            }
          }
        }
      }
      offset_x = ((-camera->right_2.x >> 6) * strength >> 10) * 64;
      sideways_z = -camera->right_2.z;
      goto apply_shake;
    }
  } else {
    shaken_camera = player->camera;
    eye_height = shaken_camera->eye_offset.y - 30000;
  }
set_height:;
  shaken_camera->eye_offset.y = eye_height;
}

void Player_UpdateViewSlope(Player *player) {
  Vec3 side;
  Vec3 direction;
  Vec3 forward;
  int floor_change;
  int forward_slope;
  int slope_difference;
  int up_y;
  int up_z;
  int up_x;
  int down_y;
  int down_z;
  int down_x;

  floor_change = player->floor_normal.y - player->previous_floor_normal.y;
  if (player->is_turning_view == 0 && (floor_change > 1000 || floor_change < -1000)) {
    player->is_turn_starting = 1;
    player->is_turning_view = 1;
  }
  if (player->is_turning_view != 0) {
    Player_AlignViewToFloor(player, 0);
    return;
  }
  Camera_GetDirection(&direction, player->camera);
  Vec3_Cross(&side, &player->floor_normal, &direction);
  Vec3_Cross(&direction, &player->floor_normal, &side);
  Vec3_Normalize(&direction);
  Camera_GetDirection(&forward, player->camera);
  forward_slope = AbsInt(forward.y);
  slope_difference = forward_slope - AbsInt(direction.y);
  if (slope_difference < 0) {
    slope_difference = -slope_difference;
  }
  if (slope_difference > 8000) {
    up_y = -direction.y;
    if (up_y < 15000 && -direction.y >= 0) {
      up_z = direction.z;
      up_x = direction.x;
      Camera_SetForward(player->camera, -up_x, up_y, -up_z);
    }
    down_y = -direction.y;
    if (down_y > -15000 && down_y <= 0) {
      down_z = direction.z;
      down_x = direction.x;
      Camera_SetForward(player->camera, -down_x, down_y, -down_z);
    }
  }
  Camera_UpdateAxes(player->camera, 2);
}

void Player_UpdateWalking(Player *player) {
  Vec3 step;
  Vec3 moved;
  App *app;
  App *app2;
  App *app3;
  Camera *camera;
  App *app4;
  int speed;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_2) != 0 || player->forced_movement == 1 ||
      player->forced_movement == 5) {
    Camera_MoveForward(player->camera, 0x4f2c0);
    Player_UpdateViewShake(player);
    if (player->forced_movement == 0) {
      return;
    }
    player->forced_movement = 0;
  } else {
    app2 = GetApp();
    if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_8) != 0 || player->forced_movement == 2 ||
        player->forced_movement == 5) {
      Camera_MoveForward(player->camera, -262144);
      if (player->forced_movement != 5) {
        Player_UpdateViewShake(player);
        if (player->forced_movement == 0) {
          return;
        }
      }
      player->forced_movement = 0;
    } else {
      player->shake_step = 0;
      player->camera->eye_offset.y = player->height;
      app3 = GetApp();
      if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_7) != 0) {
        camera = player->camera;
        speed = -393216;
      } else {
        app4 = GetApp();
        if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_9) == 0) {
          return;
        }
        camera = player->camera;
        speed = 0x60000;
      }
      Vec3_Scale(&step, &camera->right_2, speed);
      Vec3_Add(&moved, &camera->position, &step);
      Vec3_Copy(&camera->position, &moved);
    }
  }
}

void Player_UpdateWeapons(Player *player) {
  unsigned int index;
  Weapon *weapon;
  MethodOffsets2 *method_table;
  int method_offset;

  index = 1;
  do {
    weapon = (Weapon *)*(int *)((int)player + index * 4 + 504);
    if (weapon != NULL) {
      method_table = (MethodOffsets2 *)weapon->methods;
      method_offset = method_table->method_offset_3;
      ((Function)(method_offset + (int)method_table))(weapon);
    }
    index = (index + 1) & 255;
  } while (index < 5);
}

int Player_UseEveHypo(int *player) {
  BrewHelpers *helpers;
  int amount;

  if (Player_TakeEveHypo((PlayerView22 *)player) != 0) {
    helpers = GET_HELPER();
    if (GetApp()->game->level->has_eve_upgrade != 0) {
      amount = helpers->GetAppInstance()->game->level->values->unknown_e4;
    } else {
      amount = helpers->GetAppInstance()->game->level->values->unknown_e3;
    }
    Player_AddEve((PlayerView5 *)player, amount);
  }
  return 0;
}

int Player_UseMedKit(int *player) {
  int base_amount;
  App *app;
  int amount;

  if (GetApp()->game->level->has_health_upgrade != 0) {
    if (Player_TakeMedKit((PlayerView5 *)player) == 0) {
      return 0;
    }
    if (GetApp()->game->level->player->has_medical_expert != 0) {
      base_amount = GetApp()->game->level->values->unknown_e2;
      app = GetApp();
      amount = base_amount + app->game->level->values->unknown_dc;
    } else {
      amount = GetApp()->game->level->values->unknown_e2;
    }
  heal:;
    Player_ChangeHealth((PlayerView4 *)player, amount, 0);
  } else {
    if (Player_TakeMedKit((PlayerView5 *)player) == 0) {
      return 0;
    }
    if (GetApp()->game->level->player->has_medical_expert != 0) {
      base_amount = GetApp()->game->level->values->unknown_e1;
      app = GetApp();
      amount = base_amount + app->game->level->values->unknown_dc;
    } else {
      amount = GetApp()->game->level->values->unknown_e1;
    }
    goto heal;
  }
  return 0;
}

int Player_WaitForAnimationEnd(Player *player) {
  if (Inventory_IsOutOfEve((Inventory *)&player->inventory) == 0 &&
      AnimatedModel_IsAnimationFinished(player->hand_model, 1, 0) != 0) {
    StateMachine_ChangeStateById(player->hands, 1);
  }
  return 0;
}

Quad *Player_Destroy(Player *player, int should_free) {
  unsigned int index;
  SlotEntry *state_slot;
  NewState *hand_state;
  unsigned int weapon_index;
  SlotEntry *weapon_slot;
  Weapon *weapon;
  Quad *result;
  NewState *deleted_state;
  Weapon *deleted_weapon;

  player->methods = (int)Player_methods;
  player->inventory = (int)table_18;
  if (player->camera != NULL) {
    VCALL(player->camera, CAMERA_DESTROY)(player->camera, 1);
    player->camera = NULL;
  }
  if (player->hand_model != NULL) {
    VCALL(player->hand_model, MODEL_DESTROY)(player->hand_model, 1);
    player->hand_model = NULL;
  }
  if (player->hands != NULL) {
    VCALL(player->hands, ENTITY_DESTROY)(player->hands, 1);
    player->hands = NULL;
  }
  index = 0;
  do {
    state_slot = (SlotEntry *)((int)player + index * 4);
    hand_state = state_slot->new_state;
    if (hand_state != NULL) {
      deleted_state = hand_state;
      VCALL(deleted_state, OBJECT_DESTROY)(deleted_state, 1);
      state_slot->new_state = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 10);
  weapon_index = 0;
  do {
    weapon_slot = (SlotEntry *)((int)player + weapon_index * 4);
    weapon = weapon_slot->weapon;
    if (weapon != NULL) {
      deleted_weapon = weapon;
      VCALL(deleted_weapon, WEAPON_DESTROY)(deleted_weapon, 1);
      weapon_slot->weapon = NULL;
    }
    weapon_index = (weapon_index + 1) & 255;
  } while (weapon_index < 5);
  if (player->electrobolt != NULL) {
    VCALL(player->electrobolt, OBJECT_DESTROY)(player->electrobolt, 1);
    player->electrobolt = NULL;
  }
  if (player->incinerate != NULL) {
    VCALL(player->incinerate, OBJECT_DESTROY)(player->incinerate, 1);
    player->incinerate = NULL;
  }
  if (player->telekinesis != NULL) {
    VCALL(player->telekinesis, OBJECT_DESTROY)(player->telekinesis, 1);
    player->telekinesis = NULL;
  }
  if (player->weapon_wheel != NULL) {
    WeaponWheel_Destroy(player->weapon_wheel, 1);
    player->weapon_wheel = NULL;
  }
  if (player->ammo_panel != NULL) {
    AmmoPanel_Destroy(player->ammo_panel, 1);
    player->ammo_panel = NULL;
  }
  if (player->hud_images != NULL) {
    EffectSprites_Destroy(player->hud_images, 1);
    player->hud_images = NULL;
  }
  if (player->guide_arrow != NULL) {
    GuideArrow_Destroy(player->guide_arrow, 1);
    player->guide_arrow = NULL;
  }
  GeneSlots_Destroy((GeneSlots *)&player->inventory, 0);
  result = EntityBase_Destroy((EntityBase *)player, 0);
  if (should_free != 0) {
    return (Quad *)operator_delete((int)player);
  }
  return result;
}

int Inventory_AddAdam(Inventory *inventory, int amount) {
  int total;

  if (inventory->adam >= 500) {
    return 0;
  }
  total = inventory->adam + amount;
  inventory->previous_adam = inventory->adam;
  inventory->adam = total;
  if ((short)total > 500) {
    inventory->adam = 500;
  }
  return 1;
}

int Inventory_AddDollars(Inventory *inventory, int amount) {
  short old_dollars;
  int total;
  unsigned short gain;

  gain = (short)amount;
  old_dollars = inventory->dollars;
  if (amount == 0) {
    gain = 1;
  }
  if (old_dollars >= 500) {
    inventory->previous_dollars = old_dollars;
    return 0;
  }
  total = old_dollars + gain;
  inventory->previous_dollars = old_dollars;
  inventory->dollars = total;
  if ((short)total > 500) {
    inventory->dollars = 500;
  }
  return 1;
}

int Inventory_AddEveHypo(Inventory *inventory) {
  unsigned char max_hypos;
  short hypos;

  max_hypos = GetApp()->game->level->values->max_eve_hypos;
  hypos = inventory->eve_hypos;
  if (max_hypos <= hypos) {
    return 0;
  }
  inventory->eve_hypos = hypos + 1;
  return 1;
}

int Inventory_AddFirstAidKit(Inventory *inventory) {
  unsigned char max_kits;
  short kits;

  max_kits = GetApp()->game->level->values->max_first_aid_kits;
  kits = inventory->first_aid_kits;
  if (max_kits <= kits) {
    return 0;
  }
  inventory->first_aid_kits = kits + 1;
  return 1;
}

int Inventory_IsOutOfEve(Inventory *inventory) {
  if (GetApp()->game->level->values->plasmid_eve_cost > inventory->eve && inventory->eve_hypos <= 0) {
    return 1;
  }
  return 0;
}

int Inventory_SpendDollars(Inventory *inventory, int cost) {
  int remaining;

  remaining = inventory->dollars - cost;
  if (remaining >= 0) {
    inventory->dollars = remaining;
    inventory->previous_dollars = remaining;
    return 1;
  }
  return 0;
}

void PlayerStats_ApplyUpgrades(Stats *stats) {
  short current;

  if (GetApp()->game->level->has_health_upgrade != 0) {
    stats->unknown_c = 105;
  } else {
    stats->unknown_c = 70;
  }
  current = stats->current;
  if (GetApp()->game->level->has_eve_upgrade != 0) {
    if (current < 105) {
      stats->current = 105;
    }
  } else if (current < 70) {
    stats->current = 70;
  }
}

int PlayerStats_Get(int stats, unsigned int stat) {
  BrewHelpers *helpers;
  App *app;

  helpers = GET_HELPER();
  switch (stat) {
  default:
    return stats;
  case 0:
    return helpers->GetAppInstance()->game->level->values->max_health;
  case 1:
    return helpers->GetAppInstance()->game->level->values->max_health_upgraded;
  case 2:
    app = helpers->GetAppInstance();
    break;
  case 3:
    app = helpers->GetAppInstance();
    break;
  case 4:
    return AT(short, stats, 10);
  case 5:
    return AT(short, stats, 12);
  }
  return *(unsigned char *)&app->game->level->values->max_first_aid_kits;
}

int Item_Spend(Item *item, int amount, int unused) {
  int remaining;

  remaining = item->adam - amount;
  if (remaining >= 0) {
    item->adam = remaining;
    item->remaining = remaining;
    return 1;
  }
  return 0;
}
