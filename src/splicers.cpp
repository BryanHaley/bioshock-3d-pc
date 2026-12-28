// The Thuggish, Leadhead and Nitro Splicers.

#include "bioshock.h"

NitroSplicer::NitroSplicer(char *name) : NitroSplicerBase(name) {
  NitroState **slots;
  NitroStateMachine *machine;
  DoomedState *state;
  unsigned int index;
  StateTwo *state_two;
  StateThree *state_three;
  PlayerStateMachine *state_zero;
  Vec3 *state_zero_handlers;
  PlayerStateMachine *state_one;
  Vec3 *state_one_handlers;
  PlayerStateMachine *state_four;
  Vec3 *state_four_handlers;
  PlayerStateMachine *state_five;
  PlayerStateMachine *state_six;
  StateSeven *state_seven;
  PlayerStateMachine *state_eight;
  PlayerStateMachine *state_nine;
  PlayerStateMachine *state_ten;
  Vec3 *state_ten_handlers;
  PlayerStateMachine *state_eleven;
  StateElevenHandlers *state_eleven_handlers;
  PlayerStateMachine *state_twelve;
  StateTwelveHandlers *state_twelve_handlers;
  Vent2 *state_fourteen;
  StateFourteenHandlers *state_fourteen_handlers;
  int state_fifteen;
  Vec3 *state_fifteen_handlers;
  StateSeventeen *state_seventeen;
  StateSeventeenHandlers *state_seventeen_handlers;
  PlayerStateMachine *state_eighteen;
  PlayerStateMachine *state_nineteen;
  HasAnnounced *state_twenty;
  StateTwentyHandlers *state_twenty_handlers;
  PlayerStateMachine *state_thirteen;
  Vec3 *state_thirteen_handlers;
  int state_twenty_one;
  PlayerStateMachine *state_sixteen;
  Vec3 *state_sixteen_handlers;
  Level *health_values;

  radius = 0x70000;
  player_3 = (Model *)GetApp()->game->FindEntityByName("player");
  SetType(15);
  grenade = new Grenade();
  variant = new Grenade();
  has_drop = 0;
  slots = (NitroState **)&state_machine_2;
  machine = (NitroStateMachine *)operator new(20);
  if (machine != NULL) {
    machine->unknown_0 = (int)table_16;
    machine->owner = this;
    machine->current_state = NULL;
    machine->states = slots;
    machine->previous_state = NULL;
  }
  kind = machine;
  index = 0;
  do {
    state = (DoomedState *)operator new(188);
    if (state != NULL) {
      state->unknown_0 = (int)table_9;
      state->state_id = (signed char)index;
      state->owner = (Steinman *)this;
      state->transition_count = 0;
    }
    *(int *)((int)this + index * 4 + 628) = (int)state;
    index = (index + 1) & 255;
  } while (index < 22);
  state_two = this->state_two;
  state_two->enter = (int)NitroSplicer_JumpToFirstWaypoint;
  state_two->update = (int)NitroSplicer_LeaveState;
  state_two->exit = (int)NitroSplicer_LeaveState;
  state_three = this->state_three;
  state_three->enter = (int)NitroSplicer_GoToThirdPoint;
  state_three->update = (int)NitroSplicer_UpdateEntrance;
  state_three->exit = (int)NitroSplicer_LeaveEntrance;
  state_zero = state_machine_2;
  state_zero->current_state = (LittleSister *)NitroSplicer_EnterAimState;
  state_zero_handlers = (Vec3 *)&state_zero->previous_state;
  state_zero_handlers->x = (int)NitroSplicer_UpdateAim;
  state_zero_handlers->y = (int)NitroSplicer_LeaveState;
  state_one = state_machine_2_2;
  state_one->current_state = (LittleSister *)NitroSplicer_EnterFlee;
  state_one_handlers = (Vec3 *)&state_one->previous_state;
  state_one_handlers->x = (int)Enemy_UpdatePatrol;
  state_one_handlers->y = (int)NitroSplicer_LeaveState;
  state_four = state_machine_3;
  state_four->current_state = (LittleSister *)NitroSplicer_EnterWalkWaypoints;
  state_four_handlers = (Vec3 *)&state_four->previous_state;
  state_four_handlers->x = (int)Enemy_UpdateRun;
  state_four_handlers->y = (int)NitroSplicer_LeaveState;
  state_five = state_machine_4;
  state_five->previous_state = (LittleSister *)NitroSplicer_LeaveState;
  state_five->current_state = (LittleSister *)NitroSplicer_PlayDeathCry;
  state_five->states = (LittleSister **)NitroSplicer_LeaveState;
  state_six = state_machine_5;
  state_six->previous_state = (LittleSister *)NitroSplicer_LeaveState;
  state_six->current_state = (LittleSister *)Enemy_PlayDeath;
  state_six->states = (LittleSister **)NitroSplicer_LeaveState;
  state_seven = this->state_seven;
  state_seven->enter = (int)Splicer_Electrocute;
  state_seven->update = (int)Enemy_UpdateHurtTimer;
  state_seven->exit = (int)NitroSplicer_LeaveShocked;
  state_eight = state_machine_6;
  state_eight->previous_state = (LittleSister *)NitroSplicer_LeaveState;
  state_eight->current_state = (LittleSister *)NitroSplicer_ShowBurnedBody;
  state_eight->states = (LittleSister **)NitroSplicer_LeaveState;
  state_nine = state_machine_7;
  state_nine->previous_state = (LittleSister *)NitroSplicer_LeaveState;
  state_nine->current_state = (LittleSister *)NitroSplicer_ChooseState;
  state_nine->states = (LittleSister **)NitroSplicer_LeaveState;
  state_ten = state_machine_8;
  state_ten->current_state = (LittleSister *)NitroSplicer_UpdateHold;
  state_ten_handlers = (Vec3 *)&state_ten->previous_state;
  state_ten_handlers->x = (int)NitroSplicer_UpdateThrow;
  state_ten_handlers->y = (int)NitroSplicer_LeaveState;
  state_eleven = state_machine_9;
  state_eleven->current_state = (LittleSister *)Enemy_FaceOpenDirection;
  state_eleven_handlers = (StateElevenHandlers *)&state_eleven->previous_state;
  state_eleven_handlers->update = (int)Enemy_SetFastAnimation;
  state_eleven_handlers->exit = (int)NitroSplicer_LeaveState;
  state_twelve = state_machine_10;
  state_twelve->current_state = (LittleSister *)NitroSplicer_ChooseRunDirection;
  state_twelve_handlers = (StateTwelveHandlers *)&state_twelve->previous_state;
  state_twelve_handlers->update = (int)NitroSplicer_UpdateRun;
  state_twelve_handlers->exit = (int)NitroSplicer_LeaveState;
  state_fourteen = vent;
  state_fourteen->enter = (int)NitroSplicer_ChooseAttackByDistance;
  state_fourteen_handlers = (StateFourteenHandlers *)&state_fourteen->update;
  state_fourteen_handlers->update = (int)NitroSplicer_UpdateNothing;
  state_fourteen_handlers->exit = (int)NitroSplicer_LeaveState;
  state_fifteen = (int)little_sister;
  AT(int, state_fifteen, 8) = (int)NitroSplicer_EnterNothing;
  state_fifteen_handlers = (Vec3 *)(state_fifteen + 12);
  state_fifteen_handlers->x = (int)NitroSplicer_UpdateNothing2;
  state_fifteen_handlers->y = (int)NitroSplicer_LeaveState;
  state_seventeen = this->state_seventeen;
  state_seventeen->enter = (int)Enemy_HoldSpecialAnimation;
  state_seventeen_handlers = (StateSeventeenHandlers *)((int)state_seventeen + 12);
  state_seventeen_handlers->update = (int)NitroSplicer_FindThrowSpot;
  state_seventeen_handlers->exit = (int)NitroSplicer_LeaveState;
  state_eighteen = player_2;
  state_eighteen->previous_state = (LittleSister *)NitroSplicer_LeaveState;
  state_eighteen->current_state = (LittleSister *)NitroSplicer_Die;
  state_eighteen->states = (LittleSister **)NitroSplicer_LeaveState;
  state_nineteen = sidestep_count;
  state_nineteen->previous_state = (LittleSister *)NitroSplicer_LeaveState;
  state_nineteen->current_state = (LittleSister *)NitroSplicer_EnterReaction;
  state_nineteen->states = (LittleSister **)NitroSplicer_LeaveState;
  state_twenty = has_announced;
  state_twenty->enter = (int)Splicer_FaceWaypoint;
  state_twenty_handlers = (StateTwentyHandlers *)((int)state_twenty + 12);
  state_twenty_handlers->update = (int)Splicer_StartCharging;
  state_twenty_handlers->exit = (int)NitroSplicer_LeaveState;
  state_thirteen = state_machine_11;
  state_thirteen->current_state = (LittleSister *)NitroSplicer_EnterRunToGoal;
  state_thirteen_handlers = (Vec3 *)&state_thirteen->previous_state;
  state_thirteen_handlers->x = (int)Enemy_ChargeForward;
  state_thirteen_handlers->y = (int)NitroSplicer_LeaveState;
  state_twenty_one = (int)player_2_2;
  AT(int, state_twenty_one, 12) = (int)NitroSplicer_LeaveState;
  AT(int, state_twenty_one, 8) = (int)NitroSplicer_EnterReactState;
  AT(int, state_twenty_one, 16) = (int)NitroSplicer_LeaveState;
  state_sixteen = sister_name;
  state_sixteen->current_state = (LittleSister *)NitroSplicer_EnterWalkToGoal;
  state_sixteen_handlers = (Vec3 *)&state_sixteen->previous_state;
  state_sixteen_handlers->x = (int)Splicer_StartRunning;
  state_sixteen_handlers->y = (int)NitroSplicer_LeaveState;
  is_alerted = 0;
  respawns = 0;
  if (STRCMP(name, "Splicer_Bread_3") == 0 && GetApp()->game->level_number == 3) {
    state_machine_2->AddTransition((int)NitroSplicer_HasNoticedPlayer, state_machine_8);
    state_machine_8->AddTransition((int)NitroSplicer_IsAnimationDone, state_machine_2);
    respawns = 1;
    is_alerted = 1;
  } else {
    state_machine_8->AddTransition((int)NitroSplicer_IsAnimationDone, state_machine_7);
    state_machine_2->AddTransition((int)NitroSplicer_HasLostTarget, state_machine_7);
  }
  state_machine_2_2->AddTransition((int)NitroSplicer_HasLostTarget, state_machine_7);
  state_machine_2_2->AddTransition((int)NitroSplicer_ArriveAtWaypoint, state_machine_2_2);
  state_machine_9->AddTransition((int)NitroSplicer_IsPlayerClose, state_machine_7);
  state_machine_10->AddTransition((int)NitroSplicer_IsOutOfRange, state_machine_2);
  state_machine_11->AddTransition((int)NitroSplicer_IsAtLastPatrolPoint, state_machine_2);
  state_machine_11->AddTransition((int)NitroSplicer_ArriveAtWaypoint, state_machine_11);
  state_machine_6->AddTransition((int)NitroSplicer_IsAnimationDone, state_machine_7);
  state_machine_4->AddTransition((int)NitroSplicer_IsAnimationDone, state_machine_7);
  state_machine_5->AddTransition((int)NitroSplicer_IsAnimationDone, state_machine_7);
  state_machine_3->AddTransition((int)NitroSplicer_ArriveAtWaypoint, state_machine_3);
  state_machine_3->AddTransition((int)NitroSplicer_HasLostTarget, state_machine_7);
  sister_name->AddTransition((int)NitroSplicer_IsAtLastPatrolPoint, state_machine_2);
  sister_name->AddTransition((int)NitroSplicer_ArriveAtWaypoint, sister_name);
  sidestep_count->AddTransition((int)Enemy_HasReachedLastFrame, player_2);
  current_waypoint = 0;
  distance_to_target = 0;
  health_values = (Level *)*&table_44;
  AT(int, this, 752) = *&table_45;
  patience = 175;
  stun_timer = 30;
  AT(int, this, 748) = (int)health_values;
  can_see_target = 0;
  is_dead = 0;
  throw_cooldown = 0;
  distance_to_target_2 = 0;
  waypoints_passed = 0;
  patrol_reverse = 0;
  attack_cooldown = 50;
  dodge_cooldown = 0;
  goal_waypoint = 0;
  is_in_hazard = 0;
  water_id = 65535;
  light_hit_count = 0;
  is_corpse = 0;
}

int NitroSplicer_ArriveAtWaypoint(NitroSplicer *splicer) {
  Vec3 waypoint;
  int has_arrived;

  has_arrived = splicer->list.waypoints[splicer->distance_to_target].IsWithinCircles((Vec3 *)&splicer->model->position,
                                                                                     0x50000, 0x50000);
  if (has_arrived != 0) {
    splicer->current_waypoint = splicer->distance_to_target;
    waypoint.Copy2(&splicer->list.waypoints[splicer->current_waypoint]);
    waypoint.y = (int)splicer->model->position_y;
    splicer->model->SetTranslation(&waypoint);
    splicer->position->Copy2(&waypoint);
    splicer->waypoints_passed = (signed char)(splicer->waypoints_passed + 1);
    splicer->zero = 1;
    has_arrived = 1;
  }
  return has_arrived;
}

void NitroSplicer::CheckStillTargeted() {
  Vec3 to_enemy;
  Vec3 facing;
  Vec3 player_position;
  int is_dead;
  NitroSplicer *object;

  if (AT(NitroSplicer *, player_3, 1032) == this) {
    object = this;
    GET_POSITION(object, &facing);
    GET_POSITION(player_3, &player_position);
    to_enemy.Subtract(&facing, &player_position);
    to_enemy.x >>= 8;
    to_enemy.z >>= 8;
    Entity_GetFacing(&facing, (Entity *)player_3);
    to_enemy.y = 0;
    facing.y = 0;
    to_enemy.Normalize();
    facing.Normalize();
    if ((int)ArcCos((int)to_enemy.Dot(&facing)) >> 16 <= 30) {
      is_dead = this->is_dead;
      if (is_dead == 0) {
        return;
      }
    }
    AT(NitroSplicer *, player_3, 1032) = NULL;
    return;
  }
}

int NitroSplicer_ChooseAttackByDistance(NitroSplicer *splicer) {
  int distance;
  int state_id;

  distance = (int)GetApp()->game->level->collision->GetDistance(splicer->position, (Vec3 *)splicer->player_3->bone_id);
  splicer->aim_target = distance;
  state_id = splicer->kind->previous_state->state_id;
  if (state_id != 11 && state_id != 13) {
    if (*&nitro_far_attack_range < (long long)distance) {
      state_id = 11;
    } else if (splicer->aim_target < *&nitro_near_attack_range) {
      state_id = 13;
    } else {
      state_id = 17;
    }
  }
  splicer->NitroSplicerSetState(state_id);
  return 1;
}

// Tries different directions until it finds one that isn't blocked.
int NitroSplicer_ChooseRunDirection(NitroSplicer *splicer) {
  Vec3 goal;
  Vec3 direction_copy;
  Vec3 facing;
  Vec3 scratch;
  int forward_z;
  CollisionWorld *first_collision;
  Vec3 *direction;
  int left_z;
  CollisionWorld *second_collision;
  int back_z;
  CollisionWorld *third_collision;
  int right_z;
  CollisionWorld *fourth_collision;
  int near_forward_z;
  CollisionWorld *fifth_collision;
  int near_left_z;
  CollisionWorld *sixth_collision;
  int near_back_z;
  CollisionWorld *seventh_collision;
  int near_right_z;
  CollisionWorld *eighth_collision;
  CameraNode *old_yaw;
  int turn;
  CollisionWorld *turn_collision;

  if (AT(int, splicer->model, 1264) != 3) {
    splicer->model->PlayAnimationSlot(3, 1);
  }
  goal.Copy2(splicer->position);
  facing.GetFacing(splicer);
  direction_copy.Copy2(&facing);
  forward_z = direction_copy.z;
  goal.x += (20480 * (direction_copy.x >> 6) >> 10) * 64;
  goal.z += (20480 * (forward_z >> 6) >> 10) * 64;
  first_collision = GetApp()->game->level->collision;
  scratch.x = 5;
  direction = &splicer->run_direction;
  if (first_collision->TraceSight(splicer->position, &goal, splicer, scratch.x)->kind != 0) {
    goal.Copy2(splicer->position);
    Entity_GetFacing(&facing, splicer);
    direction_copy.Copy2(&facing);
    left_z = direction_copy.z;
    goal.x += (20480 * (-direction_copy.x >> 6) >> 10) * 64;
    goal.z += (20480 * (-left_z >> 6) >> 10) * 64;
    second_collision = GetApp()->game->level->collision;
    scratch.x = 5;
    if (second_collision->TraceSight(splicer->position, &goal, splicer, scratch.x)->kind != 0) {
      goal.Copy2(splicer->position);
      facing.GetFacing(splicer);
      direction_copy.Copy2(&facing);
      back_z = direction_copy.z;
      goal.x += (20480 * (-direction_copy.x >> 6) >> 10) * 64;
      goal.z += (20480 * (-back_z >> 6) >> 10) * 64;
      third_collision = GetApp()->game->level->collision;
      scratch.x = 5;
      if (third_collision->TraceSight(splicer->position, &goal, splicer, scratch.x)->kind != 0) {
        goal.Copy2(splicer->position);
        Entity_GetFacing(&facing, splicer);
        direction_copy.Copy2(&facing);
        right_z = direction_copy.z;
        goal.x += (20480 * (direction_copy.x >> 6) >> 10) * 64;
        goal.z += (20480 * (right_z >> 6) >> 10) * 64;
        fourth_collision = GetApp()->game->level->collision;
        scratch.x = 5;
        if (fourth_collision->TraceSight(splicer->position, &goal, splicer, scratch.x)->kind != 0) {
          goal.Copy2(splicer->position);
          facing.GetFacing(splicer);
          direction_copy.Copy2(&facing);
          near_forward_z = direction_copy.z;
          goal.x += (3072 * (direction_copy.x >> 6) >> 10) * 64;
          goal.z += (3072 * (near_forward_z >> 6) >> 10) * 64;
          fifth_collision = GetApp()->game->level->collision;
          scratch.x = 5;
          if (fifth_collision->TraceSight(splicer->position, &goal, splicer, scratch.x)->kind != 0) {
            goal.Copy2(splicer->position);
            Entity_GetFacing(&facing, splicer);
            direction_copy.Copy2(&facing);
            near_left_z = direction_copy.z;
            goal.x += (3072 * (-direction_copy.x >> 6) >> 10) * 64;
            goal.z += (3072 * (-near_left_z >> 6) >> 10) * 64;
            sixth_collision = GetApp()->game->level->collision;
            scratch.x = 5;
            if (sixth_collision->TraceSight(splicer->position, &goal, splicer, scratch.x)->kind != 0) {
              goal.Copy2(splicer->position);
              facing.GetFacing(splicer);
              direction_copy.Copy2(&facing);
              near_back_z = direction_copy.z;
              goal.x += (3072 * (-direction_copy.x >> 6) >> 10) * 64;
              goal.z += (3072 * (-near_back_z >> 6) >> 10) * 64;
              seventh_collision = GetApp()->game->level->collision;
              scratch.x = 5;
              if (seventh_collision->TraceSight(splicer->position, &goal, splicer, scratch.x)->kind != 0) {
                goal.Copy2(splicer->position);
                Entity_GetFacing(&facing, splicer);
                direction_copy.Copy2(&facing);
                near_right_z = direction_copy.z;
                goal.x += (3072 * (direction_copy.x >> 6) >> 10) * 64;
                goal.z += (3072 * (near_right_z >> 6) >> 10) * 64;
                eighth_collision = GetApp()->game->level->collision;
                scratch.x = 5;
                if (eighth_collision->TraceSight(splicer->position, &goal, splicer, scratch.x)->kind != 0) {
                  old_yaw = splicer->model->yaw;
                  facing.Copy2(splicer->position);
                  turn = 0;
                  do {
                    facing.Copy2(splicer->position);
                    splicer->model->SetYaw2((CameraNode *)((int)old_yaw + turn * 65536));
                    Entity_GetFacing(&scratch, splicer);
                    facing.x += (3072 * (scratch.x >> 6) >> 10) * 64;
                    Entity_GetFacing(&scratch, splicer);
                    facing.z += (3072 * (scratch.z >> 6) >> 10) * 64;
                    turn_collision = GetApp()->game->level->collision;
                    scratch.x = 5;
                    if (turn_collision->TraceSight(splicer->position, &facing, splicer, scratch.x)->kind == 0) {
                      return 1;
                    }
                    turn += 10;
                  } while (turn <= 360);
                  splicer->NitroSplicerSetState(0);
                  goto done;
                }
              }
            }
          }
        }
      }
    }
  }
  facing.Subtract(&goal, (Vec3 *)&splicer->model->position);
  direction->Copy2(&facing);
  direction->Normalize();
  splicer->model->FaceDirection(direction);
done:;
  return 1;
}

// Decides what a grenade-throwing splicer does next.
int NitroSplicer_ChooseState(NitroSplicer *splicer) {
  Vec3 direction;
  Work work;
  Level *distance;
  CollisionWorld *collision;
  int next_state;

  splicer->Alert();
  splicer->burn_cooldown = 60;
  splicer->offset_3.Copy2(splicer->position);
  distance = GetApp()->game->level->collision->GetDistance(splicer->position, (Vec3 *)splicer->player_3->bone_id);
  if (*(unsigned char *)&((AnimatedModel *)splicer->kind)->previous_state->state_id == 6) {
    splicer->unknown_39b = 1;
    splicer->NitroSplicerSetState(12);
    splicer->burn_cooldown = 0;
    splicer->dodge_cooldown = 0;
  } else {
    if (splicer->dodge_cooldown <= 0 && Enemy_IsTargetInSight((int)splicer) != 0) {
      if ((int)GetApp()->game->level->collision->GetDistance(splicer->position, (Vec3 *)splicer->player_3->bone_id) >
          0x3c0000) {
        collision = GetApp()->game->level->collision;
        work.unknown_0 = 5;
        if (collision->TraceSight(splicer->position, (Vec3 *)splicer->player_3->bone_id, splicer, work.unknown_0)
                ->kind == 0) {
        approach:;
          next_state = 11;
        } else {
          goto back_off;
        }
      } else {
      back_off:;
        splicer->dodge_cooldown = 75;
        ((Vec3 *)&work)->Subtract((Vec3 *)splicer->player_3->bone_id, splicer->position);
        direction.Copy2((Vec3 *)&work);
        direction.Normalize();
        splicer->model->FaceDirection(&direction);
        next_state = 10;
      }
    } else if ((int)GetApp()->game->level->collision->GetDistance(splicer->position,
                                                                  (Vec3 *)splicer->player_3->bone_id) <= 0x3c0000 ||
               Enemy_IsTargetInSight((int)splicer) == 0) {
      if (splicer->zero == 0) {
        if (splicer->FindFleePoint() != 0 && splicer->is_alerted == 0) {
          next_state = 13;
        } else {
        check_range:;
          if ((int)GetApp()->game->level->collision->GetDistance(splicer->position,
                                                                 (Vec3 *)splicer->player_3->bone_id) < 0x320000) {
          attack:;
            next_state = 12;
          } else if (splicer->zero != 0) {
          seek_hiding:;
            if ((int)GetApp()->game->level->collision->GetDistance(splicer->position,
                                                                   (Vec3 *)splicer->player_3->bone_id) < 0x3c0000 &&
                splicer->FindHiddenPathPoint() != 0) {
              next_state = 16;
            } else {
              goto fallback;
            }
          } else {
          fallback:;
            if (splicer->waypoint_count > 3 && splicer->is_alerted == 0) {
              next_state = 4;
            } else if (Enemy_IsTargetInSight((int)splicer) == 0) {
              if ((int)distance > 0xc80000) {
                next_state = 0;
              } else {
                goto approach;
              }
            } else {
              goto attack;
            }
          }
        }
      } else {
        if (splicer->is_alerted != 0) {
          goto check_range;
        }
        goto seek_hiding;
      }
    } else {
      goto approach;
    }
    splicer->NitroSplicerSetState(next_state);
  }
  return 1;
}

int NitroSplicer_Die(NitroSplicer *splicer) {
  Entity *target;
  NitroSplicer *first_check;
  NitroSplicer *second_check;
  NitroSplicer *third_check;

  if (splicer->respawns == 0) {
    splicer->is_dead = 1;
  } else {
    splicer->patience = 175;
    if (AT(NitroSplicer *, splicer->player_3, 1032) == splicer) {
      AT(NitroSplicer *, splicer->player_3, 1032) = NULL;
    }
    splicer->NitroSplicerSetState(2);
  }
  if (STRCMP(((char *)((int)splicer + 808)), "none") != 0 && STRCMP(((char *)((int)splicer + 808)), "undefined") != 0) {
    target = GetApp()->game->FindEntityByName(((char *)((int)splicer + 808)));
    if (target != NULL) {
      SendEntityEvent((int)GetApp()->game->dispatcher, splicer, target, 0, 38, NULL);
    }
  }
  first_check = splicer;
  if (STRCMP(first_check->GetName(), "Splicer_Bread_2") != 0) {
    second_check = splicer;
    if (STRCMP(second_check->GetName(), "Splicer_Bread_3") != 0) {
      third_check = splicer;
      if (STRCMP(third_check->GetName(), "Splicer_Bread_4") != 0) {
        return 1;
      }
    }
  }
  if (GetApp()->game->level_number == 5) {
    splicer->has_drop = 1;
  }
  return 1;
}

Enemy *NitroSplicer_Electrocute(LeadheadSplicer *splicer) {
  Vec3 origin;
  App *app;
  RecordTable *effects;

  app = GetApp();
  app->game->sound->Play(11);
  splicer->ticks = GetApp()->game->level->values->unknown_25;
  effects = GetApp()->game->level->effects;
  origin.x = 0;
  origin.y = 0;
  origin.z = 0;
  effects->Add(17, &origin, 1, splicer);
  return splicer->model->PlayAnimationSlot(2, 1);
}

int NitroSplicer_EnterAimState(NitroSplicer *splicer) {
  Vec3 direction;
  int difference[3];
  AnimatedModel *model;
  Enemy *animation;

  if (splicer->attack_cooldown <= 0) {
    splicer->attack_cooldown = 150;
  }
  splicer->waypoints_passed = 0;
  if (splicer->is_alerted == 0) {
    model = splicer->model;
    if (AT(int, model, 1264) != 1) {
      animation = (Enemy *)1;
      model->PlayAnimationSlot((int)animation, 1);
    }
  } else {
    ((Vec3 *)difference)->Subtract((Vec3 *)splicer->player_3->bone_id, splicer->position);
    direction.Copy2((Vec3 *)difference);
    direction.Normalize();
    splicer->model->FaceDirection(&direction);
    model = splicer->model;
    if (AT(int, model, 1264) == 0) {
      return 1;
    }
    animation = NULL;
    model->PlayAnimationSlot((int)animation, 1);
  }
  return 1;
}

