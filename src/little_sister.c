// The Little Sisters: wandering, hiding in vents, being rescued or harvested.

#include "bioshock.h"

// Builds the Little Sister and wires up every state of her behaviour.
LittleSister *LittleSister_Create(LittleSister *sister, char *name, int cutscene) {
  Vec3 start_point;
  Vec3List *scripted_points;
  AnimatedModel *model;
  LittleSister **state_slots;
  StateMachine *machine;
  StateObject *state;
  unsigned int index;
  FollowState *follow_state;
  AlertState *alert_state;
  AlertStateExits *alert_state_exits;
  IdleState *idle_state;
  IdleStateExits *idle_state_exits;
  GatherState *gather_state;
  GatherStateExits *gather_state_exits;
  FleeState *flee_state;
  FleeStateExits *flee_state_exits;
  ScaredState *scared_state;
  ScaredStateExits *scared_state_exits;
  SixthState *sixth_state;
  SixthStateExits *sixth_state_exits;
  HarvestState *harvest_state;
  HarvestStateExits *harvest_state_exits;
  RescueState *rescue_state;
  RescueStateExits *rescue_state_exits;
  CutsceneState *cutscene_state;
  CutsceneStateExits *cutscene_state_exits;
  ThankYouState *thank_you_state;
  ThankYouStateExits *thank_you_state_exits;
  SlugState *slug_state;
  SlugStateExits *slug_state_exits;
  VentState *vent_state;
  VentStateExits *vent_state_exits;
  Model *hit_box;

  if (sister == NULL) {
    sister = (LittleSister *)operator_new(768);
    if (sister == NULL) {
      sister = NULL;
    } else {
      goto set_up;
    }
  } else {
  set_up:;
    AnimatedEntity_Create((EntityView *)sister, name);
    sister->methods = (int)LittleSister_methods;
    sister->unknown_298 = (int)VentList_methods;
    sister->unknown_2a4 = 0;
    sister->unknown_2a8 = 16;
    sister->unknown_29c = (int)MALLOC(0);
    sister->unknown_2a0 = 0;
    sister->unknown_2d4 = (int)List4_methods;
    sister->unknown_2e0 = 0;
    sister->unknown_2e4 = 16;
    sister->unknown_2d8 = (int)MALLOC(0);
    sister->unknown_2dc = 0;
    *(int *)&sister->vec3_list = (int)Vec3List_methods;
    sister->vec3_list.capacity = 0;
    sister->vec3_list.growth = 16;
    scripted_points = &sister->vec3_list;
    sister->vec3_list.items = MALLOC(0);
    sister->vec3_list.count = 0;
    LittleSister_LoadModel(sister, cutscene);
    model = sister->model;
    sister->position = (Position5 *)&model->position;
    sister->facing = (int)&model->forward;
    sister->unknown_2c8 = 0;
    sister->right = (int)&model->right;
    sister->is_defeated = cutscene;
    sister->unknown_290 = 65535;
    state_slots = (LittleSister **)&sister->alert_state;
    machine = (StateMachine *)operator_new(20);
    if (machine != NULL) {
      machine->unknown_0 = (int)table_15;
      machine->owner = sister;
      machine->current_state = NULL;
      machine->previous_state = NULL;
      machine->states = state_slots;
    }
    sister->state_machine = machine;
    index = 0;
    do {
      state = (StateObject *)operator_new(188);
      if (state != NULL) {
        state->unknown_0 = (int)table_8;
        state->index = (signed char)index;
        state->little_sister = sister;
        state->unknown_b4 = 0;
      }
      *(int *)((int)sister + index * 4 + 596) = (int)state;
      index = (index + 1) & 255;
    } while (index < 15);
    follow_state = sister->follow_state;
    follow_state->unknown_8 = (int)LittleSister_EnterWalkState;
    follow_state->unknown_c = (int)LittleSister_UpdateFollowBigDaddy;
    follow_state->unknown_10 = (int)LittleSister_LeaveState;
    alert_state = sister->alert_state;
    alert_state->unknown_8 = (int)LittleSister_EnterAlertState;
    alert_state_exits = (AlertStateExits *)((int)alert_state + 12);
    alert_state_exits->unknown_0 = (int)LittleSister_Activate;
    alert_state_exits->unknown_4 = (int)LittleSister_LeaveState;
    idle_state = sister->idle_state;
    idle_state->unknown_8 = (int)LittleSister_EnterIdleState;
    idle_state_exits = (IdleStateExits *)((int)idle_state + 12);
    idle_state_exits->unknown_0 = (int)LittleSister_UpdateIdleState;
    idle_state_exits->unknown_4 = (int)LittleSister_LeaveState;
    gather_state = sister->gather_state;
    gather_state->unknown_8 = (int)Enemy_ChaseForAWhile;
    gather_state_exits = (GatherStateExits *)((int)gather_state + 12);
    gather_state_exits->unknown_0 = (int)LittleSister_UpdateGatherAdam;
    gather_state_exits->unknown_4 = (int)LittleSister_LeaveState;
    flee_state = sister->flee_state;
    flee_state->unknown_8 = (int)Enemy_PathToVent;
    flee_state_exits = (FleeStateExits *)((int)flee_state + 12);
    flee_state_exits->unknown_0 = (int)LittleSister_UpdateFleeToVent;
    flee_state_exits->unknown_4 = (int)LittleSister_LeaveState;
    scared_state = sister->scared_state;
    scared_state->unknown_8 = (int)LittleSister_EnterScared;
    scared_state_exits = (ScaredStateExits *)((int)scared_state + 12);
    scared_state_exits->unknown_0 = (int)LittleSister_UpdateWalk;
    scared_state_exits->unknown_4 = (int)LittleSister_LeaveState;
    sixth_state = sister->sixth_state;
    sixth_state->unknown_8 = (int)Enemy_HeadToExit;
    sixth_state_exits = (SixthStateExits *)((int)sixth_state + 12);
    sixth_state_exits->unknown_0 = (int)LittleSister_UpdateFollowProtector;
    sixth_state_exits->unknown_4 = (int)LittleSister_LeaveState;
    harvest_state = sister->harvest_state;
    harvest_state->unknown_8 = (int)LittleSister_EnterHarvest;
    harvest_state_exits = (HarvestStateExits *)((int)harvest_state + 12);
    harvest_state_exits->unknown_0 = (int)LittleSister_UpdateHarvest;
    harvest_state_exits->unknown_4 = (int)LittleSister_LeaveState;
    rescue_state = sister->rescue_state;
    rescue_state->unknown_8 = (int)LittleSister_EnterRescue;
    rescue_state_exits = (RescueStateExits *)((int)rescue_state + 12);
    rescue_state_exits->unknown_0 = (int)LittleSister_UpdateRescue;
    rescue_state_exits->unknown_4 = (int)LittleSister_LeaveState;
    cutscene_state = sister->cutscene_state;
    cutscene_state->unknown_8 = (int)LittleSister_UpdateCutscene;
    cutscene_state_exits = (CutsceneStateExits *)((int)cutscene_state + 12);
    cutscene_state_exits->unknown_0 = (int)LittleSister_UpdateScriptedAction;
    cutscene_state_exits->unknown_4 = (int)LittleSister_LeaveState;
    thank_you_state = sister->thank_you_state;
    thank_you_state->unknown_8 = (int)LittleSister_Rescue;
    thank_you_state_exits = (ThankYouStateExits *)((int)thank_you_state + 12);
    thank_you_state_exits->unknown_0 = (int)LittleSister_UpdateThankYou;
    thank_you_state_exits->unknown_4 = (int)LittleSister_LeaveState;
    slug_state = sister->slug_state;
    slug_state->unknown_8 = (int)LittleSister_ShowHarvestedSlug;
    slug_state_exits = (SlugStateExits *)((int)slug_state + 12);
    slug_state_exits->unknown_0 = (int)LittleSister_Harvest;
    slug_state_exits->unknown_4 = (int)LittleSister_LeaveState;
    vent_state = sister->vent_state;
    vent_state->unknown_8 = (int)LittleSister_UpdateInVent;
    vent_state_exits = (VentStateExits *)((int)vent_state + 12);
    vent_state_exits->unknown_0 = (int)LittleSister_UpdateInVent;
    vent_state_exits->unknown_4 = (int)LittleSister_LeaveState;
    StateMachine_ChangeState(sister->state_machine, 0);
    hit_box = Model_Create(NULL, GetApp()->game->engine);
    sister->model_3 = hit_box;
    Model_Load((ModelView *)hit_box, "Box_littlesister_weapon.m3d");
    AnimatedModel_AttachToBone(sister->model, AnimatedModel_GetBone(sister->model, 0), (Attachment *)sister->model_3,
                               15);
    sister->radius = 0x40000;
    sister->is_threatened = 0;
    sister->unknown_218 = 1;
    sister->player = (PlayerView23 *)Game_FindEntityByName(GetApp()->game, "player");
    sister->vec3_list.count = 0;
    start_point.x = -11507335;
    start_point.y = -1931673;
    start_point.z = -12273909;
    Vec3List_Append(scripted_points, &start_point);
    sister->current_waypoint = 1;
    sister->gather_cooldown = 500;
  }
  return sister;
}

int LittleSister_Activate(Sister *sister) {
  sister->unknown_7c = 1;
  StateMachine_ChangeState(sister->state_machine, 1);
  sister->waypoint_index = 1;
  return 0;
}

