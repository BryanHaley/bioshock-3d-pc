// The Big Daddy: guarding his Little Sister, drilling, shooting and dying.

#include "bioshock.h"

BigDaddy *BigDaddy_Create(BigDaddy *big_daddy, char *name, int is_scripted) {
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
  StateThreeHandlers *state_three_handlers;
  StateFour2 *state_four;
  StateFourHandlers *state_four_handlers;
  StateFive *state_five;
  StateFiveHandlers *state_five_handlers;
  StateSix2 *state_six;
  StateSixHandlers *state_six_handlers;
  StateSeven2 *state_seven;
  StateSevenHandlers *state_seven_handlers;
  StateEight2 *state_eight;
  StateEightHandlers *state_eight_handlers;
  StateNine *state_nine;
  StateNineHandlers *state_nine_handlers;
  StateTen2 *state_ten;
  StateTenHandlers *state_ten_handlers;
  StateEleven2 *state_eleven;
  StateElevenHandlers *state_eleven_handlers;
  Slots *state_zero;
  StateZeroHandlers *state_zero_handlers;
  StateTwelve2 *state_twelve;
  StateTwelveHandlers *state_twelve_handlers;
  Vent2 *state_thirteen;

  if (big_daddy == NULL) {
    big_daddy = (BigDaddy *)operator_new(1040);
    if (big_daddy == NULL) {
      big_daddy = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    AnimatedEntity_Create((EntityView *)big_daddy, name);
    big_daddy->look_target = big_daddy;
    big_daddy->unknown_23c = 0;
    big_daddy->unknown_26c = 0;
    big_daddy->methods = (int)BigDaddy_methods;
    Quad_CreateWithoutEngine(&big_daddy->quad);
    big_daddy->quad.u_right = 0;
    model = AnimatedModel_Create(NULL, GetApp()->game->engine);
    big_daddy->model = model;
    big_daddy->little_sister = NULL;
    big_daddy->position = (int)&model->position;
    big_daddy->facing = (int)&model->forward;
    big_daddy->right = (int)&model->right;
    big_daddy->is_defeated = is_scripted;
    big_daddy->health = 0;
    big_daddy->unknown_328 = 0;
    slots = &big_daddy->slots;
    machine = (AnimatedModel *)operator_new(20);
    if (machine != NULL) {
      machine->methods = (Block31 *)table_11;
      machine->owner = big_daddy;
      machine->current_state = NULL;
      machine->states = (int)slots;
      machine->previous_state = NULL;
    }
    big_daddy->state_machine = machine;
    index = 0;
    do {
      state = (DoomedState *)operator_new(188);
      if (state != NULL) {
        state->unknown_0 = (int)table_3;
        state->state_id = (signed char)index;
        state->owner = (Steinman *)big_daddy;
        state->transition_count = 0;
      }
      *(int *)((int)big_daddy + index * 4 + 632) = (int)state;
      index = (index + 1) & 255;
    } while (index < 14);
    state_one = big_daddy->state_one;
    state_one->enter = (int)BigDaddy_EnterIdleState;
    state_one->update = (int)BigDaddy_EnterFollowState;
    state_one->exit = (int)BigDaddy_LeaveState;
    state_two = big_daddy->state_two;
    state_two->enter = (int)BigDaddy_EnterWalk;
    state_two_handlers = (StateTwoHandlers *)((int)state_two + 12);
    state_two_handlers->update = (int)Enemy_ResumeIfFlagged;
    state_two_handlers->exit = (int)BigDaddy_LeaveState;
    state_three = big_daddy->state_three;
    state_three->enter = (int)BigDaddy_EnterNothing2;
    state_three_handlers = (StateThreeHandlers *)((int)state_three + 12);
    state_three_handlers->update = (int)BigDaddy_UpdateNothing;
    state_three_handlers->exit = (int)BigDaddy_LeaveState;
    state_four = big_daddy->state_four;
    state_four->enter = (int)BigDaddy_StartWalking;
    state_four_handlers = (StateFourHandlers *)((int)state_four + 12);
    state_four_handlers->update = (int)BigDaddy_UpdateFollowSister;
    state_four_handlers->exit = (int)BigDaddy_LeaveState;
    state_five = big_daddy->state_five;
    state_five->enter = (int)BigDaddy_EnterGuardSister;
    state_five_handlers = (StateFiveHandlers *)((int)state_five + 12);
    state_five_handlers->update = (int)BigDaddy_UpdateGuardSister;
    state_five_handlers->exit = (int)BigDaddy_LeaveState;
    state_six = big_daddy->state_six;
    state_six->enter = (int)BigDaddy_ChooseAttack;
    state_six_handlers = (StateSixHandlers *)((int)state_six + 12);
    state_six_handlers->update = (int)BigDaddy_UpdateAttack;
    state_six_handlers->exit = (int)BigDaddy_LeaveState;
    state_seven = big_daddy->state_seven;
    state_seven->enter = (int)BigDaddy_EnterNothing;
    state_seven_handlers = (StateSevenHandlers *)((int)state_seven + 12);
    state_seven_handlers->update = (int)BigDaddy_UpdateHitState;
    state_seven_handlers->exit = (int)BigDaddy_LeaveState;
    state_eight = big_daddy->state_eight;
    state_eight->enter = (int)BigDaddy_StartAttack;
    state_eight_handlers = (StateEightHandlers *)((int)state_eight + 12);
    state_eight_handlers->update = (int)BigDaddy_FindTarget;
    state_eight_handlers->exit = (int)BigDaddy_LeaveState;
    state_nine = big_daddy->state_nine;
    state_nine->enter = (int)BigDaddy_FaceTarget;
    state_nine_handlers = (StateNineHandlers *)&state_nine->update;
    state_nine_handlers->update = (int)BigDaddy_ReturnToPreviousState;
    state_nine_handlers->exit = (int)BigDaddy_LeaveState;
    state_ten = big_daddy->state_ten;
    state_ten->enter = (int)BigDaddy_EnterFaceState;
    state_ten_handlers = (StateTenHandlers *)((int)state_ten + 12);
    state_ten_handlers->update = (int)BigDaddy_UpdateSwipeAttack;
    state_ten_handlers->exit = (int)BigDaddy_LeaveState;
    state_eleven = big_daddy->state_eleven;
    state_eleven->enter = (int)Enemy_UpdateStun;
    state_eleven_handlers = (StateElevenHandlers *)((int)state_eleven + 12);
    state_eleven_handlers->update = (int)BigDaddy_UpdateApproach;
    state_eleven_handlers->exit = (int)BigDaddy_LeaveState;
    state_zero = big_daddy->slots;
    state_zero->enter = (int)BigDaddy_EnterFirstState;
    state_zero_handlers = (StateZeroHandlers *)((int)state_zero + 12);
    state_zero_handlers->update = (int)BigDaddy_EndStun;
    state_zero_handlers->exit = (int)BigDaddy_LeaveState;
    state_twelve = big_daddy->state_twelve;
    state_twelve->enter = (int)Enemy_StartSpecialAnimation;
    state_twelve_handlers = (StateTwelveHandlers *)((int)state_twelve + 12);
    state_twelve_handlers->update = (int)BigDaddy_UpdateSpecialMove;
    state_twelve_handlers->exit = (int)BigDaddy_LeaveState;
    state_thirteen = big_daddy->vent;
    state_thirteen->enter = (int)BigDaddy_EnterElectrified;
    state_thirteen->update = (int)BigDaddy_UpdateElectrified;
    state_thirteen->exit = (int)NitroSplicer_StopElectrified;
    big_daddy->radius = 0xc0000;
    big_daddy->sector = 65535;
    big_daddy->unknown_130 = 0x5a0000;
    big_daddy->target = Game_FindEntityByName(GetApp()->game, "player");
    big_daddy->grenade = 300;
    big_daddy->variant = 100;
    big_daddy->player = Game_FindEntityByName(GetApp()->game, "player");
    VCALL(&big_daddy->quad, QUAD_INITIALISE)(&big_daddy->quad, GetApp()->game->engine);
    Quad_SetColour(&big_daddy->quad, 0x10000, 0, 0x10000, 0x10000);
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
    Quad_SetCorners(&big_daddy->quad, &top_left, &top_right, &bottom_right, &bottom_left);
    Quad_SetTranslation(&big_daddy->quad, 0, 0, 0);
    big_daddy->is_in_hazard = 0;
  }
  return big_daddy;
}

void BigDaddy_CheckStillTargeted(BigDaddy *big_daddy) {
  Vec3 to_enemy;
  Vec3 facing;
  Vec3 player_position;
  Vec3 *player_facing;
  int facing_z;
  int is_dead;
  BigDaddy *object;

  if (big_daddy->player->last_hit_target == big_daddy) {
    object = big_daddy;
    VCALL(object, ENTITY_GET_POSITION)(&facing, object);
    VCALL(big_daddy->player, ENTITY_GET_POSITION)(&player_position, big_daddy->player);
    Vec3_Subtract(&to_enemy, &facing, &player_position);
    to_enemy.x >>= 8;
    to_enemy.z >>= 8;
    player_facing = big_daddy->player->facing;
    facing.x = player_facing->x;
    facing.y = player_facing->y;
    facing_z = player_facing->z;
    to_enemy.y = 0;
    facing.z = facing_z;
    facing.y = 0;
    Vec3_Normalize(&to_enemy);
    Vec3_Normalize(&facing);
    if ((int)ArcCos((int)Vec3_Dot(&to_enemy, &facing)) >> 16 <= 30) {
      is_dead = big_daddy->is_dead;
      if (is_dead == 0) {
        return;
      }
    }
    big_daddy->player->last_hit_target = NULL;
    return;
  }
}

int BigDaddy_ChooseAttack(Enemy *big_daddy) {
  Vec3 target_position;
  Vec3 position;
  int difference[3];
  Enemy *animation;
  Enemy *object;

  if (big_daddy->target->is_dead != NULL) {
    if (big_daddy->target != big_daddy->player_4) {
      big_daddy->target = big_daddy->player_4;
    } else {
      big_daddy->is_provoked = 0;
      AT(unsigned char, big_daddy->little_sister.x, 716) = 1;
      BigDaddyStateMachine_ForceState(big_daddy->state_machine_2, 4);
    }
  }
  if (big_daddy->kind != 2) {
    big_daddy->grab_timer = 0;
    Enemy_UpdateTargetAngle(big_daddy);
    if (big_daddy->target_distance_squared > 1500) {
      animation = (Enemy *)2;
    } else {
      VCALL(big_daddy->target, ENTITY_GET_POSITION)(&target_position, big_daddy->target);
      object = big_daddy;
      VCALL(object, ENTITY_GET_POSITION)(&position, object);
      Vec3_Subtract((Vec3 *)difference, &target_position, &position);
      Vec3_Copy((Vec3 *)&big_daddy->aim_target, (Vec3 *)difference);
      if (AEE_GETUPTIMEMS() % 100 > 50) {
        animation = (Enemy *)4;
      } else {
        animation = (Enemy *)9;
      }
    }
    Enemy_PlayAnimation(big_daddy, (int)animation, 1);
  }
  return 0;
}

void BigDaddy_DrawDebugPath(BigDaddy *big_daddy) {
  unsigned int index;
  EdgePoint *first_point;
  int next;
  EdgePoint *points;

  if (*(unsigned int *)&big_daddy->path_length >= 1) {
    index = 0;
    while ((unsigned int)(big_daddy->path_length - 1) > index) {
      next = index + 1;
      points = big_daddy->path_points;
      CollisionWorld_DrawDebugLine(GetApp()->game->level->collision, &points[index], &points[next], 1);
      index = next;
    }
    first_point = big_daddy->path_points;
    CollisionWorld_DrawDebugLine(GetApp()->game->level->collision, (EdgePoint *)big_daddy->position, first_point, 1);
    return;
  }
}

int BigDaddy_EndStun(BigDaddy *big_daddy) {
  int state_kind;

  if (AnimatedModel_IsAnimationFinished(big_daddy->model, 1, 0) != 0) {
    state_kind = big_daddy->extra_model;
    if (state_kind == 3) {
      big_daddy->is_dead = 1;
      big_daddy->is_active = 0;
      big_daddy->is_solid = 0;
    }
  }
  return 1;
}

int BigDaddy_EnterElectrified(BigDaddy13 *big_daddy) {
  Vec3 origin;
  App *app;
  Effects *effects;

  if (AnimatedModel_GetAnimationSlot(big_daddy->animated_model) != 11) {
    AnimatedModel_PlayAnimationSlot(big_daddy->animated_model, 11, 1);
  }
  app = GetApp();
  VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 11);
  effects = GetApp()->game->level->effects;
  origin.x = 0;
  origin.y = 0;
  origin.z = 0;
  big_daddy->unknown_324 = (signed char)Effects_Add(effects, 28, &origin, 1, (OwnerObject *)big_daddy);
  big_daddy->unknown_318 = 84;
  big_daddy->unknown_84 = 1;
  big_daddy->unknown_32c = 1;
  return 0;
}

