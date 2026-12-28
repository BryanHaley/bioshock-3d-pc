// The security turrets.

#include "bioshock.h"

Turret::Turret(char *name) : TurretBase(name) {
  is_moving = 0;
  radius = 0x20000;
  is_active_2 = 0;
  device_kind = 3;
  health = 100;
  hack_status = 0;
  *(unsigned char *)&hover_direction = 1;
  sees_target = 0;
  angle = 0;
  player = (PlayerView25 *)found_target;
  sector_2 = NULL;
  pending_damage = 15;
  unknown_38c = 0;
  blast_model = NULL;
}

int Turret::CreateBaseModel() {
  Model *model;

  model = new Model(GetApp()->game->engine);
  blast_model = model;
  Model_Load((ModelView *)model, "turret_blast.m3d");
  blast_model->SetScale(0, 0, 0);
  ((Vec3 *)&blast_model->position)->Copy2((Vec3 *)&this->model->position);
  blast_model->Update(0, 1);
  return 7;
}

Machine *Turret::CreateStateMachine() {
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

  state_table = &turret_state;
  machine = (TurretStateMachine *)operator new(20);
  if (machine != NULL) {
    machine->unknown_0 = (int)TurretStateMachine_methods;
    machine->turret = this;
    machine->current_state = NULL;
    machine->states = (Vec3 *)(int)state_table;
    machine->previous_state = NULL;
  }
  state_machine = machine;
  index = 0;
  do {
    state = (TurretState *)operator new(188);
    if (state != NULL) {
      state->unknown_0 = (int)TurretState_methods;
      state->state_id = (signed char)index;
      state->turret = this;
      state->transition_count = 0;
    }
    *(int *)((int)this + index * 4 + 876) = (int)state;
    index = (index + 1) & 255;
  } while (index < 7);
  idle_state = (int)turret_state;
  AT(int, idle_state, 8) = (int)Turret_EnterIdleState;
  AT(int, idle_state, 12) = (int)Turret_UpdateIdle;
  AT(int, idle_state, 16) = (int)Machine_LeaveState;
  hit_state = turret_state_2;
  hit_state->enter = (Function)Turret_EnterAlertState;
  hit_handlers = (HitHandlers *)&hit_state->update;
  hit_handlers->unknown_0 = (int)Turret_UpdateHit;
  hit_handlers->unknown_4 = (int)Machine_LeaveState;
  alert_state = turret_state_4;
  alert_state->enter = (Function)Turret_Alert;
  alert_handlers = (AlertHandlers *)&alert_state->update;
  alert_handlers->unknown_0 = (int)Turret_Attack;
  alert_handlers->unknown_4 = (int)Machine_LeaveState;
  hack_state = this->hack_state;
  hack_state->unknown_8 = (int)Turret_EnterShocked;
  hack_handlers = (HackHandlers *)((int)hack_state + 12);
  hack_handlers->unknown_0 = (int)Turret_UpdateAnimation;
  hack_handlers->unknown_4 = (int)Machine_LeaveState;
  hacked_state = this->hacked_state;
  hacked_state->unknown_8 = (int)Enemy_CatchFire;
  hacked_handlers = (HackedHandlers *)((int)hacked_state + 12);
  hacked_handlers->unknown_0 = (int)Turret_UpdateBurningState;
  hacked_handlers->unknown_4 = (int)Machine_LeaveState;
  destroyed_state = (int)turret_state_5;
  AT(int, destroyed_state, 8) = (int)Turret_EnterDestroyed;
  AT(int, destroyed_state, 12) = (int)Enemy_NotifyIfDead;
  AT(int, destroyed_state, 16) = (int)Turret_LeaveDestroyed;
  attack_state = (int)turret_state_3;
  AT(int, attack_state, 8) = (int)Turret_EnterAttack;
  AT(int, attack_state, 12) = (int)SecurityCamera_Sweep;
  AT(int, attack_state, 16) = (int)Turret_LeaveAttack;
  turret_state_2->AddTransition((int)Entity_CountDownStateTimer, turret_state);
  turret_state->AddTransition((int)Turret_IsActive, turret_state_3);
  turret_state_3->AddTransition((int)Turret_CanSeeTarget, turret_state_4);
  turret_state_4->AddTransition((int)Enemy_HasLostTarget, turret_state_3);
  turret_state_5->AddTransition((int)Entity_CountDownStateTimer, turret_state_4);
  last_link = (LastLink *)&turret_state_3;
  last_link->turret_state_2->AddTransition((int)Entity_IsHackFinished, last_link->turret_state);
}