LittleSister *LittleSister_ChangeState(LittleSister *sister, int state_id) {
  if (state_id < 15) {
    return StateMachine_ChangeState(sister->state_machine, state_id);
  }
  return sister;
}

int LittleSister_CheckScriptedVent(Sister *sister) {
  if (GetApp()->game->level_number == 4) {
    if (*(unsigned short *)&sister->waypoint_index == 3) {
      StateMachine_ChangeState(sister->state_machine, 4);
      if (sister->vent != NULL) {
        sister->step = 4;
      }
    }
    if (*(unsigned short *)&sister->waypoint_index == 6) {
      StateMachine_ChangeState(sister->state_machine, 4);
      if (sister->vent != NULL) {
        sister->step = 4;
      }
    }
  }
  return 0;
}

int LittleSister_EnterAlertState(Sister3 *sister) {
  Enemy_PlayAnimation((Enemy *)sister, 3, 0);
  if (sister->unknown_7c != 0) {
    StateMachine_ChangeState(sister->state_machine, 1);
  }
  sister->unknown_1b8 = 1;
  return 0;
}

int LittleSister_EnterCutsceneState(Sister *sister) {
  Vec3 origin;

  if (sister->unknown_80 != 0) {
    origin.x = 0;
    origin.y = 0;
    origin.z = 0;
    if (Vec3_Equals((Vec3 *)&sister->model->position, &origin) != 0) {
      sister->position = (int)&sister->saved_position;
      *(int *)sister->position = AnimatedModel_GetBone(sister->model, 0)->world_x;
      AT(int, sister->position, 4) = AnimatedModel_GetBone(sister->model, 0)->world_y;
      AT(int, sister->position, 8) = AnimatedModel_GetBone(sister->model, 0)->world_z;
    }
  }
  sister->unknown_a0 = 0xa0000;
  return 0;
}

int LittleSister_EnterHarvest(Sister *sister) {
  int position[3];
  App *app;
  Sister *sister_object;

  sister->unknown_3c = 1;
  sister_object = sister;
  VCALL(sister_object, ENTITY_GET_POSITION)(position, sister_object);
  Vec3_Copy(&sister->saved_position, (Vec3 *)position);
  sister->position = (int)&sister->saved_position;
  AnimatedModel_PlayAnimationSlot(sister->unknown_238->animated_model, 9, 0);
  Vec3_Copy((Vec3 *)&sister->model->position, (Vec3 *)&sister->unknown_238->animated_model->position);
  Level_ChangeState(GetApp()->game->level, 3, 10);
  VCALL(sister->model, MODEL_SET_ROTATION)(sister->model, sister->unknown_238->animated_model->yaw,
                                           sister->unknown_238->animated_model->pitch,
                                           sister->unknown_238->animated_model->roll);
  if (AnimatedModel_GetAnimationSlot(sister->model) != 9) {
    AnimatedModel_PlayAnimationSlot(sister->model, 9, 0);
  }
  app = GetApp();
  VCALL(app->game->sound, SOUND_STOP_ALL)(app->game->sound, 0);
  return 0;
}

int LittleSister_EnterIdleState(Sister2 *sister) {
  Enemy_PlayAnimation((Enemy *)sister, 3, 0);
  if (sister->unknown_24c == NULL && sister->unknown_248 != NULL) {
    sister->unknown_24c = Game_FindEntityByName(GetApp()->game, sister->unknown_248);
  }
  return 0;
}

int LittleSister_EnterRescue(Sister *sister) {
  int position[3];
  App *app;
  Sister *sister_object;

  sister_object = sister;
  VCALL(sister_object, ENTITY_GET_POSITION)(position, sister_object);
  Vec3_Copy(&sister->saved_position, (Vec3 *)position);
  sister->position = (int)&sister->saved_position;
  AnimatedModel_PlayAnimationSlot(sister->unknown_238->animated_model, 10, 0);
  Vec3_Copy((Vec3 *)&sister->model->position, (Vec3 *)&sister->unknown_238->animated_model->position);
  VCALL(sister->model, MODEL_SET_ROTATION)(sister->model, sister->unknown_238->animated_model->yaw,
                                           sister->unknown_238->animated_model->pitch,
                                           sister->unknown_238->animated_model->roll);
  if (AnimatedModel_GetAnimationSlot(sister->model) != 11) {
    AnimatedModel_PlayAnimationSlot(sister->model, 11, 0);
  }
  app = GetApp();
  VCALL(app->game->sound, SOUND_STOP_ALL)(app->game->sound, 0);
  return 0;
}

int LittleSister_EnterWalkState(Sister *sister) {
  Enemy_PlayAnimation((Enemy *)sister, 14, 0);
  sister->step = 1;
  return 0;
}

// Reacts to messages: alerts, being harvested or rescued, and keeping beside its Big Daddy.
int LittleSister_HandleMessage(LittleSister *sister, EntityMessage *message) {
  Vec3 sister_position;
  Vec3 model_position;
  Delta2 delta;
  Scratch9 scratch;
  unsigned char message_type;
  unsigned char forwarded_type;
  int messages;
  int new_y;
  int is_busy;
  int is_dead;
  PositionPtr *position_ptr;
  Vec3 *model_position_ptr;
  int dx;
  MessageData *data;
  StateMachine *machine;
  LittleSister *new_state;
  LittleSister *owner;
  LittleSister *old_state;
  int exit_function;
  LittleSister *exiting_owner;
  LittleSister *entering_owner;
  StateMachine *machine2;
  int state_id;

  message_type = message->kind;
  if (message_type != 26) {
    if (message_type <= 26) {
      switch (message_type) {
      case 17:
        forwarded_type = message->kind;
        messages = GetApp()->game->dispatcher;
        scratch.unknown_0 = NULL;
        SendEntityEvent(messages, message->sender, (Entity *)sister->big_daddy, 0, forwarded_type, scratch.unknown_0);
        break;
      case 1:
        if (sister->is_active_2 == 0) {
          return 0;
        }
        if (sister->is_defeated == 0) {
          data = message->data;
          new_y = data->contact_point.y + 0x10000;
          sister->position->new_y = new_y;
        }
        break;
      case 3:
        if (sister->is_active_2 == 0 || sister->is_defeated != 0) {
          return 0;
        }
        new_y = sister->floor_height;
        sister->position->new_y = new_y;
        break;
      case 2:
        if (message->sender->type == 2 || message->sender->type != 8) {
          break;
        }
        is_busy = sister->is_threatened;
        if (is_busy != 0) {
          break;
        }
        is_dead = sister->is_defeated;
        if (is_dead != 0) {
          break;
        }
        position_ptr = (PositionPtr *)&sister->position_ptr;
        sister_position.x = (int)sister->position_ptr;
        sister_position.y = sister->unknown_4c;
        sister_position.z = (int)sister->unknown_50;
        model_position_ptr = (Vec3 *)&sister->model->position;
        model_position.x = model_position_ptr->x;
        model_position.y = model_position_ptr->y;
        model_position.z = model_position_ptr->z;
        Vec3_Subtract((Vec3 *)&delta, &sister_position, &model_position);
        dx = delta.dx;
        scratch.unknown_8 = -delta.unknown_8;
        scratch.unknown_0 = (char *)-dx;
        scratch.unknown_4 = 0;
        Vec3_Copy(&sister->offset, (Vec3 *)&scratch);
        if (sister->state == 1) {
          scratch.unknown_0 = NULL;
          scratch.unknown_4 = 0;
          scratch.unknown_8 = 0;
          Vec3_Copy(&sister->offset, (Vec3 *)&scratch);
        }
        if (sister->state == 6) {
          scratch.unknown_0 = NULL;
          scratch.unknown_4 = 0;
          scratch.unknown_8 = 0;
          Vec3_Copy(&sister->offset, (Vec3 *)&scratch);
          Entity_FindPathTo((Entity *)sister, (Entity *)sister->big_daddy);
        }
        scratch.unknown_0 = position_ptr->unknown_0;
        scratch.unknown_4 = sister->unknown_4c;
        scratch.unknown_8 = (int)sister->unknown_50;
        Vec3_Copy((Vec3 *)&sister->model->position, (Vec3 *)&scratch);
        break;
      }
    } else if (message_type != 27) {
      if (message_type == 30) {
        sister->is_active_2 = 1;
      } else if (message_type == 33) {
        machine = sister->state_machine;
        new_state = machine->states[8];
        if (new_state != NULL) {
          owner = machine->owner;
          if (owner != NULL) {
            old_state = machine->current_state;
            machine->previous_state = old_state;
            if (old_state != NULL) {
              exit_function = old_state->exit;
              if (exit_function != 0) {
                exiting_owner = machine->owner;
                ((Function)exit_function)(exiting_owner);
              }
            }
            machine->current_state = new_state;
            if (new_state->name != NULL) {
              entering_owner = machine->owner;
              new_state->name(entering_owner);
            }
          }
        }
      }
    } else {
      machine2 = sister->state_machine;
      if (machine2->current_state->state_id == 9) {
        return 0;
      }
      state_id = 9;
      StateMachine_ChangeState(machine2, state_id);
    }
  } else {
    machine2 = sister->state_machine;
    if (machine2->current_state->state_id != 10) {
      state_id = 10;
      StateMachine_ChangeState(machine2, state_id);
    }
  }
  return 0;
}

