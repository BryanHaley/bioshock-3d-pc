#ifndef LEVEL_LOADER_H
#define LEVEL_LOADER_H

#include "common.h"
#include "lists.h"
#include "text_file.h"

class LevelPoints {
public:
  LevelPoints(int kind);
  virtual ~LevelPoints();
#ifdef PC
  virtual int Method1() { return 0; }
#else
  virtual int Method1();
#endif

  int Add(Vec3 *point);
  int Load();

  int kind;
  PointList vec3_list;
};

struct Point4 {
  int reserved_0[174];
  int unknown_2b8;
  int unknown_2bc;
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

struct Attack2 {
  int reserved_0[201];
  short unknown_324;
  short unknown_326;
  short unknown_328;
  short unknown_32a;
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

class LevelLoader {
public:
  LevelLoader();
  ~LevelLoader();

  void AddBathysphereDoor();
  int CopyLevelName(char *output);
  int GetSceneFileName(int scene);
  void LoadCutscene(PlayingScreen *cutscene);
  int LoadObjects(char *file_name);
  void LoadSectorValues(char *file_name);
  void ReadBigDaddy(BigDaddy *big_daddy);
  void ReadDoor(Entity *door);
  void ReadGeneMachine(GeneMachine *machine);
  void ReadLeadheadSplicer(Entity *splicer);
  void ReadLevelName();
  void ReadLittleSister(LittleSister *sister);
  void ReadLock(Entity *lock);
  void ReadNitroSplicer(Entity *splicer);
  void ReadOilSlick(OilSlick *slick);
  void ReadPathEntry(Path *path);
  void ReadPlayer();
  void ReadPortals();
  void ReadProp(Entity *prop);
  int ReadSector();
  void ReadSecurityBot(Entity *bot);
  void ReadSecurityCamera(Entity *camera);
  void ReadThuggishSplicer(Entity *splicer);
  void ReadTrigger(TriggerZone *trigger);
  void ReadTurret(Entity *turret);
  void ReadVendingMachine(VendingMachine *machine);
  void ReadWater(Water *water);
  int SetLevelName(char *name);
  void SkipRecord();

  Sector **sectors;
  unsigned char unknown_4;
  char reserved_5[3];
  int reserved_8[6];
  char reserved_20[3];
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
  int reserved_2b4[46];
  short unknown_36c;
  char reserved_36e[2];
  int reserved_370[7];
};

struct Steps2 {
  int reserved_0;
};

struct Block162 {
  MethodOffsets *methods;
};

#ifndef PC
extern const char LevelPoints_methods[];
extern const char item_delimiter[];
extern const char table_54[];
extern const char path_separator[];
extern const char table_55[];
extern const char actor_marker[];
extern const char end_marker[];
#endif

#endif