int Turret_Alert(Turret *turret) {
  App *app;
  unsigned char allegiance;
  App *app2;
  int screen_height;
  App *app3;
  int screen_height_again;

  app = GetApp();
  app->game->sound->Play(24);
  turret->model->PlayAnimationSlot(0, 1);
  *(short *)&turret->burst_delay = 6;
  if (GetApp()->game->level_number == 3) {
    allegiance = *(signed char *)&turret->hack_status;
    if (allegiance == 0) {
      app2 = GetApp();
      screen_height = app2->game->renderer->GetHeight();
      GetApp()->game->level->hints->Show((Prop *)"HACK the TURRET", 7, (short)((screen_height >> 1) + 30), 15, 16, 1);
      app3 = GetApp();
      screen_height_again = app3->game->renderer->GetHeight();
      GetApp()->game->level->hints->Show((Prop *)"to make it your ally.", 7, (short)((screen_height_again >> 1) + 50),
                                         15, 16, 1);
    }
  }
  return 0;
}

int Turret_Attack(Turret *turret) {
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
    turret->FireAtTarget(turret->shot_index - 1);
    turret->shot_index = *(unsigned short *)&turret->shot_index + 1;
  }
  return 0;
}

int Turret::CanSeePlayer2() {
  int is_visible;

  is_visible = GetApp()->game->level->collision->CanSeeEntity(position, (Target3 *)this);
  if (is_visible != 0) {
    return 1;
  }
  return 0;
}

int Turret::CheckDestroyed() {
  if (health > 0) {
    return 0;
  }
  is_dead = 1;
  was_hit = 0;
  if (state_machine->current_state->state_id != 6) {
    state_machine->SetState(6);
  }
  return 1;
}

int Entity::CopyRotationToBase() {
  int yaw;
  int pitch;
  int roll;

  yaw = AT(Block133 *, this, 320)->unknown_ac;
  pitch = AT(Block133 *, this, 320)->unknown_b0;
  roll = AT(Block133 *, this, 320)->unknown_b4;
  AT(int, this, 852) = yaw >> 16;
  AT(int, this, 856) = pitch >> 16;
  AT(int, this, 860) = roll >> 16;
  VCALL(AT(int *, this, 864), 36)(AT(int *, this, 864), yaw, pitch, roll);
  return 1;
}

int Turret_EnterAlertState(Turret *turret) {
  turret->sector_2 = GetApp()->game->FindSectorOfObject(turret);
  return 0;
}

int Turret_EnterIdleState(Turret *turret) {
  turret->sector_2 = GetApp()->game->FindSectorOfObject(turret);
  return 0;
}

int Turret_EnterShocked(Turret *turret) {
  Vec3 position;
  App *app;
  int screen_height;
  App *app2;
  int screen_height_again;
  Turret *turret_object;

  turret_object = turret;
  GET_POSITION(turret_object, &position);
  position.y += 0x20000;
  GetApp()->game->level->effects->Add(25, &position, 1, turret);
  turret->model->PauseAnimation(1, 0);
  if (GetApp()->game->level_number == 3) {
    app = GetApp();
    screen_height = app->game->renderer->GetHeight();
    GetApp()->game->level->hints->Show((Prop *)"HACK a SHOCKED machine", 20, (short)((screen_height >> 1) - 40), 15, 16,
                                       1);
    app2 = GetApp();
    screen_height_again = app2->game->renderer->GetHeight();
    GetApp()->game->level->hints->Show((Prop *)"while it is disabled", 20, (short)((screen_height_again >> 1) - 20), 15,
                                       16, 1);
  }
  turret->state_timer = GetApp()->game->level->values->unknown_64;
  return 0;
}