int BigDaddy_EnterFaceState(BigDaddy3 *big_daddy) {
  Vec3 target_position;
  Vec3 own_position;
  Direction direction;
  int manager;
  BigDaddy3 *self;

  manager = GetApp()->game->dispatcher;
  direction.unknown_0 = NULL;
  SendEntityEvent(manager, (Entity *)big_daddy, (Entity *)big_daddy->unknown_21c, 0, 17, direction.unknown_0);
  VCALL(big_daddy->unknown_21c, 28)(&target_position, big_daddy->unknown_21c);
  self = big_daddy;
  VCALL(self, ENTITY_GET_POSITION)(&own_position, self);
  Vec3_Subtract((Vec3 *)&direction, &target_position, &own_position);
  Vec3_Copy(&big_daddy->offset, (Vec3 *)&direction);
  Enemy_PlayAnimation((Enemy *)big_daddy, 2, 0);
  return 0;
}

int BigDaddy_EnterFollowState(BigDaddy *big_daddy) {
  Target5 *target;
  int i;
  Target5 *target_again;

  if ((int)big_daddy != -692 && big_daddy->little_sister == NULL) {
    target = (Target5 *)Game_FindEntityByName(GetApp()->game, big_daddy->sister_name);
    big_daddy->little_sister = (LittleSister *)target;
    if (target != NULL) {
      big_daddy->waypoints.count = 0;
      for (i = 0; big_daddy->little_sister->waypoint_count > i; i++) {
        Vec3List_Append(&big_daddy->waypoints, &big_daddy->little_sister->waypoints[i]);
      }
      target_again = (Target5 *)big_daddy->little_sister;
      big_daddy->waypoint_count = target_again->unknown_1ba;
      big_daddy->current_waypoint = target_again->unknown_1b8;
    }
  }
  big_daddy->is_active_2 = 1;
  BigDaddyStateMachine_ForceState(big_daddy->state_machine, 4);
  return 0;
}

int BigDaddy_EnterGuardSister(Enemy *big_daddy) {
  Vec3 midpoint;
  Vec3 player_position;
  Vec3 sister_position;

  if (AT(unsigned char, big_daddy->little_sister.x, 716) != 1 &&
      AT(unsigned char, big_daddy->little_sister.x, 716) == 3) {
    VCALL(big_daddy->player_4, ENTITY_GET_POSITION)(&player_position, big_daddy->player_4);
    VCALL(big_daddy->little_sister.x, 28)(&sister_position, big_daddy->little_sister.x);
    Vec3_Add(&midpoint, &player_position, &sister_position);
    midpoint.x >>= 1;
    midpoint.y >>= 1;
    midpoint.z >>= 1;
    Enemy_BuildPathTo(big_daddy, &midpoint);
  }
  return 0;
}

int BigDaddy_EnterIdleState(BigDaddy14 *big_daddy) {
  Enemy_PlayAnimation((Enemy *)big_daddy, 0, 0);
  if (big_daddy->unknown_7c != 0) {
    BigDaddyStateMachine_ForceState(big_daddy->animated_model, 2);
  }
  return 0;
}

int BigDaddy_EnterWalk(Enemy *big_daddy) {
  Enemy_PlayAnimation(big_daddy, 19, 0);
  return 0;
}

int BigDaddy_FaceTarget(BigDaddy5 *big_daddy) {
  Vec3 target_position;
  Vec3 position;
  int direction[3];
  BigDaddy5 *self;

  Enemy_PlayAnimation((Enemy *)big_daddy, 9, 0);
  VCALL(big_daddy->unknown_21c, 28)(&target_position, big_daddy->unknown_21c);
  self = big_daddy;
  VCALL(self, ENTITY_GET_POSITION)(&position, self);
  Vec3_Subtract((Vec3 *)direction, &target_position, &position);
  Vec3_Copy(&big_daddy->offset, (Vec3 *)direction);
  AnimatedModel_FaceDirection(big_daddy->animated_model, &big_daddy->offset);
  return 0;
}

int BigDaddy_FindTarget(BigDaddy *big_daddy) {
  big_daddy->is_dead = 1;
  if (big_daddy->little_sister != NULL) {
    big_daddy->radius = 0x80000;
  } else {
    big_daddy->little_sister = (LittleSister *)Game_FindEntityByName(GetApp()->game, big_daddy->sister_name);
  }
  if (big_daddy->loot_count == 0) {
    big_daddy->radius = big_daddy->loot_count;
  }
  return 0;
}

