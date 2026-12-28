// The security cameras.

#include "bioshock.h"

SecurityCamera::SecurityCamera(char *name) : SecurityCameraBase(name) {
  int *enabled;

  CreateModel();
  SecurityCamera::CreateStateMachine();
  radius = 0x50000;
  sector_2 = NULL;
  enabled = &is_active;
  *enabled = 1;
  is_moving = 0;
  device_kind = 1;
  hack_status = 0;
  is_stunned = 0;
  alarm_raised.y = 0;
  alarm_raised.x = 0;
  health = 100;
  player_2 = (Player *)found_target;
  *(unsigned char *)&hover_direction = 1;
  alarm_raised.z = 180;
  base_model = NULL;
  sweep_count = 0;
}

int SecurityCamera::CreateBaseModel() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int axis[2];
    int name_string;
  } together;
  auto &axis = together.axis;
  auto &name_string = together.name_string;
#else
  int name_string;
  int axis[2];
#endif
  char *file_name;
  AnimatedModel *model;
  Vec3 *model_forward;
  Vec3 *model_right;
  Vec3 *model_up;
  int name_data;

  model = new AnimatedModel(GetApp()->game->engine);
  base_model = model;
  model->Load("securitycamera_base.m3d");
  model_forward = &this->model->forward;
  *axis = model_forward->x;
  axis[1] = model_forward->y;
  name_string = model_forward->z;
  base_model->SetForward((Vec3 *)axis);
  model_right = &this->model->right;
  *axis = model_right->x;
  axis[1] = model_right->y;
  name_string = model_right->z;
  base_model->SetRight((Vec3 *)axis);
  model_up = &this->model->up;
  *axis = model_up->x;
  axis[1] = model_up->y;
  name_string = model_up->z;
  base_model->SetUp((Vec3 *)axis);
  base_model->SetRotation((int)this->model->yaw, (int)this->model->pitch, (int)this->model->roll);
  ((Vec3 *)&base_model->position)->Copy2((Vec3 *)&this->model->position);
  name_string = 0;
  *axis = (int)"securitycamera_base.a3d";
  axis[1] = 0;
  file_name = "securitycamera_base.a3d";
  ((String *)&name_string)->AssignLimited((ImageSource *)&file_name, 0);
  if (axis[1] != 0) {
    operator delete[]((void *)*axis);
  }
  base_model->AddAnimationName((String *)&name_string);
  name_data = name_string;
  FREE(name_data);
  base_model->PlayAnimationSlot(0, 1);
  base_model->Update(0, 1);
  return 0;
}

int SecurityCamera::CreateModel() {
  Vec3 axis;
  AnimatedModel *model;
  Model *light;
  SecurityCamera *object;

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
  this->model->Load("securitycamera.m3d");
  model = this->model;
  position = (Vec3 *)(int)&model->position;
  facing = (Vec3 *)(int)&model->forward;
  right = (Vec3 *)(int)&model->right;
  object = this;
  object->LoadAnimations();
  this->model->PlayAnimationSlot(0, 1);
  this->model->Update(0, 1);
  light = new Model(GetApp()->game->engine);
  light_model = light;
  Model_Load((ModelView *)light, "security_camera_light.m3d");
  this->model->AttachToBone(this->model->GetBone(0), (Attachment *)light_model, 1);
  return light_model->Update(0, 1);
}