int LittleSister_Harvest(LittleSister *sister) {
  unsigned char *total_count;
  unsigned char *level_count;
  Entity *trigger;

  VCALL(sister->model_2, MODEL_UPDATE)(sister->model_2, 0, 1);
  AnimatedModel_SetCurrentFrame((AnimatedModel *)sister->player->unknown_2a8, 0);
  VCALL(sister->player->unknown_2a8, ENTITY_SET_NAME)(sister->player->unknown_2a8, 0, 1);
  if (AnimatedModel_IsAnimationFinished((AnimatedModel *)sister->model_2, 1, 0) != 0) {
    Level_ChangeState(GetApp()->game->level, 35, 10);
    sister->is_solid = 0;
    SendEntityEvent(GetApp()->game->dispatcher, (Entity *)sister, (Entity *)sister->player, 0, 44, NULL);
    Inventory_AddAdam((Inventory *)((int)sister->player + 320), GetApp()->game->level->values->harvest_adam);
    SendEntityEvent(GetApp()->game->dispatcher, NULL, (Entity *)sister->player, 0, 53, NULL);
    total_count = &GetApp()->game->level->total_harvested;
    *(signed char *)&*total_count = *total_count + 1;
    level_count = &GetApp()->game->level->sisters_harvested;
    *(signed char *)&*level_count = *level_count + 1;
    sister->state = 10;
    if (GetApp()->game->level_number == 3 && GetApp()->game->level->sisters_harvested == 1) {
      trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_23");
      SendEntityEvent(GetApp()->game->dispatcher, (Entity *)sister, trigger, 0, 38, NULL);
    }
    sister->state = 11;
  }
  return 0;
}

RenderContext *LittleSister_HoldInPlayerHands(LittleSister *sister) {
  VCALL(sister->player->unknown_2a8, 48)(sister->player->unknown_2a8, 0, -851968, 0x20000);
  VCALL(sister->player->unknown_2a8, ENTITY_IS_HACKED)(sister->player->unknown_2a8, 0xb40000, 0x140000, 0);
  Vec3_Copy((Vec3 *)&sister->model->position, (Vec3 *)((int)sister->player->unknown_2a8 + 68));
  return (RenderContext *)VCALL(sister->model, MODEL_SET_ROTATION)(
      sister->model, sister->player->unknown_2a8->unknown_ac, sister->player->unknown_2a8->unknown_b0,
      sister->player->unknown_2a8->unknown_b4);
}

int LittleSister_IsActionFinished(Sister4 *sister) {
  if ((sister->unknown_1c0->unknown_8->unknown_b8 == 6 || sister->unknown_1c0->unknown_8->unknown_b8 == 7) &&
      sister->unknown_42c != 0) {
    sister->unknown_42c = 0;
    AnimatedModel_SetKeyEventValue(sister->animated_model, AnimatedModel_GetFrameCount(sister->animated_model, 1, 0), 0,
                                   0);
    VCALL(sister->animated_model, MODEL_UPDATE)(sister->animated_model, 0, 1);
  }
  return AnimatedModel_IsAnimationFinished(sister->animated_model, 1, 0);
}

void LittleSister_LoadAnimations(LittleSister *sister, int cutscene) {
  int late_files[28];
  char from_hole_file[100];
  char inject_loop_file[100];
  char thank_you_file[100];
  char cry_file[100];
  char walk_file[100];
  char scream_file[100];
  char run_file[100];
  char rescue_file[100];
  char inject_file[100];
  char harvest_file[100];
  char fall_file[100];
  char defend_file[100];
  char alert_option_3_file[100];
  char alert_option_2_file[100];
  char alert_file[100];
  char alert_option_file[100];
  char tenenbaum_file[100];
  char second_murder_file[100];
  char files[100];
  unsigned int slot;
  BrewHelpers *helpers;
  unsigned int index;
  char *file_name;

  slot = 0;
  do {
    STRCPY((int)files + 25 * slot * 4, text_sk_m3d);
    slot = (slot + 1) & 255;
  } while (slot < 20);
  late_files[27] = (int)thank_you_file;
  late_files[26] = (int)late_files;
  late_files[25] = (int)alert_option_file;
  helpers = GET_HELPER();
  if (cutscene != 0) {
    if (helpers->GetAppInstance()->game->level_number == 1) {
      STRCPY(files, "littlesister_theatre_1_murder_cut_scene.a3d");
      STRCPY(second_murder_file, "littlesister_theatre_2_murder_cut_scene.a3d");
      STRCPY(inject_loop_file, "littlesister_inject_syringe_into_the_dead_loop.a3d");
    } else if (GetApp()->game->level_number == 3) {
      STRCPY(cry_file, "littlesister_cry.a3d");
      STRCPY(harvest_file, "littlesister_harvest.a3d");
      STRCPY(rescue_file, "littlesister_rescue.a3d");
      STRCPY(run_file, "littlesister_run.a3d");
      STRCPY(tenenbaum_file, "tennenbaum_cut_scene_littlesister.a3d");
      STRCPY(late_files[25], "littlesister_alert.a3d");
      STRCPY(late_files[26], "littlesister_going_back_into_the_hole.a3d");
      STRCPY(late_files[27], "littlesister_save_thankyou.a3d");
    }
  } else {
    helpers->strcpy(alert_file, "littlesister_alert.a3d");
    STRCPY(late_files[25], "littlesister_alert_option_1.a3d");
    STRCPY(alert_option_2_file, "littlesister_alert_option_2.a3d");
    STRCPY(alert_option_3_file, "littlesister_alert_option_3.a3d");
    STRCPY(defend_file, "littlesister_defend_herself.a3d");
    STRCPY(fall_file, "littlesister_fall.a3d");
    STRCPY(harvest_file, "littlesister_harvest.a3d");
    STRCPY(rescue_file, "littlesister_rescue.a3d");
    STRCPY(inject_file, "littlesister_inject_syringe_into_the_dead.a3d");
    STRCPY(run_file, "littlesister_run.a3d");
    STRCPY(scream_file, "littlesister_scream_for_big_daddy.a3d");
    STRCPY(walk_file, "littlesister_walk.a3d");
    STRCPY(cry_file, "littlesister_cry.a3d");
    STRCPY(late_files[27], "littlesister_save_thankyou.a3d");
    STRCPY(from_hole_file, "littlesister_coming_from_the_hole.a3d");
    STRCPY(late_files[26], "littlesister_going_back_into_the_hole.a3d");
  }
  index = 0;
  do {
    file_name = (char *)((int)files + 25 * index * 4);
    if (file_name != NULL && STRCMP(file_name, text_sk_m3d) != 0) {
      AnimatedModel_SetAnimationName(sister->model, file_name, index);
    }
    index = (index + 1) & 255;
  } while (index < 20);
}

void LittleSister_LoadModel(LittleSister *sister, int cutscene) {
  Vec3 axis;
  AnimatedModel *model;
  AnimatedModel *model2;
  AnimatedModel *model3;

  model = AnimatedModel_Create(NULL, GetApp()->game->engine);
  sister->model = model;
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  Vec3_Copy(&model->right, &axis);
  model2 = sister->model;
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  Vec3_Copy(&model2->forward, &axis);
  model3 = sister->model;
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  Vec3_Copy(&model3->up, &axis);
  AnimatedModel_Load(sister->model, "littlesister_alert.m3d");
  VCALL(sister->model, MODEL_SET_SCALE)(sister->model, 0, 0, 0);
  VCALL(sister->model, MODEL_SET_ROTATION)(sister->model, 0, 0, 0);
  LittleSister_LoadAnimations(sister, cutscene);
}

// Once a second, notes anyone nearby and makes the sister take fright.
int LittleSister_LookForThreats(Sister *sister) {
  int first_slot;
  int wait_left;
  App *app;
  unsigned int i;
  FoundEntry *entry;
  FoundEntry *found_entry;
  Threat *threat;
  unsigned int needed;
  unsigned int new_capacity;
  int slot;

  first_slot = 0;
  wait_left = *(unsigned short *)&sister->look_delay - 1;
  sister->look_delay = wait_left;
  if ((short)wait_left < 0) {
    sister->look_delay = 0;
  }
  if (sister->look_delay > 0) {
    return sister->look_delay;
  }
  for (i = 0; *(unsigned int *)&(app = GetApp())->game->entities_in_water.count > i; i++) {
    GetApp();
    entry = (FoundEntry *)&GetApp()->game->entities_in_water.items[i];
    if (Entity_IsWithinRange(sister, entry->threat, 2400) != 0) {
      sister->slot = first_slot;
      found_entry = (FoundEntry *)&GetApp()->game->entities_in_water.items[i];
      threat = found_entry->threat;
      needed = sister->slot + 1;
      if (*(unsigned int *)&sister->new_capacity < needed) {
        new_capacity = sister->new_capacity + sister->unknown_2e4;
        sister->new_capacity = new_capacity;
        if (new_capacity < needed) {
          sister->new_capacity = needed;
        }
        sister->threat = REALLOC(sister->threat, sister->new_capacity * 4);
      }
      slot = sister->slot;
      sister->slot = slot + 1;
      sister->threat[slot] = threat;
      sister->step = 7;
      StateMachine_ChangeState(sister->state_machine, 3);
      sister->look_delay = 1000;
      return 1000;
    }
  }
  return app->game->entities_in_water.count;
}

