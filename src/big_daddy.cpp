// The Big Daddy: guarding his Little Sister, drilling, shooting and dying.

#include "bioshock.h"

BigDaddy::BigDaddy(char *name, int is_scripted) : BigDaddyBase(name) {
  Vec3 top_left;
  Vec3 top_right;
  Vec3 bottom_right;
  Vec3 bottom_left;
  AnimatedModel *model;
  Slots **slots;
  AnimatedModel *machine;
  DoomedState *state;
  unsigned int index;
  StateOne2 *state_one;
  StateTwo2 *state_two;
  StateTwoHandlers *state_two_handlers;
  StateThree2 *state_three;
  Vec3 *state_three_handlers;
  StateFour2 *state_four;
  Vec3 *state_four_handlers;
  StateFive *state_five;
  Vec3 *state_five_handlers;
  StateSix2 *state_six;
  Vec3 *state_six_handlers;
  StateSeven2 *state_seven;
  StateSevenHandlers *state_seven_handlers;
  StateEight2 *state_eight;
  StateEightHandlers *state_eight_handlers;
  StateNine *state_nine;
  Vec3 *state_nine_handlers;
  StateTen2 *state_ten;
  Vec3 *state_ten_handlers;
  StateEleven2 *state_eleven;
  StateElevenHandlers *state_eleven_handlers;
  Slots *state_zero;
  Vec3 *state_zero_handlers;
  StateTwelve2 *state_twelve;
  StateTwelveHandlers *state_twelve_handlers;
  Vent2 *state_thirteen;

  AT(int, &quad, 200) = 0;
  model = new AnimatedModel(GetApp()->game->engine);
  this->model = model;
  little_sister = NULL;
  position = (Vec3 *)(int)&model->position;
  facing = (Vec3 *)(int)&model->forward;
  right = (Vec3 *)(int)&model->right;
  is_defeated = is_scripted;
  health = 0;
  unknown_328 = 0;
  slots = &this->slots;
  machine = (AnimatedModel *)operator new(20);
  if (machine != NULL) {
    AT(Block31 *, machine, 0) = (Block31 *)table_11;
    machine->owner = this;
    machine->current_state = NULL;
    machine->states = (int)slots;
    machine->previous_state = NULL;
  }
  state_machine_2 = machine;
  index = 0;
  do {
    state = (DoomedState *)operator new(188);
    if (state != NULL) {
      state->unknown_0 = (int)table_3;
      state->state_id = (signed char)index;
      state->owner = (Steinman *)this;
      state->transition_count = 0;
    }
    *(int *)((int)this + index * 4 + 632) = (int)state;
    index = (index + 1) & 255;
  } while (index < 14);
  state_one = this->state_one;
  state_one->enter = (int)BigDaddy_EnterIdleState;
  state_one->update = (int)BigDaddy_EnterFollowState;
  state_one->exit = (int)BigDaddy_LeaveState;
  state_two = this->state_two;
  state_two->enter = (int)BigDaddy_EnterWalk;
  state_two_handlers = (StateTwoHandlers *)((int)state_two + 12);
  state_two_handlers->update = (int)Enemy_ResumeIfFlagged;
  state_two_handlers->exit = (int)BigDaddy_LeaveState;
  state_three = this->state_three;
  state_three->enter = (int)BigDaddy_EnterNothing2;
  state_three_handlers = (Vec3 *)((int)state_three + 12);
  state_three_handlers->x = (int)BigDaddy_UpdateNothing;
  state_three_handlers->y = (int)BigDaddy_LeaveState;
  state_four = this->state_four;
  state_four->enter = (int)BigDaddy_StartWalking;
  state_four_handlers = (Vec3 *)((int)state_four + 12);
  state_four_handlers->x = (int)BigDaddy_UpdateFollowSister;
  state_four_handlers->y = (int)BigDaddy_LeaveState;
  state_five = this->state_five;
  state_five->enter = (int)BigDaddy_EnterGuardSister;
  state_five_handlers = (Vec3 *)((int)state_five + 12);
  state_five_handlers->x = (int)BigDaddy_UpdateGuardSister;
  state_five_handlers->y = (int)BigDaddy_LeaveState;
  state_six = this->state_six;
  state_six->enter = (int)BigDaddy_ChooseAttack;
  state_six_handlers = (Vec3 *)((int)state_six + 12);
  state_six_handlers->x = (int)BigDaddy_UpdateAttack;
  state_six_handlers->y = (int)BigDaddy_LeaveState;
  state_seven = this->state_seven;
  state_seven->enter = (int)BigDaddy_EnterNothing;
  state_seven_handlers = (StateSevenHandlers *)((int)state_seven + 12);
  state_seven_handlers->update = (int)BigDaddy_UpdateHitState;
  state_seven_handlers->exit = (int)BigDaddy_LeaveState;
  state_eight = this->state_eight;
  state_eight->enter = (int)BigDaddy_StartAttack;
  state_eight_handlers = (StateEightHandlers *)((int)state_eight + 12);
  state_eight_handlers->update = (int)BigDaddy_FindTarget;
  state_eight_handlers->exit = (int)BigDaddy_LeaveState;
  state_nine = this->state_nine;
  state_nine->enter = (int)BigDaddy_FaceTarget;
  state_nine_handlers = (Vec3 *)&state_nine->update;
  state_nine_handlers->x = (int)BigDaddy_ReturnToPreviousState;
  state_nine_handlers->y = (int)BigDaddy_LeaveState;
  state_ten = this->state_ten;
  state_ten->enter = (int)BigDaddy_EnterFaceState;
  state_ten_handlers = (Vec3 *)((int)state_ten + 12);
  state_ten_handlers->x = (int)BigDaddy_UpdateSwipeAttack;
  state_ten_handlers->y = (int)BigDaddy_LeaveState;
  state_eleven = this->state_eleven;
  state_eleven->enter = (int)Enemy_UpdateStun;
  state_eleven_handlers = (StateElevenHandlers *)((int)state_eleven + 12);
  state_eleven_handlers->update = (int)BigDaddy_UpdateApproach;
  state_eleven_handlers->exit = (int)BigDaddy_LeaveState;
  state_zero = this->slots;
  state_zero->enter = (int)BigDaddy_EnterFirstState;
  state_zero_handlers = (Vec3 *)((int)state_zero + 12);
  state_zero_handlers->x = (int)BigDaddy_EndStun;
  state_zero_handlers->y = (int)BigDaddy_LeaveState;
  state_twelve = this->state_twelve;
  state_twelve->enter = (int)Enemy_StartSpecialAnimation;
  state_twelve_handlers = (StateTwelveHandlers *)((int)state_twelve + 12);
  state_twelve_handlers->update = (int)BigDaddy_UpdateSpecialMove;
  state_twelve_handlers->exit = (int)BigDaddy_LeaveState;
  state_thirteen = vent;
  state_thirteen->enter = (int)BigDaddy_EnterElectrified;
  state_thirteen->update = (int)BigDaddy_UpdateElectrified;
  state_thirteen->exit = (int)NitroSplicer_StopElectrified;
  radius = 0xc0000;
  sector = 65535;
  unknown_130 = 0x5a0000;
  target = GetApp()->game->FindEntityByName("player");
  grenade = 300;
  variant = 100;
  player_4 = GetApp()->game->FindEntityByName("player");
  (&quad)->Initialise(GetApp()->game->engine);
  quad.SetColour(0x10000, 0, 0x10000, 0x10000);
  top_left.y = 0;
  top_left.z = 0;
  top_right.y = 0;
  bottom_right.x = 0x10000;
  bottom_left.z = 0x10000;
  top_right.x = 0x10000;
  bottom_right.z = 0x10000;
  top_left.x = 0;
  top_right.z = 0;
  bottom_left.x = 0;
  bottom_left.y = 0;
  bottom_right.y = 0;
  quad.SetCorners(&top_left, &top_right, &bottom_right, &bottom_left);
  quad.SetTranslation(0, 0, 0);
  is_in_hazard = 0;
}

void BigDaddy::CheckStillTargeted() {
  Vec3 to_enemy;
  Vec3 facing;
  Vec3 player_position;
  Vec3 *player_facing;
  int facing_z;
  int is_dead;
  BigDaddy *object;

  if (AT(BigDaddy *, player_4, 1032) == this) {
    object = this;
    GET_POSITION(object, &facing);
    GET_POSITION(player_4, &player_position);
    to_enemy.Subtract(&facing, &player_position);
    to_enemy.x >>= 8;
    to_enemy.z >>= 8;
    player_facing = player_4->facing;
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
    AT(BigDaddy *, player_4, 1032) = NULL;
    return;
  }
}

int BigDaddy_ChooseAttack(BigDaddy *big_daddy) {
  Vec3 target_position;
  Vec3 position;
  int difference[3];
  Enemy *animation;
  BigDaddy *object;

  if (big_daddy->target->is_dead != NULL) {
    if (big_daddy->target != big_daddy->player_4) {
      big_daddy->target = big_daddy->player_4;
    } else {
      big_daddy->is_provoked = 0;
      AT(unsigned char, (*(Vec3 *)&big_daddy->little_sister).x, 716) = 1;
      big_daddy->state_machine_2->ForceState(4);
    }
  }
  if (big_daddy->kind != 2) {
    big_daddy->grab_timer = 0;
    big_daddy->UpdateTargetAngle();
    if (big_daddy->target_distance_squared > 1500) {
      animation = (Enemy *)2;
    } else {
      GET_POSITION(big_daddy->target, &target_position);
      object = big_daddy;
      GET_POSITION(object, &position);
      ((Vec3 *)difference)->Subtract(&target_position, &position);
      big_daddy->offset.Copy2((Vec3 *)difference);
      if (AEE_GETUPTIMEMS() % 100 > 50) {
        animation = (Enemy *)4;
      } else {
        animation = (Enemy *)9;
      }
    }
    big_daddy->PlayAnimation((int)animation, 1);
  }
  return 0;
}

