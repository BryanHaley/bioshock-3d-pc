// The security turrets.

#include "bioshock.h"

Turret *Turret_Create(Turret *turret, char *name) {
  if (turret == NULL) {
    turret = (Turret *)operator_new(920);
    if (turret == NULL) {
      turret = NULL;
      return turret;
    }
  }
  Machine_Create((Machine *)turret, name);
  turret->turret = turret;
  turret->unknown_320 = 0;
  turret->unknown_350 = 0;
  turret->methods = (int)Turret_methods;
  turret->is_moving = 0;
  turret->radius = 0x20000;
  turret->is_active_2 = 0;
  turret->unknown_14a = 3;
  turret->health = 100;
  turret->hack_status = 0;
  turret->unknown_148 = 1;
  turret->unknown_2e8 = 0;
  turret->unknown_390 = 0;
  turret->player = turret->player_view;
  turret->unknown_15c = 0;
  turret->pending_damage = 15;
  turret->unknown_38c = 0;
  turret->blast_model = NULL;
  return turret;
}

int Turret_CreateBlastModel(Turret *turret) {
  Model *model;

  model = Model_Create(NULL, GetApp()->game->engine);
  turret->blast_model = model;
  Model_Load((ModelView *)model, "turret_blast.m3d");
  VCALL(turret->blast_model, MODEL_SET_SCALE)(turret->blast_model, 0, 0, 0);
  Vec3_Copy((Vec3 *)&turret->blast_model->position, (Vec3 *)&turret->model->position);
  VCALL(turret->blast_model, MODEL_UPDATE)(turret->blast_model, 0, 1);
  return 7;
}

void Turret_CreateStateMachine(Turret *turret) {
  TurretState **state_table;
  TurretStateMachine *machine;
  TurretState *state;
  unsigned int index;
  int idle_state;
  TurretState *hit_state;
  HitHandlers *hit_handlers;
  TurretState *alert_state;
  AlertHandlers *alert_handlers;
  HackState *hack_state;
  HackHandlers *hack_handlers;
  HackedState *hacked_state;
  HackedHandlers *hacked_handlers;
  int destroyed_state;
  int attack_state;
  LastLink *last_link;

  state_table = &turret->turret_state;
  machine = (TurretStateMachine *)operator_new(20);
  if (machine != NULL) {
    machine->unknown_0 = (int)TurretStateMachine_methods;
    machine->turret = turret;
    machine->current_state = NULL;
    machine->states = (int)state_table;
    machine->previous_state = NULL;
  }
  turret->state_machine = machine;
  index = 0;
  do {
    state = (TurretState *)operator_new(188);
    if (state != NULL) {
      state->methods = (int)TurretState_methods;
      state->state_id = (signed char)index;
      state->turret = turret;
      state->transition_count = 0;
    }
    *(int *)((int)turret + index * 4 + 876) = (int)state;
    index = (index + 1) & 255;
  } while (index < 7);
  idle_state = (int)turret->turret_state;
  AT(int, idle_state, 8) = (int)Turret_EnterIdleState;
  AT(int, idle_state, 12) = (int)Turret_UpdateIdle;
  AT(int, idle_state, 16) = (int)Machine_LeaveState;
  hit_state = turret->turret_state_2;
  hit_state->enter = Turret_EnterAlertState;
  hit_handlers = (HitHandlers *)&hit_state->update;
  hit_handlers->unknown_0 = (int)Turret_UpdateHit;
  hit_handlers->unknown_4 = (int)Machine_LeaveState;
  alert_state = turret->turret_state_4;
  alert_state->enter = Turret_Alert;
  alert_handlers = (AlertHandlers *)&alert_state->update;
  alert_handlers->unknown_0 = (int)Turret_Attack;
  alert_handlers->unknown_4 = (int)Machine_LeaveState;
  hack_state = turret->hack_state;
  hack_state->unknown_8 = (int)Turret_EnterShocked;
  hack_handlers = (HackHandlers *)((int)hack_state + 12);
  hack_handlers->unknown_0 = (int)Turret_UpdateAnimation;
  hack_handlers->unknown_4 = (int)Machine_LeaveState;
  hacked_state = turret->hacked_state;
  hacked_state->unknown_8 = (int)Enemy_CatchFire;
  hacked_handlers = (HackedHandlers *)((int)hacked_state + 12);
  hacked_handlers->unknown_0 = (int)Turret_UpdateBurningState;
  hacked_handlers->unknown_4 = (int)Machine_LeaveState;
  destroyed_state = (int)turret->turret_state_5;
  AT(int, destroyed_state, 8) = (int)Turret_EnterDestroyed;
  AT(int, destroyed_state, 12) = (int)Enemy_NotifyIfDead;
  AT(int, destroyed_state, 16) = (int)Turret_LeaveDestroyed;
  attack_state = (int)turret->turret_state_3;
  AT(int, attack_state, 8) = (int)Turret_EnterAttack;
  AT(int, attack_state, 12) = (int)SecurityCamera_Sweep;
  AT(int, attack_state, 16) = (int)Turret_LeaveAttack;
  TurretState_AddTransition(turret->turret_state_2, (int)Entity_CountDownStateTimer, turret->turret_state);
  TurretState_AddTransition(turret->turret_state, (int)Turret_IsActive, turret->turret_state_3);
  TurretState_AddTransition(turret->turret_state_3, (int)Turret_CanSeeTarget, turret->turret_state_4);
  TurretState_AddTransition(turret->turret_state_4, (int)Enemy_HasLostTarget, turret->turret_state_3);
  TurretState_AddTransition(turret->turret_state_5, (int)Entity_CountDownStateTimer, turret->turret_state_4);
  last_link = (LastLink *)&turret->turret_state_3;
  TurretState_AddTransition(last_link->turret_state_2, (int)Entity_IsHackFinished, last_link->turret_state);
}

