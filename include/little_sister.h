#ifndef LITTLE_SISTER_H
#define LITTLE_SISTER_H

#include "common.h"
#include "lists.h"

struct LittleSister {
  int methods;
  int reserved_4;
  Function name;
  Function update;
  int exit;
  int reserved_14[10];
  int is_active;
  int reserved_40[2];
  S4942 *position_ptr;
  int unknown_4c;
  S4943 *unknown_50;
  int is_moving;
  int reserved_58[4];
  Position5 *position;
  int right;
  int facing;
  int is_solid;
  int is_dead;
  int is_active_2;
  int is_defeated;
  int reserved_84[3];
  char *height;
  int reserved_94;
  unsigned char sector_index;
  char reserved_99[3];
  int floor_height;
  int radius;
  int reserved_a4[4];
  int transition_count;
  unsigned char state_id;
  char reserved_b9[255];
  short current_waypoint;
  short waypoint_count;
  int reserved_1bc;
  Vec3 *waypoints;
  int reserved_1c4[9];
  int speed;
  Vec3 facing_2;
  Vec3 offset;
  int reserved_204[5];
  short unknown_218;
  char reserved_21a[14];
  AnimatedModel *model;
  int reserved_22c[3];
  PlayerView23 *player;
  int reserved_23c;
  int *model_2;
  Model *model_3;
  char *target_name;
  BigDaddy10 *big_daddy;
  StateMachine *state_machine;
  AlertState *alert_state;
  FollowState *follow_state;
  IdleState *idle_state;
  GatherState *gather_state;
  FleeState *flee_state;
  int reserved_268;
  ScaredState *scared_state;
  int reserved_270;
  SixthState *sixth_state;
  RescueState *rescue_state;
  HarvestState *harvest_state;
  ThankYouState *thank_you_state;
  SlugState *slug_state;
  CutsceneState *cutscene_state;
  VentState *vent_state;
  unsigned short unknown_290;
  char reserved_292[2];
  int is_threatened;
  int unknown_298;
  int unknown_29c;
  int unknown_2a0;
  int unknown_2a4;
  int unknown_2a8;
  int reserved_2ac[7];
  int unknown_2c8;
  unsigned char state;
  char reserved_2cd[3];
  short gather_cooldown;
  char reserved_2d2[2];
  int unknown_2d4;
  int unknown_2d8;
  int unknown_2dc;
  int unknown_2e0;
  int unknown_2e4;
  Vec3List vec3_list;
  int player_distance_squared;
};

struct BigDaddy10 {
  int reserved_0[203];
  int unknown_32c;
};

struct Position5 {
  int reserved_0;
  int new_y;
};

struct SplicerBox2 {
  int reserved_0[29];
  int unknown_74;
};

struct Sister2 {
  int reserved_0[146];
  char *unknown_248;
  Entity *unknown_24c;
};

struct Difference3 {
  char *unknown_0;
  char pad_4[8];
};

struct Sister {
  int reserved_0[15];
  int unknown_3c;
  int reserved_40[2];
  Vec3 saved_position;
  int reserved_54[5];
  int position;
  int reserved_6c[2];
  int unknown_74;
  int reserved_78;
  int unknown_7c;
  int unknown_80;
  int reserved_84[7];
  int unknown_a0;
  int reserved_a4[69];
  short waypoint_index;
  char reserved_1ba[6];
  Vec3 *waypoints;
  int reserved_1c4[3];
  int path_step;
  Vec3List path;
  int speed;
  Vec3 move_direction;
  Vec3 facing;
  int unknown_204;
  int unknown_208;
  int reserved_20c[4];
  BrewHelpers *player;
  int reserved_220[2];
  AnimatedModel *model;
  int reserved_22c[2];
  unsigned char unknown_234;
  char reserved_235[3];
  Block135 *unknown_238;
  int work_time;
  AnimatedModel *animated_model;
  int reserved_244;
  int unknown_248;
  BigDaddy *big_daddy;
  StateMachine *state_machine;
  int reserved_254[15];
  unsigned short unknown_290;
  char reserved_292[2];
  int is_threatened;
  int reserved_298[5];
  Vent3 *vent;
  int reserved_2b0[3];
  int unknown_2bc;
  int unknown_2c0;
  int unknown_2c4;
  int reserved_2c8;
  unsigned char step;
  char reserved_2cd[1];
  short look_delay;
  short gather_cooldown;
  char reserved_2d2[6];
  Threat **threat;
  int slot;
  int new_capacity;
  int unknown_2e4;
  int reserved_2e8[5];
  int distance_squared;
};

struct AnimationFile {
  char *unknown_0;
  int unknown_4;
};

struct Sister3 {
  int reserved_0[31];
  int unknown_7c;
  int reserved_80[78];
  short unknown_1b8;
  char reserved_1ba[150];
  StateMachine *state_machine;
};

struct Direction2 {
  char *unknown_0;
  char pad_4[8];
};

struct StateObject {
  int unknown_0;
  LittleSister *little_sister;
  int reserved_8[43];
  int unknown_b4;
  unsigned char index;
  char reserved_b9[3];
};