// Reacts to messages sent to the turret: damage, being used and alerts.
int Turret::HandleMessage(EntityMessage *message, int) {
  TurretStateMachine *machine;
  int state_id;
  Entity *attacker;
  Turret *self_turret;

  switch (*(unsigned char *)&message->kind) {
  case 54:
    if (message->data != NULL) {
      pending_damage = message->data->amount;
    } else {
      pending_damage = 15;
    }
    player->turret_2 = this;
    if (hack_status == 2) {
      return 0;
    }
    TakeDamage(pending_damage);
    if (health <= 0) {
      machine = state_machine;
      state_id = 6;
      machine->SetState(state_id);
    }
    break;
  case 18:
    if (is_dead != 0 || hack_status == 2) {
      return 0;
    }
    player->turret_2 = this;
    is_stunned = 1;
    machine = state_machine;
    if (machine->current_state->state_id == 5) {
      return 0;
    }
    state_id = 5;
    machine->SetState(state_id);
    break;
  case 17:
    self_turret = this;
    if (self_turret->CheckDestroyed() != 0) {
      return 0;
    }
    was_hit = 1;
    if (message->data != NULL) {
      pending_damage = message->data->amount;
    } else {
      pending_damage = 15;
    }
    attacker = message->sender;
    switch ((unsigned int)attacker->type) {
    case 4:
    case 6:
      if (AT(unsigned char, attacker, 329) == hack_status) {
        return 0;
      }
      TakeDamage(pending_damage);
      break;
    case 0:
      player->turret_2 = this;
      if (hack_status == 2) {
        return 0;
      }
      if (player->unknown_180 != 0) {
        pending_damage = GetApp()->game->level->values->unknown_d4 + *(unsigned short *)&pending_damage;
      }
      TakeDamage(pending_damage);
      break;
    case 2:
      if (hack_status != 2) {
        return 0;
      }
      target = (Model *)attacker;
      TakeDamage(pending_damage);
      break;
    default:
      if (hack_status != 2) {
        return 0;
      }
      TakeDamage(pending_damage);
      break;
    }
    break;
  }
  return 0;
}

int Entity::TurretLoad(AnyData *unused) {
  Vec3 axis;
  AnimatedModel *top_model;
  AnimatedModel *top_right_model;
  AnimatedModel *top_up_model;
  AnimatedModel *placed_model;
  Entity *self;
  Entity *self_again;

  AT(unsigned char, this, 916) = 1;
  AT(AnimatedModel *, this, 320) = new AnimatedModel(GetApp()->game->engine);
  AT(Model *, this, 864) = new Model(GetApp()->game->engine);
  if (AT(unsigned char, this, 916) == 1 || AT(unsigned char, this, 916) == 2) {
    AT(AnimatedModel *, this, 320)->Load("turret_top.m3d");
    Model_Load((ModelView *)AT(Model *, this, 864), "turret_bottom.m3d");
  }
  top_model = AT(AnimatedModel *, this, 320);
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  top_model->right.Copy2(&axis);
  top_right_model = AT(AnimatedModel *, this, 320);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  top_right_model->forward.Copy2(&axis);
  top_up_model = AT(AnimatedModel *, this, 320);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  top_up_model->up.Copy2(&axis);
  placed_model = AT(AnimatedModel *, this, 320);
  position = (Vec3 *)(int)&placed_model->position;
  facing = (Vec3 *)(int)&placed_model->forward;
  right = (Vec3 *)(int)&placed_model->right;
  self = this;
  VCALL(self, ENTITY_IS_HACKED)(self);
  AT(AnimatedModel *, this, 320)->PlayAnimationSlot(0, 1);
  AT(Model *, this, 864)->SetScale(0, 0, 0);
  ((Vec3 *)&AT(Model *, this, 864)->position)->Copy2((Vec3 *)&AT(AnimatedModel *, this, 320)->position);
  AT(Model *, this, 864)->Update(0, 1);
  AT(AnimatedModel *, this, 320)->Update(0, 1);
  self_again = this;
  return VCALL(self_again, 48)(self_again);
}

void Turret::LoadAnimations() {
  int animations[2];
  unsigned int index;
  String *animation;
  String *used;

  if (unknown_394 == 1 || unknown_394 == 2) {
    *animations = (int)String_CreateLimited2_2(NULL, "turret_top.a3d", NULL);
    animations[1] = (int)String_CreateWithText(NULL, "turret_distort.a3d", NULL);
  }
  index = 0;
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
  } while (index < 2);
}