int LittleSister_Render(LittleSister *sister) {
  unsigned char state_id;
  BrewHelpers *helpers;
  App *(*get_app)();
  BrewHelpers *helpers2;
  App *app;
  App *app2;
  App *app3;
  BigDaddy10 *big_daddy;
  App *app4;
  App *app5;
  App *app6;

  state_id = *(signed char *)&sister->state_machine->current_state->state_id;
  helpers = GET_HELPER();
  get_app = helpers->GetAppInstance;
  if (state_id == 9 || (state_id == 10 || state_id == 12)) {
    if (get_app()->game->level->state != 18) {
      Renderer_PushMatrix(LittleSister_HoldInPlayerHands(sister));
      Renderer_LoadIdentity(Renderer_SetMatrixMode(0));
      helpers2 = GET_HELPER();
      if (sister->state_machine->current_state->state_id == 12) {
        app = helpers2->GetAppInstance();
        VCALL(app->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app->game->renderer, sister->model_2, 1);
      } else {
        app2 = helpers2->GetAppInstance();
        VCALL(app2->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app2->game->renderer, sister->model, 1);
      }
      app3 = GetApp();
      Renderer_PopMatrix((RenderContext *)VCALL(app3->game->renderer, RENDERER_DRAW_SCALED_MODEL)(
          app3->game->renderer, sister->player->unknown_2a8, 1));
    }
  } else {
    if (state_id != 8 && state_id != 11) {
      big_daddy = sister->big_daddy;
      if (big_daddy != NULL) {
        app4 = get_app();
        VCALL(app4->game->renderer, RENDERER_DRAW_MODEL)(app4->game->renderer, sister->model_3, 1);
      }
    }
    app5 = GetApp();
    VCALL(app5->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app5->game->renderer, sister->model, 1);
    if (sister->is_defeated != 0 && GetApp()->game->level_number == 1) {
      app6 = GetApp();
      VCALL(app6->game->renderer, RENDERER_DRAW_MODEL)(app6->game->renderer, sister->model_3, 1);
    }
  }
  return 0;
}

int LittleSister_Rescue(LittleSister *sister) {
  Vec3 player_position;
  Vec3 position;
  Direction2 direction;
  int events;
  unsigned char *total_count;
  unsigned char *level_count;
  Entity *first_trigger;
  int other_events;
  BrewHelpers *helpers;
  Game *game;
  char *trigger_name;
  Entity *exit_trigger;
  int exit_events;
  LittleSister *rescued;

  Enemy_PlayAnimation((Enemy *)sister, 16, 0);
  VCALL(sister->player, ENTITY_GET_POSITION)(&player_position, sister->player);
  Vec3_Copy((Vec3 *)&sister->position_ptr, &player_position);
  Entity_GetFacing(&player_position, (Entity *)sister->player);
  sister->position_ptr = &sister->position_ptr[20480 * (player_position.x >> 6) >> 10];
  Entity_GetFacing(&player_position, (Entity *)sister->player);
  sister->unknown_50 = &sister->unknown_50[20480 * (player_position.z >> 6) >> 10];
  sister->position = (Position5 *)&sister->model->position;
  Entity_SetPosition((EntityPosition *)sister, (Vec3 *)&sister->position_ptr);
  VCALL(sister->player, ENTITY_GET_POSITION)(&player_position, sister->player);
  rescued = sister;
  VCALL(rescued, ENTITY_GET_POSITION)(&position, rescued);
  Vec3_Subtract((Vec3 *)&direction, &player_position, &position);
  Vec3_Copy(&sister->facing_2, (Vec3 *)&direction);
  AnimatedModel_FaceDirection(sister->model, &sister->facing_2);
  Inventory_AddAdam((Inventory *)((int)sister->player + 320), GetApp()->game->level->values->rescue_adam);
  events = GetApp()->game->dispatcher;
  direction.unknown_0 = NULL;
  SendEntityEvent(events, NULL, (Entity *)sister->player, 0, 53, direction.unknown_0);
  AnimatedModel_SetTexture(sister->model, "littlesister_after_rescuing.png");
  total_count = (unsigned char *)&GetApp()->game->level->total_rescued;
  *(signed char *)&*total_count = *total_count + 1;
  level_count = &GetApp()->game->level->sisters_rescued;
  *(signed char *)&*level_count = *level_count + 1;
  sister->state = 9;
  if (GetApp()->game->level_number == 3 && GetApp()->game->level->sisters_rescued == 1) {
    first_trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_22");
    other_events = GetApp()->game->dispatcher;
    direction.unknown_0 = NULL;
    SendEntityEvent(other_events, (Entity *)sister, first_trigger, 0, 38, direction.unknown_0);
  }
  if (GetApp()->game->level->sisters_rescued == 3 && GetApp()->game->level->sisters_harvested == 0) {
    helpers = GET_HELPER();
    if (GetApp()->game->level_number == 4) {
      game = helpers->GetAppInstance()->game;
      trigger_name = "zTRIGGER_36";
    fire_trigger:;
      exit_trigger = Game_FindEntityByName(game, trigger_name);
      if (exit_trigger != NULL) {
        exit_events = GetApp()->game->dispatcher;
        direction.unknown_0 = NULL;
        SendEntityEvent(exit_events, (Entity *)sister, exit_trigger, 0, 38, direction.unknown_0);
      }
    } else if (helpers->GetAppInstance()->game->level_number == 5) {
      game = GetApp()->game;
      trigger_name = "zTRIGGER_20";
      goto fire_trigger;
    }
  }
  return 0;
}

int LittleSister_Reset(LittleSister *sister) {
  int is_dead;
  Position5 *position;

  if (sister->is_solid != 0 && sister->is_dead == 0) {
    is_dead = sister->is_defeated;
    if (is_dead == 0) {
      position = (Position5 *)&sister->model->position;
      sister->position = position;
      sister->state = 1;
      Vec3_Copy((Vec3 *)&sister->position_ptr, (Vec3 *)position);
      sister->is_threatened = 0;
    }
  }
  return 0;
}

int LittleSister_SetTargetName(LittleSister *sister, char *name) {
  unsigned int length;
  char *copy;
  char *none_copy;

  length = STRLEN(name) & 255;
  if (length > 1) {
    copy = (char *)operator_new_array(length);
    sister->target_name = copy;
    return STRCPY(copy, name);
  }
  none_copy = (char *)operator_new_array(6);
  sister->target_name = none_copy;
  return STRCPY(none_copy, "none");
}

int LittleSister_ShowHarvestedSlug(Sister *sister) {
  Name *name;
  AnimationFile animation_file;
  AnimatedModel *slug_model;
  NameBuffer *copy;
  Name *old_name;
  Sister *sister_object;

  if (sister->animated_model == NULL) {
    slug_model = AnimatedModel_Create(NULL, GetApp()->game->engine);
    sister->animated_model = slug_model;
    AnimatedModel_Load(slug_model, "slug_hand_slug.m3d");
    name = NULL;
    animation_file.unknown_0 = "slug_hand_slug.a3d";
    animation_file.unknown_4 = 0;
    copy = String_TextLength((String *)&name, "slug_hand_slug.a3d");
    if (String_Allocate((String *)&name, (int)copy) != NULL) {
      name->length = (Buffer *)copy;
      String_CopyChars((String *)&name, "slug_hand_slug.a3d");
    }
    if (animation_file.unknown_4 != 0) {
      operator_delete_array((int)animation_file.unknown_0);
    }
    AnimatedModel_AddAnimationName(sister->animated_model, (String *)&name);
    old_name = name;
    FREE(old_name);
    AnimatedModel_PlayAnimationSlot(sister->animated_model, 0, 0);
  }
  AnimatedModel_PlayAnimationSlot(sister->animated_model, 0, 0);
  sister_object = sister;
  VCALL(sister_object, ENTITY_GET_POSITION)(&animation_file, sister_object);
  Vec3_Copy(&sister->saved_position, (Vec3 *)&animation_file);
  sister->position = (int)&sister->saved_position;
  AnimatedModel_PlayAnimationSlot(sister->unknown_238->animated_model, 52, 0);
  VCALL(sister->unknown_238->animated_model, MODEL_UPDATE)(sister->unknown_238->animated_model, 0, 1);
  AnimatedModel_SetKeyEventValue(sister->unknown_238->animated_model, 0, 0, 0);
  Vec3_Copy((Vec3 *)&sister->model->position, (Vec3 *)&sister->unknown_238->animated_model->position);
  VCALL(sister->model, MODEL_SET_ROTATION)(sister->model, sister->unknown_238->animated_model->yaw,
                                           sister->unknown_238->animated_model->pitch,
                                           sister->unknown_238->animated_model->roll);
  Vec3_Copy((Vec3 *)&sister->animated_model->position, (Vec3 *)&sister->unknown_238->animated_model->position);
  VCALL(sister->animated_model, MODEL_SET_ROTATION)(sister->animated_model, sister->unknown_238->animated_model->yaw,
                                                    sister->unknown_238->animated_model->pitch,
                                                    sister->unknown_238->animated_model->roll);
  return 0;
}

