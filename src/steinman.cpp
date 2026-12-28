// Dr. Steinman, the boss of the Medical Pavilion.

#include "bioshock.h"

Steinman::Steinman(char *name, int is_scripted) : SteinmanBase(name) {
  AnimatedModel *model;
  IntList **slots;
  SteinmanStateMachine *machine;
  DoomedState *state;
  unsigned int index;
  IntList *state_zero;
  StateThree *state_three;
  Vec3 *state_three_handlers;
  IntList *state_one;
  IntList *state_two;
  StateEight *state_eight;
  StateEightHandlers *state_eight_handlers;
  StateTen *state_ten;
  Vec3 *state_ten_handlers;
  StateSix *state_six;
  IntList *state_seven;
  IntList *state_five;
  IntList *state_four;
  IntList *state_nine;
  StateTwelve *state_twelve;
  StateTwelveHandlers *state_twelve_handlers;
  IntList *state_eleven;

  spawn_list_methods = (int)Vec3List_methods;
  point_growth = 16;
  path = 0;
  spawn_point = (Vec3 *)MALLOC(0);
  point_count = 0;
  height = 0x100000;
  radius = 0x90000;
  is_defeated = is_scripted;
  target = (Target12 *)GetApp()->game->FindEntityByName("player");
  SetType(10);
  CreateModels();
  model = patrol_step;
  slots = &list;
  position = (Vec3 *)&model->position;
  facing = (Vec3 *)(int)&model->forward;
  right = (Vec3 *)(int)&model->right;
  machine = (SteinmanStateMachine *)operator new(20);
  if (machine != NULL) {
    machine->unknown_0 = (int)table_12;
    machine->owner = this;
    machine->current_state = NULL;
    machine->states = (int)slots;
    machine->previous_state = NULL;
  }
  state_machine = machine;
  index = 0;
  do {
    state = (DoomedState *)operator new(188);
    if (state != NULL) {
      state->unknown_0 = (int)table_4;
      state->state_id = (signed char)index;
      state->owner = this;
      state->transition_count = 0;
    }
    *(int *)((int)this + index * 4 + 384) = (int)state;
    index = (index + 1) & 255;
  } while (index < 13);
  state_zero = list;
  AT(PointerList, state_zero, 4).items = (int)Enemy_FacePathPoint;
  AT(PointerList, state_zero, 4).count = (int)Steinman_UpdateAnimation;
  AT(PointerList, state_zero, 4).capacity = (int)Steinman_LeaveState;
  state_three = this->state_three;
  state_three->enter = (int)Steinman_StartThrow;
  state_three_handlers = (Vec3 *)&state_three->update;
  state_three_handlers->x = (int)Steinman_UpdateDodgeShoot;
  state_three_handlers->y = (int)Steinman_LeaveState;
  state_one = list_2;
  AT(PointerList, state_one, 4).items = (int)Steinman_LeaveState;
  AT(PointerList, state_one, 4).count = (int)Steinman_ReturnToIdle;
  AT(PointerList, state_one, 4).capacity = (int)Steinman_LeaveState;
  state_two = list_3;
  AT(PointerList, state_two, 4).count = (int)Steinman_LeaveState;
  AT(PointerList, state_two, 4).items = (int)Steinman_EnterDodge;
  AT(PointerList, state_two, 4).capacity = (int)Steinman_LeaveState;
  state_eight = this->state_eight;
  state_eight->enter = (int)Steinman_EnterStandShoot;
  state_eight_handlers = (StateEightHandlers *)&state_eight->update;
  state_eight_handlers->update = (int)Steinman_UpdateStandShoot;
  state_eight_handlers->exit = (int)Steinman_LeaveState;
  state_ten = this->state_ten;
  state_ten->enter = (int)Steinman_EnterKeepDistance;
  state_ten_handlers = (Vec3 *)&state_ten->state_ten_handlers;
  state_ten_handlers->x = (int)Steinman_UpdateKeepDistance;
  state_ten_handlers->y = (int)Steinman_LeaveState;
  state_six = this->state_six;
  state_six->enter = (int)Steinman_Electrocute;
  state_six->update = (int)Steinman_UpdateElectrocuted;
  state_six->exit = (int)Steinman_LeaveShocked;
  state_seven = list_6;
  AT(PointerList, state_seven, 4).count = (int)Steinman_LeaveState;
  AT(PointerList, state_seven, 4).items = (int)Steinman_PlayAnimation5;
  AT(PointerList, state_seven, 4).capacity = (int)Steinman_LeaveState;
  state_five = list_5;
  AT(PointerList, state_five, 4).count = (int)Steinman_LeaveState;
  AT(PointerList, state_five, 4).items = (int)Steinman_PlayAnimation4;
  AT(PointerList, state_five, 4).capacity = (int)Steinman_LeaveState;
  state_four = list_4;
  AT(PointerList, state_four, 4).count = (int)Steinman_LeaveState;
  AT(PointerList, state_four, 4).items = (int)Steinman_PlayAnimation3;
  AT(PointerList, state_four, 4).capacity = (int)Steinman_LeaveState;
  state_nine = list_7;
  AT(PointerList, state_nine, 4).count = (int)Steinman_LeaveState;
  AT(PointerList, state_nine, 4).items = (int)Steinman_EnterDeathState;
  AT(PointerList, state_nine, 4).capacity = (int)Steinman_LeaveState;
  state_twelve = this->state_twelve;
  state_twelve->enter = (int)Steinman_PlayStateAnimation;
  state_twelve_handlers = (StateTwelveHandlers *)&state_twelve->update;
  state_twelve_handlers->update = (int)Steinman_UpdateReturnToStart;
  state_twelve_handlers->exit = (int)Steinman_LeaveState;
  state_eleven = list_8;
  AT(PointerList, state_eleven, 4).count = (int)Steinman_LeaveState;
  AT(PointerList, state_eleven, 4).items = (int)Steinman_Trigger;
  AT(PointerList, state_eleven, 4).capacity = (int)Steinman_LeaveState;
  list->Add((int)Enemy_AdvancePatrolPoint, list);
  list_2->Add((int)Steinman_AlwaysTrue, list);
  list->Add((int)Steinman_IsAlerted, list_3);
  list_5->Add((int)Steinman_IsAnimationDone, list_3);
  list_4->Add((int)Steinman_IsAnimationDone, list_3);
  list_6->Add((int)Steinman_IsAnimationDone, list_3);
  list_7->Add((int)Steinman_IsAnimationDone, list_8);
  sector = 65535;
  is_active = 0;
  light_hit_count = 0;
  move_speed = 200;
  SetState(1);
  is_dying = 0;
}

