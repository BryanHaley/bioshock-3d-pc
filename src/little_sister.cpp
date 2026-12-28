// The Little Sisters: wandering, hiding in vents, being rescued or harvested.

#include "bioshock.h"

// Builds the Little Sister and wires up every state of her behaviour.
LittleSister::LittleSister(char *name, int cutscene) : AnimatedEntity(name) {
  Vec3 start_point;
  PointList *scripted_points;
  AnimatedModel *model;
  LittleSister **state_slots;
  PlayerStateMachine *machine;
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

  unknown_298 = (int)VentList_methods;
  unknown_2a4 = 0;
  animated_model = (AnimatedModel *)16;
  unknown_29c = (int)MALLOC(0);
  unknown_2a0 = 0;
  unknown_2d4 = (int)List4_methods;
  new_capacity = 0;
  unknown_2e4 = 16;
  threat = (int)MALLOC(0);
  slot = 0;
  *(int *)&vec3_list = (int)Vec3List_methods;
  vec3_list.capacity = 0;
  vec3_list.growth = 16;
  scripted_points = &vec3_list;
  vec3_list.waypoints = (Vec3 *)MALLOC(0);
  vec3_list.path_length = 0;
  LoadModel(cutscene);
  model = this->model;
  position = (Vec3 *)&model->position;
  facing = (Vec3 *)(int)&model->forward;
  unknown_2c8 = 0;
  right = (Vec3 *)(int)&model->right;
  is_defeated = cutscene;
  unknown_290 = 65535;
  state_slots = (LittleSister **)&this->alert_state;
  machine = (PlayerStateMachine *)operator new(20);
  if (machine != NULL) {
    machine->unknown_0 = (int)table_15;
    machine->owner = (Player *)this;
    machine->current_state = NULL;
    machine->previous_state = NULL;
    machine->states = state_slots;
  }
  state_machine = machine;
  index = 0;
  do {
    state = (StateObject *)operator new(188);
    if (state != NULL) {
      state->unknown_0 = (int)table_8;
      state->index = (signed char)index;
      state->little_sister = this;
      state->unknown_b4 = 0;
    }
    *(int *)((int)this + index * 4 + 596) = (int)state;
    index = (index + 1) & 255;
  } while (index < 15);
  follow_state = (FollowState *)loot_count;
  follow_state->unknown_8 = (int)LittleSister_EnterWalkState;
  follow_state->unknown_c = (int)LittleSister_UpdateFollowBigDaddy;
  follow_state->unknown_10 = (int)LittleSister_LeaveState;
  alert_state = this->alert_state;
  alert_state->unknown_8 = (int)LittleSister_EnterAlertState;
  alert_state_exits = (AlertStateExits *)((int)alert_state + 12);
  alert_state_exits->unknown_0 = (int)LittleSister_Activate;
  alert_state_exits->unknown_4 = (int)LittleSister_LeaveState;
  idle_state = (IdleState *)this->idle_state;
  idle_state->unknown_8 = (int)LittleSister_EnterIdleState;
  idle_state_exits = (IdleStateExits *)((int)idle_state + 12);
  idle_state_exits->unknown_0 = (int)LittleSister_UpdateIdleState;
  idle_state_exits->unknown_4 = (int)LittleSister_LeaveState;
  gather_state = this->gather_state;
  gather_state->unknown_8 = (int)Enemy_ChaseForAWhile;
  gather_state_exits = (GatherStateExits *)((int)gather_state + 12);
  gather_state_exits->unknown_0 = (int)LittleSister_UpdateGatherAdam;
  gather_state_exits->unknown_4 = (int)LittleSister_LeaveState;
  flee_state = this->flee_state;
  flee_state->unknown_8 = (int)Enemy_PathToVent;
  flee_state_exits = (FleeStateExits *)((int)flee_state + 12);
  flee_state_exits->unknown_0 = (int)LittleSister_UpdateFleeToVent;
  flee_state_exits->unknown_4 = (int)LittleSister_LeaveState;
  scared_state = this->scared_state;
  scared_state->unknown_8 = (int)LittleSister_EnterScared;
  scared_state_exits = (ScaredStateExits *)((int)scared_state + 12);
  scared_state_exits->unknown_0 = (int)LittleSister_UpdateWalk;
  scared_state_exits->unknown_4 = (int)LittleSister_LeaveState;
  sixth_state = this->sixth_state;
  sixth_state->unknown_8 = (int)Enemy_HeadToExit;
  sixth_state_exits = (SixthStateExits *)((int)sixth_state + 12);
  sixth_state_exits->unknown_0 = (int)LittleSister_UpdateFollowProtector;
  sixth_state_exits->unknown_4 = (int)LittleSister_LeaveState;
  harvest_state = this->harvest_state;
  harvest_state->unknown_8 = (int)LittleSister_EnterHarvest;
  harvest_state_exits = (HarvestStateExits *)((int)harvest_state + 12);
  harvest_state_exits->unknown_0 = (int)LittleSister_UpdateHarvest;
  harvest_state_exits->unknown_4 = (int)LittleSister_LeaveState;
  rescue_state = this->rescue_state;
  rescue_state->unknown_8 = (int)LittleSister_EnterRescue;
  rescue_state_exits = (RescueStateExits *)((int)rescue_state + 12);
  rescue_state_exits->unknown_0 = (int)LittleSister_UpdateRescue;
  rescue_state_exits->unknown_4 = (int)LittleSister_LeaveState;
  cutscene_state = this->cutscene_state;
  cutscene_state->unknown_8 = (int)LittleSister_UpdateCutscene;
  cutscene_state_exits = (CutsceneStateExits *)((int)cutscene_state + 12);
  cutscene_state_exits->unknown_0 = (int)LittleSister_UpdateScriptedAction;
  cutscene_state_exits->unknown_4 = (int)LittleSister_LeaveState;
  thank_you_state = this->thank_you_state;
  thank_you_state->unknown_8 = (int)LittleSister_Rescue;
  thank_you_state_exits = (ThankYouStateExits *)((int)thank_you_state + 12);
  thank_you_state_exits->unknown_0 = (int)LittleSister_UpdateThankYou;
  thank_you_state_exits->unknown_4 = (int)LittleSister_LeaveState;
  slug_state = this->slug_state;
  slug_state->unknown_8 = (int)LittleSister_ShowHarvestedSlug;
  slug_state_exits = (SlugStateExits *)((int)slug_state + 12);
  slug_state_exits->unknown_0 = (int)LittleSister_Harvest;
  slug_state_exits->unknown_4 = (int)LittleSister_LeaveState;
  vent_state = this->vent_state;
  vent_state->unknown_8 = (int)LittleSister_UpdateInVent;
  vent_state_exits = (VentStateExits *)((int)vent_state + 12);
  vent_state_exits->unknown_0 = (int)LittleSister_UpdateInVent;
  vent_state_exits->unknown_4 = (int)LittleSister_LeaveState;
  state_machine->ChangeState(0);
  hit_box = new Model(GetApp()->game->engine);
  model_3 = hit_box;
  Model_Load((ModelView *)hit_box, "Box_littlesister_weapon.m3d");
  this->model->AttachToBone(this->model->GetBone(0), (Attachment *)model_3, 15);
  radius = 0x40000;
  is_threatened = 0;
  *(short *)&patrol_step = 1;
  player = (AnimatedEntity *)GetApp()->game->FindEntityByName("player");
  vec3_list.path_length = 0;
  start_point.x = -11507335;
  start_point.y = -1931673;
  start_point.z = -12273909;
  scripted_points->Append(&start_point);
  current_waypoint = 1;
  gather_cooldown = 500;
}

int LittleSister_Activate(LittleSister *sister) {
  sister->is_active_2 = 1;
  sister->state_machine->ChangeState(1);
  sister->current_waypoint = 1;
  return 0;
}