int LittleSister_StepAlongPath(Sister *sister, int unused_distance) {
  Vec3 position;
  Vec3 delta;
  Vec3 new_position;
  Vec3 *position_ptr;
  int zero;
  long long x_squared;
  long long z_squared;
  long long z_low;
  long long x_low;

  if ((unsigned int)sister->path.count < 1) {
    return 1;
  }
  position_ptr = (Vec3 *)sister->position;
  zero = 0;
  position.x = position_ptr->x;
  position.y = position_ptr->y;
  position.z = position_ptr->z;
  Vec3_Subtract(&delta, sister->path.items, &position);
  Vec3_Copy(&sister->move_direction, &delta);
  sister->move_direction.y = zero;
  x_squared = ((long long)sister->move_direction.x >> 1) * ((long long)sister->move_direction.x >> 1);
  x_low = x_squared >> 14;
  z_squared = ((long long)sister->move_direction.z >> 1) * ((long long)sister->move_direction.z >> 1);
  z_low = z_squared >> 14;
  sister->unknown_204 = (int)z_low + (int)x_low;
  sister->unknown_208 = ((int)(x_squared >> 32) >> 14) + ((int)(z_squared >> 32) >> 14) +
                        ((unsigned int)((int)z_low + (int)x_low) < (unsigned int)z_low);
  if (z_low + x_low < (long long)(sister->unknown_a0 + sister->speed)) {
    Vec3List_RemoveAt((Vec3List2 *)&sister->path, 0);
  } else {
    Vec3_Normalize(&sister->move_direction);
    Vec3_Normalize(&sister->move_direction);
    Vec3_Normalize(&sister->facing);
    Vec3_Normalize(&sister->facing);
    Vec3_Scale(&delta, &sister->move_direction, sister->speed);
    Vec3_Add(&new_position, &delta, (Vec3 *)sister->position);
    Vec3_Copy((Vec3 *)sister->position, &new_position);
  }
  return 0;
}

// Her per-frame update, including the rescue or harvest choice.
int LittleSister_Update(LittleSister *sister, Engine *engine) {
  Vec3 old_position;
  Vec3 offset;
  Vec3 player_position;
  Vec3 argument;
  App *app;
  int messages;
  int messages2;
  App *app2;
  int messages3;
  int message_id;
  App *app3;
  int screen_height;
  HintText *hints;
  App *app4;
  int screen_height2;
  App *app5;
  int screen_width;
  HintText *hints2;
  LevelView *level;
  int sound_id;
  int distance_squared;
  int cooldown;
  SectorSlot *sector;
  Enemy *animation;
  int speed;
  LittleSister *sister_object;
  LittleSister *sister_object2;
  LittleSister *sister_object3;
  LittleSister *sister_object4;

  if (sister->is_defeated != 0) {
    if (sister->unknown_2c8 != 0) {
      sister->is_active = 1;
    } else {
      sister->is_active = 0;
    }
  }
  if (sister->is_active_2 == 0) {
    sister->is_active = 0;
  } else {
    Entity_UpdateModelVisibility((Entity *)sister);
    sister->is_active = Game_IsEntityInWater(GetApp()->game, (EntityView4 *)sister);
    if (sister->is_defeated != 0) {
      sister->is_active = 1;
    }
    sister_object = sister;
    VCALL(sister_object, ENTITY_GET_POSITION)(&old_position, sister_object);
    if (sister->is_dead != 0 && sister->state == 6 && GetApp()->game->level->state != 2 &&
        GetApp()->game->level->state != 3 && GetApp()->game->level->state != 4) {
      if (Player_IsFacingTarget((PlayerView3 *)sister->player, (Target2 *)sister) != 0) {
        sister->player->little_sister = sister;
        app = GetApp();
        if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_SOFT_RIGHT) != 0) {
          if (sister->player->unknown_234 != NULL) {
            messages = GetApp()->game->dispatcher;
            argument.x = 22;
            argument.y = 0;
            SendEntityEvent(messages, (Entity *)sister->player, sister->player->unknown_234, 0, argument.x,
                            (char *)argument.y);
            sister->player->unknown_234 = NULL;
          }
          Level_ChangeState(GetApp()->game->level, 3, 10);
          message_id = 26;
          messages2 = GetApp()->game->dispatcher;
          argument.x = message_id;
          argument.y = 0;
          SendEntityEvent(messages2, (Entity *)sister, (Entity *)sister, 0, argument.x, (char *)argument.y);
        } else {
          app2 = GetApp();
          if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_SOFT_LEFT) != 0) {
            if (sister->player->unknown_234 != NULL) {
              messages3 = GetApp()->game->dispatcher;
              argument.x = 22;
              argument.y = 0;
              SendEntityEvent(messages3, (Entity *)sister->player, sister->player->unknown_234, 0, argument.x,
                              (char *)argument.y);
              sister->player->unknown_234 = NULL;
            }
            Level_ChangeState(GetApp()->game->level, 4, 10);
            messages2 = GetApp()->game->dispatcher;
            message_id = 27;
            argument.x = message_id;
            argument.y = 0;
            SendEntityEvent(messages2, (Entity *)sister, (Entity *)sister, 0, argument.x, (char *)argument.y);
          } else {
            GetApp()->game->level->hud->is_diary_shown = 0;
            app3 = GetApp();
            screen_height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
            hints = GetApp()->game->level->hints;
            argument.x = 2;
            argument.y = 13;
            argument.z = 0;
            HintText_Show(hints, "Rescue (Lsk)", 10, (short)(screen_height - 20), argument.x, argument.y, argument.z);
            app4 = GetApp();
            screen_height2 = VCALL(app4->game->renderer, RENDERER_GET_HEIGHT)(app4->game->renderer);
            app5 = GetApp();
            screen_width = VCALL(app5->game->renderer, RENDERER_GET_WIDTH)(app5->game->renderer);
            hints2 = GetApp()->game->level->hints;
            argument.x = 2;
            argument.y = 13;
            argument.z = 0;
            HintText_Show(hints2, "Harvest (Rsk)", (short)(screen_width - 100), (short)(screen_height2 - 19),
                          argument.x, argument.y, argument.z);
            sound_id = 1;
            level = GetApp()->game->level;
            Level_ChangeState(level, sound_id, 10);
            goto carry_on;
          }
        }
      } else {
        if (GetApp()->game->level->state == 1) {
          level = GetApp()->game->level;
          sound_id = 35;
          Level_ChangeState(level, sound_id, 10);
        }
        goto carry_on;
      }
    } else {
    carry_on:;
      if (sister->player != NULL) {
        VCALL(sister->player, ENTITY_GET_POSITION)(&player_position, sister->player);
        sister_object2 = sister;
        VCALL(sister_object2, ENTITY_GET_POSITION)(&argument, sister_object2);
        Vec3_Subtract(&offset, &player_position, &argument);
        if (AbsInt(offset.y) >= 0x1e0000) {
          distance_squared = 0x40000000;
        } else {
          offset.x >>= 16;
          offset.y >>= 16;
          offset.z >>= 16;
          distance_squared = offset.z * offset.z + (offset.y * offset.y + offset.x * offset.x);
        }
        sister->player_distance_squared = distance_squared;
      }
      if (sister->state != 6) {
        Entity_ApplyMovement((Entity *)sister);
      }
      if (sister->is_defeated == 0 || sister->unknown_2c8 != 0) {
        if (sister->big_daddy != NULL) {
          sister->is_threatened = sister->big_daddy->unknown_32c;
        } else if (sister->target_name != NULL) {
          sister->big_daddy = (BigDaddy10 *)Game_FindEntityByName(GetApp()->game, sister->target_name);
        }
        if (sister->unknown_290 != 1) {
          VCALL(sister->model, MODEL_UPDATE)(sister->model, 0, 1);
        }
        StateMachine_Update(sister->state_machine, engine);
      }
      cooldown = *(unsigned short *)&sister->gather_cooldown - 1;
      sister->gather_cooldown = cooldown;
      if ((short)cooldown < 0) {
        sister->gather_cooldown = 0;
      }
      sister_object3 = sister;
      VCALL(sister_object3, ENTITY_GET_POSITION)(&offset, sister_object3);
      if (1 == Vec3_Equals(&old_position, &offset)) {
        sister->is_moving = 0;
      } else if (sister->state != 6) {
        Steinman_SetPreviousPosition((Steinman *)sister, &old_position);
        sister->is_moving = 1;
        if (*(unsigned int *)&GetApp()->game->sectors.count > sister->sector_index) {
          sector = (SectorSlot *)&GetApp()->game->sectors.items[sister->sector_index];
          Sector_OpenDoorsFor(sector->sector, (Visitor *)sister);
        }
      }
      animation = (Enemy *)AnimatedModel_GetAnimationSlot(sister->model);
      if ((int)animation == 12) {
        speed = 0x20000;
        sister->speed = speed;
      } else if ((int)animation != 14) {
        sister->speed = 0;
      } else {
        speed = 0x10000;
        sister->speed = speed;
      }
      VCALL(sister->model_3, MODEL_UPDATE)(sister->model_3, 0, 1);
      sister_object4 = sister;
      VCALL(sister_object4, ENTITY_UPDATE_FLOOR_HEIGHT)(sister_object4);
    }
  }
  return 0;
}

int LittleSister_UpdateCutscene(Sister *sister) {
  char name[100];
  AnimatedModel *model;
  SplicerBox2 *splicer_box;
  Model *cutscene;
  Enemy *animation;
  int repeat;

  if (sister->unknown_234 != 3) {
    if (sister->unknown_234 == 4) {
      model = sister->model;
      animation = (Enemy *)2;
      repeat = 0;
      AnimatedModel_PlayAnimationSlot(model, (int)animation, repeat);
    } else if (sister->unknown_234 == 5) {
      model = sister->model;
      animation = (Enemy *)17;
      repeat = 1;
      AnimatedModel_PlayAnimationSlot(model, (int)animation, repeat);
    }
  } else if (sister->unknown_290 - 65280 == 255) {
    AnimatedModel_PlayAnimationSlot(sister->model, 0, 0);
    splicer_box = (SplicerBox2 *)Game_FindEntityByName(GetApp()->game, "box_LittleSister_Cutscene_5");
    if (splicer_box != NULL) {
      splicer_box->unknown_74 = 0;
    }
    SPRINTF(name, "%c", LevelLoader_GetSceneFileName(GetApp()->game->level->loader, 5));
    STRCPY(name, LevelLoader_GetSceneFileName(GetApp()->game->level->loader, 5));
    cutscene = (Model *)Game_FindEntityByName(GetApp()->game, name);
    if (cutscene != NULL) {
      cutscene->unknown_74 = 0;
    }
  } else {
    if (sister->unknown_290 != 1) {
      return 0;
    }
    *(short *)&sister->unknown_290 = 2;
    model = sister->model;
    animation = (Enemy *)1;
    repeat = 0;
    AnimatedModel_PlayAnimationSlot(model, (int)animation, repeat);
  }
  return 0;
}