Machine *SecurityCamera::CreateStateMachine() {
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
  Vec3 *state_five_handlers;
  NextState *state_one;
  Vec3 *state_one_handlers;
  StateNine *state_nine;
  Vec3 *state_nine_handlers;
  StateSeven *state_seven;
  StateSevenHandlers *state_seven_handlers;
  NextState *state_six;
  Vec3 *state_six_handlers;

  slots = &next_state;
  machine = (CameraStateMachine *)operator new(20);
  if (machine != NULL) {
    machine->unknown_0 = (int)table_14;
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
      state->unknown_0 = (int)table_6;
      state->state_id = (signed char)index;
      state->owner = (Steinman *)this;
      state->transition_count = 0;
    }
    *(int *)((int)this + index * 4 + 856) = (int)state;
    index = (index + 1) & 255;
  } while (index < 10);
  state_zero = next_state;
  state_zero->enter = (Function)SecurityCamera_EnterCalmState;
  state_zero->update = (int)Enemy_FaceAlongModel;
  state_zero->exit = (int)Machine_LeaveState;
  state_eight = next_state_8;
  state_eight->enter = (Function)Player_PlayDefaultAnimation;
  state_eight->update = (int)SecurityCamera_CheckBotLost;
  state_eight->exit = (int)SecurityCamera_PlayAnimation;
  state_two = (NextState *)next_state_3;
  state_two->enter = (Function)Enemy_ResumeAfterHit;
  state_two->update = (int)SecurityCamera_Update2;
  state_two->exit = (int)Enemy_StartIdleIfFree;
  state_three = next_state_4;
  state_three->enter = (Function)SecurityCamera_EnterAlarmState;
  state_three->update = (int)SecurityCamera_UpdateAlarm;
  state_three->exit = (int)SecurityCamera_LeaveAlarm;
  state_four = (int)next_state_5;
  AT(int, state_four, 8) = (int)SecurityCamera_StartHackDelay;
  AT(int, state_four, 12) = (int)SecurityCamera_UpdateAlarm2;
  AT(int, state_four, 16) = (int)SecurityCamera_LeaveHackDelay;
  state_five = next_state_6;
  state_five->enter = (Function)SecurityCamera_EnterShocked;
  state_five_handlers = (Vec3 *)&state_five->update;
  state_five_handlers->x = (int)SecurityCamera_UpdateHacked;
  state_five_handlers->y = (int)Machine_LeaveState;
  state_one = next_state_2;
  state_one->enter = (Function)SecurityCamera_EnterAlertState;
  state_one_handlers = (Vec3 *)&state_one->update;
  state_one_handlers->x = (int)SecurityCamera_UpdateNothing;
  state_one_handlers->y = (int)Machine_LeaveState;
  state_nine = this->state_nine;
  state_nine->enter = (int)SecurityCamera_EnterDestroyed;
  state_nine_handlers = (Vec3 *)&state_nine->update;
  state_nine_handlers->x = (int)SecurityCamera_UpdateDestroyed;
  state_nine_handlers->y = (int)Machine_LeaveState;
  state_seven = this->state_seven;
  state_seven->enter = (int)SecurityDevice_EnterSparking;
  state_seven_handlers = (StateSevenHandlers *)&state_seven->update;
  state_seven_handlers->update = (int)SecurityCamera_UpdateDestroyedState;
  state_seven_handlers->exit = (int)Machine_LeaveState;
  state_six = next_state_7;
  state_six->enter = (Function)SecurityCamera_EnterHitState;
  state_six_handlers = (Vec3 *)&state_six->update;
  state_six_handlers->x = (int)Player_CheckDeathCamera;
  state_six_handlers->y = (int)Machine_LeaveState;
  StateMachine_AddTransition(next_state_2, (int)Entity_CountDownStateTimer, next_state);
  StateMachine_AddTransition(next_state, (int)Entity_CountDownStateTimer, (NextState *)next_state_3);
  StateMachine_AddTransition((NextState *)next_state_3, (int)SecurityCamera_IsBeingHacked, next_state_5);
  StateMachine_AddTransition((NextState *)next_state_3, (int)Turret_UpdateTarget, next_state_4);
  StateMachine_AddTransition(next_state_4, (int)SecurityCamera_CheckPlayerEscaped, next_state);
  StateMachine_AddTransition(next_state_4, (int)SecurityCamera_ShouldStandDown, next_state);
  StateMachine_AddTransition(next_state_4, (int)SecurityCamera_IsHackOver, next_state_8);
  StateMachine_AddTransition(next_state_8, (int)SecurityCamera_ShouldStandDown, next_state);
  StateMachine_AddTransition(next_state_6, (int)Entity_IsHackFinished, (NextState *)next_state_3);
  StateMachine_AddTransition(next_state_7, (int)Entity_CountDownStateTimer, (NextState *)next_state_3);
  return CameraStateMachine_ForceState(state_machine, 0);
}

int SecurityCamera::AimAtTarget() {
  Vec3 target_position;
  int to_target[3];
  Vec3 own_position;
  Vec3 lens_position;
  int direction[3];
  SecurityCamera *camera_object;
  SecurityCamera *camera_object2;

  GET_POSITION(player_2, &target_position);
  camera_object = this;
  GET_POSITION(camera_object, &own_position);
  ((Vec3 *)to_target)->Subtract(&target_position, &own_position);
  own_position.x = model->GetBone(2)->world_x;
  own_position.y = model->GetBone(2)->world_y;
  own_position.z = model->GetBone(2)->world_z;
  camera_object2 = this;
  GET_POSITION(camera_object2, &lens_position);
  ((Vec3 *)direction)->Subtract(&own_position, &lens_position);
  facing->Copy2((Vec3 *)direction);
  facing->Normalize();
  return -1;
}

