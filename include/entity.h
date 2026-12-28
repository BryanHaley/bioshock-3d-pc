#ifndef ENTITY_H
#define ENTITY_H

#include "common.h"
#include "lists.h"
#include "vectors.h"

class Entity {
public:
  Entity(char *name);
#ifdef PC
  Entity(InPlace) {}
#endif
  virtual ~Entity();
  virtual int Update(BaseEngine *engine) = 0;
  virtual int Render() = 0;
  virtual int HandleMessage(EntityMessage *message, int extra) = 0;
  virtual int UpdateFloorHeight() = 0;
  virtual int SetName(char *name);
  virtual char *GetName();
  virtual PointValue GetPosition();
  virtual int Reset() = 0;

  void LoadGlowModel(char *file_name, int scale);
  Model *DoorLoadModel();
  void SetAreaEnd(SecondPoint *point);
  void SetAreaStart(Vec3 *point);
  void LockLoadGlowModel(char *file_name, int scale);
  Vec3 *LoadModels();
  void SetFirstVector(Matrix *vector);
  void SetSecondVector(Matrix *vector);
  void AddPatrolPoint(Vec3 *point);
  int CanReachPathPoint();
  void PlaceForCutscene();
  int TryStartAttack();
  void UpdatePatrolLength();
  int CollectVents();
  int GetDistanceTo(Vec3 *point);
  int GetHorizontalDistance(Vec3 *point);
  int MoveToward(int *target, Vec3 *direction, int speed, int range_squared);
  void RenderPlayerBox();
  void SetHealth(int health);
  Vec3 *SetPosition(Vec3 *point);
  int SetType(unsigned int type);
  Level *SetupTutorialLoot(int unused_first, int unused_second, int unused_third);
  void PropLoadGlowModel(char *file_name, int scale);
  int PropLoadModel();
  void FollowFallPath();
  void SetOffset(int offset_x, int offset_y, int offset_z);
  int InitByName();
  void SetHackStatus(AnyData *status);
  int SecurityBotSetName(char *name);
  void SecurityCameraSetTargetName(char *name);
  Entity *PlayAlertSound();
  void Load(int variant, AnyData *unused);
  void NitroSplicerLoadAnimations();
  NitroSplicer *NitroSplicerSetState(int state_id);
  void LeadheadSplicerLoad(int variant, AnyData *weapon_kind);
  void LeadheadSplicerLoadAnimations(int unused);
  LeadheadSplicer *LeadheadSplicerSetState(int state_id);
  BigDaddy *ThuggishSplicerSetState(int state_id);
  void AttachMask(unsigned int mask);
  void AttachMask2(unsigned int mask_kind);
  void AttachMask3(unsigned int mask_type);
  void SplicerLoadAnimations();
  int SplicerLoadModels(int kind, int weapon);
  void LoadShineModel();
  void SetScriptedRole(char *unused, char *unused2, char *unused3);
  void SetPreviousPosition(Vec3 *position);
  int SetNameIfLongEnough(char *name);
  int CopyRotationToBase();
  int TurretLoad(AnyData *unused);
  Turret *TurretSetState(int state_id);
  int GetItemStock(Quad *index);
  int GetItemType(Quad *index);
  Quad *GetItemVisible(Quad *index);
  int RemoveItem(Quad *index);
  void ShowDisabledModel();

  unsigned char type;
  char reserved_5[1];
  unsigned short id;
  char name[52];
  int is_active;
  int is_awake;
  unsigned short sector;
  char reserved_46[2];
  Vec3 previous_position;
  int is_moving;
  int unknown_58;
  int unknown_5c;
  int min_x;
  int min_y;
  Vec3 *position;
  Vec3 *right;
  Vec3 *facing;
  int is_solid;
  int is_dead;
  int is_active_2;
  int is_defeated;
  int is_stunned;
  int is_triggered;
  int is_dying;
  int height;
  char *unknown_94;
  unsigned char sector_index;
  char reserved_99[3];
  int floor_height;
  int radius;
  Vec3 unknown_a4;
  int reserved_b0;
  int transition_count;
  int state_id;
  int reserved_bc[7];
  int unknown_d8;
  int second_min_y;
  int second_min_z;
  int unknown_e4;
  int reserved_e8[2];
  int player_inside;
  int reserved_f4[7];
  int unknown_110;
  int reserved_114;
  int unknown_118;
  int unknown_11c;
  int reserved_120;
  int unknown_124;
  int is_in_hazard;
  unsigned short water_id;
  char reserved_12e[2];
  int unknown_130;
  int unknown_134;
  int start_node;
  int is_hidden;
};

class Machine : public Entity {
public:
  Machine(char *name);
  virtual ~Machine();
  virtual int UpdateFloorHeight();
  virtual int Reset();
  virtual void LoadAnimations() = 0;
  virtual int UpdatePromptText() = 0;
  virtual int UpdateLightColour() = 0;
  virtual Machine *CreateStateMachine() = 0;
  virtual int CheckDestroyed() = 0;
  virtual int CreateBaseModel() = 0;

  int CanSeePlayer();
  int StartHacking();
  int HackableUpdate();
  void UpdatePrompt();
  int TakeDamage(int amount);
  int CanSeeTarget(Model *target);
  void FireAtTarget(int spread);
  int MeasureFlatDistance(Vec3 *from_position, Vec3 *to_position);