// How the Big Daddy reacts to being hit, bumped or provoked.
int BigDaddy_HandleMessage(BigDaddy *big_daddy, EntityMessage *event) {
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
        if (big_daddy->is_active_2 == 0) {
          return 0;
        }
        if (big_daddy->is_defeated == 0) {
          contact = event->data;
          new_y = contact->contact_point.y + 0x10000;
          big_daddy->model->position_y = (char *)new_y;
        }
        break;
      case 3:
        if (big_daddy->is_active_2 == 0 || big_daddy->is_defeated != 0) {
          return 0;
        }
        new_y = big_daddy->floor_height;
        big_daddy->model->position_y = (char *)new_y;
        break;
      case 2:
        sender = event->sender;
        switch ((unsigned int)sender->type) {
        case 8:
          unused_value = big_daddy->is_provoked;
        default:
          break;
        case 0:
          if (Enemy_CheckTargetAhead((Enemy4 *)big_daddy, sender, big_daddy->radius + sender->radius) == 0) {
            break;
          }
          Vec3_Subtract(&point, event->sender->position, (Vec3 *)big_daddy->position);
          Vec3_Copy(&big_daddy->velocity, &point);
          big_daddy->velocity.y = 0;
          Vec3_Normalize(&big_daddy->velocity);
          big_daddy->velocity.x = -big_daddy->velocity.x;
          big_daddy->velocity.z = -big_daddy->velocity.z;
        step_back:;
          Entity_GetPreviousPosition(&point, (Entity *)big_daddy);
          Vec3_Copy((Vec3 *)&big_daddy->model->position, &point);
          break;
        case 2:
          if (big_daddy->state_machine->current_state->state_id == 11) {
            if (big_daddy->target != NULL) {
              if (Entity_FindPathTo((Entity *)big_daddy, big_daddy->target) != 0) {
                goto done;
              }
            }
            goto step_back;
          }
          if (big_daddy->kind == 2 && big_daddy->state_machine->current_state->state_id == 6) {
            if ((unsigned int)big_daddy->path_length <= 1) {
              goto step_back;
            }
          } else if (BigDaddy_PushOutOfContact(big_daddy, &event->data->contact_point, &event->data->contact_normal) !=
                     0) {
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
          big_daddy->is_active_2 = 1;
        default:
          break;
        case 18:
        become_hostile:;
          big_daddy->target = event->sender;
          if (big_daddy->state_machine->current_state->state_id != 1) {
            big_daddy->player->last_hit_target = big_daddy;
            BigDaddyStateMachine_ChangeState(big_daddy->state_machine, 13, 0);
            big_daddy->is_angry = 1;
            big_daddy->variant = 70;
          }
          big_daddy->is_in_hazard = 0;
          break;
        }
      } else {
        switch (event_type) {
        case 54:
          big_daddy->target = event->sender;
          is_dead = big_daddy->is_dead;
          if (is_dead != 0 || big_daddy->is_active_2 == 0) {
            break;
          }
          if (event->sender->type == 0) {
            big_daddy->player->last_hit_target = big_daddy;
          }
          burned_health = big_daddy->grenade - event->data->amount;
          big_daddy->grenade = burned_health;
          if (burned_health == 0 || burned_health < 0) {
            big_daddy->grenade = 0;
            BigDaddy_SetState(big_daddy, 8);
          } else {
            big_daddy->is_provoked = 1;
            if (big_daddy->little_sister != NULL) {
              big_daddy->little_sister->is_threatened = 1;
            }
          }
          break;
        case 50:
          goto become_hostile;
        }
      }
    } else if (big_daddy->little_sister != NULL) {
      if (big_daddy->little_sister->is_threatened == 0) {
        BigDaddyStateMachine_ChangeState(big_daddy->state_machine, 9, 0);
      }
    }
  } else {
    attacker = event->sender;
    if (attacker->type == 16) {
      big_daddy->target = attacker;
      if (big_daddy->little_sister != NULL) {
        big_daddy->little_sister->is_threatened = 1;
        big_daddy->is_provoked = 1;
      }
      if (big_daddy->grenade > 150) {
        big_daddy->grenade -= 10;
      }
    } else {
      if (attacker->type == 32) {
        if ((int)attacker->found_target != (int)big_daddy) {
          big_daddy->target = attacker->found_target;
        } else {
          goto done;
        }
      }
      big_daddy->attack_step = 11;
      big_daddy->target = event->sender;
      switch (event->sender->type) {
      default:
        data = event->data;
        if (data == NULL) {
          break;
        }
        damage = data->amount;
        health = big_daddy->grenade;
        if (big_daddy->is_stunned != 0) {
          damage = damage * 0x20000 >> 16;
        }
        big_daddy->grenade = health - damage;
        if (big_daddy->little_sister != NULL) {
          big_daddy->little_sister->is_threatened = 1;
          big_daddy->is_provoked = 1;
        }
        break;
      case 0:
        if (big_daddy->state_machine->current_state->state_id != 13) {
          big_daddy->harvest_timer = 0;
        }
        if (big_daddy->little_sister != NULL) {
          big_daddy->little_sister->is_threatened = 1;
          big_daddy->is_provoked = 1;
        }
        if (big_daddy->grenade > 0) {
          if (event->sender->type == 0) {
            big_daddy->player->last_hit_target = big_daddy;
          }
          big_daddy->attack_step = 9;
          if (event->data != NULL) {
            attacker_type = *(signed char *)&event->sender->type;
            if (attacker_type != 16) {
              player_damage = event->data->amount;
              if (big_daddy->is_stunned != 0) {
                player_damage =
                    (short)(GetApp()->game->level->values->big_daddy_stunned_damage_multiplier * player_damage);
              }
              big_daddy->grenade -= player_damage;
              switch (event->sender->unknown_21c) {
              default:
                break;
              case 0:
                app = GetApp();
                VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 48);
              case 1:
              case 2:
              case 3:
              case 4:
                big_daddy->is_angry = 0;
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

int BigDaddy_LaunchProjectile(Enemy *big_daddy) {
  Vec3 muzzle;
  Vec3 target_position;
  Vec3 direction;
  short damage;
  char *scratch;
  int dispatcher;

  if (big_daddy->projectile->is_thrown != 0) {
    return 0;
  }
  muzzle.x = AnimatedModel_GetBone(big_daddy->model, 10)->world_x;
  muzzle.y = AnimatedModel_GetBone(big_daddy->model, 10)->world_y;
  muzzle.z = AnimatedModel_GetBone(big_daddy->model, 10)->world_z;
  VCALL(big_daddy->target, ENTITY_GET_POSITION)(&scratch, big_daddy->target);
  Vec3_Copy(&target_position, (Vec3 *)&scratch);
  Vec3_Subtract((Vec3 *)&scratch, &target_position, &muzzle);
  Vec3_Copy(&direction, (Vec3 *)&scratch);
  Vec3_Normalize(&direction);
  if (big_daddy->projectile->is_held == 0) {
    Grenade_Throw(big_daddy->projectile, &muzzle, &direction, (Entity *)big_daddy, 10);
  }
  if (big_daddy->target != big_daddy->player_4) {
    damage = GetApp()->game->level->values->big_daddy_projectile_damage;
    dispatcher = GetApp()->game->dispatcher;
    scratch = (char *)&damage;
    SendEntityEvent(dispatcher, (Entity *)big_daddy, big_daddy->target, 0, 17, scratch);
  }
  return 1;
}

void BigDaddy_LoadBouncerAnimations(BigDaddy8 *big_daddy) {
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
  if (big_daddy->unknown_80 != 0) {
    if (GetApp()->game->level_number == 1) {
      helpers = GET_HELPER();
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
      AnimatedModel_SetAnimationName(big_daddy->animated_model, file_name, slot);
    }
    slot = (slot + 1) & 255;
  } while (slot < 23);
}

int BigDaddy_LoadModel(BigDaddy11 *big_daddy, AnyData *unused_value) {
  Vec3 axis;
  AnimatedModel *model;
  AnimatedModel *model_x;
  AnimatedModel *model_z;
  AnimatedModel *model_y;

  big_daddy->unknown_270 = 1;
  if (GetApp()->game->level_number == 1) {
    big_daddy->unknown_270 = 1;
  }
  big_daddy->model = Model_Create(NULL, GetApp()->game->engine);
  if (big_daddy->unknown_270 != 1) {
    model = big_daddy->animated_model;
    if (big_daddy->unknown_270 == 2) {
      AnimatedModel_Load(model, "bigdaddy_rosie_alert.m3d");
      Model_Load((ModelView *)big_daddy->model, "bigdaddy rosie_mask.m3d");
      BigDaddy_LoadRosieAnimations((BigDaddy9 *)big_daddy);
      big_daddy->grenade = Grenade_Create(NULL);
    } else {
      AnimatedModel_Load(model, "bigdaddy_bouncer_alert.m3d");
      BigDaddy_LoadBouncerAnimations((BigDaddy8 *)big_daddy);
    }
  } else {
    AnimatedModel_Load(big_daddy->animated_model, "bigdaddy_bouncer_alert.m3d");
    Model_Load((ModelView *)big_daddy->model, "bigdaddy_bouncer_mask.m3d");
    BigDaddy_LoadBouncerAnimations((BigDaddy8 *)big_daddy);
  }
  AnimatedModel_AttachToBone(big_daddy->animated_model, AnimatedModel_GetBone(big_daddy->animated_model, 0),
                             (Attachment *)big_daddy->model, 4);
  model_x = big_daddy->animated_model;
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  Vec3_Copy(&model_x->right, &axis);
  model_z = big_daddy->animated_model;
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  Vec3_Copy(&model_z->forward, &axis);
  model_y = big_daddy->animated_model;
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  Vec3_Copy(&model_y->up, &axis);
  VCALL(big_daddy->animated_model, MODEL_SET_SCALE)(big_daddy->animated_model, 0, 0, 0);
  return VCALL(big_daddy->animated_model, MODEL_SET_ROTATION)(big_daddy->animated_model, 0xb40000, 0, 0);
}

void BigDaddy_LoadRosieAnimations(BigDaddy9 *big_daddy) {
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
      AnimatedModel_SetAnimationName(big_daddy->animated_model, file_name, slot);
    }
    slot = (slot + 1) & 255;
  } while (slot < 23);
}

int BigDaddy_PlayAnimationSounds(BigDaddy *big_daddy) {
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

  if (big_daddy->is_active == 0) {
    return 0;
  }
  animation = AnimatedModel_GetAnimationSlot(big_daddy->model);
  if (animation != 16) {
    if (animation <= 16) {
      switch (animation) {
      case 9:
        swing_frame = AnimatedModel_GetCurrentFrame(big_daddy->model, 1, 0);
        if (swing_frame != 6 && swing_frame != 11) {
          break;
        }
        app = GetApp();
        VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 44);
        break;
      case 4:
        charge_frame = AnimatedModel_GetCurrentFrame(big_daddy->model, 1, 0);
        if (charge_frame != 4) {
          if (charge_frame != 15) {
            return 0;
          }
          app2 = GetApp();
          VCALL(app2->game->sound, SOUND_STOP_ALL)(app2->game->sound, 0);
        } else {
          app3 = GetApp();
          VCALL(app3->game->sound, SOUND_PLAY)(app3->game->sound, 42);
        }
        break;
      }
    } else if (animation != 17) {
      if (animation != 19) {
        return 0;
      }
      walk_frame = AnimatedModel_GetCurrentFrame(big_daddy->model, 1, 0);
      if ((walk_frame != 0 && walk_frame != 10 && walk_frame != 19) || big_daddy->quad.u_right == 0) {
        return 0;
      }
      app4 = GetApp();
      VCALL(app4->game->sound, SOUND_PLAY)(app4->game->sound, 67);
    } else {
      attack_frame = AnimatedModel_GetCurrentFrame(big_daddy->model, 1, 0);
      if (attack_frame != 6) {
        if (attack_frame != 10) {
          if (attack_frame != 11) {
            goto done;
          }
        } else {
          app5 = GetApp();
          VCALL(app5->game->sound, SOUND_STOP_ALL)(app5->game->sound, 0);
          goto done;
        }
      }
      app6 = GetApp();
      VCALL(app6->game->sound, SOUND_PLAY)(app6->game->sound, 43);
    }
  } else {
    AnimatedModel_GetCurrentFrame(big_daddy->model, 1, 0);
  }
done:;
  return 0;
}

int BigDaddy_PlayAttackAnimation(Enemy8 *enemy) {
  App *app;
  int zero;
  int choice;
  AnimatedModel *model;
  AnimatedModel *model_again;
  Enemy *animation;
  int attack_count;

  if (enemy->unknown_2e8 <= 0) {
    return 0;
  }
  if (enemy->unknown_404 == 8) {
    app = GetApp();
    VCALL(app->game->sound, SOUND_STOP_ALL)(app->game->sound, 0);
  }
  zero = 0;
  if (enemy->unknown_2cc >= 0x140000) {
    if (AnimatedModel_GetAnimationSlot(enemy->animated_model) != 10) {
      AnimatedModel_PlayAnimationSlot(enemy->animated_model, 10, 1);
    }
  } else {
    choice = enemy->attack_count % 3;
    if (choice == 0) {
      if (AnimatedModel_GetAnimationSlot(enemy->animated_model) != 13) {
        model = enemy->animated_model;
        animation = (Enemy *)13;
        AnimatedModel_PlayAnimationSlot(model, (int)animation, 1);
      }
    } else {
      model_again = enemy->animated_model;
      if (choice == 1) {
        if (AnimatedModel_GetAnimationSlot(model_again) != 11) {
          model = enemy->animated_model;
          animation = (Enemy *)11;
          AnimatedModel_PlayAnimationSlot(model, (int)animation, 1);
        }
      } else if (AnimatedModel_GetAnimationSlot(model_again) != 12) {
        model = enemy->animated_model;
        animation = (Enemy *)12;
        AnimatedModel_PlayAnimationSlot(model, (int)animation, 1);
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

int BigDaddy_PushOutOfContact(BigDaddy *big_daddy, Vec3 *contact_point, Vec3 *contact_normal) {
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
  Vec3_Normalize(&normal);
  Vec3_Scale(&offset, &normal, 2);
  Vec3_Add(&position, (Vec3 *)big_daddy->right, &offset);
  Vec3_Copy(&big_daddy->velocity, &position);
  offset.x = 0;
  offset.y = 0;
  offset.z = 0;
  object = big_daddy;
  VCALL(object, ENTITY_GET_POSITION)(&position, object);
  Vec3_Subtract((Vec3 *)difference, &contact, &position);
  Vec3_Copy(&offset, (Vec3 *)difference);
  offset.y = 0;
  overlap = big_daddy->radius + big_daddy->move_speed - Vec3_Length(&offset);
  velocity_x = big_daddy->velocity.x;
  if (overlap < 0) {
    overlap = 0;
  }
  scale = overlap >> 6;
  big_daddy->velocity.x = (scale * (velocity_x >> 6) >> 10) * 64;
  velocity_yz = (VelocityYz *)&big_daddy->velocity.y;
  velocity_yz->unknown_0 = 0;
  velocity_yz->unknown_4 = (scale * (big_daddy->velocity.z >> 6) >> 10) * 64;
  return 0;
}

int BigDaddy_Render(BigDaddy *big_daddy) {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  MethodOffsets *methods;
  int render_offset;

  if (big_daddy->corpse_box != NULL && big_daddy->is_dead == 0) {
    app = GetApp();
    VCALL(app->game->renderer, RENDERER_SET_DEPTH_WRITE)(app->game->renderer, 5);
    app2 = GetApp();
    VCALL(app2->game->renderer, RENDERER_DRAW_MODEL)(app2->game->renderer, big_daddy->corpse_box, 1);
    app3 = GetApp();
    VCALL(app3->game->renderer, RENDERER_SET_DEPTH_WRITE)(app3->game->renderer, 4);
  }
  app4 = GetApp();
  VCALL(app4->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app4->game->renderer, big_daddy->model, 1);
  if (big_daddy->kind == 2 && big_daddy->effect != NULL) {
    methods = big_daddy->effect->methods;
    render_offset = (int)methods->release_offset;
    ((Function)(render_offset + (int)methods))(big_daddy->effect);
  }
  BigDaddy_DrawDebugPath(big_daddy);
  return 0;
}

int BigDaddy_Reset(BigDaddy *big_daddy) {
  int is_defeated;

  if (big_daddy->is_solid != 0 && big_daddy->is_dead == 0) {
    is_defeated = big_daddy->is_defeated;
    if (is_defeated == 0) {
      big_daddy->is_provoked = 0;
      big_daddy->target = big_daddy->player;
      Vec3_Copy(&big_daddy->previous_position, (Vec3 *)big_daddy->position);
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

  if (AnimatedModel_IsAnimationFinished(big_daddy->model, 1, 0) != 0) {
    machine = (Machine *)big_daddy->state_machine;
    previous_state = (PreviousState *)machine->previous_state;
    if (previous_state != NULL) {
      owner = machine->owner;
      if (owner != 0) {
        current_state = (PreviousState *)machine->current_state;
        machine->previous_state = (NewState *)current_state;
        if (current_state != NULL) {
          exit_callback = current_state->exit_callback;
          if (exit_callback != 0) {
            exit_owner = machine->owner;
            ((Function)exit_callback)(exit_owner);
          }
        }
        machine->current_state = (NewState *)previous_state;
        if (previous_state->callback != NULL) {
          enter_owner = machine->owner;
          previous_state->callback(enter_owner);
        }
      }
    }
  }
  return 0;
}

BigDaddy *BigDaddy_SetState(BigDaddy *big_daddy, int state_id) {
  if (state_id < 14) {
    return BigDaddyStateMachine_ForceState(big_daddy->state_machine, state_id);
  }
  return big_daddy;
}

// Makes the screen shake with the Big Daddy's footsteps, harder when close.
int BigDaddy_ShakeCameraOnStep(Enemy *big_daddy) {
  Vec3 shake;
  unsigned int distance;
  int strength;
  int amount;
  int shake_y;

  distance = *(int *)&big_daddy->distance_to_player;
  if (distance < 9000 && distance > 4000) {
    strength = 1;
  check_step:;
    if (AnimatedModel_GetAnimationSlot(big_daddy->model) == 19) {
      switch (AnimatedModel_GetCurrentFrame(big_daddy->model, 1, 0)) {
      default:
      no_shake:;
        shake.x = 0;
        shake.y = 0;
        shake.z = 0;
        Camera_SetVelocity(big_daddy->player_4->camera, &shake);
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
        Camera_SetVelocity(big_daddy->player_4->camera, &shake);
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
    } else if (AnimatedModel_GetAnimationSlot(big_daddy->model) == 16) {
      switch (AnimatedModel_GetCurrentFrame(big_daddy->model, 1, 0)) {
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
        Camera_SetVelocity(big_daddy->player_4->camera, &shake);
        break;
      case 0:
      case 4:
      case 7:
        shake_y = -65536;
        goto apply_shake;
      }
    } else {
      AnimatedModel_GetAnimationSlot(big_daddy->model);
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

int BigDaddy_StartAttack(BigDaddy12 *big_daddy) {
  AnimatedModel_PlayAnimationSlot(big_daddy->animated_model, 6, 0);
  SendEntityEvent(GetApp()->game->dispatcher, (Entity *)big_daddy, big_daddy->unknown_2b0, 0, 33, NULL);
  return 0;
}

int BigDaddy_StartWalking(Enemy *big_daddy) {
  Enemy_PlayAnimation(big_daddy, 19, 1);
  return 0;
}

// Keeps the Big Daddy going each frame, tracking the player and the Little Sister.
int BigDaddy_Update(BigDaddy *big_daddy, Engine *engine) {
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
  MethodOffsets *methods;
  int effect_offset;
  BigDaddy *first_object;
  BigDaddy *second_object;
  BigDaddy *third_object;
  BigDaddy *fourth_object;
  BigDaddy *fifth_object;

  if (big_daddy->is_active_2 == 0) {
    big_daddy->is_active = 0;
  } else {
    is_active = Game_IsEntityInWater(GetApp()->game, (EntityView4 *)big_daddy);
    big_daddy->is_active = is_active;
    if (is_active != 0) {
      if (*(unsigned int *)&big_daddy->distance_to_player < 0x3f000000 ||
          (unsigned int)(big_daddy->distance_to_player - 0x3f000000) < 0xff0000) {
        BigDaddy_PlayAnimationSounds(big_daddy);
      }
      VCALL(big_daddy->player, ENTITY_GET_POSITION)(&other_position, big_daddy->player);
      first_object = big_daddy;
      VCALL(first_object, ENTITY_GET_POSITION)(&position, first_object);
      Vec3_Subtract(&difference, &other_position, &position);
      if (AbsInt(difference.y) < 0xc0000) {
        x = difference.x >> 16;
        z = difference.z >> 16;
        difference.y = 0;
        big_daddy->distance_to_player = z * z + x * x;
        Vec3_Normalize(&difference);
        angle = Vec3_Dot(&difference, big_daddy->player->facing);
        big_daddy->angle_to_player = angle;
        big_daddy->angle_to_player = (char *)((int)ArcCos((int)angle) >> 16);
      } else {
        big_daddy->angle_to_player = NULL;
        big_daddy->distance_to_player = 0x40000000;
      }
    } else {
      big_daddy->distance_to_player = 0x40000000;
    }
    if (big_daddy->little_sister != NULL) {
      VCALL(big_daddy->little_sister, ENTITY_GET_POSITION)(&other_position, big_daddy->little_sister);
      second_object = big_daddy;
      VCALL(second_object, ENTITY_GET_POSITION)(&position, second_object);
      Vec3_Subtract(&difference, &other_position, &position);
      if (AbsInt(difference.y) < 0x1e0000) {
        difference.x >>= 16;
        difference.y >>= 16;
        difference.z >>= 16;
        big_daddy->distance_to_sister =
            difference.z * difference.z + (difference.y * difference.y + difference.x * difference.x);
      } else {
        big_daddy->distance_to_sister = 0x40000000;
      }
    } else {
      if ((int)big_daddy != -692) {
        found_sister = (LittleSister *)Game_FindEntityByName(GetApp()->game, big_daddy->sister_name);
        big_daddy->little_sister = found_sister;
        if (found_sister != NULL) {
          big_daddy->waypoints.count = 0;
          for (i = 0; big_daddy->little_sister->waypoint_count > i; i++) {
            Vec3List_Append(&big_daddy->waypoints, &big_daddy->little_sister->waypoints[i]);
          }
          sister = big_daddy->little_sister;
          big_daddy->waypoint_count = sister->waypoint_count;
          big_daddy->current_waypoint = sister->current_waypoint;
        }
      }
      big_daddy->distance_to_sister = 0x40000000;
    }
    if (big_daddy->grenade <= 0) {
      big_daddy->grenade = 0;
    }
    if (big_daddy->is_dead == 0) {
      BigDaddy_CheckStillTargeted(big_daddy);
    } else if (GetApp()->game->level->state != 5 &&
               Player_IsFacingTarget((PlayerView3 *)big_daddy->player, (Target2 *)big_daddy) != 0) {
      big_daddy->player->big_daddy = big_daddy;
      Level_ChangeState(GetApp()->game->level, 5, 10);
    }
    box = big_daddy->corpse_box;
    if (box != NULL) {
      if (big_daddy->is_defeated != 0) {
        Model_SetYaw(box, 0);
        big_daddy->quad.v_top = 0;
      } else {
        if (big_daddy->is_provoked == 0) {
          big_daddy->is_hidden = 0;
          is_box_shown = 1;
        } else {
          big_daddy->is_hidden = 1;
          is_box_shown = 0;
        }
        Model_SetYaw(box, is_box_shown);
        if (big_daddy->is_dead != 0) {
          big_daddy->is_hidden = 0;
          big_daddy->is_moving = 0;
          dead_box = big_daddy->corpse_box;
          Model_SetYaw(dead_box, 1);
        }
      }
      VCALL(big_daddy->corpse_box, MODEL_UPDATE)(big_daddy->corpse_box, 0, 1);
    }
    if (big_daddy->is_defeated == 0 || big_daddy->unknown_328 != 0) {
      if (big_daddy->grenade <= 0) {
        BigDaddyStateMachine_ChangeState(big_daddy->state_machine, 8, 0);
      }
      third_object = big_daddy;
      VCALL(third_object, ENTITY_GET_POSITION)(&difference, third_object);
      Entity_ApplyMovement((Entity *)big_daddy);
      VCALL(big_daddy->model, MODEL_UPDATE)(big_daddy->model, 0, 1);
      BigDaddyStateMachine_Update(big_daddy->state_machine, engine);
      fourth_object = big_daddy;
      VCALL(fourth_object, ENTITY_GET_POSITION)(&other_position, fourth_object);
      if (1 != Vec3_Equals(&difference, &other_position)) {
        position.x = difference.x;
        position.y = difference.y;
        position.z = difference.z;
        Vec3_Copy(&big_daddy->previous_position, &position);
        big_daddy->is_moving = 1;
        if (*(unsigned int *)&GetApp()->game->sectors.count > big_daddy->sector_index) {
          sector_entry = (SectorSlot *)&GetApp()->game->sectors.items[big_daddy->sector_index];
          Sector_OpenDoorsFor(sector_entry->sector, (Visitor *)big_daddy);
        }
      } else {
        if ((big_daddy->state_machine->current_state->state_id == 6 ||
             big_daddy->state_machine->current_state->state_id == 11) &&
            *(unsigned int *)&GetApp()->game->sectors.count > big_daddy->sector_index) {
          idle_sector_entry = (SectorSlot *)&GetApp()->game->sectors.items[big_daddy->sector_index];
          Sector_OpenDoorsFor(idle_sector_entry->sector, (Visitor *)big_daddy);
        }
        big_daddy->is_moving = 0;
      }
      big_daddy->is_active = 1;
      fifth_object = big_daddy;
      VCALL(fifth_object, ENTITY_UPDATE_FLOOR_HEIGHT)(fifth_object);
    }
    Entity_UpdateModelVisibility((Entity *)big_daddy);
    if (big_daddy->kind == 2 && big_daddy->effect != NULL) {
      methods = big_daddy->effect->methods;
      effect_offset = (int)methods->effect_offset;
      ((Function)(effect_offset + (int)methods))(big_daddy->effect, 0);
    }
    if (big_daddy->animation != 16) {
      if (big_daddy->animation == 19 || big_daddy->animation == 20) {
        big_daddy->move_speed = 0x10000;
      } else if (big_daddy->animation != 21) {
        big_daddy->move_speed = 0;
      } else {
        big_daddy->move_speed = 0x50000;
      }
    } else {
      big_daddy->move_speed = 0x50000;
    }
  }
  return 0;
}

int BigDaddy_UpdateApproach(Enemy *big_daddy) {
  Vec3 difference;
  Vec3 target_position;
  Vec3 position;
  Vec3 *direction;
  Vec3 *waypoint;
  int height_difference;
  Entity *target;
  Entity *other_target;
  Enemy *object;

  if (big_daddy->kind == 2) {
    Entity_FindPathTo((Entity *)big_daddy, big_daddy->target);
  start_attack:;
    BigDaddyStateMachine_ForceState(big_daddy->state_machine_2, 6);
  } else {
    if (big_daddy->kind != 1) {
      return 0;
    }
    VCALL(big_daddy->target, ENTITY_GET_POSITION)(&target_position, big_daddy->target);
    object = big_daddy;
    VCALL(object, ENTITY_GET_POSITION)(&position, object);
    Vec3_Subtract(&difference, &target_position, &position);
    difference.y = 0;
    AnimatedModel_FaceDirection(big_daddy->model, &difference);
    direction = &big_daddy->move_direction;
    if (big_daddy->target == big_daddy->player_4) {
      if (big_daddy->distance_to_player < 2500) {
        if (big_daddy->distance_to_player > 1500 || big_daddy->distance_to_player < 650) {
          goto start_attack;
        }
        if ((unsigned int)big_daddy->path.count <= 1) {
          Entity_FindPathTo((Entity *)big_daddy, big_daddy->target);
        }
        if (LittleSister_StepAlongPath((Sister *)big_daddy, 0xa0000) != 0) {
        attack_on_arrival:;
          BigDaddyStateMachine_ForceState(big_daddy->state_machine_2, 6);
        }
        AnimatedModel_FaceDirection(big_daddy->model, direction);
        Enemy_PlayAnimation(big_daddy, 16, 1);
      } else {
        if ((unsigned int)big_daddy->path.count <= 1) {
          Entity_FindPathTo((Entity *)big_daddy, big_daddy->target);
        } else {
          waypoint = big_daddy->path.items;
          height_difference = waypoint->y - big_daddy->position->y;
          if (height_difference < 0) {
            height_difference = -height_difference;
          }
          if (height_difference > 0xf0000) {
            Entity_SetPosition((EntityPosition *)big_daddy, waypoint);
          }
        }
        if (LittleSister_StepAlongPath((Sister *)big_daddy, 0xa0000) == 0) {
          AnimatedModel_FaceDirection(big_daddy->model, direction);
          Enemy_PlayAnimation(big_daddy, 16, 1);
        } else {
          goto attack_on_arrival;
        }
      }
    } else {
      Enemy_UpdateTargetAngle(big_daddy);
      if (big_daddy->target_distance_squared < 2500) {
        if (big_daddy->target_distance_squared <= 1500 && big_daddy->target_distance_squared >= 650) {
          if ((unsigned int)big_daddy->path.count <= 1) {
            target = big_daddy->target;
            Entity_FindPathTo((Entity *)big_daddy, target);
          }
          if (LittleSister_StepAlongPath((Sister *)big_daddy, 0xa0000) == 0) {
            AnimatedModel_FaceDirection(big_daddy->model, direction);
            Enemy_PlayAnimation(big_daddy, 16, 1);
          } else {
            goto attack_on_arrival;
          }
        } else {
          goto start_attack;
        }
      } else {
        other_target = big_daddy->target;
        if (other_target->type == 0) {
          if ((unsigned int)big_daddy->path.count <= 1) {
            Entity_FindPathTo((Entity *)big_daddy, other_target);
          }
        } else if ((unsigned int)big_daddy->path.count < 1) {
          Entity_FindPathTo((Entity *)big_daddy, other_target);
        }
        if (LittleSister_StepAlongPath((Sister *)big_daddy, 0xa0000) == 0) {
          AnimatedModel_FaceDirection(big_daddy->model, direction);
          Enemy_PlayAnimation(big_daddy, 16, 1);
        } else {
          goto attack_on_arrival;
        }
      }
    }
  }
  return 0;
}

// Times the Big Daddy's drill hits to its animation.
int BigDaddy_UpdateAttack(Enemy *big_daddy) {
  short damage;
  int target_position[2];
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
  Enemy *object;

  if (big_daddy->target->is_dead != NULL) {
    big_daddy->is_provoked = 0;
    AT(unsigned char, big_daddy->little_sister.x, 716) = 1;
    BigDaddyStateMachine_ForceState(big_daddy->state_machine_2, 4);
  }
  VCALL(big_daddy->target, ENTITY_GET_POSITION)(target_position, big_daddy->target);
  object = big_daddy;
  VCALL(object, ENTITY_GET_POSITION)(&position, object);
  Vec3_Subtract((Vec3 *)&message, (Vec3 *)target_position, &position);
  Vec3_Copy((Vec3 *)&big_daddy->aim_target, (Vec3 *)&message);
  AnimatedModel_FaceDirection(big_daddy->model, (Vec3 *)&big_daddy->aim_target);
  Enemy_UpdateTargetAngle(big_daddy);
  if (big_daddy->kind == 2) {
    BigDaddy_UpdateGunAttack(big_daddy);
  } else {
    frame = AnimatedModel_GetCurrentFrame(big_daddy->model, 1, 0) & 255;
    if (big_daddy->animation == 2) {
      if (!(frame == 0 || frame >= 10)) {
        AnimatedModel_MoveForward(big_daddy->model, 0x30000);
      }
    }
    if (AnimatedModel_IsAnimationFinished(big_daddy->model, 1, 0) != 0) {
      BigDaddyStateMachine_ForceState(big_daddy->state_machine_2, 11);
    }
    switch (big_daddy->animation) {
    case 9:
      if (big_daddy->target_distance_squared >= 650 || frame != 4) {
        break;
      }
      damage = 15;
      swing_dispatcher = GetApp()->game->dispatcher;
      message.type = 17;
      message.data = (char *)&damage;
      SendEntityEvent(swing_dispatcher, (Entity *)big_daddy, big_daddy->target, 0, message.type, message.data);
      targets = (Targets *)&big_daddy->target;
      if (targets->target != targets->player) {
        break;
      }
      Camera_StartShake(GetApp()->game->level->camera, 2);
      break;
    case 2:
      if (big_daddy->target_distance_squared < 700) {
        if (frame == 8) {
          damage = 15;
          if (big_daddy->target == big_daddy->player_4) {
            Player_StartLowering(big_daddy->player_4, big_daddy->target);
            Camera_StartShake(GetApp()->game->level->camera, 2);
          }
          grab_dispatcher = GetApp()->game->dispatcher;
          message.type = 17;
          message.data = (char *)&damage;
          SendEntityEvent(grab_dispatcher, (Entity *)big_daddy, big_daddy->target, 0, message.type, message.data);
          big_daddy->grab_timer = 10;
        }
        if (big_daddy->target == big_daddy->player_4 && frame - 6 < 6) {
          big_daddy->player_4->grab_state = 2;
        }
      }
      if (big_daddy->grab_timer == 0) {
        return 0;
      }
      big_daddy->grab_timer = (signed char)(big_daddy->grab_timer - 1);
      if (big_daddy->target != big_daddy->player_4) {
        return 0;
      }
      big_daddy->player_4->grab_state = 5;
      timer_value = *(signed char *)&big_daddy->grab_timer;
      if (timer_value != 3) {
        return 0;
      }
      Player_StartRaising(big_daddy->player_4);
      break;
    case 4:
      if (big_daddy->target_distance_squared < 650 && frame == 2) {
        damage = 20;
        charge_dispatcher = GetApp()->game->dispatcher;
        message.type = 17;
        message.data = (char *)&damage;
        SendEntityEvent(charge_dispatcher, (Entity *)big_daddy, big_daddy->target, 0, message.type, message.data);
        if (big_daddy->target == big_daddy->player_4) {
          Camera_StartShake(GetApp()->game->level->camera, 2);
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
          Player_StartLowering(big_daddy->player_4, remaining);
        }
        if (big_daddy->grab_timer != 1) {
          return 0;
        }
        Player_StartRaising(big_daddy->player_4);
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

int BigDaddy_UpdateChase(Entity *big_daddy) {
  App *app;
  BigDaddy *pending_alert;
  Entity *voice;
  AnimatedModel *model;
  Enemy *animation;

  if (big_daddy->unknown_404 == 8) {
    app = GetApp();
    VCALL(app->game->sound, SOUND_STOP_ALL)(app->game->sound, 0);
  }
  if (Entity_FindPathTo(big_daddy, (Entity *)big_daddy->unknown_21c) != 0) {
    pending_alert = big_daddy->last_hit_target;
    if (pending_alert != NULL) {
      big_daddy->last_hit_target = NULL;
      voice = (Entity *)big_daddy->voice;
      switch ((int)voice) {
      case 4:
        voice = (Entity *)4;
      case 1:
      case 2:
      case 3:
        PlayAlertSound(voice);
        break;
      }
    }
  }
  if (big_daddy->unknown_404 == 10) {
    if (AnimatedModel_GetAnimationSlot(big_daddy->model) != 26) {
      model = big_daddy->model;
      animation = (Enemy *)26;
      AnimatedModel_PlayAnimationSlot(model, (int)animation, 1);
    }
  } else if (big_daddy->path_length == 0) {
    if (AnimatedModel_GetAnimationSlot(big_daddy->model) != 18) {
      model = big_daddy->model;
      animation = (Enemy *)18;
      AnimatedModel_PlayAnimationSlot(model, (int)animation, 1);
    }
  } else {
    if (AnimatedModel_GetAnimationSlot(big_daddy->model) == 19) {
      return 0;
    }
    model = big_daddy->model;
    animation = (Enemy *)19;
    AnimatedModel_PlayAnimationSlot(model, (int)animation, 1);
  }
  return 0;
}

int BigDaddy_UpdateElectrified(BigDaddy *big_daddy) {
  if (big_daddy->harvest_timer <= 0) {
    big_daddy->harvest_timer = 0;
    BigDaddyStateMachine_ChangeState(big_daddy->state_machine, 6, 0);
    big_daddy->is_stunned = 0;
    (*GetApp()->game->level->effects->splicer_shocks)->time_left = 0;
    big_daddy->unknown_324 = 255;
    big_daddy->is_stunned = 0;
  }
  big_daddy->harvest_timer--;
  return 0;
}

void BigDaddy_UpdateFloorHeight(BigDaddy *big_daddy) {
  big_daddy->floor_height = (int)big_daddy->model->position_y - 0x30000;
}

// The Big Daddy walks around with the Little Sister and takes her to vents.
int BigDaddy_UpdateFollowSister(Enemy *big_daddy) {
  Vec3 position;
  Vec3 sister_position;
  int difference[3];
  Vec3 *direction;
  int *vents_left;
  int sister;
  Vec3List *path;
  Vec3 *destination;
  Enemy *object;
  Enemy *walker;

  if (big_daddy->is_provoked != 0) {
    BigDaddyStateMachine_ForceState(big_daddy->state_machine_2, 11);
  }
  direction = &big_daddy->move_direction;
  switch (AT(unsigned char, big_daddy->little_sister.x, 716)) {
  default:
    break;
  case 7:
    if (big_daddy->distance_to_sister < 60) {
      Enemy_PlayAnimation(big_daddy, 0, 1);
    } else {
      goto walk_with_sister;
    }
    break;
  case 1:
  case 4:
  walk_with_sister:;
    if (AnimatedModel_IsAnimationFinished(big_daddy->model, 1, 0) != 0) {
      path = &big_daddy->path;
      if (big_daddy->path.count == 0) {
        Entity_FindPathTo((Entity *)big_daddy, (Entity *)big_daddy->little_sister.x);
        Enemy_PlayAnimation(big_daddy, 19, 1);
        if (big_daddy->path.count == 0) {
          destination = (Vec3 *)AT(int, big_daddy->little_sister.x, 104);
          Vec3List_Append(path, destination);
        }
      }
      if (big_daddy->distance_to_sister < 800) {
        Enemy_PlayAnimation(big_daddy, 0, 1);
        big_daddy->harvest_timer = 0;
      } else {
        walker = big_daddy;
        VCALL(walker, ENTITY_GET_POSITION)(&position, walker);
        VCALL(big_daddy->little_sister.x, 28)(&sister_position, big_daddy->little_sister.x);
        if (CollisionWorld_TraceSight(GetApp()->game->level->collision, &position, &sister_position,
                                      (Entity *)big_daddy, 5)
                ->kind != 1) {
          big_daddy->path.count = 0;
          Vec3List_Append(path, (Vec3 *)AT(int, big_daddy->little_sister.x, 104));
          big_daddy->path_index = 0;
          Enemy_PlayAnimation(big_daddy, 19, 1);
          return 1;
        }
        Enemy_PlayAnimation(big_daddy, 19, 1);
      }
    }
    Enemy_FollowPath(big_daddy);
    AnimatedModel_FaceDirection(big_daddy->model, direction);
    BigDaddy_ShakeCameraOnStep(big_daddy);
    break;
  case 5:
    if ((unsigned int)big_daddy->path.count > 1) {
      break;
    }
    if ((int)CollisionMap_GetDistance((CollisionMap *)GetApp()->game->level->collision->tree, big_daddy->position,
                                      (Vec3 *)(big_daddy->little_sister.x + 688)) > 0xa0000) {
      Enemy_PlayAnimation(big_daddy, 19, 0);
      LittleSister_StepAlongPath((Sister *)big_daddy, 0xa0000);
    } else {
      if (AnimatedModel_IsAnimationFinished(big_daddy->model, 1, 0) != 0) {
        Enemy_PlayAnimation(big_daddy, 0, 0);
      }
      VCALL(AT(int, big_daddy->little_sister.x, 684), 28)(&position, AT(int, big_daddy->little_sister.x, 684));
      object = big_daddy;
      VCALL(object, ENTITY_GET_POSITION)(&sister_position, object);
      Vec3_Subtract((Vec3 *)difference, &position, &sister_position);
      Vec3_Copy(direction, (Vec3 *)difference);
      AnimatedModel_FaceDirection(big_daddy->model, direction);
      if (big_daddy->harvest_timer > 0) {
        big_daddy->harvest_timer--;
      } else {
        if (AT(int, big_daddy->little_sister.x, 572) > 0) {
          Enemy_PlayAnimation(big_daddy, 17, 0);
          big_daddy->harvest_timer = 200;
        }
        vents_left = (int *)(big_daddy->little_sister.x + 572);
        (*vents_left)--;
      }
    }
    if (big_daddy->path.count == 0) {
      sister = big_daddy->little_sister.x;
      Enemy_BuildPathTo(big_daddy, (Vec3 *)(sister + 688));
    }
    break;
  case 3:
    BigDaddyStateMachine_ChangeState(big_daddy->state_machine_2, 5, 0);
  case 0:
  case 2:
  case 6:
    break;
  }
  return 0;
}

// Keeps the Big Daddy with its Little Sister and fights whoever gets close.
int BigDaddy_UpdateGuardSister(BigDaddy6 *big_daddy) {
  Vec3 direction;
  short damage;
  int sister_position[2];
  Vec3 own_position;
  int player;
  Vec3 *waypoint;
  int waypoint_y;
  TraceHit *hit;
  Entity *hit_entity;
  Enemy *animation;
  int frame;
  char *speed;
  Entity *target;
  int player_object;
  BigDaddy6 *big_daddy_object;

  if (big_daddy->unknown_32c != 0) {
    BigDaddyStateMachine_ForceState(big_daddy->animated_model_2, 11);
  }
  switch (big_daddy->unknown_2b0->unknown_2cc) {
  case 3:
    player = big_daddy->unknown_2b0->unknown_21c;
    big_daddy->player = player;
    player_object = player;
    VCALL(player_object, ENTITY_GET_POSITION)(sister_position, player_object);
    big_daddy_object = big_daddy;
    VCALL(big_daddy_object, ENTITY_GET_POSITION)(&own_position, big_daddy_object);
    Vec3_Subtract(&direction, (Vec3 *)sister_position, &own_position);
    AnimatedModel_FaceDirection(big_daddy->animated_model, &direction);
    if (AnimatedModel_GetAnimationSlot(big_daddy->unknown_2b0->model) == 3) {
      VCALL(big_daddy->unknown_2b0, ENTITY_GET_POSITION)(sister_position, big_daddy->unknown_2b0);
      sister_position[1] += 0x60000;
      waypoint = (Vec3 *)Vec3List_At(&big_daddy->unknown_2b0->path_points, big_daddy->unknown_2b0->patrol_index);
      own_position.x = waypoint->x;
      waypoint_y = waypoint->y;
      own_position.y = waypoint_y;
      own_position.z = waypoint->z;
      own_position.y = waypoint_y + 0x60000;
      hit = CollisionWorld_TraceSight(GetApp()->game->level->collision, (Vec3 *)sister_position, &own_position,
                                      big_daddy->unknown_2b0, 5);
      switch ((unsigned int)hit->kind) {
      case 2:
        hit_entity = hit->entity;
        if ((int)hit_entity != (int)big_daddy) {
          goto keep_waiting;
        }
      case 0:
      case 1:
        LittleSister_UpdateWaitForPlayer((Sister *)big_daddy->unknown_2b0);
        if (big_daddy->unknown_2b0->unknown_2cc != 3) {
          break;
        }
      default:
        goto keep_waiting;
      }
    } else {
    keep_waiting:;
      big_daddy->unknown_2b0->unknown_2cc = 3;
      if (AnimatedModel_IsAnimationFinished(big_daddy->animated_model, 1, 0) != 0) {
        if (big_daddy->unknown_334 <= 800) {
          if (big_daddy->unknown_22c != 14) {
            animation = (Enemy *)14;
          play_animation:;
            Enemy_PlayAnimation((Enemy *)big_daddy, (int)animation, 1);
          } else {
            if (big_daddy->unknown_270 == 1) {
              Enemy_PlayAnimation((Enemy *)big_daddy, 18, 1);
              damage = 1;
              SendEntityEvent(GetApp()->game->dispatcher, (Entity *)big_daddy, (Entity *)big_daddy->player, 0, 17,
                              (char *)&damage);
            } else {
              Enemy_PlayAnimation((Enemy *)big_daddy, 1, 1);
              damage = 1;
              SendEntityEvent(GetApp()->game->dispatcher, (Entity *)big_daddy, (Entity *)big_daddy->player, 0, 17,
                              (char *)&damage);
              if (big_daddy->player == (int)big_daddy->target) {
                big_daddy->target->unknown_290 = 0;
              }
            }
            if (big_daddy->unknown_334 < 500) {
              animation = (Enemy *)19;
              goto play_animation;
            }
          }
        } else {
          animation = (Enemy *)19;
          goto play_animation;
        }
      }
      frame = AnimatedModel_GetCurrentFrame(big_daddy->animated_model, 1, 0);
      switch (big_daddy->unknown_22c) {
      case 19:
        if (big_daddy->unknown_334 < 500) {
          speed = (char *)-(int)big_daddy->speed;
          AnimatedModel_MoveForward(big_daddy->animated_model, (int)speed);
        } else if (big_daddy->unknown_334 >= 800) {
          speed = big_daddy->speed;
          AnimatedModel_MoveForward(big_daddy->animated_model, (int)speed);
        } else {
          Enemy_PlayAnimation((Enemy *)big_daddy, 14, 1);
        }
        break;
      case 14:
        if (big_daddy->unknown_334 > 800) {
          break;
        }
        if ((unsigned int)(frame & 255) >= 6) {
          target = big_daddy->target;
          target->grab_state = 2;
        }
        break;
      }
    }
    break;
  case 1:
    big_daddy->unknown_318 = 20;
    BigDaddyStateMachine_ForceState(big_daddy->animated_model_2, 4);
    break;
  }
  return 0;
}

// The gun-carrying Big Daddy circles around, keeps its distance and shoots.
int BigDaddy_UpdateGunAttack(Enemy *big_daddy) {
  PointZ point_z;
  Point3 point;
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
  TraceHit *trace;
  unsigned char clear_count;
  unsigned short damage_value;
  Entity *target;
  Entity *player;
  int dispatcher;
  SoundPlayer *sound;
  int length;
  int sound_name;
  int name_data;
  Enemy *object;
  Enemy *viewer;

  direction = &big_daddy->move_direction;
  if ((unsigned int)big_daddy->path.count > 1) {
    Enemy_FollowPath(big_daddy);
    if (big_daddy->target == big_daddy->player_4 || AnimatedModel_IsAnimationFinished(big_daddy->model, 1, 0) != 0) {
      collision = GetApp()->game->level->collision;
      object = big_daddy;
      VCALL(object, ENTITY_GET_POSITION)(&point, object);
      VCALL(big_daddy->target, ENTITY_GET_POSITION)(&offset, big_daddy->target);
      scratch.unknown_0 = 5;
      if (CollisionWorld_TraceSight(collision, (Vec3 *)&point, (Vec3 *)&offset, (Entity *)big_daddy, scratch.unknown_0)
              ->kind != 1) {
        big_daddy->path.count = 0;
      }
      AnimatedModel_FaceDirection(big_daddy->model, direction);
      if (AnimatedModel_IsAnimationFinished(big_daddy->model, 1, 0) != 0) {
        big_daddy->attack_step++;
        big_daddy->move_choice = (signed char)((unsigned int)AEE_GETUPTIMEMS() % 3);
        Enemy_PlayAnimation(big_daddy, 16, 1);
      }
    } else {
      goto manoeuvre;
    }
  } else {
  manoeuvre:;
    should_change = 0;
    if (AnimatedModel_IsAnimationFinished(big_daddy->model, 1, 0) != 0) {
      next_step = big_daddy->attack_step + 1;
      if ((next_step & 1) == 0) {
        should_change = 1;
      }
      big_daddy->attack_step = next_step;
    }
    step = big_daddy->attack_step;
    distance_to_target = big_daddy->target_distance_squared;
    if (step > 10) {
      big_daddy->attack_step = 0;
      should_change = 1;
    }
    if (distance_to_target <= 400) {
      big_daddy->move_speed = 0x50000;
      if (should_change != 0) {
        big_daddy->attack_step = 0;
        big_daddy->move_choice = 3;
      }
    }
    switch ((unsigned int)big_daddy->move_choice) {
    case 3:
      if (distance_to_target <= 400 || should_change == 0) {
        current_position = big_daddy->position;
        point.unknown_0 = current_position->x;
        point.unknown_4 = current_position->y;
        point_z.name_data = current_position->z;
        Vec3_Scale((Vec3 *)&offset, big_daddy->facing, 0x60000);
        Vec3_Subtract((Vec3 *)&scratch, (Vec3 *)&point, (Vec3 *)&offset);
        Vec3_Copy((Vec3 *)&point, (Vec3 *)&scratch);
        back_collision = GetApp()->game->level->collision;
        scratch.unknown_0 = 5;
        if (CollisionWorld_TraceSight(back_collision, big_daddy->position, (Vec3 *)&point, (Entity *)big_daddy,
                                      scratch.unknown_0)
                ->kind == 1) {
          big_daddy->attack_step = 0;
          if (big_daddy->target_distance_squared <= 900) {
            if ((AEE_GETUPTIMEMS() & 1) == 0) {
            next_step_2:;
              big_daddy->move_choice = 0;
            } else {
              big_daddy->move_choice = 1;
            }
          } else {
            big_daddy->move_choice = 2;
          }
        }
      } else {
        big_daddy->move_choice = 1;
      }
      break;
    case 0:
      if (should_change == 0) {
        left_position = big_daddy->position;
        point.unknown_0 = left_position->x;
        point.unknown_4 = left_position->y;
        point_z.name_data = left_position->z;
        Vec3_Scale((Vec3 *)&offset, big_daddy->right, 0xa0000);
        Vec3_Add((Vec3 *)&scratch, (Vec3 *)&point, (Vec3 *)&offset);
        Vec3_Copy((Vec3 *)&point, (Vec3 *)&scratch);
        left_collision = GetApp()->game->level->collision;
        scratch.unknown_0 = 5;
        if (CollisionWorld_TraceSight(left_collision, big_daddy->position, (Vec3 *)&point, (Entity *)big_daddy,
                                      scratch.unknown_0)
                ->kind == 1) {
          big_daddy->attack_step = 0;
          big_daddy->move_choice = 1;
        }
      } else {
        big_daddy->move_choice = 2;
      }
      break;
    case 1:
      if (should_change != 0) {
      next_step_3:;
        big_daddy->move_choice = 3;
      } else {
        right_position = big_daddy->position;
        point.unknown_0 = right_position->x;
        point.unknown_4 = right_position->y;
        point_z.name_data = right_position->z;
        Vec3_Scale((Vec3 *)&offset, big_daddy->right, 0xa0000);
        Vec3_Subtract((Vec3 *)&scratch, (Vec3 *)&point, (Vec3 *)&offset);
        Vec3_Copy((Vec3 *)&point, (Vec3 *)&scratch);
        right_collision = GetApp()->game->level->collision;
        scratch.unknown_0 = 5;
        if (CollisionWorld_TraceSight(right_collision, big_daddy->position, (Vec3 *)&point, (Entity *)big_daddy,
                                      scratch.unknown_0)
                ->kind == 1) {
          big_daddy->attack_step = 0;
          goto next_step_2;
        }
      }
      break;
    case 2:
      if (should_change == 0) {
        forward_position = big_daddy->position;
        point.unknown_0 = forward_position->x;
        point.unknown_4 = forward_position->y;
        point_z.name_data = forward_position->z;
        Vec3_Scale((Vec3 *)&offset, big_daddy->facing, 0x50000);
        Vec3_Add((Vec3 *)&scratch, (Vec3 *)&point, (Vec3 *)&offset);
        Vec3_Copy((Vec3 *)&point, (Vec3 *)&scratch);
        forward_collision = GetApp()->game->level->collision;
        scratch.unknown_0 = 5;
        if (CollisionWorld_TraceSight(forward_collision, big_daddy->position, (Vec3 *)&point, (Entity *)big_daddy,
                                      scratch.unknown_0)
                ->kind == 1) {
          big_daddy->attack_step = 0;
          goto next_step_3;
        }
      } else {
        goto next_step_2;
      }
      break;
    }
    new_step = big_daddy->attack_step;
    if (new_step == 1) {
      if (big_daddy->target_distance_squared >= 2000) {
        big_daddy->move_choice = 2;
      next_step_4:;
        if (big_daddy->move_speed == 0) {
          big_daddy->move_speed = 0x10000;
        }
        Enemy_PlayAnimation(big_daddy, 20, 1);
        speed = big_daddy->move_speed;
        AnimatedModel_MoveForward(big_daddy->model, speed);
      } else {
      next_step_5:;
        if (big_daddy->move_choice == 2) {
          goto next_step_4;
        }
        if (big_daddy->move_choice == 3) {
          if (big_daddy->move_speed == 0) {
            big_daddy->move_speed = 0x50000;
          }
          Enemy_PlayAnimation(big_daddy, 20, 1);
          speed = -big_daddy->move_speed;
          AnimatedModel_MoveForward(big_daddy->model, speed);
        } else if (big_daddy->move_choice == 0) {
          big_daddy->move_speed = 0x10000;
          Enemy_PlayAnimation(big_daddy, 21, 1);
          AnimatedModel_MoveLeft(big_daddy->model, big_daddy->move_speed);
        } else if (big_daddy->move_choice == 1) {
          big_daddy->move_speed = 0x10000;
          Enemy_PlayAnimation(big_daddy, 21, 1);
          AnimatedModel_MoveRight(big_daddy->model, big_daddy->move_speed);
        } else {
        next_step_6:;
          animation = (Enemy *)7;
        next_step_7:;
          Enemy_PlayAnimation(big_daddy, (int)animation, 1);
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
    if (AnimatedModel_GetCurrentFrame(big_daddy->model, 1, 0) == 5) {
      aim_collision = GetApp()->game->level->collision;
      VCALL(big_daddy->target, ENTITY_GET_POSITION)(&point, big_daddy->target);
      scratch.unknown_0 = 0;
      trace = CollisionWorld_TraceMovement(aim_collision, big_daddy->position, (Vec3 *)&point, (Entity *)big_daddy,
                                           (char *)scratch.unknown_0);
      if (trace->kind == 2) {
        if (trace->entity->id == big_daddy->id) {
        next_step_8:;
          clear_count = *(signed char *)&big_daddy->grab_timer;
          big_daddy->grab_timer = (signed char)(clear_count + 1);
          if ((unsigned int)((clear_count + 1) & 255) >= 10) {
            big_daddy->grab_timer = 10;
          }
        } else {
          big_daddy->grab_timer = 0;
        }
      } else {
        if (trace->kind == 0) {
          goto next_step_8;
        }
        big_daddy->grab_timer = 0;
      }
      if (AnimatedModel_GetAnimationSlot(big_daddy->model) == 8) {
        BigDaddy_LaunchProjectile(big_daddy);
      }
      if (AnimatedModel_GetAnimationSlot(big_daddy->model) == 7) {
        big_daddy->behaviour = 0;
        *(short *)&point_z = GetApp()->game->level->values->big_daddy_gun_damage;
        if (big_daddy->target != big_daddy->player_4) {
          damage_value = *(short *)&point_z;
          *(short *)&point_z = damage_value * 3;
        }
        if (big_daddy->grab_timer == 0) {
          target = big_daddy->target;
          player = big_daddy->player_4;
          if (target == player) {
            Entity_FindPathTo((Entity *)big_daddy, big_daddy->target);
            goto face_target;
          }
        }
        dispatcher = GetApp()->game->dispatcher;
        scratch.unknown_0 = 17;
        scratch.point_z = (int)&point_z;
        SendEntityEvent(dispatcher, (Entity *)big_daddy, big_daddy->target, 0, scratch.unknown_0,
                        (char *)scratch.point_z);
      }
      if (big_daddy->grab_timer == 0) {
        Entity_FindPathTo((Entity *)big_daddy, big_daddy->target);
      }
    } else if (AnimatedModel_GetCurrentFrame(big_daddy->model, 1, 0) == 1 &&
               AnimatedModel_GetAnimationSlot(big_daddy->model) == 7) {
      if (big_daddy->has_gun_sound != 0) {
        sound = GetApp()->game->sound;
        point_z.name_data = 0;
        point.unknown_0 = (int)"shotgun_fire.qcp";
        point.unknown_4 = 0;
        offset.sound_name = (int)"shotgun_fire.qcp";
        length = (int)String_TextLength((String *)&point_z, "shotgun_fire.qcp");
        if (String_Allocate((String *)&point_z, length) != NULL) {
          *(int *)point_z.name_data = length;
          sound_name = offset.sound_name;
          String_CopyChars((String *)&point_z, (char *)sound_name);
        }
        if (point.unknown_4 != 0) {
          operator_delete_array(point.unknown_0);
        }
        SoundPlayer_PlayFile(sound, (String *)&point_z);
        name_data = point_z.name_data;
        FREE(name_data);
      }
      AnimatedModel_GetBone(big_daddy->model, 10);
      AnimatedModel_GetBone(big_daddy->model, 10);
      AnimatedModel_GetBone(big_daddy->model, 10);
      VCALL(big_daddy->target, ENTITY_GET_POSITION)(&offset, big_daddy->target);
      Vec3_Copy((Vec3 *)&point, (Vec3 *)&offset);
      point.unknown_4 += 0xa0000;
    }
  face_target:;
    VCALL(big_daddy->target, ENTITY_GET_POSITION)(&point, big_daddy->target);
    viewer = big_daddy;
    VCALL(viewer, ENTITY_GET_POSITION)(&offset, viewer);
    Vec3_Subtract((Vec3 *)&scratch, (Vec3 *)&point, (Vec3 *)&offset);
    Vec3_Copy(direction, (Vec3 *)&scratch);
    Vec3_Normalize(direction);
    AnimatedModel_FaceDirection(big_daddy->model, direction);
  }
  return 0;
}

int BigDaddy_UpdateHitState(BigDaddy *big_daddy) {
  if (big_daddy->grenade < 0) {
    BigDaddyStateMachine_ChangeState(big_daddy->state_machine, 8, 0);
  }
  BigDaddyStateMachine_ChangeState(big_daddy->state_machine, 11, 0);
  return 0;
}

int BigDaddy_UpdateSpecialMove(BigDaddy *big_daddy) {
  if (AnimatedModel_IsAnimationFinished(big_daddy->model, 1, 0) != 0) {
    BigDaddyStateMachine_ChangeState(big_daddy->state_machine, 6, 0);
  }
  return 1;
}

int BigDaddy_UpdateSwipeAttack(BigDaddy4 *big_daddy) {
  Vec3 target_position;
  Vec3 position;
  Scratch4 scratch;
  int events;
  AnimatedModel *state_machine;
  BigDaddy4 *self_big_daddy;

  if (AnimatedModel_GetCurrentFrame(big_daddy->animated_model, 1, 0) == 5 && big_daddy->unknown_220 < 600) {
    events = GetApp()->game->dispatcher;
    scratch.unknown_0 = NULL;
    SendEntityEvent(events, (Entity *)big_daddy, (Entity *)big_daddy->unknown_21c, 0, 17, scratch.unknown_0);
  }
  VCALL(big_daddy->unknown_21c, 28)(&target_position, big_daddy->unknown_21c);
  self_big_daddy = big_daddy;
  VCALL(self_big_daddy, ENTITY_GET_POSITION)(&position, self_big_daddy);
  Vec3_Subtract((Vec3 *)&scratch, &target_position, &position);
  Vec3_Copy(&big_daddy->offset, (Vec3 *)&scratch);
  Enemy_PlayAnimation((Enemy *)big_daddy, 2, 1);
  if (AnimatedModel_IsAnimationFinished(big_daddy->animated_model, 1, 0) != 0) {
    big_daddy->unknown_318 = 40;
    state_machine = big_daddy->animated_model_2;
    BigDaddyStateMachine_ForceState(state_machine, 11);
  }
  return 0;
}

Quad *BigDaddy_Destroy(BigDaddy *big_daddy, int free_memory) {
  unsigned int index;
  Slot24 *slot;
  DoomedState *state;
  Quad *quad;
  Quad *result;
  DoomedState *doomed_state;

  big_daddy->methods = (int)BigDaddy_methods;
  if (big_daddy->state_machine != NULL) {
    VCALL(big_daddy->state_machine, MODEL_DESTROY)(big_daddy->state_machine, 1);
    big_daddy->state_machine = NULL;
  }
  big_daddy->waypoints.count = 0;
  index = 0;
  do {
    slot = (Slot24 *)((int)big_daddy + index * 4);
    state = slot->doomed_state;
    if (state != NULL) {
      doomed_state = state;
      VCALL(doomed_state, OBJECT_DESTROY)(doomed_state, 1);
      slot->doomed_state = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 14);
  if (big_daddy->effect != NULL) {
    VCALL(big_daddy->effect, OBJECT_DESTROY)(big_daddy->effect, 1);
    big_daddy->effect = NULL;
  }
  quad = &big_daddy->quad;
  big_daddy->quad.methods = (int)Quad_methods;
  Array_Destruct((int)big_daddy + 936, (int)&big_daddy->quad.vertex_2.z, -16, (int)ColourSlot_Destroy);
  Array_Destruct((int)&big_daddy->quad.vertex_3, (int)quad - 8, -12, (int)PointSlot_Destroy);
  result = AnimatedEntity_Destroy((EntityView *)big_daddy, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)big_daddy);
  }
  return result;
}