void BigDaddy::DrawDebugPath() {
  unsigned int index;
  Vec3 *first_point;
  int next;
  Vec3 *points;

  if (*(unsigned int *)&list_2.path_length >= 1) {
    index = 0;
    while ((unsigned int)(list_2.path_length - 1) > index) {
      next = index + 1;
      points = list_2.waypoints;
      GetApp()->game->level->collision->DrawDebugLine(&points[index], &points[next], 1);
      index = next;
    }
    first_point = list_2.waypoints;
    GetApp()->game->level->collision->DrawDebugLine(position, first_point, 1);
    return;
  }
}

int BigDaddy_EndStun(BigDaddy *big_daddy) {
  int state_kind;

  if (big_daddy->model->IsAnimationFinished(1, 0) != 0) {
    state_kind = big_daddy->extra_model;
    if (state_kind == 3) {
      big_daddy->is_dead = 1;
      big_daddy->is_active = 0;
      big_daddy->is_solid = 0;
    }
  }
  return 1;
}

int BigDaddy_EnterElectrified(BigDaddy *big_daddy) {
  Vec3 origin;
  App *app;
  RecordTable *effects;

  if (big_daddy->model->GetAnimationSlot() != 11) {
    big_daddy->model->PlayAnimationSlot(11, 1);
  }
  app = GetApp();
  app->game->sound->Play(11);
  effects = GetApp()->game->level->effects;
  origin.x = 0;
  origin.y = 0;
  origin.z = 0;
  big_daddy->unknown_324 = (signed char)effects->Add(28, &origin, 1, big_daddy);
  big_daddy->harvest_timer = 84;
  big_daddy->is_stunned = 1;
  big_daddy->is_provoked = 1;
  return 0;
}

int BigDaddy_EnterFaceState(BigDaddy *big_daddy) {
  Vec3 target_position;
  Vec3 own_position;
  Direction direction;
  int manager;
  BigDaddy *self;

  manager = (int)GetApp()->game->dispatcher;
  direction.unknown_0 = NULL;
  SendEntityEvent(manager, big_daddy, big_daddy->target, 0, 17, direction.unknown_0);
  GET_POSITION(big_daddy->target, &target_position);
  self = big_daddy;
  GET_POSITION(self, &own_position);
  ((Vec3 *)&direction)->Subtract(&target_position, &own_position);
  big_daddy->offset.Copy2((Vec3 *)&direction);
  big_daddy->PlayAnimation(2, 0);
  return 0;
}

int BigDaddy_EnterFollowState(BigDaddy *big_daddy) {
  Target5 *target;
  int i;
  Target5 *target_again;

  if ((int)big_daddy != -692 && big_daddy->little_sister == NULL) {
    target = (Target5 *)GetApp()->game->FindEntityByName(((char *)((int)big_daddy + 692)));
    big_daddy->little_sister = (LittleSister *)target;
    if (target != NULL) {
      big_daddy->list.path_length = 0;
      for (i = 0; big_daddy->little_sister->waypoint_count > i; i++) {
        big_daddy->list.Append(&big_daddy->little_sister->list.waypoints[i]);
      }
      target_again = (Target5 *)big_daddy->little_sister;
      big_daddy->waypoint_count = target_again->unknown_1ba;
      big_daddy->current_waypoint = target_again->unknown_1b8;
    }
  }
  big_daddy->is_active_2 = 1;
  big_daddy->state_machine_2->ForceState(4);
  return 0;
}

int BigDaddy_EnterGuardSister(BigDaddy *big_daddy) {
  Vec3 midpoint;
  Vec3 player_position;
  Vec3 sister_position;

  if (AT(unsigned char, (*(Vec3 *)&big_daddy->little_sister).x, 716) != 1 &&
      AT(unsigned char, (*(Vec3 *)&big_daddy->little_sister).x, 716) == 3) {
    GET_POSITION(big_daddy->player_4, &player_position);
    GET_POSITION((*(Vec3 *)&big_daddy->little_sister).x, &sister_position);
    midpoint.Add(&player_position, &sister_position);
    midpoint.x >>= 1;
    midpoint.y >>= 1;
    midpoint.z >>= 1;
    big_daddy->BuildPathTo(&midpoint);
  }
  return 0;
}

int BigDaddy_EnterIdleState(BigDaddy *big_daddy) {
  big_daddy->PlayAnimation(0, 0);
  if (big_daddy->is_active_2 != 0) {
    big_daddy->state_machine_2->ForceState(2);
  }
  return 0;
}

int BigDaddy_EnterWalk(BigDaddy *big_daddy) {
  big_daddy->PlayAnimation(19, 0);
  return 0;
}

int BigDaddy_FaceTarget(BigDaddy *big_daddy) {
  Vec3 target_position;
  Vec3 position;
  int direction[3];
  BigDaddy *self;

  big_daddy->PlayAnimation(9, 0);
  GET_POSITION(big_daddy->target, &target_position);
  self = big_daddy;
  GET_POSITION(self, &position);
  ((Vec3 *)direction)->Subtract(&target_position, &position);
  big_daddy->offset.Copy2((Vec3 *)direction);
  big_daddy->model->FaceDirection(&big_daddy->offset);
  return 0;
}

int BigDaddy_FindTarget(BigDaddy *big_daddy) {
  big_daddy->is_dead = 1;
  if (big_daddy->little_sister != NULL) {
    big_daddy->radius = 0x80000;
  } else {
    big_daddy->little_sister = (LittleSister *)GetApp()->game->FindEntityByName(((char *)((int)big_daddy + 692)));
  }
  if (big_daddy->loot_count == 0) {
    big_daddy->radius = big_daddy->loot_count;
  }
  return 0;
}

// How the Big Daddy reacts to being hit, bumped or provoked.
int BigDaddy::HandleMessage(EntityMessage *event, int) {
  Vec3 point;
  unsigned char event_type;
  int new_y;
  Entity *sender;
  int unused_value;
  MessageData *contact;
  int is_dead;
  int burned_health;
  Entity *attacker;
  MessageData *data;
  int damage;
  int health;
  unsigned char attacker_type;
  int player_damage;
  App *app;

  event_type = event->kind;
  if (event_type != 17) {
    if (event_type <= 17) {
      switch (event_type) {
      default:
        break;
      case 1:
        if (is_active_2 == 0) {
          return 0;
        }
        if (is_defeated == 0) {
          contact = event->data;
          new_y = contact->contact_point.y + 0x10000;
          model->position_y = (char *)new_y;
        }
        break;
      case 3:
        if (is_active_2 == 0 || is_defeated != 0) {
          return 0;
        }
        new_y = floor_height;
        model->position_y = (char *)new_y;
        break;
      case 2:
        sender = event->sender;
        switch ((unsigned int)sender->type) {
        case 8:
          unused_value = is_provoked;
        default:
          break;
        case 0:
          if (CheckTargetAhead(sender, radius + sender->radius) == 0) {
            break;
          }
          point.Subtract(event->sender->position, position);
          dodge_direction.Copy2(&point);
          dodge_direction.y = 0;
          dodge_direction.Normalize();
          dodge_direction.x = -dodge_direction.x;
          dodge_direction.z = -dodge_direction.z;
        step_back:;
          Entity_GetPreviousPosition(&point, this);
          ((Vec3 *)&model->position)->Copy2(&point);
          break;
        case 2:
          if (*(unsigned char *)&state_machine_2->current_state->state_id == 11) {
            if (target != NULL) {
              if (FindPathTo(target) != 0) {
                goto done;
              }
            }
            goto step_back;
          }
          if (kind == 2 && *(unsigned char *)&state_machine_2->current_state->state_id == 6) {
            if ((unsigned int)list_2.path_length <= 1) {
              goto step_back;
            }
          } else if (PushOutOfContact(&event->data->contact_point, &event->data->contact_normal) != 0) {
            goto step_back;
          }
          break;
        }
      case 0:
      case 4:
      case 5:
      case 6:
      case 7:
        break;
      }
    } else if (event_type != 35) {
      if (event_type <= 35) {
        switch (event_type) {
        case 30:
          is_active_2 = 1;
        default:
          break;
        case 18:
        become_hostile:;
          target = event->sender;
          if (*(unsigned char *)&state_machine_2->current_state->state_id != 1) {
            AT(BigDaddy *, player_4, 1032) = this;
            state_machine_2->ChangeState(13, 0);
            is_angry = 1;
            variant = 70;
          }
          is_in_hazard = 0;
          break;
        }
      } else {
        switch (event_type) {
        case 54:
          target = event->sender;
          is_dead = this->is_dead;
          if (is_dead != 0 || is_active_2 == 0) {
            break;
          }
          if (event->sender->type == 0) {
            AT(BigDaddy *, player_4, 1032) = this;
          }
          burned_health = grenade - event->data->amount;
          grenade = burned_health;
          if (burned_health == 0 || burned_health < 0) {
            grenade = 0;
            SetState(8);
          } else {
            is_provoked = 1;
            if (little_sister != NULL) {
              little_sister->is_threatened = 1;
            }
          }
          break;
        case 50:
          goto become_hostile;
        }
      }
    } else if (little_sister != NULL) {
      if (little_sister->is_threatened == 0) {
        state_machine_2->ChangeState(9, 0);
      }
    }
  } else {
    attacker = event->sender;
    if (attacker->type == 16) {
      target = attacker;
      if (little_sister != NULL) {
        little_sister->is_threatened = 1;
        is_provoked = 1;
      }
      if (grenade > 150) {
        grenade -= 10;
      }
    } else {
      if (attacker->type == 32) {
        if ((int)AT(Entity *, attacker, 324) != (int)this) {
          target = AT(Entity *, attacker, 324);
        } else {
          goto done;
        }
      }
      attack_step = 11;
      target = event->sender;
      switch (event->sender->type) {
      default:
        data = event->data;
        if (data == NULL) {
          break;
        }
        damage = data->amount;
        health = grenade;
        if (is_stunned != 0) {
          damage = damage * 0x20000 >> 16;
        }
        grenade = health - damage;
        if (little_sister != NULL) {
          little_sister->is_threatened = 1;
          is_provoked = 1;
        }
        break;
      case 0:
        if (*(unsigned char *)&state_machine_2->current_state->state_id != 13) {
          harvest_timer = 0;
        }
        if (little_sister != NULL) {
          little_sister->is_threatened = 1;
          is_provoked = 1;
        }
        if (grenade > 0) {
          if (event->sender->type == 0) {
            AT(BigDaddy *, player_4, 1032) = this;
          }
          attack_step = 9;
          if (event->data != NULL) {
            attacker_type = *(signed char *)&event->sender->type;
            if (attacker_type != 16) {
              player_damage = event->data->amount;
              if (is_stunned != 0) {
                player_damage =
                    (short)(GetApp()->game->level->values->big_daddy_stunned_damage_multiplier * player_damage);
              }
              grenade -= player_damage;
              switch (AT(int, event->sender, 540)) {
              default:
                break;
              case 0:
                app = GetApp();
                app->game->sound->Play(48);
              case 1:
              case 2:
              case 3:
              case 4:
                is_angry = 0;
                break;
              }
            }
          }
        }
      case 8:
        break;
      }
    }
  }
done:;
  return 0;
}

