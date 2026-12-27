// The security cameras.

#include "bioshock.h"

SecurityCamera *SecurityCamera_Create(SecurityCamera *camera, char *name) {
  int *enabled;

  if (camera == NULL) {
    camera = (SecurityCamera *)operator_new(936);
    if (camera == NULL) {
      camera = NULL;
      return camera;
    }
  }
  Machine_Create((Machine *)camera, name);
  camera->security_camera = camera;
  camera->unknown_320 = 0;
  camera->unknown_350 = 0;
  camera->methods = (int)SecurityCamera_methods;
  SecurityCamera_CreateModel(camera);
  SecurityCamera_CreateStateMachine(camera);
  camera->radius = 0x50000;
  camera->unknown_15c = 0;
  enabled = &camera->is_active;
  *enabled = 1;
  camera->is_moving = 0;
  camera->unknown_14a = 1;
  camera->allegiance = 0;
  camera->is_stunned = 0;
  camera->unknown_39c = 0;
  camera->unknown_398 = 0;
  camera->health = 100;
  camera->player_2 = camera->player;
  camera->unknown_148 = 1;
  camera->unknown_3a0 = 180;
  camera->base_model = NULL;
  camera->unknown_38c = 0;
  return camera;
}

int SecurityCamera_CreateBaseModel(SecurityCamera *camera) {
  int name_string;
  int axis[2];
  char *file_name;
  AnimatedModel *model;
  Vec3 *model_forward;
  Vec3 *model_right;
  Vec3 *model_up;
  int name_data;

  model = AnimatedModel_Create(NULL, GetApp()->game->engine);
  camera->base_model = model;
  AnimatedModel_Load(model, "securitycamera_base.m3d");
  model_forward = &camera->model->forward;
  *axis = model_forward->x;
  axis[1] = model_forward->y;
  name_string = model_forward->z;
  AnimatedModel_SetForward(camera->base_model, (Vec3 *)axis);
  model_right = &camera->model->right;
  *axis = model_right->x;
  axis[1] = model_right->y;
  name_string = model_right->z;
  AnimatedModel_SetRight(camera->base_model, (Vec3 *)axis);
  model_up = &camera->model->up;
  *axis = model_up->x;
  axis[1] = model_up->y;
  name_string = model_up->z;
  AnimatedModel_SetUp(camera->base_model, (Vec3 *)axis);
  VCALL(camera->base_model, MODEL_SET_ROTATION)(camera->base_model, camera->model->yaw, camera->model->pitch,
                                                camera->model->roll);
  Vec3_Copy((Vec3 *)&camera->base_model->position, (Vec3 *)&camera->model->position);
  name_string = 0;
  *axis = (int)"securitycamera_base.a3d";
  axis[1] = 0;
  file_name = "securitycamera_base.a3d";
  String_AssignLimited((String *)&name_string, (ImageSource *)&file_name, 0);
  if (axis[1] != 0) {
    operator_delete_array(*axis);
  }
  AnimatedModel_AddAnimationName(camera->base_model, (String *)&name_string);
  name_data = name_string;
  FREE(name_data);
  AnimatedModel_PlayAnimationSlot(camera->base_model, 0, 1);
  VCALL(camera->base_model, MODEL_UPDATE)(camera->base_model, 0, 1);
  return 0;
}