// Runs her to a vent, climbs in, and brings her back out.
int LittleSister_UpdateFleeToVent(Sister *sister) {
  int is_threatened;
  unsigned char step;
  Vec3 *own_position;
  AnimatedModel *model;
  Enemy *animation;
  AnimatedModel *model2;

  if (sister->big_daddy != NULL) {
    is_threatened = sister->is_threatened;
    if (is_threatened != 0 && AnimatedModel_GetAnimationSlot(sister->model) != 19 &&
        AnimatedModel_GetAnimationSlot(sister->model) != 18) {
      StateMachine_ChangeState(sister->state_machine, 6);
    }
  }
  if (sister->vent == NULL) {
  return_to_idle:;
    StateMachine_ChangeState(sister->state_machine, 1);
  } else {
    step = *(signed char *)&sister->step;
    if (step == 1) {
      if (sister->big_daddy != NULL) {
        goto return_to_idle;
      }
    } else {
      if (step != 4 && step != 5) {
        return 0;
      }
      if (sister->work_time > 0) {
        if (step != 5) {
          sister->work_time--;
        }
      } else {
        own_position = &sister->saved_position;
        if (step == 5) {
          sister->position = (int)own_position;
        }
        AnimatedModel_ResumeAnimation(sister->model, 1, 0);
        sister->work_time = 0;
        VCALL(sister->model, MODEL_SET_ROTATION)(sister->model, 0, 0, 0);
        if (AnimatedModel_GetAnimationSlot(sister->model) == 19 ||
            AnimatedModel_GetAnimationSlot(sister->model) == 18) {
          Vec3_Copy((Vec3 *)&sister->model->position, (Vec3 *)((int)sister + 688));
          VCALL(sister->model, MODEL_SET_ROTATION)(sister->model, sister->unknown_2bc, sister->unknown_2c0,
                                                   sister->unknown_2c4);
          if (AnimatedModel_IsAnimationFinished(sister->model, 1, 0) != 0) {
            if (AnimatedModel_GetAnimationSlot(sister->model) != 19) {
              model2 = sister->model;
              sister->position = (int)&model2->position;
              goto return_to_idle;
            }
            if (sister->big_daddy == NULL) {
              sister->step = 11;
              sister->unknown_74 = 0;
            } else {
              sister->work_time = 3;
              AnimatedModel_PlayAnimationSlot(sister->model, 18, 0);
              AnimatedModel_PauseAnimation(sister->model, 1, 0);
              sister->step = 5;
              sister->position = (int)&sister->model->position;
            }
          }
        } else {
          if (sister->big_daddy != NULL) {
            LittleSister_UpdateWaitForPlayer(sister);
          }
          AnimatedModel_FaceDirection(sister->model, &sister->move_direction);
          sister->step = 4;
          if (sister->big_daddy != NULL) {
            if (AnimatedModel_GetAnimationSlot(sister->model) != 14) {
              model = sister->model;
              animation = (Enemy *)14;
              AnimatedModel_PlayAnimationSlot(model, (int)animation, 1);
            }
          } else if (AnimatedModel_GetAnimationSlot(sister->model) != 12) {
            model = sister->model;
            animation = (Enemy *)12;
            AnimatedModel_PlayAnimationSlot(model, (int)animation, 1);
          }
          if (LittleSister_StepAlongPath(sister, 0xd0000) != 0 && AnimatedModel_GetAnimationSlot(sister->model) != 19) {
            VCALL(sister->model, MODEL_SET_ROTATION)(sister->model, sister->vent->unknown_270->unknown_ac,
                                                     sister->vent->unknown_270->unknown_b0,
                                                     sister->vent->unknown_270->unknown_b4);
            AnimatedModel_PlayAnimationSlot(sister->model, 19, 0);
            sister->position = (int)own_position;
          }
        }
      }
    }
  }
  return 0;
}

void LittleSister_UpdateFloorHeight(LittleSister *little_sister) {
  little_sister->floor_height = little_sister->position->new_y - ((little_sister->model->up.y >> 6) * 1024 >> 10) * 64;
}

// Her everyday behaviour: keep up with the Big Daddy, look for bodies, take fright.
int LittleSister_UpdateFollowBigDaddy(Sister *sister) {
  StateMachine *machine;
  int is_dead;
  unsigned char variant;
  unsigned char step;
  int state_id;
  int distance;

  if (sister->step == 6) {
    machine = sister->state_machine;
    state_id = 8;
    StateMachine_ChangeState(machine, state_id);
  } else {
    LittleSister_UpdateWaitForPlayer(sister);
    if (sister->is_threatened != 0) {
      StateMachine_ChangeState(sister->state_machine, 6);
    choose_action:;
      step = *(signed char *)&sister->step;
      if (step == 3) {
        machine = sister->state_machine;
        state_id = 6;
        StateMachine_ChangeState(machine, state_id);
      } else if (sister->big_daddy != NULL) {
        distance = sister->big_daddy->distance_to_sister;
        if (distance > 4000) {
          if (AnimatedModel_GetAnimationSlot(sister->model) != 3) {
            AnimatedModel_PlayAnimationSlot(sister->model, 3, 1);
          }
        } else {
          goto follow_path;
        }
      } else {
      follow_path:;
        if (step == 1) {
          if (Enemy_Patrol((Enemy *)sister, 0) != 0) {
            if (sister->gather_cooldown <= 0 && GetApp()->game->level_number != 4) {
              if (GetApp()->game->level_number != 5) {
                StateMachine_ChangeState(sister->state_machine, 4);
              }
              sister->gather_cooldown = 1000;
            } else {
              if (LittleSister_CheckScriptedVent(sister) != 0) {
                return 0;
              }
            turn_and_look:;
              AnimatedModel_FaceDirection(sister->model, &sister->move_direction);
              LittleSister_LookForThreats(sister);
            }
          } else {
            if (AnimatedModel_GetAnimationSlot(sister->model) != 14) {
              AnimatedModel_PlayAnimationSlot(sister->model, 14, 1);
            }
            goto turn_and_look;
          }
        } else {
          if (AnimatedModel_GetAnimationSlot(sister->model) != 3) {
            AnimatedModel_PlayAnimationSlot(sister->model, 3, 1);
          }
          LittleSister_LookForThreats(sister);
        }
      }
    } else {
      if (sister->big_daddy != NULL) {
        is_dead = sister->big_daddy->is_dead;
        if (is_dead != 0) {
          StateMachine_SetState(sister->state_machine, 8, 1);
          goto choose_action;
        }
      }
      if (GetApp()->game->level_number == 3) {
        variant = *(signed char *)&sister->unknown_234;
        if (variant == 4) {
          StateMachine_SetState(sister->state_machine, 8, 1);
        } else {
          goto choose_action;
        }
      } else {
        goto choose_action;
      }
    }
  }
  return 0;
}