int Turret_Alert(Turret *turret) {
  App *app;
  unsigned char allegiance;
  App *app2;
  int screen_height;
  App *app3;
  int screen_height_again;

  app = GetApp();
  VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 24);
  AnimatedModel_PlayAnimationSlot(turret->model, 0, 1);
  turret->unknown_188 = 6;
  if (GetApp()->game->level_number == 3) {
    allegiance = *(signed char *)&turret->hack_status;
    if (allegiance == 0) {
      app2 = GetApp();
      screen_height = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer);
      HintText_Show(GetApp()->game->level->hints, "HACK the TURRET", 7, (short)((screen_height >> 1) + 30), 15, 16, 1);
      app3 = GetApp();
      screen_height_again = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
      HintText_Show(GetApp()->game->level->hints, "to make it your ally.", 7, (short)((screen_height_again >> 1) + 50),
                    15, 16, 1);
    }
  }
  return 0;
}

int Turret_Attack(DeviceObject *turret) {
  unsigned short delay;
  int shot_count;

  if (turret->burst_delay != 0) {
    delay = *(short *)&turret->burst_delay;
    *(short *)&turret->burst_delay = delay - 1;
  }
  if (turret->burst_delay == 0) {
    turret->shot_index = 1;
    shot_count = RandomFixedInRange(0x20000, 0x40000) >> 16;
    turret->burst_length = shot_count;
    *(short *)&turret->burst_delay = shot_count + 2;
  }
  if (turret->shot_index < turret->burst_length) {
    SecurityDevice_FireAtTarget(turret, turret->shot_index - 1);
    turret->shot_index = *(unsigned short *)&turret->shot_index + 1;
  }
  return 0;
}

int Turret_CanSeePlayer(Turret5 *turret) {
  int is_visible;

  is_visible = CollisionWorld_CanSeeEntity(GetApp()->game->level->collision, turret->offset, (Target3 *)turret);
  if (is_visible != 0) {
    return 1;
  }
  return 0;
}

int Turret_CheckDestroyed(Turret *turret) {
  if (turret->health > 0) {
    return 0;
  }
  turret->is_dead = 1;
  turret->unknown_308 = 0;
  if (turret->state_machine->current_state->state_id != 6) {
    TurretStateMachine_SetState(turret->state_machine, 6);
  }
  return 1;
}

int Turret_CopyRotationToBase(Turret4 *turret) {
  int yaw;
  int pitch;
  int roll;

  yaw = turret->unknown_140->unknown_ac;
  pitch = turret->unknown_140->unknown_b0;
  roll = turret->unknown_140->unknown_b4;
  turret->unknown_354 = yaw >> 16;
  turret->unknown_358 = pitch >> 16;
  turret->unknown_35c = roll >> 16;
  VCALL(turret->unknown_360, 36)(turret->unknown_360, yaw, pitch, roll);
  return 1;
}

int Turret_EnterAlertState(SecurityDeviceBase *turret) {
  turret->sector = Game_FindSectorOfObject(GetApp()->game, turret);
  return 0;
}

int Turret_EnterIdleState(SecurityDeviceBase *turret) {
  turret->sector = Game_FindSectorOfObject(GetApp()->game, turret);
  return 0;
}

int Turret_EnterShocked(Turret2 *turret) {
  Vec3 position;
  App *app;
  int screen_height;
  App *app2;
  int screen_height_again;
  Turret2 *turret_object;

  turret_object = turret;
  VCALL(turret_object, ENTITY_GET_POSITION)(&position, turret_object);
  position.y += 0x20000;
  Effects_Add(GetApp()->game->level->effects, 25, &position, 1, (OwnerObject *)turret);
  AnimatedModel_PauseAnimation(turret->animated_model, 1, 0);
  if (GetApp()->game->level_number == 3) {
    app = GetApp();
    screen_height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
    HintText_Show(GetApp()->game->level->hints, "HACK a SHOCKED machine", 20, (short)((screen_height >> 1) - 40), 15,
                  16, 1);
    app2 = GetApp();
    screen_height_again = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer);
    HintText_Show(GetApp()->game->level->hints, "while it is disabled", 20, (short)((screen_height_again >> 1) - 20),
                  15, 16, 1);
  }
  turret->unknown_154 = GetApp()->game->level->values->unknown_64;
  return 0;
}

