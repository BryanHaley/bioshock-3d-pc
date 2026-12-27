// The flying security bots.

#include "bioshock.h"

SecurityBot *SecurityBot_Create(SecurityBot *bot, char *name) {
  Vec3 vector;
  Vec3 *shadow_offset;
  Vec3 *follow_offset;
  Vec3 *extra_offset;

  if (bot == NULL) {
    bot = (SecurityBot *)operator_new(1052);
    if (bot == NULL) {
      bot = NULL;
    } else {
      goto initialize;
    }
  } else {
  initialize:;
    Machine_Create((Machine *)bot, name);
    bot->methods = (int)SecurityBot_methods;
    shadow_offset = &bot->shadow_offset;
    follow_offset = &bot->follow_offset;
    extra_offset = &bot->extra_offset;
    SecurityBot_LoadModel(bot);
    SecurityBot_CreateStateMachine(bot);
    bot->camera = NULL;
    bot->radius = 0x40000;
    bot->is_awake = 0;
    bot->is_moving = 1;
    bot->is_dead = 0;
    AnimatedModel_SetYaw2(bot->model, (CameraNode *)0xb40000);
    bot->owner_camera = 0;
    bot->is_active_already = 0;
    bot->unknown_14a = 2;
    bot->is_waiting = 0;
    bot->unknown_370 = 0;
    bot->unknown_148 = 0;
    vector.x = 5;
    vector.y = 12;
    vector.z = 15;
    Vec3_Copy(follow_offset, &vector);
    bot->is_shot_down = 0;
    vector.x = 0;
    vector.y = 0;
    vector.z = 0;
    Vec3_Copy(extra_offset, &vector);
    bot->unknown_320 = 0;
    vector.x = 0;
    vector.y = 0;
    vector.z = 0;
    Vec3_Copy(shadow_offset, &vector);
    bot->shadow = NULL;
    bot->player = bot->player_view;
    bot->unknown_418 = 0;
    bot->unknown_390 = 255;
    bot->hack_status = 0;
    bot->alarm_countdown = 60;
  }
  return bot;
}

SecurityBot *SecurityBot_CreateStateMachine(SecurityBot *bot) {
  SecurityBotState **state_table;
  SecurityBotStateMachine *machine;
  SecurityBotState *state;
  unsigned int index;
  int idle_state;
  SecurityBotState *chase_state;
  ChaseHandlers *chase_handlers;
  SecurityBotState *search_state;
  SearchHandlers *search_handlers;
  SecurityBotState *attack_state;
  SecurityBotState *return_state;
  ReturnHandlers *return_handlers;
  SecurityBotState *hit_state;
  HitHandlers *hit_handlers;
  SecurityBotState *hack_state;
  int follow_state;
  LastState *last_state;

  state_table = &bot->security_bot_state;
  machine = (SecurityBotStateMachine *)operator_new(20);
  if (machine != NULL) {
    machine->unknown_0 = (int)SecurityBotStateMachine_methods;
    machine->bot = bot;
    machine->current_state = NULL;
    machine->states = (int)state_table;
    machine->previous_state = NULL;
  }
  bot->state_machine = machine;
  index = 0;
  do {
    state = (SecurityBotState *)operator_new(188);
    if (state != NULL) {
      state->methods = (int)SecurityBotState_methods;
      state->state_id = (signed char)index;
      state->bot = bot;
      state->transition_count = 0;
    }
    *(int *)((int)bot + index * 4 + 832) = (int)state;
    index = (index + 1) & 255;
  } while (index < 10);
  idle_state = (int)bot->security_bot_state;
  AT(int, idle_state, 8) = (int)SecurityBot_EnterFollow;
  AT(int, idle_state, 12) = (int)SecurityBot_UpdateNothing;
  AT(int, idle_state, 16) = (int)Machine_LeaveState;
  chase_state = bot->security_bot_state_3;
  chase_state->enter = SecurityBot_EnterChaseState;
  chase_handlers = (ChaseHandlers *)&chase_state->update;
  chase_handlers->unknown_0 = (int)SecurityBot_Attack;
  chase_handlers->unknown_4 = (int)Machine_LeaveState;
  search_state = bot->security_bot_state_4;
  search_state->enter = SecurityBot_EnterReturning;
  search_handlers = (SearchHandlers *)&search_state->update;
  search_handlers->unknown_0 = (int)SecurityBot_UpdateHoldPosition;
  search_handlers->unknown_4 = (int)Machine_LeaveState;
  attack_state = bot->security_bot_state_7;
  attack_state->enter = SecurityBot_EnterDisabled;
  attack_state->update = SecurityBot_UpdateDyingState;
  attack_state->exit = (int)CreateSecurityBotWreck;
  return_state = bot->security_bot_state_5;
  return_state->enter = SecurityBot_Drain;
  return_handlers = (ReturnHandlers *)&return_state->update;
  return_handlers->unknown_0 = (int)SecurityBot_UpdateHitState;
  return_handlers->unknown_4 = (int)Machine_LeaveState;
  hit_state = bot->security_bot_state_2;
  hit_state->enter = SecurityBot_EnterSpawnState;
  hit_handlers = (HitHandlers *)&hit_state->update;
  hit_handlers->unknown_0 = (int)SecurityBot_UpdateSpawnState;
  hit_handlers->unknown_4 = (int)Machine_LeaveState;
  hack_state = bot->security_bot_state_6;
  hack_state->enter = SecurityBot_EnterShocked;
  hack_state->update = Enemy_RunUntilAnimationEnds;
  hack_state->exit = (int)Enemy_StartIdle;
  follow_state = (int)bot->security_bot_state_8;
  AT(int, follow_state, 8) = (int)SecurityBot_EnterFollow;
  AT(int, follow_state, 12) = (int)SecurityBot_UpdateNothing;
  AT(int, follow_state, 16) = (int)SecurityBot_FinishLevel;
  last_state = bot->last_state;
  last_state->unknown_8 = (int)Entity_RaiseSlightly;
  last_state->unknown_c = (int)SecurityBot_UpdateLeaveState;
  last_state->unknown_10 = (int)SecurityBot_LeaveLastState;
  SecurityBotState_AddTransition(bot->security_bot_state_2, (int)Entity_CountDownStateTimer, bot->security_bot_state_3);
  SecurityBotState_AddTransition(bot->security_bot_state_3, (int)SecurityBot_HasEnemyTarget, bot->security_bot_state);
  SecurityBotState_AddTransition(bot->security_bot_state_4, (int)SecurityBot_IsHackFinished, bot->security_bot_state_3);
  SecurityBotState_AddTransition(bot->security_bot_state_5, (int)Entity_CountDownStateTimer, bot->security_bot_state_3);
  SecurityBotState_AddTransition(bot->security_bot_state, (int)Entity_CountDownStateTimer, bot->security_bot_state);
  SecurityBotState_AddTransition(bot->security_bot_state, (int)SecurityBot_FindTarget, bot->security_bot_state_3);
  SecurityBotState_AddTransition(bot->security_bot_state_7, (int)SecurityBot_IsCameraAlarmed,
                                 bot->security_bot_state_2);
  SecurityBotState_AddTransition(bot->security_bot_state_6, (int)Entity_IsHackFinished, bot->security_bot_state_3);
  SecurityBotState_AddTransition(bot->security_bot_state_8, (int)SecurityBot_IsHacked, bot->security_bot_state_3);
  return SecurityBotStateMachine_SetState(bot->state_machine, 0);
}