int LittleSister_UpdateFollowProtector(Enemy *little_sister) {
  Vec3 target_position;
  Vec3 position;
  Difference3 difference;
  App *app;
  Vec3 *direction;
  int zero;
  AnimatedModel *model;
  Enemy *animation;
  unsigned char first_counter;
  BrewHelpers *helpers;
  int dispatcher;
  int *watched;
  BrewHelpers *helpers2;
  int later_dispatcher;
  Enemy *object;
  Enemy *second_object;
  Enemy *third_object;

  little_sister->radius = 0x140000;
  if (little_sister->attack_step < 3000) {
    app = GetApp();
    VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 57);
  }
  direction = &little_sister->move_direction;
  zero = 0;
  if (little_sister->protector != NULL) {
    VCALL(little_sister->protector, 28)(&target_position, little_sister->protector);
    object = little_sister;
    VCALL(object, ENTITY_GET_POSITION)(&position, object);
    Vec3_Subtract((Vec3 *)&difference, &target_position, &position);
    Vec3_Copy(direction, (Vec3 *)&difference);
    AnimatedModel_FaceDirection(little_sister->model, direction);
    if ((unsigned int)little_sister->path.count > 1) {
      if (AnimatedModel_GetAnimationSlot(little_sister->model) != 12) {
        AnimatedModel_PlayAnimationSlot(little_sister->model, 12, 1);
      }
      Enemy_FollowPath(little_sister);
    } else if (little_sister->protector->distance_to_sister < 500) {
      if (little_sister->protector->distance_to_sister < 400) {
        AnimatedModel_MoveBackward(little_sister->model, 0x10000);
      }
      if (AnimatedModel_GetAnimationSlot(little_sister->model) != 15) {
        model = little_sister->model;
        animation = (Enemy *)15;
        AnimatedModel_PlayAnimationSlot(model, (int)animation, 1);
      }
    } else {
      AnimatedModel_MoveForward(little_sister->model, little_sister->move_speed);
      if (AnimatedModel_GetAnimationSlot(little_sister->model) != 12) {
        model = little_sister->model;
        animation = (Enemy *)12;
        AnimatedModel_PlayAnimationSlot(model, (int)animation, 1);
      }
    }
  } else if (little_sister->look_target != NULL) {
    VCALL(little_sister->look_target, ENTITY_GET_POSITION)(&target_position, little_sister->look_target);
    second_object = little_sister;
    VCALL(second_object, ENTITY_GET_POSITION)(&position, second_object);
    Vec3_Subtract((Vec3 *)&difference, &target_position, &position);
    Vec3_Copy(direction, (Vec3 *)&difference);
    AnimatedModel_FaceDirection(little_sister->model, direction);
  }
  if (GetApp()->game->level->state == 1) {
    GetApp();
    if (GetApp()->game->level_number == 3 && GetApp()->game->level->is_choice_tip_shown == 0) {
      first_counter = *(signed char *)&GetApp()->game->level->total_harvested;
      if (first_counter + *(unsigned char *)&GetApp()->game->level->total_rescued == 0) {
        helpers = (BrewHelpers *)GetApp()->game->level->player;
        dispatcher = GetApp()->game->dispatcher;
        difference.unknown_0 = NULL;
        SendEntityEvent(dispatcher, NULL, (Entity *)helpers, 0, 34, difference.unknown_0);
      }
    }
  }
  if (little_sister->is_defeated != 0) {
    watched = little_sister->look_target;
    if (watched != NULL) {
      VCALL(little_sister->look_target, ENTITY_GET_POSITION)(&target_position, little_sister->look_target);
      third_object = little_sister;
      VCALL(third_object, ENTITY_GET_POSITION)(&position, third_object);
      Vec3_Subtract((Vec3 *)&difference, &target_position, &position);
      Vec3_Copy(direction, (Vec3 *)&difference);
      AnimatedModel_FaceDirection(little_sister->model, direction);
      if (GetApp()->game->level->state == 1) {
        helpers2 = (BrewHelpers *)GetApp()->game->level->player;
        later_dispatcher = GetApp()->game->dispatcher;
        difference.unknown_0 = NULL;
        SendEntityEvent(later_dispatcher, NULL, (Entity *)helpers2, 0, 34, difference.unknown_0);
      } else if (GetApp()->game->level->state == 2) {
        little_sister->is_defeated = zero;
      }
    }
  }
  little_sister->is_dead = 1;
  return 0;
}

// Walks her to a corpse and keeps her drawing from it until done.
int LittleSister_UpdateGatherAdam(Sister *sister) {
  int is_threatened;
  StateMachine *machine;
  int state_id;
  int distance_squared;
  signed char is_silent;
  App *app;
  App *app2;
  int time_left;

  if (sister->big_daddy != NULL) {
    is_threatened = sister->is_threatened;
    if (is_threatened != 0) {
      machine = sister->state_machine;
      state_id = 6;
      StateMachine_ChangeState(machine, state_id);
    } else {
      goto keep_walking;
    }
  } else {
  keep_walking:;
    sister->step = 7;
    sister->look_delay = 1000;
    LittleSister_UpdateWaitForPlayer(sister);
    if (sister->step == 1) {
      sister->step = 7;
    work_on_body:;
      is_silent = sister->unknown_3c >= 0;
      if (sister->unknown_3c != 0) {
        distance_squared = sister->distance_squared;
        is_silent = distance_squared >= 3000;
      }
      if (!is_silent && AnimatedModel_GetAnimationSlot(sister->model) == 10) {
        switch (AnimatedModel_GetCurrentFrame(sister->model, 1, 0)) {
        case 20:
          app = GetApp();
          VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 69);
          break;
        case 10:
          app2 = GetApp();
          VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 68);
          break;
        }
      }
      if (AnimatedModel_GetAnimationSlot(sister->model) == 10) {
        if (sister->work_time > 0) {
          time_left = sister->work_time - 1;
          sister->work_time = time_left;
        } else {
          sister->look_delay = 50;
          StateMachine_ChangeState(sister->state_machine, 1);
          sister->work_time = 0;
        }
      } else {
        AnimatedModel_FaceDirection(sister->model, &sister->move_direction);
        if (LittleSister_StepAlongPath(sister, 0x60000) == 0 || AnimatedModel_GetAnimationSlot(sister->model) == 10) {
          return 0;
        }
        AnimatedModel_PlayAnimationSlot(sister->model, 10, 1);
        sister->work_time = 200;
      }
    } else if (sister->step != 7) {
      machine = sister->state_machine;
      state_id = 1;
      StateMachine_ChangeState(machine, state_id);
    } else {
      goto work_on_body;
    }
  }
  return 0;
}

int LittleSister_UpdateHarvest(Sister *sister) {
  Color color;
  App *app;

  AnimatedModel_SetCurrentFrame(sister->unknown_238->animated_model, 0);
  VCALL(sister->unknown_238->animated_model, MODEL_UPDATE)(sister->unknown_238->animated_model, 0, 1);
  if (AnimatedModel_IsAnimationFinished(sister->model, 1, 0) != 0) {
    app = GetApp();
    VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 58);
    color.red = 94;
    color.green = 123;
    color.blue = 16;
    color.alpha = 225;
    StartScreenFlash((Flash *)GetApp()->game->level, &color, 25);
    GetApp()->game->level->fade_alpha = 50;
    StateMachine_ChangeState(sister->state_machine, 12);
  }
  return 0;
}

int LittleSister_UpdateIdleState(Sister *sister) {
  if (AnimatedModel_IsAnimationFinished(sister->model, 1, 0) != 0) {
    StateMachine_ChangeState(sister->state_machine, 1);
  }
  StateMachine_ChangeState(sister->state_machine, 1);
  return 0;
}

// Places her by the vent's mouth while she climbs in or out.
int LittleSister_UpdateInVent(Sister *sister) {
  Vec3 direction;
  Vec3 offset;
  Vec3 spot;
  int is_threatened;
  int *height;
  int vent_angle;
  int *height2;
  int *height3;
  AnimatedModel *model;

  if (sister->big_daddy != NULL) {
    is_threatened = sister->is_threatened;
    if (is_threatened != 0) {
      StateMachine_ChangeState(sister->state_machine, 6);
    }
  }
  if (AnimatedModel_GetAnimationSlot(sister->model) == 19 || AnimatedModel_GetAnimationSlot(sister->model) == 18) {
    if (AbsInt(sister->vent->unknown_270->unknown_ac) <= 0xa0000) {
      offset.z = 0x10000;
      offset.x = 0;
      offset.y = 0;
      Vec3_Copy(&direction, &offset);
      Vec3_Scale(&offset, &direction, 0xa0000);
      Vec3_Add(&spot, (Vec3 *)AT(int, sister->vent, 104), &offset);
      Vec3_Copy((Vec3 *)&sister->model->position, &spot);
      height = (int *)&sister->model->position_y;
      *height -= 0xe0000;
      VCALL(sister->model, MODEL_SET_ROTATION)(sister->model, 0x5a0000, 0, 0);
    } else {
      vent_angle = sister->vent->unknown_270->unknown_ac;
      if (vent_angle >= 0x500000 && vent_angle <= 0x640000) {
        offset.x = 0x10000;
        offset.y = 0;
        offset.z = 0;
        Vec3_Copy(&direction, &offset);
        Vec3_Scale(&offset, &direction, 0xa0000);
        Vec3_Add(&spot, (Vec3 *)AT(int, sister->vent, 104), &offset);
        Vec3_Copy((Vec3 *)&sister->model->position, &spot);
        height2 = (int *)&sister->model->position_y;
        *height2 -= 0xe0000;
        VCALL(sister->model, MODEL_SET_ROTATION)(sister->model, 0xb40000, 0, 0);
      } else if (vent_angle <= -5242880 && vent_angle >= -6553600) {
        offset.x = 0x10000;
        offset.y = 0;
        offset.z = 0;
        Vec3_Copy(&direction, &offset);
        Vec3_Scale(&offset, &direction, 0xa0000);
        Vec3_Add(&spot, (Vec3 *)AT(int, sister->vent, 104), &offset);
        Vec3_Copy((Vec3 *)&sister->model->position, &spot);
        height3 = (int *)&sister->model->position_y;
        *height3 -= 0xe0000;
        VCALL(sister->model, MODEL_SET_ROTATION)(sister->model, 0xb40000, 0, 0);
      }
    }
    if (AnimatedModel_IsAnimationFinished(sister->model, 1, 0) != 0 &&
        AnimatedModel_GetAnimationSlot(sister->model) == 19 && sister->big_daddy != NULL) {
      sister->step = 5;
      model = sister->model;
      sister->position = (int)&model->position;
    }
  }
  return 0;
}