LittleSister *LittleSister::ChangeState(int state_id) {
  if (state_id < 15) {
    return state_machine->ChangeState(state_id);
  }
  return this;
}

int LittleSister::CheckScriptedVent() {
  if (GetApp()->game->level_number == 4) {
    if (*(unsigned short *)&current_waypoint == 3) {
      state_machine->ChangeState(4);
      if (vent != NULL) {
        step_2 = 4;
      }
    }
    if (*(unsigned short *)&current_waypoint == 6) {
      state_machine->ChangeState(4);
      if (vent != NULL) {
        step_2 = 4;
      }
    }
  }
  return 0;
}

int LittleSister_EnterAlertState(LittleSister *sister) {
  sister->PlayAnimation(3, 0);
  if (sister->is_active_2 != 0) {
    sister->state_machine->ChangeState(1);
  }
  sister->current_waypoint = 1;
  return 0;
}

int LittleSister_EnterCutsceneState(ThuggishSplicer *sister) {
  Vec3 origin;

  if (sister->is_defeated != 0) {
    origin.x = 0;
    origin.y = 0;
    origin.z = 0;
    if (((Vec3 *)&sister->model->position)->Equals(&origin) != 0) {
      sister->position = (Vec3 *)(int)&sister->previous_position;
      *(int *)sister->position = sister->model->GetBone(0)->world_x;
      sister->position->y = sister->model->GetBone(0)->world_y;
      sister->position->z = sister->model->GetBone(0)->world_z;
    }
  }
  sister->radius = 0xa0000;
  return 0;
}

int LittleSister_EnterHarvest(LittleSister *sister) {
  int position[3];
  App *app;
  LittleSister *sister_object;

  sister->is_active = 1;
  sister_object = sister;
  GET_POSITION(sister_object, (Vec3 *)position);
  sister->previous_position.Copy2((Vec3 *)position);
  sister->position = (Vec3 *)(int)&sister->previous_position;
  AT(AnimatedModel *, sister->player, 680)->PlayAnimationSlot(9, 0);
  ((Vec3 *)&sister->model->position)->Copy2((Vec3 *)&AT(AnimatedModel *, sister->player, 680)->position);
  GetApp()->game->level->ChangeState(3, 10);
  sister->model->SetRotation((int)AT(AnimatedModel *, sister->player, 680)->yaw,
                             (int)AT(AnimatedModel *, sister->player, 680)->pitch,
                             (int)AT(AnimatedModel *, sister->player, 680)->roll);
  if (sister->model->GetAnimationSlot() != 9) {
    sister->model->PlayAnimationSlot(9, 0);
  }
  app = GetApp();
  app->game->sound->StopAll(0);
  return 0;
}

int LittleSister_EnterIdleState(LittleSister *sister) {
  sister->PlayAnimation(3, 0);
  if (sister->big_daddy == NULL && sister->target_name != NULL) {
    sister->big_daddy = (BigDaddy *)GetApp()->game->FindEntityByName(sister->target_name);
  }
  return 0;
}

int LittleSister_EnterRescue(LittleSister *sister) {
  int position[3];
  App *app;
  LittleSister *sister_object;

  sister_object = sister;
  GET_POSITION(sister_object, (Vec3 *)position);
  sister->previous_position.Copy2((Vec3 *)position);
  sister->position = (Vec3 *)(int)&sister->previous_position;
  AT(AnimatedModel *, sister->player, 680)->PlayAnimationSlot(10, 0);
  ((Vec3 *)&sister->model->position)->Copy2((Vec3 *)&AT(AnimatedModel *, sister->player, 680)->position);
  sister->model->SetRotation((int)AT(AnimatedModel *, sister->player, 680)->yaw,
                             (int)AT(AnimatedModel *, sister->player, 680)->pitch,
                             (int)AT(AnimatedModel *, sister->player, 680)->roll);
  if (sister->model->GetAnimationSlot() != 11) {
    sister->model->PlayAnimationSlot(11, 0);
  }
  app = GetApp();
  app->game->sound->StopAll(0);
  return 0;
}

int LittleSister_EnterWalkState(LittleSister *sister) {
  sister->PlayAnimation(14, 0);
  sister->step_2 = 1;
  return 0;
}

// Reacts to messages: alerts, being harvested or rescued, and keeping beside its Big Daddy.
int LittleSister::HandleMessage(EntityMessage *message, int) {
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
  Vec3 *position_ptr;
  Vec3 *model_position_ptr;
  int dx;
  MessageData *data;
  PlayerStateMachine *machine;
  LittleSister *new_state;
  LittleSister *owner;
  LittleSister *old_state;
  int exit_function;
  LittleSister *exiting_owner;
  LittleSister *entering_owner;
  PlayerStateMachine *machine2;
  int state_id;

  message_type = message->kind;
  if (message_type != 26) {
    if (message_type <= 26) {
      switch (message_type) {
      case 17:
        forwarded_type = message->kind;
        messages = (int)GetApp()->game->dispatcher;
        scratch.unknown_0 = NULL;
        SendEntityEvent(messages, message->sender, big_daddy, 0, forwarded_type, scratch.unknown_0);
        break;
      case 1:
        if (is_active_2 == 0) {
          return 0;
        }
        if (is_defeated == 0) {
          data = message->data;
          new_y = data->contact_point.y + 0x10000;
          position->y = new_y;
        }
        break;
      case 3:
        if (is_active_2 == 0 || is_defeated != 0) {
          return 0;
        }
        new_y = floor_height;
        position->y = new_y;
        break;
      case 2:
        if (message->sender->type == 2 || message->sender->type != 8) {
          break;
        }
        is_busy = is_threatened;
        if (is_busy != 0) {
          break;
        }
        is_dead = is_defeated;
        if (is_dead != 0) {
          break;
        }
        position_ptr = &previous_position;
        sister_position.x = (int)previous_position.x;
        sister_position.y = previous_position.y;
        sister_position.z = (int)previous_position.z;
        model_position_ptr = (Vec3 *)&model->position;
        model_position.x = model_position_ptr->x;
        model_position.y = model_position_ptr->y;
        model_position.z = model_position_ptr->z;
        ((Vec3 *)&delta)->Subtract(&sister_position, &model_position);
        dx = delta.dx;
        scratch.unknown_8 = -delta.unknown_8;
        scratch.unknown_0 = (char *)-dx;
        scratch.unknown_4 = 0;
        dodge_direction.Copy2((Vec3 *)&scratch);
        if (step_2 == 1) {
          scratch.unknown_0 = NULL;
          scratch.unknown_4 = 0;
          scratch.unknown_8 = 0;
          dodge_direction.Copy2((Vec3 *)&scratch);
        }
        if (step_2 == 6) {
          scratch.unknown_0 = NULL;
          scratch.unknown_4 = 0;
          scratch.unknown_8 = 0;
          dodge_direction.Copy2((Vec3 *)&scratch);
          FindPathTo(big_daddy);
        }
        scratch.unknown_0 = (char *)position_ptr->x;
        scratch.unknown_4 = previous_position.y;
        scratch.unknown_8 = (int)previous_position.z;
        ((Vec3 *)&model->position)->Copy2((Vec3 *)&scratch);
        break;
      }
    } else if (message_type != 27) {
      if (message_type == 30) {
        is_active_2 = 1;
      } else if (message_type == 33) {
        machine = state_machine;
        new_state = machine->states[8];
        if (new_state != NULL) {
          owner = (LittleSister *)machine->owner;
          if (owner != NULL) {
            old_state = machine->current_state;
            machine->previous_state = old_state;
            if (old_state != NULL) {
              exit_function = *(int *)&old_state->name[8];
              if (exit_function != 0) {
                exiting_owner = (LittleSister *)machine->owner;
                ((Function)exit_function)(exiting_owner);
              }
            }
            machine->current_state = new_state;
            if (*(Function *)&new_state->name[0] != NULL) {
              entering_owner = (LittleSister *)machine->owner;
              (*(Function *)&new_state->name[0])(entering_owner);
            }
          }
        }
      }
    } else {
      machine2 = state_machine;
      if (*(unsigned char *)&machine2->current_state->state_id == 9) {
        return 0;
      }
      state_id = 9;
      machine2->ChangeState(state_id);
    }
  } else {
    machine2 = state_machine;
    if (*(unsigned char *)&machine2->current_state->state_id != 10) {
      state_id = 10;
      machine2->ChangeState(state_id);
    }
  }
  return 0;
}