int SecurityCamera_CreateModel(SecurityCamera *camera) {
  Vec3 axis;
  AnimatedModel *model;
  Model *light;
  SecurityCamera *object;

  camera->model = AnimatedModel_Create(NULL, GetApp()->game->engine);
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  AnimatedModel_SetRight(camera->model, &axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  AnimatedModel_SetForward(camera->model, &axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  AnimatedModel_SetUp(camera->model, &axis);
  AnimatedModel_Load(camera->model, "securitycamera.m3d");
  model = camera->model;
  camera->position = (int)&model->position;
  camera->facing = (int)&model->forward;
  camera->right = (int)&model->right;
  object = camera;
  VCALL(object, CAMERA_SET_ROLL)(object);
  AnimatedModel_PlayAnimationSlot(camera->model, 0, 1);
  VCALL(camera->model, MODEL_UPDATE)(camera->model, 0, 1);
  light = Model_Create(NULL, GetApp()->game->engine);
  camera->light_model = light;
  Model_Load((ModelView *)light, "security_camera_light.m3d");
  AnimatedModel_AttachToBone(camera->model, AnimatedModel_GetBone(camera->model, 0), (Attachment *)camera->light_model,
                             1);
  return VCALL(camera->light_model, MODEL_UPDATE)(camera->light_model, 0, 1);
}

SecurityCamera *SecurityCamera_CreateStateMachine(SecurityCamera *camera) {
  NextState **slots;
  CameraStateMachine *machine;
  DoomedState *state;
  unsigned int index;
  NextState *state_zero;
  NextState *state_eight;
  NextState *state_two;
  NextState *state_three;
  int state_four;
  NextState *state_five;
  StateFiveHandlers *state_five_handlers;
  NextState *state_one;
  StateOneHandlers *state_one_handlers;
  StateNine *state_nine;
  StateNineHandlers *state_nine_handlers;
  StateSeven *state_seven;
  StateSevenHandlers *state_seven_handlers;
  NextState *state_six;
  StateSixHandlers *state_six_handlers;

  slots = &camera->next_state;
  machine = (CameraStateMachine *)operator_new(20);
  if (machine != NULL) {
    machine->unknown_0 = (int)table_14;
    machine->owner = camera;
    machine->current_state = NULL;
    machine->states = (int)slots;
    machine->previous_state = NULL;
  }
  camera->state_machine = machine;
  index = 0;
  do {
    state = (DoomedState *)operator_new(188);
    if (state != NULL) {
      state->unknown_0 = (int)table_6;
      state->state_id = (signed char)index;
      state->owner = (Steinman *)camera;
      state->transition_count = 0;
    }
    *(int *)((int)camera + index * 4 + 856) = (int)state;
    index = (index + 1) & 255;
  } while (index < 10);
  state_zero = camera->next_state;
  state_zero->enter = SecurityCamera_EnterCalmState;
  state_zero->update = (int)Enemy_FaceAlongModel;
  state_zero->exit = (int)Machine_LeaveState;
  state_eight = camera->next_state_8;
  state_eight->enter = Player_PlayDefaultAnimation;
  state_eight->update = (int)SecurityCamera_CheckBotLost;
  state_eight->exit = (int)SecurityCamera_PlayAnimation;
  state_two = camera->next_state_3;
  state_two->enter = Enemy_ResumeAfterHit;
  state_two->update = (int)SecurityCamera_Update2;
  state_two->exit = (int)Enemy_StartIdleIfFree;
  state_three = camera->next_state_4;
  state_three->enter = SecurityCamera_EnterAlarmState;
  state_three->update = (int)SecurityCamera_UpdateAlarm;
  state_three->exit = (int)SecurityCamera_LeaveAlarm;
  state_four = (int)camera->next_state_5;
  AT(int, state_four, 8) = (int)SecurityCamera_StartHackDelay;
  AT(int, state_four, 12) = (int)SecurityCamera_UpdateAlarm2;
  AT(int, state_four, 16) = (int)SecurityCamera_LeaveHackDelay;
  state_five = camera->next_state_6;
  state_five->enter = SecurityCamera_EnterShocked;
  state_five_handlers = (StateFiveHandlers *)&state_five->update;
  state_five_handlers->update = (int)SecurityCamera_UpdateHacked;
  state_five_handlers->exit = (int)Machine_LeaveState;
  state_one = camera->next_state_2;
  state_one->enter = SecurityCamera_EnterAlertState;
  state_one_handlers = (StateOneHandlers *)&state_one->update;
  state_one_handlers->update = (int)SecurityCamera_UpdateNothing;
  state_one_handlers->exit = (int)Machine_LeaveState;
  state_nine = camera->state_nine;
  state_nine->enter = (int)SecurityCamera_EnterDestroyed;
  state_nine_handlers = (StateNineHandlers *)&state_nine->update;
  state_nine_handlers->update = (int)SecurityCamera_UpdateDestroyed;
  state_nine_handlers->exit = (int)Machine_LeaveState;
  state_seven = camera->state_seven;
  state_seven->enter = (int)SecurityDevice_EnterSparking;
  state_seven_handlers = (StateSevenHandlers *)&state_seven->update;
  state_seven_handlers->update = (int)SecurityCamera_UpdateDestroyedState;
  state_seven_handlers->exit = (int)Machine_LeaveState;
  state_six = camera->next_state_7;
  state_six->enter = SecurityCamera_EnterHitState;
  state_six_handlers = (StateSixHandlers *)&state_six->update;
  state_six_handlers->update = (int)Player_CheckDeathCamera;
  state_six_handlers->exit = (int)Machine_LeaveState;
  StateMachine_AddTransition(camera->next_state_2, (int)Entity_CountDownStateTimer, camera->next_state);
  StateMachine_AddTransition(camera->next_state, (int)Entity_CountDownStateTimer, camera->next_state_3);
  StateMachine_AddTransition(camera->next_state_3, (int)SecurityCamera_IsBeingHacked, camera->next_state_5);
  StateMachine_AddTransition(camera->next_state_3, (int)Turret_UpdateTarget, camera->next_state_4);
  StateMachine_AddTransition(camera->next_state_4, (int)SecurityCamera_CheckPlayerEscaped, camera->next_state);
  StateMachine_AddTransition(camera->next_state_4, (int)SecurityCamera_ShouldStandDown, camera->next_state);
  StateMachine_AddTransition(camera->next_state_4, (int)SecurityCamera_IsHackOver, camera->next_state_8);
  StateMachine_AddTransition(camera->next_state_8, (int)SecurityCamera_ShouldStandDown, camera->next_state);
  StateMachine_AddTransition(camera->next_state_6, (int)Entity_IsHackFinished, camera->next_state_3);
  StateMachine_AddTransition(camera->next_state_7, (int)Entity_CountDownStateTimer, camera->next_state_3);
  return CameraStateMachine_ForceState(camera->state_machine, 0);
}

int SecurityCamera_AimAtTarget(Camera2 *camera) {
  Vec3 target_position;
  int to_target[3];
  Vec3 own_position;
  Vec3 lens_position;
  int direction[3];
  Camera2 *camera_object;
  Camera2 *camera_object2;

  VCALL(camera->player, ENTITY_GET_POSITION)(&target_position, camera->player);
  camera_object = camera;
  VCALL(camera_object, CAMERA_SET_YAW)(&own_position, camera_object);
  Vec3_Subtract((Vec3 *)to_target, &target_position, &own_position);
  own_position.x = AnimatedModel_GetBone(camera->model, 2)->world_x;
  own_position.y = AnimatedModel_GetBone(camera->model, 2)->world_y;
  own_position.z = AnimatedModel_GetBone(camera->model, 2)->world_z;
  camera_object2 = camera;
  VCALL(camera_object2, CAMERA_SET_YAW)(&lens_position, camera_object2);
  Vec3_Subtract((Vec3 *)direction, &own_position, &lens_position);
  Vec3_Copy(camera->offset, (Vec3 *)direction);
  Vec3_Normalize(camera->offset);
  return -1;
}

// Wakes the camera's security bot and sends it after whoever was seen.
int SecurityCamera_CallSecurityBot(Camera2 *camera, int reset_only) {
  Position7 position;
  int is_alive;
  int messages;
  Bot6 *bot;
  int messages2;

  if (camera->bot_name != NULL) {
    if (camera->bot != NULL) {
      is_alive = camera->bot->unknown_74;
      if (is_alive != 0) {
        if (reset_only == 0) {
          if (camera->unknown_149 == 2) {
            camera->bot->unknown_149 = 2;
          } else {
            camera->bot->unknown_149 = 0;
          }
          SecurityBot_ChooseTarget((BotObject *)camera->bot);
          camera->bot->unknown_2d8 = camera->unknown_2d8;
          camera->bot->unknown_7c = 1;
          if (camera->bot->unknown_394 == 0) {
            VCALL(camera->bot, ENTITY_GET_POSITION)(&position, camera->bot);
            Vec3_Copy(&camera->bot->offset, (Vec3 *)&position);
            messages = GetApp()->game->dispatcher;
            position.unknown_0 = NULL;
            SendEntityEvent(messages, (Entity *)camera, (Entity *)camera->bot, 0, 30, position.unknown_0);
            return 1;
          }
        }
        goto not_called;
      }
    }
    bot = (Bot6 *)Game_FindEntityByName(GetApp()->game, camera->bot_name);
    camera->bot = bot;
    if (bot != NULL) {
      if (camera->unknown_149 == 2) {
        bot->unknown_149 = 2;
      } else {
        bot->unknown_149 = 0;
      }
      camera->bot->unknown_7c = 1;
      messages2 = GetApp()->game->dispatcher;
      position.unknown_0 = NULL;
      SendEntityEvent(messages2, (Entity *)camera, (Entity *)camera->bot, 0, 30, position.unknown_0);
      TutorialBox_Show(GetApp()->game->level->tutorial, 60, 17);
      return 1;
    }
  }
not_called:;
  return 0;
}

int SecurityCamera_CanSeePlayer(Camera5 *camera) {
  Vec3 facing;
  Vec3 direction;
  Vec3 player_position;
  Vec3 camera_position;
  LevelView *distance;
  Vec3 *matrix_row;
  Vec3 *position;
  int height;
  Camera5 *self;

  distance = CollisionWorld_GetDistance(GetApp()->game->level->collision, camera->position,
                                        (Vec3 *)camera->unknown_2bc->unknown_68);
  camera->level_view = distance;
  if (camera->unknown_1ba > 1) {
    if ((int)distance <= 0x780000) {
    next_step:;
      matrix_row = (Vec3 *)(camera->unknown_228 + 200);
      facing.x = matrix_row->x;
      facing.y = matrix_row->y;
      facing.z = matrix_row->z;
      VCALL(camera->unknown_2bc, ENTITY_GET_POSITION)(&player_position, camera->unknown_2bc);
      self = camera;
      VCALL(self, CAMERA_SET_YAW)(&camera_position, self);
      Vec3_Subtract(&direction, &player_position, &camera_position);
      Vec3_Normalize(&direction);
      if ((int)Vec3_Dot(&facing, &direction) > 0 && GetApp()->game->level->frame % 5 == 0) {
        position = camera->position;
        player_position.x = position->x;
        height = position->y;
        player_position.y = height;
        player_position.z = position->z;
        player_position.y = height + camera->unknown_90;
        if (CollisionWorld_CanSeeEntity(GetApp()->game->level->collision, &player_position,
                                        (Target3 *)camera->unknown_2bc) != 0) {
          camera->unknown_2c0 = 1;
          return 1;
        }
      }
    }
  } else if ((int)distance <= 0x2d0000) {
    goto next_step;
  }
  return 0;
}

int SecurityCamera_CheckBotLost(Camera2 *camera) {
  if (camera->bot_timer < 180 && camera->bot->unknown_78 != 0 && camera->bot->unknown_149 == 0) {
    SecurityCamera_CallSecurityBot(camera, 0);
    camera->unknown_3a4 = 1;
    return 0;
  }
  return 1;
}

int SecurityCamera_CheckPlayerEscaped(Camera2 *camera) {
  App *app;
  int screen_height;
  App *app2;
  int screen_height_again;

  if (camera->unknown_2e8 != 0) {
    SecurityCamera_AimAtTarget(camera);
    if (SecurityDevice_CanSeeTarget((Viewer *)camera, camera->unknown_2d8) == 0) {
      GetApp();
      if (GetApp()->game->level_number == 3 && camera->unknown_149 != 2) {
        app = GetApp();
        screen_height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
        HintText_Show(GetApp()->game->level->hints, "You have hidden from the", 20, (short)((screen_height >> 1) - 20),
                      15, 16, 1);
        app2 = GetApp();
        screen_height_again = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer);
        HintText_Show(GetApp()->game->level->hints, "SECURITY CAMERA.", 20, (short)((screen_height_again >> 1) - 5), 15,
                      16, 1);
      }
      camera->alarm_countdown = 0;
      return 1;
    }
  }
  return 0;
}

int SecurityCamera_EnterAlarmState(Camera9 *camera) {
  int hack_value;

  camera->unknown_154 = 50;
  AnimatedModel_PauseAnimation(camera->animated_model, 1, 0);
  if (camera->unknown_39c == 0) {
    hack_value = camera->hack_value;
    if (hack_value == 0 && camera->unknown_149 != 2) {
      camera->unknown_39c = 50;
    }
  }
  return 0;
}

int SecurityCamera_EnterAlertState(SecurityDeviceBase *camera) {
  camera->sector = Game_FindSectorOfObject(GetApp()->game, camera);
  return 0;
}

int SecurityCamera_EnterCalmState(Camera *camera) {
  AnimatedModel_ResumeAnimation(camera->animated_model, 1, 0);
  if (camera->unknown_154 <= 0) {
    camera->unknown_154 = 25;
  }
  GetApp()->game->level->countdown_seconds = 0;
  return 0;
}

int SecurityCamera_EnterHitState(Turret *camera) {
  Turret_TakeDamage(camera, camera->pending_damage);
  camera->unknown_154 = 5;
  AnimatedModel_PauseAnimation(camera->model, 1, 0);
  return 0;
}

int SecurityCamera_EnterShocked(Camera3 *camera) {
  Vec3 position;
  Camera3 *camera_object;

  camera_object = camera;
  VCALL(camera_object, CAMERA_SET_YAW)(&position, camera_object);
  Effects_Add(GetApp()->game->level->effects, 27, &position, 1, (OwnerObject *)camera);
  AnimatedModel_PauseAnimation(camera->animated_model, 1, 0);
  AnimatedModel_PauseAnimation(camera->animated_model, 1, 0);
  camera->unknown_154 = GetApp()->game->level->values->unknown_8e;
  return 0;
}

int SecurityCamera_HandleMessage(SecurityCamera *security_camera, EntityMessage *event) {
  CameraStateMachine *machine;
  short damage;
  int state_id;

  switch (*(unsigned char *)&event->kind) {
  case 17:
  case 54:
    if (security_camera->health <= 0) {
      security_camera->is_dead = 1;
      security_camera->was_hit = 0;
    } else {
      security_camera->was_hit = 1;
      if (event->data == NULL) {
        damage = 15;
      } else {
        damage = event->data->amount;
      }
      security_camera->pending_damage = damage;
      switch (event->sender->type) {
      case 4:
        if (event->sender->unknown_149 != security_camera->allegiance) {
          machine = security_camera->state_machine;
          state_id = 6;
          CameraStateMachine_ForceState(machine, state_id);
        }
        break;
      case 0:
        if (security_camera->allegiance == 2) {
          break;
        }
        if (security_camera->player_2->has_machine_buster != 0) {
          security_camera->pending_damage =
              GetApp()->game->level->values->unknown_d4 + *(unsigned short *)&security_camera->pending_damage;
        }
        CameraStateMachine_ForceState(security_camera->state_machine, 6);
        security_camera->player_2->security_camera = security_camera;
        break;
      }
    }
    break;
  case 18:
    if (security_camera->is_dead != 0) {
      return 0;
    }
    if (event->sender->type == 0) {
      security_camera->player_2->security_camera = security_camera;
    }
    security_camera->is_stunned = 1;
    machine = security_camera->state_machine;
    if (machine->current_state->state_id == 5) {
      return 0;
    }
    state_id = 5;
    CameraStateMachine_ForceState(machine, state_id);
    break;
  }
  return 0;
}

void SecurityCamera_LoadAnimations(SecurityCamera *camera) {
  String *names;
  int source[3];
  String *new_name;
  unsigned int index;
  String *name;
  String *old_name;

  new_name = (String *)operator_new(4);
  if (new_name != NULL) {
    new_name->data = NULL;
    source[1] = (int)"securitycamera.a3d";
    source[2] = 0;
    *source = (int)"securitycamera.a3d";
    String_AssignLimited(new_name, (ImageSource *)source, 0);
    if (source[2] != 0) {
      operator_delete_array(source[1]);
    }
  }
  names = new_name;
  index = 0;
  do {
    name = (String *)*(int *)((int)&names + index * 4);
    if (name == NULL) {
      name = names;
    }
    AnimatedModel_AddAnimationName(camera->model, name);
    old_name = (String *)*(int *)((int)&names + index * 4);
    if (old_name != NULL) {
      String_Destroy(old_name, 1);
      *(int *)((int)&names + index * 4) = 0;
    }
    index = (index + 1) & 255;
  } while (index < 1);
}

int SecurityCamera_PlayAnimation(Camera *camera) {
  AnimatedModel_ResumeAnimation(camera->animated_model, 1, 0);
  return 0;
}

int SecurityCamera_Render(SecurityCamera *camera) {
  BrewHelpers *helpers;
  App *app;
  App *app2;

  helpers = GET_HELPER();
  if (camera->is_dead == 0) {
    app = helpers->GetAppInstance();
    VCALL(app->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app->game->renderer, camera->model, 1);
  } else if (camera->base_model != NULL) {
    app2 = helpers->GetAppInstance();
    VCALL(app2->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app2->game->renderer, camera->base_model, 1);
  }
  if (camera->is_stunned != 0 && camera->is_dead == 0) {
    if (camera->is_hint_shown != 0) {
      HintText_Show(GetApp()->game->level->hints, camera->hint_action, camera->hint_x, camera->hint_y, 1, 16, 0);
    }
    if ((int)camera != -536) {
      HintText_Show(GetApp()->game->level->hints, camera->hint_name, (short)(AT(int, camera, 592) - 15),
                    (short)(AT(int, camera, 596) - 20), 1, 13, 0);
    }
  }
  return 0;
}

int SecurityCamera_Reset(SecurityCamera *camera) {
  camera->unknown_3a0 = 180;
  camera->unknown_39c = 0;
  camera->unknown_2d8 = 0;
  camera->unknown_398 = 0;
  camera->is_stunned = 0;
  camera->unknown_3a4 = 0;
  if (camera->is_dead == 0) {
    CameraStateMachine_ForceState(camera->state_machine, camera->is_dead);
  }
  return 0;
}

int SecurityCamera_ResetAlarm(SecurityDevice *camera, int unused_status, int unused_flag) {
  camera->state_timer = 100;
  CameraStateMachine_ForceState(camera->state_machine, 0);
  camera->can_see_player = 0;
  camera->unknown_398 = 0;
  camera->is_alerted = 0;
  camera->alert_timer = 180;
  camera->bot->alarm_countdown = 60;
  return 0;
}

SecurityCamera *SecurityCamera_SetState(SecurityCamera *camera, int state_id) {
  if (state_id >= 10) {
    return camera;
  }
  if (state_id >= 0) {
    return CameraStateMachine_ForceState(camera->state_machine, state_id);
  }
  return camera;
}

void SecurityCamera_SetTargetName(Camera8 *camera, char *name) {
  unsigned int length;
  char *copy;
  char *none_copy;

  if (camera->none_copy != NULL) {
    operator_delete((int)camera->none_copy);
    camera->none_copy = NULL;
  }
  length = STRLEN(name) & 255;
  if (length > 1) {
    copy = (char *)operator_new_array(length);
    camera->none_copy = copy;
    STRCPY(copy, name);
  } else {
    none_copy = (char *)operator_new_array(6);
    camera->none_copy = none_copy;
    STRCPY(none_copy, "none");
  }
  if (STRCMP(camera->none_copy, "undefined") == 0 && camera->none_copy != NULL) {
    operator_delete((int)camera->none_copy);
    camera->none_copy = NULL;
  }
}

int SecurityCamera_ShouldStandDown(SecurityDevice *camera) {
  SecurityBot *bot;
  int is_bot_disabled;

  if (camera->is_alerted == 0) {
    if (Entity_CountDownStateTimer(camera) != 0 && camera->alert_timer == 0) {
    stand_down:;
      camera->can_see_player = 0;
      return 1;
    }
    bot = camera->bot;
    if (bot != NULL) {
      if (bot->is_waiting != 0) {
        goto stand_down;
      }
      if (camera->alert_timer != 180 && bot->hack_status == 2) {
        is_bot_disabled = bot->is_dead;
        if (is_bot_disabled == 0) {
          SecurityCamera_ResetAlarm(camera, bot->hack_status, 0);
          return 1;
        }
      }
    }
  }
  return 0;
}

int SecurityCamera_Sweep(Camera12 *camera) {
  int angle;
  int sweep;

  angle = camera->angle % 360;
  camera->angle = angle;
  AnimatedModel_SetYaw2(camera->animated_model, (CameraNode *)((camera->unknown_354 + angle + 90) << 16));
  sweep = angle - 90;
  if (camera->unknown_148 == 1) {
    if (sweep < 150) {
      sweep += 5;
    } else {
      camera->unknown_148 = -1;
    }
  } else if (camera->unknown_148 == -1) {
    if (sweep > 30) {
      sweep -= 5;
    } else {
      camera->unknown_148 = 1;
    }
  }
  camera->angle = sweep + 90;
  return 1;
}

int SecurityCamera_Update(SecurityCamera *camera, Engine *engine) {
  int is_active;

  camera->owner = Game_FindEntityByName(GetApp()->game, camera->owner_name);
  is_active = Game_IsEntityInWater(GetApp()->game, (EntityView4 *)camera);
  camera->is_active = is_active;
  camera->is_active_2 = is_active;
  if (is_active == 0 || camera->is_dead != 0) {
    return 0;
  }
  camera->state_id = *(signed char *)&camera->state_machine->current_state->state_id;
  camera->is_player_near = Enemy_CanSeePlayer((Watcher *)camera);
  CameraStateMachine_Update(camera->state_machine, engine);
  if (camera->allegiance != 2) {
    Model_SetYaw(camera->light_model, 0);
  } else {
    Model_SetYaw(camera->light_model, 1);
    if (camera->unknown_2d8 != 0 && camera->unknown_2d8 == (int)camera->player_2) {
      camera->unknown_2d8 = 0;
    }
  }
  VCALL(camera->light_model, MODEL_UPDATE)(camera->light_model, 0, 1);
  Hackable_Update((Target4 *)camera);
  return 0;
}

int SecurityCamera_Update2(Camera2 *camera) {
  unsigned char allegiance;
  int frame;
  unsigned char sweeps;

  if (camera->alarm_countdown == 0 && camera->bot_timer > 0 && camera->bot_timer < 180) {
    if (camera->bot->unknown_78 == 0) {
      if (camera->bot->unknown_149 == 2) {
        allegiance = *(signed char *)&camera->unknown_149;
        if (allegiance != 0) {
          goto animate;
        }
      } else {
        goto animate;
      }
    }
    SecurityCamera_CallSecurityBot(camera, 0);
  }
animate:;
  frame = AnimatedModel_GetCurrentFrame(camera->model, 1, 0);
  if (frame == 45 || frame == 90) {
    sweeps = *(signed char *)&camera->sweep_count;
    camera->sweep_count = (signed char)(sweeps + 1);
    if ((unsigned int)((sweeps + 1) & 255) <= 5) {
      AnimatedModel_PauseAnimation(camera->model, 1, 0);
    } else {
      AnimatedModel_ResumeAnimation(camera->model, 1, 0);
      camera->sweep_count = 0;
    }
  }
  SecurityCamera_AimAtTarget(camera);
  return 0;
}

int SecurityCamera_UpdateAlarm(Camera2 *camera) {
  App *app;
  App *app2;
  App *app3;

  if (camera->alarm_countdown > 0) {
    camera->alarm_countdown--;
  }
  if (camera->alarm_countdown == 1) {
    GetApp()->game->level->show_countdown = 1;
    camera->alarm_countdown = 0;
    camera->alarm_raised = 1;
    SecurityCamera_CallSecurityBot(camera, 0);
    camera->bot_timer = 180;
    camera->unknown_3a4 = 1;
  }
  if (camera->unknown_149 != 2) {
    app = GetApp();
    VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 7);
  }
  if (camera->alarm_countdown == 10) {
    if (camera->unknown_149 == 0 || camera->unknown_149 == 3) {
      app3 = GetApp();
      VCALL(app3->game->sound, SOUND_PLAY)(app3->game->sound, 72);
    } else if (camera->unknown_149 == 2) {
      app2 = GetApp();
      VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 73);
    }
  }
  return 0;
}