int NitroSplicer_EnterFlee(NitroSplicer *splicer) {
  int difference[3];
  short next;
  Vec3 *direction;
  Vec3 *waypoints;
  int index;
  short new_next;

  splicer->is_solid = 1;
  if (splicer->waypoints_passed == 3) {
    splicer->NitroSplicerSetState(0);
  } else {
    if (AT(int, splicer->model, 1264) != 9) {
      splicer->model->PlayAnimationSlot(9, 1);
    }
    if (*(unsigned short *)&splicer->distance_to_target != *(unsigned short *)&splicer->current_waypoint) {
      splicer->distance_to_target = splicer->current_waypoint;
    }
    if (splicer->patrol_reverse == 0) {
      next = splicer->distance_to_target;
      if (next >= splicer->waypoint_count - 1) {
        splicer->patrol_reverse = 1;
      step_back:;
        new_next = (short)((unsigned short)next - 1);
      } else {
      step_forward:;
        new_next = (short)((unsigned short)next + 1);
      }
      splicer->distance_to_target = new_next;
    } else if (splicer->patrol_reverse == 1) {
      next = splicer->distance_to_target;
      if (next <= 0) {
        splicer->patrol_reverse = 0;
        goto step_forward;
      }
      goto step_back;
    }
    direction = &splicer->run_direction;
    if (splicer->distance_to_target < splicer->waypoint_count && splicer->distance_to_target >= 0) {
      waypoints = splicer->list.waypoints;
      if (AbsInt(splicer->distance_to_target - splicer->current_waypoint) != 1) {
        index = splicer->current_waypoint;
      } else {
        index = splicer->distance_to_target;
      }
      ((Vec3 *)difference)->Subtract(&waypoints[index], (Vec3 *)&splicer->model->position);
      direction->Copy2((Vec3 *)difference);
    }
    direction->Normalize();
    splicer->model->FaceDirection(direction);
  }
  return 1;
}

int NitroSplicer_EnterReactState(NitroSplicer *splicer) {
  splicer->is_solid = 1;
  splicer->model->PlayAnimationSlot(11, 1);
  return 1;
}

Enemy *NitroSplicer_EnterReaction(NitroSplicer *splicer) {
  Enemy *slot;
  AnimatedModel *model;

  slot = (Enemy *)splicer->model->GetAnimationSlot();
  if ((int)slot != 8) {
    model = splicer->model;
    return model->PlayAnimationSlot(8, 0);
  }
  return slot;
}

int NitroSplicer_EnterRunToGoal(NitroSplicer *splicer) {
  int difference[3];
  short current;
  short next;
  Vec3 *direction;
  Vec3 *waypoints;
  int index;
  short new_next;

  if (AT(int, splicer->model, 1264) != 3) {
    splicer->model->PlayAnimationSlot(3, 1);
  }
  current = splicer->current_waypoint;
  if (current == splicer->goal_waypoint) {
    splicer->NitroSplicerSetState(0);
  } else {
    if (*(unsigned short *)&splicer->distance_to_target != *(unsigned short *)&splicer->current_waypoint) {
      splicer->distance_to_target = current;
    }
    if (splicer->patrol_reverse == 0) {
      next = splicer->distance_to_target;
      if (next >= splicer->waypoint_count - 1) {
        splicer->patrol_reverse = 1;
      step_back:;
        new_next = (short)((unsigned short)next - 1);
      } else {
      step_forward:;
        new_next = (short)((unsigned short)next + 1);
      }
      splicer->distance_to_target = new_next;
    } else if (splicer->patrol_reverse == 1) {
      next = splicer->distance_to_target;
      if (next <= 0) {
        splicer->patrol_reverse = 0;
        goto step_forward;
      }
      goto step_back;
    }
    direction = &splicer->run_direction;
    if (splicer->distance_to_target < splicer->waypoint_count && splicer->distance_to_target >= 0) {
      waypoints = splicer->list.waypoints;
      if (AbsInt(splicer->distance_to_target - current) != 1) {
        index = splicer->current_waypoint;
      } else {
        index = splicer->distance_to_target;
      }
      ((Vec3 *)difference)->Subtract(&waypoints[index], (Vec3 *)&splicer->model->position);
      direction->Copy2((Vec3 *)difference);
    }
    direction->Normalize();
    splicer->model->FaceDirection(direction);
  }
  return 1;
}

int NitroSplicer_EnterWalkToGoal(NitroSplicer *splicer) {
  int difference[3];
  short current;
  short next;
  Vec3 *direction;
  Vec3 *waypoints;
  int index;
  short new_next;

  if (AT(int, splicer->model, 1264) != 3) {
    splicer->model->PlayAnimationSlot(3, 1);
  }
  current = splicer->current_waypoint;
  if (current == splicer->goal_waypoint) {
    splicer->NitroSplicerSetState(0);
  } else {
    if (*(unsigned short *)&splicer->distance_to_target != *(unsigned short *)&splicer->current_waypoint) {
      splicer->distance_to_target = current;
    }
    if (splicer->patrol_reverse == 0) {
      next = splicer->distance_to_target;
      if (next >= splicer->waypoint_count - 1) {
        splicer->patrol_reverse = 1;
      step_back:;
        new_next = (short)((unsigned short)next - 1);
      } else {
      step_forward:;
        new_next = (short)((unsigned short)next + 1);
      }
      splicer->distance_to_target = new_next;
    } else if (splicer->patrol_reverse == 1) {
      next = splicer->distance_to_target;
      if (next <= 0) {
        splicer->patrol_reverse = 0;
        goto step_forward;
      }
      goto step_back;
    }
    direction = &splicer->run_direction;
    if (splicer->distance_to_target < splicer->waypoint_count && splicer->distance_to_target >= 0) {
      waypoints = splicer->list.waypoints;
      if (AbsInt(splicer->distance_to_target - current) != 1) {
        index = splicer->current_waypoint;
      } else {
        index = splicer->distance_to_target;
      }
      ((Vec3 *)difference)->Subtract(&waypoints[index], (Vec3 *)&splicer->model->position);
      direction->Copy2((Vec3 *)difference);
    }
    direction->Normalize();
    splicer->model->FaceDirection(direction);
  }
  return 1;
}

int NitroSplicer_EnterWalkWaypoints(NitroSplicer *splicer) {
  int difference[3];
  short next;
  Vec3 *direction;
  Vec3 *waypoints;
  int index;
  short new_next;

  if (splicer->waypoints_passed == 3) {
    splicer->NitroSplicerSetState(0);
  } else {
    if (AT(int, splicer->model, 1264) != 3) {
      splicer->model->PlayAnimationSlot(3, 1);
    }
    if (*(unsigned short *)&splicer->distance_to_target != *(unsigned short *)&splicer->current_waypoint) {
      splicer->distance_to_target = splicer->current_waypoint;
    }
    if (splicer->patrol_reverse == 0) {
      next = splicer->distance_to_target;
      if (next >= splicer->waypoint_count - 1) {
        splicer->patrol_reverse = 1;
      step_back:;
        new_next = (short)((unsigned short)next - 1);
      } else {
      step_forward:;
        new_next = (short)((unsigned short)next + 1);
      }
      splicer->distance_to_target = new_next;
    } else if (splicer->patrol_reverse == 1) {
      next = splicer->distance_to_target;
      if (next <= 0) {
        splicer->patrol_reverse = 0;
        goto step_forward;
      }
      goto step_back;
    }
    direction = &splicer->run_direction;
    if (splicer->distance_to_target < splicer->waypoint_count && splicer->distance_to_target >= 0) {
      waypoints = splicer->list.waypoints;
      if (AbsInt(splicer->distance_to_target - splicer->current_waypoint) != 1) {
        index = splicer->current_waypoint;
      } else {
        index = splicer->distance_to_target;
      }
      ((Vec3 *)difference)->Subtract(&waypoints[index], (Vec3 *)&splicer->model->position);
      direction->Copy2((Vec3 *)difference);
    }
    direction->Normalize();
    splicer->model->FaceDirection(direction);
  }
  return 1;
}

int NitroSplicer_FindThrowSpot(NitroSplicer *splicer) {
  Vec3 destination;
  Vec3 facing;
  CameraNode *start_angle;
  int turn;
  CollisionWorld *collision;
  int state;
  int next_state;
  int fallback_state;
  int chosen_state;

  start_angle = splicer->model->yaw;
  destination.Copy2(splicer->position);
  turn = 0;
  do {
    destination.Copy2(splicer->position);
    splicer->model->SetYaw2((CameraNode *)((int)start_angle + turn * 65536));
    Entity_GetFacing(&facing, splicer);
    destination.x += (15360 * (facing.x >> 6) >> 10) * 64;
    Entity_GetFacing(&facing, splicer);
    destination.z += (15360 * (facing.z >> 6) >> 10) * 64;
    collision = GetApp()->game->level->collision;
    facing.x = 5;
    if (collision->TraceSight(splicer->position, &destination, splicer, facing.x)->kind == 0) {
      splicer->model->MoveForward(0x30000);
      state = *(unsigned char *)&((AnimatedModel *)splicer->kind)->previous_state->state_id;
      if (state != 10) {
        next_state = state;
      } else {
        next_state = 9;
      }
      splicer->NitroSplicerSetState(next_state);
      return 1;
    }
    turn += 20;
  } while (turn <= 360);
  fallback_state = *(unsigned char *)&((AnimatedModel *)splicer->kind)->previous_state->state_id;
  if (fallback_state != 10) {
    chosen_state = fallback_state;
  } else {
    chosen_state = 9;
  }
  splicer->NitroSplicerSetState(chosen_state);
  return 0;
}

int NitroSplicer_GoToThirdPoint(NitroSplicer *splicer) {
  int direction[3];

  if (AT(int, splicer->model, 1264) != 3) {
    splicer->model->PlayAnimationSlot(3, 1);
  }
  splicer->distance_to_target = 2;
  ((Vec3 *)direction)
      ->Subtract(&splicer->list.waypoints[splicer->distance_to_target], (Vec3 *)&splicer->model->position);
  splicer->run_direction.Copy2((Vec3 *)direction);
  splicer->run_direction.Normalize();
  splicer->model->FaceDirection(&splicer->run_direction);
  return 1;
}

// How the nitro splicer reacts to being hit, shocked, burned or bumped.
int NitroSplicer::HandleMessage(EntityMessage *event, int) {
  Vec3 point;
  unsigned char event_type;
  int damage;
  int variant;
  BrewHelpers *helpers;
  int old_health;
  int new_health;
  NitroStateMachine *machine;
  unsigned char previous_state_id;
  unsigned char state_id;
  unsigned char earlier_state_id;
  int next_state;
  int other_variant;
  int new_y;
  Entity *sender;
  unsigned char sender_type;
  Entity *sender_dead;
  Entity *wall_dead;
  int own_variant;
  MessageData *contact;
  int burned_health;
  int is_frozen;
  int burn_state;
  int is_held;
  AnimatedModel *model;
  char *texture_name;
  NitroStateMachine *fire_machine;
  int state;
  Entity *linked_entity;
  int dispatcher;
  unsigned short multiplier;
  NitroSplicer *named_splicer;
  NitroSplicer *boss_splicer;

  if (is_corpse != 0) {
    return 0;
  }
  event_type = event->kind;
  if (event_type != 18) {
    if (event_type <= 18) {
      switch (event_type) {
      case 17:
        if (is_active_2 == 0) {
          return 0;
        }
        damage = event->data->amount;
        if (is_stunned != 0) {
          variant = variant_2;
          helpers = (BrewHelpers *)GET_HELPER();
          if (variant == 4) {
            multiplier = AT(unsigned char, helpers->GetAppInstance()->game->level->values, 188);
          } else {
            multiplier = AT(unsigned char, helpers->GetAppInstance()->game->level->values, 62);
          }
          damage = (short)(multiplier * damage);
        }
        old_health = patience;
        new_health = old_health - damage;
        patience = new_health;
        if (damage < 30 && light_hit_count < 5) {
          light_hit_count = (signed char)(light_hit_count + 1);
        } else {
          light_hit_count = 0;
        }
        if (old_health == damage || new_health < 0) {
          patience = 0;
          state = 19;
          NitroSplicerSetState(state);
        } else {
          if (respawns != 0) {
            return 0;
          }
          if (event->sender->type == 0) {
            AT(NitroSplicer *, player_3, 1032) = this;
            machine = kind;
            if (machine->current_state->state_id != 6 && machine->current_state->state_id != 19) {
              previous_state_id = *(signed char *)&machine->previous_state->state_id;
              if (previous_state_id != 5 && previous_state_id != 9 && (damage >= 30 || light_hit_count >= 5)) {
                can_see_target = 1;
                if (is_stunned != 0) {
                  return 0;
                }
              flinch:;
                next_state = 6;
                NitroStateMachine_ForceState(machine, next_state);
              } else {
                goto check_stagger;
              }
            } else {
            check_stagger:;
              if (dodge_cooldown > 45) {
                dodge_cooldown = 45;
              }
              can_see_target = 1;
              if (is_stunned != 0) {
                return 0;
              }
            stagger:;
              next_state = 9;
              NitroStateMachine_ForceState(machine, next_state);
            }
          } else {
            machine = kind;
            state_id = *(signed char *)&machine->current_state->state_id;
            if (state_id != 7 && state_id != 6 && state_id != 19) {
              earlier_state_id = *(signed char *)&machine->previous_state->state_id;
              if (earlier_state_id != 5 && earlier_state_id != 9 && (damage >= 30 || light_hit_count >= 5)) {
                can_see_target = 1;
                if (is_stunned == 0) {
                  goto flinch;
                }
              } else {
                goto check_far_stagger;
              }
            } else {
            check_far_stagger:;
              if (state_id != 7) {
                if (dodge_cooldown > 45) {
                  dodge_cooldown = 45;
                }
                can_see_target = 1;
                if (is_stunned == 0) {
                  goto stagger;
                }
              }
            }
          }
        }
        break;
      case 2:
        sender = event->sender;
        sender_type = *(signed char *)&sender->type;
        if (sender_type != 14) {
          if (sender_type <= 14) {
            switch (sender_type) {
            case 2:
              sender_dead = (Entity *)sender->is_dead;
              if (sender_dead != NULL) {
                break;
              }
            case 0:
            step_back:;
              Entity_GetPreviousPosition(&point, this);
              ((Vec3 *)&this->model->position)->Copy2(&point);
              state = 17;
              NitroSplicerSetState(state);
              break;
            }
          } else {
            switch (sender_type) {
            case 16:
              wall_dead = (Entity *)sender->is_dead;
              if (wall_dead != NULL) {
                break;
              }
              goto step_back;
            case 15:
              if (sender->is_dead != NULL) {
                break;
              }
              goto step_back;
            }
          }
        } else {
          if (sender->is_dead != NULL) {
            return 0;
          }
          goto step_back;
        }
        break;
      case 1:
        own_variant = variant_2;
        if (own_variant == 4) {
          boss_splicer = this;
          if (STRCMP(boss_splicer->GetName(), "Splicer_DrGrossman_1") == 0) {
            goto done;
          }
        }
        if (is_active_2 != 0) {
          contact = event->data;
          new_y = contact->contact_point.y + 0x10000;
          this->model->position_y = (char *)new_y;
        }
        break;
      case 3:
        other_variant = variant_2;
        if (other_variant == 4) {
          named_splicer = this;
          if (STRCMP(named_splicer->GetName(), "Splicer_DrGrossman_1") == 0) {
            goto done;
          }
        }
        if (is_active_2 == 0) {
          return 0;
        }
        new_y = floor_height;
        this->model->position_y = (char *)new_y;
        break;
      }
    } else if (event_type == 30) {
      is_active_2 = 1;
    } else {
      switch (event_type) {
      case 54:
        if (is_active_2 == 0) {
          return 0;
        }
        if (event->sender->type == 0) {
          AT(NitroSplicer *, player_3, 1032) = this;
        }
        burned_health = patience - event->data->amount;
        patience = burned_health;
        if (burned_health == 0 || burned_health < 0) {
          patience = 0;
          burn_state = 19;
          NitroSplicerSetState(burn_state);
        } else {
          burn_cooldown = 0;
          if (is_stunned == 0) {
            is_frozen = respawns;
            if (is_frozen == 0) {
              burn_state = 9;
              NitroSplicerSetState(burn_state);
            }
          }
        }
        can_see_target_2 = 1;
        if (is_charred != 0) {
          break;
        }
        is_held = respawns;
        if (is_held != 0) {
          break;
        }
        is_charred = 1;
        switch (voice_2) {
        default:;
        case 0:
        case 1:
        case 5:
        case 6:
          model = this->model;
          texture_name = "deadbody_babyjane_burn.png";
          break;
        case 2:
          model = this->model;
          texture_name = "deadbody_bread_burn.png";
          break;
        case 3:
          model = this->model;
          texture_name = "deadbody_ladysmith_burn.png";
          break;
        case 4:
          model = this->model;
          texture_name = "deadbody_dr.grossman_burn.png";
          break;
        }
        model->SetTexture(texture_name);
        break;
      case 50:
        if (patience > 0) {
          fire_machine = kind;
          if (fire_machine->current_state->state_id != 7) {
            stun_timer = 0;
            NitroStateMachine_ForceState(fire_machine, 7);
            GetApp()->game->level->effects->Add(20, &point, 60, this);
          }
        }
        is_stunned = 1;
        break;
      case 36:
        if (kind->current_state->state_id == 5 || kind->current_state->state_id == 19) {
          return 0;
        }
        can_see_target_2 = 1;
        state = 5;
        NitroSplicerSetState(state);
        break;
      }
    }
  } else {
    if (is_active_2 == 0) {
      return 0;
    }
    if (is_in_hazard != 0) {
      is_stunned = 0;
      linked_entity = GetApp()->game->FindEntityById(water_id);
      dispatcher = (int)GetApp()->game->dispatcher;
      point.x = 0;
      SendEntityEvent(dispatcher, this, linked_entity, 0, 2, (char *)point.x);
    }
    if (event->sender->type == 0) {
      AT(NitroSplicer *, player_3, 1032) = this;
    }
    if (kind->current_state->state_id == 7 || kind->current_state->state_id == 19) {
      return 0;
    }
    stun_timer = 10;
    can_see_target = 1;
    NitroSplicerSetState(7);
    is_stunned = 1;
  }
done:;
  return 0;
}

int NitroSplicer_HasNoticedPlayer(NitroSplicer *splicer) {
  Level *distance;

  distance = GetApp()->game->level->collision->GetDistance(splicer->position, (Vec3 *)splicer->player_3->bone_id);
  if ((splicer->CheckSight() != 0 || (int)distance < 0xa00000) && splicer->throw_cooldown <= 0) {
    return 1;
  }
  return 0;
}

int NitroSplicer_IsAnimationDone(NitroSplicer *splicer) {
  int is_finished;

  is_finished = splicer->model->IsAnimationFinished(1, 0);
  if (is_finished != 0) {
    return 1;
  }
  return 0;
}

int NitroSplicer_IsOutOfRange(NitroSplicer *splicer) {
  Vec3 *home_point;
  BrewHelpers *helpers;

  home_point = &splicer->offset_3;
  helpers = (BrewHelpers *)GET_HELPER();
  if (splicer->unknown_39b != 0) {
    if ((int)helpers->GetAppInstance()->game->level->collision->GetDistance(splicer->position, home_point) > 0x3c0000 &&
        (int)GetApp()->game->level->collision->GetDistance(splicer->position, (Vec3 *)splicer->player_3->bone_id) >
            0x3c0000) {
      splicer->unknown_39b = 0;
      return 1;
    }
  } else if ((int)helpers->GetAppInstance()->game->level->collision->GetDistance(
                 splicer->position, (Vec3 *)splicer->player_3->bone_id) > 0x3c0000 &&
             (int)GetApp()->game->level->collision->GetDistance(splicer->position, home_point) > 0x280000) {
    return 1;
  }
  return 0;
}

int NitroSplicer_IsPlayerClose(NitroSplicer *splicer) {
  int distance;
  int high_part;
  signed char is_close;
  long long upper_limit;

  distance = (int)GetApp()->game->level->collision->GetDistance(splicer->position, (Vec3 *)splicer->player_3->bone_id);
  splicer->aim_target = distance;
  high_part = (distance >> 31) - (*&table_29 + ((unsigned int)distance < *(unsigned int *)table_28));
  is_close = (long long)distance < *(long long *)table_28;
  if ((long long)distance >= *(long long *)table_28) {
    upper_limit = *&table_30;
    is_close = upper_limit < splicer->aim_target;
    if (!is_close) {
      high_part = 918;
    }
  }
  if (!is_close) {
    *(short *)(high_part + (int)splicer) = 0;
    return 1;
  }
  return 0;
}

int NitroSplicer_JumpToFirstWaypoint(NitroSplicer *splicer) {
  splicer->wait_timer = 0;
  splicer->SetPosition(&splicer->list.waypoints[1]);
  ((Vec3 *)&splicer->model->position)->Copy2(&splicer->list.waypoints[1]);
  splicer->model->PlayAnimationSlot(0, 1);
  splicer->NitroSplicerSetState(3);
  return 1;
}

