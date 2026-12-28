#ifndef STEINMAN_H
#define STEINMAN_H

#include "common.h"
#include "entity.h"

// What a Steinman has before its own part.
class SteinmanBase : public Entity {
public:
  SteinmanBase(char *name) : Entity(name) {
    is_playing = (Steinman *)(void *)this;
    scene_model = NULL;
    unknown_178 = 0;
  }

  int reserved_140;
  Steinman *is_playing;
  AnimatedModel *scene_model;
  short unknown_14c;
  short unknown_14e;
  short unknown_150;
  short unknown_152;
  short unknown_154;
  short unknown_156;
  short unknown_158;
  short unknown_15a;
  short unknown_15c;
  short unknown_15e;
  short unknown_160;
  short unknown_162;
  int is_glowing;
  int reserved_168[4];
  short unknown_178;
  char reserved_17a[2];
};

class Steinman : public SteinmanBase {
public:
  Steinman(char *name, int is_scripted);
  virtual ~Steinman();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  void AddPoint(Vec3 *point);
  void CreateModels();
  int CheckPlayerVisible();
  void CheckStillTargeted();
  void ChooseDodge();
  int DistanceFromTarget(Vec3 *point);
  void FindPlayer();
  void FireGun(int shot_index);
  int IsOutsideDodgeRange();
  void LoadAnimations(char *unused_x, char *unused_y, char *unused_z);
  Steinman *SetState(int state_id);
  void UpdateAlerted();

  SteinmanStateMachine *state_machine;
  IntList *list;
  IntList *list_2;
  IntList *list_3;
  StateThree *state_three;
  IntList *list_4;
  IntList *list_5;
  StateSix *state_six;
  IntList *list_6;
  StateEight *state_eight;
  IntList *list_7;
  StateTen *state_ten;
  IntList *list_8;
  StateTwelve *state_twelve;
  short unknown_1b4;
  char reserved_1b6[2];
  short point_index;
  char reserved_1ba[2];
  Vec3 direction;
  int spawn_list_methods;
  Vec3 *spawn_point;
  int point_count;
  int path;
  int point_growth;
  short path_length;
  char reserved_1de[2];
  Target12 *target;
  int is_alerted;
  int move_speed;
  int stun_timer;
  int is_loot_shown;
  Model *gun_model;
  unsigned short dodge_direction;
  char reserved_1fa[2];
  long long distance_to_player;
  short distance_squared_low;
  short dodge_timer;
  short distance_squared_high;
  short burst_size;
  short move_timer;
  short should_return;
  unsigned char light_hit_count;
  char reserved_211[3];
  int is_charred;
  AnimatedModel *patrol_step;
  int target_2;
  int target_distance_squared;
  Model *angle_to_target;
};

struct NameString {
  NameData *name_data;
  char *name;
};

struct NameData {
  NameBuffer *max_length;
};

struct Difference {
  int x;
  char pad_4[4];
  int z;
};

struct Slot25 {
  int reserved_0[96];
  DoomedState *doomed_state;
};

struct Target12 {
  int reserved_0[26];
  Vec3 *position;
  int reserved_6c;
  Vec3 *facing;
  int reserved_74[149];
  Steinman *last_killed;
  int reserved_2cc[79];
  Steinman *last_hit_target;
};

#ifndef PC
extern const char table_4[];
extern const char table_12[];
extern const char Steinman_methods[];
extern const char table_23[];
extern const long long steinman_too_close_distance;
extern const long long steinman_far_distance;
extern const long long steinman_dodge_min_range;
extern const long long steinman_dodge_max_range;
extern const char table_60[];
#endif

Enemy *Steinman_Electrocute(Steinman *);
Enemy *Steinman_EnterDeathState(Steinman *);
int Steinman_EnterDodge(Steinman *);
Enemy *Steinman_EnterKeepDistance(Steinman *);
Enemy *Steinman_EnterStandShoot(Steinman *);
int Steinman_IsAlerted(Steinman *, int, long long *);
int Steinman_IsAnimationDone(Steinman *);
int Steinman_ReturnToIdle(Steinman *);
Enemy *Steinman_StartThrow(Steinman *);
int Steinman_Trigger(Steinman *);
int Steinman_UpdateAnimation(Steinman *);
int Steinman_UpdateDodgeShoot(Steinman *);
int Steinman_UpdateElectrocuted(Steinman *);
int Steinman_UpdateKeepDistance(Steinman *);
int Steinman_UpdateReturnToStart(Steinman *);
int Steinman_UpdateStandShoot(Steinman *);

#endif