int SecurityCamera_UpdateAlarm2(Camera11 *camera) {
  CameraStateMachine *state_machine;

  if (camera->unknown_149 == 4) {
    state_machine = camera->camera_state_machine;
    CameraStateMachine_ForceState(state_machine, 2);
  }
  return 0;
}

int SecurityCamera_UpdateDestroyedState(SecurityDevice *camera) {
  SecurityDevice *self_camera;

  if (camera->is_disabled != 0 && camera->unknown_380 == 0) {
    if (camera->animated_model != NULL) {
      VCALL(camera->animated_model, MODEL_DESTROY)(camera->animated_model, 1);
      camera->animated_model = NULL;
    }
    if (camera->unknown_384 != NULL) {
      VCALL(camera->unknown_384, OBJECT_DESTROY)(camera->unknown_384, 1);
      camera->unknown_384 = NULL;
    }
    self_camera = camera;
    VCALL(self_camera, 56)(self_camera);
  }
  if (Entity_CountDownStateTimer(camera) != 0) {
    camera->is_disabled = 1;
  }
  camera->unknown_13c = 0;
  if (camera->bot->is_dead != 0) {
    GetApp()->game->level->show_countdown = 0;
  }
  return 0;
}

void SecurityCamera_UpdateFloorHeight(void) {}

