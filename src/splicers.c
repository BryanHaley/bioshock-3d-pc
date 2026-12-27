// The Thuggish, Leadhead and Nitro Splicers.

#include "bioshock.h"

NitroSplicer *NitroSplicer_Create(NitroSplicer *splicer, char *name) {
  NitroState **slots;
  NitroStateMachine *machine;
  DoomedState *state;
  unsigned int index;
  StateTwo *state_two;
  StateThree *state_three;
  StateMachine *state_zero;
  StateZeroHandlers *state_zero_handlers;
  StateMachine *state_one;
  StateOneHandlers *state_one_handlers;
  StateMachine *state_four;
  StateFourHandlers *state_four_handlers;
  StateMachine *state_five;
  StateMachine *state_six;
  StateSeven *state_seven;
  StateMachine *state_eight;
  StateMachine *state_nine;
  StateMachine *state_ten;
  StateTenHandlers *state_ten_handlers;
  StateMachine *state_eleven;
  StateElevenHandlers *state_eleven_handlers;
  StateMachine *state_twelve;
  StateTwelveHandlers *state_twelve_handlers;
  Vent2 *state_fourteen;
  StateFourteenHandlers *state_fourteen_handlers;
  int state_fifteen;
  StateFifteenHandlers *state_fifteen_handlers;
  StateSeventeen *state_seventeen;
  StateSeventeenHandlers *state_seventeen_handlers;
  StateMachine *state_eighteen;
  StateMachine *state_nineteen;
  HasAnnounced *state_twenty;
  StateTwentyHandlers *state_twenty_handlers;
  StateMachine *state_thirteen;
  StateThirteenHandlers *state_thirteen_handlers;
  int state_twenty_one;
  StateMachine *state_sixteen;
  StateSixteenHandlers *state_sixteen_handlers;
  LevelView *health_values;

  if (splicer == NULL) {
    splicer = (NitroSplicer *)operator_new(948);
    if (splicer == NULL) {
      splicer = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    AnimatedEntity_Create((EntityView *)splicer, name);
    splicer->look_target = splicer;
    splicer->unknown_23c = 0;
    splicer->unknown_26c = 0;
    splicer->methods = (int)NitroSplicer_methods;
    splicer->radius = 0x70000;
    splicer->player_3 = (PlayerView24 *)Game_FindEntityByName(GetApp()->game, "player");
    Entity_SetType((EntityView5 *)splicer, 15);
    splicer->grenade = Grenade_Create(NULL);
    splicer->variant = Grenade_Create(NULL);
    splicer->has_drop = 0;
    slots = (NitroState **)&splicer->state_machine;
    machine = (NitroStateMachine *)operator_new(20);
    if (machine != NULL) {
      machine->unknown_0 = (int)table_16;
      machine->owner = splicer;
      machine->current_state = NULL;
      machine->states = slots;
      machine->previous_state = NULL;
    }
    splicer->kind = machine;
    index = 0;
    do {
      state = (DoomedState *)operator_new(188);
      if (state != NULL) {
        state->unknown_0 = (int)table_9;
        state->state_id = (signed char)index;
        state->owner = (Steinman *)splicer;
        state->transition_count = 0;
      }
      *(int *)((int)splicer + index * 4 + 628) = (int)state;
      index = (index + 1) & 255;
    } while (index < 22);
    state_two = splicer->state_two;
    state_two->enter = (int)NitroSplicer_JumpToFirstWaypoint;
    state_two->update = (int)NitroSplicer_LeaveState;
    state_two->exit = (int)NitroSplicer_LeaveState;
    state_three = splicer->state_three;
    state_three->enter = (int)NitroSplicer_GoToThirdPoint;
    state_three->update = (int)NitroSplicer_UpdateEntrance;
    state_three->exit = (int)NitroSplicer_LeaveEntrance;
    state_zero = splicer->state_machine;
    state_zero->current_state = (LittleSister *)NitroSplicer_EnterAimState;
    state_zero_handlers = (StateZeroHandlers *)&state_zero->previous_state;
    state_zero_handlers->update = (int)NitroSplicer_UpdateAim;
    state_zero_handlers->exit = (int)NitroSplicer_LeaveState;
    state_one = splicer->state_machine_2;
    state_one->current_state = (LittleSister *)NitroSplicer_EnterFlee;
    state_one_handlers = (StateOneHandlers *)&state_one->previous_state;
    state_one_handlers->update = (int)Enemy_UpdatePatrol;
    state_one_handlers->exit = (int)NitroSplicer_LeaveState;
    state_four = splicer->state_machine_3;
    state_four->current_state = (LittleSister *)NitroSplicer_EnterWalkWaypoints;
    state_four_handlers = (StateFourHandlers *)&state_four->previous_state;
    state_four_handlers->update = (int)Enemy_UpdateRun;
    state_four_handlers->exit = (int)NitroSplicer_LeaveState;
    state_five = splicer->state_machine_4;
    state_five->previous_state = (LittleSister *)NitroSplicer_LeaveState;
    state_five->current_state = (LittleSister *)NitroSplicer_PlayDeathCry;
    state_five->states = (LittleSister **)NitroSplicer_LeaveState;
    state_six = splicer->state_machine_5;
    state_six->previous_state = (LittleSister *)NitroSplicer_LeaveState;
    state_six->current_state = (LittleSister *)Enemy_PlayDeath;
    state_six->states = (LittleSister **)NitroSplicer_LeaveState;
    state_seven = splicer->state_seven;
    state_seven->enter = (int)Splicer_Electrocute;
    state_seven->update = (int)Enemy_UpdateHurtTimer;
    state_seven->exit = (int)NitroSplicer_LeaveShocked;
    state_eight = splicer->state_machine_6;
    state_eight->previous_state = (LittleSister *)NitroSplicer_LeaveState;
    state_eight->current_state = (LittleSister *)NitroSplicer_ShowBurnedBody;
    state_eight->states = (LittleSister **)NitroSplicer_LeaveState;
    state_nine = splicer->state_machine_7;
    state_nine->previous_state = (LittleSister *)NitroSplicer_LeaveState;
    state_nine->current_state = (LittleSister *)NitroSplicer_ChooseState;
    state_nine->states = (LittleSister **)NitroSplicer_LeaveState;
    state_ten = splicer->state_machine_8;
    state_ten->current_state = (LittleSister *)NitroSplicer_UpdateHold;
    state_ten_handlers = (StateTenHandlers *)&state_ten->previous_state;
    state_ten_handlers->update = (int)NitroSplicer_UpdateThrow;
    state_ten_handlers->exit = (int)NitroSplicer_LeaveState;
    state_eleven = splicer->state_machine_9;
    state_eleven->current_state = (LittleSister *)Enemy_FaceOpenDirection;
    state_eleven_handlers = (StateElevenHandlers *)&state_eleven->previous_state;
    state_eleven_handlers->update = (int)Enemy_SetFastAnimation;
    state_eleven_handlers->exit = (int)NitroSplicer_LeaveState;
    state_twelve = splicer->state_machine_10;
    state_twelve->current_state = (LittleSister *)NitroSplicer_ChooseRunDirection;
    state_twelve_handlers = (StateTwelveHandlers *)&state_twelve->previous_state;
    state_twelve_handlers->update = (int)NitroSplicer_UpdateRun;
    state_twelve_handlers->exit = (int)NitroSplicer_LeaveState;
    state_fourteen = splicer->vent;
    state_fourteen->enter = (int)NitroSplicer_ChooseAttackByDistance;
    state_fourteen_handlers = (StateFourteenHandlers *)&state_fourteen->update;
    state_fourteen_handlers->update = (int)NitroSplicer_UpdateNothing;
    state_fourteen_handlers->exit = (int)NitroSplicer_LeaveState;
    state_fifteen = (int)splicer->little_sister;
    AT(int, state_fifteen, 8) = (int)NitroSplicer_EnterNothing;
    state_fifteen_handlers = (StateFifteenHandlers *)(state_fifteen + 12);
    state_fifteen_handlers->update = (int)NitroSplicer_UpdateNothing2;
    state_fifteen_handlers->exit = (int)NitroSplicer_LeaveState;
    state_seventeen = splicer->state_seventeen;
    state_seventeen->enter = (int)Enemy_HoldSpecialAnimation;
    state_seventeen_handlers = (StateSeventeenHandlers *)((int)state_seventeen + 12);
    state_seventeen_handlers->update = (int)NitroSplicer_FindThrowSpot;
    state_seventeen_handlers->exit = (int)NitroSplicer_LeaveState;
    state_eighteen = splicer->player;
    state_eighteen->previous_state = (LittleSister *)NitroSplicer_LeaveState;
    state_eighteen->current_state = (LittleSister *)NitroSplicer_Die;
    state_eighteen->states = (LittleSister **)NitroSplicer_LeaveState;
    state_nineteen = splicer->sidestep_count;
    state_nineteen->previous_state = (LittleSister *)NitroSplicer_LeaveState;
    state_nineteen->current_state = (LittleSister *)NitroSplicer_EnterReaction;
    state_nineteen->states = (LittleSister **)NitroSplicer_LeaveState;
    state_twenty = splicer->has_announced;
    state_twenty->enter = (int)Splicer_FaceWaypoint;
    state_twenty_handlers = (StateTwentyHandlers *)((int)state_twenty + 12);
    state_twenty_handlers->update = (int)Splicer_StartCharging;
    state_twenty_handlers->exit = (int)NitroSplicer_LeaveState;
    state_thirteen = splicer->state_machine_11;
    state_thirteen->current_state = (LittleSister *)NitroSplicer_EnterRunToGoal;
    state_thirteen_handlers = (StateThirteenHandlers *)&state_thirteen->previous_state;
    state_thirteen_handlers->update = (int)Enemy_ChargeForward;
    state_thirteen_handlers->exit = (int)NitroSplicer_LeaveState;
    state_twenty_one = (int)splicer->player_2;
    AT(int, state_twenty_one, 12) = (int)NitroSplicer_LeaveState;
    AT(int, state_twenty_one, 8) = (int)NitroSplicer_EnterReactState;
    AT(int, state_twenty_one, 16) = (int)NitroSplicer_LeaveState;
    state_sixteen = splicer->sister_name;
    state_sixteen->current_state = (LittleSister *)NitroSplicer_EnterWalkToGoal;
    state_sixteen_handlers = (StateSixteenHandlers *)&state_sixteen->previous_state;
    state_sixteen_handlers->update = (int)Splicer_StartRunning;
    state_sixteen_handlers->exit = (int)NitroSplicer_LeaveState;
    splicer->shot_cooldown = 0;
    splicer->respawns = 0;
    if (STRCMP(name, "Splicer_Bread_3") == 0 && GetApp()->game->level_number == 3) {
      State_AddTransition(splicer->state_machine, (int)NitroSplicer_HasNoticedPlayer, splicer->state_machine_8);
      State_AddTransition(splicer->state_machine_8, (int)NitroSplicer_IsAnimationDone, splicer->state_machine);
      splicer->respawns = 1;
      splicer->shot_cooldown = 1;
    } else {
      State_AddTransition(splicer->state_machine_8, (int)NitroSplicer_IsAnimationDone, splicer->state_machine_7);
      State_AddTransition(splicer->state_machine, (int)NitroSplicer_HasLostTarget, splicer->state_machine_7);
    }
    State_AddTransition(splicer->state_machine_2, (int)NitroSplicer_HasLostTarget, splicer->state_machine_7);
    State_AddTransition(splicer->state_machine_2, (int)NitroSplicer_ArriveAtWaypoint, splicer->state_machine_2);
    State_AddTransition(splicer->state_machine_9, (int)NitroSplicer_IsPlayerClose, splicer->state_machine_7);
    State_AddTransition(splicer->state_machine_10, (int)NitroSplicer_IsOutOfRange, splicer->state_machine);
    State_AddTransition(splicer->state_machine_11, (int)NitroSplicer_IsAtLastPatrolPoint, splicer->state_machine);
    State_AddTransition(splicer->state_machine_11, (int)NitroSplicer_ArriveAtWaypoint, splicer->state_machine_11);
    State_AddTransition(splicer->state_machine_6, (int)NitroSplicer_IsAnimationDone, splicer->state_machine_7);
    State_AddTransition(splicer->state_machine_4, (int)NitroSplicer_IsAnimationDone, splicer->state_machine_7);
    State_AddTransition(splicer->state_machine_5, (int)NitroSplicer_IsAnimationDone, splicer->state_machine_7);
    State_AddTransition(splicer->state_machine_3, (int)NitroSplicer_ArriveAtWaypoint, splicer->state_machine_3);
    State_AddTransition(splicer->state_machine_3, (int)NitroSplicer_HasLostTarget, splicer->state_machine_7);
    State_AddTransition(splicer->sister_name, (int)NitroSplicer_IsAtLastPatrolPoint, splicer->state_machine);
    State_AddTransition(splicer->sister_name, (int)NitroSplicer_ArriveAtWaypoint, splicer->sister_name);
    State_AddTransition(splicer->sidestep_count, (int)Enemy_HasReachedLastFrame, splicer->player);
    splicer->current_waypoint = 0;
    splicer->distance_to_target = 0;
    health_values = (LevelView *)*(const int *)&table_44;
    AT(int, splicer, 752) = *(const int *)&table_45;
    splicer->patience = 175;
    splicer->stun_timer = 30;
    AT(int, splicer, 748) = (int)health_values;
    splicer->can_see_target = 0;
    splicer->is_dead = 0;
    splicer->throw_cooldown = 0;
    splicer->distance_to_target_2 = 0;
    splicer->waypoints_passed = 0;
    splicer->patrol_reverse = 0;
    splicer->attack_cooldown = 50;
    splicer->dodge_cooldown = 0;
    splicer->goal_waypoint = 0;
    splicer->is_in_hazard = 0;
    splicer->unknown_12c = 65535;
    splicer->light_hit_count = 0;
    splicer->is_corpse = 0;
  }
  return splicer;
}

int NitroSplicer_ArriveAtWaypoint(NitroSplicer *splicer) {
  Vec3 waypoint;
  int has_arrived;

  has_arrived = Vec3_IsWithinCircles(&splicer->waypoints[splicer->distance_to_target],
                                     (Other *)&splicer->model->position, 0x50000, 0x50000);
  if (has_arrived != 0) {
    splicer->current_waypoint = splicer->distance_to_target;
    Vec3_Copy(&waypoint, &splicer->waypoints[splicer->current_waypoint]);
    waypoint.y = (int)splicer->model->position_y;
    VCALL(splicer->model, MODEL_SET_POSITION)(splicer->model, &waypoint);
    Vec3_Copy((Vec3 *)splicer->position, &waypoint);
    splicer->waypoints_passed = (signed char)(splicer->waypoints_passed + 1);
    splicer->has_arrived = 1;
    has_arrived = 1;
  }
  return has_arrived;
}

void NitroSplicer_CheckStillTargeted(NitroSplicer *splicer) {
  Vec3 to_enemy;
  Vec3 facing;
  Vec3 player_position;
  int is_dead;
  NitroSplicer *object;

  if (splicer->player_3->last_hit_target == splicer) {
    object = splicer;
    VCALL(object, ENTITY_GET_POSITION)(&facing, object);
    VCALL(splicer->player_3, ENTITY_GET_POSITION)(&player_position, splicer->player_3);
    Vec3_Subtract(&to_enemy, &facing, &player_position);
    to_enemy.x >>= 8;
    to_enemy.z >>= 8;
    Entity_GetFacing(&facing, (Entity *)splicer->player_3);
    to_enemy.y = 0;
    facing.y = 0;
    Vec3_Normalize(&to_enemy);
    Vec3_Normalize(&facing);
    if ((int)ArcCos((int)Vec3_Dot(&to_enemy, &facing)) >> 16 <= 30) {
      is_dead = splicer->is_dead;
      if (is_dead == 0) {
        return;
      }
    }
    splicer->player_3->last_hit_target = NULL;
    return;
  }
}

int NitroSplicer_ChooseAttackByDistance(NitroSplicer *splicer) {
  int distance;
  int state_id;

  distance = (int)CollisionWorld_GetDistance(GetApp()->game->level->collision, (Vec3 *)splicer->position,
                                             (Vec3 *)splicer->player_3->position);
  splicer->aim_target = distance;
  state_id = splicer->kind->previous_state->state_id;
  if (state_id != 11 && state_id != 13) {
    if (*(const long long *)&nitro_far_attack_range < (long long)distance) {
      state_id = 11;
    } else if (splicer->aim_target < *(const long long *)&nitro_near_attack_range) {
      state_id = 13;
    } else {
      state_id = 17;
    }
  }
  NitroSplicer_SetState(splicer, state_id);
  return 1;
}

// Tries different directions until it finds one that isn't blocked.
int NitroSplicer_ChooseRunDirection(Enemy *splicer) {
  Vec3 goal;
  Vec3 direction_copy;
  Vec3 facing;
  Vec3 scratch;
  int forward_z;
  CollisionWorld *first_collision;
  unsigned char *direction;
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
    AnimatedModel_PlayAnimationSlot(splicer->model, 3, 1);
  }
  Vec3_Copy(&goal, splicer->position);
  SceneNode_GetFacing(&facing, (Node3 *)splicer);
  Vec3_Copy(&direction_copy, &facing);
  forward_z = direction_copy.z;
  goal.x += (20480 * (direction_copy.x >> 6) >> 10) * 64;
  goal.z += (20480 * (forward_z >> 6) >> 10) * 64;
  first_collision = GetApp()->game->level->collision;
  scratch.x = 5;
  direction = &splicer->move_choice;
  if (CollisionWorld_TraceSight(first_collision, splicer->position, &goal, (Entity *)splicer, scratch.x)->kind != 0) {
    Vec3_Copy(&goal, splicer->position);
    Entity_GetFacing(&facing, (Entity *)splicer);
    Vec3_Copy(&direction_copy, &facing);
    left_z = direction_copy.z;
    goal.x += (20480 * (-direction_copy.x >> 6) >> 10) * 64;
    goal.z += (20480 * (-left_z >> 6) >> 10) * 64;
    second_collision = GetApp()->game->level->collision;
    scratch.x = 5;
    if (CollisionWorld_TraceSight(second_collision, splicer->position, &goal, (Entity *)splicer, scratch.x)->kind !=
        0) {
      Vec3_Copy(&goal, splicer->position);
      SceneNode_GetFacing(&facing, (Node3 *)splicer);
      Vec3_Copy(&direction_copy, &facing);
      back_z = direction_copy.z;
      goal.x += (20480 * (-direction_copy.x >> 6) >> 10) * 64;
      goal.z += (20480 * (-back_z >> 6) >> 10) * 64;
      third_collision = GetApp()->game->level->collision;
      scratch.x = 5;
      if (CollisionWorld_TraceSight(third_collision, splicer->position, &goal, (Entity *)splicer, scratch.x)->kind !=
          0) {
        Vec3_Copy(&goal, splicer->position);
        Entity_GetFacing(&facing, (Entity *)splicer);
        Vec3_Copy(&direction_copy, &facing);
        right_z = direction_copy.z;
        goal.x += (20480 * (direction_copy.x >> 6) >> 10) * 64;
        goal.z += (20480 * (right_z >> 6) >> 10) * 64;
        fourth_collision = GetApp()->game->level->collision;
        scratch.x = 5;
        if (CollisionWorld_TraceSight(fourth_collision, splicer->position, &goal, (Entity *)splicer, scratch.x)->kind !=
            0) {
          Vec3_Copy(&goal, splicer->position);
          SceneNode_GetFacing(&facing, (Node3 *)splicer);
          Vec3_Copy(&direction_copy, &facing);
          near_forward_z = direction_copy.z;
          goal.x += (3072 * (direction_copy.x >> 6) >> 10) * 64;
          goal.z += (3072 * (near_forward_z >> 6) >> 10) * 64;
          fifth_collision = GetApp()->game->level->collision;
          scratch.x = 5;
          if (CollisionWorld_TraceSight(fifth_collision, splicer->position, &goal, (Entity *)splicer, scratch.x)
                  ->kind != 0) {
            Vec3_Copy(&goal, splicer->position);
            Entity_GetFacing(&facing, (Entity *)splicer);
            Vec3_Copy(&direction_copy, &facing);
            near_left_z = direction_copy.z;
            goal.x += (3072 * (-direction_copy.x >> 6) >> 10) * 64;
            goal.z += (3072 * (-near_left_z >> 6) >> 10) * 64;
            sixth_collision = GetApp()->game->level->collision;
            scratch.x = 5;
            if (CollisionWorld_TraceSight(sixth_collision, splicer->position, &goal, (Entity *)splicer, scratch.x)
                    ->kind != 0) {
              Vec3_Copy(&goal, splicer->position);
              SceneNode_GetFacing(&facing, (Node3 *)splicer);
              Vec3_Copy(&direction_copy, &facing);
              near_back_z = direction_copy.z;
              goal.x += (3072 * (-direction_copy.x >> 6) >> 10) * 64;
              goal.z += (3072 * (-near_back_z >> 6) >> 10) * 64;
              seventh_collision = GetApp()->game->level->collision;
              scratch.x = 5;
              if (CollisionWorld_TraceSight(seventh_collision, splicer->position, &goal, (Entity *)splicer, scratch.x)
                      ->kind != 0) {
                Vec3_Copy(&goal, splicer->position);
                Entity_GetFacing(&facing, (Entity *)splicer);
                Vec3_Copy(&direction_copy, &facing);
                near_right_z = direction_copy.z;
                goal.x += (3072 * (direction_copy.x >> 6) >> 10) * 64;
                goal.z += (3072 * (near_right_z >> 6) >> 10) * 64;
                eighth_collision = GetApp()->game->level->collision;
                scratch.x = 5;
                if (CollisionWorld_TraceSight(eighth_collision, splicer->position, &goal, (Entity *)splicer, scratch.x)
                        ->kind != 0) {
                  old_yaw = splicer->model->yaw;
                  Vec3_Copy(&facing, splicer->position);
                  turn = 0;
                  do {
                    Vec3_Copy(&facing, splicer->position);
                    AnimatedModel_SetYaw2(splicer->model, (CameraNode *)((int)old_yaw + turn * 65536));
                    Entity_GetFacing(&scratch, (Entity *)splicer);
                    facing.x += (3072 * (scratch.x >> 6) >> 10) * 64;
                    Entity_GetFacing(&scratch, (Entity *)splicer);
                    facing.z += (3072 * (scratch.z >> 6) >> 10) * 64;
                    turn_collision = GetApp()->game->level->collision;
                    scratch.x = 5;
                    if (CollisionWorld_TraceSight(turn_collision, splicer->position, &facing, (Entity *)splicer,
                                                  scratch.x)
                            ->kind == 0) {
                      return 1;
                    }
                    turn += 10;
                  } while (turn <= 360);
                  NitroSplicer_SetState((NitroSplicer *)splicer, 0);
                  goto done;
                }
              }
            }
          }
        }
      }
    }
  }
  Vec3_Subtract(&facing, &goal, (Vec3 *)&splicer->model->position);
  Vec3_Copy((Vec3 *)direction, &facing);
  Vec3_Normalize((Vec3 *)direction);
  AnimatedModel_FaceDirection(splicer->model, (Vec3 *)direction);
done:;
  return 1;
}

