// The flying security bots.

#include "bioshock.h"

SecurityBot::SecurityBot(char *name) : Machine(name) {
  Vec3 vector;
  Vec3 *shadow_offset;
  Vec3 *follow_offset;
  Vec3 *extra_offset;

  shadow_offset = &this->shadow_offset;
  follow_offset = &this->follow_offset;
  extra_offset = &this->extra_offset;
  LoadModel();
  SecurityBot::CreateStateMachine();
  camera = NULL;
  radius = 0x40000;
  is_awake = 0;
  is_moving = 1;
  is_dead = 0;
  model->SetYaw2((CameraNode *)0xb40000);
  owner_camera = 0;
  is_active_already = 0;
  device_kind = 2;
  is_waiting = 0;
  at_height = 0;
  *(unsigned char *)&hover_direction = 0;
  vector.x = 5;
  vector.y = 12;
  vector.z = 15;
  follow_offset->Copy2(&vector);
  is_shot_down = 0;
  vector.x = 0;
  vector.y = 0;
  vector.z = 0;
  extra_offset->Copy2(&vector);
  unknown_320 = 0;
  vector.x = 0;
  vector.y = 0;
  vector.z = 0;
  shadow_offset->Copy2(&vector);
  wreck_model = NULL;
  player = (PlayerView17 *)found_target;
  unknown_418 = 0;
  unknown_390 = 255;
  hack_status = 0;
  alarm_countdown = 60;
}

Machine *SecurityBot::CreateStateMachine() {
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

  state_table = &security_bot_state;
  machine = (SecurityBotStateMachine *)operator new(20);
  if (machine != NULL) {
    machine->unknown_0 = (int)SecurityBotStateMachine_methods;
    machine->bot = this;
    machine->current_state = NULL;
    machine->states = (int)state_table;
    machine->previous_state = NULL;
  }
  state_machine = machine;
  index = 0;
  do {
    state = (SecurityBotState *)operator new(188);
    if (state != NULL) {
      state->unknown_0 = (int)SecurityBotState_methods;
      state->state_id = (signed char)index;
      state->bot = this;
      state->transition_count = 0;
    }
    *(int *)((int)this + index * 4 + 832) = (int)state;
    index = (index + 1) & 255;
  } while (index < 10);
  idle_state = (int)security_bot_state;
  AT(int, idle_state, 8) = (int)SecurityBot_EnterFollow;
  AT(int, idle_state, 12) = (int)SecurityBot_UpdateNothing;
  AT(int, idle_state, 16) = (int)Machine_LeaveState;
  chase_state = security_bot_state_3;
  AT(Function, chase_state, 8) = (Function)SecurityBot_EnterChaseState;
  chase_handlers = (ChaseHandlers *)(Function *)((int)chase_state + 12);
  chase_handlers->unknown_0 = (int)SecurityBot_Attack;
  chase_handlers->unknown_4 = (int)Machine_LeaveState;
  search_state = security_bot_state_4;
  AT(Function, search_state, 8) = (Function)SecurityBot_EnterReturning;
  search_handlers = (SearchHandlers *)(Function *)((int)search_state + 12);
  search_handlers->unknown_0 = (int)SecurityBot_UpdateHoldPosition;
  search_handlers->unknown_4 = (int)Machine_LeaveState;
  attack_state = security_bot_state_7;
  AT(Function, attack_state, 8) = (Function)SecurityBot_EnterDisabled;
  AT(Function, attack_state, 12) = (Function)SecurityBot_UpdateDyingState;
  AT(int, attack_state, 16) = (int)CreateSecurityBotWreck;
  return_state = security_bot_state_5;
  AT(Function, return_state, 8) = (Function)SecurityBot_Drain;
  return_handlers = (ReturnHandlers *)(Function *)((int)return_state + 12);
  return_handlers->unknown_0 = (int)SecurityBot_UpdateHitState;
  return_handlers->unknown_4 = (int)Machine_LeaveState;
  hit_state = security_bot_state_2;
  AT(Function, hit_state, 8) = (Function)SecurityBot_EnterSpawnState;
  hit_handlers = (HitHandlers *)(Function *)((int)hit_state + 12);
  hit_handlers->unknown_0 = (int)SecurityBot_UpdateSpawnState;
  hit_handlers->unknown_4 = (int)Machine_LeaveState;
  hack_state = security_bot_state_6;
  AT(Function, hack_state, 8) = (Function)SecurityBot_EnterShocked;
  AT(Function, hack_state, 12) = (Function)Enemy_RunUntilAnimationEnds;
  AT(int, hack_state, 16) = (int)Enemy_StartIdle;
  follow_state = (int)security_bot_state_8;
  AT(int, follow_state, 8) = (int)SecurityBot_EnterFollow;
  AT(int, follow_state, 12) = (int)SecurityBot_UpdateNothing;
  AT(int, follow_state, 16) = (int)SecurityBot_FinishLevel;
  last_state = this->last_state;
  last_state->unknown_8 = (int)Entity_RaiseSlightly;
  last_state->unknown_c = (int)SecurityBot_UpdateLeaveState;
  last_state->unknown_10 = (int)SecurityBot_LeaveLastState;
  ((Model *)security_bot_state_2)->AddTransition((int)Entity_CountDownStateTimer, security_bot_state_3);
  ((Model *)security_bot_state_3)->AddTransition((int)SecurityBot_HasEnemyTarget, security_bot_state);
  ((Model *)security_bot_state_4)->AddTransition((int)SecurityBot_IsHackFinished, security_bot_state_3);
  ((Model *)security_bot_state_5)->AddTransition((int)Entity_CountDownStateTimer, security_bot_state_3);
  ((Model *)security_bot_state)->AddTransition((int)Entity_CountDownStateTimer, security_bot_state);
  ((Model *)security_bot_state)->AddTransition((int)SecurityBot_FindTarget, security_bot_state_3);
  ((Model *)security_bot_state_7)->AddTransition((int)SecurityBot_IsCameraAlarmed, security_bot_state_2);
  ((Model *)security_bot_state_6)->AddTransition((int)Entity_IsHackFinished, security_bot_state_3);
  security_bot_state_8->AddTransition((int)SecurityBot_IsHacked, security_bot_state_3);
  return state_machine->SetState(0);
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
    bot->model->SetRotation(0, 0, 0);
    bot->model->ResumeAnimation(1, 0);
    bot->is_active_already = 1;
    trigger_name = ((char *)((int)bot + 396));
    if (trigger_name != NULL) {
      trigger = GetApp()->game->FindEntityByName(trigger_name);
      SendEntityEvent((int)GetApp()->game->dispatcher, bot, trigger, 0, 38, NULL);
    }
  }
  return 0;
}