int Turret::Render() {
  int is_hint_on;
  App *app;
  App *app2;
  App *app3;

  if (is_stunned != 0) {
    is_hint_on = has_action_text;
    if (is_hint_on != 0) {
      GetApp()->game->level->hints->Show((Prop *)((char *)((int)this + 496)), hint_x, hint_y, 1, 16, 0);
    }
  }
  if (has_label_text != 0) {
    GetApp()->game->level->hints->Show((Prop *)((char *)((int)this + 536)), (short)(AT(int, this, 592) - 15),
                                       (short)(AT(int, this, 596) - 20), 1, 13, 0);
  }
  app = GetApp();
  app->game->renderer->DrawModel(base_model, 1);
  if (blast_model == NULL) {
    app2 = GetApp();
    app2->game->renderer->DrawScaledModel(model, 1);
  } else if (is_dead == 0) {
    app3 = GetApp();
    app3->game->renderer->DrawModel(blast_model, 1);
  }
  return 0;
}

int Turret::Reset() {
  sees_target = 0;
  state_machine->SetState(0);
  was_hit = 0;
  return 0;
}

Turret *Entity::TurretSetState(int state_id) {
  if (state_id >= 7) {
    return (Turret *)this;
  }
  if (state_id >= 0) {
    return AT(TurretStateMachine *, this, 872)->SetState(state_id);
  }
  return (Turret *)this;
}

int Machine::TakeDamage(int amount) {
  int remaining;
  unsigned short damage;
  Machine *self_turret;

  damage = (short)amount;
  if (amount < 0) {
    damage = (short)-amount;
  }
  if (health <= 0) {
    return 0;
  }
  remaining = health - damage;
  health = remaining;
  if ((short)remaining < 0) {
    health = 0;
  }
  self_turret = this;
  self_turret->CheckDestroyed();
  return 1;
}

int Turret::Update(BaseEngine *engine) {
  Vec3 aim_offset;
  int is_in_water;

  is_in_water = GetApp()->game->IsEntityInWater(this);
  is_active = is_in_water;
  if (is_in_water == 0) {
    return 0;
  }
  is_active_2 = 1;
  ((Vec3 *)&base_model->position)->Copy2((Vec3 *)&model->position);
  state_id_2 = *(signed char *)&state_machine->current_state->state_id;
  is_in_reach = CanSeePlayer();
  aim_offset.x = unknown_164.x;
  aim_offset.y = unknown_164.y;
  aim_offset.z = unknown_164.z;
  aim_offset.y = (859 * (aim_offset.y >> 6) >> 10) * 64;
  ((Vec3 *)&shot_position)->Copy2(&aim_offset);
  if (is_dead != 0) {
    if (GetApp()->game->level->state != 5 && Player_IsFacingTarget((PlayerView3 *)player, this) != 0) {
      player->turret = this;
      GetApp()->game->level->ChangeState(5, 10);
    }
  } else {
    state_machine->Update(engine);
  }
  HackableUpdate();
  base_model->Update(0, 1);
  return 0;
}

int Turret_UpdateAnimation(Turret *turret) {
  AnimatedModel *model;

  if (turret->state_timer == 1) {
    model = turret->model;
    model->ResumeAnimation(turret->state_timer, 0);
  }
  return 0;
}

int Turret::UpdateLightColour() {
  AnimatedModel *model;
  int animation;

  is_hidden = 1;
  model = this->model;
  if (hack_status == 2) {
    model->SetCurrentFrame(0);
    is_hidden = 0;
    RETURN_NOTHING;
  }
  if (sees_target != 0) {
    animation = 1;
  } else {
    animation = 2;
  }
  model->SetCurrentFrame(animation);
}

int Turret_UpdateBurningState(Turret *turret) {
  int frame_value;
  unsigned int frame;
  Turret *self;

  frame_value = ((AnimatedModel *)turret->blast_model)->GetCurrentFrame(4, 0);
  turret->is_stunned = 0;
  frame = frame_value & 255;
  if (turret->blast_model == NULL) {
    self = turret;
    frame = self->CreateBaseModel() & 255;
    if (turret->blast_model == NULL) {
    finish:;
      turret->is_dead = 1;
      turret->sees_target = 0;
      turret->unknown_38c = 0;
      if (turret->model != NULL) {
        delete turret->model;
        turret->model = NULL;
      }
      return 0;
    }
  }
  if (frame < 7) {
    turret->blast_model->Update(0, 1);
    turret->unknown_38c--;
    return 0;
  }
  goto finish;
}

int Turret::UpdateFloorHeight() {}

