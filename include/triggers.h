#ifndef TRIGGERS_H
#define TRIGGERS_H

#include "common.h"
#include "collision.h"
#include "lists.h"

struct ActionHandlers {
  int reserved_0;
  int *value;
  int index;
  int new_capacity;
  int unknown_10;
};

struct TriggerZone {
  int methods;
  int reserved_4[20];
  int is_moving;
  int reserved_58[4];
  Vec3 *position;
  int reserved_6c[2];
  int is_solid;
  int reserved_78[3];
  int is_stunned;
  int reserved_88[6];
  int radius;
  int reserved_a4[39];
  int level_events;
  int unknown_144;
  short start_delay;
  short repeat_value;
  short action;
  char reserved_14e[2];
  AnyData *angle_x;
  int unknown_154;
  TriggerAction **actions;
  int action_count;
  int action_capacity;
  int action_growth;
  short action_total;
  char reserved_16a[4014];
  ActionHandlers action_handlers;
  Player *player;
  int is_repeating;
  AnyData *min_corner;
  AnyData *angle_x_2;
  int z;
  int max_corner;
  int y;
  int z_2;
  int is_entered;
  char name[100];
  BoundingBox bounds;
};

struct LockTrigger {
  int reserved_0[29];
  int is_set;
};

struct Target8 {
  int reserved_0[1100];
  int unknown_1130;
};

struct FreedText {
  int length;
  int reserved_4;
  char unknown_8[1];
  char reserved_9[3];
};

struct Action {
  Block111 *unknown_0;
  Block94 *unknown_4;
  Vec3List vec3_list;
};

struct SectorAgain {
  int reserved_0[187];
  AnimatedModel *animated_model;
};

struct SecondSector {
  int reserved_0[187];
  AnimatedModel *animated_model;
};

struct ThirdSector {
  int reserved_0[187];
  AnimatedModel *animated_model;
};

struct Checkpoints {
  Bounds2 bounds[10];
  int *banner;
  int player_inside;
  signed char message_timer;
  signed char count;
  char reserved_992[2];
};

struct AnimationEvent {
  int unknown_0;
  String unknown_4;
};

struct StopSector {
  int reserved_0[187];
  Block48 *unknown_2ec;
};

struct Trigger3 {
  int reserved_0[30];
  int unknown_78;
  int reserved_7c[107];
  AnimatedModel *animated_model;
  int reserved_22c[67];
  char unknown_338[1];
  char reserved_339[3];
};

struct TriggerAction {
  short delay;
  short repeat_count;
  short kind;
};

struct Block48 {
  int reserved_0[34];
  unsigned int unknown_88;
  int reserved_8c;
  S3793 *unknown_90;
};

struct Block94 {
  int reserved_0[26];
  Vec3 *offset;
};

struct Block111 {
  int reserved_0;
  unsigned short unknown_4;
};

struct Trigger4 {
  int reserved_0[1107];
  int unknown_114c;
};

struct Trigger {
  int reserved_0[3];
  Vec3 *points;
  unsigned int point_count;
  int reserved_14[24];
  int unknown_74;
  int unknown_78;
  int reserved_7c[52];
  short action_index;
  char reserved_14e[2];
  int message_id;
  int reserved_154;
  S4767 *unknown_158;
  int reserved_15c[3];
  short action_count;
  char reserved_16a[4038];
  int unknown_1130;
  int reserved_1134[6];
  int unknown_114c;
  char target_name[196];
  int unknown_1214;
  int unknown_1218;
  int unknown_121c;
  int unknown_1220;
  int unknown_1224;
  int unknown_1228;
};

struct Trigger2 {
  int reserved_0[83];
  short unknown_14c;
};

extern const char TriggerTargetList_methods[];
extern const char TriggerActionList_methods[];
extern const char TriggerZone_methods[];
extern const long long table_41;
extern const char table_53[];
extern const char text_inegun_m3d[];

