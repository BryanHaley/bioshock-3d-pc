#ifndef PLAYER_H
#define PLAYER_H

#include "common.h"
#include "entity.h"
#include "loot.h"

class GeneSlots {
public:
  GeneSlots();
  virtual ~GeneSlots();

  Level *AddEve(int amount);
  void ChangeHealth(int amount, int is_boosted);
  void ClampEve();
  void ClampHealth();
  int TakeEveHypo();
  int TakeMedKit();
  int UseEveHypo();
  int UseMedKit();
  int AddDollars(int amount);
  int AddEveHypo();
  int AddFirstAidKit();
  int IsOutOfEve();

  short dollars;
  short adam;
  short eve_hypo_count;
  short medkit_count;
  short health;
  short eve;
  short bonus_item_count;
  short pistol_ammo;
  short pistol_special_ammo;
  short pistol_piercing_ammo;
  short shotgun_ammo;
  short shotgun_second_ammo;
  short shotgun_third_ammo;
  short machine_gun_ammo;
  short machine_gun_piercing_rounds;
  short machine_gun_antipersonnel_rounds;
  short grenade_ammo;
  short wallet;
  short previous_adam;
  char reserved_2a[2];
  int reserved_2c;
  int has_eve_link;
  int has_extra_nutrition;
  int has_medical_expert;
  int has_armored_shell;
  int has_machine_buster;
  int has_speedy_hacker;
  int has_focused_hacker;
  int has_alarm_expert;
  int has_hackers_delight;
  int has_shock_tonic;
  int reserved_58[8];
  TonicList **tonic_list;
  short item_type;
  char reserved_7e[2];
};

class Player : public Entity {
public:
  Player(char *name);
  virtual ~Player();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  void CreateArsenal();
  void CreateAttachments();
  void CreateCamera();
  int CreateHands();
  int CreateStateMachine();
  void AlignViewToFloor(int unused);
  int ApplyVelocity();
  CameraNode *AutoAim();
  Gun **CanStandUp();
  void CheckNewAmmoTips();
  int CollideWithEntity(EventSender *other);
  void CycleCameraView();
  void CycleWeapons();
  int FindAimTarget(int turn_direction);
  int HandleInput();
  int HandleWindowInput();
  void LoadHandAnimations();
  Player *PlaceHandModel(int mode);
  void PlayHandAnimation(Enemy *animation, int only_if_changed);
  int PlayWalkAnimation();
  Player *SelectPlasmid(int event, unsigned int slot);
  int SetUseTarget(int wants_use, Entity *target);
  Player *StartVoiceLine(int line_id, int start_time);
  void StopVoiceLine();
  void UnwindWeaponCycle();
  char *UpdateCameraAxes();
  void UpdateHitAngle(EventSender *unused_entity, int unused_value);
  CameraNode *UpdateLooking();
  int UpdateMovement();
  int UpdatePendingTip();
  void UpdateViewShake();
  void UpdateViewSlope();
  void UpdateWalking();
  void UpdateWeapons();

  GeneSlots inventory;
  PlayerStateMachine *hands;
  StateTable *state_table;
  AttackState *idle_state;
  AttackState *attack_state;
  AttackState *reload_state;
  State2 *state_4;
  State2 *state_5;
  AttackState *lower_state;
  AttackState *raise_state;
  GrabState *grab_state;
  ThrowState *throw_state;
  short unknown_1ec;
  char reserved_1ee[2];
  int unknown_1f0;
  int unknown_1f4;
  Wrench *wrench;
  Pistol *pistol;
  MachineGun *machine_gun;
  Shotgun *shotgun;
  GrenadeLauncher *grenade_launcher;
  Electrobolt *electrobolt;
  Incinerate *incinerate;
  Telekinesis *telekinesis;
  int reserved_218;
  int weapon_index;
  int plasmid_index;
  int is_ammo_type_changed;
  int has_used_override;
  unsigned char shock_hit_count;
  unsigned char pending_index;
  unsigned char switch_press_count;
  unsigned char pending_hand;
  unsigned char active_hand;
  unsigned char swing_count;
  char reserved_232[1];
  unsigned char control_mode;
  Entity *held_object;
  Entity *use_target;
  EffectSprites *hud_images;
  int is_walking;
  short walk_stop_delay;
  char reserved_246[2];
  int reserved_248[3];
  EventSender *attacker;
  char *hit_angle;
  int reserved_25c;
  char reserved_260[1];
  unsigned char weapon_cycle_step;
  char reserved_262[2];
  int tip_delay;
  int tip_timer;
  int is_tip_pending;
  signed char pending_tip;
  char reserved_271[3];
  int unknown_274;
  AnyData *heading;
  int reserved_27c[3];
  WeaponWheel *weapon_wheel;
  AmmoPanel *ammo_panel;
  short unknown_290;
  char reserved_292[2];
  int grab_timer;
  int is_input_locked;
  int is_unwinding_weapons;
  int cycle_timer;
  short owned_weapon_count;
  short hurt_timer;
  AnimatedModel *hand_model;
  int is_grabbing;
  int reserved_2b0[2];
  PlayerCamera *camera;
  int reserved_2bc;
  int unknown_2c0;
  unsigned char unknown_2c4;
  char reserved_2c5[1];
  short unknown_2c6;
  EventSender *loot_target;
  int new_lost_frames;
  int reserved_2d0[3];
  int camera_view;
  int reserved_2e0[16];
  int unknown_320;
  int is_changing_view;
  int reserved_328[3];
  int is_turn_starting;
  int is_turning_view;
  int reserved_33c[12];
  Vec3 floor_normal;
  Vec3 previous_floor_normal;
  TurnFromX *turn_from_x;
  TurnFromY *turn_from_y;
  TurnFromZ *turn_from_z;
  char *turn_x;
  int turn_y;
  char *turn_z;
  int turn_to_x;
  int turn_to_y;
  int turn_to_z;
  Vec3 turn_up_axis;
  int reserved_3b4[3];
  Vec3 turn_floor_normal;
  int turn_progress;
  int reserved_3d0;
  unsigned char left_turn_ticks;
  unsigned char right_turn_ticks;
  char reserved_3d6[2];
  CameraNode *aim_lock;
  int reserved_3dc[4];
  char reserved_3ec[3];
  unsigned char is_look_key_held;
  AimTarget *aim_target;
  int reserved_3f4;
  unsigned char shake_step;
  char reserved_3f9[3];
  int needs_axis_update;
  GuideArrow *guide_arrow;
  Model *cutscene_plasmid_model;
  SecurityCamera *security_camera;
  Vec3 move_velocity;
  int is_auto_aim_on;
  int is_controls_locked;
  int invulnerable_timer;
  int low_health_timer;
  unsigned char forced_movement;
  char reserved_429[3];
  int unknown_42c;
  int unknown_430;
  Block44 *unknown_434;
};