int BigDaddy::LaunchProjectile() {
  Vec3 muzzle;
  Vec3 target_position;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char *scratch;
    alignas(4) short damage;
    Vec3 direction;
  } together;
  auto &scratch = together.scratch;
  auto &damage = together.damage;
  auto &direction = together.direction;
#else
  Vec3 direction;
  short damage;
  char *scratch;
#endif
  int dispatcher;

  if (effect->is_thrown != 0) {
    return 0;
  }
  muzzle.x = model->GetBone(10)->world_x;
  muzzle.y = model->GetBone(10)->world_y;
  muzzle.z = model->GetBone(10)->world_z;
  GET_POSITION(target, (Vec3 *)&scratch);
  target_position.Copy2((Vec3 *)&scratch);
  ((Vec3 *)&scratch)->Subtract(&target_position, &muzzle);
  direction.Copy2((Vec3 *)&scratch);
  direction.Normalize();
  if (effect->is_held == 0) {
    effect->Throw(&muzzle, &direction, this, 10);
  }
  if (target != player_4) {
    damage = GetApp()->game->level->values->big_daddy_projectile_damage;
    dispatcher = (int)GetApp()->game->dispatcher;
    scratch = (char *)&damage;
    SendEntityEvent(dispatcher, this, target, 0, 17, scratch);
  }
  return 1;
}

void BigDaddy::LoadBouncerAnimations() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char alert_name[100];
    char alert_option_name[100];
    char charge_name[100];
    char die_name[100];
    char drill_name[100];
    char fall_name[100];
    char fall_back_name[300];
    char hit_name[100];
    char hurt_name[100];
    char hurt_electro_name[100];
    char hurt_heavy_name[100];
    char hurt_fire_name[100];
    char push_name[100];
    char push_name_2[100];
    char run_name[100];
    char summon_name[100];
    char threaten_name[100];
    char walk_name[300];
    char cut_scene_name[100];
  } together;
  auto &alert_name = together.alert_name;
  auto &alert_option_name = together.alert_option_name;
  auto &charge_name = together.charge_name;
  auto &die_name = together.die_name;
  auto &drill_name = together.drill_name;
  auto &fall_name = together.fall_name;
  auto &fall_back_name = together.fall_back_name;
  auto &hit_name = together.hit_name;
  auto &hurt_name = together.hurt_name;
  auto &hurt_electro_name = together.hurt_electro_name;
  auto &hurt_heavy_name = together.hurt_heavy_name;
  auto &hurt_fire_name = together.hurt_fire_name;
  auto &push_name = together.push_name;
  auto &push_name_2 = together.push_name_2;
  auto &run_name = together.run_name;
  auto &summon_name = together.summon_name;
  auto &threaten_name = together.threaten_name;
  auto &walk_name = together.walk_name;
  auto &cut_scene_name = together.cut_scene_name;
#else
  char cut_scene_name[100];
  char walk_name[300];
  char threaten_name[100];
  char summon_name[100];
  char run_name[100];
  char push_name_2[100];
  char push_name[100];
  char hurt_fire_name[100];
  char hurt_heavy_name[100];
  char hurt_electro_name[100];
  char hurt_name[100];
  char hit_name[100];
  char fall_back_name[300];
  char fall_name[100];
  char drill_name[100];
  char die_name[100];
  char charge_name[100];
  char alert_option_name[100];
  char alert_name[100];
#endif
  unsigned int index;
  BrewHelpers *helpers;
  Function copy_string;
  unsigned int slot;
  char *file_name;

  index = 0;
  do {
    STRCPY((int)alert_name + 25 * index * 4, text_splicer_bread_m3d);
    index = (index + 1) & 255;
  } while (index < 23);
  if (is_defeated != 0) {
    if (GetApp()->game->level_number == 1) {
      helpers = (BrewHelpers *)GET_HELPER();
      copy_string = helpers->strcpy;
      copy_string(cut_scene_name, "bigdaddy_theatre_murder_cut_scene.a3d");
    }
  } else {
    STRCPY(alert_name, "bigdaddy_bouncer_alert.a3d");
    STRCPY(alert_option_name, "bigdaddy_bouncer_alert_option_1.a3d");
    STRCPY(charge_name, "bigdaddy_bouncer_charge.a3d");
    STRCPY(die_name, "bigdaddy_bouncer_die.a3d");
    STRCPY(drill_name, "bigdaddy_bouncer_drill.a3d");
    STRCPY(fall_name, "bigdaddy_bouncer_fall.a3d");
    STRCPY(fall_back_name, "bigdaddy_bouncer_fall_back.a3d");
    STRCPY(hit_name, "bigdaddy_bouncer_hit_left_hand.a3d");
    STRCPY(hurt_name, "bigdaddy_bouncer_hurt.a3d");
    STRCPY(hurt_electro_name, "bigdaddy_bouncer_hurt_electrobolt.a3d");
    STRCPY(hurt_heavy_name, "bigdaddy_bouncer_hurt_heavy.a3d");
    STRCPY(hurt_fire_name, "bigdaddy_bouncer_hurt_incinerate.a3d");
    STRCPY(push_name, "bigdaddy_bouncer_push.a3d");
    STRCPY(push_name_2, "bigdaddy_bouncer_push.a3d");
    STRCPY(run_name, "bigdaddy_bouncer_run.a3d");
    STRCPY(summon_name, "bigdaddy_bouncer_summon_littlesister.a3d");
    STRCPY(threaten_name, "bigdaddy_bouncer_threaten.a3d");
    STRCPY(walk_name, "bigdaddy_bouncer_walk.a3d");
  }
  slot = 0;
  do {
    file_name = (char *)((int)alert_name + 25 * slot * 4);
    if (file_name != NULL && STRCMP(file_name, text_splicer_bread_m3d) != 0) {
      model->SetAnimationName(file_name, slot);
    }
    slot = (slot + 1) & 255;
  } while (slot < 23);
}

int BigDaddy::LoadModel(AnyData *unused_value) {
  Vec3 axis;
  AnimatedModel *model;
  AnimatedModel *model_x;
  AnimatedModel *model_z;
  AnimatedModel *model_y;

  kind = 1;
  if (GetApp()->game->level_number == 1) {
    kind = 1;
  }
  corpse_box = new Model(GetApp()->game->engine);
  if (kind != 1) {
    model = this->model;
    if (kind == 2) {
      model->Load("bigdaddy_rosie_alert.m3d");
      Model_Load((ModelView *)corpse_box, "bigdaddy rosie_mask.m3d");
      LoadRosieAnimations();
      effect = new Grenade();
    } else {
      model->Load("bigdaddy_bouncer_alert.m3d");
      LoadBouncerAnimations();
    }
  } else {
    this->model->Load("bigdaddy_bouncer_alert.m3d");
    Model_Load((ModelView *)corpse_box, "bigdaddy_bouncer_mask.m3d");
    LoadBouncerAnimations();
  }
  this->model->AttachToBone(this->model->GetBone(0), (Attachment *)corpse_box, 4);
  model_x = this->model;
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  model_x->right.Copy2(&axis);
  model_z = this->model;
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  model_z->forward.Copy2(&axis);
  model_y = this->model;
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  model_y->up.Copy2(&axis);
  this->model->SetScale(0, 0, 0);
  return this->model->SetRotation(0xb40000, 0, 0);
}

void BigDaddy::LoadRosieAnimations() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char alert_name[100];
    char alert_name_2[100];
    char charge_name[100];
    char die_name[100];
    char drill_name[100];
    char fall_name[100];
    char fall_name_2[100];
    char fire_name[100];
    char grenade_name[100];
    char hit_name[100];
    char hurt_name[100];
    char hurt_electro_name[100];
    char hurt_heavy_name[100];
    char hurt_fire_name[100];
    char push_name[100];
    char push_name_2[100];
    char run_name[100];
    char summon_name[200];
    char walk_name[100];
    char strafe_forward_name[100];
    char strafe_left_name[200];
  } together;
  auto &alert_name = together.alert_name;
  auto &alert_name_2 = together.alert_name_2;
  auto &charge_name = together.charge_name;
  auto &die_name = together.die_name;
  auto &drill_name = together.drill_name;
  auto &fall_name = together.fall_name;
  auto &fall_name_2 = together.fall_name_2;
  auto &fire_name = together.fire_name;
  auto &grenade_name = together.grenade_name;
  auto &hit_name = together.hit_name;
  auto &hurt_name = together.hurt_name;
  auto &hurt_electro_name = together.hurt_electro_name;
  auto &hurt_heavy_name = together.hurt_heavy_name;
  auto &hurt_fire_name = together.hurt_fire_name;
  auto &push_name = together.push_name;
  auto &push_name_2 = together.push_name_2;
  auto &run_name = together.run_name;
  auto &summon_name = together.summon_name;
  auto &walk_name = together.walk_name;
  auto &strafe_forward_name = together.strafe_forward_name;
  auto &strafe_left_name = together.strafe_left_name;
