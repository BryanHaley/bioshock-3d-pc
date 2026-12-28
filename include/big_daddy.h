#ifndef BIG_DADDY_H
#define BIG_DADDY_H

#include "common.h"
#include "entity.h"
#include "sprite.h"

// What a BigDaddy has before its own part.
class BigDaddyBase : public AnimatedEntity {
public:
  BigDaddyBase(char *name) : AnimatedEntity(name) {
    player = this;
    work_time = 0;
    unknown_26c = 0;
  }

  int unknown_260;
  int unknown_264;
  int reserved_268;
  short unknown_26c;
  char reserved_26e[2];
};

class BigDaddy : public BigDaddyBase {
public:
  BigDaddy(char *name, int is_scripted);
  virtual ~BigDaddy();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  void CheckStillTargeted();
  void DrawDebugPath();
  int LaunchProjectile();
  void LoadBouncerAnimations();
  int LoadModel(AnyData *unused_value);
  void LoadRosieAnimations();
  int PlayAnimationSounds();
  int PushOutOfContact(Vec3 *contact_point, Vec3 *contact_normal);
  BigDaddy *SetState(int state_id);
  int ShakeCameraOnStep();
  int UpdateGunAttack();
  void UpdateTargetAngle();

  unsigned char kind;
  char reserved_271[3];
  AnimatedModel *state_machine_2;
  Slots *slots;
  StateOne2 *state_one;
  StateTwo2 *state_two;
  StateThree2 *state_three;
  StateFour2 *state_four;
  StateFive *state_five;
  StateSix2 *state_six;
  StateSeven2 *state_seven;
  StateEight2 *state_eight;
  StateNine *state_nine;
  StateTen2 *state_ten;
  StateEleven2 *state_eleven;
  StateTwelve2 *state_twelve;
  Vent2 *vent;
  LittleSister *little_sister;
  char sister_name[12];
  int reserved_2c0[10];
  int health;
  Vec3 offset;
  unsigned char move_choice;
  char reserved_2f9[3];
  int attack_step;
  unsigned char grab_timer;
  char reserved_301[3];
  int grenade;
  int variant;
  unsigned char is_angry;
  char reserved_30d[3];
  int reserved_310[2];
  int harvest_timer;
  short extra_model;
  char reserved_31e[2];
  Entity *player_4;
  unsigned char unknown_324;
  char reserved_325[3];
  int unknown_328;
  int is_provoked;
  Model *corpse_box;
  unsigned int distance_to_player;
  char *angle_to_player;
  int distance_to_sister;
  Grenade *effect;
  Quad quad;
  unsigned char behaviour;
  char reserved_405[3];
  int reserved_408;
  int has_gun_sound;
};

struct PointZ {
  int name_data;
};

struct Scratch3 {
  int unknown_0;
  int point_z;
  int unknown_8;
};

struct Offset {
  int unknown_0;
  int unknown_4;
  int sound_name;
};

struct Point3 {
  int unknown_0;
  int unknown_4;
};

struct VelocityYz {
  int unknown_0;
  int unknown_4;
};

struct Message3 {
  int type;
  char *data;
  char pad_8[4];
};

struct Targets {
  int target;
  int reserved_4[64];
  int player;
};

struct Direction {
  char *unknown_0;
  char pad_4[8];
};

struct Scratch4 {
  char *unknown_0;
  char pad_4[8];
};

struct PreviousState {
  int reserved_0[2];
  Function callback;
  int reserved_c;
  int exit_callback;
};

struct Target5 {
  int reserved_0[110];
  short unknown_1b8;
  short unknown_1ba;
  int reserved_1bc[2];
};

struct StateOne2 {
  int reserved_0[2];
  int enter;
  int update;
  int exit;
};

struct StateTwo2 {
  int reserved_0[2];
  int enter;
};

struct StateTwoHandlers {
  int update;
  int exit;
};

struct StateThree2 {
  int reserved_0[2];
  int enter;
};

struct StateFour2 {
  int reserved_0[2];
  int enter;
};

struct StateFive {
  int reserved_0[2];
  int enter;
};

struct StateSix2 {
  int reserved_0[2];
  int enter;
};

struct StateSeven2 {
  int reserved_0[2];
  int enter;
};

struct StateSevenHandlers {
  int update;
  int exit;
};

struct StateEight2 {
  int reserved_0[2];
  int enter;
};

struct StateTen2 {
  int reserved_0[2];
  int enter;
};

struct StateEleven2 {
  int reserved_0[2];
  int enter;
};

struct StateElevenHandlers {
  int update;
  int exit;
};

struct Slots {
  int reserved_0[2];
  int enter;
};

struct StateTwelve2 {
  int reserved_0[2];
  int enter;
};

struct Vent2 {
  int reserved_0[2];
  int enter;
  int update;
  int exit;
};

struct StateEightHandlers {
  int update;
  int exit;
};

struct StateTwelveHandlers {
  int update;
  int exit;
};

struct Slot24 {
  int reserved_0[158];
  DoomedState *doomed_state;
};

#ifndef PC
extern const char table_3[];
extern const char table_11[];
extern const char BigDaddy_methods[];
extern const char text_splicer_bread_m3d[];
#endif

int BigDaddy_ChooseAttack(BigDaddy *);
int BigDaddy_EndStun(BigDaddy *);
int BigDaddy_EnterElectrified(BigDaddy *);
int BigDaddy_EnterFaceState(BigDaddy *);
int BigDaddy_EnterFollowState(BigDaddy *);
int BigDaddy_EnterGuardSister(BigDaddy *);
int BigDaddy_EnterIdleState(BigDaddy *);
int BigDaddy_EnterWalk(BigDaddy *);
int BigDaddy_FaceTarget(BigDaddy *);
int BigDaddy_FindTarget(BigDaddy *);
int BigDaddy_PlayAttackAnimation(ThuggishSplicer *);
int BigDaddy_ReturnToPreviousState(BigDaddy *);
int BigDaddy_StartAttack(BigDaddy *);
int BigDaddy_StartWalking(BigDaddy *);
int BigDaddy_UpdateApproach(BigDaddy *);
int BigDaddy_UpdateAttack(BigDaddy *);
int BigDaddy_UpdateChase(ThuggishSplicer *);
int BigDaddy_UpdateElectrified(BigDaddy *);
int BigDaddy_UpdateFollowSister(BigDaddy *);
int BigDaddy_UpdateGuardSister(BigDaddy *);
int BigDaddy_UpdateHitState(BigDaddy *);
int BigDaddy_UpdateSpecialMove(BigDaddy *);
int BigDaddy_UpdateSwipeAttack(BigDaddy *);

#endif
