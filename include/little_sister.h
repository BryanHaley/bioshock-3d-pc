#ifndef LITTLE_SISTER_H
#define LITTLE_SISTER_H

#include "common.h"
#include "entity.h"
#include "lists.h"

class LittleSister : public AnimatedEntity {
public:
  LittleSister(char *name, int cutscene);
  virtual ~LittleSister();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  void FindVent();
  void SetVentApproach();
  int IsWithinRange(Threat *other, int range_squared);
  LittleSister *ChangeState(int state_id);
  int CheckScriptedVent();
  RenderState *HoldInPlayerHands();
  void LoadAnimations(int cutscene);
  void LoadModel(int cutscene);
  int LookForThreats();
  int SetTargetName(char *name);
  int UpdateWaitForPlayer();
  int WalkToEntity(Entity *target);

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
  AnimatedModel *animated_model;
  Vent3 *vent;
  Vec3 unknown_2b0;
  Vec3 unknown_2bc;
  int unknown_2c8;
  unsigned char step_2;
  char reserved_2cd[1];
  short look_delay;
  short gather_cooldown;
  char reserved_2d2[2];
  int unknown_2d4;
  int threat;
  int slot;
  int new_capacity;
  int unknown_2e4;
  PointList vec3_list;
  int player_distance_squared;
};

struct BigDaddy10 {
  int reserved_0[203];
  int unknown_32c;
};

struct SplicerBox2 {
  int reserved_0[29];
  int unknown_74;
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
  PointList path;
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
  PlayerStateMachine *state_machine;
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

#ifndef PC
extern const char LittleSister_methods[];
extern const char table_8[];
extern const char table_15[];
extern const char VentList_methods[];
extern const char text_sk_m3d[];
#endif

int LittleSister_Activate(LittleSister *);
int LittleSister_EnterAlertState(LittleSister *);
int LittleSister_EnterCutsceneState(ThuggishSplicer *);
int LittleSister_EnterHarvest(LittleSister *);
int LittleSister_EnterIdleState(LittleSister *);
int LittleSister_EnterRescue(LittleSister *);
int LittleSister_EnterWalkState(LittleSister *);
int LittleSister_Harvest(LittleSister *);
int LittleSister_IsActionFinished(LittleSister *);
int LittleSister_Rescue(LittleSister *);
int LittleSister_ShowHarvestedSlug(LittleSister *);
int LittleSister_UpdateCutscene(LittleSister *);
int LittleSister_UpdateFleeToVent(LittleSister *);
int LittleSister_UpdateFollowBigDaddy(LittleSister *);
int LittleSister_UpdateFollowProtector(LittleSister *);
int LittleSister_UpdateGatherAdam(LittleSister *);
int LittleSister_UpdateHarvest(LittleSister *);
int LittleSister_UpdateIdleState(LittleSister *);
int LittleSister_UpdateInVent(LittleSister *);
int LittleSister_UpdateRescue(LittleSister *);
int LittleSister_UpdateScriptedAction(LittleSister *);
int LittleSister_UpdateThankYou(LittleSister *);
int LittleSister_UpdateWalk(LittleSister *);

#endif