int LittleSister_Harvest(LittleSister *sister) {
  unsigned char *total_count;
  unsigned char *level_count;
  Entity *trigger;

  sister->model_2->Update(0, 1);
  ((AnimatedModel *)AT(Block173 *, sister->player, 680))->SetCurrentFrame(0);
  VCALL(AT(Block173 *, sister->player, 680), ENTITY_SET_NAME)(AT(Block173 *, sister->player, 680), 0, 1);
  if (sister->model_2->IsAnimationFinished(1, 0) != 0) {
    GetApp()->game->level->ChangeState(35, 10);
    sister->is_solid = 0;
    SendEntityEvent((int)GetApp()->game->dispatcher, sister, sister->player, 0, 44, NULL);
    Inventory_AddAdam((Inventory *)((int)sister->player + 320), GetApp()->game->level->values->harvest_adam);
    SendEntityEvent((int)GetApp()->game->dispatcher, NULL, sister->player, 0, 53, NULL);
    total_count = &GetApp()->game->level->total_harvested;
    *(signed char *)total_count = *total_count + 1;
    level_count = &GetApp()->game->level->sisters_harvested;
    *(signed char *)level_count = *level_count + 1;
    sister->step_2 = 10;
    if (GetApp()->game->level_number == 3 && GetApp()->game->level->sisters_harvested == 1) {
      trigger = GetApp()->game->FindEntityByName("zTRIGGER_23");
      SendEntityEvent((int)GetApp()->game->dispatcher, sister, trigger, 0, 38, NULL);
    }
    sister->step_2 = 11;
  }
  return 0;
}

RenderState *LittleSister::HoldInPlayerHands() {
  VCALL(AT(Block173 *, player, 680), 48)(AT(Block173 *, player, 680), 0, -851968, 0x20000);
  VCALL(AT(Block173 *, player, 680), ENTITY_IS_HACKED)(AT(Block173 *, player, 680), 0xb40000, 0x140000, 0);
  ((Vec3 *)&model->position)->Copy2((Vec3 *)((int)AT(Block173 *, player, 680) + 68));
  return (RenderState *)model->SetRotation(AT(Block173 *, player, 680)->unknown_ac,
                                           AT(Block173 *, player, 680)->unknown_b0,
                                           AT(Block173 *, player, 680)->unknown_b4);
}

int LittleSister_IsActionFinished(LittleSister *sister) {
  if ((((Block179 *)sister->list.waypoints->z)->unknown_b8 == 6 ||
       ((Block179 *)sister->list.waypoints->z)->unknown_b8 == 7) &&
      AT(int, sister, 1068) != 0) {
    AT(int, sister, 1068) = 0;
    sister->animated_model->SetKeyEventValue(sister->animated_model->GetFrameCount(1, 0), 0, 0);
    sister->animated_model->Update(0, 1);
  }
  return sister->animated_model->IsAnimationFinished(1, 0);
}

void LittleSister::LoadAnimations(int cutscene) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char files[100];
    char second_murder_file[100];
    char tenenbaum_file[100];
    char alert_option_file[100];
    char alert_file[100];
    char alert_option_2_file[100];
    char alert_option_3_file[100];
    char defend_file[100];
    char fall_file[100];
    char harvest_file[100];
    char inject_file[100];
    char rescue_file[100];
    char run_file[100];
    char scream_file[100];
    char walk_file[100];
    char cry_file[100];
    char thank_you_file[100];
    char inject_loop_file[100];
    char from_hole_file[100];
    int late_files[28];
  } together;
  auto &files = together.files;
  auto &second_murder_file = together.second_murder_file;
  auto &tenenbaum_file = together.tenenbaum_file;
  auto &alert_option_file = together.alert_option_file;
  auto &alert_file = together.alert_file;
  auto &alert_option_2_file = together.alert_option_2_file;
  auto &alert_option_3_file = together.alert_option_3_file;
  auto &defend_file = together.defend_file;
  auto &fall_file = together.fall_file;
  auto &harvest_file = together.harvest_file;
  auto &inject_file = together.inject_file;
  auto &rescue_file = together.rescue_file;
  auto &run_file = together.run_file;
  auto &scream_file = together.scream_file;
  auto &walk_file = together.walk_file;
  auto &cry_file = together.cry_file;
  auto &thank_you_file = together.thank_you_file;
  auto &inject_loop_file = together.inject_loop_file;
  auto &from_hole_file = together.from_hole_file;
  auto &late_files = together.late_files;
#else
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
#endif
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
  helpers = (BrewHelpers *)GET_HELPER();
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
      model->SetAnimationName(file_name, index);
    }
    index = (index + 1) & 255;
  } while (index < 20);
}

void LittleSister::LoadModel(int cutscene) {
  Vec3 axis;
  AnimatedModel *model;
  AnimatedModel *model2;
  AnimatedModel *model3;

  model = new AnimatedModel(GetApp()->game->engine);
  this->model = model;
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  model->right.Copy2(&axis);
  model2 = this->model;
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  model2->forward.Copy2(&axis);
  model3 = this->model;
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  model3->up.Copy2(&axis);
  this->model->Load("littlesister_alert.m3d");
  this->model->SetScale(0, 0, 0);
  this->model->SetRotation(0, 0, 0);
  LoadAnimations(cutscene);
}

// Once a second, notes anyone nearby and makes the sister take fright.
int LittleSister::LookForThreats() {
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
  wait_left = *(unsigned short *)&look_delay - 1;
  look_delay = wait_left;
  if ((short)wait_left < 0) {
    look_delay = 0;
  }
  if (look_delay > 0) {
    return look_delay;
  }
  for (i = 0; *(unsigned int *)&(*(PendingSectorList *)&(app = GetApp())->game->list_5).count > i; i++) {
    GetApp();
    entry = (FoundEntry *)&(*(PendingSectorList *)&GetApp()->game->list_5).items[i];
    if (IsWithinRange(entry->threat, 2400) != 0) {
      this->slot = first_slot;
      found_entry = (FoundEntry *)&(*(PendingSectorList *)&GetApp()->game->list_5).items[i];
      threat = found_entry->threat;
      needed = this->slot + 1;
      if (*(unsigned int *)&this->new_capacity < needed) {
        new_capacity = this->new_capacity + unknown_2e4;
        this->new_capacity = new_capacity;
        if (new_capacity < needed) {
          this->new_capacity = needed;
        }
        this->threat = (int)REALLOC(this->threat, this->new_capacity * 4);
      }
      slot = this->slot;
      this->slot = slot + 1;
      ((Threat **)this->threat)[slot] = threat;
      step_2 = 7;
      state_machine->ChangeState(3);
      look_delay = 1000;
      return 1000;
    }
  }
  return (*(PendingSectorList *)&app->game->list_5).count;
}