int SecurityCamera_UpdateHint(SecurityCamera *camera) {
  camera->is_hint_shown = 0;
  camera->unknown_244 = 0;
  STRCPY(camera->hint_action, table_58);
  STRCPY(camera->hint_name, table_58);
  if (camera->is_stunned != 0) {
    camera->is_hint_shown = 1;
    camera->unknown_244 = 1;
    STRCPY(camera->hint_action, "Hack (0)");
    STRCPY(camera->hint_name, " Security Camera");
  } else if (camera->allegiance == 2) {
    camera->is_hint_shown = 0;
    camera->unknown_244 = 0;
    STRCPY(camera->hint_action, table_58);
    STRCPY(camera->hint_name, table_58);
  }
  if (camera->is_player_near == 0) {
    camera->is_hint_shown = 0;
    camera->unknown_244 = 0;
    STRCPY(camera->hint_action, table_58);
    return STRCPY(camera->hint_name, table_58);
  }
  return camera->is_player_near;
}

void SecurityCamera_UpdateLightColour(SecurityCamera *camera) {
  AnimatedModel *model;
  int frame;

  camera->is_hidden = 1;
  model = camera->model;
  if (camera->allegiance == 2) {
    AnimatedModel_SetCurrentFrame(model, 1);
    camera->is_hidden = 0;
    return;
  }
  if (camera->is_stunned != 0) {
    frame = 2;
  } else {
    frame = 1;
  }
  AnimatedModel_SetCurrentFrame(model, frame);
}