#else
  char strafe_left_name[200];
  char strafe_forward_name[100];
  char walk_name[100];
  char summon_name[200];
  char run_name[100];
  char push_name_2[100];
  char push_name[100];
  char hurt_fire_name[100];
  char hurt_heavy_name[100];
  char hurt_electro_name[100];
  char hurt_name[100];
  char hit_name[100];
  char grenade_name[100];
  char fire_name[100];
  char fall_name_2[100];
  char fall_name[100];
  char drill_name[100];
  char die_name[100];
  char charge_name[100];
  char alert_name_2[100];
  char alert_name[100];
#endif
  unsigned int slot;
  char *file_name;

  STRCPY(alert_name, "bigdaddy_rosie_alert.a3d");
  STRCPY(alert_name_2, "bigdaddy_rosie_alert.a3d");
  STRCPY(charge_name, "bigdaddy_rosie_charge.a3d");
  STRCPY(die_name, "bigdaddy_rosie_die.a3d");
  STRCPY(drill_name, "bigdaddy_rosie_drill.a3d");
  STRCPY(fall_name, "bigdaddy_rosie_fall.a3d");
  STRCPY(fall_name_2, "bigdaddy_rosie_fall.a3d");
  STRCPY(fire_name, "bigdaddy_rosie_fire.a3d");
  STRCPY(grenade_name, "bigdaddy_rosie_grenade.a3d");
  STRCPY(hit_name, "bigdaddy_rosie_hit_left_hand.a3d");
  STRCPY(hurt_name, "bigdaddy_rosie_hurt.a3d");
  STRCPY(hurt_electro_name, "bigdaddy_rosie_hurt_electrobolt.a3d");
  STRCPY(hurt_heavy_name, "bigdaddy_rosie_hurt_heavy.a3d");
  STRCPY(hurt_fire_name, "bigdaddy_rosie_hurt_incinerate.a3d");
  STRCPY(push_name, "bigdaddy_rosie_push.a3d");
  STRCPY(push_name_2, "bigdaddy_rosie_push.a3d");
  STRCPY(run_name, "bigdaddy_rosie_run.a3d");
  STRCPY(summon_name, "bigdaddy_rosie_summon_littlesister.a3d");
  STRCPY(walk_name, "bigdaddy_rosie_walk.a3d");
  STRCPY(strafe_left_name, "bigdaddy_rosie_streff_left.a3d");
  STRCPY(strafe_forward_name, "bigdaddy_rosie_streff_forward.a3d");
  slot = 0;
  do {
    file_name = (char *)((int)alert_name + 25 * slot * 4);
    if (file_name != NULL) {
      model->SetAnimationName(file_name, slot);
    }
    slot = (slot + 1) & 255;
  } while (slot < 23);
}

int BigDaddy::PlayAnimationSounds() {
  int animation;
  int swing_frame;
  App *app;
  int charge_frame;
  App *app2;
  App *app3;
  int walk_frame;
  App *app4;
  int attack_frame;
  App *app5;
  App *app6;

  if (is_active == 0) {
    return 0;
  }
  animation = model->GetAnimationSlot();
  if (animation != 16) {
    if (animation <= 16) {
      switch (animation) {
      case 9:
        swing_frame = model->GetCurrentFrame(1, 0);
        if (swing_frame != 6 && swing_frame != 11) {
          break;
        }
        app = GetApp();
        app->game->sound->Play(44);
        break;
      case 4:
        charge_frame = model->GetCurrentFrame(1, 0);
        if (charge_frame != 4) {
          if (charge_frame != 15) {
            return 0;
          }
          app2 = GetApp();
          app2->game->sound->StopAll(0);
        } else {
          app3 = GetApp();
          app3->game->sound->Play(42);
        }
        break;
      }
    } else if (animation != 17) {
      if (animation != 19) {
        return 0;
      }
      walk_frame = model->GetCurrentFrame(1, 0);
      if ((walk_frame != 0 && walk_frame != 10 && walk_frame != 19) || AT(int, &quad, 200) == 0) {
        return 0;
      }
      app4 = GetApp();
      app4->game->sound->Play(67);
    } else {
      attack_frame = model->GetCurrentFrame(1, 0);
      if (attack_frame != 6) {
        if (attack_frame != 10) {
          if (attack_frame != 11) {
            goto done;
          }
        } else {
          app5 = GetApp();
          app5->game->sound->StopAll(0);
          goto done;
        }
      }
      app6 = GetApp();
      app6->game->sound->Play(43);
    }
  } else {
    model->GetCurrentFrame(1, 0);
  }
done:;
  return 0;
}

int BigDaddy_PlayAttackAnimation(ThuggishSplicer *enemy) {
  App *app;
  int zero;
  int choice;
  AnimatedModel *model;
  AnimatedModel *model_again;
  Enemy *animation;
  int attack_count;

  if (enemy->health <= 0) {
    return 0;
  }
  if (enemy->behaviour == 8) {
    app = GetApp();
    app->game->sound->StopAll(0);
  }
  zero = 0;
  if (enemy->distance_to_target >= 0x140000) {
    if (enemy->model->GetAnimationSlot() != 10) {
      enemy->model->PlayAnimationSlot(10, 1);
    }
  } else {
    choice = enemy->attack_count % 3;
    if (choice == 0) {
      if (enemy->model->GetAnimationSlot() != 13) {
        model = enemy->model;
        animation = (Enemy *)13;
        model->PlayAnimationSlot((int)animation, 1);
      }
    } else {
      model_again = enemy->model;
      if (choice == 1) {
        if (model_again->GetAnimationSlot() != 11) {
          model = enemy->model;
          animation = (Enemy *)11;
          model->PlayAnimationSlot((int)animation, 1);
        }
      } else if (model_again->GetAnimationSlot() != 12) {
        model = enemy->model;
        animation = (Enemy *)12;
        model->PlayAnimationSlot((int)animation, 1);
      }
    }
    attack_count = enemy->attack_count + 1;
    enemy->attack_count = attack_count;
    if (attack_count <= 10) {
      return 0;
    }
  }
  enemy->attack_count = zero;
  return 0;
}

int BigDaddy::PushOutOfContact(Vec3 *contact_point, Vec3 *contact_normal) {
  Vec3 normal;
  Vec3 contact;
  Vec3 offset;
  Vec3 position;
  int difference[3];
  int normal_z;
  int overlap;
  int velocity_x;
  int scale;
  VelocityYz *velocity_yz;
  BigDaddy *object;

  contact.x = contact_point->x;
  contact.y = contact_point->y;
  contact.z = contact_point->z;
  normal.x = contact_normal->x;
  normal.y = contact_normal->y;
  normal_z = contact_normal->z;
  normal.y = 0;
  normal.z = normal_z;
  normal.Normalize();
  offset.Scale(&normal, 2);
  position.Add(right, &offset);
  dodge_direction.Copy2(&position);
  offset.x = 0;
  offset.y = 0;
  offset.z = 0;
  object = this;
  GET_POSITION(object, &position);
  ((Vec3 *)difference)->Subtract(&contact, &position);
  offset.Copy2((Vec3 *)difference);
  offset.y = 0;
  overlap = radius + move_speed - offset.Length();
  velocity_x = dodge_direction.x;
  if (overlap < 0) {
    overlap = 0;
  }
  scale = overlap >> 6;
  dodge_direction.x = (scale * (velocity_x >> 6) >> 10) * 64;
  velocity_yz = (VelocityYz *)&dodge_direction.y;
  velocity_yz->unknown_0 = 0;
  velocity_yz->unknown_4 = (scale * (dodge_direction.z >> 6) >> 10) * 64;
  return 0;
}

int BigDaddy::Render() {
  App *app;
  App *app2;
  App *app3;
  App *app4;

  if (corpse_box != NULL && is_dead == 0) {
    app = GetApp();
    app->game->renderer->SetDepthWrite(5);
    app2 = GetApp();
    app2->game->renderer->DrawModel(corpse_box, 1);
    app3 = GetApp();
    app3->game->renderer->SetDepthWrite(4);
  }
  app4 = GetApp();
  app4->game->renderer->DrawScaledModel(model, 1);
  if (kind == 2 && effect != NULL) {
    effect->Render();
  }
  DrawDebugPath();
  return 0;
}

int BigDaddy::Reset() {
  int is_defeated;

  if (is_solid != 0 && is_dead == 0) {
    is_defeated = this->is_defeated;
    if (is_defeated == 0) {
      is_provoked = 0;
      target = player_4;
      previous_position.Copy2(position);
    }
  }
  return 0;
}

int BigDaddy_ReturnToPreviousState(BigDaddy *big_daddy) {
  Machine *machine;
  PreviousState *previous_state;
  int owner;
  PreviousState *current_state;
  int exit_callback;
  int exit_owner;
  int enter_owner;

  if (big_daddy->model->IsAnimationFinished(1, 0) != 0) {
    machine = (Machine *)big_daddy->state_machine_2;
    previous_state = (PreviousState *)*(PlayerState **)&machine->name[4];
    if (previous_state != NULL) {
      owner = *(int *)&machine->type;
      if (owner != 0) {
        current_state = (PreviousState *)*(PlayerState **)&machine->name[0];
        *(PlayerState **)&machine->name[4] = (PlayerState *)current_state;
        if (current_state != NULL) {
          exit_callback = current_state->exit_callback;
          if (exit_callback != 0) {
            exit_owner = *(int *)&machine->type;
            ((Function)exit_callback)(exit_owner);
          }
        }
        *(PlayerState **)&machine->name[0] = (PlayerState *)previous_state;
        if (previous_state->callback != NULL) {
          enter_owner = *(int *)&machine->type;
          previous_state->callback(enter_owner);
        }
      }
    }
  }
  return 0;
}

BigDaddy *BigDaddy::SetState(int state_id) {
  if (state_id < 14) {
    return state_machine_2->ForceState(state_id);
  }
  return this;
}