int SecurityBot::ActivateOnce() {
  int is_activated;

  if (spawn_kind != 3) {
    return 0;
  }
  is_activated = is_active_2;
  if (is_activated != 0) {
    return 0;
  }
  state_machine->SetState(1);
  is_active_2 = 1;
  return 1;
}

// Flies to the player's height, faces the target and fires in bursts.
int SecurityBot_Attack(SecurityBot *bot) {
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
  SecurityBot *bot_object;
  SecurityBot *bot_object2;
  SecurityBot *bot_object3;

  bot->is_shot_down = 0;
  player_state = *(signed char *)&bot->state_machine->previous_state->state_id;
  SecurityBot_ChooseTarget((BotObject *)bot);
  if (bot->at_height == 0) {
    bot_object = bot;
    GET_POSITION(bot_object, &target_position);
    GET_POSITION(bot->player, &own_position);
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
      if (target_position.y != (int)bot->model->position_y) {
        bot->SetPosition(&target_position);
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
    is_alive = bot->target->children.grow_by;
    if (is_alive != 0) {
      GET_POSITION(bot->target, &target_position);
      bot_object2 = bot;
      GET_POSITION(bot_object2, &own_position);
      GET_POSITION(bot->player, &player_position);
      height_gap = own_position.y - player_position.y;
      if (bot->hack_status == 2) {
        if (height_gap < 0xa0000) {
          GET_POSITION(bot->player, &player_position);
          own_position.y = player_position.y + 0xd0000;
          bot->SetPosition(&own_position);
          target_position.y += 0x50000;
        }
      } else if (height_gap < 0xa0000) {
        target_position.y += 0x50000;
      }
      bot_object3 = bot;
      GET_POSITION(bot_object3, &player_position);
      ((Vec3 *)direction)->Subtract(&target_position, &player_position);
      bot->offset_2.Copy2((Vec3 *)direction);
      bot->model->FaceDirection(&bot->offset_2);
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
        bot->FireAtTarget(bot->shot_index - 1);
        bot->shot_index = *(unsigned short *)&bot->shot_index + 1;
      }
    }
  }
  bot->Hover();
  return 0;
}