Quad *SecurityCamera_Destroy(SecurityCamera *camera, int free_memory) {
  unsigned int index;
  Slot18 *slot;
  DoomedState *state;
  Quad *result;
  DoomedState *doomed_state;

  camera->methods = (int)SecurityCamera_methods;
  if (camera->state_machine != NULL) {
    VCALL(camera->state_machine, CAMERA_DESTROY)(camera->state_machine, 1);
    camera->state_machine = NULL;
  }
  index = 0;
  do {
    slot = (Slot18 *)((int)camera + index * 4);
    state = slot->doomed_state;
    if (state != NULL) {
      doomed_state = state;
      VCALL(doomed_state, OBJECT_DESTROY)(doomed_state, 1);
      slot->doomed_state = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 10);
  if (camera->owner_name != NULL) {
    operator_delete((int)camera->owner_name);
    camera->owner_name = NULL;
  }
  if (camera->model != NULL) {
    VCALL(camera->model, MODEL_DESTROY)(camera->model, 1);
    camera->model = NULL;
  }
  if (camera->base_model != NULL) {
    VCALL(camera->base_model, MODEL_DESTROY)(camera->base_model, 1);
    camera->base_model = NULL;
  }
  result = Machine_Destroy((Machine *)camera, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)camera);
  }
  return result;
}