int SecurityBot_Activate(SecurityBot *bot, int camera, int follow_flag, Entity *context) {
  Vec3 offset;
  char *trigger_name;
  Entity *trigger;

  offset.x = 0xa0000;
  offset.y = 0x50000;
  offset.z = 0;
  SecurityBot_FollowTarget(bot, &offset, 1, context);
  bot->is_active = 1;
  bot->is_solid = 1;
  bot->is_awake = 1;
  bot->is_dead = 0;
  bot->health = 100;
  bot->unknown_418 = 0;
  bot->unknown_390 = 18;
  if (bot->camera != NULL) {
    if (bot->camera->unknown_3a0 == 0) {
      bot->camera->unknown_3a0 = 180;
    }
    if (bot->camera->unknown_149 == 2) {
      bot->unknown_418 = 1;
    }
  }
  bot->unknown_388 = 1;
  bot->unknown_38c = 1;
  if (bot->owner_camera == 0) {
    bot->is_waiting = 0;
  } else {
    VCALL(bot->model, MODEL_SET_ROTATION)(bot->model, 0, 0, 0);
    AnimatedModel_ResumeAnimation(bot->model, 1, 0);
    bot->is_active_already = 1;
    trigger_name = bot->trigger_name;
    if (trigger_name != NULL) {
      trigger = Game_FindEntityByName(GetApp()->game, trigger_name);
      SendEntityEvent(GetApp()->game->dispatcher, (Entity *)bot, trigger, 0, 38, NULL);
    }
  }
  return 0;
}

int SecurityBot_ActivateOnce(SecurityBot *bot) {
  int is_activated;

  if (bot->spawn_kind != 3) {
    return 0;
  }
  is_activated = bot->is_active_2;
  if (is_activated != 0) {
    return 0;
  }
  SecurityBotStateMachine_SetState(bot->state_machine, 1);
  bot->is_active_2 = 1;
  return 1;
}

// Flies to the player's height, faces the target and fires in bursts.
int SecurityBot_Attack(DeviceObject *bot) {
  Vec3 target_position;
  Vec3 own_position;
  Vec3 player_position;
  int direction[3];
  unsigned char player_state;
  int player_y;
  int own_y;
  int wanted_y;
  int y;
  int is_alive;
  int height_gap;
  int shot_count;
  DeviceObject *bot_object;
  DeviceObject *bot_object2;
  DeviceObject *bot_object3;

  bot->unknown_384 = 0;
  player_state = bot->unknown_33c->unknown_c->unknown_b8;
  SecurityBot_ChooseTarget((BotObject *)bot);
  if (bot->at_height == 0) {
    bot_object = bot;
    VCALL(bot_object, ENTITY_GET_POSITION)(&target_position, bot_object);
    VCALL(bot->player, ENTITY_GET_POSITION)(&own_position, bot->player);
    player_y = own_position.y;
    own_y = target_position.y;
    if (player_state != 8) {
      wanted_y = player_y + 0xc0800;
    } else {
      wanted_y = player_y + 0xd0000;
    }
    if (own_y < wanted_y) {
      y = target_position.y + 0x10000;
      for (;;) {
        target_position.y = y;
        if (y <= wanted_y) {
          break;
        }
        y = target_position.y - 16384;
      }
      if (target_position.y != (int)bot->animated_model->position_y) {
        Entity_SetPosition((EntityPosition *)bot, &target_position);
        return 1;
      }
      bot->at_height = 1;
      if (!1) {
        return 1;
      }
    } else {
      bot->at_height = 1;
    }
  }
  if (bot->target != NULL) {
    is_alive = bot->target->is_active_2;
    if (is_alive != 0) {
      VCALL(bot->target, ENTITY_GET_POSITION)(&target_position, bot->target);
      bot_object2 = bot;
      VCALL(bot_object2, ENTITY_GET_POSITION)(&own_position, bot_object2);
      VCALL(bot->player, ENTITY_GET_POSITION)(&player_position, bot->player);
      height_gap = own_position.y - player_position.y;
      if (bot->unknown_149 == 2) {
        if (height_gap < 0xa0000) {
          VCALL(bot->player, ENTITY_GET_POSITION)(&player_position, bot->player);
          own_position.y = player_position.y + 0xd0000;
          Entity_SetPosition((EntityPosition *)bot, &own_position);
          target_position.y += 0x50000;
        }
      } else if (height_gap < 0xa0000) {
        target_position.y += 0x50000;
      }
      bot_object3 = bot;
      VCALL(bot_object3, ENTITY_GET_POSITION)(&player_position, bot_object3);
      Vec3_Subtract((Vec3 *)direction, &target_position, &player_position);
      Vec3_Copy(&bot->offset_3, (Vec3 *)direction);
      AnimatedModel_FaceDirection(bot->animated_model, &bot->offset_3);
      if (bot->burst_delay != 0) {
        *(short *)&bot->burst_delay = bot->burst_delay - 1;
      }
      if (bot->burst_delay == 0) {
        bot->shot_index = 1;
        shot_count = RandomFixedInRange(0x20000, 0x40000) >> 16;
        bot->burst_length = shot_count;
        *(short *)&bot->burst_delay = shot_count + 7;
      }
      if (bot->shot_index < bot->burst_length) {
        SecurityDevice_FireAtTarget(bot, bot->shot_index - 1);
        bot->shot_index = *(unsigned short *)&bot->shot_index + 1;
      }
    }
  }
  SecurityBot_Hover(bot);
  return 0;
}

int SecurityBot_CheckUseKey(SecurityBot *bot) {
  App *app;
  int is_pressed;
  int waiting;

  is_pressed = 0;
  if (bot->is_in_reach != 0) {
    app = GetApp();
    is_pressed = VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_0);
  }
  if (bot->hack_status == 2) {
    if (is_pressed != 0) {
      waiting = 1 - bot->is_waiting;
      if (1 < *(unsigned int *)&bot->is_waiting) {
        waiting = 0;
      }
      bot->is_waiting = waiting;
      Game_QueueKeyRelease(GetApp()->game, KEY_0);
    }
  } else if (is_pressed != 0) {
    Game_QueueKeyRelease(GetApp()->game, KEY_0);
  }
  bot->is_use_pressed = is_pressed;
  return bot->is_waiting;
}

