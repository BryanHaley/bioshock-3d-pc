#ifndef LEVEL_LOADER_H
#define LEVEL_LOADER_H

#include "common.h"
#include "collision.h"
#include "lists.h"
#include "text_file.h"

struct LevelPoints {
  int methods;
  int kind;
  Vec3List vec3_list;
};

struct Point4 {
  int reserved_0[174];
  int unknown_2b8;
  int unknown_2bc;
};

struct Enemy7 {
  int reserved_0[37];
  char *unknown_94;
  int reserved_98[30];
  int unknown_110;
  int reserved_114;
  int unknown_118;
  int unknown_11c;
  int reserved_120;
  int unknown_124;
};

struct EntityView5 {
  int reserved_0;
  unsigned char type;
  char reserved_5[3];
};

struct EntityPosition {
  int reserved_0[26];
  Vec3 *position;
};

struct AnyData {
  unsigned char unknown_0;
  unsigned char unknown_1;
  unsigned char unknown_2;
  unsigned char unknown_3;
  Block35 *unknown_4;
  AnyData *angle_x;
  AnyData *angle_x_2;
  int reserved_10[21];
  int unknown_64;
  Block36 *unknown_68;
};

struct CheckEntry {
  TriggerAction *action;
};

struct Attack {
  int reserved_0[83];
  short unknown_14c;
  short unknown_14e;
  short unknown_150;
  short unknown_152;
  int reserved_154[59];
  short unknown_240;
  short unknown_242;
  short unknown_244;
  short unknown_246;
};

struct Actors {
  int reserved_0[15];
  int prop_flag;
  int reserved_40[67];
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
  int unknown_164;
  int reserved_168[4];
  short unknown_178;
  char reserved_17a[2];
  unsigned char unknown_17c;
  char reserved_17d[171];
  int *unknown_228;
  char reserved_22c[22];
  short first_attack_kind;
  char reserved_244[6];
  unsigned short unknown_24a;
  char reserved_24c[6];
  unsigned short unknown_252;
  int reserved_254;
  int unknown_258;
  int unknown_25c;
  int unknown_260;
  int unknown_264;
  int reserved_268;
  short unknown_26c;
  char reserved_26e[174];
  Model *model;
};

struct Machine2 {
  int reserved_0[31];
  int unknown_7c;
  int reserved_80[47];
  int zero;
  int reserved_140[25];
  char unknown_1a4[204];
  int *unknown_270;
  int reserved_274[69];
  unsigned char unknown_388;
  char reserved_389[3];
};

struct Splicer19 {
  int reserved_0[26];
  Vec3 *offset;
  int reserved_6c[4];
  int unknown_7c;
  int reserved_80[4];
  char *unknown_90;
  int reserved_94[75];
  Vec3 *offset_2;
  int reserved_1c4[25];
  AnimatedModel *animated_model;
  char reserved_22c[22];
  short first_attack_kind;
  char reserved_244[6];
  unsigned short unknown_24a;
  char reserved_24c[6];
  unsigned short unknown_252;
  int reserved_254;
  int unknown_258;
  int unknown_25c;
  int unknown_260;
  int unknown_264;
  int reserved_268;
  short unknown_26c;
  char reserved_26e[202];
  char unknown_338[1];
  char reserved_339[3];
};

struct Enemy13 {
  int reserved_0[79];
  int unknown_13c;
  int reserved_140[74];
  int unknown_268;
  int reserved_26c[31];
  short kind;
  char reserved_2ea[46];
  short kind_2;
  char reserved_31a[118];
  short kind_3;
  char reserved_392[114];
  unsigned char unknown_404;
  char reserved_405[3];
};

struct RestingFlags {
  int unknown_0;
  int reserved_4[15];
  int unknown_40;
};

struct ActiveFlags {
  int unknown_0;
  int reserved_4[15];
  int unknown_40;
};

struct EndPoint {
  AnyData *angle_x;
  AnyData *angle_x_2;
  int low_z;
};

struct Bot7 {
  int reserved_0[36];
  char *unknown_90;
  int reserved_94[43];
  int *unknown_140;
  int reserved_144[18];
  char unknown_18c[204];
  short unknown_258;
  short unknown_25a;
  short unknown_25c;
  char reserved_25e[314];
  Vec3 offset;
};

struct Camera15 {
  int reserved_0[36];
  char *unknown_90;
  int reserved_94[43];
  int *unknown_140;
  int reserved_144[69];
  short unknown_258;
  short unknown_25a;
  short unknown_25c;
  char reserved_25e[2];
  BoundingBox coder;
};

struct Attack2 {
  int reserved_0[201];
  short unknown_324;
  short unknown_326;
  short unknown_328;
  short unknown_32a;
};

