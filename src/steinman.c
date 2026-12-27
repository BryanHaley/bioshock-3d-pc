// Dr. Steinman, the boss of the Medical Pavilion.

#include "bioshock.h"

Steinman *Steinman_Create(Steinman *steinman, char *name, int is_scripted) {
  AnimatedModel *model;
  List **slots;
  SteinmanStateMachine *machine;
  DoomedState *state;
  unsigned int index;
  List *state_zero;
  StateThree *state_three;
  StateThreeHandlers *state_three_handlers;
  List *state_one;
  List *state_two;
  StateEight *state_eight;
  StateEightHandlers *state_eight_handlers;
  StateTen *state_ten;
  StateTenHandlers *state_ten_handlers;
  StateSix *state_six;
  List *state_seven;
  List *state_five;
  List *state_four;
  List *state_nine;
  StateTwelve *state_twelve;
  StateTwelveHandlers *state_twelve_handlers;
  List *state_eleven;

  if (steinman == NULL) {
    steinman = (Steinman *)operator_new(552);
    if (steinman == NULL) {
      steinman = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    EntityBase_Create((EntityBase *)steinman, name);
    steinman->is_playing = steinman;
    steinman->scene_model = NULL;
    steinman->unknown_178 = 0;
    steinman->methods = (int)Steinman_methods;
    steinman->spawn_list_methods = (int)Vec3List_methods;
    steinman->path_points = 16;
    steinman->spawn_capacity = 0;
    steinman->spawn_point = MALLOC(0);
    steinman->path_index = 0;
    steinman->height = 0x100000;
    steinman->radius = 0x90000;
    steinman->is_defeated = is_scripted;
    steinman->target = (Target12 *)Game_FindEntityByName(GetApp()->game, "player");
    Entity_SetType((EntityView5 *)steinman, 10);
    Steinman_CreateModels(steinman);
    model = steinman->patrol_step;
    slots = &steinman->list;
    steinman->position = (Vec3 *)&model->position;
    steinman->facing = (int)&model->forward;
    steinman->right = (int)&model->right;
    machine = (SteinmanStateMachine *)operator_new(20);
    if (machine != NULL) {
      machine->unknown_0 = (int)table_12;
      machine->owner = steinman;
      machine->current_state = NULL;
      machine->states = (int)slots;
      machine->previous_state = NULL;
    }
    steinman->state_machine = machine;
    index = 0;
    do {
      state = (DoomedState *)operator_new(188);
      if (state != NULL) {
        state->unknown_0 = (int)table_4;
        state->state_id = (signed char)index;
        state->owner = steinman;
        state->transition_count = 0;
      }
      *(int *)((int)steinman + index * 4 + 384) = (int)state;
      index = (index + 1) & 255;
    } while (index < 13);
    state_zero = steinman->list;
    state_zero->items.items = (int)Enemy_FacePathPoint;
    state_zero->items.count = (int)Steinman_UpdateAnimation;
    state_zero->items.capacity = (int)Steinman_LeaveState;
    state_three = steinman->state_three;
    state_three->enter = (int)Steinman_StartThrow;
    state_three_handlers = (StateThreeHandlers *)&state_three->update;
    state_three_handlers->update = (int)Steinman_UpdateDodgeShoot;
    state_three_handlers->exit = (int)Steinman_LeaveState;
    state_one = steinman->list_2;
    state_one->items.items = (int)Steinman_LeaveState;
    state_one->items.count = (int)Steinman_ReturnToIdle;
    state_one->items.capacity = (int)Steinman_LeaveState;
    state_two = steinman->list_3;
    state_two->items.count = (int)Steinman_LeaveState;
    state_two->items.items = (int)Steinman_EnterDodge;
    state_two->items.capacity = (int)Steinman_LeaveState;
    state_eight = steinman->state_eight;
    state_eight->enter = (int)Steinman_EnterStandShoot;
    state_eight_handlers = (StateEightHandlers *)&state_eight->update;
    state_eight_handlers->update = (int)Steinman_UpdateStandShoot;
    state_eight_handlers->exit = (int)Steinman_LeaveState;
    state_ten = steinman->state_ten;
    state_ten->enter = (int)Steinman_EnterKeepDistance;
    state_ten_handlers = (StateTenHandlers *)&state_ten->state_ten_handlers;
    state_ten_handlers->update = (int)Steinman_UpdateKeepDistance;
    state_ten_handlers->exit = (int)Steinman_LeaveState;
    state_six = steinman->state_six;
    state_six->enter = (int)Steinman_Electrocute;
    state_six->update = (int)Steinman_UpdateElectrocuted;
    state_six->exit = (int)Steinman_LeaveShocked;
    state_seven = steinman->list_6;
    state_seven->items.count = (int)Steinman_LeaveState;
    state_seven->items.items = (int)Steinman_PlayAnimation5;
    state_seven->items.capacity = (int)Steinman_LeaveState;
    state_five = steinman->list_5;
    state_five->items.count = (int)Steinman_LeaveState;
    state_five->items.items = (int)Steinman_PlayAnimation4;
    state_five->items.capacity = (int)Steinman_LeaveState;
    state_four = steinman->list_4;
    state_four->items.count = (int)Steinman_LeaveState;
    state_four->items.items = (int)Steinman_PlayAnimation3;
    state_four->items.capacity = (int)Steinman_LeaveState;
    state_nine = steinman->list_7;
    state_nine->items.count = (int)Steinman_LeaveState;
    state_nine->items.items = (int)Steinman_EnterDeathState;
    state_nine->items.capacity = (int)Steinman_LeaveState;
    state_twelve = steinman->state_twelve;
    state_twelve->enter = (int)Steinman_PlayStateAnimation;
    state_twelve_handlers = (StateTwelveHandlers *)&state_twelve->update;
    state_twelve_handlers->update = (int)Steinman_UpdateReturnToStart;
    state_twelve_handlers->exit = (int)Steinman_LeaveState;
    state_eleven = steinman->list_8;
    state_eleven->items.count = (int)Steinman_LeaveState;
    state_eleven->items.items = (int)Steinman_Trigger;
    state_eleven->items.capacity = (int)Steinman_LeaveState;
    ScriptList_Add(steinman->list, (int)Enemy_AdvancePatrolPoint, steinman->list);
    ScriptList_Add(steinman->list_2, (int)Steinman_AlwaysTrue, steinman->list);
    ScriptList_Add(steinman->list, (int)Steinman_IsAlerted, steinman->list_3);
    ScriptList_Add(steinman->list_5, (int)Steinman_IsAnimationDone, steinman->list_3);
    ScriptList_Add(steinman->list_4, (int)Steinman_IsAnimationDone, steinman->list_3);
    ScriptList_Add(steinman->list_6, (int)Steinman_IsAnimationDone, steinman->list_3);
    ScriptList_Add(steinman->list_7, (int)Steinman_IsAnimationDone, steinman->list_8);
    steinman->sector = 65535;
    steinman->is_active = 0;
    steinman->light_hit_count = 0;
    steinman->move_speed = 200;
    Steinman_SetState(steinman, 1);
    steinman->is_dying = 0;
  }
  return steinman;
}

void Steinman_CreateModels(Steinman *steinman) {
  Vec3 axis;
  Model *gun;
  Model *glow;

  steinman->patrol_step = AnimatedModel_Create(NULL, GetApp()->game->engine);
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  AnimatedModel_SetRight(steinman->patrol_step, &axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  AnimatedModel_SetForward(steinman->patrol_step, &axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  AnimatedModel_SetUp(steinman->patrol_step, &axis);
  AnimatedModel_Load(steinman->patrol_step, "steinman_idle.m3d");
  VCALL(steinman->patrol_step, MODEL_SET_SCALE)(steinman->patrol_step, 0, 0, 0);
  VCALL(steinman->patrol_step, MODEL_SET_ROTATION)(steinman->patrol_step, 0, 0, 0);
  axis.y = 0;
  axis.x = 0x10000;
  axis.z = 0;
  AnimatedModel_SetRight(steinman->patrol_step, &axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  AnimatedModel_SetForward(steinman->patrol_step, &axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  AnimatedModel_SetUp(steinman->patrol_step, &axis);
  gun = Model_Create(NULL, GetApp()->game->engine);
  steinman->gun_model = gun;
  Model_Load((ModelView *)gun, "machinegun.m3d");
  AnimatedModel_AttachToBone(steinman->patrol_step, AnimatedModel_GetBone(steinman->patrol_step, 0),
                             (Attachment *)steinman->gun_model, 16);
  glow = Model_Create(NULL, GetApp()->game->engine);
  steinman->angle_to_target = glow;
  Model_Load((ModelView *)glow, "steinman_glow.m3d");
  Steinman_LoadAnimations(steinman, (char *)axis.x, (char *)axis.y, (char *)axis.z);
}

int Steinman_CheckPlayerVisible(Steinman *steinman) {
  Vec3 eye_position;
  Steinman *object;

  object = steinman;
  VCALL(object, ENTITY_GET_POSITION)(&eye_position, object);
  eye_position.y += steinman->height;
  if (CollisionMap_HasLineOfSight((CollisionMap *)GetApp()->game->level->collision->tree, &eye_position,
                                  (Target3 *)steinman->target) == 0) {
    steinman->is_alerted = 0;
  } else if ((int)CollisionMap_GetDistance((CollisionMap *)GetApp()->game->level->collision->tree, &eye_position,
                                           steinman->target->position) < 0x640000) {
    steinman->is_alerted = 1;
  }
  return steinman->is_alerted;
}

void Steinman_CheckStillTargeted(Steinman *steinman) {
  Vec3 to_enemy;
  Vec3 facing;
  Vec3 player_position;
  Vec3 *player_facing;
  int facing_z;
  int is_dead;
  Steinman *object;

  if (steinman->target->last_hit_target == steinman) {
    object = steinman;
    VCALL(object, ENTITY_GET_POSITION)(&facing, object);
    VCALL(steinman->target, ENTITY_GET_POSITION)(&player_position, steinman->target);
    Vec3_Subtract(&to_enemy, &facing, &player_position);
    to_enemy.x >>= 8;
    to_enemy.z >>= 8;
    player_facing = steinman->target->facing;
    facing.x = player_facing->x;
    facing.y = player_facing->y;
    facing_z = player_facing->z;
    to_enemy.y = 0;
    facing.z = facing_z;
    facing.y = 0;
    Vec3_Normalize(&to_enemy);
    Vec3_Normalize(&facing);
    if ((int)ArcCos((int)Vec3_Dot(&to_enemy, &facing)) >> 16 <= 30) {
      is_dead = steinman->is_dead;
      if (is_dead == 0) {
        return;
      }
    }
    steinman->target->last_hit_target = NULL;
    return;
  }
}

// Steinman picks a side that isn't blocked and dodges that way.
void Steinman_ChooseDodge(Steinman *steinman) {
  Vec3 from;
  Vec3 to;
  Vec3 vector;
  int has_tried_sides;
  int roll;
  int eye_y;
  int choice;
  TraceHit *left_trace;
  TraceHit *right_trace;
  TraceHit *back_trace;
  short attempts;
  short direction;
  Steinman *object;

  has_tried_sides = 0;
  object = steinman;
  VCALL(object, ENTITY_GET_POSITION)(&vector, object);
  Vec3_Copy(&from, &vector);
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
      AnimatedModel_CopyForward(&vector, steinman->patrol_step);
      to.x = from.x + (15360 * (vector.x >> 6) >> 10) * 64;
      AnimatedModel_CopyForward(&vector, steinman->patrol_step);
      to.z = from.z + (15360 * (vector.z >> 6) >> 10) * 64;
      left_trace = CollisionWorld_TraceMovement(GetApp()->game->level->collision, &from, &to, (Entity *)steinman, NULL);
      if (left_trace->kind != 1 && left_trace->kind != 2 && left_trace->kind != 3) {
        *(short *)&steinman->dodge_direction = 0;
        Steinman_SetState(steinman, 3);
        return;
      }
      if (has_tried_sides == 0) {
        has_tried_sides = 1;
      try_other_side:;
        AnimatedModel_CopyForward(&vector, steinman->patrol_step);
        to.x = from.x - (15360 * (vector.x >> 6) >> 10) * 64;
        AnimatedModel_CopyForward(&vector, steinman->patrol_step);
        to.z = from.z - (15360 * (vector.z >> 6) >> 10) * 64;
        right_trace =
            CollisionWorld_TraceMovement(GetApp()->game->level->collision, &from, &to, (Entity *)steinman, NULL);
        if (right_trace->kind != 1 && right_trace->kind != 2 && right_trace->kind != 3) {
          direction = 1;
        start_dodge:;
          *(short *)&steinman->dodge_direction = direction;
          Steinman_SetState(steinman, 3);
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
        AnimatedModel_GetForward(&vector, steinman->patrol_step);
        to.x = from.x - (15360 * (vector.x >> 6) >> 10) * 64;
        AnimatedModel_GetForward(&vector, steinman->patrol_step);
        to.z = from.z - (15360 * (vector.z >> 6) >> 10) * 64;
        back_trace =
            CollisionWorld_TraceMovement(GetApp()->game->level->collision, &from, &to, (Entity *)steinman, NULL);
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

int Steinman_DistanceFromTarget(Steinman *steinman, Vec3 *point) {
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
  VCALL(steinman->target, ENTITY_GET_POSITION)(&target_position, steinman->target);
  Vec3_Subtract((Vec3 *)&difference, &target_position, &from);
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

Enemy *Steinman_Electrocute(Steinman4 *steinman) {
  Vec3 origin;
  App *app;
  Effects *effects;

  steinman->unknown_84 = 1;
  app = GetApp();
  VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 11);
  steinman->unknown_220 = GetApp()->game->level->values->unknown_a3;
  effects = GetApp()->game->level->effects;
  origin.x = 0;
  origin.y = 0;
  origin.z = 0;
  Effects_Add(effects, 17, &origin, 1, (OwnerObject *)steinman);
  return AnimatedModel_PlayAnimationSlot(steinman->animated_model, 2, 1);
}

Enemy *Steinman_EnterDeathState(Steinman *steinman) {
  steinman->is_loot_shown = 0;
  if (steinman->move_speed <= 0) {
    steinman->is_dying = 1;
  }
  Game_FindEntityByName(GetApp()->game, "zTRIGGER_14");
  return AnimatedModel_PlayAnimationSlot(steinman->patrol_step, 7, 0);
}

int Steinman_EnterDodge(Steinman *steinman) {
  Steinman_CheckPlayerVisible(steinman);
  if (Steinman_IsOutsideDodgeRange(steinman) != 0) {
    Steinman_SetState(steinman, 10);
  } else {
    Steinman_ChooseDodge(steinman);
  }
  return 0;
}

Enemy *Steinman_EnterKeepDistance(Steinman *steinman) {
  int slot_offset;
  AnimatedModel *model;

  steinman->move_timer = 3;
  slot_offset = AnimatedModel_GetAnimationSlot(steinman->patrol_step) - 8;
  if (slot_offset != 0) {
    model = steinman->patrol_step;
    return AnimatedModel_PlayAnimationSlot(model, 8, 1);
  }
  return NULL;
}

Enemy *Steinman_EnterStandShoot(Steinman *steinman) {
  int slot_offset;
  AnimatedModel *model;

  steinman->distance_squared_low = 10;
  steinman->path_length = 0;
  slot_offset = AnimatedModel_GetAnimationSlot(steinman->patrol_step) - 1;
  if (slot_offset != 0) {
    model = steinman->patrol_step;
    return AnimatedModel_PlayAnimationSlot(model, 1, 1);
  }
  return NULL;
}

void Steinman_FindPlayer(Steinman *steinman) {
  steinman->methods = (int)Game_FindEntityByName(GetApp()->game, "player");
}

void Steinman_FireGun(Enemy *steinman, int shot_index) {
  Vec3 from;
  Vec3 to;
  char damage[4];
  int target_values[2];
  CameraNode *angle;
  int sine;
  int offset_x;
  int second_sine;
  int offset_z;
  MethodOffsets *methods;
  int get_position_offset;
  App *app;
  TraceHit *trace;
  Effects *effects;

  angle = (CameraNode *)(60 * shot_index * 0x10000);
  sine = (int)FixedSin(angle);
  offset_x = sine * 8 - sine;
  second_sine = (int)FixedSin(angle);
  offset_z = second_sine * 8 - second_sine;
  methods = steinman->methods;
  get_position_offset = (int)methods->get_position_offset;
  if (shot_index == 0) {
    offset_x = 0;
    offset_z = 0;
  }
  ((Function)(get_position_offset + (int)methods))(&from, steinman);
  from.y += 0x40000;
  VCALL(steinman->path.capacity, 28)(target_values, steinman->path.capacity);
  Vec3_Copy(&to, (Vec3 *)target_values);
  SceneNode_GetFacing((Vec3 *)target_values, (Node3 *)steinman->path.capacity);
  to.x += ((*target_values >> 6) * (offset_x >> 6) >> 10) * 64;
  SceneNode_GetFacing((Vec3 *)target_values, (Node3 *)steinman->path.capacity);
  to.z += ((*target_values >> 6) * (offset_z >> 6) >> 10) * 64;
  app = GetApp();
  VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 55);
  VCALL(steinman->path.capacity, 28)(target_values, steinman->path.capacity);
  Vec3_Copy(&to, (Vec3 *)target_values);
  to.y += 0xa0000;
  trace =
      CollisionMap_TraceShot((CollisionMap *)GetApp()->game->level->collision->tree, &from, &to, (Entity *)steinman, 0);
  effects = GetApp()->game->level->effects;
  *target_values = 16;
  target_values[1] = 16;
  *(int *)damage = 16;
  Effects_Add(effects, 11, (Vec3 *)target_values, 2, (OwnerObject *)steinman);
  if (trace->kind == 2) {
    *(short *)damage = GetApp()->game->level->values->steinman_gun_damage;
    SendEntityEvent(GetApp()->game->dispatcher, (Entity *)steinman, trace->entity, 0, 17, damage);
  }
}

int Steinman_HandleMessage(Steinman *steinman, EntityMessage *event) {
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
        is_defeated = steinman->is_defeated;
        if (is_defeated == 0) {
          new_y = steinman->floor_height;
          steinman->patrol_step->position_y = (char *)new_y;
        }
        break;
      case 2:
        if (event->sender->type != 0 && event->sender->type != 10) {
          break;
        }
        position.x = steinman->previous_position.x;
        position.y = steinman->previous_position.y;
        position.z = steinman->previous_position.z;
        Vec3_Copy((Vec3 *)&steinman->patrol_step->position, &position);
        break;
      case 1:
        if (steinman->is_defeated != 0) {
          return 0;
        }
        new_y = event->data->contact_point.y + 0x10000;
        steinman->patrol_step->position_y = (char *)new_y;
        break;
      default:
        break;
      }
    } else {
      switch (event_type) {
      case 54:
        steinman->is_alerted = 1;
        if (event->sender->type == 0) {
          steinman->target->last_hit_target = steinman;
        }
        burned_health = steinman->move_speed - event->data->amount;
        steinman->move_speed = burned_health;
        if (burned_health == 0 || burned_health < 0) {
          steinman->move_speed = 0;
          Steinman_SetState(steinman, 9);
        }
        if (steinman->is_charred == 0) {
          steinman->is_charred = 1;
          AnimatedModel_SetTexture(steinman->patrol_step, "deadboody_streinman_burn.png");
        }
      flinch:;
        state = 2;
        Steinman_SetState(steinman, state);
        break;
      case 18:
        if (event->sender->type == 0) {
          steinman->target->last_hit_target = steinman;
        }
        if (steinman->state_machine->current_state->unknown_b8 == 6 ||
            steinman->state_machine->current_state->unknown_b8 == 9) {
          return 0;
        }
        steinman->stun_timer = 10;
        steinman->is_alerted = 1;
        state = 6;
        Steinman_SetState(steinman, state);
        break;
      }
    }
  } else {
    if (steinman->is_active_2 == 0 || steinman->is_dying != 0) {
      return 0;
    }
    damage = event->data->amount;
    if (steinman->is_stunned != 0) {
      damage = (short)(GetApp()->game->level->values->steinman_stunned_damage_multiplier * damage);
    }
    steinman->move_speed -= damage;
    steinman->is_alerted = 1;
    if (event->sender->type == 0) {
      steinman->target->last_hit_target = steinman;
    }
    if (damage < 30 && steinman->light_hit_count < 5) {
      steinman->light_hit_count = (signed char)(steinman->light_hit_count + 1);
    } else {
      steinman->light_hit_count = 0;
    }
    if (steinman->move_speed <= 0) {
      steinman->move_speed = 0;
      state = 9;
      Steinman_SetState(steinman, state);
    } else {
      if (steinman->state_machine->current_state->unknown_b8 == 2 ||
          steinman->state_machine->current_state->unknown_b8 == 6) {
        return 0;
      }
      goto flinch;
    }
  }
  return 0;
}

int Steinman_IsAlerted(Steinman *steinman, int unused_value, long long *unused_pointer) {
  if (steinman->is_alerted == 0 && steinman->is_active != 0) {
    Steinman_UpdateAlerted(steinman);
  }
  return steinman->is_alerted;
}

int Steinman_IsAnimationDone(Steinman *steinman) {
  int is_done;

  is_done = AnimatedModel_IsAnimationFinished(steinman->patrol_step, 1, 0);
  if (is_done != 0) {
    return 1;
  }
  return 0;
}

int Steinman_IsOutsideDodgeRange(Steinman *steinman) {
  signed char is_in_range;
  long long max_range;

  is_in_range = steinman->distance_to_player >= *(const long long *)&steinman_dodge_min_range;
  if (steinman->distance_to_player >= *(const long long *)&steinman_dodge_min_range) {
    max_range = *(const long long *)&steinman_dodge_max_range;
    is_in_range = max_range >= steinman->distance_to_player;
  }
  if (is_in_range) {
    return 0;
  }
  return 1;
}

void Steinman_LoadAnimations(Steinman *steinman, char *unused_x, char *unused_y, char *unused_z) {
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
      length = String_TextLength((String *)&name_string, name);
      if (String_Allocate((String *)&name_string, (int)length) != NULL) {
        name_string.name_data->max_length = length;
        String_CopyChars((String *)&name_string, name);
      }
      if (!1) {
        operator_delete_array((int)name);
      }
      AnimatedModel_AddAnimationName(steinman->patrol_step, (String *)&name_string);
      name_data = name_string.name_data;
      FREE(name_data);
    }
    slot = (slot + 1) & 255;
  } while (slot < 11);
}

int Steinman_Render(Steinman *steinman) {
  App *app;
  App *app2;
  int is_glowing;
  App *app3;

  if (steinman->is_defeated == 0) {
    steinman->is_hidden = 1;
  }
  app = GetApp();
  VCALL(app->game->renderer, RENDERER_DRAW_MODEL)(app->game->renderer, steinman->gun_model, 1);
  app2 = GetApp();
  VCALL(app2->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app2->game->renderer, steinman->patrol_step, 1);
  if (steinman->is_dead != 0) {
    is_glowing = steinman->is_glowing;
    if (is_glowing != 0) {
      app3 = GetApp();
      VCALL(app3->game->renderer, RENDERER_DRAW_MODEL)(app3->game->renderer, steinman->angle_to_target, 1);
    }
  }
  if (steinman->is_loot_shown != 0 && steinman->is_dead == 0) {
    LootWindow_SetProgressBar(GetApp()->game->level->loot_window, AT(short, steinman, 488), 200);
  }
  return 1;
}

int Steinman_Reset(Steinman *steinman) {
  Vec3 position;
  Vec3 *start_position;

  steinman->is_alerted = 0;
  if (steinman->is_defeated == 0) {
    Entity_SetPosition((EntityPosition *)steinman, steinman->spawn_point);
    Steinman_SetState(steinman, 1);
    start_position = steinman->spawn_point;
  } else {
    position.x = 0;
    position.y = 0;
    position.z = 0;
    Entity_SetPosition((EntityPosition *)steinman, &position);
    start_position = steinman->position;
  }
  Steinman_SetPreviousPosition(steinman, start_position);
  return 0;
}

int Steinman_ReturnToIdle(Steinman *steinman) {
  Steinman_SetState(steinman, 0);
  return 0;
}

void Steinman_SetPreviousPosition(Steinman *steinman, Vec3 *position) {
  Vec3 value;

  value.x = position->x;
  value.y = position->y;
  value.z = position->z;
  Vec3_Copy(&steinman->previous_position, &value);
}

Steinman *Steinman_SetState(Steinman *steinman, int state_id) {
  if (state_id < 13) {
    return SteinmanStateMachine_ForceState(steinman->state_machine, state_id);
  }
  return steinman;
}

Enemy *Steinman_StartThrow(Steinman *steinman) {
  Vec3 direction;
  Vec3 target_position;
  Vec3 position;
  Steinman *steinman_object;

  steinman->dodge_timer = 15;
  VCALL(steinman->target, ENTITY_GET_POSITION)(&target_position, steinman->target);
  steinman_object = steinman;
  VCALL(steinman_object, ENTITY_GET_POSITION)(&position, steinman_object);
  Vec3_Subtract(&direction, &target_position, &position);
  Vec3_Normalize(&direction);
  AnimatedModel_FaceDirection(steinman->patrol_step, &direction);
  steinman->path_length = 0;
  if (AnimatedModel_GetAnimationSlot(steinman->patrol_step) == 6) {
    return NULL;
  }
  return AnimatedModel_PlayAnimationSlot(steinman->patrol_step, 6, 1);
}

int Steinman_Trigger(Steinman3 *steinman) {
  Entity *trigger;

  steinman->unknown_78 = 1;
  trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_14");
  if (trigger != NULL) {
    SendEntityEvent(GetApp()->game->dispatcher, (Entity *)steinman, trigger, 0, 38, NULL);
  }
  return 1;
}

int Steinman_Update(Steinman *steinman) {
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

  if (steinman->target_2 == 0) {
    return 0;
  }
  steinman->is_active_2 = 1;
  AnimatedModel_GetCurrentFrame(steinman->patrol_step, 1, 0);
  if (steinman->move_speed <= 0) {
    steinman->is_dying = 1;
    steinman->is_loot_shown = 0;
    steinman->move_speed = 0;
    if (steinman->state_machine->current_state->unknown_b8 != 9 &&
        steinman->state_machine->current_state->unknown_b8 != 11) {
      SteinmanStateMachine_ForceState(steinman->state_machine, 9);
    }
  }
  first_object = steinman;
  VCALL(first_object, ENTITY_GET_POSITION)(&old_position, first_object);
  if (steinman->is_solid == 0) {
    return 0;
  }
  SteinmanStateMachine_Update(steinman->state_machine, 0);
  if (steinman->is_dead != 1) {
    VCALL(steinman->patrol_step, MODEL_UPDATE)(steinman->patrol_step, 0, 1);
  }
  VCALL(steinman->gun_model, MODEL_UPDATE)(steinman->gun_model, 0, 1);
  second_object = steinman;
  VCALL(second_object, ENTITY_UPDATE_FLOOR_HEIGHT)(second_object);
  if (steinman->is_dead == 0) {
    Steinman_CheckStillTargeted(steinman);
  } else {
    if (GetApp()->game->level->state != 5 &&
        Player_IsFacingTarget((PlayerView3 *)steinman->target, (Target2 *)steinman) != 0) {
      steinman->target->last_killed = steinman;
      Level_ChangeState(GetApp()->game->level, 5, 10);
    }
    if (steinman->is_glowing != 0) {
      Vec3_Copy((Vec3 *)&steinman->angle_to_target->position, (Vec3 *)&steinman->patrol_step->position);
      y_address = &steinman->angle_to_target->position_y;
      *y_address += 0x28000;
      glow = steinman->angle_to_target;
      scale_y = (int)steinman->patrol_step->scale_y;
      scale_z = (int)steinman->patrol_step->scale_z;
      glow->scale_x = (int)steinman->patrol_step->scale_x;
      glow->scale_y = scale_y;
      glow->scale_z = scale_z;
      VCALL(steinman->angle_to_target, MODEL_SET_ROTATION)(steinman->angle_to_target, steinman->patrol_step->yaw,
                                                           steinman->patrol_step->pitch, steinman->patrol_step->roll);
      VCALL(steinman->angle_to_target, MODEL_UPDATE)(steinman->angle_to_target, 0, 1);
    }
  }
  third_object = steinman;
  VCALL(third_object, ENTITY_GET_POSITION)(&position, third_object);
  if (1 == Vec3_Equals(&old_position, &position)) {
    steinman->is_moving = 0;
  } else {
    if (steinman->is_defeated == 0) {
      new_previous = &old_position;
    } else {
      fourth_object = steinman;
      VCALL(fourth_object, ENTITY_GET_POSITION)(&current_position, fourth_object);
      new_previous = &current_position;
    }
    Steinman_SetPreviousPosition(steinman, new_previous);
    steinman->is_moving = 1;
  }
  fifth_object = steinman;
  VCALL(fifth_object, ENTITY_GET_POSITION)(&position, fifth_object);
  distance = Steinman_DistanceFromTarget(steinman, &position);
  distance_high = distance >> 31;
  AT(int, steinman, 508) = distance;
  AT(int, steinman, 512) = distance_high;
  Steinman_IsAlerted(steinman, distance_high, &steinman->distance_to_player);
  steinman->is_active = 1;
  if (steinman->state_machine->current_state->unknown_b8 == 11) {
    spot = steinman->position;
    x = spot->x;
    if (x == 0) {
      y = spot->y;
      if (y == 0) {
        z = spot->z;
        if (z == 0) {
          steinman->is_active = 0;
        }
      }
    }
  }
  sixth_object = steinman;
  VCALL(sixth_object, ENTITY_UPDATE_FLOOR_HEIGHT)(sixth_object);
  return 1;
}

void Steinman_UpdateAlerted(Steinman *steinman) {
  Vec3 facing;
  Vec3 direction;
  Vec3 player_position;
  Vec3 position;
  int zero;
  Steinman *object;

  AnimatedModel_GetForward(&facing, steinman->patrol_step);
  VCALL(steinman->target, ENTITY_GET_POSITION)(&player_position, steinman->target);
  object = steinman;
  VCALL(object, ENTITY_GET_POSITION)(&position, object);
  Vec3_Subtract(&direction, &player_position, &position);
  zero = 0;
  Vec3_Normalize(&direction);
  if ((int)Vec3_Dot(&facing, &direction) < 0) {
    steinman->is_alerted = zero;
  } else {
    Steinman_CheckPlayerVisible(steinman);
  }
}

int Steinman_UpdateAnimation(Steinman *steinman) {
  if (steinman->unknown_1b4 <= 1) {
    if (AnimatedModel_GetAnimationSlot(steinman->patrol_step) != 0) {
      AnimatedModel_PlayAnimationSlot(steinman->patrol_step, 0, 1);
    }
  } else {
    AnimatedModel_MoveForward(steinman->patrol_step, 0x30000);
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

  VCALL(steinman->target, ENTITY_GET_POSITION)(&player_position, steinman->target);
  object = steinman;
  VCALL(object, ENTITY_GET_POSITION)(&position, object);
  Vec3_Subtract(&direction, &player_position, &position);
  Vec3_Normalize(&direction);
  AnimatedModel_FaceDirection(steinman->patrol_step, &direction);
  if (*(unsigned short *)&steinman->path_length != 0) {
    cooldown = steinman->path_length;
    steinman->path_length = cooldown - 1;
  }
  timer = *(unsigned short *)&steinman->dodge_timer - 1;
  steinman->dodge_timer = timer;
  if ((short)timer < 1) {
    Steinman_SetState(steinman, 8);
    return 1;
  }
  if (steinman->dodge_direction == 0) {
    AnimatedModel_MoveRight(steinman->patrol_step, 0x30000);
  } else if (steinman->dodge_direction == 1) {
    AnimatedModel_MoveLeft(steinman->patrol_step, 0x30000);
  } else {
    model = steinman->patrol_step;
    if (steinman->dodge_direction == 2) {
      AnimatedModel_MoveForward(model, 0x30000);
    } else {
      AnimatedModel_MoveBackward(model, 0x30000);
    }
  }
  if (*(unsigned short *)&steinman->path_length == 0) {
    steinman->distance_squared_high = 1;
    shots = RandomFixedInRange(0x20000, 0x40000) >> 16;
    steinman->burst_size = shots;
    steinman->path_length = shots + 20;
  }
  if (steinman->distance_squared_high < steinman->burst_size) {
    Steinman_FireGun((Enemy *)steinman, steinman->distance_squared_high - 1);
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

void Steinman_UpdateFloorHeight(Steinman *steinman) {
  steinman->floor_height = (int)steinman->patrol_step->position_y - 0x30000;
}

int Steinman_UpdateKeepDistance(Steinman *steinman) {
  Vec3 player_position;
  int difference[3];
  Vec3 *direction;
  unsigned short timer;

  direction = &steinman->direction;
  if (steinman->distance_to_player < *(const long long *)&steinman_too_close_distance) {
    VCALL(steinman->target, ENTITY_GET_POSITION)(&player_position, steinman->target);
    Vec3_Subtract((Vec3 *)difference, &player_position, (Vec3 *)&steinman->patrol_step->position);
    Vec3_Copy(direction, (Vec3 *)difference);
    Vec3_Normalize(direction);
    AnimatedModel_FaceDirection(steinman->patrol_step, direction);
    AnimatedModel_MoveBackward(steinman->patrol_step, 0x30000);
  } else if (*(const long long *)&steinman_far_distance >= steinman->distance_to_player) {
    steinman->move_timer = 0;
  } else {
    VCALL(steinman->target, ENTITY_GET_POSITION)(&player_position, steinman->target);
    Vec3_Subtract((Vec3 *)difference, &player_position, (Vec3 *)&steinman->patrol_step->position);
    Vec3_Copy(direction, (Vec3 *)difference);
    Vec3_Normalize(direction);
    AnimatedModel_FaceDirection(steinman->patrol_step, direction);
    AnimatedModel_MoveForward(steinman->patrol_step, 0x30000);
  }
  if (*(unsigned short *)&steinman->move_timer != 0) {
    timer = steinman->move_timer;
    steinman->move_timer = timer - 1;
  } else {
    Steinman_SetState(steinman, 8);
  }
  return 1;
}

int Steinman_UpdateReturnToStart(Steinman *steinman) {
  int should_return;

  if (AnimatedModel_IsAnimationFinished(steinman->patrol_step, 1, 0) != 0) {
    should_return = steinman->should_return;
    if (should_return == 1) {
      AnimatedModel_PlayAnimationSlot(steinman->patrol_step, 1, 0);
      VCALL(steinman->patrol_step, MODEL_UPDATE)(steinman->patrol_step, 0, 1);
      Entity_SetPosition((EntityPosition *)steinman, steinman->spawn_point);
      VCALL(steinman->patrol_step, MODEL_UPDATE)(steinman->patrol_step, 0, 1);
      Steinman_SetState(steinman, 1);
      Steinman_SetPreviousPosition(steinman, steinman->spawn_point);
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
    Steinman_SetState(steinman, 2);
  } else {
    if (*(unsigned short *)&steinman->path_length == 0) {
      steinman->distance_squared_high = 1;
      shots = RandomFixedInRange(0x20000, 0x40000) >> 16;
      steinman->burst_size = shots;
      steinman->path_length = shots + 15;
    }
    if (steinman->distance_squared_high < steinman->burst_size) {
      Steinman_FireGun((Enemy *)steinman, steinman->distance_squared_high - 1);
      steinman->distance_squared_high = *(unsigned short *)&steinman->distance_squared_high + 1;
    }
  }
  return 0;
}

Quad *Steinman_Destroy(Steinman *steinman, int free_memory) {
  unsigned int index;
  Slot25 *slot;
  DoomedState *state;
  Quad *result;
  DoomedState *doomed_state;

  steinman->methods = (int)Steinman_methods;
  if (steinman->patrol_step != NULL) {
    VCALL(steinman->patrol_step, MODEL_DESTROY)(steinman->patrol_step, 1);
    steinman->patrol_step = NULL;
  }
  if (steinman->angle_to_target != NULL) {
    VCALL(steinman->angle_to_target, MODEL_DESTROY)(steinman->angle_to_target, 1);
    steinman->angle_to_target = NULL;
  }
  if (steinman->state_machine != NULL) {
    VCALL(steinman->state_machine, ENTITY_DESTROY)(steinman->state_machine, 1);
    steinman->state_machine = NULL;
  }
  index = 0;
  do {
    slot = (Slot25 *)((int)steinman + index * 4);
    state = slot->doomed_state;
    if (state != NULL) {
      doomed_state = state;
      VCALL(doomed_state, OBJECT_DESTROY)(doomed_state, 1);
      slot->doomed_state = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 13);
  steinman->path_index = 0;
  steinman->spawn_list_methods = (int)Vec3List_methods;
  if (steinman->spawn_point != NULL) {
    FREE(steinman->spawn_point);
    steinman->spawn_point = NULL;
  }
  result = EntityBase_Destroy((EntityBase *)steinman, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)steinman);
  }
  return result;
}