// Reacts to messages sent to the turret: damage, being used and alerts.
int Turret_HandleMessage(Turret *turret, EntityMessage *message) {
  TurretStateMachine *machine;
  int state_id;
  Entity *attacker;
  Turret *self_turret;

  switch (*(unsigned char *)&message->kind) {
  case 54:
    if (message->data != NULL) {
      turret->pending_damage = message->data->amount;
    } else {
      turret->pending_damage = 15;
    }
    turret->player->turret_2 = turret;
    if (turret->hack_status == 2) {
      return 0;
    }
    Turret_TakeDamage(turret, turret->pending_damage);
    if (turret->health <= 0) {
      machine = turret->state_machine;
      state_id = 6;
      TurretStateMachine_SetState(machine, state_id);
    }
    break;
  case 18:
    if (turret->is_dead != 0 || turret->hack_status == 2) {
      return 0;
    }
    turret->player->turret_2 = turret;
    turret->is_stunned = 1;
    machine = turret->state_machine;
    if (machine->current_state->state_id == 5) {
      return 0;
    }
    state_id = 5;
    TurretStateMachine_SetState(machine, state_id);
    break;
  case 17:
    self_turret = turret;
    if (VCALL(self_turret, 52)(self_turret) != 0) {
      return 0;
    }
    turret->unknown_308 = 1;
    if (message->data != NULL) {
      turret->pending_damage = message->data->amount;
    } else {
      turret->pending_damage = 15;
    }
    attacker = message->sender;
    switch ((unsigned int)attacker->type) {
    case 4:
    case 6:
      if (attacker->unknown_149 == turret->hack_status) {
        return 0;
      }
      Turret_TakeDamage(turret, turret->pending_damage);
      break;
    case 0:
      turret->player->turret_2 = turret;
      if (turret->hack_status == 2) {
        return 0;
      }
      if (turret->player->unknown_180 != 0) {
        turret->pending_damage = GetApp()->game->level->values->unknown_d4 + *(unsigned short *)&turret->pending_damage;
      }
      Turret_TakeDamage(turret, turret->pending_damage);
      break;
    case 2:
      if (turret->hack_status != 2) {
        return 0;
      }
      turret->target = attacker;
      Turret_TakeDamage(turret, turret->pending_damage);
      break;
    default:
      if (turret->hack_status != 2) {
        return 0;
      }
      Turret_TakeDamage(turret, turret->pending_damage);
      break;
    }
    break;
  }
  return 0;
}

int Turret_Load(Turret *turret, AnyData *unused) {
  Vec3 axis;
  AnimatedModel *top_model;
  AnimatedModel *top_right_model;
  AnimatedModel *top_up_model;
  AnimatedModel *placed_model;
  Turret *self;
  Turret *self_again;

  turret->unknown_394 = 1;
  turret->model = AnimatedModel_Create(NULL, GetApp()->game->engine);
  turret->base_model = Model_Create(NULL, GetApp()->game->engine);
  if (turret->unknown_394 == 1 || turret->unknown_394 == 2) {
    AnimatedModel_Load(turret->model, "turret_top.m3d");
    Model_Load((ModelView *)turret->base_model, "turret_bottom.m3d");
  }
  top_model = turret->model;
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  Vec3_Copy(&top_model->right, &axis);
  top_right_model = turret->model;
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  Vec3_Copy(&top_right_model->forward, &axis);
  top_up_model = turret->model;
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  Vec3_Copy(&top_up_model->up, &axis);
  placed_model = turret->model;
  turret->position = (int)&placed_model->position;
  turret->facing = (int)&placed_model->forward;
  turret->right = (int)&placed_model->right;
  self = turret;
  VCALL(self, ENTITY_IS_HACKED)(self);
  AnimatedModel_PlayAnimationSlot(turret->model, 0, 1);
  VCALL(turret->base_model, MODEL_SET_SCALE)(turret->base_model, 0, 0, 0);
  Vec3_Copy((Vec3 *)&turret->base_model->position, (Vec3 *)&turret->model->position);
  VCALL(turret->base_model, MODEL_UPDATE)(turret->base_model, 0, 1);
  VCALL(turret->model, MODEL_UPDATE)(turret->model, 0, 1);
  self_again = turret;
  return VCALL(self_again, 48)(self_again);
}

void Turret_LoadAnimations(Turret *turret) {
  int animations[2];
  unsigned int index;
  String *animation;
  String *used;

  if (turret->unknown_394 == 1 || turret->unknown_394 == 2) {
    *animations = (int)String_CreateLimited2_2(NULL, "turret_top.a3d", NULL);
    animations[1] = (int)String_CreateWithText(NULL, "turret_distort.a3d", NULL);
  }
  index = 0;
  do {
    animation = (String *)animations[index];
    if (animation == NULL) {
      animation = (String *)*animations;
    }
    AnimatedModel_AddAnimationName(turret->model, animation);
    used = (String *)animations[index];
    if (used != NULL) {
      String_Destroy(used, 1);
      animations[index] = 0;
    }
    index = (index + 1) & 255;
  } while (index < 2);
}

int Turret_Render(Turret *turret) {
  int is_hint_on;
  App *app;
  App *app2;
  App *app3;

  if (turret->is_stunned != 0) {
    is_hint_on = turret->has_action_text;
    if (is_hint_on != 0) {
      HintText_Show(GetApp()->game->level->hints, turret->action_text, turret->unknown_250, turret->unknown_254, 1, 16,
                    0);
    }
  }
  if (turret->has_label_text != 0) {
    HintText_Show(GetApp()->game->level->hints, turret->label_text, (short)(AT(int, turret, 592) - 15),
                  (short)(AT(int, turret, 596) - 20), 1, 13, 0);
  }
  app = GetApp();
  VCALL(app->game->renderer, RENDERER_DRAW_MODEL)(app->game->renderer, turret->base_model, 1);
  if (turret->blast_model == NULL) {
    app2 = GetApp();
    VCALL(app2->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app2->game->renderer, turret->model, 1);
  } else if (turret->is_dead == 0) {
    app3 = GetApp();
    VCALL(app3->game->renderer, RENDERER_DRAW_MODEL)(app3->game->renderer, turret->blast_model, 1);
  }
  return 0;
}