// Makes the screen shake with the Big Daddy's footsteps, harder when close.
int BigDaddy::ShakeCameraOnStep() {
  Vec3 shake;
  unsigned int distance;
  int strength;
  int amount;
  int shake_y;

  distance = *(int *)&distance_to_player;
  if (distance < 9000 && distance > 4000) {
    strength = 1;
  check_step:;
    if (model->GetAnimationSlot() == 19) {
      switch (model->GetCurrentFrame(1, 0)) {
      default:
      no_shake:;
        shake.x = 0;
        shake.y = 0;
        shake.z = 0;
        ((PlayerCamera *)AT(Camera *, player_4, 696))->SetVelocity(&shake);
        break;
      case 0:
      case 10:
      case 19:
        amount = strength * 0x10000;
      shake_down:;
        shake_y = -amount;
      apply_shake:;
        shake.y = shake_y;
        shake.x = 0;
        shake.z = 0;
        ((PlayerCamera *)AT(Camera *, player_4, 696))->SetVelocity(&shake);
        break;
      case 1:
      case 9:
      case 11:
      case 18:
        amount = strength * 32768;
        goto shake_down;
      case 2:
      case 8:
      case 12:
      case 17:
        amount = strength * 16384;
        goto shake_down;
      case 3:
      case 4:
      case 5:
      case 6:
      case 7:
      case 13:
      case 14:
      case 15:
      case 16:
        goto no_shake;
      }
    } else if (model->GetAnimationSlot() == 16) {
      switch (model->GetCurrentFrame(1, 0)) {
      case 2:
        goto no_shake;
      default:
        goto no_shake;
      case 1:
      case 3:
      case 5:
      case 6:
        shake.y = -32768;
        shake.x = 0;
        shake.z = 0;
        ((PlayerCamera *)AT(Camera *, player_4, 696))->SetVelocity(&shake);
        break;
      case 0:
      case 4:
      case 7:
        shake_y = -65536;
        goto apply_shake;
      }
    } else {
      model->GetAnimationSlot();
    }
  } else {
    if (distance < 4000 && distance > 2000) {
      strength = 2;
      goto check_step;
    }
    if (distance < 2000) {
      strength = 3;
      goto check_step;
    }
  }
  return 0;
}

int BigDaddy_StartAttack(BigDaddy *big_daddy) {
  big_daddy->model->PlayAnimationSlot(6, 0);
  SendEntityEvent((int)GetApp()->game->dispatcher, big_daddy, big_daddy->little_sister, 0, 33, NULL);
  return 0;
}

int BigDaddy_StartWalking(BigDaddy *big_daddy) {
  big_daddy->PlayAnimation(19, 1);
  return 0;
}

// Keeps the Big Daddy going each frame, tracking the player and the Little Sister.
int BigDaddy::Update(BaseEngine *engine) {
  Vec3 difference;
  Vec3 other_position;
  Vec3 position;
  int is_active;
  int x;
  int z;
  char *angle;
  LittleSister *found_sister;
  int i;
  LittleSister *sister;
  Model *box;
  int is_box_shown;
  Model *dead_box;
  SectorSlot *sector_entry;
  SectorSlot *idle_sector_entry;
  BigDaddy *first_object;
  BigDaddy *second_object;
  BigDaddy *third_object;
  BigDaddy *fourth_object;
  BigDaddy *fifth_object;

  if (is_active_2 == 0) {
    this->is_active = 0;
  } else {
    is_active = GetApp()->game->IsEntityInWater(this);
    this->is_active = is_active;
    if (is_active != 0) {
      if (*&distance_to_player < 0x3f000000 || (unsigned int)(*(int *)&distance_to_player - 0x3f000000) < 0xff0000) {
        PlayAnimationSounds();
      }
      GET_POSITION(player_4, &other_position);
      first_object = this;
      GET_POSITION(first_object, &position);
      difference.Subtract(&other_position, &position);
      if (AbsInt(difference.y) < 0xc0000) {
        x = difference.x >> 16;
        z = difference.z >> 16;
        difference.y = 0;
        *(int *)&distance_to_player = z * z + x * x;
        difference.Normalize();
        angle = (char *)difference.Dot(player_4->facing);
        angle_to_player = angle;
        angle_to_player = (char *)((int)ArcCos((int)angle) >> 16);
      } else {
        angle_to_player = NULL;
        *(int *)&distance_to_player = 0x40000000;
      }
    } else {
      *(int *)&distance_to_player = 0x40000000;
    }
    if (little_sister != NULL) {
      GET_POSITION(little_sister, &other_position);
      second_object = this;
      GET_POSITION(second_object, &position);
      difference.Subtract(&other_position, &position);
      if (AbsInt(difference.y) < 0x1e0000) {
        difference.x >>= 16;
        difference.y >>= 16;
        difference.z >>= 16;
        distance_to_sister = difference.z * difference.z + (difference.y * difference.y + difference.x * difference.x);
      } else {
        distance_to_sister = 0x40000000;
      }
    } else {
      if ((int)this != -692) {
        found_sister = (LittleSister *)GetApp()->game->FindEntityByName(((char *)((int)this + 692)));
        little_sister = found_sister;
        if (found_sister != NULL) {
          list.path_length = 0;
          for (i = 0; little_sister->waypoint_count > i; i++) {
            list.Append(&little_sister->list.waypoints[i]);
          }
          sister = little_sister;
          waypoint_count = sister->waypoint_count;
          current_waypoint = sister->current_waypoint;
        }
      }
      distance_to_sister = 0x40000000;
    }
    if (grenade <= 0) {
      grenade = 0;
    }
    if (is_dead == 0) {
      CheckStillTargeted();
    } else if (GetApp()->game->level->state != 5 && Player_IsFacingTarget((PlayerView3 *)player_4, this) != 0) {
      AT(BigDaddy *, player_4, 712) = this;
      GetApp()->game->level->ChangeState(5, 10);
    }
    box = corpse_box;
    if (box != NULL) {
      if (is_defeated != 0) {
        box->SetYaw3(0);
        AT(int, &quad, 196) = 0;
      } else {
        if (is_provoked == 0) {
          is_hidden = 0;
          is_box_shown = 1;
        } else {
          is_hidden = 1;
          is_box_shown = 0;
        }
        box->SetYaw3(is_box_shown);
        if (is_dead != 0) {
          is_hidden = 0;
          is_moving = 0;
          dead_box = corpse_box;
          dead_box->SetYaw3(1);
        }
      }
      corpse_box->Update(0, 1);
    }
    if (is_defeated == 0 || unknown_328 != 0) {
      if (grenade <= 0) {
        state_machine_2->ChangeState(8, 0);
      }
      third_object = this;
      GET_POSITION(third_object, &difference);
      ApplyMovement();
      model->Update(0, 1);
      state_machine_2->BigDaddyStateMachineUpdate(engine);
      fourth_object = this;
      GET_POSITION(fourth_object, &other_position);
      if (1 != difference.Equals(&other_position)) {
        position.x = difference.x;
        position.y = difference.y;
        position.z = difference.z;
        previous_position.Copy2(&position);
        is_moving = 1;
        if (*(unsigned int *)&(*(Sectors *)&GetApp()->game->list_3).count > sector_index) {
          sector_entry = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index];
          sector_entry->sector->OpenDoorsFor(this);
        }
      } else {
        if ((*(unsigned char *)&state_machine_2->current_state->state_id == 6 ||
             *(unsigned char *)&state_machine_2->current_state->state_id == 11) &&
            *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_3).count > sector_index) {
          idle_sector_entry = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index];
          idle_sector_entry->sector->OpenDoorsFor(this);
        }
        is_moving = 0;
      }
      this->is_active = 1;
      fifth_object = this;
      fifth_object->UpdateFloorHeight();
    }
    UpdateModelVisibility();
    if (kind == 2 && effect != NULL) {
      effect->Update(NULL);
    }
    if (animation != 16) {
      if (animation == 19 || animation == 20) {
        move_speed = 0x10000;
      } else if (animation != 21) {
        move_speed = 0;
      } else {
        move_speed = 0x50000;
      }
    } else {
      move_speed = 0x50000;
    }
  }
  return 0;
}

int BigDaddy_UpdateApproach(BigDaddy *big_daddy) {
  Vec3 difference;
  Vec3 target_position;
  Vec3 position;
  Vec3 *direction;
  Vec3 *waypoint;
  int height_difference;
  Entity *target;
  Entity *other_target;
  BigDaddy *object;

  if (big_daddy->kind == 2) {
    big_daddy->FindPathTo(big_daddy->target);
  start_attack:;
    big_daddy->state_machine_2->ForceState(6);
  } else {
    if (big_daddy->kind != 1) {
      return 0;
    }
    GET_POSITION(big_daddy->target, &target_position);
    object = big_daddy;
    GET_POSITION(object, &position);
    difference.Subtract(&target_position, &position);
    difference.y = 0;
    big_daddy->model->FaceDirection(&difference);
    direction = &big_daddy->velocity;
    if (big_daddy->target == big_daddy->player_4) {
      if (big_daddy->distance_to_player < 2500) {
        if (big_daddy->distance_to_player > 1500 || big_daddy->distance_to_player < 650) {
          goto start_attack;
        }
        if ((unsigned int)big_daddy->list_2.path_length <= 1) {
          big_daddy->FindPathTo(big_daddy->target);
        }
        if (big_daddy->StepAlongPath(0xa0000) != 0) {
        attack_on_arrival:;
          big_daddy->state_machine_2->ForceState(6);
        }
        big_daddy->model->FaceDirection(direction);
        big_daddy->PlayAnimation(16, 1);
      } else {
        if ((unsigned int)big_daddy->list_2.path_length <= 1) {
          big_daddy->FindPathTo(big_daddy->target);
        } else {
          waypoint = big_daddy->list_2.waypoints;
          height_difference = waypoint->y - big_daddy->position->y;
          if (height_difference < 0) {
            height_difference = -height_difference;
          }
          if (height_difference > 0xf0000) {
            big_daddy->SetPosition(waypoint);
          }
        }
        if (big_daddy->StepAlongPath(0xa0000) == 0) {
          big_daddy->model->FaceDirection(direction);
          big_daddy->PlayAnimation(16, 1);
        } else {
          goto attack_on_arrival;
        }
      }
    } else {
      big_daddy->UpdateTargetAngle();
      if (big_daddy->target_distance_squared < 2500) {
        if (big_daddy->target_distance_squared <= 1500 && big_daddy->target_distance_squared >= 650) {
          if ((unsigned int)big_daddy->list_2.path_length <= 1) {
            target = big_daddy->target;
            big_daddy->FindPathTo(target);
          }
          if (big_daddy->StepAlongPath(0xa0000) == 0) {
            big_daddy->model->FaceDirection(direction);
            big_daddy->PlayAnimation(16, 1);
          } else {
            goto attack_on_arrival;
          }
        } else {
          goto start_attack;
        }
      } else {
        other_target = big_daddy->target;
        if (other_target->type == 0) {
          if ((unsigned int)big_daddy->list_2.path_length <= 1) {
            big_daddy->FindPathTo(other_target);
          }
        } else if ((unsigned int)big_daddy->list_2.path_length < 1) {
          big_daddy->FindPathTo(other_target);
        }
        if (big_daddy->StepAlongPath(0xa0000) == 0) {
          big_daddy->model->FaceDirection(direction);
          big_daddy->PlayAnimation(16, 1);
        } else {
          goto attack_on_arrival;
        }
      }
    }
  }
  return 0;
}