TriggerAction *TriggerAction_Create(TriggerAction *);
int TriggerAction_AcquireWeapons(int, Entity *);
int TriggerAction_AddTarget(Action *);
int TriggerAction_AutoLockOnSplicer(void);
int TriggerAction_CloseSlitCover(int, Trigger *);
int TriggerAction_DisableTrigger(int, Trigger *);
int TriggerAction_DropWeapon(int, Entity *);
Entity *TriggerAction_EnableTrigger(int, Trigger *);
int TriggerAction_EndOpeningCutscene(int, Trigger *);
int TriggerAction_GetDelay(TriggerAction *, AnyData *);
int TriggerAction_GetRepeatCount(TriggerAction *);
int TriggerAction_LightWaterfall(void);
int TriggerAction_LockDoor(int, Trigger *);
int TriggerAction_LowerWeapon(int, Trigger *);
int TriggerAction_MovePlayer(int, Trigger *);
int TriggerAction_OnLevelLoad(int, Trigger2 *);
int TriggerAction_OpenDoor(int, Trigger *);
int TriggerAction_OpenSlitCover(int, Trigger *);
int TriggerAction_PlayCutscene(int, Trigger *);
int TriggerAction_PlayLightEffect(int, Trigger *);
int TriggerAction_QueueRadioMessage(int, Trigger *);
int TriggerAction_RemoveDoor(int, Trigger *);
void TriggerAction_SetDelay(TriggerAction *, int);
int TriggerAction_SetObjective(int, Trigger *);
void TriggerAction_SetRepeatCount(TriggerAction *, int);
int TriggerAction_ShowMessage(int, Trigger *);
int TriggerAction_Spawn(int, Trigger *);
int TriggerAction_StopSound(int, Trigger *);
int TriggerAction_SwitchAirlock(int, Trigger *);
int TriggerAction_SwitchShotgunLight(int, Trigger *);
int TriggerAction_UnlockDoor(int, Trigger *);
TriggerAction *TriggerAction_Destroy(TriggerAction *, int);
TriggerZone *TriggerZone_Create(TriggerZone *, char *);
int TriggerZone_CheckEntered(Bounds2 *);
int TriggerZone_ContainsPlayer(Bounds2 *);
void TriggerZone_Disable(Trigger4 *);
void TriggerZone_Enable(Trigger *);
void TriggerZone_GetActionHandler(int, unsigned int, int, int *);
int TriggerZone_GetActionText(Trigger2 *, int, char *);
int TriggerZone_IsPlayerNear(Bounds2 *);
void TriggerZone_SetMaxCorner(TriggerZone *, Vec3 *);
void TriggerZone_SetMinCorner(TriggerZone *, Corner *);
int TriggerZone_SetName(TriggerZone *, char *);
int TriggerZone_Update(TriggerZone *);
Quad *TriggerZone_Destroy(TriggerZone *, int);
int Trigger_Activate(Trigger3 *);
int Trigger_DrawDebugPoint(Trigger *, Vec3 *);
int Trigger_DrawDebugPoints(Trigger *);
int Trigger_GetActionFirstValue(Trigger *, int, char *);
int Trigger_GetActionName(Trigger *, int, char *);
int Trigger_GetActionSecondValue(Trigger *, int, char *);
int Trigger_GetActionTarget(Trigger *, int, char *);
int Trigger_GetTargetName(Trigger *, char *);
int Trigger_GoToNextLevel(int, Trigger *);
int Trigger_ReturnToPreviousLevel(int, Trigger *);
int Trigger_SetLevelFlag(Trigger *);
int Checkpoints_Render(Checkpoints *, int);
void Checkpoints_Update(Checkpoints *);
Quad *Checkpoints_Destroy(Checkpoints *, int);
BoundingBox *AreaTransitions_Create(BoundingBox *);
void AreaTransitions_Load(BoundingBox *, int);
BoundingBox *TriggerSounds_Create(BoundingBox *);
BoundingBox *TriggerSounds_Load(BoundingBox *);
void Checkpoint_DebugDraw(Bounds2 *);
void CutsceneLights_OnAnimationEvent(int, AnimationEvent *);
void ScriptList_Add(List *, int, List *);

#endif
