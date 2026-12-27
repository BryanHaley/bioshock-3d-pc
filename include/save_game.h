#ifndef SAVE_GAME_H
#define SAVE_GAME_H

#include "common.h"
#include "collision.h"

struct Spot {
  int reserved_0[3];
  Vec3 offset;
  BoundingBox coder;
};

struct SaveGame {
  int *files;
  int file;
  int reserved_8;
  short unknown_c;
  short splicer_count;
  short big_daddy_count;
  short little_sister_count;
  short steinman_count;
  short leadhead_count;
  short nitro_count;
  short trigger_count;
  short door_count;
  short prop_count;
  short bot_count;
  short turret_count;
  short camera_count;
  short lock_count;
  short gene_machine_count;
  short vending_machine_count;
  char splicer_record[100];
  Vec3 offset;
  int unknown_9c;
  int unknown_a0;
  int unknown_a4;
  int unknown_a8;
  short unknown_ac;
  char reserved_ae[2];
  int unknown_b0;
  int unknown_b4;
  char big_daddy_record[100];
  Vec3 offset_2;
  int unknown_128;
  int unknown_12c;
  int unknown_130;
  int unknown_134;
  short unknown_138;
  char reserved_13a[2];
  char sister_record[100];
  Vec3 offset_3;
  int unknown_1ac;
  int unknown_1b0;
  int unknown_1b4;
  signed char unknown_1b8;
  char reserved_1b9[3];
  char steinman_record[100];
  Vec3 offset_4;
  int unknown_22c;
  int unknown_230;
  int unknown_234;
  int unknown_238;
  short unknown_23c;
  char reserved_23e[2];
  int unknown_240;
  char leadhead_record[100];
  Vec3 offset_5;
  int unknown_2b4;
  int unknown_2b8;
  int unknown_2bc;
  int unknown_2c0;
  short unknown_2c4;
  char reserved_2c6[2];
  char nitro_record[100];
  Vec3 offset_6;
  int unknown_338;
  int unknown_33c;
  int unknown_340;
  int unknown_344;
  short unknown_348;
  char reserved_34a[2];
  char trigger_record[100];
  int unknown_3b0;
  int has_item;
  char door_record[100];
  int unknown_41c;
  int unknown_420;
  char prop_record[100];
  int unknown_488;
  int unknown_48c;
  int unknown_490;
  int unknown_494;
  int unknown_498;
  int unknown_49c;
  char bot_record[100];
  char unknown_504[100];
  Vec3 offset_7;
  int unknown_574;
  int unknown_578;
  int unknown_57c;
  int unknown_580;
  char reserved_584[6];
  short unknown_58a;
  short unknown_58c;
  char reserved_58e[2];
  int unknown_590;
  int unknown_594;
  int unknown_598;
  int reserved_59c;
  int unknown_5a0;
  int unknown_5a4;
  signed char unknown_5a8;
  char reserved_5a9[3];
  int unknown_5ac;
  char turret_record[100];
  char unknown_614[100];
  int unknown_678;
  int unknown_67c;
  int unknown_680;
  char reserved_684[2];
  short unknown_686;
  short unknown_688;
  char reserved_68a[2];
  int unknown_68c;
  int unknown_690;
  int unknown_694;
  int reserved_698;
  signed char unknown_69c;
  char reserved_69d[3];
  int unknown_6a0;
  char camera_record[100];
  char unknown_708[100];
  int unknown_76c;
  int unknown_770;
  int unknown_774;
  char reserved_778[2];
  short unknown_77a;
  short unknown_77c;
  char reserved_77e[2];
  int unknown_780;
  int unknown_784;
  int unknown_788;
  int reserved_78c;
  int unknown_790;
  int unknown_794;
  signed char unknown_798;
  char reserved_799[3];
  int unknown_79c;
  char lock_record[100];
  int unknown_804;
  char gene_machine_record[100];
  int unknown_86c;
  int unknown_870;
  int unknown_874;
  int unknown_878;
  char vending_machine_record[100];
  signed char unknown_8e0;
  char reserved_8e1[11];
  signed char unknown_8ec;
  char unknown_8ed[50];
  char unknown_91f[53];
  Vec3 offset_8;
  int unknown_960;
  int unknown_964;
  int unknown_968;
  short level_number;
  short unknown_96e;
  short unknown_970;
  short dollars;
  short unknown_974;
  char reserved_976[2];
  int unknown_978;
  short unknown_97c;
  char reserved_97e[2];
  int unknown_980;
  short unknown_984;
  unsigned short unknown_986;
  unsigned short unknown_988;
  unsigned short unknown_98a;
  short unknown_98c;
  unsigned short unknown_98e;
  unsigned short unknown_990;
  short unknown_992;
  short unknown_994;
  short unknown_996;
  unsigned short unknown_998;
  unsigned short unknown_99a;
  char reserved_99c[2];
  unsigned short unknown_99e;
  unsigned short unknown_9a0;
  unsigned short unknown_9a2;
  unsigned short unknown_9a4;
  short unknown_9a6;
  short unknown_9a8;
  short unknown_9aa;
  unsigned char unknown_9ac;
  unsigned char unknown_9ad;
  signed char unknown_9ae;
  signed char unknown_9af;
  signed char unknown_9b0;
  signed char weapon_kind;
  char reserved_9b2[2];
  int unknown_9b4;
  signed char unknown_9b8;
  char reserved_9b9[1];
  short unknown_9ba;
  unsigned short unknown_9bc;
  unsigned short unknown_9be;
  unsigned short unknown_9c0;
  unsigned short unknown_9c2;
  int reserved_9c4[3];
  unsigned short unknown_9d0;
  unsigned short unknown_9d2;
  unsigned short unknown_9d4;
  char reserved_9d6[2];
  char unknown_9d8[500];
  short first_goal_count;
  char reserved_bce[60];
  short second_goal_count;
  int reserved_c0c[5];
  signed char unknown_c20;
  char reserved_c21[1];
  short unknown_c22;
  short first_owned;
  char reserved_c26[46];
  short second_owned;
  char reserved_c56[46];
  short third_owned;
  char reserved_c86[46];
  unsigned short unknown_cb4;
  char reserved_cb6[46];
  signed char unknown_ce4;
  signed char unknown_ce5;
  signed char unknown_ce6;
  signed char unknown_ce7;
  signed char unknown_ce8;
  signed char unknown_ce9;
  char reserved_cea[2];
  int unknown_cec;
  char unknown_cf0[52];
  LevelView *level_view;
  int unknown_d28;
  char reserved_d2c[5];
  signed char unknown_d31;
  char reserved_d32[2];
  Vec3 offset_9;
  Vec3 offset_10;
  int reserved_d4c[24];
  int unknown_dac;
  int unknown_db0;
  int unknown_db4;
  int unknown_db8;
  int unknown_dbc;
  int unknown_dc0;
  int unknown_dc4;
  int reserved_dc8[60];
  short unknown_eb8;
  char reserved_eba[2];
  int unknown_ebc;
  int unknown_ec0;
  int unknown_ec4;
  int unknown_ec8;
  int unknown_ecc;
  int unknown_ed0;
  int unknown_ed4;
  int unknown_ed8;
  int reserved_edc;
  short unknown_ee0;
  char reserved_ee2[2];
  int unknown_ee4;
  short route_index;
  signed char route_id;
  char reserved_eeb[101];
  short volume;
  char reserved_f52[2];
};