// Times the Big Daddy's drill hits to its animation.
int BigDaddy_UpdateAttack(BigDaddy *big_daddy) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int target_position[2];
    alignas(4) short damage;
  } together;
  auto &target_position = together.target_position;
  auto &damage = together.damage;
#else
  short damage;
  int target_position[2];
#endif
  Vec3 position;
  Message3 message;
  unsigned int frame;
  int swing_dispatcher;
  Targets *targets;
  int charge_dispatcher;
  int ticks_left;
  Entity *remaining;
  int grab_dispatcher;
  unsigned char timer_value;
  BigDaddy *object;

  if (big_daddy->target->is_dead != NULL) {
    big_daddy->is_provoked = 0;
    AT(unsigned char, (*(Vec3 *)&big_daddy->little_sister).x, 716) = 1;
    big_daddy->state_machine_2->ForceState(4);
  }
  GET_POSITION(big_daddy->target, (Vec3 *)target_position);
  object = big_daddy;
  GET_POSITION(object, &position);
  ((Vec3 *)&message)->Subtract((Vec3 *)target_position, &position);
  big_daddy->offset.Copy2((Vec3 *)&message);
  big_daddy->model->FaceDirection(&big_daddy->offset);
  big_daddy->UpdateTargetAngle();
  if (big_daddy->kind == 2) {
    big_daddy->UpdateGunAttack();
  } else {
    frame = big_daddy->model->GetCurrentFrame(1, 0) & 255;
    if (big_daddy->animation == 2) {
      if (!(frame == 0 || frame >= 10)) {
        big_daddy->model->MoveForward(0x30000);
      }
    }
    if (big_daddy->model->IsAnimationFinished(1, 0) != 0) {
      big_daddy->state_machine_2->ForceState(11);
    }
    switch (big_daddy->animation) {
    case 9:
      if (big_daddy->target_distance_squared >= 650 || frame != 4) {
        break;
      }
      damage = 15;
      swing_dispatcher = (int)GetApp()->game->dispatcher;
      message.type = 17;
      message.data = (char *)&damage;
      SendEntityEvent(swing_dispatcher, big_daddy, big_daddy->target, 0, message.type, message.data);
      targets = (Targets *)&big_daddy->target;
      if (targets->target != targets->player) {
        break;
      }
      ((PlayerCamera *)GetApp()->game->level->camera)->StartShake(2);
      break;
    case 2:
      if (big_daddy->target_distance_squared < 700) {
        if (frame == 8) {
          damage = 15;
          if (big_daddy->target == big_daddy->player_4) {
            Player_StartLowering((Player *)big_daddy->player_4, big_daddy->target);
            ((PlayerCamera *)GetApp()->game->level->camera)->StartShake(2);
          }
          grab_dispatcher = (int)GetApp()->game->dispatcher;
          message.type = 17;
          message.data = (char *)&damage;
          SendEntityEvent(grab_dispatcher, big_daddy, big_daddy->target, 0, message.type, message.data);
          big_daddy->grab_timer = 10;
        }
        if (big_daddy->target == big_daddy->player_4 && frame - 6 < 6) {
          AT(unsigned char, big_daddy->player_4, 1064) = 2;
        }
      }
      if (big_daddy->grab_timer == 0) {
        return 0;
      }
      big_daddy->grab_timer = (signed char)(big_daddy->grab_timer - 1);
      if (big_daddy->target != big_daddy->player_4) {
        return 0;
      }
      AT(unsigned char, big_daddy->player_4, 1064) = 5;
      timer_value = *(signed char *)&big_daddy->grab_timer;
      if (timer_value != 3) {
        return 0;
      }
      Player_StartRaising((Player *)big_daddy->player_4);
      break;
    case 4:
      if (big_daddy->target_distance_squared < 650 && frame == 2) {
        damage = 20;
        charge_dispatcher = (int)GetApp()->game->dispatcher;
        message.type = 17;
        message.data = (char *)&damage;
        SendEntityEvent(charge_dispatcher, big_daddy, big_daddy->target, 0, message.type, message.data);
        if (big_daddy->target == big_daddy->player_4) {
          ((PlayerCamera *)GetApp()->game->level->camera)->StartShake(2);
        }
        big_daddy->grab_timer = 10;
      count_down:;
        ticks_left = big_daddy->grab_timer - 1;
        remaining = (Entity *)(ticks_left & 255);
        big_daddy->grab_timer = (signed char)ticks_left;
        if (big_daddy->target != big_daddy->player_4) {
          return 0;
        }
        if ((int)remaining == 9) {
          Player_StartLowering((Player *)big_daddy->player_4, remaining);
        }
        if (big_daddy->grab_timer != 1) {
          return 0;
        }
        Player_StartRaising((Player *)big_daddy->player_4);
      } else {
        if (big_daddy->grab_timer == 0) {
          return 0;
        }
        goto count_down;
      }
      break;
    }
  }
  return 0;
}

int BigDaddy_UpdateChase(ThuggishSplicer *big_daddy) {
  App *app;
  BigDaddy *pending_alert;
  Entity *voice;
  AnimatedModel *model;
  Enemy *animation;

  if (big_daddy->behaviour == 8) {
    app = GetApp();
    app->game->sound->StopAll(0);
  }
  if (big_daddy->FindPathTo(big_daddy->target) != 0) {
    pending_alert = (BigDaddy *)big_daddy->has_pending_sound;
    if (pending_alert != NULL) {
      big_daddy->has_pending_sound = 0;
      voice = (Entity *)big_daddy->kind_2;
      switch ((int)voice) {
      case 4:
        voice = (Entity *)4;
      case 1:
      case 2:
      case 3:
        voice->PlayAlertSound();
        break;
      }
    }
  }
  if (big_daddy->behaviour == 10) {
    if (big_daddy->model->GetAnimationSlot() != 26) {
      model = big_daddy->model;
      animation = (Enemy *)26;
      model->PlayAnimationSlot((int)animation, 1);
    }
  } else if (big_daddy->list_2.path_length == 0) {
    if (big_daddy->model->GetAnimationSlot() != 18) {
      model = big_daddy->model;
      animation = (Enemy *)18;
      model->PlayAnimationSlot((int)animation, 1);
    }
  } else {
    if (big_daddy->model->GetAnimationSlot() == 19) {
      return 0;
    }
    model = big_daddy->model;
    animation = (Enemy *)19;
    model->PlayAnimationSlot((int)animation, 1);
  }
  return 0;
}

int BigDaddy_UpdateElectrified(BigDaddy *big_daddy) {
  if (big_daddy->harvest_timer <= 0) {
    big_daddy->harvest_timer = 0;
    big_daddy->state_machine_2->ChangeState(6, 0);
    big_daddy->is_stunned = 0;
    (*GetApp()->game->level->effects->splicer_shocks)->time_left = 0;
    big_daddy->unknown_324 = 255;
    big_daddy->is_stunned = 0;
  }
  big_daddy->harvest_timer--;
  return 0;
}

int BigDaddy::UpdateFloorHeight() { floor_height = (int)model->position_y - 0x30000; }