int SecurityBot::CheckUseKey() {
  App *app;
  int is_pressed;
  int waiting;

  is_pressed = 0;
  if (is_in_reach != 0) {
    app = GetApp();
    is_pressed = app->game->input->IsKeyDown(KEY_0);
  }
  if (hack_status == 2) {
    if (is_pressed != 0) {
      waiting = 1 - is_waiting;
      if (1 < *(unsigned int *)&is_waiting) {
        waiting = 0;
      }
      is_waiting = waiting;
      GetApp()->game->QueueKeyRelease(KEY_0);
    }
  } else if (is_pressed != 0) {
    GetApp()->game->QueueKeyRelease(KEY_0);
  }
  is_use_pressed = is_pressed;
  return is_waiting;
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
  GET_POSITION(bot->owner, (Vec3 *)owner_position);
  bot_object = bot;
  GET_POSITION(bot_object, (Vec3 *)own_position);
  camera_position.x = 0;
  camera_position.y = 0;
  camera_position.z = 0;
  if (bot->camera != NULL) {
    GET_POSITION(bot->camera, &temp_position);
    camera_position.Copy2(&temp_position);
  }
  if (bot->unknown_149 != 2) {
    return;
  }
  GetApp()->game->level->show_countdown = 0;
  if (bot->unknown_418 != 0) {
    if (bot->camera != NULL) {
      camera_target = AT(Target6 *, bot->camera, 728);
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
          GET_POSITION(bot->owner, &temp_position);
        fly_to_owner:;
          destination = &temp_position;
          SecurityBot_FlyToward((Bot *)bot, destination);
        } else {
          bot_object2 = bot;
          GET_POSITION(bot_object2, &temp_position);
          GET_POSITION(bot->target, (Vec3 *)eye_position);
          GET_POSITION(bot->target, &target_position);
          if (GetApp()->game->level->collision->tree->HasLineOfSight(&temp_position, (Target3 *)bot->target) == 0) {
            bot->target = NULL;
            GET_POSITION(bot->owner, (Vec3 *)position);
            target_position.Copy2((Vec3 *)position);
            destination = &target_position;
            SecurityBot_FlyToward((Bot *)bot, destination);
          } else {
            GET_POSITION(bot->target, (Vec3 *)position);
            target_position.Copy2((Vec3 *)position);
            if (SecurityBot_FlyToward((Bot *)bot, &target_position) != 0) {
              return;
            }
            distance = (int)GetApp()->game->level->collision->tree->GetDistance(&temp_position, &target_position);
            if (distance <= 0x320000) {
              return;
            }
            if (distance < 0xfa0000) {
              bot->animated_model->MoveForward(0x28000);
            }
          }
        }
      }
    } else {
      if (bot->target == NULL) {
        GET_POSITION(bot->owner, &temp_position);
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
    bot->model->PauseAnimation(1, 0);
  }
  if (bot->health <= 0) {
    bot->health = 0;
  }
  bot->state_timer = 1;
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
        bot->state_machine->SetState(8);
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
  bot->model->PlayAnimationSlot(0, animation_loop);
  bot->state_timer = 25;
  *(short *)&bot->burst_delay = 0;
  ((VoidFunction)SecurityBot_FollowTarget)(bot, &bot->follow_offset, 1);
  app = GetApp();
  app->game->sound->Play(35);
  return 0;
}

int SecurityBot_EnterDisabled(SecurityBot *bot) {
  Vec3 position;

  bot->model->PlayAnimationSlot(1, 0);
  bot->is_shot_down = 1;
  bot->is_dying = 1;
  position.x = bot->model->GetBone(0)->world_x;
  position.y = bot->model->GetBone(0)->world_y;
  position.z = bot->model->GetBone(0)->world_z;
  GetApp()->game->level->effects->Add(29, &position, 30, NULL);
  bot->state_timer = 100;
  return 0;
}

int SecurityBot_EnterReturning(SecurityBot *bot) {
  App *app;

  bot->is_waiting = 1;
  bot->model->PlayAnimationSlot(1, 0);
  bot->at_height = 0;
  if (bot->hack_status != 2) {
    bot->camera->unknown_3a0 = 0;
  } else {
    app = GetApp();
    app->game->sound->Play(36);
  }
  return 0;
}

int SecurityBot_EnterShocked(SecurityBot *bot) {
  Vec3 position;
  SecurityBot *bot_object;

  bot_object = bot;
  GET_POSITION(bot_object, &position);
  position.y -= 0x10000;
  GetApp()->game->level->effects->Add(26, &position, 1, bot);
  bot->model->PauseAnimation(1, 0);
  bot->state_timer = GetApp()->game->level->values->unknown_8e;
  bot->model->PlayAnimationSlot(1, 0);
  bot->at_height = 0;
  bot->is_shot_down = 1;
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
    camera = (Camera13 *)GetApp()->game->FindEntityByName(((char *)((int)bot + 936)));
    bot->camera = (Camera4 *)camera;
    status = camera->status;
    if (status != 2) {
      bot->hack_status = 0;
    } else {
      bot->hack_status = 2;
      status = 2;
    }
    bot->target = (Model *)(int *)camera->unknown_2d8;
    bot->is_active_2 = 1;
  activate:;
    ((VoidFunction)SecurityBot_Activate)(bot, status);
    bot->state_timer = 5;
  } else if (bot->spawn_kind == 1) {
    bot->hack_status = 0;
    flags = (Flags *)&bot->is_active_2;
    flags->unknown_0 = 1;
    flags->unknown_25c = 0;
  } else if (bot->spawn_kind == 3) {
    bot->hack_status = 0;
    bot->target = (Model *)(int *)bot->player;
    bot->is_active_2 = 1;
    SecurityBot_Activate(bot, status, follow_flag, context);
  }
  return 0;
}