// Wakes the camera's security bot and sends it after whoever was seen.
int SecurityCamera::CallSecurityBot(int reset_only) {
  Position7 position;
  int is_alive;
  int messages;
  Bot6 *bot;
  int messages2;

  if (owner_name != NULL) {
    if (this->bot != NULL) {
      is_alive = this->bot->unknown_74;
      if (is_alive != 0) {
        if (reset_only == 0) {
          if (hack_status == 2) {
            this->bot->unknown_149 = 2;
          } else {
            this->bot->unknown_149 = 0;
          }
          SecurityBot_ChooseTarget((BotObject *)this->bot);
          this->bot->unknown_2d8 = (int *)target;
          this->bot->unknown_7c = 1;
          if (this->bot->unknown_394 == 0) {
            GET_POSITION(this->bot, (Vec3 *)&position);
            this->bot->offset.Copy2((Vec3 *)&position);
            messages = (int)GetApp()->game->dispatcher;
            position.unknown_0 = NULL;
            SendEntityEvent(messages, this, (Entity *)this->bot, 0, 30, position.unknown_0);
            return 1;
          }
        }
        goto not_called;
      }
    }
    bot = (Bot6 *)GetApp()->game->FindEntityByName(owner_name);
    this->bot = bot;
    if (bot != NULL) {
      if (hack_status == 2) {
        bot->unknown_149 = 2;
      } else {
        bot->unknown_149 = 0;
      }
      this->bot->unknown_7c = 1;
      messages2 = (int)GetApp()->game->dispatcher;
      position.unknown_0 = NULL;
      SendEntityEvent(messages2, this, (Entity *)this->bot, 0, 30, position.unknown_0);
      GetApp()->game->level->tutorial->Show(60, 17);
      return 1;
    }
  }
not_called:;
  return 0;
}