int Turret_Reset(Turret *turret) {
  turret->unknown_2e8 = 0;
  TurretStateMachine_SetState(turret->state_machine, 0);
  turret->unknown_308 = 0;
  return 0;
}

Turret *Turret_SetState(Turret *turret, int state_id) {
  if (state_id >= 7) {
    return turret;
  }
  if (state_id >= 0) {
    return TurretStateMachine_SetState(turret->state_machine, state_id);
  }
  return turret;
}

int Turret_TakeDamage(Turret *turret, int amount) {
  int remaining;
  unsigned short damage;
  Turret *self_turret;

  damage = (short)amount;
  if (amount < 0) {
    damage = (short)-amount;
  }
  if (turret->health <= 0) {
    return 0;
  }
  remaining = turret->health - damage;
  turret->health = remaining;
  if ((short)remaining < 0) {
    turret->health = 0;
  }
  self_turret = turret;
  VCALL(self_turret, 52)(self_turret);
  return 1;
}

int Turret_Update(Turret *turret, Engine *engine) {
  Vec3 aim_offset;
  int is_in_water;

  is_in_water = Game_IsEntityInWater(GetApp()->game, (EntityView4 *)turret);
  turret->is_active = is_in_water;
  if (is_in_water == 0) {
    return 0;
  }
  turret->is_active_2 = 1;
  Vec3_Copy((Vec3 *)&turret->base_model->position, (Vec3 *)&turret->model->position);
  turret->unknown_24c = *(signed char *)&turret->state_machine->current_state->state_id;
  turret->is_in_reach = Enemy_CanSeePlayer((Watcher *)turret);
  aim_offset.x = turret->unknown_164;
  aim_offset.y = turret->unknown_168;
  aim_offset.z = turret->unknown_16c;
  aim_offset.y = (859 * (aim_offset.y >> 6) >> 10) * 64;
  Vec3_Copy(&turret->offset, &aim_offset);
  if (turret->is_dead != 0) {
    if (GetApp()->game->level->state != 5 &&
        Player_IsFacingTarget((PlayerView3 *)turret->player, (Target2 *)turret) != 0) {
      turret->player->turret = turret;
      Level_ChangeState(GetApp()->game->level, 5, 10);
    }
  } else {
    TurretStateMachine_Update(turret->state_machine, engine);
  }
  Hackable_Update((Target4 *)turret);
  VCALL(turret->base_model, MODEL_UPDATE)(turret->base_model, 0, 1);
  return 0;
}

int Turret_UpdateAnimation(Turret *turret) {
  AnimatedModel *model;

  if (turret->unknown_154 == 1) {
    model = turret->model;
    AnimatedModel_ResumeAnimation(model, turret->unknown_154, 0);
  }
  return 0;
}

void Turret_UpdateAnimation2(Turret *turret) {
  AnimatedModel *model;
  int animation;

  turret->is_hidden = 1;
  model = turret->model;
  if (turret->hack_status == 2) {
    AnimatedModel_SetCurrentFrame(model, 0);
    turret->is_hidden = 0;
    return;
  }
  if (turret->unknown_2e8 != 0) {
    animation = 1;
  } else {
    animation = 2;
  }
  AnimatedModel_SetCurrentFrame(model, animation);
}

int Turret_UpdateBurningState(Turret *turret) {
  int frame_value;
  unsigned int frame;
  Turret *self;

  frame_value = AnimatedModel_GetCurrentFrame((AnimatedModel *)turret->blast_model, 4, 0);
  turret->is_stunned = 0;
  frame = frame_value & 255;
  if (turret->blast_model == NULL) {
    self = turret;
    frame = VCALL(self, 56)(self) & 255;
    if (turret->blast_model == NULL) {
    finish:;
      turret->is_dead = 1;
      turret->unknown_2e8 = 0;
      turret->unknown_38c = 0;
      if (turret->model != NULL) {
        VCALL(turret->model, MODEL_DESTROY)(turret->model, 1);
        turret->model = NULL;
      }
      return 0;
    }
  }
  if (frame < 7) {
    VCALL(turret->blast_model, MODEL_UPDATE)(turret->blast_model, 0, 1);
    turret->unknown_38c--;
    return 0;
  }
  goto finish;
}

void Turret_UpdateFloorHeight(void) {}

void Turret_UpdatePromptText(Turret *turret) {
  turret->has_action_text = 0;
  turret->has_label_text = 0;
  STRCPY(turret->action_text, text_glow_m3d);
  STRCPY(turret->label_text, text_glow_m3d);
  if (turret->is_in_reach != 0 && turret->is_dead == 0) {
    STRCPY(turret->label_text, "Turret");
    turret->has_label_text = 1;
    if (turret->is_stunned != 0) {
      STRCPY(turret->action_text, "Hack (0)");
      turret->has_action_text = 1;
    }
  } else {
    STRCPY(turret->action_text, text_glow_m3d);
    STRCPY(turret->label_text, text_glow_m3d);
    turret->has_action_text = 0;
    turret->has_label_text = 0;
  }
}