int Turret::UpdatePromptText() {
  has_action_text = 0;
  has_label_text = 0;
  STRCPY(((char *)((int)this + 496)), text_glow_m3d);
  STRCPY(((char *)((int)this + 536)), text_glow_m3d);
  if (is_in_reach != 0 && is_dead == 0) {
    STRCPY(((char *)((int)this + 536)), "Turret");
    has_label_text = 1;
    if (is_stunned != 0) {
      STRCPY(((char *)((int)this + 496)), "Hack (0)");
      has_action_text = 1;
    }
  } else {
    STRCPY(((char *)((int)this + 496)), text_glow_m3d);
    STRCPY(((char *)((int)this + 536)), text_glow_m3d);
    has_action_text = 0;
    has_label_text = 0;
  }
}

// Hostile ones watch the player; hacked ones look for enemies to fight.
int Turret_UpdateTarget(Turret *turret) {
  int position[3];
  int has_target;
  Model *target;
  Model *found_target;
  int sees_target;
  Turret *turret_object;

  has_target = 0;
  target = NULL;
  turret_object = turret;
  GET_POSITION(turret_object, (Vec3 *)position);
  if (turret->hack_status == 0 || turret->hack_status == 3) {
    if (AT(int, turret, 920) != 0) {
      sees_target = 0;
    } else {
      target = (Model *)turret->player;
      has_target = 1;
    check_sight:;
      turret->sees_target = 0;
      if (has_target != 0) {
        turret->target = target;
        turret->sees_target = turret->CanSeeTarget(target);
      }
      sees_target = turret->sees_target;
    }
  } else {
    AT(int, turret, 920) = 0;
    found_target = turret->target;
    if (found_target == NULL) {
      found_target = (Model *)(int *)turret->FindEnemyTarget((BoundingBox *)((int)turret + 608));
    }
    if (found_target != NULL) {
      has_target = 1;
      target = found_target;
    }
    goto check_sight;
  }
  return sees_target;
}