// A friendly bot picks someone to attack, or comes back to the player.
void SecurityBot_ChooseTarget(BotObject *bot) {
  int owner_position[3];
  int own_position[3];
  Vec3 camera_position;
  Vec3 temp_position;
  int eye_position[3];
  Vec3 target_position;
  int position[3];
  int is_dead;
  Target6 *camera_target;
  Target6 *owner_target;
  int distance;
  Vec3 *destination;
  BotObject *bot_object;
  BotObject *bot_object2;

  if (bot->target != NULL) {
    is_dead = bot->target->unknown_78;
    if (is_dead != 0) {
      bot->target = NULL;
      goto done;
    }
  }
  VCALL(bot->owner, ENTITY_GET_POSITION)(owner_position, bot->owner);
  bot_object = bot;
  VCALL(bot_object, ENTITY_GET_POSITION)(own_position, bot_object);
  camera_position.x = 0;
  camera_position.y = 0;
  camera_position.z = 0;
  if (bot->camera != NULL) {
    VCALL(bot->camera, CAMERA_SET_YAW)(&temp_position, bot->camera);
    Vec3_Copy(&camera_position, &temp_position);
  }
  if (bot->unknown_149 != 2) {
    return;
  }
  GetApp()->game->level->show_countdown = 0;
  if (bot->unknown_418 != 0) {
    if (bot->camera != NULL) {
      camera_target = bot->camera->target;
      if (camera_target != NULL) {
        bot->target = camera_target;
      }
    }
  } else {
    owner_target = (Target6 *)bot->owner->attacker;
    if (owner_target != NULL) {
      if (owner_target->unknown_6 == bot->unknown_6) {
        SecurityBot_LoseTarget((Bot4 *)bot, owner_target->unknown_6, bot->unknown_6);
      } else {
        bot->target = owner_target;
        if (owner_target->unknown_4 >= 22 || owner_target->unknown_78 != 0) {
          bot->target = NULL;
          VCALL(bot->owner, ENTITY_GET_POSITION)(&temp_position, bot->owner);
        fly_to_owner:;
          destination = &temp_position;
          SecurityBot_FlyToward((Bot *)bot, destination);
        } else {
          bot_object2 = bot;
          VCALL(bot_object2, ENTITY_GET_POSITION)(&temp_position, bot_object2);
          VCALL(bot->target, ENTITY_GET_POSITION)(eye_position, bot->target);
          VCALL(bot->target, ENTITY_GET_POSITION)(&target_position, bot->target);
          if (CollisionMap_HasLineOfSight((CollisionMap *)GetApp()->game->level->collision->tree, &temp_position,
                                          (Target3 *)bot->target) == 0) {
            bot->target = NULL;
            VCALL(bot->owner, ENTITY_GET_POSITION)(position, bot->owner);
            Vec3_Copy(&target_position, (Vec3 *)position);
            destination = &target_position;
            SecurityBot_FlyToward((Bot *)bot, destination);
          } else {
            VCALL(bot->target, ENTITY_GET_POSITION)(position, bot->target);
            Vec3_Copy(&target_position, (Vec3 *)position);
            if (SecurityBot_FlyToward((Bot *)bot, &target_position) != 0) {
              return;
            }
            distance = (int)CollisionMap_GetDistance((CollisionMap *)GetApp()->game->level->collision->tree,
                                                     &temp_position, &target_position);
            if (distance <= 0x320000) {
              return;
            }
            if (distance < 0xfa0000) {
              AnimatedModel_MoveForward(bot->animated_model, 0x28000);
            }
          }
        }
      }
    } else {
      if (bot->target == NULL) {
        VCALL(bot->owner, ENTITY_GET_POSITION)(&temp_position, bot->owner);
        goto fly_to_owner;
      }
      if ((int)bot->target != (int)bot->owner) {
        return;
      }
      bot->target = NULL;
    }
  }
done:;
}

int SecurityBot_Drain(SecurityBot *bot) {
  if (bot->health > 0) {
    bot->health -= *(unsigned short *)&bot->pending_damage;
    AnimatedModel_PauseAnimation(bot->model, 1, 0);
  }
  if (bot->health <= 0) {
    bot->health = 0;
  }
  bot->unknown_154 = 1;
  return 0;
}

int SecurityBot_EnterChaseState(SecurityBot *bot, int unused_a, int follow_flag, Entity *context) {
  unsigned char status;
  int is_active_already;
  int animation_loop;
  App *app;

  bot->is_stunned = 0;
  status = *(signed char *)&bot->hack_status;
  if (bot->owner_camera != 0) {
    if (status == 0 || status == 3) {
      animation_loop = 0;
      if (status == 3) {
        SecurityBotStateMachine_SetState(bot->state_machine, 8);
        return 1;
      }
    } else {
      if (status == 2) {
        is_active_already = bot->is_active_already;
        if (is_active_already == 0) {
          SecurityBot_Activate(bot, bot->owner_camera, follow_flag, context);
        }
      }
      animation_loop = 1;
    }
  } else {
    animation_loop = 1;
    bot->is_waiting = 0;
    SecurityBot_ChooseTarget((BotObject *)bot);
  }
  AnimatedModel_PlayAnimationSlot(bot->model, 0, animation_loop);
  bot->unknown_154 = 25;
  bot->unknown_188 = 0;
  ((void (*)())SecurityBot_FollowTarget)(bot, &bot->follow_offset, 1);
  app = GetApp();
  VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 35);
  return 0;
}

int SecurityBot_EnterDisabled(SecurityBot *bot) {
  Vec3 position;

  AnimatedModel_PlayAnimationSlot(bot->model, 1, 0);
  bot->is_shot_down = 1;
  bot->is_dying = 1;
  position.x = AnimatedModel_GetBone(bot->model, 0)->world_x;
  position.y = AnimatedModel_GetBone(bot->model, 0)->world_y;
  position.z = AnimatedModel_GetBone(bot->model, 0)->world_z;
  Effects_Add(GetApp()->game->level->effects, 29, &position, 30, NULL);
  bot->unknown_154 = 100;
  return 0;
}

int SecurityBot_EnterReturning(SecurityBot *bot) {
  App *app;

  bot->is_waiting = 1;
  AnimatedModel_PlayAnimationSlot(bot->model, 1, 0);
  bot->unknown_370 = 0;
  if (bot->hack_status != 2) {
    bot->camera->unknown_3a0 = 0;
  } else {
    app = GetApp();
    VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 36);
  }
  return 0;
}

int SecurityBot_EnterShocked(Bot3 *bot) {
  Vec3 position;
  Bot3 *bot_object;

  bot_object = bot;
  VCALL(bot_object, ENTITY_GET_POSITION)(&position, bot_object);
  position.y -= 0x10000;
  Effects_Add(GetApp()->game->level->effects, 26, &position, 1, (OwnerObject *)bot);
  AnimatedModel_PauseAnimation(bot->animated_model, 1, 0);
  bot->unknown_154 = GetApp()->game->level->values->unknown_8e;
  AnimatedModel_PlayAnimationSlot(bot->animated_model, 1, 0);
  bot->unknown_370 = 0;
  bot->unknown_384 = 1;
  return 0;
}