// The Big Daddy walks around with the Little Sister and takes her to vents.
int BigDaddy_UpdateFollowSister(BigDaddy *big_daddy) {
  Vec3 position;
  Vec3 sister_position;
  int difference[3];
  Vec3 *direction;
  int *vents_left;
  int sister;
  PointList *path;
  Vec3 *destination;
  BigDaddy *object;
  BigDaddy *walker;

  if (big_daddy->is_provoked != 0) {
    big_daddy->state_machine_2->ForceState(11);
  }
  direction = &big_daddy->velocity;
  switch (AT(unsigned char, (*(Vec3 *)&big_daddy->little_sister).x, 716)) {
  default:
    break;
  case 7:
    if (big_daddy->distance_to_sister < 60) {
      big_daddy->PlayAnimation(0, 1);
    } else {
      goto walk_with_sister;
    }
    break;
  case 1:
  case 4:
  walk_with_sister:;
    if (big_daddy->model->IsAnimationFinished(1, 0) != 0) {
      path = &big_daddy->list_2;
      if (big_daddy->list_2.path_length == 0) {
        big_daddy->FindPathTo((Entity *)(*(Vec3 *)&big_daddy->little_sister).x);
        big_daddy->PlayAnimation(19, 1);
        if (big_daddy->list_2.path_length == 0) {
          destination = (Vec3 *)AT(int, (*(Vec3 *)&big_daddy->little_sister).x, 104);
          path->Append(destination);
        }
      }
      if (big_daddy->distance_to_sister < 800) {
        big_daddy->PlayAnimation(0, 1);
        big_daddy->harvest_timer = 0;
      } else {
        walker = big_daddy;
        GET_POSITION(walker, &position);
        GET_POSITION((*(Vec3 *)&big_daddy->little_sister).x, &sister_position);
        if (GetApp()->game->level->collision->TraceSight(&position, &sister_position, big_daddy, 5)->kind != 1) {
          big_daddy->list_2.path_length = 0;
          path->Append((Vec3 *)AT(int, (*(Vec3 *)&big_daddy->little_sister).x, 104));
          big_daddy->path_index = 0;
          big_daddy->PlayAnimation(19, 1);
          return 1;
        }
        big_daddy->PlayAnimation(19, 1);
      }
    }
    big_daddy->FollowPath();
    big_daddy->model->FaceDirection(direction);
    big_daddy->ShakeCameraOnStep();
    break;
  case 5:
    if ((unsigned int)big_daddy->list_2.path_length > 1) {
      break;
    }
    if ((int)GetApp()->game->level->collision->tree->GetDistance(
            big_daddy->position, (Vec3 *)((*(Vec3 *)&big_daddy->little_sister).x + 688)) > 0xa0000) {
      big_daddy->PlayAnimation(19, 0);
      big_daddy->StepAlongPath(0xa0000);
    } else {
      if (big_daddy->model->IsAnimationFinished(1, 0) != 0) {
        big_daddy->PlayAnimation(0, 0);
      }
      GET_POSITION(AT(int, (*(Vec3 *)&big_daddy->little_sister).x, 684), &position);
      object = big_daddy;
      GET_POSITION(object, &sister_position);
      ((Vec3 *)difference)->Subtract(&position, &sister_position);
      direction->Copy2((Vec3 *)difference);
      big_daddy->model->FaceDirection(direction);
      if (big_daddy->harvest_timer > 0) {
        big_daddy->harvest_timer--;
      } else {
        if (AT(int, (*(Vec3 *)&big_daddy->little_sister).x, 572) > 0) {
          big_daddy->PlayAnimation(17, 0);
          big_daddy->harvest_timer = 200;
        }
        vents_left = (int *)((*(Vec3 *)&big_daddy->little_sister).x + 572);
        (*vents_left)--;
      }
    }
    if (big_daddy->list_2.path_length == 0) {
      sister = (*(Vec3 *)&big_daddy->little_sister).x;
      big_daddy->BuildPathTo((Vec3 *)(sister + 688));
    }
    break;
  case 3:
    big_daddy->state_machine_2->ChangeState(5, 0);
  case 0:
  case 2:
  case 6:
    break;
  }
  return 0;
}

// Keeps the Big Daddy with its Little Sister and fights whoever gets close.
int BigDaddy_UpdateGuardSister(BigDaddy *big_daddy) {
  Vec3 direction;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int sister_position[2];
    alignas(4) short damage;
  } together;
  auto &sister_position = together.sister_position;
  auto &damage = together.damage;
#else
  short damage;
  int sister_position[2];
#endif
  Vec3 own_position;
  int player;
  Vec3 *waypoint;
  int waypoint_y;
  RayHit *hit;
  Entity *hit_entity;
  Enemy *animation;
  int frame;
  char *speed;
  Entity *target;
  int player_object;
  BigDaddy *big_daddy_object;

  if (big_daddy->is_provoked != 0) {
    big_daddy->state_machine_2->ForceState(11);
  }
  switch (big_daddy->little_sister->step_2) {
  case 3:
    player = (int)big_daddy->little_sister->target;
    big_daddy->target = (Entity *)player;
    player_object = player;
    GET_POSITION(player_object, (Vec3 *)sister_position);
    big_daddy_object = big_daddy;
    GET_POSITION(big_daddy_object, &own_position);
    direction.Subtract((Vec3 *)sister_position, &own_position);
    big_daddy->model->FaceDirection(&direction);
    if (big_daddy->little_sister->model->GetAnimationSlot() == 3) {
      GET_POSITION(big_daddy->little_sister, (Vec3 *)sister_position);
      sister_position[1] += 0x60000;
      waypoint = (Vec3 *)Vec3List_At((PathPoints *)&big_daddy->little_sister->list,
                                     big_daddy->little_sister->current_waypoint);
      own_position.x = waypoint->x;
      waypoint_y = waypoint->y;
      own_position.y = waypoint_y;
      own_position.z = waypoint->z;
      own_position.y = waypoint_y + 0x60000;
      hit = GetApp()->game->level->collision->TraceSight((Vec3 *)sister_position, &own_position,
                                                         big_daddy->little_sister, 5);
      switch ((unsigned int)hit->kind) {
      case 2:
        hit_entity = hit->entity;
        if ((int)hit_entity != (int)big_daddy) {
          goto keep_waiting;
        }
      case 0:
      case 1:
        big_daddy->little_sister->UpdateWaitForPlayer();
        if (big_daddy->little_sister->step_2 != 3) {
          break;
        }
      default:
        goto keep_waiting;
      }
    } else {
    keep_waiting:;
      big_daddy->little_sister->step_2 = 3;
      if (big_daddy->model->IsAnimationFinished(1, 0) != 0) {
        if (big_daddy->distance_to_player <= 800) {
          if (big_daddy->animation != 14) {
            animation = (Enemy *)14;
          play_animation:;
            big_daddy->PlayAnimation((int)animation, 1);
          } else {
            if (big_daddy->kind == 1) {
              big_daddy->PlayAnimation(18, 1);
              damage = 1;
              SendEntityEvent((int)GetApp()->game->dispatcher, big_daddy, big_daddy->target, 0, 17, (char *)&damage);
            } else {
              big_daddy->PlayAnimation(1, 1);
              damage = 1;
              SendEntityEvent((int)GetApp()->game->dispatcher, big_daddy, big_daddy->target, 0, 17, (char *)&damage);
              if ((int)big_daddy->target == (int)big_daddy->player_4) {
                AT(short, big_daddy->player_4, 656) = 0;
              }
            }
            if (big_daddy->distance_to_player < 500) {
              animation = (Enemy *)19;
              goto play_animation;
            }
          }
        } else {
          animation = (Enemy *)19;
          goto play_animation;
        }
      }
      frame = big_daddy->model->GetCurrentFrame(1, 0);
      switch (big_daddy->animation) {
      case 19:
        if (big_daddy->distance_to_player < 500) {
          speed = (char *)-(int)big_daddy->move_speed;
          big_daddy->model->MoveForward((int)speed);
        } else if (big_daddy->distance_to_player >= 800) {
          speed = (char *)big_daddy->move_speed;
          big_daddy->model->MoveForward((int)speed);
        } else {
          big_daddy->PlayAnimation(14, 1);
        }
        break;
      case 14:
        if (big_daddy->distance_to_player > 800) {
          break;
        }
        if ((unsigned int)(frame & 255) >= 6) {
          target = big_daddy->player_4;
          AT(unsigned char, target, 1064) = 2;
        }
        break;
      }
    }
    break;
  case 1:
    big_daddy->harvest_timer = 20;
    big_daddy->state_machine_2->ForceState(4);
    break;
  }
  return 0;
}

// The gun-carrying Big Daddy circles around, keeps its distance and shoots.
int BigDaddy::UpdateGunAttack() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    Point3 point;
    PointZ point_z;
  } together;
  auto &point = together.point;
  auto &point_z = together.point_z;
#else
  PointZ point_z;
  Point3 point;
