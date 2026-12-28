// The player: moving, aiming, attacking, using things and getting hurt.

#include "bioshock.h"

Player::Player(char *name) : Entity(name) {
  Vec3 up;
  Vec3 *floor_normal;
  Vec3 *previous_floor_normal;
  PlayerCamera *camera;
  GeneBankScreen *slot_screen;

  AT(int, this, 320) = (int)table_18;
  floor_normal = &this->floor_normal;
  previous_floor_normal = &this->previous_floor_normal;
  is_auto_aim_on = 1;
  GetApp()->game->engine->log->Print((char *)empty_text3, 1);
  is_active = 1;
  GetApp()->game->engine->log->Print((char *)empty_text3, 1);
  CreateHands();
  GetApp()->game->engine->log->Print((char *)empty_text3, 1);
  CreateCamera();
  camera = this->camera;
  position = &camera->position;
  facing = &camera->forward;
  right = (Vec3 *)((int)camera + 244);
  GetApp()->game->engine->log->Print((char *)empty_text3, 1);
  GetApp()->game->engine->log->Print((char *)empty_text3, 1);
  CreateStateMachine();
  if (GetApp()->game->level->slot_screen == NULL) {
    slot_screen = new GeneBankScreen(this);
    GetApp()->game->level->slot_screen = slot_screen;
  }
  GetApp()->game->engine->log->Print((char *)empty_text3, 1);
  CreateArsenal();
  ((Steinman *)this)->SetPreviousPosition(position);
  radius = 0x50000;
  sector = 65535;
  unknown_134 = 0;
  is_walking = 0;
  GetApp()->game->engine->log->Print((char *)empty_text3, 1);
  loot_target = NULL;
  aim_lock = NULL;
  up.y = 0x10000;
  up.x = 0;
  up.z = 0;
  floor_normal->Copy2(&up);
  previous_floor_normal->Copy2(floor_normal);
  CreateAttachments();
  hands->ChangeStateById(1);
  unknown_274 = 0;
  is_active = 1;
  is_ammo_type_changed = 0;
  needs_axis_update = 1;
  is_look_key_held = 1;
  tip_delay = 360;
  is_tip_pending = 0;
  tip_timer = 0;
  *(unsigned char *)&pending_tip = 255;
  use_target = NULL;
  is_controls_locked = 0;
  is_active_2 = 1;
  forced_movement = 0;
  low_health_timer = 0;
  shock_hit_count = 0;
  unknown_1f0 = 32768;
  unknown_1f4 = 0x3200000;
}

// Gives the player the weapons and plasmids that belong to this level.
void Player::CreateArsenal() {
  App *app;
  Incinerate *helpers;
  Telekinesis *helpers2;
  Electrobolt *helpers3;
  App *app2;
  Model *plasmid_model;
  unsigned int slot;
  SlotEntry *slot_entry;
  Weapon *weapon;
  Level *level_number;
  Gun *weapon_to_take;
  unsigned short *tonic_count;
  Gun *last_weapon;
  unsigned short *second_tonic_count;
  unsigned short *third_tonic_count;
  Incinerate *helpers4;
  Telekinesis *helpers5;
  Electrobolt *helpers6;
  Weapon *initialised_weapon;

  hud_images = new EffectSprites();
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
    helpers = new Incinerate();
    incinerate = helpers;
    helpers4 = helpers;
    helpers4->Load();
    helpers2 = new Telekinesis();
    telekinesis = helpers2;
    helpers5 = helpers2;
    helpers5->Load();
  case 0:
  case 1:
    helpers3 = new Electrobolt();
    electrobolt = helpers3;
    helpers6 = helpers3;
    helpers6->Load();
    break;
  }
  app2 = GetApp();
  switch (app2->game->level_number) {
  default:
    break;
  case 4:
  case 5:
  case 6:
    grenade_launcher = new GrenadeLauncher();
  case 2:
  case 3:
    shotgun = new Shotgun();
    if (GetApp()->game->level_number == 3) {
      plasmid_model = new Model(GetApp()->game->engine);
      cutscene_plasmid_model = plasmid_model;
      Model_Load((ModelView *)plasmid_model, "tennenbaum_cut_scene_plasmid.m3d");
      cutscene_plasmid_model->SetScale(0, 0, 0);
      cutscene_plasmid_model->SetRotation(0, 0, 0);
      hand_model->AttachToBone(hand_model->GetBone(0), (Attachment *)cutscene_plasmid_model, 32);
    }
    machine_gun = new MachineGun();
  case 1:
    pistol = new Pistol();
  case 0:
    wrench = new Wrench();
    break;
  }
  GetApp()->game->engine->log->Print((char *)empty_text3, 1);
  slot = 0;
  do {
    slot_entry = (SlotEntry *)((int)this + slot * 4);
    weapon = slot_entry->weapon;
    if (weapon != NULL) {
      initialised_weapon = weapon;
      initialised_weapon->Load();
      slot_entry->weapon->AttachToHand(this);
    }
    slot = (slot + 1) & 255;
  } while (slot < 5);
  plasmid_index = 0;
  weapon_index = 0;
  active_hand = 0;
  pending_index = 0;
  pending_hand = 1;
  if (GetApp()->game->level_number != 0) {
    level_number = (Level *)GetApp()->game->level_number;
    if (level_number != NULL) {
      if ((int)level_number == 1) {
        active_hand = 1;
        electrobolt->is_owned = 1;
        wrench->is_owned = 1;
        weapon_to_take = pistol;
        weapon_to_take->is_owned = 0;
      } else if ((int)level_number != 2) {
        active_hand = 1;
        electrobolt->is_owned = 1;
        tonic_count = (unsigned short *)&(*inventory.tonic_list)->max_value;
        *(short *)tonic_count = *tonic_count + 1;
        *(*inventory.tonic_list)->tonic_id = 17;
        if ((int)level_number == 3) {
          incinerate->is_owned = 0;
          telekinesis->is_owned = 0;
          wrench->is_owned = 1;
          pistol->is_owned = 1;
          last_weapon = machine_gun;
        } else {
          second_tonic_count = (unsigned short *)&(*inventory.tonic_list)->max_value;
          *(short *)second_tonic_count = *second_tonic_count + 1;
          (*inventory.tonic_list)->tonic_id[1] = 18;
          if (GetApp()->game->level->slot_screen != NULL) {
            GetApp()->game->level->slot_screen->AddItem(0, 19);
          }
          incinerate->is_owned = 1;
          telekinesis->is_owned = 0;
          wrench->is_owned = 1;
          pistol->is_owned = 1;
          machine_gun->is_owned = 1;
          last_weapon = shotgun;
        }
        last_weapon->is_owned = 1;
      } else {
        active_hand = 1;
        electrobolt->is_owned = 1;
        third_tonic_count = (unsigned short *)&(*inventory.tonic_list)->max_value;
        *(short *)third_tonic_count = *third_tonic_count + 1;
        *(*inventory.tonic_list)->tonic_id = 17;
        wrench->is_owned = 1;
        pistol->is_owned = 1;
        weapon_to_take = machine_gun;
        weapon_to_take->is_owned = 0;
      }
    }
  }
  swing_count = 0;
}

void Player::CreateAttachments() {
  weapon_wheel = new WeaponWheel(this);
  ammo_panel = new AmmoPanel(this);
}

void Player::CreateCamera() {
  PlayerCamera *camera;
  PlayerCamera *new_camera;
  App *app;
  int height;
  App *app2;

  camera = (PlayerCamera *)(Camera *)new PlayerCamera(GetApp()->game->engine);
  this->camera = camera;
  camera->SetPosition(0, 0, 0);
  this->camera->SetRotation(0, 0, 0);
  new_camera = this->camera;
  app = GetApp();
  height = app->game->renderer->GetHeight();
  app2 = GetApp();
  VCALL(new_camera, CAMERA_SET_PERSPECTIVE)(new_camera, app2->game->renderer->GetWidth() * 0x10000, height * 0x10000,
                                            0x3c0000, 32768, 0x3200000);
}

int Player::CreateHands() {
  GetApp()->game->engine->log->Print((char *)empty_text3, 1);
  hand_model = new AnimatedModel(GetApp()->game->engine);
  GetApp()->game->engine->log->Print((char *)empty_text3, 1);
  hand_model->Load("hand_alert.m3d");
  PlaceHandModel(1);
  GetApp()->game->engine->log->Print((char *)empty_text3, 1);
  LoadHandAnimations();
  heading = NULL;
  height = 0x90000;
  control_mode = 1;
  return 1;
}

// Sets up what the hands can be doing and how one leads to another.
int Player::CreateStateMachine() {
  StateTable **state_table;
  PlayerStateMachine *machine;
  PlayerState *new_state;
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

  GetApp()->game->engine->log->Print((char *)empty_text3, 1);
  state_table = &this->state_table;
  machine = (PlayerStateMachine *)(Player *)operator new(20);
  if (machine != NULL) {
    machine->unknown_0 = (int)StateMachine_methods;
    machine->owner = this;
    machine->current_state = (LittleSister *)(Function)0;
    machine->states = (LittleSister **)(int)state_table;
    machine->previous_state = (LittleSister *)(Function)0;
  }
  hands = machine;
  index = 0;
  do {
    new_state = (PlayerState *)operator new(188);
    if (new_state != NULL) {
      new_state->unknown_0 = (int)State_methods;
      new_state->index = (signed char)index;
      new_state->player = this;
      new_state->unknown_b4 = 0;
    }
    *(int *)((int)this + index * 4 + 452) = (int)new_state;
    index = (index + 1) & 255;
  } while (index < 10);
  equip_state = this->idle_state;
  equip_state->unknown_8 = (int)Player_EnterIdleState;
  equip_state->attack_handlers = (int)Player_UpdateIdleState;
  equip_state->unknown_10 = (int)Player_LeaveState;
  attack_state = this->attack_state;
  attack_state->unknown_8 = (int)Player_EnterAttackState;
  attack_handlers = (AttackHandlers *)&attack_state->attack_handlers;
  attack_handlers->unknown_0 = (int)Player_UpdateAttack;
  attack_handlers->unknown_4 = (int)Player_LeaveState;
  cast_state = state_4;
  cast_state->unknown_8 = (int)Trigger_SetLevelFlag;
  cast_handlers = (CastHandlers *)&cast_state->cast_handlers;
  cast_handlers->unknown_0 = (int)Player_UpdateCasting;
  cast_handlers->unknown_4 = (int)Player_LeaveState;
  grab_state = this->grab_state;
  grab_state->unknown_8 = (int)Player_StartGrab;
  grab_handlers = (GrabHandlers *)((int)grab_state + 12);
  grab_handlers->unknown_0 = (int)Player_UpdateGrab;
  grab_handlers->unknown_4 = (int)Player_LeaveState;
  lower_state = this->lower_state;
  lower_state->unknown_8 = (int)Player_StartLowering;
  lower_state->attack_handlers = (int)Player_LeaveState;
  lower_state->unknown_10 = (int)Player_OnWeaponHidden;
  raise_state = this->raise_state;
  raise_state->unknown_8 = (int)Player_StartRaising;
  raise_state->attack_handlers = (int)Player_LeaveState;
  raise_state->unknown_10 = (int)Player_LeaveRaise;
  throw_state = this->throw_state;
  throw_state->unknown_8 = (int)Player_UpdateDeath;
  throw_handlers = (ThrowHandlers *)((int)throw_state + 12);
  throw_handlers->unknown_0 = (int)Player_WaitForAnimationEnd;
  throw_handlers->unknown_4 = (int)Player_LeaveState;
  reload_state = this->reload_state;
  reload_state->unknown_8 = (int)Player_StartAttackAnimation;
  reload_state->attack_handlers = (int)Player_LeaveState;
  reload_state->unknown_10 = (int)Player_LeaveReloadState;
  first_state = this->state_table;
  first_state->unknown_8 = (int)Player_EnterGrenadeMode;
  first_handlers = (FirstHandlers *)((int)first_state + 12);
  first_handlers->unknown_0 = (int)Enemy_ResumeStateAfterAnimation;
  first_handlers->unknown_4 = (int)Player_LeaveState;
  idle_state = state_5;
  idle_state->unknown_8 = (int)Player_SwitchToWeapon;
  idle_state->cast_handlers = (int)Player_FinishSwitchWeapon;
  idle_state->unknown_10 = (int)Enemy_FireDeathTrigger;
  PlayerState_AddTransition(this->attack_state, (int)Player_IsAnimationFinished, this->idle_state);
  PlayerState_AddTransition(this->lower_state, (int)LittleSister_IsActionFinished, this->raise_state);
  PlayerState_AddTransition(this->raise_state, (int)LittleSister_IsActionFinished, this->idle_state);
  PlayerState_AddTransition(this->reload_state, (int)Player_IsAnimationFinished, this->idle_state);
  unknown_290 = 8;
  return 8;
}

Level *GeneSlots::AddEve(int amount) {
  BrewHelpers *helpers;
  unsigned short eve_hypos;
  App *app;
  App *app2;
  Entity *trigger;
  Entity *tubes;
  int message_id;
  int unused;
  int unused2;

  eve = *(unsigned short *)&eve + amount;
  helpers = (BrewHelpers *)GET_HELPER();
  if (GetApp()->game->level->has_eve_upgrade != 0) {
    if (helpers->GetAppInstance()->game->level->values->max_eve_upgraded < eve) {
      ClampEve();
    }
  } else if (helpers->GetAppInstance()->game->level->values->max_eve < eve) {
    ClampEve();
  }
  if (eve <= 23) {
    eve_hypos = eve_hypo_count;
    if (eve_hypos == 0) {
      app = GetApp();
      if (app->game->level_number == 0) {
        app2 = GetApp();
        if (app2->game->level->level_view != 0) {
          trigger = GetApp()->game->FindEntityByName("zTRIGGER_18");
          if (trigger != NULL) {
            unused = 0;
            message_id = 38;
            SendEntityEvent((int)GetApp()->game->dispatcher, trigger, trigger, 0, 38, NULL);
          }
          tubes = GetApp()->game->FindEntityByName("Prop_Pnemo_Tubes_1");
          if (tubes != NULL) {
            return tubes->SetupTutorialLoot(message_id, unused, unused2);
          }
          return NULL;
        }
        return (Level *)app2->game->level->level_view;
      }
      return (Level *)app->game->level_number;
    }
    return (Level *)eve_hypos;
  }
  return (Level *)eve;
}

// Smoothly swings the view round until it sits level with the floor.
void Player::AlignViewToFloor(int unused) {
  Vec3 vector;
  Vec3 sum;
  Vec3 *up_axis;
  int progress;
  int step;
  char *direction_x;
  int direction_y;
  char *direction_z;
  PlayerCamera *camera;
  char *old_x;

  if (is_turn_starting != 0) {
    vector.GetDirection(this->camera);
    ((Vec3 *)&turn_from_x)->Copy2(&vector);
    up_axis = &this->camera->up;
    vector.x = up_axis->x;
    vector.y = up_axis->y;
    vector.z = up_axis->z;
    turn_up_axis.Copy2(&vector);
    sum.GetDirection(this->camera);
    vector.Cross(&floor_normal, &sum);
    sum.Cross(&floor_normal, &vector);
    sum.Normalize();
    turn_to_x = -sum.x;
    turn_to_y = -sum.y;
    turn_to_z = -sum.z;
    turn_floor_normal.Copy2(&floor_normal);
    turn_progress = 0;
    is_turn_starting = 0;
  next_step:;
    progress = turn_progress + 16384;
    turn_progress = progress;
    step = progress >> 6;
    direction_x = (char *)((int)turn_from_x + (((turn_to_x - (int)turn_from_x) >> 6) * step >> 10) * 64);
    turn_x = direction_x;
    direction_y = (int)turn_from_y + (((turn_to_y - (int)turn_from_y) >> 6) * step >> 10) * 64;
    turn_y = direction_y;
    direction_z = (char *)((int)turn_from_z + (((turn_to_z - (int)turn_from_z) >> 6) * step >> 10) * 64);
    turn_z = direction_z;
    if (direction_y < 15000) {
      if (direction_y > 0) {
        ((Camera *)this->camera)->SetForward((int)direction_x, direction_y, (int)direction_z);
      }
      if (turn_y < 0 && turn_y > -15000) {
        camera = this->camera;
        old_x = turn_x;
        ((Camera *)camera)->SetForward((int)old_x, turn_y, (int)turn_z);
      }
    }
    ((Camera *)this->camera)->UpdateAxes(2);
  } else if (turn_progress < 0x10000) {
    goto next_step;
  }
  if (turn_progress > 65530) {
    is_turning_view = 0;
  }
}

int Player::ApplyVelocity() {
  Vec3 vector;

  vector.Add(&move_velocity, position);
  position->Copy2(&vector);
  vector.x = 0;
  vector.y = 0;
  vector.z = 0;
  move_velocity.Copy2(&vector);
  return 1;
}