int SecurityBot::FaceEntity(Model *target, int follow_flag, Entity *context) {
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
  Model *self_target;
  SecurityBot *self_bot;

  self_target = target;
  GET_POSITION(self_target, &difference);
  target_position.Copy2(&difference);
  zero = 0;
  target_position.y += 0x50000;
  self_bot = this;
  GET_POSITION(self_bot, &difference);
  own_position.Copy2(&difference);
  difference.Subtract(&target_position, &own_position);
  offset_2.Copy2(&difference);
  distance = MeasureFlatDistance(&own_position, &target_position);
  is_far = distance;
  if (distance > 60) {
    is_far = 1;
  }
  this->zero = zero;
  if (distance > 60) {
    this->zero = is_far;
  } else {
    forward = (Vec3 *)target->children.children;
    target_forward.x = forward->x;
    target_forward.y = forward->y;
    target_forward.z = forward->z;
    heading = &this->model->forward;
    difference.x = heading->x;
    difference.y = heading->y;
    difference.z = heading->z;
    if (target_forward.Equals(&difference) != 0) {
      model = this->model;
      if ((unsigned int)(distance - 1) < 19) {
        speed = 64000;
        model->MoveForward(speed);
      } else {
        model->FaceDirection(&offset_2);
      }
    } else {
      if ((unsigned int)(distance - 21) >= 39) {
        return 0;
      }
      model = this->model;
      speed = 32000;
      model->MoveForward(speed);
    }
  }
  return 0;
}

int SecurityBot_FinishLevel(SecurityBot *bot) {
  if (bot->owner_camera != 0 && bot->hack_status == 2) {
    GetApp()->game->level->level_view = 1;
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
  GET_POSITION(bot->unknown_36c, &player_position);
  bot_object = bot;
  GET_POSITION(bot_object, &own_position);
  next_position.x = own_position.x;
  next_position.y = own_position.y;
  next_position.z = own_position.z;
  ((Vec3 *)temp)->Subtract(&destination, &own_position);
  direction.Copy2((Vec3 *)temp);
  direction_z = direction.z;
  next_position.x += ((direction.x >> 6) * 2048 >> 10) * 64;
  next_position.z += ((direction_z >> 6) * 2048 >> 10) * 64;
  distance = ((Machine *)bot)->MeasureFlatDistance(&own_position, &destination);
  if (distance <= 10) {
    return 0;
  }
  if (distance < 130) {
    GetApp()->game->level->collision->TraceMovement(&own_position, &next_position, (Entity *)bot, NULL);
    bot->animated_model->FaceDirection(&direction);
    bot->animated_model->MoveForward(0x20000);
    if (AbsInt(own_position.y - player_position.y) < 0x80000) {
      low_y = own_position.y;
      own_position.y = low_y + 0xb0000;
      ((Entity *)bot)->SetPosition(&own_position);
    }
    if (AbsInt(own_position.y - player_position.y) > 0x140000) {
      high_y = own_position.y;
      own_position.y = high_y - 0xb0000;
      ((Entity *)bot)->SetPosition(&own_position);
    }
  } else {
    if (bot->unknown_394 == 0 || distance < 275 ||
        (int)GetApp()->game->level->collision->tree->GetDistance(&own_position, &player_position) >> 16 >= 150 ||
        GetApp()->game->level->collision->TraceMovement(&own_position, &next_position, (Entity *)bot, NULL) == NULL) {
      return 0;
    }
    bot->animated_model->FaceDirection(&direction);
    bot->animated_model->MoveForward(0x20000);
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
  Model *target;
  int has_no_target;
  int distance;
  SecurityBot *self_bot;

  offset_x = offset->x;
  offset_y = offset->y;
  offset_z = offset->z;
  target = (Model *)(Entity *)bot->target;
  if (target != NULL) {
    context = (Entity *)target->children.capacity;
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
    GET_POSITION(self_bot, &own_position);
    GET_POSITION(bot->player, &player_position);
    destination.Copy2(&player_position);
    distance = (int)GetApp()->game->level->collision->tree->GetDistance(&own_position, &destination);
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
        bot->SetPosition(&destination);
      }
    } else if (bot->state_machine->current_state->state_id != 9) {
      bot->state_machine->SetState(9);
    }
  } else if (follow_flag != 0) {
    GET_POSITION(bot->target, &own_position);
    destination.Copy2(&own_position);
    destination.x += offset_x * 0x10000;
    destination.y += offset_y * 0x10000;
    destination.z += offset_z * 0x10000;
    bot->SetPosition(&destination);
  } else {
    bot->FaceEntity(target, follow_flag, context);
  }
  return 0;
}