struct EntityView3 {
  Block9 *methods;
  unsigned char unknown_4;
  char reserved_5[55];
  int health;
  int reserved_40[14];
  EntityView3 *entity_view;
  int reserved_7c[236];
};

struct MethodOwner {
  int methods;
  NegatedY *negated_y;
  SumLow *sum_low;
  int reserved_c[6];
  int unknown_24;
  int unknown_28;
  int unknown_2c;
  int reserved_30[24];
};

struct AimDirection {
  int methods;
  NegatedY *negated_y;
  SumLow *sum_low;
  TwoZSign *two_zsign;
};

struct TwoZSign {
  int reserved_0[2527];
};

struct Block5 {
  int reserved_0;
};

struct Block9 {
  int reserved_0[7];
  int unknown_1c;
};

struct Slot11 {
  EntityView3 *entity_view;
};

struct AttackHandlers {
  int unknown_0;
  int unknown_4;
};

struct CastHandlers {
  int unknown_0;
  int unknown_4;
};

struct GrabState {
  int reserved_0[2];
  int unknown_8;
};

struct GrabHandlers {
  int unknown_0;
  int unknown_4;
};

struct ThrowState {
  int reserved_0[2];
  int unknown_8;
};

struct ThrowHandlers {
  int unknown_0;
  int unknown_4;
};

struct FirstHandlers {
  int unknown_0;
  int unknown_4;
};

struct State2 {
  int reserved_0[2];
  int unknown_8;
  int cast_handlers;
  int unknown_10;
};

struct SlotEntry {
  int reserved_0[3];
  Media *media;
  int reserved_10[109];
  PlayerState *new_state;
  int reserved_1c8[12];
  Weapon *weapon;
  int reserved_1fc[5];
};

struct Inventory {
  int reserved_0;
  short dollars;
  short adam;
  short eve_hypos;
  short first_aid_kits;
  char reserved_c[2];
  short eve;
  char reserved_10[22];
  short previous_dollars;
  short previous_adam;
  char reserved_2a[398];
  SlotTrack **tracks;
  int reserved_1bc[25];
  int current_index;
  char reserved_224[9];
  unsigned char index;
  char reserved_22e[2];
  unsigned char unknown_230;
  char reserved_231[3];
};

struct Item {
  char reserved_0[6];
  short adam;
  int reserved_8[8];
  short remaining;
};

struct Candidates {
  AimTarget *aim_target;
  char pad_4[16];
};

struct Pair {
  int reserved_0;
  int next_distance;
};

struct MovedCandidate {
  int reserved_0;
  signed char type;
  char reserved_5[111];
  int unknown_74;
  int unknown_78;
  int unknown_7c;
  int reserved_80[4];
  int unknown_90;
  int reserved_94[58];
  signed char boss_state;
  char reserved_17d[3];
};

struct SwapSlot {
  int reserved_0;
  MovedCandidate *moved_candidate_2;
};

struct AimTarget {
  int reserved_0;
  signed char unknown_4;
  char reserved_5[115];
  int unknown_78;
  int reserved_7c[4];
  int unknown_8c;
  int reserved_90[50];
  signed char unknown_158;
  char reserved_159[3];
};

