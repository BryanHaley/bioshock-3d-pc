#ifndef PLAYER_H
#define PLAYER_H

#include "common.h"
#include "loot.h"

struct Player {
  int methods;
  Player *type;
  Function name;
  Function update;
  int exit;
  int reserved_14;
  unsigned short unknown_18;
  short unknown_1a;
  Current *current;
  int reserved_20[7];
  int is_active;
  int reserved_40;
  unsigned short sector;
  char reserved_46[14];
  int is_moving;
  int reserved_58[4];
  Vec3 *position;
  int right;
  Vec3 *facing;
  int reserved_74;
  int is_dead;
  int is_active_2;
  int reserved_80;
  int is_stunned;
  int reserved_88[2];
  int height;
  int reserved_94[2];
  int floor_height;
  int radius;
  int reserved_a4[36];
  int unknown_134;
  int reserved_138[2];
  int inventory;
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
  char reserved_16a[6];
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
  int reserved_198[8];
  TonicList **tonic_list;
  short item_type;
  char reserved_1be[2];
  Player *hands;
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
  WeaponSlot *pistol;
  WeaponSlot *machine_gun;
  WeaponSlot *shotgun;
  GrenadeLauncher *grenade_launcher;
  BrewHelpers *electrobolt;
  BrewHelpers *incinerate;
  BrewHelpers *telekinesis;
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
  int unknown_238;
  EffectSprites *hud_images;
  int is_walking;
  short walk_stop_delay;
  char reserved_246[14];
  EventSender *attacker;
  char *hit_angle;
  char reserved_25c[5];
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
  Camera *camera;
  int reserved_2bc;
  int unknown_2c0;
  int reserved_2c4;
  EventSender *loot_target;
  int reserved_2cc[4];
  int camera_view;
  int reserved_2e0[16];
  int unknown_320;
  int is_changing_view;
  int reserved_328[3];
  int is_turn_starting;
  int is_turning_view;
  int reserved_33c[6];
  CameraStateMachine *camera_state_machine;
  int reserved_358[5];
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
  char reserved_3dc[19];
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

struct Block1 {
  int reserved_0[71];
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

struct Block12 {
  int reserved_0[174];
  Block1 *unknown_2b8;
  int reserved_2bc[4];
  int new_lost_frames;
  int reserved_2d0[66];
  int unknown_3d8;
  int reserved_3dc[5];
  EntityView3 *entity_view;
};

struct Slot11 {
  EntityView3 *entity_view;
};

struct NewState {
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
  NewState *new_state;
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

struct Arms {
  int reserved_0[112];
  Player *player;
  int reserved_1c4[23];
  int slot;
  char reserved_224[9];
  unsigned char slot_2;
  unsigned char unknown_22e;
  unsigned char unknown_22f;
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

struct Target2 {
  int reserved_0;
  unsigned char unknown_4;
  char reserved_5[3];
};

struct PlayerView9 {
  int reserved_0[153];
  int voice_length;
  int voice_timer;
  int is_voice_playing;
  unsigned char voice_line;
  char reserved_271[3];
};

struct PlayerView10 {
  char reserved_0[14];
  short eve;
};

struct PlayerView4 {
  char reserved_0[10];
  short med_kits;
  short health;
  char reserved_e[38];
  int kind;
  int unknown_38;
  int has_armor_tonic;
};

struct PlayerView11 {
  int reserved_0[140];
  unsigned char unknown_230;
  char reserved_231[119];
  AnimatedModel *animated_model;
};

struct PlayerView12 {
  int reserved_0[156];
  LeadheadStateMachine *leadhead_state_machine;
  int reserved_274[48];
  int ticks;
};

struct PlayerView13 {
  int reserved_0[135];
  short unknown_21c;
  char reserved_21e[2];
  short unknown_220;
  char reserved_222[11];
  unsigned char unknown_22d;
  char reserved_22e[2];
  unsigned char unknown_230;
  char reserved_231[119];
  AnimatedModel *animated_model;
  int reserved_2ac[6];
  unsigned char unknown_2c4;
  char reserved_2c5[1];
  short unknown_2c6;
};

struct PlayerView14 {
  int reserved_0[112];
  Machine *machine;
  int reserved_1c4[22];
  int unknown_21c;
  int unknown_220;
  int reserved_224[3];
  unsigned char unknown_230;
  char reserved_231[119];
  AnimatedModel *animated_model;
  int reserved_2ac[6];
  unsigned char unknown_2c4;
  char reserved_2c5[1];
  short unknown_2c6;
};

struct LastWeapon {
  int reserved_0[2];
};

struct Shot {
  char reserved_0[87];
  unsigned char unknown_57;
};

struct PlayerView15 {
  int reserved_0[131];
  Block137 *unknown_20c;
  Block138 *unknown_210;
  Block139 *unknown_214;
  int reserved_218;
  int weapon;
  int next_plasmid;
  char reserved_224[9];
  unsigned char next_plasmid_2;
  unsigned char unknown_22e;
  unsigned char unknown_22f;
  unsigned char mode;
  char reserved_231[48];
  signed char pickup_slot;
  char reserved_262[54];
  int unknown_298;
  int reserved_29c;
  int unknown_2a0;
  short unknown_2a4;
  char reserved_2a6[2];
};

struct PlayerView16 {
  int reserved_0[135];
  PlayerView16 *player_view;
  PlayerView16 *player_view_2;
  int reserved_224[33];
  int *unknown_2a8;
};

struct PlayerView {
  int reserved_0[21];
  int unknown_54;
  int reserved_58[90];
  Player *player;
  int reserved_1c4[22];
  int next_weapon;
  int next_plasmid;
  char reserved_224[9];
  signed char unknown_22d;
  char reserved_22e[2];
  unsigned char unknown_230;
  char reserved_231[35];
  Block27 *unknown_254;
  int reserved_258[24];
  Camera *camera;
  int reserved_2bc[3];
  Block28 *unknown_2c8;
  int reserved_2cc[90];
  Block142 *unknown_434;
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

struct PlayerView20 {
  int reserved_0[141];
  int held_target;
  UseTarget *use_target;
};

struct UseTarget {
  int reserved_0;
  unsigned char unknown_4;
  char reserved_5[111];
  int unknown_74;
  int unknown_78;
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

struct Block38 {
  char reserved_0[86];
  unsigned char unknown_56;
};

struct BalanceValues {
  char reserved_0[5];
  unsigned char unknown_5;
  unsigned char unknown_6;
  unsigned char unknown_7;
  unsigned char unknown_8;
  unsigned char unknown_9;
  unsigned char unknown_a;
  unsigned char unknown_b;
  unsigned char unknown_c;
  unsigned char unknown_d;
  unsigned char unknown_e;
  char reserved_f[1];
  unsigned char unknown_10;
  char reserved_11[3];
  unsigned char thuggish_stunned_damage_multiplier;
  unsigned char thuggish_melee_damage;
  char reserved_16[4];
  unsigned char unknown_1a;
  unsigned char unknown_1b;
  unsigned char unknown_1c;
  unsigned char unknown_1d;
  unsigned char unknown_1e;
  unsigned char unknown_1f;
  unsigned char unknown_20;
  unsigned char unknown_21;
  unsigned char unknown_22;
  unsigned char unknown_23;
  char reserved_24[1];
  unsigned char unknown_25;
  char reserved_26[3];
  unsigned char stunned_damage_multiplier;
  unsigned char splicer_pistol_damage;
  unsigned char splicer_machine_gun_damage;
  char reserved_2c[3];
  unsigned char unknown_2f;
  unsigned char unknown_30;
  unsigned char unknown_31;
  unsigned char unknown_32;
  unsigned char unknown_33;
  unsigned char unknown_34;
  unsigned char unknown_35;
  unsigned char unknown_36;
  unsigned char unknown_37;
  unsigned char unknown_38;
  char reserved_39[1];
  unsigned char unknown_3a;
  char reserved_3b[3];
  unsigned char unknown_3e;
  unsigned char unknown_3f;
  int reserved_40;
  unsigned char unknown_44;
  unsigned char unknown_45;
  unsigned char unknown_46;
  unsigned char unknown_47;
  unsigned char unknown_48;
  unsigned char unknown_49;
  unsigned char unknown_4a;
  unsigned char unknown_4b;
  unsigned char unknown_4c;
  unsigned char unknown_4d;
  char reserved_4e[5];
  unsigned char big_daddy_stunned_damage_multiplier;
  char reserved_54[2];
  unsigned char big_daddy_gun_damage;
  unsigned char big_daddy_projectile_damage;
  char reserved_58[1];
  unsigned char unknown_59;
  unsigned char unknown_5a;
  unsigned char unknown_5b;
  unsigned char unknown_5c;
  unsigned char unknown_5d;
  unsigned char unknown_5e;
  unsigned char unknown_5f;
  unsigned char unknown_60;
  unsigned char unknown_61;
  unsigned char unknown_62;
  char reserved_63[1];
  unsigned char unknown_64;
  char reserved_65[4];
  unsigned char unknown_69;
  char reserved_6a[4];
  unsigned char unknown_6e;
  unsigned char unknown_6f;
  unsigned char unknown_70;
  unsigned char unknown_71;
  unsigned char unknown_72;
  unsigned char unknown_73;
  unsigned char unknown_74;
  unsigned char unknown_75;
  unsigned char unknown_76;
  unsigned char unknown_77;
  char reserved_78[6];
  unsigned char unknown_7e;
  char reserved_7f[4];
  unsigned char unknown_83;
  unsigned char unknown_84;
  unsigned char unknown_85;
  unsigned char unknown_86;
  unsigned char unknown_87;
  unsigned char unknown_88;
  unsigned char unknown_89;
  unsigned char unknown_8a;
  unsigned char unknown_8b;
  unsigned char unknown_8c;
  char reserved_8d[1];
  unsigned char unknown_8e;
  char reserved_8f[9];
  unsigned char unknown_98;
  unsigned char unknown_99;
  unsigned char unknown_9a;
  unsigned char unknown_9b;
  unsigned char unknown_9c;
  unsigned char unknown_9d;
  unsigned char unknown_9e;
  unsigned char unknown_9f;
  unsigned char unknown_a0;
  unsigned char unknown_a1;
  char reserved_a2[1];
  unsigned char unknown_a3;
  char reserved_a4[3];
  unsigned char steinman_stunned_damage_multiplier;
  unsigned char steinman_gun_damage;
  char reserved_a9[4];
  unsigned char unknown_ad;
  unsigned char unknown_ae;
  unsigned char unknown_af;
  unsigned char unknown_b0;
  unsigned char unknown_b1;
  unsigned char unknown_b2;
  unsigned char unknown_b3;
  unsigned char unknown_b4;
  unsigned char unknown_b5;
  unsigned char unknown_b6;
  char reserved_b7[1];
  unsigned char unknown_b8;
  char reserved_b9[3];
  unsigned char unknown_bc;
  unsigned char unknown_bd;
  char reserved_be[4];
  unsigned char max_health;
  unsigned char max_health_upgraded;
  signed char max_first_aid_kits;
  unsigned char max_eve;
  unsigned char max_eve_upgraded;
  signed char max_eve_hypos;
  int reserved_c8;
  signed char unknown_cc;
  signed char unknown_cd;
  unsigned char unknown_ce;
  unsigned char unknown_cf;
  unsigned char unknown_d0;
  char reserved_d1[1];
  unsigned char unknown_d2;
  unsigned char unknown_d3;
  unsigned char unknown_d4;
  unsigned char shock_tonic_damage;
  unsigned char unknown_d6;
  char reserved_d7[1];
  unsigned char unknown_d8;
  unsigned char unknown_d9;
  signed char unknown_da;
  signed char unknown_db;
  unsigned char unknown_dc;
  char reserved_dd[1];
  unsigned char harvest_adam;
  unsigned char rescue_adam;
  char reserved_e0[1];
  unsigned char unknown_e1;
  unsigned char unknown_e2;
  unsigned char unknown_e3;
  unsigned char unknown_e4;
  unsigned char large_hypo_amount;
  unsigned char small_hypo_amount;
  unsigned char meal_health_amount;
  unsigned char meal_eve_amount;
  unsigned char drink_health_amount;
  unsigned char medium_hypo_amount;
  char reserved_eb[1];
  unsigned char pistol_ammo_pickup;
  unsigned char pistol_ammo_max;
  unsigned char pistol_special_ammo_max;
  unsigned char pistol_piercing_ammo_max;
  signed char unknown_f0;
  unsigned char machine_gun_ammo_pickup;
  unsigned char machine_gun_ammo_max;
  unsigned char max_machine_gun_ammo_3;
  unsigned char max_machine_gun_ammo_2;
  signed char unknown_f5;
  unsigned char shotgun_ammo_pickup;
  unsigned char shotgun_ammo_max;
  unsigned char shotgun_second_ammo_max;
  unsigned char shotgun_third_ammo_max;
  signed char unknown_fa;
  unsigned char grenade_ammo_pickup;
  unsigned char grenade_ammo_max;
  signed char grenade_clip_size;
  unsigned char plasmid_eve_cost;
  char reserved_ff[1];
  signed char unknown_100;
  char reserved_101[1];
  signed char dialog_rumble;
  unsigned char hazard_damage;
};

struct Plasmid {
  int unknown_0;
  char pad_4[82];
  unsigned char is_owned;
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

struct Block137 {
  char reserved_0[86];
  unsigned char unknown_56;
};

struct Block138 {
  char reserved_0[86];
  unsigned char unknown_56;
};

struct Block139 {
  char reserved_0[86];
  unsigned char unknown_56;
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

struct PlayerView22 {
  int reserved_0[2];
  short eve_hypos;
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

extern const char State_methods[];
extern const char StateMachine_methods[];
extern const char Player_methods[];
extern const char table_18[];
extern const char empty_text3[];

Player *Player_Create(Player *, char *);
void Player_CreateArsenal(Player *);
void Player_CreateAttachments(Player *);
void Player_CreateCamera(Player *);
int Player_CreateHands(Player *);
int Player_CreateStateMachine(Player *);
LevelView *Player_AddEve(PlayerView5 *, int);
void Player_AlignViewToFloor(Player *, int);
int Player_ApplyVelocity(Player *);
CameraNode *Player_AutoAim(Player *);
WeaponSlot **Player_CanStandUp(Player *);
int Player_ChangeHealth(PlayerView4 *, int, int);
int Player_CheckDeathCamera(Player *);
void Player_CheckNewAmmoTips(Player *);
void Player_ClampEve(PlayerView10 *);
void Player_ClampHealth(PlayerView4 *);
int Player_CollideWithEntity(Player *, EventSender *);
void Player_CycleCameraView(Player *);
void Player_CycleWeapons(Player *);
int Player_EnterAttackState(Player *);
Enemy *Player_EnterGrenadeMode(PlayerView11 *);
int Player_EnterIdleState(Player *);
int Player_FindAimTarget(Player *, int);
int Player_FinishSwitchWeapon(PlayerView14 *);
int Player_HandleInput(Player *);
int Player_HandleMessage(Player *, Message6 *, int);
int Player_HandleWindowInput(PlayerView *);
int Player_IsFacingTarget(PlayerView3 *, Target2 *);
int Player_LeaveReloadState(Player *);
void Player_LoadHandAnimations(Player *);
int Player_OnWeaponHidden(PlayerView15 *);
PlayerView16 *Player_PlaceHandModel(PlayerView16 *, int);
int Player_PlayDefaultAnimation(Player *);
void Player_PlayHandAnimation(Player *, Enemy *, int);
int Player_PlayWalkAnimation(Player *);
int Player_Render(Player *);
int Player_Reset(Player *);
Arms *Player_SelectPlasmid(Arms *, int, unsigned int);
int Player_SetUseTarget(PlayerView20 *, int, UseTarget *);
int Player_StartAttackAnimation(Player *);
int Player_StartGrab(Player *);
int Player_StartLowering(Entity *, Entity *);
int Player_StartRaising(Entity *);
PlayerView9 *Player_StartVoiceLine(PlayerView9 *, int, int);
void Player_StopVoiceLine(PlayerView8 *);
Enemy *Player_SwitchToWeapon(PlayerView13 *);
int Player_TakeEveHypo(PlayerView22 *);
int Player_TakeMedKit(PlayerView5 *);
int Player_TickAttackCooldown(PlayerView12 *);
void Player_UnwindWeaponCycle(Player *);
int Player_Update(Player *);
int Player_UpdateAttack(Player *);
char *Player_UpdateCameraAxes(Player *);
int Player_UpdateDeath(Player *);
void Player_UpdateFloorHeight(Player *);
Player *Player_UpdateGrab(Player *);
void Player_UpdateHitAngle(Player *, EventSender *, int);
int Player_UpdateIdleState(Player *);
CameraNode *Player_UpdateLooking(Player *);
int Player_UpdateMovement(Player *);
int Player_UpdatePendingTip(Player *);
void Player_UpdateViewShake(Player *);
void Player_UpdateViewSlope(Player *);
void Player_UpdateWalking(Player *);
void Player_UpdateWeapons(Player *);
int Player_UseEveHypo(int *);
int Player_UseMedKit(int *);
int Player_WaitForAnimationEnd(Player *);
Quad *Player_Destroy(Player *, int);
int Inventory_AddAdam(Inventory *, int);
int Inventory_AddDollars(Inventory *, int);
int Inventory_AddEveHypo(Inventory *);
int Inventory_AddFirstAidKit(Inventory *);
int Inventory_IsOutOfEve(Inventory *);
int Inventory_SpendDollars(Inventory *, int);
void PlayerStats_ApplyUpgrades(Stats *);
int PlayerStats_Get(int, unsigned int);
int Item_Spend(Item *, int, int);

#endif