int SecurityBot_EnterSpawnState(SecurityBot *bot, int status, int follow_flag, Entity *context) {
  int is_camera_active;
  Camera13 *camera;
  Flags *flags;

  bot->is_stunned = 0;
  bot->is_dying = 0;
  if (bot->spawn_kind == 2) {
    if (bot->camera != NULL) {
      is_camera_active = AT(int, bot->camera, 116);
      if (is_camera_active != 0) {
        goto activate;
      }
    }
    camera = (Camera13 *)Game_FindEntityByName(GetApp()->game, bot->stored_name);
    bot->camera = (Camera4 *)camera;
    status = camera->status;
    if (status != 2) {
      bot->hack_status = 0;
    } else {
      bot->hack_status = 2;
      status = 2;
    }
    bot->target = (int *)camera->unknown_2d8;
    bot->is_active_2 = 1;
  activate:;
    ((void (*)())SecurityBot_Activate)(bot, status);
    bot->unknown_154 = 5;
  } else if (bot->spawn_kind == 1) {
    bot->hack_status = 0;
    flags = (Flags *)&bot->is_active_2;
    flags->unknown_0 = 1;
    flags->unknown_25c = 0;
  } else if (bot->spawn_kind == 3) {
    bot->hack_status = 0;
    bot->target = (int *)bot->player;
    bot->is_active_2 = 1;
    SecurityBot_Activate(bot, status, follow_flag, context);
  }
  return 0;
}

int SecurityBot_FaceEntity(SecurityBot *bot, Entity *target, int follow_flag, Entity *context) {
  Vec3 own_position;
  Vec3 target_position;
  Vec3 difference;
  Vec3 target_forward;
  int zero;
  int distance;
  int is_far;
  Vec3 *forward;
  Vec3 *heading;
  AnimatedModel *model;
  int speed;
  Entity *self_target;
  SecurityBot *self_bot;

  self_target = target;
  VCALL(self_target, ENTITY_GET_POSITION)(&difference, self_target);
  Vec3_Copy(&target_position, &difference);
  zero = 0;
  target_position.y += 0x50000;
  self_bot = bot;
  VCALL(self_bot, ENTITY_GET_POSITION)(&difference, self_bot);
  Vec3_Copy(&own_position, &difference);
  Vec3_Subtract(&difference, &target_position, &own_position);
  Vec3_Copy(&bot->offset_2, &difference);
  distance = MeasureFlatDistance((Viewer *)bot, &own_position, &target_position);
  is_far = distance;
  if (distance > 60) {
    is_far = 1;
  }
  bot->zero = zero;
  if (distance > 60) {
    bot->zero = is_far;
  } else {
    forward = target->facing;
    target_forward.x = forward->x;
    target_forward.y = forward->y;
    target_forward.z = forward->z;
    heading = &bot->model->forward;
    difference.x = heading->x;
    difference.y = heading->y;
    difference.z = heading->z;
    if (Vec3_Equals(&target_forward, &difference) != 0) {
      model = bot->model;
      if ((unsigned int)(distance - 1) < 19) {
        speed = 64000;
        AnimatedModel_MoveForward(model, speed);
      } else {
        AnimatedModel_FaceDirection(model, &bot->offset_2);
      }
    } else {
      if ((unsigned int)(distance - 21) >= 39) {
        return 0;
      }
      model = bot->model;
      speed = 32000;
      AnimatedModel_MoveForward(model, speed);
    }
  }
  return 0;
}

int SecurityBot_FinishLevel(SecurityBot *bot) {
  if (bot->owner_camera != 0 && bot->hack_status == 2) {
    GetApp()->game->level->unknown_74 = 1;
  }
  return 0;
}

int SecurityBot_FlyToward(Bot *bot, Vec3 *target) {
  Vec3 destination;
  Vec3 player_position;
  Vec3 own_position;
  Vec3 next_position;
  Vec3 direction;
  int temp[3];
  int direction_z;
  int distance;
  int low_y;
  int high_y;
  Bot *bot_object;

  destination.x = target->x;
  destination.y = target->y;
  destination.z = target->z;
  VCALL(bot->unknown_36c, 28)(&player_position, bot->unknown_36c);
  bot_object = bot;
  VCALL(bot_object, ENTITY_GET_POSITION)(&own_position, bot_object);
  next_position.x = own_position.x;
  next_position.y = own_position.y;
  next_position.z = own_position.z;
  Vec3_Subtract((Vec3 *)temp, &destination, &own_position);
  Vec3_Copy(&direction, (Vec3 *)temp);
  direction_z = direction.z;
  next_position.x += ((direction.x >> 6) * 2048 >> 10) * 64;
  next_position.z += ((direction_z >> 6) * 2048 >> 10) * 64;
  distance = MeasureFlatDistance((Viewer *)bot, &own_position, &destination);
  if (distance <= 10) {
    return 0;
  }
  if (distance < 130) {
    CollisionWorld_TraceMovement(GetApp()->game->level->collision, &own_position, &next_position, (Entity *)bot, NULL);
    AnimatedModel_FaceDirection(bot->animated_model, &direction);
    AnimatedModel_MoveForward(bot->animated_model, 0x20000);
    if (AbsInt(own_position.y - player_position.y) < 0x80000) {
      low_y = own_position.y;
      own_position.y = low_y + 0xb0000;
      Entity_SetPosition((EntityPosition *)bot, &own_position);
    }
    if (AbsInt(own_position.y - player_position.y) > 0x140000) {
      high_y = own_position.y;
      own_position.y = high_y - 0xb0000;
      Entity_SetPosition((EntityPosition *)bot, &own_position);
    }
  } else {
    if (bot->unknown_394 == 0 || distance < 275 ||
        (int)CollisionMap_GetDistance((CollisionMap *)GetApp()->game->level->collision->tree, &own_position,
                                      &player_position) >>
            16 >= 150 ||
        CollisionWorld_TraceMovement(GetApp()->game->level->collision, &own_position, &next_position, (Entity *)bot,
                                     NULL) == NULL) {
      return 0;
    }
    AnimatedModel_FaceDirection(bot->animated_model, &direction);
    AnimatedModel_MoveForward(bot->animated_model, 0x20000);
  }
  return 1;
}

int SecurityBot_FollowTarget(SecurityBot *bot, Vec3 *offset, int follow_flag, Entity *context) {
  Vec3 destination;
  Vec3 own_position;
  Vec3 player_position;
  Vec3 new_position;
  int offset_x;
  int offset_y;
  int offset_z;
  Entity *target;
  int has_no_target;
  int distance;
  SecurityBot *self_bot;

  offset_x = offset->x;
  offset_y = offset->y;
  offset_z = offset->z;
  target = (Entity *)bot->target;
  if (target != NULL) {
    context = target->is_dead;
    has_no_target = 0;
    if (context == NULL) {
      goto check_target;
    }
  }
  has_no_target = 1;
check_target:;
  if (has_no_target != 0) {
    if (bot->hack_status != 2) {
      return 0;
    }
    self_bot = bot;
    VCALL(self_bot, ENTITY_GET_POSITION)(&own_position, self_bot);
    VCALL(bot->player, ENTITY_GET_POSITION)(&player_position, bot->player);
    Vec3_Copy(&destination, &player_position);
    distance = (int)CollisionMap_GetDistance((CollisionMap *)GetApp()->game->level->collision->tree, &own_position,
                                             &destination);
    if (distance <= 0x640000) {
      if (distance > 0x140000) {
        player_position.x = destination.x;
        player_position.y = destination.y;
        player_position.z = destination.z;
        SecurityBot_TurnAndApproach(&new_position, bot, &player_position, (char *)distance);
      } else {
        destination.x += offset_x * 0x10000;
        destination.y += offset_y * 0x10000;
        destination.z += offset_z * 0x10000;
        Entity_SetPosition((EntityPosition *)bot, &destination);
      }
    } else if (bot->state_machine->current_state->state_id != 9) {
      SecurityBotStateMachine_SetState(bot->state_machine, 9);
    }
  } else if (follow_flag != 0) {
    VCALL(bot->target, ENTITY_GET_POSITION)(&own_position, bot->target);
    Vec3_Copy(&destination, &own_position);
    destination.x += offset_x * 0x10000;
    destination.y += offset_y * 0x10000;
    destination.z += offset_z * 0x10000;
    Entity_SetPosition((EntityPosition *)bot, &destination);
  } else {
    SecurityBot_FaceEntity(bot, target, follow_flag, context);
  }
  return 0;
}