// Loads the splicer model that fits the variant and level, plus its animations.
void Entity::Load(int variant, AnyData *unused) {
  Vec3 axis;
  int variant_number;
  int name_offset;
  char *model_file;
  AnimatedModel *model;
  int kind;
  AnimatedModel *loaded_model;
  Model *hit_box;
  int level_kind;
  Entity *splicer_object;
  Entity *splicer_object2;
  Entity *splicer_object3;
  Entity *splicer_object4;

  AT(AnimatedModel *, this, 552) = new AnimatedModel(GetApp()->game->engine);
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  AT(AnimatedModel *, this, 552)->SetRight(&axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  AT(AnimatedModel *, this, 552)->SetForward(&axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  AT(AnimatedModel *, this, 552)->SetUp(&axis);
  variant_number = variant & 255;
  if (variant_number == 1) {
    name_offset = 0x29718;
  }
  AT(unsigned char, this, 914) = (signed char)variant;
  if (variant_number == 1) {
    model_file = (char *)((int)table_47 + name_offset);
    model = AT(AnimatedModel *, this, 552);
    model->Load(model_file);
  } else if (variant_number != 2) {
    if (variant_number == 3) {
      model = AT(AnimatedModel *, this, 552);
      model_file = "ladysmith_splicer_idle.m3d";
      model->Load(model_file);
    } else if (variant_number == 4) {
      model = AT(AnimatedModel *, this, 552);
      model_file = "grossman_splicer.m3d";
      model->Load(model_file);
    }
  } else {
    kind = AT(short, this, 912);
    if (kind == 4) {
      model = AT(AnimatedModel *, this, 552);
      model_file = "peach_wilkins.m3d";
      model->Load(model_file);
    } else {
      splicer_object = this;
      if (STRCMP(splicer_object->GetName(), "Splicer_Bread_2") != 0) {
        splicer_object2 = this;
        if (STRCMP(splicer_object2->GetName(), "Splicer_Bread_3") != 0) {
          splicer_object3 = this;
          if (STRCMP(splicer_object3->GetName(), "Splicer_Bread_4") != 0) {
          use_bread:;
            model = AT(AnimatedModel *, this, 552);
            model_file = "splicer_bread.m3d";
            model->Load(model_file);
            goto model_loaded;
          }
        }
      }
      if (GetApp()->game->level_number == 5) {
        AT(AnimatedModel *, this, 552)->Load("johny_johny_cut_scene.m3d");
        AT(AnimatedModel *, this, 552)->SetCurrentFrame(1);
        AT(AnimatedModel *, this, 552)->PauseAnimation(2, 0);
        LoadShineModel();
      } else {
        goto use_bread;
      }
    }
  }
model_loaded:;
  AT(AnimatedModel *, this, 552)->SetScale(0, 0, 0);
  AT(AnimatedModel *, this, 552)->SetRotation(0, 0, 0);
  axis.y = 0;
  axis.x = 0x10000;
  axis.z = 0;
  AT(AnimatedModel *, this, 552)->SetRight(&axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  AT(AnimatedModel *, this, 552)->SetForward(&axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  AT(AnimatedModel *, this, 552)->SetUp(&axis);
  loaded_model = AT(AnimatedModel *, this, 552);
  position = (Vec3 *)(int)&loaded_model->position;
  facing = (Vec3 *)(int)&loaded_model->forward;
  right = (Vec3 *)(int)&loaded_model->right;
  hit_box = new Model(GetApp()->game->engine);
  AT(Model *, this, 792) = hit_box;
  Model_Load((ModelView *)hit_box, "box_nitro_splicer.m3d");
  AT(AnimatedModel *, this, 552)
      ->AttachToBone(AT(AnimatedModel *, this, 552)->GetBone(0), (Attachment *)AT(Model *, this, 792), 10);
  NitroSplicerLoadAnimations();
  ((NitroSplicer *)this)->NitroSplicerSetState(0);
  level_kind = AT(short, this, 912);
  if (level_kind == 4) {
    splicer_object4 = this;
    if (STRCMP(splicer_object4->GetName(), "Splicer_DrGrossman_1") == 0) {
      ((NitroSplicer *)this)->NitroSplicerSetState(21);
    }
    AT(int, this, 736) = 200;
  }
}

void Entity::NitroSplicerLoadAnimations() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    Name name;
    alignas(4) char files[50];
    alignas(4) char idle_option_file[50];
    alignas(4) char hit_file[50];
    alignas(4) char run_file[50];
    alignas(4) char electrobolt_file[50];
    alignas(4) char wrench_file[50];
    alignas(4) char shot_file[50];
    alignas(4) char incinerate_file[50];
    alignas(4) char fall_file[50];
    alignas(4) char walk_file[50];
    alignas(4) char timepass_file[50];
    alignas(4) char peach_wilkins_file[50];
    char strafe_file[52];
  } together;
  auto &name = together.name;
  auto &files = together.files;
  auto &idle_option_file = together.idle_option_file;
  auto &hit_file = together.hit_file;
  auto &run_file = together.run_file;
  auto &electrobolt_file = together.electrobolt_file;
  auto &wrench_file = together.wrench_file;
  auto &shot_file = together.shot_file;
  auto &incinerate_file = together.incinerate_file;
  auto &fall_file = together.fall_file;
  auto &walk_file = together.walk_file;
  auto &timepass_file = together.timepass_file;
  auto &peach_wilkins_file = together.peach_wilkins_file;
  auto &strafe_file = together.strafe_file;
#else
  char strafe_file[52];
  char peach_wilkins_file[50];
  char timepass_file[50];
  char walk_file[50];
  char fall_file[50];
  char incinerate_file[50];
  char shot_file[50];
  char wrench_file[50];
  char electrobolt_file[50];
  char run_file[50];
  char hit_file[50];
  char idle_option_file[50];
  char files[50];
  Name name;
#endif
  unsigned int slot;
  unsigned int index;
  char *file_name;
  NameBuffer *copy;
  Buffer *buffer;

  slot = 0;
  do {
    STRCPY((int)files + 25 * slot * 2, table_61);
    slot = (slot + 1) & 255;
  } while (slot < 13);
  STRCPY(files, "nitro_splicer_idle.a3d");
  STRCPY(idle_option_file, "nitro_splicer_idle_option.a3d");
  STRCPY(hit_file, "nitro_splicer_hit.a3d");
  STRCPY(electrobolt_file, "nitro_splicer_hurt_electrobolt.a3d");
  STRCPY(incinerate_file, "nitro_splicer_hurt_incinerate.a3d");
  STRCPY(shot_file, "nitro_splicer_hurt_shoot.a3d");
  STRCPY(wrench_file, "nitro_splicer_hurt_wrench.a3d");
  STRCPY(fall_file, "nitro_splicer_fall.a3d");
  STRCPY(walk_file, "nitro_splicer_walk.a3d");
  STRCPY(timepass_file, "spliser_walk_timepass_01.a3d");
  STRCPY(run_file, "nitro_splicer_run.a3d");
  STRCPY(peach_wilkins_file, "peach_wilkins.a3d");
  STRCPY(strafe_file, "nitro_splicer_strafe.a3d");
  index = 0;
  do {
    file_name = (char *)((int)files + 25 * index * 2);
    if (file_name != NULL && STRCMP(file_name, table_61) != 0) {
      name.file_name = file_name;
      name.length = NULL;
      copy = ((String *)&name)->TextLength(file_name);
      if (((String *)&name)->Allocate((int)copy) != NULL) {
        name.length->length = (int)copy;
        ((String *)&name)->CopyChars(file_name);
      }
      if (!1) {
        operator delete[]((void *)(int)file_name);
      }
      AT(AnimatedModel *, this, 552)->AddAnimationName((String *)&name);
      buffer = name.length;
      FREE(buffer);
    }
    index = (index + 1) & 255;
  } while (index < 13);
}

Enemy *NitroSplicer_PlayDeathCry(NitroSplicer *splicer) {
  BrewHelpers *helpers;
  App *app;
  App *app2;
  App *app3;
  App *app4;

  helpers = (BrewHelpers *)GET_HELPER();
  switch (splicer->voice_2) {
  case 4:
    app = helpers->GetAppInstance();
    app->game->sound->Play(40);
    break;
  case 1:
    app4 = helpers->GetAppInstance();
    app4->game->sound->Play(37);
    break;
  case 2:
    app3 = helpers->GetAppInstance();
    app3->game->sound->Play(39);
    break;
  case 3:
    app2 = helpers->GetAppInstance();
    app2->game->sound->Play(38);
    break;
  }
  return splicer->model->PlayAnimationSlot(6, 0);
}

int NitroSplicer::Render() {
  BrewHelpers *helpers;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;

  if (is_active_2 == 0) {
    return is_active_2;
  }
  helpers = (BrewHelpers *)GET_HELPER();
  if (is_corpse != 0) {
    app = helpers->GetAppInstance();
    app->game->renderer->DrawModel(corpse_model, 1);
  } else {
    app2 = helpers->GetAppInstance();
    app2->game->renderer->DrawScaledModel(model, 1);
    app3 = GetApp();
    app3->game->renderer->DrawModel(harvest_timer, 1);
    grenade->Render();
    variant->Render();
    if (extra_model != NULL) {
      app4 = GetApp();
      app4->game->renderer->DrawModel(extra_model, 1);
    }
    if (has_drop != 0) {
      app5 = GetApp();
      app5->game->renderer->DrawModel(drop_model, 1);
    }
  }
  return 1;
}

int NitroSplicer::Reset() {
  Vec3 position;
  int variant;
  Vec3 *waypoints;
  NitroSplicer *named_splicer;
  NitroSplicer *other_splicer;

  variant = variant_2;
  if (variant == 4) {
    named_splicer = this;
    if (STRCMP(named_splicer->GetName(), "Splicer_DrGrossman_1") == 0) {
      position.x = 0;
      position.y = 0;
      position.z = 0;
      SetPosition(&position);
    } else {
      goto normal_reset;
    }
  } else {
  normal_reset:;
    other_splicer = this;
    if (STRCMP(other_splicer->GetName(), "Splicer_Bread_3") != 0 || GetApp()->game->level_number != 3) {
      if (*(unsigned int *)&list.path_length >= 3) {
        waypoints = list.waypoints;
        SetPosition(waypoints);
      }
      current_waypoint = 0;
      is_alerted = 0;
      attack_cooldown = 0;
      NitroStateMachine_ForceState(kind, 0);
    }
  }
  return 0;
}

NitroSplicer *Entity::NitroSplicerSetState(int state_id) {
  if (state_id < 22) {
    return NitroStateMachine_ForceState(AT(NitroStateMachine *, this, 624), state_id);
  }
  return (NitroSplicer *)this;
}

int NitroSplicer_ShowBurnedBody(NitroSplicer *splicer) {
  AnimatedModel *model;
  char *texture_name;

  splicer->model->PlayAnimationSlot(7, 0);
  if (splicer->is_charred == NULL) {
    splicer->is_charred = (int)(char *)1;
    switch (splicer->voice_2) {
    default:;
    case 0:
    case 1:
    case 5:
    case 6:
      model = splicer->model;
      texture_name = "deadbody_babyjane_burn.png";
      break;
    case 2:
      model = splicer->model;
      texture_name = "deadbody_bread_burn.png";
      break;
    case 3:
      model = splicer->model;
      texture_name = "deadbody_ladysmith_burn.png";
      break;
    case 4:
      model = splicer->model;
      texture_name = "deadbody_dr.grossman_burn.png";
      break;
    }
    model->SetTexture(texture_name);
  }
  splicer->dodge_cooldown = 0;
  splicer->burn_cooldown = 0;
  return 0;
}

int NitroSplicer_StopElectrified(BigDaddy *splicer) {
  splicer->variant = (int)(Grenade *)20;
  if (splicer->is_in_hazard != 0) {
    splicer->grenade = 0;
  }
  (*GetApp()->game->level->effects->splicer_shocks)->time_left = 0;
  splicer->unknown_324 = 255;
  return 1;
}

int NitroSplicer::Update(BaseEngine *engine) {
  Vec3 old_position;
  Vec3 point;
  int variant;
  Model *box;
  int own_variant;
  NitroStateMachine *machine;
  NitroState *death_state;
  NitroSplicer *owner;
  int exit_function;
  NitroSplicer *old_owner;
  NitroSplicer *new_owner;
  unsigned char sector_number;
  SectorSlot *sector_entry;
  unsigned int i;
  SectorSlot *item_sector;
  Match *item;
  Entity *entity;
  int dispatcher;
  int animate_function;
  int *y_address;
  Model *drop;
  int scale_y;
  int scale_z;
  int boss_flag;
  int has_moved;
  SectorSlot *own_sector;
  int boss_flag_again;
  int has_moved_again;
  NitroSplicer *first_splicer;
  NitroSplicer *second_splicer;
  NitroSplicer *third_splicer;
  NitroSplicer *fourth_splicer;
  NitroSplicer *fifth_splicer;
  NitroSplicer *sixth_splicer;
  NitroSplicer *seventh_splicer;
  NitroSplicer *eighth_splicer;
  NitroSplicer *ninth_splicer;

  if (is_active_2 == 0) {
    return 0;
  }
  is_active = GetApp()->game->IsEntityInWater(this);
  variant = variant_2;
  if (variant == 4) {
    first_splicer = this;
    if (STRCMP(first_splicer->GetName(), "Splicer_DrGrossman_1") == 0) {
      is_active = 1;
    }
  }
  if (is_corpse != 0) {
    if (loot_count == 0) {
      is_solid = 0;
    }
  } else {
    if (is_active != 0 || is_dead == 0) {
    next_step:;
      UpdateModelVisibility();
      grenade->Update(NULL);
      this->variant->Update(NULL);
      own_variant = variant_2;
      if (own_variant == 4) {
        fifth_splicer = this;
        if (STRCMP(fifth_splicer->GetName(), "Splicer_DrGrossman_1") == 0 && model->GetAnimationSlot() != 11) {
          model->PlayAnimationSlot(11, 1);
        }
      }
      sixth_splicer = this;
      sixth_splicer->UpdateFloorHeight();
      if (patience <= 0) {
        is_dying = 1;
        patience = 0;
        machine = kind;
        if (machine->current_state->state_id != 19 && machine->current_state->state_id != 18) {
          death_state = machine->states[19];
          if (machine->current_state != death_state && death_state != NULL) {
            owner = machine->owner;
            if (owner != NULL) {
              machine->previous_state = machine->current_state;
              if (machine->current_state != NULL) {
                exit_function = machine->current_state->exit;
                if (exit_function != 0) {
                  old_owner = machine->owner;
                  ((Function)exit_function)(old_owner);
                }
              }
              machine->current_state = death_state;
              if (death_state->enter != NULL) {
                new_owner = machine->owner;
                death_state->enter(new_owner);
              }
            }
          }
        }
      }
      if (is_triggered != 0) {
        sector_number = *(signed char *)&sector_index;
        if (sector_number != -1 && GetApp()->game->level->frame % 10 == 0) {
          for (i = 0; *(unsigned int *)&(
                           *(PendingSectorList *)&(
                                sector_entry = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index])
                                ->sector->entities_2)
                           .count > i;
               i = (i + 1) & 255) {
            item_sector = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index];
            item = (Match *)&(*(PendingSectorList *)&item_sector->sector->entities_2).items[i];
            entity = item->entity;
            if (entity->type == 28) {
              old_position.Copy2(position);
              old_position.y -= 0x10000;
              if (entity->is_triggered == 0 &&
                  ((TriggerZone *)((int)entity + 320))->ContainsPoint(&old_position) != 0) {
                dispatcher = (int)GetApp()->game->dispatcher;
                point.x = (int)position;
                SendEntityEvent(dispatcher, this, entity, 0, 54, (char *)point.x);
              }
            }
          }
        }
      }
      if (throw_cooldown > 0) {
        throw_cooldown--;
      }
      if (dodge_cooldown > 0) {
        dodge_cooldown--;
      }
      if (attack_cooldown > 0) {
        attack_cooldown--;
      }
      if (burn_cooldown > 0) {
        burn_cooldown--;
      }
      animate_function = METHOD_ADDRESS(AT(Block31 *, model, 0)->unknown_14, AT(Block31 *, model, 0));
      if (is_dead == 0) {
        METHOD(animate_function)(model, 0, 1);
        harvest_timer->Update(0, 1);
      } else {
        METHOD(animate_function)(model, 0, 1);
        harvest_timer->Update(0, 1);
        if (GetApp()->game->level->state != 5 && Player_IsFacingTarget((PlayerView3 *)player_3, this) != 0) {
          AT(NitroSplicer *, player_3, 712) = this;
          GetApp()->game->level->ChangeState(5, 10);
        }
      }
      if (extra_model != NULL) {
        extra_model->Update(0, 1);
      }
      if (has_drop != 0) {
        if (loot_count == 0) {
          has_drop = 0;
        } else if (drop_model != NULL) {
          ((Vec3 *)&drop_model->position)->Copy2((Vec3 *)&model->position);
          y_address = (int *)&drop_model->position_y;
          *y_address += 0x20000;
          drop = drop_model;
          scale_y = (int)model->scale_y;
          scale_z = (int)model->scale_z;
          drop->scale_x = (int)model->scale_x;
          drop->scale_y = scale_y;
          drop->scale_z = scale_z;
          drop_model->SetRotation((int)model->yaw, (int)model->pitch, (int)model->roll);
          drop_model->Update(0, 1);
        }
      }
      seventh_splicer = this;
      GET_POSITION(seventh_splicer, &old_position);
      if (is_solid != 0) {
        NitroStateMachine_Update(kind, engine);
      }
      eighth_splicer = this;
      GET_POSITION(eighth_splicer, &point);
      if (old_position.Equals(&point) == 0) {
        boss_flag = respawns;
        if (boss_flag == 0) {
          has_moved = 1;
          goto next_step_2;
        }
      }
      has_moved = 0;
    next_step_2:;
      if (has_moved == 0) {
        is_moving = 0;
      } else {
        ((Steinman *)this)->SetPreviousPosition(&old_position);
        is_moving = 1;
        if (*(unsigned int *)&(*(Sectors *)&GetApp()->game->list_3).count > sector_index) {
          own_sector = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index];
          own_sector->sector->OpenDoorsFor(this);
        }
      }
      ninth_splicer = this;
      GET_POSITION(ninth_splicer, &point);
      if (old_position.Equals(&point) == 0) {
        boss_flag_again = respawns;
        if (boss_flag_again == 0) {
          has_moved_again = 1;
          goto next_step_3;
        }
      }
      has_moved_again = 0;
    next_step_3:;
      if (has_moved_again == 0) {
        is_moving = 0;
      } else {
        ((Steinman *)this)->SetPreviousPosition(&old_position);
        is_moving = 1;
      }
      if (is_dead == 0) {
        CheckStillTargeted();
      }
      return 1;
    }
    second_splicer = this;
    if (STRCMP(second_splicer->GetName(), "Splicer_Bread_2") != 0) {
      third_splicer = this;
      if (STRCMP(third_splicer->GetName(), "Splicer_Bread_3") != 0) {
        fourth_splicer = this;
        if (STRCMP(fourth_splicer->GetName(), "Splicer_Bread_4") != 0) {
          goto next_step_4;
        }
      }
    }
    GetApp();
    if (GetApp()->game->level_number == 5) {
      goto next_step;
    }
  next_step_4:;
    if (is_corpse != 0) {
      goto next_step;
    }
    box = new Model(GetApp()->game->engine);
    corpse_model = box;
    Model_Load((ModelView *)box, "lock_box.m3d");
    ((Vec3 *)&corpse_model->position)->Copy2(position);
    corpse_model->Update(0, 1);
    is_corpse = 1;
  }
  return 0;
}

int NitroSplicer_UpdateAim(NitroSplicer *splicer) {
  signed char is_patrol_done;
  int next_state;

  if (splicer->is_alerted == 0 && Enemy_IsTargetInSight((int)splicer) != 0 && GetApp()->game->level->frame % 5 == 0) {
    splicer->Alert();
  }
  if (splicer->attack_cooldown <= 0) {
    is_patrol_done = splicer->waypoint_count == 3;
    if (splicer->waypoint_count >= 3) {
      is_patrol_done = splicer->respawns == 0;
    }
    if (is_patrol_done) {
      if (splicer->is_alerted == 0) {
        next_state = 1;
      } else {
        next_state = 4;
      }
      splicer->NitroSplicerSetState(next_state);
    } else {
      goto check_distance;
    }
  } else {
  check_distance:;
    if ((int)GetApp()->game->level->collision->GetDistance(splicer->position, (Vec3 *)splicer->player_3->bone_id) >=
            0x3c0000 ||
        splicer->respawns != 0) {
      return 1;
    }
    next_state = 9;
    splicer->NitroSplicerSetState(next_state);
  }
  return 1;
}

int NitroSplicer_UpdateEntrance(NitroSplicer *splicer) {
  unsigned short timer;

  timer = splicer->wait_timer;
  splicer->wait_timer = timer + 1;
  if ((short)(timer + 1) > 30) {
    splicer->model->MoveForward(0x30000);
    if (NitroSplicer_ArriveAtWaypoint(splicer) != 0) {
      splicer->NitroSplicerSetState(0);
    }
  }
  return 1;
}

int NitroSplicer::UpdateFloorHeight() { floor_height = (int)model->position_y - 0x30000; }

int NitroSplicer_UpdateRun(NitroSplicer *splicer) {
  splicer->model->MoveForward(0x30000);
  return 1;
}

int NitroSplicer_UpdateThrow(NitroSplicer *splicer) {
  Vec3 from;
  Vec3 aim_point;
  Vec3 direction;
  Vec3 vector;
  int scratch[3];
  int facing_z;
  App *app;
  Grenade *grenade;
  int is_second_flying;
  short fuse;
  NitroSplicer *object;

  object = splicer;
  GET_POSITION(object, &vector);
  from.Copy2(&vector);
  from.y += splicer->height;
  vector.GetFacing(splicer);
  facing_z = vector.z;
  from.x += (3072 * (vector.x >> 6) >> 10) * 64;
  from.z += (3072 * (facing_z >> 6) >> 10) * 64;
  GET_POSITION(splicer->player_3, (Vec3 *)scratch);
  aim_point.Copy2((Vec3 *)scratch);
  aim_point.y += (int)splicer->player_3->meshes;
  ((Vec3 *)scratch)->Subtract(&aim_point, &from);
  direction.Copy2((Vec3 *)scratch);
  direction.Normalize();
  if (splicer->model->GetCurrentFrame(1, 0) == 5) {
    app = GetApp();
    app->game->sound->Play(16);
    if (splicer->respawns != 0) {
      fuse = 70;
    } else {
      fuse = 100;
    }
    splicer->throw_cooldown = fuse;
    grenade = splicer->grenade;
    if (grenade->is_held != 0) {
      grenade = splicer->variant;
      is_second_flying = grenade->is_held;
      if (is_second_flying != 0) {
        return 0;
      }
    }
    grenade->Throw(&from, &direction, splicer, 10);
  }
  return 0;
}