struct Splicer20 {
  int reserved_0[31];
  int unknown_7c;
  int reserved_80[4];
  char *unknown_90;
  int reserved_94[75];
  Vec3 *offset;
  int reserved_1c4[25];
  int *unknown_228;
  char reserved_22c[22];
  short first_attack_kind;
  char reserved_244[6];
  unsigned short unknown_24a;
  char reserved_24c[6];
  unsigned short unknown_252;
  int reserved_254;
  int unknown_258;
  int unknown_25c;
  int unknown_260;
  int unknown_264;
  int reserved_268;
  short unknown_26c;
  char reserved_26e[306];
  char unknown_3a0[1];
  char reserved_3a1[3];
};

struct Attack3 {
  int reserved_0[201];
  short unknown_324;
  short attack_kind;
  short unknown_328;
  short unknown_32a;
};

struct Point7 {
  AnyData *angle_x;
  AnyData *angle_x_2;
  int far_z;
  int unknown_c;
};

struct Block36 {
  int reserved_0[36];
  short unknown_90;
  char reserved_92[82];
  short item_count;
};

struct LevelLoader {
  Sector **sectors;
  unsigned char unknown_4;
  char reserved_5[30];
  char steinman_scene_file[30];
  char jonny_scene_file[30];
  char theater_scene_file[30];
  char tenenbaum_scene_file[30];
  char little_sister_poke_scene_file[30];
  char atlas_walk_scene_file[30];
  char debris_fall_scene_file[91];
  short object_count;
  short sector_count;
  short loaded_sector_count;
  short loaded_path_count;
  short path_count;
  short load_stage;
  short loaded_object_count;
  char level_name[100];
  TextFile file;
  int reserved_2d4[38];
  short unknown_36c;
  char reserved_36e[2];
};

struct Steps2 {
  int reserved_0;
};

struct Block162 {
  MethodOffsets *methods;
};

struct Enemy16 {
  char reserved_0[442];
  short unknown_1ba;
  int reserved_1bc[2];
  short unknown_1c4;
};

extern const char LevelPoints_methods[];
extern const char item_delimiter[];
extern const char table_54[];
extern const char path_separator[];
extern const char table_55[];
extern const char actor_marker[];
extern const char end_marker[];

LevelLoader *LevelLoader_Create(LevelLoader *);
void LevelLoader_AddBathysphereDoor(LevelLoader *);
int LevelLoader_CopyLevelName(LevelLoader *, char *);
int LevelLoader_GetSceneFileName(LevelLoader *, int);
void LevelLoader_LoadCutscene(LevelLoader *, Model *);
int LevelLoader_LoadObjects(LevelLoader *, char *);
void LevelLoader_LoadSectorValues(LevelLoader *, char *);
void LevelLoader_ReadBigDaddy(LevelLoader *, BigDaddy *);
void LevelLoader_ReadDoor(LevelLoader *, Door *);
void LevelLoader_ReadGeneMachine(LevelLoader *, Machine2 *);
void LevelLoader_ReadLeadheadSplicer(LevelLoader *, Splicer19 *);
void LevelLoader_ReadLevelName(LevelLoader *);
void LevelLoader_ReadLittleSister(LevelLoader *, LittleSister *);
void LevelLoader_ReadLock(LevelLoader *, Lock *);
void LevelLoader_ReadNitroSplicer(LevelLoader *, Splicer *);
void LevelLoader_ReadOilSlick(LevelLoader *, OilSlick *);
void LevelLoader_ReadPathEntry(LevelLoader *, Path *);
void LevelLoader_ReadPlayer(LevelLoader *);
void LevelLoader_ReadPortals(LevelLoader *);
void LevelLoader_ReadProp(LevelLoader *, Entity *);
int LevelLoader_ReadSector(LevelLoader *);
void LevelLoader_ReadSecurityBot(LevelLoader *, Bot7 *);
void LevelLoader_ReadSecurityCamera(LevelLoader *, Camera15 *);
void LevelLoader_ReadThuggishSplicer(LevelLoader *, Splicer20 *);
void LevelLoader_ReadTrigger(LevelLoader *, TriggerZone *);
void LevelLoader_ReadTurret(LevelLoader *, Turret *);
void LevelLoader_ReadVendingMachine(LevelLoader *, VendingMachine *);
void LevelLoader_ReadWater(LevelLoader *, Water *);
int LevelLoader_SetLevelName(LevelLoader *, char *);
void LevelLoader_SkipRecord(LevelLoader *);
AnyData *LevelLoader_Destroy(LevelLoader *, int);
LevelPoints *LevelPoints_Create(LevelPoints *, int);
int LevelPoints_Add(LevelPoints *, Vec3 *);
int LevelPoints_Load(LevelPoints *);
int LevelPoints_Destroy(LevelPoints *, int);

#endif