struct Owner3 {
  int reserved_0;
  int *files;
  int unknown_8;
};

struct Owner5 {
  int reserved_0;
  int *files;
  int unknown_8;
};

struct Arrow {
  char pad_0[128];
  short unknown_80;
};

struct UpgradeRecord {
  char reserved_0[3530];
  short unknown_dca;
  short unknown_dcc;
  char reserved_dce[6];
  int unknown_dd4;
};

struct Date {
  char pad_0[6];
  unsigned short unknown_6;
  unsigned short unknown_8;
  unsigned short seconds;
  char pad_c[4];
  int unknown_10;
};

struct Camera14 {
  int reserved_0[29];
  int unknown_74;
  int unknown_78;
  int unknown_7c;
  int reserved_80;
  int unknown_84;
  char reserved_88[193];
  unsigned char unknown_149;
  char reserved_14a[6];
  short unknown_150;
  char reserved_152[2];
  int unknown_154;
  int reserved_158[61];
  signed char unknown_24c;
  char reserved_24d[139];
  int *unknown_2d8;
  int reserved_2dc[3];
  int unknown_2e8;
  int reserved_2ec[43];
  int unknown_398;
  int unknown_39c;
  int unknown_3a0;
};

struct Prop3 {
  int reserved_0[29];
  int unknown_74;
  int reserved_78;
  int unknown_7c;
  int reserved_80[57];
  int unknown_164;
  int reserved_168[40];
  int unknown_208;
  int unknown_20c;
  int reserved_210[32];
  int unknown_290;
};