int CreateSecurityBotWreck(Camera10 *camera) {
  int name_string;
  int axis[2];
  int name_data;

  camera->light_model = 0;
  if (camera->unknown_3a4 != 0) {
    camera->unknown_3a4 = 0;
  }
  if (camera->unknown_2d8 != 0) {
    camera->unknown_2d8 = 0;
  }
  if (camera->is_destroyed != 0 && camera->wreck_model == NULL) {
    camera->wreck_model = AnimatedModel_Create(NULL, GetApp()->game->engine);
    *axis = 0x10000;
    axis[1] = 0;
    name_string = 0;
    AnimatedModel_SetRight(camera->wreck_model, (Vec3 *)axis);
    *axis = 0;
    axis[1] = 0;
    name_string = 0x10000;
    AnimatedModel_SetForward(camera->wreck_model, (Vec3 *)axis);
    *axis = 0;
    axis[1] = 0x10000;
    name_string = 0;
    AnimatedModel_SetUp(camera->wreck_model, (Vec3 *)axis);
    AnimatedModel_Load(camera->wreck_model, "securitybot_idle.m3d");
    Vec3_Copy((Vec3 *)&camera->wreck_model->position, (Vec3 *)((int)camera + 804));
    Vec3_Copy(&camera->wreck_model->offset, (Vec3 *)((int)camera + 816));
    String_CreateWithLength((String *)&name_string, "securitybot_non_in_place.a3d", NULL);
    AnimatedModel_AddAnimationName(camera->wreck_model, (String *)&name_string);
    name_data = name_string;
    FREE(name_data);
    AnimatedModel_PlayAnimationSlot(camera->wreck_model, 2, 0);
    VCALL(camera->wreck_model, MODEL_UPDATE)(camera->wreck_model, 0, 1);
    AnimatedModel_SetKeyEventValue(camera->wreck_model, AnimatedModel_GetFrameCount(camera->wreck_model, 1, 0), 0, 0);
    VCALL(camera->wreck_model, MODEL_UPDATE)(camera->wreck_model, 0, 1);
    AnimatedModel_PauseAnimation(camera->wreck_model, 1, 0);
  }
  return 0;
}