int LittleSister::Render() {
  unsigned char state_id;
  BrewHelpers *helpers;
  App *(*get_app)(...);
  BrewHelpers *helpers2;
  App *app;
  App *app2;
  App *app3;
  BigDaddy10 *big_daddy;
  App *app4;
  App *app5;
  App *app6;

  state_id = *(signed char *)&state_machine->current_state->state_id;
  helpers = (BrewHelpers *)GET_HELPER();
  get_app = helpers->GetAppInstance;
  if (state_id == 9 || (state_id == 10 || state_id == 12)) {
    if (get_app()->game->level->state != 18) {
      HoldInPlayerHands()->PushMatrix();
      Renderer_SetMatrixMode(0)->LoadIdentity();
      helpers2 = (BrewHelpers *)GET_HELPER();
      if (*(unsigned char *)&state_machine->current_state->state_id == 12) {
        app = helpers2->GetAppInstance();
        app->game->renderer->DrawScaledModel(model_2, 1);
      } else {
        app2 = helpers2->GetAppInstance();
        app2->game->renderer->DrawScaledModel(model, 1);
      }
      app3 = GetApp();
      ((RenderState *)app3->game->renderer->DrawScaledModel((Model *)AT(Block173 *, player, 680), 1))->PopMatrix();
    }
  } else {
    if (state_id != 8 && state_id != 11) {
      big_daddy = (BigDaddy10 *)this->big_daddy;
      if (big_daddy != NULL) {
        app4 = get_app();
        app4->game->renderer->DrawModel(model_3, 1);
      }
    }
    app5 = GetApp();
    app5->game->renderer->DrawScaledModel(model, 1);
    if (is_defeated != 0 && GetApp()->game->level_number == 1) {
      app6 = GetApp();
      app6->game->renderer->DrawModel(model_3, 1);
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

  sister->PlayAnimation(16, 0);
  GET_POSITION(sister->player, &player_position);
  sister->previous_position.Copy2(&player_position);
  Entity_GetFacing(&player_position, sister->player);
  sister->previous_position.x = (int)&((S4942 *)sister->previous_position.x)[20480 * (player_position.x >> 6) >> 10];
  Entity_GetFacing(&player_position, sister->player);
  sister->previous_position.z = (int)&((S4943 *)sister->previous_position.z)[20480 * (player_position.z >> 6) >> 10];
  sister->position = (Vec3 *)&sister->model->position;
  sister->SetPosition(&sister->previous_position);
  GET_POSITION(sister->player, &player_position);
  rescued = sister;
  GET_POSITION(rescued, &position);
  ((Vec3 *)&direction)->Subtract(&player_position, &position);
  sister->velocity.Copy2((Vec3 *)&direction);
  sister->model->FaceDirection(&sister->velocity);
  Inventory_AddAdam((Inventory *)((int)sister->player + 320), GetApp()->game->level->values->rescue_adam);
  events = (int)GetApp()->game->dispatcher;
  direction.unknown_0 = NULL;
  SendEntityEvent(events, NULL, sister->player, 0, 53, direction.unknown_0);
  sister->model->SetTexture("littlesister_after_rescuing.png");
  total_count = (unsigned char *)&GetApp()->game->level->total_rescued;
  *(signed char *)total_count = *total_count + 1;
  level_count = &GetApp()->game->level->sisters_rescued;
  *(signed char *)level_count = *level_count + 1;
  sister->step_2 = 9;
  if (GetApp()->game->level_number == 3 && GetApp()->game->level->sisters_rescued == 1) {
    first_trigger = GetApp()->game->FindEntityByName("zTRIGGER_22");
    other_events = (int)GetApp()->game->dispatcher;
    direction.unknown_0 = NULL;
    SendEntityEvent(other_events, sister, first_trigger, 0, 38, direction.unknown_0);
  }
  if (GetApp()->game->level->sisters_rescued == 3 && GetApp()->game->level->sisters_harvested == 0) {
    helpers = (BrewHelpers *)GET_HELPER();
    if (GetApp()->game->level_number == 4) {
      game = helpers->GetAppInstance()->game;
      trigger_name = "zTRIGGER_36";
    fire_trigger:;
      exit_trigger = game->FindEntityByName(trigger_name);
      if (exit_trigger != NULL) {
        exit_events = (int)GetApp()->game->dispatcher;
        direction.unknown_0 = NULL;
        SendEntityEvent(exit_events, sister, exit_trigger, 0, 38, direction.unknown_0);
      }
    } else if (helpers->GetAppInstance()->game->level_number == 5) {
      game = GetApp()->game;
      trigger_name = "zTRIGGER_20";
      goto fire_trigger;
    }
  }
  return 0;
}

int LittleSister::Reset() {
  int is_dead;
  Vec3 *position;

  if (is_solid != 0 && this->is_dead == 0) {
    is_dead = is_defeated;
    if (is_dead == 0) {
      position = (Vec3 *)&model->position;
      this->position = position;
      step_2 = 1;
      previous_position.Copy2(position);
      is_threatened = 0;
    }
  }
  return 0;
}

int LittleSister::SetTargetName(char *name) {
  unsigned int length;
  char *copy;
  char *none_copy;

  length = STRLEN(name) & 255;
  if (length > 1) {
    copy = (char *)operator new[](length);
    target_name = copy;
    return STRCPY(copy, name);
  }
  none_copy = (char *)operator new[](6);
  target_name = none_copy;
  return STRCPY(none_copy, "none");
}

int LittleSister_ShowHarvestedSlug(LittleSister *sister) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    AnimationFile animation_file;
    Name *name;
  } together;
  auto &animation_file = together.animation_file;
  auto &name = together.name;
#else
  Name *name;
  AnimationFile animation_file;
#endif
  AnimatedModel *slug_model;
  NameBuffer *copy;
  Name *old_name;
  LittleSister *sister_object;

  if (sister->model_2 == NULL) {
    slug_model = new AnimatedModel(GetApp()->game->engine);
    sister->model_2 = slug_model;
    slug_model->Load("slug_hand_slug.m3d");
    name = NULL;
    animation_file.unknown_0 = "slug_hand_slug.a3d";
    animation_file.unknown_4 = 0;
    copy = ((String *)&name)->TextLength("slug_hand_slug.a3d");
    if (((String *)&name)->Allocate((int)copy) != NULL) {
      name->length = (Buffer *)copy;
      ((String *)&name)->CopyChars("slug_hand_slug.a3d");
    }
    if (animation_file.unknown_4 != 0) {
      operator delete[]((void *)(int)animation_file.unknown_0);
    }
    sister->model_2->AddAnimationName((String *)&name);
    old_name = name;
    FREE(old_name);
    sister->model_2->PlayAnimationSlot(0, 0);
  }
  sister->model_2->PlayAnimationSlot(0, 0);
  sister_object = sister;
  GET_POSITION(sister_object, (Vec3 *)&animation_file);
  sister->previous_position.Copy2((Vec3 *)&animation_file);
  sister->position = (Vec3 *)(int)&sister->previous_position;
  AT(AnimatedModel *, sister->player, 680)->PlayAnimationSlot(52, 0);
  AT(AnimatedModel *, sister->player, 680)->Update(0, 1);
  AT(AnimatedModel *, sister->player, 680)->SetKeyEventValue(0, 0, 0);
  ((Vec3 *)&sister->model->position)->Copy2((Vec3 *)&AT(AnimatedModel *, sister->player, 680)->position);
  sister->model->SetRotation((int)AT(AnimatedModel *, sister->player, 680)->yaw,
                             (int)AT(AnimatedModel *, sister->player, 680)->pitch,
                             (int)AT(AnimatedModel *, sister->player, 680)->roll);
  ((Vec3 *)&sister->model_2->position)->Copy2((Vec3 *)&AT(AnimatedModel *, sister->player, 680)->position);
  sister->model_2->SetRotation((int)AT(AnimatedModel *, sister->player, 680)->yaw,
                               (int)AT(AnimatedModel *, sister->player, 680)->pitch,
                               (int)AT(AnimatedModel *, sister->player, 680)->roll);
  return 0;
}