NitroSplicer::~NitroSplicer() {
  unsigned int index;
  Slot20 *slot;
  DoomedState *state;
  DoomedState *doomed_state;

  if (grenade != NULL) {
    delete grenade;
    grenade = NULL;
  }
  if (variant != NULL) {
    delete variant;
    variant = NULL;
  }
  if (kind != NULL) {
    VCALL(kind, OBJECT_DESTROY)(kind, 1);
    kind = NULL;
  }
  if (corpse_model != NULL) {
    delete corpse_model;
    corpse_model = NULL;
  }
  if (drop_model != NULL) {
    delete drop_model;
    drop_model = NULL;
  }
  index = 0;
  do {
    slot = (Slot20 *)((int)this + index * 4);
    state = slot->doomed_state;
    if (state != NULL) {
      doomed_state = state;
      VCALL(doomed_state, OBJECT_DESTROY)(doomed_state, 1);
      slot->doomed_state = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 22);
  *&list.path_length = 0;
}

LeadheadSplicer::LeadheadSplicer(char *name) : LeadheadSplicerBase(name) {
  Vec3 no_offset;
  Vec3 *aim_offset;
  PlayerStateMachine **slots;
  LeadheadStateMachine *machine;
  DoomedState *state;
  unsigned int index;
  PlayerStateMachine *state_zero;
  StateSix *state_six;
  PlayerStateMachine *state_one;
  PlayerStateMachine *state_five;
  StateSeven *state_seven;
  StateFour *state_four;
  StateNine *state_nine;
  PlayerStateMachine *state_ten;
  PlayerStateMachine *state_eleven;
  StateTwelve *state_twelve;
  PlayerStateMachine *state_thirteen;
  PlayerStateMachine *state_two;
  StateThree *state_three;
  int *delay;

  radius = (int)(char *)0x70000;
  aim_offset = &grenade;
  player_2 = GetApp()->game->FindEntityByName("player");
  SetType(16);
  slots = &state_machine_2;
  machine = (LeadheadStateMachine *)operator new(20);
  if (machine != NULL) {
    machine->unknown_0 = (int)table_17;
    machine->leadhead_splicer = this;
    machine->current_state = NULL;
    machine->slots = (int)slots;
    machine->leadhead_state = NULL;
  }
  kind = machine;
  index = 0;
  do {
    state = (DoomedState *)operator new(188);
    if (state != NULL) {
      state->unknown_0 = (int)table_13;
      state->state_id = (signed char)index;
      state->owner = (Steinman *)this;
      state->transition_count = 0;
    }
    *(int *)((int)this + index * 4 + 628) = (int)state;
    index = (index + 1) & 255;
  } while (index < 14);
  state_zero = state_machine_2;
  state_zero->current_state = (LittleSister *)LeadheadSplicer_EnterFlee;
  state_zero->previous_state = (LittleSister *)LeadheadSplicer_UpdateFlee;
  state_zero->states = (LittleSister **)LeadheadSplicer_LeaveState;
  state_six = this->state_six;
  state_six->enter = (int)LeadheadSplicer_EnterNothing;
  state_six->update = (int)LeadheadSplicer_UpdateStrafeShoot;
  state_six->exit = (int)LeadheadSplicer_LeaveState;
  state_one = state_machine_2_2;
  state_one->current_state = (LittleSister *)LeadheadSplicer_EnterIdleState;
  state_one->previous_state = (LittleSister *)LeadheadSplicer_UpdateWait;
  state_one->states = (LittleSister **)LeadheadSplicer_LeaveState;
  state_five = state_machine_4;
  state_five->current_state = (LittleSister *)Splicer_PlayThrowAnimation;
  state_five->previous_state = (LittleSister *)LeadheadSplicer_UpdateAim;
  state_five->states = (LittleSister **)LeadheadSplicer_LeaveState;
  state_seven = this->state_seven;
  state_seven->enter = (int)LeadheadSplicer_EnterShootOnce;
  state_seven->update = (int)LeadheadSplicer_UpdateShootOnce;
  state_seven->exit = (int)LeadheadSplicer_LeaveState;
  state_four = this->state_four;
  state_four->enter = (int)LeadheadSplicer_ChooseRetreat;
  state_four->update = (int)LeadheadSplicer_UpdateKeepDistance;
  state_four->exit = (int)LeadheadSplicer_LeaveState;
  state_nine = this->state_nine;
  state_nine->enter = (int)NitroSplicer_Electrocute;
  state_nine->update = (int)Player_TickAttackCooldown;
  state_nine->exit = (int)LeadheadSplicer_LeaveShocked;
  state_ten = state_machine_5;
  state_ten->current_state = (LittleSister *)LeadheadSplicer_HoldShootAnimation;
  state_ten->previous_state = (LittleSister *)LeadheadSplicer_LeaveState;
  state_ten->states = (LittleSister **)LeadheadSplicer_LeaveState;
  state_eleven = state_machine_6;
  state_eleven->current_state = (LittleSister *)Trigger_Activate;
  state_eleven->previous_state = (LittleSister *)LeadheadSplicer_LeaveState;
  state_eleven->states = (LittleSister **)LeadheadSplicer_LeaveState;
  state_twelve = this->state_twelve;
  state_twelve->enter = (int)Enemy_Electrocute;
  state_twelve->update = (int)LeadheadSplicer_UpdateBurning;
  state_twelve->exit = (int)LeadheadSplicer_LeaveBurning;
  state_thirteen = state_machine_7;
  state_thirteen->current_state = (LittleSister *)LeadheadSplicer_StayInState;
  state_thirteen->previous_state = (LittleSister *)LeadheadSplicer_UpdateSidestep;
  state_thirteen->states = (LittleSister **)LeadheadSplicer_LeaveNothing;
  state_two = state_machine_3;
  state_two->current_state = (LittleSister *)Enemy_FollowPathToTarget;
  state_two->previous_state = (LittleSister *)LeadheadSplicer_UpdateChase;
  state_two->states = (LittleSister **)LeadheadSplicer_LeaveState;
  state_three = this->state_three;
  state_three->enter = (int)LeadheadSplicer_BackAway;
  state_three->update = (int)LeadheadSplicer_UpdateBackAway;
  state_three->exit = (int)LeadheadSplicer_LeaveState;
  state_machine_7->Append((int)LeadheadSplicer_HasTargetChanged, state_machine_2);
  state_machine_2_2->Append((int)SecurityCamera_CanSeePlayer, state_machine_4);
  state_machine_2->Append((int)Enemy_ArriveAtWaypoint, state_machine_2);
  state_machine_2->Append((int)SecurityCamera_CanSeePlayer, state_machine_4);
  state_machine_3->Append((int)Enemy_CanSeePlayer2, state_machine_4);
  state_machine_5->Append((int)LeadheadSplicer_IsOnLastFrame, state_machine_6);
  current_waypoint = 0;
  vent = 1;
  distance_to_target_2 = 2000;
  player_2_2 = 150;
  is_solid = 1;
  delay = &distance_to_target;
  *delay = 30;
  sidestep_count = 0;
  has_announced = 0;
  waypoints_passed.x = 0;
  aim_target = NULL;
  unknown_2f0 = NULL;
  wait_timer = NULL;
  move_choice = NULL;
  unknown_2de = 0;
  is_in_hazard = 0;
  water_id = 65535;
  patrol_reverse = 0;
  grab_timer = 0;
  no_offset.x = -1;
  no_offset.y = -1;
  no_offset.z = -1;
  aim_offset->Copy2(&no_offset);
  shot_cooldown = 0;
  back_steps = 0;
  aim_target = player_2;
  is_corpse = 0;
}

int LeadheadSplicer_BackAway(LeadheadSplicer *splicer) {
  Vec3 destination;
  Vec3 facing;
  CollisionWorld *collision;
  RayHit *hit;

  destination.Copy2(splicer->position);
  Entity_GetFacing(&facing, splicer);
  destination.x -= (9216 * (facing.x >> 6) >> 10) * 64;
  Entity_GetFacing(&facing, splicer);
  destination.z -= (9216 * (facing.z >> 6) >> 10) * 64;
  collision = GetApp()->game->level->collision;
  facing.x = 5;
  hit = collision->TraceSight(splicer->position, &destination, splicer, facing.x);
  if (hit->kind == 0 || hit->kind == 3) {
    if (AT(int, splicer->model, 1264) != 4) {
      splicer->model->PlayAnimationSlot(4, 1);
    }
  } else {
    splicer->LeadheadSplicerSetState(5);
    splicer->back_steps = 0;
  }
  return 1;
}

void LeadheadSplicer::CheckStillTargeted() {
  Vec3 to_enemy;
  Vec3 facing;
  Vec3 player_position;
  int is_dead;
  LeadheadSplicer *object;

  if ((int)AT(BigDaddy *, player_2, 1032) == (int)this) {
    object = this;
    GET_POSITION(object, &facing);
    GET_POSITION(player_2, &player_position);
    to_enemy.Subtract(&facing, &player_position);
    to_enemy.x >>= 8;
    to_enemy.z >>= 8;
    Entity_GetFacing(&facing, player_2);
    to_enemy.y = 0;
    facing.y = 0;
    to_enemy.Normalize();
    facing.Normalize();
    if ((int)ArcCos((int)to_enemy.Dot(&facing)) >> 16 <= 30) {
      is_dead = this->is_dead;
      if (is_dead == 0) {
        return;
      }
    }
    AT(BigDaddy *, player_2, 1032) = NULL;
    return;
  }
}

int LeadheadSplicer_ChooseRetreat(LeadheadSplicer *splicer) {
  Vec3 destination;
  Vec3 facing;
  RayHit *hit;
  int next_state;

  if (splicer->distance_to_target_2 >= 0x280000) {
    next_state = 2;
  } else if (splicer->back_steps < 4) {
    destination.Copy2(splicer->position);
    Entity_GetFacing(&facing, splicer);
    destination.x -= (10240 * (facing.x >> 6) >> 10) * 64;
    Entity_GetFacing(&facing, splicer);
    destination.z -= (10240 * (facing.z >> 6) >> 10) * 64;
    hit = GetApp()->game->level->collision->TraceSight(splicer->position, &destination, splicer, 5);
    if (hit->kind == 0 || hit->kind == 3) {
      next_state = 3;
    } else {
      splicer->back_steps = 0;
      splicer->patience = 0;
      next_state = 6;
    }
  } else {
    splicer->patience = 0;
    next_state = 6;
  }
  splicer->LeadheadSplicerSetState(next_state);
  return 1;
}

int LeadheadSplicer::DistanceFromTarget(Vec3 *point) {
  Vec3 from;
  Difference2 difference;
  Vec3 target_position;
  int distance_squared;
  long long z_squared;
  long long x_squared;

  from.x = point->x;
  from.y = point->y;
  from.z = point->z;
  if (aim_target == NULL) {
    aim_target = player_2;
  }
  GET_POSITION(aim_target, &target_position);
  ((Vec3 *)&difference)->Subtract(&target_position, &from);
  x_squared = ((long long)difference.x >> 1) * ((long long)difference.x >> 1) >> 14;
  z_squared = ((long long)difference.z >> 1) * ((long long)difference.z >> 1) >> 14;
  distance_squared = (int)z_squared + (int)x_squared;
  if (*(long long *)table_24 < z_squared + x_squared) {
    distance_squared = *(int *)table_24;
  }
  return Fixed_Sqrt(distance_squared) >> 16;
}

int LeadheadSplicer_EnterFlee(LeadheadSplicer *splicer) {
  int difference[3];
  short next;
  Vec3 *direction;
  Vec3 *waypoints;
  int index;
  short new_next;

  if (splicer->waypoints_passed_2 > 4) {
    splicer->LeadheadSplicerSetState(1);
  } else {
    if (AT(int, splicer->model, 1264) != 6) {
      splicer->model->PlayAnimationSlot(6, 1);
    }
    if (*(unsigned short *)&splicer->vent != *(unsigned short *)&splicer->current_waypoint) {
      splicer->vent = splicer->current_waypoint;
    }
    if (splicer->patrol_reverse == 0) {
      next = splicer->vent;
      if (next >= splicer->waypoint_count - 1) {
        splicer->patrol_reverse = 1;
      step_back:;
        new_next = (short)((unsigned short)next - 1);
      } else {
      step_forward:;
        new_next = (short)((unsigned short)next + 1);
      }
      splicer->vent = new_next;
    } else if (splicer->patrol_reverse == 1) {
      next = splicer->vent;
      if (next <= 0) {
        splicer->patrol_reverse = 0;
        goto step_forward;
      }
      goto step_back;
    }
    direction = &splicer->direction;
    if (splicer->vent < splicer->waypoint_count && splicer->vent >= 0) {
      waypoints = splicer->list.waypoints;
      if (AbsInt(splicer->vent - splicer->current_waypoint) != 1) {
        index = splicer->current_waypoint;
      } else {
        index = splicer->vent;
      }
      ((Vec3 *)difference)->Subtract(&waypoints[index], (Vec3 *)&splicer->model->position);
      direction->Copy2((Vec3 *)difference);
    }
    direction->Normalize();
    splicer->model->FaceDirection(direction);
  }
  return 1;
}

int LeadheadSplicer_EnterIdleState(LeadheadSplicer *splicer) {
  splicer->model->PlayAnimationSlot(0, 1);
  *(unsigned char *)&splicer->attack_step = 0;
  return 1;
}

int LeadheadSplicer_EnterShootOnce(LeadheadSplicer *splicer) {
  if (AT(int, splicer->model, 1264) != 5) {
    splicer->model->PlayAnimationSlot(5, 1);
  }
  return 1;
}

int LeadheadSplicer::HandleMessage(EntityMessage *event, int) {
  Vec3 point;
  unsigned char event_type;
  int is_active;
  Entity *sender;
  Entity *owner;
  int damage;
  int boss_damage;
  int state;
  int new_y;
  unsigned char sender_type;
  BrewHelpers *helpers;
  MessageData *contact;
  int burned_health;
  int burn_state;
  int hit_count;
  App *app;
  AnimatedModel *model;
  char *texture_name;
  int health;
  Entity *linked_entity;
  int dispatcher;
  int shocked_health;
  LeadheadSplicer *named_splicer;
  LeadheadSplicer *woken_splicer;

  if (is_corpse != 0) {
    return 0;
  }
  event_type = event->kind;
  if (event_type != 18) {
    if (event_type <= 18) {
      switch (event_type) {
      case 17:
        if (behaviour == 1) {
          return 0;
        }
        is_active = is_active_2;
        if (is_active == 0 || is_dying != 0) {
          return 0;
        }
        sender = event->sender;
        aim_target = (Entity *)(int)sender;
        if (sender == NULL) {
          return 0;
        }
        sidestep_count = 1;
        switch (event->sender->type) {
        case 32:
          sidestep_count = 0;
          owner = AT(Entity *, event->sender, 324);
          target = owner;
          aim_target = (Entity *)(int)owner;
        case 2:
          sidestep_count = 0;
          target = event->sender;
          unknown_2f0 = (Model *)1;
        case 4:
        case 6:
          aim_target = (Entity *)(int)event->sender;
          boss_damage = event->data->amount;
          if (is_stunned != 0) {
            boss_damage = (short)(GetApp()->game->level->values->stunned_damage_multiplier * boss_damage);
          }
          player_2_2 -= boss_damage;
          if (AT(unsigned char, AT(int, kind, 8), 184) != 5) {
            LeadheadSplicerSetState(5);
          }
          if (player_2_2 <= 0) {
            waypoints_passed.x = 0;
            player_2_2 = 0;
            state = 10;
            LeadheadSplicerSetState(state);
          }
          break;
        default:
          unknown_2f0 = NULL;
          damage = event->data->amount;
          if (is_stunned != 0) {
            damage = (short)(GetApp()->game->level->values->stunned_damage_multiplier * damage);
          }
          player_2_2 -= damage;
          if (event->sender->type == 0) {
            AT(int, player_2, 1032) = (int)this;
          }
          if (damage < 30 && unknown_2de < 5) {
            unknown_2de = (signed char)(unknown_2de + 1);
          } else {
            unknown_2de = 0;
          }
          if (GetApp()->game->level->values->unknown_20 < damage) {
            patience = 0;
          }
          if (player_2_2 <= 0) {
            player_2_2 = 0;
            LeadheadSplicerSetState(10);
          }
          if (is_stunned != 0 || AT(unsigned char, AT(int, kind, 8), 184) == 5) {
            return 0;
          }
          state = 5;
          LeadheadSplicerSetState(state);
          break;
        }
        break;
      case 2:
        sender_type = *(signed char *)&event->sender->type;
        helpers = (BrewHelpers *)GET_HELPER();
        if (sender_type != 14) {
          if (sender_type <= 14) {
            switch (sender_type) {
            case 2:
              if (event->sender->is_dead != NULL || helpers->GetAppInstance()->game->level_number == 1) {
                if (CheckTargetAhead(event->sender, radius + event->sender->radius) != 0) {
                  return 0;
                }
              }
              Entity_GetPreviousPosition(&point, this);
              ((Vec3 *)&this->model->position)->Copy2(&point);
            default:
            step_back:;
              StepAroundObstacle();
              break;
            case 0:
              Entity_GetPreviousPosition(&point, this);
              ((Vec3 *)&this->model->position)->Copy2(&point);
              goto step_back;
            }
          } else {
            switch (sender_type) {
            case 16:
              if (behaviour == 1) {
                return 0;
              }
              Entity_GetPreviousPosition(&point, this);
              ((Vec3 *)&this->model->position)->Copy2(&point);
              goto step_back;
            case 15:
              if ((event->sender->is_dead != NULL || helpers->GetAppInstance()->game->level_number == 1) &&
                  CheckTargetAhead(event->sender, radius + event->sender->radius) != 0) {
                return 0;
              }
              Entity_GetPreviousPosition(&point, this);
              ((Vec3 *)&this->model->position)->Copy2(&point);
            default:
              goto step_back;
            }
          }
        } else {
          if (event->sender->is_dead != NULL || helpers->GetAppInstance()->game->level_number == 1) {
            if (CheckTargetAhead(event->sender, radius + event->sender->radius) != 0) {
              return 0;
            }
            Entity_GetPreviousPosition(&point, this);
            ((Vec3 *)&this->model->position)->Copy2(&point);
            goto step_back;
          }
          Entity_GetPreviousPosition(&point, this);
          ((Vec3 *)&this->model->position)->Copy2(&point);
          goto step_back;
        }
        break;
      case 1:
        if (behaviour != 0) {
          return 0;
        }
        if (is_active_2 != 0) {
          contact = event->data;
          new_y = contact->contact_point.y + 0x10000;
          this->model->position_y = (char *)new_y;
        }
        break;
      case 3:
        if (behaviour != 0 || is_active_2 == 0) {
          return 0;
        }
        new_y = floor_height;
        this->model->position_y = (char *)new_y;
        break;
      }
    } else {
      switch (event_type) {
      case 54:
        if (is_active_2 == 0) {
          return 0;
        }
        if (event->sender->type == 0) {
          AT(int, player_2, 1032) = (int)this;
        }
        sidestep_count = 1;
        burned_health = player_2_2 - event->data->amount;
        player_2_2 = burned_health;
        if (burned_health == 0 || burned_health < 0) {
          player_2_2 = 0;
          burn_state = 10;
          LeadheadSplicerSetState(burn_state);
        } else if (is_stunned == 0 && AT(unsigned char, AT(int, kind, 8), 184) != 5) {
          burn_state = 5;
          LeadheadSplicerSetState(burn_state);
        }
        named_splicer = this;
        if (STRCMP(named_splicer->GetName(), "Splicer_Bread_8") == 0 && GetApp()->game->level_number == 3) {
          hit_count = is_provoked + 1;
          is_provoked = hit_count;
          if (hit_count <= 2) {
            app = GetApp();
            app->game->sound->Play(29);
          }
        }
        if (move_choice != NULL) {
          break;
        }
        move_choice = (Model *)1;
        switch (variant) {
        default:;
        case 0:
        case 1:
        case 5:
        case 6:
          model = this->model;
          texture_name = "deadbody_babyjane_burn.png";
          break;
        case 2:
          model = this->model;
          texture_name = "deadbody_bread_burn.png";
          break;
        case 3:
          model = this->model;
          texture_name = "deadbody_ladysmith_burn.png";
          break;
        case 4:
          model = this->model;
          texture_name = "deadbody_dr.grossman_burn.png";
          break;
        }
        model->SetTexture(texture_name);
        break;
      case 30:
        is_active_2 = 1;
        GetApp();
        GetApp();
        woken_splicer = this;
        if (STRCMP(woken_splicer->GetName(), "Splicer_DrGrossman_1") == 0) {
          AT(short, this, 740) = 1;
        }
        break;
      case 50:
        if (behaviour == 1) {
          return 0;
        }
        if (AT(unsigned char, AT(int, kind, 8), 184) != 12 && AT(unsigned char, AT(int, kind, 8), 184) != 10) {
          health = player_2_2;
          if (health > 0) {
            distance_to_target = 10;
            LeadheadSplicerSetState(12);
            GetApp()->game->level->effects->Add(20, &point, 60, this);
          }
        }
        is_stunned = 1;
        break;
      }
    }
  } else {
    if (behaviour == 1) {
      return 0;
    }
    if (event->sender->type == 0) {
      AT(int, player_2, 1032) = (int)this;
    }
    sidestep_count = 1;
    if (is_in_hazard != 0) {
      is_stunned = 0;
      linked_entity = GetApp()->game->FindEntityById(water_id);
      dispatcher = (int)GetApp()->game->dispatcher;
      point.x = 0;
      SendEntityEvent(dispatcher, this, linked_entity, 0, 2, (char *)point.x);
    }
    if (AT(unsigned char, AT(int, kind, 8), 184) == 9 || AT(unsigned char, AT(int, kind, 8), 184) == 12 ||
        AT(unsigned char, AT(int, kind, 8), 184) == 10) {
      return 0;
    }
    shocked_health = player_2_2;
    if (shocked_health <= 0) {
      return 0;
    }
    sidestep_count = 1;
    distance_to_target = 10;
    LeadheadSplicerSetState(9);
    is_stunned = 1;
  }
  return 0;
}

Enemy *LeadheadSplicer_HoldShootAnimation(LeadheadSplicer *splicer) {
  Enemy *animation;
  AnimatedModel *model;

  if ((int)splicer->player_2_2 <= 0) {
    splicer->is_dying = 1;
  }
  animation = (Enemy *)splicer->model->GetAnimationSlot();
  if ((int)animation != 3) {
    model = splicer->model;
    return model->PlayAnimationSlot(3, 0);
  }
  return animation;
}

int LeadheadSplicer_IsOnLastFrame(LeadheadSplicer *splicer) {
  int frame;

  frame = splicer->model->GetCurrentFrame(1, 0);
  if (splicer->model->GetFrameCount(1, 0) == frame + 1) {
    return 1;
  }
  return 0;
}

void Entity::LeadheadSplicerLoad(int variant, AnyData *weapon_kind) {
  Vec3 axis;
  int variant_number;
  AnimatedModel *model;
  char *model_file;
  AnimatedModel *loaded_model;
  Model *gun_model;

  AT(AnimatedModel *, this, 552) = new AnimatedModel(GetApp()->game->engine);
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  AT(AnimatedModel *, this, 552)->SetRight(&axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  AT(AnimatedModel *, this, 552)->SetForward(&axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  AT(AnimatedModel *, this, 552)->SetUp(&axis);
  variant_number = variant & 255;
  AT(unsigned char, this, 743) = (signed char)variant;
  if (variant_number != 1) {
    if (variant_number == 2) {
      model = AT(AnimatedModel *, this, 552);
      model_file = "splicer_bread.m3d";
    } else if (variant_number == 3) {
      model = AT(AnimatedModel *, this, 552);
      model_file = "ladysmith_splicer_idle.m3d";
    } else if (variant_number == 4) {
      model = AT(AnimatedModel *, this, 552);
      model_file = "grossman_splicer.m3d";
    } else {
      model = AT(AnimatedModel *, this, 552);
      model_file = "babyjane_splicer_idle.m3d";
    }
  } else {
    model = AT(AnimatedModel *, this, 552);
    model_file = "babyjane_splicer_idle.m3d";
  }
  model->Load(model_file);
  AT(AnimatedModel *, this, 552)->SetScale(0, 0, 0);
  AT(AnimatedModel *, this, 552)->SetRotation(0, 0, 0);
  axis.y = 0;
  axis.x = 0x10000;
  axis.z = 0;
  AT(AnimatedModel *, this, 552)->SetRight(&axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  AT(AnimatedModel *, this, 552)->SetForward(&axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  AT(AnimatedModel *, this, 552)->SetUp(&axis);
  loaded_model = AT(AnimatedModel *, this, 552);
  position = (Vec3 *)(int)&loaded_model->position;
  facing = (Vec3 *)(int)&loaded_model->forward;
  right = (Vec3 *)(int)&loaded_model->right;
  gun_model = new Model(GetApp()->game->engine);
  AT(Model *, this, 724) = gun_model;
  switch ((int)weapon_kind) {
  case 4:
    Model_Load((ModelView *)gun_model, "machinegun.m3d");
    AT(unsigned char, this, 742) = 1;
    AT(short, this, 792) = 3;
    break;
  case 3:
    Model_Load((ModelView *)gun_model, "revolver.m3d");
    AT(unsigned char, this, 742) = 0;
    AT(short, this, 792) = 2;
    break;
  default:
    Model_Load((ModelView *)gun_model, "revolver.m3d");
    AT(unsigned char, this, 742) = 0;
    break;
  }
  AT(AnimatedModel *, this, 552)
      ->AttachToBone(AT(AnimatedModel *, this, 552)->GetBone(0), (Attachment *)AT(Model *, this, 724), 16);
  LeadheadSplicerLoadAnimations(AT(unsigned char, this, 742));
  ((LeadheadSplicer *)this)->LeadheadSplicerSetState(1);
  SetScriptedRole((char *)axis.x, (char *)axis.y, (char *)axis.z);
}

void Entity::LeadheadSplicerLoadAnimations(int unused) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    Name name;
    char files[60];
    char shoot_file[60];
    char electrobolt_file[60];
    char fall_file[60];
    char run_file[60];
    char alert_file[60];
    char walk_file[60];
    char strafe_file[60];
    int late_files[17];
  } together;
  auto &name = together.name;
  auto &files = together.files;
  auto &shoot_file = together.shoot_file;
  auto &electrobolt_file = together.electrobolt_file;
  auto &fall_file = together.fall_file;
  auto &run_file = together.run_file;
  auto &alert_file = together.alert_file;
  auto &walk_file = together.walk_file;
  auto &strafe_file = together.strafe_file;
  auto &late_files = together.late_files;
#else
  int late_files[17];
  char strafe_file[60];
  char walk_file[60];
  char alert_file[60];
  char run_file[60];
  char fall_file[60];
  char electrobolt_file[60];
  char shoot_file[60];
  char files[60];
  Name name;
#endif
  unsigned int slot;
  BrewHelpers *helpers;
  Function copy_string;
  unsigned char weapon_type;
  unsigned int index;
  char *file_name;
  NameBuffer *copy;
  Buffer *buffer;

  slot = 0;
  do {
    STRCPY((int)files + slot * 60, text_ption_1_a3d);
    slot = (slot + 1) & 255;
  } while (slot < 9);
  if (GetApp()->game->level_number == 1) {
    helpers = (BrewHelpers *)GET_HELPER();
    copy_string = helpers->strcpy;
    copy_string(late_files, "thuggish_splicer_jump_waterfall.a3d");
  }
  weapon_type = AT(signed char, this, 742);
  late_files[16] = (int)alert_file;
  late_files[15] = (int)run_file;
  if (weapon_type == 0) {
    STRCPY(files, "leadheaded_splicer_idle.a3d");
    STRCPY(strafe_file, "leadheaded_splicer_strafe_shoot.a3d");
    STRCPY(shoot_file, "leadheaded_splicer_shoot.a3d");
    STRCPY(electrobolt_file, "leadheaded_splicer_hurt_electrobolt.a3d");
    STRCPY(fall_file, "leadheaded_splicer_fall.a3d");
    STRCPY(walk_file, "leadheaded_splicer_walk.a3d");
    STRCPY(late_files[15], "leadheaded_splicer_run.a3d");
    STRCPY(late_files[16], "leadheaded_splicer_revolver_alert.a3d");
  } else if (weapon_type == 1) {
    STRCPY(files, "leadheaded_splicer_idle.a3d");
    STRCPY(strafe_file, "leadheaded_splicer_machinegun_strafe_shoot.a3d");
    STRCPY(shoot_file, "leadheaded_splicer_machinegun_shoot.a3d");
    STRCPY(electrobolt_file, "leadheaded_splicer_machinegun_hurt_electrobolt.a3d");
    STRCPY(fall_file, "leadheaded_splicer_fall.a3d");
    STRCPY(walk_file, "leadheaded_splicer_machinegun_walk.a3d");
    STRCPY(late_files[15], "leadheaded_splicer_machinegun_run.a3d");
    STRCPY(late_files[16], "leadheaded_splicer_machinegun_alert.a3d");
  }
  index = 0;
  do {
    file_name = (char *)((int)files + index * 60);
    if (file_name != NULL && STRCMP(file_name, text_ption_1_a3d) != 0) {
      name.file_name = file_name;
      name.length = NULL;
      copy = ((String *)&name)->TextLength(file_name);
      if (((String *)&name)->Allocate((int)copy) != NULL) {
        name.length->length = (int)copy;
        ((String *)&name)->CopyChars(file_name);
      }
      if (!1) {
        operator delete[]((void *)(int)file_name);
      }
      AT(AnimatedModel *, this, 552)->AddAnimationName((String *)&name);
      buffer = name.length;
      FREE(buffer);
    }
    index = (index + 1) & 255;
  } while (index < 9);
}

int LeadheadSplicer::Render() {
  BrewHelpers *helpers;
  App *app;
  App *app2;
  App *app3;
  App *app4;

  if (is_active_2 == 0) {
    return is_active_2;
  }
  helpers = (BrewHelpers *)GET_HELPER();
  if (is_corpse != 0) {
    app = helpers->GetAppInstance();
    app->game->renderer->DrawModel(corpse_model, 1);
  } else {
    app2 = helpers->GetAppInstance();
    app2->game->renderer->DrawModel((Model *)waypoints_passed.y, 1);
    app3 = GetApp();
    app3->game->renderer->DrawScaledModel(model, 1);
    if (waypoints_passed.z != NULL) {
      app4 = GetApp();
      app4->game->renderer->DrawModel((Model *)waypoints_passed.z, 1);
    }
  }
  return 1;
}

int LeadheadSplicer::Reset() {
  Vec3 *waypoints;

  if (*(unsigned int *)&list.path_length > 3) {
    waypoints = list.waypoints;
    SetPosition(waypoints);
  }
  current_waypoint = 0;
  StateMachine_HandleEvent(kind, 1);
  has_announced = 0;
  target = NULL;
  aim_target = NULL;
  if (behaviour == 3) {
    is_dead = 1;
  }
  return 0;
}

LeadheadSplicer *Entity::LeadheadSplicerSetState(int state_id) {
  if (state_id < 14) {
    return StateMachine_HandleEvent(AT(LeadheadStateMachine *, this, 624), state_id);
  }
  return (LeadheadSplicer *)this;
}

// Turns the splicer until it finds a clear way to step around something.
void LeadheadSplicer::StepAroundObstacle() {
  Vec3 destination;
  Vec3 facing;
  CameraNode *old_yaw;
  int turn;
  CollisionWorld *collision;

  old_yaw = model->yaw;
  destination.Copy2(position);
  turn = 0;
  do {
    destination.Copy2(position);
    model->SetYaw2((CameraNode *)((int)old_yaw + turn * 65536));
    Entity_GetFacing(&facing, this);
    destination.x += (15360 * (facing.x >> 6) >> 10) * 64;
    Entity_GetFacing(&facing, this);
    destination.z += (15360 * (facing.z >> 6) >> 10) * 64;
    collision = GetApp()->game->level->collision;
    facing.x = 5;
    if (collision->TraceSight(position, &destination, this, facing.x)->kind == 0) {
      model->MoveForward(0x58000);
      LeadheadSplicerSetState(kind->current_state->state_id);
      return;
    }
    turn += 20;
  } while (turn <= 360);
  model->SetYaw2(old_yaw);
  LeadheadSplicerSetState(kind->current_state->state_id);
}

int LeadheadSplicer::Update(BaseEngine *) {
  Vec3 old_position;
  Vec3 position;
  Vec3 scratch;
  Model *box;
  CollisionWorld *collision;
  Entity *player;
  Entity *target_flag;
  unsigned char sector_number;
  SectorSlot *sector_entry;
  unsigned int i;
  SectorSlot *item_sector;
  Match *item;
  Entity *entity;
  int position_address;
  int dispatcher;
  MethodOffsets *methods;
  int animate_offset;
  Entity *trigger;
  int trigger_dispatcher;
  SectorSlot *own_sector;
  LeadheadSplicer *first_splicer;
  LeadheadSplicer *second_splicer;
  LeadheadSplicer *third_splicer;

  if (is_active_2 == 0) {
    is_active = 0;
  } else {
    is_active = GetApp()->game->IsEntityInWater(this);
    if (is_corpse != 0) {
      if (loot_count == 0) {
        is_solid = 0;
      }
    } else {
      first_splicer = this;
      first_splicer->UpdateFloorHeight();
      if (is_active != 0) {
        UpdateNothing();
        if (is_active != 0) {
        next_step:;
          UpdateModelVisibility();
          if (UpdateScript() != 0) {
            return 0;
          }
          if (shot_cooldown > 0) {
            shot_cooldown--;
          }
          if (sidestep_count != 0 && is_dead == 0) {
            collision = GetApp()->game->level->collision;
            scratch.x = 5;
            if (collision->TraceSight(this->position, player_2->position, this, scratch.x)->kind == 0) {
              old_position.Subtract(player_2->position, this->position);
              grenade.Copy2(&old_position);
              grenade.Normalize();
            }
          }
          if (aim_target != NULL) {
            player = player_2;
            if ((int)aim_target != (int)player) {
              target_flag = (Entity *)aim_target->is_dead;
              if (target_flag != NULL) {
                aim_target = NULL;
                unknown_2f0 = NULL;
                StateMachine_HandleEvent(kind, 0);
              }
            }
          }
          if (player_2_2 <= 0) {
            player_2_2 = 0;
            is_dying = 1;
            if (AT(unsigned char, AT(int, kind, 8), 184) != 10 && AT(unsigned char, AT(int, kind, 8), 184) != 11) {
              LeadheadSplicerSetState(10);
            }
          }
          if (is_triggered != 0) {
            sector_number = *(signed char *)&sector_index;
            if (sector_number != -1 && GetApp()->game->level->frame % 10 == 0) {
              for (i = 0;
                   *(unsigned int *)&(
                        *(PendingSectorList *)&(
                             sector_entry = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index])
                             ->sector->entities_2)
                        .count > i;
                   i = (i + 1) & 255) {
                item_sector = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index];
                item = (Match *)&(*(PendingSectorList *)&item_sector->sector->entities_2).items[i];
                entity = item->entity;
                if (entity->type == 28) {
                  old_position.Copy2(this->position);
                  old_position.y -= 0x10000;
                  if (entity->is_triggered == 0 &&
                      ((TriggerZone *)((int)entity + 320))->ContainsPoint(&old_position) != 0) {
                    position_address = (int)this->position;
                    dispatcher = (int)GetApp()->game->dispatcher;
                    scratch.x = 54;
                    scratch.y = position_address;
                    SendEntityEvent(dispatcher, this, entity, 0, scratch.x, (char *)scratch.y);
                  }
                }
              }
            }
          }
          second_splicer = this;
          GET_POSITION(second_splicer, &old_position);
          if (is_dead == 0) {
            StateMachine_RunTransitions(kind, 0);
          }
          model->Update(0, 1);
          VCALL(waypoints_passed.y, 20)(waypoints_passed.y, 0, 1);
          if (waypoints_passed.z != 0) {
            methods = (MethodOffsets *)*(int *)waypoints_passed.z;
            animate_offset = methods->animate_offset;
            METHOD(METHOD_ADDRESS(animate_offset, methods))(waypoints_passed.z, 0, 1);
          }
          if (is_dead == 0) {
            CheckStillTargeted();
          } else if (GetApp()->game->level->state != 5 && Player_IsFacingTarget((PlayerView3 *)player_2, this) != 0) {
            AT(int, player_2, 712) = (int)this;
            GetApp()->game->level->ChangeState(5, 10);
          }
          if (AT(unsigned short, this, 740) == 1 && player_2_2 < 130) {
            AT(short, this, 740) = 2;
            trigger = GetApp()->game->FindEntityByName("zTrigger_6");
            if (trigger != NULL) {
              trigger_dispatcher = (int)GetApp()->game->dispatcher;
              scratch.x = 38;
              scratch.y = 0;
              SendEntityEvent(trigger_dispatcher, this, trigger, 0, scratch.x, (char *)scratch.y);
            }
          }
          third_splicer = this;
          GET_POSITION(third_splicer, &position);
          if (1 == old_position.Equals(&position)) {
            is_moving = 0;
          } else {
            scratch.x = old_position.x;
            scratch.y = old_position.y;
            scratch.z = old_position.z;
            previous_position.Copy2(&scratch);
            is_moving = 1;
            if (*(unsigned int *)&(*(Sectors *)&GetApp()->game->list_3).count > sector_index) {
              own_sector = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index];
              own_sector->sector->OpenDoorsFor(this);
            }
          }
          return 1;
        }
      }
      if (is_dead != 0 && is_corpse == 0) {
        box = new Model(GetApp()->game->engine);
        corpse_model = box;
        Model_Load((ModelView *)box, "lock_box.m3d");
        ((Vec3 *)&corpse_model->position)->Copy2(this->position);
        corpse_model->Update(0, 1);
        is_corpse = 1;
      } else {
        goto next_step;
      }
    }
  }
  return 0;
}

int LeadheadSplicer_UpdateAim(LeadheadSplicer *splicer) {
  int difference[3];
  int state_id;

  splicer->patience = *(unsigned short *)&splicer->patience - 1;
  if (splicer->aim_target == NULL || splicer->aim_target->is_dead != 0) {
    splicer->aim_target = splicer->player_2;
  }
  ((Vec3 *)difference)->Subtract(splicer->aim_target->position, splicer->position);
  splicer->direction.Copy2((Vec3 *)difference);
  splicer->direction.Normalize();
  splicer->model->FaceDirection(&splicer->direction);
  if (splicer->IsOutOfFiringRange() != 0 && splicer->aim_target == splicer->player_2) {
    state_id = 4;
  } else if (splicer->patience <= 0) {
    state_id = 6;
  } else {
    state_id = 7;
  }
  splicer->LeadheadSplicerSetState(state_id);
  return 1;
}

int LeadheadSplicer_UpdateBackAway(LeadheadSplicer *splicer) {
  if (Enemy_CanSeePlayer2(splicer) != 0) {
    splicer->back_steps = 0;
    splicer->LeadheadSplicerSetState(5);
  } else if (splicer->back_steps < 4) {
    splicer->model->MoveBackward(0x40000);
    splicer->back_steps = (signed char)(splicer->back_steps + 1);
  } else {
    splicer->LeadheadSplicerSetState(5);
  }
  if (splicer->CanShootPlayer() != 0) {
    splicer->FireGun();
  }
  return 1;
}