// Reacts to messages sent to the bot: damage, being used, hacking and alerts.
char *SecurityBot_HandleMessage(SecurityBot *bot, EntityMessage *message) {
  Vec3 push_position;
  Vec3 own_position;
  unsigned char message_kind;
  int is_shot_down;
  AnimatedModel *model;
  SecurityBotStateMachine *machine;
  Status *status;
  int has_camera;
  short damage;
  unsigned char sender_type;
  int state_id;

  message_kind = message->kind;
  if (bot->is_awake == 0 && message_kind != 30) {
    return NULL;
  }
  if (message_kind != 18) {
    if (message_kind <= 18) {
      switch (message_kind) {
      case 17:
      take_damage:;
        if (bot->health <= 0) {
          status = (Status *)&bot->is_dead;
          status->unknown_0 = 1;
          status->unknown_290 = 0;
        } else {
          has_camera = bot->owner_camera;
          if (has_camera == 0) {
            bot->unknown_308 = 1;
          }
          if (message->data == NULL) {
            damage = 15;
          } else {
            damage = message->data->amount;
          }
          bot->pending_damage = damage;
          switch (message->sender->type) {
          case 4:
            if (message->sender->unknown_149 == bot->hack_status) {
              return NULL;
            }
          chase_attacker:;
            machine = bot->state_machine;
            state_id = 4;
            SecurityBotStateMachine_SetState(machine, state_id);
            break;
          case 0:
            if (bot->hack_status == 2 || has_camera != 0) {
              break;
            }
            if (bot->player->unknown_180 != 0) {
              bot->pending_damage = GetApp()->game->level->values->unknown_d4 + *(unsigned short *)&bot->pending_damage;
            }
            bot->player->security_bot = bot;
            goto chase_attacker;
          default:
            if (bot->hack_status == 2) {
              goto chase_attacker;
            }
            break;
          }
        }
        break;
      case 3:
        if (bot->is_waiting == 0) {
          is_shot_down = bot->is_shot_down;
          if (is_shot_down == 0) {
            goto done;
          }
        }
        bot->model->position_y = (char *)bot->floor_height;
        if (bot->shadow != NULL) {
          break;
        }
        Vec3_Copy(&bot->shadow_offset, (Vec3 *)&bot->model->position);
        model = bot->model;
        bot->camera_node = model->yaw;
        bot->camera_node_2 = model->pitch;
        bot->camera_node_3 = model->roll;
        break;
      case 2:
        if (message->sender->type != 4) {
          break;
        }
        own_position.x = bot->offset.x;
        own_position.y = bot->offset.y;
        own_position.z = bot->offset.z;
        Vec3_Copy(&push_position, &own_position);
        Entity_SetPosition((EntityPosition *)bot, &push_position);
        break;
      }
    } else if (message_kind == 30) {
      machine = bot->state_machine;
      state_id = 1;
      SecurityBotStateMachine_SetState(machine, state_id);
    } else {
      switch (message_kind) {
      case 54:
        goto take_damage;
      case 37:
        machine = bot->state_machine;
        if (machine->current_state->state_id == 3) {
          return NULL;
        }
        state_id = 3;
        SecurityBotStateMachine_SetState(machine, state_id);
        break;
      }
    }
  } else {
    if (bot->owner_camera == 0) {
      sender_type = *(signed char *)&message->sender->type;
      if (sender_type == 0) {
        bot->player->security_bot = bot;
      }
    }
    if (bot->hack_status == 2 || bot->owner_camera != 0) {
      return NULL;
    }
    bot->is_stunned = 1;
    machine = bot->state_machine;
    if (machine->current_state->state_id != 5) {
      state_id = 5;
      SecurityBotStateMachine_SetState(machine, state_id);
    }
  }
done:;
  return NULL;
}

void SecurityBot_Hover(DeviceObject *bot) {
  int direction;
  int ticks;
  signed char current_direction;
  unsigned short steps_up;
  unsigned short steps_down;

  direction = bot->hover_direction;
  if (direction == 0) {
    bot->hover_direction = 2;
  }
  ticks = bot->hover_ticks + 1;
  bot->hover_ticks = ticks;
  current_direction = bot->hover_direction;
  if (current_direction == 2 && ticks > 2) {
    bot->animated_model->position_y =
        (char *)((int)bot->animated_model->position_y + (bot->animated_model->up.y * 4 >> 10) * 64);
    steps_up = bot->hover_steps;
    bot->hover_steps = steps_up + 1;
    if ((short)(steps_up + 1) < 5) {
      return;
    }
    *(unsigned char *)&bot->hover_direction = 254;
  } else {
    if (current_direction != -2 || ticks <= 2) {
      return;
    }
    bot->animated_model->position_y =
        (char *)((int)bot->animated_model->position_y - (bot->animated_model->up.y * 4 >> 10) * 64);
    steps_down = bot->hover_steps;
    bot->hover_steps = steps_down + 1;
    if ((short)(steps_down + 1) < 5) {
      return;
    }
    bot->hover_direction = 2;
  }
  bot->hover_steps = 0;
  bot->hover_ticks = 0;
}

int SecurityBot_InitByName(SecurityBot *bot) {
  signed char kind;

  if (STRCMP(bot->stored_name, "First_Bot") == 0) {
    bot->is_awake = 1;
    bot->owner_camera = 1;
    bot->spawn_kind = 1;
    bot->is_active_2 = 1;
    bot->unknown_2e4 = 0;
  } else {
    bot->owner_camera = 0;
    if (STRCMP(bot->stored_name, "MiniGame_Bot") == 0) {
      kind = 3;
    } else {
      kind = 2;
    }
    *(signed char *)&bot->spawn_kind = kind;
  }
  return 1;
}

int SecurityBot_IsCameraAlarmed(Bot8 *bot) {
  int alarm_time;

  if (bot->unknown_3a4 == NULL) {
    return 0;
  }
  alarm_time = bot->unknown_3a4->unknown_39c;
  if (alarm_time <= 0) {
    return 0;
  }
  SendEntityEvent(GetApp()->game->dispatcher, (Entity *)bot, (Entity *)bot, 0, 30, NULL);
  return 1;
}