int AnimatedEntity::StepAlongPath(int unused_distance) {
  Vec3 position;
  Vec3 delta;
  Vec3 new_position;
  Vec3 *position_ptr;
  int zero;
  long long x_squared;
  long long z_squared;
  long long z_low;
  long long x_low;

  if ((unsigned int)list_2.path_length < 1) {
    return 1;
  }
  position_ptr = this->position;
  zero = 0;
  position.x = position_ptr->x;
  position.y = position_ptr->y;
  position.z = position_ptr->z;
  delta.Subtract(list_2.waypoints, &position);
  velocity.Copy2(&delta);
  velocity.y = zero;
  x_squared = ((long long)velocity.x >> 1) * ((long long)velocity.x >> 1);
  x_low = x_squared >> 14;
  z_squared = ((long long)velocity.z >> 1) * ((long long)velocity.z >> 1);
  z_low = z_squared >> 14;
  distance_squared_low = (int)z_low + (int)x_low;
  distance_squared_high = ((int)(x_squared >> 32) >> 14) + ((int)(z_squared >> 32) >> 14) +
                          ((unsigned int)((int)z_low + (int)x_low) < (unsigned int)z_low);
  if (z_low + x_low < (long long)(radius + move_speed)) {
    list_2.RemoveAt(0);
  } else {
    velocity.Normalize();
    velocity.Normalize();
    dodge_direction.Normalize();
    dodge_direction.Normalize();
    delta.Scale(&velocity, move_speed);
    new_position.Add(&delta, this->position);
    this->position->Copy2(&new_position);
  }
  return 0;
}

// Her per-frame update, including the rescue or harvest choice.
int LittleSister::Update(BaseEngine *engine) {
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
  Level *level;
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

  if (is_defeated != 0) {
    if (unknown_2c8 != 0) {
      is_active = 1;
    } else {
      is_active = 0;
    }
  }
  if (is_active_2 == 0) {
    is_active = 0;
  } else {
    UpdateModelVisibility();
    is_active = GetApp()->game->IsEntityInWater(this);
    if (is_defeated != 0) {
      is_active = 1;
    }
    sister_object = this;
    GET_POSITION(sister_object, &old_position);
    if (is_dead != 0 && step_2 == 6 && GetApp()->game->level->state != 2 && GetApp()->game->level->state != 3 &&
        GetApp()->game->level->state != 4) {
      if (Player_IsFacingTarget((PlayerView3 *)player, this) != 0) {
        AT(LittleSister *, player, 1076) = this;
        app = GetApp();
        if (app->game->input->IsKeyDown(KEY_SOFT_RIGHT) != 0) {
          if (player->unknown_234 != NULL) {
            messages = (int)GetApp()->game->dispatcher;
            argument.x = 22;
            argument.y = 0;
            SendEntityEvent(messages, player, player->unknown_234, 0, argument.x, (char *)argument.y);
            player->unknown_234 = NULL;
          }
          GetApp()->game->level->ChangeState(3, 10);
          message_id = 26;
          messages2 = (int)GetApp()->game->dispatcher;
          argument.x = message_id;
          argument.y = 0;
          SendEntityEvent(messages2, this, this, 0, argument.x, (char *)argument.y);
        } else {
          app2 = GetApp();
          if (app2->game->input->IsKeyDown(KEY_SOFT_LEFT) != 0) {
            if (player->unknown_234 != NULL) {
              messages3 = (int)GetApp()->game->dispatcher;
              argument.x = 22;
              argument.y = 0;
              SendEntityEvent(messages3, player, player->unknown_234, 0, argument.x, (char *)argument.y);
              player->unknown_234 = NULL;
            }
            GetApp()->game->level->ChangeState(4, 10);
            messages2 = (int)GetApp()->game->dispatcher;
            message_id = 27;
            argument.x = message_id;
            argument.y = 0;
            SendEntityEvent(messages2, this, this, 0, argument.x, (char *)argument.y);
          } else {
            GetApp()->game->level->hud->is_diary_shown = 0;
            app3 = GetApp();
            screen_height = app3->game->renderer->GetHeight();
            hints = GetApp()->game->level->hints;
            argument.x = 2;
            argument.y = 13;
            argument.z = 0;
            hints->Show((Prop *)"Rescue (Lsk)", 10, (short)(screen_height - 20), argument.x, argument.y, argument.z);
            app4 = GetApp();
            screen_height2 = app4->game->renderer->GetHeight();
            app5 = GetApp();
            screen_width = app5->game->renderer->GetWidth();
            hints2 = GetApp()->game->level->hints;
            argument.x = 2;
            argument.y = 13;
            argument.z = 0;
            hints2->Show((Prop *)"Harvest (Rsk)", (short)(screen_width - 100), (short)(screen_height2 - 19), argument.x,
                         argument.y, argument.z);
            sound_id = 1;
            level = GetApp()->game->level;
            level->ChangeState(sound_id, 10);
            goto carry_on;
          }
        }
      } else {
        if (GetApp()->game->level->state == 1) {
          level = GetApp()->game->level;
          sound_id = 35;
          level->ChangeState(sound_id, 10);
        }
        goto carry_on;
      }
    } else {
    carry_on:;
      if (player != NULL) {
        GET_POSITION(player, &player_position);
        sister_object2 = this;
        GET_POSITION(sister_object2, &argument);
        offset.Subtract(&player_position, &argument);
        if (AbsInt(offset.y) >= 0x1e0000) {
          distance_squared = 0x40000000;
        } else {
          offset.x >>= 16;
          offset.y >>= 16;
          offset.z >>= 16;
          distance_squared = offset.z * offset.z + (offset.y * offset.y + offset.x * offset.x);
        }
        player_distance_squared = distance_squared;
      }
      if (step_2 != 6) {
        ApplyMovement();
      }
      if (is_defeated == 0 || unknown_2c8 != 0) {
        if (big_daddy != NULL) {
          is_threatened = big_daddy->is_provoked;
        } else if (target_name != NULL) {
          big_daddy = (BigDaddy *)GetApp()->game->FindEntityByName(target_name);
        }
        if (unknown_290 != 1) {
          model->Update(0, 1);
        }
        state_machine->Update(engine);
      }
      cooldown = *(unsigned short *)&gather_cooldown - 1;
      gather_cooldown = cooldown;
      if ((short)cooldown < 0) {
        gather_cooldown = 0;
      }
      sister_object3 = this;
      GET_POSITION(sister_object3, &offset);
      if (1 == old_position.Equals(&offset)) {
        is_moving = 0;
      } else if (step_2 != 6) {
        ((Steinman *)this)->SetPreviousPosition(&old_position);
        is_moving = 1;
        if (*(unsigned int *)&(*(Sectors *)&GetApp()->game->list_3).count > sector_index) {
          sector = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index];
          sector->sector->OpenDoorsFor(this);
        }
      }
      animation = (Enemy *)model->GetAnimationSlot();
      if ((int)animation == 12) {
        speed = 0x20000;
        move_speed = speed;
      } else if ((int)animation != 14) {
        move_speed = 0;
      } else {
        speed = 0x10000;
        move_speed = speed;
      }
      model_3->Update(0, 1);
      sister_object4 = this;
      sister_object4->UpdateFloorHeight();
    }
  }
  return 0;
}