int LeadheadSplicer_UpdateBurning(LeadheadSplicer *splicer) {
  int health;

  health = splicer->player_2_2 - 15;
  splicer->player_2_2 = health;
  if (health <= 0) {
    splicer->LeadheadSplicerSetState(10);
  }
  return 1;
}

int LeadheadSplicer_UpdateChase(LeadheadSplicer *splicer) {
  Scratch5 scratch;
  CollisionWorld *collision;
  RayHit *trace;
  int zero;
  Vec3 *direction;
  int sees_player;

  collision = GetApp()->game->level->collision;
  scratch.unknown_0 = 5;
  trace = collision->TraceSight(splicer->position, splicer->player_2->position, splicer, scratch.unknown_0);
  zero = 0;
  direction = &splicer->direction;
  if (trace->kind != 0) {
    if (trace->kind == 2) {
      sees_player = 0;
      if (trace->entity != splicer->player_2) {
        goto shoot_or_walk;
      }
    } else {
      sees_player = 0;
      if (trace->kind != 3) {
        goto shoot_or_walk;
      }
    }
  }
  sees_player = 0;
  if (10 >= AbsInt(splicer->position->y - splicer->player_2->position->y) >> 16) {
    ((Vec3 *)&scratch)->Subtract(splicer->player_2->position, splicer->position);
    direction->Copy2((Vec3 *)&scratch);
    direction->Normalize();
    splicer->model->FaceDirection(direction);
    splicer->grab_timer = zero;
    sees_player = 1;
  }
shoot_or_walk:;
  if (splicer->CanShootPlayer() != 0) {
    if (sees_player == 0) {
      ((Vec3 *)&scratch)->Subtract(splicer->player_2->position, splicer->position);
      direction->Copy2((Vec3 *)&scratch);
      direction->Normalize();
      splicer->model->FaceDirection(direction);
      splicer->model->PauseAnimation(1, 0);
    } else {
      splicer->model->MoveForward(0x40000);
      splicer->model->ResumeAnimation(1, 0);
    }
    splicer->FireGun();
  } else {
    if ((splicer->shot_cooldown > 10 || *(unsigned short *)&splicer->shots_in_burst == 0) && splicer->grab_timer != 0) {
      direction->Copy2((Vec3 *)((int)splicer + 796));
      splicer->model->FaceDirection(direction);
    }
    splicer->model->MoveForward(0x40000);
    splicer->model->ResumeAnimation(1, 0);
  }
  if (splicer->grab_timer != 0 && Enemy_ArriveAtWaypoint(splicer) != 0) {
    splicer->LeadheadSplicerSetState(2);
  }
  return 1;
}

int LeadheadSplicer_UpdateFlee(LeadheadSplicer *splicer) {
  splicer->model->MoveForward(0x18000);
  return 1;
}

int LeadheadSplicer::UpdateFloorHeight() { floor_height = (int)model->position_y - 0x30000; }

int LeadheadSplicer_UpdateKeepDistance(LeadheadSplicer *splicer) {
  Vec3 target_position;
  Vec3 position;
  int difference[3];
  Vec3 *direction;
  unsigned short timer;
  LeadheadSplicer *object;

  direction = &splicer->direction;
  if (splicer->aim_target != NULL) {
    object = splicer;
    GET_POSITION(object, &target_position);
    GET_POSITION(splicer->aim_target, &position);
    ((Vec3 *)difference)->Subtract(&position, (Vec3 *)&splicer->model->position);
    direction->Copy2((Vec3 *)difference);
    splicer->model->FaceDirection(direction);
    splicer->distance_to_target_2 = splicer->DistanceFromTarget(&target_position);
  } else {
    GET_POSITION(splicer->player_2, &target_position);
    position.Subtract(&target_position, (Vec3 *)&splicer->model->position);
    direction->Copy2(&position);
    splicer->model->FaceDirection(direction);
  }
  if (splicer->distance_to_target_2 < 30) {
    splicer->WalkBackward(0x20000);
  } else if (splicer->distance_to_target_2 <= 54) {
    splicer->retreat_timer = 0;
  } else {
    splicer->WalkForward(0x20000);
  }
  if (*(unsigned short *)&splicer->retreat_timer != 0) {
    timer = splicer->retreat_timer;
    splicer->retreat_timer = timer - 1;
  } else {
    splicer->LeadheadSplicerSetState(7);
  }
  return 1;
}

int LeadheadSplicer::UpdateNothing() { return 0; }

// Plays out the set pieces some splicers have before they fight.
int LeadheadSplicer::UpdateScript() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int to_x;
    int to_y;
    int to_z;
  } together;
  auto &to_x = together.to_x;
  auto &to_y = together.to_y;
  auto &to_z = together.to_z;
#else
  int to_z;
  int to_y;
  int to_x;
#endif
  Scratch7 scratch;
  BrewHelpers *helpers;
  Rosie *rosie;
  int dispatcher;
  int second_dispatcher;
  int delay;
  int x;
  int y;
  int z;
  int frame;
  AnimatedModel *model;
  LeadheadSplicer *object;

  if (behaviour != 1) {
    helpers = (BrewHelpers *)GET_HELPER();
    switch (behaviour) {
    case 3:
      if (helpers->GetAppInstance()->game->FindEntityByName("bigdaddyRosie_1")->is_dead == NULL) {
        return 0;
      }
      behaviour = 0;
      break;
    case 2:
      rosie = (Rosie *)helpers->GetAppInstance()->game->FindEntityByName("bigdaddyRosie_1");
      to_z = 0x640000;
      if (rosie == NULL) {
        return 0;
      }
      scratch.unknown_0 = 0xd70000;
      scratch.to_y = NULL;
      if (CanNotice((Target7 *)rosie, &to_z, 0x640000, scratch.unknown_0, (int)scratch.to_y) != 0) {
        to_y = 1;
        dispatcher = (int)GetApp()->game->dispatcher;
        scratch.unknown_0 = 17;
        scratch.to_y = (char *)&to_y;
        SendEntityEvent(dispatcher, this, (Entity *)rosie, 0, scratch.unknown_0, scratch.to_y);
        second_dispatcher = (int)GetApp()->game->dispatcher;
        scratch.unknown_0 = 17;
        scratch.to_y = (char *)&to_y;
        SendEntityEvent(second_dispatcher, (Entity *)rosie, this, 0, scratch.unknown_0, scratch.to_y);
        behaviour = 3;
        LeadheadSplicerSetState(5);
      }
      if (rosie->unknown_78 == 0) {
        return 0;
      }
      behaviour = 0;
      break;
    }
  } else {
    delay = ticks - 1;
    ticks = delay;
    if (delay >= 0) {
      return 1;
    }
    ticks = 0;
    if (is_dead == 0 && player_2_2 > 0) {
      is_hidden = 0;
      is_active = 1;
      ((Vec3 *)&to_x)->Subtract((Vec3 *)&((Items5 *)list.waypoints)[current_waypoint], position);
      to_y = 0;
      if ((*(unsigned short *)&current_waypoint == 0 || *(unsigned short *)&current_waypoint == 1) &&
          this->model->GetAnimationSlot() != 6) {
        this->model->PlayAnimationSlot(6, 1);
      }
      if (current_waypoint < 2) {
        x = to_x >> 6;
        y = to_y >> 6;
        z = to_z >> 6;
        if (((x * x >> 10) + (y * y >> 10) + (z * z >> 10)) * 64 < 0x640000) {
          current_waypoint++;
        } else {
          ((Vec3 *)&to_x)->Normalize();
          this->model->FaceDirection((Vec3 *)&to_x);
          this->model->MoveForward(0x10000);
          this->model->Update(0, 1);
        }
      } else {
        if (this->model->GetAnimationSlot() != 8) {
          this->model->PlayAnimationSlot(8, 1);
        }
        position->Copy2((Vec3 *)&((Items5 *)list.waypoints)[1]);
        ((Vec3 *)&scratch)->Subtract((Vec3 *)&((Items5 *)list.waypoints)[1], (Vec3 *)&((Items5 *)list.waypoints)[2]);
        ((Vec3 *)&to_x)->Copy2((Vec3 *)&scratch);
        this->model->SetYaw2(NULL);
        this->model->Update(0, 1);
        frame = this->model->GetCurrentFrame(1, 0);
        if (frame > this->model->GetFrameCount(1, 0) - 1) {
          list.RemoveAt(0);
          list.RemoveAt(0);
          current_waypoint = 0;
          model = this->model;
          position = (Vec3 *)(int)&model->position;
          *(int *)position = model->GetBone(17)->world_x;
          position->y = this->model->GetBone(17)->world_y;
          position->z = this->model->GetBone(17)->world_z;
          LeadheadSplicerSetState(5);
          object = this;
          object->UpdateFloorHeight();
          behaviour = 0;
          is_hidden = 1;
        } else {
          position = (Vec3 *)((int)this + 72);
          *(int *)position = this->model->GetBone(17)->world_x;
          position->y = this->model->GetBone(17)->world_y;
          position->z = this->model->GetBone(17)->world_z;
        }
      }
      return 1;
    }
    behaviour = 0;
  }
  return 0;
}

int LeadheadSplicer_UpdateShootOnce(LeadheadSplicer *splicer) {
  if (splicer->CanShootPlayer() != 0) {
    splicer->FireGun();
  }
  splicer->LeadheadSplicerSetState(5);
  return 0;
}

int LeadheadSplicer_UpdateSidestep(LeadheadSplicer *splicer) {
  Vec3 position;
  Vec3 target_position;
  Vec3 direction;
  int difference[3];
  LeadheadSplicer *object;

  object = splicer;
  GET_POSITION(object, &position);
  GET_POSITION(splicer->aim_target, &target_position);
  ((Vec3 *)difference)->Subtract(&target_position, &position);
  direction.Copy2((Vec3 *)difference);
  splicer->model->FaceDirection(&direction);
  splicer->StepAroundObstacle();
  return 0;
}

// The splicer steps from side to side while shooting.
int LeadheadSplicer_UpdateStrafeShoot(LeadheadSplicer *splicer) {
  Vec3 left_point;
  Vec3 right_point;
  Vec3 scratch;
  BrewHelpers *helpers;
  RayHit *left_trace;
  Entity *left_hit;
  Entity *left_player;
  RayHit *right_trace;
  Entity *right_hit;
  Entity *right_player;
  RayHit *first_right_trace;
  Entity *first_right_hit;
  Entity *first_right_player;
  RayHit *then_left_trace;
  Entity *then_left_hit;
  Entity *then_left_player;

  if (splicer->CanShootPlayer() != 0) {
    splicer->FireGun();
  }
  splicer->patience = *(unsigned short *)&splicer->patience + 1;
  left_point.Copy2(splicer->position);
  right_point.Copy2(splicer->position);
  scratch.Subtract(splicer->player_2->position, splicer->position);
  splicer->direction.Copy2(&scratch);
  splicer->direction.Normalize();
  splicer->model->FaceDirection(&splicer->direction);
  if (splicer->behaviour != 3) {
    splicer->aim_target = splicer->player_2;
  }
  AnimatedModel_CopyForward(&scratch, splicer->model);
  left_point.x += (20480 * (scratch.x >> 6) >> 10) * 64;
  AnimatedModel_CopyForward(&scratch, splicer->model);
  left_point.z += (20480 * (scratch.z >> 6) >> 10) * 64;
  AnimatedModel_CopyForward(&scratch, splicer->model);
  right_point.x += (20480 * (-scratch.x >> 6) >> 10) * 64;
  AnimatedModel_CopyForward(&scratch, splicer->model);
  right_point.z += (20480 * (-scratch.z >> 6) >> 10) * 64;
  if (splicer->patience > 6) {
    splicer->LeadheadSplicerSetState(5);
    splicer->patience = 20;
    splicer->back_steps = 0;
    splicer->LeadheadSplicerSetState(5);
  } else if (*(unsigned short *)&splicer->patience == 1) {
    if (GetApp()->game->level->frame % 3 == 0) {
      if (*(unsigned short *)&splicer->can_see_target == 1) {
        splicer->can_see_target = 0;
      } else {
        splicer->can_see_target = 1;
      }
    }
    helpers = (BrewHelpers *)GET_HELPER();
    if (*(unsigned short *)&splicer->can_see_target == 1) {
      left_trace =
          helpers->GetAppInstance()->game->level->collision->TraceSight(splicer->position, &left_point, splicer, 5);
      switch ((unsigned int)left_trace->kind) {
      case 2:
        left_hit = left_trace->entity;
        left_player = splicer->player_2;
        if (left_hit == left_player) {
        keep_left:;
          splicer->can_see_target = 0;
        check_timer:;
          if (splicer->patience <= 6) {
            goto strafe;
          }
          splicer->back_steps = 0;
          splicer->LeadheadSplicerSetState(5);
          break;
        }
      default:
        right_trace = GetApp()->game->level->collision->TraceSight(splicer->position, &right_point, splicer, 5);
        switch ((unsigned int)right_trace->kind) {
        case 2:
          right_hit = right_trace->entity;
          right_player = splicer->player_2;
          if (right_hit != right_player) {
            splicer->back_steps = 0;
            splicer->LeadheadSplicerSetState(5);
            break;
          }
        case 0:
        case 3:
        switch_to_right:;
          splicer->can_see_target = 1;
          goto check_timer;
        default:
          splicer->back_steps = 0;
          splicer->LeadheadSplicerSetState(5);
          break;
        }
        break;
      case 0:
      case 3:
        goto keep_left;
      }
    } else {
      first_right_trace =
          helpers->GetAppInstance()->game->level->collision->TraceSight(splicer->position, &right_point, splicer, 5);
      switch ((unsigned int)first_right_trace->kind) {
      case 2:
        first_right_hit = first_right_trace->entity;
        first_right_player = splicer->player_2;
        if (first_right_hit != first_right_player) {
        try_left:;
          then_left_trace = GetApp()->game->level->collision->TraceSight(splicer->position, &left_point, splicer, 5);
          switch ((unsigned int)then_left_trace->kind) {
          case 2:
            then_left_hit = then_left_trace->entity;
            then_left_player = splicer->player_2;
            if (then_left_hit != then_left_player) {
              splicer->back_steps = 0;
              splicer->LeadheadSplicerSetState(5);
              break;
            }
          case 0:
          case 3:
            goto keep_left;
          default:
            splicer->back_steps = 0;
            splicer->LeadheadSplicerSetState(5);
            break;
          }
          break;
        }
      case 0:
      case 3:
        goto switch_to_right;
      default:
        goto try_left;
      }
    }
  } else {
  strafe:;
    if (AT(int, splicer->model, 1264) != 7) {
      splicer->model->PlayAnimationSlot(7, 1);
    }
    if (*(unsigned short *)&splicer->can_see_target == 0) {
      splicer->model->MoveRight(0x28000);
    } else {
      splicer->model->MoveLeft(0x28000);
    }
  }
  return 1;
}

int LeadheadSplicer_UpdateWait(LeadheadSplicer *splicer) {
  unsigned char ticks;

  ticks = splicer->attack_step;
  *(unsigned char *)&splicer->attack_step = (signed char)(ticks + 1);
  if ((unsigned int)((ticks + 1) & 255) > 50 && splicer->waypoint_count > 3) {
    splicer->waypoints_passed_2 = 0;
    splicer->LeadheadSplicerSetState(0);
  }
  return 1;
}

void LeadheadSplicer::WalkBackward(int distance) {
  if (model->GetAnimationSlot() != 6) {
    model->PlayAnimationSlot(6, 1);
  }
  model->MoveBackward(distance);
}

void LeadheadSplicer::WalkForward(int distance) {
  if (model->GetAnimationSlot() != 6) {
    model->PlayAnimationSlot(6, 1);
  }
  model->MoveForward(distance);
}