void SecurityBot_LoadAnimations(SecurityBot *bot) {
  int animations[3];
  int path_buffer[3];
  String *move_animation;
  unsigned int index;
  String *animation;
  String *used;

  move_animation = (String *)operator_new(4);
  if (move_animation != NULL) {
    move_animation->data = NULL;
    path_buffer[1] = (int)"securitybot_move.a3d";
    path_buffer[2] = 0;
    *path_buffer = (int)"securitybot_move.a3d";
    String_AssignLimited(move_animation, (ImageSource *)path_buffer, 0);
    if (path_buffer[2] != 0) {
      operator_delete_array(path_buffer[1]);
    }
  }
  *animations = (int)move_animation;
  animations[1] = (int)String_CreateWithLength(NULL, "securitybot_fall_inplace.a3d", NULL);
  index = 0;
  animations[2] = (int)String_CreateWithLength(NULL, "securitybot_non_in_place.a3d", NULL);
  do {
    animation = (String *)animations[index];
    if (animation == NULL) {
      animation = (String *)*animations;
    }
    AnimatedModel_AddAnimationName(bot->model, animation);
    used = (String *)animations[index];
    if (used != NULL) {
      String_Destroy(used, 1);
      animations[index] = 0;
    }
    index = (index + 1) & 255;
  } while (index < 3);
}