Turret::~Turret() {
  unsigned int index;
  Slot22 *slot;
  TurretState *state;
  TurretState *state_copy;

  if (state_machine != NULL) {
    VCALL(state_machine, ENTITY_DESTROY)(state_machine, 1);
    state_machine = NULL;
  }
  index = 0;
  do {
    slot = (Slot22 *)((int)this + index * 4);
    state = slot->turret_state;
    if (state != NULL) {
      state_copy = state;
      VCALL(state_copy, ENTITY_DESTROY)(state_copy, 1);
      slot->turret_state = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 7);
  if (model != NULL) {
    delete model;
    model = NULL;
  }
  if (base_model != NULL) {
    delete base_model;
    base_model = NULL;
  }
  if (blast_model != NULL) {
    delete blast_model;
    blast_model = NULL;
  }
}

int Machine::CanSeeTarget(Model *target) {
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
  Model *target_object;

  if (target == NULL) {
    sees_target = 0;
  } else {
    target_object = target;
    GET_POSITION(target_object, &position);
    if (position.x >= unknown_2c0 && position.x <= unknown_2cc && position.y >= unknown_2c4 &&
        position.y <= unknown_2d0 && position.z >= unknown_2c8 && position.z <= unknown_2d4) {
      is_inside = 1;
    } else {
      is_inside = 0;
    }
    if (is_inside != 0) {
      facing_source = this->facing;
      facing.x = facing_source->x;
      facing.y = facing_source->y;
      facing_z = facing_source->z;
      facing.y = 0;
      facing.z = facing_z;
      facing.x >>= 2;
      facing.z >>= 2;
      facing.Normalize();
      GET_POSITION(this->target, &target_position);
      Entity_GetFacing(&target_heading, (Entity *)this->target);
      eye_position.x = 0;
      eye_position.y = 0;
      eye_position.z = 0;
      eye_position.x = model->GetBone(2)->world_x;
      eye_position.y = model->GetBone(2)->world_y;
      eye_position.z = model->GetBone(2)->world_z;
      to_target.Subtract(&target_position, &eye_position);
      to_x = to_target.x;
      to_target.y = 0;
      to_target.x = to_x >> 2;
      to_target.z >>= 2;
      to_target.Normalize();
      angle = ArcCos((int)to_target.Dot(&facing));
      distance = MeasureFlatDistance(&eye_position, &target_position);
      if ((int)angle >> 16 <= 12 && (unsigned int)(distance - 11) < 109) {
        GetApp()->game->level->collision->tree->HasLineOfSight(&eye_position, (Target3 *)this->target);
        sees_target = 1;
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
  Model *found_target;

  if (device->unknown_149 == 2) {
    target = AT(Entity *, device->player, 596);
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
        other = (Entity *)target->is_dead;
        if (other == NULL) {
          goto done;
        }
      }
      if ((unsigned int)value == 32) {
        found_target = (Model *)AT(Entity *, target, 324);
        if (found_target->children.capacity != NULL) {
          return;
        }
      } else {
        found_target = (Model *)target->is_dead;
        if (found_target != NULL) {
          SecurityDevice_LoseTarget(device, (unsigned int)value, other);
          return;
        }
      }
      device->target = (Entity *)found_target;
    } else {
      goto search;
    }
  } else {
  search:;
    found_target = ((Turret *)device)->FindEnemyTarget(&device->territory);
    device->target = (Entity *)found_target;
  }
done:;
}

int SecurityDevice_EnterSparking(SecurityCamera *device) {
  Vec3 position;
  SecurityCamera *device_object;

  device->model->PauseAnimation(1, 0);
  if (device->base_model == NULL) {
    device_object = device;
    device_object->CreateBaseModel();
    position.x = device->model->GetBone(0)->world_x;
    position.y = device->model->GetBone(0)->world_y;
    position.z = device->model->GetBone(0)->world_z;
    GetApp()->game->level->effects->Add(29, &position, 30, NULL);
  }
  device->state_timer = 25;
  return 0;
}

// Looks for an enemy in view that a hacked turret or bot can attack.
Model *Turret::FindEnemyTarget(BoundingBox *territory) {
  int bounds[6];
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int corner[3];
    Vec3 eye_position;
    Vec3 own_position;
    Vec3 target_position;
    int box_corners[24];
    int sight_corners[24];
  } together;
  auto &corner = together.corner;
  auto &eye_position = together.eye_position;
  auto &own_position = together.own_position;
  auto &target_position = together.target_position;
  auto &box_corners = together.box_corners;
  auto &sight_corners = together.sight_corners;
#else
  int sight_corners[24];
#endif
  ViewBox view_box;
#ifndef PC
  int box_corners[24];
  Vec3 target_position;
  Vec3 own_position;
  Vec3 eye_position;
  int corner[3];
#endif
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
  Model *target;
  Entity *candidate;

  Array_Construct((int)sight_corners, (int)&sight_corners[24], 12, (int)Vec3_Create);
  *bounds = territory->min_x;
  bounds[1] = (int)territory->min_y;
  bounds[2] = (int)territory->min_z;
  bounds[3] = (int)territory->max_x;
  bounds[4] = (int)territory->max_y;
  bounds[5] = (int)territory->max_z;
  ((BoundingBox *)sight_corners)->BuildCorners();
  index = 0;
  while (*(unsigned int *)&(*(PendingSectorList *)&GetApp()->game->list_2).count > index) {
    entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[index];
    entity = entry->entity;
    if (entity == NULL) {
      break;
    }
    entity_type = *(signed char *)&entity->type;
    skip = entity->id >= id;
    if (entity->id != id) {
      skip = (unsigned int)(entity_type - 2) >= 15;
    }
    if (!skip) {
      if (entity_type == 4 || entity_type == 6) {
        if (AT(unsigned char, entity, 329) != hack_status) {
          device_kind = *(signed char *)&this->device_kind;
          if (device_kind != 3) {
          check_entity:;
            if (entity->is_dead == NULL && entity->is_active_2 != 0) {
              has_health = entity->is_solid;
              if (has_health != 0) {
                is_alive = entity->is_active;
                if (is_alive != 0) {
                  Array_Construct((int)box_corners, (int)&box_corners[24], 12, (int)Vec3_Create);
                  candidate = entity;
                  GET_POSITION(candidate, &target_position);
                  GET_POSITION(found_target, &own_position);
                  eye_source = position;
                  eye_position.x = eye_source->x;
                  eye_position.y = eye_source->y;
                  eye_position.z = eye_source->z;
                  if (type == 5) {
                    eye_position.x = model->GetBone(2)->world_x;
                    eye_position.y = model->GetBone(2)->world_y;
                    eye_position.z = model->GetBone(2)->world_z;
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
                              box_min.Copy2((Vec3 *)corner);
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
                              box_max.Copy2((Vec3 *)corner);
                              min_z = box_min.z;
                              if (box_max.z < min_z) {
                                box_min.z = box_max.z;
                                box_max.z = min_z;
                              }
                              min_y = box_min.y;
                              box_min_z = box_min.z;
                              max_x = box_max.x;
                              max_y = box_max.y;
                              max_z = box_max.z;
                              view_box.unknown_0 = box_min.x;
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
                    view_box.unknown_0 = unknown_2c0;
                    view_box.min_y = unknown_2c4;
                    view_box.box_min_z = unknown_2c8;
                    view_box.max_x = unknown_2cc;
                    view_box.max_y = unknown_2d0;
                    view_box.max_z = unknown_2d4;
                  }
                  ((BoundingBox *)box_corners)->BuildCorners();
                  GetApp()->game->level->collision->tree->GetDistance(&eye_position, &target_position);
                  if (target_position.x >= view_box.unknown_0 && target_position.x <= view_box.max_x &&
                      target_position.y >= view_box.min_y && target_position.y <= view_box.max_y &&
                      target_position.z >= view_box.box_min_z && target_position.z <= view_box.max_z &&
                      GetApp()->game->level->collision->tree->HasLineOfSight(&eye_position, (Target3 *)entity) != 0) {
                    this->target = (Model *)entity;
                    ((BoundingBox *)box_corners)->Destroy(0);
                    break;
                  }
                  ((BoundingBox *)box_corners)->Destroy(0);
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
  target = this->target;
  ((BoundingBox *)sight_corners)->Destroy(0);
  return target;
}

// Fires one shot at the current target and damages whatever it hits.
void Machine::FireAtTarget(int spread) {
  Vec3 muzzle;
  Vec3 aim_point;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int temp[2];
    int temp_z;
  } together;
  auto &temp = together.temp;
  auto &temp_z = together.temp_z;
#else
  int temp_z;
  int temp[2];
#endif
  Vec3 direction;
  int has_health;
  CameraNode *spread_seed;
  int random_x;
  int spread_x;
  int random_z;
  int spread_z;
  Model *target;
  int *target_methods;
  unsigned char target_type;
  unsigned char own_type;
  int aim_y;
  RayHit *hit;
  ShotPosition **shot_position;
  BrewHelpers *helpers;
  App *app;
  int facing_x;
  int facing_z;
  ShotPosition *muzzle_x;
  MuzzleZ *muzzle_z;
  RecordTable *effects;
  App *app2;
  int reach;
  int scale;
  int effect_id;
  unsigned char victim_type;
  App *(*get_app)(...);
  BrewHelpers *helpers2;
  int messages;
  Model *receiver;
  short damage;
  Machine *device_object;
  Machine *device_object2;
  Machine *device_object3;

  if (this->target->children.capacity == NULL && this->target->children.count != 0) {
    has_health = this->target->world_z;
    if (has_health != 0) {
      was_hit = 1;
      device_object = this;
      GET_POSITION(device_object, &muzzle);
      spread_seed = (CameraNode *)(60 * spread * 0x10000);
      unknown_2e0 = 1;
      unknown_2dc = 0;
      random_x = (int)spread_seed->FixedSin();
      spread_x = random_x * 8 - random_x;
      random_z = (int)spread_seed->FixedSin();
      spread_z = random_z * 8 - random_z;
      muzzle.y += 0x40000;
      target = this->target;
      target_methods = AT(int *, target, 0);
      if (spread == 0) {
        spread_x = 0;
        spread_z = 0;
      }
#ifdef PC
      GET_POSITION(target, temp);
#else
      ((Function)(target_methods[7] + (int)target_methods))(temp, target);
#endif
      aim_point.Copy2((Vec3 *)temp);
      aim_point.x += spread_x;
      aim_point.z += spread_z;
      unknown_164.Copy2(&muzzle);
      unknown_170.Copy2(&aim_point);
      target_type = *(signed char *)&this->target->owner;
      own_type = *(signed char *)&type;
      if (target_type == 2) {
        Entity_GetFacing((Vec3 *)temp, (Entity *)this->target);
        aim_point.x += ((*temp >> 6) * 1024 >> 10) * 64;
        Entity_GetFacing((Vec3 *)temp, (Entity *)this->target);
        aim_point.z += ((temp_z >> 6) * 1024 >> 10) * 64;
      }
      if (target_type == 5) {
        aim_y = aim_point.y;
        aim_point.y = aim_y + 0x40000;
      }
      hit = GetApp()->game->level->collision->tree->TraceShot(&muzzle, &aim_point, this, 0);
      shot_position = &this->shot_position;
      helpers = (BrewHelpers *)GET_HELPER();
      if (device_kind == 3) {
        app = helpers->GetAppInstance();
        app->game->sound->Play(46);
        facing_x = right->x;
        facing_z = right->z;
        Entity_GetFacing((Vec3 *)temp, this);
        device_object2 = this;
        GET_POSITION(device_object2, &direction);
        ((Vec3 *)shot_position)->Copy2(&direction);
        muzzle_x = &this->shot_position[(facing_x >> 6) * 7168 >> 10];
        this->shot_position = muzzle_x;
        muzzle_z = &this->muzzle_z[(facing_z >> 6) * 7168 >> 10];
        this->muzzle_z = muzzle_z;
        this->shot_position = &muzzle_x[(*temp >> 6) * 1280 >> 10];
        this->muzzle_z = &muzzle_z[(temp_z >> 6) * 1280 >> 10];
        unknown_180 += 0xa0000;
        effects = GetApp()->game->level->effects;
        effect_id = 12;
      } else {
        app2 = helpers->GetAppInstance();
        app2->game->sound->Play(47);
        device_object3 = this;
        GET_POSITION(device_object3, (Vec3 *)temp);
        Entity_GetFacing(&direction, this);
        if (*(unsigned short *)&spread_step == 0) {
          spread_step = 1;
          reach = 2;
        } else if (*(unsigned short *)&spread_step == 1) {
          spread_step = 2;
          reach = 15;
        } else {
          reach = 2;
          if (*(unsigned short *)&spread_step == 2) {
            spread_step = 0;
            reach = 25;
          }
        }
        scale = reach * 0x10000 >> 6;
        *temp += (scale * (direction.x >> 6) >> 10) * 64;
        temp[1] += (scale * (direction.y >> 6) >> 10) * 64;
        temp_z += (scale * (direction.z >> 6) >> 10) * 64;
        ((Vec3 *)shot_position)->Copy2((Vec3 *)temp);
        effects = GetApp()->game->level->effects;
        effect_id = 24;
      }
      effects->Add(effect_id, (Vec3 *)shot_position, 3, this);
      if (hit->kind != 2) {
        return;
      }
      if (AT(unsigned short, this->target, 6) != hit->entity->id) {
        if (hack_status != 2) {
          return;
        }
        victim_type = *(signed char *)&hit->entity->type;
        if (victim_type != 0) {
          goto done;
        }
      }
      get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
      if (own_type == 4) {
        damage = AT(unsigned char, get_app()->game->level->values, 126);
      } else {
        damage = AT(unsigned char, get_app()->game->level->values, 105);
      }
      *(short *)&temp_z = damage;
      helpers2 = (BrewHelpers *)GET_HELPER();
      if (AT(unsigned short, this->target, 6) == hit->entity->id) {
        messages = (int)helpers2->GetAppInstance()->game->dispatcher;
        direction.x = (int)&temp_z;
        receiver = (Model *)hit->entity;
      } else {
        messages = (int)helpers2->GetAppInstance()->game->dispatcher;
        direction.x = (int)&temp_z;
        receiver = this->target;
      }
      SendEntityEvent(messages, this, (Entity *)receiver, 0, 17, (char *)direction.x);
      unknown_2dc = 1;
      goto done;
    }
  }
  this->target = NULL;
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

  GET_POSITION(device->unknown_2d8, (Vec3 *)temp);
  target_position.Copy2((Vec3 *)temp);
  zero = 0;
  device_object = device;
  GET_POSITION(device_object, (Vec3 *)temp);
  own_position.Copy2((Vec3 *)temp);
  ((Vec3 *)temp)->Subtract(&target_position, &own_position);
  delta.Copy2((Vec3 *)temp);
  distance = ((Machine *)device)->MeasureFlatDistance(&own_position, &target_position);
  if (distance <= 60) {
    device->zero = zero;
    return 1;
  }
  device->zero = 1;
  return 0;
}

void SecurityDevice_LoseTarget(Enemy2 *device, int unused, Entity *unused2) {
  device->target = NULL;
  SendEntityEvent((int)GetApp()->game->dispatcher, (Entity *)device, device->player, 0, 55, NULL);
}