int LittleSister_UpdateRescue(Sister *sister) {
  Color color;
  App *app;
  App *app2;

  if (AnimatedModel_GetCurrentFrame(sister->model, 1, 0) >= 2 &&
      AnimatedModel_GetCurrentFrame(sister->model, 1, 0) < 30) {
    app = GetApp();
    VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 3);
  }
  if (AnimatedModel_GetCurrentFrame(sister->model, 1, 0) >= 30) {
    app2 = GetApp();
    VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 60);
  }
  AnimatedModel_SetCurrentFrame(sister->unknown_238->animated_model, 0);
  VCALL(sister->unknown_238->animated_model, MODEL_UPDATE)(sister->unknown_238->animated_model, 0, 1);
  if (AnimatedModel_IsAnimationFinished(sister->model, 1, 0) != 0) {
    color.red = 255;
    color.green = 255;
    color.blue = 255;
    color.alpha = 255;
    StartScreenFlash((Flash *)GetApp()->game->level, &color, 25);
    GetApp()->game->level->fade_alpha = 50;
    StateMachine_ChangeState(sister->state_machine, 11);
    sister->big_daddy = NULL;
    if (sister->unknown_248 != 0) {
      operator_delete_array(sister->unknown_248);
      sister->unknown_248 = 0;
    }
    sister->work_time = 0;
  }
  return 0;
}

int LittleSister_UpdateScriptedAction(Steinman *little_sister) {
  if (AnimatedModel_IsAnimationFinished(little_sister->model, 1, 0) != 0) {
    switch (little_sister->unknown_234) {
    case 5:
      AnimatedModel_PlayAnimationSlot(little_sister->model, 17, 1);
    default:
      break;
    case 3:
      if (little_sister->unknown_290 - 65280 == 255) {
        *(short *)&little_sister->unknown_290 = 1;
      } else if (little_sister->unknown_290 == 2) {
        little_sister->is_dead = 1;
        little_sister->is_active = 0;
        little_sister->is_solid = 0;
      }
      break;
    case 4:
      little_sister->position->x = AnimatedModel_GetBone(little_sister->model, 0)->world_x;
      little_sister->position->y = AnimatedModel_GetBone(little_sister->model, 0)->world_y;
      little_sister->position->z = AnimatedModel_GetBone(little_sister->model, 0)->world_z;
      Steinman_SetPreviousPosition(little_sister, little_sister->position);
      little_sister->distance_to_target = 6;
      StateMachine_ChangeState(little_sister->state_machine_2, 8);
      little_sister->is_defeated = 0;
      break;
    }
  }
  return 1;
}

int LittleSister_UpdateThankYou(Sister *sister) {
  App *app;
  int frame;

  if (AnimatedModel_GetCurrentFrame(sister->model, 1, 0) >= 20 &&
      AnimatedModel_GetCurrentFrame(sister->model, 1, 0) <= 40) {
    app = GetApp();
    VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 59);
  }
  frame = AnimatedModel_GetCurrentFrame(sister->model, 1, 0);
  if (frame >= AnimatedModel_GetFrameCount(sister->model, 1, 0) - 20) {
    StateMachine_ChangeState(sister->state_machine, 4);
    Level_ChangeState(GetApp()->game->level, 35, 10);
    SendEntityEvent(GetApp()->game->dispatcher, (Entity *)sister, (Entity *)sister->unknown_238, 0, 44, NULL);
    sister->step = 4;
  }
  return 0;
}

int LittleSister_UpdateWaitForPlayer(Sister *sister) {
  int range;
  Vec3 own_position;
  Vec3 waypoint_position;
  BrewHelpers *helpers;
  Vec3 *waypoint;
  int waypoint_y;
  TraceHit *hit;
  Entity *hit_entity;
  int is_visible;
  Sister *sister_object;

  helpers = sister->player;
  if (helpers != NULL) {
    range = 0x1e0000;
    if (sister->step == 3) {
      range = 0x320000;
    }
    if (Enemy_CanNotice((Enemy6 *)sister, (Target7 *)helpers, &range, 0x870000, 0xd70000, 0) != 0) {
      sister_object = sister;
      VCALL(sister_object, ENTITY_GET_POSITION)(&own_position, sister_object);
      own_position.y += 0x60000;
      waypoint = &sister->waypoints[sister->waypoint_index];
      waypoint_position.x = waypoint->x;
      waypoint_y = waypoint->y;
      waypoint_position.y = waypoint_y;
      waypoint_position.z = waypoint->z;
      waypoint_position.y = waypoint_y + 0x60000;
      hit = CollisionMap_TraceMovement((CollisionMap *)GetApp()->game->level->collision->tree, &own_position,
                                       &waypoint_position, (Mover5 *)sister, 5);
      switch ((unsigned int)hit->kind) {
      case 2:
        hit_entity = hit->entity;
        is_visible = 0;
        if ((int)hit_entity != (int)sister) {
          break;
        }
      case 0:
      case 1:
        is_visible = 1;
        break;
      default:
        is_visible = 0;
        break;
      }
      if (is_visible == 0) {
        sister->step = 3;
      } else {
        sister->step = 1;
      }
    } else {
      if (sister->step == 1) {
        return 0;
      }
      sister->step = 1;
    }
  } else {
    sister->player = (BrewHelpers *)GetApp()->game->level->player;
  }
  return 0;
}

int LittleSister_UpdateWalk(Enemy *little_sister) {
  Vec3 point;
  Vec3 position;
  int difference[3];
  unsigned char mode;
  Vec3 *direction;
  Enemy *object;

  if (little_sister->protector->is_dead != 0) {
    StateMachine_ChangeState(little_sister->state_machine, 8);
  }
  if (little_sister->unknown_294 == 0) {
    mode = AT(signed char, little_sister, 716);
    if (mode == 1) {
      StateMachine_ChangeState(little_sister->state_machine, 1);
    }
  }
  direction = &little_sister->move_direction;
  if (little_sister->path.count == 1) {
    if ((int)CollisionMap_GetDistance((CollisionMap *)GetApp()->game->level->collision->tree, little_sister->position,
                                      &little_sister->little_sister) > 0x140000) {
      if (AnimatedModel_GetAnimationSlot(little_sister->model) != 12) {
        Enemy_PlayAnimation(little_sister, 12, 0);
      }
      LittleSister_StepAlongPath((Sister *)little_sister, 0xa0000);
    } else {
      if (AnimatedModel_GetAnimationSlot(little_sister->model) != 5) {
        Enemy_PlayAnimation(little_sister, 5, 0);
      }
      VCALL(little_sister->target, ENTITY_GET_POSITION)(&point, little_sister->target);
      object = little_sister;
      VCALL(object, ENTITY_GET_POSITION)(&position, object);
      Vec3_Subtract((Vec3 *)difference, &point, &position);
      Vec3_Copy(direction, (Vec3 *)difference);
    }
    AnimatedModel_FaceDirection(little_sister->model, direction);
  } else if (little_sister->path.count == 0) {
    if (little_sister->unknown_294 != 0) {
      Enemy_FindVent(little_sister);
      point.x = little_sister->little_sister.x;
      point.y = little_sister->little_sister.y;
      point.z = little_sister->little_sister.z;
      point.y += 0xa0000;
      Enemy_BuildPathTo(little_sister, &point);
    }
    if (AnimatedModel_GetAnimationSlot(little_sister->model) != 3) {
      AnimatedModel_PlayAnimationSlot(little_sister->model, 3, 1);
    }
  } else {
    if (AnimatedModel_GetAnimationSlot(little_sister->model) != 12) {
      Enemy_PlayAnimation(little_sister, 12, 0);
    }
    AnimatedModel_FaceDirection(little_sister->model, direction);
    LittleSister_StepAlongPath((Sister *)little_sister, 0xa0000);
  }
  return 0;
}

int LittleSister_WalkToEntity(Sister *little_sister, Entity *target) {
  Vec3 target_position;
  int has_arrived;
  Entity *target_object;

  target_object = target;
  VCALL(target_object, ENTITY_GET_POSITION)(&target_position, target_object);
  if (Entity_CanSeePoint((int *)little_sister, &target_position) != 0) {
    little_sister->path.count = 0;
    Vec3List_Append(&little_sister->path, target->position);
    little_sister->path_step = 0;
  }
  has_arrived = LittleSister_StepAlongPath(little_sister, 0xa0000);
  if (has_arrived != 0) {
    return 1;
  }
  return has_arrived;
}

Quad *LittleSister_Destroy(LittleSister *sister, int free_memory) {
  unsigned int index;
  Slot19 *slot;
  StateObject *state;
  Quad *result;
  StateObject *state_object;

  sister->methods = (int)LittleSister_methods;
  if (sister->state_machine != NULL) {
    VCALL(sister->state_machine, OBJECT_DESTROY)(sister->state_machine, 1);
    sister->state_machine = NULL;
  }
  index = 0;
  do {
    slot = (Slot19 *)((int)sister + index * 4);
    state = slot->state_object;
    if (state != NULL) {
      state_object = state;
      VCALL(state_object, OBJECT_DESTROY)(state_object, 1);
      slot->state_object = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 15);
  if (sister->target_name != NULL) {
    operator_delete_array((int)sister->target_name);
    sister->target_name = NULL;
  }
  if (sister->model_2 != NULL) {
    VCALL(sister->model_2, MODEL_DESTROY)(sister->model_2, 1);
    sister->model_2 = NULL;
  }
  *(int *)&sister->vec3_list = (int)Vec3List_methods;
  if (sister->vec3_list.items != NULL) {
    FREE(sister->vec3_list.items);
    sister->vec3_list.items = NULL;
  }
  sister->unknown_2d4 = (int)List4_methods;
  if (sister->unknown_2d8 != 0) {
    FREE(sister->unknown_2d8);
    sister->unknown_2d8 = 0;
  }
  sister->unknown_298 = (int)VentList_methods;
  if (sister->unknown_29c != 0) {
    FREE(sister->unknown_29c);
    sister->unknown_29c = 0;
  }
  result = AnimatedEntity_Destroy((EntityView *)sister, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)sister);
  }
  return result;
}