// Hostile ones watch the player; hacked ones look for enemies to fight.
int Turret_UpdateTarget(Turret3 *turret) {
  int position[3];
  int has_target;
  int *target;
  int *found_target;
  int sees_target;
  Turret3 *turret_object;

  has_target = 0;
  target = NULL;
  turret_object = turret;
  VCALL(turret_object, ENTITY_GET_POSITION)(position, turret_object);
  if (turret->allegiance == 0 || turret->allegiance == 3) {
    if (turret->unknown_398 != 0) {
      sees_target = 0;
    } else {
      target = turret->player;
      has_target = 1;
    check_sight:;
      turret->sees_target = 0;
      if (has_target != 0) {
        turret->target = target;
        turret->sees_target = SecurityDevice_CanSeeTarget((Viewer *)turret, target);
      }
      sees_target = turret->sees_target;
    }
  } else {
    turret->unknown_398 = 0;
    found_target = turret->target;
    if (found_target == NULL) {
      found_target = (int *)SecurityDevice_FindEnemyTarget((Device3 *)turret, &turret->territory);
    }
    if (found_target != NULL) {
      has_target = 1;
      target = found_target;
    }
    goto check_sight;
  }
  return sees_target;
}

Quad *Turret_Destroy(Turret *turret, int free_memory) {
  unsigned int index;
  Slot22 *slot;
  TurretState *state;
  Quad *result;
  TurretState *state_copy;

  turret->methods = (int)Turret_methods;
  if (turret->state_machine != NULL) {
    VCALL(turret->state_machine, ENTITY_DESTROY)(turret->state_machine, 1);
    turret->state_machine = NULL;
  }
  index = 0;
  do {
    slot = (Slot22 *)((int)turret + index * 4);
    state = slot->turret_state;
    if (state != NULL) {
      state_copy = state;
      VCALL(state_copy, ENTITY_DESTROY)(state_copy, 1);
      slot->turret_state = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 7);
  if (turret->model != NULL) {
    VCALL(turret->model, MODEL_DESTROY)(turret->model, 1);
    turret->model = NULL;
  }
  if (turret->base_model != NULL) {
    VCALL(turret->base_model, MODEL_DESTROY)(turret->base_model, 1);
    turret->base_model = NULL;
  }
  if (turret->blast_model != NULL) {
    VCALL(turret->blast_model, MODEL_DESTROY)(turret->blast_model, 1);
    turret->blast_model = NULL;
  }
  result = Machine_Destroy((Machine *)turret, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)turret);
  }
  return result;
}

int SecurityDevice_CanSeeTarget(Viewer *device, int *target) {
  Vec3 position;
  Vec3 facing;
  Vec3 target_position;
  Vec3 target_heading;
  Vec3 eye_position;
  Vec3 to_target;
  int is_inside;
  Vec3 *facing_source;
  int facing_z;
  int to_x;
  CameraNode *angle;
  int distance;
  int *target_object;

  if (target == NULL) {
    device->sees_target = 0;
  } else {
    target_object = target;
    VCALL(target_object, ENTITY_GET_POSITION)(&position, target_object);
    if (position.x >= device->unknown_2c0 && position.x <= device->unknown_2cc && position.y >= device->unknown_2c4 &&
        position.y <= device->unknown_2d0 && position.z >= device->unknown_2c8 && position.z <= device->unknown_2d4) {
      is_inside = 1;
    } else {
      is_inside = 0;
    }
    if (is_inside != 0) {
      facing_source = device->facing_source;
      facing.x = facing_source->x;
      facing.y = facing_source->y;
      facing_z = facing_source->z;
      facing.y = 0;
      facing.z = facing_z;
      facing.x >>= 2;
      facing.z >>= 2;
      Vec3_Normalize(&facing);
      VCALL(device->target, ENTITY_GET_POSITION)(&target_position, device->target);
      Entity_GetFacing(&target_heading, (Entity *)device->target);
      eye_position.x = 0;
      eye_position.y = 0;
      eye_position.z = 0;
      eye_position.x = AnimatedModel_GetBone(device->animated_model, 2)->world_x;
      eye_position.y = AnimatedModel_GetBone(device->animated_model, 2)->world_y;
      eye_position.z = AnimatedModel_GetBone(device->animated_model, 2)->world_z;
      Vec3_Subtract(&to_target, &target_position, &eye_position);
      to_x = to_target.x;
      to_target.y = 0;
      to_target.x = to_x >> 2;
      to_target.z >>= 2;
      Vec3_Normalize(&to_target);
      angle = ArcCos((int)Vec3_Dot(&to_target, &facing));
      distance = MeasureFlatDistance(device, &eye_position, &target_position);
      if ((int)angle >> 16 <= 12 && (unsigned int)(distance - 11) < 109) {
        CollisionMap_HasLineOfSight((CollisionMap *)GetApp()->game->level->collision->tree, &eye_position,
                                    (Target3 *)device->target);
        device->sees_target = 1;
        return 1;
      }
    }
  }
  return 0;
}