void SecurityBot_LoadModel(SecurityBot *bot) {
  Vec3 axis;
  AnimatedModel *model;
  BotTransform *bot_transform;
  SecurityBot *self_bot;

  bot->model = AnimatedModel_Create(NULL, GetApp()->game->engine);
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  AnimatedModel_SetRight(bot->model, &axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  AnimatedModel_SetForward(bot->model, &axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  AnimatedModel_SetUp(bot->model, &axis);
  AnimatedModel_Load(bot->model, "securitybot_idle.m3d");
  VCALL(bot->model, MODEL_SET_SCALE)(bot->model, 0, 0, 0);
  VCALL(bot->model, MODEL_SET_ROTATION)(bot->model, 0, 0, 0);
  self_bot = bot;
  VCALL(self_bot, ENTITY_IS_HACKED)(self_bot);
  AnimatedModel_PlayAnimationSlot(bot->model, 0, 1);
  VCALL(bot->model, MODEL_UPDATE)(bot->model, 0, 1);
  model = bot->model;
  bot->position = (int)&model->position;
  bot_transform = (BotTransform *)((int)bot + 108);
  bot_transform->unknown_0 = (int)&model->right;
  bot_transform->unknown_4 = (int)&model->forward;
}

void SecurityBot_LoseTarget(Bot4 *bot, int unused, int unused2) {
  bot->unknown_2d8 = 0;
  SendEntityEvent(GetApp()->game->dispatcher, (Entity *)bot, bot->unknown_36c, 0, 55, NULL);
}

int SecurityBot_Render(SecurityBot *security_bot) {
  App *app;
  App *app2;
  int has_action_text;
  int value;
  int value_2;

  if (security_bot->shadow != NULL) {
    app = GetApp();
    VCALL(app->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app->game->renderer, security_bot->shadow, 1);
  }
  if (security_bot->is_dead == 0) {
    app2 = GetApp();
    VCALL(app2->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app2->game->renderer, security_bot->model, 1);
  }
  if (security_bot->is_in_reach != 0) {
    has_action_text = security_bot->has_action_text;
    if (has_action_text != 0) {
      value = security_bot->unknown_250;
      value_2 = security_bot->unknown_254 - 20;
      HintText_Show(GetApp()->game->level->hints, security_bot->action_text, (short)value, (short)value_2, 1, 16, 0);
      if ((int)security_bot != -536) {
        HintText_Show(GetApp()->game->level->hints, security_bot->label_text, (short)value, (short)(value_2 - 20), 1,
                      13, 1);
      }
    }
  }
  return 0;
}

int SecurityBot_Reset(SecurityBot *bot) {
  bot->is_active = 0;
  bot->is_dead = 0;
  GetApp()->game->level->show_countdown = 0;
  if (bot->owner_camera == 0) {
    bot->is_awake = 0;
    bot->alarm_countdown = 60;
    bot->is_active_2 = 0;
  } else {
    bot->is_awake = 1;
  }
  bot->health = 100;
  return 0;
}

void SecurityBot_SetHackStatus(Bot5 *bot, AnyData *status) {
  signed char value;

  value = (signed char)(int)status;
  switch ((int)status) {
  default:
    return;
  case 1:
    value = 0;
  case 2:
    break;
  }
  bot->value = value;
}

int SecurityBot_SetName(SecurityBot *bot, char *name) {
  char *stored_name;

  stored_name = bot->stored_name;
  if ((unsigned int)(STRLEN(name) & 255) > 1 && STRCMP(name, "undefined") == 0) {
    STRCPY(stored_name, name);
  } else {
    STRCPY(stored_name, name);
  }
  return SecurityBot_InitByName(bot);
}

SecurityBot *SecurityBot_SetState(SecurityBot *bot, int state_id) {
  if (state_id < 10) {
    return SecurityBotStateMachine_SetState(bot->state_machine, state_id);
  }
  return bot;
}

int SecurityBot_StepToward(SecurityBot *bot, SecurityBot *mover, Vec3 *target, Vec3 *direction) {
  Vec3 target_copy;
  Vec3 own_position;
  int difference[3];
  PositionY2 **position_y;
  PositionZ2 **position_z;
  SecurityBot *self_mover;

  target_copy.x = target->x;
  target_copy.y = target->y;
  target_copy.z = target->z;
  self_mover = mover;
  VCALL(self_mover, ENTITY_GET_POSITION)(&own_position, self_mover);
  Vec3_Subtract((Vec3 *)difference, &target_copy, &own_position);
  Vec3_Copy(direction, (Vec3 *)difference);
  if ((((long long)direction->z >> 1) * ((long long)direction->z >> 1) >> 14) +
          (((long long)direction->x >> 1) * ((long long)direction->x >> 1) >> 14) <
      (long long)mover->radius) {
    return 1;
  }
  Vec3_Normalize(direction);
  *(int *)mover->position += ((direction->x >> 6) * 1024 >> 10) * 64;
  position_y = (PositionY2 **)(mover->position + 4);
  *position_y = &(*position_y)[(direction->y >> 6) * 1024 >> 10];
  position_z = (PositionZ2 **)(mover->position + 8);
  *position_z = &(*position_z)[(direction->z >> 6) * 1024 >> 10];
  return 0;
}

void SecurityBot_TurnAndApproach(Vec3 *new_position, SecurityBot *bot, Vec3 *target, char *distance) {
  Vec3 target_copy;
  Vec3 destination;
  Vec3 direction;
  Vec3 bot_position;
  int difference[3];
  SecurityBot *self_bot;

  target_copy.x = target->x;
  target_copy.y = target->y;
  target_copy.z = target->z;
  self_bot = bot;
  VCALL(self_bot, ENTITY_GET_POSITION)(&bot_position, self_bot);
  Vec3_Copy(&destination, &target_copy);
  Vec3_Subtract((Vec3 *)difference, &destination, &bot_position);
  Vec3_Copy(&direction, (Vec3 *)difference);
  AnimatedModel_FaceDirection(bot->model, &direction);
  if (SecurityBot_StepToward(bot, bot, &destination, &direction) != 0) {
    AnimatedModel_MoveForward(bot->model, 0x20000);
  }
  new_position->x = destination.x;
  new_position->y = destination.y;
  new_position->z = destination.z;
}

// Runs the bot each frame: follows or chases, handles the alarm countdown, hacking and the use key.
int SecurityBot_Update(SecurityBot *bot, Engine *engine) {
  Vec3 position;
  Vec3 position_again;
  Vec3 position_copy;
  int is_in_water;
  int is_awake;
  int is_reachable;
  PlayerView17 *followed_player;
  int *alarm_timer;
  int alarm_value;
  Camera4 *camera;
  App *app;
  int *other_timer;
  Camera4 *own_camera;
  App *app2;
  signed char is_hostile;
  int can_use;
  App *app3;
  SecurityBot *self_bot;
  SecurityBot *self_again;

  bot->unknown_24c = *(signed char *)&bot->state_machine->current_state->state_id;
  if (bot->spawn_kind == 2) {
    bot->camera = (Camera4 *)Game_FindEntityByName(GetApp()->game, bot->stored_name);
  }
  if (bot->owner_camera != 0) {
    is_in_water = Game_IsEntityInWater(GetApp()->game, (EntityView4 *)bot);
  } else {
    is_in_water = 0;
    if (bot->is_active_2 != 0) {
      is_in_water = 1;
    }
  }
  if (bot->shadow != NULL) {
    bot->is_active = 1;
  } else {
    bot->is_active = is_in_water;
  }
  if (bot->is_solid == 0) {
    return 1;
  }
  is_awake = bot->is_awake;
  if (is_awake == 0) {
    return 1;
  }
  if (bot->owner_camera == 0 && bot->unknown_390 != 0) {
    bot->unknown_390 = (signed char)(bot->unknown_390 - 1);
    bot->is_active = 0;
  } else {
    is_reachable = Enemy_CanSeePlayer((Watcher *)bot);
    bot->is_in_reach = is_reachable;
    bot->is_in_reach = Player_SetUseTarget((PlayerView20 *)bot->player, is_reachable, (UseTarget *)bot);
    if (bot->hack_status == 2) {
      if (SecurityBot_CheckUseKey(bot) != 0) {
        if (bot->state_machine->current_state->state_id != 3) {
          SecurityBotStateMachine_SetState(bot->state_machine, 3);
        }
        can_use = 0;
      } else {
        if (bot->owner_camera == 0 && bot->camera != NULL && bot->camera->unknown_149 == 2) {
          if (bot->target != NULL) {
            followed_player = bot->player;
            if ((int)bot->target != (int)followed_player) {
              goto count_down_alarm;
            }
          }
          SecurityBot_ChooseTarget((BotObject *)bot);
        count_down_alarm:;
          if (bot->camera->unknown_3a0 > 0) {
            if (bot->is_active_2 != 0) {
              alarm_timer = &bot->camera->unknown_3a0;
              alarm_value = *alarm_timer;
              *alarm_timer = alarm_value - 1;
            }
          } else {
            bot->camera->unknown_3a4 = 0;
            bot->camera->unknown_398 = 0;
            if (bot->state_machine->current_state->state_id != 9) {
              camera = bot->camera;
              camera->unknown_3a4 = 0;
              SecurityBotStateMachine_SetState(bot->state_machine, 9);
            }
          }
        }
        can_use = 0;
        if (bot->unknown_38c != 0) {
          app = GetApp();
          VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 65);
          bot->unknown_38c = 0;
        }
      }
    } else if (bot->owner_camera == 0) {
      can_use = 0;
      if (bot->camera != NULL) {
        if (bot->camera->unknown_3a0 > 0) {
          if (bot->is_active_2 != 0) {
            other_timer = &bot->camera->unknown_3a0;
            (*other_timer)--;
            if (bot->camera->unknown_3a0 > 0) {
              goto follow_player;
            }
          } else {
          follow_player:;
            can_use = 0;
            if (bot->target != NULL) {
              VCALL(bot->target, ENTITY_GET_POSITION)(&position, bot->target);
              SecurityBot_FlyToward((Bot *)bot, &position);
            }
            goto play_sounds;
          }
        }
        bot->camera->unknown_3a4 = 0;
        bot->camera->unknown_398 = 0;
        if (bot->is_waiting != 0) {
          can_use = 1;
        } else {
          if (bot->state_machine->current_state->state_id != 9) {
            own_camera = bot->camera;
            own_camera->unknown_3a4 = 0;
            SecurityBotStateMachine_SetState(bot->state_machine, 9);
          }
          can_use = 0;
        }
      }
    play_sounds:;
      if (bot->unknown_388 != 0) {
        app2 = GetApp();
        VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 66);
        bot->unknown_388 = 0;
      }
    } else {
      is_hostile = bot->hack_status == 0 || bot->hack_status == 3;
      bot->is_active = 1;
      can_use = 0;
      if (is_hostile) {
        if (bot->is_stunned == 0) {
          can_use = 1;
          if (bot->state_machine->current_state->state_id != 8) {
            SecurityBotStateMachine_SetState(bot->state_machine, 8);
          }
          AnimatedModel_PauseAnimation(bot->model, 1, 0);
        }
      }
    }
    self_bot = bot;
    VCALL(self_bot, ENTITY_GET_POSITION)(&position, self_bot);
    self_again = bot;
    VCALL(self_again, ENTITY_GET_POSITION)(&position_again, self_again);
    if (1 == Vec3_Equals(&position, &position_again)) {
      bot->is_moving = 0;
    } else {
      position_copy.x = position.x;
      position_copy.y = position.y;
      position_copy.z = position.z;
      Vec3_Copy(&bot->offset, &position_copy);
      bot->is_moving = 1;
    }
    if (bot->is_stunned != 0 || (bot->is_in_reach != 0 && can_use != 0)) {
      app3 = GetApp();
      bot->is_use_pressed = VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_0);
      if (GetApp()->game->level->state == 16 || GetApp()->game->level->state == 18) {
        bot->is_use_pressed = 0;
      } else if (bot->is_use_pressed != 0) {
        bot->is_use_pressed = 0;
        Hackable_StartHacking((Target9 *)bot);
        Game_QueueKeyRelease(GetApp()->game, KEY_0);
      }
    }
    SecurityBotStateMachine_Update(bot->state_machine, engine);
    Hackable_Update((Target4 *)bot);
    SecurityBot_UpdateAlarmCountdown(bot);
  }
  return 0;
}