int SecurityCamera_CanSeePlayer(SecurityCamera *camera) {
  Vec3 facing;
  Vec3 direction;
  Vec3 player_position;
  Vec3 camera_position;
  Level *distance;
  Vec3 *matrix_row;
  Vec3 *position;
  int height;
  SecurityCamera *self;

  distance = GetApp()->game->level->collision->GetDistance(camera->position, (Vec3 *)camera->unknown_2bc->unknown_68);
  camera->level_view = distance;
  if (*(short *)&camera->trigger_name[46] > 1) {
    if ((int)distance <= 0x780000) {
    next_step:;
      matrix_row = (Vec3 *)(*(int *)&camera->label_text[16] + 200);
      facing.x = matrix_row->x;
      facing.y = matrix_row->y;
      facing.z = matrix_row->z;
      GET_POSITION(camera->unknown_2bc, &player_position);
      self = camera;
      GET_POSITION(self, &camera_position);
      direction.Subtract(&player_position, &camera_position);
      direction.Normalize();
      if ((int)facing.Dot(&direction) > 0 && GetApp()->game->level->frame % 5 == 0) {
        position = camera->position;
        player_position.x = position->x;
        height = position->y;
        player_position.y = height;
        player_position.z = position->z;
        player_position.y = height + camera->height;
        if (GetApp()->game->level->collision->CanSeeEntity(&player_position, (Target3 *)camera->unknown_2bc) != 0) {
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

int SecurityCamera_CheckBotLost(SecurityCamera *camera) {
  if (camera->alarm_raised.z < 180 && camera->bot->unknown_78 != 0 && camera->bot->unknown_149 == 0) {
    camera->CallSecurityBot(0);
    camera->unknown_3a4 = 1;
    return 0;
  }
  return 1;
}

int SecurityCamera_CheckPlayerEscaped(SecurityCamera *camera) {
  App *app;
  int screen_height;
  App *app2;
  int screen_height_again;

  if (camera->sees_target != 0) {
    camera->AimAtTarget();
    if (camera->CanSeeTarget(camera->target) == 0) {
      GetApp();
      if (GetApp()->game->level_number == 3 && camera->hack_status != 2) {
        app = GetApp();
        screen_height = app->game->renderer->GetHeight();
        GetApp()->game->level->hints->Show((Prop *)"You have hidden from the", 20, (short)((screen_height >> 1) - 20),
                                           15, 16, 1);
        app2 = GetApp();
        screen_height_again = app2->game->renderer->GetHeight();
        GetApp()->game->level->hints->Show((Prop *)"SECURITY CAMERA.", 20, (short)((screen_height_again >> 1) - 5), 15,
                                           16, 1);
      }
      camera->alarm_raised.y = 0;
      return 1;
    }
  }
  return 0;
}

int SecurityCamera_EnterAlarmState(SecurityCamera *camera) {
  int hack_value;

  camera->state_timer = 50;
  camera->model->PauseAnimation(1, 0);
  if (camera->alarm_raised.y == 0) {
    hack_value = camera->alarm_raised.x;
    if (hack_value == 0 && camera->hack_status != 2) {
      camera->alarm_raised.y = 50;
    }
  }
  return 0;
}

int SecurityCamera_EnterAlertState(SecurityCamera *camera) {
  camera->sector_2 = GetApp()->game->FindSectorOfObject(camera);
  return 0;
}

int SecurityCamera_EnterCalmState(SecurityCamera *camera) {
  camera->model->ResumeAnimation(1, 0);
  if (camera->state_timer <= 0) {
    camera->state_timer = 25;
  }
  GetApp()->game->level->countdown_seconds = 0;
  return 0;
}

int SecurityCamera_EnterHitState(SecurityCamera *camera) {
  camera->TakeDamage(camera->pending_damage);
  camera->state_timer = 5;
  camera->model->PauseAnimation(1, 0);
  return 0;
}

int SecurityCamera_EnterShocked(SecurityCamera *camera) {
  Vec3 position;
  SecurityCamera *camera_object;

  camera_object = camera;
  GET_POSITION(camera_object, &position);
  GetApp()->game->level->effects->Add(27, &position, 1, camera);
  camera->model->PauseAnimation(1, 0);
  camera->model->PauseAnimation(1, 0);
  camera->state_timer = GetApp()->game->level->values->unknown_8e;
  return 0;
}

int SecurityCamera::HandleMessage(EntityMessage *event, int) {
  CameraStateMachine *machine;
  short damage;
  int state_id;

  switch (*(unsigned char *)&event->kind) {
  case 17:
  case 54:
    if (health <= 0) {
      is_dead = 1;
      was_hit = 0;
    } else {
      was_hit = 1;
      if (event->data == NULL) {
        damage = 15;
      } else {
        damage = event->data->amount;
      }
      pending_damage = damage;
      switch (event->sender->type) {
      case 4:
        if (AT(unsigned char, event->sender, 329) != hack_status) {
          machine = state_machine;
          state_id = 6;
          CameraStateMachine_ForceState(machine, state_id);
        }
        break;
      case 0:
        if (hack_status == 2) {
          break;
        }
        if (player_2->inventory.has_machine_buster != 0) {
          pending_damage = GetApp()->game->level->values->unknown_d4 + *(unsigned short *)&pending_damage;
        }
        CameraStateMachine_ForceState(state_machine, 6);
        player_2->security_camera = this;
        break;
      }
    }
    break;
  case 18:
    if (is_dead != 0) {
      return 0;
    }
    if (event->sender->type == 0) {
      player_2->security_camera = this;
    }
    is_stunned = 1;
    machine = state_machine;
    if (machine->current_state->state_id == 5) {
      return 0;
    }
    state_id = 5;
    CameraStateMachine_ForceState(machine, state_id);
    break;
  }
  return 0;
}

void SecurityCamera::LoadAnimations() {
  String *names;
  int source[3];
  String *new_name;
  unsigned int index;
  String *name;
  String *old_name;

  new_name = (String *)operator new(4);
  if (new_name != NULL) {
    new_name->data = NULL;
    source[1] = (int)"securitycamera.a3d";
    source[2] = 0;
    *source = (int)"securitycamera.a3d";
    new_name->AssignLimited((ImageSource *)source, 0);
    if (source[2] != 0) {
      operator delete[]((void *)source[1]);
    }
  }
  names = new_name;
  index = 0;
  do {
    name = (String *)*(int *)((int)&names + index * 4);
    if (name == NULL) {
      name = names;
    }
    model->AddAnimationName(name);
    old_name = (String *)*(int *)((int)&names + index * 4);
    if (old_name != NULL) {
      String_Destroy(old_name, 1);
      *(int *)((int)&names + index * 4) = 0;
    }
    index = (index + 1) & 255;
  } while (index < 1);
}

int SecurityCamera_PlayAnimation(SecurityCamera *camera) {
  camera->model->ResumeAnimation(1, 0);
  return 0;
}

int SecurityCamera::Render() {
  BrewHelpers *helpers;
  App *app;
  App *app2;

  helpers = (BrewHelpers *)GET_HELPER();
  if (is_dead == 0) {
    app = helpers->GetAppInstance();
    app->game->renderer->DrawScaledModel(model, 1);
  } else if (base_model != NULL) {
    app2 = helpers->GetAppInstance();
    app2->game->renderer->DrawScaledModel(base_model, 1);
  }
  if (is_stunned != 0 && is_dead == 0) {
    if (has_action_text != 0) {
      GetApp()->game->level->hints->Show((Prop *)((char *)((int)this + 496)), hint_x, hint_y, 1, 16, 0);
    }
    if ((int)this != -536) {
      GetApp()->game->level->hints->Show((Prop *)((char *)((int)this + 536)), (short)(AT(int, this, 592) - 15),
                                         (short)(AT(int, this, 596) - 20), 1, 13, 0);
    }
  }
  return 0;
}

int SecurityCamera::Reset() {
  alarm_raised.z = 180;
  alarm_raised.y = 0;
  target = NULL;
  alarm_raised.x = 0;
  is_stunned = 0;
  unknown_3a4 = 0;
  if (is_dead == 0) {
    CameraStateMachine_ForceState(state_machine, is_dead);
  }
  return 0;
}

int SecurityCamera::ResetAlarm(int unused_status, int unused_flag) {
  state_timer = 100;
  CameraStateMachine_ForceState(state_machine, 0);
  sees_target = 0;
  alarm_raised.x = 0;
  alarm_raised.y = 0;
  alarm_raised.z = 180;
  ((SecurityBot *)bot)->alarm_countdown = 60;
  return 0;
}

SecurityCamera *SecurityCamera::SetState(int state_id) {
  if (state_id >= 10) {
    return this;
  }
  if (state_id >= 0) {
    return CameraStateMachine_ForceState(state_machine, state_id);
  }
  return this;
}

void Entity::SecurityCameraSetTargetName(char *name) {
  unsigned int length;
  char *copy;
  char *none_copy;

  if (AT(char *, this, 912) != NULL) {
    operator delete((void *)(int)AT(char *, this, 912));
    AT(char *, this, 912) = NULL;
  }
  length = STRLEN(name) & 255;
  if (length > 1) {
    copy = (char *)operator new[](length);
    AT(char *, this, 912) = copy;
    STRCPY(copy, name);
  } else {
    none_copy = (char *)operator new[](6);
    AT(char *, this, 912) = none_copy;
    STRCPY(none_copy, "none");
  }
  if (STRCMP(AT(char *, this, 912), "undefined") == 0 && AT(char *, this, 912) != NULL) {
    operator delete((void *)(int)AT(char *, this, 912));
    AT(char *, this, 912) = NULL;
  }
}

int SecurityCamera_ShouldStandDown(SecurityCamera *camera) {
  SecurityBot *bot;
  int is_bot_disabled;

  if (camera->alarm_raised.y == 0) {
    if (Entity_CountDownStateTimer(camera) != 0 && camera->alarm_raised.z == 0) {
    stand_down:;
      camera->sees_target = 0;
      return 1;
    }
    bot = (SecurityBot *)camera->bot;
    if (bot != NULL) {
      if (bot->is_waiting != 0) {
        goto stand_down;
      }
      if (camera->alarm_raised.z != 180 && bot->hack_status == 2) {
        is_bot_disabled = bot->is_dead;
        if (is_bot_disabled == 0) {
          camera->ResetAlarm(bot->hack_status, 0);
          return 1;
        }
      }
    }
  }
  return 0;
}

int SecurityCamera_Sweep(Turret *camera) {
  int angle;
  int sweep;

  angle = camera->angle % 360;
  camera->angle = angle;
  camera->model->SetYaw2((CameraNode *)((camera->unknown_354 + angle + 90) << 16));
  sweep = angle - 90;
  if (camera->hover_direction == 1) {
    if (sweep < 150) {
      sweep += 5;
    } else {
      camera->hover_direction = -1;
    }
  } else if (camera->hover_direction == -1) {
    if (sweep > 30) {
      sweep -= 5;
    } else {
      camera->hover_direction = 1;
    }
  }
  camera->angle = sweep + 90;
  return 1;
}

int SecurityCamera::Update(BaseEngine *engine) {
  int is_active;

  bot = (Bot6 *)GetApp()->game->FindEntityByName(owner_name);
  is_active = GetApp()->game->IsEntityInWater(this);
  this->is_active = is_active;
  is_active_2 = is_active;
  if (is_active == 0 || is_dead != 0) {
    return 0;
  }
  state_id_2 = *(signed char *)&state_machine->current_state->state_id;
  is_in_reach = CanSeePlayer();
  CameraStateMachine_Update(state_machine, engine);
  if (hack_status != 2) {
    light_model->SetYaw3(0);
  } else {
    light_model->SetYaw3(1);
    if (target != NULL && (int)target == (int)player_2) {
      target = NULL;
    }
  }
  light_model->Update(0, 1);
  HackableUpdate();
  return 0;
}

int SecurityCamera_Update2(SecurityCamera *camera) {
  unsigned char allegiance;
  int frame;
  unsigned char sweeps;

  if (camera->alarm_raised.y == 0 && camera->alarm_raised.z > 0 && camera->alarm_raised.z < 180) {
    if (camera->bot->unknown_78 == 0) {
      if (camera->bot->unknown_149 == 2) {
        allegiance = *(signed char *)&camera->hack_status;
        if (allegiance != 0) {
          goto animate;
        }
      } else {
        goto animate;
      }
    }
    camera->CallSecurityBot(0);
  }
animate:;
  frame = camera->model->GetCurrentFrame(1, 0);
  if (frame == 45 || frame == 90) {
    sweeps = *(signed char *)&camera->sweep_count;
    camera->sweep_count = (signed char)(sweeps + 1);
    if ((unsigned int)((sweeps + 1) & 255) <= 5) {
      camera->model->PauseAnimation(1, 0);
    } else {
      camera->model->ResumeAnimation(1, 0);
      camera->sweep_count = 0;
    }
  }
  camera->AimAtTarget();
  return 0;
}

int SecurityCamera_UpdateAlarm(SecurityCamera *camera) {
  App *app;
  App *app2;
  App *app3;

  if (camera->alarm_raised.y > 0) {
    camera->alarm_raised.y--;
  }
  if (camera->alarm_raised.y == 1) {
    GetApp()->game->level->show_countdown = 1;
    camera->alarm_raised.y = 0;
    camera->alarm_raised.x = 1;
    camera->CallSecurityBot(0);
    camera->alarm_raised.z = 180;
    camera->unknown_3a4 = 1;
  }
  if (camera->hack_status != 2) {
    app = GetApp();
    app->game->sound->Play(7);
  }
  if (camera->alarm_raised.y == 10) {
    if (camera->hack_status == 0 || camera->hack_status == 3) {
      app3 = GetApp();
      app3->game->sound->Play(72);
    } else if (camera->hack_status == 2) {
      app2 = GetApp();
      app2->game->sound->Play(73);
    }
  }
  return 0;
}

int SecurityCamera_UpdateAlarm2(SecurityCamera *camera) {
  CameraStateMachine *state_machine;

  if (camera->hack_status == 4) {
    state_machine = camera->state_machine;
    CameraStateMachine_ForceState(state_machine, 2);
  }
  return 0;
}

int SecurityCamera_UpdateDestroyedState(SecurityCamera *camera) {
  SecurityCamera *self_camera;

  if (camera->is_dead != 0 && camera->base_model == NULL) {
    if (camera->model != NULL) {
      delete camera->model;
      camera->model = NULL;
    }
    if (camera->light_model != NULL) {
      delete camera->light_model;
      camera->light_model = NULL;
    }
    self_camera = camera;
    self_camera->CreateBaseModel();
  }
  if (Entity_CountDownStateTimer(camera) != 0) {
    camera->is_dead = 1;
  }
  camera->is_hidden = 0;
  if (((SecurityBot *)camera->bot)->is_dead != 0) {
    GetApp()->game->level->show_countdown = 0;
  }
  return 0;
}

int SecurityCamera::UpdateFloorHeight() {}

int SecurityCamera::UpdatePromptText() {
  has_action_text = 0;
  has_label_text = 0;
  STRCPY(((char *)((int)this + 496)), table_58);
  STRCPY(((char *)((int)this + 536)), table_58);
  if (is_stunned != 0) {
    has_action_text = 1;
    has_label_text = 1;
    STRCPY(((char *)((int)this + 496)), "Hack (0)");
    STRCPY(((char *)((int)this + 536)), " Security Camera");
  } else if (hack_status == 2) {
    has_action_text = 0;
    has_label_text = 0;
    STRCPY(((char *)((int)this + 496)), table_58);
    STRCPY(((char *)((int)this + 536)), table_58);
  }
  if (is_in_reach == 0) {
    has_action_text = 0;
    has_label_text = 0;
    STRCPY(((char *)((int)this + 496)), table_58);
    return STRCPY(((char *)((int)this + 536)), table_58);
  }
  return is_in_reach;
}

int SecurityCamera::UpdateLightColour() {
  AnimatedModel *model;
  int frame;

  is_hidden = 1;
  model = this->model;
  if (hack_status == 2) {
    model->SetCurrentFrame(1);
    is_hidden = 0;
    RETURN_NOTHING;
  }
  if (is_stunned != 0) {
    frame = 2;
  } else {
    frame = 1;
  }
  model->SetCurrentFrame(frame);
}

SecurityCamera::~SecurityCamera() {
  unsigned int index;
  Slot18 *slot;
  DoomedState *state;
  DoomedState *doomed_state;

  if (state_machine != NULL) {
    VCALL(state_machine, CAMERA_DESTROY)(state_machine, 1);
    state_machine = NULL;
  }
  index = 0;
  do {
    slot = (Slot18 *)((int)this + index * 4);
    state = slot->doomed_state;
    if (state != NULL) {
      doomed_state = state;
      VCALL(doomed_state, OBJECT_DESTROY)(doomed_state, 1);
      slot->doomed_state = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 10);
  if (owner_name != NULL) {
    operator delete((void *)(int)owner_name);
    owner_name = NULL;
  }
  if (model != NULL) {
    delete model;
    model = NULL;
  }
  if (base_model != NULL) {
    delete base_model;
    base_model = NULL;
  }
}

int CreateSecurityBotWreck(SecurityBot *camera) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int axis[2];
    int name_string;
  } together;
  auto &axis = together.axis;
  auto &name_string = together.name_string;
#else
  int name_string;
  int axis[2];
#endif
  int name_data;

  camera->is_shot_down = 0;
  if (camera->camera != NULL) {
    camera->camera = NULL;
  }
  if (camera->target != NULL) {
    camera->target = NULL;
  }
  if (camera->is_dead != 0 && camera->wreck_model == NULL) {
    camera->wreck_model = new AnimatedModel(GetApp()->game->engine);
    *axis = 0x10000;
    axis[1] = 0;
    name_string = 0;
    ((AnimatedModel *)camera->wreck_model)->SetRight((Vec3 *)axis);
    *axis = 0;
    axis[1] = 0;
    name_string = 0x10000;
    ((AnimatedModel *)camera->wreck_model)->SetForward((Vec3 *)axis);
    *axis = 0;
    axis[1] = 0x10000;
    name_string = 0;
    ((AnimatedModel *)camera->wreck_model)->SetUp((Vec3 *)axis);
    camera->wreck_model->Load("securitybot_idle.m3d");
    ((Vec3 *)&camera->wreck_model->position)->Copy2((Vec3 *)((int)camera + 804));
    camera->wreck_model->rotation.Copy2((Vec3 *)((int)camera + 816));
    String_CreateWithLength((String *)&name_string, "securitybot_non_in_place.a3d", NULL);
    ((AnimatedModel *)camera->wreck_model)->AddAnimationName((String *)&name_string);
    name_data = name_string;
    FREE(name_data);
    ((AnimatedModel *)camera->wreck_model)->PlayAnimationSlot(2, 0);
    camera->wreck_model->Update(0, 1);
    ((AnimatedModel *)camera->wreck_model)->SetKeyEventValue(camera->wreck_model->GetFrameCount(1, 0), 0, 0);
    camera->wreck_model->Update(0, 1);
    camera->wreck_model->PauseAnimation(1, 0);
  }
  return 0;
}