struct FollowState {
  int reserved_0[2];
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

struct AlertState {
  int reserved_0[2];
  int unknown_8;
};

struct AlertStateExits {
  int unknown_0;
  int unknown_4;
};

struct IdleState {
  int reserved_0[2];
  int unknown_8;
};

struct IdleStateExits {
  int unknown_0;
  int unknown_4;
};

struct GatherState {
  int reserved_0[2];
  int unknown_8;
};

struct GatherStateExits {
  int unknown_0;
  int unknown_4;
};

struct FleeState {
  int reserved_0[2];
  int unknown_8;
};

struct FleeStateExits {
  int unknown_0;
  int unknown_4;
};

struct ScaredState {
  int reserved_0[2];
  int unknown_8;
};

struct ScaredStateExits {
  int unknown_0;
  int unknown_4;
};

struct SixthState {
  int reserved_0[2];
  int unknown_8;
};

struct SixthStateExits {
  int unknown_0;
  int unknown_4;
};

struct HarvestState {
  int reserved_0[2];
  int unknown_8;
};

struct HarvestStateExits {
  int unknown_0;
  int unknown_4;
};

struct RescueState {
  int reserved_0[2];
  int unknown_8;
};

struct RescueStateExits {
  int unknown_0;
  int unknown_4;
};

struct CutsceneState {
  int reserved_0[2];
  int unknown_8;
};

struct CutsceneStateExits {
  int unknown_0;
  int unknown_4;
};

struct ThankYouState {
  int reserved_0[2];
  int unknown_8;
};

struct ThankYouStateExits {
  int unknown_0;
  int unknown_4;
};

struct SlugState {
  int reserved_0[2];
  int unknown_8;
};

struct SlugStateExits {
  int unknown_0;
  int unknown_4;
};

struct VentState {
  int reserved_0[2];
  int unknown_8;
};

struct VentStateExits {
  int unknown_0;
  int unknown_4;
};

struct Slot19 {
  int reserved_0[149];
  StateObject *state_object;
};

struct PlayerView23 {
  int reserved_0[141];
  Entity *unknown_234;
  int reserved_238[28];
  Block173 *unknown_2a8;
  int reserved_2ac[98];
  LittleSister *little_sister;
};

struct Protector {
  int reserved_0[30];
  int is_dead;
  int reserved_7c[176];
  int distance_to_sister;
};

struct Vent3 {
  int reserved_0[156];
  Block175 *unknown_270;
};

struct Block60 {
  int reserved_0[2];
  Block179 *unknown_8;
};

struct Sister4 {
  int reserved_0[112];
  Block60 *unknown_1c0;
  int reserved_1c4[57];
  AnimatedModel *animated_model;
  int reserved_2ac[96];
  int unknown_42c;
};

struct Block135 {
  int reserved_0[170];
  AnimatedModel *animated_model;
};

struct Block173 {
  int reserved_0[43];
  int unknown_ac;
  int unknown_b0;
  int unknown_b4;
};

struct Block175 {
  int reserved_0[43];
  int unknown_ac;
  int unknown_b0;
  int unknown_b4;
};

struct Block179 {
  int reserved_0[46];
  unsigned char unknown_b8;
};

struct Delta2 {
  int dx;
  char pad_4[4];
  int unknown_8;
};

struct Scratch9 {
  char *unknown_0;
  int unknown_4;
  int unknown_8;
};

struct PositionPtr {
  char *unknown_0;
};

extern const char LittleSister_methods[];
extern const char table_8[];
extern const char table_15[];
extern const char VentList_methods[];
extern const char text_sk_m3d[];

LittleSister *LittleSister_Create(LittleSister *, char *, int);
int LittleSister_Activate(Sister *);
LittleSister *LittleSister_ChangeState(LittleSister *, int);
int LittleSister_CheckScriptedVent(Sister *);
int LittleSister_EnterAlertState(Sister3 *);
int LittleSister_EnterCutsceneState(Sister *);
int LittleSister_EnterHarvest(Sister *);
int LittleSister_EnterIdleState(Sister2 *);
int LittleSister_EnterRescue(Sister *);
int LittleSister_EnterWalkState(Sister *);
int LittleSister_HandleMessage(LittleSister *, EntityMessage *);
int LittleSister_Harvest(LittleSister *);
RenderContext *LittleSister_HoldInPlayerHands(LittleSister *);
int LittleSister_IsActionFinished(Sister4 *);
void LittleSister_LoadAnimations(LittleSister *, int);
void LittleSister_LoadModel(LittleSister *, int);
int LittleSister_LookForThreats(Sister *);
int LittleSister_Render(LittleSister *);
int LittleSister_Rescue(LittleSister *);
int LittleSister_Reset(LittleSister *);
int LittleSister_SetTargetName(LittleSister *, char *);
int LittleSister_ShowHarvestedSlug(Sister *);
int LittleSister_StepAlongPath(Sister *, int);
int LittleSister_Update(LittleSister *, Engine *);
int LittleSister_UpdateCutscene(Sister *);
int LittleSister_UpdateFleeToVent(Sister *);
void LittleSister_UpdateFloorHeight(LittleSister *);
int LittleSister_UpdateFollowBigDaddy(Sister *);
int LittleSister_UpdateFollowProtector(Enemy *);
int LittleSister_UpdateGatherAdam(Sister *);
int LittleSister_UpdateHarvest(Sister *);
int LittleSister_UpdateIdleState(Sister *);
int LittleSister_UpdateInVent(Sister *);
int LittleSister_UpdateRescue(Sister *);
int LittleSister_UpdateScriptedAction(Steinman *);
int LittleSister_UpdateThankYou(Sister *);
int LittleSister_UpdateWaitForPlayer(Sister *);
int LittleSister_UpdateWalk(Enemy *);
int LittleSister_WalkToEntity(Sister *, Entity *);
Quad *LittleSister_Destroy(LittleSister *, int);

#endif