struct Slot14 {
  MovedCandidate *moved_candidate;
};

struct EventSender {
  int reserved_0;
  signed char sender_type;
  char reserved_5[55];
  int unknown_3c;
  int reserved_40[10];
  Vec3 *offset;
  int reserved_6c[2];
  int is_active;
  int is_dead;
  int is_solid;
  int reserved_80[8];
  int radius;
  int reserved_a4[39];
  LootContainer loot_container;
  int reserved_178;
  unsigned char item_kind;
  char reserved_17d[111];
  int unknown_1ec;
  int reserved_1f0[2];
  int unknown_1f8;
  int reserved_1fc[14];
  LootContainer loot_container_2;
  int reserved_26c;
  unsigned char unknown_270;
  char reserved_271[23];
  short amount;
  char reserved_28a[14];
  int unknown_298;
  int reserved_29c[31];
  LootContainer loot_container_3;
  int reserved_350[14];
  unsigned char unknown_388;
  unsigned char unknown_389;
  char reserved_38a[2];
};

struct Stats {
  int reserved_0[3];
  short unknown_c;
  short current;
};

struct PlayerView3 {
  int reserved_0[26];
  Vec3 *offset;
};

struct LastWeapon {
  int reserved_0[2];
};

struct Shot {
  char reserved_0[87];
  unsigned char unknown_57;
};

struct BasePointer {
  int reserved_0;
};

struct InputApp {
  int reserved_0[8];
  Block143 *unknown_20;
};

struct SecondInputApp {
  int reserved_0[8];
  Block144 *unknown_20;
};

struct StoryTrigger {
  int reserved_0[29];
  int unknown_74;
};

struct MethodOffsets {
  int destructor_offset;
  Function effect_offset;
  Function release_offset;
  int reserved_c;
  int remove;
  int animate_offset;
  Function method_offset;
  Function get_position_offset;
  Function callback;
  Function method;
  int reserved_28[2];
  int method_offset_2;
  int reserved_34;
  int method_offset_3;
  int reserved_3c[3];
};

struct Block27 {
  int reserved_0;
  unsigned char unknown_4;
  char reserved_5[787];
  LootContainer loot_container;
};

struct Block28 {
  int reserved_0[29];
  int unknown_74;
  int reserved_78[50];
  LootContainer loot_container;
  int reserved_178[47];
  LootContainer loot_container_2;
};

struct Data2 {
  unsigned short unknown_0;
  char reserved_2[10];
  int unknown_c;
};

struct Block85 {
  int reserved_0[44];
  int floor;
};

struct Block142 {
  int reserved_0[15];
  int unknown_3c;
  int reserved_40[13];
  int unknown_74;
};

struct Block143 {
  int reserved_0[114];
  int *unknown_1c8;
};

struct Block144 {
  int reserved_0[114];
  int *unknown_1c8;
};

struct AttackState {
  int reserved_0[2];
  int unknown_8;
  int attack_handlers;
  int unknown_10;
  int reserved_14[40];
  int unknown_b4;
};

struct Message6 {
  EventSender *sender;
  int reserved_4;
  signed char id;
  char reserved_9[7];
  Data2 *data;
};

struct FloorSlot {
  int floor;
  int reserved_4[134];
  Block85 *unknown_21c;
};

struct FirstTrigger {
  int reserved_0[29];
  int unknown_74;
};

class PlayerState {
public:
  int unknown_0;
  Player *player;
  Function callback;
  int reserved_c;
  int exit_function;
  int reserved_14[40];
  int unknown_b4;
  unsigned char index;
  char reserved_b9[3];
};

#ifndef PC
extern const char State_methods[];
extern const char StateMachine_methods[];
extern const char Player_methods[];
extern const char table_18[];
extern const char empty_text3[];
#endif

int Player_CheckDeathCamera(SecurityCamera *);
int Player_EnterAttackState(Player *);
Enemy *Player_EnterGrenadeMode(Player *);
int Player_EnterIdleState(Player *);
int Player_FinishSwitchWeapon(Player *);
int Player_IsFacingTarget(PlayerView3 *, Entity *);
int Player_LeaveReloadState(Player *);
int Player_OnWeaponHidden(Player *);
int Player_PlayDefaultAnimation(SecurityCamera *);
int Player_StartAttackAnimation(Player *);
int Player_StartGrab(Player *);
int Player_StartLowering(Player *, Entity *);
int Player_StartRaising(Player *);
Enemy *Player_SwitchToWeapon(Player *);
int Player_TickAttackCooldown(LeadheadSplicer *);
int Player_UpdateAttack(Player *);
int Player_UpdateDeath(Player *);
Player *Player_UpdateGrab(Player *);
int Player_UpdateIdleState(Player *);
int Player_WaitForAnimationEnd(Player *);
int Inventory_AddAdam(Inventory *, int);
int Inventory_SpendDollars(Inventory *, int);
void PlayerStats_ApplyUpgrades(Stats *);
int PlayerStats_Get(int, unsigned int);
int Item_Spend(Item *, int, int);

#endif