// Reacts to messages sent to the bot: damage, being used, hacking and alerts.
int SecurityBot::HandleMessage(EntityMessage *message, int) {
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
  if (is_awake == 0 && message_kind != 30) {
    return 0;
  }
  if (message_kind != 18) {
    if (message_kind <= 18) {
      switch (message_kind) {
      case 17:
      take_damage:;
        if (health <= 0) {
          status = (Status *)&is_dead;
          status->unknown_0 = 1;
          status->unknown_290 = 0;
        } else {
          has_camera = owner_camera;
          if (has_camera == 0) {
            was_hit = 1;
          }
          if (message->data == NULL) {
            damage = 15;
          } else {
            damage = message->data->amount;
          }
          pending_damage = damage;
          switch (message->sender->type) {
          case 4:
            if (AT(unsigned char, message->sender, 329) == hack_status) {
              return 0;
            }
          chase_attacker:;
            machine = state_machine;
            state_id = 4;
            machine->SetState(state_id);
            break;
          case 0:
            if (hack_status == 2 || has_camera != 0) {
              break;
            }
            if (player->unknown_180 != 0) {
              pending_damage = GetApp()->game->level->values->unknown_d4 + *(unsigned short *)&pending_damage;
            }
            player->security_bot = this;
            goto chase_attacker;
          default:
            if (hack_status == 2) {
              goto chase_attacker;
            }
            break;
          }
        }
        break;
      case 3:
        if (is_waiting == 0) {
          is_shot_down = this->is_shot_down;
          if (is_shot_down == 0) {
            goto done;
          }
        }
        this->model->position_y = (char *)floor_height;
        if (wreck_model != NULL) {
          break;
        }
        shadow_offset.Copy2((Vec3 *)&this->model->position);
        model = this->model;
        camera_node = model->yaw;
        camera_node_2 = model->pitch;
        camera_node_3 = model->roll;
        break;
      case 2:
        if (message->sender->type != 4) {
          break;
        }
        own_position.x = previous_position.x;
        own_position.y = previous_position.y;
        own_position.z = previous_position.z;
        push_position.Copy2(&own_position);
        SetPosition(&push_position);
        break;
      }
    } else if (message_kind == 30) {
      machine = state_machine;
      state_id = 1;
      machine->SetState(state_id);
    } else {
      switch (message_kind) {
      case 54:
        goto take_damage;
      case 37:
        machine = state_machine;
        if (machine->current_state->state_id == 3) {
          return 0;
        }
        state_id = 3;
        machine->SetState(state_id);
        break;
      }
    }
  } else {
    if (owner_camera == 0) {
      sender_type = *(signed char *)&message->sender->type;
      if (sender_type == 0) {
        player->security_bot = this;
      }
    }
    if (hack_status == 2 || owner_camera != 0) {
      return 0;
    }
    is_stunned = 1;
    machine = state_machine;
    if (machine->current_state->state_id != 5) {
      state_id = 5;
      machine->SetState(state_id);
    }
  }
done:;
  return 0;
}

void SecurityBot::Hover() {
  int direction;
  int ticks;
  signed char current_direction;
  unsigned short steps_up;
  unsigned short steps_down;

  direction = hover_direction;
  if (direction == 0) {
    hover_direction = 2;
  }
  ticks = hover_ticks + 1;
  hover_ticks = ticks;
  current_direction = hover_direction;
  if (current_direction == 2 && ticks > 2) {
    model->position_y = (char *)((int)model->position_y + (model->up.y * 4 >> 10) * 64);
    steps_up = hover_steps;
    hover_steps = steps_up + 1;
    if ((short)(steps_up + 1) < 5) {
      return;
    }
    *(unsigned char *)&hover_direction = 254;
  } else {
    if (current_direction != -2 || ticks <= 2) {
      return;
    }
    model->position_y = (char *)((int)model->position_y - (model->up.y * 4 >> 10) * 64);
    steps_down = hover_steps;
    hover_steps = steps_down + 1;
    if ((short)(steps_down + 1) < 5) {
      return;
    }
    hover_direction = 2;
  }
  hover_steps = 0;
  hover_ticks = 0;
}

int Entity::InitByName() {
  signed char kind;

  if (STRCMP(((char *)((int)this + 936)), "First_Bot") == 0) {
    is_awake = 1;
    AT(int, this, 916) = 1;
    AT(unsigned char, this, 792) = 1;
    is_active_2 = 1;
    AT(short, this, 740) = 0;
  } else {
    AT(int, this, 916) = 0;
    if (STRCMP(((char *)((int)this + 936)), "MiniGame_Bot") == 0) {
      kind = 3;
    } else {
      kind = 2;
    }
    *(signed char *)(unsigned char *)((int)this + 792) = kind;
  }
  return 1;
}

int SecurityBot_IsCameraAlarmed(SecurityBot *bot) {
  int alarm_time;

  if (bot->camera == NULL) {
    return 0;
  }
  alarm_time = ((Block61 *)bot->camera)->unknown_39c;
  if (alarm_time <= 0) {
    return 0;
  }
  SendEntityEvent((int)GetApp()->game->dispatcher, bot, bot, 0, 30, NULL);
  return 1;
}