struct TriggerCopy {
  int reserved_0[29];
  int unknown_74;
  int reserved_78[1077];
  int has_item;
};

struct NitroSplicer2 {
  int reserved_0[29];
  int unknown_74;
  int unknown_78;
  int unknown_7c;
  int reserved_80[118];
  int unknown_258;
  int reserved_25c[33];
  short unknown_2e0;
  char reserved_2e2[2];
};

struct LeadheadSplicer2 {
  int reserved_0[29];
  int unknown_74;
  int unknown_78;
  int unknown_7c;
  int reserved_80[118];
  int unknown_258;
  int reserved_25c[27];
  short unknown_2c8;
  char reserved_2ca[2];
};

struct Steinman2 {
  int reserved_0[29];
  int unknown_74;
  int unknown_78;
  int unknown_7c;
  int reserved_80[57];
  int unknown_164;
  int reserved_168[32];
  short unknown_1e8;
  char reserved_1ea[50];
  int unknown_21c;
};

struct BigDaddy7 {
  int reserved_0[29];
  int unknown_74;
  int unknown_78;
  int unknown_7c;
  int reserved_80[118];
  int unknown_258;
  int reserved_25c[42];
  short unknown_304;
  char reserved_306[2];
};

struct Splicer2 {
  int reserved_0[29];
  int unknown_74;
  int unknown_78;
  int unknown_7c;
  int reserved_80[118];
  int unknown_258;
  int reserved_25c[35];
  short unknown_2e8;
  char reserved_2ea[178];
  int unknown_39c;
  int reserved_3a0[26];
  int unknown_408;
};

struct Block50 {
  int reserved_0[2];
  int *unknown_8;
};

struct TonicList {
  char reserved_0[2];
  short level_value;
  short max_value;
  char reserved_6[2];
  short *tonic_id;
};

struct EntitySlot {
  Entity *entity;
};

struct FormatFunction {
  unsigned char unknown_0;
  char pad_1[3];
  Entity *unknown_4;
};

struct PlayerData {
  int reserved_0[46];
  short unknown_b8;
  char reserved_ba[48];
};

struct PasswordBits {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int old_word;
  int packed;
};

struct BlankRecord {
  int reserved_0[777];
  short unknown_c24;
  short unknown_c26;
  short owned_tonic_count;
  short extra_slots;
  short unknown_c2c;
  char reserved_c2e[18];
  short unknown_c40;
};

struct Save {
  int *file_manager;
  int unknown_4;
  char reserved_8[2406];
  short unknown_96e;
  short unknown_970;
  short unknown_972;
  int reserved_974;
  int unknown_978;
  short unknown_97c;
  char reserved_97e[6];
  short unknown_984;
  short unknown_986;
  short unknown_988;
  short unknown_98a;
  short unknown_98c;
  char reserved_98e[2];
  short unknown_990;
  short unknown_992;
  short unknown_994;
  short unknown_996;
  short unknown_998;
  char reserved_99a[8];
  short unknown_9a2;
  char reserved_9a4[22];
  short unknown_9ba;
  short unknown_9bc;
  short unknown_9be;
  short unknown_9c0;
  short unknown_9c2;
  int reserved_9c4[3];
  short unknown_9d0;
  short unknown_9d2;
  short unknown_9d4;
  char reserved_9d6[782];
  unsigned char unknown_ce4;
  unsigned char unknown_ce5;
  unsigned char unknown_ce6;
  char reserved_ce7[101];
  BoundingBox coder;
};

struct Packed {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  char pad_10[4];
};

extern const int empty_char_text;
extern const char empty_password[];
extern const char first_password_symbol[];
extern const char second_password_symbol[];
extern const char line_break_text[];
extern const char blank_password[];

Save *SaveGame_Create(Save *);
void SaveGame_CreateFile(SaveGame *);
void SaveGame_DecodePassword(Save *);
int SaveGame_HasFreeSpace(Game6 *, unsigned int);
int SaveGame_LoadSettings(SaveGame *);
void SaveGame_MakePassword(SaveGame *, PlayerData *);
void SaveGame_PrepareFile(SaveGame *);
void SaveGame_Write(SaveGame *, int);
void SaveGame_WritePlayer(SaveGame *, int);
Quad *SaveGame_Destroy(int, int);
int Options_Load(Owner3 *);
int Options_Save(Owner5 *);
void EncodePasswordChar(unsigned int, char *);
void LoadSavedPlayer(LevelView2 *);
int Password_DecodeChar(unsigned int);
void SaveData_Load(Save *);
void SaveSlot_Create(Slot2 *);

#endif