void SecurityDevice_ChooseTarget(Enemy2 *device) {
  Entity *target;
  int value;
  Entity *other;
  Entity *found_target;

  if (device->unknown_149 == 2) {
    target = device->player->unknown_254;
    if (target != NULL) {
      value = target->id;
      other = (Entity *)device->other;
      if ((unsigned int)value == (int)other) {
        SecurityDevice_LoseTarget(device, (unsigned int)value, other);
        return;
      }
      device->target = target;
      value = target->type;
      if ((unsigned int)value < 22) {
        other = target->is_dead;
        if (other == NULL) {
          goto done;
        }
      }
      if ((unsigned int)value == 32) {
        found_target = target->found_target;
        if (found_target->is_dead != NULL) {
          return;
        }
      } else {
        found_target = target->is_dead;
        if (found_target != NULL) {
          SecurityDevice_LoseTarget(device, (unsigned int)value, other);
          return;
        }
      }
      device->target = found_target;
    } else {
      goto search;
    }
  } else {
  search:;
    found_target = SecurityDevice_FindEnemyTarget((Device3 *)device, &device->territory);
    device->target = found_target;
  }
done:;
}

int SecurityDevice_EnterSparking(Device2 *device) {
  Vec3 position;
  Device2 *device_object;

  AnimatedModel_PauseAnimation(device->animated_model, 1, 0);
  if (device->unknown_380 == 0) {
    device_object = device;
    VCALL(device_object, 56)(device_object);
    position.x = AnimatedModel_GetBone(device->animated_model, 0)->world_x;
    position.y = AnimatedModel_GetBone(device->animated_model, 0)->world_y;
    position.z = AnimatedModel_GetBone(device->animated_model, 0)->world_z;
    Effects_Add(GetApp()->game->level->effects, 29, &position, 30, NULL);
  }
  device->unknown_154 = 25;
  return 0;
}

// Looks for an enemy in view that a hacked turret or bot can attack.
Entity *SecurityDevice_FindEnemyTarget(Device3 *device, Territory *territory) {
  int bounds[6];
  int sight_corners[24];
  ViewBox view_box;
  int box_corners[24];
  Vec3 target_position;
  Vec3 own_position;
  Vec3 eye_position;
  int corner[3];
  unsigned int index;
  EntityEntry *entry;
  Entity *entity;
  unsigned char entity_type;
  signed char skip;
  int splicer_state;
  unsigned char device_kind;
  int has_health;
  int is_alive;
  Vec3 *eye_source;
  int bounds_min_y;
  int bounds_min_z;
  int bounds_max_x;
  int bounds_max_y;
  int bounds_max_z;
  int own_y;
  int eye_z;
  int base_y;
  int eye_x;
  int base_z;
  int top_y;
  int min_z;
  int min_y;
  int box_min_z;
  int max_x;
  int max_y;
  int max_z;
  Entity *target;
  Entity *candidate;

  Array_Construct((int)sight_corners, (int)&sight_corners[24], 12, (int)Vec3_Create);
  *bounds = territory->bounds;
  bounds[1] = territory->unknown_64;
  bounds[2] = territory->unknown_68;
  bounds[3] = territory->unknown_6c;
  bounds[4] = territory->unknown_70;
  bounds[5] = territory->unknown_74;
  BoundingBox_BuildCorners((BoundingBox *)sight_corners);
  index = 0;
  while (*(unsigned int *)&GetApp()->game->pending_sector_list.count > index) {
    entry = (EntityEntry *)&GetApp()->game->pending_sector_list.items[index];
    entity = entry->entity;
    if (entity == NULL) {
      break;
    }
    entity_type = *(signed char *)&entity->type;
    skip = entity->id >= device->unknown_6;
    if (entity->id != device->unknown_6) {
      skip = (unsigned int)(entity_type - 2) >= 15;
    }
    if (!skip) {
      if (entity_type == 4 || entity_type == 6) {
        if (entity->unknown_149 != device->unknown_149) {
          device_kind = device->device_kind;
          if (device_kind != 3) {
          check_entity:;
            if (entity->is_dead == NULL && entity->is_active_2 != 0) {
              has_health = entity->is_solid;
              if (has_health != 0) {
                is_alive = entity->is_active;
                if (is_alive != 0) {
                  Array_Construct((int)box_corners, (int)&box_corners[24], 12, (int)Vec3_Create);
                  candidate = entity;
                  VCALL(candidate, ENTITY_GET_POSITION)(&target_position, candidate);
                  VCALL(device->unknown_144, 28)(&own_position, device->unknown_144);
                  eye_source = device->eye_source;
                  eye_position.x = eye_source->x;
                  eye_position.y = eye_source->y;
                  eye_position.z = eye_source->z;
                  if (device->unknown_4 == 5) {
                    eye_position.x = AnimatedModel_GetBone(device->animated_model, 2)->world_x;
                    eye_position.y = AnimatedModel_GetBone(device->animated_model, 2)->world_y;
                    eye_position.z = AnimatedModel_GetBone(device->animated_model, 2)->world_z;
                  }
                  if (*bounds == 0) {
                    bounds_min_y = bounds[1];
                    if (bounds_min_y == 0) {
                      bounds_min_z = bounds[2];
                      if (bounds_min_z == 0) {
                        bounds_max_x = bounds[3];
                        if (bounds_max_x == 0) {
                          bounds_max_y = bounds[4];
                          if (bounds_max_y == 0) {
                            bounds_max_z = bounds[5];
                            if (bounds_max_z == 0) {
                              own_y = own_position.y;
                              eye_z = eye_position.z;
                              *corner = eye_position.x - 0x640000;
                              corner[1] = own_y - 0x30000;
                              corner[2] = eye_z - 0x640000;
                              Vec3_Copy(&device->box_min, (Vec3 *)corner);
                              base_y = own_position.y;
                              eye_x = eye_position.x;
                              base_z = eye_position.z;
                              if (entity_type == 5) {
                                top_y = base_y + 0x190000;
                              } else {
                                top_y = base_y + 0x140000;
                              }
                              *corner = eye_x + 0x640000;
                              corner[1] = top_y;
                              corner[2] = base_z + 0x640000;
                              Vec3_Copy(&device->box_max, (Vec3 *)corner);
                              min_z = device->box_min.z;
                              if (device->box_max.z < min_z) {
                                device->box_min.z = device->box_max.z;
                                device->box_max.z = min_z;
                              }
                              min_y = device->box_min.y;
                              box_min_z = device->box_min.z;
                              max_x = device->box_max.x;
                              max_y = device->box_max.y;
                              max_z = device->box_max.z;
                              view_box.unknown_0 = device->box_min.x;
                              view_box.min_y = min_y;
                              view_box.box_min_z = box_min_z;
                              view_box.max_x = max_x;
                              view_box.max_y = max_y;
                              view_box.max_z = max_z;
                            } else {
                              goto use_view_box;
                            }
                          } else {
                            goto use_view_box;
                          }
                        } else {
                          goto use_view_box;
                        }
                      } else {
                        goto use_view_box;
                      }
                    } else {
                      goto use_view_box;
                    }
                  } else {
                  use_view_box:;
                    view_box.unknown_0 = device->unknown_2c0;
                    view_box.min_y = device->unknown_2c4;
                    view_box.box_min_z = device->unknown_2c8;
                    view_box.max_x = device->unknown_2cc;
                    view_box.max_y = device->unknown_2d0;
                    view_box.max_z = device->unknown_2d4;
                  }
                  BoundingBox_BuildCorners((BoundingBox *)box_corners);
                  CollisionMap_GetDistance((CollisionMap *)GetApp()->game->level->collision->tree, &eye_position,
                                           &target_position);
                  if (target_position.x >= view_box.unknown_0 && target_position.x <= view_box.max_x &&
                      target_position.y >= view_box.min_y && target_position.y <= view_box.max_y &&
                      target_position.z >= view_box.box_min_z && target_position.z <= view_box.max_z &&
                      CollisionMap_HasLineOfSight((CollisionMap *)GetApp()->game->level->collision->tree, &eye_position,
                                                  (Target3 *)entity) != 0) {
                    device->target = entity;
                    BoundingBox_Destroy((BoundingBox *)box_corners, 0);
                    break;
                  }
                  BoundingBox_Destroy((BoundingBox *)box_corners, 0);
                  index++;
                  continue;
                }
                index++;
                continue;
              }
              index++;
              continue;
            }
            index++;
            continue;
          }
          index++;
          continue;
        }
        index++;
        continue;
      }
      switch (entity_type) {
      case 2:
        splicer_state = entity->is_hidden;
        if (splicer_state == 0) {
          index++;
          continue;
        }
      default:
        goto check_entity;
      case 5:
      case 8:
        index++;
        continue;
      }
      break;
    }
    index++;
  }
  target = device->target;
  BoundingBox_Destroy((BoundingBox *)sight_corners, 0);
  return target;
}