// Picks the closest enemy near the crosshair and turns the view onto it.
CameraNode *Player::AutoAim() {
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
  for (; *(unsigned int *)&(*(PendingSectorList *)&GetApp()->game->list_6).count > index; index++) {
    slot = (Slot14 *)&(*(PendingSectorList *)&GetApp()->game->list_6).items[index];
    entity = slot->moved_candidate;
    located_entity = entity;
    GET_POSITION(located_entity, &offset);
    target_position.Copy2(&offset);
    target_position.y += entity->unknown_90;
    if (entity->unknown_7c != 0 && entity->unknown_78 == 0 && entity->unknown_74 != 0) {
      target_distance = (int)GetApp()->game->level->collision->tree->GetDistance(position, &target_position);
      type = entity->type;
      max_distance = 0xfa0000;
      if (active_hand == 1 && weapon_index == 0) {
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
        GET_POSITION(checked_entity, &direction);
        offset.Subtract(&direction, position);
        offset.x >>= 8;
        offset.z >>= 8;
        Entity_GetFacing(&direction, this);
        offset.y = 0;
        direction.y = 0;
        offset.Normalize();
        direction.Normalize();
        if ((int)ArcCos((int)offset.Dot(&direction)) >> 16 < max_angle) {
          app = GetApp();
          eye_position.Add(&app->game->level->camera->position, (Vec3 *)((int)app->game->level->camera + 256));
          camera_position.Copy2(&eye_position);
          if (GetApp()->game->level->collision->tree->HasLineOfSight(&camera_position, (Target3 *)entity) != 0) {
            if (left_turn_ticks == 0 || left_turn_ticks >= 6) {
              if (right_turn_ticks == 0 || right_turn_ticks >= 6) {
                goto add_candidate;
              }
            }
            if ((int)aim_target == (int)entity) {
              if (left_turn_ticks <= 2) {
                right_ticks = *(signed char *)&right_turn_ticks;
                if (right_ticks <= 2) {
                  return NULL;
                }
              }
            no_target:;
              aim_target = NULL;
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
  aim_target = target;
  aimed_target = target;
  GET_POSITION(aimed_target, &direction);
  target_position.Copy2(&direction);
  switch (aim_target->unknown_4) {
  case 2:
  case 6:
  case 10:
  case 14:
  case 15:
  case 16:
    target_y = target_position.y;
    target_height = height;
    target_position.y = target_y + target_height;
    break;
  }
  if (*(unsigned char *)&aim_target->unknown_4 == 30 && GetApp()->game->level_number == 0) {
    variant = aim_target->unknown_158;
    if (variant == 1) {
      raised_y = target_position.y;
      target_position.y = raised_y + 0x70000;
    }
  }
  direction.Subtract(&target_position, &camera_position);
  offset.Copy2(&direction);
  offset.Normalize();
  ((Camera *)camera)->SetForward(offset.x, offset.y, offset.z);
  ((Camera *)camera)->UpdateAxes(1);
  helpers = (BrewHelpers *)GET_HELPER();
  if (left_turn_ticks != 0) {
    game = helpers->GetAppInstance()->game;
    turn_key = KEY_4;
  } else {
    game = helpers->GetAppInstance()->game;
    turn_key = KEY_6;
  }
  game->QueueKeyRelease(turn_key);
  return (CameraNode *)1;
}

Gun **Player::CanStandUp() {
  Vec3 from;
  Vec3 to;
  int hit_type;

  from.Copy2(position);
  to.Copy2(position);
  from.y += 0x30000;
  to.y += 0xf0000;
  hit_type = GetApp()->game->level->collision->TraceMovement(&from, &to, this, NULL)->kind - 1;
  if (hit_type != 0) {
    return (Gun **)1;
  }
  return NULL;
}

// Adds or takes health; at zero with no med kits the player dies.
void GeneSlots::ChangeHealth(int amount, int is_boosted) {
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
    kind = has_extra_nutrition;
    if (kind != 0 && (kind == 1 || kind == 2)) {
      amount = (short)(GetApp()->game->level->values->unknown_d9 + amount);
    }
  }
  change = (short)amount;
  change_copy = (short)amount;
  if (amount < 0) {
    change = change_copy;
    if (has_armored_shell != 0) {
      change = (short)(GetApp()->game->level->values->unknown_d6 * amount / 100 + amount);
    }
  }
  health = *(unsigned short *)&health + change;
  helpers = (BrewHelpers *)GET_HELPER();
  if (GetApp()->game->level->has_health_upgrade != 0) {
    if (helpers->GetAppInstance()->game->level->values->max_health_upgraded < health) {
      ClampHealth();
    }
  } else if (helpers->GetAppInstance()->game->level->values->max_health < health) {
    ClampHealth();
  }
  if (health <= 0) {
    health = 0;
    med_kits = medkit_count;
    if (med_kits <= 0) {
      app = GetApp();
      if (app->game->level->state != 14) {
        app2 = GetApp();
        if (app2->game->level->state != 18) {
          GetApp()->game->level->player->is_dead = 1;
          app3 = GetApp();
          app3->game->sound->Stop();
          app4 = GetApp();
          app4->game->sound->Play(5);
          app5 = GetApp();
          if (app5->game->level->state != 6) {
            GetApp()->game->level->ChangeState(14, 10);
            ((PlayerCamera *)GetApp()->game->level->camera)->StartShake(6);
            black = (Color *)operator new(16);
            if (black != NULL) {
              black->red = 0;
              black->green = 0;
              black->blue = 0;
              black->alpha = 0;
            }
            result = (int)GetApp()->game->level->StartFade(black, 25);
            if (black != NULL) {
              operator delete((void *)(int)black);
              return;
            }
            return;
          }
          return;
        }
        return;
      }
      return;
    }
    return;
  }
  return;
}

int Player_CheckDeathCamera(SecurityCamera *player) {
  CameraStateMachine *machine;

  if (player->health <= 0) {
    player->health = 0;
    machine = player->state_machine;
    CameraStateMachine_ForceState(machine, 7);
  }
  return 0;
}

void Player::CheckNewAmmoTips() {
  short pistol_piercing;
  short machine_gun_piercing;
  short shotgun_third;

  if (inventory.pistol_special_ammo < 1) {
    pistol_piercing = inventory.pistol_piercing_ammo;
    if (pistol_piercing < 1) {
      goto check_machine_gun;
    }
  }
  if (GetApp()->game->level->is_pistol_ammo_tip_shown == 0) {
    GetApp()->game->level->ChangeState(24, 10);
    GetApp()->game->level->is_pistol_ammo_tip_shown = 1;
  }
check_machine_gun:;
  if (inventory.machine_gun_piercing_rounds < 1) {
    machine_gun_piercing = inventory.machine_gun_antipersonnel_rounds;
    if (machine_gun_piercing < 1) {
      goto check_shotgun;
    }
  }
  if (GetApp()->game->level->is_machine_gun_ammo_tip_shown == 0) {
    GetApp()->game->level->ChangeState(24, 10);
    GetApp()->game->level->is_machine_gun_ammo_tip_shown = 1;
  }
check_shotgun:;
  if (inventory.shotgun_second_ammo < 1) {
    shotgun_third = inventory.shotgun_third_ammo;
    if (shotgun_third < 1) {
      return;
    }
  }
  if (GetApp()->game->level->is_shotgun_ammo_tip_shown == 0) {
    GetApp()->game->level->ChangeState(24, 10);
    GetApp()->game->level->is_shotgun_ammo_tip_shown = 1;
    return;
  }
}

void GeneSlots::ClampEve() {
  BrewHelpers *helpers;
  short max_eve;

  helpers = (BrewHelpers *)GET_HELPER();
  if (GetApp()->game->level->has_eve_upgrade != 0) {
    max_eve = helpers->GetAppInstance()->game->level->values->max_eve_upgraded;
  } else {
    max_eve = helpers->GetAppInstance()->game->level->values->max_eve;
  }
  eve = max_eve;
}

void GeneSlots::ClampHealth() {
  unsigned short health;
  BrewHelpers *helpers;
  short max_health;

  health = this->health;
  this->health = health + 70;
  if (has_medical_expert != 0) {
    this->health = (short)(health + 70) + 14;
  }
  helpers = (BrewHelpers *)GET_HELPER();
  if (GetApp()->game->level->has_health_upgrade != 0) {
    if (helpers->GetAppInstance()->game->level->values->max_health_upgraded >= this->health) {
      return;
    }
    max_health = GetApp()->game->level->values->max_health_upgraded;
  } else {
    if (helpers->GetAppInstance()->game->level->values->max_health >= this->health) {
      return;
    }
    max_health = GetApp()->game->level->values->max_health;
  }
  this->health = max_health;
}

int Player::CollideWithEntity(EventSender *other) {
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
    ((Vec3 *)difference)->Subtract(other->offset, position);
    offset.Copy2((Vec3 *)difference);
    offset.y = 0;
    distance = offset.Length();
    if (other->radius <= distance) {
      overlap = radius + other->radius + 0x50000 - distance;
      velocity_x = move_velocity.x;
      if (overlap < 0) {
        overlap = 0;
      }
      scale = overlap >> 6;
      move_velocity.x = (scale * (velocity_x >> 6) >> 10) * 64;
      move_velocity.z = (scale * (move_velocity.z >> 6) >> 10) * 64;
      return 1;
    }
    offset.Normalize();
    if ((unsigned int)(((int)ArcCos((int)facing->Dot(&offset)) >> 16) - 151) < 49) {
      return 1;
    }
  }
  return 0;
}

void Player::CycleCameraView() {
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
  if (app->game->input->IsKeyDown(KEY_UP) != 0) {
    is_changing_view = yes;
  next_view:;
    view = camera_view + 1;
    camera_view = view;
    if (view >= 4) {
      camera_view = 0;
      is_changing_view = 0;
    } else {
      if (view < 1) {
        camera_position_z.GetPosition(this->camera);
        z = camera_position_z.z;
        camera_position_y.GetPosition(this->camera);
        new_y = camera_position_y.y - 435000;
      } else if (view < 2) {
        camera_position_z.GetPosition(this->camera);
        z = camera_position_z.z;
        camera_position_y.GetPosition(this->camera);
        new_y = camera_position_y.y + 435000;
      } else {
        camera = this->camera;
        if (view < 3) {
          camera_position_z.GetPosition(camera);
          z = camera_position_z.z;
          camera_position_y.GetPosition(this->camera);
          new_y = camera_position_y.y - 290000;
        } else {
          camera_position_z.GetPosition(camera);
          z = camera_position_z.z;
          camera_position_y.GetPosition(this->camera);
          new_y = camera_position_y.y + 290000;
        }
      }
      camera_position.GetPosition(this->camera);
      this->camera->SetPosition(camera_position.x, new_y, z);
    }
  } else if (is_changing_view != 0) {
    goto next_view;
  }
}

void Player::CycleWeapons() {
  int next_weapon;
  unsigned char step;
  unsigned int weapon;

  next_weapon = cycle_timer + 1;
  cycle_timer = next_weapon;
  unknown_430 = 0;
  if ((next_weapon & 3) != 0) {
    return;
  }
  step = *(signed char *)&weapon_cycle_step;
  if (step > owned_weapon_count) {
    pending_index = 0;
    hands->RequestState(6, 0);
  } else if (active_hand == 1) {
    weapon = weapon_index;
    switch (weapon) {
    default:
      break;
    case 1:
      weapon_cycle_step = (signed char)(step + 1);
      next_weapon = 2;
      break;
    case 2:
      weapon_cycle_step = (signed char)(step + 1);
      next_weapon = 3;
      break;
    case 3:
      weapon_cycle_step = (signed char)(step + 1);
      if (grenade_launcher->is_owned != 0) {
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
      weapon_cycle_step = (signed char)(step + 1);
      goto use_pistol;
    }
    if (weapon == next_weapon) {
      return;
    }
    if (AT(unsigned char, *(int *)((int)this + next_weapon * 4 + 504), 91) != 0) {
      pending_hand = 1;
      pending_index = (signed char)next_weapon;
      hands->RequestState(6, 0);
    } else {
      switch_press_count = 0;
    }
  } else {
    pending_hand = 1;
    *(signed char *)&pending_index = AT(signed char, this, 540);
    hands->RequestState(6, 0);
    switch_press_count = 0;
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
    if (player->inventory.IsOutOfEve() == 0) {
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
      arms->PlayAnimationSlot((int)animation, 1);
    } else if ((GetApp()->game->level_number != 0 || GetApp()->game->level->level_view == 0) &&
               GetApp()->game->level->tutorial->GetPageNumber() != 5) {
      GetApp()->game->level->tutorial->Show(60, 2);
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
        weapon_arms->PlayAnimationSlot(animation_id, is_looping);
      clear_swing:;
        player->swing_count = 0;
      } else {
        weapon_arms->PlayAnimationSlot(34, 0);
        player->swing_count = 40;
      }
      break;
    case 1:
      if (player->pistol->SetAmmo() != 0) {
        return 0;
      }
      pistol = (LastWeapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
      pistol_self = pistol;
      if (VCALL(pistol_self, WEAPON_GET_AMMO)(pistol_self, 1) == 0) {
        weapon_arms = player->hand_model;
        animation_id = 21;
        is_looping = 0;
        weapon_arms->PlayAnimationSlot(animation_id, is_looping);
        goto clear_swing;
      }
      player->hands->ChangeStateById(3);
      break;
    case 3:
      if (player->shotgun->SetAmmo() != 0) {
        return 0;
      }
      shotgun = (LastWeapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
      shotgun_self = shotgun;
      if (VCALL(shotgun_self, WEAPON_GET_AMMO)(shotgun_self, 1) == 0) {
        player->hand_model->PlayAnimationSlot(24, 0);
        weapon_arms = (AnimatedModel *)AT(int, *(int *)((int)player + player->weapon_index * 4 + 504), 4);
        animation_id = 1;
        is_looping = 0;
        weapon_arms->PlayAnimationSlot(animation_id, is_looping);
        goto clear_swing;
      }
      player->hands->ChangeStateById(3);
      break;
    case 2:
      if (player->machine_gun->SetAmmo() != 0) {
        return 0;
      }
      machine_gun = (LastWeapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
      machine_gun_self = machine_gun;
      if (VCALL(machine_gun_self, WEAPON_GET_AMMO)(machine_gun_self, 1) == 0) {
        if (player->hand_model->GetAnimationSlot() != 12) {
          weapon_arms = player->hand_model;
          animation_id = 12;
          is_looping = 1;
          weapon_arms->PlayAnimationSlot(animation_id, is_looping);
        }
        goto clear_swing;
      }
      player->hands->ChangeStateById(3);
      break;
    case 4:
      if (player->grenade_launcher->SetAmmo() != 0) {
        return 0;
      }
      last_weapon = (LastWeapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
      last_self = last_weapon;
      if (VCALL(last_self, WEAPON_GET_AMMO)(last_self, 1) != 0) {
        player->hands->ChangeStateById(3);
      } else {
        if (player->hand_model->GetAnimationSlot() != 16) {
          weapon_arms = player->hand_model;
          animation_id = 16;
          is_looping = 0;
          weapon_arms->PlayAnimationSlot(animation_id, is_looping);
        }
        goto clear_swing;
      }
      break;
    }
    break;
  }
  return 0;
}

Enemy *Player_EnterGrenadeMode(Player *player) {
  player->active_hand = 3;
  player->PlaceHandModel(3);
  return player->hand_model->PlayAnimationSlot(51, 0);
}

int Player_EnterIdleState(Player *player) {
  AnimatedModel *hand_model;
  int animation;

  player->needs_axis_update = 1;
  if (player->is_ammo_type_changed != 0) {
    player->hands->ChangeStateById(3);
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
      hand_model->PlayAnimationSlot(animation, 1);
      break;
    case 1:
      player->unknown_134 = 0;
      switch (player->weapon_index) {
      default:
        break;
      case 0:
        hand_model = player->hand_model;
        animation = 33;
        hand_model->PlayAnimationSlot(animation, 1);
        break;
      case 1:
        hand_model = player->hand_model;
        animation = 19;
        hand_model->PlayAnimationSlot(animation, 1);
        break;
      case 3:
        hand_model = player->hand_model;
        animation = 23;
        hand_model->PlayAnimationSlot(animation, 1);
        break;
      case 2:
        hand_model = player->hand_model;
        animation = 11;
        hand_model->PlayAnimationSlot(animation, 1);
        break;
      case 4:
        hand_model = player->hand_model;
        animation = 15;
        hand_model->PlayAnimationSlot(animation, 1);
        break;
      }
      break;
    }
  }
  return 0;
}

// Picks the enemy the player should lock onto, or switches to the next one when turning.
int Player::FindAimTarget(int turn_direction) {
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

  ((Vec3 *)(MethodOwner *)&aim_direction)->GetDirection(camera);
  aim_direction.negated_y = NULL;
  ((Vec3 *)(MethodOwner *)&camera_position)->GetPosition(camera);
  aim_target = NULL;
  aim_direction.two_zsign = (TwoZSign *)-1966080;
  index = 0;
  is_found = 0;
  best_angle = (TwoZSign *)0x2710000;
  for (; *(unsigned int *)(*(int *)(((Function) * (int *)(*(int *)((int)game_start - 4) + 192))() + 32) + 12) > index;
       index = index + 1) {
    slot = (Slot11 *)(*(int *)(*(int *)(((Function) * (int *)(*(int *)((int)game_start - 4) + 192))() + 32) + 8) +
                      index * 4);
    entity = slot->entity_view;
    ((Vec3 *)(MethodOwner *)&eye_position)->GetPosition(camera);
    if (entity->unknown_4 != 0) {
      health = entity->health;
      if (health != 0 && (int)entity->entity_view == 0 && entity->unknown_4 < 22 &&
          ((CollisionWorld *)(Block5 *)*(
               int *)(*(int *)(*(int *)(((Function) * (int *)(*(int *)((int)game_start - 4) + 192))() + 32) + 492) +
                      44))
                  ->CanSeeEntity((Vec3 *)(MethodOwner *)&eye_position, (Target3 *)entity) != 0) {
        target_self = entity;
#ifdef PC
        GET_POSITION(target_self, &scratch);
#else
        ((void (*)(int, int))(target_self->methods->unknown_1c + (int)target_self->methods))((int)&scratch,
                                                                                             (int)target_self);
#endif
        ((Vec3 *)(MethodOwner *)&target_position)->Copy2((Vec3 *)(MethodOwner *)&scratch);
        ((Vec3 *)(MethodOwner *)&scratch)
            ->Subtract((Vec3 *)(MethodOwner *)&target_position, (Vec3 *)(MethodOwner *)&camera_position);
        ((Vec3 *)(MethodOwner *)&to_target)->Copy2((Vec3 *)(MethodOwner *)&scratch);
        target_y = target_position.negated_y;
        camera_y = camera_position.negated_y;
        to_target.negated_y = NULL;
        height_difference = (int)target_y - (int)camera_y;
        if (height_difference <= 50000 && height_difference >= -50000 &&
            ((Vec3 *)(MethodOwner *)&to_target)->Dot((Vec3 *)(MethodOwner *)&aim_direction) >= 0) {
          ((Vec3 *)(MethodOwner *)&to_target)->Normalize();
          ((Vec3 *)(MethodOwner *)&aim_direction)->Normalize();
          ((Vec3 *)(MethodOwner *)&scratch)
              ->Cross((Vec3 *)(MethodOwner *)&to_target, (Vec3 *)(MethodOwner *)&aim_direction);
          angle = (TwoZSign *)(57 * ((Vec3 *)(MethodOwner *)&scratch)->Length());
          lost_frames = this->new_lost_frames;
          if ((int)scratch.negated_y > 0) {
            angle = (TwoZSign *)-(int)angle;
          }
          new_lost_frames = lost_frames + 1;
          this->new_lost_frames = new_lost_frames;
          if ((int)(TwoZSign *)turn_direction > 0) {
            if ((int)angle < 0x1e0000) {
              if ((int)angle > 0) {
                if ((int)angle < (int)best_angle) {
                take_target:;
                  aim_lock = (CameraNode *)1;
                  aim_target = (AimTarget *)entity;
                  this->new_lost_frames = 0;
                  is_found = 1;
                  best_angle = angle;
                }
                goto next_entity;
              }
            }
          check_lost:;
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
        aim_lock = NULL;
      }
    }
  next_entity:;
  }
  if (is_found == 0 || (int)best_angle == 0) {
    aim_target = NULL;
    return (int)(TwoZSign *)turn_direction;
  }
  return (int)best_angle;
}

int Player_FinishSwitchWeapon(Player *player) {
  App *app;
  PlayerStateMachine *machine;
  NextState *next_state;
  int next_owner;
  NextState *previous_state;
  int exit_handler;
  int exit_owner;
  int enter_owner;

  if (player->hand_model->IsAnimationFinished(1, 0) == 0) {
    return 0;
  }
  if (player->unknown_2c4 == 1) {
    player->weapon_index = player->unknown_2c6;
    player->active_hand = 1;
    player->PlaceHandModel(1);
    app = GetApp();
    app->game->QueueKeyRelease(KEY_5);
  } else if (player->unknown_2c4 == 2) {
    player->plasmid_index = player->unknown_2c6;
    player->active_hand = 2;
    player->PlaceHandModel(2);
    app = GetApp();
    app->game->QueueKeyRelease(KEY_5);
  }
  machine = player->hands;
  next_state = (NextState *)machine->previous_state;
  if (next_state != NULL) {
    next_owner = (int)machine->owner;
    if (next_owner != 0) {
      previous_state = (NextState *)machine->current_state;
      machine->previous_state = (LittleSister *)(PlayerState *)previous_state;
      if (previous_state != NULL) {
        exit_handler = previous_state->exit;
        if (exit_handler != 0) {
          exit_owner = (int)machine->owner;
          ((Function)exit_handler)(exit_owner);
        }
      }
      machine->current_state = (LittleSister *)(PlayerState *)next_state;
      if (next_state->enter != NULL) {
        enter_owner = (int)machine->owner;
        next_state->enter(enter_owner);
      }
    }
  }
  return 0;
}

// Reacts to the keys: crouching, changing weapons and plasmids, firing, reloading and healing.
int Player::HandleInput() {
  Vec3 position;
  Vec3 ceiling;
  GeneSlots *inventory;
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
  PlayerStateMachine *hands;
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

  inventory = &this->inventory;
  if (is_dead != 0) {
    inventory->ChangeHealth(-10, 0);
    is_dead = 1;
    return 0;
  }
  if (PlayerStats_Get((int)inventory, 5) <= 0) {
    medkits = this->inventory.medkit_count;
    if (medkits <= 0) {
      inventory->ChangeHealth(-10, 0);
      is_dead = 1;
      return 0;
    }
  }
  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_SELECT) != 0 &&
      (GetApp()->game->level->state == 35 || GetApp()->game->level->state == 5 || GetApp()->game->level->state == 22 ||
       GetApp()->game->level->state == 20 || GetApp()->game->level->state == 19) &&
      is_input_locked == 0) {
    if (height >= 0xb0000) {
      height = 0x30000;
      if (is_tip_pending == 0) {
        if (CanStandUp() != NULL) {
          StartVoiceLine(13, 0);
        }
      }
    } else {
      position.Copy2(this->position);
      ceiling.Copy2(this->position);
      position.y += 0x30000;
      ceiling.y += 0xf0000;
      if (GetApp()->game->level->collision->TraceMovement(&position, &ceiling, this, NULL)->kind != 1) {
        height = 0xb0000;
        StopVoiceLine();
        GetApp()->game->level->tutorial->Clear();
      }
    }
    position.x = 0;
    position.y = 0;
    position.z = 0;
    camera->SetVelocity(&position);
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_LEFT) != 0 && this->active_hand == 1) {
    is_busy = is_input_locked;
    if (is_busy == 0) {
      if (this->weapon_index != 0 && this->weapon_index != 4) {
        ammo_type_ref = (unsigned char *)(*(int *)((int)this + this->weapon_index * 4 + 504) + 148);
        old_ammo_type = *(signed char *)ammo_type_ref;
        *ammo_type_ref = (signed char)(*ammo_type_ref + 1);
        weapon_item = (Weapon *)*(int *)((int)this + this->weapon_index * 4 + 504);
        if (AT(unsigned char, weapon_item, 148) >= 3) {
          AT(unsigned char, weapon_item, 148) = 0;
        }
        checked_weapon = (Weapon *)*(int *)((int)this + this->weapon_index * 4 + 504);
        ammo_weapon = checked_weapon;
        if (VCALL(ammo_weapon, WEAPON_SET_AMMO)(ammo_weapon) != 0) {
          next_ammo_type_ref = (unsigned char *)(*(int *)((int)this + this->weapon_index * 4 + 504) + 148);
          *next_ammo_type_ref = (signed char)(*next_ammo_type_ref + 1);
          next_weapon_item = (Weapon *)*(int *)((int)this + this->weapon_index * 4 + 504);
          if (AT(unsigned char, next_weapon_item, 148) >= 3) {
            AT(unsigned char, next_weapon_item, 148) = 0;
          }
          next_checked_weapon = (Weapon *)*(int *)((int)this + this->weapon_index * 4 + 504);
          ammo_weapon_again = next_checked_weapon;
          if (VCALL(ammo_weapon_again, WEAPON_SET_AMMO)(ammo_weapon_again) != 0) {
            weapon_index = this->weapon_index;
            AT(unsigned char, *(int *)((int)this + weapon_index * 4 + 504), 148) = old_ammo_type;
          }
        }
        if (AT(unsigned char, *(int *)((int)this + this->weapon_index * 4 + 504), 148) != old_ammo_type) {
          is_ammo_type_changed = 1;
          if (GetApp()->game->level->tutorial->GetPageNumber() == 3 ||
              GetApp()->game->level->tutorial->GetPageNumber() == 4) {
            GetApp()->game->level->tutorial->Clear();
          }
        }
      }
      GetApp()->game->QueueKeyRelease(KEY_LEFT);
    }
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_3) != 0) {
    hand = *(signed char *)&this->active_hand;
    if (hand != 0 && is_input_locked == 0) {
      if (AT(unsigned char, this->hands->current_state, 184) == 3) {
        return 0;
      }
      press_count = *(signed char *)&switch_press_count;
      switch_press_count = (signed char)(press_count + 1);
      if ((unsigned int)((press_count + 1) & 255) <= 1) {
        if (held_object != NULL) {
          release_dispatcher = (int)GetApp()->game->dispatcher;
          ceiling.x = 0;
          SendEntityEvent(release_dispatcher, this, held_object, 0, 22, (char *)ceiling.x);
        }
        weapon_hand = *(signed char *)&this->active_hand;
        weapon = this->weapon_index;
        weapon_tries = 0;
        do {
          if (weapon_hand == 1) {
            next_weapon = (int)(weapon + weapon_tries + 1) % 5;
            slot_index = next_weapon & 255;
            if (weapon != slot_index) {
              candidate = (Weapon *)*(int *)((int)this + slot_index * 4 + 504);
              if (candidate != NULL) {
                is_owned = *(signed char *)&candidate->is_owned;
                if (is_owned != 0) {
                  pending_hand = 1;
                  pending_index = (signed char)next_weapon;
                  this->hands->RequestState(6, 0);
                  break;
                }
              }
              switch_press_count = 0;
            }
          } else {
            pending_hand = 1;
            pending_index = (signed char)weapon;
            this->hands->RequestState(6, 0);
            switch_press_count = 0;
            unknown_42c = 1;
            break;
          }
          weapon_tries = (weapon_tries + 1) & 255;
        } while (weapon_tries < 5);
      }
    }
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_1) != 0) {
    hand_for_plasmid = *(signed char *)&this->active_hand;
    if (hand_for_plasmid != 0 && is_input_locked == 0) {
      if (inventory->IsOutOfEve() != 0) {
        StopVoiceLine();
        GetApp()->game->level->tutorial->Clear();
        GetApp()->game->level->tutorial->Show(60, 5);
      }
      plasmid_presses = *(signed char *)&switch_press_count;
      switch_press_count = (signed char)(plasmid_presses + 1);
      if ((unsigned int)((plasmid_presses + 1) & 255) <= 1) {
        plasmid_hand = *(signed char *)&this->active_hand;
        plasmid_tries = 0;
        do {
          if (plasmid_hand == 2) {
            next_plasmid = (int)(plasmid_index + plasmid_tries + 1) % 3 & 255;
          try_plasmid:;
            if (plasmid_index != next_plasmid) {
              next_plasmid_item = (Plasmid *)*(int *)((int)this + next_plasmid * 4 + 524);
              if (next_plasmid_item != NULL) {
                has_next_plasmid = *(signed char *)&next_plasmid_item->is_owned;
                if (has_next_plasmid != 0) {
                  if (plasmid_index == 2 && held_object != NULL) {
                    drop_dispatcher = (int)GetApp()->game->dispatcher;
                    ceiling.x = 0;
                    SendEntityEvent(drop_dispatcher, this, held_object, 0, 22, (char *)ceiling.x);
                    held_object = NULL;
                  }
                  pending_hand = 2;
                  pending_index = (signed char)next_plasmid;
                  this->hands->RequestState(6, 0);
                  break;
                }
              }
              switch_press_count = 0;
            }
          } else {
            plasmid = plasmid_index;
            next_plasmid = plasmid & 255;
            current_plasmid_item = (Plasmid *)*(int *)((int)this + next_plasmid * 4 + 524);
            if (current_plasmid_item != NULL) {
              has_plasmid = *(signed char *)&current_plasmid_item->is_owned;
              if (has_plasmid != 0) {
                pending_hand = 2;
                pending_index = (signed char)plasmid;
                this->hands->RequestState(6, 0);
                unknown_42c = 1;
                switch_press_count = 0;
                break;
              }
            }
            plasmid_index = plasmid + 1;
            if (plasmid + 1 >= 3) {
              plasmid_index = 0;
            }
            switch_press_count = 0;
            goto try_plasmid;
          }
          plasmid_tries = (plasmid_tries + 1) & 255;
        } while (plasmid_tries < 3);
      }
    }
  }
  app5 = GetApp();
  if (app5->game->input->IsKeyDown(KEY_0) != 0 && is_input_locked == 0 && GetApp()->game->level->can_override != 0) {
    has_used_override = 1;
    self_dispatcher = (int)GetApp()->game->dispatcher;
    ceiling.x = 0;
    SendEntityEvent(self_dispatcher, this, this, 0, 45, (char *)ceiling.x);
    lock = GetApp()->game->FindEntityByName("Lock_1");
    lock_dispatcher = (int)GetApp()->game->dispatcher;
    ceiling.x = 0;
    SendEntityEvent(lock_dispatcher, this, lock, 0, 17, (char *)ceiling.x);
    GetApp()->game->level->can_override = 0;
    GetApp()->game->QueueKeyRelease(KEY_0);
  } else {
    app6 = GetApp();
    if (app6->game->input->IsKeyDown(KEY_5) == 0) {
    other_keys:;
      if (GetApp()->game->level->state != 1 && GetApp()->game->level->state != 3 && GetApp()->game->level->state != 4 &&
          is_controls_locked == 0) {
        busy_flag = is_input_locked;
        if (busy_flag == 0) {
          app8 = GetApp();
          if (app8->game->input->IsKeyDown(KEY_SOFT_LEFT) != 0 && this->active_hand == 1) {
            if (this->weapon_index > 0) {
              reload_weapon = (Weapon *)*(int *)((int)this + this->weapon_index * 4 + 504);
              reloading_weapon = reload_weapon;
              if (VCALL(reloading_weapon, WEAPON_GET_AMMO)(reloading_weapon, 0) != 0) {
                this->hands->ChangeStateById(3);
              }
            }
            GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
          }
          app9 = GetApp();
          if (app9->game->input->IsKeyDown(KEY_SOFT_RIGHT) != 0) {
            health = this->inventory.health;
            helpers = (BrewHelpers *)GET_HELPER();
            if (GetApp()->game->level->has_health_upgrade != 0) {
              if (health >= helpers->GetAppInstance()->game->level->values->max_health_upgraded) {
                if (this->inventory.medkit_count > 0) {
                  app10 = GetApp();
                  app10->game->level->tutorial->Show(15, 19);
                }
              } else {
                inventory->UseMedKit();
              }
            } else if (health < helpers->GetAppInstance()->game->level->values->max_health) {
              inventory->UseMedKit();
            } else if (this->inventory.medkit_count > 0) {
              app10 = GetApp();
              app10->game->level->tutorial->Show(15, 19);
            }
            GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
          }
          app11 = GetApp();
          if (app11->game->input->IsKeyDown(KEY_SOFT_LEFT) != 0 && this->active_hand == 2) {
            eve = this->inventory.eve;
            helpers2 = (BrewHelpers *)GET_HELPER();
            if (GetApp()->game->level->has_eve_upgrade != 0) {
              if (eve < helpers2->GetAppInstance()->game->level->values->max_eve_upgraded) {
                inventory->UseEveHypo();
              }
            } else if (eve < helpers2->GetAppInstance()->game->level->values->max_eve) {
              inventory->UseEveHypo();
            }
            GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
          }
        }
      }
      if (unknown_274 == 0) {
        UpdateMovement();
      }
      return 0;
    }
    hands = this->hands;
    hands_state = AT(signed char, hands->current_state, 184);
    if (hands_state == 2 || hands_state == 9) {
      goto other_keys;
    }
    active_hand = *(signed char *)&this->active_hand;
    if (active_hand == 0 || is_input_locked != 0) {
      goto other_keys;
    }
    if (hands_state == 3 || hands_state == 5) {
      return 0;
    }
    switch (active_hand) {
    case 2:
      if (plasmid_index == 2) {
        if (hands_state == 8 && grab_timer > 5) {
          throw_state = 9;
        } else {
          app7 = GetApp();
          app7->game->sound->Play(70);
          hands = this->hands;
          throw_state = 8;
        }
        hands->ChangeStateById(throw_state);
      } else {
        hands->ChangeStateById(2);
        if (GetApp()->game->level->tutorial->GetPageNumber() != 2) {
          StopVoiceLine();
          GetApp()->game->level->tutorial->Clear();
        }
      }
      break;
    case 1:
      switch (this->weapon_index) {
      default:
        break;
      case 0:
        hands->ChangeStateById(2);
        return 0;
      case 1:
      case 2:
      case 3:
      case 4:
        swing_count = 0;
        break;
      }
      if (swing_count > 5) {
        return 1;
      }
      throw_state = 2;
      hands->ChangeStateById(throw_state);
      break;
    }
  }
  return 1;
}

// The player's message handler: touching things, picking up items, taking damage and scripted events.
int Player::HandleMessage(EntityMessage *message, int extra) {
  Vec3 point;
  int damage;
  unsigned char message_id;
  BrewHelpers *helpers;
  GeneSlots *inventory;
  Vec3 *destination;
  Vec3 *source;
  FloorSlot *floor_slot;
  int floor;
  EventSender *other;
  unsigned char sender_type;
  Level *level;
  EventSender *container;
  int is_solid;
  EventSender *item;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  HelpText *tutorial;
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
  App *(*get_app)(...);
  App *app7;
  EventSender *pickup;
  unsigned short dollars_total;
  unsigned short dollars_before;
  char *item_name;
  int wallet_total;
  App *app8;
  Level *current_level;
  int tip_number;
  Level *state_level;
  App *app9;
  unsigned char attacker_type;
  unsigned char hit_count;
  App *app10;
  unsigned char turret_hit_count;
  short medkits;
  App *app11;
  PlayerStateMachine *hands;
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

  message_id = ((Message6 *)message)->id;
  helpers = (BrewHelpers *)GET_HELPER();
  inventory = &this->inventory;
  if (message_id == 41) {
    control_mode = 1;
  } else if (message_id <= 41) {
    if (message_id != 17) {
      if (message_id <= 17) {
        destination = &floor_normal;
        if (message_id == 4) {
          source = (Vec3 *)((int)((Message6 *)message)->data + 8);
        copy_point:;
          destination->Copy2(source);
        } else if (message_id <= 4) {
          switch (message_id) {
          case 3:
            unknown_320 = 1;
            floor_slot = (FloorSlot *)&floor_height;
            floor = floor_slot->floor;
            floor_slot->unknown_21c->floor = floor;
          default:
            break;
          case 1:
            previous_floor_normal.Copy2(destination);
            camera->position.y = ((Message6 *)message)->data->unknown_c + 0x10000;
            source = (Vec3 *)((int)((Message6 *)message)->data + 20);
            goto copy_point;
          case 2:
            other = ((Message6 *)message)->sender;
            sender_type = other->sender_type;
            if (sender_type != 14) {
              if (sender_type <= 14) {
                switch (sender_type) {
                default:
                  break;
                case 2:
                  attacker = other;
                  UpdateHitAngle(other, sender_type);
                  if (((Message6 *)message)->sender->is_dead == 1) {
                    if (((Message6 *)message)->sender->is_active != 0) {
                      if (GetApp()->game->level->state == 5 && loot_target != ((Message6 *)message)->sender) {
                        SetUseTarget(0, (Entity *)loot_target);
                      }
                      loot_target = ((Message6 *)message)->sender;
                      GetApp()->game->level->ChangeState(5, 10);
                      if (((Message6 *)message)->sender->loot_container_2.is_open != 0) {
                        ((Message6 *)message)->sender->loot_container_2.is_open = 0;
                      }
                    } else {
                      goto handled;
                    }
                  }
                  if (((Message6 *)message)->sender->is_dead != 0 ||
                      CollideWithEntity(((Message6 *)message)->sender) != 0) {
                    break;
                  }
                restore_position:;
                  Entity_GetPreviousPosition(&point, this);
                  destination = &camera->position;
                  source = &point;
                  destination->Copy2(source);
                  break;
                case 10:
                  if (other->unknown_3c == 0) {
                    break;
                  }
                  if (other->is_dead == 0) {
                    Entity_GetPreviousPosition(&point, this);
                    camera->position.Copy2(&point);
                    if (((Message6 *)message)->sender->is_dead == 0) {
                      goto handled;
                    }
                  }
                  if (((Message6 *)message)->sender->is_dead != 1 || ((Message6 *)message)->sender->is_active == 0) {
                    break;
                  }
                  if (GetApp()->game->level->state == 5 && loot_target != ((Message6 *)message)->sender) {
                    SetUseTarget(0, (Entity *)loot_target);
                  }
                  loot_target = ((Message6 *)message)->sender;
                  GetApp()->game->level->ChangeState(5, 10);
                  if (((Message6 *)message)->sender->loot_container.is_open != 0) {
                    ((Message6 *)message)->sender->loot_container.is_open = 0;
                  }
                  break;
                case 8:
                  if (other->is_dead != 0) {
                    if (helpers->GetAppInstance()->game->level->state == 5 &&
                        loot_target != ((Message6 *)message)->sender) {
                      SetUseTarget(0, (Entity *)loot_target);
                      level = GetApp()->game->level;
                      if (level->state == 6 && level->hacking != NULL) {
                        delete level->hacking;
                        level->hacking = NULL;
                      }
                      *(signed char *)&level->state = *(signed char *)&level->previous_state;
                      level->state_timer = level->saved_state_timer;
                    }
                    loot_target = ((Message6 *)message)->sender;
                    ((Message6 *)message)->sender->radius = 0xf0000;
                    if (CollideWithEntity(((Message6 *)message)->sender) != 0) {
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
                          loot_target != ((Message6 *)message)->sender) {
                        SetUseTarget(0, (Entity *)loot_target);
                      }
                      loot_target = ((Message6 *)message)->sender;
                      GetApp()->game->level->ChangeState(5, 10);
                      if (((Message6 *)message)->sender->loot_container_3.is_open != 0) {
                        ((Message6 *)message)->sender->loot_container_3.is_open = 0;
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
                      Entity_GetPreviousPosition(&point, this);
                      camera->position.Copy2(&point);
                    }
                    if (((Message6 *)message)->sender->unknown_3c == 0 || ((Message6 *)message)->sender->is_dead != 1 ||
                        ((Message6 *)message)->sender->is_active == 0) {
                      return 0;
                    }
                    if (GetApp()->game->level->state == 5 && loot_target != ((Message6 *)message)->sender) {
                      SetUseTarget(0, (Entity *)loot_target);
                    }
                    loot_target = ((Message6 *)message)->sender;
                    GetApp()->game->level->ChangeState(5, 10);
                    container = ((Message6 *)message)->sender;
                    if (container->loot_container_2.is_open == 0) {
                      return 0;
                    }
                    container->loot_container_2.is_open = 0;
                    break;
                  case 15:
                    if (other->is_dead == 0 && other->is_active != 0) {
                      Entity_GetPreviousPosition(&point, this);
                      camera->position.Copy2(&point);
                    }
                    if (((Message6 *)message)->sender->unknown_3c == 0 || ((Message6 *)message)->sender->is_dead != 1 ||
                        ((Message6 *)message)->sender->is_active == 0) {
                      return 0;
                    }
                    if (GetApp()->game->level->state == 5 && loot_target != ((Message6 *)message)->sender) {
                      SetUseTarget(0, (Entity *)loot_target);
                    }
                    loot_target = ((Message6 *)message)->sender;
                    GetApp()->game->level->ChangeState(5, 10);
                    container = ((Message6 *)message)->sender;
                    if (container->loot_container_2.is_open == 0) {
                      return 0;
                    }
                    container->loot_container_2.is_open = 0;
                    break;
                  }
                } else if (sender_type == 23) {
                  other->unknown_1f8 = 1;
                  if (((Message6 *)message)->sender->unknown_1ec != 0) {
                    goto restore_position;
                  }
                }
              }
            } else {
              if (other->is_dead == 0) {
                if (other->is_active != 0) {
                  is_solid = other->is_solid;
                  if (is_solid != 0) {
                    if (CollideWithEntity(other) == 0) {
                      Entity_GetPreviousPosition(&point, this);
                      camera->position.Copy2(&point);
                    }
                  } else {
                    goto check_wrench_hit;
                  }
                } else {
                  goto check_wrench_hit;
                }
              }
              if (((Message6 *)message)->sender->is_dead == 1 && ((Message6 *)message)->sender->is_active != 0) {
                if (GetApp()->game->level->state == 5 && loot_target != ((Message6 *)message)->sender) {
                  SetUseTarget(0, (Entity *)loot_target);
                }
                loot_target = ((Message6 *)message)->sender;
                GetApp()->game->level->ChangeState(5, 10);
                if (((Message6 *)message)->sender->loot_container_2.is_open != 0) {
                  ((Message6 *)message)->sender->loot_container_2.is_open = 0;
                }
              }
            check_wrench_hit:;
              if (AT(unsigned char, this->hands->current_state, 184) == 2) {
                SendEntityEvent((int)GetApp()->game->dispatcher, this, (Entity *)((Message6 *)message)->sender, 0, 17,
                                NULL);
                if (weapon_index == 0) {
                  GET_POSITION(((Message6 *)message)->sender, &point);
                  point.y += 0xb0000;
                  wrench->StartFiring(0, &point);
                }
              }
            }
            break;
          }
        } else {
          switch (message_id) {
          case 16:
            SetPosition((Vec3 *)((Message6 *)message)->data);
          default:
            break;
          case 8:
            item = ((Message6 *)message)->sender;
            switch (item->item_kind - 2) {
            default:
              break;
            case 0:
              inventory->ChangeHealth(10, 0);
              inventory->AddEve(-5);
              break;
            case 1:
              if (inventory->AddFirstAidKit() != 0) {
                app8 = GetApp();
                app8->game->sound->Play(2);
                ((Prop *)((Message6 *)message)->sender)->Collect(1);
                if (GetApp()->game->level_number == 0) {
                  tip = 26;
                  tutorial = GetApp()->game->level->tutorial;
                show_tip:;
                  duration = 15;
                send_tip:;
                  tutorial->Show(duration, tip);
                }
              } else {
                tip = 14;
                tutorial = GetApp()->game->level->tutorial;
                goto show_tip;
              }
              break;
            case 3:
              if (inventory->AddDollars(item->amount) != 0) {
                dollars_total = this->inventory.dollars;
                dollars_before = this->inventory.wallet;
                item_name = (char *)((Prop *)((Message6 *)message)->sender)
                                ->LootGetName(((Message6 *)message)->sender->item_kind);
                GetApp()->game->level->messages->Add(item_name, (short)(dollars_total - dollars_before));
                SendEntityEvent((int)GetApp()->game->dispatcher, NULL, this, 0, 52, NULL);
              } else {
                GetApp()->game->level->tutorial->Show(15, 20);
              }
              pickup = ((Message6 *)message)->sender;
              wallet_total = this->inventory.wallet + pickup->amount;
              if (wallet_total > 500) {
                pickup->amount = wallet_total - 500;
              } else {
              take_pickup:;
                ((Prop *)pickup)->Collect(1);
              }
              break;
            case 5:
              get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
              if (inventory->AddEveHypo() != 0) {
                app7 = get_app();
                app7->game->sound->Play(2);
              finish_pickup:;
                pickup = ((Message6 *)message)->sender;
                goto take_pickup;
              }
              tip = 18;
              tutorial = get_app()->game->level->tutorial;
              goto show_tip;
            case 6:
              if (helpers->GetAppInstance()->game->level->has_health_upgrade != 0 ||
                  GetApp()->game->level->has_eve_upgrade != 0) {
                health_now_upgraded = this->inventory.health;
                if (health_now_upgraded >= GetApp()->game->level->values->max_health_upgraded) {
                  if (GetApp()->game->level->has_eve_upgrade != 0) {
                    eve_now_upgraded = this->inventory.eve;
                    if (eve_now_upgraded < GetApp()->game->level->values->max_eve_upgraded) {
                      goto use_station;
                    }
                  }
                  eve_again = this->inventory.eve;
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
                GetApp()->game->level->tutorial->Show(15, 8);
                inventory->ChangeHealth(GetApp()->game->level->values->meal_health_amount, 1);
                inventory->AddEve(GetApp()->game->level->values->meal_eve_amount);
                goto finish_pickup;
              }
              health_now = this->inventory.health;
              if (health_now >= GetApp()->game->level->values->max_health) {
                eve_now = this->inventory.eve;
                if (eve_now >= GetApp()->game->level->values->max_eve) {
                  goto already_full;
                }
              }
              goto use_station;
            case 25:
              health_at_super_hypo = this->inventory.health;
              helpers2 = (BrewHelpers *)GET_HELPER();
              if (helpers->GetAppInstance()->game->level->has_health_upgrade != 0) {
                if (health_at_super_hypo >= helpers2->GetAppInstance()->game->level->values->max_health_upgraded) {
                large_full:;
                  app6 = GetApp();
                  goto show_full_tip;
                }
              use_large_hypo:;
                GetApp()->game->level->tutorial->Show(60, 7);
                ((Prop *)((Message6 *)message)->sender)->Collect(1);
                heal_amount = GetApp()->game->level->values->large_hypo_amount;
                inventory->ChangeHealth(heal_amount, 1);
              } else {
                if (health_at_super_hypo >= helpers2->GetAppInstance()->game->level->values->max_health) {
                  goto large_full;
                }
                goto use_large_hypo;
              }
              break;
            case 24:
              health_at_large_hypo = this->inventory.health;
              helpers3 = (BrewHelpers *)GET_HELPER();
              if (helpers->GetAppInstance()->game->level->has_health_upgrade != 0) {
                if (health_at_large_hypo >= helpers3->GetAppInstance()->game->level->values->max_health_upgraded) {
                medium_full:;
                  app6 = GetApp();
                  goto show_full_tip;
                }
              use_medium_hypo:;
                GetApp()->game->level->tutorial->Show(60, 10);
                ((Prop *)((Message6 *)message)->sender)->Collect(1);
                heal_amount = GetApp()->game->level->values->medium_hypo_amount;
                inventory->ChangeHealth(heal_amount, 1);
              } else {
                if (health_at_large_hypo >= helpers3->GetAppInstance()->game->level->values->max_health) {
                  goto medium_full;
                }
                goto use_medium_hypo;
              }
              break;
            case 19:
              health_at_small_hypo = this->inventory.health;
              helpers4 = (BrewHelpers *)GET_HELPER();
              if (helpers->GetAppInstance()->game->level->has_health_upgrade != 0) {
                if (health_at_small_hypo >= helpers4->GetAppInstance()->game->level->values->max_health_upgraded) {
                small_full:;
                  app6 = GetApp();
                  goto show_full_tip;
                }
              use_small_hypo:;
                GetApp()->game->level->tutorial->Show(60, 9);
                ((Prop *)((Message6 *)message)->sender)->Collect(1);
                heal_amount = GetApp()->game->level->values->small_hypo_amount;
                inventory->ChangeHealth(heal_amount, 1);
              } else {
                if (health_at_small_hypo >= helpers4->GetAppInstance()->game->level->values->max_health) {
                  goto small_full;
                }
                goto use_small_hypo;
              }
              break;
            case 29:
              if (pistol->is_owned == 0) {
                if (held_object != NULL) {
                  SendEntityEvent((int)helpers->GetAppInstance()->game->dispatcher, this, held_object, 0, 22, NULL);
                }
                ((Prop *)((Message6 *)message)->sender)->Collect(1);
                pistol->is_owned = 1;
                active_hand = 1;
                switch_press_count = 0;
                weapon_index = 1;
                pending_index = 1;
                this->hands->RequestState(7, 0);
                this->inventory.pistol_ammo =
                    GetApp()->game->level->values->pistol_ammo_pickup + *(unsigned short *)&this->inventory.pistol_ammo;
                if (GetApp()->game->level->values->pistol_ammo_max < pistol->clip + this->inventory.pistol_ammo) {
                  this->inventory.pistol_ammo =
                      GetApp()->game->level->values->pistol_ammo_max - *(unsigned short *)&pistol->clip;
                }
                GetApp()->game->level->player->UpdateWeapons();
                pistol->Reload();
              } else {
                this->inventory.pistol_ammo = helpers->GetAppInstance()->game->level->values->pistol_ammo_pickup +
                                              *(unsigned short *)&this->inventory.pistol_ammo;
                if (GetApp()->game->level->values->pistol_ammo_max < pistol->clip + this->inventory.pistol_ammo) {
                  this->inventory.pistol_ammo =
                      GetApp()->game->level->values->pistol_ammo_max - *(unsigned short *)&pistol->clip;
                }
                GetApp()->game->level->player->UpdateWeapons();
                app4 = GetApp();
              refill_pistol:;
                ammo_amount = app4->game->level->values->pistol_ammo_pickup;
              set_amount:;
                ((Message6 *)message)->sender->amount = ammo_amount;
                goto finish_pickup;
              }
              break;
            case 31:
              if (item->amount > 0) {
                if (helpers->GetAppInstance()->game->level->values->pistol_ammo_max >
                    pistol->clip + this->inventory.pistol_ammo) {
                  this->inventory.pistol_ammo += *(unsigned short *)&((Message6 *)message)->sender->amount;
                  if (GetApp()->game->level->values->pistol_ammo_max < pistol->clip + this->inventory.pistol_ammo) {
                    this->inventory.pistol_ammo =
                        GetApp()->game->level->values->pistol_ammo_max - *(unsigned short *)&pistol->clip;
                  }
                  app = GetApp();
                refresh_hud:;
                  app->game->level->player->UpdateWeapons();
                  goto finish_pickup;
                }
              } else {
                if (helpers->GetAppInstance()->game->level->values->pistol_ammo_max >
                    pistol->clip + this->inventory.pistol_ammo) {
                  this->inventory.pistol_ammo = GetApp()->game->level->values->pistol_ammo_pickup +
                                                *(unsigned short *)&this->inventory.pistol_ammo;
                  if (GetApp()->game->level->values->pistol_ammo_max < pistol->clip + this->inventory.pistol_ammo) {
                    this->inventory.pistol_ammo =
                        GetApp()->game->level->values->pistol_ammo_max - *(unsigned short *)&pistol->clip;
                  }
                  GetApp()->game->level->player->UpdateWeapons();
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
                    pistol->second_clip + this->inventory.pistol_piercing_ammo) {
                  this->inventory.pistol_piercing_ammo += *(unsigned short *)&((Message6 *)message)->sender->amount;
                  if (GetApp()->game->level->values->pistol_piercing_ammo_max <
                      pistol->second_clip + this->inventory.pistol_piercing_ammo) {
                    this->inventory.pistol_piercing_ammo = GetApp()->game->level->values->pistol_piercing_ammo_max -
                                                           *(unsigned short *)&pistol->second_clip;
                  }
                  app = GetApp();
                  goto refresh_hud;
                }
              } else {
                if (helpers->GetAppInstance()->game->level->values->pistol_piercing_ammo_max >
                    pistol->second_clip + this->inventory.pistol_piercing_ammo) {
                  this->inventory.pistol_piercing_ammo = GetApp()->game->level->values->pistol_ammo_pickup +
                                                         *(unsigned short *)&this->inventory.pistol_piercing_ammo;
                  if (GetApp()->game->level->values->pistol_piercing_ammo_max <
                      pistol->second_clip + this->inventory.pistol_piercing_ammo) {
                    this->inventory.pistol_piercing_ammo =
                        GetApp()->game->level->values->pistol_piercing_ammo_max - *(unsigned short *)&pistol->clip;
                  }
                  GetApp()->game->level->player->UpdateWeapons();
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
                    pistol->third_clip + this->inventory.pistol_special_ammo) {
                  this->inventory.pistol_special_ammo += *(unsigned short *)&((Message6 *)message)->sender->amount;
                  if (GetApp()->game->level->values->pistol_special_ammo_max <
                      pistol->third_clip + this->inventory.pistol_special_ammo) {
                    this->inventory.pistol_special_ammo =
                        GetApp()->game->level->values->pistol_special_ammo_max - *(unsigned short *)&pistol->third_clip;
                  }
                  app = GetApp();
                  goto refresh_hud;
                }
              } else {
                if (helpers->GetAppInstance()->game->level->values->pistol_special_ammo_max >
                    pistol->third_clip + this->inventory.pistol_special_ammo) {
                  this->inventory.pistol_special_ammo = GetApp()->game->level->values->pistol_ammo_pickup +
                                                        *(unsigned short *)&this->inventory.pistol_special_ammo;
                  if (GetApp()->game->level->values->pistol_special_ammo_max <
                      pistol->third_clip + this->inventory.pistol_special_ammo) {
                    this->inventory.pistol_special_ammo =
                        GetApp()->game->level->values->pistol_special_ammo_max - *(unsigned short *)&pistol->third_clip;
                  }
                  GetApp()->game->level->player->UpdateWeapons();
                  app4 = GetApp();
                  goto refill_pistol;
                }
                app3 = GetApp();
                goto show_no_room;
              }
              break;
            case 27:
              if (machine_gun->is_owned == 0) {
                if (held_object != NULL) {
                  SendEntityEvent((int)helpers->GetAppInstance()->game->dispatcher, this, held_object, 0, 22, NULL);
                }
                ((Prop *)((Message6 *)message)->sender)->Collect(1);
                machine_gun->is_owned = 1;
                active_hand = 1;
                switch_press_count = 0;
                weapon_index = 2;
                pending_index = 2;
                this->hands->RequestState(7, 0);
                this->inventory.machine_gun_ammo = GetApp()->game->level->values->machine_gun_ammo_pickup +
                                                   *(unsigned short *)&this->inventory.machine_gun_ammo;
                if (GetApp()->game->level->values->machine_gun_ammo_max <
                    machine_gun->clip + this->inventory.machine_gun_ammo) {
                  this->inventory.machine_gun_ammo =
                      GetApp()->game->level->values->machine_gun_ammo_max - *(unsigned short *)&machine_gun->clip;
                }
                GetApp()->game->level->player->UpdateWeapons();
                machine_gun->Reload();
              } else {
                this->inventory.machine_gun_ammo =
                    helpers->GetAppInstance()->game->level->values->machine_gun_ammo_pickup +
                    *(unsigned short *)&this->inventory.machine_gun_ammo;
                if (GetApp()->game->level->values->machine_gun_ammo_max <
                    machine_gun->clip + this->inventory.machine_gun_ammo) {
                  this->inventory.machine_gun_ammo =
                      GetApp()->game->level->values->machine_gun_ammo_max - *(unsigned short *)&machine_gun->clip;
                }
                GetApp()->game->level->player->UpdateWeapons();
                app5 = GetApp();
              refill_machine_gun:;
                ammo_amount = app5->game->level->values->machine_gun_ammo_pickup;
                goto set_amount;
              }
              break;
            case 30:
              if (item->amount > 0) {
                if (helpers->GetAppInstance()->game->level->values->machine_gun_ammo_max >
                    machine_gun->clip + this->inventory.machine_gun_ammo) {
                  this->inventory.machine_gun_ammo += *(unsigned short *)&((Message6 *)message)->sender->amount;
                  if (GetApp()->game->level->values->machine_gun_ammo_max <
                      machine_gun->clip + this->inventory.machine_gun_ammo) {
                    this->inventory.machine_gun_ammo =
                        GetApp()->game->level->values->machine_gun_ammo_max - *(unsigned short *)&machine_gun->clip;
                  }
                  app = GetApp();
                  goto refresh_hud;
                }
              } else {
                if (helpers->GetAppInstance()->game->level->values->machine_gun_ammo_max >
                    machine_gun->clip + this->inventory.machine_gun_ammo) {
                  this->inventory.machine_gun_ammo = GetApp()->game->level->values->machine_gun_ammo_pickup +
                                                     *(unsigned short *)&this->inventory.machine_gun_ammo;
                  if (GetApp()->game->level->values->machine_gun_ammo_max <
                      machine_gun->clip + this->inventory.machine_gun_ammo) {
                    this->inventory.machine_gun_ammo =
                        GetApp()->game->level->values->machine_gun_ammo_max - *(unsigned short *)&machine_gun->clip;
                  }
                  GetApp()->game->level->player->UpdateWeapons();
                  app5 = GetApp();
                  goto refill_machine_gun;
                }
                app3 = GetApp();
                goto show_no_room;
              }
              break;
            case 26:
              if (shotgun->is_owned == 0) {
                if (held_object != NULL) {
                  SendEntityEvent((int)helpers->GetAppInstance()->game->dispatcher, this, held_object, 0, 22, NULL);
                }
                ((Prop *)((Message6 *)message)->sender)->Collect(1);
                shotgun->is_owned = 1;
                active_hand = 1;
                switch_press_count = 0;
                weapon_index = 3;
                pending_index = 3;
                this->hands->RequestState(7, 0);
                this->inventory.shotgun_ammo = GetApp()->game->level->values->shotgun_ammo_pickup +
                                               *(unsigned short *)&this->inventory.shotgun_ammo;
                if (GetApp()->game->level->values->shotgun_ammo_max < shotgun->clip + this->inventory.shotgun_ammo) {
                  this->inventory.shotgun_ammo =
                      GetApp()->game->level->values->shotgun_ammo_max - *(unsigned short *)&shotgun->clip;
                }
                GetApp()->game->level->player->UpdateWeapons();
                shotgun->Reload();
              } else {
                this->inventory.shotgun_ammo = helpers->GetAppInstance()->game->level->values->shotgun_ammo_pickup +
                                               *(unsigned short *)&this->inventory.shotgun_ammo;
                if (GetApp()->game->level->values->shotgun_ammo_max < shotgun->clip + this->inventory.shotgun_ammo) {
                  this->inventory.shotgun_ammo =
                      GetApp()->game->level->values->shotgun_ammo_max - *(unsigned short *)&shotgun->clip;
                }
                GetApp()->game->level->player->UpdateWeapons();
                app2 = GetApp();
              refill_shotgun:;
                ammo_amount = app2->game->level->values->shotgun_ammo_pickup;
                goto set_amount;
              }
              break;
            case 34:
              if (item->amount > 0) {
                if (helpers->GetAppInstance()->game->level->values->shotgun_ammo_max >
                    shotgun->clip + this->inventory.shotgun_ammo) {
                  this->inventory.shotgun_ammo += *(unsigned short *)&((Message6 *)message)->sender->amount;
                  if (GetApp()->game->level->values->shotgun_ammo_max < shotgun->clip + this->inventory.shotgun_ammo) {
                    this->inventory.shotgun_ammo =
                        GetApp()->game->level->values->shotgun_ammo_max - *(unsigned short *)&shotgun->clip;
                  }
                  app = GetApp();
                  goto refresh_hud;
                }
              } else {
                if (helpers->GetAppInstance()->game->level->values->shotgun_ammo_max >
                    shotgun->clip + this->inventory.shotgun_ammo) {
                  this->inventory.shotgun_ammo = GetApp()->game->level->values->shotgun_ammo_pickup +
                                                 *(unsigned short *)&this->inventory.shotgun_ammo;
                  if (GetApp()->game->level->values->shotgun_ammo_max < shotgun->clip + this->inventory.shotgun_ammo) {
                    this->inventory.shotgun_ammo =
                        GetApp()->game->level->values->shotgun_ammo_max - *(unsigned short *)&shotgun->clip;
                  }
                  GetApp()->game->level->player->UpdateWeapons();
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
                    shotgun->second_clip + this->inventory.shotgun_second_ammo) {
                  this->inventory.shotgun_second_ammo += *(unsigned short *)&((Message6 *)message)->sender->amount;
                  if (GetApp()->game->level->values->shotgun_second_ammo_max <
                      shotgun->second_clip + this->inventory.shotgun_second_ammo) {
                    this->inventory.shotgun_second_ammo = GetApp()->game->level->values->shotgun_second_ammo_max -
                                                          *(unsigned short *)&shotgun->second_clip;
                  }
                  app = GetApp();
                  goto refresh_hud;
                }
              } else {
                if (helpers->GetAppInstance()->game->level->values->shotgun_second_ammo_max >
                    shotgun->second_clip + this->inventory.shotgun_second_ammo) {
                  this->inventory.shotgun_second_ammo = GetApp()->game->level->values->shotgun_ammo_pickup +
                                                        *(unsigned short *)&this->inventory.shotgun_second_ammo;
                  if (GetApp()->game->level->values->shotgun_second_ammo_max <
                      shotgun->second_clip + this->inventory.shotgun_second_ammo) {
                    this->inventory.shotgun_second_ammo = GetApp()->game->level->values->shotgun_second_ammo_max -
                                                          *(unsigned short *)&shotgun->second_clip;
                  }
                  GetApp()->game->level->player->UpdateWeapons();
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
                    shotgun->third_clip + this->inventory.shotgun_third_ammo) {
                  this->inventory.shotgun_third_ammo += *(unsigned short *)&((Message6 *)message)->sender->amount;
                  if (GetApp()->game->level->values->shotgun_third_ammo_max <
                      shotgun->third_clip + this->inventory.shotgun_third_ammo) {
                    this->inventory.shotgun_third_ammo =
                        GetApp()->game->level->values->shotgun_third_ammo_max - *(unsigned short *)&shotgun->third_clip;
                  }
                  app = GetApp();
                  goto refresh_hud;
                }
              } else {
                if (helpers->GetAppInstance()->game->level->values->shotgun_third_ammo_max >
                    shotgun->third_clip + this->inventory.shotgun_third_ammo) {
                  this->inventory.shotgun_third_ammo = GetApp()->game->level->values->shotgun_ammo_pickup +
                                                       *(unsigned short *)&this->inventory.shotgun_third_ammo;
                  if (GetApp()->game->level->values->shotgun_third_ammo_max <
                      shotgun->third_clip + this->inventory.shotgun_third_ammo) {
                    this->inventory.shotgun_third_ammo =
                        GetApp()->game->level->values->shotgun_third_ammo_max - *(unsigned short *)&shotgun->third_clip;
                  }
                  GetApp()->game->level->player->UpdateWeapons();
                  app2 = GetApp();
                  goto refill_shotgun;
                }
                app3 = GetApp();
                goto show_no_room;
              }
              break;
            case 28:
              if (grenade_launcher->is_owned == 0) {
                if (held_object != NULL) {
                  SendEntityEvent((int)helpers->GetAppInstance()->game->dispatcher, this, held_object, 0, 22, NULL);
                }
                ((Prop *)((Message6 *)message)->sender)->Collect(1);
                grenade_launcher->is_owned = 1;
                active_hand = 1;
                switch_press_count = 0;
                weapon_index = 4;
                pending_index = 4;
                this->hands->RequestState(7, 0);
                this->inventory.grenade_ammo = GetApp()->game->level->values->grenade_ammo_pickup +
                                               *(unsigned short *)&this->inventory.grenade_ammo;
                if (GetApp()->game->level->values->grenade_ammo_max <
                    grenade_launcher->clip + this->inventory.grenade_ammo) {
                  this->inventory.grenade_ammo = GetApp()->game->level->values->grenade_ammo_max;
                }
                GetApp()->game->level->player->UpdateWeapons();
                grenade_launcher->Reload();
              } else {
                this->inventory.grenade_ammo = helpers->GetAppInstance()->game->level->values->grenade_ammo_pickup +
                                               *(unsigned short *)&this->inventory.grenade_ammo;
                if (GetApp()->game->level->values->grenade_ammo_max <
                    grenade_launcher->clip + this->inventory.grenade_ammo) {
                  this->inventory.grenade_ammo = GetApp()->game->level->values->grenade_ammo_max;
                }
                GetApp()->game->level->player->UpdateWeapons();
                ammo_amount = GetApp()->game->level->values->grenade_ammo_pickup;
                goto set_amount;
              }
              break;
            case 37:
              this->inventory.bonus_item_count = *(unsigned short *)&this->inventory.bonus_item_count + 1;
              ((Prop *)((Message6 *)message)->sender)->Collect(1);
              if (GetApp()->game->level->is_bonus_tip_shown == 0) {
                GetApp()->game->level->tutorial->Show(60, 21);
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
            helpers->GetAppInstance()->game->level->event_sender = ((Message6 *)message)->sender;
            switch_press_count = 0;
            current_level = GetApp()->game->level;
            GetApp();
            current_level->StartCutscene(1);
            break;
          case 31:
            wrench->is_owned = 1;
            active_hand = 1;
            switch_press_count = 0;
            weapon_index = 0;
            PlaceHandModel(1);
            this->hands->RequestState(7, 0);
            GetApp()->game->level->tutorial->Clear();
            tip_number = GetApp()->game->level->tutorial->text_page + 2;
            GetApp()->game->level->tutorial->Show(60, tip_number);
            StartVoiceLine(51, 0);
            STRCPY(((char *)((int)GetApp()->game->level + 388)), empty_text3);
            break;
          }
        } else {
          switch (message_id) {
          case 39:
            control_mode = 0;
          default:
            break;
          case 36:
            attacker = ((Message6 *)message)->sender;
            UpdateHitAngle((EventSender *)message_id, extra);
            break;
          }
        }
      } else {
        state_level = helpers->GetAppInstance()->game->level;
        next_state = 2;
        state_level->ChangeState(next_state, 10);
      }
    } else {
      if (invulnerable_timer > 1) {
        return 0;
      }
      attacker = ((Message6 *)message)->sender;
      UpdateHitAngle((EventSender *)message_id, extra);
      if (((Message6 *)message)->data != NULL) {
        inventory->ChangeHealth((short)-((Message6 *)message)->data->unknown_0, 0);
        hurt_timer = 10;
        app9 = GetApp();
        app9->game->sound->Play(54);
      }
      attacker_type = attacker->sender_type;
      if (attacker_type == 2 && this->inventory.has_shock_tonic != 0) {
        if (attacker->unknown_270 == 1) {
          damage = GetApp()->game->level->values->shock_tonic_damage;
          SendEntityEvent((int)GetApp()->game->dispatcher, this, (Entity *)attacker, 0, 17, (char *)&damage);
          hit_count = *(signed char *)&shock_hit_count;
          shock_hit_count = (signed char)(hit_count + 1);
          if (((hit_count + 1) & 3) == 0) {
            SendEntityEvent((int)GetApp()->game->dispatcher, this, (Entity *)attacker, 0, 18, NULL);
            app10 = GetApp();
            app10->game->level->effects->Add(20, &point, 10, this);
          }
        }
      } else if (attacker_type == 14 && this->inventory.has_shock_tonic != 0) {
        damage = GetApp()->game->level->values->shock_tonic_damage;
        SendEntityEvent((int)GetApp()->game->dispatcher, this, (Entity *)attacker, 0, 17, (char *)&damage);
        turret_hit_count = *(signed char *)&shock_hit_count;
        shock_hit_count = (signed char)(turret_hit_count + 1);
        if (((turret_hit_count + 1) & 3) == 0) {
          SendEntityEvent((int)GetApp()->game->dispatcher, this, (Entity *)attacker, 0, 18, NULL);
          app10 = GetApp();
          app10->game->level->effects->Add(20, &point, 10, this);
        }
      }
      if (this->inventory.health <= 20) {
        medkits = this->inventory.medkit_count;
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
      reward_source = ((Message6 *)message)->sender;
      AT(short, &point, 8) = reward_source->unknown_388;
      AT(short, &point, 10) = reward_source->unknown_389;
      helpers->GetAppInstance()->game->level->event_sender = ((Message6 *)message)->sender;
      point.y = (int)GetApp()->game->level->shop->TranslateItemCode(point.z);
      helpers5 = (BrewHelpers *)GET_HELPER();
      if (GetApp()->game->level->reward_dialog == NULL) {
        helpers5->GetAppInstance()->game->unknown_22c = 1;
        dialog = RewardDialog_Create(NULL, AT(short, &point, 4), AT(short, &point, 6));
        app13 = GetApp();
      } else {
        if (helpers5->GetAppInstance()->game->level->reward_dialog != NULL) {
          app14 = GetApp();
          delete app14->game->level->reward_dialog;
          GetApp()->game->level->reward_dialog = NULL;
        }
        GetApp()->game->unknown_22c = 1;
        dialog = RewardDialog_Create(NULL, AT(short, &point, 4), AT(short, &point, 6));
        app13 = GetApp();
      }
      app13->game->level->reward_dialog = dialog;
      GetApp()->game->level->ChangeState(8, 10);
      if (AT(unsigned short, &point, 8) != 1) {
        break;
      }
      if (AT(short, &point, 10) == 1) {
        switch_press_count = 0;
      } else {
        switch (AT(short, &point, 10)) {
        case 3:
          if (telekinesis->is_owned != 0) {
            SelectPlasmid(1, 2);
          }
          first_trigger = (FirstTrigger *)GetApp()->game->FindEntityByName("zTRIGGER_10");
          second_trigger = GetApp()->game->FindEntityByName("zTRIGGER_20");
          if (second_trigger != NULL && first_trigger->unknown_74 == 0) {
            SendEntityEvent((int)GetApp()->game->dispatcher, this, second_trigger, 0, 38, NULL);
          }
          if (first_trigger->unknown_74 == 1) {
            first_trigger->unknown_74 = 0;
          }
          break;
        case 2:
          if (incinerate->is_owned == 0) {
            break;
          }
          SelectPlasmid(1, 1);
          break;
        }
      }
      tip_delay = 310;
      break;
    case 3:
      app15 = helpers->GetAppInstance();
      app15->game->sound->Play(49);
      if (held_object != NULL) {
        SendEntityEvent((int)GetApp()->game->dispatcher, this, held_object, 0, 22, NULL);
        this->hands->ChangeStateById(1);
      }
      hands = this->hands;
      hands_state_id = 5;
      hands->ChangeStateById(hands_state_id);
      break;
    case 18:
      unknown_1ec = *(short *)((Message6 *)message)->data;
      if (*(unsigned short *)&unknown_1ec != 5) {
        is_controls_locked = 1;
      }
      if (held_object == NULL) {
        return 0;
      }
      SendEntityEvent((int)GetApp()->game->dispatcher, this, held_object, 0, 22, NULL);
      held_object = NULL;
      hands = this->hands;
      hands_state_id = 1;
      hands->ChangeStateById(hands_state_id);
      break;
    case 19:
      is_controls_locked = 0;
      break;
    case 0:
      if (held_object != NULL) {
        SendEntityEvent((int)helpers->GetAppInstance()->game->dispatcher, this, held_object, 0, 22, NULL);
      }
      weapon_cycle_step = 0;
      weapon_slot = 1;
      do {
        if (AT(unsigned char, *(int *)((int)this + weapon_slot * 4 + 504), 91) != 0) {
          owned_count = owned_weapon_count;
          owned_weapon_count = owned_count + 1;
        }
        weapon_slot = (short)(weapon_slot + 1);
      } while (weapon_slot < 5);
      is_input_locked = 1;
      break;
    case 15:
      if (held_object != NULL) {
        SendEntityEvent((int)helpers->GetAppInstance()->game->dispatcher, this, held_object, 0, 22, NULL);
      }
      is_unwinding_weapons = 1;
      step_count = *(signed char *)&weapon_cycle_step;
      for (i = 0; step_count > i; i = (short)(i + 1)) {
      }
      break;
    case 1:
      if (helpers->GetAppInstance()->game->level_number == 1) {
        GetApp()->game->SetPauseOverride();
      }
      *(signed char *)&pending_hand = *(signed char *)&active_hand;
      active_hand = 0;
      break;
    case 2:
      if (helpers->GetAppInstance()->game->level_number == 1) {
        GetApp()->game->ClearPauseOverride();
      }
      *(signed char *)&active_hand = *(signed char *)&pending_hand;
      this->hands->RequestState(7, 0);
      break;
    case 20:
      control_mode = 2;
      break;
    case 9:
      if (((Message6 *)message)->sender->is_active == 0) {
        return 0;
      }
      loot_target = ((Message6 *)message)->sender;
      next_state = 19;
      state_level = GetApp()->game->level;
      state_level->ChangeState(next_state, 10);
      break;
    case 8:
      app12 = helpers->GetAppInstance();
      app12->game->sound->Play(54);
      inventory->ChangeHealth(-5, 0);
      is_stunned = 1;
      if (this->inventory.health > 20) {
        break;
      }
      medkits_left = this->inventory.medkit_count;
      if (medkits_left > 0) {
        break;
      }
      app11 = GetApp();
      goto warn_low_health;
    case 10:
      helpers->GetAppInstance()->game->level->loot_window->show_dollars = 1;
      break;
    case 11:
      helpers->GetAppInstance()->game->level->loot_window->show_adam = (Sprite *)1;
      break;
    case 13:
      if (AT(unsigned char, ((Message6 *)message)->sender, 329) == 2) {
        attacker = NULL;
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

int Player::HandleWindowInput() {
  unsigned char level_state;
  App *app;
  App *app2;
  int next_weapon;
  Weapon *weapon;
  Player *weapon_owner;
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
  Player *plasmid_owner;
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
  PlayerCamera *panel;
  Player *hack_player;
  Player *container_player;
  Player *loot_player;
  Player *body_player;

  level_state = *(signed char *)&GetApp()->game->level->state;
  if (level_state == 14) {
    return 1;
  }
  if (level_state <= 14) {
    switch (level_state) {
    default:
      break;
    case 5:
      if (attacker == NULL) {
        return 1;
      }
      if (((Block27 *)attacker)->unknown_4 == 6) {
        LootContainer_Update(&((Block27 *)attacker)->loot_container);
        hack_player = this;
        hack_player->Update(NULL);
        if (is_moving == 0 && ((Block28 *)loot_target)->unknown_74 != 0) {
          return 1;
        }
        app12 = GetApp();
      } else {
        LootContainer_Update(&((Block28 *)loot_target)->loot_container_2);
        container_player = this;
        container_player->Update(NULL);
        if (is_moving == 0 && ((Block28 *)loot_target)->unknown_74 != 0) {
          return 1;
        }
        app12 = GetApp();
      }
      app12->game->level->ChangeState(35, 0);
      break;
    case 3:
    case 4:
      VCALL(unknown_434, ENTITY_UPDATE)(unknown_434, 0);
      ((Block142 *)unknown_434)->unknown_3c = 1;
      if (is_moving == 0 && ((Block142 *)unknown_434)->unknown_74 != 0) {
        return 1;
      }
      app12 = GetApp();
      app12->game->level->ChangeState(35, 0);
      break;
    case 9:
      if (active_hand == 1) {
        app = GetApp();
        if (app->game->input->IsKeyDown(KEY_LEFT) == 0) {
          select_key = KEY_5;
          app2 = GetApp();
          weapon_owner = this;
          if (app2->game->input->IsKeyDown(KEY_4) == 0) {
            goto next_step_2;
          }
        }
        next_weapon = weapon_index + 1;
        weapon_index = next_weapon;
        if (next_weapon > 4) {
          weapon_index = 0;
        }
        weapon = (Weapon *)*(int *)((int)this + weapon_index * 4 + 504);
        weapon_owner = this;
        first_weapon_slot = 0;
        select_key = KEY_5;
        if (weapon != NULL) {
          weapon_owner = this;
          if (weapon->is_owned != 0) {
            weapon_owner = this;
            is_weapon_owned = 1;
          } else {
            is_weapon_owned = 0;
          }
        } else {
          do {
          next_step:;
            skipped_weapon = weapon_owner->weapon_index + 1;
            weapon_owner->weapon_index = skipped_weapon;
            if (skipped_weapon <= 4) {
              continue;
            }
            weapon_owner->weapon_index = first_weapon_slot;
          } while (*(int *)((int)weapon_owner + weapon_owner->weapon_index * 4 + 504) == 0);
          if (AT(unsigned char, *(int *)((int)weapon_owner + weapon_owner->weapon_index * 4 + 504), 91) != 0) {
            is_weapon_owned = 1;
          } else {
            is_weapon_owned = 0;
          }
        }
        if (is_weapon_owned == 0) {
          goto next_step;
        }
        GetApp()->game->QueueKeyRelease(KEY_LEFT);
        GetApp()->game->QueueKeyRelease(KEY_4);
      next_step_2:;
        app3 = GetApp();
        if (app3->game->input->IsKeyDown(KEY_RIGHT) == 0) {
          app4 = GetApp();
          if (app4->game->input->IsKeyDown(KEY_6) == 0) {
            goto next_step_4;
          }
        }
        previous_weapon = weapon_index - 1;
        weapon_index = previous_weapon;
        if (previous_weapon < 0 || previous_weapon > 4) {
          weapon_index = 4;
        }
        earlier_weapon = (Weapon *)*(int *)((int)this + weapon_index * 4 + 504);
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
            skipped_previous_weapon = weapon_owner->weapon_index - 1;
            weapon_owner->weapon_index = skipped_previous_weapon;
            if (skipped_previous_weapon >= 0 && skipped_previous_weapon <= 4) {
              continue;
            }
            weapon_owner->weapon_index = last_weapon_slot;
          } while (*(int *)((int)weapon_owner + weapon_owner->weapon_index * 4 + 504) == 0);
          if (AT(unsigned char, *(int *)((int)weapon_owner + weapon_owner->weapon_index * 4 + 504), 91) != 0) {
            is_earlier_weapon_owned = 1;
          } else {
            is_earlier_weapon_owned = 0;
          }
        }
        if (is_earlier_weapon_owned == 0) {
          goto next_step_3;
        }
        GetApp()->game->QueueKeyRelease(KEY_RIGHT);
        GetApp()->game->QueueKeyRelease(KEY_6);
      next_step_4:;
        *(signed char *)&pending_index = AT(signed char, this, 540);
        app5 = GetApp();
        if (app5->game->input->IsKeyDown(KEY_SELECT) == 0) {
          app6 = GetApp();
          if (app6->game->input->IsKeyDown(KEY_5) == 0) {
            goto done_2;
          }
        }
        if (GetApp()->game->level->tutorial->GetPageNumber() == 3 ||
            GetApp()->game->level->tutorial->GetPageNumber() == 4) {
          GetApp()->game->level->tutorial->Clear();
        }
        hands->ChangeStateById(7);
        GetApp()->game->level->ChangeState(12, 50);
        app7 = GetApp();
        app7->game->QueueKeyRelease(select_key);
      } else {
        if (active_hand != 2) {
          return 1;
        }
        app8 = GetApp();
        if (app8->game->input->IsKeyDown(KEY_LEFT) == 0) {
          base_pointer = (BasePointer *)0x60100000;
          previous_key = KEY_6;
          select_key = KEY_5;
          app9 = GetApp();
          plasmid_owner = this;
          if (app9->game->input->IsKeyDown(KEY_4) == 0) {
            goto next_step_6;
          }
        }
        next_plasmid = plasmid_index + 1;
        plasmid_index = next_plasmid;
        if (next_plasmid > 2) {
          plasmid_index = 0;
        }
        plasmid = (Plasmid *)*(int *)((int)this + plasmid_index * 4 + 524);
        plasmid_owner = this;
        first_plasmid_slot = 0;
        base_pointer = (BasePointer *)0x60100000;
        previous_key = KEY_6;
        select_key = KEY_5;
        if (plasmid != NULL) {
          plasmid_owner = this;
          if (plasmid->is_owned != 0) {
            plasmid_owner = this;
            is_plasmid_owned = 1;
          } else {
            is_plasmid_owned = 0;
          }
        } else {
          do {
          next_step_5:;
            skipped_plasmid = plasmid_owner->plasmid_index + 1;
            plasmid_owner->plasmid_index = skipped_plasmid;
            if (skipped_plasmid <= 2) {
              continue;
            }
            plasmid_owner->plasmid_index = first_plasmid_slot;
          } while (*(int *)((int)plasmid_owner + plasmid_owner->plasmid_index * 4 + 524) == 0);
          if (AT(unsigned char, *(int *)((int)plasmid_owner + plasmid_owner->plasmid_index * 4 + 524), 86) != 0) {
            is_plasmid_owned = 1;
          } else {
            is_plasmid_owned = 0;
          }
        }
        if (is_plasmid_owned == 0) {
          goto next_step_5;
        }
        GetApp()->game->QueueKeyRelease(KEY_LEFT);
        GetApp()->game->QueueKeyRelease(KEY_4);
      next_step_6:;
        app10 = GetApp();
        if (app10->game->input->IsKeyDown(KEY_RIGHT) == 0) {
          app11 = GetApp();
          if (app11->game->input->IsKeyDown(KEY_6) == 0) {
            goto next_step_7;
          }
        }
        previous_plasmid = plasmid_index - 1;
        plasmid_index = previous_plasmid;
        if (previous_plasmid < 0) {
          plasmid_index = 2;
        }
        last_plasmid_slot = 2;
        right_key = KEY_RIGHT;
        if (*(int *)((int)this + plasmid_index * 4 + 524) != 0) {
        done:;
        }
        do {
          if (AT(unsigned char, *(int *)((int)plasmid_owner + plasmid_owner->plasmid_index * 4 + 524), 86) != 0) {
            ((Game *)AT(int, ((Function)AT(int, AT(int, base_pointer, -4), 192))(), 32))->QueueKeyRelease(right_key);
            ((Game *)AT(int, ((Function)AT(int, AT(int, base_pointer, -4), 192))(), 32))->QueueKeyRelease(previous_key);
          next_step_7:;
            *(signed char *)&plasmid_owner->pending_index = AT(signed char, plasmid_owner, 544);
            input_app = (InputApp *)((Function)AT(int, AT(int, base_pointer, -4), 192))();
            if (VCALL(input_app->unknown_20->unknown_1c8, 4)(input_app->unknown_20->unknown_1c8, KEY_SELECT) == 0) {
              second_input_app = (SecondInputApp *)((Function)AT(int, AT(int, base_pointer, -4), 192))();
              if (VCALL(second_input_app->unknown_20->unknown_1c8, 4)(second_input_app->unknown_20->unknown_1c8,
                                                                      select_key) == 0) {
                return 1;
              }
            }
            plasmid_owner->hands->ChangeStateById(7);
            ((Level *)AT(int, AT(int, ((Function)AT(int, AT(int, base_pointer, -4), 192))(), 32), 492))
                ->ChangeState(12, 50);
            app7 = (App *)((Function)AT(int, AT(int, base_pointer, -4), 192))();
            app7->game->QueueKeyRelease(select_key);
            return 1;
          }
          skipped_previous_plasmid = plasmid_owner->plasmid_index - 1;
          plasmid_owner->plasmid_index = skipped_previous_plasmid;
          if (skipped_previous_plasmid >= 0) {
            continue;
          }
          plasmid_owner->plasmid_index = last_plasmid_slot;
        } while (*(int *)((int)plasmid_owner + plasmid_owner->plasmid_index * 4 + 524) == 0);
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
      if (AT(unsigned char, hands->current_state, 184) != 8) {
        hands->ChangeStateById(1);
      }
      break;
    case 20:
      LootContainer_Update(&((Block28 *)loot_target)->loot_container);
      loot_player = this;
      loot_player->Update(NULL);
      if (is_moving == 0 && ((Block28 *)loot_target)->unknown_74 != 0) {
        return 1;
      }
      app12 = GetApp();
      app12->game->level->ChangeState(35, 0);
      break;
    case 19:
      LootContainer_Update(&((Block28 *)loot_target)->loot_container);
      body_player = this;
      body_player->Update(NULL);
      if (is_moving == 0 && ((Block28 *)loot_target)->unknown_74 != 0) {
        return 1;
      }
      app12 = GetApp();
      app12->game->level->ChangeState(35, 0);
      break;
    case 18:
      if (GetApp()->game->level->previous_state != 14) {
        break;
      }
      panel = camera;
      panel->SetView(0);
      break;
    }
  }
done_2:;
  return 1;
}

int Player_IsFacingTarget(PlayerView3 *player, Entity *target) {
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
  Entity *seen;
  PlayerView3 *looker;
  Entity *looked_at;

  player_position.Copy2(player->offset);
  seen = target;
  GET_POSITION(seen, &point);
  target_position.Copy2(&point);
  point.Subtract(&target_position, &player_position);
  to_target.Copy2(&point);
  to_target.Normalize();
  if (target->type != 25) {
    collision = GetApp()->game->level->collision;
    app = GetApp();
    point.Add(&app->game->level->camera->position, (Vec3 *)((int)app->game->level->camera + 256));
    if (1 != collision->tree->HasLineOfSight(&point, (Target3 *)target)) {
      return 0;
    }
  }
  Entity_GetFacing(&point, (Entity *)player);
  forward.Copy2(&point);
  facing_dot = (int)forward.Dot(&to_target);
  distance = (int)GetApp()->game->level->collision->tree->GetDistance(player->offset, &target_position);
  if (facing_dot > 0 && distance < 0x1e0000) {
    looker = player;
    GET_POSITION(looker, &player_point);
    looked_at = target;
    GET_POSITION(looked_at, &target_point);
    point.Subtract(&player_point, &target_point);
    Entity_GetFacing(&player_point, (Entity *)player);
    point.y = 0;
    player_point.y = 0;
    point.Normalize();
    player_point.Normalize();
    if ((unsigned int)(((int)ArcCos((int)point.Dot(&player_point)) >> 16) - 161) < 39) {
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
    methods = (MethodOffsets *)AT(int, weapon, 0);
    method_offset = methods->method_offset_2;
    METHOD(METHOD_ADDRESS(method_offset, methods))(weapon);
  }
  return 0;
}

void Player::LoadHandAnimations() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char anim_electrobolt_alert[100];
    char anim_electrobolt_walk[100];
    char anim_electrobolt_attack[100];
    char anim_electrobolt_walk_2[100];
    char anim_incinerate_idle[100];
    char anim_incinerate_shoot[100];
    char anim_incinerate_enter[100];
    char anim_incinerate_walk[100];
    char anim_incinerate_exit[100];
    char anim_littlesister_harvest[100];
    char anim_littlesister_rescue[100];
    char anim_machinegun_alert[100];
    char anim_machinegun_shoot[100];
    char anim_machinegun_walk[100];
    char anim_machinegun_reload[100];
    char anim_grenadelauncher_alert[100];
    char anim_grenadelauncher_shoot[100];
    char anim_grenadelauncher_walk[100];
    char anim_grenadelauncher_reload[100];
    char anim_revolver_alert[100];
    char anim_revolver_reload[100];
    char anim_revolver_shoot[100];
    char anim_revolver_walk[100];
    char anim_shotgun_alert[100];
    char anim_shotgun_shoot[100];
    char anim_shotgun_reload[100];
    char anim_shotgun_walk[100];
    char anim_telekinesis_idle[100];
    char anim_telekinesis_alert_to_grab[100];
    char anim_telekinesis_grab_idle[100];
    char anim_telekinesis_walk[100];
    char anim_telekinesis_grab_walk[100];
    char anim_telekinesis_shoot[100];
    char anim_wrench_alert[100];
    char anim_wrench_swing_attack_1[100];
    char anim_wrench_swing_attack_2[100];
    char anim_wrench_walk[100];
    char anim_electrobolt_enter[100];
    char anim_electrobolt_exit[100];
    char anim_grenadelauncher_enter[100];
    char anim_grenadelauncher_exit[100];
    char anim_machinegun_enter[100];
    char anim_machinegun_exit[100];
    char anim_revolver_enter[100];
    char anim_revolver_exit[100];
    char anim_shotgun_enter[100];
    char anim_shotgun_exit[100];
    char anim_telekinesis_enter[100];
    char anim_telekinesis_exit[100];
    char anim_wrench_enter[100];
    char anim_wrench_exit[100];
    char anim_tennenbaum_cut_scene_hand[100];
    char anim_hand_slug[200];
  } together;
  auto &anim_electrobolt_alert = together.anim_electrobolt_alert;
  auto &anim_electrobolt_walk = together.anim_electrobolt_walk;
  auto &anim_electrobolt_attack = together.anim_electrobolt_attack;
  auto &anim_electrobolt_walk_2 = together.anim_electrobolt_walk_2;
  auto &anim_incinerate_idle = together.anim_incinerate_idle;
  auto &anim_incinerate_shoot = together.anim_incinerate_shoot;
  auto &anim_incinerate_enter = together.anim_incinerate_enter;
  auto &anim_incinerate_walk = together.anim_incinerate_walk;
  auto &anim_incinerate_exit = together.anim_incinerate_exit;
  auto &anim_littlesister_harvest = together.anim_littlesister_harvest;
  auto &anim_littlesister_rescue = together.anim_littlesister_rescue;
  auto &anim_machinegun_alert = together.anim_machinegun_alert;
  auto &anim_machinegun_shoot = together.anim_machinegun_shoot;
  auto &anim_machinegun_walk = together.anim_machinegun_walk;
  auto &anim_machinegun_reload = together.anim_machinegun_reload;
  auto &anim_grenadelauncher_alert = together.anim_grenadelauncher_alert;
  auto &anim_grenadelauncher_shoot = together.anim_grenadelauncher_shoot;
  auto &anim_grenadelauncher_walk = together.anim_grenadelauncher_walk;
  auto &anim_grenadelauncher_reload = together.anim_grenadelauncher_reload;
  auto &anim_revolver_alert = together.anim_revolver_alert;
  auto &anim_revolver_reload = together.anim_revolver_reload;
  auto &anim_revolver_shoot = together.anim_revolver_shoot;
  auto &anim_revolver_walk = together.anim_revolver_walk;
  auto &anim_shotgun_alert = together.anim_shotgun_alert;
  auto &anim_shotgun_shoot = together.anim_shotgun_shoot;
  auto &anim_shotgun_reload = together.anim_shotgun_reload;
  auto &anim_shotgun_walk = together.anim_shotgun_walk;
  auto &anim_telekinesis_idle = together.anim_telekinesis_idle;
  auto &anim_telekinesis_alert_to_grab = together.anim_telekinesis_alert_to_grab;
  auto &anim_telekinesis_grab_idle = together.anim_telekinesis_grab_idle;
  auto &anim_telekinesis_walk = together.anim_telekinesis_walk;
  auto &anim_telekinesis_grab_walk = together.anim_telekinesis_grab_walk;
  auto &anim_telekinesis_shoot = together.anim_telekinesis_shoot;
  auto &anim_wrench_alert = together.anim_wrench_alert;
  auto &anim_wrench_swing_attack_1 = together.anim_wrench_swing_attack_1;
  auto &anim_wrench_swing_attack_2 = together.anim_wrench_swing_attack_2;
  auto &anim_wrench_walk = together.anim_wrench_walk;
  auto &anim_electrobolt_enter = together.anim_electrobolt_enter;
  auto &anim_electrobolt_exit = together.anim_electrobolt_exit;
  auto &anim_grenadelauncher_enter = together.anim_grenadelauncher_enter;
  auto &anim_grenadelauncher_exit = together.anim_grenadelauncher_exit;
  auto &anim_machinegun_enter = together.anim_machinegun_enter;
  auto &anim_machinegun_exit = together.anim_machinegun_exit;
  auto &anim_revolver_enter = together.anim_revolver_enter;
  auto &anim_revolver_exit = together.anim_revolver_exit;
  auto &anim_shotgun_enter = together.anim_shotgun_enter;
  auto &anim_shotgun_exit = together.anim_shotgun_exit;
  auto &anim_telekinesis_enter = together.anim_telekinesis_enter;
  auto &anim_telekinesis_exit = together.anim_telekinesis_exit;
  auto &anim_wrench_enter = together.anim_wrench_enter;
  auto &anim_wrench_exit = together.anim_wrench_exit;
  auto &anim_tennenbaum_cut_scene_hand = together.anim_tennenbaum_cut_scene_hand;
  auto &anim_hand_slug = together.anim_hand_slug;
#else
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
#endif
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
      helpers = (BrewHelpers *)GET_HELPER();
      copy_text = helpers->strcpy;
      copy_text(anim_tennenbaum_cut_scene_hand, "tennenbaum_cut_scene_hand.a3d");
    }
  }
  index = 0;
  do {
    file_name = (char *)((int)anim_electrobolt_alert + 25 * index * 4);
    if (file_name != NULL && STRCMP(file_name, empty_text3) != 0) {
      hand_model->SetAnimationName(file_name, index);
    }
    index = (index + 1) & 255;
  } while (index < 54);
}

int Player_OnWeaponHidden(Player *player) {
  unsigned char pickup_slot;
  Entity *trigger;
  App *app;
  unsigned char mode;
  unsigned char weapon;
  unsigned char plasmid;
  int next_plasmid;
  int new_mode;

  if (player->is_input_locked != 0) {
    pickup_slot = *(signed char *)&player->weapon_cycle_step;
    if (pickup_slot != 0) {
      *(signed char *)(pickup_slot + (int)player + 603) = AT(signed char, player, 540);
      AT(unsigned char, *(int *)((int)player + player->weapon_index * 4 + 504), 91) = 0;
      if (*&player->weapon_cycle_step > player->owned_weapon_count) {
        player->is_input_locked = 0;
        player->cycle_timer = 0;
        SendEntityEvent((int)GetApp()->game->dispatcher, player, player, 0, 41, NULL);
        if (GetApp()->game->level_number == 4) {
          trigger = GetApp()->game->FindEntityByName("zTRIGGER_24");
          if (trigger != NULL) {
            SendEntityEvent((int)GetApp()->game->dispatcher, player, trigger, 0, 38, NULL);
          }
          GetApp()->game->ClearPauseOverride();
        }
      }
    }
  }
  if (player->switch_press_count > 2 && player->active_hand == player->pending_hand) {
    player->switch_press_count = 0;
    if (player->weapon_index != 0) {
      player->weapon_index--;
    }
    app = GetApp();
    app->game->sound->Stop();
    GetApp()->game->level->ChangeState(9, 10);
  } else {
    player->switch_press_count = 0;
    mode = *(signed char *)&player->pending_hand;
    player->active_hand = mode;
    if (mode == 1) {
      weapon = *(signed char *)&player->pending_index;
      player->weapon_index = weapon;
      new_mode = 1;
    } else {
      if (mode != 2) {
        return 0;
      }
      plasmid = *(signed char *)&player->pending_index;
      player->plasmid_index = plasmid;
      if (plasmid >= 3) {
        if (player->electrobolt->is_owned != 0) {
          player->pending_index = 0;
          player->plasmid_index = 0;
        } else if (player->incinerate->is_owned != 0) {
          next_plasmid = 1;
          player->pending_index = (signed char)next_plasmid;
          player->plasmid_index = next_plasmid;
        } else if (player->telekinesis->is_owned != 0) {
          next_plasmid = 2;
          player->pending_index = (signed char)next_plasmid;
          player->plasmid_index = next_plasmid;
        }
      }
      new_mode = 2;
    }
    player->PlaceHandModel(new_mode);
  }
  return 0;
}

Player *Player::PlaceHandModel(int mode) {
  switch (mode) {
  case 3:
    hand_model->SetScale(0, 0, 0);
    return (Player *)hand_model->SetRotation(0, 0, 0);
  case 1:
    switch ((int)weapon_index) {
    default:
      return (Player *)weapon_index;
    case 0:
      hand_model->SetScale(0x1c000, -884736, -65536);
      return (Player *)hand_model->SetRotation(0xb40000, 0x20000, 0);
    case 1:
      hand_model->SetScale(0x24000, -851968, -65536);
      return (Player *)hand_model->SetRotation(0xbe0000, 0x20000, 0);
    case 2:
      hand_model->SetScale(0x20000, -851968, -32768);
      return (Player *)hand_model->SetRotation(0xb40000, 0x20000, 0);
    case 3:
      hand_model->SetScale(0x20000, -868352, 32768);
      return (Player *)hand_model->SetRotation(0xb40000, 0x20000, 0);
    case 4:
      hand_model->SetScale(0x24000, -851968, 0x40000000);
      return (Player *)hand_model->SetRotation(0xb40000, 0x20000, 0);
    }
  case 2:
    switch ((unsigned int)plasmid_index) {
    case 2:
      hand_model->SetScale(16384, -851968, -65536);
      return (Player *)hand_model->SetRotation(0xb40000, 0x20000, 0);
    case 0:
      hand_model->SetScale(16384, -851968, -65536);
      return (Player *)hand_model->SetRotation(0xb40000, 0x20000, 0);
    case 1:
      hand_model->SetScale(16384, -851968, -81920);
      return (Player *)hand_model->SetRotation(0xb40000, 0x20000, 0);
    default:
      return (Player *)plasmid_index;
    }
  default:
    return this;
  }
}

int Player_PlayDefaultAnimation(SecurityCamera *player) {
  player->model->PauseAnimation(1, 0);
  return 0;
}

void Player::PlayHandAnimation(Enemy *animation, int only_if_changed) {
  if (only_if_changed == 0 || hand_model->GetAnimationSlot() != (int)animation) {
    hand_model->PlayAnimationSlot((int)animation, 1);
  }
}

int Player::PlayWalkAnimation() {
  int animation;

  switch (active_hand) {
  case 2:
    if (plasmid_index == 0) {
      animation = 3;
    } else if (plasmid_index == 1) {
      animation = 7;
    } else {
      if (plasmid_index != 2) {
        return 1;
      }
      if (held_object != NULL) {
        animation = 31;
      } else {
        animation = 30;
      }
    }
    PlayHandAnimation((Enemy *)animation, 1);
    break;
  case 1:
    unknown_134 = 0;
    switch (weapon_index) {
    default:
      break;
    case 0:
      animation = 36;
      PlayHandAnimation((Enemy *)animation, 1);
      break;
    case 1:
      animation = 22;
      PlayHandAnimation((Enemy *)animation, 1);
      break;
    case 3:
      animation = 26;
      PlayHandAnimation((Enemy *)animation, 1);
      break;
    case 2:
      animation = 13;
      PlayHandAnimation((Enemy *)animation, 1);
      break;
    case 4:
      animation = 17;
      PlayHandAnimation((Enemy *)animation, 1);
      break;
    }
    break;
  }
  return 1;
}

int Player::Render() {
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
  if (unknown_274 == 0) {
    Renderer_SetMatrixMode(0)->PushMatrix()->LoadIdentity();
    if (guide_arrow != NULL && is_controls_locked == 0) {
      GuideArrow_Render(guide_arrow, is_controls_locked);
    }
  }
  Renderer_Enable(8);
#ifdef PC
  // Only the hand with a weapon comes in from the side.
  is_drawing_hands = active_hand == 1;
#endif
  result = active_hand;
  switch (result) {
  case 2:
    if (plasmid_index == 0) {
      app = GetApp();
      app->game->renderer->Begin2D();
      plasmid = (Plasmid *)*(int *)((int)this + plasmid_index * 4 + 524);
      drawn_plasmid = plasmid;
      VCALL(drawn_plasmid, 16)(drawn_plasmid);
      app2 = GetApp();
      app2->game->renderer->End2D();
    }
    app3 = GetApp();
    result = app3->game->renderer->DrawScaledModel(hand_model, 1);
    break;
  case 1:
    app4 = GetApp();
    app4->game->renderer->DrawScaledModel(hand_model, 1);
    if (weapon_index != 3) {
      weapon = (Weapon *)*(int *)((int)this + weapon_index * 4 + 504);
      drawn_weapon = weapon;
      result = (int)drawn_weapon->RenderIcon();
    } else {
      result = (int)shotgun->Draw();
    }
    break;
  }
  ((RenderState *)result)->PopMatrix();
#ifdef PC
  is_drawing_hands = active_hand == 3;
#endif
  switch (active_hand) {
  case 3:
    app5 = GetApp();
    app5->game->renderer->DrawModel(cutscene_plasmid_model, 1);
    app6 = GetApp();
    app6->game->renderer->DrawScaledModel(hand_model, 0);
#ifdef PC
    is_drawing_hands = false;
#endif
    break;
  case 1:
    if (weapon_index == 4) {
      grenade_launcher->RenderGrenades();
    }
    launcher = grenade_launcher;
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
    launcher->RenderGrenades();
  done:;
    break;
  }
  return 0;
}

int Player::Reset() {
  Vec3 velocity;
  Vec3 rotation;

  needs_axis_update = 1;
  is_dead = 0;
  if (held_object != NULL) {
    hand_model->PlayAnimationSlot(32, 0);
    telekinesis->is_cast_pending = 2;
    Telekinesis_Use((int)telekinesis);
    is_grabbing = 1;
  }
  hands->ChangeStateById(1);
  velocity.x = 0;
  velocity.y = 0;
  velocity.z = 0;
  rotation.x = 0;
  rotation.y = 0;
  rotation.z = 0;
  camera->Move(&velocity, &rotation);
  camera->ResetForward(0);
  camera->ResetUp(0);
  camera->StartShake(0);
  StopVoiceLine();
  GetApp()->game->level->tutorial->Clear();
  height = 0xb0000;
  security_camera = NULL;
  aim_target = NULL;
  hurt_timer = 0;
  use_target = NULL;
  return 0;
}

Player *Player::SelectPlasmid(int event, unsigned int slot) {
  if (event == 0) {
    return this;
  }
  if (event != 1) {
    return this;
  }
  if (slot >= 3) {
    return this;
  }
  if (AT(unsigned char, *(int *)((int)this + slot * 4 + 524), 86) == 0) {
    return this;
  }
  plasmid_index = slot;
  pending_hand = 2;
  active_hand = 2;
  switch_press_count = 0;
  pending_index = (signed char)slot;
  return hands->RequestState(7, 0);
}

// Decides which nearby object the use keys act on.
int Player::SetUseTarget(int wants_use, Entity *target) {
  Entity *current;
  unsigned char target_type;
  int held_target;
  unsigned char current_type;

  if (GetApp()->game->level_number == 4 && GetApp()->game->level->can_override != 0) {
    return 0;
  }
  if (use_target != NULL && (use_target->is_solid == 0 || (use_target->type == 4 && use_target->is_dead != 0))) {
    use_target = NULL;
  }
  if (wants_use == 0 || use_target != NULL) {
    current = use_target;
    if (current == target) {
      if (wants_use == 0) {
        use_target = NULL;
      }
    } else if (wants_use != 0) {
      target_type = *(signed char *)&target->type;
      if ((target_type >= 19 || target_type == 4 || (current->type <= 17 && current->type != 4)) &&
          (target_type != 23 || current->type <= 17)) {
        if (target_type != 25) {
          return 0;
        }
        held_target = (int)held_object;
        if (held_target != (int)target) {
          return 0;
        }
        current_type = *(signed char *)&current->type;
        if (current_type != 25) {
          return 0;
        }
      }
      use_target = target;
    } else {
      wants_use = 0;
    }
  } else {
    use_target = target;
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
    arms_model->PlayAnimationSlot(animation, is_looping);
    break;
  case 3:
    player->hand_model->PlayAnimationSlot(25, 1);
    arms_model = (AnimatedModel *)AT(int, *(int *)((int)player + player->weapon_index * 4 + 504), 4);
    animation = 2;
    is_looping = 0;
    arms_model->PlayAnimationSlot(animation, is_looping);
    break;
  case 2:
    arms_model = player->hand_model;
    animation = 14;
    is_looping = 1;
    arms_model->PlayAnimationSlot(animation, is_looping);
    break;
  case 4:
    arms_model = player->hand_model;
    animation = 18;
    is_looping = 1;
    arms_model->PlayAnimationSlot(animation, is_looping);
  case 0:
    break;
  }
  return 0;
}

int Player_StartGrab(Player *player) {
  Entity *held_object;
  int grabbing;

  if (player->inventory.IsOutOfEve() == 0) {
    player->PlayHandAnimation((Enemy *)28, 1);
    if (player->is_grabbing == 0) {
      held_object = player->held_object;
      if (held_object == NULL) {
        grabbing = 1;
        player->telekinesis->is_cast_pending = 1;
        Telekinesis_Use((int)player->telekinesis);
        player->is_grabbing = grabbing;
        if (player->held_object != NULL) {
          player->grab_timer = 0;
        }
      }
    }
  } else {
    if ((GetApp()->game->level->tutorial->GetPageNumber() != 5 &&
         GetApp()->game->level->tutorial->GetPageNumber() != 2) ||
        GetApp()->game->level->tutorial->show_timer == 0) {
      GetApp()->game->level->tutorial->Show(60, 2);
    }
    player->hands->ChangeStateById(1);
  }
  return 0;
}

int Player_StartLowering(Player *player, Entity *unused) {
  AnimatedModel *model;
  int animation;

  switch (player->active_hand) {
  case 2:
    if (player->plasmid_index == 0) {
      model = player->hand_model;
      animation = 38;
      model->PlayAnimationSlot(animation, 0);
    } else if (player->plasmid_index == 1) {
      model = player->hand_model;
      animation = 8;
      model->PlayAnimationSlot(animation, 0);
    } else if (player->plasmid_index == 2) {
      model = player->hand_model;
      animation = 48;
      model->PlayAnimationSlot(animation, 0);
    }
    break;
  case 1:
    switch (player->weapon_index) {
    default:
      break;
    case 0:
      model = player->hand_model;
      animation = 50;
      model->PlayAnimationSlot(animation, 0);
      break;
    case 1:
      model = player->hand_model;
      animation = 44;
      model->PlayAnimationSlot(animation, 0);
      break;
    case 3:
      model = player->hand_model;
      animation = 46;
      model->PlayAnimationSlot(animation, 0);
      break;
    case 2:
      model = player->hand_model;
      animation = 42;
      model->PlayAnimationSlot(animation, 0);
      break;
    case 4:
      model = player->hand_model;
      animation = 40;
      model->PlayAnimationSlot(animation, 0);
      break;
    }
    break;
  }
  return 0;
}

int Player_StartRaising(Player *player) {
  unsigned char pending_plasmid;
  int chosen;
  int hand;
  AnimatedModel *model;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  int animation;

  switch (player->active_hand) {
  case 2:
    pending_plasmid = *(signed char *)&player->pending_index;
    player->plasmid_index = pending_plasmid;
    if (pending_plasmid >= 3) {
      if (player->electrobolt->is_owned != 0) {
        chosen = 0;
        player->pending_index = (signed char)chosen;
        player->plasmid_index = chosen;
      } else if (player->incinerate->is_owned != 0) {
        chosen = 1;
        player->pending_index = (signed char)chosen;
        player->plasmid_index = chosen;
      } else if (player->telekinesis->is_owned != 0) {
        chosen = 2;
        player->pending_index = (signed char)chosen;
        player->plasmid_index = chosen;
      }
    }
    hand = 2;
    player->PlaceHandModel(hand);
    break;
  case 1:
    player->weapon_index = player->pending_index;
    if (GetApp()->game->level->tutorial->GetPageNumber() == 3 ||
        GetApp()->game->level->tutorial->GetPageNumber() == 4) {
      GetApp()->game->level->tutorial->Clear();
    }
    hand = 1;
    player->PlaceHandModel(hand);
    break;
  }
  switch (player->active_hand) {
  case 2:
    if (player->plasmid_index == 0) {
      model = player->hand_model;
      animation = 37;
      model->PlayAnimationSlot(animation, 0);
    } else if (player->plasmid_index == 1) {
      model = player->hand_model;
      animation = 6;
      model->PlayAnimationSlot(animation, 0);
    } else if (player->plasmid_index == 2) {
      model = player->hand_model;
      animation = 47;
      model->PlayAnimationSlot(animation, 0);
    }
    break;
  case 1:
    switch (player->weapon_index) {
    default:
      break;
    case 0:
      model = player->hand_model;
      animation = 49;
      model->PlayAnimationSlot(animation, 0);
      break;
    case 1:
      app4 = GetApp();
      app4->game->sound->Play(61);
      model = player->hand_model;
      animation = 43;
      model->PlayAnimationSlot(animation, 0);
      break;
    case 3:
      app2 = GetApp();
      app2->game->sound->Play(61);
      model = player->hand_model;
      animation = 45;
      model->PlayAnimationSlot(animation, 0);
      break;
    case 2:
      app3 = GetApp();
      app3->game->sound->Play(61);
      model = player->hand_model;
      animation = 41;
      model->PlayAnimationSlot(animation, 0);
      break;
    case 4:
      app = GetApp();
      app->game->sound->Play(61);
      model = player->hand_model;
      animation = 39;
      model->PlayAnimationSlot(animation, 0);
      break;
    }
    break;
  }
  return 0;
}

Player *Player::StartVoiceLine(int line_id, int start_time) {
  *(unsigned char *)&pending_tip = (signed char)line_id;
  is_tip_pending = 1;
  tip_delay = 360;
  tip_timer = start_time;
  return this;
}

void Player::StopVoiceLine() {
  is_tip_pending = 0;
  tip_delay = 360;
  tip_timer = 0;
}

Enemy *Player_SwitchToWeapon(Player *player) {
  if (player->active_hand == 1) {
    player->unknown_2c6 = *(short *)&player->weapon_index;
    player->unknown_2c4 = 1;
  } else if (player->active_hand == 2) {
    player->unknown_2c6 = *(short *)&player->plasmid_index;
    player->unknown_2c4 = 2;
  }
  player->active_hand = 1;
  player->weapon_index = 0;
  player->pending_index = 0;
  player->PlaceHandModel(1);
  return player->hand_model->PlayAnimationSlot(34, 0);
}

int GeneSlots::TakeEveHypo() {
  if (eve_hypo_count > 0) {
    eve_hypo_count--;
    return 1;
  }
  return 0;
}

int GeneSlots::TakeMedKit() {
  if (medkit_count <= 0) {
    return 0;
  }
  medkit_count--;
  if (has_eve_link != 0) {
    AddEve(GetApp()->game->level->values->unknown_d8);
  }
  return 1;
}

int Player_TickAttackCooldown(LeadheadSplicer *player) {
  int ticks;
  LeadheadStateMachine *machine;

  ticks = player->ticks - 1;
  player->ticks = ticks;
  if (ticks <= 0) {
    player->ticks = 0;
    machine = player->kind;
    StateMachine_HandleEvent(machine, 5);
  }
  return 0;
}

void Player::UnwindWeaponCycle() {
  int timer;
  int plasmid;
  unsigned char weapon;

  timer = cycle_timer + 1;
  cycle_timer = timer;
  if ((timer & 3) != 0) {
    return;
  }
  if (active_hand == 1) {
    if (weapon_cycle_step >= 1) {
      weapon_cycle_step = (signed char)(weapon_cycle_step - 1);
    } else {
      is_unwinding_weapons = 0;
      SendEntityEvent((int)GetApp()->game->dispatcher, this, this, 0, 41, NULL);
      if (unknown_430 == 0) {
        pending_index = 0;
        hands->RequestState(6, 0);
      } else {
        pending_index = 0;
        plasmid = plasmid_index;
        if (AT(unsigned char, *(int *)((int)this + (plasmid & 255) * 4 + 524), 86) != 0) {
          pending_hand = 2;
          pending_index = (signed char)plasmid;
          hands->RequestState(6, 0);
          unknown_42c = 1;
        }
        switch_press_count = 0;
      }
    }
    weapon = *(signed char *)(weapon_cycle_step + (int)this + 604);
    weapon_index = weapon;
    if (weapon != 0) {
      AT(unsigned char, *(int *)((int)this + weapon * 4 + 504), 91) = 1;
      hands->RequestState(6, 0);
    }
  } else {
    if (active_hand != 2) {
      return;
    }
    pending_hand = 1;
    *(signed char *)&pending_index = AT(signed char, this, 540);
    hands->RequestState(6, 0);
    switch_press_count = 0;
    unknown_42c = 1;
    unknown_430 = 1;
  }
}

// Runs the player once per tick: supplies, tips, hands, keys, movement and animation.
int Player::Update(BaseEngine *) {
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
  PlayerCamera *camera;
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

  CheckNewAmmoTips();
  if (PlayerStats_Get((int)&inventory, 5) <= 20 && inventory.medkit_count > 0) {
    inventory.UseMedKit();
  }
  if (GetBalanceValue((int)&inventory, 5) <= 25 && inventory.eve_hypo_count > 0) {
    inventory.UseEveHypo();
  }
  if (PlayerStats_Get((int)&inventory, 5) <= 20) {
    is_locked = is_controls_locked;
    if (is_locked == 0) {
      if (low_health_timer >= 100) {
        low_health_timer = 0;
      }
      sound_timer = low_health_timer;
      low_health_timer = sound_timer + 1;
      if (sound_timer == 0) {
        app = GetApp();
        app->game->sound->Play(71);
      }
    }
  }
  invulnerable = invulnerable_timer - 1;
  invulnerable_timer = invulnerable;
  if (invulnerable <= 0) {
    invulnerable_timer = 0;
  }
  if (aim_target != NULL) {
    if (aim_target->unknown_8c == 0) {
      target_dead = aim_target->unknown_78;
      if (target_dead == 0) {
        goto check_story;
      }
    }
    aim_lock = NULL;
  }
check_story:;
  if (GetApp()->game->level_number == 0) {
    story_trigger = (StoryTrigger *)GetApp()->game->FindEntityByName("zTRIGGER_13");
    door = (Door *)GetApp()->game->FindEntityByName("Prop_door_square_2");
    if (door != NULL) {
      if (story_trigger->unknown_74 == 0) {
        if (door->is_locked != NULL) {
          if (GetApp()->game->level->level_view != 0 && is_tip_pending == 0 && inventory.IsOutOfEve() == 0) {
            StartVoiceLine(52, 0);
            GetApp()->game->level->is_door_tip_ready = 1;
          }
        } else {
          goto update_body;
        }
      }
      if (door->is_locked != NULL && GetApp()->game->level->is_door_tip_ready != 0 && active_hand == 1 &&
          GetApp()->game->level->tutorial->show_timer == 0) {
        message = GetApp()->game->level->tutorial->text_page + 7;
        GetApp()->game->level->tutorial->Show(60, message);
        GetApp()->game->level->is_door_tip_ready = 0;
      }
    }
  }
update_body:;
  UpdatePendingTip();
  located_player = this;
  GET_POSITION(located_player, &old_position);
  ApplyVelocity();
  if (active_hand != 0) {
    hand_model->Update(0, 1);
    switch (active_hand) {
    case 1:
      swing_count = (signed char)(swing_count - 1);
      weapon = (Weapon *)*(int *)((int)this + weapon_index * 4 + 504);
      updated_weapon = weapon;
      updated_weapon->Update();
      launcher = grenade_launcher;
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
        launcher->Update();
      }
    clear_held:;
      hand_model->WrapFrameToRange(0, 0);
      held_object = NULL;
      break;
    case 2:
      plasmid = plasmid_index;
      if (plasmid != 2) {
        held_object = NULL;
      }
      plasmid_item = (Plasmid *)*(int *)((int)this + plasmid * 4 + 524);
      updated_plasmid = plasmid_item;
      updated_plasmid->Update();
      if (plasmid_index == 0) {
        model = hand_model;
        first_part = 1;
        last_part = 4;
      } else if (plasmid_index == 1) {
        model = hand_model;
        first_part = 5;
        last_part = 7;
      } else {
        model = hand_model;
        first_part = 0;
        last_part = 0;
      }
    draw_model:;
      model->WrapFrameToRange(first_part, last_part);
      break;
    case 3:
      model = hand_model;
      first_part = 0;
      last_part = 0;
      goto draw_model;
    }
  }
  if (unknown_274 == 0) {
    camera = this->camera;
    camera->SetView(0);
  }
  hands = (int)this->hands;
  if (AT(int, hands, 4) != 0) {
    hands_state = (Player *)AT(int, hands, 8);
    if (hands_state != NULL) {
      if (*(Function *)&hands_state->name[4] != NULL) {
        (*(Function *)&hands_state->name[4])(AT(int, hands, 4));
        if (AT(int, hands, 8) == 0) {
          goto after_hands;
        }
      }
      for (i = 0; AT(int, AT(int, hands, 8), 180) > i; i = (i + 1) & 255) {
        if (((Function) * (int *)(AT(int, hands, 8) + i * 8 + 20))(AT(int, hands, 4)) != 0) {
          ((PlayerStateMachine *)(Player *)hands)->SwitchToState((Player *)*(int *)(AT(int, hands, 8) + i * 8 + 24));
          break;
        }
      }
    }
  }
after_hands:;
  if (is_ammo_type_changed != 0) {
    this->hands->ChangeStateById(3);
    is_ammo_type_changed = 0;
  } else {
    if (is_input_locked != 0) {
      CycleWeapons();
    }
    if (is_unwinding_weapons != 0) {
      UnwindWeaponCycle();
    }
    HandleInput();
    acting_player = this;
    acting_player->UpdateFloorHeight();
    if (active_hand != 0) {
      auto_aim = is_auto_aim_on;
      if (auto_aim != 0) {
        aim_lock = AutoAim();
        goto after_aim;
      }
    }
    aim_lock = NULL;
  after_aim:;
    moved_player = this;
    GET_POSITION(moved_player, &position);
    if (1 != old_position.Equals(&position)) {
      if (AT(unsigned char, this->hands->current_state, 184) == 1) {
        walk_started = is_walking;
        if (walk_started == 0) {
          is_walking = 1;
          PlayWalkAnimation();
        }
      }
      ((Steinman *)this)->SetPreviousPosition(&old_position);
      is_moving = 1;
      walk_stop_delay = 1;
    } else {
      is_still_walking = is_walking >= 0;
      if (is_walking != 0) {
        walk_delay = *(unsigned short *)&walk_stop_delay - 1;
        walk_stop_delay = walk_delay;
        is_still_walking = (short)walk_delay >= 0;
      }
      if (!is_still_walking) {
        this->hands->ChangeStateById(1);
        walk_stop_delay = 0;
        is_walking = 0;
      }
      is_moving = 0;
    }
    unknown_2c0 = 0;
    if (guide_arrow != NULL) {
      GuideArrow_Update(guide_arrow, this->position);
    }
  }
  return 0;
}

// Plays the sound for the current attack and launches it at the right moment of the animation.
int Player_UpdateAttack(Player *player) {
  GeneSlots *attack_state;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  App *app6;
  App *app7;
  App *app8;
  int yes;
  Plasmid *shot;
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
  if (player->hand_model->GetCurrentFrame(1, 0) == 1) {
    switch (player->active_hand) {
    case 2:
      if (attack_state->IsOutOfEve() != 0) {
        break;
      }
      switch ((unsigned int)player->plasmid_index) {
      case 2:
        app = GetApp();
        app->game->sound->Play(70);
        break;
      case 0:
        app3 = GetApp();
        app3->game->sound->Play(10);
        break;
      case 1:
        app2 = GetApp();
        app2->game->sound->Play(12);
        break;
      }
      break;
    case 1:
      switch (player->weapon_index) {
      default:
        break;
      case 0:
        app8 = GetApp();
        app8->game->sound->Play(56);
        break;
      case 1:
        if (player->pistol->SetAmmo() != 0) {
          break;
        }
        app7 = GetApp();
        app7->game->sound->Play(14);
        break;
      case 3:
        if (player->shotgun->SetAmmo() != 0) {
          break;
        }
        app5 = GetApp();
        app5->game->sound->Play(13);
        break;
      case 2:
        if (player->machine_gun->SetAmmo() != 0) {
          break;
        }
        app6 = GetApp();
        app6->game->sound->Play(53);
        break;
      case 4:
        if (player->grenade_launcher->SetAmmo() != 0) {
          break;
        }
        app4 = GetApp();
        app4->game->sound->Play(15);
        break;
      }
      break;
    }
  }
  yes = 1;
  switch (player->active_hand) {
  case 2:
    if (attack_state->IsOutOfEve() != 0) {
      return 0;
    }
    switch ((unsigned int)player->plasmid_index) {
    case 2:
      if (player->is_grabbing == 0) {
        if (player->held_object == NULL) {
          shot = player->telekinesis;
        mark_fired:;
          shot->is_cast_pending = 1;
        } else {
        mark_charged:;
          player->telekinesis->is_cast_pending = 2;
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
      if (player->hand_model->GetCurrentFrame(1, 0) == 2) {
        shot = player->electrobolt;
        goto mark_fired;
      }
      break;
    case 1:
      if (player->is_grabbing != 0) {
        break;
      }
      shot = player->incinerate;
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
      if (player->is_grabbing != 0 || player->pistol->SetAmmo() != 0) {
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
      if (player->is_grabbing != 0 || player->shotgun->SetAmmo() != 0) {
        break;
      }
      third_plasmid_slot = (int *)*(int *)((int)player + player->weapon_index * 4 + 504);
      third_plasmid = third_plasmid_slot;
      shot_id = VCALL(third_plasmid, 44)(third_plasmid);
      goto remember_shot;
    case 2:
      if (player->is_grabbing != 0 || player->machine_gun->SetAmmo() != 0) {
        break;
      }
      second_plasmid_slot = (int *)*(int *)((int)player + player->weapon_index * 4 + 504);
      second_plasmid = second_plasmid_slot;
      shot_id = VCALL(second_plasmid, 44)(second_plasmid);
      goto remember_shot;
    case 4:
      if (player->is_grabbing != 0 || player->grenade_launcher->SetAmmo() != 0) {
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

char *Player::UpdateCameraAxes() {
  Vec3 world_up;
  Vec3 right;

  world_up.y = 0x10000;
  world_up.x = 0;
  world_up.z = 0;
  right.Cross(&camera->forward, &world_up);
  camera->right.Copy2(&right);
  camera->right.Normalize();
  world_up.Cross(&camera->right, &camera->forward);
  camera->up.Copy2(&world_up);
  return (char *)camera->up.Normalize();
}

int Player_UpdateDeath(Player *player) {
  int first_state;
  int second_state;

  if (player->inventory.IsOutOfEve() != 0) {
    first_state = GetApp()->game->level->tutorial->GetPageNumber();
    if (first_state != 5) {
      second_state = GetApp()->game->level->tutorial->GetPageNumber();
      if (second_state != 2) {
        return GetApp()->game->level->tutorial->Show(60, 2);
      }
      return second_state;
    }
    return first_state;
  }
  if (player->held_object != NULL) {
    player->hand_model->PlayAnimationSlot(32, 0);
    player->telekinesis->is_cast_pending = 2;
    Telekinesis_Use((int)player->telekinesis);
    player->is_grabbing = 1;
  }
  return 0;
}

int Player::UpdateFloorHeight() { floor_height = camera->position.y - 0x30000; }

Player *Player_UpdateGrab(Player *player) {
  if (player->inventory.IsOutOfEve() == 0) {
    if (player->grab_timer <= 20) {
      player->grab_timer++;
    }
    if (player->held_object == NULL && player->hand_model->IsAnimationFinished(1, 0) != 0) {
      player->hands->ChangeStateById(1);
    } else {
      player->PlayHandAnimation((Enemy *)29, 1);
    }
    return NULL;
  }
  if ((GetApp()->game->level->tutorial->GetPageNumber() != 5 &&
       GetApp()->game->level->tutorial->GetPageNumber() != 2) ||
      GetApp()->game->level->tutorial->show_timer == 0) {
    GetApp()->game->level->tutorial->Show(60, 2);
  }
  return player->hands->ChangeStateById(1);
}

void Player::UpdateHitAngle(EventSender *unused_entity, int unused_value) {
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

  needs_axis_update = 0;
  hit_angle = NULL;
  GET_POSITION(attacker, &vector);
  located_player = this;
  GET_POSITION(located_player, &player_position);
  to_attacker.Subtract(&vector, &player_position);
  to_attacker.y = 0;
  to_attacker.Normalize();
  Entity_GetFacing(&vector, this);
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
  cosine = (char *)vector.Dot(&to_attacker);
  hit_angle = cosine;
  hit_angle = (char *)((int)ArcCos((int)cosine) * side);
}

int Player_UpdateIdleState(Player *player) {
  if (player->is_ammo_type_changed != 0) {
    player->hands->ChangeStateById(3);
    player->is_ammo_type_changed = 0;
  }
  return 0;
}

CameraNode *Player::UpdateLooking() {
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
  PlayerCamera *camera;
  App *app9;
  int is_down;
  int speed;
  CameraNode *down_pitch;
  PlayerCamera *down_camera;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_4) == 0) {
    app2 = GetApp();
    if (app2->game->input->IsKeyDown(KEY_6) == 0) {
      app3 = GetApp();
      if (app3->game->input->IsKeyDown(KEY_UP) == 0) {
        app4 = GetApp();
        if (app4->game->input->IsKeyDown(KEY_DOWN) == 0) {
          if (is_look_key_held != 0) {
            is_look_key_held = 0;
            index = 0;
            do {
              *(unsigned char *)((int)this + index + 1000) = 3;
              index = (index + 1) & 255;
            } while (index < 7);
          }
          goto apply;
        }
      }
    }
  }
  is_look_key_held = 1;
apply:;
  app5 = GetApp();
  if (app5->game->input->IsKeyDown(KEY_4) != 0) {
    left_turn_ticks = (signed char)(left_turn_ticks + 1);
    app6 = GetApp();
    app6->game->input->IsKeyDown(KEY_SELECT);
    heading = (AnyData *)((int)heading + 0xa0000);
    return (CameraNode *)this->camera->Yaw((CameraNode *)-1310720);
  }
  left_turn_ticks = 0;
  app7 = GetApp();
  if (app7->game->input->IsKeyDown(KEY_6) != 0) {
    right_turn_ticks = (signed char)(right_turn_ticks + 1);
    heading = (AnyData *)((int)heading - 0xa0000);
    return (CameraNode *)this->camera->Yaw((CameraNode *)0x140000);
  }
  right_turn_ticks = 0;
  app8 = GetApp();
  if (app8->game->input->IsKeyDown(KEY_UP) != 0 && aim_lock == NULL) {
    pitch = this->camera->GetPitch();
    if ((int)pitch > -1638400) {
      camera = this->camera;
      return (CameraNode *)camera->Pitch((CameraNode *)-393216);
    }
    return pitch;
  }
  app9 = GetApp();
  is_down = app9->game->input->IsKeyDown(KEY_DOWN);
  if (is_down != 0) {
    if (aim_lock == NULL) {
      speed = 0x60000;
      down_pitch = this->camera->GetPitch();
      if ((int)down_pitch < 0x190000) {
        down_camera = this->camera;
        return (CameraNode *)down_camera->Pitch((CameraNode *)speed);
      }
      return down_pitch;
    }
    return aim_lock;
  }
  return NULL;
}

int Player::UpdateMovement() {
  App *app;
  App *app2;
  App *app3;
  App *app4;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_2) == 0) {
    app2 = GetApp();
    if (app2->game->input->IsKeyDown(KEY_8) == 0) {
      app3 = GetApp();
      if (app3->game->input->IsKeyDown(KEY_6) == 0) {
        app4 = GetApp();
        if (app4->game->input->IsKeyDown(KEY_4) == 0) {
          goto after_walk;
        }
      }
    }
  }
  UpdateViewSlope();
after_walk:;
  if (control_mode == 1) {
    UpdateWalking();
  }
  if (control_mode != 2 && control_mode != 3) {
    UpdateLooking();
  }
  if (needs_axis_update != 0) {
    UpdateCameraAxes();
  }
  return 1;
}

// Once a short delay has passed, shows the tip that is waiting for this level.
int Player::UpdatePendingTip() {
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
  HelpText *box;
  unsigned short first_page;
  unsigned short second_page;
  Vec3 *position;
  Level *level;
  int duration;

  if (is_tip_pending == 0) {
    return is_tip_pending;
  }
  timer = tip_timer + 1;
  tip_timer = timer;
  if (timer < tip_delay) {
    return timer;
  }
  tip_timer = 0;
  app = GetApp();
  switch (app->game->level_number) {
  default:
    return (int)&machine_gun;
  case 0:
    tip = pending_tip;
    if (tip != 50) {
      if (tip <= 50) {
        switch (tip) {
        case 14:
        check_zone:;
          position = this->position;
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
          if (height <= 0x30000) {
            return height;
          }
          message = GetApp()->game->level->tutorial->text_page + 12;
          duration = 30;
          box = GetApp()->game->level->tutorial;
          break;
        case 13:
          weapon_name_zero = (int)CanStandUp();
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
          GetApp()->game->level->tutorial->QueueTip((short)(first_page + 5));
          second_page = GetApp()->game->level->tutorial->text_page;
          GetApp()->game->level->tutorial->QueueTip((short)(second_page + 6));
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
      if (wrench->is_owned != 0) {
        return wrench->is_owned;
      }
      message = GetApp()->game->level->tutorial->text_page + 1;
      app3 = GetApp();
      box = app3->game->level->tutorial;
      goto show_long;
    }
    break;
  case 1:
    switch (pending_tip) {
    case 53:
      message = GetApp()->game->level->tutorial->text_page;
      app3 = GetApp();
      box = app3->game->level->tutorial;
      break;
    case 13:
      weapon_name_one = (int)CanStandUp();
      if (weapon_name_one == 0) {
        return weapon_name_one;
      }
      app2 = GetApp();
      box = app2->game->level->tutorial;
      message = 13;
      break;
    default:
      return pending_tip;
    }
    goto show_long;
  case 2:
    if (pending_tip != 13) {
      return pending_tip;
    }
    weapon_name_two = (int)CanStandUp();
    if (weapon_name_two == 0) {
      return weapon_name_two;
    }
    app2 = GetApp();
    box = app2->game->level->tutorial;
    message = 13;
    goto show_long;
  case 3:
    switch (pending_tip) {
    case 13:
      weapon_name_three = (int)CanStandUp();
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
      return pending_tip;
    }
    goto show_long;
  case 4:
    switch (pending_tip) {
    case 13:
      break;
    case 1:
      return pending_tip;
    default:
      return pending_tip;
    }
    weapon_name_four = (int)CanStandUp();
    if (weapon_name_four == 0) {
      return weapon_name_four;
    }
    app2 = GetApp();
    box = app2->game->level->tutorial;
    message = 13;
    goto show_long;
  }
  return box->Show(duration, message);
}

// Jolts the view from side to side for a few frames.
void Player::UpdateViewShake() {
  Vec3 position_x;
  Vec3 position_y;
  Vec3 position_z;
  unsigned int step;
  signed char is_early;
  PlayerCamera *camera;
  int right_x;
  int right_z;
  int last_z;
  int last_y;
  int sideways_z;
  int strength;
  int offset_x;
  int base_z;
  int base_y;
  PlayerCamera *shaken_camera;
  int eye_height;

  step = (shake_step + 1) & 255;
  shake_step = (signed char)(shake_step + 1);
  if (step >= 1) {
    is_early = step < 2;
    camera = this->camera;
    strength = 156;
    if (!(!is_early && step >= 3)) {
    shake_right:;
      sideways_z = camera->right.z;
      offset_x = ((camera->right.x >> 6) * strength >> 10) * 64;
    apply_shake:;
      position_z.GetPosition(this->camera);
      base_z = position_z.z;
      position_y.GetPosition(this->camera);
      base_y = position_y.y;
      position_x.GetPosition(this->camera);
      this->camera->SetPosition(position_x.x + offset_x, base_y, base_z + ((sideways_z >> 6) * strength >> 10) * 64);
      switch (shake_step) {
      case 1:
      case 2:
      case 5:
      case 6:
        shaken_camera = this->camera;
        eye_height = shaken_camera->eye_offset.y + 30000;
        break;
      default:
        shaken_camera = this->camera;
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
                right_x = camera->right.x;
                right_z = camera->right.z;
                position_z.GetPosition(this->camera);
                last_z = position_z.z;
                position_y.GetPosition(this->camera);
                last_y = position_y.y;
                position_x.GetPosition(this->camera);
                this->camera->SetPosition(position_x.x + (578 * (right_x >> 6) >> 10) * 64, last_y,
                                          last_z + (578 * (right_z >> 6) >> 10) * 64);
                shake_step = 0;
                shaken_camera = this->camera;
                eye_height = shaken_camera->eye_offset.y - 30000;
              } else {
                goto shake_right;
              }
              goto set_height;
            }
          }
        }
      }
      offset_x = ((-camera->right.x >> 6) * strength >> 10) * 64;
      sideways_z = -camera->right.z;
      goto apply_shake;
    }
  } else {
    shaken_camera = this->camera;
    eye_height = shaken_camera->eye_offset.y - 30000;
  }
set_height:;
  shaken_camera->eye_offset.y = eye_height;
}

void Player::UpdateViewSlope() {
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

  floor_change = floor_normal.y - previous_floor_normal.y;
  if (is_turning_view == 0 && (floor_change > 1000 || floor_change < -1000)) {
    is_turn_starting = 1;
    is_turning_view = 1;
  }
  if (is_turning_view != 0) {
    AlignViewToFloor(0);
    return;
  }
  direction.GetDirection(camera);
  side.Cross(&floor_normal, &direction);
  direction.Cross(&floor_normal, &side);
  direction.Normalize();
  forward.GetDirection(camera);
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
      ((Camera *)camera)->SetForward(-up_x, up_y, -up_z);
    }
    down_y = -direction.y;
    if (down_y > -15000 && down_y <= 0) {
      down_z = direction.z;
      down_x = direction.x;
      ((Camera *)camera)->SetForward(-down_x, down_y, -down_z);
    }
  }
  ((Camera *)camera)->UpdateAxes(2);
}

void Player::UpdateWalking() {
  Vec3 step;
  Vec3 moved;
  App *app;
  App *app2;
  App *app3;
  PlayerCamera *camera;
  App *app4;
  int speed;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_2) != 0 || forced_movement == 1 || forced_movement == 5) {
    this->camera->MoveForward(0x4f2c0);
    UpdateViewShake();
    if (forced_movement == 0) {
      return;
    }
    forced_movement = 0;
  } else {
    app2 = GetApp();
    if (app2->game->input->IsKeyDown(KEY_8) != 0 || forced_movement == 2 || forced_movement == 5) {
      this->camera->MoveForward(-262144);
      if (forced_movement != 5) {
        UpdateViewShake();
        if (forced_movement == 0) {
          return;
        }
      }
      forced_movement = 0;
    } else {
      shake_step = 0;
      this->camera->eye_offset.y = height;
      app3 = GetApp();
      if (app3->game->input->IsKeyDown(KEY_7) != 0) {
        camera = this->camera;
        speed = -393216;
      } else {
        app4 = GetApp();
        if (app4->game->input->IsKeyDown(KEY_9) == 0) {
          return;
        }
        camera = this->camera;
        speed = 0x60000;
      }
      step.Scale(&camera->right, speed);
      moved.Add(&camera->position, &step);
      camera->position.Copy2(&moved);
    }
  }
}

void Player::UpdateWeapons() {
  unsigned int index;
  Weapon *weapon;

  index = 1;
  do {
    weapon = (Weapon *)*(int *)((int)this + index * 4 + 504);
    if (weapon != NULL) {
      weapon->Stop();
    }
    index = (index + 1) & 255;
  } while (index < 5);
}

int GeneSlots::UseEveHypo() {
  BrewHelpers *helpers;
  int amount;

  if (TakeEveHypo() != 0) {
    helpers = (BrewHelpers *)GET_HELPER();
    if (GetApp()->game->level->has_eve_upgrade != 0) {
      amount = AT(unsigned char, helpers->GetAppInstance()->game->level->values, 228);
    } else {
      amount = AT(unsigned char, helpers->GetAppInstance()->game->level->values, 227);
    }
    AddEve(amount);
  }
  return 0;
}

int GeneSlots::UseMedKit() {
  int base_amount;
  App *app;
  int amount;

  if (GetApp()->game->level->has_health_upgrade != 0) {
    if (TakeMedKit() == 0) {
      return 0;
    }
    if (GetApp()->game->level->player->inventory.has_medical_expert != 0) {
      base_amount = GetApp()->game->level->values->unknown_e2;
      app = GetApp();
      amount = base_amount + app->game->level->values->unknown_dc;
    } else {
      amount = GetApp()->game->level->values->unknown_e2;
    }
  heal:;
    ChangeHealth(amount, 0);
  } else {
    if (TakeMedKit() == 0) {
      return 0;
    }
    if (GetApp()->game->level->player->inventory.has_medical_expert != 0) {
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
  if (player->inventory.IsOutOfEve() == 0 && player->hand_model->IsAnimationFinished(1, 0) != 0) {
    player->hands->ChangeStateById(1);
  }
  return 0;
}

Player::~Player() {
  unsigned int index;
  SlotEntry *state_slot;
  PlayerState *hand_state;
  unsigned int weapon_index;
  SlotEntry *weapon_slot;
  Weapon *weapon;
  PlayerState *deleted_state;
  Weapon *deleted_weapon;

  AT(int, this, 320) = (int)table_18;
  if (camera != NULL) {
    delete camera;
    camera = NULL;
  }
  if (hand_model != NULL) {
    delete hand_model;
    hand_model = NULL;
  }
  if (hands != NULL) {
    VCALL(hands, ENTITY_DESTROY)(hands, 1);
    hands = NULL;
  }
  index = 0;
  do {
    state_slot = (SlotEntry *)((int)this + index * 4);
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
    weapon_slot = (SlotEntry *)((int)this + weapon_index * 4);
    weapon = weapon_slot->weapon;
    if (weapon != NULL) {
      deleted_weapon = weapon;
      delete deleted_weapon;
      weapon_slot->weapon = NULL;
    }
    weapon_index = (weapon_index + 1) & 255;
  } while (weapon_index < 5);
  if (electrobolt != NULL) {
    delete electrobolt;
    electrobolt = NULL;
  }
  if (incinerate != NULL) {
    delete incinerate;
    incinerate = NULL;
  }
  if (telekinesis != NULL) {
    delete telekinesis;
    telekinesis = NULL;
  }
  if (weapon_wheel != NULL) {
    delete weapon_wheel;
    weapon_wheel = NULL;
  }
  if (ammo_panel != NULL) {
    delete ammo_panel;
    ammo_panel = NULL;
  }
  if (hud_images != NULL) {
    delete hud_images;
    hud_images = NULL;
  }
  if (guide_arrow != NULL) {
    GuideArrow_Destroy(guide_arrow, 1);
    guide_arrow = NULL;
  }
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

int GeneSlots::AddDollars(int amount) {
  short old_dollars;
  int total;
  unsigned short gain;

  gain = (short)amount;
  old_dollars = dollars;
  if (amount == 0) {
    gain = 1;
  }
  if (old_dollars >= 500) {
    wallet = old_dollars;
    return 0;
  }
  total = old_dollars + gain;
  wallet = old_dollars;
  dollars = total;
  if ((short)total > 500) {
    dollars = 500;
  }
  return 1;
}

int GeneSlots::AddEveHypo() {
  unsigned char max_hypos;
  short hypos;

  max_hypos = GetApp()->game->level->values->max_eve_hypos;
  hypos = eve_hypo_count;
  if (max_hypos <= hypos) {
    return 0;
  }
  eve_hypo_count = hypos + 1;
  return 1;
}

int GeneSlots::AddFirstAidKit() {
  unsigned char max_kits;
  short kits;

  max_kits = GetApp()->game->level->values->max_first_aid_kits;
  kits = medkit_count;
  if (max_kits <= kits) {
    return 0;
  }
  medkit_count = kits + 1;
  return 1;
}

int GeneSlots::IsOutOfEve() {
  if (GetApp()->game->level->values->plasmid_eve_cost > eve && eve_hypo_count <= 0) {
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

  helpers = (BrewHelpers *)GET_HELPER();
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