// Decides what a grenade-throwing splicer does next.
int NitroSplicer_ChooseState(Entity *splicer) {
  Vec3 direction;
  Work work;
  LevelView *distance;
  CollisionWorld *collision;
  int next_state;

  Entity_Alert(splicer);
  splicer->state_delay = 60;
  Vec3_Copy(&splicer->offset_3, splicer->position);
  distance = CollisionWorld_GetDistance(GetApp()->game->level->collision, splicer->position,
                                        (Vec3 *)splicer->target->unknown_68);
  if (splicer->animated_model->previous_state->state_id == 6) {
    splicer->unknown_39b = 1;
    NitroSplicer_SetState((NitroSplicer *)splicer, 12);
    splicer->state_delay = 0;
    splicer->attack_cooldown = 0;
  } else {
    if (splicer->attack_cooldown <= 0 && Enemy_IsTargetInSight((int)splicer) != 0) {
      if ((int)CollisionWorld_GetDistance(GetApp()->game->level->collision, splicer->position,
                                          (Vec3 *)splicer->target->unknown_68) > 0x3c0000) {
        collision = GetApp()->game->level->collision;
        work.unknown_0 = 5;
        if (CollisionWorld_TraceSight(collision, splicer->position, (Vec3 *)splicer->target->unknown_68, splicer,
                                      work.unknown_0)
                ->kind == 0) {
        approach:;
          next_state = 11;
        } else {
          goto back_off;
        }
      } else {
      back_off:;
        splicer->attack_cooldown = 75;
        Vec3_Subtract((Vec3 *)&work, (Vec3 *)splicer->target->unknown_68, splicer->position);
        Vec3_Copy(&direction, (Vec3 *)&work);
        Vec3_Normalize(&direction);
        AnimatedModel_FaceDirection(splicer->model, &direction);
        next_state = 10;
      }
    } else if ((int)CollisionWorld_GetDistance(GetApp()->game->level->collision, splicer->position,
                                               (Vec3 *)splicer->target->unknown_68) <= 0x3c0000 ||
               Enemy_IsTargetInSight((int)splicer) == 0) {
      if (splicer->zero == 0) {
        if (Enemy_FindFleePoint(splicer) != 0 && splicer->is_alerted == 0) {
          next_state = 13;
        } else {
        check_range:;
          if ((int)CollisionWorld_GetDistance(GetApp()->game->level->collision, splicer->position,
                                              (Vec3 *)splicer->target->unknown_68) < 0x320000) {
          attack:;
            next_state = 12;
          } else if (splicer->zero != 0) {
          seek_hiding:;
            if ((int)CollisionWorld_GetDistance(GetApp()->game->level->collision, splicer->position,
                                                (Vec3 *)splicer->target->unknown_68) < 0x3c0000 &&
                Enemy_FindHiddenPathPoint(splicer) != 0) {
              next_state = 16;
            } else {
              goto fallback;
            }
          } else {
          fallback:;
            if (splicer->patrol_point_count > 3 && splicer->is_alerted == 0) {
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
    NitroSplicer_SetState((NitroSplicer *)splicer, next_state);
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
    if (splicer->player_3->last_hit_target == splicer) {
      splicer->player_3->last_hit_target = NULL;
    }
    NitroSplicer_SetState(splicer, 2);
  }
  if (STRCMP(splicer->death_target_name, "none") != 0 && STRCMP(splicer->death_target_name, "undefined") != 0) {
    target = Game_FindEntityByName(GetApp()->game, splicer->death_target_name);
    if (target != NULL) {
      SendEntityEvent(GetApp()->game->dispatcher, (Entity *)splicer, target, 0, 38, NULL);
    }
  }
  first_check = splicer;
  if (STRCMP(VCALL(first_check, ENTITY_GET_NAME)(first_check), "Splicer_Bread_2") != 0) {
    second_check = splicer;
    if (STRCMP(VCALL(second_check, ENTITY_GET_NAME)(second_check), "Splicer_Bread_3") != 0) {
      third_check = splicer;
      if (STRCMP(VCALL(third_check, ENTITY_GET_NAME)(third_check), "Splicer_Bread_4") != 0) {
        return 1;
      }
    }
  }
  if (GetApp()->game->level_number == 5) {
    splicer->has_drop = 1;
  }
  return 1;
}

Enemy *NitroSplicer_Electrocute(Splicer11 *splicer) {
  Vec3 origin;
  App *app;
  Effects *effects;

  app = GetApp();
  VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 11);
  splicer->unknown_334 = GetApp()->game->level->values->unknown_25;
  effects = GetApp()->game->level->effects;
  origin.x = 0;
  origin.y = 0;
  origin.z = 0;
  Effects_Add(effects, 17, &origin, 1, (OwnerObject *)splicer);
  return AnimatedModel_PlayAnimationSlot(splicer->animated_model, 2, 1);
}

int NitroSplicer_EnterAimState(Splicer13 *splicer) {
  Vec3 direction;
  int difference[3];
  AnimatedModel *model;
  Enemy *animation;

  if (splicer->unknown_394 <= 0) {
    splicer->unknown_394 = 150;
  }
  splicer->unknown_2d0 = 0;
  if (splicer->unknown_314 == 0) {
    model = splicer->animated_model;
    if (AT(int, model, 1264) != 1) {
      animation = (Enemy *)1;
      AnimatedModel_PlayAnimationSlot(model, (int)animation, 1);
    }
  } else {
    Vec3_Subtract((Vec3 *)difference, splicer->unknown_2d8->offset, splicer->offset);
    Vec3_Copy(&direction, (Vec3 *)difference);
    Vec3_Normalize(&direction);
    AnimatedModel_FaceDirection(splicer->animated_model, &direction);
    model = splicer->animated_model;
    if (AT(int, model, 1264) == 0) {
      return 1;
    }
    animation = NULL;
    AnimatedModel_PlayAnimationSlot(model, (int)animation, 1);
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
    NitroSplicer_SetState(splicer, 0);
  } else {
    if (AT(int, splicer->model, 1264) != 9) {
      AnimatedModel_PlayAnimationSlot(splicer->model, 9, 1);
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
      waypoints = splicer->waypoints;
      if (AbsInt(splicer->distance_to_target - splicer->current_waypoint) != 1) {
        index = splicer->current_waypoint;
      } else {
        index = splicer->distance_to_target;
      }
      Vec3_Subtract((Vec3 *)difference, &waypoints[index], (Vec3 *)&splicer->model->position);
      Vec3_Copy(direction, (Vec3 *)difference);
    }
    Vec3_Normalize(direction);
    AnimatedModel_FaceDirection(splicer->model, direction);
  }
  return 1;
}

int NitroSplicer_EnterReactState(Enemy *splicer) {
  splicer->is_solid = 1;
  AnimatedModel_PlayAnimationSlot(splicer->model, 11, 1);
  return 1;
}

Enemy *NitroSplicer_EnterReaction(Enemy *splicer) {
  Enemy *slot;
  AnimatedModel *model;

  slot = (Enemy *)AnimatedModel_GetAnimationSlot(splicer->model);
  if ((int)slot != 8) {
    model = splicer->model;
    return AnimatedModel_PlayAnimationSlot(model, 8, 0);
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
    AnimatedModel_PlayAnimationSlot(splicer->model, 3, 1);
  }
  current = splicer->current_waypoint;
  if (current == splicer->goal_waypoint) {
    NitroSplicer_SetState(splicer, 0);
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
      waypoints = splicer->waypoints;
      if (AbsInt(splicer->distance_to_target - current) != 1) {
        index = splicer->current_waypoint;
      } else {
        index = splicer->distance_to_target;
      }
      Vec3_Subtract((Vec3 *)difference, &waypoints[index], (Vec3 *)&splicer->model->position);
      Vec3_Copy(direction, (Vec3 *)difference);
    }
    Vec3_Normalize(direction);
    AnimatedModel_FaceDirection(splicer->model, direction);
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
    AnimatedModel_PlayAnimationSlot(splicer->model, 3, 1);
  }
  current = splicer->current_waypoint;
  if (current == splicer->goal_waypoint) {
    NitroSplicer_SetState(splicer, 0);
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
      waypoints = splicer->waypoints;
      if (AbsInt(splicer->distance_to_target - current) != 1) {
        index = splicer->current_waypoint;
      } else {
        index = splicer->distance_to_target;
      }
      Vec3_Subtract((Vec3 *)difference, &waypoints[index], (Vec3 *)&splicer->model->position);
      Vec3_Copy(direction, (Vec3 *)difference);
    }
    Vec3_Normalize(direction);
    AnimatedModel_FaceDirection(splicer->model, direction);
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
    NitroSplicer_SetState(splicer, 0);
  } else {
    if (AT(int, splicer->model, 1264) != 3) {
      AnimatedModel_PlayAnimationSlot(splicer->model, 3, 1);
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
      waypoints = splicer->waypoints;
      if (AbsInt(splicer->distance_to_target - splicer->current_waypoint) != 1) {
        index = splicer->current_waypoint;
      } else {
        index = splicer->distance_to_target;
      }
      Vec3_Subtract((Vec3 *)difference, &waypoints[index], (Vec3 *)&splicer->model->position);
      Vec3_Copy(direction, (Vec3 *)difference);
    }
    Vec3_Normalize(direction);
    AnimatedModel_FaceDirection(splicer->model, direction);
  }
  return 1;
}

int NitroSplicer_FindThrowSpot(Entity *splicer) {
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
  Vec3_Copy(&destination, splicer->position);
  turn = 0;
  do {
    Vec3_Copy(&destination, splicer->position);
    AnimatedModel_SetYaw2(splicer->model, (CameraNode *)((int)start_angle + turn * 65536));
    Entity_GetFacing(&facing, splicer);
    destination.x += (15360 * (facing.x >> 6) >> 10) * 64;
    Entity_GetFacing(&facing, splicer);
    destination.z += (15360 * (facing.z >> 6) >> 10) * 64;
    collision = GetApp()->game->level->collision;
    facing.x = 5;
    if (CollisionWorld_TraceSight(collision, splicer->position, &destination, splicer, facing.x)->kind == 0) {
      AnimatedModel_MoveForward(splicer->model, 0x30000);
      state = splicer->animated_model->previous_state->state_id;
      if (state != 10) {
        next_state = state;
      } else {
        next_state = 9;
      }
      NitroSplicer_SetState((NitroSplicer *)splicer, next_state);
      return 1;
    }
    turn += 20;
  } while (turn <= 360);
  fallback_state = splicer->animated_model->previous_state->state_id;
  if (fallback_state != 10) {
    chosen_state = fallback_state;
  } else {
    chosen_state = 9;
  }
  NitroSplicer_SetState((NitroSplicer *)splicer, chosen_state);
  return 0;
}

int NitroSplicer_GoToThirdPoint(Splicer16 *splicer) {
  int direction[3];

  if (AT(int, splicer->animated_model, 1264) != 3) {
    AnimatedModel_PlayAnimationSlot(splicer->animated_model, 3, 1);
  }
  splicer->unknown_2cc = 2;
  Vec3_Subtract((Vec3 *)direction, &splicer->offset[splicer->unknown_2cc], (Vec3 *)&splicer->animated_model->position);
  Vec3_Copy(&splicer->offset_2, (Vec3 *)direction);
  Vec3_Normalize(&splicer->offset_2);
  AnimatedModel_FaceDirection(splicer->animated_model, &splicer->offset_2);
  return 1;
}

// How the nitro splicer reacts to being hit, shocked, burned or bumped.
int NitroSplicer_HandleMessage(NitroSplicer *splicer, EntityMessage *event) {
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

  if (splicer->is_corpse != 0) {
    return 0;
  }
  event_type = event->kind;
  if (event_type != 18) {
    if (event_type <= 18) {
      switch (event_type) {
      case 17:
        if (splicer->is_active_2 == 0) {
          return 0;
        }
        damage = event->data->amount;
        if (splicer->is_stunned != 0) {
          variant = splicer->variant_2;
          helpers = GET_HELPER();
          if (variant == 4) {
            multiplier = helpers->GetAppInstance()->game->level->values->unknown_bc;
          } else {
            multiplier = helpers->GetAppInstance()->game->level->values->unknown_3e;
          }
          damage = (short)(multiplier * damage);
        }
        old_health = splicer->patience;
        new_health = old_health - damage;
        splicer->patience = new_health;
        if (damage < 30 && splicer->light_hit_count < 5) {
          splicer->light_hit_count = (signed char)(splicer->light_hit_count + 1);
        } else {
          splicer->light_hit_count = 0;
        }
        if (old_health == damage || new_health < 0) {
          splicer->patience = 0;
          state = 19;
          NitroSplicer_SetState(splicer, state);
        } else {
          if (splicer->respawns != 0) {
            return 0;
          }
          if (event->sender->type == 0) {
            splicer->player_3->last_hit_target = splicer;
            machine = splicer->kind;
            if (machine->current_state->state_id != 6 && machine->current_state->state_id != 19) {
              previous_state_id = *(signed char *)&machine->previous_state->state_id;
              if (previous_state_id != 5 && previous_state_id != 9 && (damage >= 30 || splicer->light_hit_count >= 5)) {
                splicer->can_see_target = 1;
                if (splicer->is_stunned != 0) {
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
              if (splicer->dodge_cooldown > 45) {
                splicer->dodge_cooldown = 45;
              }
              splicer->can_see_target = 1;
              if (splicer->is_stunned != 0) {
                return 0;
              }
            stagger:;
              next_state = 9;
              NitroStateMachine_ForceState(machine, next_state);
            }
          } else {
            machine = splicer->kind;
            state_id = *(signed char *)&machine->current_state->state_id;
            if (state_id != 7 && state_id != 6 && state_id != 19) {
              earlier_state_id = *(signed char *)&machine->previous_state->state_id;
              if (earlier_state_id != 5 && earlier_state_id != 9 && (damage >= 30 || splicer->light_hit_count >= 5)) {
                splicer->can_see_target = 1;
                if (splicer->is_stunned == 0) {
                  goto flinch;
                }
              } else {
                goto check_far_stagger;
              }
            } else {
            check_far_stagger:;
              if (state_id != 7) {
                if (splicer->dodge_cooldown > 45) {
                  splicer->dodge_cooldown = 45;
                }
                splicer->can_see_target = 1;
                if (splicer->is_stunned == 0) {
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
              sender_dead = sender->is_dead;
              if (sender_dead != NULL) {
                break;
              }
            case 0:
            step_back:;
              Entity_GetPreviousPosition(&point, (Entity *)splicer);
              Vec3_Copy((Vec3 *)&splicer->model->position, &point);
              state = 17;
              NitroSplicer_SetState(splicer, state);
              break;
            }
          } else {
            switch (sender_type) {
            case 16:
              wall_dead = sender->is_dead;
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
        own_variant = splicer->variant_2;
        if (own_variant == 4) {
          boss_splicer = splicer;
          if (STRCMP(VCALL(boss_splicer, ENTITY_GET_NAME)(boss_splicer), "Splicer_DrGrossman_1") == 0) {
            goto done;
          }
        }
        if (splicer->is_active_2 != 0) {
          contact = event->data;
          new_y = contact->contact_point.y + 0x10000;
          splicer->model->position_y = (char *)new_y;
        }
        break;
      case 3:
        other_variant = splicer->variant_2;
        if (other_variant == 4) {
          named_splicer = splicer;
          if (STRCMP(VCALL(named_splicer, ENTITY_GET_NAME)(named_splicer), "Splicer_DrGrossman_1") == 0) {
            goto done;
          }
        }
        if (splicer->is_active_2 == 0) {
          return 0;
        }
        new_y = splicer->floor_height;
        splicer->model->position_y = (char *)new_y;
        break;
      }
    } else if (event_type == 30) {
      splicer->is_active_2 = 1;
    } else {
      switch (event_type) {
      case 54:
        if (splicer->is_active_2 == 0) {
          return 0;
        }
        if (event->sender->type == 0) {
          splicer->player_3->last_hit_target = splicer;
        }
        burned_health = splicer->patience - event->data->amount;
        splicer->patience = burned_health;
        if (burned_health == 0 || burned_health < 0) {
          splicer->patience = 0;
          burn_state = 19;
          NitroSplicer_SetState(splicer, burn_state);
        } else {
          splicer->burn_cooldown = 0;
          if (splicer->is_stunned == 0) {
            is_frozen = splicer->respawns;
            if (is_frozen == 0) {
              burn_state = 9;
              NitroSplicer_SetState(splicer, burn_state);
            }
          }
        }
        splicer->is_angry = 1;
        if (splicer->is_charred != 0) {
          break;
        }
        is_held = splicer->respawns;
        if (is_held != 0) {
          break;
        }
        splicer->is_charred = 1;
        switch (splicer->skin) {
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
        AnimatedModel_SetTexture(model, texture_name);
        break;
      case 50:
        if (splicer->patience > 0) {
          fire_machine = splicer->kind;
          if (fire_machine->current_state->state_id != 7) {
            splicer->stun_timer = 0;
            NitroStateMachine_ForceState(fire_machine, 7);
            Effects_Add(GetApp()->game->level->effects, 20, &point, 60, (OwnerObject *)splicer);
          }
        }
        splicer->is_stunned = 1;
        break;
      case 36:
        if (splicer->kind->current_state->state_id == 5 || splicer->kind->current_state->state_id == 19) {
          return 0;
        }
        splicer->is_angry = 1;
        state = 5;
        NitroSplicer_SetState(splicer, state);
        break;
      }
    }
  } else {
    if (splicer->is_active_2 == 0) {
      return 0;
    }
    if (splicer->is_in_hazard != 0) {
      splicer->is_stunned = 0;
      linked_entity = Game_FindEntityById(GetApp()->game, splicer->unknown_12c);
      dispatcher = GetApp()->game->dispatcher;
      point.x = 0;
      SendEntityEvent(dispatcher, (Entity *)splicer, linked_entity, 0, 2, (char *)point.x);
    }
    if (event->sender->type == 0) {
      splicer->player_3->last_hit_target = splicer;
    }
    if (splicer->kind->current_state->state_id == 7 || splicer->kind->current_state->state_id == 19) {
      return 0;
    }
    splicer->stun_timer = 10;
    splicer->can_see_target = 1;
    NitroSplicer_SetState(splicer, 7);
    splicer->is_stunned = 1;
  }
done:;
  return 0;
}

int NitroSplicer_HasNoticedPlayer(SightEnemy *splicer) {
  LevelView *distance;

  distance = CollisionWorld_GetDistance(GetApp()->game->level->collision, splicer->offset,
                                        (Vec3 *)splicer->target->unknown_68);
  if ((Splicer_CheckSight(splicer) != 0 || (int)distance < 0xa00000) && splicer->unknown_2ce <= 0) {
    return 1;
  }
  return 0;
}

int NitroSplicer_IsAnimationDone(Enemy *splicer) {
  int is_finished;

  is_finished = AnimatedModel_IsAnimationFinished(splicer->model, 1, 0);
  if (is_finished != 0) {
    return 1;
  }
  return 0;
}

int NitroSplicer_IsOutOfRange(Enemy *splicer) {
  Vec3 *home_point;
  BrewHelpers *helpers;

  home_point = &splicer->home_point;
  helpers = GET_HELPER();
  if (splicer->unknown_39b != 0) {
    if ((int)CollisionWorld_GetDistance(helpers->GetAppInstance()->game->level->collision, splicer->position,
                                        home_point) > 0x3c0000 &&
        (int)CollisionWorld_GetDistance(GetApp()->game->level->collision, splicer->position,
                                        splicer->player_3->position) > 0x3c0000) {
      splicer->unknown_39b = 0;
      return 1;
    }
  } else if ((int)CollisionWorld_GetDistance(helpers->GetAppInstance()->game->level->collision, splicer->position,
                                             splicer->player_3->position) > 0x3c0000 &&
             (int)CollisionWorld_GetDistance(GetApp()->game->level->collision, splicer->position, home_point) >
                 0x280000) {
    return 1;
  }
  return 0;
}

int NitroSplicer_IsPlayerClose(Splicer21 *splicer) {
  int distance;
  int high_part;
  signed char is_close;
  long long upper_limit;

  distance = (int)CollisionWorld_GetDistance(GetApp()->game->level->collision, splicer->offset,
                                             (Vec3 *)splicer->unknown_2d8->unknown_68);
  splicer->distance = distance;
  high_part = (distance >> 31) - (*(const int *)&table_29 + ((unsigned int)distance < *(unsigned int *)table_28));
  is_close = (long long)distance < *(long long *)table_28;
  if ((long long)distance >= *(long long *)table_28) {
    upper_limit = *(const long long *)&table_30;
    is_close = upper_limit < splicer->distance;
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
  Entity_SetPosition((EntityPosition *)splicer, &splicer->waypoints[1]);
  Vec3_Copy((Vec3 *)&splicer->model->position, &splicer->waypoints[1]);
  AnimatedModel_PlayAnimationSlot(splicer->model, 0, 1);
  NitroSplicer_SetState(splicer, 3);
  return 1;
}

// Loads the splicer model that fits the variant and level, plus its animations.
void NitroSplicer_Load(SplicerObject2 *splicer, int variant, AnyData *unused) {
  Vec3 axis;
  int variant_number;
  int name_offset;
  char *model_file;
  AnimatedModel *model;
  int kind;
  AnimatedModel *loaded_model;
  Model *hit_box;
  int level_kind;
  SplicerObject2 *splicer_object;
  SplicerObject2 *splicer_object2;
  SplicerObject2 *splicer_object3;
  SplicerObject2 *splicer_object4;

  splicer->animated_model = AnimatedModel_Create(NULL, GetApp()->game->engine);
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  AnimatedModel_SetRight(splicer->animated_model, &axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  AnimatedModel_SetForward(splicer->animated_model, &axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  AnimatedModel_SetUp(splicer->animated_model, &axis);
  variant_number = variant & 255;
  if (variant_number == 1) {
    name_offset = 0x29718;
  }
  splicer->variant = (signed char)variant;
  if (variant_number == 1) {
    model_file = (char *)((int)table_47 + name_offset);
    model = splicer->animated_model;
    AnimatedModel_Load(model, model_file);
  } else if (variant_number != 2) {
    if (variant_number == 3) {
      model = splicer->animated_model;
      model_file = "ladysmith_splicer_idle.m3d";
      AnimatedModel_Load(model, model_file);
    } else if (variant_number == 4) {
      model = splicer->animated_model;
      model_file = "grossman_splicer.m3d";
      AnimatedModel_Load(model, model_file);
    }
  } else {
    kind = splicer->kind;
    if (kind == 4) {
      model = splicer->animated_model;
      model_file = "peach_wilkins.m3d";
      AnimatedModel_Load(model, model_file);
    } else {
      splicer_object = splicer;
      if (STRCMP(VCALL(splicer_object, ENTITY_GET_NAME)(splicer_object), "Splicer_Bread_2") != 0) {
        splicer_object2 = splicer;
        if (STRCMP(VCALL(splicer_object2, ENTITY_GET_NAME)(splicer_object2), "Splicer_Bread_3") != 0) {
          splicer_object3 = splicer;
          if (STRCMP(VCALL(splicer_object3, ENTITY_GET_NAME)(splicer_object3), "Splicer_Bread_4") != 0) {
          use_bread:;
            model = splicer->animated_model;
            model_file = "splicer_bread.m3d";
            AnimatedModel_Load(model, model_file);
            goto model_loaded;
          }
        }
      }
      if (GetApp()->game->level_number == 5) {
        AnimatedModel_Load(splicer->animated_model, "johny_johny_cut_scene.m3d");
        AnimatedModel_SetCurrentFrame(splicer->animated_model, 1);
        AnimatedModel_PauseAnimation(splicer->animated_model, 2, 0);
        Splicer_LoadShineModel((Splicer17 *)splicer);
      } else {
        goto use_bread;
      }
    }
  }
model_loaded:;
  VCALL(splicer->animated_model, MODEL_SET_SCALE)(splicer->animated_model, 0, 0, 0);
  VCALL(splicer->animated_model, MODEL_SET_ROTATION)(splicer->animated_model, 0, 0, 0);
  axis.y = 0;
  axis.x = 0x10000;
  axis.z = 0;
  AnimatedModel_SetRight(splicer->animated_model, &axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  AnimatedModel_SetForward(splicer->animated_model, &axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  AnimatedModel_SetUp(splicer->animated_model, &axis);
  loaded_model = splicer->animated_model;
  splicer->unknown_68 = (int)&loaded_model->position;
  splicer->unknown_70 = (int)&loaded_model->forward;
  splicer->unknown_6c = (int)&loaded_model->right;
  hit_box = Model_Create(NULL, GetApp()->game->engine);
  splicer->model = hit_box;
  Model_Load((ModelView *)hit_box, "box_nitro_splicer.m3d");
  AnimatedModel_AttachToBone(splicer->animated_model, AnimatedModel_GetBone(splicer->animated_model, 0),
                             (Attachment *)splicer->model, 10);
  NitroSplicer_LoadAnimations((Splicer3 *)splicer);
  NitroSplicer_SetState((NitroSplicer *)splicer, 0);
  level_kind = splicer->kind;
  if (level_kind == 4) {
    splicer_object4 = splicer;
    if (STRCMP(VCALL(splicer_object4, ENTITY_GET_NAME)(splicer_object4), "Splicer_DrGrossman_1") == 0) {
      NitroSplicer_SetState((NitroSplicer *)splicer, 21);
    }
    splicer->unknown_2e0 = 200;
  }
}

void NitroSplicer_LoadAnimations(Splicer3 *splicer) {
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
      copy = String_TextLength((String *)&name, file_name);
      if (String_Allocate((String *)&name, (int)copy) != NULL) {
        name.length->length = (int)copy;
        String_CopyChars((String *)&name, file_name);
      }
      if (!1) {
        operator_delete_array((int)file_name);
      }
      AnimatedModel_AddAnimationName(splicer->animated_model, (String *)&name);
      buffer = name.length;
      FREE(buffer);
    }
    index = (index + 1) & 255;
  } while (index < 13);
}

Enemy *NitroSplicer_PlayDeathCry(Enemy *splicer) {
  BrewHelpers *helpers;
  App *app;
  App *app2;
  App *app3;
  App *app4;

  helpers = GET_HELPER();
  switch (splicer->unknown_392) {
  case 4:
    app = helpers->GetAppInstance();
    VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 40);
    break;
  case 1:
    app4 = helpers->GetAppInstance();
    VCALL(app4->game->sound, SOUND_PLAY)(app4->game->sound, 37);
    break;
  case 2:
    app3 = helpers->GetAppInstance();
    VCALL(app3->game->sound, SOUND_PLAY)(app3->game->sound, 39);
    break;
  case 3:
    app2 = helpers->GetAppInstance();
    VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 38);
    break;
  }
  return AnimatedModel_PlayAnimationSlot(splicer->model, 6, 0);
}

int NitroSplicer_Render(NitroSplicer *splicer) {
  BrewHelpers *helpers;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;

  if (splicer->is_active_2 == 0) {
    return splicer->is_active_2;
  }
  helpers = GET_HELPER();
  if (splicer->is_corpse != 0) {
    app = helpers->GetAppInstance();
    VCALL(app->game->renderer, RENDERER_DRAW_MODEL)(app->game->renderer, splicer->corpse_model, 1);
  } else {
    app2 = helpers->GetAppInstance();
    VCALL(app2->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app2->game->renderer, splicer->model, 1);
    app3 = GetApp();
    VCALL(app3->game->renderer, RENDERER_DRAW_MODEL)(app3->game->renderer, splicer->harvest_timer, 1);
    VCALL(splicer->grenade, ENTITY_RENDER)(splicer->grenade);
    VCALL(splicer->variant, ENTITY_RENDER)(splicer->variant);
    if (splicer->extra_model != NULL) {
      app4 = GetApp();
      VCALL(app4->game->renderer, RENDERER_DRAW_MODEL)(app4->game->renderer, splicer->extra_model, 1);
    }
    if (splicer->has_drop != 0) {
      app5 = GetApp();
      VCALL(app5->game->renderer, RENDERER_DRAW_MODEL)(app5->game->renderer, splicer->drop_model, 1);
    }
  }
  return 1;
}

int NitroSplicer_Reset(NitroSplicer *splicer) {
  Vec3 position;
  int variant;
  Vec3 *waypoints;
  NitroSplicer *named_splicer;
  NitroSplicer *other_splicer;

  variant = splicer->variant_2;
  if (variant == 4) {
    named_splicer = splicer;
    if (STRCMP(VCALL(named_splicer, ENTITY_GET_NAME)(named_splicer), "Splicer_DrGrossman_1") == 0) {
      position.x = 0;
      position.y = 0;
      position.z = 0;
      Entity_SetPosition((EntityPosition *)splicer, &position);
    } else {
      goto normal_reset;
    }
  } else {
  normal_reset:;
    other_splicer = splicer;
    if (STRCMP(VCALL(other_splicer, ENTITY_GET_NAME)(other_splicer), "Splicer_Bread_3") != 0 ||
        GetApp()->game->level_number != 3) {
      if (splicer->waypoint_count_2 >= 3) {
        waypoints = splicer->waypoints;
        Entity_SetPosition((EntityPosition *)splicer, waypoints);
      }
      splicer->current_waypoint = 0;
      splicer->shot_cooldown = 0;
      splicer->attack_cooldown = 0;
      NitroStateMachine_ForceState(splicer->kind, 0);
    }
  }
  return 0;
}

NitroSplicer *NitroSplicer_SetState(NitroSplicer *splicer, int state_id) {
  if (state_id < 22) {
    return NitroStateMachine_ForceState(splicer->kind, state_id);
  }
  return splicer;
}

int NitroSplicer_ShowBurnedBody(Enemy *splicer) {
  AnimatedModel *model;
  char *texture_name;

  AnimatedModel_PlayAnimationSlot(splicer->model, 7, 0);
  if (splicer->is_charred == NULL) {
    splicer->is_charred = (char *)1;
    switch (splicer->unknown_392) {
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
    AnimatedModel_SetTexture(model, texture_name);
  }
  splicer->unknown_396 = 0;
  splicer->unknown_398 = 0;
  return 0;
}

int NitroSplicer_StopElectrified(Enemy *splicer) {
  splicer->variant_2 = (Grenade *)20;
  if (splicer->is_in_hazard != 0) {
    splicer->grenade = NULL;
  }
  (*GetApp()->game->level->effects->splicer_shocks)->time_left = 0;
  splicer->unknown_324 = 255;
  return 1;
}

int NitroSplicer_Update(NitroSplicer *splicer, Engine *engine) {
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
  MethodOffsets *methods;
  int animate_offset;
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

  if (splicer->is_active_2 == 0) {
    return 0;
  }
  splicer->is_active = Game_IsEntityInWater(GetApp()->game, (EntityView4 *)splicer);
  variant = splicer->variant_2;
  if (variant == 4) {
    first_splicer = splicer;
    if (STRCMP(VCALL(first_splicer, ENTITY_GET_NAME)(first_splicer), "Splicer_DrGrossman_1") == 0) {
      splicer->is_active = 1;
    }
  }
  if (splicer->is_corpse != 0) {
    if (splicer->loot_count == 0) {
      splicer->is_solid = 0;
    }
  } else {
    if (splicer->is_active != 0 || splicer->is_dead == 0) {
    next_step:;
      Entity_UpdateModelVisibility((Entity *)splicer);
      VCALL(splicer->grenade, ENTITY_UPDATE)(splicer->grenade, 0);
      VCALL(splicer->variant, ENTITY_UPDATE)(splicer->variant, 0);
      own_variant = splicer->variant_2;
      if (own_variant == 4) {
        fifth_splicer = splicer;
        if (STRCMP(VCALL(fifth_splicer, ENTITY_GET_NAME)(fifth_splicer), "Splicer_DrGrossman_1") == 0 &&
            AnimatedModel_GetAnimationSlot(splicer->model) != 11) {
          AnimatedModel_PlayAnimationSlot(splicer->model, 11, 1);
        }
      }
      sixth_splicer = splicer;
      VCALL(sixth_splicer, ENTITY_UPDATE_FLOOR_HEIGHT)(sixth_splicer);
      if (splicer->patience <= 0) {
        splicer->is_dying = 1;
        splicer->patience = 0;
        machine = splicer->kind;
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
      if (splicer->is_triggered != 0) {
        sector_number = *(signed char *)&splicer->sector_index;
        if (sector_number != -1 && GetApp()->game->level->frame % 10 == 0) {
          for (i = 0;
               *(unsigned int *)&(sector_entry = (SectorSlot *)&GetApp()->game->sectors.items[splicer->sector_index])
                    ->sector->entities_2.count > i;
               i = (i + 1) & 255) {
            item_sector = (SectorSlot *)&GetApp()->game->sectors.items[splicer->sector_index];
            item = (Match *)&item_sector->sector->entities_2.items[i];
            entity = item->entity;
            if (entity->type == 28) {
              Vec3_Copy(&old_position, (Vec3 *)splicer->position);
              old_position.y -= 0x10000;
              if (entity->is_triggered == 0 &&
                  Bounds_ContainsPoint((Bounds2 *)((int)entity + 320), &old_position) != 0) {
                dispatcher = GetApp()->game->dispatcher;
                point.x = splicer->position;
                SendEntityEvent(dispatcher, (Entity *)splicer, entity, 0, 54, (char *)point.x);
              }
            }
          }
        }
      }
      if (splicer->throw_cooldown > 0) {
        splicer->throw_cooldown--;
      }
      if (splicer->dodge_cooldown > 0) {
        splicer->dodge_cooldown--;
      }
      if (splicer->attack_cooldown > 0) {
        splicer->attack_cooldown--;
      }
      if (splicer->burn_cooldown > 0) {
        splicer->burn_cooldown--;
      }
      animate_function = splicer->model->methods->unknown_14 + (int)splicer->model->methods;
      if (splicer->is_dead == 0) {
        ((Function)animate_function)(splicer->model, 0, 1);
        VCALL(splicer->harvest_timer, MODEL_UPDATE)(splicer->harvest_timer, 0, 1);
      } else {
        ((Function)animate_function)(splicer->model, 0, 1);
        VCALL(splicer->harvest_timer, MODEL_UPDATE)(splicer->harvest_timer, 0, 1);
        if (GetApp()->game->level->state != 5 &&
            Player_IsFacingTarget((PlayerView3 *)splicer->player_3, (Target2 *)splicer) != 0) {
          splicer->player_3->nitro_splicer = splicer;
          Level_ChangeState(GetApp()->game->level, 5, 10);
        }
      }
      if (splicer->extra_model != NULL) {
        methods = splicer->extra_model->methods;
        animate_offset = methods->animate_offset;
        ((Function)(animate_offset + (int)methods))(splicer->extra_model, 0, 1);
      }
      if (splicer->has_drop != 0) {
        if (splicer->loot_count == 0) {
          splicer->has_drop = 0;
        } else if (splicer->drop_model != NULL) {
          Vec3_Copy((Vec3 *)&splicer->drop_model->position, (Vec3 *)&splicer->model->position);
          y_address = &splicer->drop_model->position_y;
          *y_address += 0x20000;
          drop = splicer->drop_model;
          scale_y = (int)splicer->model->scale_y;
          scale_z = (int)splicer->model->scale_z;
          drop->scale_x = (int)splicer->model->scale_x;
          drop->scale_y = scale_y;
          drop->scale_z = scale_z;
          VCALL(splicer->drop_model, MODEL_SET_ROTATION)(splicer->drop_model, splicer->model->yaw,
                                                         splicer->model->pitch, splicer->model->roll);
          VCALL(splicer->drop_model, MODEL_UPDATE)(splicer->drop_model, 0, 1);
        }
      }
      seventh_splicer = splicer;
      VCALL(seventh_splicer, ENTITY_GET_POSITION)(&old_position, seventh_splicer);
      if (splicer->is_solid != 0) {
        NitroStateMachine_Update(splicer->kind, engine);
      }
      eighth_splicer = splicer;
      VCALL(eighth_splicer, ENTITY_GET_POSITION)(&point, eighth_splicer);
      if (Vec3_Equals(&old_position, &point) == 0) {
        boss_flag = splicer->respawns;
        if (boss_flag == 0) {
          has_moved = 1;
          goto next_step_2;
        }
      }
      has_moved = 0;
    next_step_2:;
      if (has_moved == 0) {
        splicer->is_moving = 0;
      } else {
        Steinman_SetPreviousPosition((Steinman *)splicer, &old_position);
        splicer->is_moving = 1;
        if (*(unsigned int *)&GetApp()->game->sectors.count > splicer->sector_index) {
          own_sector = (SectorSlot *)&GetApp()->game->sectors.items[splicer->sector_index];
          Sector_OpenDoorsFor(own_sector->sector, (Visitor *)splicer);
        }
      }
      ninth_splicer = splicer;
      VCALL(ninth_splicer, ENTITY_GET_POSITION)(&point, ninth_splicer);
      if (Vec3_Equals(&old_position, &point) == 0) {
        boss_flag_again = splicer->respawns;
        if (boss_flag_again == 0) {
          has_moved_again = 1;
          goto next_step_3;
        }
      }
      has_moved_again = 0;
    next_step_3:;
      if (has_moved_again == 0) {
        splicer->is_moving = 0;
      } else {
        Steinman_SetPreviousPosition((Steinman *)splicer, &old_position);
        splicer->is_moving = 1;
      }
      if (splicer->is_dead == 0) {
        NitroSplicer_CheckStillTargeted(splicer);
      }
      return 1;
    }
    second_splicer = splicer;
    if (STRCMP(VCALL(second_splicer, ENTITY_GET_NAME)(second_splicer), "Splicer_Bread_2") != 0) {
      third_splicer = splicer;
      if (STRCMP(VCALL(third_splicer, ENTITY_GET_NAME)(third_splicer), "Splicer_Bread_3") != 0) {
        fourth_splicer = splicer;
        if (STRCMP(VCALL(fourth_splicer, ENTITY_GET_NAME)(fourth_splicer), "Splicer_Bread_4") != 0) {
          goto next_step_4;
        }
      }
    }
    GetApp();
    if (GetApp()->game->level_number == 5) {
      goto next_step;
    }
  next_step_4:;
    if (splicer->is_corpse != 0) {
      goto next_step;
    }
    box = Model_Create(NULL, GetApp()->game->engine);
    splicer->corpse_model = box;
    Model_Load((ModelView *)box, "lock_box.m3d");
    Vec3_Copy((Vec3 *)&splicer->corpse_model->position, (Vec3 *)splicer->position);
    VCALL(splicer->corpse_model, MODEL_UPDATE)(splicer->corpse_model, 0, 1);
    splicer->is_corpse = 1;
  }
  return 0;
}

int NitroSplicer_UpdateAim(Entity *splicer) {
  signed char is_patrol_done;
  int next_state;

  if (splicer->is_alerted == 0 && Enemy_IsTargetInSight((int)splicer) != 0 && GetApp()->game->level->frame % 5 == 0) {
    Entity_Alert(splicer);
  }
  if (splicer->unknown_394 <= 0) {
    is_patrol_done = splicer->patrol_point_count == 3;
    if (splicer->patrol_point_count >= 3) {
      is_patrol_done = splicer->unknown_3b0 == 0;
    }
    if (is_patrol_done) {
      if (splicer->is_alerted == 0) {
        next_state = 1;
      } else {
        next_state = 4;
      }
      NitroSplicer_SetState((NitroSplicer *)splicer, next_state);
    } else {
      goto check_distance;
    }
  } else {
  check_distance:;
    if ((int)CollisionWorld_GetDistance(GetApp()->game->level->collision, splicer->position,
                                        (Vec3 *)splicer->target->unknown_68) >= 0x3c0000 ||
        splicer->unknown_3b0 != 0) {
      return 1;
    }
    next_state = 9;
    NitroSplicer_SetState((NitroSplicer *)splicer, next_state);
  }
  return 1;
}

int NitroSplicer_UpdateEntrance(NitroSplicer *splicer) {
  unsigned short timer;

  timer = splicer->wait_timer;
  splicer->wait_timer = timer + 1;
  if ((short)(timer + 1) > 30) {
    AnimatedModel_MoveForward(splicer->model, 0x30000);
    if (NitroSplicer_ArriveAtWaypoint(splicer) != 0) {
      NitroSplicer_SetState(splicer, 0);
    }
  }
  return 1;
}

void NitroSplicer_UpdateFloorHeight(NitroSplicer *splicer) {
  splicer->floor_height = (int)splicer->model->position_y - 0x30000;
}

int NitroSplicer_UpdateRun(Enemy *splicer) {
  AnimatedModel_MoveForward(splicer->model, 0x30000);
  return 1;
}

int NitroSplicer_UpdateThrow(Enemy *splicer) {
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
  Enemy *object;

  object = splicer;
  VCALL(object, ENTITY_GET_POSITION)(&vector, object);
  Vec3_Copy(&from, &vector);
  from.y += splicer->height;
  SceneNode_GetFacing(&vector, (Node3 *)splicer);
  facing_z = vector.z;
  from.x += (3072 * (vector.x >> 6) >> 10) * 64;
  from.z += (3072 * (facing_z >> 6) >> 10) * 64;
  VCALL(splicer->player_3, ENTITY_GET_POSITION)(scratch, splicer->player_3);
  Vec3_Copy(&aim_point, (Vec3 *)scratch);
  aim_point.y += splicer->player_3->height;
  Vec3_Subtract((Vec3 *)scratch, &aim_point, &from);
  Vec3_Copy(&direction, (Vec3 *)scratch);
  Vec3_Normalize(&direction);
  if (AnimatedModel_GetCurrentFrame(splicer->model, 1, 0) == 5) {
    app = GetApp();
    VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 16);
    if (splicer->respawns != 0) {
      fuse = 70;
    } else {
      fuse = 100;
    }
    AT(short, splicer, 718) = fuse;
    grenade = splicer->grenade;
    if (grenade->is_held != 0) {
      grenade = splicer->variant_2;
      is_second_flying = grenade->is_held;
      if (is_second_flying != 0) {
        return 0;
      }
    }
    Grenade_Throw(grenade, &from, &direction, (Entity *)splicer, 10);
  }
  return 0;
}

Quad *NitroSplicer_Destroy(NitroSplicer *splicer, int free_memory) {
  unsigned int index;
  Slot20 *slot;
  DoomedState *state;
  Quad *result;
  DoomedState *doomed_state;

  splicer->methods = (int)NitroSplicer_methods;
  if (splicer->grenade != NULL) {
    VCALL(splicer->grenade, ENTITY_DESTROY)(splicer->grenade, 1);
    splicer->grenade = NULL;
  }
  if (splicer->variant != NULL) {
    VCALL(splicer->variant, ENTITY_DESTROY)(splicer->variant, 1);
    splicer->variant = NULL;
  }
  if (splicer->kind != NULL) {
    VCALL(splicer->kind, OBJECT_DESTROY)(splicer->kind, 1);
    splicer->kind = NULL;
  }
  if (splicer->corpse_model != NULL) {
    VCALL(splicer->corpse_model, MODEL_DESTROY)(splicer->corpse_model, 1);
    splicer->corpse_model = NULL;
  }
  if (splicer->drop_model != NULL) {
    VCALL(splicer->drop_model, MODEL_DESTROY)(splicer->drop_model, 1);
    splicer->drop_model = NULL;
  }
  index = 0;
  do {
    slot = (Slot20 *)((int)splicer + index * 4);
    state = slot->doomed_state;
    if (state != NULL) {
      doomed_state = state;
      VCALL(doomed_state, OBJECT_DESTROY)(doomed_state, 1);
      slot->doomed_state = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 22);
  *(int *)&splicer->waypoint_count_2 = 0;
  result = AnimatedEntity_Destroy((EntityView *)splicer, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)splicer);
  }
  return result;
}

LeadheadSplicer *LeadheadSplicer_Create(LeadheadSplicer *splicer, char *name) {
  Vec3 no_offset;
  Vec3 *aim_offset;
  StateMachine **slots;
  LeadheadStateMachine *machine;
  DoomedState *state;
  unsigned int index;
  StateMachine *state_zero;
  StateSix *state_six;
  StateMachine *state_one;
  StateMachine *state_five;
  StateSeven *state_seven;
  StateFour *state_four;
  StateNine *state_nine;
  StateMachine *state_ten;
  StateMachine *state_eleven;
  StateTwelve *state_twelve;
  StateMachine *state_thirteen;
  StateMachine *state_two;
  StateThree *state_three;
  int *delay;

  if (splicer == NULL) {
    splicer = (LeadheadSplicer *)operator_new(928);
    if (splicer == NULL) {
      splicer = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    AnimatedEntity_Create((EntityView *)splicer, name);
    splicer->look_target = splicer;
    splicer->unknown_23c = 0;
    splicer->unknown_26c = 0;
    splicer->methods = (int)LeadheadSplicer_methods;
    splicer->radius = (char *)0x70000;
    aim_offset = &splicer->grenade;
    splicer->player = Game_FindEntityByName(GetApp()->game, "player");
    Entity_SetType((EntityView5 *)splicer, 16);
    slots = &splicer->state_machine;
    machine = (LeadheadStateMachine *)operator_new(20);
    if (machine != NULL) {
      machine->unknown_0 = (int)table_17;
      machine->leadhead_splicer = splicer;
      machine->current_state = NULL;
      machine->slots = (int)slots;
      machine->leadhead_state = NULL;
    }
    splicer->kind = machine;
    index = 0;
    do {
      state = (DoomedState *)operator_new(188);
      if (state != NULL) {
        state->unknown_0 = (int)table_13;
        state->state_id = (signed char)index;
        state->owner = (Steinman *)splicer;
        state->transition_count = 0;
      }
      *(int *)((int)splicer + index * 4 + 628) = (int)state;
      index = (index + 1) & 255;
    } while (index < 14);
    state_zero = splicer->state_machine;
    state_zero->current_state = (LittleSister *)LeadheadSplicer_EnterFlee;
    state_zero->previous_state = (LittleSister *)LeadheadSplicer_UpdateFlee;
    state_zero->states = (LittleSister **)LeadheadSplicer_LeaveState;
    state_six = splicer->state_six;
    state_six->enter = (int)LeadheadSplicer_EnterNothing;
    state_six->update = (int)LeadheadSplicer_UpdateStrafeShoot;
    state_six->exit = (int)LeadheadSplicer_LeaveState;
    state_one = splicer->state_machine_2;
    state_one->current_state = (LittleSister *)LeadheadSplicer_EnterIdleState;
    state_one->previous_state = (LittleSister *)LeadheadSplicer_UpdateWait;
    state_one->states = (LittleSister **)LeadheadSplicer_LeaveState;
    state_five = splicer->state_machine_4;
    state_five->current_state = (LittleSister *)Splicer_PlayThrowAnimation;
    state_five->previous_state = (LittleSister *)LeadheadSplicer_UpdateAim;
    state_five->states = (LittleSister **)LeadheadSplicer_LeaveState;
    state_seven = splicer->state_seven;
    state_seven->enter = (int)LeadheadSplicer_EnterShootOnce;
    state_seven->update = (int)LeadheadSplicer_UpdateShootOnce;
    state_seven->exit = (int)LeadheadSplicer_LeaveState;
    state_four = splicer->state_four;
    state_four->enter = (int)LeadheadSplicer_ChooseRetreat;
    state_four->update = (int)LeadheadSplicer_UpdateKeepDistance;
    state_four->exit = (int)LeadheadSplicer_LeaveState;
    state_nine = splicer->state_nine;
    state_nine->enter = (int)NitroSplicer_Electrocute;
    state_nine->update = (int)Player_TickAttackCooldown;
    state_nine->exit = (int)LeadheadSplicer_LeaveShocked;
    state_ten = splicer->state_machine_5;
    state_ten->current_state = (LittleSister *)LeadheadSplicer_HoldShootAnimation;
    state_ten->previous_state = (LittleSister *)LeadheadSplicer_LeaveState;
    state_ten->states = (LittleSister **)LeadheadSplicer_LeaveState;
    state_eleven = splicer->state_machine_6;
    state_eleven->current_state = (LittleSister *)Trigger_Activate;
    state_eleven->previous_state = (LittleSister *)LeadheadSplicer_LeaveState;
    state_eleven->states = (LittleSister **)LeadheadSplicer_LeaveState;
    state_twelve = splicer->state_twelve;
    state_twelve->enter = (int)Enemy_Electrocute;
    state_twelve->update = (int)LeadheadSplicer_UpdateBurning;
    state_twelve->exit = (int)LeadheadSplicer_LeaveBurning;
    state_thirteen = splicer->state_machine_7;
    state_thirteen->current_state = (LittleSister *)LeadheadSplicer_StayInState;
    state_thirteen->previous_state = (LittleSister *)LeadheadSplicer_UpdateSidestep;
    state_thirteen->states = (LittleSister **)LeadheadSplicer_LeaveNothing;
    state_two = splicer->state_machine_3;
    state_two->current_state = (LittleSister *)Enemy_FollowPathToTarget;
    state_two->previous_state = (LittleSister *)LeadheadSplicer_UpdateChase;
    state_two->states = (LittleSister **)LeadheadSplicer_LeaveState;
    state_three = splicer->state_three;
    state_three->enter = (int)LeadheadSplicer_BackAway;
    state_three->update = (int)LeadheadSplicer_UpdateBackAway;
    state_three->exit = (int)LeadheadSplicer_LeaveState;
    PairList_Append(splicer->state_machine_7, (int)LeadheadSplicer_HasTargetChanged, splicer->state_machine);
    PairList_Append(splicer->state_machine_2, (int)SecurityCamera_CanSeePlayer, splicer->state_machine_4);
    PairList_Append(splicer->state_machine, (int)Enemy_ArriveAtWaypoint, splicer->state_machine);
    PairList_Append(splicer->state_machine, (int)SecurityCamera_CanSeePlayer, splicer->state_machine_4);
    PairList_Append(splicer->state_machine_3, (int)Enemy_CanSeePlayer2, splicer->state_machine_4);
    PairList_Append(splicer->state_machine_5, (int)LeadheadSplicer_IsOnLastFrame, splicer->state_machine_6);
    splicer->current_waypoint = 0;
    splicer->vent = 1;
    splicer->distance_to_target_2 = 2000;
    splicer->player_2 = 150;
    splicer->is_solid = 1;
    delay = &splicer->distance_to_target;
    *delay = 30;
    splicer->sidestep_count = 0;
    splicer->has_announced = 0;
    splicer->waypoints_passed = 0;
    splicer->aim_target = NULL;
    splicer->unknown_2f0 = 0;
    splicer->wait_timer = 0;
    splicer->move_choice = 0;
    splicer->unknown_2de = 0;
    splicer->is_in_hazard = 0;
    splicer->unknown_12c = 65535;
    splicer->patrol_reverse = 0;
    splicer->grab_timer = 0;
    no_offset.x = -1;
    no_offset.y = -1;
    no_offset.z = -1;
    Vec3_Copy(aim_offset, &no_offset);
    splicer->shot_cooldown = 0;
    splicer->back_steps = 0;
    splicer->aim_target = splicer->player;
    splicer->is_corpse = 0;
  }
  return splicer;
}

int LeadheadSplicer_BackAway(Entity *splicer) {
  Vec3 destination;
  Vec3 facing;
  CollisionWorld *collision;
  TraceHit *hit;

  Vec3_Copy(&destination, splicer->position);
  Entity_GetFacing(&facing, splicer);
  destination.x -= (9216 * (facing.x >> 6) >> 10) * 64;
  Entity_GetFacing(&facing, splicer);
  destination.z -= (9216 * (facing.z >> 6) >> 10) * 64;
  collision = GetApp()->game->level->collision;
  facing.x = 5;
  hit = CollisionWorld_TraceSight(collision, splicer->position, &destination, splicer, facing.x);
  if (hit->kind == 0 || hit->kind == 3) {
    if (AT(int, splicer->model, 1264) != 4) {
      AnimatedModel_PlayAnimationSlot(splicer->model, 4, 1);
    }
  } else {
    LeadheadSplicer_SetState((LeadheadSplicer *)splicer, 5);
    splicer->unknown_328 = 0;
  }
  return 1;
}

void LeadheadSplicer_CheckStillTargeted(LeadheadSplicer *splicer) {
  Vec3 to_enemy;
  Vec3 facing;
  Vec3 player_position;
  int is_dead;
  LeadheadSplicer *object;

  if ((int)splicer->player->last_hit_target == (int)splicer) {
    object = splicer;
    VCALL(object, ENTITY_GET_POSITION)(&facing, object);
    VCALL(splicer->player, ENTITY_GET_POSITION)(&player_position, splicer->player);
    Vec3_Subtract(&to_enemy, &facing, &player_position);
    to_enemy.x >>= 8;
    to_enemy.z >>= 8;
    Entity_GetFacing(&facing, splicer->player);
    to_enemy.y = 0;
    facing.y = 0;
    Vec3_Normalize(&to_enemy);
    Vec3_Normalize(&facing);
    if ((int)ArcCos((int)Vec3_Dot(&to_enemy, &facing)) >> 16 <= 30) {
      is_dead = splicer->is_dead;
      if (is_dead == 0) {
        return;
      }
    }
    splicer->player->last_hit_target = NULL;
    return;
  }
}

int LeadheadSplicer_ChooseRetreat(Entity *splicer) {
  Vec3 destination;
  Vec3 facing;
  TraceHit *hit;
  int next_state;

  if (splicer->unknown_310 >= 0x280000) {
    next_state = 2;
  } else if (splicer->unknown_328 < 4) {
    Vec3_Copy(&destination, splicer->position);
    Entity_GetFacing(&facing, splicer);
    destination.x -= (10240 * (facing.x >> 6) >> 10) * 64;
    Entity_GetFacing(&facing, splicer);
    destination.z -= (10240 * (facing.z >> 6) >> 10) * 64;
    hit = CollisionWorld_TraceSight(GetApp()->game->level->collision, splicer->position, &destination, splicer, 5);
    if (hit->kind == 0 || hit->kind == 3) {
      next_state = 3;
    } else {
      splicer->unknown_328 = 0;
      splicer->unknown_2e0 = 0;
      next_state = 6;
    }
  } else {
    splicer->unknown_2e0 = 0;
    next_state = 6;
  }
  LeadheadSplicer_SetState((LeadheadSplicer *)splicer, next_state);
  return 1;
}

int LeadheadSplicer_DistanceFromTarget(LeadheadSplicer *splicer, Vec3 *point) {
  Vec3 from;
  Difference2 difference;
  Vec3 target_position;
  int distance_squared;
  long long z_squared;
  long long x_squared;

  from.x = point->x;
  from.y = point->y;
  from.z = point->z;
  if (splicer->aim_target == NULL) {
    splicer->aim_target = splicer->player;
  }
  VCALL(splicer->aim_target, ENTITY_GET_POSITION)(&target_position, splicer->aim_target);
  Vec3_Subtract((Vec3 *)&difference, &target_position, &from);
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
    LeadheadSplicer_SetState(splicer, 1);
  } else {
    if (AT(int, splicer->model, 1264) != 6) {
      AnimatedModel_PlayAnimationSlot(splicer->model, 6, 1);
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
      waypoints = (Vec3 *)splicer->patrol_path.items;
      if (AbsInt(splicer->vent - splicer->current_waypoint) != 1) {
        index = splicer->current_waypoint;
      } else {
        index = splicer->vent;
      }
      Vec3_Subtract((Vec3 *)difference, &waypoints[index], (Vec3 *)&splicer->model->position);
      Vec3_Copy(direction, (Vec3 *)difference);
    }
    Vec3_Normalize(direction);
    AnimatedModel_FaceDirection(splicer->model, direction);
  }
  return 1;
}

int LeadheadSplicer_EnterIdleState(Splicer14 *splicer) {
  AnimatedModel_PlayAnimationSlot(splicer->animated_model, 0, 1);
  splicer->unknown_2fc = 0;
  return 1;
}

int LeadheadSplicer_EnterShootOnce(Enemy *splicer) {
  if (AT(int, splicer->model, 1264) != 5) {
    AnimatedModel_PlayAnimationSlot(splicer->model, 5, 1);
  }
  return 1;
}

int LeadheadSplicer_HandleMessage(BigDaddy *splicer, EntityMessage *event) {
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
  BigDaddy *named_splicer;
  BigDaddy *woken_splicer;

  if (AT(int, splicer, 560) != 0) {
    return 0;
  }
  event_type = event->kind;
  if (event_type != 18) {
    if (event_type <= 18) {
      switch (event_type) {
      case 17:
        if (AT(unsigned char, splicer, 924) == 1) {
          return 0;
        }
        is_active = splicer->is_active_2;
        if (is_active == 0 || AT(int, splicer, 140) != 0) {
          return 0;
        }
        sender = event->sender;
        AT(int, splicer, 748) = (int)sender;
        if (sender == NULL) {
          return 0;
        }
        splicer->sidestep_count = 1;
        switch (event->sender->type) {
        case 32:
          splicer->sidestep_count = 0;
          owner = event->sender->found_target;
          splicer->target = owner;
          AT(int, splicer, 748) = (int)owner;
        case 2:
          splicer->sidestep_count = 0;
          splicer->target = event->sender;
          AT(int, splicer, 752) = 1;
        case 4:
        case 6:
          AT(int, splicer, 748) = (int)event->sender;
          boss_damage = event->data->amount;
          if (splicer->is_stunned != 0) {
            boss_damage = (short)(GetApp()->game->level->values->stunned_damage_multiplier * boss_damage);
          }
          AT(int, splicer, 712) -= boss_damage;
          if (AT(unsigned char, AT(int, AT(int, splicer, 624), 8), 184) != 5) {
            LeadheadSplicer_SetState((LeadheadSplicer *)splicer, 5);
          }
          if (AT(int, splicer, 712) <= 0) {
            splicer->waypoints_passed.x = 0;
            AT(int, splicer, 712) = 0;
            state = 10;
            LeadheadSplicer_SetState((LeadheadSplicer *)splicer, state);
          }
          break;
        default:
          AT(int, splicer, 752) = 0;
          damage = event->data->amount;
          if (splicer->is_stunned != 0) {
            damage = (short)(GetApp()->game->level->values->stunned_damage_multiplier * damage);
          }
          AT(int, splicer, 712) -= damage;
          if (event->sender->type == 0) {
            AT(int, AT(int, splicer, 700), 1032) = (int)splicer;
          }
          if (damage < 30 && AT(unsigned char, splicer, 734) < 5) {
            AT(unsigned char, splicer, 734) = (signed char)(AT(unsigned char, splicer, 734) + 1);
          } else {
            AT(unsigned char, splicer, 734) = 0;
          }
          if (GetApp()->game->level->values->unknown_20 < damage) {
            AT(short, splicer, 736) = 0;
          }
          if (AT(int, splicer, 712) <= 0) {
            AT(int, splicer, 712) = 0;
            LeadheadSplicer_SetState((LeadheadSplicer *)splicer, 10);
          }
          if (splicer->is_stunned != 0 || AT(unsigned char, AT(int, AT(int, splicer, 624), 8), 184) == 5) {
            return 0;
          }
          state = 5;
          LeadheadSplicer_SetState((LeadheadSplicer *)splicer, state);
          break;
        }
        break;
      case 2:
        sender_type = *(signed char *)&event->sender->type;
        helpers = GET_HELPER();
        if (sender_type != 14) {
          if (sender_type <= 14) {
            switch (sender_type) {
            case 2:
              if (event->sender->is_dead != NULL || helpers->GetAppInstance()->game->level_number == 1) {
                if (Enemy_CheckTargetAhead((Enemy4 *)splicer, event->sender, splicer->radius + event->sender->radius) !=
                    0) {
                  return 0;
                }
              }
              Entity_GetPreviousPosition(&point, (Entity *)splicer);
              Vec3_Copy((Vec3 *)&splicer->model->position, &point);
            default:
            step_back:;
              LeadheadSplicer_StepAroundObstacle((LeadheadSplicer *)splicer);
              break;
            case 0:
              Entity_GetPreviousPosition(&point, (Entity *)splicer);
              Vec3_Copy((Vec3 *)&splicer->model->position, &point);
              goto step_back;
            }
          } else {
            switch (sender_type) {
            case 16:
              if (AT(unsigned char, splicer, 924) == 1) {
                return 0;
              }
              Entity_GetPreviousPosition(&point, (Entity *)splicer);
              Vec3_Copy((Vec3 *)&splicer->model->position, &point);
              goto step_back;
            case 15:
              if ((event->sender->is_dead != NULL || helpers->GetAppInstance()->game->level_number == 1) &&
                  Enemy_CheckTargetAhead((Enemy4 *)splicer, event->sender, splicer->radius + event->sender->radius) !=
                      0) {
                return 0;
              }
              Entity_GetPreviousPosition(&point, (Entity *)splicer);
              Vec3_Copy((Vec3 *)&splicer->model->position, &point);
            default:
              goto step_back;
            }
          }
        } else {
          if (event->sender->is_dead != NULL || helpers->GetAppInstance()->game->level_number == 1) {
            if (Enemy_CheckTargetAhead((Enemy4 *)splicer, event->sender, splicer->radius + event->sender->radius) !=
                0) {
              return 0;
            }
            Entity_GetPreviousPosition(&point, (Entity *)splicer);
            Vec3_Copy((Vec3 *)&splicer->model->position, &point);
            goto step_back;
          }
          Entity_GetPreviousPosition(&point, (Entity *)splicer);
          Vec3_Copy((Vec3 *)&splicer->model->position, &point);
          goto step_back;
        }
        break;
      case 1:
        if (AT(unsigned char, splicer, 924) != 0) {
          return 0;
        }
        if (splicer->is_active_2 != 0) {
          contact = event->data;
          new_y = contact->contact_point.y + 0x10000;
          splicer->model->position_y = (char *)new_y;
        }
        break;
      case 3:
        if (AT(unsigned char, splicer, 924) != 0 || splicer->is_active_2 == 0) {
          return 0;
        }
        new_y = splicer->floor_height;
        splicer->model->position_y = (char *)new_y;
        break;
      }
    } else {
      switch (event_type) {
      case 54:
        if (splicer->is_active_2 == 0) {
          return 0;
        }
        if (event->sender->type == 0) {
          AT(int, AT(int, splicer, 700), 1032) = (int)splicer;
        }
        splicer->sidestep_count = 1;
        burned_health = AT(int, splicer, 712) - event->data->amount;
        AT(int, splicer, 712) = burned_health;
        if (burned_health == 0 || burned_health < 0) {
          AT(int, splicer, 712) = 0;
          burn_state = 10;
          LeadheadSplicer_SetState((LeadheadSplicer *)splicer, burn_state);
        } else if (splicer->is_stunned == 0 && AT(unsigned char, AT(int, AT(int, splicer, 624), 8), 184) != 5) {
          burn_state = 5;
          LeadheadSplicer_SetState((LeadheadSplicer *)splicer, burn_state);
        }
        named_splicer = splicer;
        if (STRCMP(VCALL(named_splicer, ENTITY_GET_NAME)(named_splicer), "Splicer_Bread_8") == 0 &&
            GetApp()->game->level_number == 3) {
          hit_count = splicer->is_provoked + 1;
          splicer->is_provoked = hit_count;
          if (hit_count <= 2) {
            app = GetApp();
            VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 29);
          }
        }
        if (AT(int, splicer, 760) != 0) {
          break;
        }
        AT(int, splicer, 760) = 1;
        switch (AT(unsigned char, splicer, 743)) {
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
        AnimatedModel_SetTexture(model, texture_name);
        break;
      case 30:
        splicer->is_active_2 = 1;
        GetApp();
        GetApp();
        woken_splicer = splicer;
        if (STRCMP(VCALL(woken_splicer, ENTITY_GET_NAME)(woken_splicer), "Splicer_DrGrossman_1") == 0) {
          AT(short, splicer, 740) = 1;
        }
        break;
      case 50:
        if (AT(unsigned char, splicer, 924) == 1) {
          return 0;
        }
        if (AT(unsigned char, AT(int, AT(int, splicer, 624), 8), 184) != 12 &&
            AT(unsigned char, AT(int, AT(int, splicer, 624), 8), 184) != 10) {
          health = AT(int, splicer, 712);
          if (health > 0) {
            AT(int, splicer, 716) = 10;
            LeadheadSplicer_SetState((LeadheadSplicer *)splicer, 12);
            Effects_Add(GetApp()->game->level->effects, 20, &point, 60, (OwnerObject *)splicer);
          }
        }
        splicer->is_stunned = 1;
        break;
      }
    }
  } else {
    if (AT(unsigned char, splicer, 924) == 1) {
      return 0;
    }
    if (event->sender->type == 0) {
      AT(int, AT(int, splicer, 700), 1032) = (int)splicer;
    }
    splicer->sidestep_count = 1;
    if (splicer->is_in_hazard != 0) {
      splicer->is_stunned = 0;
      linked_entity = Game_FindEntityById(GetApp()->game, AT(unsigned short, splicer, 300));
      dispatcher = GetApp()->game->dispatcher;
      point.x = 0;
      SendEntityEvent(dispatcher, (Entity *)splicer, linked_entity, 0, 2, (char *)point.x);
    }
    if (AT(unsigned char, AT(int, AT(int, splicer, 624), 8), 184) == 9 ||
        AT(unsigned char, AT(int, AT(int, splicer, 624), 8), 184) == 12 ||
        AT(unsigned char, AT(int, AT(int, splicer, 624), 8), 184) == 10) {
      return 0;
    }
    shocked_health = AT(int, splicer, 712);
    if (shocked_health <= 0) {
      return 0;
    }
    splicer->sidestep_count = 1;
    AT(int, splicer, 716) = 10;
    LeadheadSplicer_SetState((LeadheadSplicer *)splicer, 9);
    splicer->is_stunned = 1;
  }
  return 0;
}

Enemy *LeadheadSplicer_HoldShootAnimation(Enemy *splicer) {
  Enemy *animation;
  AnimatedModel *model;

  if ((int)splicer->player_2 <= 0) {
    splicer->is_dying = 1;
  }
  animation = (Enemy *)AnimatedModel_GetAnimationSlot(splicer->model);
  if ((int)animation != 3) {
    model = splicer->model;
    return AnimatedModel_PlayAnimationSlot(model, 3, 0);
  }
  return animation;
}

int LeadheadSplicer_IsOnLastFrame(Enemy *splicer) {
  int frame;

  frame = AnimatedModel_GetCurrentFrame(splicer->model, 1, 0);
  if (AnimatedModel_GetFrameCount(splicer->model, 1, 0) == frame + 1) {
    return 1;
  }
  return 0;
}

void LeadheadSplicer_Load(Splicer18 *splicer, int variant, AnyData *weapon_kind) {
  Vec3 axis;
  int variant_number;
  AnimatedModel *model;
  char *model_file;
  AnimatedModel *loaded_model;
  Model *gun_model;

  splicer->animated_model = AnimatedModel_Create(NULL, GetApp()->game->engine);
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  AnimatedModel_SetRight(splicer->animated_model, &axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  AnimatedModel_SetForward(splicer->animated_model, &axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  AnimatedModel_SetUp(splicer->animated_model, &axis);
  variant_number = variant & 255;
  splicer->variant = (signed char)variant;
  if (variant_number != 1) {
    if (variant_number == 2) {
      model = splicer->animated_model;
      model_file = "splicer_bread.m3d";
    } else if (variant_number == 3) {
      model = splicer->animated_model;
      model_file = "ladysmith_splicer_idle.m3d";
    } else if (variant_number == 4) {
      model = splicer->animated_model;
      model_file = "grossman_splicer.m3d";
    } else {
      model = splicer->animated_model;
      model_file = "babyjane_splicer_idle.m3d";
    }
  } else {
    model = splicer->animated_model;
    model_file = "babyjane_splicer_idle.m3d";
  }
  AnimatedModel_Load(model, model_file);
  VCALL(splicer->animated_model, MODEL_SET_SCALE)(splicer->animated_model, 0, 0, 0);
  VCALL(splicer->animated_model, MODEL_SET_ROTATION)(splicer->animated_model, 0, 0, 0);
  axis.y = 0;
  axis.x = 0x10000;
  axis.z = 0;
  AnimatedModel_SetRight(splicer->animated_model, &axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  AnimatedModel_SetForward(splicer->animated_model, &axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  AnimatedModel_SetUp(splicer->animated_model, &axis);
  loaded_model = splicer->animated_model;
  splicer->unknown_68 = (int)&loaded_model->position;
  splicer->unknown_70 = (int)&loaded_model->forward;
  splicer->unknown_6c = (int)&loaded_model->right;
  gun_model = Model_Create(NULL, GetApp()->game->engine);
  splicer->model = gun_model;
  switch ((int)weapon_kind) {
  case 4:
    Model_Load((ModelView *)gun_model, "machinegun.m3d");
    splicer->unknown_2e6 = 1;
    splicer->unknown_318 = 3;
    break;
  case 3:
    Model_Load((ModelView *)gun_model, "revolver.m3d");
    splicer->unknown_2e6 = 0;
    splicer->unknown_318 = 2;
    break;
  default:
    Model_Load((ModelView *)gun_model, "revolver.m3d");
    splicer->unknown_2e6 = 0;
    break;
  }
  AnimatedModel_AttachToBone(splicer->animated_model, AnimatedModel_GetBone(splicer->animated_model, 0),
                             (Attachment *)splicer->model, 16);
  LeadheadSplicer_LoadAnimations((Splicer4 *)splicer, splicer->unknown_2e6);
  LeadheadSplicer_SetState((LeadheadSplicer *)splicer, 1);
  Splicer_SetScriptedRole((SplicerObject *)splicer, (char *)axis.x, (char *)axis.y, (char *)axis.z);
}

void LeadheadSplicer_LoadAnimations(Splicer4 *splicer, int unused) {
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
    helpers = GET_HELPER();
    copy_string = helpers->strcpy;
    copy_string(late_files, "thuggish_splicer_jump_waterfall.a3d");
  }
  weapon_type = splicer->weapon_type;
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
      copy = String_TextLength((String *)&name, file_name);
      if (String_Allocate((String *)&name, (int)copy) != NULL) {
        name.length->length = (int)copy;
        String_CopyChars((String *)&name, file_name);
      }
      if (!1) {
        operator_delete_array((int)file_name);
      }
      AnimatedModel_AddAnimationName(splicer->animated_model, (String *)&name);
      buffer = name.length;
      FREE(buffer);
    }
    index = (index + 1) & 255;
  } while (index < 9);
}

int LeadheadSplicer_Render(LeadheadSplicer *splicer) {
  BrewHelpers *helpers;
  App *app;
  App *app2;
  App *app3;
  App *app4;

  if (splicer->is_active_2 == 0) {
    return splicer->is_active_2;
  }
  helpers = GET_HELPER();
  if (splicer->is_corpse != 0) {
    app = helpers->GetAppInstance();
    VCALL(app->game->renderer, RENDERER_DRAW_MODEL)(app->game->renderer, splicer->corpse_model, 1);
  } else {
    app2 = helpers->GetAppInstance();
    VCALL(app2->game->renderer, RENDERER_DRAW_MODEL)(app2->game->renderer, splicer->is_charred, 1);
    app3 = GetApp();
    VCALL(app3->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app3->game->renderer, splicer->model, 1);
    if (splicer->player_3 != NULL) {
      app4 = GetApp();
      VCALL(app4->game->renderer, RENDERER_DRAW_MODEL)(app4->game->renderer, splicer->player_3, 1);
    }
  }
  return 1;
}

int LeadheadSplicer_Reset(LeadheadSplicer *splicer) {
  Vec3 *waypoints;

  if (*(unsigned int *)&splicer->patrol_path.count > 3) {
    waypoints = (Vec3 *)splicer->patrol_path.items;
    Entity_SetPosition((EntityPosition *)splicer, waypoints);
  }
  splicer->current_waypoint = 0;
  StateMachine_HandleEvent(splicer->kind, 1);
  splicer->has_announced = 0;
  splicer->target = NULL;
  splicer->aim_target = NULL;
  if (splicer->behaviour == 3) {
    splicer->is_dead = 1;
  }
  return 0;
}

LeadheadSplicer *LeadheadSplicer_SetState(LeadheadSplicer *splicer, int state_id) {
  if (state_id < 14) {
    return StateMachine_HandleEvent(splicer->kind, state_id);
  }
  return splicer;
}

// Turns the splicer until it finds a clear way to step around something.
void LeadheadSplicer_StepAroundObstacle(LeadheadSplicer *splicer) {
  Vec3 destination;
  Vec3 facing;
  CameraNode *old_yaw;
  int turn;
  CollisionWorld *collision;

  old_yaw = splicer->model->yaw;
  Vec3_Copy(&destination, (Vec3 *)splicer->position);
  turn = 0;
  do {
    Vec3_Copy(&destination, (Vec3 *)splicer->position);
    AnimatedModel_SetYaw2(splicer->model, (CameraNode *)((int)old_yaw + turn * 65536));
    Entity_GetFacing(&facing, (Entity *)splicer);
    destination.x += (15360 * (facing.x >> 6) >> 10) * 64;
    Entity_GetFacing(&facing, (Entity *)splicer);
    destination.z += (15360 * (facing.z >> 6) >> 10) * 64;
    collision = GetApp()->game->level->collision;
    facing.x = 5;
    if (CollisionWorld_TraceSight(collision, (Vec3 *)splicer->position, &destination, (Entity *)splicer, facing.x)
            ->kind == 0) {
      AnimatedModel_MoveForward(splicer->model, 0x58000);
      LeadheadSplicer_SetState(splicer, splicer->kind->current_state->state_id);
      return;
    }
    turn += 20;
  } while (turn <= 360);
  AnimatedModel_SetYaw2(splicer->model, old_yaw);
  LeadheadSplicer_SetState(splicer, splicer->kind->current_state->state_id);
}

int LeadheadSplicer_Update(BigDaddy *splicer) {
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
  BigDaddy *first_splicer;
  BigDaddy *second_splicer;
  BigDaddy *third_splicer;

  if (splicer->is_active_2 == 0) {
    splicer->is_active = 0;
  } else {
    splicer->is_active = Game_IsEntityInWater(GetApp()->game, (EntityView4 *)splicer);
    if (AT(int, splicer, 560) != 0) {
      if (splicer->loot_count == 0) {
        splicer->is_solid = 0;
      }
    } else {
      first_splicer = splicer;
      VCALL(first_splicer, ENTITY_UPDATE_FLOOR_HEIGHT)(first_splicer);
      if (splicer->is_active != 0) {
        LeadheadSplicer_UpdateNothing((LeadheadSplicer *)splicer);
        if (splicer->is_active != 0) {
        next_step:;
          Entity_UpdateModelVisibility((Entity *)splicer);
          if (LeadheadSplicer_UpdateScript((LeadheadSplicer *)splicer) != 0) {
            return 0;
          }
          if (AT(short, splicer, 788) > 0) {
            AT(short, splicer, 788)--;
          }
          if (splicer->sidestep_count != 0 && splicer->is_dead == 0) {
            collision = GetApp()->game->level->collision;
            scratch.x = 5;
            if (CollisionWorld_TraceSight(collision, (Vec3 *)splicer->position,
                                          (Vec3 *)AT(int, AT(int, splicer, 700), 104), (Entity *)splicer, scratch.x)
                    ->kind == 0) {
              Vec3_Subtract(&old_position, (Vec3 *)AT(int, AT(int, splicer, 700), 104), (Vec3 *)splicer->position);
              Vec3_Copy((Vec3 *)&splicer->grenade, &old_position);
              Vec3_Normalize((Vec3 *)&splicer->grenade);
            }
          }
          if (AT(int, splicer, 748) != 0) {
            player = (Entity *)AT(int, splicer, 700);
            if (AT(int, splicer, 748) != (int)player) {
              target_flag = (Entity *)AT(int, AT(int, splicer, 748), 120);
              if (target_flag != NULL) {
                AT(int, splicer, 748) = 0;
                AT(int, splicer, 752) = 0;
                StateMachine_HandleEvent((LeadheadStateMachine *)AT(int, splicer, 624), 0);
              }
            }
          }
          if (AT(int, splicer, 712) <= 0) {
            AT(int, splicer, 712) = 0;
            AT(int, splicer, 140) = 1;
            if (AT(unsigned char, AT(int, AT(int, splicer, 624), 8), 184) != 10 &&
                AT(unsigned char, AT(int, AT(int, splicer, 624), 8), 184) != 11) {
              LeadheadSplicer_SetState((LeadheadSplicer *)splicer, 10);
            }
          }
          if (AT(int, splicer, 136) != 0) {
            sector_number = *(signed char *)&splicer->sector_index;
            if (sector_number != -1 && GetApp()->game->level->frame % 10 == 0) {
              for (i = 0; *(unsigned int *)&(sector_entry =
                                                 (SectorSlot *)&GetApp()->game->sectors.items[splicer->sector_index])
                               ->sector->entities_2.count > i;
                   i = (i + 1) & 255) {
                item_sector = (SectorSlot *)&GetApp()->game->sectors.items[splicer->sector_index];
                item = (Match *)&item_sector->sector->entities_2.items[i];
                entity = item->entity;
                if (entity->type == 28) {
                  Vec3_Copy(&old_position, (Vec3 *)splicer->position);
                  old_position.y -= 0x10000;
                  if (entity->is_triggered == 0 &&
                      Bounds_ContainsPoint((Bounds2 *)((int)entity + 320), &old_position) != 0) {
                    position_address = splicer->position;
                    dispatcher = GetApp()->game->dispatcher;
                    scratch.x = 54;
                    scratch.y = position_address;
                    SendEntityEvent(dispatcher, (Entity *)splicer, entity, 0, scratch.x, (char *)scratch.y);
                  }
                }
              }
            }
          }
          second_splicer = splicer;
          VCALL(second_splicer, ENTITY_GET_POSITION)(&old_position, second_splicer);
          if (splicer->is_dead == 0) {
            StateMachine_RunTransitions((LeadheadStateMachine *)AT(int, splicer, 624), 0);
          }
          VCALL(splicer->model, MODEL_UPDATE)(splicer->model, 0, 1);
          VCALL(splicer->waypoints_passed.y, 20)(splicer->waypoints_passed.y, 0, 1);
          if (splicer->waypoints_passed.z != 0) {
            methods = (MethodOffsets *)*(int *)splicer->waypoints_passed.z;
            animate_offset = methods->animate_offset;
            ((Function)(animate_offset + (int)methods))(splicer->waypoints_passed.z, 0, 1);
          }
          if (splicer->is_dead == 0) {
            LeadheadSplicer_CheckStillTargeted((LeadheadSplicer *)splicer);
          } else if (GetApp()->game->level->state != 5 &&
                     Player_IsFacingTarget((PlayerView3 *)AT(int, splicer, 700), (Target2 *)splicer) != 0) {
            AT(int, AT(int, splicer, 700), 712) = (int)splicer;
            Level_ChangeState(GetApp()->game->level, 5, 10);
          }
          if (AT(unsigned short, splicer, 740) == 1 && AT(int, splicer, 712) < 130) {
            AT(short, splicer, 740) = 2;
            trigger = Game_FindEntityByName(GetApp()->game, "zTrigger_6");
            if (trigger != NULL) {
              trigger_dispatcher = GetApp()->game->dispatcher;
              scratch.x = 38;
              scratch.y = 0;
              SendEntityEvent(trigger_dispatcher, (Entity *)splicer, trigger, 0, scratch.x, (char *)scratch.y);
            }
          }
          third_splicer = splicer;
          VCALL(third_splicer, ENTITY_GET_POSITION)(&position, third_splicer);
          if (1 == Vec3_Equals(&old_position, &position)) {
            splicer->is_moving = 0;
          } else {
            scratch.x = old_position.x;
            scratch.y = old_position.y;
            scratch.z = old_position.z;
            Vec3_Copy(&splicer->previous_position, &scratch);
            splicer->is_moving = 1;
            if (*(unsigned int *)&GetApp()->game->sectors.count > splicer->sector_index) {
              own_sector = (SectorSlot *)&GetApp()->game->sectors.items[splicer->sector_index];
              Sector_OpenDoorsFor(own_sector->sector, (Visitor *)splicer);
            }
          }
          return 1;
        }
      }
      if (splicer->is_dead != 0 && AT(int, splicer, 560) == 0) {
        box = Model_Create(NULL, GetApp()->game->engine);
        splicer->corpse_box = box;
        Model_Load((ModelView *)box, "lock_box.m3d");
        Vec3_Copy((Vec3 *)&splicer->corpse_box->position, (Vec3 *)splicer->position);
        VCALL(splicer->corpse_box, MODEL_UPDATE)(splicer->corpse_box, 0, 1);
        AT(int, splicer, 560) = 1;
      } else {
        goto next_step;
      }
    }
  }
  return 0;
}

int LeadheadSplicer_UpdateAim(Enemy *splicer) {
  int difference[3];
  int state_id;

  splicer->patience = *(unsigned short *)&splicer->patience - 1;
  if (splicer->aim_target == NULL || splicer->aim_target->is_dead != 0) {
    splicer->aim_target = splicer->player;
  }
  Vec3_Subtract((Vec3 *)difference, splicer->aim_target->position, splicer->position);
  Vec3_Copy(&splicer->little_sister, (Vec3 *)difference);
  Vec3_Normalize(&splicer->little_sister);
  AnimatedModel_FaceDirection(splicer->model, &splicer->little_sister);
  if (Enemy_IsOutOfFiringRange((Enemy12 *)splicer) != 0 && splicer->aim_target == splicer->player) {
    state_id = 4;
  } else if (splicer->patience <= 0) {
    state_id = 6;
  } else {
    state_id = 7;
  }
  LeadheadSplicer_SetState((LeadheadSplicer *)splicer, state_id);
  return 1;
}

int LeadheadSplicer_UpdateBackAway(Enemy *splicer) {
  if (Enemy_CanSeePlayer2(splicer) != 0) {
    splicer->back_steps = 0;
    LeadheadSplicer_SetState((LeadheadSplicer *)splicer, 5);
  } else if (splicer->back_steps < 4) {
    AnimatedModel_MoveBackward(splicer->model, 0x40000);
    splicer->back_steps = (signed char)(splicer->back_steps + 1);
  } else {
    LeadheadSplicer_SetState((LeadheadSplicer *)splicer, 5);
  }
  if (Enemy_CanShootPlayer(splicer) != 0) {
    Enemy_FireGun(splicer);
  }
  return 1;
}

int LeadheadSplicer_UpdateBurning(LeadheadSplicer *splicer) {
  int health;

  health = splicer->player_2 - 15;
  splicer->player_2 = health;
  if (health <= 0) {
    LeadheadSplicer_SetState(splicer, 10);
  }
  return 1;
}

int LeadheadSplicer_UpdateChase(LeadheadSplicer *splicer) {
  Scratch5 scratch;
  CollisionWorld *collision;
  TraceHit *trace;
  int zero;
  Vec3 *direction;
  int sees_player;

  collision = GetApp()->game->level->collision;
  scratch.unknown_0 = 5;
  trace = CollisionWorld_TraceSight(collision, (Vec3 *)splicer->position, splicer->player->position, (Entity *)splicer,
                                    scratch.unknown_0);
  zero = 0;
  direction = &splicer->direction;
  if (trace->kind != 0) {
    if (trace->kind == 2) {
      sees_player = 0;
      if (trace->entity != splicer->player) {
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
  if (10 >= AbsInt(AT(int, splicer->position, 4) - splicer->player->position->y) >> 16) {
    Vec3_Subtract((Vec3 *)&scratch, splicer->player->position, (Vec3 *)splicer->position);
    Vec3_Copy(direction, (Vec3 *)&scratch);
    Vec3_Normalize(direction);
    AnimatedModel_FaceDirection(splicer->model, direction);
    splicer->grab_timer = zero;
    sees_player = 1;
  }
shoot_or_walk:;
  if (Enemy_CanShootPlayer((Enemy *)splicer) != 0) {
    if (sees_player == 0) {
      Vec3_Subtract((Vec3 *)&scratch, splicer->player->position, (Vec3 *)splicer->position);
      Vec3_Copy(direction, (Vec3 *)&scratch);
      Vec3_Normalize(direction);
      AnimatedModel_FaceDirection(splicer->model, direction);
      AnimatedModel_PauseAnimation(splicer->model, 1, 0);
    } else {
      AnimatedModel_MoveForward(splicer->model, 0x40000);
      AnimatedModel_ResumeAnimation(splicer->model, 1, 0);
    }
    Enemy_FireGun((Enemy *)splicer);
  } else {
    if ((splicer->shot_cooldown > 10 || splicer->shots_in_burst == 0) && splicer->grab_timer != 0) {
      Vec3_Copy(direction, (Vec3 *)((int)splicer + 796));
      AnimatedModel_FaceDirection(splicer->model, direction);
    }
    AnimatedModel_MoveForward(splicer->model, 0x40000);
    AnimatedModel_ResumeAnimation(splicer->model, 1, 0);
  }
  if (splicer->grab_timer != 0 && Enemy_ArriveAtWaypoint((Enemy *)splicer) != 0) {
    LeadheadSplicer_SetState(splicer, 2);
  }
  return 1;
}

int LeadheadSplicer_UpdateFlee(Enemy *splicer) {
  AnimatedModel_MoveForward(splicer->model, 0x18000);
  return 1;
}

void LeadheadSplicer_UpdateFloorHeight(LeadheadSplicer *splicer) {
  splicer->floor_height = (int)splicer->model->position_y - 0x30000;
}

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
    VCALL(object, ENTITY_GET_POSITION)(&target_position, object);
    VCALL(splicer->aim_target, ENTITY_GET_POSITION)(&position, splicer->aim_target);
    Vec3_Subtract((Vec3 *)difference, &position, (Vec3 *)&splicer->model->position);
    Vec3_Copy(direction, (Vec3 *)difference);
    AnimatedModel_FaceDirection(splicer->model, direction);
    splicer->distance_to_target_2 = LeadheadSplicer_DistanceFromTarget(splicer, &target_position);
  } else {
    VCALL(splicer->player, ENTITY_GET_POSITION)(&target_position, splicer->player);
    Vec3_Subtract(&position, &target_position, (Vec3 *)&splicer->model->position);
    Vec3_Copy(direction, &position);
    AnimatedModel_FaceDirection(splicer->model, direction);
  }
  if (splicer->distance_to_target_2 < 30) {
    LeadheadSplicer_WalkBackward(splicer, 0x20000);
  } else if (splicer->distance_to_target_2 <= 54) {
    splicer->retreat_timer = 0;
  } else {
    LeadheadSplicer_WalkForward(splicer, 0x20000);
  }
  if (*(unsigned short *)&splicer->retreat_timer != 0) {
    timer = splicer->retreat_timer;
    splicer->retreat_timer = timer - 1;
  } else {
    LeadheadSplicer_SetState(splicer, 7);
  }
  return 1;
}

int LeadheadSplicer_UpdateNothing(LeadheadSplicer *splicer) { return 0; }

// Plays out the set pieces some splicers have before they fight.
int LeadheadSplicer_UpdateScript(LeadheadSplicer *splicer) {
  int to_z;
  int to_y;
  int to_x;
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

  if (splicer->behaviour != 1) {
    helpers = GET_HELPER();
    switch (splicer->behaviour) {
    case 3:
      if (Game_FindEntityByName(helpers->GetAppInstance()->game, "bigdaddyRosie_1")->is_dead == NULL) {
        return 0;
      }
      splicer->behaviour = 0;
      break;
    case 2:
      rosie = (Rosie *)Game_FindEntityByName(helpers->GetAppInstance()->game, "bigdaddyRosie_1");
      to_z = 0x640000;
      if (rosie == NULL) {
        return 0;
      }
      scratch.unknown_0 = 0xd70000;
      scratch.to_y = NULL;
      if (Enemy_CanNotice((Enemy6 *)splicer, (Target7 *)rosie, &to_z, 0x640000, scratch.unknown_0, (int)scratch.to_y) !=
          0) {
        to_y = 1;
        dispatcher = GetApp()->game->dispatcher;
        scratch.unknown_0 = 17;
        scratch.to_y = (char *)&to_y;
        SendEntityEvent(dispatcher, (Entity *)splicer, (Entity *)rosie, 0, scratch.unknown_0, scratch.to_y);
        second_dispatcher = GetApp()->game->dispatcher;
        scratch.unknown_0 = 17;
        scratch.to_y = (char *)&to_y;
        SendEntityEvent(second_dispatcher, (Entity *)rosie, (Entity *)splicer, 0, scratch.unknown_0, scratch.to_y);
        splicer->behaviour = 3;
        LeadheadSplicer_SetState(splicer, 5);
      }
      if (rosie->unknown_78 == 0) {
        return 0;
      }
      splicer->behaviour = 0;
      break;
    }
  } else {
    delay = splicer->start_delay - 1;
    splicer->start_delay = delay;
    if (delay >= 0) {
      return 1;
    }
    splicer->start_delay = 0;
    if (splicer->is_dead == 0 && splicer->player_2 > 0) {
      splicer->is_hidden = 0;
      splicer->is_active = 1;
      Vec3_Subtract((Vec3 *)&to_x, (Vec3 *)&splicer->patrol_path.items[splicer->current_waypoint],
                    (Vec3 *)splicer->position);
      to_y = 0;
      if ((*(unsigned short *)&splicer->current_waypoint == 0 || *(unsigned short *)&splicer->current_waypoint == 1) &&
          AnimatedModel_GetAnimationSlot(splicer->model) != 6) {
        AnimatedModel_PlayAnimationSlot(splicer->model, 6, 1);
      }
      if (splicer->current_waypoint < 2) {
        x = to_x >> 6;
        y = to_y >> 6;
        z = to_z >> 6;
        if (((x * x >> 10) + (y * y >> 10) + (z * z >> 10)) * 64 < 0x640000) {
          splicer->current_waypoint++;
        } else {
          Vec3_Normalize((Vec3 *)&to_x);
          AnimatedModel_FaceDirection(splicer->model, (Vec3 *)&to_x);
          AnimatedModel_MoveForward(splicer->model, 0x10000);
          VCALL(splicer->model, MODEL_UPDATE)(splicer->model, 0, 1);
        }
      } else {
        if (AnimatedModel_GetAnimationSlot(splicer->model) != 8) {
          AnimatedModel_PlayAnimationSlot(splicer->model, 8, 1);
        }
        Vec3_Copy((Vec3 *)splicer->position, (Vec3 *)&splicer->patrol_path.items[1]);
        Vec3_Subtract((Vec3 *)&scratch, (Vec3 *)&splicer->patrol_path.items[1], (Vec3 *)&splicer->patrol_path.items[2]);
        Vec3_Copy((Vec3 *)&to_x, (Vec3 *)&scratch);
        AnimatedModel_SetYaw2(splicer->model, NULL);
        VCALL(splicer->model, MODEL_UPDATE)(splicer->model, 0, 1);
        frame = AnimatedModel_GetCurrentFrame(splicer->model, 1, 0);
        if (frame > AnimatedModel_GetFrameCount(splicer->model, 1, 0) - 1) {
          Vec3List_RemoveAt(&splicer->patrol_path, 0);
          Vec3List_RemoveAt(&splicer->patrol_path, 0);
          splicer->current_waypoint = 0;
          model = splicer->model;
          splicer->position = (int)&model->position;
          *(int *)splicer->position = AnimatedModel_GetBone(model, 17)->world_x;
          AT(int, splicer->position, 4) = AnimatedModel_GetBone(splicer->model, 17)->world_y;
          AT(int, splicer->position, 8) = AnimatedModel_GetBone(splicer->model, 17)->world_z;
          LeadheadSplicer_SetState(splicer, 5);
          object = splicer;
          VCALL(object, ENTITY_UPDATE_FLOOR_HEIGHT)(object);
          splicer->behaviour = 0;
          splicer->is_hidden = 1;
        } else {
          splicer->position = (int)splicer + 72;
          *(int *)splicer->position = AnimatedModel_GetBone(splicer->model, 17)->world_x;
          AT(int, splicer->position, 4) = AnimatedModel_GetBone(splicer->model, 17)->world_y;
          AT(int, splicer->position, 8) = AnimatedModel_GetBone(splicer->model, 17)->world_z;
        }
      }
      return 1;
    }
    splicer->behaviour = 0;
  }
  return 0;
}

int LeadheadSplicer_UpdateShootOnce(Enemy *splicer) {
  if (Enemy_CanShootPlayer(splicer) != 0) {
    Enemy_FireGun(splicer);
  }
  LeadheadSplicer_SetState((LeadheadSplicer *)splicer, 5);
  return 0;
}

int LeadheadSplicer_UpdateSidestep(LeadheadSplicer *splicer) {
  Vec3 position;
  Vec3 target_position;
  Vec3 direction;
  int difference[3];
  LeadheadSplicer *object;

  object = splicer;
  VCALL(object, ENTITY_GET_POSITION)(&position, object);
  VCALL(splicer->aim_target, ENTITY_GET_POSITION)(&target_position, splicer->aim_target);
  Vec3_Subtract((Vec3 *)difference, &target_position, &position);
  Vec3_Copy(&direction, (Vec3 *)difference);
  AnimatedModel_FaceDirection(splicer->model, &direction);
  LeadheadSplicer_StepAroundObstacle(splicer);
  return 0;
}

// The splicer steps from side to side while shooting.
int LeadheadSplicer_UpdateStrafeShoot(LeadheadSplicer *splicer) {
  Vec3 left_point;
  Vec3 right_point;
  Vec3 scratch;
  BrewHelpers *helpers;
  TraceHit *left_trace;
  Entity *left_hit;
  Entity *left_player;
  TraceHit *right_trace;
  Entity *right_hit;
  Entity *right_player;
  TraceHit *first_right_trace;
  Entity *first_right_hit;
  Entity *first_right_player;
  TraceHit *then_left_trace;
  Entity *then_left_hit;
  Entity *then_left_player;

  if (Enemy_CanShootPlayer((Enemy *)splicer) != 0) {
    Enemy_FireGun((Enemy *)splicer);
  }
  splicer->patience = *(unsigned short *)&splicer->patience + 1;
  Vec3_Copy(&left_point, (Vec3 *)splicer->position);
  Vec3_Copy(&right_point, (Vec3 *)splicer->position);
  Vec3_Subtract(&scratch, splicer->player->position, (Vec3 *)splicer->position);
  Vec3_Copy(&splicer->direction, &scratch);
  Vec3_Normalize(&splicer->direction);
  AnimatedModel_FaceDirection(splicer->model, &splicer->direction);
  if (splicer->behaviour != 3) {
    splicer->aim_target = splicer->player;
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
    LeadheadSplicer_SetState(splicer, 5);
    splicer->patience = 20;
    splicer->back_steps = 0;
    LeadheadSplicer_SetState(splicer, 5);
  } else if (*(unsigned short *)&splicer->patience == 1) {
    if (GetApp()->game->level->frame % 3 == 0) {
      if (*(unsigned short *)&splicer->can_see_target == 1) {
        splicer->can_see_target = 0;
      } else {
        splicer->can_see_target = 1;
      }
    }
    helpers = GET_HELPER();
    if (*(unsigned short *)&splicer->can_see_target == 1) {
      left_trace = CollisionWorld_TraceSight(helpers->GetAppInstance()->game->level->collision,
                                             (Vec3 *)splicer->position, &left_point, (Entity *)splicer, 5);
      switch ((unsigned int)left_trace->kind) {
      case 2:
        left_hit = left_trace->entity;
        left_player = splicer->player;
        if (left_hit == left_player) {
        keep_left:;
          splicer->can_see_target = 0;
        check_timer:;
          if (splicer->patience <= 6) {
            goto strafe;
          }
          splicer->back_steps = 0;
          LeadheadSplicer_SetState(splicer, 5);
          break;
        }
      default:
        right_trace = CollisionWorld_TraceSight(GetApp()->game->level->collision, (Vec3 *)splicer->position,
                                                &right_point, (Entity *)splicer, 5);
        switch ((unsigned int)right_trace->kind) {
        case 2:
          right_hit = right_trace->entity;
          right_player = splicer->player;
          if (right_hit != right_player) {
            splicer->back_steps = 0;
            LeadheadSplicer_SetState(splicer, 5);
            break;
          }
        case 0:
        case 3:
        switch_to_right:;
          splicer->can_see_target = 1;
          goto check_timer;
        default:
          splicer->back_steps = 0;
          LeadheadSplicer_SetState(splicer, 5);
          break;
        }
        break;
      case 0:
      case 3:
        goto keep_left;
      }
    } else {
      first_right_trace = CollisionWorld_TraceSight(helpers->GetAppInstance()->game->level->collision,
                                                    (Vec3 *)splicer->position, &right_point, (Entity *)splicer, 5);
      switch ((unsigned int)first_right_trace->kind) {
      case 2:
        first_right_hit = first_right_trace->entity;
        first_right_player = splicer->player;
        if (first_right_hit != first_right_player) {
        try_left:;
          then_left_trace = CollisionWorld_TraceSight(GetApp()->game->level->collision, (Vec3 *)splicer->position,
                                                      &left_point, (Entity *)splicer, 5);
          switch ((unsigned int)then_left_trace->kind) {
          case 2:
            then_left_hit = then_left_trace->entity;
            then_left_player = splicer->player;
            if (then_left_hit != then_left_player) {
              splicer->back_steps = 0;
              LeadheadSplicer_SetState(splicer, 5);
              break;
            }
          case 0:
          case 3:
            goto keep_left;
          default:
            splicer->back_steps = 0;
            LeadheadSplicer_SetState(splicer, 5);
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
      AnimatedModel_PlayAnimationSlot(splicer->model, 7, 1);
    }
    if (*(unsigned short *)&splicer->can_see_target == 0) {
      AnimatedModel_MoveRight(splicer->model, 0x28000);
    } else {
      AnimatedModel_MoveLeft(splicer->model, 0x28000);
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
    LeadheadSplicer_SetState(splicer, 0);
  }
  return 1;
}

void LeadheadSplicer_WalkBackward(LeadheadSplicer *splicer, int distance) {
  if (AnimatedModel_GetAnimationSlot(splicer->model) != 6) {
    AnimatedModel_PlayAnimationSlot(splicer->model, 6, 1);
  }
  AnimatedModel_MoveBackward(splicer->model, distance);
}

void LeadheadSplicer_WalkForward(LeadheadSplicer *splicer, int distance) {
  if (AnimatedModel_GetAnimationSlot(splicer->model) != 6) {
    AnimatedModel_PlayAnimationSlot(splicer->model, 6, 1);
  }
  AnimatedModel_MoveForward(splicer->model, distance);
}

Quad *LeadheadSplicer_Destroy(LeadheadSplicer *splicer, int free_memory) {
  unsigned int index;
  Slot21 *slot;
  DoomedState *state;
  Quad *result;
  DoomedState *doomed_state;

  splicer->methods = (int)LeadheadSplicer_methods;
  if (splicer->corpse_model != NULL) {
    VCALL(splicer->corpse_model, MODEL_DESTROY)(splicer->corpse_model, 1);
    splicer->corpse_model = NULL;
  }
  splicer->patrol_path.count = 0;
  if (splicer->kind != NULL) {
    VCALL(splicer->kind, OBJECT_DESTROY)(splicer->kind, 1);
    splicer->kind = NULL;
  }
  index = 0;
  do {
    slot = (Slot21 *)((int)splicer + index * 4);
    state = slot->doomed_state;
    if (state != NULL) {
      doomed_state = state;
      VCALL(doomed_state, OBJECT_DESTROY)(doomed_state, 1);
      slot->doomed_state = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 14);
  result = AnimatedEntity_Destroy((EntityView *)splicer, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)splicer);
  }
  return result;
}

ThuggishSplicer *ThuggishSplicer_Create(ThuggishSplicer *splicer, char *name, int is_scripted) {
  Entity *player;

  if (splicer == NULL) {
    splicer = (ThuggishSplicer *)operator_new(1036);
    if (splicer == NULL) {
      splicer = NULL;
      return splicer;
    }
  }
  AnimatedEntity_Create((EntityView *)splicer, name);
  splicer->look_target = splicer;
  splicer->unknown_23c = 0;
  splicer->unknown_26c = 0;
  splicer->methods = (int)ThuggishSplicer_methods;
  Array_Construct((int)splicer + 804, (int)splicer + 900, 12, (int)Vec3_Create);
  splicer->is_defeated = is_scripted;
  player = Game_FindEntityByName(GetApp()->game, "player");
  splicer->player_2 = player;
  splicer->target = player;
  Entity_SetType((EntityView5 *)splicer, 14);
  ThuggishSplicer_CreateStateMachine((BigDaddy *)splicer);
  splicer->shot_cooldown = 0;
  splicer->player = 0;
  splicer->radius = 0x90000;
  splicer->health = 100;
  splicer->aim_target = 20;
  splicer->can_see_target = 0;
  splicer->is_in_hazard = 0;
  splicer->unknown_12c = 65535;
  splicer->patience = 0;
  splicer->has_pending_sound = 1;
  splicer->is_awake = 0;
  splicer->extra_model = 0;
  return splicer;
}

// Sets up the thuggish splicer's moods and what each one does.
int ThuggishSplicer_CreateStateMachine(BigDaddy *splicer) {
  Slots **slots;
  AnimatedModel *machine;
  DoomedState *state;
  unsigned int index;
  StateOne *state_one;
  Vent *state_two;
  StateTwoHandlers *state_two_handlers;
  StateThree *state_three;
  StateThreeHandlers *state_three_handlers;
  StateFour *state_four;
  StateFourHandlers *state_four_handlers;
  StateOne *state_five;
  StateFiveHandlers *state_five_handlers;
  StateSixteen *state_sixteen;
  StateNine2 *state_nine;
  StateNineHandlers *state_nine_handlers;
  StateEight *state_eight;
  Vent *state_six;
  StateSixHandlers *state_six_handlers;
  StateOne *state_seven;
  StateSevenHandlers *state_seven_handlers;
  Slots2 *state_zero;
  StateZeroHandlers *state_zero_handlers;
  SisterName *state_fifteen;
  StateFifteenHandlers *state_fifteen_handlers;
  StateTen *state_ten;
  StateEleven *state_eleven;
  StateTwelve *state_twelve;
  Vent *state_thirteen;
  LittleSister2 *state_fourteen;
  StateFourLink *state_four_link;

  slots = &splicer->slots;
  machine = (AnimatedModel *)operator_new(20);
  if (machine != NULL) {
    machine->methods = (Block31 *)table_10;
    machine->owner = splicer;
    machine->current_state = NULL;
    machine->states = (int)slots;
    machine->previous_state = NULL;
  }
  splicer->state_machine = machine;
  index = 0;
  do {
    state = (DoomedState *)operator_new(188);
    if (state != NULL) {
      state->unknown_0 = (int)table_2;
      state->state_id = (signed char)index;
      state->owner = (Steinman *)splicer;
      state->transition_count = 0;
    }
    *(int *)((int)splicer + index * 4 + 632) = (int)state;
    index = (index + 1) & 255;
  } while (index < 17);
  state_one = (StateOne *)splicer->state_one;
  state_one->enter = (int)Enemy_StartWaiting;
  state_one->update = (int)ThuggishSplicer_LeaveState;
  state_one->exit = (int)ThuggishSplicer_LeaveState;
  state_two = (Vent *)splicer->state_two;
  state_two->enter = (int)ThuggishSplicer_EnterPatrol;
  state_two_handlers = (StateTwoHandlers *)&state_two->update;
  state_two_handlers->update = (int)ThuggishSplicer_UpdatePatrol;
  state_two_handlers->exit = (int)ThuggishSplicer_LeaveState;
  state_three = (StateThree *)splicer->state_three;
  state_three->enter = (int)BigDaddy_UpdateChase;
  state_three_handlers = (StateThreeHandlers *)&state_three->update;
  state_three_handlers->update = (int)ThuggishSplicer_UpdateChase;
  state_three_handlers->exit = (int)ThuggishSplicer_LeaveState;
  state_four = (StateFour *)splicer->state_four;
  state_four->enter = (int)BigDaddy_PlayAttackAnimation;
  state_four_handlers = (StateFourHandlers *)&state_four->update;
  state_four_handlers->update = (int)ThuggishSplicer_UpdateAttack;
  state_four_handlers->exit = (int)ThuggishSplicer_LeaveState;
  state_five = (StateOne *)splicer->state_five;
  state_five->enter = (int)Splicer_PlayDeathCry;
  state_five_handlers = (StateFiveHandlers *)&state_five->update;
  state_five_handlers->update = (int)ThuggishSplicer_UpdateDead;
  state_five_handlers->exit = (int)ThuggishSplicer_LeaveState;
  state_sixteen = (StateSixteen *)AT(int, splicer, 696);
  state_sixteen->unknown_8 = (int)ThuggishSplicer_LeaveState;
  state_sixteen->unknown_c = (int)ThuggishSplicer_UpdateSearch;
  state_sixteen->unknown_10 = (int)ThuggishSplicer_LeaveState;
  state_nine = (StateNine2 *)splicer->state_nine;
  state_nine->unknown_8 = (int)ThuggishSplicer_EnterDeath;
  state_nine_handlers = (StateNineHandlers *)((int)state_nine + 12);
  state_nine_handlers->update = (int)ThuggishSplicer_UpdateLookout;
  state_nine_handlers->exit = (int)ThuggishSplicer_LeaveState;
  state_eight = (StateEight *)splicer->state_eight;
  state_eight->enter = (int)Splicer_EnterElectrified;
  state_eight->update = (int)ThuggishSplicer_UpdateBurning;
  state_eight->exit = (int)Splicer_StopElectrified;
  state_six = (Vent *)splicer->state_six;
  state_six->enter = (int)ThuggishSplicer_EnterDeadState;
  state_six_handlers = (StateSixHandlers *)&state_six->update;
  state_six_handlers->update = (int)LittleSister_EnterCutsceneState;
  state_six_handlers->exit = (int)ThuggishSplicer_LeaveState;
  state_seven = (StateOne *)splicer->state_seven;
  state_seven->enter = (int)ThuggishSplicer_EnterNothing;
  state_seven_handlers = (StateSevenHandlers *)&state_seven->update;
  state_seven_handlers->update = (int)Enemy_UpdateFacingPose;
  state_seven_handlers->exit = (int)ThuggishSplicer_LeaveState;
  state_zero = (Slots2 *)splicer->slots;
  state_zero->unknown_8 = (int)Splicer_PlayStateAnimation;
  state_zero_handlers = (StateZeroHandlers *)((int)state_zero + 12);
  state_zero_handlers->update = (int)ThuggishSplicer_UpdateScriptedAction;
  state_zero_handlers->exit = (int)ThuggishSplicer_LeaveState;
  state_fifteen = (SisterName *)AT(int, splicer, 692);
  state_fifteen->unknown_8 = (int)Splicer_PlayScriptedAnimation;
  state_fifteen_handlers = (StateFifteenHandlers *)((int)state_fifteen + 12);
  state_fifteen_handlers->update = (int)ThuggishSplicer_UpdateCutsceneAction;
  state_fifteen_handlers->exit = (int)ThuggishSplicer_LeaveState;
  state_ten = (StateTen *)splicer->state_ten;
  state_ten->enter = (int)ThuggishSplicer_LeaveState;
  state_ten->state_ten_handlers = (int)ThuggishSplicer_UpdateBackStep;
  state_ten->unknown_10 = (int)ThuggishSplicer_LeaveState;
  state_eleven = (StateEleven *)splicer->state_eleven;
  state_eleven->unknown_8 = (int)ThuggishSplicer_LeaveState;
  state_eleven->unknown_c = (int)ThuggishSplicer_UpdateStrafe;
  state_eleven->unknown_10 = (int)ThuggishSplicer_LeaveState;
  state_twelve = (StateTwelve *)splicer->state_twelve;
  state_twelve->enter = (int)ThuggishSplicer_LeaveState;
  state_twelve->update = (int)ThuggishSplicer_StayInState;
  state_twelve->exit = (int)ThuggishSplicer_LeaveState;
  state_thirteen = (Vent *)splicer->vent;
  state_thirteen->enter = (int)ThuggishSplicer_LeaveState;
  state_thirteen->update = (int)ThuggishSplicer_UpdateSidestep;
  state_thirteen->exit = (int)ThuggishSplicer_LeaveState;
  state_fourteen = (LittleSister2 *)splicer->little_sister;
  state_fourteen->unknown_8 = (int)ThuggishSplicer_LeaveState;
  state_fourteen->unknown_c = (int)ThuggishSplicer_StayInState2;
  state_fourteen->unknown_10 = (int)ThuggishSplicer_LeaveState;
  SplicerState_AddTransition((StateOne *)splicer->state_one, (int)ThuggishSplicer_AlwaysTrue,
                             (Vent *)splicer->state_two);
  SplicerState_AddTransition((StateOne *)splicer->state_seven, (int)ThuggishSplicer_TryStandUp,
                             (Vent *)splicer->state_six);
  SplicerState_AddTransition((StateOne *)splicer->state_five, (int)Entity_FinishAnimation, (Vent *)splicer->vent);
  state_four_link = (StateFourLink *)&splicer->state_four;
  SplicerState_AddTransition(state_four_link->state_one, (int)Entity_FinishAnimation, state_four_link->vent);
  return 1;
}

void ThuggishSplicer_CheckStillTargeted(ThuggishSplicer *splicer) {
  Vec3 to_enemy;
  Vec3 facing;
  Vec3 player_position;
  Vec3 *player_facing;
  int facing_z;
  int is_dead;
  ThuggishSplicer *object;

  if ((int)splicer->player_2->last_hit_target == (int)splicer) {
    object = splicer;
    VCALL(object, ENTITY_GET_POSITION)(&facing, object);
    VCALL(splicer->player_2, ENTITY_GET_POSITION)(&player_position, splicer->player_2);
    Vec3_Subtract(&to_enemy, &facing, &player_position);
    to_enemy.x >>= 8;
    to_enemy.z >>= 8;
    player_facing = splicer->player_2->facing;
    facing.x = player_facing->x;
    facing.y = player_facing->y;
    facing_z = player_facing->z;
    to_enemy.y = 0;
    facing.z = facing_z;
    facing.y = 0;
    Vec3_Normalize(&to_enemy);
    Vec3_Normalize(&facing);
    if ((int)ArcCos((int)Vec3_Dot(&to_enemy, &facing)) >> 16 <= 30) {
      is_dead = splicer->is_dead;
      if (is_dead == 0) {
        return;
      }
    }
    splicer->player_2->last_hit_target = NULL;
    return;
  }
}

int ThuggishSplicer_EnterDeadState(Splicer9 *splicer) {
  Entity *target;

  splicer->unknown_2e8 = 0;
  splicer->unknown_78 = 1;
  if (STRCMP(splicer->unknown_3a0, "none") != 0 && STRCMP(splicer->unknown_3a0, "undefined") != 0) {
    target = Game_FindEntityByName(GetApp()->game, splicer->unknown_3a0);
    if (target != NULL) {
      SendEntityEvent(GetApp()->game->dispatcher, (Entity *)splicer, target, 0, 38, NULL);
    }
  }
  return 0;
}

int ThuggishSplicer_EnterDeath(Enemy *splicer) {
  App *app;
  App *app2;
  AnimatedModel *model;
  char *texture_name;
  Enemy *object;

  if (splicer->behaviour == 8) {
    app = GetApp();
    VCALL(app->game->sound, SOUND_STOP_ALL)(app->game->sound, 0);
  }
  if (AnimatedModel_GetAnimationSlot(splicer->model) != 15) {
    AnimatedModel_PlayAnimationSlot(splicer->model, 15, 0);
  }
  object = splicer;
  if (STRCMP(VCALL(object, ENTITY_GET_NAME)(object), "Splicer_BabyJane_5") == 0 && GetApp()->game->level_number == 3) {
    app2 = GetApp();
    VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 26);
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
  AnimatedModel_SetTexture(model, texture_name);
  return 0;
}

int ThuggishSplicer_EnterPatrol(Enemy *splicer) {
  AnimatedModel *model;
  AnimatedModel *target_model;
  int animation;

  model = splicer->model;
  if (splicer->is_angry == 3) {
    if (AnimatedModel_GetAnimationSlot(model) != 26) {
      target_model = splicer->model;
      animation = 26;
      AnimatedModel_PlayAnimationSlot(target_model, animation, 1);
    }
  } else if (splicer->behaviour == 4) {
    if (AnimatedModel_GetAnimationSlot(model) != 19) {
      target_model = splicer->model;
      animation = 19;
      AnimatedModel_PlayAnimationSlot(target_model, animation, 1);
    }
  } else if (splicer->behaviour == 1) {
    if (AnimatedModel_GetAnimationSlot(model) == 23) {
      return 0;
    }
  play_walk:;
    target_model = splicer->model;
    animation = 23;
    AnimatedModel_PlayAnimationSlot(target_model, animation, 1);
  } else if (splicer->behaviour == 2) {
    if (AnimatedModel_GetAnimationSlot(model) != 23) {
      goto play_walk;
    }
  } else if (splicer->behaviour == 3) {
    if (AnimatedModel_GetAnimationSlot(model) != 23) {
      goto play_walk;
    }
  } else {
    if (AnimatedModel_GetAnimationSlot(model) == 21) {
      return 0;
    }
    target_model = splicer->model;
    animation = 21;
    AnimatedModel_PlayAnimationSlot(target_model, animation, 1);
  }
  return 0;
}

int ThuggishSplicer_HandleMessage(BigDaddy *splicer, Event *event) {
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

  if (AT(int, splicer, 560) != 0) {
    return 0;
  }
  event_type = event->type;
  if (event_type != 18) {
    if (event_type <= 18) {
      if (event_type == 5) {
        return 0;
      }
      if (event_type <= 5) {
        switch (event_type) {
        case 3:
          if (AT(unsigned char, splicer, 1028) == 6 || splicer->is_defeated != 0) {
            return 0;
          }
          if (splicer->is_active_2 != 0) {
            new_y = splicer->floor_height;
            splicer->model->position_y = (char *)new_y;
          }
          break;
        case 1:
          if (AT(unsigned char, splicer, 1028) == 6 || splicer->is_defeated != 0 || splicer->is_active_2 == 0) {
            return 0;
          }
          new_y = event->data->unknown_c + 0x10000;
          splicer->model->position_y = (char *)new_y;
          break;
        case 2:
          sender = event->sender;
          sender_type = *(signed char *)&sender->type;
          if (sender_type != 14) {
            if (sender_type <= 14) {
              switch (sender_type) {
              case 2:
                if (ThuggishSplicer_SlideAgainstEntity((ThuggishSplicer *)splicer, sender) != 0) {
                  break;
                }
              step_back:;
                Entity_GetPreviousPosition(&point, (Entity *)splicer);
                Vec3_Copy((Vec3 *)&splicer->model->position, &point);
                break;
              case 0:
                VCALL(AT(int, splicer, 712), 28)(&point, AT(int, splicer, 712));
                Vec3_Subtract((Vec3 *)&scratch, &point, (Vec3 *)&splicer->model->position);
                Vec3_Copy(&splicer->waypoints_passed, (Vec3 *)&scratch);
                AnimatedModel_FaceDirection(splicer->model, &splicer->waypoints_passed);
                goto step_back;
              }
            } else {
              switch (sender_type) {
              case 16:
                if (Enemy_CheckTargetAhead((Enemy4 *)splicer, sender, sender->radius + splicer->radius) != 0) {
                  break;
                }
                goto step_back;
              case 15:
                if (ThuggishSplicer_SlideAgainstEntity((ThuggishSplicer *)splicer, sender) != 0) {
                  break;
                }
                goto step_back;
              }
            }
          } else if (sender->is_dead == NULL) {
            if (AT(unsigned short, splicer, 6) == sender->id) {
              machine = splicer->state_machine;
              if (machine->current_state->state_id == 4) {
                if (AT(int, splicer, 716) >= 0x320000) {
                  SplicerStateMachine_ChangeState(machine, 3, 1);
                }
                splicer->path_length = 0;
                goto step_back;
              }
              if (machine->current_state->state_id == 16) {
                splicer->path_length = 0;
              }
              if (machine->current_state->state_id != 3) {
                Entity_GetPreviousPosition(&point, (Entity *)splicer);
                Vec3_Copy((Vec3 *)&splicer->model->position, &point);
                SplicerStateMachine_ForceState(splicer->state_machine, 16);
              }
            } else {
              Entity_GetPreviousPosition(&point, (Entity *)splicer);
              Vec3_Copy((Vec3 *)&splicer->model->position, &point);
              reaction_machine = splicer->state_machine;
              next_state = 16;
            change_state:;
              SplicerStateMachine_ChangeState(reaction_machine, next_state, 0);
            }
          }
          break;
        }
      } else if (event_type == 9) {
        AT(unsigned char, splicer, 708) = 100;
      } else if (event_type == 17) {
        if ((int)splicer->target != AT(int, splicer, 712)) {
          splicer->target = event->sender;
        }
        if (AT(unsigned char, splicer, 1028) != 6) {
          attacker_type = *(signed char *)&event->sender->type;
          switch (attacker_type) {
          default:
            is_hazard = 0;
          check_attacker:;
            if (attacker_type == 16) {
              is_special = 1;
            } else {
              is_special = 0;
            }
            if ((is_hazard | is_special) != 0 || splicer->is_active_2 == 0) {
              break;
            }
            health = splicer->health;
            if (health <= 0) {
              break;
            }
            if (event->data != NULL) {
              damage = event->data->damage;
              if (splicer->is_stunned != 0) {
                damage = (short)(GetApp()->game->level->values->thuggish_stunned_damage_multiplier * damage);
              }
              splicer->health -= damage;
            }
            if (event->sender->type == 0 || splicer->state_machine->current_state->state_id != 8) {
              SplicerStateMachine_ChangeState(splicer->state_machine, 3, 0);
            }
          mark_player_hit:;
            if (event->sender->type != 0) {
              break;
            }
            AT(int, AT(int, splicer, 712), 1032) = (int)splicer;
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
      splicer->is_active_2 = 1;
      splicer->is_active = 1;
    } else {
      switch (event_type) {
      case 54:
        player = (Entity *)AT(int, splicer, 712);
        if (splicer->target != player) {
          splicer->target = event->sender;
        }
        if (splicer->is_active_2 == 0) {
          break;
        }
        splicer->health -= event->data->damage;
        if (event->sender->type == 0) {
          player->last_hit_target = splicer;
        }
        if (splicer->health <= 0) {
          splicer->health = 0;
          ThuggishSplicer_SetState(splicer, 7);
        }
        reaction_machine = splicer->state_machine;
        if (reaction_machine->current_state->state_id != 9 && reaction_machine->current_state->state_id != 7) {
          AT(int, splicer, 732) = 1;
          health_left = splicer->health;
          if (health_left > 0) {
            next_state = 9;
            goto change_state;
          }
        }
        break;
      case 50:
        if (AT(unsigned char, splicer, 1028) == 6) {
          break;
        }
        if (splicer->health > 0) {
          fire_machine = splicer->state_machine;
          if (fire_machine->current_state->state_id != 8) {
            AT(int, splicer, 748) = 0;
            SplicerStateMachine_ChangeState(fire_machine, 8, 0);
            Effects_Add(GetApp()->game->level->effects, 20, &point, 60, (OwnerObject *)splicer);
          }
        }
        splicer->is_stunned = 1;
        break;
      }
    }
  } else {
    if ((int)splicer->target != AT(int, splicer, 712)) {
      splicer->target = event->sender;
    }
    if (AT(unsigned char, splicer, 1028) != 6) {
      if (splicer->is_in_hazard != 0) {
        splicer->is_stunned = 0;
        linked_entity = Game_FindEntityById(GetApp()->game, AT(unsigned short, splicer, 300));
        dispatcher = GetApp()->game->dispatcher;
        scratch.unknown_0 = NULL;
        SendEntityEvent(dispatcher, (Entity *)splicer, linked_entity, 0, 2, scratch.unknown_0);
      }
      if (splicer->health > 0) {
        shock_machine = splicer->state_machine;
        if (shock_machine->current_state->state_id != 8) {
          AT(int, splicer, 748) = 0;
          SplicerStateMachine_ChangeState(shock_machine, 8, 0);
          splicer->is_stunned = 1;
        }
      }
      if (event->sender->type == 0) {
        goto mark_player_hit;
      }
    }
  }
  return 0;
}

int ThuggishSplicer_Render(ThuggishSplicer *splicer) {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;

  if (splicer->is_active_2 == 0) {
    return 0;
  }
  if (splicer->is_angry != 0) {
    if (splicer->is_corpse == 0) {
      app = GetApp();
      VCALL(app->game->renderer, RENDERER_DRAW_MODEL)(app->game->renderer, splicer->model_2, 1);
      if (splicer->is_angry == 4 && splicer->wait_timer != NULL) {
        app2 = GetApp();
        VCALL(app2->game->renderer, RENDERER_DRAW_MODEL)(app2->game->renderer, splicer->wait_timer, 1);
      }
    } else {
      app3 = GetApp();
      VCALL(app3->game->renderer, RENDERER_DRAW_MODEL)(app3->game->renderer, splicer->corpse_model, 1);
      goto done;
    }
  }
  if (splicer->is_corpse != 0) {
    app3 = GetApp();
    VCALL(app3->game->renderer, RENDERER_DRAW_MODEL)(app3->game->renderer, splicer->corpse_model, 1);
  } else {
    app4 = GetApp();
    VCALL(app4->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app4->game->renderer, splicer->model, 1);
    if (splicer->move_choice != NULL) {
      app5 = GetApp();
      VCALL(app5->game->renderer, RENDERER_DRAW_MODEL)(app5->game->renderer, splicer->move_choice, 1);
    }
  }
done:;
  return 0;
}

int ThuggishSplicer_Reset(ThuggishSplicer *splicer) {
  int is_dead;
  Vec3 *waypoints;

  if (splicer->is_defeated == 0) {
    is_dead = splicer->is_dead;
    if (is_dead == 0) {
      if (*(unsigned int *)&splicer->patrol_path.count >= 1) {
        waypoints = (Vec3 *)splicer->patrol_path.items;
        Entity_SetPosition((EntityPosition *)splicer, waypoints);
      }
      splicer->current_waypoint = 0;
      SplicerStateMachine_ForceState(splicer->state_machine, 2);
    }
  }
  return 0;
}

BigDaddy *ThuggishSplicer_SetState(BigDaddy *splicer, int state_id) {
  if (state_id < 17) {
    return SplicerStateMachine_ForceState(splicer->state_machine, state_id);
  }
  return splicer;
}

int ThuggishSplicer_SlideAgainstEntity(ThuggishSplicer *splicer, Entity *other) {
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
    Vec3_Subtract((Vec3 *)difference, other->position, (Vec3 *)splicer->position);
    Vec3_Copy(&offset, (Vec3 *)difference);
    offset.y = 0;
    distance = Vec3_Length(&offset);
    if (other->radius + splicer->radius <= distance) {
      overlap = splicer->radius + other->radius + 0x50000 - distance;
      velocity_x = splicer->dodge_direction;
      if (overlap < 0) {
        overlap = 0;
      }
      scale = overlap >> 6;
      splicer->dodge_direction = (scale * (velocity_x >> 6) >> 10) * 64;
      splicer->velocity_z = (scale * (splicer->velocity_z >> 6) >> 10) * 64;
      return 1;
    }
    Vec3_Normalize(&offset);
    if ((unsigned int)(((int)ArcCos((int)Vec3_Dot(splicer->facing, &offset)) >> 16) - 151) < 49) {
      return 1;
    }
  }
  return 0;
}

int ThuggishSplicer_TryStandUp(BigDaddy *splicer) {
  int frame;

  if (AnimatedModel_GetAnimationSlot(splicer->model) == 9) {
    frame = AnimatedModel_GetCurrentFrame(splicer->model, 1, 0);
    if (AnimatedModel_GetFrameCount(splicer->model, 1, 0) == frame + 1) {
      splicer->is_dead = 0;
      return 1;
    }
  }
  return 0;
}

int ThuggishSplicer_Update(BigDaddy *splicer, Engine *engine) {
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
  BigDaddy *first_splicer;
  BigDaddy *second_splicer;
  BigDaddy *third_splicer;
  BigDaddy *fourth_splicer;
  AnimatedModel *same_model;
  BigDaddy *fifth_splicer;
  Model *weapon_model;

  if (splicer->is_defeated != 0) {
    if (AT(int, splicer, 924) != 0) {
      splicer->is_active = 1;
    } else {
      splicer->is_active = 0;
    }
    splicer->is_active_2 = 1;
  }
  if (splicer->is_active_2 != 0) {
    splicer->is_active = Game_IsEntityInWater(GetApp()->game, (EntityView4 *)splicer);
    if (splicer->is_defeated != 0) {
      if (AT(int, splicer, 924) != 0) {
        splicer->is_active = 1;
      } else {
        splicer->is_active = 0;
      }
      splicer->is_active_2 = 1;
    }
    if (splicer->is_active != 0) {
      AT(int, splicer, 64) = 1;
      ThuggishSplicer_UpdateNothing((ThuggishSplicer *)splicer);
    }
    has_corpse = AT(int, splicer, 560);
    if (has_corpse != 0 && splicer->loot_count == 0) {
      splicer->is_solid = 0;
    } else if (splicer->is_active == 0 && splicer->is_dead != 0 && has_corpse == 0) {
      if (splicer->player != NULL) {
        VCALL(splicer->player, ENTITY_DESTROY)(splicer->player, 1);
        splicer->player = NULL;
      }
      box = Model_Create(NULL, GetApp()->game->engine);
      splicer->player = (Entity *)box;
      Model_Load((ModelView *)box, "lock_box.m3d");
      Vec3_Copy((Vec3 *)&splicer->player->sector, (Vec3 *)splicer->position);
      VCALL(splicer->player, ENTITY_SET_NAME)(splicer->player, 0, 1);
      AT(int, splicer, 560) = 1;
    } else {
      Entity_UpdateModelVisibility((Entity *)splicer);
      first_splicer = splicer;
      VCALL(first_splicer, ENTITY_UPDATE_FLOOR_HEIGHT)(first_splicer);
      if (AT(int, splicer, 136) != 0) {
        sector_number = *(signed char *)&splicer->sector_index;
        if (sector_number != -1 && GetApp()->game->level->frame % 10 == 0) {
          for (i = 0;
               *(unsigned int *)&(sector_entry = (SectorSlot *)&GetApp()->game->sectors.items[splicer->sector_index])
                    ->sector->entities_2.count > i;
               i = (i + 1) & 255) {
            item_sector = (SectorSlot *)&GetApp()->game->sectors.items[splicer->sector_index];
            item = (Match *)&item_sector->sector->entities_2.items[i];
            entity = item->entity;
            if (entity->type == 28) {
              Vec3_Copy(&point, (Vec3 *)splicer->position);
              point.y -= 0x10000;
              if (entity->is_triggered == 0 && Bounds_ContainsPoint((Bounds2 *)((int)entity + 320), &point) != 0) {
                SendEntityEvent(GetApp()->game->dispatcher, (Entity *)splicer, entity, 0, 54,
                                (char *)splicer->position);
              }
            }
          }
        }
      }
      Entity_ApplyMovement((Entity *)splicer);
      if (ThuggishSplicer_UpdateScript((ThuggishSplicer *)splicer) == 0) {
        if (splicer->is_defeated != 0) {
          if (AT(int, splicer, 924) != 0) {
            if (*(unsigned short *)&splicer->distance_to_target == 6 ||
                *(unsigned short *)&splicer->distance_to_target == 7) {
              AnimatedModel_SetKeyEventValue(splicer->model, 2, 1, 0);
            }
            SplicerStateMachine_Update(splicer->state_machine, engine);
            second_splicer = splicer;
            STRCMP(VCALL(second_splicer, ENTITY_GET_NAME)(second_splicer), "box_splicer_babyjane01");
            third_splicer = splicer;
            if (STRCMP(VCALL(third_splicer, ENTITY_GET_NAME)(third_splicer), "box_splicer_cutscene_5") == 0) {
              fourth_splicer = splicer;
              VCALL(fourth_splicer, ENTITY_GET_POSITION)(&point, fourth_splicer);
              point.x = -8912896;
              point.z = -4629520;
              point.y = 0x130000;
              model = splicer->model;
              same_model = model;
              VCALL(same_model, MODEL_SET_ROTATION)(same_model, 0x870000, model->pitch, model->roll);
              Vec3_Copy((Vec3 *)&splicer->model->position, &point);
              splicer->position = (int)&splicer->previous_position;
              point.y = 0x170863;
              Steinman_SetPreviousPosition((Steinman *)splicer, &point);
              VCALL(splicer->model, MODEL_UPDATE)(splicer->model, 0, 1);
              splicer->is_dead = 1;
            }
            if (GetApp()->game->level_number == 0) {
              if (GetApp()->game->level->unknown_68 == 1) {
                door_frame = 1;
              } else {
                door_frame = 0;
              }
              AnimatedModel_SetKeyEventValue(splicer->model, 2, door_frame, 0);
            }
          } else {
            goto draw_extras;
          }
        }
        animate_function = splicer->model->methods->unknown_14 + (int)splicer->model->methods;
        if (splicer->is_dead == 0) {
          ((Function)animate_function)(splicer->model, 0, 1);
        } else {
          ((Function)animate_function)(splicer->model, 0, 1);
          if (GetApp()->game->level->state != 5 &&
              Player_IsFacingTarget((PlayerView3 *)AT(int, splicer, 712), (Target2 *)splicer) != 0) {
            AT(int, AT(int, splicer, 712), 712) = (int)splicer;
            Level_ChangeState(GetApp()->game->level, 5, 10);
          }
        }
        if (splicer->is_defeated == 0) {
          fifth_splicer = splicer;
          VCALL(fifth_splicer, ENTITY_GET_POSITION)(&point, fifth_splicer);
          if (splicer->is_solid != 0) {
            SplicerStateMachine_Update(splicer->state_machine, engine);
          }
          if (splicer->is_dead != 0) {
            splicer->is_moving = 0;
          } else {
            Steinman_SetPreviousPosition((Steinman *)splicer, &point);
            splicer->is_moving = 1;
            if (splicer->is_active == 0) {
              if (splicer->state_machine->current_state->state_id == 2) {
                alert_kind = AT(signed char, splicer, 1028);
                if (alert_kind != 4) {
                  goto check_health;
                }
              } else {
                goto check_health;
              }
            }
            if (*(unsigned int *)&GetApp()->game->sectors.count > splicer->sector_index) {
              own_sector = (SectorSlot *)&GetApp()->game->sectors.items[splicer->sector_index];
              Sector_OpenDoorsFor(own_sector->sector, (Visitor *)splicer);
            }
          }
        check_health:;
          if (splicer->health <= 0) {
            AT(int, splicer, 140) = 1;
            splicer->health = 0;
            if (splicer->state_machine->current_state->state_id != 7 &&
                splicer->state_machine->current_state->state_id != 6) {
              SplicerStateMachine_ChangeState(splicer->state_machine, 7, 0);
            }
          }
          if (splicer->is_dead == 0) {
            ThuggishSplicer_CheckStillTargeted((ThuggishSplicer *)splicer);
          }
          if (AT(unsigned short, splicer, 780) != 0) {
            weapon = (Model *)AT(int, splicer, 752);
            if (weapon != NULL) {
              weapon_model = weapon;
              VCALL(weapon_model, MODEL_UPDATE)(weapon_model, 0, 1);
              if (AT(unsigned short, splicer, 780) == 4) {
                VCALL(AT(int, splicer, 756), 20)(AT(int, splicer, 756), 0, 1);
              }
            }
          }
        }
      draw_extras:;
        if (AT(int, splicer, 760) != 0) {
          methods = (MethodOffsets *)*(int *)AT(int, splicer, 760);
          animate_offset = methods->animate_offset;
          ((Function)(animate_offset + (int)methods))(AT(int, splicer, 760), 0, 1);
        }
        animation = AnimatedModel_GetAnimationSlot(splicer->model);
        if (animation == 19) {
          splicer->move_speed = 0x4f2c0;
        } else if (!(animation == 20 || (animation == 21 || animation == 26))) {
          splicer->move_speed = 0;
        } else {
          splicer->move_speed = 0x20000;
        }
      }
    }
  }
  return 0;
}

// The thuggish splicer closes in and swings at its target.
int ThuggishSplicer_UpdateAttack(Enemy *splicer) {
  short damage;
  Grenade *variant;
  AnimatedModel *machine;
  int state_id;
  App *app;
  int result;

  if (GetApp()->game->level_number != 0 || STRCMP(splicer->name, "Splicer_Bread_1") != 0) {
  fight:;
    if (splicer->health > 0) {
      if (splicer->target->is_dead != NULL) {
        if (splicer->target != splicer->player_2) {
          splicer->target = splicer->player_2;
        } else {
          SplicerStateMachine_ForceState(splicer->state_machine_2, 11);
        }
      }
      if (AnimatedModel_IsAnimationFinished(splicer->model, 1, 0) != 0) {
        splicer->sidestep_count = 0;
        if (splicer->distance_to_target >= 0x3c0000) {
          SplicerStateMachine_ForceState(splicer->state_machine_2, 3);
        } else {
          variant = splicer->variant_2;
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
          SplicerStateMachine_ForceState(machine, state_id);
          AnimatedModel_FaceDirection(splicer->model, (Vec3 *)((int)splicer + 720));
        }
      } else {
        if (AnimatedModel_GetAnimationSlot(splicer->model) == 10 && splicer->distance_to_target > 0x140000 &&
            AnimatedModel_GetCurrentFrame(splicer->model, 1, 0) <= 10) {
          AnimatedModel_MoveForward(splicer->model, 0x60000);
        }
        if (AnimatedModel_GetCurrentFrame(splicer->model, 1, 0) == 7) {
          app = GetApp();
          VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 52);
          damage = GetApp()->game->level->values->thuggish_melee_damage;
          Enemy_UpdateTargetDistance(splicer);
          if (splicer->distance_to_target <= 0x1e0000) {
            SendEntityEvent(GetApp()->game->dispatcher, (Entity *)splicer, splicer->target, 0, 17, (char *)&damage);
            Camera_StartShake(GetApp()->game->level->camera, 2);
          }
          AnimatedModel_SetKeyEventValue(splicer->model, 1, 8, 0);
        }
        AnimatedModel_FaceDirection(splicer->model, (Vec3 *)((int)splicer + 720));
      }
    }
    result = 0;
    return result;
  }
  switch (*(signed char *)&splicer->player_2->sector_index) {
  case 4:
  case 6:
  case 7:
  case 9:
  case 11:
    goto fight;
  }
  if (AnimatedModel_GetAnimationSlot(splicer->model) != 18) {
    AnimatedModel_PlayAnimationSlot(splicer->model, 18, 1);
  }
  return 1;
}

int ThuggishSplicer_UpdateBackStep(Enemy *splicer) {
  if (splicer->health <= 0) {
    return 0;
  }
  Enemy_UpdateTargetDistance(splicer);
  if (AnimatedModel_GetAnimationSlot(splicer->model) != 21) {
    AnimatedModel_PlayAnimationSlot(splicer->model, 21, 1);
  }
  if (AnimatedModel_IsAnimationFinished(splicer->model, 1, 0) != 0 ||
      AnimatedModel_GetCurrentFrame(splicer->model, 1, 0) >= 6) {
    SplicerStateMachine_ForceState(splicer->state_machine_2, 3);
  }
  AnimatedModel_FaceDirection(splicer->model, (Vec3 *)((int)splicer + 720));
  AnimatedModel_MoveBackward(splicer->model, 0x18000);
  return 0;
}

int ThuggishSplicer_UpdateBurning(BigDaddy *splicer) {
  int is_in_hazard;
  int health;

  if (splicer->sidestep_count <= 0) {
    is_in_hazard = splicer->is_in_hazard;
    if (is_in_hazard == 0) {
      splicer->sidestep_count = 0;
      SplicerStateMachine_ChangeState(splicer->state_machine, 3, 0);
    }
  }
  splicer->sidestep_count--;
  if (splicer->is_in_hazard != 0) {
    health = splicer->health - GetApp()->game->level->values->hazard_damage;
    splicer->health = health;
    if (health == 0 || health < 0) {
      ThuggishSplicer_SetState(splicer, 7);
    }
  }
  return 0;
}

int ThuggishSplicer_UpdateChase(Enemy *splicer) {
  Vec3 point;
  Vec3 target_position;
  Vec3 *current_position;
  int z_address;
  TraceHit *trace;
  Entity *seen_entity;
  Entity *target;
  Enemy *object;

  if (Game_IsPauseBlocked(GetApp()->game) == 0) {
    if (AnimatedModel_GetAnimationSlot(splicer->model) != 18) {
      AnimatedModel_PlayAnimationSlot(splicer->model, 18, 1);
    }
  } else {
    if (splicer->behaviour == 10) {
      if (AnimatedModel_GetAnimationSlot(splicer->model) != 26) {
        AnimatedModel_PlayAnimationSlot(splicer->model, 26, 1);
      }
      current_position = splicer->position;
      point.x = current_position->x;
      point.y = current_position->y;
      point.z = current_position->z;
      point.x = AnimatedModel_GetBone(splicer->model, 16)->world_x;
      point.y = splicer->position->y;
      point.z = AnimatedModel_GetBone(splicer->model, 16)->world_z;
      if (AnimatedModel_GetCurrentFrame(splicer->model, 1, 0) == 3) {
        Effects_Add(GetApp()->game->level->effects, 9, &point, 2, NULL);
      }
    }
    if (LittleSister_StepAlongPath((Sister *)splicer, 0xa0000) != 0) {
      if (splicer->target == NULL) {
        splicer->target = splicer->player_2;
      }
      Enemy_UpdateTargetDistance(splicer);
      if (splicer->distance_to_target <= 0x140000) {
        VCALL(splicer->target, ENTITY_GET_POSITION)(&point, splicer->target);
        Vec3_Copy(splicer->position, &point);
        splicer->position->x += splicer->facing->x * 5;
        z_address = (int)&splicer->position->z;
        *(int *)z_address += splicer->facing->z * 5;
      }
      if (splicer->path.count == 0) {
        SplicerStateMachine_ForceState(splicer->state_machine_2, 16);
      }
    }
    Enemy_UpdateTargetDistance(splicer);
    splicer->is_charred = NULL;
    Vec3_Normalize((Vec3 *)((int)splicer + 720));
    object = splicer;
    VCALL(object, ENTITY_GET_POSITION)(&point, object);
    point.y += 0x60000;
    VCALL(splicer->target, ENTITY_GET_POSITION)(&target_position, splicer->target);
    target_position.y += 0x60000;
    trace = CollisionWorld_TraceSight(GetApp()->game->level->collision, &point, &target_position, (Entity *)splicer, 5);
    switch (trace->kind) {
    case 2:
      seen_entity = trace->entity;
      target = splicer->target;
      if (seen_entity != target) {
        break;
      }
    case 0:
      if (splicer->distance_to_target < 0x320000) {
        SplicerStateMachine_ForceState(splicer->state_machine_2, 4);
      }
      splicer->path.count = 0;
      Vec3List_Append(&splicer->path, splicer->target->position);
      splicer->path_index = 0;
      break;
    }
    AnimatedModel_FaceDirection(splicer->model, &splicer->move_direction);
  }
  return 0;
}

int ThuggishSplicer_UpdateCutsceneAction(BigDaddy *splicer) {
  if (AnimatedModel_IsAnimationFinished(splicer->model, 1, 0) != 0) {
    if (splicer->distance_to_target == 1) {
      splicer->is_active = 1;
      splicer->is_solid = 1;
      ThuggishSplicer_SetState(splicer, 6);
    } else if (splicer->distance_to_target != 2) {
      if (splicer->distance_to_target == 3) {
        splicer->is_active = 1;
        splicer->shot_cooldown = 0;
        splicer->is_dead = 1;
        ThuggishSplicer_SetState(splicer, 6);
      } else if (splicer->distance_to_target == 4) {
        splicer->is_active = 1;
        splicer->shot_cooldown = 0;
        ThuggishSplicer_SetState(splicer, 6);
      }
    } else {
      splicer->is_dead = 1;
      splicer->is_active = 0;
      ThuggishSplicer_SetState(splicer, 6);
      splicer->shot_cooldown = 1;
      splicer->is_solid = 0;
    }
  }
  if (*(unsigned short *)&splicer->distance_to_target == 5 && ThuggishSplicer_TryStandUp(splicer) != 0) {
    splicer->is_active = 1;
    splicer->shot_cooldown = 0;
    splicer->is_dead = 1;
    ThuggishSplicer_SetState(splicer, 6);
  }
  if (GetApp()->game->level_number == 1 && STRCMP(splicer->name, "box_splicer_cutscene_5") == 0) {
    if (AnimatedModel_GetAnimationSlot(splicer->model) != 9 && AnimatedModel_GetAnimationSlot(splicer->model) != 9) {
      AnimatedModel_PlayAnimationSlot(splicer->model, 9, 0);
    }
    VCALL(splicer->model, MODEL_UPDATE)(splicer->model, 0, 1);
    splicer->health = 0;
    SplicerStateMachine_ForceState(splicer->state_machine, 6);
  }
  return 1;
}

void ThuggishSplicer_UpdateFloorHeight(ThuggishSplicer *splicer) {
  splicer->floor_height = (int)splicer->model->position_y - 0x30000;
}

int ThuggishSplicer_UpdateLookout(Enemy *splicer) {
  if (splicer->behaviour == 5) {
    if (AnimatedModel_GetAnimationSlot(splicer->model) != 19) {
      AnimatedModel_PlayAnimationSlot(splicer->model, 19, 1);
    }
    splicer->move_speed = 0x40000;
    Enemy_Patrol(splicer, 0);
    AnimatedModel_FaceDirection(splicer->model, &splicer->move_direction);
    if (splicer->health <= 0) {
      SplicerStateMachine_ChangeState(splicer->state_machine_2, 7, 0);
      splicer->behaviour = 0;
    }
  }
  Enemy_CanSeeTarget(splicer);
  if (splicer->can_see_target != 0) {
    SplicerStateMachine_ChangeState(splicer->state_machine_2, 4, 0);
    splicer->behaviour = 0;
  }
  return 1;
}

int ThuggishSplicer_UpdateNothing(ThuggishSplicer *splicer) {
  if (splicer->is_active != 0) {
    AnimatedModel_GetAnimationSlot(splicer->model);
  }
  return 0;
}

int ThuggishSplicer_UpdatePatrol(Enemy *splicer) {
  Vec3 hand_position;
  Vec3List *path;
  int was_at_end;
  Vec3 *current_position;
  App *app;
  App *app2;

  if (splicer->is_defeated != 0) {
    splicer->is_active = 0;
  }
  path = &splicer->waypoints;
  if (splicer->behaviour == 10) {
    was_at_end = 0;
    if (splicer->waypoint_count - 1 == splicer->current_waypoint) {
      was_at_end = 1;
    }
    if (Enemy_Patrol(splicer, 0) == 0 && splicer->waypoint_count > 1) {
      if (AnimatedModel_GetAnimationSlot(splicer->model) != 26) {
        AnimatedModel_PlayAnimationSlot(splicer->model, 26, 1);
      }
    } else if (was_at_end != 0) {
      splicer->waypoint_count = 1;
      splicer->current_waypoint = 0;
      splicer->waypoints.count = 0;
      Vec3List_Append(path, splicer->position);
      Enemy_PlayAnimation(splicer, 18, 1);
    }
    if (AnimatedModel_GetAnimationSlot(splicer->model) == 26) {
      current_position = splicer->position;
      hand_position.x = current_position->x;
      hand_position.y = current_position->y;
      hand_position.z = current_position->z;
      hand_position.x = AnimatedModel_GetBone(splicer->model, 16)->world_x;
      hand_position.y = splicer->position->y;
      hand_position.z = AnimatedModel_GetBone(splicer->model, 16)->world_z;
      if (AnimatedModel_GetCurrentFrame(splicer->model, 1, 0) == 3) {
        Effects_Add(GetApp()->game->level->effects, 9, &hand_position, 2, NULL);
        app = GetApp();
        VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 25);
      }
    }
  }
  if (splicer->waypoint_count <= 1) {
    if (splicer->behaviour == 8 && splicer->has_pending_sound != 0) {
      app2 = GetApp();
      VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 4);
      splicer->has_pending_sound = 0;
    }
    if (AnimatedModel_GetAnimationSlot(splicer->model) != 18) {
      AnimatedModel_PlayAnimationSlot(splicer->model, 18, 1);
    }
    Enemy_CanSeeTarget(splicer);
    if (splicer->can_see_target != 0) {
    start_chase:;
      SplicerStateMachine_ForceState(splicer->state_machine_2, 3);
    }
  } else {
    if (Enemy_Patrol(splicer, 0) != 0 && splicer->waypoint_count - 1 == splicer->current_waypoint) {
      if (splicer->behaviour == 4) {
        splicer->waypoints.count = 0;
        Vec3List_Append(path, splicer->position);
        splicer->behaviour = 2;
        Enemy_PlayAnimation(splicer, 23, 1);
      }
      if (splicer->behaviour == 7) {
        SplicerStateMachine_ForceState(splicer->state_machine_2, 3);
      }
    }
    AnimatedModel_FaceDirection(splicer->model, &splicer->move_direction);
    Enemy_CanSeeTarget(splicer);
    if (splicer->can_see_target != 0) {
      goto start_chase;
    }
  }
  return 0;
}

// Handles a splicer's scripted entrance or ambush.
int ThuggishSplicer_UpdateScript(ThuggishSplicer *splicer) {
  Vec3 offset;
  Scratch8 scratch;
  int x;
  int y;
  int z;
  int one;
  int frame;
  AnimatedModel *model;
  Effects *effects;
  App *app;
  ThuggishSplicer *object;

  switch (splicer->behaviour) {
  case 6:
    if (splicer->is_dead == 0 && splicer->health > 0) {
      splicer->is_hidden = 0;
      Vec3_Subtract(&offset, (Vec3 *)&splicer->patrol_path.items[splicer->current_waypoint], (Vec3 *)splicer->position);
      offset.y = 0;
      if ((*(unsigned short *)&splicer->current_waypoint == 0 || *(unsigned short *)&splicer->current_waypoint == 1) &&
          AnimatedModel_GetAnimationSlot(splicer->model) != 19) {
        AnimatedModel_PlayAnimationSlot(splicer->model, 19, 1);
      }
      if (splicer->current_waypoint < 2) {
        x = offset.x >> 6;
        y = offset.y >> 6;
        z = offset.z >> 6;
        if (((x * x >> 10) + (y * y >> 10) + (z * z >> 10)) * 64 < 0x640000) {
          splicer->current_waypoint++;
        } else {
          Vec3_Normalize(&offset);
          AnimatedModel_FaceDirection(splicer->model, &offset);
          AnimatedModel_MoveForward(splicer->model, 0x10000);
          VCALL(splicer->model, MODEL_UPDATE)(splicer->model, 0, 1);
        }
      } else {
        if (AnimatedModel_GetAnimationSlot(splicer->model) != 27) {
          AnimatedModel_PlayAnimationSlot(splicer->model, 27, 1);
        }
        one = 1;
        Vec3_Copy((Vec3 *)splicer->position, (Vec3 *)&splicer->patrol_path.items[1]);
        Vec3_Subtract((Vec3 *)&scratch, (Vec3 *)&splicer->patrol_path.items[1], (Vec3 *)&splicer->patrol_path.items[2]);
        Vec3_Copy(&offset, (Vec3 *)&scratch);
        AnimatedModel_SetYaw2(splicer->model, NULL);
        VCALL(splicer->model, MODEL_UPDATE)(splicer->model, 0, 1);
        frame = AnimatedModel_GetCurrentFrame(splicer->model, 1, 0);
        if (frame > AnimatedModel_GetFrameCount(splicer->model, 1, 0) - 1) {
          Vec3List_RemoveAt(&splicer->patrol_path, 0);
          Vec3List_RemoveAt(&splicer->patrol_path, 0);
          splicer->current_waypoint = 0;
          model = splicer->model;
          splicer->position = (int)&model->position;
          *(int *)splicer->position = AnimatedModel_GetBone(model, 17)->world_x;
          AT(int, splicer->position, 4) = AnimatedModel_GetBone(splicer->model, 17)->world_y;
          AT(int, splicer->position, 8) = AnimatedModel_GetBone(splicer->model, 17)->world_z;
          object = splicer;
          VCALL(object, ENTITY_UPDATE_FLOOR_HEIGHT)(object);
          splicer->behaviour = 7;
          splicer->is_hidden = one;
        } else {
          splicer->position = (int)&splicer->offset;
          *(int *)splicer->position = AnimatedModel_GetBone(splicer->model, 17)->world_x;
          AT(int, splicer->position, 4) = AnimatedModel_GetBone(splicer->model, 17)->world_y;
          AT(int, splicer->position, 8) = AnimatedModel_GetBone(splicer->model, 17)->world_z;
        }
      }
      return 1;
    }
    splicer->behaviour = 0;
    break;
  case 5:
    if (splicer->state_machine->current_state->state_id == 9) {
      break;
    }
    if (splicer->can_see_target == 0) {
      effects = GetApp()->game->level->effects;
      scratch.thuggish_splicer = splicer;
      Effects_Add(effects, 19, (Vec3 *)splicer->position, 70, (OwnerObject *)scratch.thuggish_splicer);
      SplicerStateMachine_ChangeState(splicer->state_machine, 9, 0);
      if (splicer->has_pending_sound != 0) {
        app = GetApp();
        VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 28);
        splicer->has_pending_sound = 0;
      }
    } else {
      SplicerStateMachine_ChangeState(splicer->state_machine, 4, 0);
    }
    break;
  }
  return 0;
}

int ThuggishSplicer_UpdateScriptedAction(BigDaddy *splicer) {
  if (AnimatedModel_IsAnimationFinished(splicer->model, 1, 0) != 0) {
    if (splicer->distance_to_target == 1) {
      splicer->is_active = 1;
      splicer->is_solid = 1;
      ThuggishSplicer_SetState(splicer, 6);
    } else if (splicer->distance_to_target != 2) {
      if (splicer->distance_to_target == 3) {
        splicer->is_active = 1;
        splicer->shot_cooldown = 0;
        splicer->is_dead = 1;
        ThuggishSplicer_SetState(splicer, 6);
      } else if (splicer->distance_to_target == 4) {
        splicer->is_active = 1;
        splicer->shot_cooldown = 0;
        ThuggishSplicer_SetState(splicer, 6);
      }
    } else {
      splicer->is_dead = 1;
      splicer->is_active = 0;
      ThuggishSplicer_SetState(splicer, 6);
      splicer->shot_cooldown = 1;
      splicer->is_solid = 0;
    }
  }
  if (*(unsigned short *)&splicer->distance_to_target == 5 && ThuggishSplicer_TryStandUp(splicer) != 0) {
    splicer->is_active = 1;
    splicer->shot_cooldown = 0;
    splicer->is_dead = 1;
    ThuggishSplicer_SetState(splicer, 6);
  }
  return 1;
}

int ThuggishSplicer_UpdateSearch(Enemy *splicer) {
  int sight_range;
  Vec3 offset;
  Vec3 point;
  Vec3 from;
  Vec3 to;
  int zero;
  int is_too_high;
  int radius;
  TraceHit *trace;
  Entity *seen_entity;
  Entity *target;
  int time;
  int choice;
  Enemy *object;
  Enemy *viewer;
  Enemy *wanderer;

  if (GetApp()->game->level_number == 0 && STRCMP(splicer->name, "Splicer_Bread_1") == 0) {
    switch (*(signed char *)&splicer->player_2->sector_index) {
    default:
      if (AnimatedModel_GetAnimationSlot(splicer->model) != 18) {
        AnimatedModel_PlayAnimationSlot(splicer->model, 18, 1);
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
  VCALL(object, ENTITY_GET_POSITION)(&point, object);
  VCALL(splicer->target, ENTITY_GET_POSITION)(&from, splicer->target);
  Vec3_Subtract(&offset, &point, &from);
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
  if (Enemy_CanNotice((Enemy6 *)splicer, (Target7 *)splicer->target, &sight_range, 0, 0x1680000, to.x) == 0) {
    splicer->can_see_target = 0;
    splicer->distance_to_target = 0x10000000;
  wander:;
    if (splicer->path.count == 0) {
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
      Vec3_Add(&point, splicer->position, &offset);
      wanderer = splicer;
      VCALL(wanderer, ENTITY_GET_POSITION)(&from, wanderer);
      from.y += 0x60000;
      to.x = point.x;
      to.y = point.y;
      to.z = point.z;
      to.y += 0x60000;
      if (CollisionWorld_TraceSight(GetApp()->game->level->collision, &from, &to, (Entity *)splicer, 5)->kind == 0) {
        Vec3List_Append(&splicer->path, &point);
      }
    }
  } else {
    viewer = splicer;
    VCALL(viewer, ENTITY_GET_POSITION)(&offset, viewer);
    VCALL(splicer->target, ENTITY_GET_POSITION)(&point, splicer->target);
    radius = splicer->radius;
    trace = CollisionWorld_TraceSight(GetApp()->game->level->collision, &offset, &point, (Entity *)splicer, 5);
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
    Enemy_UpdateTargetDistance(splicer);
    if (splicer->can_see_target != 0) {
      SplicerStateMachine_ForceState(splicer->state_machine_2, 3);
    } else {
      goto wander;
    }
  }
  if (splicer->path.count == 0) {
    if (AnimatedModel_GetAnimationSlot(splicer->model) != 18) {
      AnimatedModel_PlayAnimationSlot(splicer->model, 18, 1);
    }
  } else {
    if (AnimatedModel_GetAnimationSlot(splicer->model) != 21) {
      AnimatedModel_PlayAnimationSlot(splicer->model, 21, 1);
    }
    Enemy_FollowPath(splicer);
    AnimatedModel_FaceDirection(splicer->model, &splicer->move_direction);
  }
  return 0;
}

int ThuggishSplicer_UpdateSidestep(Enemy *splicer) {
  int count;

  if (splicer->health <= 0) {
    return 0;
  }
  Enemy_UpdateTargetDistance(splicer);
  if (splicer->distance_to_target >= 0x3c0000) {
    SplicerStateMachine_ForceState(splicer->state_machine_2, 3);
  } else {
    if (AnimatedModel_IsAnimationFinished(splicer->model, 1, 0) != 0) {
      count = splicer->sidestep_count;
      splicer->sidestep_count = count + 1;
    }
    if (splicer->sidestep_count < 3) {
      switch (splicer->sidestep_count) {
      case 2:
        if (AnimatedModel_GetAnimationSlot(splicer->model) != 20) {
          AnimatedModel_PlayAnimationSlot(splicer->model, 20, 1);
        }
        AnimatedModel_MoveRight(splicer->model, 0x18000);
        goto check_finished;
      case 1:
        if (AnimatedModel_GetAnimationSlot(splicer->model) != 21) {
          AnimatedModel_PlayAnimationSlot(splicer->model, 21, 1);
        }
        AnimatedModel_MoveBackward(splicer->model, 0x18000);
        goto check_finished;
      }
    } else {
    check_finished:;
      if (splicer->sidestep_count > 3) {
        SplicerStateMachine_ForceState(splicer->state_machine_2, 3);
      }
    }
    AnimatedModel_FaceDirection(splicer->model, (Vec3 *)((int)splicer + 720));
  }
  return 0;
}

int ThuggishSplicer_UpdateStrafe(Enemy *splicer) {
  int speed;

  if (splicer->health > 0) {
    Enemy_UpdateTargetDistance(splicer);
    if (AnimatedModel_GetAnimationSlot(splicer->model) != 20) {
      AnimatedModel_PlayAnimationSlot(splicer->model, 20, 1);
    }
    if (AnimatedModel_IsAnimationFinished(splicer->model, 1, 0) != 0) {
      SplicerStateMachine_ForceState(splicer->state_machine_2, 3);
    }
    AnimatedModel_FaceDirection(splicer->model, (Vec3 *)((int)splicer + 720));
    if ((int)splicer->variant_2 == 1) {
      speed = -65536;
    } else {
      speed = 0x10000;
    }
    AnimatedModel_MoveRight(splicer->model, speed);
  }
  return 0;
}

Quad *ThuggishSplicer_Destroy(ThuggishSplicer *splicer, int free_memory) {
  unsigned int index;
  Slot23 *slot;
  DoomedState *state;
  Quad *result;
  DoomedState *doomed_state;

  splicer->methods = (int)ThuggishSplicer_methods;
  if (splicer->state_machine != NULL) {
    VCALL(splicer->state_machine, MODEL_DESTROY)(splicer->state_machine, 1);
    splicer->state_machine = NULL;
  }
  if (splicer->corpse_model != NULL) {
    VCALL(splicer->corpse_model, MODEL_DESTROY)(splicer->corpse_model, 1);
    splicer->corpse_model = NULL;
  }
  index = 0;
  do {
    slot = (Slot23 *)((int)splicer + index * 4);
    state = slot->doomed_state;
    if (state != NULL) {
      doomed_state = state;
      VCALL(doomed_state, OBJECT_DESTROY)(doomed_state, 1);
      slot->doomed_state = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 17);
  splicer->patrol_path.count = 0;
  Array_Destruct((int)splicer + 888, (int)splicer + 792, -12, (int)PointSlot_Destroy);
  result = AnimatedEntity_Destroy((EntityView *)splicer, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)splicer);
  }
  return result;
}

void Splicer_AttachMask(Splicer6 *splicer, unsigned int mask) {
  Model *model;
  int name_offset;
  char *file_name;
  Holder *holder;

  if (mask <= 1) {
    return;
  }
  model = Model_Create(NULL, GetApp()->game->engine);
  if (mask == 2) {
    name_offset = 0x8a260;
  }
  splicer->model = model;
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
  holder = (Holder *)&splicer->animated_model;
  AnimatedModel_AttachToBone((AnimatedModel *)holder->methods, AnimatedModel_GetBone(splicer->animated_model, 0),
                             holder->attachment, 4);
}

void Splicer_AttachMask2(Splicer7 *splicer, unsigned int mask_kind) {
  Model *model;
  int name_offset;
  char *file_name;
  BodySlot *body_slot;

  if (mask_kind <= 1) {
    return;
  }
  model = Model_Create(NULL, GetApp()->game->engine);
  if (mask_kind == 2) {
    name_offset = 0x8ab14;
  }
  splicer->model = model;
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
  body_slot = (BodySlot *)&splicer->animated_model;
  AnimatedModel_AttachToBone(body_slot->animated_model, AnimatedModel_GetBone(splicer->animated_model, 0),
                             body_slot->attachment, 4);
}

void Splicer_AttachMask3(Splicer8 *splicer, unsigned int mask_type) {
  Model *mask;
  int name_offset;
  char *file_name;
  Attachment2 *attachment;

  if (mask_type <= 1) {
    return;
  }
  mask = Model_Create(NULL, GetApp()->game->engine);
  if (mask_type == 2) {
    name_offset = 0x896c8;
  }
  splicer->model = mask;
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
  attachment = (Attachment2 *)&splicer->animated_model;
  AnimatedModel_AttachToBone(attachment->animated_model, AnimatedModel_GetBone(splicer->animated_model, 0),
                             attachment->attachment, 4);
}

int Splicer_CheckSight(SightEnemy *splicer) {
  splicer->unknown_2dc = 0;
  if (splicer->unknown_3c == 0) {
    splicer->can_see_target = 0;
  } else {
    Enemy_UpdateTargetVisibility(splicer, splicer->unknown_3c);
  }
  return splicer->can_see_target;
}

// Leaves a searchable body with the enemy's loot behind.
void Splicer_DropLoot(Enemy *splicer) {
  char prop_name[100];
  Vec3 position;
  Entity *prop;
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
    prop = (Entity *)Prop_Create(NULL, prop_name, 0);
    Entity_SetType((EntityView5 *)prop, 25);
    prop->unknown_17c = 99;
    Prop_LoadModel((MedicalLever *)prop);
    prop->is_solid = 1;
    prop->is_active_2 = 1;
    self_for_position = splicer;
    VCALL(self_for_position, ENTITY_GET_POSITION)(&position, self_for_position);
    Entity_SetPosition((EntityPosition *)prop, &position);
    prop->unknown_20c = 1;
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
          prop->unknown_164 = 0;
          goto set_flags;
        }
      }
    }
    prop->unknown_164 = 1;
  set_flags:;
    prop->unknown_284 = 1;
    for (i = 0; *(unsigned int *)&GetApp()->game->sectors.count > i; i = (i + 1) & 255) {
      sector_entry = (SectorSlot *)&GetApp()->game->sectors.items[i];
      sector = sector_entry->sector;
      self_in_sector = splicer;
      VCALL(self_in_sector, ENTITY_GET_POSITION)(&position, self_in_sector);
      if (Bounds_ContainsPoint((Bounds2 *)((int)sector + 624), &position) != 0) {
        new_count = sector->entities_2.count + 1;
        if (*(unsigned int *)&sector->entities_2.capacity < new_count) {
          new_capacity = sector->entities_2.capacity + sector->entities_2.growth;
          sector->entities_2.capacity = new_capacity;
          if (new_capacity < new_count) {
            sector->entities_2.capacity = new_count;
          }
          sector->entities_2.items = REALLOC(sector->entities_2.items, sector->entities_2.capacity * 4);
        }
        index = sector->entities_2.count;
        sector->entities_2.count = index + 1;
        sector->entities_2.items[index] = prop;
      }
    }
  }
  splicer->is_solid = 0;
}

void Splicer_DropLoot2(Enemy *splicer) {
  char prop_name[100];
  Vec3 position;
  Entity *prop;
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
    prop = (Entity *)Prop_Create(NULL, prop_name, 0);
    Entity_SetType((EntityView5 *)prop, 25);
    prop->unknown_17c = 99;
    Prop_LoadModel((MedicalLever *)prop);
    prop->is_solid = 1;
    prop->is_active_2 = 1;
    self_for_position = splicer;
    VCALL(self_for_position, ENTITY_GET_POSITION)(&position, self_for_position);
    Entity_SetPosition((EntityPosition *)prop, &position);
    prop->unknown_20c = 1;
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
          prop->unknown_164 = 0;
          goto set_flags;
        }
      }
    }
    prop->unknown_164 = 1;
  set_flags:;
    prop->unknown_284 = 1;
    for (i = 0; *(unsigned int *)&GetApp()->game->sectors.count > i; i = (i + 1) & 255) {
      sector_entry = (SectorSlot *)&GetApp()->game->sectors.items[i];
      sector = sector_entry->sector;
      self_in_sector = splicer;
      VCALL(self_in_sector, ENTITY_GET_POSITION)(&position, self_in_sector);
      if (Bounds_ContainsPoint((Bounds2 *)((int)sector + 624), &position) != 0) {
        new_count = sector->entities_2.count + 1;
        if (*(unsigned int *)&sector->entities_2.capacity < new_count) {
          new_capacity = sector->entities_2.capacity + sector->entities_2.growth;
          sector->entities_2.capacity = new_capacity;
          if (new_capacity < new_count) {
            sector->entities_2.capacity = new_count;
          }
          sector->entities_2.items = REALLOC(sector->entities_2.items, sector->entities_2.capacity * 4);
        }
        index = sector->entities_2.count;
        sector->entities_2.count = index + 1;
        sector->entities_2.items[index] = prop;
      }
    }
  }
  splicer->is_solid = 0;
}

void Splicer_DropLoot3(Enemy *splicer) {
  char prop_name[100];
  Vec3 position;
  Entity *prop;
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
    prop = (Entity *)Prop_Create(NULL, prop_name, 0);
    Entity_SetType((EntityView5 *)prop, 25);
    prop->unknown_17c = 99;
    Prop_LoadModel((MedicalLever *)prop);
    prop->is_solid = 1;
    prop->is_active_2 = 1;
    self_for_position = splicer;
    VCALL(self_for_position, ENTITY_GET_POSITION)(&position, self_for_position);
    Entity_SetPosition((EntityPosition *)prop, &position);
    prop->unknown_20c = 1;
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
          prop->unknown_164 = 0;
          goto set_flags;
        }
      }
    }
    prop->unknown_164 = 1;
  set_flags:;
    prop->unknown_284 = 1;
    for (i = 0; *(unsigned int *)&GetApp()->game->sectors.count > i; i = (i + 1) & 255) {
      sector_entry = (SectorSlot *)&GetApp()->game->sectors.items[i];
      sector = sector_entry->sector;
      self_in_sector = splicer;
      VCALL(self_in_sector, ENTITY_GET_POSITION)(&position, self_in_sector);
      if (Bounds_ContainsPoint((Bounds2 *)((int)sector + 624), &position) != 0) {
        new_count = sector->entities_2.count + 1;
        if (*(unsigned int *)&sector->entities_2.capacity < new_count) {
          new_capacity = sector->entities_2.capacity + sector->entities_2.growth;
          sector->entities_2.capacity = new_capacity;
          if (new_capacity < new_count) {
            sector->entities_2.capacity = new_count;
          }
          sector->entities_2.items = REALLOC(sector->entities_2.items, sector->entities_2.capacity * 4);
        }
        index = sector->entities_2.count;
        sector->entities_2.count = index + 1;
        sector->entities_2.items[index] = prop;
      }
    }
  }
  splicer->is_solid = 0;
}

Enemy *Splicer_Electrocute(Splicer10 *splicer) {
  Vec3 origin;
  App *app;
  int kind;
  BrewHelpers *helpers;
  int duration;
  Effects *effects;

  app = GetApp();
  VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 11);
  splicer->unknown_396 = 0;
  splicer->unknown_398 = 0;
  kind = splicer->kind;
  helpers = GET_HELPER();
  if (kind == 4) {
    duration = helpers->GetAppInstance()->game->level->values->unknown_b8;
  } else {
    duration = helpers->GetAppInstance()->game->level->values->unknown_3a;
  }
  splicer->duration = duration;
  effects = GetApp()->game->level->effects;
  origin.x = 0;
  origin.y = 0;
  origin.z = 0;
  Effects_Add(effects, 17, &origin, 1, (OwnerObject *)splicer);
  return AnimatedModel_PlayAnimationSlot(splicer->animated_model, 4, 1);
}

int Splicer_EnterElectrified(Enemy *splicer) {
  Vec3 origin;
  App *app;
  App *app2;
  Effects *effects;

  if (splicer->behaviour == 8) {
    app = GetApp();
    VCALL(app->game->sound, SOUND_STOP_ALL)(app->game->sound, 0);
  }
  if (AnimatedModel_GetAnimationSlot(splicer->model) != 14) {
    AnimatedModel_PlayAnimationSlot(splicer->model, 14, 1);
  }
  app2 = GetApp();
  VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 11);
  effects = GetApp()->game->level->effects;
  origin.x = 0;
  origin.y = 0;
  origin.z = 0;
  splicer->kind = (signed char)Effects_Add(effects, 17, &origin, 1, (OwnerObject *)splicer);
  splicer->sidestep_count = GetApp()->game->level->values->unknown_10;
  return 0;
}

int Splicer_FaceWaypoint(Splicer15 *splicer) {
  int offset[3];

  Vec3_Subtract((Vec3 *)offset, &splicer->offset[splicer->unknown_2cc], (Vec3 *)&splicer->animated_model->position);
  Vec3_Copy(&splicer->offset_2, (Vec3 *)offset);
  Vec3_Normalize(&splicer->offset_2);
  AnimatedModel_FaceDirection(splicer->animated_model, &splicer->offset_2);
  if (AT(int, splicer->animated_model, 1264) != 3) {
    AnimatedModel_PlayAnimationSlot(splicer->animated_model, 3, 1);
  }
  return 1;
}

void Splicer_LoadAnimations(Splicer5 *splicer) {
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
  unsigned int slot;
  unsigned int index;
  char *file_name;

  splicer->unknown_39c = 1;
  slot = 0;
  do {
    STRCPY((int)anim_splicer_babyjane_steinman_cutscene + slot * 60, empty_path);
    slot = (slot + 1) & 255;
  } while (slot < 28);
  if (splicer->unknown_80 != 0) {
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
      AnimatedModel_SetAnimationName(splicer->animated_model, file_name, index);
    }
    index = (index + 1) & 255;
  } while (index < 28);
  if (splicer->unknown_80 != 0) {
    splicer->unknown_39c = 0;
  }
  ThuggishSplicer_SetState((BigDaddy *)splicer, 1);
}

int Splicer_LoadModels(Enemy *splicer, int kind, int weapon) {
  Vec3 axis;
  unsigned int kind_index;
  AnimatedModel *body;
  char *body_file;
  AnimatedModel *posed_body;
  Model *weapon_model;
  char *weapon_file;

  splicer->model = AnimatedModel_Create(NULL, GetApp()->game->engine);
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  AnimatedModel_SetRight(splicer->model, &axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  AnimatedModel_SetForward(splicer->model, &axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  AnimatedModel_SetUp(splicer->model, &axis);
  kind_index = kind & 255;
  splicer->kind_2 = (signed char)kind;
  switch (kind_index) {
  default:;
  case 0:
  case 1:
  case 6:
    body = splicer->model;
    body_file = "babyjane_splicer_idle.m3d";
    break;
  case 2:
    body = splicer->model;
    body_file = "splicer_bread.m3d";
    break;
  case 3:
    body = splicer->model;
    body_file = "ladysmith_splicer_idle.m3d";
    break;
  case 4:
    body = splicer->model;
    body_file = "grossman_splicer.m3d";
    break;
  case 5:
    body = splicer->model;
    body_file = "johny_johny_cut_scene.m3d";
    break;
  case 7:
    body = splicer->model;
    body_file = "babyjane_johny_cut_scene.m3d";
    break;
  }
  AnimatedModel_Load(body, body_file);
  VCALL(splicer->model, MODEL_SET_SCALE)(splicer->model, 0, 0, 0);
  VCALL(splicer->model, MODEL_SET_ROTATION)(splicer->model, 0, 0, 0);
  axis.y = 0;
  axis.x = 0x10000;
  axis.z = 0;
  AnimatedModel_SetRight(splicer->model, &axis);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  AnimatedModel_SetForward(splicer->model, &axis);
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  AnimatedModel_SetUp(splicer->model, &axis);
  posed_body = splicer->model;
  splicer->position = (Vec3 *)&posed_body->position;
  splicer->facing = &posed_body->forward;
  splicer->right = &posed_body->right;
  *(short *)&splicer->is_angry = weapon;
  splicer->player_4 = NULL;
  splicer->is_corpse = 0;
  if (splicer->is_angry != 0) {
    weapon_model = Model_Create(NULL, GetApp()->game->engine);
    splicer->model_2 = weapon_model;
    switch (*(short *)&splicer->is_angry) {
    default:
      weapon_file = "wrench.m3d";
      break;
    case 1:
      if (splicer->is_defeated != 0) {
        weapon_model = splicer->model_2;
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
      weapon_model = Model_Create(NULL, GetApp()->game->engine);
      splicer->wait_timer = weapon_model;
      weapon_file = "hooks.m3d";
      break;
    case 0:
    case 6:
      weapon_file = "wrench.m3d";
      break;
    }
  load_weapon:;
    Model_Load((ModelView *)weapon_model, weapon_file);
    AnimatedModel_AttachToBone(splicer->model, AnimatedModel_GetBone(splicer->model, 0), (Attachment *)splicer->model_2,
                               16);
    if (splicer->is_angry == 4) {
      AnimatedModel_AttachToBone(splicer->model, AnimatedModel_GetBone(splicer->model, 0),
                                 (Attachment *)splicer->wait_timer, 10);
    }
  }
  splicer->sector = 65535;
  Splicer_LoadAnimations((Splicer5 *)splicer);
  return 0;
}

void Splicer_LoadShineModel(Splicer17 *splicer) {
  Model3 *model;
  Model3 *shine;

  model = (Model3 *)Model_Create(NULL, GetApp()->game->engine);
  splicer->model = model;
  Model_Load((ModelView *)model, "nitro_splicer_shine.m3d");
  VCALL(splicer->model, MODEL_SET_SCALE)(splicer->model, 0, 0, 0);
  VCALL(splicer->model, MODEL_SET_ROTATION)(splicer->model, 0, 0, 0);
  shine = splicer->model;
  shine->unknown_5c = 0x10000;
  shine->unknown_60 = 0x10000;
  shine->unknown_64 = 0x10000;
}

int Splicer_PlayDeathCry(Enemy *splicer) {
  BrewHelpers *helpers;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  Enemy *animation;

  helpers = GET_HELPER();
  switch (splicer->kind_2) {
  case 4:
    app = helpers->GetAppInstance();
    VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 40);
    break;
  case 1:
    app4 = helpers->GetAppInstance();
    VCALL(app4->game->sound, SOUND_PLAY)(app4->game->sound, 37);
    break;
  case 2:
    app3 = helpers->GetAppInstance();
    VCALL(app3->game->sound, SOUND_PLAY)(app3->game->sound, 39);
    break;
  case 3:
    app2 = helpers->GetAppInstance();
    VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 38);
    break;
  }
  animation = (Enemy *)AnimatedModel_GetAnimationSlot(splicer->model);
  if (((int)animation != 17 || AnimatedModel_IsAnimationFinished(splicer->model, 1, 0) != 0 || (int)animation != 17) &&
      AnimatedModel_GetAnimationSlot(splicer->model) != 17) {
    AnimatedModel_PlayAnimationSlot(splicer->model, 17, 1);
  }
  AnimatedModel_FaceDirection(splicer->model, &splicer->move_direction);
  return 0;
}

// Picks the splicer's idle scene animation from its setup and name.
int Splicer_PlayScriptedAnimation(Enemy *splicer) {
  Vec3 velocity;
  AnimatedModel *model;
  int animation;
  Enemy *self_bread;
  Enemy *self_bread_first;
  Enemy *self_bread_second;
  Enemy *self_box;

  switch (splicer->distance_to_target_2) {
  default:
    break;
  case 1:
    velocity.x = 0;
    velocity.y = 0;
    velocity.z = 0;
    Entity_SetPosition((EntityPosition *)splicer, &velocity);
    AnimatedModel_PlayAnimationSlot(splicer->model, 0, 0);
    VCALL(splicer->model, MODEL_UPDATE)(splicer->model, 0, 1);
    AnimatedModel_SetKeyEventValue(splicer->model, 1, AnimatedModel_GetFrameCount(splicer->model, 1, 0) - 1, 0);
    break;
  case 2:
    self_box = splicer;
    if (STRCMP(VCALL(self_box, ENTITY_GET_NAME)(self_box), "box_splicer_bread01") != 0) {
      if (AnimatedModel_GetAnimationSlot(splicer->model) != 2) {
        model = splicer->model;
        animation = 2;
        AnimatedModel_PlayAnimationSlot(model, animation, 0);
      }
    } else if (AnimatedModel_GetAnimationSlot(splicer->model) != 1) {
      model = splicer->model;
      animation = 1;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
    }
    break;
  case 3:
    if (AnimatedModel_GetAnimationSlot(splicer->model) != 3) {
      AnimatedModel_PlayAnimationSlot(splicer->model, 3, 0);
    }
    velocity.x = 0;
    velocity.y = 0;
    velocity.z = 0;
    Entity_SetPosition((EntityPosition *)splicer, &velocity);
    VCALL(splicer->model, MODEL_UPDATE)(splicer->model, 0, 1);
    AnimatedModel_SetKeyEventValue(splicer->model, 1, AnimatedModel_GetFrameCount(splicer->model, 1, 0) - 1, 0);
    break;
  case 4:
    if (AnimatedModel_GetAnimationSlot(splicer->model) != 4) {
      model = splicer->model;
      animation = 4;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
    }
    break;
  case 5:
    if (AnimatedModel_GetAnimationSlot(splicer->model) != 9) {
      model = splicer->model;
      animation = 9;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
    }
    break;
  case 6:
    if (AnimatedModel_GetAnimationSlot(splicer->model) != 5) {
      model = splicer->model;
      animation = 5;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
    }
    break;
  case 7:
    self_bread = splicer;
    if (STRCMP(VCALL(self_bread, ENTITY_GET_NAME)(self_bread), "box_splicer_babyjane01") == 0) {
      if (AnimatedModel_GetAnimationSlot(splicer->model) != 7) {
        model = splicer->model;
        animation = 7;
        AnimatedModel_PlayAnimationSlot(model, animation, 0);
      }
    } else {
      self_bread_first = splicer;
      if (STRCMP(VCALL(self_bread_first, ENTITY_GET_NAME)(self_bread_first), "box_splicer_bread01") == 0) {
        if (AnimatedModel_GetAnimationSlot(splicer->model) != 6) {
          model = splicer->model;
          animation = 6;
          AnimatedModel_PlayAnimationSlot(model, animation, 0);
        }
      } else {
        self_bread_second = splicer;
        if (STRCMP(VCALL(self_bread_second, ENTITY_GET_NAME)(self_bread_second), "box_splicer_bread02") != 0 ||
            AnimatedModel_GetAnimationSlot(splicer->model) == 8) {
          return 0;
        }
        model = splicer->model;
        animation = 8;
        AnimatedModel_PlayAnimationSlot(model, animation, 0);
      }
    }
  case 0:
    break;
  }
  return 0;
}

int Splicer_PlayStateAnimation(Enemy *splicer) {
  AnimatedModel *model;
  int animation;
  Enemy *self_a;
  Enemy *self_b;
  Enemy *self_c;
  Enemy *self;

  switch (splicer->distance_to_target_2) {
  default:
    break;
  case 1:
    model = splicer->model;
    animation = 0;
    AnimatedModel_PlayAnimationSlot(model, animation, 0);
    break;
  case 2:
    self = splicer;
    if (STRCMP(VCALL(self, ENTITY_GET_NAME)(self), "box_splicer_bread01") != 0) {
      if (AnimatedModel_GetAnimationSlot(splicer->model) != 2) {
        model = splicer->model;
        animation = 2;
        AnimatedModel_PlayAnimationSlot(model, animation, 0);
      }
    } else if (AnimatedModel_GetAnimationSlot(splicer->model) != 1) {
      model = splicer->model;
      animation = 1;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
    }
    break;
  case 3:
    if (AnimatedModel_GetAnimationSlot(splicer->model) != 3) {
      model = splicer->model;
      animation = 3;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
    }
    break;
  case 4:
    if (AnimatedModel_GetAnimationSlot(splicer->model) != 4) {
      model = splicer->model;
      animation = 4;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
    }
    break;
  case 5:
    if (AnimatedModel_GetAnimationSlot(splicer->model) != 9) {
      model = splicer->model;
      animation = 9;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
    }
    break;
  case 6:
    if (AnimatedModel_GetAnimationSlot(splicer->model) != 5) {
      model = splicer->model;
      animation = 5;
      AnimatedModel_PlayAnimationSlot(model, animation, 0);
    }
    break;
  case 7:
    self_a = splicer;
    if (STRCMP(VCALL(self_a, ENTITY_GET_NAME)(self_a), "box_splicer_babyjane01") == 0) {
      if (AnimatedModel_GetAnimationSlot(splicer->model) != 7) {
        model = splicer->model;
        animation = 7;
        AnimatedModel_PlayAnimationSlot(model, animation, 0);
      }
    } else {
      self_b = splicer;
      if (STRCMP(VCALL(self_b, ENTITY_GET_NAME)(self_b), "box_splicer_bread01") == 0) {
        if (AnimatedModel_GetAnimationSlot(splicer->model) != 6) {
          model = splicer->model;
          animation = 6;
          AnimatedModel_PlayAnimationSlot(model, animation, 0);
        }
      } else {
        self_c = splicer;
        if (STRCMP(VCALL(self_c, ENTITY_GET_NAME)(self_c), "box_splicer_bread02") != 0 ||
            AnimatedModel_GetAnimationSlot(splicer->model) == 8) {
          return 0;
        }
        model = splicer->model;
        animation = 8;
        AnimatedModel_PlayAnimationSlot(model, animation, 0);
      }
    }
  case 0:
    break;
  }
  return 0;
}

int Splicer_PlayThrowAnimation(Enemy *splicer) {
  if (AT(int, splicer->model, 1264) != 5) {
    AnimatedModel_PlayAnimationSlot(splicer->model, 5, 1);
  }
  return 1;
}

// Gives a few named splicers their special scripted behaviour.
void Splicer_SetScriptedRole(SplicerObject *splicer, char *unused, char *unused2, char *unused3) {
  signed char role;
  SplicerObject *splicer_object;
  SplicerObject *splicer_object2;
  SplicerObject *splicer_object3;
  SplicerObject *splicer_object4;
  SplicerObject *splicer_object5;
  SplicerObject *splicer_object6;

  if (GetApp()->game->level_number == 1) {
    splicer_object = splicer;
    if (STRCMP(VCALL(splicer_object, ENTITY_GET_NAME)(splicer_object), "Splicer_Bread_1") != 0) {
      splicer_object2 = splicer;
      if (STRCMP(VCALL(splicer_object2, ENTITY_GET_NAME)(splicer_object2), "Splicer_Ladysmith_3") != 0) {
        splicer_object3 = splicer;
        if (STRCMP(VCALL(splicer_object3, ENTITY_GET_NAME)(splicer_object3), "Splicer_Bread_2") != 0) {
          splicer_object4 = splicer;
          if (STRCMP(VCALL(splicer_object4, ENTITY_GET_NAME)(splicer_object4), "Splicer_BabyJane_5") != 0) {
            splicer_object5 = splicer;
            if (STRCMP(VCALL(splicer_object5, ENTITY_GET_NAME)(splicer_object5), "Splicer_Ladysmith_2") != 0) {
              splicer->role = 0;
              goto done;
            }
          }
        }
      }
    }
    splicer->unknown_334 = 100;
    role = 1;
  set_role:;
    *(signed char *)&splicer->role = role;
  } else {
    if (GetApp()->game->level_number == 4) {
      splicer_object6 = splicer;
      if (STRCMP(VCALL(splicer_object6, ENTITY_GET_NAME)(splicer_object6), "Splicer_Bread_1") == 0) {
        role = 2;
        goto set_role;
      }
    }
    splicer->role = 0;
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
    AnimatedModel_SetTexture(model, texture_name);
  }
  return 1;
}

int Splicer_StartCharging(Enemy *splicer) {
  AnimatedModel_MoveForward(splicer->model, 0x30000);
  return 1;
}

int Splicer_StartRunning(Enemy *splicer) {
  AnimatedModel_MoveForward(splicer->model, 0x30000);
  return 1;
}

int Splicer_StopElectrified(Enemy *splicer) {
  splicer->aim_target = (PlayerView2 *)20;
  if (splicer->is_in_hazard != 0) {
    splicer->health = 0;
  }
  splicer->is_stunned = 0;
  (*GetApp()->game->level->effects->splicer_shocks)->time_left = 0;
  splicer->kind = 255;
  return 1;
}

void Splicer_Strafe(Enemy *splicer, char *distance) {
  if (AnimatedModel_GetAnimationSlot(splicer->model) != 7) {
    AnimatedModel_PlayAnimationSlot(splicer->model, 7, 1);
  }
  AnimatedModel_MoveLeft(splicer->model, (int)distance);
}