int LittleSister_UpdateCutscene(LittleSister *sister) {
  char name[100];
  AnimatedModel *model;
  SplicerBox2 *splicer_box;
  Model *cutscene;
  Enemy *animation;
  int repeat;

  if (*(unsigned char *)&sister->unknown_234 != 3) {
    if (*(unsigned char *)&sister->unknown_234 == 4) {
      model = sister->model;
      animation = (Enemy *)2;
      repeat = 0;
      model->PlayAnimationSlot((int)animation, repeat);
    } else if (*(unsigned char *)&sister->unknown_234 == 5) {
      model = sister->model;
      animation = (Enemy *)17;
      repeat = 1;
      model->PlayAnimationSlot((int)animation, repeat);
    }
  } else if (sister->unknown_290 - 65280 == 255) {
    sister->model->PlayAnimationSlot(0, 0);
    splicer_box = (SplicerBox2 *)GetApp()->game->FindEntityByName("box_LittleSister_Cutscene_5");
    if (splicer_box != NULL) {
      splicer_box->unknown_74 = 0;
    }
    SPRINTF(name, "%c", GetApp()->game->level->loader->GetSceneFileName(5));
    STRCPY(name, GetApp()->game->level->loader->GetSceneFileName(5));
    cutscene = (Model *)GetApp()->game->FindEntityByName(name);
    if (cutscene != NULL) {
      cutscene->children.count = 0;
    }
  } else {
    if (sister->unknown_290 != 1) {
      return 0;
    }
    *(short *)&sister->unknown_290 = 2;
    model = sister->model;
    animation = (Enemy *)1;
    repeat = 0;
    model->PlayAnimationSlot((int)animation, repeat);
  }
  return 0;
}

// Runs her to a vent, climbs in, and brings her back out.
int LittleSister_UpdateFleeToVent(LittleSister *sister) {
  int is_threatened;
  unsigned char step;
  Vec3 *own_position;
  AnimatedModel *model;
  Enemy *animation;
  AnimatedModel *model2;

  if (sister->big_daddy != NULL) {
    is_threatened = sister->is_threatened;
    if (is_threatened != 0 && sister->model->GetAnimationSlot() != 19 && sister->model->GetAnimationSlot() != 18) {
      sister->state_machine->ChangeState(6);
    }
  }
  if (sister->vent == NULL) {
  return_to_idle:;
    sister->state_machine->ChangeState(1);
  } else {
    step = *(signed char *)&sister->step_2;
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
        own_position = &sister->previous_position;
        if (step == 5) {
          sister->position = (Vec3 *)(int)own_position;
        }
        sister->model->ResumeAnimation(1, 0);
        sister->work_time = 0;
        sister->model->SetRotation(0, 0, 0);
        if (sister->model->GetAnimationSlot() == 19 || sister->model->GetAnimationSlot() == 18) {
          ((Vec3 *)&sister->model->position)->Copy2((Vec3 *)((int)sister + 688));
          sister->model->SetRotation(sister->unknown_2bc.x, sister->unknown_2bc.y, sister->unknown_2bc.z);
          if (sister->model->IsAnimationFinished(1, 0) != 0) {
            if (sister->model->GetAnimationSlot() != 19) {
              model2 = sister->model;
              sister->position = (Vec3 *)(int)&model2->position;
              goto return_to_idle;
            }
            if (sister->big_daddy == NULL) {
              sister->step_2 = 11;
              sister->is_solid = 0;
            } else {
              sister->work_time = 3;
              sister->model->PlayAnimationSlot(18, 0);
              sister->model->PauseAnimation(1, 0);
              sister->step_2 = 5;
              sister->position = (Vec3 *)(int)&sister->model->position;
            }
          }
        } else {
          if (sister->big_daddy != NULL) {
            sister->UpdateWaitForPlayer();
          }
          sister->model->FaceDirection(&sister->velocity);
          sister->step_2 = 4;
          if (sister->big_daddy != NULL) {
            if (sister->model->GetAnimationSlot() != 14) {
              model = sister->model;
              animation = (Enemy *)14;
              model->PlayAnimationSlot((int)animation, 1);
            }
          } else if (sister->model->GetAnimationSlot() != 12) {
            model = sister->model;
            animation = (Enemy *)12;
            model->PlayAnimationSlot((int)animation, 1);
          }
          if (sister->StepAlongPath(0xd0000) != 0 && sister->model->GetAnimationSlot() != 19) {
            sister->model->SetRotation(sister->vent->unknown_270->unknown_ac, sister->vent->unknown_270->unknown_b0,
                                       sister->vent->unknown_270->unknown_b4);
            sister->model->PlayAnimationSlot(19, 0);
            sister->position = (Vec3 *)(int)own_position;
          }
        }
      }
    }
  }
  return 0;
}

int LittleSister::UpdateFloorHeight() { floor_height = position->y - ((model->up.y >> 6) * 1024 >> 10) * 64; }