  AnimatedModel *model;
  Entity *found_target;
  signed char hover_direction;
  unsigned char hack_status;
  unsigned char device_kind;
  char reserved_14b[1];
  int is_use_pressed;
  short health;
  char reserved_152[2];
  int state_timer;
  short pending_damage;
  char reserved_15a[2];
  Sector *sector_2;
  short shot_index;
  short burst_length;
  Vec3 unknown_164;
  Vec3 unknown_170;
  ShotPosition *shot_position;
  int unknown_180;
  MuzzleZ *muzzle_z;
  unsigned short burst_delay;
  short hover_steps;
  char trigger_name[100];
  char action_text[40];
  char label_text[40];
  int has_action_text;
  int has_label_text;
  int is_in_reach;
  signed char state_id_2;
  char reserved_24d[3];
  short hint_x;
  char reserved_252[2];
  short hint_y;
  char reserved_256[2];
  short difficulty_b;
  short difficulty_a;
  short difficulty_c;
  char reserved_25e[2];
  int reserved_260[23];
  Block59 *unknown_2bc;
  int unknown_2c0;
  int unknown_2c4;
  int unknown_2c8;
  int unknown_2cc;
  int unknown_2d0;
  int unknown_2d4;
  Model *target;
  int unknown_2dc;
  int unknown_2e0;
  short unknown_2e4;
  char reserved_2e6[2];
  int sees_target;
  short spread_step;
  char reserved_2ee[2];
  Vec3 box_min;
  Vec3 box_max;
  int was_hit;
};

class Character : public Entity {
public:
  Character(char *name);
  virtual ~Character();

  int reserved_140[30];
  short current_waypoint;
  short waypoint_count;
  PointList list;
  int path_index;
  PointList list_2;
  int move_speed;
  Vec3 velocity;
  Vec3 dodge_direction;
  int distance_squared_low;
  int distance_squared_high;
  Vec3 step;
  unsigned short patrol_step;
  char reserved_21a[2];
};

struct Threat {
  int reserved_0[26];
  Vec3 *offset;
};

struct PositionX {
  int unknown_0;
  char pad_4[8];
};

struct PositionZ {
  char *unknown_0;
  char pad_4[4];
  int z;
};

struct Offset2 {
  int unknown_0;
  char pad_4[4];
  int unknown_8;
};

struct Offset3 {
  int unknown_0;
  char pad_4[4];
  int unknown_8;
};

struct Block21 {
  int reserved_0[3];
};

struct Block39 {
  int reserved_0[27];
};

struct ZSlot {
  int reserved_0[16];
};

struct EntityEvent {
  Entity *sender;
  Entity *receiver;
  unsigned char type;
  char pad_9[3];
  int unknown_c;
  char *data;
};

struct NearPosition {
  char pad_0[4];
  int left_y;
  int unknown_8;
};

struct Position10 {
  Vec3 *front_right;
  char pad_4[4];
  int player_left_z;
};

struct Difference4 {
  char *unknown_0;
  char pad_4[8];
};

struct Message5 {
  int reserved_0[2];
  unsigned char id;
  char reserved_9[7];
  Vec3 *data;
};

struct Message7 {
  int reserved_0[2];
  unsigned char unknown_8;
};

class AnimatedEntity : public Character {
public:
  AnimatedEntity(char *name);
  virtual ~AnimatedEntity();

  int BuildPathTo(Vec3 *destination);
  int CanNotice(Target7 *target, int *range_in_out, int min_angle, int max_angle, int near_range);
  int CheckTargetAhead(Entity *target, int distance_override);
  int FollowPath();
  int Patrol(int is_loop);
  AnimatedEntity *PlayAnimation(int animation, int only_if_new);
  void ApplyMovement();
  int CanSeePoint(Vec3 *point);
  int FindPathTo(Entity *target);
  void UpdateModelVisibility();
  int StepAlongPath(int unused_distance);

  Entity *target;
  int target_distance_squared;
  char *angle_to_target;
  AnimatedModel *model;
  int animation;
  int is_corpse;
  Entity *unknown_234;
  AnimatedEntity *player;
  int work_time;
  AnimatedModel *model_2;
  Model *model_3;
  char *target_name;
  BigDaddy *big_daddy;
  PlayerStateMachine *state_machine;
  AlertState *alert_state;
  int loot_count;
  int idle_state;
};

class Timer {
public:
  virtual ~Timer() {}
  virtual void CacheHandle();
  virtual void RefreshCachedValue();
  virtual int Method3();
  virtual int Method4();
  virtual int Method5();
  virtual int Method6();
  virtual int Method7();

  int unknown_4;
};

#ifndef PC
extern const char EntityView_methods[];
extern const char Machine_methods[];
extern const char EntityBase_methods[];
extern const char Character_methods[];
extern const char table_21[];
extern const char table_22[];
extern const char table_57[];
#endif

int Entity_CountDownStateTimer(Entity *);
int Entity_FinishAnimation(Entity *);
void Entity_GetFacing(Vec3 *, Entity *);
void Entity_GetPreviousPosition(Vec3 *, Entity *);
int Entity_IsHackFinished(Entity *);
int Entity_RaiseSlightly(SecurityBot *);
int SendEntityEvent(int, Entity *, Entity *, int, int, char *);

#endif
