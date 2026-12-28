#ifndef TRIGGERS_H
#define TRIGGERS_H

#include "common.h"
#include "collision.h"
#include "entity.h"
#include "lists.h"
#include "strings.h"

struct ActionHandlers {
  int reserved_0;
  int *value;
  int index;
  int new_capacity;
  int unknown_10;
};

class TriggerZone : public Entity {
public:
  TriggerZone(char *name);
  virtual ~TriggerZone();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  int ContainsPoint(Vec3 *point);
  int CheckEntered();
  int ContainsPlayer();
  void Disable();
  void Enable();
  int GetActionText(int index, char *text_out);
  int IsPlayerNear();
  void SetMaxCorner(Vec3 *corner);
  void SetMinCorner(Corner *corner);
  int SetName2(char *name);
  void DebugDraw();

  TriggerSounds *level_events;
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
  char reserved_16a[2];
  Vec3 unknown_16c;
  int reserved_178[14];
  Vec3 unknown_1b0;
  int reserved_1bc[30];
  Vec3 unknown_234;
  Vec3 unknown_240;
  Vec3 unknown_24c;
  int reserved_258[944];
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
  char name_2[100];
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
  PointList vec3_list;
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
  int bounds[10][61];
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

class TriggerAction {
public:
  ~TriggerAction();

  int AddTarget();
  int GetDelay(AnyData *unused);
  int GetRepeatCount();
  void SetDelay(int delay);
  void SetRepeatCount(int count);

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

class AreaTransitions {
public:
  AreaTransitions();

  void Load(int unused);

  int reserved_0[610];
  Quad *fade_quad;
  int reserved_98c;
  char reserved_990[1];
  unsigned char box_pair_count;
  char reserved_992[2];
};

#ifndef PC
extern const char TriggerTargetList_methods[];
extern const char TriggerActionList_methods[];
extern const char TriggerZone_methods[];
extern const long long table_41;
extern const char table_53[];
extern const char text_inegun_m3d[];
#endif

TriggerAction *TriggerAction_Create(TriggerAction *);
int TriggerAction_AcquireWeapons(int, Entity *);
int TriggerAction_AutoLockOnSplicer();
int TriggerAction_CloseSlitCover(int, Trigger *);
int TriggerAction_DisableTrigger(int, Trigger *);
int TriggerAction_DropWeapon(int, Entity *);
Entity *TriggerAction_EnableTrigger(int, Trigger *);
int TriggerAction_EndOpeningCutscene(int, Trigger *);
int TriggerAction_LightWaterfall();
int TriggerAction_LockDoor(int, Trigger *);
int TriggerAction_LowerWeapon(int, Trigger *);
int TriggerAction_MovePlayer(int, Trigger *);
int TriggerAction_OnLevelLoad(int, TriggerZone *);
int TriggerAction_OpenDoor(int, Trigger *);
int TriggerAction_OpenSlitCover(int, Trigger *);
int TriggerAction_PlayCutscene(int, Trigger *);
int TriggerAction_PlayLightEffect(int, Trigger *);
int TriggerAction_QueueRadioMessage(int, Trigger *);
int TriggerAction_RemoveDoor(int, Trigger *);
int TriggerAction_SetObjective(int, Trigger *);
int TriggerAction_ShowMessage(int, Trigger *);
int TriggerAction_Spawn(int, Trigger *);
int TriggerAction_StopSound(int, Trigger *);
int TriggerAction_SwitchAirlock(int, Trigger *);
int TriggerAction_SwitchShotgunLight(int, Trigger *);
int TriggerAction_UnlockDoor(int, Trigger *);
void TriggerZone_GetActionHandler(int, unsigned int, int, int *);
int Trigger_Activate(LeadheadSplicer *);
int Trigger_DrawDebugPoint(Trigger *, Vec3 *);
int Trigger_DrawDebugPoints(Trigger *);
int Trigger_GetActionFirstValue(Trigger *, int, char *);
int Trigger_GetActionName(Trigger *, int, char *);
int Trigger_GetActionSecondValue(Trigger *, int, char *);
int Trigger_GetActionTarget(Trigger *, int, char *);
int Trigger_GetTargetName(Trigger *, char *);
int Trigger_GoToNextLevel(int, Trigger *);
int Trigger_ReturnToPreviousLevel(int, Trigger *);
int Trigger_SetLevelFlag(Player *);
int Checkpoints_Render(Checkpoints *, int);
void Checkpoints_Update(Checkpoints *);
void Checkpoints_Destroy(Checkpoints *, int);
TriggerSounds *TriggerSounds_Create(TriggerSounds *);
TriggerSounds *TriggerSounds_Load(TriggerSounds *);
void CutsceneLights_OnAnimationEvent(int, AnimationEvent *);

#endif