void Steinman::CreateModels() {
  Vec3 axis;
  Model *gun;
  Model *glow;

  patrol_step = new AnimatedModel(GetApp()->game->engine);
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  patrol_step->SetRight(&axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  patrol_step->SetForward(&axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  patrol_step->SetUp(&axis);
  patrol_step->Load("steinman_idle.m3d");
  patrol_step->SetScale(0, 0, 0);
  patrol_step->SetRotation(0, 0, 0);
  axis.y = 0;
  axis.x = 0x10000;
  axis.z = 0;
  patrol_step->SetRight(&axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  patrol_step->SetForward(&axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  patrol_step->SetUp(&axis);
  gun = new Model(GetApp()->game->engine);
  gun_model = gun;
  Model_Load((ModelView *)gun, "machinegun.m3d");
  patrol_step->AttachToBone(patrol_step->GetBone(0), (Attachment *)gun_model, 16);
  glow = new Model(GetApp()->game->engine);
  angle_to_target = glow;
  Model_Load((ModelView *)glow, "steinman_glow.m3d");
  LoadAnimations((char *)axis.x, (char *)axis.y, (char *)axis.z);
}

int Steinman::CheckPlayerVisible() {
  Vec3 eye_position;
  Steinman *object;

  object = this;
  GET_POSITION(object, &eye_position);
  eye_position.y += height;
  if (GetApp()->game->level->collision->tree->HasLineOfSight(&eye_position, (Target3 *)target) == 0) {
    is_alerted = 0;
  } else if ((int)GetApp()->game->level->collision->tree->GetDistance(&eye_position, target->position) < 0x640000) {
    is_alerted = 1;
  }
  return is_alerted;
}

void Steinman::CheckStillTargeted() {
  Vec3 to_enemy;
  Vec3 facing;
  Vec3 player_position;
  Vec3 *player_facing;
  int facing_z;
  int is_dead;
  Steinman *object;

  if (target->last_hit_target == this) {
    object = this;
    GET_POSITION(object, &facing);
    GET_POSITION(target, &player_position);
    to_enemy.Subtract(&facing, &player_position);
    to_enemy.x >>= 8;
    to_enemy.z >>= 8;
    player_facing = target->facing;
    facing.x = player_facing->x;
    facing.y = player_facing->y;
    facing_z = player_facing->z;
    to_enemy.y = 0;
    facing.z = facing_z;
    facing.y = 0;
    to_enemy.Normalize();
    facing.Normalize();
    if ((int)ArcCos((int)to_enemy.Dot(&facing)) >> 16 <= 30) {
      is_dead = this->is_dead;
      if (is_dead == 0) {
        return;
      }
    }
    target->last_hit_target = NULL;
    return;
  }
}

// Steinman picks a side that isn't blocked and dodges that way.
void Steinman::ChooseDodge() {
  Vec3 from;
  Vec3 to;
  Vec3 vector;
  int has_tried_sides;
  int roll;
  int eye_y;
  int choice;
  RayHit *left_trace;
  RayHit *right_trace;
  RayHit *back_trace;
  short attempts;
  short direction;
  Steinman *object;

  has_tried_sides = 0;
  object = this;
  GET_POSITION(object, &vector);
  from.Copy2(&vector);
  roll = RandomFixedInRange(0, 0x70000) >> 16;
  if (roll < 2) {
    choice = 0;
  } else if (roll < 5) {
    choice = 1;
  } else {
    choice = 2;
  }
  eye_y = from.y + 0x10000;
  from.y = eye_y;
  to.y = eye_y;
  attempts = 0;
  do {
    if (choice == 0) {
      AnimatedModel_CopyForward(&vector, patrol_step);
      to.x = from.x + (15360 * (vector.x >> 6) >> 10) * 64;
      AnimatedModel_CopyForward(&vector, patrol_step);
      to.z = from.z + (15360 * (vector.z >> 6) >> 10) * 64;
      left_trace = GetApp()->game->level->collision->TraceMovement(&from, &to, this, NULL);
      if (left_trace->kind != 1 && left_trace->kind != 2 && left_trace->kind != 3) {
        *(short *)&dodge_direction = 0;
        SetState(3);
        return;
      }
      if (has_tried_sides == 0) {
        has_tried_sides = 1;
      try_other_side:;
        AnimatedModel_CopyForward(&vector, patrol_step);
        to.x = from.x - (15360 * (vector.x >> 6) >> 10) * 64;
        AnimatedModel_CopyForward(&vector, patrol_step);
        to.z = from.z - (15360 * (vector.z >> 6) >> 10) * 64;
        right_trace = GetApp()->game->level->collision->TraceMovement(&from, &to, this, NULL);
        if (right_trace->kind != 1 && right_trace->kind != 2 && right_trace->kind != 3) {
          direction = 1;
        start_dodge:;
          *(short *)&dodge_direction = direction;
          SetState(3);
          return;
        }
        if (has_tried_sides == 0) {
          choice = 0;
          has_tried_sides = 1;
        } else {
          goto try_back;
        }
      } else {
      try_back:;
        AnimatedModel_GetForward(&vector, patrol_step);
        to.x = from.x - (15360 * (vector.x >> 6) >> 10) * 64;
        AnimatedModel_GetForward(&vector, patrol_step);
        to.z = from.z - (15360 * (vector.z >> 6) >> 10) * 64;
        back_trace = GetApp()->game->level->collision->TraceMovement(&from, &to, this, NULL);
        if (back_trace->kind != 1 && back_trace->kind != 2 && back_trace->kind != 3) {
          direction = 3;
          goto start_dodge;
        }
      dodge_default:;
        direction = 2;
        goto start_dodge;
      }
    } else {
      if (choice == 1) {
        goto try_other_side;
      }
      if (choice == 2) {
        goto try_back;
      }
      if (choice == 3) {
        goto dodge_default;
      }
    }
    attempts = (short)((unsigned short)attempts + 1);
  } while (attempts < 3);
}

int Steinman::DistanceFromTarget(Vec3 *point) {
  Vec3 from;
  Difference difference;
  Vec3 target_position;
  int distance_squared;
  int high_shift;
  int middle_shift;
  unsigned int low_shift;
  int root;
  int correction;
  long long z_squared;
  long long x_squared;

  from.x = point->x;
  from.y = point->y;
  from.z = point->z;
  GET_POSITION(target, &target_position);
  ((Vec3 *)&difference)->Subtract(&target_position, &from);
  x_squared = ((long long)difference.x >> 1) * ((long long)difference.x >> 1) >> 14;
  z_squared = ((long long)difference.z >> 1) * ((long long)difference.z >> 1) >> 14;
  distance_squared = (int)z_squared + (int)x_squared;
  if (*(long long *)table_23 < z_squared + x_squared) {
    distance_squared = *(int *)table_23;
  }
  if (distance_squared >> 16 != 0) {
    high_shift = 24;
  } else {
    high_shift = 8;
  }
  if (distance_squared >> high_shift != 0) {
    middle_shift = high_shift + 4;
  } else {
    middle_shift = high_shift - 4;
  }
  if (distance_squared >> middle_shift != 0) {
    low_shift = middle_shift + 2;
  } else {
    low_shift = middle_shift - 2;
  }
  if (distance_squared >> low_shift != 0) {
    low_shift += 2;
  }
  root = 1 << ((int)(low_shift + (low_shift >> 31)) >> 1);
  for (;;) {
    correction = (distance_squared - root * root) / (root * 2);
    if (correction == 0) {
      break;
    }
    root += correction;
  }
  return (root - 1) << 8 >> 16;
}

Enemy *Steinman_Electrocute(Steinman *steinman) {
  Vec3 origin;
  App *app;
  RecordTable *effects;

  steinman->is_stunned = 1;
  app = GetApp();
  app->game->sound->Play(11);
  steinman->target_distance_squared = GetApp()->game->level->values->unknown_a3;
  effects = GetApp()->game->level->effects;
  origin.x = 0;
  origin.y = 0;
  origin.z = 0;
  effects->Add(17, &origin, 1, steinman);
  return steinman->patrol_step->PlayAnimationSlot(2, 1);
}

Enemy *Steinman_EnterDeathState(Steinman *steinman) {
  steinman->is_loot_shown = 0;
  if (steinman->move_speed <= 0) {
    steinman->is_dying = 1;
  }
  GetApp()->game->FindEntityByName("zTRIGGER_14");
  return steinman->patrol_step->PlayAnimationSlot(7, 0);
}

int Steinman_EnterDodge(Steinman *steinman) {
  steinman->CheckPlayerVisible();
  if (steinman->IsOutsideDodgeRange() != 0) {
    steinman->SetState(10);
  } else {
    steinman->ChooseDodge();
  }
  return 0;
}

Enemy *Steinman_EnterKeepDistance(Steinman *steinman) {
  int slot_offset;
  AnimatedModel *model;

  steinman->move_timer = 3;
  slot_offset = steinman->patrol_step->GetAnimationSlot() - 8;
  if (slot_offset != 0) {
    model = steinman->patrol_step;
    return model->PlayAnimationSlot(8, 1);
  }
  return NULL;
}

Enemy *Steinman_EnterStandShoot(Steinman *steinman) {
  int slot_offset;
  AnimatedModel *model;

  steinman->distance_squared_low = 10;
  steinman->path_length = 0;
  slot_offset = steinman->patrol_step->GetAnimationSlot() - 1;
  if (slot_offset != 0) {
    model = steinman->patrol_step;
    return model->PlayAnimationSlot(1, 1);
  }
  return NULL;
}

void Steinman::FindPlayer() { AT(int, this, 0) = (int)GetApp()->game->FindEntityByName("player"); }

void Steinman::FireGun(int shot_index) {
  Vec3 from;
  Vec3 to;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int target_values[2];
    char damage[4];
  } together;
  auto &target_values = together.target_values;
  auto &damage = together.damage;
#else
  char damage[4];
  int target_values[2];
#endif
  CameraNode *angle;
  int sine;
  int offset_x;
  int second_sine;
  int offset_z;
  App *app;
  RayHit *trace;
  RecordTable *effects;

  angle = (CameraNode *)(60 * shot_index * 0x10000);
  sine = (int)angle->FixedSin();
  offset_x = sine * 8 - sine;
  second_sine = (int)angle->FixedSin();
  offset_z = second_sine * 8 - second_sine;
  if (shot_index == 0) {
    offset_x = 0;
    offset_z = 0;
  }
  GET_POSITION(this, &from);
  from.y += 0x40000;
  GET_POSITION((*(PointList *)&path).capacity, (Vec3 *)target_values);
  to.Copy2((Vec3 *)target_values);
  ((Vec3 *)target_values)->GetFacing((NitroSplicer *)(*(PointList *)&path).capacity);
  to.x += ((*target_values >> 6) * (offset_x >> 6) >> 10) * 64;
  ((Vec3 *)target_values)->GetFacing((NitroSplicer *)(*(PointList *)&path).capacity);
  to.z += ((*target_values >> 6) * (offset_z >> 6) >> 10) * 64;
  app = GetApp();
  app->game->sound->Play(55);
  GET_POSITION((*(PointList *)&path).capacity, (Vec3 *)target_values);
  to.Copy2((Vec3 *)target_values);
  to.y += 0xa0000;
  trace = GetApp()->game->level->collision->tree->TraceShot(&from, &to, this, 0);
  effects = GetApp()->game->level->effects;
  *target_values = 16;
  target_values[1] = 16;
  *(int *)damage = 16;
  effects->Add(11, (Vec3 *)target_values, 2, this);
  if (trace->kind == 2) {
    *(short *)damage = GetApp()->game->level->values->steinman_gun_damage;
    SendEntityEvent((int)GetApp()->game->dispatcher, this, trace->entity, 0, 17, damage);
  }
}

int Steinman::HandleMessage(EntityMessage *event, int) {
  Vec3 position;
  unsigned char event_type;
  int is_defeated;
  int new_y;
  int burned_health;
  int damage;
  int state;

  event_type = event->kind;
  if (event_type != 17) {
    if (event_type <= 17) {
      switch (event_type) {
      case 3:
        is_defeated = this->is_defeated;
        if (is_defeated == 0) {
          new_y = floor_height;
          patrol_step->position_y = (char *)new_y;
        }
        break;
      case 2:
        if (event->sender->type != 0 && event->sender->type != 10) {
          break;
        }
        position.x = previous_position.x;
        position.y = previous_position.y;
        position.z = previous_position.z;
        ((Vec3 *)&patrol_step->position)->Copy2(&position);
        break;
      case 1:
        if (this->is_defeated != 0) {
          return 0;
        }
        new_y = event->data->contact_point.y + 0x10000;
        patrol_step->position_y = (char *)new_y;
        break;
      default:
        break;
      }
    } else {
      switch (event_type) {
      case 54:
        is_alerted = 1;
        if (event->sender->type == 0) {
          target->last_hit_target = this;
        }
        burned_health = move_speed - event->data->amount;
        move_speed = burned_health;
        if (burned_health == 0 || burned_health < 0) {
          move_speed = 0;
          SetState(9);
        }
        if (is_charred == 0) {
          is_charred = 1;
          patrol_step->SetTexture("deadboody_streinman_burn.png");
        }
      flinch:;
        state = 2;
        SetState(state);
        break;
      case 18:
        if (event->sender->type == 0) {
          target->last_hit_target = this;
        }
        if (state_machine->current_state->unknown_b8 == 6 || state_machine->current_state->unknown_b8 == 9) {
          return 0;
        }
        stun_timer = 10;
        is_alerted = 1;
        state = 6;
        SetState(state);
        break;
      }
    }
  } else {
    if (is_active_2 == 0 || is_dying != 0) {
      return 0;
    }
    damage = event->data->amount;
    if (is_stunned != 0) {
      damage = (short)(GetApp()->game->level->values->steinman_stunned_damage_multiplier * damage);
    }
    move_speed -= damage;
    is_alerted = 1;
    if (event->sender->type == 0) {
      target->last_hit_target = this;
    }
    if (damage < 30 && light_hit_count < 5) {
      light_hit_count = (signed char)(light_hit_count + 1);
    } else {
      light_hit_count = 0;
    }
    if (move_speed <= 0) {
      move_speed = 0;
      state = 9;
      SetState(state);
    } else {
      if (state_machine->current_state->unknown_b8 == 2 || state_machine->current_state->unknown_b8 == 6) {
        return 0;
      }
      goto flinch;
    }
  }
  return 0;
}

int Steinman_IsAlerted(Steinman *steinman, int unused_value, long long *unused_pointer) {
  if (steinman->is_alerted == 0 && steinman->is_active != 0) {
    steinman->UpdateAlerted();
  }
  return steinman->is_alerted;
}

int Steinman_IsAnimationDone(Steinman *steinman) {
  int is_done;

  is_done = steinman->patrol_step->IsAnimationFinished(1, 0);
  if (is_done != 0) {
    return 1;
  }
  return 0;
}

int Steinman::IsOutsideDodgeRange() {
  int compared;
  signed char is_in_range;
  long long max_range;

  compared = distance_to_player >= *&steinman_dodge_min_range;
  is_in_range = (signed char)compared;
  if (distance_to_player >= *&steinman_dodge_min_range) {
    max_range = *&steinman_dodge_max_range;
    compared = max_range >= distance_to_player;
    is_in_range = (signed char)compared;
  }
  if (is_in_range) {
    return 0;
  }
  return 1;
}

void Steinman::LoadAnimations(char *unused_x, char *unused_y, char *unused_z) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    NameString name_string;
    char idle_name[60];
    char shoot_name[60];
    char electrobolt_hurt_name[60];
    char wrench_hurt_name[60];
    char shoot_hurt_name[60];
    char incinerate_hurt_name[60];
    char strafe_name[60];
    char fall_name[60];
    char walk_name[60];
    char cutscene_name[60];
    char hideout_name[60];
  } together;
  auto &name_string = together.name_string;
  auto &idle_name = together.idle_name;
  auto &shoot_name = together.shoot_name;
  auto &electrobolt_hurt_name = together.electrobolt_hurt_name;
  auto &wrench_hurt_name = together.wrench_hurt_name;
  auto &shoot_hurt_name = together.shoot_hurt_name;
  auto &incinerate_hurt_name = together.incinerate_hurt_name;
  auto &strafe_name = together.strafe_name;
  auto &fall_name = together.fall_name;
  auto &walk_name = together.walk_name;
  auto &cutscene_name = together.cutscene_name;
  auto &hideout_name = together.hideout_name;
#else
  char hideout_name[60];
  char cutscene_name[60];
  char walk_name[60];
  char fall_name[60];
  char strafe_name[60];
  char incinerate_hurt_name[60];
  char shoot_hurt_name[60];
  char wrench_hurt_name[60];
  char electrobolt_hurt_name[60];
  char shoot_name[60];
  char idle_name[60];
  NameString name_string;
#endif
  unsigned int index;
  unsigned int slot;
  char *name;
  NameBuffer *length;
  NameData *name_data;

  index = 0;
  do {
    STRCPY((int)idle_name + index * 60, table_60);
    index = (index + 1) & 255;
  } while (index < 11);
  STRCPY(idle_name, "leadheaded_splicer_idle.a3d");
  STRCPY(idle_name, "leadheaded_splicer_idle.a3d");
  STRCPY(strafe_name, "leadheaded_splicer_machinegun_strafe_shoot.a3d");
  STRCPY(shoot_name, "leadheaded_splicer_machinegun_shoot.a3d");
  STRCPY(electrobolt_hurt_name, "leadheaded_splicer_machinegun_hurt_electrobolt.a3d");
  STRCPY(incinerate_hurt_name, "leadheaded_splicer_machinegun_hurt_incinerate.a3d");
  STRCPY(shoot_hurt_name, "leadheaded_splicer_machinegun_hurt_shoot.a3d");
  STRCPY(wrench_hurt_name, "leadheaded_splicer_machinegun_hurt_wrench.a3d");
  STRCPY(fall_name, "leadheaded_splicer_fall.a3d");
  STRCPY(walk_name, "leadheaded_splicer_machinegun_walk.a3d");
  STRCPY(cutscene_name, "steinman_steinman_cut_scene.a3d");
  STRCPY(hideout_name, "steinman_smugglers_hideout_splicers.a3d");
  slot = 0;
  do {
    name = (char *)((int)idle_name + slot * 60);
    if (name != NULL && STRCMP(name, table_60) != 0) {
      name_string.name = name;
      name_string.name_data = NULL;
      length = ((String *)&name_string)->TextLength(name);
      if (((String *)&name_string)->Allocate((int)length) != NULL) {
        name_string.name_data->max_length = length;
        ((String *)&name_string)->CopyChars(name);
      }
      if (!1) {
        operator delete[]((void *)(int)name);
      }
      patrol_step->AddAnimationName((String *)&name_string);
      name_data = name_string.name_data;
      FREE(name_data);
    }
    slot = (slot + 1) & 255;
  } while (slot < 11);
}

int Steinman::Render() {
  App *app;
  App *app2;
  int is_glowing;
  App *app3;

  if (is_defeated == 0) {
    is_hidden = 1;
  }
  app = GetApp();
  app->game->renderer->DrawModel(gun_model, 1);
  app2 = GetApp();
  app2->game->renderer->DrawScaledModel(patrol_step, 1);
  if (is_dead != 0) {
    is_glowing = this->is_glowing;
    if (is_glowing != 0) {
      app3 = GetApp();
      app3->game->renderer->DrawModel(angle_to_target, 1);
    }
  }
  if (is_loot_shown != 0 && is_dead == 0) {
    GetApp()->game->level->loot_window->SetProgressBar(AT(short, this, 488), 200);
  }
  return 1;
}

int Steinman::Reset() {
  Vec3 position;
  Vec3 *start_position;

  is_alerted = 0;
  if (is_defeated == 0) {
    SetPosition(spawn_point);
    SetState(1);
    start_position = spawn_point;
  } else {
    position.x = 0;
    position.y = 0;
    position.z = 0;
    SetPosition(&position);
    start_position = this->position;
  }
  SetPreviousPosition(start_position);
  return 0;
}

int Steinman_ReturnToIdle(Steinman *steinman) {
  steinman->SetState(0);
  return 0;
}

void Entity::SetPreviousPosition(Vec3 *position) {
  Vec3 value;

  value.x = position->x;
  value.y = position->y;
  value.z = position->z;
  previous_position.Copy2(&value);
}

Steinman *Steinman::SetState(int state_id) {
  if (state_id < 13) {
    return SteinmanStateMachine_ForceState(state_machine, state_id);
  }
  return this;
}

Enemy *Steinman_StartThrow(Steinman *steinman) {
  Vec3 direction;
  Vec3 target_position;
  Vec3 position;
  Steinman *steinman_object;

  steinman->dodge_timer = 15;
  GET_POSITION(steinman->target, &target_position);
  steinman_object = steinman;
  GET_POSITION(steinman_object, &position);
  direction.Subtract(&target_position, &position);
  direction.Normalize();
  steinman->patrol_step->FaceDirection(&direction);
  steinman->path_length = 0;
  if (steinman->patrol_step->GetAnimationSlot() == 6) {
    return NULL;
  }
  return steinman->patrol_step->PlayAnimationSlot(6, 1);
}

int Steinman_Trigger(Steinman *steinman) {
  Entity *trigger;

  steinman->is_dead = 1;
  trigger = GetApp()->game->FindEntityByName("zTRIGGER_14");
  if (trigger != NULL) {
    SendEntityEvent((int)GetApp()->game->dispatcher, steinman, trigger, 0, 38, NULL);
  }
  return 1;
}

int Steinman::Update(BaseEngine *) {
  Vec3 old_position;
  Vec3 position;
  Vec3 current_position;
  int *y_address;
  Model *glow;
  int scale_y;
  int scale_z;
  Vec3 *new_previous;
  int distance;
  int distance_high;
  Vec3 *spot;
  int x;
  int y;
  int z;
  Steinman *first_object;
  Steinman *second_object;
  Steinman *third_object;
  Steinman *fourth_object;
  Steinman *fifth_object;
  Steinman *sixth_object;

  if (target_2 == 0) {
    return 0;
  }
  is_active_2 = 1;
  patrol_step->GetCurrentFrame(1, 0);
  if (move_speed <= 0) {
    is_dying = 1;
    is_loot_shown = 0;
    move_speed = 0;
    if (state_machine->current_state->unknown_b8 != 9 && state_machine->current_state->unknown_b8 != 11) {
      SteinmanStateMachine_ForceState(state_machine, 9);
    }
  }
  first_object = this;
  GET_POSITION(first_object, &old_position);
  if (is_solid == 0) {
    return 0;
  }
  SteinmanStateMachine_Update(state_machine, 0);
  if (is_dead != 1) {
    patrol_step->Update(0, 1);
  }
  gun_model->Update(0, 1);
  second_object = this;
  second_object->UpdateFloorHeight();
  if (is_dead == 0) {
    CheckStillTargeted();
  } else {
    if (GetApp()->game->level->state != 5 && Player_IsFacingTarget((PlayerView3 *)target, this) != 0) {
      target->last_killed = this;
      GetApp()->game->level->ChangeState(5, 10);
    }
    if (is_glowing != 0) {
      ((Vec3 *)&angle_to_target->position)->Copy2((Vec3 *)&patrol_step->position);
      y_address = (int *)&angle_to_target->position_y;
      *y_address += 0x28000;
      glow = angle_to_target;
      scale_y = (int)patrol_step->scale_y;
      scale_z = (int)patrol_step->scale_z;
      glow->scale_x = (int)patrol_step->scale_x;
      glow->scale_y = scale_y;
      glow->scale_z = scale_z;
      angle_to_target->SetRotation((int)patrol_step->yaw, (int)patrol_step->pitch, (int)patrol_step->roll);
      angle_to_target->Update(0, 1);
    }
  }
  third_object = this;
  GET_POSITION(third_object, &position);
  if (1 == old_position.Equals(&position)) {
    is_moving = 0;
  } else {
    if (is_defeated == 0) {
      new_previous = &old_position;
    } else {
      fourth_object = this;
      GET_POSITION(fourth_object, &current_position);
      new_previous = &current_position;
    }
    SetPreviousPosition(new_previous);
    is_moving = 1;
  }
  fifth_object = this;
  GET_POSITION(fifth_object, &position);
  distance = DistanceFromTarget(&position);
  distance_high = distance >> 31;
  AT(int, this, 508) = distance;
  AT(int, this, 512) = distance_high;
  Steinman_IsAlerted(this, distance_high, &distance_to_player);
  is_active = 1;
  if (state_machine->current_state->unknown_b8 == 11) {
    spot = this->position;
    x = spot->x;
    if (x == 0) {
      y = spot->y;
      if (y == 0) {
        z = spot->z;
        if (z == 0) {
          is_active = 0;
        }
      }
    }
  }
  sixth_object = this;
  sixth_object->UpdateFloorHeight();
  return 1;
}

void Steinman::UpdateAlerted() {
  Vec3 facing;
  Vec3 direction;
  Vec3 player_position;
  Vec3 position;
  int zero;
  Steinman *object;

  AnimatedModel_GetForward(&facing, patrol_step);
  GET_POSITION(target, &player_position);
  object = this;
  GET_POSITION(object, &position);
  direction.Subtract(&player_position, &position);
  zero = 0;
  direction.Normalize();
  if ((int)facing.Dot(&direction) < 0) {
    is_alerted = zero;
  } else {
    CheckPlayerVisible();
  }
}

int Steinman_UpdateAnimation(Steinman *steinman) {
  if (steinman->unknown_1b4 <= 1) {
    if (steinman->patrol_step->GetAnimationSlot() != 0) {
      steinman->patrol_step->PlayAnimationSlot(0, 1);
    }
  } else {
    steinman->patrol_step->MoveForward(0x30000);
  }
  return 1;
}

int Steinman_UpdateDodgeShoot(Steinman *steinman) {
  Vec3 direction;
  Vec3 player_position;
  Vec3 position;
  unsigned short cooldown;
  int timer;
  AnimatedModel *model;
  int shots;
  Steinman *object;

  GET_POSITION(steinman->target, &player_position);
  object = steinman;
  GET_POSITION(object, &position);
  direction.Subtract(&player_position, &position);
  direction.Normalize();
  steinman->patrol_step->FaceDirection(&direction);
  if (*(unsigned short *)&steinman->path_length != 0) {
    cooldown = steinman->path_length;
    steinman->path_length = cooldown - 1;
  }
  timer = *(unsigned short *)&steinman->dodge_timer - 1;
  steinman->dodge_timer = timer;
  if ((short)timer < 1) {
    steinman->SetState(8);
    return 1;
  }
  if (steinman->dodge_direction == 0) {
    steinman->patrol_step->MoveRight(0x30000);
  } else if (steinman->dodge_direction == 1) {
    steinman->patrol_step->MoveLeft(0x30000);
  } else {
    model = steinman->patrol_step;
    if (steinman->dodge_direction == 2) {
      model->MoveForward(0x30000);
    } else {
      model->MoveBackward(0x30000);
    }
  }
  if (*(unsigned short *)&steinman->path_length == 0) {
    steinman->distance_squared_high = 1;
    shots = RandomFixedInRange(0x20000, 0x40000) >> 16;
    steinman->burst_size = shots;
    steinman->path_length = shots + 20;
  }
  if (steinman->distance_squared_high < steinman->burst_size) {
    steinman->FireGun(steinman->distance_squared_high - 1);
    steinman->distance_squared_high = *(unsigned short *)&steinman->distance_squared_high + 1;
  }
  return 0;
}

int Steinman_UpdateElectrocuted(Steinman *steinman) {
  int timer;
  SteinmanStateMachine *machine;

  timer = steinman->target_distance_squared - 1;
  steinman->target_distance_squared = timer;
  if (timer <= 0) {
    steinman->target_distance_squared = 0;
    machine = steinman->state_machine;
    SteinmanStateMachine_ForceState(machine, 2);
  }
  return 1;
}

int Steinman::UpdateFloorHeight() { floor_height = (int)patrol_step->position_y - 0x30000; }

int Steinman_UpdateKeepDistance(Steinman *steinman) {
  Vec3 player_position;
  int difference[3];
  Vec3 *direction;
  unsigned short timer;

  direction = &steinman->direction;
  if (steinman->distance_to_player < *&steinman_too_close_distance) {
    GET_POSITION(steinman->target, &player_position);
    ((Vec3 *)difference)->Subtract(&player_position, (Vec3 *)&steinman->patrol_step->position);
    direction->Copy2((Vec3 *)difference);
    direction->Normalize();
    steinman->patrol_step->FaceDirection(direction);
    steinman->patrol_step->MoveBackward(0x30000);
  } else if (*&steinman_far_distance >= steinman->distance_to_player) {
    steinman->move_timer = 0;
  } else {
    GET_POSITION(steinman->target, &player_position);
    ((Vec3 *)difference)->Subtract(&player_position, (Vec3 *)&steinman->patrol_step->position);
    direction->Copy2((Vec3 *)difference);
    direction->Normalize();
    steinman->patrol_step->FaceDirection(direction);
    steinman->patrol_step->MoveForward(0x30000);
  }
  if (*(unsigned short *)&steinman->move_timer != 0) {
    timer = steinman->move_timer;
    steinman->move_timer = timer - 1;
  } else {
    steinman->SetState(8);
  }
  return 1;
}

int Steinman_UpdateReturnToStart(Steinman *steinman) {
  int should_return;

  if (steinman->patrol_step->IsAnimationFinished(1, 0) != 0) {
    should_return = steinman->should_return;
    if (should_return == 1) {
      steinman->patrol_step->PlayAnimationSlot(1, 0);
      steinman->patrol_step->Update(0, 1);
      steinman->SetPosition(steinman->spawn_point);
      steinman->patrol_step->Update(0, 1);
      steinman->SetState(1);
      steinman->SetPreviousPosition(steinman->spawn_point);
      return 1;
    }
  }
  return 0;
}

int Steinman_UpdateStandShoot(Steinman *steinman) {
  unsigned short cooldown;
  int timer;
  int shots;

  if (*(unsigned short *)&steinman->path_length != 0) {
    cooldown = steinman->path_length;
    steinman->path_length = cooldown - 1;
  }
  timer = *(unsigned short *)&steinman->distance_squared_low - 1;
  steinman->distance_squared_low = timer;
  if ((short)timer < 1) {
    steinman->SetState(2);
  } else {
    if (*(unsigned short *)&steinman->path_length == 0) {
      steinman->distance_squared_high = 1;
      shots = RandomFixedInRange(0x20000, 0x40000) >> 16;
      steinman->burst_size = shots;
      steinman->path_length = shots + 15;
    }
    if (steinman->distance_squared_high < steinman->burst_size) {
      steinman->FireGun(steinman->distance_squared_high - 1);
      steinman->distance_squared_high = *(unsigned short *)&steinman->distance_squared_high + 1;
    }
  }
  return 0;
}

Steinman::~Steinman() {
  unsigned int index;
  Slot25 *slot;
  DoomedState *state;
  DoomedState *doomed_state;

  if (patrol_step != NULL) {
    delete patrol_step;
    patrol_step = NULL;
  }
  if (angle_to_target != NULL) {
    delete angle_to_target;
    angle_to_target = NULL;
  }
  if (state_machine != NULL) {
    VCALL(state_machine, ENTITY_DESTROY)(state_machine, 1);
    state_machine = NULL;
  }
  index = 0;
  do {
    slot = (Slot25 *)((int)this + index * 4);
    state = slot->doomed_state;
    if (state != NULL) {
      doomed_state = state;
      VCALL(doomed_state, OBJECT_DESTROY)(doomed_state, 1);
      slot->doomed_state = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 13);
  point_count = 0;
  spawn_list_methods = (int)Vec3List_methods;
  if (spawn_point != NULL) {
    FREE(spawn_point);
    spawn_point = NULL;
  }
}