LeadheadSplicer::~LeadheadSplicer() {
  unsigned int index;
  Slot21 *slot;
  DoomedState *state;
  DoomedState *doomed_state;

  if (corpse_model != NULL) {
    delete corpse_model;
    corpse_model = NULL;
  }
  list.path_length = 0;
  if (kind != NULL) {
    VCALL(kind, OBJECT_DESTROY)(kind, 1);
    kind = NULL;
  }
  index = 0;
  do {
    slot = (Slot21 *)((int)this + index * 4);
    state = slot->doomed_state;
    if (state != NULL) {
      doomed_state = state;
      VCALL(doomed_state, OBJECT_DESTROY)(doomed_state, 1);
      slot->doomed_state = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 14);
}

ThuggishSplicer::ThuggishSplicer(char *name, int is_scripted) : ThuggishSplicerBase(name) {
  Entity *player;

  Array_Construct((int)this + 804, (int)this + 900, 12, (int)Vec3_Create);
  is_defeated = is_scripted;
  player = GetApp()->game->FindEntityByName("player");
  player_2_2 = player;
  target = player;
  SetType(14);
  ((ThuggishSplicer *)(BigDaddy *)this)->CreateStateMachine();
  shot_cooldown = 0;
  player_2 = 0;
  radius = 0x90000;
  health = 100;
  aim_target = 20;
  can_see_target = 0;
  is_in_hazard = 0;
  water_id = 65535;
  patience = 0;
  has_pending_sound = 1;
  is_awake = 0;
  model_4 = 0;
}

// Sets up the thuggish splicer's moods and what each one does.
int ThuggishSplicer::CreateStateMachine() {
  Slots **slots;
  AnimatedModel *machine;
  DoomedState *state;
  unsigned int index;
  StateOne *state_one;
  Vent *state_two;
  StateTwoHandlers *state_two_handlers;
  StateThree *state_three;
  Vec3 *state_three_handlers;
  StateFour *state_four;
  Vec3 *state_four_handlers;
  StateOne *state_five;
  Vec3 *state_five_handlers;
  StateSixteen *state_sixteen;
  StateNine2 *state_nine;
  Vec3 *state_nine_handlers;
  StateEight *state_eight;
  Vent *state_six;
  Vec3 *state_six_handlers;
  StateOne *state_seven;
  StateSevenHandlers *state_seven_handlers;
  Slots2 *state_zero;
  Vec3 *state_zero_handlers;
  SisterName *state_fifteen;
  Vec3 *state_fifteen_handlers;
  StateTen *state_ten;
  StateEleven *state_eleven;
  StateTwelve *state_twelve;
  Vent *state_thirteen;
  LittleSister2 *state_fourteen;
  StateFourLink *state_four_link;

  slots = &this->slots;
  machine = (AnimatedModel *)operator new(20);
  if (machine != NULL) {
    AT(Block31 *, machine, 0) = (Block31 *)table_10;
    machine->owner = (BigDaddy *)this;
    machine->current_state = NULL;
    machine->states = (int)slots;
    machine->previous_state = NULL;
  }
  state_machine_2 = machine;
  index = 0;
  do {
    state = (DoomedState *)operator new(188);
    if (state != NULL) {
      state->unknown_0 = (int)table_2;
      state->state_id = (signed char)index;
      state->owner = (Steinman *)this;
      state->transition_count = 0;
    }
    *(int *)((int)this + index * 4 + 632) = (int)state;
    index = (index + 1) & 255;
  } while (index < 17);
  state_one = (StateOne *)this->state_one;
  state_one->enter = (int)Enemy_StartWaiting;
  state_one->update = (int)ThuggishSplicer_LeaveState;
  state_one->exit = (int)ThuggishSplicer_LeaveState;
  state_two = (Vent *)this->state_two;
  state_two->enter = (int)ThuggishSplicer_EnterPatrol;
  state_two_handlers = (StateTwoHandlers *)&state_two->update;
  state_two_handlers->update = (int)ThuggishSplicer_UpdatePatrol;
  state_two_handlers->exit = (int)ThuggishSplicer_LeaveState;
  state_three = (StateThree *)this->state_three;
  state_three->enter = (int)BigDaddy_UpdateChase;
  state_three_handlers = (Vec3 *)&state_three->update;
  state_three_handlers->x = (int)ThuggishSplicer_UpdateChase;
  state_three_handlers->y = (int)ThuggishSplicer_LeaveState;
  state_four = (StateFour *)this->state_four;
  state_four->enter = (int)BigDaddy_PlayAttackAnimation;
  state_four_handlers = (Vec3 *)&state_four->update;
  state_four_handlers->x = (int)ThuggishSplicer_UpdateAttack;
  state_four_handlers->y = (int)ThuggishSplicer_LeaveState;
  state_five = (StateOne *)this->state_five;
  state_five->enter = (int)Splicer_PlayDeathCry;
  state_five_handlers = (Vec3 *)&state_five->update;
  state_five_handlers->x = (int)ThuggishSplicer_UpdateDead;
  state_five_handlers->y = (int)ThuggishSplicer_LeaveState;
  state_sixteen = (StateSixteen *)AT(int, this, 696);
  state_sixteen->unknown_8 = (int)ThuggishSplicer_LeaveState;
  state_sixteen->unknown_c = (int)ThuggishSplicer_UpdateSearch;
  state_sixteen->unknown_10 = (int)ThuggishSplicer_LeaveState;
  state_nine = (StateNine2 *)this->state_nine;
  state_nine->unknown_8 = (int)ThuggishSplicer_EnterDeath;
  state_nine_handlers = (Vec3 *)((int)state_nine + 12);
  state_nine_handlers->x = (int)ThuggishSplicer_UpdateLookout;
  state_nine_handlers->y = (int)ThuggishSplicer_LeaveState;
  state_eight = (StateEight *)this->state_eight;
  state_eight->enter = (int)Splicer_EnterElectrified;
  state_eight->update = (int)ThuggishSplicer_UpdateBurning;
  state_eight->exit = (int)Splicer_StopElectrified;
  state_six = (Vent *)this->state_six;
  state_six->enter = (int)ThuggishSplicer_EnterDeadState;
  state_six_handlers = (Vec3 *)&state_six->update;
  state_six_handlers->x = (int)LittleSister_EnterCutsceneState;
  state_six_handlers->y = (int)ThuggishSplicer_LeaveState;
  state_seven = (StateOne *)this->state_seven;
  state_seven->enter = (int)ThuggishSplicer_EnterNothing;
  state_seven_handlers = (StateSevenHandlers *)&state_seven->update;
  state_seven_handlers->update = (int)Enemy_UpdateFacingPose;
  state_seven_handlers->exit = (int)ThuggishSplicer_LeaveState;
  state_zero = (Slots2 *)this->slots;
  state_zero->unknown_8 = (int)Splicer_PlayStateAnimation;
  state_zero_handlers = (Vec3 *)((int)state_zero + 12);
  state_zero_handlers->x = (int)ThuggishSplicer_UpdateScriptedAction;
  state_zero_handlers->y = (int)ThuggishSplicer_LeaveState;
  state_fifteen = (SisterName *)AT(int, this, 692);
  state_fifteen->unknown_8 = (int)Splicer_PlayScriptedAnimation;
  state_fifteen_handlers = (Vec3 *)((int)state_fifteen + 12);
  state_fifteen_handlers->x = (int)ThuggishSplicer_UpdateCutsceneAction;
  state_fifteen_handlers->y = (int)ThuggishSplicer_LeaveState;
  state_ten = (StateTen *)this->state_ten;
  state_ten->enter = (int)ThuggishSplicer_LeaveState;
  state_ten->state_ten_handlers = (int)ThuggishSplicer_UpdateBackStep;
  state_ten->unknown_10 = (int)ThuggishSplicer_LeaveState;
  state_eleven = (StateEleven *)this->state_eleven;
  state_eleven->unknown_8 = (int)ThuggishSplicer_LeaveState;
  state_eleven->unknown_c = (int)ThuggishSplicer_UpdateStrafe;
  state_eleven->unknown_10 = (int)ThuggishSplicer_LeaveState;
  state_twelve = (StateTwelve *)this->state_twelve;
  state_twelve->enter = (int)ThuggishSplicer_LeaveState;
  state_twelve->update = (int)ThuggishSplicer_StayInState;
  state_twelve->exit = (int)ThuggishSplicer_LeaveState;
  state_thirteen = (Vent *)vent;
  state_thirteen->enter = (int)ThuggishSplicer_LeaveState;
  state_thirteen->update = (int)ThuggishSplicer_UpdateSidestep;
  state_thirteen->exit = (int)ThuggishSplicer_LeaveState;
  state_fourteen = (LittleSister2 *)little_sister;
  state_fourteen->unknown_8 = (int)ThuggishSplicer_LeaveState;
  state_fourteen->unknown_c = (int)ThuggishSplicer_StayInState2;
  state_fourteen->unknown_10 = (int)ThuggishSplicer_LeaveState;
  SplicerState_AddTransition((StateOne *)this->state_one, (int)ThuggishSplicer_AlwaysTrue, (Vent *)this->state_two);
  SplicerState_AddTransition((StateOne *)this->state_seven, (int)ThuggishSplicer_TryStandUp, (Vent *)this->state_six);
  SplicerState_AddTransition((StateOne *)this->state_five, (int)Entity_FinishAnimation, (Vent *)vent);
  state_four_link = (StateFourLink *)&this->state_four;
  SplicerState_AddTransition(state_four_link->state_one, (int)Entity_FinishAnimation, state_four_link->vent);
  return 1;
}

void ThuggishSplicer::CheckStillTargeted() {
  Vec3 to_enemy;
  Vec3 facing;
  Vec3 player_position;
  Vec3 *player_facing;
  int facing_z;
  int is_dead;
  ThuggishSplicer *object;

  if ((int)AT(BigDaddy *, player_2_2, 1032) == (int)this) {
    object = this;
    GET_POSITION(object, &facing);
    GET_POSITION(player_2_2, &player_position);
    to_enemy.Subtract(&facing, &player_position);
    to_enemy.x >>= 8;
    to_enemy.z >>= 8;
    player_facing = player_2_2->facing;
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
    AT(BigDaddy *, player_2_2, 1032) = NULL;
    return;
  }
}

int ThuggishSplicer_EnterDeadState(ThuggishSplicer *splicer) {
  Entity *target;

  splicer->health = 0;
  splicer->is_dead = 1;
  if (STRCMP(((char *)((int)splicer + 928)), "none") != 0 && STRCMP(((char *)((int)splicer + 928)), "undefined") != 0) {
    target = GetApp()->game->FindEntityByName(((char *)((int)splicer + 928)));
    if (target != NULL) {
      SendEntityEvent((int)GetApp()->game->dispatcher, splicer, target, 0, 38, NULL);
    }
  }
  return 0;
}

int ThuggishSplicer_EnterDeath(ThuggishSplicer *splicer) {
  App *app;
  App *app2;
  AnimatedModel *model;
  char *texture_name;
  ThuggishSplicer *object;

  if (splicer->behaviour == 8) {
    app = GetApp();
    app->game->sound->StopAll(0);
  }
  if (splicer->model->GetAnimationSlot() != 15) {
    splicer->model->PlayAnimationSlot(15, 0);
  }
  object = splicer;
  if (STRCMP(object->GetName(), "Splicer_BabyJane_5") == 0 && GetApp()->game->level_number == 3) {
    app2 = GetApp();
    app2->game->sound->Play(26);
  }
  switch (splicer->kind_2) {
  default:;
  case 0:
  case 1:
  case 5:
  case 6:
    model = splicer->model;
    texture_name = "deadbody_babyjane_burn.png";
    break;
  case 2:
    model = splicer->model;
    texture_name = "deadbody_bread_burn.png";
    break;
  case 3:
    model = splicer->model;
    texture_name = "deadbody_ladysmith_burn.png";
    break;
  case 4:
    model = splicer->model;
    texture_name = "deadbody_dr.grossman_burn.png";
    break;
  }
  model->SetTexture(texture_name);
  return 0;
}

int ThuggishSplicer_EnterPatrol(ThuggishSplicer *splicer) {
  AnimatedModel *model;
  AnimatedModel *target_model;
  int animation;

  model = splicer->model;
  if (splicer->is_angry == 3) {
    if (model->GetAnimationSlot() != 26) {
      target_model = splicer->model;
      animation = 26;
      target_model->PlayAnimationSlot(animation, 1);
    }
  } else if (splicer->behaviour == 4) {
    if (model->GetAnimationSlot() != 19) {
      target_model = splicer->model;
      animation = 19;
      target_model->PlayAnimationSlot(animation, 1);
    }
  } else if (splicer->behaviour == 1) {
    if (model->GetAnimationSlot() == 23) {
      return 0;
    }
  play_walk:;
    target_model = splicer->model;
    animation = 23;
    target_model->PlayAnimationSlot(animation, 1);
  } else if (splicer->behaviour == 2) {
    if (model->GetAnimationSlot() != 23) {
      goto play_walk;
    }
  } else if (splicer->behaviour == 3) {
    if (model->GetAnimationSlot() != 23) {
      goto play_walk;
    }
  } else {
    if (model->GetAnimationSlot() == 21) {
      return 0;
    }
    target_model = splicer->model;
    animation = 21;
    target_model->PlayAnimationSlot(animation, 1);
  }
  return 0;
}

int ThuggishSplicer::HandleMessage(EntityMessage *event, int) {
  Vec3 point;
  Scratch10 scratch;
  unsigned char event_type;
  int new_y;
  Entity *sender;
  unsigned char sender_type;
  AnimatedModel *machine;
  AnimatedModel *reaction_machine;
  unsigned char attacker_type;
  int is_hazard;
  int is_special;
  int health;
  int damage;
  Entity *player;
  int health_left;
  int next_state;
  AnimatedModel *fire_machine;
  Entity *linked_entity;
  int dispatcher;
  AnimatedModel *shock_machine;

  if (is_corpse != 0) {
    return 0;
  }
  event_type = ((Event *)event)->type;
  if (event_type != 18) {
    if (event_type <= 18) {
      if (event_type == 5) {
        return 0;
      }
      if (event_type <= 5) {
        switch (event_type) {
        case 3:
          if (behaviour == 6 || is_defeated != 0) {
            return 0;
          }
          if (is_active_2 != 0) {
            new_y = floor_height;
            model->position_y = (char *)new_y;
          }
          break;
        case 1:
          if (behaviour == 6 || is_defeated != 0 || is_active_2 == 0) {
            return 0;
          }
          new_y = ((Event *)event)->data->unknown_c + 0x10000;
          model->position_y = (char *)new_y;
          break;
        case 2:
          sender = ((Event *)event)->sender;
          sender_type = *(signed char *)&sender->type;
          if (sender_type != 14) {
            if (sender_type <= 14) {
              switch (sender_type) {
              case 2:
                if (SlideAgainstEntity(sender) != 0) {
                  break;
                }
              step_back:;
                Entity_GetPreviousPosition(&point, this);
                ((Vec3 *)&model->position)->Copy2(&point);
                break;
              case 0:
                GET_POSITION(player_2_2, &point);
                ((Vec3 *)&scratch)->Subtract(&point, (Vec3 *)&model->position);
                waypoints_passed.Copy2((Vec3 *)&scratch);
                model->FaceDirection(&waypoints_passed);
                goto step_back;
              }
            } else {
              switch (sender_type) {
              case 16:
                if (CheckTargetAhead(sender, sender->radius + radius) != 0) {
                  break;
                }
                goto step_back;
              case 15:
                if (SlideAgainstEntity(sender) != 0) {
                  break;
                }
                goto step_back;
              }
            }
          } else if (sender->is_dead == NULL) {
            if (id == sender->id) {
              machine = state_machine_2;
              if (*(unsigned char *)&machine->current_state->state_id == 4) {
                if (distance_to_target >= 0x320000) {
                  machine->SplicerStateMachineChangeState(3, 1);
                }
                list_2.path_length = 0;
                goto step_back;
              }
              if (*(unsigned char *)&machine->current_state->state_id == 16) {
                list_2.path_length = 0;
              }
              if (*(unsigned char *)&machine->current_state->state_id != 3) {
                Entity_GetPreviousPosition(&point, this);
                ((Vec3 *)&model->position)->Copy2(&point);
                state_machine_2->SplicerStateMachineForceState(16);
              }
            } else {
              Entity_GetPreviousPosition(&point, this);
              ((Vec3 *)&model->position)->Copy2(&point);
              reaction_machine = state_machine_2;
              next_state = 16;
            change_state:;
              reaction_machine->SplicerStateMachineChangeState(next_state, 0);
            }
          }
          break;
        }
      } else if (event_type == 9) {
        AT(unsigned char, this, 708) = 100;
      } else if (event_type == 17) {
        if ((int)target != (int)player_2_2) {
          target = ((Event *)event)->sender;
        }
        if (behaviour != 6) {
          attacker_type = *(signed char *)&((Event *)event)->sender->type;
          switch (attacker_type) {
          default:
            is_hazard = 0;
          check_attacker:;
            if (attacker_type == 16) {
              is_special = 1;
            } else {
              is_special = 0;
            }
            if ((is_hazard | is_special) != 0 || is_active_2 == 0) {
              break;
            }
            health = this->health;
            if (health <= 0) {
              break;
            }
            if (((Event *)event)->data != NULL) {
              damage = ((Event *)event)->data->damage;
              if (is_stunned != 0) {
                damage = (short)(GetApp()->game->level->values->thuggish_stunned_damage_multiplier * damage);
              }
              this->health -= damage;
            }
            if (((Event *)event)->sender->type == 0 ||
                *(unsigned char *)&state_machine_2->current_state->state_id != 8) {
              state_machine_2->SplicerStateMachineChangeState(3, 0);
            }
          mark_player_hit:;
            if (((Event *)event)->sender->type != 0) {
              break;
            }
            AT(int, player_2_2, 1032) = (int)this;
            break;
          case 15:
            is_hazard = 1;
            goto check_attacker;
          case 14:
            break;
          }
        }
      }
    } else if (event_type == 30) {
      is_active_2 = 1;
      is_active = 1;
    } else {
      switch (event_type) {
      case 54:
        player = player_2_2;
        if (target != player) {
          target = ((Event *)event)->sender;
        }
        if (is_active_2 == 0) {
          break;
        }
        this->health -= ((Event *)event)->data->damage;
        if (((Event *)event)->sender->type == 0) {
          AT(BigDaddy *, player, 1032) = (BigDaddy *)this;
        }
        if (this->health <= 0) {
          this->health = 0;
          ThuggishSplicerSetState(7);
        }
        reaction_machine = state_machine_2;
        if (*(unsigned char *)&reaction_machine->current_state->state_id != 9 &&
            *(unsigned char *)&reaction_machine->current_state->state_id != 7) {
          can_see_target = 1;
          health_left = this->health;
          if (health_left > 0) {
            next_state = 9;
            goto change_state;
          }
        }
        break;
      case 50:
        if (behaviour == 6) {
          break;
        }
        if (this->health > 0) {
          fire_machine = state_machine_2;
          if (*(unsigned char *)&fire_machine->current_state->state_id != 8) {
            aim_target = 0;
            fire_machine->SplicerStateMachineChangeState(8, 0);
            GetApp()->game->level->effects->Add(20, &point, 60, this);
          }
        }
        is_stunned = 1;
        break;
      }
    }
  } else {
    if ((int)target != (int)player_2_2) {
      target = ((Event *)event)->sender;
    }
    if (behaviour != 6) {
      if (is_in_hazard != 0) {
        is_stunned = 0;
        linked_entity = GetApp()->game->FindEntityById(water_id);
        dispatcher = (int)GetApp()->game->dispatcher;
        scratch.unknown_0 = NULL;
        SendEntityEvent(dispatcher, this, linked_entity, 0, 2, scratch.unknown_0);
      }
      if (this->health > 0) {
        shock_machine = state_machine_2;
        if (*(unsigned char *)&shock_machine->current_state->state_id != 8) {
          aim_target = 0;
          shock_machine->SplicerStateMachineChangeState(8, 0);
          is_stunned = 1;
        }
      }
      if (((Event *)event)->sender->type == 0) {
        goto mark_player_hit;
      }
    }
  }
  return 0;
}

int ThuggishSplicer::Render() {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;

  if (is_active_2 == 0) {
    return 0;
  }
  if (is_angry != 0) {
    if (is_corpse == 0) {
      app = GetApp();
      app->game->renderer->DrawModel(model_2_2, 1);
      if (is_angry == 4 && wait_timer != NULL) {
        app2 = GetApp();
        app2->game->renderer->DrawModel(wait_timer, 1);
      }
    } else {
      app3 = GetApp();
      app3->game->renderer->DrawModel(player_3, 1);
      goto done;
    }
  }
  if (is_corpse != 0) {
    app3 = GetApp();
    app3->game->renderer->DrawModel(player_3, 1);
  } else {
    app4 = GetApp();
    app4->game->renderer->DrawScaledModel(model, 1);
    if (move_choice != NULL) {
      app5 = GetApp();
      app5->game->renderer->DrawModel(move_choice, 1);
    }
  }
done:;
  return 0;
}

int ThuggishSplicer::Reset() {
  int is_dead;
  Vec3 *waypoints;

  if (is_defeated == 0) {
    is_dead = this->is_dead;
    if (is_dead == 0) {
      if (*(unsigned int *)&list.path_length >= 1) {
        waypoints = list.waypoints;
        SetPosition(waypoints);
      }
      current_waypoint = 0;
      state_machine_2->SplicerStateMachineForceState(2);
    }
  }
  return 0;
}

BigDaddy *Entity::ThuggishSplicerSetState(int state_id) {
  if (state_id < 17) {
    return AT(AnimatedModel *, this, 628)->SplicerStateMachineForceState(state_id);
  }
  return (BigDaddy *)this;
}

int ThuggishSplicer::SlideAgainstEntity(Entity *other) {
  Vec3 offset;
  int difference[3];
  int distance;
  int overlap;
  int velocity_x;
  int scale;

  offset.x = 0;
  offset.y = 0;
  offset.z = 0;
  if (other != NULL) {
    ((Vec3 *)difference)->Subtract(other->position, position);
    offset.Copy2((Vec3 *)difference);
    offset.y = 0;
    distance = offset.Length();
    if (other->radius + radius <= distance) {
      overlap = radius + other->radius + 0x50000 - distance;
      velocity_x = dodge_direction.x;
      if (overlap < 0) {
        overlap = 0;
      }
      scale = overlap >> 6;
      dodge_direction.x = (scale * (velocity_x >> 6) >> 10) * 64;
      dodge_direction.z = (scale * (dodge_direction.z >> 6) >> 10) * 64;
      return 1;
    }
    offset.Normalize();
    if ((unsigned int)(((int)ArcCos((int)facing->Dot(&offset)) >> 16) - 151) < 49) {
      return 1;
    }
  }
  return 0;
}

int ThuggishSplicer_TryStandUp(ThuggishSplicer *splicer) {
  int frame;

  if (splicer->model->GetAnimationSlot() == 9) {
    frame = splicer->model->GetCurrentFrame(1, 0);
    if (splicer->model->GetFrameCount(1, 0) == frame + 1) {
      splicer->is_dead = 0;
      return 1;
    }
  }
  return 0;
}

int ThuggishSplicer::Update(BaseEngine *engine) {
  Vec3 point;
  int has_corpse;
  Model *box;
  unsigned char sector_number;
  SectorSlot *sector_entry;
  unsigned int i;
  SectorSlot *item_sector;
  Match *item;
  Entity *entity;
  AnimatedModel *model;
  int door_frame;
  int animate_function;
  unsigned char alert_kind;
  SectorSlot *own_sector;
  Model *weapon;
  MethodOffsets *methods;
  int animate_offset;
  int animation;
  ThuggishSplicer *first_splicer;
  ThuggishSplicer *second_splicer;
  ThuggishSplicer *third_splicer;
  ThuggishSplicer *fourth_splicer;
  AnimatedModel *same_model;
  ThuggishSplicer *fifth_splicer;
  Model *weapon_model;

  if (is_defeated != 0) {
    if (AT(int, this, 924) != 0) {
      is_active = 1;
    } else {
      is_active = 0;
    }
    is_active_2 = 1;
  }
  if (is_active_2 != 0) {
    is_active = GetApp()->game->IsEntityInWater(this);
    if (is_defeated != 0) {
      if (AT(int, this, 924) != 0) {
        is_active = 1;
      } else {
        is_active = 0;
      }
      is_active_2 = 1;
    }
    if (is_active != 0) {
      is_awake = 1;
      UpdateNothing();
    }
    has_corpse = is_corpse;
    if (has_corpse != 0 && loot_count == 0) {
      is_solid = 0;
    } else if (is_active == 0 && is_dead != 0 && has_corpse == 0) {
      if (player_3 != NULL) {
        delete player_3;
        player_3 = NULL;
      }
      box = new Model(GetApp()->game->engine);
      player_3 = (Model *)(Entity *)box;
      Model_Load((ModelView *)box, "lock_box.m3d");
      ((Vec3 *)&player_3->position)->Copy2(position);
      player_3->Update(0, 1);
      is_corpse = 1;
    } else {
      UpdateModelVisibility();
      first_splicer = this;
      first_splicer->UpdateFloorHeight();
      if (is_triggered != 0) {
        sector_number = *(signed char *)&sector_index;
        if (sector_number != -1 && GetApp()->game->level->frame % 10 == 0) {
          for (i = 0; *(unsigned int *)&(
                           *(PendingSectorList *)&(
                                sector_entry = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index])
                                ->sector->entities_2)
                           .count > i;
               i = (i + 1) & 255) {
            item_sector = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index];
            item = (Match *)&(*(PendingSectorList *)&item_sector->sector->entities_2).items[i];
            entity = item->entity;
            if (entity->type == 28) {
              point.Copy2(position);
              point.y -= 0x10000;
              if (entity->is_triggered == 0 && ((TriggerZone *)((int)entity + 320))->ContainsPoint(&point) != 0) {
                SendEntityEvent((int)GetApp()->game->dispatcher, this, entity, 0, 54, (char *)position);
              }
            }
          }
        }
      }
      ApplyMovement();
      if (UpdateScript() == 0) {
        if (is_defeated != 0) {
          if (AT(int, this, 924) != 0) {
            if (*(unsigned short *)&distance_to_target_2 == 6 || *(unsigned short *)&distance_to_target_2 == 7) {
              this->model->SetKeyEventValue(2, 1, 0);
            }
            state_machine_2->SplicerStateMachineUpdate(engine);
            second_splicer = this;
            STRCMP(second_splicer->GetName(), "box_splicer_babyjane01");
            third_splicer = this;
            if (STRCMP(third_splicer->GetName(), "box_splicer_cutscene_5") == 0) {
              fourth_splicer = this;
              GET_POSITION(fourth_splicer, &point);
              point.x = -8912896;
              point.z = -4629520;
              point.y = 0x130000;
              model = this->model;
              same_model = model;
              same_model->SetRotation(0x870000, (int)model->pitch, (int)model->roll);
              ((Vec3 *)&this->model->position)->Copy2(&point);
              position = (Vec3 *)(int)&previous_position;
              point.y = 0x170863;
              ((Steinman *)this)->SetPreviousPosition(&point);
              this->model->Update(0, 1);
              is_dead = 1;
            }
            if (GetApp()->game->level_number == 0) {
              if (GetApp()->game->level->unknown_68 == 1) {
                door_frame = 1;
              } else {
                door_frame = 0;
              }
              this->model->SetKeyEventValue(2, door_frame, 0);
            }
          } else {
            goto draw_extras;
          }
        }
        animate_function = METHOD_ADDRESS(AT(Block31 *, this->model, 0)->unknown_14, AT(Block31 *, this->model, 0));
        if (is_dead == 0) {
          METHOD(animate_function)(this->model, 0, 1);
        } else {
          METHOD(animate_function)(this->model, 0, 1);
          if (GetApp()->game->level->state != 5 && Player_IsFacingTarget((PlayerView3 *)player_2_2, this) != 0) {
            AT(int, player_2_2, 712) = (int)this;
            GetApp()->game->level->ChangeState(5, 10);
          }
        }
        if (is_defeated == 0) {
          fifth_splicer = this;
          GET_POSITION(fifth_splicer, &point);
          if (is_solid != 0) {
            state_machine_2->SplicerStateMachineUpdate(engine);
          }
          if (is_dead != 0) {
            is_moving = 0;
          } else {
            ((Steinman *)this)->SetPreviousPosition(&point);
            is_moving = 1;
            if (is_active == 0) {
              if (*(unsigned char *)&state_machine_2->current_state->state_id == 2) {
                alert_kind = *(signed char *)&behaviour;
                if (alert_kind != 4) {
                  goto check_health;
                }
              } else {
                goto check_health;
              }
            }
            if (*(unsigned int *)&(*(Sectors *)&GetApp()->game->list_3).count > sector_index) {
              own_sector = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index];
              own_sector->sector->OpenDoorsFor(this);
            }
          }
        check_health:;
          if (health <= 0) {
            is_dying = 1;
            health = 0;
            if (*(unsigned char *)&state_machine_2->current_state->state_id != 7 &&
                *(unsigned char *)&state_machine_2->current_state->state_id != 6) {
              state_machine_2->SplicerStateMachineChangeState(7, 0);
            }
          }
          if (is_dead == 0) {
            CheckStillTargeted();
          }
          if (is_angry != 0) {
            weapon = model_2_2;
            if (weapon != NULL) {
              weapon_model = weapon;
              weapon_model->Update(0, 1);
              if (is_angry == 4) {
                wait_timer->Update(0, 1);
              }
            }
          }
        }
      draw_extras:;
        if (move_choice != NULL) {
          methods = (MethodOffsets *)*(int *)move_choice;
          animate_offset = methods->animate_offset;
          METHOD(METHOD_ADDRESS(animate_offset, methods))(move_choice, 0, 1);
        }
        animation = this->model->GetAnimationSlot();
        if (animation == 19) {
          move_speed = 0x4f2c0;
        } else if (!(animation == 20 || (animation == 21 || animation == 26))) {
          move_speed = 0;
        } else {
          move_speed = 0x20000;
        }
      }
    }
  }
  return 0;
}

// The thuggish splicer closes in and swings at its target.
int ThuggishSplicer_UpdateAttack(ThuggishSplicer *splicer) {
  short damage;
  Grenade *variant;
  AnimatedModel *machine;
  int state_id;
  App *app;
  int result;

  if (GetApp()->game->level_number != 0 || STRCMP(((char *)((int)splicer + 8)), "Splicer_Bread_1") != 0) {
  fight:;
    if (splicer->health > 0) {
      if (splicer->target->is_dead != NULL) {
        if (splicer->target != splicer->player_2_2) {
          splicer->target = splicer->player_2_2;
        } else {
          splicer->state_machine_2->SplicerStateMachineForceState(11);
        }
      }
      if (splicer->model->IsAnimationFinished(1, 0) != 0) {
        splicer->sidestep_count = 0;
        if (splicer->distance_to_target >= 0x3c0000) {
          splicer->state_machine_2->SplicerStateMachineForceState(3);
        } else {
          variant = (Grenade *)splicer->attack_count;
          if ((int)variant == 1 || (int)variant == 5) {
            machine = splicer->state_machine_2;
            state_id = 11;
          } else {
            machine = splicer->state_machine_2;
            if (!((int)variant == 7 || (int)variant == 9)) {
              state_id = 4;
            } else {
              state_id = 13;
            }
          }
          machine->SplicerStateMachineForceState(state_id);
          splicer->model->FaceDirection((Vec3 *)((int)splicer + 720));
        }
      } else {
        if (splicer->model->GetAnimationSlot() == 10 && splicer->distance_to_target > 0x140000 &&
            splicer->model->GetCurrentFrame(1, 0) <= 10) {
          splicer->model->MoveForward(0x60000);
        }
        if (splicer->model->GetCurrentFrame(1, 0) == 7) {
          app = GetApp();
          app->game->sound->Play(52);
          damage = GetApp()->game->level->values->thuggish_melee_damage;
          splicer->UpdateTargetDistance();
          if (splicer->distance_to_target <= 0x1e0000) {
            SendEntityEvent((int)GetApp()->game->dispatcher, splicer, splicer->target, 0, 17, (char *)&damage);
            ((PlayerCamera *)GetApp()->game->level->camera)->StartShake(2);
          }
          splicer->model->SetKeyEventValue(1, 8, 0);
        }
        splicer->model->FaceDirection((Vec3 *)((int)splicer + 720));
      }
    }
    result = 0;
    return result;
  }
  switch (*(signed char *)&splicer->player_2_2->sector_index) {
  case 4:
  case 6:
  case 7:
  case 9:
  case 11:
    goto fight;
  }
  if (splicer->model->GetAnimationSlot() != 18) {
    splicer->model->PlayAnimationSlot(18, 1);
  }
  return 1;
}

int ThuggishSplicer_UpdateBackStep(ThuggishSplicer *splicer) {
  if (splicer->health <= 0) {
    return 0;
  }
  splicer->UpdateTargetDistance();
  if (splicer->model->GetAnimationSlot() != 21) {
    splicer->model->PlayAnimationSlot(21, 1);
  }
  if (splicer->model->IsAnimationFinished(1, 0) != 0 || splicer->model->GetCurrentFrame(1, 0) >= 6) {
    splicer->state_machine_2->SplicerStateMachineForceState(3);
  }
  splicer->model->FaceDirection((Vec3 *)((int)splicer + 720));
  splicer->model->MoveBackward(0x18000);
  return 0;
}

int ThuggishSplicer_UpdateBurning(ThuggishSplicer *splicer) {
  int is_in_hazard;
  int health;

  if (splicer->sidestep_count <= 0) {
    is_in_hazard = splicer->is_in_hazard;
    if (is_in_hazard == 0) {
      splicer->sidestep_count = 0;
      splicer->state_machine_2->SplicerStateMachineChangeState(3, 0);
    }
  }
  splicer->sidestep_count--;
  if (splicer->is_in_hazard != 0) {
    health = splicer->health - GetApp()->game->level->values->hazard_damage;
    splicer->health = health;
    if (health == 0 || health < 0) {
      splicer->ThuggishSplicerSetState(7);
    }
  }
  return 0;
}

int ThuggishSplicer_UpdateChase(ThuggishSplicer *splicer) {
  Vec3 point;
  Vec3 target_position;
  Vec3 *current_position;
  int z_address;
  RayHit *trace;
  Entity *seen_entity;
  Entity *target;
  ThuggishSplicer *object;

  if (GetApp()->game->IsPauseBlocked() == 0) {
    if (splicer->model->GetAnimationSlot() != 18) {
      splicer->model->PlayAnimationSlot(18, 1);
    }
  } else {
    if (splicer->behaviour == 10) {
      if (splicer->model->GetAnimationSlot() != 26) {
        splicer->model->PlayAnimationSlot(26, 1);
      }
      current_position = splicer->position;
      point.x = current_position->x;
      point.y = current_position->y;
      point.z = current_position->z;
      point.x = splicer->model->GetBone(16)->world_x;
      point.y = splicer->position->y;
      point.z = splicer->model->GetBone(16)->world_z;
      if (splicer->model->GetCurrentFrame(1, 0) == 3) {
        GetApp()->game->level->effects->Add(9, &point, 2, NULL);
      }
    }
    if (splicer->StepAlongPath(0xa0000) != 0) {
      if (splicer->target == NULL) {
        splicer->target = splicer->player_2_2;
      }
      splicer->UpdateTargetDistance();
      if (splicer->distance_to_target <= 0x140000) {
        GET_POSITION(splicer->target, &point);
        splicer->position->Copy2(&point);
        splicer->position->x += splicer->facing->x * 5;
        z_address = (int)&splicer->position->z;
        *(int *)z_address += splicer->facing->z * 5;
      }
      if (splicer->list_2.path_length == 0) {
        splicer->state_machine_2->SplicerStateMachineForceState(16);
      }
    }
    splicer->UpdateTargetDistance();
    splicer->waypoints_passed.y = 0;
    ((Vec3 *)((int)splicer + 720))->Normalize();
    object = splicer;
    GET_POSITION(object, &point);
    point.y += 0x60000;
    GET_POSITION(splicer->target, &target_position);
    target_position.y += 0x60000;
    trace = GetApp()->game->level->collision->TraceSight(&point, &target_position, splicer, 5);
    switch (trace->kind) {
    case 2:
      seen_entity = trace->entity;
      target = splicer->target;
      if (seen_entity != target) {
        break;
      }
    case 0:
      if (splicer->distance_to_target < 0x320000) {
        splicer->state_machine_2->SplicerStateMachineForceState(4);
      }
      splicer->list_2.path_length = 0;
      splicer->list_2.Append(splicer->target->position);
      splicer->path_index = 0;
      break;
    }
    splicer->model->FaceDirection(&splicer->velocity);
  }
  return 0;
}

int ThuggishSplicer_UpdateCutsceneAction(ThuggishSplicer *splicer) {
  if (splicer->model->IsAnimationFinished(1, 0) != 0) {
    if (splicer->distance_to_target_2 == 1) {
      splicer->is_active = 1;
      splicer->is_solid = 1;
      splicer->ThuggishSplicerSetState(6);
    } else if (splicer->distance_to_target_2 != 2) {
      if (splicer->distance_to_target_2 == 3) {
        splicer->is_active = 1;
        splicer->shot_cooldown = 0;
        splicer->is_dead = 1;
        splicer->ThuggishSplicerSetState(6);
      } else if (splicer->distance_to_target_2 == 4) {
        splicer->is_active = 1;
        splicer->shot_cooldown = 0;
        splicer->ThuggishSplicerSetState(6);
      }
    } else {
      splicer->is_dead = 1;
      splicer->is_active = 0;
      splicer->ThuggishSplicerSetState(6);
      splicer->shot_cooldown = 1;
      splicer->is_solid = 0;
    }
  }
  if (*(unsigned short *)&splicer->distance_to_target_2 == 5 && ThuggishSplicer_TryStandUp(splicer) != 0) {
    splicer->is_active = 1;
    splicer->shot_cooldown = 0;
    splicer->is_dead = 1;
    splicer->ThuggishSplicerSetState(6);
  }
  if (GetApp()->game->level_number == 1 && STRCMP(((char *)((int)splicer + 8)), "box_splicer_cutscene_5") == 0) {
    if (splicer->model->GetAnimationSlot() != 9 && splicer->model->GetAnimationSlot() != 9) {
      splicer->model->PlayAnimationSlot(9, 0);
    }
    splicer->model->Update(0, 1);
    splicer->health = 0;
    splicer->state_machine_2->SplicerStateMachineForceState(6);
  }
  return 1;
}

int ThuggishSplicer::UpdateFloorHeight() { floor_height = (int)model->position_y - 0x30000; }

int ThuggishSplicer_UpdateLookout(ThuggishSplicer *splicer) {
  if (splicer->behaviour == 5) {
    if (splicer->model->GetAnimationSlot() != 19) {
      splicer->model->PlayAnimationSlot(19, 1);
    }
    splicer->move_speed = 0x40000;
    splicer->Patrol(0);
    splicer->model->FaceDirection(&splicer->velocity);
    if (splicer->health <= 0) {
      splicer->state_machine_2->SplicerStateMachineChangeState(7, 0);
      splicer->behaviour = 0;
    }
  }
  splicer->CanSeeTarget();
  if (splicer->can_see_target != 0) {
    splicer->state_machine_2->SplicerStateMachineChangeState(4, 0);
    splicer->behaviour = 0;
  }
  return 1;
}

int ThuggishSplicer::UpdateNothing() {
  if (is_active != 0) {
    model->GetAnimationSlot();
  }
  return 0;
}