// Her everyday behaviour: keep up with the Big Daddy, look for bodies, take fright.
int LittleSister_UpdateFollowBigDaddy(LittleSister *sister) {
  PlayerStateMachine *machine;
  int is_dead;
  unsigned char variant;
  unsigned char step;
  int state_id;
  int distance;

  if (sister->step_2 == 6) {
    machine = sister->state_machine;
    state_id = 8;
    machine->ChangeState(state_id);
  } else {
    sister->UpdateWaitForPlayer();
    if (sister->is_threatened != 0) {
      sister->state_machine->ChangeState(6);
    choose_action:;
      step = *(signed char *)&sister->step_2;
      if (step == 3) {
        machine = sister->state_machine;
        state_id = 6;
        machine->ChangeState(state_id);
      } else if (sister->big_daddy != NULL) {
        distance = sister->big_daddy->distance_to_sister;
        if (distance > 4000) {
          if (sister->model->GetAnimationSlot() != 3) {
            sister->model->PlayAnimationSlot(3, 1);
          }
        } else {
          goto follow_path;
        }
      } else {
      follow_path:;
        if (step == 1) {
          if (sister->Patrol(0) != 0) {
            if (sister->gather_cooldown <= 0 && GetApp()->game->level_number != 4) {
              if (GetApp()->game->level_number != 5) {
                sister->state_machine->ChangeState(4);
              }
              sister->gather_cooldown = 1000;
            } else {
              if (sister->CheckScriptedVent() != 0) {
                return 0;
              }
            turn_and_look:;
              sister->model->FaceDirection(&sister->velocity);
              sister->LookForThreats();
            }
          } else {
            if (sister->model->GetAnimationSlot() != 14) {
              sister->model->PlayAnimationSlot(14, 1);
            }
            goto turn_and_look;
          }
        } else {
          if (sister->model->GetAnimationSlot() != 3) {
            sister->model->PlayAnimationSlot(3, 1);
          }
          sister->LookForThreats();
        }
      }
    } else {
      if (sister->big_daddy != NULL) {
        is_dead = sister->big_daddy->is_dead;
        if (is_dead != 0) {
          sister->state_machine->SetState(8, 1);
          goto choose_action;
        }
      }
      if (GetApp()->game->level_number == 3) {
        variant = *(signed char *)&sister->unknown_234;
        if (variant == 4) {
          sister->state_machine->SetState(8, 1);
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

int LittleSister_UpdateFollowProtector(LittleSister *little_sister) {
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
  AnimatedEntity *watched;
  BrewHelpers *helpers2;
  int later_dispatcher;
  LittleSister *object;
  LittleSister *second_object;
  LittleSister *third_object;

  little_sister->radius = 0x140000;
  if (little_sister->player_distance_squared < 3000) {
    app = GetApp();
    app->game->sound->Play(57);
  }
  direction = &little_sister->velocity;
  zero = 0;
  if (little_sister->big_daddy != NULL) {
    GET_POSITION(little_sister->big_daddy, &target_position);
    object = little_sister;
    GET_POSITION(object, &position);
    ((Vec3 *)&difference)->Subtract(&target_position, &position);
    direction->Copy2((Vec3 *)&difference);
    little_sister->model->FaceDirection(direction);
    if ((unsigned int)little_sister->list_2.path_length > 1) {
      if (little_sister->model->GetAnimationSlot() != 12) {
        little_sister->model->PlayAnimationSlot(12, 1);
      }
      little_sister->FollowPath();
    } else if (little_sister->big_daddy->distance_to_sister < 500) {
      if (little_sister->big_daddy->distance_to_sister < 400) {
        little_sister->model->MoveBackward(0x10000);
      }
      if (little_sister->model->GetAnimationSlot() != 15) {
        model = little_sister->model;
        animation = (Enemy *)15;
        model->PlayAnimationSlot((int)animation, 1);
      }
    } else {
      little_sister->model->MoveForward(little_sister->move_speed);
      if (little_sister->model->GetAnimationSlot() != 12) {
        model = little_sister->model;
        animation = (Enemy *)12;
        model->PlayAnimationSlot((int)animation, 1);
      }
    }
  } else if (little_sister->player != NULL) {
    GET_POSITION(little_sister->player, &target_position);
    second_object = little_sister;
    GET_POSITION(second_object, &position);
    ((Vec3 *)&difference)->Subtract(&target_position, &position);
    direction->Copy2((Vec3 *)&difference);
    little_sister->model->FaceDirection(direction);
  }
  if (GetApp()->game->level->state == 1) {
    GetApp();
    if (GetApp()->game->level_number == 3 && GetApp()->game->level->is_choice_tip_shown == 0) {
      first_counter = *(signed char *)&GetApp()->game->level->total_harvested;
      if (first_counter + *(unsigned char *)&GetApp()->game->level->total_rescued == 0) {
        helpers = (BrewHelpers *)GetApp()->game->level->player;
        dispatcher = (int)GetApp()->game->dispatcher;
        difference.unknown_0 = NULL;
        SendEntityEvent(dispatcher, NULL, (Entity *)helpers, 0, 34, difference.unknown_0);
      }
    }
  }
  if (little_sister->is_defeated != 0) {
    watched = little_sister->player;
    if (watched != NULL) {
      GET_POSITION(little_sister->player, &target_position);
      third_object = little_sister;
      GET_POSITION(third_object, &position);
      ((Vec3 *)&difference)->Subtract(&target_position, &position);
      direction->Copy2((Vec3 *)&difference);
      little_sister->model->FaceDirection(direction);
      if (GetApp()->game->level->state == 1) {
        helpers2 = (BrewHelpers *)GetApp()->game->level->player;
        later_dispatcher = (int)GetApp()->game->dispatcher;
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
int LittleSister_UpdateGatherAdam(LittleSister *sister) {
  int is_threatened;
  PlayerStateMachine *machine;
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
      machine->ChangeState(state_id);
    } else {
      goto keep_walking;
    }
  } else {
  keep_walking:;
    sister->step_2 = 7;
    sister->look_delay = 1000;
    sister->UpdateWaitForPlayer();
    if (sister->step_2 == 1) {
      sister->step_2 = 7;
    work_on_body:;
      is_silent = sister->is_active >= 0;
      if (sister->is_active != 0) {
        distance_squared = sister->player_distance_squared;
        is_silent = distance_squared >= 3000;
      }
      if (!is_silent && sister->model->GetAnimationSlot() == 10) {
        switch (sister->model->GetCurrentFrame(1, 0)) {
        case 20:
          app = GetApp();
          app->game->sound->Play(69);
          break;
        case 10:
          app2 = GetApp();
          app2->game->sound->Play(68);
          break;
        }
      }
      if (sister->model->GetAnimationSlot() == 10) {
        if (sister->work_time > 0) {
          time_left = sister->work_time - 1;
          sister->work_time = time_left;
        } else {
          sister->look_delay = 50;
          sister->state_machine->ChangeState(1);
          sister->work_time = 0;
        }
      } else {
        sister->model->FaceDirection(&sister->velocity);
        if (sister->StepAlongPath(0x60000) == 0 || sister->model->GetAnimationSlot() == 10) {
          return 0;
        }
        sister->model->PlayAnimationSlot(10, 1);
        sister->work_time = 200;
      }
    } else if (sister->step_2 != 7) {
      machine = sister->state_machine;
      state_id = 1;
      machine->ChangeState(state_id);
    } else {
      goto work_on_body;
    }
  }
  return 0;
}

int LittleSister_UpdateHarvest(LittleSister *sister) {
  Color color;
  App *app;

  AT(AnimatedModel *, sister->player, 680)->SetCurrentFrame(0);
  AT(AnimatedModel *, sister->player, 680)->Update(0, 1);
  if (sister->model->IsAnimationFinished(1, 0) != 0) {
    app = GetApp();
    app->game->sound->Play(58);
    color.red = 94;
    color.green = 123;
    color.blue = 16;
    color.alpha = 225;
    GetApp()->game->level->StartScreenFlash(&color, 25);
    GetApp()->game->level->fade_alpha = 50;
    sister->state_machine->ChangeState(12);
  }
  return 0;
}

int LittleSister_UpdateIdleState(LittleSister *sister) {
  if (sister->model->IsAnimationFinished(1, 0) != 0) {
    sister->state_machine->ChangeState(1);
  }
  sister->state_machine->ChangeState(1);
  return 0;
}

// Places her by the vent's mouth while she climbs in or out.
int LittleSister_UpdateInVent(LittleSister *sister) {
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
      sister->state_machine->ChangeState(6);
    }
  }
  if (sister->model->GetAnimationSlot() == 19 || sister->model->GetAnimationSlot() == 18) {
    if (AbsInt(sister->vent->unknown_270->unknown_ac) <= 0xa0000) {
      offset.z = 0x10000;
      offset.x = 0;
      offset.y = 0;
      direction.Copy2(&offset);
      offset.Scale(&direction, 0xa0000);
      spot.Add((Vec3 *)AT(int, sister->vent, 104), &offset);
      ((Vec3 *)&sister->model->position)->Copy2(&spot);
      height = (int *)&sister->model->position_y;
      *height -= 0xe0000;
      sister->model->SetRotation(0x5a0000, 0, 0);
    } else {
      vent_angle = sister->vent->unknown_270->unknown_ac;
      if (vent_angle >= 0x500000 && vent_angle <= 0x640000) {
        offset.x = 0x10000;
        offset.y = 0;
        offset.z = 0;
        direction.Copy2(&offset);
        offset.Scale(&direction, 0xa0000);
        spot.Add((Vec3 *)AT(int, sister->vent, 104), &offset);
        ((Vec3 *)&sister->model->position)->Copy2(&spot);
        height2 = (int *)&sister->model->position_y;
        *height2 -= 0xe0000;
        sister->model->SetRotation(0xb40000, 0, 0);
      } else if (vent_angle <= -5242880 && vent_angle >= -6553600) {
        offset.x = 0x10000;
        offset.y = 0;
        offset.z = 0;
        direction.Copy2(&offset);
        offset.Scale(&direction, 0xa0000);
        spot.Add((Vec3 *)AT(int, sister->vent, 104), &offset);
        ((Vec3 *)&sister->model->position)->Copy2(&spot);
        height3 = (int *)&sister->model->position_y;
        *height3 -= 0xe0000;
        sister->model->SetRotation(0xb40000, 0, 0);
      }
    }
    if (sister->model->IsAnimationFinished(1, 0) != 0 && sister->model->GetAnimationSlot() == 19 &&
        sister->big_daddy != NULL) {
      sister->step_2 = 5;
      model = sister->model;
      sister->position = (Vec3 *)(int)&model->position;
    }
  }
  return 0;
}

int LittleSister_UpdateRescue(LittleSister *sister) {
  Color color;
  App *app;
  App *app2;

  if (sister->model->GetCurrentFrame(1, 0) >= 2 && sister->model->GetCurrentFrame(1, 0) < 30) {
    app = GetApp();
    app->game->sound->Play(3);
  }
  if (sister->model->GetCurrentFrame(1, 0) >= 30) {
    app2 = GetApp();
    app2->game->sound->Play(60);
  }
  AT(AnimatedModel *, sister->player, 680)->SetCurrentFrame(0);
  AT(AnimatedModel *, sister->player, 680)->Update(0, 1);
  if (sister->model->IsAnimationFinished(1, 0) != 0) {
    color.red = 255;
    color.green = 255;
    color.blue = 255;
    color.alpha = 255;
    GetApp()->game->level->StartScreenFlash(&color, 25);
    GetApp()->game->level->fade_alpha = 50;
    sister->state_machine->ChangeState(11);
    sister->big_daddy = NULL;
    if (sister->target_name != NULL) {
      operator delete[](sister->target_name);
      sister->target_name = NULL;
    }
    sister->work_time = 0;
  }
  return 0;
}

int LittleSister_UpdateScriptedAction(LittleSister *little_sister) {
  if (little_sister->model->IsAnimationFinished(1, 0) != 0) {
    switch (*(unsigned char *)&little_sister->unknown_234) {
    case 5:
      little_sister->model->PlayAnimationSlot(17, 1);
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
      little_sister->position->x = little_sister->model->GetBone(0)->world_x;
      little_sister->position->y = little_sister->model->GetBone(0)->world_y;
      little_sister->position->z = little_sister->model->GetBone(0)->world_z;
      little_sister->SetPreviousPosition(little_sister->position);
      little_sister->step_2 = 6;
      little_sister->state_machine->ChangeState(8);
      little_sister->is_defeated = 0;
      break;
    }
  }
  return 1;
}

int LittleSister_UpdateThankYou(LittleSister *sister) {
  App *app;
  int frame;

  if (sister->model->GetCurrentFrame(1, 0) >= 20 && sister->model->GetCurrentFrame(1, 0) <= 40) {
    app = GetApp();
    app->game->sound->Play(59);
  }
  frame = sister->model->GetCurrentFrame(1, 0);
  if (frame >= sister->model->GetFrameCount(1, 0) - 20) {
    sister->state_machine->ChangeState(4);
    GetApp()->game->level->ChangeState(35, 10);
    SendEntityEvent((int)GetApp()->game->dispatcher, sister, sister->player, 0, 44, NULL);
    sister->step_2 = 4;
  }
  return 0;
}

int LittleSister::UpdateWaitForPlayer() {
  int range;
  Vec3 own_position;
  Vec3 waypoint_position;
  BrewHelpers *helpers;
  Vec3 *waypoint;
  int waypoint_y;
  RayHit *hit;
  Entity *hit_entity;
  int is_visible;
  LittleSister *sister_object;

  helpers = (BrewHelpers *)target;
  if (helpers != NULL) {
    range = 0x1e0000;
    if (step_2 == 3) {
      range = 0x320000;
    }
    if (CanNotice((Target7 *)helpers, &range, 0x870000, 0xd70000, 0) != 0) {
      sister_object = this;
      GET_POSITION(sister_object, &own_position);
      own_position.y += 0x60000;
      waypoint = &list.waypoints[current_waypoint];
      waypoint_position.x = waypoint->x;
      waypoint_y = waypoint->y;
      waypoint_position.y = waypoint_y;
      waypoint_position.z = waypoint->z;
      waypoint_position.y = waypoint_y + 0x60000;
      hit = GetApp()->game->level->collision->tree->TraceMovement(&own_position, &waypoint_position, this, 5);
      switch ((unsigned int)hit->kind) {
      case 2:
        hit_entity = hit->entity;
        is_visible = 0;
        if ((int)hit_entity != (int)this) {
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
        step_2 = 3;
      } else {
        step_2 = 1;
      }
    } else {
      if (step_2 == 1) {
        return 0;
      }
      step_2 = 1;
    }
  } else {
    target = GetApp()->game->level->player;
  }
  return 0;
}

int LittleSister_UpdateWalk(LittleSister *little_sister) {
  Vec3 point;
  Vec3 position;
  int difference[3];
  unsigned char mode;
  Vec3 *direction;
  LittleSister *object;

  if (little_sister->big_daddy->is_dead != 0) {
    little_sister->state_machine->ChangeState(8);
  }
  if (little_sister->is_threatened == 0) {
    mode = *(signed char *)&little_sister->step_2;
    if (mode == 1) {
      little_sister->state_machine->ChangeState(1);
    }
  }
  direction = &little_sister->velocity;
  if (little_sister->list_2.path_length == 1) {
    if ((int)GetApp()->game->level->collision->tree->GetDistance(little_sister->position, &little_sister->unknown_2b0) >
        0x140000) {
      if (little_sister->model->GetAnimationSlot() != 12) {
        little_sister->PlayAnimation(12, 0);
      }
      little_sister->StepAlongPath(0xa0000);
    } else {
      if (little_sister->model->GetAnimationSlot() != 5) {
        little_sister->PlayAnimation(5, 0);
      }
      GET_POSITION(little_sister->target, &point);
      object = little_sister;
      GET_POSITION(object, &position);
      ((Vec3 *)difference)->Subtract(&point, &position);
      direction->Copy2((Vec3 *)difference);
    }
    little_sister->model->FaceDirection(direction);
  } else if (little_sister->list_2.path_length == 0) {
    if (little_sister->is_threatened != 0) {
      little_sister->FindVent();
      point.x = little_sister->unknown_2b0.x;
      point.y = little_sister->unknown_2b0.y;
      point.z = little_sister->unknown_2b0.z;
      point.y += 0xa0000;
      little_sister->BuildPathTo(&point);
    }
    if (little_sister->model->GetAnimationSlot() != 3) {
      little_sister->model->PlayAnimationSlot(3, 1);
    }
  } else {
    if (little_sister->model->GetAnimationSlot() != 12) {
      little_sister->PlayAnimation(12, 0);
    }
    little_sister->model->FaceDirection(direction);
    little_sister->StepAlongPath(0xa0000);
  }
  return 0;
}

int LittleSister::WalkToEntity(Entity *target) {
  Vec3 target_position;
  int has_arrived;
  Entity *target_object;

  target_object = target;
  GET_POSITION(target_object, &target_position);
  if (((AnimatedEntity *)(int *)this)->CanSeePoint(&target_position) != 0) {
    list_2.path_length = 0;
    list_2.Append(target->position);
    path_index = 0;
  }
  has_arrived = StepAlongPath(0xa0000);
  if (has_arrived != 0) {
    return 1;
  }
  return has_arrived;
}

LittleSister::~LittleSister() {
  unsigned int index;
  Slot19 *slot;
  StateObject *state;
  StateObject *state_object;

  if (state_machine != NULL) {
    VCALL(state_machine, OBJECT_DESTROY)(state_machine, 1);
    state_machine = NULL;
  }
  index = 0;
  do {
    slot = (Slot19 *)((int)this + index * 4);
    state = slot->state_object;
    if (state != NULL) {
      state_object = state;
      VCALL(state_object, OBJECT_DESTROY)(state_object, 1);
      slot->state_object = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 15);
  if (target_name != NULL) {
    operator delete[]((void *)(int)target_name);
    target_name = NULL;
  }
  if (model_2 != NULL) {
    delete model_2;
    model_2 = NULL;
  }
  *(int *)&vec3_list = (int)Vec3List_methods;
  if (vec3_list.waypoints != NULL) {
    FREE(vec3_list.waypoints);
    vec3_list.waypoints = NULL;
  }
  unknown_2d4 = (int)List4_methods;
  if (threat != 0) {
    FREE(threat);
    threat = 0;
  }
  unknown_298 = (int)VentList_methods;
  if (unknown_29c != 0) {
    FREE(unknown_29c);
    unknown_29c = 0;
  }
}