// Fires one shot at the current target and damages whatever it hits.
void SecurityDevice_FireAtTarget(DeviceObject *device, int spread) {
  Vec3 muzzle;
  Vec3 aim_point;
  int temp_z;
  int temp[2];
  Vec3 direction;
  int has_health;
  CameraNode *spread_seed;
  int random_x;
  int spread_x;
  int random_z;
  int spread_z;
  Entity *target;
  int *target_methods;
  unsigned char target_type;
  unsigned char own_type;
  int aim_y;
  TraceHit *hit;
  ShotPosition **shot_position;
  BrewHelpers *helpers;
  App *app;
  int facing_x;
  int facing_z;
  ShotPosition *muzzle_x;
  MuzzleZ *muzzle_z;
  Effects *effects;
  App *app2;
  int reach;
  int scale;
  int effect_id;
  unsigned char victim_type;
  App *(*get_app)();
  BrewHelpers *helpers2;
  int messages;
  Entity *receiver;
  short damage;
  DeviceObject *device_object;
  DeviceObject *device_object2;
  DeviceObject *device_object3;

  if (device->target->is_dead == NULL && device->target->is_solid != 0) {
    has_health = device->target->is_active;
    if (has_health != 0) {
      device->unknown_308 = 1;
      device_object = device;
      VCALL(device_object, 28)(&muzzle, device_object);
      spread_seed = (CameraNode *)(60 * spread * 0x10000);
      device->unknown_2e0 = 1;
      device->unknown_2dc = 0;
      random_x = (int)FixedSin(spread_seed);
      spread_x = random_x * 8 - random_x;
      random_z = (int)FixedSin(spread_seed);
      spread_z = random_z * 8 - random_z;
      muzzle.y += 0x40000;
      target = device->target;
      target_methods = target->methods;
      if (spread == 0) {
        spread_x = 0;
        spread_z = 0;
      }
      ((Function)(target_methods[7] + (int)target_methods))(temp, target);
      Vec3_Copy(&aim_point, (Vec3 *)temp);
      aim_point.x += spread_x;
      aim_point.z += spread_z;
      Vec3_Copy(&device->offset, &muzzle);
      Vec3_Copy(&device->offset_2, &aim_point);
      target_type = *(signed char *)&device->target->type;
      own_type = device->own_type;
      if (target_type == 2) {
        Entity_GetFacing((Vec3 *)temp, device->target);
        aim_point.x += ((*temp >> 6) * 1024 >> 10) * 64;
        Entity_GetFacing((Vec3 *)temp, device->target);
        aim_point.z += ((temp_z >> 6) * 1024 >> 10) * 64;
      }
      if (target_type == 5) {
        aim_y = aim_point.y;
        aim_point.y = aim_y + 0x40000;
      }
      hit = CollisionMap_TraceShot((CollisionMap *)GetApp()->game->level->collision->tree, &muzzle, &aim_point,
                                   (Entity *)device, 0);
      shot_position = &device->shot_position;
      helpers = GET_HELPER();
      if (device->unknown_14a == 3) {
        app = helpers->GetAppInstance();
        VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 46);
        facing_x = device->unknown_6c->unknown_0;
        facing_z = device->unknown_6c->unknown_8;
        Entity_GetFacing((Vec3 *)temp, (Entity *)device);
        device_object2 = device;
        VCALL(device_object2, 28)(&direction, device_object2);
        Vec3_Copy((Vec3 *)shot_position, &direction);
        muzzle_x = &device->shot_position[(facing_x >> 6) * 7168 >> 10];
        device->shot_position = muzzle_x;
        muzzle_z = &device->muzzle_z[(facing_z >> 6) * 7168 >> 10];
        device->muzzle_z = muzzle_z;
        device->shot_position = &muzzle_x[(*temp >> 6) * 1280 >> 10];
        device->muzzle_z = &muzzle_z[(temp_z >> 6) * 1280 >> 10];
        device->unknown_180 += 0xa0000;
        effects = GetApp()->game->level->effects;
        effect_id = 12;
      } else {
        app2 = helpers->GetAppInstance();
        VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 47);
        device_object3 = device;
        VCALL(device_object3, 28)(temp, device_object3);
        Entity_GetFacing(&direction, (Entity *)device);
        if (*(unsigned short *)&device->spread_step == 0) {
          device->spread_step = 1;
          reach = 2;
        } else if (*(unsigned short *)&device->spread_step == 1) {
          device->spread_step = 2;
          reach = 15;
        } else {
          reach = 2;
          if (*(unsigned short *)&device->spread_step == 2) {
            device->spread_step = 0;
            reach = 25;
          }
        }
        scale = reach * 0x10000 >> 6;
        *temp += (scale * (direction.x >> 6) >> 10) * 64;
        temp[1] += (scale * (direction.y >> 6) >> 10) * 64;
        temp_z += (scale * (direction.z >> 6) >> 10) * 64;
        Vec3_Copy((Vec3 *)shot_position, (Vec3 *)temp);
        effects = GetApp()->game->level->effects;
        effect_id = 24;
      }
      Effects_Add(effects, effect_id, (Vec3 *)shot_position, 3, (OwnerObject *)device);
      if (hit->kind != 2) {
        return;
      }
      if (device->target->id != hit->entity->id) {
        if (device->unknown_149 != 2) {
          return;
        }
        victim_type = *(signed char *)&hit->entity->type;
        if (victim_type != 0) {
          goto done;
        }
      }
      get_app = GET_HELPER()->GetAppInstance;
      if (own_type == 4) {
        damage = get_app()->game->level->values->unknown_7e;
      } else {
        damage = get_app()->game->level->values->unknown_69;
      }
      *(short *)&temp_z = damage;
      helpers2 = GET_HELPER();
      if (device->target->id == hit->entity->id) {
        messages = helpers2->GetAppInstance()->game->dispatcher;
        direction.x = (int)&temp_z;
        receiver = hit->entity;
      } else {
        messages = helpers2->GetAppInstance()->game->dispatcher;
        direction.x = (int)&temp_z;
        receiver = device->target;
      }
      SendEntityEvent(messages, (Entity *)device, receiver, 0, 17, (char *)direction.x);
      device->unknown_2dc = 1;
      goto done;
    }
  }
  device->target = NULL;
done:;
}

int SecurityDevice_IsTargetClose(Device *device, int unused2, int unused3) {
  Vec3 own_position;
  Vec3 delta;
  Vec3 target_position;
  int temp[3];
  int zero;
  int distance;
  Device *device_object;

  VCALL(device->unknown_2d8, 28)(temp, device->unknown_2d8);
  Vec3_Copy(&target_position, (Vec3 *)temp);
  zero = 0;
  device_object = device;
  VCALL(device_object, 28)(temp, device_object);
  Vec3_Copy(&own_position, (Vec3 *)temp);
  Vec3_Subtract((Vec3 *)temp, &target_position, &own_position);
  Vec3_Copy(&delta, (Vec3 *)temp);
  distance = MeasureFlatDistance((Viewer *)device, &own_position, &target_position);
  if (distance <= 60) {
    device->zero = zero;
    return 1;
  }
  device->zero = 1;
  return 0;
}

void SecurityDevice_LoseTarget(Enemy2 *device, int unused, Entity *unused2) {
  device->target = NULL;
  SendEntityEvent(GetApp()->game->dispatcher, (Entity *)device, device->player, 0, 55, NULL);
}