int ThuggishSplicer_UpdatePatrol(ThuggishSplicer *splicer) {
  Vec3 hand_position;
  PointList *path;
  int was_at_end;
  Vec3 *current_position;
  App *app;
  App *app2;

  if (splicer->is_defeated != 0) {
    splicer->is_active = 0;
  }
  path = &splicer->list;
  if (splicer->behaviour == 10) {
    was_at_end = 0;
    if (splicer->waypoint_count - 1 == splicer->current_waypoint) {
      was_at_end = 1;
    }
    if (splicer->Patrol(0) == 0 && splicer->waypoint_count > 1) {
      if (splicer->model->GetAnimationSlot() != 26) {
        splicer->model->PlayAnimationSlot(26, 1);
      }
    } else if (was_at_end != 0) {
      splicer->waypoint_count = 1;
      splicer->current_waypoint = 0;
      splicer->list.path_length = 0;
      path->Append(splicer->position);
      splicer->PlayAnimation(18, 1);
    }
    if (splicer->model->GetAnimationSlot() == 26) {
      current_position = splicer->position;
      hand_position.x = current_position->x;
      hand_position.y = current_position->y;
      hand_position.z = current_position->z;
      hand_position.x = splicer->model->GetBone(16)->world_x;
      hand_position.y = splicer->position->y;
      hand_position.z = splicer->model->GetBone(16)->world_z;
      if (splicer->model->GetCurrentFrame(1, 0) == 3) {
        GetApp()->game->level->effects->Add(9, &hand_position, 2, NULL);
        app = GetApp();
        app->game->sound->Play(25);
      }
    }
  }
  if (splicer->waypoint_count <= 1) {
    if (splicer->behaviour == 8 && splicer->has_pending_sound != 0) {
      app2 = GetApp();
      app2->game->sound->Play(4);
      splicer->has_pending_sound = 0;
    }
    if (splicer->model->GetAnimationSlot() != 18) {
      splicer->model->PlayAnimationSlot(18, 1);
    }
    splicer->CanSeeTarget();
    if (splicer->can_see_target != 0) {
    start_chase:;
      splicer->state_machine_2->SplicerStateMachineForceState(3);
    }
  } else {
    if (splicer->Patrol(0) != 0 && splicer->waypoint_count - 1 == splicer->current_waypoint) {
      if (splicer->behaviour == 4) {
        splicer->list.path_length = 0;
        path->Append(splicer->position);
        splicer->behaviour = 2;
        splicer->PlayAnimation(23, 1);
      }
      if (splicer->behaviour == 7) {
        splicer->state_machine_2->SplicerStateMachineForceState(3);
      }
    }
    splicer->model->FaceDirection(&splicer->velocity);
    splicer->CanSeeTarget();
    if (splicer->can_see_target != 0) {
      goto start_chase;
    }
  }
  return 0;
}

// Handles a splicer's scripted entrance or ambush.
int ThuggishSplicer::UpdateScript() {
  Vec3 offset;
  Scratch8 scratch;
  int x;
  int y;
  int z;
  int one;
  int frame;
  AnimatedModel *model;
  RecordTable *effects;
  App *app;
  ThuggishSplicer *object;

  switch (behaviour) {
  case 6:
    if (is_dead == 0 && health > 0) {
      is_hidden = 0;
      offset.Subtract((Vec3 *)&((Items5 *)list.waypoints)[current_waypoint], position);
      offset.y = 0;
      if ((*(unsigned short *)&current_waypoint == 0 || *(unsigned short *)&current_waypoint == 1) &&
          this->model->GetAnimationSlot() != 19) {
        this->model->PlayAnimationSlot(19, 1);
      }
      if (current_waypoint < 2) {
        x = offset.x >> 6;
        y = offset.y >> 6;
        z = offset.z >> 6;
        if (((x * x >> 10) + (y * y >> 10) + (z * z >> 10)) * 64 < 0x640000) {
          current_waypoint++;
        } else {
          offset.Normalize();
          this->model->FaceDirection(&offset);
          this->model->MoveForward(0x10000);
          this->model->Update(0, 1);
        }
      } else {
        if (this->model->GetAnimationSlot() != 27) {
          this->model->PlayAnimationSlot(27, 1);
        }
        one = 1;
        position->Copy2((Vec3 *)&((Items5 *)list.waypoints)[1]);
        ((Vec3 *)&scratch)->Subtract((Vec3 *)&((Items5 *)list.waypoints)[1], (Vec3 *)&((Items5 *)list.waypoints)[2]);
        offset.Copy2((Vec3 *)&scratch);
        this->model->SetYaw2(NULL);
        this->model->Update(0, 1);
        frame = this->model->GetCurrentFrame(1, 0);
        if (frame > this->model->GetFrameCount(1, 0) - 1) {
          list.RemoveAt(0);
          list.RemoveAt(0);
          current_waypoint = 0;
          model = this->model;
          position = (Vec3 *)(int)&model->position;
          *(int *)position = model->GetBone(17)->world_x;
          position->y = this->model->GetBone(17)->world_y;
          position->z = this->model->GetBone(17)->world_z;
          object = this;
          object->UpdateFloorHeight();
          behaviour = 7;
          is_hidden = one;
        } else {
          position = (Vec3 *)(int)&previous_position;
          *(int *)position = this->model->GetBone(17)->world_x;
          position->y = this->model->GetBone(17)->world_y;
          position->z = this->model->GetBone(17)->world_z;
        }
      }
      return 1;
    }
    behaviour = 0;
    break;
  case 5:
    if (*(unsigned char *)&state_machine_2->current_state->state_id == 9) {
      break;
    }
    if (can_see_target == 0) {
      effects = GetApp()->game->level->effects;
      scratch.thuggish_splicer = this;
      effects->Add(19, position, 70, scratch.thuggish_splicer);
      state_machine_2->SplicerStateMachineChangeState(9, 0);
      if (has_pending_sound != 0) {
        app = GetApp();
        app->game->sound->Play(28);
        has_pending_sound = 0;
      }
    } else {
      state_machine_2->SplicerStateMachineChangeState(4, 0);
    }
    break;
  }
  return 0;
}

int ThuggishSplicer_UpdateScriptedAction(ThuggishSplicer *splicer) {
  if (splicer->model->IsAnimationFinished(1, 0) != 0) {
    if (splicer->distance_to_target_2 == 1) {
      splicer->is_active = 1;
      splicer->is_solid = 1;
      splicer->ThuggishSplicerSetState(6);
    } else if (splicer->distance_to_target_2 != 2) {
      if (splicer->distance_to_target_2 == 3) {
        splicer->is_active = 1;
        splicer->shot_cooldown = 0;
        splicer->is_dead = 1;
        splicer->ThuggishSplicerSetState(6);
      } else if (splicer->distance_to_target_2 == 4) {
        splicer->is_active = 1;
        splicer->shot_cooldown = 0;
        splicer->ThuggishSplicerSetState(6);
      }
    } else {
      splicer->is_dead = 1;
      splicer->is_active = 0;
      splicer->ThuggishSplicerSetState(6);
      splicer->shot_cooldown = 1;
      splicer->is_solid = 0;
    }
  }
  if (*(unsigned short *)&splicer->distance_to_target_2 == 5 && ThuggishSplicer_TryStandUp(splicer) != 0) {
    splicer->is_active = 1;
    splicer->shot_cooldown = 0;
    splicer->is_dead = 1;
    splicer->ThuggishSplicerSetState(6);
  }
  return 1;
}

int ThuggishSplicer_UpdateSearch(ThuggishSplicer *splicer) {
  int sight_range;
  Vec3 offset;
  Vec3 point;
  Vec3 from;
  Vec3 to;
  int zero;
  int is_too_high;
  int radius;
  RayHit *trace;
  Entity *seen_entity;
  Entity *target;
  int time;
  int choice;
  ThuggishSplicer *object;
  ThuggishSplicer *viewer;
  ThuggishSplicer *wanderer;

  if (GetApp()->game->level_number == 0 && STRCMP(((char *)((int)splicer + 8)), "Splicer_Bread_1") == 0) {
    switch (*(signed char *)&splicer->player_2_2->sector_index) {
    default:
      if (splicer->model->GetAnimationSlot() != 18) {
        splicer->model->PlayAnimationSlot(18, 1);
      }
      return 1;
    case 4:
    case 6:
    case 7:
    case 9:
    case 11:
      break;
    }
  }
  sight_range = 0x10000000;
  zero = 0;
  object = splicer;
  GET_POSITION(object, &point);
  GET_POSITION(splicer->target, &from);
  offset.Subtract(&point, &from);
  if (offset.y > 0xc0000) {
    is_too_high = 1;
  } else {
    is_too_high = 0;
  }
  if (AbsInt(is_too_high) != 0) {
    splicer->can_see_target = 0;
    splicer->distance_to_target = 0x10000000;
  }
  to.x = zero;
  if (splicer->CanNotice((Target7 *)splicer->target, &sight_range, 0, 0x1680000, to.x) == 0) {
    splicer->can_see_target = 0;
    splicer->distance_to_target = 0x10000000;
  wander:;
    if (splicer->list_2.path_length == 0) {
      time = AEE_GETUPTIMEMS();
      choice = time - ((int)(time + ((unsigned int)(time >> 31) >> 30)) >> 2) * 4;
      offset.x = 0;
      if (choice == 0) {
        offset.x = 0x140000;
      }
      offset.y = 0;
      offset.z = 0;
      if (choice != 0) {
        if (choice == 1) {
          offset.x = -1310720;
        } else if (choice == 2) {
          offset.z = -1310720;
        } else if (choice == 3) {
          offset.z = 0x140000;
        }
      }
      point.Add(splicer->position, &offset);
      wanderer = splicer;
      GET_POSITION(wanderer, &from);
      from.y += 0x60000;
      to.x = point.x;
      to.y = point.y;
      to.z = point.z;
      to.y += 0x60000;
      if (GetApp()->game->level->collision->TraceSight(&from, &to, splicer, 5)->kind == 0) {
        splicer->list_2.Append(&point);
      }
    }
  } else {
    viewer = splicer;
    GET_POSITION(viewer, &offset);
    GET_POSITION(splicer->target, &point);
    radius = splicer->radius;
    trace = GetApp()->game->level->collision->TraceSight(&offset, &point, splicer, 5);
    splicer->can_see_target = 0;
    splicer->radius = radius;
    switch (trace->kind) {
    case 2:
      seen_entity = trace->entity;
      target = splicer->target;
      if (seen_entity != target) {
        break;
      }
    case 0:
      splicer->can_see_target = 1;
      break;
    }
    splicer->UpdateTargetDistance();
    if (splicer->can_see_target != 0) {
      splicer->state_machine_2->SplicerStateMachineForceState(3);
    } else {
      goto wander;
    }
  }
  if (splicer->list_2.path_length == 0) {
    if (splicer->model->GetAnimationSlot() != 18) {
      splicer->model->PlayAnimationSlot(18, 1);
    }
  } else {
    if (splicer->model->GetAnimationSlot() != 21) {
      splicer->model->PlayAnimationSlot(21, 1);
    }
    splicer->FollowPath();
    splicer->model->FaceDirection(&splicer->velocity);
  }
  return 0;
}

int ThuggishSplicer_UpdateSidestep(ThuggishSplicer *splicer) {
  int count;

  if (splicer->health <= 0) {
    return 0;
  }
  splicer->UpdateTargetDistance();
  if (splicer->distance_to_target >= 0x3c0000) {
    splicer->state_machine_2->SplicerStateMachineForceState(3);
  } else {
    if (splicer->model->IsAnimationFinished(1, 0) != 0) {
      count = splicer->sidestep_count;
      splicer->sidestep_count = count + 1;
    }
    if (splicer->sidestep_count < 3) {
      switch (splicer->sidestep_count) {
      case 2:
        if (splicer->model->GetAnimationSlot() != 20) {
          splicer->model->PlayAnimationSlot(20, 1);
        }
        splicer->model->MoveRight(0x18000);
        goto check_finished;
      case 1:
        if (splicer->model->GetAnimationSlot() != 21) {
          splicer->model->PlayAnimationSlot(21, 1);
        }
        splicer->model->MoveBackward(0x18000);
        goto check_finished;
      }
    } else {
    check_finished:;
      if (splicer->sidestep_count > 3) {
        splicer->state_machine_2->SplicerStateMachineForceState(3);
      }
    }
    splicer->model->FaceDirection((Vec3 *)((int)splicer + 720));
  }
  return 0;
}

int ThuggishSplicer_UpdateStrafe(ThuggishSplicer *splicer) {
  int speed;

  if (splicer->health > 0) {
    splicer->UpdateTargetDistance();
    if (splicer->model->GetAnimationSlot() != 20) {
      splicer->model->PlayAnimationSlot(20, 1);
    }
    if (splicer->model->IsAnimationFinished(1, 0) != 0) {
      splicer->state_machine_2->SplicerStateMachineForceState(3);
    }
    splicer->model->FaceDirection((Vec3 *)((int)splicer + 720));
    if ((int)splicer->attack_count == 1) {
      speed = -65536;
    } else {
      speed = 0x10000;
    }
    splicer->model->MoveRight(speed);
  }
  return 0;
}

ThuggishSplicer::~ThuggishSplicer() {
  unsigned int index;
  Slot23 *slot;
  DoomedState *state;
  DoomedState *doomed_state;

  if (state_machine_2 != NULL) {
    delete state_machine_2;
    state_machine_2 = NULL;
  }
  if (player_3 != NULL) {
    delete player_3;
    player_3 = NULL;
  }
  index = 0;
  do {
    slot = (Slot23 *)((int)this + index * 4);
    state = slot->doomed_state;
    if (state != NULL) {
      doomed_state = state;
      VCALL(doomed_state, OBJECT_DESTROY)(doomed_state, 1);
      slot->doomed_state = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 17);
  list.path_length = 0;
  Array_Destruct((int)this + 888, (int)this + 792, -12, (int)PointSlot_Destroy);
}

void Entity::AttachMask(unsigned int mask) {
  Model *model;
  int name_offset;
  char *file_name;
  ListHolder *holder;

  if (mask <= 1) {
    return;
  }
  model = new Model(GetApp()->game->engine);
  if (mask == 2) {
    name_offset = 0x8a260;
  }
  AT(Model *, this, 796) = model;
  if (mask == 2) {
    file_name = (char *)((int)table_31 + name_offset);
    Model_Load((ModelView *)model, file_name);
  } else if (mask == 3) {
    file_name = "ladysmith_mask.m3d";
    Model_Load((ModelView *)model, file_name);
  } else if (mask == 4) {
    file_name = "fox_mask.m3d";
    Model_Load((ModelView *)model, file_name);
  } else if (mask == 5) {
    file_name = "bird_mask.m3d";
    Model_Load((ModelView *)model, file_name);
  }
  holder = (ListHolder *)(AnimatedModel **)((int)this + 552);
  ((AnimatedModel *)AT(int, holder, 0))
      ->AttachToBone(AT(AnimatedModel *, this, 552)->GetBone(0), AT(Attachment *, holder, 244), 4);
}

void Entity::AttachMask2(unsigned int mask_kind) {
  Model *model;
  int name_offset;
  char *file_name;
  BodySlot *body_slot;

  if (mask_kind <= 1) {
    return;
  }
  model = new Model(GetApp()->game->engine);
  if (mask_kind == 2) {
    name_offset = 0x8ab14;
  }
  AT(Model *, this, 728) = model;
  if (mask_kind == 2) {
    file_name = (char *)((int)mask_file_base + name_offset);
    Model_Load((ModelView *)model, file_name);
  } else if (mask_kind == 3) {
    file_name = "ladysmith_mask.m3d";
    Model_Load((ModelView *)model, file_name);
  } else if (mask_kind == 4) {
    file_name = "fox_mask.m3d";
    Model_Load((ModelView *)model, file_name);
  } else if (mask_kind == 5) {
    file_name = "bird_mask.m3d";
    Model_Load((ModelView *)model, file_name);
  }
  body_slot = (BodySlot *)(AnimatedModel **)((int)this + 552);
  body_slot->animated_model->AttachToBone(AT(AnimatedModel *, this, 552)->GetBone(0), body_slot->attachment, 4);
}

void Entity::AttachMask3(unsigned int mask_type) {
  Model *mask;
  int name_offset;
  char *file_name;
  Attachment2 *attachment;

  if (mask_type <= 1) {
    return;
  }
  mask = new Model(GetApp()->game->engine);
  if (mask_type == 2) {
    name_offset = 0x896c8;
  }
  AT(Model *, this, 760) = mask;
  if (mask_type == 2) {
    file_name = (char *)((int)table_32 + name_offset);
    Model_Load((ModelView *)mask, file_name);
  } else if (mask_type == 3) {
    file_name = "ladysmith_mask.m3d";
    Model_Load((ModelView *)mask, file_name);
  } else if (mask_type == 4) {
    file_name = "fox_mask.m3d";
    Model_Load((ModelView *)mask, file_name);
  } else if (mask_type == 5) {
    file_name = "bird_mask.m3d";
    Model_Load((ModelView *)mask, file_name);
  }
  attachment = (Attachment2 *)(AnimatedModel **)((int)this + 552);
  attachment->animated_model->AttachToBone(AT(AnimatedModel *, this, 552)->GetBone(0), attachment->attachment, 4);
}

int NitroSplicer::CheckSight() {
  can_see_target = 0;
  if (is_active == 0) {
    can_see_target_2 = 0;
  } else {
    UpdateTargetVisibility(is_active);
  }
  return can_see_target_2;
}

// Leaves a searchable body with the enemy's loot behind.
void Splicer_DropLoot(Enemy *splicer) {
  char prop_name[100];
  Vec3 position;
  Prop *prop;
  unsigned int slot;
  SourceSlot *source_slot;
  PropSlot *prop_slot;
  unsigned short second_amount;
  unsigned short third_amount;
  unsigned int i;
  SectorSlot *sector_entry;
  Sector *sector;
  unsigned int new_count;
  unsigned int new_capacity;
  int index;
  Enemy *self_for_name;
  Enemy *self_for_position;
  Enemy *self_in_sector;

  if (splicer->loot_count != 0) {
    STRCPY(prop_name, "Prop_");
    self_for_name = splicer;
    STRCAT(prop_name, VCALL(self_for_name, ENTITY_GET_NAME)(self_for_name));
    prop = new Prop(prop_name, 0);
    prop->SetType(25);
    prop->prop_kind = 99;
    prop->PropLoadModel();
    prop->is_solid = 1;
    prop->is_active_2 = 1;
    self_for_position = splicer;
    GET_POSITION(self_for_position, &position);
    prop->SetPosition(&position);
    prop->is_in_use = 1;
    slot = 0;
    do {
      source_slot = (SourceSlot *)((int)splicer + slot * 8);
      prop_slot = (PropSlot *)((int)prop + slot * 8);
      prop_slot->unknown_14c = source_slot->unknown_240;
      slot = (slot + 1) & 255;
      prop_slot->unknown_14e = source_slot->unknown_242;
      prop_slot->unknown_150 = source_slot->unknown_244;
      prop_slot->unknown_152 = source_slot->unknown_246;
      prop->unknown_178 = 0;
    } while (slot < 3);
    if (*(unsigned short *)&prop->first_attack_kind == 1) {
      second_amount = *(short *)&prop->unknown_156;
      if (second_amount == 1) {
        third_amount = *(short *)&prop->unknown_15e;
        if (third_amount == 1) {
          prop->unknown_164 = NULL;
          goto set_flags;
        }
      }
    }
    prop->unknown_164 = (Model *)1;
  set_flags:;
    prop->is_usable = 1;
    for (i = 0; *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_3).count > i; i = (i + 1) & 255) {
      sector_entry = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[i];
      sector = sector_entry->sector;
      self_in_sector = splicer;
      GET_POSITION(self_in_sector, &position);
      if (((TriggerZone *)((int)sector + 624))->ContainsPoint(&position) != 0) {
        new_count = (*(PendingSectorList *)&sector->entities_2).count + 1;
        if (*(unsigned int *)&(*(PendingSectorList *)&sector->entities_2).capacity < new_count) {
          new_capacity =
              (*(PendingSectorList *)&sector->entities_2).capacity + (*(PendingSectorList *)&sector->entities_2).growth;
          (*(PendingSectorList *)&sector->entities_2).capacity = new_capacity;
          if (new_capacity < new_count) {
            (*(PendingSectorList *)&sector->entities_2).capacity = new_count;
          }
          (*(PendingSectorList *)&sector->entities_2).items =
              (Entity **)REALLOC((*(PendingSectorList *)&sector->entities_2).items,
                                 (*(PendingSectorList *)&sector->entities_2).capacity * 4);
        }
        index = (*(PendingSectorList *)&sector->entities_2).count;
        (*(PendingSectorList *)&sector->entities_2).count = index + 1;
        (*(PendingSectorList *)&sector->entities_2).items[index] = prop;
      }
    }
  }
  splicer->is_solid = 0;
}

void Splicer_DropLoot2(Enemy *splicer) {
  char prop_name[100];
  Vec3 position;
  Prop *prop;
  unsigned int slot;
  SourceSlot *source_slot;
  PropSlot *prop_slot;
  unsigned short second_amount;
  unsigned short third_amount;
  unsigned int i;
  SectorSlot *sector_entry;
  Sector *sector;
  unsigned int new_count;
  unsigned int new_capacity;
  int index;
  Enemy *self_for_name;
  Enemy *self_for_position;
  Enemy *self_in_sector;

  if (splicer->loot_count != 0) {
    STRCPY(prop_name, "Prop_");
    self_for_name = splicer;
    STRCAT(prop_name, VCALL(self_for_name, ENTITY_GET_NAME)(self_for_name));
    prop = new Prop(prop_name, 0);
    prop->SetType(25);
    prop->prop_kind = 99;
    prop->PropLoadModel();
    prop->is_solid = 1;
    prop->is_active_2 = 1;
    self_for_position = splicer;
    GET_POSITION(self_for_position, &position);
    prop->SetPosition(&position);
    prop->is_in_use = 1;
    slot = 0;
    do {
      source_slot = (SourceSlot *)((int)splicer + slot * 8);
      prop_slot = (PropSlot *)((int)prop + slot * 8);
      prop_slot->unknown_14c = source_slot->unknown_240;
      slot = (slot + 1) & 255;
      prop_slot->unknown_14e = source_slot->unknown_242;
      prop_slot->unknown_150 = source_slot->unknown_244;
      prop_slot->unknown_152 = source_slot->unknown_246;
      prop->unknown_178 = 0;
    } while (slot < 3);
    if (*(unsigned short *)&prop->first_attack_kind == 1) {
      second_amount = *(short *)&prop->unknown_156;
      if (second_amount == 1) {
        third_amount = *(short *)&prop->unknown_15e;
        if (third_amount == 1) {
          prop->unknown_164 = NULL;
          goto set_flags;
        }
      }
    }
    prop->unknown_164 = (Model *)1;
  set_flags:;
    prop->is_usable = 1;
    for (i = 0; *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_3).count > i; i = (i + 1) & 255) {
      sector_entry = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[i];
      sector = sector_entry->sector;
      self_in_sector = splicer;
      GET_POSITION(self_in_sector, &position);
      if (((TriggerZone *)((int)sector + 624))->ContainsPoint(&position) != 0) {
        new_count = (*(PendingSectorList *)&sector->entities_2).count + 1;
        if (*(unsigned int *)&(*(PendingSectorList *)&sector->entities_2).capacity < new_count) {
          new_capacity =
              (*(PendingSectorList *)&sector->entities_2).capacity + (*(PendingSectorList *)&sector->entities_2).growth;
          (*(PendingSectorList *)&sector->entities_2).capacity = new_capacity;
          if (new_capacity < new_count) {
            (*(PendingSectorList *)&sector->entities_2).capacity = new_count;
          }
          (*(PendingSectorList *)&sector->entities_2).items =
              (Entity **)REALLOC((*(PendingSectorList *)&sector->entities_2).items,
                                 (*(PendingSectorList *)&sector->entities_2).capacity * 4);
        }
        index = (*(PendingSectorList *)&sector->entities_2).count;
        (*(PendingSectorList *)&sector->entities_2).count = index + 1;
        (*(PendingSectorList *)&sector->entities_2).items[index] = prop;
      }
    }
  }
  splicer->is_solid = 0;
}

void Splicer_DropLoot3(Enemy *splicer) {
  char prop_name[100];
  Vec3 position;
  Prop *prop;
  unsigned int slot;
  SourceSlot *source_slot;
  PropSlot *prop_slot;
  unsigned short second_amount;
  unsigned short third_amount;
  unsigned int i;
  SectorSlot *sector_entry;
  Sector *sector;
  unsigned int new_count;
  unsigned int new_capacity;
  int index;
  Enemy *self_for_name;
  Enemy *self_for_position;
  Enemy *self_in_sector;

  if (splicer->loot_count != 0) {
    STRCPY(prop_name, "Prop_");
    self_for_name = splicer;
    STRCAT(prop_name, VCALL(self_for_name, ENTITY_GET_NAME)(self_for_name));
    prop = new Prop(prop_name, 0);
    prop->SetType(25);
    prop->prop_kind = 99;
    prop->PropLoadModel();
    prop->is_solid = 1;
    prop->is_active_2 = 1;
    self_for_position = splicer;
    GET_POSITION(self_for_position, &position);
    prop->SetPosition(&position);
    prop->is_in_use = 1;
    slot = 0;
    do {
      source_slot = (SourceSlot *)((int)splicer + slot * 8);
      prop_slot = (PropSlot *)((int)prop + slot * 8);
      prop_slot->unknown_14c = source_slot->unknown_240;
      slot = (slot + 1) & 255;
      prop_slot->unknown_14e = source_slot->unknown_242;
      prop_slot->unknown_150 = source_slot->unknown_244;
      prop_slot->unknown_152 = source_slot->unknown_246;
      prop->unknown_178 = 0;
    } while (slot < 3);
    if (*(unsigned short *)&prop->first_attack_kind == 1) {
      second_amount = *(short *)&prop->unknown_156;
      if (second_amount == 1) {
        third_amount = *(short *)&prop->unknown_15e;
        if (third_amount == 1) {
          prop->unknown_164 = NULL;
          goto set_flags;
        }
      }
    }
    prop->unknown_164 = (Model *)1;
  set_flags:;
    prop->is_usable = 1;
    for (i = 0; *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_3).count > i; i = (i + 1) & 255) {
      sector_entry = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[i];
      sector = sector_entry->sector;
      self_in_sector = splicer;
      GET_POSITION(self_in_sector, &position);
      if (((TriggerZone *)((int)sector + 624))->ContainsPoint(&position) != 0) {
        new_count = (*(PendingSectorList *)&sector->entities_2).count + 1;
        if (*(unsigned int *)&(*(PendingSectorList *)&sector->entities_2).capacity < new_count) {
          new_capacity =
              (*(PendingSectorList *)&sector->entities_2).capacity + (*(PendingSectorList *)&sector->entities_2).growth;
          (*(PendingSectorList *)&sector->entities_2).capacity = new_capacity;
          if (new_capacity < new_count) {
            (*(PendingSectorList *)&sector->entities_2).capacity = new_count;
          }
          (*(PendingSectorList *)&sector->entities_2).items =
              (Entity **)REALLOC((*(PendingSectorList *)&sector->entities_2).items,
                                 (*(PendingSectorList *)&sector->entities_2).capacity * 4);
        }
        index = (*(PendingSectorList *)&sector->entities_2).count;
        (*(PendingSectorList *)&sector->entities_2).count = index + 1;
        (*(PendingSectorList *)&sector->entities_2).items[index] = prop;
      }
    }
  }
  splicer->is_solid = 0;
}