int SecurityBot_UpdateAlarmCountdown(SecurityBot *bot) {
  BrewHelpers *helpers;
  int full_countdown;
  int zero;
  App *app;

  if (bot->owner_camera != 0 || bot->camera == NULL) {
    return 0;
  }
  helpers = GET_HELPER();
  full_countdown = 60;
  zero = 0;
  if (bot->camera->unknown_3a0 > 0) {
    if (bot->hack_status == 2) {
      return 1;
    }
    if (bot->camera->unknown_3a0 % 3 == 0 && bot->alarm_countdown >= 1) {
      bot->alarm_countdown--;
      GetApp()->game->level->countdown_seconds = AT(short, bot, 1044);
    } else {
      if (bot->alarm_countdown > 0) {
        return 1;
      }
      app = helpers->GetAppInstance();
      app->game->level->show_countdown = zero;
      bot->alarm_countdown = full_countdown;
    }
  } else {
    app = helpers->GetAppInstance();
    app->game->level->show_countdown = zero;
    bot->alarm_countdown = full_countdown;
  }
  return 1;
}

int SecurityBot_UpdateDyingState(SecurityDevice *bot) {
  SecurityDevice *self_bot;

  if (Entity_CountDownStateTimer(bot) != 0) {
    bot->is_disabled = 0;
  }
  if (AnimatedModel_IsAnimationFinished(bot->animated_model, 1, 0) == 0) {
    self_bot = bot;
    VCALL(self_bot, ENTITY_UPDATE_FLOOR_HEIGHT)(self_bot);
  } else {
    if (bot->camera == NULL) {
      bot->unknown_74 = 0;
    } else if (bot->camera->unknown_78 != 0) {
      bot->unknown_74 = 0;
      GetApp()->game->level->show_countdown = 0;
    }
    bot->is_disabled = 1;
    bot->hack_status = 0;
    bot->unknown_40 = 0;
  }
  return 0;
}

void SecurityBot_UpdateFloorHeight(SecurityBot *bot) {
  bot->floor_height = (int)bot->model->position_y - ((bot->model->up.y >> 6) * 1024 >> 10) * 64;
}

int SecurityBot_UpdateHitState(SecurityBot *bot) {
  SecurityBotStateMachine *machine;

  if (bot->health <= 0) {
    machine = bot->state_machine;
    SecurityBotStateMachine_SetState(machine, 7);
  }
  return 0;
}

int SecurityBot_UpdateHoldPosition(Bot2 *bot) {
  Vec3 position;
  int current_position[3];
  MethodOffsets *methods;
  int update_offset;
  Bot2 *object;

  position.x = 0;
  position.y = 0;
  position.z = 0;
  object = bot;
  VCALL(object, ENTITY_GET_POSITION)(current_position, object);
  Vec3_Copy(&position, (Vec3 *)current_position);
  if (AnimatedModel_IsAnimationFinished(bot->animated_model, 1, 0) == 0) {
    methods = bot->methods;
    update_offset = methods->remove;
    ((Function)(update_offset + (int)methods))(bot);
  }
  Entity_SetPosition((EntityPosition *)bot, &position);
  return 0;
}

// The bot rises up to the player's height and then goes back to being idle and harmless.
int SecurityBot_UpdateLeaveState(SecurityDevice *bot) {
  Vec3 position;
  int player_position[3];
  int is_blocked;
  int height;
  SecurityDevice *self_bot;

  if (Entity_CountDownStateTimer(bot) == 0) {
    is_blocked = bot->is_blocked;
    if (is_blocked == 0) {
      self_bot = bot;
      VCALL(self_bot, ENTITY_GET_POSITION)(&position, self_bot);
      VCALL(bot->unknown_36c, 28)(player_position, bot->unknown_36c);
      if (position.y < player_position[1] + 0x170000) {
        height = position.y;
        position.y = height + 16384;
        Entity_SetPosition((EntityPosition *)bot, &position);
      }
      return 0;
    }
  }
  bot->unknown_3c = 0;
  bot->unknown_74 = 0;
  bot->is_disabled = 0;
  bot->unknown_7c = 0;
  bot->unknown_84 = 0;
  bot->unknown_2d8 = 0;
  if (bot->camera != NULL) {
    bot->camera->unknown_3a0 = 0;
  }
  return 0;
}

int SecurityBot_UpdatePromptText(SecurityBot *bot) {
  unsigned char status;

  STRCPY(bot->action_text, table_59);
  STRCPY(bot->label_text, table_59);
  bot->has_action_text = 0;
  bot->has_label_text = 0;
  if (bot->is_stunned == 0) {
    status = *(signed char *)&bot->hack_status;
    if (bot->is_waiting == 0) {
      if (status == 2) {
        bot->has_action_text = 1;
        bot->has_label_text = 1;
        STRCPY(bot->action_text, "Deactivate (0)");
        return STRCPY(bot->label_text, "Security Bot");
      }
      if (bot->owner_camera != 0) {
        if (bot->is_in_reach != 0) {
          bot->has_action_text = 1;
          bot->has_label_text = 1;
          STRCPY(bot->action_text, "Hack (0)");
          return STRCPY(bot->label_text, "Security Bot (Disabled)");
        }
        return 1;
      }
      STRCPY(bot->action_text, table_59);
      return STRCPY(bot->label_text, table_59);
    }
    if (status == 2) {
      bot->has_action_text = 1;
      bot->has_label_text = 1;
      STRCPY(bot->action_text, "Activate (0)");
      return STRCPY(bot->label_text, "Security Bot (Disabled)");
    }
  }
  bot->has_action_text = 1;
  bot->has_label_text = 1;
  STRCPY(bot->action_text, "Hack (0)");
  return STRCPY(bot->label_text, "Security Bot");
}

int SecurityBot_UpdateSpawnState(SecurityBot *bot, int unused_a, int follow_flag, Entity *context) {
  if (bot->target != NULL) {
    SecurityBot_FaceEntity(bot, (Entity *)bot->target, follow_flag, context);
  }
  return 0;
}

Quad *SecurityBot_Destroy(SecurityBot *bot, int free_memory) {
  unsigned int index;
  Slot17 *slot;
  SecurityBotState *state;
  Quad *result;
  SecurityBotState *state_copy;

  bot->methods = (int)SecurityBot_methods;
  if (bot->state_machine != NULL) {
    VCALL(bot->state_machine, ENTITY_DESTROY)(bot->state_machine, 1);
    bot->state_machine = NULL;
  }
  index = 0;
  do {
    slot = (Slot17 *)((int)bot + index * 4);
    state = slot->security_bot_state;
    if (state != NULL) {
      state_copy = state;
      VCALL(state_copy, ENTITY_DESTROY)(state_copy, 1);
      slot->security_bot_state = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 10);
  if (bot->model != NULL) {
    VCALL(bot->model, MODEL_DESTROY)(bot->model, 1);
    bot->model = NULL;
  }
  if (bot->shadow != NULL) {
    VCALL(bot->shadow, OBJECT_DESTROY)(bot->shadow, 1);
    bot->shadow = NULL;
  }
  result = Machine_Destroy((Machine *)bot, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)bot);
  }
  return result;
}