#endif
  Offset offset;
  Scratch3 scratch;
  Vec3 *direction;
  CollisionWorld *collision;
  int next_step;
  int step;
  int distance_to_target;
  int should_change;
  Vec3 *current_position;
  CollisionWorld *back_collision;
  Vec3 *forward_position;
  CollisionWorld *forward_collision;
  Vec3 *right_position;
  CollisionWorld *right_collision;
  Vec3 *left_position;
  CollisionWorld *left_collision;
  int new_step;
  int speed;
  Enemy *animation;
  CollisionWorld *aim_collision;
  RayHit *trace;
  unsigned char clear_count;
  unsigned short damage_value;
  Entity *target;
  Entity *player;
  int dispatcher;
  SoundPlayer *sound;
  int length;
  int sound_name;
  int name_data;
  BigDaddy *object;
  BigDaddy *viewer;

  direction = &velocity;
  if ((unsigned int)list_2.path_length > 1) {
    FollowPath();
    if (this->target == player_4 || model->IsAnimationFinished(1, 0) != 0) {
      collision = GetApp()->game->level->collision;
      object = this;
      GET_POSITION(object, (Vec3 *)&point);
      GET_POSITION(this->target, (Vec3 *)&offset);
      scratch.unknown_0 = 5;
      if (collision->TraceSight((Vec3 *)&point, (Vec3 *)&offset, this, scratch.unknown_0)->kind != 1) {
        list_2.path_length = 0;
      }
      model->FaceDirection(direction);
      if (model->IsAnimationFinished(1, 0) != 0) {
        attack_step++;
        move_choice = (signed char)((unsigned int)AEE_GETUPTIMEMS() % 3);
        PlayAnimation(16, 1);
      }
    } else {
      goto manoeuvre;
    }
  } else {
  manoeuvre:;
    should_change = 0;
    if (model->IsAnimationFinished(1, 0) != 0) {
      next_step = attack_step + 1;
      if ((next_step & 1) == 0) {
        should_change = 1;
      }
      attack_step = next_step;
    }
    step = attack_step;
    distance_to_target = target_distance_squared;
    if (step > 10) {
      attack_step = 0;
      should_change = 1;
    }
    if (distance_to_target <= 400) {
      move_speed = 0x50000;
      if (should_change != 0) {
        attack_step = 0;
        move_choice = 3;
      }
    }
    switch ((unsigned int)move_choice) {
    case 3:
      if (distance_to_target <= 400 || should_change == 0) {
        current_position = position;
        point.unknown_0 = current_position->x;
        point.unknown_4 = current_position->y;
        point_z.name_data = current_position->z;
        ((Vec3 *)&offset)->Scale(facing, 0x60000);
        ((Vec3 *)&scratch)->Subtract((Vec3 *)&point, (Vec3 *)&offset);
        ((Vec3 *)&point)->Copy2((Vec3 *)&scratch);
        back_collision = GetApp()->game->level->collision;
        scratch.unknown_0 = 5;
        if (back_collision->TraceSight(position, (Vec3 *)&point, this, scratch.unknown_0)->kind == 1) {
          attack_step = 0;
          if (target_distance_squared <= 900) {
            if ((AEE_GETUPTIMEMS() & 1) == 0) {
            next_step_2:;
              move_choice = 0;
            } else {
              move_choice = 1;
            }
          } else {
            move_choice = 2;
          }
        }
      } else {
        move_choice = 1;
      }
      break;
    case 0:
      if (should_change == 0) {
        left_position = position;
        point.unknown_0 = left_position->x;
        point.unknown_4 = left_position->y;
        point_z.name_data = left_position->z;
        ((Vec3 *)&offset)->Scale(right, 0xa0000);
        ((Vec3 *)&scratch)->Add((Vec3 *)&point, (Vec3 *)&offset);
        ((Vec3 *)&point)->Copy2((Vec3 *)&scratch);
        left_collision = GetApp()->game->level->collision;
        scratch.unknown_0 = 5;
        if (left_collision->TraceSight(position, (Vec3 *)&point, this, scratch.unknown_0)->kind == 1) {
          attack_step = 0;
          move_choice = 1;
        }
      } else {
        move_choice = 2;
      }
      break;
    case 1:
      if (should_change != 0) {
      next_step_3:;
        move_choice = 3;
      } else {
        right_position = position;
        point.unknown_0 = right_position->x;
        point.unknown_4 = right_position->y;
        point_z.name_data = right_position->z;
        ((Vec3 *)&offset)->Scale(right, 0xa0000);
        ((Vec3 *)&scratch)->Subtract((Vec3 *)&point, (Vec3 *)&offset);
        ((Vec3 *)&point)->Copy2((Vec3 *)&scratch);
        right_collision = GetApp()->game->level->collision;
        scratch.unknown_0 = 5;
        if (right_collision->TraceSight(position, (Vec3 *)&point, this, scratch.unknown_0)->kind == 1) {
          attack_step = 0;
          goto next_step_2;
        }
      }
      break;
    case 2:
      if (should_change == 0) {
        forward_position = position;
        point.unknown_0 = forward_position->x;
        point.unknown_4 = forward_position->y;
        point_z.name_data = forward_position->z;
        ((Vec3 *)&offset)->Scale(facing, 0x50000);
        ((Vec3 *)&scratch)->Add((Vec3 *)&point, (Vec3 *)&offset);
        ((Vec3 *)&point)->Copy2((Vec3 *)&scratch);
        forward_collision = GetApp()->game->level->collision;
        scratch.unknown_0 = 5;
        if (forward_collision->TraceSight(position, (Vec3 *)&point, this, scratch.unknown_0)->kind == 1) {
          attack_step = 0;
          goto next_step_3;
        }
      } else {
        goto next_step_2;
      }
      break;
    }
    new_step = attack_step;
    if (new_step == 1) {
      if (target_distance_squared >= 2000) {
        move_choice = 2;
      next_step_4:;
        if (move_speed == 0) {
          move_speed = 0x10000;
        }
        PlayAnimation(20, 1);
        speed = move_speed;
        model->MoveForward(speed);
      } else {
      next_step_5:;
        if (move_choice == 2) {
          goto next_step_4;
        }
        if (move_choice == 3) {
          if (move_speed == 0) {
            move_speed = 0x50000;
          }
          PlayAnimation(20, 1);
          speed = -move_speed;
          model->MoveForward(speed);
        } else if (move_choice == 0) {
          move_speed = 0x10000;
          PlayAnimation(21, 1);
          model->MoveLeft(move_speed);
        } else if (move_choice == 1) {
          move_speed = 0x10000;
          PlayAnimation(21, 1);
          model->MoveRight(move_speed);
        } else {
        next_step_6:;
          animation = (Enemy *)7;
        next_step_7:;
          PlayAnimation((int)animation, 1);
        }
      }
    } else {
      if (new_step < 9) {
        if (new_step == 2) {
          animation = (Enemy *)8;
          goto next_step_7;
        }
        if (new_step != 5 && new_step != 7) {
          goto next_step_5;
        }
      }
      goto next_step_6;
    }
    if (model->GetCurrentFrame(1, 0) == 5) {
      aim_collision = GetApp()->game->level->collision;
      GET_POSITION(this->target, (Vec3 *)&point);
      scratch.unknown_0 = 0;
      trace = aim_collision->TraceMovement(position, (Vec3 *)&point, this, (char *)scratch.unknown_0);
      if (trace->kind == 2) {
        if (trace->entity->id == id) {
        next_step_8:;
          clear_count = *(signed char *)&grab_timer;
          grab_timer = (signed char)(clear_count + 1);
          if ((unsigned int)((clear_count + 1) & 255) >= 10) {
            grab_timer = 10;
          }
        } else {
          grab_timer = 0;
        }
      } else {
        if (trace->kind == 0) {
          goto next_step_8;
        }
        grab_timer = 0;
      }
      if (model->GetAnimationSlot() == 8) {
        LaunchProjectile();
      }
      if (model->GetAnimationSlot() == 7) {
        behaviour = 0;
        *(short *)&point_z = GetApp()->game->level->values->big_daddy_gun_damage;
        if (this->target != player_4) {
          damage_value = *(short *)&point_z;
          *(short *)&point_z = damage_value * 3;
        }
        if (grab_timer == 0) {
          target = this->target;
          player = player_4;
          if (target == player) {
            FindPathTo(this->target);
            goto face_target;
          }
        }
        dispatcher = (int)GetApp()->game->dispatcher;
        scratch.unknown_0 = 17;
        scratch.point_z = (int)&point_z;
        SendEntityEvent(dispatcher, this, this->target, 0, scratch.unknown_0, (char *)scratch.point_z);
      }
      if (grab_timer == 0) {
        FindPathTo(this->target);
      }
    } else if (model->GetCurrentFrame(1, 0) == 1 && model->GetAnimationSlot() == 7) {
      if (has_gun_sound != 0) {
        sound = GetApp()->game->sound;
        point_z.name_data = 0;
        point.unknown_0 = (int)"shotgun_fire.qcp";
        point.unknown_4 = 0;
        offset.sound_name = (int)"shotgun_fire.qcp";
        length = (int)((String *)&point_z)->TextLength("shotgun_fire.qcp");
        if (((String *)&point_z)->Allocate(length) != NULL) {
          *(int *)point_z.name_data = length;
          sound_name = offset.sound_name;
          ((String *)&point_z)->CopyChars((char *)sound_name);
        }
        if (point.unknown_4 != 0) {
          operator delete[]((void *)point.unknown_0);
        }
        sound->PlayFile((String *)&point_z);
        name_data = point_z.name_data;
        FREE(name_data);
      }
      model->GetBone(10);
      model->GetBone(10);
      model->GetBone(10);
      GET_POSITION(this->target, (Vec3 *)&offset);
      ((Vec3 *)&point)->Copy2((Vec3 *)&offset);
      point.unknown_4 += 0xa0000;
    }
  face_target:;
    GET_POSITION(this->target, (Vec3 *)&point);
    viewer = this;
    GET_POSITION(viewer, (Vec3 *)&offset);
    ((Vec3 *)&scratch)->Subtract((Vec3 *)&point, (Vec3 *)&offset);
    direction->Copy2((Vec3 *)&scratch);
    direction->Normalize();
    model->FaceDirection(direction);
  }
  return 0;
}

int BigDaddy_UpdateHitState(BigDaddy *big_daddy) {
  if (big_daddy->grenade < 0) {
    big_daddy->state_machine_2->ChangeState(8, 0);
  }
  big_daddy->state_machine_2->ChangeState(11, 0);
  return 0;
}

int BigDaddy_UpdateSpecialMove(BigDaddy *big_daddy) {
  if (big_daddy->model->IsAnimationFinished(1, 0) != 0) {
    big_daddy->state_machine_2->ChangeState(6, 0);
  }
  return 1;
}

int BigDaddy_UpdateSwipeAttack(BigDaddy *big_daddy) {
  Vec3 target_position;
  Vec3 position;
  Scratch4 scratch;
  int events;
  AnimatedModel *state_machine;
  BigDaddy *self_big_daddy;

  if (big_daddy->model->GetCurrentFrame(1, 0) == 5 && big_daddy->target_distance_squared < 600) {
    events = (int)GetApp()->game->dispatcher;
    scratch.unknown_0 = NULL;
    SendEntityEvent(events, big_daddy, big_daddy->target, 0, 17, scratch.unknown_0);
  }
  GET_POSITION(big_daddy->target, &target_position);
  self_big_daddy = big_daddy;
  GET_POSITION(self_big_daddy, &position);
  ((Vec3 *)&scratch)->Subtract(&target_position, &position);
  big_daddy->offset.Copy2((Vec3 *)&scratch);
  big_daddy->PlayAnimation(2, 1);
  if (big_daddy->model->IsAnimationFinished(1, 0) != 0) {
    big_daddy->harvest_timer = 40;
    state_machine = big_daddy->state_machine_2;
    state_machine->ForceState(11);
  }
  return 0;
}

BigDaddy::~BigDaddy() {
  unsigned int index;
  Slot24 *slot;
  DoomedState *state;
  DoomedState *doomed_state;

  if (state_machine_2 != NULL) {
    delete state_machine_2;
    state_machine_2 = NULL;
  }
  list.path_length = 0;
  index = 0;
  do {
    slot = (Slot24 *)((int)this + index * 4);
    state = slot->doomed_state;
    if (state != NULL) {
      doomed_state = state;
      VCALL(doomed_state, OBJECT_DESTROY)(doomed_state, 1);
      slot->doomed_state = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 14);
  if (effect != NULL) {
    delete effect;
    effect = NULL;
  }
}