Enemy *Splicer_Electrocute(NitroSplicer *splicer) {
  Vec3 origin;
  App *app;
  int kind;
  BrewHelpers *helpers;
  int duration;
  RecordTable *effects;

  app = GetApp();
  app->game->sound->Play(11);
  splicer->dodge_cooldown = 0;
  splicer->burn_cooldown = 0;
  kind = splicer->variant_2;
  helpers = (BrewHelpers *)GET_HELPER();
  if (kind == 4) {
    duration = AT(unsigned char, helpers->GetAppInstance()->game->level->values, 184);
  } else {
    duration = AT(unsigned char, helpers->GetAppInstance()->game->level->values, 58);
  }
  splicer->time_left = duration;
  effects = GetApp()->game->level->effects;
  origin.x = 0;
  origin.y = 0;
  origin.z = 0;
  effects->Add(17, &origin, 1, splicer);
  return splicer->model->PlayAnimationSlot(4, 1);
}

int Splicer_EnterElectrified(ThuggishSplicer *splicer) {
  Vec3 origin;
  App *app;
  App *app2;
  RecordTable *effects;

  if (splicer->behaviour == 8) {
    app = GetApp();
    app->game->sound->StopAll(0);
  }
  if (splicer->model->GetAnimationSlot() != 14) {
    splicer->model->PlayAnimationSlot(14, 1);
  }
  app2 = GetApp();
  app2->game->sound->Play(11);
  effects = GetApp()->game->level->effects;
  origin.x = 0;
  origin.y = 0;
  origin.z = 0;
  splicer->kind = (signed char)effects->Add(17, &origin, 1, splicer);
  splicer->sidestep_count = GetApp()->game->level->values->unknown_10;
  return 0;
}

int Splicer_FaceWaypoint(NitroSplicer *splicer) {
  int offset[3];

  ((Vec3 *)offset)->Subtract(&splicer->list.waypoints[splicer->distance_to_target], (Vec3 *)&splicer->model->position);
  splicer->run_direction.Copy2((Vec3 *)offset);
  splicer->run_direction.Normalize();
  splicer->model->FaceDirection(&splicer->run_direction);
  if (AT(int, splicer->model, 1264) != 3) {
    splicer->model->PlayAnimationSlot(3, 1);
  }
  return 1;
}

void Entity::SplicerLoadAnimations() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char anim_splicer_babyjane_steinman_cutscene[60];
    char anim_johny_johny_cut_scene[60];
    char anim_babyjane_johny_cut_scene[60];
    char anim_babyjane_theatre_murder_cut_scene[60];
    char anim_tennenbaum_cut_scene_grossman[60];
    char anim_jhonny_smugglers_hideout_01[60];
    char anim_babyjane_smugglers_hideout_02[60];
    char anim_jhonny_smugglers_hideout_02[60];
    char anim_splicer_bread_smugglers_hideout_02[60];
    char anim_thuggish_splicer_fall[60];
    char anim_thuggish_splicer_hit[60];
    char anim_thuggish_splicer_hit_option_1[60];
    char anim_thuggish_splicer_hit_option_2[60];
    char anim_thuggish_splicer_hit_option_3[60];
    char anim_thuggish_splicer_hurt_electrobolt[60];
    char anim_thuggish_splicer_hurt_incinerate[60];
    char anim_thuggish_splicer_hurt_shoot[60];
    char anim_thuggish_splicer_hurt_wrench[60];
    char anim_thuggish_splicer_idle[60];
    char anim_thuggish_splicer_run[60];
    char anim_thuggish_splicer_strafe[60];
    char anim_thuggish_splicer_walk[60];
    char anim_thuggish_splicer_sitting_loop[60];
    char anim_thuggish_splicer_idle_option[60];
    char anim_thuggish_splicer_getting_up[60];
    char anim_thuggish_splicer_hit_option_1_reverse[60];
    char anim_thuggish_splicer_pipe_run[60];
    char anim_thuggish_splicer_jump_waterfall[60];
  } together;
  auto &anim_splicer_babyjane_steinman_cutscene = together.anim_splicer_babyjane_steinman_cutscene;
  auto &anim_johny_johny_cut_scene = together.anim_johny_johny_cut_scene;
  auto &anim_babyjane_johny_cut_scene = together.anim_babyjane_johny_cut_scene;
  auto &anim_babyjane_theatre_murder_cut_scene = together.anim_babyjane_theatre_murder_cut_scene;
  auto &anim_tennenbaum_cut_scene_grossman = together.anim_tennenbaum_cut_scene_grossman;
  auto &anim_jhonny_smugglers_hideout_01 = together.anim_jhonny_smugglers_hideout_01;
  auto &anim_babyjane_smugglers_hideout_02 = together.anim_babyjane_smugglers_hideout_02;
  auto &anim_jhonny_smugglers_hideout_02 = together.anim_jhonny_smugglers_hideout_02;
  auto &anim_splicer_bread_smugglers_hideout_02 = together.anim_splicer_bread_smugglers_hideout_02;
  auto &anim_thuggish_splicer_fall = together.anim_thuggish_splicer_fall;
  auto &anim_thuggish_splicer_hit = together.anim_thuggish_splicer_hit;
  auto &anim_thuggish_splicer_hit_option_1 = together.anim_thuggish_splicer_hit_option_1;
  auto &anim_thuggish_splicer_hit_option_2 = together.anim_thuggish_splicer_hit_option_2;
  auto &anim_thuggish_splicer_hit_option_3 = together.anim_thuggish_splicer_hit_option_3;
  auto &anim_thuggish_splicer_hurt_electrobolt = together.anim_thuggish_splicer_hurt_electrobolt;
  auto &anim_thuggish_splicer_hurt_incinerate = together.anim_thuggish_splicer_hurt_incinerate;
  auto &anim_thuggish_splicer_hurt_shoot = together.anim_thuggish_splicer_hurt_shoot;
  auto &anim_thuggish_splicer_hurt_wrench = together.anim_thuggish_splicer_hurt_wrench;
  auto &anim_thuggish_splicer_idle = together.anim_thuggish_splicer_idle;
  auto &anim_thuggish_splicer_run = together.anim_thuggish_splicer_run;
  auto &anim_thuggish_splicer_strafe = together.anim_thuggish_splicer_strafe;
  auto &anim_thuggish_splicer_walk = together.anim_thuggish_splicer_walk;
  auto &anim_thuggish_splicer_sitting_loop = together.anim_thuggish_splicer_sitting_loop;
  auto &anim_thuggish_splicer_idle_option = together.anim_thuggish_splicer_idle_option;
  auto &anim_thuggish_splicer_getting_up = together.anim_thuggish_splicer_getting_up;
  auto &anim_thuggish_splicer_hit_option_1_reverse = together.anim_thuggish_splicer_hit_option_1_reverse;
  auto &anim_thuggish_splicer_pipe_run = together.anim_thuggish_splicer_pipe_run;
  auto &anim_thuggish_splicer_jump_waterfall = together.anim_thuggish_splicer_jump_waterfall;
#else
  char anim_thuggish_splicer_jump_waterfall[60];
  char anim_thuggish_splicer_pipe_run[60];
  char anim_thuggish_splicer_hit_option_1_reverse[60];
  char anim_thuggish_splicer_getting_up[60];
  char anim_thuggish_splicer_idle_option[60];
  char anim_thuggish_splicer_sitting_loop[60];
  char anim_thuggish_splicer_walk[60];
  char anim_thuggish_splicer_strafe[60];
  char anim_thuggish_splicer_run[60];
  char anim_thuggish_splicer_idle[60];
  char anim_thuggish_splicer_hurt_wrench[60];
  char anim_thuggish_splicer_hurt_shoot[60];
  char anim_thuggish_splicer_hurt_incinerate[60];
  char anim_thuggish_splicer_hurt_electrobolt[60];
  char anim_thuggish_splicer_hit_option_3[60];
  char anim_thuggish_splicer_hit_option_2[60];
  char anim_thuggish_splicer_hit_option_1[60];
  char anim_thuggish_splicer_hit[60];
  char anim_thuggish_splicer_fall[60];
  char anim_splicer_bread_smugglers_hideout_02[60];
  char anim_jhonny_smugglers_hideout_02[60];
  char anim_babyjane_smugglers_hideout_02[60];
  char anim_jhonny_smugglers_hideout_01[60];
  char anim_tennenbaum_cut_scene_grossman[60];
  char anim_babyjane_theatre_murder_cut_scene[60];
  char anim_babyjane_johny_cut_scene[60];
  char anim_johny_johny_cut_scene[60];
  char anim_splicer_babyjane_steinman_cutscene[60];
#endif
  unsigned int slot;
  unsigned int index;
  char *file_name;

  AT(int, this, 924) = 1;
  slot = 0;
  do {
    STRCPY((int)anim_splicer_babyjane_steinman_cutscene + slot * 60, empty_path);
    slot = (slot + 1) & 255;
  } while (slot < 28);
  if (is_defeated != 0) {
    if (GetApp()->game->level_number == 3) {
      STRCPY(anim_splicer_babyjane_steinman_cutscene, "splicer_babyjane_steinman_cutscene.a3d");
      STRCPY(anim_tennenbaum_cut_scene_grossman, "tennenbaum_cut_scene_grossman.a3d");
    } else if (GetApp()->game->level_number == 0) {
      STRCPY(anim_johny_johny_cut_scene, "johny_johny_cut_scene.a3d");
      STRCPY(anim_babyjane_johny_cut_scene, "babyjane_johny_cut_scene.a3d");
    } else if (GetApp()->game->level_number == 1) {
      STRCPY(anim_thuggish_splicer_fall, "thuggish_splicer_fall.a3d");
      STRCPY(anim_babyjane_theatre_murder_cut_scene, "babyjane_theatre_murder_cut_scene.a3d");
    } else if (GetApp()->game->level_number == 6) {
      STRCPY(anim_jhonny_smugglers_hideout_01, "jhonny_smugglers_hideout_01.a3d");
      STRCPY(anim_babyjane_smugglers_hideout_02, "babyjane_smugglers_hideout_02.a3d");
      STRCPY(anim_jhonny_smugglers_hideout_02, "jhonny_smugglers_hideout_02.a3d");
      STRCPY(anim_splicer_bread_smugglers_hideout_02, "splicer_bread_smugglers_hideout_02.a3d");
    }
  } else {
    STRCPY(anim_thuggish_splicer_fall, "thuggish_splicer_fall_option.a3d");
    STRCPY(anim_thuggish_splicer_hit, "thuggish_splicer_hit.a3d");
    STRCPY(anim_thuggish_splicer_hit_option_1, "thuggish_splicer_hit_option_1.a3d");
    STRCPY(anim_thuggish_splicer_hit_option_2, "thuggish_splicer_hit_option_2.a3d");
    STRCPY(anim_thuggish_splicer_hit_option_3, "thuggish_splicer_hit_option_3.a3d");
    STRCPY(anim_thuggish_splicer_hurt_electrobolt, "thuggish_splicer_hurt_electrobolt.a3d");
    STRCPY(anim_thuggish_splicer_hurt_incinerate, "thuggish_splicer_hurt_incinerate.a3d");
    STRCPY(anim_thuggish_splicer_hurt_shoot, "thuggish_splicer_hurt_shoot.a3d");
    STRCPY(anim_thuggish_splicer_hurt_wrench, "thuggish_splicer_hurt_wrench.a3d");
    STRCPY(anim_thuggish_splicer_idle, "thuggish_splicer_idle.a3d");
    STRCPY(anim_thuggish_splicer_run, "thuggish_splicer_run.a3d");
    STRCPY(anim_thuggish_splicer_strafe, "thuggish_splicer_strafe.a3d");
    STRCPY(anim_thuggish_splicer_walk, "thuggish_splicer_walk.a3d");
    STRCPY(anim_thuggish_splicer_jump_waterfall, "thuggish_splicer_jump_waterfall.a3d");
    STRCPY(anim_thuggish_splicer_sitting_loop, "thuggish_splicer_sitting_loop.a3d");
    STRCPY(anim_thuggish_splicer_idle_option, "thuggish_splicer_idle_option.a3d");
    STRCPY(anim_thuggish_splicer_getting_up, "thuggish_splicer_getting_up.a3d");
    STRCPY(anim_thuggish_splicer_hit_option_1_reverse, "thuggish_splicer_hit_option_1_reverse.a3d");
    STRCPY(anim_thuggish_splicer_pipe_run, "thuggish_splicer_pipe_run.a3d");
  }
  index = 0;
  do {
    file_name = (char *)((int)anim_splicer_babyjane_steinman_cutscene + index * 60);
    if (file_name != NULL && STRCMP(file_name, empty_path) != 0) {
      AT(AnimatedModel *, this, 552)->SetAnimationName(file_name, index);
    }
    index = (index + 1) & 255;
  } while (index < 28);
  if (is_defeated != 0) {
    AT(int, this, 924) = 0;
  }
  ((BigDaddy *)this)->ThuggishSplicerSetState(1);
}

int Entity::SplicerLoadModels(int kind, int weapon) {
  Vec3 axis;
  unsigned int kind_index;
  AnimatedModel *body;
  char *body_file;
  AnimatedModel *posed_body;
  Model *weapon_model;
  char *weapon_file;

  AT(AnimatedModel *, this, 552) = new AnimatedModel(GetApp()->game->engine);
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  AT(AnimatedModel *, this, 552)->SetRight(&axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  AT(AnimatedModel *, this, 552)->SetForward(&axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  AT(AnimatedModel *, this, 552)->SetUp(&axis);
  kind_index = kind & 255;
  AT(unsigned char, this, 782) = (signed char)kind;
  switch (kind_index) {
  default:;
  case 0:
  case 1:
  case 6:
    body = AT(AnimatedModel *, this, 552);
    body_file = "babyjane_splicer_idle.m3d";
    break;
  case 2:
    body = AT(AnimatedModel *, this, 552);
    body_file = "splicer_bread.m3d";
    break;
  case 3:
    body = AT(AnimatedModel *, this, 552);
    body_file = "ladysmith_splicer_idle.m3d";
    break;
  case 4:
    body = AT(AnimatedModel *, this, 552);
    body_file = "grossman_splicer.m3d";
    break;
  case 5:
    body = AT(AnimatedModel *, this, 552);
    body_file = "johny_johny_cut_scene.m3d";
    break;
  case 7:
    body = AT(AnimatedModel *, this, 552);
    body_file = "babyjane_johny_cut_scene.m3d";
    break;
  }
  body->Load(body_file);
  AT(AnimatedModel *, this, 552)->SetScale(0, 0, 0);
  AT(AnimatedModel *, this, 552)->SetRotation(0, 0, 0);
  axis.y = 0;
  axis.x = 0x10000;
  axis.z = 0;
  AT(AnimatedModel *, this, 552)->SetRight(&axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  AT(AnimatedModel *, this, 552)->SetForward(&axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  AT(AnimatedModel *, this, 552)->SetUp(&axis);
  posed_body = AT(AnimatedModel *, this, 552);
  position = (Vec3 *)&posed_body->position;
  facing = &posed_body->forward;
  right = &posed_body->right;
  *(short *)(unsigned short *)((int)this + 780) = weapon;
  AT(Entity *, this, 800) = NULL;
  AT(int, this, 560) = 0;
  if (AT(unsigned short, this, 780) != 0) {
    weapon_model = new Model(GetApp()->game->engine);
    AT(Model *, this, 752) = weapon_model;
    switch (*(short *)(unsigned short *)((int)this + 780)) {
    default:
      weapon_file = "wrench.m3d";
      break;
    case 1:
      if (is_defeated != 0) {
        weapon_model = AT(Model *, this, 752);
        if (GetApp()->game->level_number != 1) {
          weapon_file = "wrench.m3d";
          goto load_weapon;
        }
      } else {
        weapon_file = "wrench.m3d";
        break;
      }
    case 7:
      weapon_file = "revolver.m3d";
      break;
    case 2:
      weapon_file = "torch.m3d";
      break;
    case 3:
    case 5:
      weapon_file = "pipe.m3d";
      break;
    case 4:
      Model_Load((ModelView *)weapon_model, "hooks.m3d");
      weapon_model = new Model(GetApp()->game->engine);
      AT(Model *, this, 756) = weapon_model;
      weapon_file = "hooks.m3d";
      break;
    case 0:
    case 6:
      weapon_file = "wrench.m3d";
      break;
    }
  load_weapon:;
    Model_Load((ModelView *)weapon_model, weapon_file);
    AT(AnimatedModel *, this, 552)
        ->AttachToBone(AT(AnimatedModel *, this, 552)->GetBone(0), (Attachment *)AT(Model *, this, 752), 16);
    if (AT(unsigned short, this, 780) == 4) {
      AT(AnimatedModel *, this, 552)
          ->AttachToBone(AT(AnimatedModel *, this, 552)->GetBone(0), (Attachment *)AT(Model *, this, 756), 10);
    }
  }
  sector = 65535;
  SplicerLoadAnimations();
  return 0;
}

void Entity::LoadShineModel() {
  Model *model;
  Model *shine;

  model = new Model(GetApp()->game->engine);
  AT(Model *, this, 800) = model;
  Model_Load((ModelView *)model, "nitro_splicer_shine.m3d");
  AT(Model *, this, 800)->SetScale(0, 0, 0);
  AT(Model *, this, 800)->SetRotation(0, 0, 0);
  shine = AT(Model *, this, 800);
  shine->scale_x = 0x10000;
  shine->scale_y = 0x10000;
  shine->scale_z = 0x10000;
}

int Splicer_PlayDeathCry(ThuggishSplicer *splicer) {
  BrewHelpers *helpers;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  Enemy *animation;

  helpers = (BrewHelpers *)GET_HELPER();
  switch (splicer->kind_2) {
  case 4:
    app = helpers->GetAppInstance();
    app->game->sound->Play(40);
    break;
  case 1:
    app4 = helpers->GetAppInstance();
    app4->game->sound->Play(37);
    break;
  case 2:
    app3 = helpers->GetAppInstance();
    app3->game->sound->Play(39);
    break;
  case 3:
    app2 = helpers->GetAppInstance();
    app2->game->sound->Play(38);
    break;
  }
  animation = (Enemy *)splicer->model->GetAnimationSlot();
  if (((int)animation != 17 || splicer->model->IsAnimationFinished(1, 0) != 0 || (int)animation != 17) &&
      splicer->model->GetAnimationSlot() != 17) {
    splicer->model->PlayAnimationSlot(17, 1);
  }
  splicer->model->FaceDirection(&splicer->velocity);
  return 0;
}

// Picks the splicer's idle scene animation from its setup and name.
int Splicer_PlayScriptedAnimation(ThuggishSplicer *splicer) {
  Vec3 velocity;
  AnimatedModel *model;
  int animation;
  ThuggishSplicer *self_bread;
  ThuggishSplicer *self_bread_first;
  ThuggishSplicer *self_bread_second;
  ThuggishSplicer *self_box;

  switch (splicer->distance_to_target_2) {
  default:
    break;
  case 1:
    velocity.x = 0;
    velocity.y = 0;
    velocity.z = 0;
    splicer->SetPosition(&velocity);
    splicer->model->PlayAnimationSlot(0, 0);
    splicer->model->Update(0, 1);
    splicer->model->SetKeyEventValue(1, splicer->model->GetFrameCount(1, 0) - 1, 0);
    break;
  case 2:
    self_box = splicer;
    if (STRCMP(self_box->GetName(), "box_splicer_bread01") != 0) {
      if (splicer->model->GetAnimationSlot() != 2) {
        model = splicer->model;
        animation = 2;
        model->PlayAnimationSlot(animation, 0);
      }
    } else if (splicer->model->GetAnimationSlot() != 1) {
      model = splicer->model;
      animation = 1;
      model->PlayAnimationSlot(animation, 0);
    }
    break;
  case 3:
    if (splicer->model->GetAnimationSlot() != 3) {
      splicer->model->PlayAnimationSlot(3, 0);
    }
    velocity.x = 0;
    velocity.y = 0;
    velocity.z = 0;
    splicer->SetPosition(&velocity);
    splicer->model->Update(0, 1);
    splicer->model->SetKeyEventValue(1, splicer->model->GetFrameCount(1, 0) - 1, 0);
    break;
  case 4:
    if (splicer->model->GetAnimationSlot() != 4) {
      model = splicer->model;
      animation = 4;
      model->PlayAnimationSlot(animation, 0);
    }
    break;
  case 5:
    if (splicer->model->GetAnimationSlot() != 9) {
      model = splicer->model;
      animation = 9;
      model->PlayAnimationSlot(animation, 0);
    }
    break;
  case 6:
    if (splicer->model->GetAnimationSlot() != 5) {
      model = splicer->model;
      animation = 5;
      model->PlayAnimationSlot(animation, 0);
    }
    break;
  case 7:
    self_bread = splicer;
    if (STRCMP(self_bread->GetName(), "box_splicer_babyjane01") == 0) {
      if (splicer->model->GetAnimationSlot() != 7) {
        model = splicer->model;
        animation = 7;
        model->PlayAnimationSlot(animation, 0);
      }
    } else {
      self_bread_first = splicer;
      if (STRCMP(self_bread_first->GetName(), "box_splicer_bread01") == 0) {
        if (splicer->model->GetAnimationSlot() != 6) {
          model = splicer->model;
          animation = 6;
          model->PlayAnimationSlot(animation, 0);
        }
      } else {
        self_bread_second = splicer;
        if (STRCMP(self_bread_second->GetName(), "box_splicer_bread02") != 0 ||
            splicer->model->GetAnimationSlot() == 8) {
          return 0;
        }
        model = splicer->model;
        animation = 8;
        model->PlayAnimationSlot(animation, 0);
      }
    }
  case 0:
    break;
  }
  return 0;
}

int Splicer_PlayStateAnimation(ThuggishSplicer *splicer) {
  AnimatedModel *model;
  int animation;
  ThuggishSplicer *self_a;
  ThuggishSplicer *self_b;
  ThuggishSplicer *self_c;
  ThuggishSplicer *self;

  switch (splicer->distance_to_target_2) {
  default:
    break;
  case 1:
    model = splicer->model;
    animation = 0;
    model->PlayAnimationSlot(animation, 0);
    break;
  case 2:
    self = splicer;
    if (STRCMP(self->GetName(), "box_splicer_bread01") != 0) {
      if (splicer->model->GetAnimationSlot() != 2) {
        model = splicer->model;
        animation = 2;
        model->PlayAnimationSlot(animation, 0);
      }
    } else if (splicer->model->GetAnimationSlot() != 1) {
      model = splicer->model;
      animation = 1;
      model->PlayAnimationSlot(animation, 0);
    }
    break;
  case 3:
    if (splicer->model->GetAnimationSlot() != 3) {
      model = splicer->model;
      animation = 3;
      model->PlayAnimationSlot(animation, 0);
    }
    break;
  case 4:
    if (splicer->model->GetAnimationSlot() != 4) {
      model = splicer->model;
      animation = 4;
      model->PlayAnimationSlot(animation, 0);
    }
    break;
  case 5:
    if (splicer->model->GetAnimationSlot() != 9) {
      model = splicer->model;
      animation = 9;
      model->PlayAnimationSlot(animation, 0);
    }
    break;
  case 6:
    if (splicer->model->GetAnimationSlot() != 5) {
      model = splicer->model;
      animation = 5;
      model->PlayAnimationSlot(animation, 0);
    }
    break;
  case 7:
    self_a = splicer;
    if (STRCMP(self_a->GetName(), "box_splicer_babyjane01") == 0) {
      if (splicer->model->GetAnimationSlot() != 7) {
        model = splicer->model;
        animation = 7;
        model->PlayAnimationSlot(animation, 0);
      }
    } else {
      self_b = splicer;
      if (STRCMP(self_b->GetName(), "box_splicer_bread01") == 0) {
        if (splicer->model->GetAnimationSlot() != 6) {
          model = splicer->model;
          animation = 6;
          model->PlayAnimationSlot(animation, 0);
        }
      } else {
        self_c = splicer;
        if (STRCMP(self_c->GetName(), "box_splicer_bread02") != 0 || splicer->model->GetAnimationSlot() == 8) {
          return 0;
        }
        model = splicer->model;
        animation = 8;
        model->PlayAnimationSlot(animation, 0);
      }
    }
  case 0:
    break;
  }
  return 0;
}

int Splicer_PlayThrowAnimation(LeadheadSplicer *splicer) {
  if (AT(int, splicer->model, 1264) != 5) {
    splicer->model->PlayAnimationSlot(5, 1);
  }
  return 1;
}

// Gives a few named splicers their special scripted behaviour.
void Entity::SetScriptedRole(char *unused, char *unused2, char *unused3) {
  signed char role;
  Entity *splicer_object;
  Entity *splicer_object2;
  Entity *splicer_object3;
  Entity *splicer_object4;
  Entity *splicer_object5;
  Entity *splicer_object6;

  if (GetApp()->game->level_number == 1) {
    splicer_object = this;
    if (STRCMP(splicer_object->GetName(), "Splicer_Bread_1") != 0) {
      splicer_object2 = this;
      if (STRCMP(splicer_object2->GetName(), "Splicer_Ladysmith_3") != 0) {
        splicer_object3 = this;
        if (STRCMP(splicer_object3->GetName(), "Splicer_Bread_2") != 0) {
          splicer_object4 = this;
          if (STRCMP(splicer_object4->GetName(), "Splicer_BabyJane_5") != 0) {
            splicer_object5 = this;
            if (STRCMP(splicer_object5->GetName(), "Splicer_Ladysmith_2") != 0) {
              AT(unsigned char, this, 924) = 0;
              goto done;
            }
          }
        }
      }
    }
    AT(int, this, 820) = 100;
    role = 1;
  set_role:;
    *(signed char *)(unsigned char *)((int)this + 924) = role;
  } else {
    if (GetApp()->game->level_number == 4) {
      splicer_object6 = this;
      if (STRCMP(splicer_object6->GetName(), "Splicer_Bread_1") == 0) {
        role = 2;
        goto set_role;
      }
    }
    AT(unsigned char, this, 924) = 0;
  }
done:;
}

int Splicer_ShowBurntBody(Splicer12 *splicer) {
  AnimatedModel *model;
  char *texture_name;

  if (splicer->unknown_2f8 == 0) {
    splicer->unknown_2f8 = 1;
    switch (splicer->unknown_2e7) {
    default:;
    case 0:
    case 1:
    case 5:
    case 6:
      model = splicer->animated_model;
      texture_name = "deadbody_babyjane_burn.png";
      break;
    case 2:
      model = splicer->animated_model;
      texture_name = "deadbody_bread_burn.png";
      break;
    case 3:
      model = splicer->animated_model;
      texture_name = "deadbody_ladysmith_burn.png";
      break;
    case 4:
      model = splicer->animated_model;
      texture_name = "deadbody_dr.grossman_burn.png";
      break;
    }
    model->SetTexture(texture_name);
  }
  return 1;
}

int Splicer_StartCharging(NitroSplicer *splicer) {
  splicer->model->MoveForward(0x30000);
  return 1;
}

int Splicer_StartRunning(NitroSplicer *splicer) {
  splicer->model->MoveForward(0x30000);
  return 1;
}

int Splicer_StopElectrified(ThuggishSplicer *splicer) {
  splicer->aim_target = (int)(PlayerView2 *)20;
  if (splicer->is_in_hazard != 0) {
    splicer->health = 0;
  }
  splicer->is_stunned = 0;
  (*GetApp()->game->level->effects->splicer_shocks)->time_left = 0;
  splicer->kind = 255;
  return 1;
}

void Splicer_Strafe(Enemy *splicer, char *distance) {
  if (splicer->model->GetAnimationSlot() != 7) {
    splicer->model->PlayAnimationSlot(7, 1);
  }
  splicer->model->MoveLeft((int)distance);
}