void SecurityBot::LoadAnimations() {
  int animations[3];
  int path_buffer[3];
  String *move_animation;
  unsigned int index;
  String *animation;
  String *used;

  move_animation = (String *)operator new(4);
  if (move_animation != NULL) {
    move_animation->data = NULL;
    path_buffer[1] = (int)"securitybot_move.a3d";
    path_buffer[2] = 0;
    *path_buffer = (int)"securitybot_move.a3d";
    move_animation->AssignLimited((ImageSource *)path_buffer, 0);
    if (path_buffer[2] != 0) {
      operator delete[]((void *)path_buffer[1]);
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
    model->AddAnimationName(animation);
    used = (String *)animations[index];
    if (used != NULL) {
      String_Destroy(used, 1);
      animations[index] = 0;
    }
    index = (index + 1) & 255;
  } while (index < 3);
}

void SecurityBot::LoadModel() {
  Vec3 axis;
  AnimatedModel *model;
  BotTransform *bot_transform;
  SecurityBot *self_bot;

  this->model = new AnimatedModel(GetApp()->game->engine);
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  this->model->SetRight(&axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  this->model->SetForward(&axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  this->model->SetUp(&axis);
  this->model->Load("securitybot_idle.m3d");
  this->model->SetScale(0, 0, 0);
  this->model->SetRotation(0, 0, 0);
  self_bot = this;
  self_bot->LoadAnimations();
  this->model->PlayAnimationSlot(0, 1);
  this->model->Update(0, 1);
  model = this->model;
  position = (Vec3 *)(int)&model->position;
  bot_transform = (BotTransform *)((int)this + 108);
  bot_transform->unknown_0 = (int)&model->right;
  bot_transform->unknown_4 = (int)&model->forward;
}

void SecurityBot_LoseTarget(Bot4 *bot, int unused, int unused2) {
  bot->unknown_2d8 = 0;
  SendEntityEvent((int)GetApp()->game->dispatcher, (Entity *)bot, bot->unknown_36c, 0, 55, NULL);
}

int SecurityBot::Render() {
  App *app;
  App *app2;
  int has_action_text;
  int value;
  int value_2;

  if (wreck_model != NULL) {
    app = GetApp();
    app->game->renderer->DrawScaledModel(wreck_model, 1);
  }
  if (is_dead == 0) {
    app2 = GetApp();
    app2->game->renderer->DrawScaledModel(model, 1);
  }
  if (is_in_reach != 0) {
    has_action_text = this->has_action_text;
    if (has_action_text != 0) {
      value = *(int *)&hint_x;
      value_2 = *(int *)&hint_y - 20;
      GetApp()->game->level->hints->Show((Prop *)((char *)((int)this + 496)), (short)value, (short)value_2, 1, 16, 0);
      if ((int)this != -536) {
        GetApp()->game->level->hints->Show((Prop *)((char *)((int)this + 536)), (short)value, (short)(value_2 - 20), 1,
                                           13, 1);
      }
    }
  }
  return 0;
}

int SecurityBot::Reset() {
  is_active = 0;
  is_dead = 0;
  GetApp()->game->level->show_countdown = 0;
  if (owner_camera == 0) {
    is_awake = 0;
    alarm_countdown = 60;
    is_active_2 = 0;
  } else {
    is_awake = 1;
  }
  health = 100;
  return 0;
}

void Entity::SetHackStatus(AnyData *status) {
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
  AT(signed char, this, 329) = value;
}

int Entity::SecurityBotSetName(char *name) {
  char *stored_name;

  stored_name = ((char *)((int)this + 936));
  if ((unsigned int)(STRLEN(name) & 255) > 1 && STRCMP(name, "undefined") == 0) {
    STRCPY(stored_name, name);
  } else {
    STRCPY(stored_name, name);
  }
  return InitByName();
}

SecurityBot *SecurityBot::SetState(int state_id) {
  if (state_id < 10) {
    return state_machine->SetState(state_id);
  }
  return this;
}

int SecurityBot::StepToward(SecurityBot *mover, Vec3 *target, Vec3 *direction) {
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
  GET_POSITION(self_mover, &own_position);
  ((Vec3 *)difference)->Subtract(&target_copy, &own_position);
  direction->Copy2((Vec3 *)difference);
  if ((((long long)direction->z >> 1) * ((long long)direction->z >> 1) >> 14) +
          (((long long)direction->x >> 1) * ((long long)direction->x >> 1) >> 14) <
      (long long)mover->radius) {
    return 1;
  }
  direction->Normalize();
  *(int *)mover->position += ((direction->x >> 6) * 1024 >> 10) * 64;
  position_y = (PositionY2 **)((int)mover->position + 4);
  *position_y = &(*position_y)[(direction->y >> 6) * 1024 >> 10];
  position_z = (PositionZ2 **)((int)mover->position + 8);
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
  GET_POSITION(self_bot, &bot_position);
  destination.Copy2(&target_copy);
  ((Vec3 *)difference)->Subtract(&destination, &bot_position);
  direction.Copy2((Vec3 *)difference);
  bot->model->FaceDirection(&direction);
  if (bot->StepToward(bot, &destination, &direction) != 0) {
    bot->model->MoveForward(0x20000);
  }
  new_position->x = destination.x;
  new_position->y = destination.y;
  new_position->z = destination.z;
}

// Runs the bot each frame: follows or chases, handles the alarm countdown, hacking and the use key.
int SecurityBot::Update(BaseEngine *engine) {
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

  state_id_2 = *(signed char *)&state_machine->current_state->state_id;
  if (spawn_kind == 2) {
    this->camera = (Camera4 *)GetApp()->game->FindEntityByName(((char *)((int)this + 936)));
  }
  if (owner_camera != 0) {
    is_in_water = GetApp()->game->IsEntityInWater(this);
  } else {
    is_in_water = 0;
    if (is_active_2 != 0) {
      is_in_water = 1;
    }
  }
  if (wreck_model != NULL) {
    is_active = 1;
  } else {
    is_active = is_in_water;
  }
  if (is_solid == 0) {
    return 1;
  }
  is_awake = this->is_awake;
  if (is_awake == 0) {
    return 1;
  }
  if (owner_camera == 0 && unknown_390 != 0) {
    unknown_390 = (signed char)(unknown_390 - 1);
    is_active = 0;
  } else {
    is_reachable = CanSeePlayer();
    is_in_reach = is_reachable;
    is_in_reach = ((Player *)player)->SetUseTarget(is_reachable, this);
    if (hack_status == 2) {
      if (CheckUseKey() != 0) {
        if (state_machine->current_state->state_id != 3) {
          state_machine->SetState(3);
        }
        can_use = 0;
      } else {
        if (owner_camera == 0 && this->camera != NULL && this->camera->unknown_149 == 2) {
          if (target != NULL) {
            followed_player = player;
            if ((int)target != (int)followed_player) {
              goto count_down_alarm;
            }
          }
          SecurityBot_ChooseTarget((BotObject *)this);
        count_down_alarm:;
          if (this->camera->unknown_3a0 > 0) {
            if (is_active_2 != 0) {
              alarm_timer = &this->camera->unknown_3a0;
              alarm_value = *alarm_timer;
              *alarm_timer = alarm_value - 1;
            }
          } else {
            this->camera->unknown_3a4 = 0;
            this->camera->unknown_398 = 0;
            if (state_machine->current_state->state_id != 9) {
              camera = this->camera;
              camera->unknown_3a4 = 0;
              state_machine->SetState(9);
            }
          }
        }
        can_use = 0;
        if (unknown_38c != 0) {
          app = GetApp();
          app->game->sound->Play(65);
          unknown_38c = 0;
        }
      }
    } else if (owner_camera == 0) {
      can_use = 0;
      if (this->camera != NULL) {
        if (this->camera->unknown_3a0 > 0) {
          if (is_active_2 != 0) {
            other_timer = &this->camera->unknown_3a0;
            (*other_timer)--;
            if (this->camera->unknown_3a0 > 0) {
              goto follow_player;
            }
          } else {
          follow_player:;
            can_use = 0;
            if (target != NULL) {
              GET_POSITION(target, &position);
              SecurityBot_FlyToward((Bot *)this, &position);
            }
            goto play_sounds;
          }
        }
        this->camera->unknown_3a4 = 0;
        this->camera->unknown_398 = 0;
        if (is_waiting != 0) {
          can_use = 1;
        } else {
          if (state_machine->current_state->state_id != 9) {
            own_camera = this->camera;
            own_camera->unknown_3a4 = 0;
            state_machine->SetState(9);
          }
          can_use = 0;
        }
      }
    play_sounds:;
      if (unknown_388 != 0) {
        app2 = GetApp();
        app2->game->sound->Play(66);
        unknown_388 = 0;
      }
    } else {
      is_hostile = hack_status == 0 || hack_status == 3;
      is_active = 1;
      can_use = 0;
      if (is_hostile) {
        if (is_stunned == 0) {
          can_use = 1;
          if (state_machine->current_state->state_id != 8) {
            state_machine->SetState(8);
          }
          model->PauseAnimation(1, 0);
        }
      }
    }
    self_bot = this;
    GET_POSITION(self_bot, &position);
    self_again = this;
    GET_POSITION(self_again, &position_again);
    if (1 == position.Equals(&position_again)) {
      is_moving = 0;
    } else {
      position_copy.x = position.x;
      position_copy.y = position.y;
      position_copy.z = position.z;
      previous_position.Copy2(&position_copy);
      is_moving = 1;
    }
    if (is_stunned != 0 || (is_in_reach != 0 && can_use != 0)) {
      app3 = GetApp();
      is_use_pressed = app3->game->input->IsKeyDown(KEY_0);
      if (GetApp()->game->level->state == 16 || GetApp()->game->level->state == 18) {
        is_use_pressed = 0;
      } else if (is_use_pressed != 0) {
        is_use_pressed = 0;
        StartHacking();
        GetApp()->game->QueueKeyRelease(KEY_0);
      }
    }
    state_machine->Update(engine);
    HackableUpdate();
    UpdateAlarmCountdown();
  }
  return 0;
}

int SecurityBot::UpdateAlarmCountdown() {
  BrewHelpers *helpers;
  int full_countdown;
  int zero;
  App *app;

  if (owner_camera != 0 || camera == NULL) {
    return 0;
  }
  helpers = (BrewHelpers *)GET_HELPER();
  full_countdown = 60;
  zero = 0;
  if (camera->unknown_3a0 > 0) {
    if (hack_status == 2) {
      return 1;
    }
    if (camera->unknown_3a0 % 3 == 0 && alarm_countdown >= 1) {
      alarm_countdown--;
      GetApp()->game->level->countdown_seconds = AT(short, this, 1044);
    } else {
      if (alarm_countdown > 0) {
        return 1;
      }
      app = helpers->GetAppInstance();
      app->game->level->show_countdown = zero;
      alarm_countdown = full_countdown;
    }
  } else {
    app = helpers->GetAppInstance();
    app->game->level->show_countdown = zero;
    alarm_countdown = full_countdown;
  }
  return 1;
}

int SecurityBot_UpdateDyingState(SecurityBot *bot) {
  SecurityBot *self_bot;

  if (Entity_CountDownStateTimer(bot) != 0) {
    bot->is_dead = 0;
  }
  if (bot->model->IsAnimationFinished(1, 0) == 0) {
    self_bot = bot;
    self_bot->UpdateFloorHeight();
  } else {
    if (bot->camera == NULL) {
      bot->is_solid = 0;
    } else if (((Camera16 *)bot->camera)->unknown_78 != 0) {
      bot->is_solid = 0;
      GetApp()->game->level->show_countdown = 0;
    }
    bot->is_dead = 1;
    bot->hack_status = 0;
    bot->is_awake = 0;
  }
  return 0;
}

int SecurityBot::UpdateFloorHeight() { floor_height = (int)model->position_y - ((model->up.y >> 6) * 1024 >> 10) * 64; }

int SecurityBot_UpdateHitState(SecurityBot *bot) {
  SecurityBotStateMachine *machine;

  if (bot->health <= 0) {
    machine = bot->state_machine;
    machine->SetState(7);
  }
  return 0;
}

int SecurityBot_UpdateHoldPosition(SecurityBot *bot) {
  Vec3 position;
  int current_position[3];
  SecurityBot *object;

  position.x = 0;
  position.y = 0;
  position.z = 0;
  object = bot;
  GET_POSITION(object, (Vec3 *)current_position);
  position.Copy2((Vec3 *)current_position);
  if (bot->model->IsAnimationFinished(1, 0) == 0) {
    bot->UpdateFloorHeight();
  }
  bot->SetPosition(&position);
  return 0;
}

// The bot rises up to the player's height and then goes back to being idle and harmless.
int SecurityBot_UpdateLeaveState(SecurityBot *bot) {
  Vec3 position;
  int player_position[3];
  int is_blocked;
  int height;
  SecurityBot *self_bot;

  if (Entity_CountDownStateTimer(bot) == 0) {
    is_blocked = bot->is_dying;
    if (is_blocked == 0) {
      self_bot = bot;
      GET_POSITION(self_bot, &position);
      GET_POSITION(bot->player, (Vec3 *)player_position);
      if (position.y < player_position[1] + 0x170000) {
        height = position.y;
        position.y = height + 16384;
        bot->SetPosition(&position);
      }
      return 0;
    }
  }
  bot->is_active = 0;
  bot->is_solid = 0;
  bot->is_dead = 0;
  bot->is_active_2 = 0;
  bot->is_stunned = 0;
  bot->target = NULL;
  if (bot->camera != NULL) {
    ((Camera16 *)bot->camera)->unknown_3a0 = 0;
  }
  return 0;
}

int SecurityBot::UpdatePromptText() {
  unsigned char status;

  STRCPY(((char *)((int)this + 496)), table_59);
  STRCPY(((char *)((int)this + 536)), table_59);
  has_action_text = 0;
  has_label_text = 0;
  if (is_stunned == 0) {
    status = *(signed char *)&hack_status;
    if (is_waiting == 0) {
      if (status == 2) {
        has_action_text = 1;
        has_label_text = 1;
        STRCPY(((char *)((int)this + 496)), "Deactivate (0)");
        return STRCPY(((char *)((int)this + 536)), "Security Bot");
      }
      if (owner_camera != 0) {
        if (is_in_reach != 0) {
          has_action_text = 1;
          has_label_text = 1;
          STRCPY(((char *)((int)this + 496)), "Hack (0)");
          return STRCPY(((char *)((int)this + 536)), "Security Bot (Disabled)");
        }
        return 1;
      }
      STRCPY(((char *)((int)this + 496)), table_59);
      return STRCPY(((char *)((int)this + 536)), table_59);
    }
    if (status == 2) {
      has_action_text = 1;
      has_label_text = 1;
      STRCPY(((char *)((int)this + 496)), "Activate (0)");
      return STRCPY(((char *)((int)this + 536)), "Security Bot (Disabled)");
    }
  }
  has_action_text = 1;
  has_label_text = 1;
  STRCPY(((char *)((int)this + 496)), "Hack (0)");
  return STRCPY(((char *)((int)this + 536)), "Security Bot");
}

int SecurityBot_UpdateSpawnState(SecurityBot *bot, int unused_a, int follow_flag, Entity *context) {
  if (bot->target != NULL) {
    bot->FaceEntity((Model *)(Entity *)bot->target, follow_flag, context);
  }
  return 0;
}

SecurityBot::~SecurityBot() {
  unsigned int index;
  Slot17 *slot;
  SecurityBotState *state;
  SecurityBotState *state_copy;

  if (state_machine != NULL) {
    VCALL(state_machine, ENTITY_DESTROY)(state_machine, 1);
    state_machine = NULL;
  }
  index = 0;
  do {
    slot = (Slot17 *)((int)this + index * 4);
    state = slot->security_bot_state;
    if (state != NULL) {
      state_copy = state;
      VCALL(state_copy, ENTITY_DESTROY)(state_copy, 1);
      slot->security_bot_state = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 10);
  if (model != NULL) {
    delete model;
    model = NULL;
  }
  if (wreck_model != NULL) {
    delete wreck_model;
    wreck_model = NULL;
  }
}
