// Reads a level's text files and creates what they describe.

#include "bioshock.h"

LevelLoader *LevelLoader_Create(LevelLoader *loader) {
  if (loader == NULL) {
    loader = (LevelLoader *)operator_new(908);
    if (loader == NULL) {
      loader = NULL;
      return loader;
    }
  }
  TextFile_Create(&loader->file);
  Array_Construct((int)&loader->file.column_tiles_2, (int)&loader->unknown_36c, 12, (int)Vec3_Create);
  loader->load_stage = 0;
  SPRINTF(loader->steinman_scene_file, "steinmancutscene.lvl");
  SPRINTF(loader->jonny_scene_file, "jonnycutscene.lvl");
  SPRINTF(loader->theater_scene_file, "theatercutscene.lvl");
  SPRINTF(loader->tenenbaum_scene_file, "tenenbaumcutscene.lvl");
  SPRINTF(loader->little_sister_poke_scene_file, "littlesisterpoke.lvl");
  SPRINTF(loader->atlas_walk_scene_file, "atlaswalk.lvl");
  SPRINTF(loader->debris_fall_scene_file, "atlassplicerdebrisfall.lvl");
  loader->unknown_4 = 0;
  return loader;
}

void LevelLoader_AddBathysphereDoor(LevelLoader *loader) {
  Vec3 position;
  Door *door;

  door = Door_Create(NULL, "bathy_door");
  Entity_SetType((EntityView5 *)door, 26);
  door->kind = 9;
  Door_LoadModel(door);
  position.x = 0x1b8eb43;
  position.y = -4114513;
  position.z = -23289069;
  Entity_SetPosition((EntityPosition *)door, &position);
  door->position_x = position.x;
  door->position_y = position.y;
  door->position_z = position.z;
  VCALL(door->model, MODEL_SET_ROTATION)(door->model, 0, 0, 0);
  door->angle_y = NULL;
  door->angle_x_3 = NULL;
  door->angle_z = 0;
  door->is_locked = (LevelView *)1;
}

int LevelLoader_CopyLevelName(LevelLoader *loader, char *output) { return STRCPY(output, loader->level_name); }

int LevelLoader_GetSceneFileName(LevelLoader *loader, int scene) { return (int)loader + scene * 30 + 5; }

// Reads a cutscene: who is in it, where they walk and what happens at each step.
void LevelLoader_LoadCutscene(LevelLoader *loader, Model *cutscene) {
  char text[104];
  Vec3 point;
  AnyData *duration;
  int actor_count;
  int index;
  int step_count;
  int step;
  int step_slot;
  int second_id_index;
  int first_id_index;
  int move_index;
  AnyData *first_value;
  AnyData *second_value;
  Actors *splicer;
  int splicer_skip_count;
  int i;
  int point_count;
  int j;
  unsigned int attack_index;
  Attack *attack;
  unsigned short first_attack_kind;
  signed char is_first_melee;
  Actors *boss;
  int boss_skip_count;
  int k;
  int boss_point_count;
  int m;
  Actors *sister;
  AnyData *daddy_health;
  Actors *daddy;
  int daddy_skip_count;
  int n;
  Actors *tenenbaum;
  int tenenbaum_skip_count;
  int p;
  AnyData *prop_kind;
  Actors *prop;
  int prop_skip_count;
  int q;
  int prop_point_count;
  int prop_point;
  AnyData *tube_kind;
  Actors *tube;
  int tube_skip_count;
  int tube_skip_index;
  int tube_point_count;
  int tube_point;
  int *prop_flag;
  int *tube_flag;

  if (TextFile_Open(&loader->file, cutscene->file_name) == NULL) {
    return;
  }
  loader->file.read_position = 0;
  duration = TextFile_ReadInt(&loader->file);
  AT(int, text, 100) = (int)cutscene + 256;
  cutscene->duration = (int)duration;
  actor_count = (int)TextFile_ReadInt(&loader->file);
  AT(short, AT(int, text, 100), 88) = actor_count;
  index = 0;
  cutscene->actors = (Actors **)operator_new_array((short)actor_count * 4);
  for (; AT(short, AT(int, text, 100), 88) > index; index = (short)(index + 1)) {
    TextFile_ReadString(&loader->file, text, 100);
    if (STRCMP(text, actor_marker) == 0) {
      TextFile_ReadString(&loader->file, text, 100);
      if (STRCMP(text, "SPLICER") == 0) {
        TextFile_ReadString(&loader->file, text, 100);
        first_value = TextFile_ReadInt(&loader->file);
        second_value = TextFile_ReadInt(&loader->file);
        splicer = (Actors *)ThuggishSplicer_Create(NULL, text, 1);
        cutscene->actors[index] = splicer;
        splicer->model = cutscene;
        Splicer_LoadModels((Enemy *)splicer, (short)(int)second_value, (short)(int)first_value);
        splicer->prop_flag = 0;
        point.x = (int)TextFile_ReadInt(&loader->file);
        point.z = -(int)TextFile_ReadInt(&loader->file);
        point.y = (int)TextFile_ReadInt(&loader->file);
        Entity_SetPosition((EntityPosition *)splicer, &point);
        point.x = (int)TextFile_ReadInt(&loader->file);
        point.z = -(int)TextFile_ReadInt(&loader->file);
        point.y = (int)TextFile_ReadInt(&loader->file);
        splicer_skip_count = (int)TextFile_ReadInt(&loader->file);
        for (i = 0; i < (short)splicer_skip_count; i = (short)(i + 1)) {
        }
        point_count = (int)TextFile_ReadInt(&loader->file);
        for (j = 0; j < point_count; j++) {
          point.x = (int)TextFile_ReadInt(&loader->file);
          point.z = -(int)TextFile_ReadInt(&loader->file);
          point.y = (int)TextFile_ReadInt(&loader->file);
          Enemy_AddPatrolPoint((Enemy16 *)splicer, &point);
        }
        TextFile_NextLine(&loader->file);
        TextFile_ReadInt(&loader->file);
        attack_index = 0;
        do {
          attack = (Attack *)((int)splicer + attack_index * 8);
          attack->unknown_240 = (int)TextFile_ReadInt(&loader->file);
          attack->unknown_242 = (int)TextFile_ReadInt(&loader->file);
          attack->unknown_244 = (int)TextFile_ReadInt(&loader->file);
          attack->unknown_246 = (int)TextFile_ReadInt(&loader->file);
          attack_index = (attack_index + 1) & 255;
          splicer->unknown_26c = 0;
        } while (attack_index < 3);
        first_attack_kind = splicer->first_attack_kind;
        if ((first_attack_kind == 1 || first_attack_kind == 0) &&
            (splicer->unknown_24a == 1 || splicer->unknown_24a == 0) &&
            (splicer->unknown_252 == 1 || splicer->unknown_252 == 0)) {
          splicer->unknown_258 = 0;
        } else {
          splicer->unknown_258 = 1;
        }
        is_first_melee = first_attack_kind == 1 || first_attack_kind == 0;
        splicer->unknown_258 = 1;
        if (is_first_melee) {
          splicer->unknown_25c = 1;
        } else {
          splicer->unknown_25c = 0;
        }
        if (splicer->unknown_24a == 1 || splicer->unknown_24a == 0) {
          splicer->unknown_260 = 1;
        } else {
          splicer->unknown_260 = 0;
        }
        if (splicer->unknown_252 == 1 || splicer->unknown_252 == 0) {
          splicer->unknown_264 = 1;
        } else {
          splicer->unknown_264 = 0;
        }
        LevelLoader_SkipRecord(loader);
      } else if (STRCMP(text, "STEINMAN") == 0) {
        TextFile_ReadString(&loader->file, text, 100);
        boss = (Actors *)Steinman_Create(NULL, "Splicer_Boss_Steinman_1", 1);
        cutscene->actors[index] = boss;
        boss->prop_flag = 0;
        point.x = (int)TextFile_ReadInt(&loader->file);
        point.z = -(int)TextFile_ReadInt(&loader->file);
        point.y = (int)TextFile_ReadInt(&loader->file);
        Entity_SetPosition((EntityPosition *)boss, &point);
        point.x = (int)TextFile_ReadInt(&loader->file);
        point.y = (int)TextFile_ReadInt(&loader->file);
        point.z = (int)TextFile_ReadInt(&loader->file);
        boss_skip_count = (int)TextFile_ReadInt(&loader->file);
        for (k = 0; k < (short)boss_skip_count; k = (short)(k + 1)) {
        }
        boss_point_count = (int)TextFile_ReadInt(&loader->file);
        for (m = 0; m < boss_point_count; m++) {
          point.x = (int)TextFile_ReadInt(&loader->file);
          point.z = -(int)TextFile_ReadInt(&loader->file);
          point.y = (int)TextFile_ReadInt(&loader->file);
          Path_AddPoint((Path2 *)boss, &point);
        }
        boss->unknown_14c = 1;
        boss->unknown_14e = 4;
        boss->unknown_150 = 10;
        boss->unknown_152 = 0;
        boss->unknown_154 = 2;
        boss->unknown_156 = 3;
        boss->unknown_158 = 5;
        boss->unknown_15a = 30;
        boss->unknown_15c = 3;
        boss->unknown_15e = 3;
        boss->unknown_160 = 8;
        boss->unknown_162 = 30;
        boss->unknown_178 = 0;
        boss->unknown_164 = 1;
        LevelLoader_SkipRecord(loader);
      } else if (STRCMP(text, "LITTLE_SISTER") == 0) {
        TextFile_ReadString(&loader->file, text, 100);
        sister = (Actors *)LittleSister_Create(NULL, text, 1);
        cutscene->actors[index] = sister;
        Entity_SetType((EntityView5 *)sister, 8);
        point.x = (int)TextFile_ReadInt(&loader->file);
        point.z = -(int)TextFile_ReadInt(&loader->file);
        point.y = (int)TextFile_ReadInt(&loader->file);
        Entity_SetPosition((EntityPosition *)sister, &point);
        point.x = (int)TextFile_ReadInt(&loader->file);
        point.y = (int)TextFile_ReadInt(&loader->file);
        point.z = (int)TextFile_ReadInt(&loader->file);
        LevelLoader_SkipRecord(loader);
      } else if (STRCMP(text, "BIG_DADDY") == 0) {
        daddy_health = TextFile_ReadInt(&loader->file);
        TextFile_ReadString(&loader->file, text, 100);
        daddy = (Actors *)BigDaddy_Create(NULL, text, 1);
        cutscene->actors[index] = daddy;
        Entity_SetType((EntityView5 *)daddy, 2);
        BigDaddy_LoadModel((BigDaddy11 *)daddy, (AnyData *)(short)(int)daddy_health);
        point.x = (int)TextFile_ReadInt(&loader->file);
        point.z = -(int)TextFile_ReadInt(&loader->file);
        point.y = (int)TextFile_ReadInt(&loader->file);
        Entity_SetPosition((EntityPosition *)daddy, &point);
        point.x = (int)TextFile_ReadInt(&loader->file);
        point.y = (int)TextFile_ReadInt(&loader->file);
        point.z = (int)TextFile_ReadInt(&loader->file);
        VCALL(daddy->unknown_228, 36)(daddy->unknown_228, point.x, point.y, point.z);
        daddy_skip_count = (int)TextFile_ReadInt(&loader->file);
        for (n = 0; n < (short)daddy_skip_count; n = (short)(n + 1)) {
        }
        LevelLoader_SkipRecord(loader);
      } else if (STRCMP(text, "TENENBAUM") == 0) {
        TextFile_ReadString(&loader->file, text, 100);
        tenenbaum = (Actors *)Tenenbaum_Create(NULL, "Tenebaum");
        cutscene->actors[index] = tenenbaum;
        point.x = (int)TextFile_ReadInt(&loader->file);
        point.z = -(int)TextFile_ReadInt(&loader->file);
        point.y = (int)TextFile_ReadInt(&loader->file);
        Entity_SetPosition((EntityPosition *)tenenbaum, &point);
        point.x = (int)TextFile_ReadInt(&loader->file);
        point.y = (int)TextFile_ReadInt(&loader->file);
        point.z = (int)TextFile_ReadInt(&loader->file);
        tenenbaum_skip_count = (int)TextFile_ReadInt(&loader->file);
        for (p = 0; p < (short)tenenbaum_skip_count; p = (short)(p + 1)) {
        }
        LevelLoader_SkipRecord(loader);
      }
      if (STRCMP(text, "PROP") == 0) {
        TextFile_ReadString(&loader->file, text, 100);
        prop_kind = TextFile_ReadInt(&loader->file);
        prop = (Actors *)Prop_Create(NULL, text, 1);
        cutscene->actors[index] = prop;
        Entity_SetType((EntityView5 *)prop, 25);
        prop->unknown_17c = (signed char)(int)prop_kind;
        Prop_LoadModel((MedicalLever *)prop);
        prop_flag = &prop->prop_flag;
        *prop_flag = 0;
        point.x = (int)TextFile_ReadInt(&loader->file);
        point.z = -(int)TextFile_ReadInt(&loader->file);
        point.y = (int)TextFile_ReadInt(&loader->file);
        Entity_SetPosition((EntityPosition *)prop, &point);
        point.x = (int)TextFile_ReadInt(&loader->file);
        point.z = -(int)TextFile_ReadInt(&loader->file);
        point.y = (int)TextFile_ReadInt(&loader->file);
        prop_skip_count = (int)TextFile_ReadInt(&loader->file);
        for (q = 0; q < (short)prop_skip_count; q = (short)(q + 1)) {
        }
        prop_point_count = (int)TextFile_ReadInt(&loader->file);
        prop_point = 0;
        while (prop_point < prop_point_count) {
          point.x = (int)TextFile_ReadInt(&loader->file);
          point.z = -(int)TextFile_ReadInt(&loader->file);
          prop_point++;
          point.y = (int)TextFile_ReadInt(&loader->file);
        }
        LevelLoader_SkipRecord(loader);
      }
      if (STRCMP(text, "PNEMOTUBE") == 0) {
        TextFile_ReadString(&loader->file, text, 100);
        tube_kind = TextFile_ReadInt(&loader->file);
        tube = (Actors *)Prop_Create(NULL, text, 1);
        cutscene->actors[index] = tube;
        Entity_SetType((EntityView5 *)tube, 25);
        tube->unknown_17c = (signed char)(int)tube_kind;
        Prop_LoadModel((MedicalLever *)tube);
        tube_flag = &tube->prop_flag;
        *tube_flag = 0;
        TextFile_ReadInt(&loader->file);
        TextFile_ReadInt(&loader->file);
        TextFile_ReadInt(&loader->file);
        TextFile_ReadInt(&loader->file);
        TextFile_ReadInt(&loader->file);
        TextFile_ReadInt(&loader->file);
        tube_skip_count = (int)TextFile_ReadInt(&loader->file);
        for (tube_skip_index = 0; tube_skip_index < (short)tube_skip_count;
             tube_skip_index = (short)(tube_skip_index + 1)) {
        }
        tube_point_count = (int)TextFile_ReadInt(&loader->file);
        for (tube_point = 0; tube_point < tube_point_count; tube_point++) {
          TextFile_ReadInt(&loader->file);
          TextFile_ReadInt(&loader->file);
          TextFile_ReadInt(&loader->file);
        }
        LevelLoader_SkipRecord(loader);
      }
    }
  }
  AT(short, AT(int, text, 100), 90) = (int)TextFile_ReadInt(&loader->file);
  step_count = (int)TextFile_ReadInt(&loader->file);
  AT(short, AT(int, text, 100), 92) = step_count;
  point.x = 0;
  step = 0;
  cutscene->steps = (Steps2 *)Array_New((short)step_count, 208, 1, (int)CutsceneStep_Create, point.x);
  for (; AT(short, AT(int, text, 100), 92) > step; step = (short)(step + 1)) {
    TextFile_ReadString(&loader->file, text, 100);
    if (STRCMP(text, actor_marker) == 0) {
      step_slot = 13 * step;
      *(short *)((int)cutscene->steps + step_slot * 16 + 156) = (int)TextFile_ReadInt(&loader->file);
      second_id_index = 0;
      *(int *)((int)cutscene->steps + step_slot * 16 + 4) = (int)TextFile_ReadInt(&loader->file);
      for (; *(int *)((int)cutscene->steps + step_slot * 16 + 4) > second_id_index;
           second_id_index = (short)(second_id_index + 1)) {
        *(int *)((int)cutscene->steps + step_slot * 16 + second_id_index * 4 + 32) =
            (int)TextFile_ReadInt(&loader->file);
      }
      first_id_index = 0;
      *(int *)((int)cutscene->steps + step_slot * 16) = (int)TextFile_ReadInt(&loader->file);
      for (; *(int *)((int)cutscene->steps + step_slot * 16) > first_id_index;
           first_id_index = (short)(first_id_index + 1)) {
        *(int *)((int)cutscene->steps + step_slot * 16 + first_id_index * 4 + 8) = (int)TextFile_ReadInt(&loader->file);
      }
      TextFile_ReadString(&loader->file, text, 100);
      STRCPY((int)cutscene->steps + step_slot * 16 + 56, text);
      move_index = 0;
      *(short *)((int)cutscene->steps + step_slot * 16 + 158) = (int)TextFile_ReadInt(&loader->file);
      for (; *(short *)((int)cutscene->steps + step_slot * 16 + 158) > move_index;
           move_index = (short)(move_index + 1)) {
        *(int *)((int)cutscene->steps + step_slot * 16 + move_index * 16 + 164) = (int)TextFile_ReadInt(&loader->file);
        *(int *)((int)cutscene->steps + step_slot * 16 + move_index * 16 + 168) = (int)TextFile_ReadInt(&loader->file);
        *(int *)((int)cutscene->steps + step_slot * 16 + move_index * 16 + 172) = (int)TextFile_ReadInt(&loader->file);
      }
      LevelLoader_SkipRecord(loader);
    }
  }
  AT(short, AT(int, text, 100), 94) = (int)TextFile_ReadInt(&loader->file);
  if (AT(unsigned short, AT(int, text, 100), 94) - 65280 != 255) {
    TextFile_ReadLine(&loader->file, text, 100);
    STRCPY(cutscene->owns_text, text);
  }
}

// Loads a level a piece at a time, one step per call, so the loading screen can keep drawing.
int LevelLoader_LoadObjects(LevelLoader *loader, char *file_name) {
  char text[100];
  unsigned short stage;
  TextFile *file;
  int sector_count;
  unsigned int variant_count;
  unsigned int i;
  LevelView *level_number;
  Enemy13 *enemy;
  Door *object;
  App *app;
  AnyData *first_value;
  AnyData *second_value;
  int kind;
  AnyData *third_value;
  NitroSplicer *nitro_splicer;
  BigDaddy *big_daddy;
  Marker *path_set;
  short next_stage;

  Log_Print(GetApp()->game->engine->log, (char *)table_54, 1);
  stage = loader->load_stage;
  file = &loader->file;
  if (stage == 0) {
    loader->unknown_4 = 0;
    if (TextFile_Open(file, file_name) != NULL) {
      loader->load_stage = 1;
    }
  } else if (stage == 1) {
    loader->load_stage = 2;
  } else if (stage == 2) {
    TextFile_ReadLine(file, text, 100);
    TextFile_ReadLine(file, text, 100);
    Log_Print(GetApp()->game->engine->log, (char *)table_54, 1);
    LevelLoader_ReadLevelName(loader);
    sector_count = (int)TextFile_ReadInt(file);
    loader->sector_count = sector_count;
    loader->sectors = (Sector **)operator_new_array((short)sector_count * 4);
    loader->loaded_sector_count = 0;
    loader->load_stage = 3;
  } else if (stage == 3) {
    Log_Print(GetApp()->game->engine->log, (char *)table_54, 1);
    if (LevelLoader_ReadSector(loader) != 0) {
      loader->load_stage = 4;
    }
  } else if (stage == 4) {
    Log_Print(GetApp()->game->engine->log, (char *)table_54, 1);
    TextFile_ReadLine(file, text, 100);
    LevelLoader_ReadPortals(loader);
    LevelLoader_SkipRecord(loader);
    TextFile_NextLine(file);
    loader->load_stage = 5;
  } else if (stage == 5) {
    variant_count = (int)TextFile_ReadInt(file) & 255;
    for (i = 0; i < variant_count; i = (i + 1) & 255) {
      if (GetApp()->game->level->coming_back == i || variant_count == 1) {
        LevelLoader_ReadPlayer(loader);
      } else {
        TextFile_ReadLine(file, text, 100);
        LevelLoader_SkipRecord(loader);
        TextFile_NextLine(file);
      }
    }
    loader->file.column_tiles = NULL;
    loader->load_stage = 6;
  } else if (stage == 6) {
    GetApp();
    loader->object_count = (int)TextFile_ReadInt(file);
    level_number = (LevelView *)GetApp()->game->level_number;
    loader->loaded_object_count = 0;
    if (level_number == NULL) {
      LevelLoader_AddBathysphereDoor(loader);
    }
    loader->loaded_path_count = 0;
    Log_Print(GetApp()->game->engine->log, (char *)table_54, 1);
    next_stage = (short)(*(unsigned short *)&loader->load_stage + 1);
    loader->load_stage = next_stage;
  } else if (loader->loaded_object_count != loader->object_count) {
    TextFile_ReadString(file, text, 100);
    if (STRCMP(text, actor_marker) == 0) {
      TextFile_ReadString(file, text, 100);
      Log_Print(GetApp()->game->engine->log, (char *)table_54, 1);
      Log_Print(GetApp()->game->engine->log, (char *)table_54, 1);
      Log_Print(GetApp()->game->engine->log, (char *)table_54, 1);
      if (STRCMP(text, "box_bigdaddy_bouncer") == 0 || STRCMP(text, "box_bigdaddy_rosie") == 0) {
        TextFile_ReadString(file, text, 100);
        big_daddy = BigDaddy_Create(NULL, text, 0);
        LevelLoader_ReadBigDaddy(loader, big_daddy);
        big_daddy->is_hidden = 0;
      } else if (STRCMP(text, "box_littlesister") == 0) {
        TextFile_ReadString(file, text, 100);
        LevelLoader_ReadLittleSister(loader, LittleSister_Create(NULL, text, 0));
      } else if (STRCMP(text, "box_splicer_babyjane") == 0 || STRCMP(text, "box_splicer_bread") == 0 ||
                 STRCMP(text, "box_splicer_ladysmith") == 0 || STRCMP(text, "box_splicer_dr_grossman") == 0) {
        TextFile_ReadString(file, text, 100);
        first_value = TextFile_ReadInt(file);
        second_value = TextFile_ReadInt(file);
        kind = (int)TextFile_ReadInt(file);
        third_value = TextFile_ReadInt(file);
        switch ((short)kind) {
        case 4:
          nitro_splicer = NitroSplicer_Create(NULL, text);
          nitro_splicer->variant_2 = kind;
          NitroSplicer_Load((SplicerObject2 *)nitro_splicer, (short)(int)first_value,
                            (AnyData *)(short)(int)third_value);
          nitro_splicer->is_hidden = 1;
          LevelLoader_ReadNitroSplicer(loader, (Splicer *)nitro_splicer);
          nitro_splicer->unknown_268 = 1;
          break;
        case 1:
          enemy = (Enemy13 *)ThuggishSplicer_Create(NULL, text, 0);
          enemy->kind_2 = kind;
          Splicer_LoadModels((Enemy *)enemy, (short)(int)first_value, (short)(int)third_value);
          enemy->unknown_404 = (signed char)((short)(int)second_value - 1);
          LevelLoader_ReadThuggishSplicer(loader, (Splicer20 *)enemy);
        activate_splicer:;
          enemy->unknown_268 = 1;
          enemy->unknown_13c = 1;
          break;
        case 2:
          enemy = (Enemy13 *)LeadheadSplicer_Create(NULL, text);
          enemy->kind = kind;
          LeadheadSplicer_Load((Splicer18 *)enemy, (short)(int)first_value, (AnyData *)(short)(int)third_value);
          LevelLoader_ReadLeadheadSplicer(loader, (Splicer19 *)enemy);
          goto activate_splicer;
        case 3:
          enemy = (Enemy13 *)NitroSplicer_Create(NULL, text);
          enemy->kind_3 = kind;
          NitroSplicer_Load((SplicerObject2 *)enemy, (short)(int)first_value, (AnyData *)(short)(int)third_value);
          LevelLoader_ReadNitroSplicer(loader, (Splicer *)enemy);
          goto activate_splicer;
        }
      } else if (STRCMP(text, "CUTSCENE") != 0) {
        if (STRCMP(text, "Box_securitybot") == 0) {
          TextFile_ReadString(file, text, 100);
          enemy = (Enemy13 *)SecurityBot_Create(NULL, text);
          LevelLoader_ReadSecurityBot(loader, (Bot7 *)enemy);
          enemy->unknown_13c = 1;
        } else if (STRCMP(text, "Box_securitycamera") == 0) {
          TextFile_ReadString(file, text, 100);
          enemy = (Enemy13 *)SecurityCamera_Create(NULL, text);
          LevelLoader_ReadSecurityCamera(loader, (Camera15 *)enemy);
          enemy->unknown_13c = 1;
        } else if (STRCMP(text, "box_zTRIGGER") == 0) {
          TextFile_ReadString(file, text, 100);
          LevelLoader_ReadTrigger(loader, TriggerZone_Create(NULL, text));
        } else if (STRCMP(text, "box_turret") == 0) {
          TextFile_ReadString(file, text, 100);
          enemy = (Enemy13 *)Turret_Create(NULL, text);
          LevelLoader_ReadTurret(loader, (Turret *)enemy);
          enemy->unknown_13c = 1;
        } else if (STRCMP(text, "door") == 0) {
          TextFile_ReadString(file, text, 100);
          TextFile_ReadString(file, text, 100);
          object = Door_Create(NULL, text);
          LevelLoader_ReadDoor(loader, object);
          app = GetApp();
          CollisionWorld_UpdateEntitySector(app->game->level->collision, (Entity *)object);
        } else if (STRCMP(text, "props") == 0) {
          TextFile_ReadString(file, text, 100);
          TextFile_ReadString(file, text, 100);
          object = (Door *)Prop_Create(NULL, text, 0);
          LevelLoader_ReadProp(loader, (Entity *)object);
          app = GetApp();
          CollisionWorld_UpdateEntitySector(app->game->level->collision, (Entity *)object);
        } else if (STRCMP(text, "water") == 0) {
          TextFile_ReadString(file, text, 100);
          TextFile_ReadString(file, text, 100);
          LevelLoader_ReadWater(loader, Water_Create(NULL, text));
        } else if (STRCMP(text, "oil") == 0) {
          TextFile_ReadString(file, text, 100);
          TextFile_ReadString(file, text, 100);
          LevelLoader_ReadOilSlick(loader, OilSlick_Create(NULL, text));
        } else if (STRCMP(text, "stair") != 0) {
          if (STRCMP(text, "Lock") == 0) {
            TextFile_ReadString(file, text, 100);
            object = (Door *)Lock_Create(NULL, text);
            LevelLoader_ReadLock(loader, (Lock *)object);
            app = GetApp();
            CollisionWorld_UpdateEntitySector(app->game->level->collision, (Entity *)object);
          } else if (STRCMP(text, "vendingMachine") == 0) {
            TextFile_ReadString(file, text, 100);
            LevelLoader_ReadVendingMachine(loader, VendingMachine_Create(NULL, text));
          } else if (STRCMP(text, "GeneticMode") == 0) {
            TextFile_ReadString(file, text, 100);
            LevelLoader_ReadGeneMachine(loader, (Machine2 *)GeneMachine_Create(NULL, text, 0));
          }
        }
      }
      LevelLoader_SkipRecord(loader);
    }
    TextFile_ReadString(file, text, 100);
    STRCMP(text, end_marker);
    loader->loaded_object_count = *(unsigned short *)&loader->loaded_object_count + 1;
  } else {
    if (*(unsigned short *)&loader->loaded_path_count == 0) {
      Entity_SetType((EntityView5 *)Game_FindEntityByName(GetApp()->game, "player"), 0);
      loader->path_count = (int)TextFile_ReadInt(file);
    }
    if (*(unsigned short *)&loader->loaded_path_count == *(unsigned short *)&loader->path_count) {
      loader->loaded_object_count = 0;
      return 1;
    }
    TextFile_ReadString(file, text, 100);
    if (STRCMP(text, actor_marker) == 0) {
      TextFile_ReadString(file, text, 100);
      if (*(unsigned short *)&loader->loaded_path_count == 0) {
        path_set = GoalMarker_Create(NULL, text);
        AT(int, Game_FindEntityByName(GetApp()->game, "player"), 1024) = (int)path_set;
      }
      LevelLoader_ReadPathEntry(loader, (Path *)AT(int, Game_FindEntityByName(GetApp()->game, "player"), 1024));
      LevelLoader_SkipRecord(loader);
    }
    TextFile_ReadString(file, text, 100);
    STRCMP(text, end_marker);
    loader->loaded_path_count = *(unsigned short *)&loader->loaded_path_count + 1;
  }
  return 0;
}

void LevelLoader_LoadSectorValues(LevelLoader *loader, char *file_name) {
  int file[68];
  char line[52];
  int sector_count;
  int i;
  int point_count;
  int j;
  int x;
  int z;
  Point4 *point;
  int first_value;
  SectorSlot *first_entry;
  int second_value;
  SectorSlot *second_entry;

  TextFile_Create((TextFile *)file);
  if (TextFile_Open((TextFile *)file, file_name) != NULL) {
    sector_count = (int)TextFile_ReadInt((TextFile *)file);
    if (GetApp()->game->sectors.count == (short)sector_count) {
      for (i = 0; i < (short)sector_count; i = (short)(i + 1)) {
        TextFile_ReadString((TextFile *)file, line, 2);
        TextFile_ReadLine((TextFile *)file, line, 10);
        first_value = (int)TextFile_ReadInt((TextFile *)file);
        first_entry = (SectorSlot *)&GetApp()->game->sectors.items[i];
        first_entry->sector->unknown_300 = first_value * 0x10000;
        second_value = (int)TextFile_ReadInt((TextFile *)file);
        second_entry = (SectorSlot *)&GetApp()->game->sectors.items[i];
        second_entry->sector->unknown_304 = second_value * 0x10000;
        TextFile_ReadString((TextFile *)file, line, 2);
      }
      point_count = (int)TextFile_ReadInt((TextFile *)file);
      for (j = 0; j < (short)point_count; j = (short)(j + 1)) {
        TextFile_ReadString((TextFile *)file, line, 2);
        x = (int)TextFile_ReadInt((TextFile *)file);
        z = (int)TextFile_ReadInt((TextFile *)file);
        *(short *)((int)loader + j * 2 + 876) = (int)TextFile_ReadInt((TextFile *)file);
        point = (Point4 *)((int)loader + j * 12);
        point->unknown_2b8 = x * 0x10000;
        point->unknown_2bc = z * 0x10000;
        TextFile_ReadString((TextFile *)file, line, 2);
      }
    }
  }
  TextFile_Destroy((TextFile *)file, 0);
}

void LevelLoader_ReadBigDaddy(LevelLoader *loader, BigDaddy *big_daddy) {
  char text[100];
  Vec3 point;
  AnyData *min_x;
  int min_z;
  int min_y;
  AnyData *max_x;
  int max_z;
  int max_y;
  int point_count;
  int i;
  unsigned int attack_index;
  Attack *attack;
  unsigned short first_attack_kind;
  signed char is_first_melee;
  int swap;

  Entity_SetType((EntityView5 *)big_daddy, 2);
  BigDaddy_LoadModel((BigDaddy11 *)big_daddy, TextFile_ReadInt(&loader->file));
  BigDaddy_SetState(big_daddy, (short)(int)TextFile_ReadInt(&loader->file));
  TextFile_ReadString(&loader->file, text, 100);
  BigDaddy_SetTargetName((int)big_daddy, (int)text);
  point.x = (int)TextFile_ReadInt(&loader->file);
  point.z = -(int)TextFile_ReadInt(&loader->file);
  point.y = (int)TextFile_ReadInt(&loader->file);
  Entity_SetPosition((EntityPosition *)big_daddy, &point);
  Enemy_AddPatrolPoint((Enemy16 *)big_daddy, &point);
  TextFile_ReadInt(&loader->file);
  TextFile_ReadInt(&loader->file);
  TextFile_ReadInt(&loader->file);
  min_x = TextFile_ReadInt(&loader->file);
  min_z = -(int)TextFile_ReadInt(&loader->file);
  min_y = (int)TextFile_ReadInt(&loader->file);
  max_x = TextFile_ReadInt(&loader->file);
  max_z = -(int)TextFile_ReadInt(&loader->file);
  max_y = (int)TextFile_ReadInt(&loader->file);
  if (max_z < min_z) {
    swap = min_z;
    min_z = max_z;
    max_z = swap;
  }
  point.y = max_z;
  point.x = max_y;
  BoundingBox_Set((BoundingBox *)((int)big_daddy + 176), min_x, (AnyData *)min_y, (AnyData *)min_z, max_x,
                  (AnyData *)point.x, (AnyData *)point.y);
  big_daddy->height = (char *)AbsInt(max_y - min_y);
  Enemy_UpdatePatrolLength((Enemy7 *)big_daddy);
  point_count = (int)TextFile_ReadInt(&loader->file);
  for (i = 0; i < point_count; i++) {
    point.x = (int)TextFile_ReadInt(&loader->file);
    point.z = -(int)TextFile_ReadInt(&loader->file);
    point.y = (int)TextFile_ReadInt(&loader->file);
    Enemy_AddPatrolPoint((Enemy16 *)big_daddy, &point);
  }
  TextFile_ReadString(&loader->file, text, 100);
  if (STRCMP(text, "false") != 0) {
    big_daddy->is_active = 0;
    big_daddy->is_active_2 = 1;
  } else {
    big_daddy->is_active_2 = 0;
    big_daddy->is_active = 1;
  }
  TextFile_ReadString(&loader->file, text, 100);
  attack_index = 0;
  do {
    attack = (Attack *)((int)big_daddy + attack_index * 8);
    attack->unknown_240 = (int)TextFile_ReadInt(&loader->file);
    attack->unknown_242 = (int)TextFile_ReadInt(&loader->file);
    attack->unknown_244 = (int)TextFile_ReadInt(&loader->file);
    attack->unknown_246 = (int)TextFile_ReadInt(&loader->file);
    attack_index = (attack_index + 1) & 255;
    big_daddy->unknown_26c = 0;
  } while (attack_index < 3);
  first_attack_kind = big_daddy->first_attack_kind;
  if ((first_attack_kind == 1 || first_attack_kind == 0) &&
      (big_daddy->unknown_24a == 1 || big_daddy->unknown_24a == 0) &&
      (big_daddy->unknown_252 == 1 || big_daddy->unknown_252 == 0)) {
    big_daddy->loot_count = 0;
  } else {
    big_daddy->loot_count = 1;
  }
  is_first_melee = first_attack_kind == 1 || first_attack_kind == 0;
  big_daddy->loot_count = 1;
  if (!is_first_melee) {
    big_daddy->unknown_25c = 0;
  } else {
    big_daddy->unknown_25c = 1;
  }
  if (big_daddy->unknown_24a != 1 && big_daddy->unknown_24a != 0) {
    big_daddy->unknown_260 = 0;
  } else {
    big_daddy->unknown_260 = 1;
  }
  if (big_daddy->unknown_252 != 1 && big_daddy->unknown_252 != 0) {
    big_daddy->unknown_264 = 0;
  } else {
    big_daddy->unknown_264 = 1;
  }
}

void LevelLoader_ReadDoor(LevelLoader *loader, Door *door) {
  char text[100];
  char file_path[100];
  Vec3 point;
  int second_point[3];
  int box[5];
  int zero;
  AnyData *angle_y;
  int angle_z;
  AnyData *angle_x;
  int trigger_box;
  int box_min_z;
  AnyData *box_max_x;
  int box_max_z;
  AnyData *box_max_y;
  int far_z;
  int near_z;
  CameraNode *pitch;
  int heading;
  int cos_pitch;
  char *sin_pitch;
  int cos_roll;
  int small_cos_pitch;
  AnyData *size_y;
  int size_z;
  short file_count;
  Door *this_door;

  Entity_SetType((EntityView5 *)door, 26);
  TextFile_ReadInt(&loader->file);
  door->kind = (signed char)(int)TextFile_ReadInt(&loader->file);
  Door_LoadModel(door);
  point.x = (int)TextFile_ReadInt(&loader->file);
  point.z = -(int)TextFile_ReadInt(&loader->file);
  point.y = (int)TextFile_ReadInt(&loader->file);
  Entity_SetPosition((EntityPosition *)door, &point);
  zero = 0;
  door->position_x = point.x;
  door->position_y = point.y;
  door->position_z = point.z;
  angle_y = TextFile_ReadInt(&loader->file);
  door->angle_y = angle_y;
  angle_z = -(int)TextFile_ReadInt(&loader->file);
  door->angle_z = angle_z;
  angle_x = TextFile_ReadInt(&loader->file);
  door->angle_x_3 = angle_x;
  VCALL(door->model, MODEL_SET_ROTATION)(door->model, angle_x, angle_y, angle_z);
  Door_TurnSecondModel((int)door, (int)angle_x);
  point.x = (int)TextFile_ReadInt(&loader->file);
  point.z = -(int)TextFile_ReadInt(&loader->file);
  point.y = (int)TextFile_ReadInt(&loader->file);
  Door_SetAreaStart(door, &point);
  *second_point = (int)TextFile_ReadInt(&loader->file);
  second_point[2] = -(int)TextFile_ReadInt(&loader->file);
  second_point[1] = (int)TextFile_ReadInt(&loader->file);
  Door_SetAreaEnd(door, (SecondPoint *)second_point);
  trigger_box = (int)door + 388;
  if (door->kind != 5) {
    box[3] = (int)TextFile_ReadInt(&loader->file);
    box_min_z = -(int)TextFile_ReadInt(&loader->file);
    box[4] = (int)TextFile_ReadInt(&loader->file);
    box_max_x = TextFile_ReadInt(&loader->file);
    box_max_z = -(int)TextFile_ReadInt(&loader->file);
    box_max_y = TextFile_ReadInt(&loader->file);
    far_z = box_max_z;
    if (box_max_z < box_min_z) {
      far_z = box_min_z;
      near_z = box_max_z;
    }
    box[1] = (int)box_max_y;
    box[2] = far_z;
    if (box_max_z < box_min_z) {
      box_min_z = near_z;
    }
    *box = (int)box_max_x;
    BoundingBox_Set((BoundingBox *)trigger_box, (AnyData *)box[3], (AnyData *)box[4], (AnyData *)box_min_z,
                    (AnyData *)*box, (AnyData *)box[1], (AnyData *)box[2]);
    this_door = door;
    VCALL(this_door, ENTITY_GET_POSITION)(box, this_door);
    Vec3_Copy((Vec3 *)&door->closed_x, (Vec3 *)box);
    pitch = door->model->angle_x;
    heading = door->model->angle_y;
    if ((int)pitch >= 0x1680000) {
      pitch = (CameraNode *)((int)pitch - 0x1680000);
    }
    if ((int)pitch < 0) {
      pitch = (CameraNode *)((int)pitch + 0x1680000);
    }
    FixedSin((CameraNode *)(0x5a0000 - heading));
    FixedSin((CameraNode *)door->model->angle_y);
    cos_pitch = (int)FixedSin((CameraNode *)(0x5a0000 - (int)pitch));
    sin_pitch = FixedSin(pitch);
    cos_roll = (int)FixedSin((CameraNode *)(0x5a0000 - (int)door->model->angle_z));
    small_cos_pitch = cos_pitch >> 6;
    door->normal_z = (small_cos_pitch * ((int)FixedSin(door->model->angle_z) >> 6) >> 10) * 64;
    door->slide_z = -(int)sin_pitch;
    door->slide_x = (small_cos_pitch * (cos_roll >> 6) >> 10) * 64;
  } else {
    size_y = (AnyData *)second_point[1];
    size_z = second_point[2];
    *box = *second_point;
    box[1] = (int)size_y;
    box[2] = size_z;
    BoundingBox_Set((BoundingBox *)trigger_box, (AnyData *)point.x, (AnyData *)point.y, (AnyData *)point.z,
                    (AnyData *)*box, (AnyData *)box[1], (AnyData *)box[2]);
  }
  file_count = 0;
  if (door->kind != 5) {
    TextFile_ReadString(&loader->file, text, 100);
    if (STRCMP(text, "undefined") != 0) {
      while (STRCMP(text, table_54) != 0) {
        STRCPY(file_path, loader->level_name);
        STRCAT(file_path, path_separator);
        STRCAT(file_path, text);
        Door_SetTextureName((int)door, file_count, (int)file_path);
        TextFile_ReadString(&loader->file, text, 100);
        file_count = (short)((unsigned short)file_count + 1);
      }
      door->extra_file_count = (signed char)file_count;
    } else {
      door->extra_file_count = 0;
    }
  } else {
    door->extra_file_count = 0;
  }
  TextFile_ReadString(&loader->file, text, 100);
  TextFile_ReadString(&loader->file, text, 100);
  TextFile_ReadString(&loader->file, text, 100);
  if (STRCMP(text, "undefined") != 0 && STRCMP(text, table_55) != 0) {
    door->is_locked = (LevelView *)1;
  } else {
    door->is_locked = (LevelView *)zero;
  }
  TextFile_ReadString(&loader->file, text, 100);
  if (STRCMP(text, "undefined") == 0) {
    door->yaw = 0;
  } else {
    door->yaw = (signed char)(ATOI(text) - 1);
  }
}

void LevelLoader_ReadGeneMachine(LevelLoader *loader, Machine2 *machine) {
  char text[100];
  Vec3 point;
  int zero;
  AnyData *angle_x;
  AnyData *angle_z;
  AnyData *box_min_x;
  int box_min_z;
  AnyData *box_min_y;
  AnyData *box_max_x;
  int box_max_z;
  int box_max_y;
  int far_z;
  int near_z;

  Entity_SetType((EntityView5 *)machine, 31);
  TextFile_ReadLine(&loader->file, text, 100);
  machine->unknown_388 = (signed char)(int)TextFile_ReadInt(&loader->file);
  ((void (*)())GeneMachine_SetTonic)(machine, (short)(int)TextFile_ReadInt(&loader->file));
  TonicPickup_LoadModel((Pickup *)machine, text);
  point.x = (int)TextFile_ReadInt(&loader->file);
  point.z = -(int)TextFile_ReadInt(&loader->file);
  point.y = (int)TextFile_ReadInt(&loader->file);
  Entity_SetPosition((EntityPosition *)machine, &point);
  zero = 0;
  angle_x = TextFile_ReadInt(&loader->file);
  angle_z = TextFile_ReadInt(&loader->file);
  VCALL(machine->unknown_270, 36)(machine->unknown_270, TextFile_ReadInt(&loader->file), angle_x, angle_z);
  box_min_x = TextFile_ReadInt(&loader->file);
  box_min_z = -(int)TextFile_ReadInt(&loader->file);
  box_min_y = TextFile_ReadInt(&loader->file);
  box_max_x = TextFile_ReadInt(&loader->file);
  box_max_z = -(int)TextFile_ReadInt(&loader->file);
  box_max_y = (int)TextFile_ReadInt(&loader->file);
  far_z = box_max_z;
  if (box_max_z < box_min_z) {
    far_z = box_min_z;
    near_z = box_max_z;
  }
  point.x = box_max_y;
  point.y = far_z;
  if (box_max_z < box_min_z) {
    box_min_z = near_z;
  }
  BoundingBox_Set((BoundingBox *)((int)machine + 176), box_min_x, box_min_y, (AnyData *)box_min_z, box_max_x,
                  (AnyData *)point.x, (AnyData *)point.y);
  TextFile_ReadLine(&loader->file, text, 100);
  SetNameIfLongEnough(machine, text);
  TextFile_ReadLine(&loader->file, text, 100);
  if (STRCMP(text, "true") != 0) {
    machine->zero = zero;
  } else {
    machine->unknown_7c = 1;
    machine->zero = 1;
  }
}

void LevelLoader_ReadLeadheadSplicer(LevelLoader *loader, Splicer19 *splicer) {
  Vec3 point;
  Vec3 direction;
  int difference[3];
  int text[16];
  AnyData *angle_x;
  AnyData *angle_z;
  AnyData *box_min_x;
  int box_min_z;
  int box_min_y;
  AnyData *box_max_x;
  int box_max_z;
  int box_max_y;
  int point_count;
  int i;
  unsigned int attack_index;
  Attack *attack;
  unsigned short first_attack_kind;
  signed char is_first_melee;
  BrewHelpers *helpers;
  Function copy_text;
  int swap;

  point.x = (int)TextFile_ReadInt(&loader->file);
  point.z = -(int)TextFile_ReadInt(&loader->file);
  point.y = (int)TextFile_ReadInt(&loader->file);
  Entity_SetPosition((EntityPosition *)splicer, &point);
  Enemy_AddPatrolPoint((Enemy16 *)splicer, &point);
  angle_x = TextFile_ReadInt(&loader->file);
  angle_z = TextFile_ReadInt(&loader->file);
  VCALL(splicer->animated_model, MODEL_SET_ROTATION)(splicer->animated_model, TextFile_ReadInt(&loader->file), angle_x,
                                                     -(int)angle_z);
  box_min_x = TextFile_ReadInt(&loader->file);
  box_min_z = -(int)TextFile_ReadInt(&loader->file);
  box_min_y = (int)TextFile_ReadInt(&loader->file);
  box_max_x = TextFile_ReadInt(&loader->file);
  box_max_z = -(int)TextFile_ReadInt(&loader->file);
  box_max_y = (int)TextFile_ReadInt(&loader->file);
  if (box_max_z < box_min_z) {
    swap = box_min_z;
    box_min_z = box_max_z;
    box_max_z = swap;
  }
  text[2] = box_max_z;
  text[1] = box_max_y;
  *text = (int)box_max_x;
  BoundingBox_Set((BoundingBox *)((int)splicer + 176), box_min_x, (AnyData *)box_min_y, (AnyData *)box_min_z,
                  (AnyData *)*text, (AnyData *)text[1], (AnyData *)text[2]);
  splicer->unknown_90 = (char *)AbsInt(box_max_y - box_min_y);
  Enemy_UpdatePatrolLength((Enemy7 *)splicer);
  point_count = (int)TextFile_ReadInt(&loader->file);
  for (i = 0; i < point_count; i++) {
    point.x = (int)TextFile_ReadInt(&loader->file);
    point.z = -(int)TextFile_ReadInt(&loader->file);
    point.y = (int)TextFile_ReadInt(&loader->file);
    if (i == 0) {
      Vec3_Subtract((Vec3 *)difference, &point, splicer->offset);
      Vec3_Copy(&direction, (Vec3 *)difference);
      Vec3_Normalize(&direction);
      AnimatedModel_FaceDirection(splicer->animated_model, &direction);
    }
    if (point_count != 1 || Vec3_Equals(&point, splicer->offset_2) == 0) {
      Enemy_AddPatrolPoint((Enemy16 *)splicer, &point);
    }
  }
  splicer->unknown_26c = 0;
  attack_index = 0;
  do {
    attack = (Attack *)((int)splicer + attack_index * 8);
    attack->unknown_240 = (int)TextFile_ReadInt(&loader->file);
    attack->unknown_242 = (int)TextFile_ReadInt(&loader->file);
    attack->unknown_244 = (int)TextFile_ReadInt(&loader->file);
    attack->unknown_246 = (int)TextFile_ReadInt(&loader->file);
    attack_index = (attack_index + 1) & 255;
    splicer->unknown_26c = 0;
  } while (attack_index < 3);
  first_attack_kind = splicer->first_attack_kind;
  if ((first_attack_kind == 1 || first_attack_kind == 0) && (splicer->unknown_24a == 1 || splicer->unknown_24a == 0) &&
      (splicer->unknown_252 == 1 || splicer->unknown_252 == 0)) {
    splicer->unknown_258 = 0;
  } else {
    splicer->unknown_258 = 1;
  }
  is_first_melee = first_attack_kind == 1 || first_attack_kind == 0;
  splicer->unknown_258 = 1;
  if (!is_first_melee) {
    splicer->unknown_25c = 0;
  } else {
    splicer->unknown_25c = 1;
  }
  if (splicer->unknown_24a != 1 && splicer->unknown_24a != 0) {
    splicer->unknown_260 = 0;
  } else {
    splicer->unknown_260 = 1;
  }
  if (splicer->unknown_252 != 1 && splicer->unknown_252 != 0) {
    splicer->unknown_264 = 0;
  } else {
    splicer->unknown_264 = 1;
  }
  TextFile_ReadString(&loader->file, (char *)text, 100);
  Splicer_AttachMask2((Splicer7 *)splicer, ATOI(text) & 255);
  TextFile_ReadString(&loader->file, (char *)text, 100);
  if ((unsigned int)(STRLEN(text) & 255) > 1) {
    helpers = GET_HELPER();
    copy_text = helpers->strcpy;
    copy_text(splicer->unknown_338, text);
  }
  TextFile_ReadString(&loader->file, (char *)text, 100);
  if (STRCMP(text, "false") == 0) {
    splicer->unknown_7c = 0;
  } else {
    splicer->unknown_7c = 1;
  }
}

void LevelLoader_ReadLevelName(LevelLoader *loader) {
  char line[100];

  TextFile_ReadLine(&loader->file, line, 100);
  LevelLoader_SetLevelName(loader, line);
}

void LevelLoader_ReadLittleSister(LevelLoader *loader, LittleSister *sister) {
  char text[100];
  Vec3 point;
  AnyData *angle_x;
  AnyData *angle_z;
  AnyData *box_min_x;
  int box_min_z;
  int box_min_y;
  AnyData *box_max_x;
  int box_max_z;
  int box_max_y;
  int point_count;
  int i;
  RestingFlags *resting_flags;
  ActiveFlags *active_flags;
  int swap;

  Entity_SetType((EntityView5 *)sister, 8);
  TextFile_ReadInt(&loader->file);
  LittleSister_ChangeState(sister, (int)TextFile_ReadInt(&loader->file) - 1);
  point.x = (int)TextFile_ReadInt(&loader->file);
  point.z = -(int)TextFile_ReadInt(&loader->file);
  point.y = (int)TextFile_ReadInt(&loader->file);
  Entity_SetPosition((EntityPosition *)sister, &point);
  Enemy_AddPatrolPoint((Enemy16 *)sister, &point);
  VCALL(sister->model, MODEL_UPDATE)(sister->model, 0, 1);
  angle_x = TextFile_ReadInt(&loader->file);
  angle_z = TextFile_ReadInt(&loader->file);
  VCALL(sister->model, MODEL_SET_ROTATION)(sister->model, TextFile_ReadInt(&loader->file), angle_x, -(int)angle_z);
  box_min_x = TextFile_ReadInt(&loader->file);
  box_min_z = -(int)TextFile_ReadInt(&loader->file);
  box_min_y = (int)TextFile_ReadInt(&loader->file);
  box_max_x = TextFile_ReadInt(&loader->file);
  box_max_z = -(int)TextFile_ReadInt(&loader->file);
  box_max_y = (int)TextFile_ReadInt(&loader->file);
  if (box_max_z < box_min_z) {
    swap = box_min_z;
    box_min_z = box_max_z;
    box_max_z = swap;
  }
  point.y = box_max_z;
  point.x = box_max_y;
  BoundingBox_Set((BoundingBox *)((int)sister + 176), box_min_x, (AnyData *)box_min_y, (AnyData *)box_min_z, box_max_x,
                  (AnyData *)point.x, (AnyData *)point.y);
  sister->height = (char *)AbsInt(box_max_y - box_min_y);
  Enemy_UpdatePatrolLength((Enemy7 *)sister);
  point_count = (int)TextFile_ReadInt(&loader->file);
  for (i = 0; i < point_count; i++) {
    point.x = (int)TextFile_ReadInt(&loader->file);
    point.z = -(int)TextFile_ReadInt(&loader->file);
    point.y = (int)TextFile_ReadInt(&loader->file);
    Enemy_AddPatrolPoint((Enemy16 *)sister, &point);
  }
  TextFile_ReadString(&loader->file, text, 100);
  LittleSister_SetTargetName(sister, text);
  TextFile_ReadString(&loader->file, text, 100);
  TextFile_ReadString(&loader->file, text, 100);
  TextFile_ReadString(&loader->file, text, 100);
  if (STRCMP(text, "false") != 0) {
    resting_flags = (RestingFlags *)&sister->is_active;
    resting_flags->unknown_0 = 0;
    resting_flags->unknown_40 = 1;
  } else {
    active_flags = (ActiveFlags *)&sister->is_active;
    active_flags->unknown_0 = 1;
    active_flags->unknown_40 = 0;
  }
}

void LevelLoader_ReadLock(LevelLoader *loader, Lock *lock) {
  char text[100];
  Vec3 point;
  int second_point[3];
  AnyData *angle_x;
  int angle_z;
  AnyData *angle_y;
  int zero;
  BrewHelpers *helpers;
  Function copy_text;

  Entity_SetType((EntityView5 *)lock, 30);
  lock->lock_kind = (signed char)(int)TextFile_ReadInt(&loader->file);
  Lock_LoadModels(lock);
  TextFile_ReadLine(&loader->file, text, 100);
  STRCPY(lock->door_name, text);
  point.x = (int)TextFile_ReadInt(&loader->file);
  point.z = -(int)TextFile_ReadInt(&loader->file);
  point.y = (int)TextFile_ReadInt(&loader->file);
  Entity_SetPosition((EntityPosition *)lock, &point);
  angle_x = TextFile_ReadInt(&loader->file);
  angle_z = -(int)TextFile_ReadInt(&loader->file);
  angle_y = TextFile_ReadInt(&loader->file);
  if (lock->model != NULL) {
    VCALL(lock->model, MODEL_SET_ROTATION)(lock->model, angle_y, angle_x, angle_z);
  }
  if (lock->animated_model_2 != NULL) {
    VCALL(lock->animated_model_2, MODEL_SET_ROTATION)(lock->animated_model_2, angle_y, angle_x, angle_z);
  }
  *second_point = (int)TextFile_ReadInt(&loader->file);
  second_point[2] = -(int)TextFile_ReadInt(&loader->file);
  second_point[1] = (int)TextFile_ReadInt(&loader->file);
  Lock_SetFirstVector(lock, (Vector *)second_point);
  *second_point = (int)TextFile_ReadInt(&loader->file);
  second_point[2] = -(int)TextFile_ReadInt(&loader->file);
  second_point[1] = (int)TextFile_ReadInt(&loader->file);
  Lock_SetSecondVector(lock, (Vector *)second_point);
  zero = 0;
  TextFile_ReadInt(&loader->file);
  TextFile_ReadString(&loader->file, text, 100);
  if ((unsigned int)(STRLEN(text) & 255) > 1) {
    helpers = GET_HELPER();
    copy_text = helpers->strcpy;
    copy_text(lock->trigger_name, text);
  }
  TextFile_ReadLine(&loader->file, text, 100);
  if (STRCMP(text, "true") != 0) {
    lock->is_hidden = zero;
  } else {
    lock->is_active_2 = 1;
    lock->is_hidden = 1;
  }
}

void LevelLoader_ReadNitroSplicer(LevelLoader *loader, Splicer *splicer) {
  char text[100];
  Vec3 point;
  int kind;
  AnyData *angle_x;
  AnyData *angle_z;
  int kind_again;
  AnyData *box_min_x;
  int box_min_z;
  int box_min_y;
  int box_max_z;
  int box_max_y;
  int box_max_x;
  int point_count;
  int i;
  unsigned int attack_index;
  Attack *attack;
  BrewHelpers *helpers;
  Function copy_text;
  unsigned short first_attack_kind;
  signed char is_first_melee;
  Splicer *this_splicer;
  Splicer *same_splicer;
  int swap;

  point.x = (int)TextFile_ReadInt(&loader->file);
  point.z = -(int)TextFile_ReadInt(&loader->file);
  point.y = (int)TextFile_ReadInt(&loader->file);
  Entity_SetPosition((EntityPosition *)splicer, &point);
  kind = splicer->kind;
  if (kind == 4) {
    this_splicer = splicer;
    if (STRCMP(VCALL(this_splicer, ENTITY_GET_NAME)(this_splicer), "Splicer_DrGrossman_1") == 0) {
      point.x = 0;
      point.z = 0;
      point.y = 0;
      Entity_SetPosition((EntityPosition *)splicer, &point);
    }
  }
  Enemy_AddPatrolPoint((Enemy16 *)splicer, &point);
  angle_x = TextFile_ReadInt(&loader->file);
  angle_z = TextFile_ReadInt(&loader->file);
  VCALL(splicer->unknown_228, 36)(splicer->unknown_228, TextFile_ReadInt(&loader->file), angle_x, -(int)angle_z);
  kind_again = splicer->kind;
  if (kind_again == 4) {
    same_splicer = splicer;
    if (STRCMP(VCALL(same_splicer, ENTITY_GET_NAME)(same_splicer), "Splicer_DrGrossman_1") == 0) {
      VCALL(splicer->unknown_228, 36)(splicer->unknown_228, 0, 0, 0);
    }
  }
  box_min_x = TextFile_ReadInt(&loader->file);
  box_min_z = -(int)TextFile_ReadInt(&loader->file);
  box_min_y = (int)TextFile_ReadInt(&loader->file);
  point.z = (int)TextFile_ReadInt(&loader->file);
  box_max_z = -(int)TextFile_ReadInt(&loader->file);
  box_max_y = (int)TextFile_ReadInt(&loader->file);
  box_max_x = point.z;
  if (box_max_z < box_min_z) {
    swap = box_max_z;
    box_max_z = box_min_z;
    box_min_z = swap;
  }
  point.x = box_max_y;
  point.y = box_max_z;
  BoundingBox_Set((BoundingBox *)((int)splicer + 176), box_min_x, (AnyData *)box_min_y, (AnyData *)box_min_z,
                  (AnyData *)box_max_x, (AnyData *)point.x, (AnyData *)point.y);
  splicer->unknown_90 = (char *)AbsInt(box_max_y - box_min_y);
  Enemy_UpdatePatrolLength((Enemy7 *)splicer);
  point_count = (int)TextFile_ReadInt(&loader->file);
  for (i = 0; i < point_count; i++) {
    point.x = (int)TextFile_ReadInt(&loader->file);
    point.z = -(int)TextFile_ReadInt(&loader->file);
    point.y = (int)TextFile_ReadInt(&loader->file);
    Enemy_AddPatrolPoint((Enemy16 *)splicer, &point);
  }
  attack_index = 0;
  do {
    attack = (Attack *)((int)splicer + attack_index * 8);
    attack->unknown_240 = (int)TextFile_ReadInt(&loader->file);
    attack->unknown_242 = (int)TextFile_ReadInt(&loader->file);
    attack->unknown_244 = (int)TextFile_ReadInt(&loader->file);
    attack->unknown_246 = (int)TextFile_ReadInt(&loader->file);
    attack_index = (attack_index + 1) & 255;
    splicer->unknown_26c = 0;
  } while (attack_index < 3);
  TextFile_ReadLine(&loader->file, text, 100);
  Splicer_AttachMask((Splicer6 *)splicer, ATOI(text) & 255);
  TextFile_ReadLine(&loader->file, text, 100);
  if ((unsigned int)(STRLEN(text) & 255) > 1) {
    helpers = GET_HELPER();
    copy_text = helpers->strcpy;
    copy_text(splicer->unknown_328, text);
  }
  TextFile_ReadLine(&loader->file, text, 100);
  if (STRCMP(text, "false") == 0) {
    splicer->unknown_7c = 0;
  } else {
    splicer->unknown_7c = 1;
  }
  first_attack_kind = splicer->first_attack_kind;
  if ((first_attack_kind == 1 || first_attack_kind == 0) && (splicer->unknown_24a == 1 || splicer->unknown_24a == 0) &&
      (splicer->unknown_252 == 1 || splicer->unknown_252 == 0)) {
    splicer->unknown_258 = 0;
  } else {
    splicer->unknown_258 = 1;
  }
  is_first_melee = first_attack_kind == 1 || first_attack_kind == 0;
  splicer->unknown_258 = 1;
  if (!is_first_melee) {
    splicer->unknown_25c = 0;
  } else {
    splicer->unknown_25c = 1;
  }
  if (splicer->unknown_24a != 1 && splicer->unknown_24a != 0) {
    splicer->unknown_260 = 0;
  } else {
    splicer->unknown_260 = 1;
  }
  if (splicer->unknown_252 != 1 && splicer->unknown_252 != 0) {
    splicer->unknown_264 = 0;
  } else {
    splicer->unknown_264 = 1;
  }
}

void LevelLoader_ReadOilSlick(LevelLoader *loader, OilSlick *slick) {
  Vec3 point;
  EndPoint end_point;
  int low_z;
  int high_z;
  int patch_count;
  int i;

  point.x = (int)TextFile_ReadInt(&loader->file);
  point.z = -(int)TextFile_ReadInt(&loader->file);
  point.y = (int)TextFile_ReadInt(&loader->file) + 0xa0000;
  Entity_SetPosition((EntityPosition *)slick, &point);
  TextFile_ReadInt(&loader->file);
  TextFile_ReadInt(&loader->file);
  TextFile_ReadInt(&loader->file);
  point.x = (int)TextFile_ReadInt(&loader->file);
  point.z = -(int)TextFile_ReadInt(&loader->file);
  point.y = (int)TextFile_ReadInt(&loader->file);
  end_point.angle_x = TextFile_ReadInt(&loader->file);
  end_point.low_z = -(int)TextFile_ReadInt(&loader->file);
  end_point.angle_x_2 = TextFile_ReadInt(&loader->file);
  if (end_point.low_z < point.z) {
    low_z = end_point.low_z;
    high_z = point.z;
    point.z = low_z;
    end_point.low_z = high_z;
  }
  OilSlick_SetAreaStart(slick, &point);
  OilSlick_SetAreaEnd(slick, &end_point);
  BoundingBox_Set((BoundingBox *)((int)slick + 320), (AnyData *)point.x, (AnyData *)point.y, (AnyData *)point.z,
                  end_point.angle_x, end_point.angle_x_2, (AnyData *)end_point.low_z);
  patch_count = (int)TextFile_ReadInt(&loader->file);
  if (patch_count > 0) {
    OilSlick_CreatePatches(slick, patch_count);
    for (i = 0; i < patch_count; i = (short)(i + 1)) {
      slick->patches->offset[i].x = (int)TextFile_ReadInt(&loader->file);
      slick->patches->offset[i].z = -(int)TextFile_ReadInt(&loader->file);
      slick->patches->offset[i].y = (int)TextFile_ReadInt(&loader->file);
    }
  } else {
    OilSlick_CreatePatches(slick, 1);
    slick->patches->offset[0].x = 0;
    slick->patches->offset[0].z = 0;
    slick->patches->offset[0].y = 0;
  }
}

void LevelLoader_ReadPathEntry(LevelLoader *loader, Path *path) {
  char name[100];
  Point2 point;
  int point_count;
  int i;

  point_count = (int)TextFile_ReadInt(&loader->file);
  for (i = 0; i < point_count; i++) {
    point.angle_x = TextFile_ReadInt(&loader->file);
    point.z = -(int)TextFile_ReadInt(&loader->file);
    point.angle_x_2 = TextFile_ReadInt(&loader->file);
    CutscenePath_AddPoint(path, &point, loader->loaded_path_count);
  }
  TextFile_ReadString(&loader->file, name, 100);
  CutscenePath_SetTrackTarget(path, name, loader->loaded_path_count, (int)TextFile_ReadInt(&loader->file) & 255);
}

void LevelLoader_ReadPlayer(LevelLoader *loader) {
  char text[100];
  Vec3 point;
  Player *new_player;
  unsigned char pistol_upgraded;
  unsigned char machine_gun_upgraded;
  unsigned char shotgun_upgraded;
  unsigned char launcher_upgraded;
  AnyData *heading;
  AnyData *box_min_x;
  int box_min_z;
  AnyData *box_min_y;
  AnyData *box_max_x;
  int box_max_z;
  int box_max_y;
  int far_z;
  int near_z;

  new_player = Player_Create(NULL, "player");
  if (new_player->pistol != NULL) {
    pistol_upgraded = *(signed char *)&new_player->pistol->is_owned;
    if (pistol_upgraded != 0) {
      new_player->pistol_ammo = GetApp()->game->level->values->pistol_ammo_pickup;
    }
  }
  if (new_player->machine_gun != NULL) {
    machine_gun_upgraded = *(signed char *)&new_player->machine_gun->is_owned;
    if (machine_gun_upgraded != 0) {
      new_player->machine_gun_ammo = GetApp()->game->level->values->machine_gun_ammo_pickup;
    }
  }
  if (new_player->shotgun != NULL) {
    shotgun_upgraded = *(signed char *)&new_player->shotgun->is_owned;
    if (shotgun_upgraded != 0) {
      new_player->shotgun_ammo = GetApp()->game->level->values->shotgun_ammo_pickup;
    }
  }
  if (new_player->grenade_launcher != NULL) {
    launcher_upgraded = *(signed char *)&new_player->grenade_launcher->is_owned;
    if (launcher_upgraded != 0) {
      new_player->grenade_ammo = GetApp()->game->level->values->grenade_ammo_pickup;
    }
  }
  Player_UpdateWeapons(new_player);
  TextFile_ReadString(&loader->file, text, 100);
  if (STRCMP(text, actor_marker) == 0) {
    point.x = (int)TextFile_ReadInt(&loader->file);
    point.z = -(int)TextFile_ReadInt(&loader->file);
    point.y = (int)TextFile_ReadInt(&loader->file) - 0xa0000;
    Entity_SetPosition((EntityPosition *)new_player, &point);
    TextFile_ReadInt(&loader->file);
    TextFile_ReadInt(&loader->file);
    heading = TextFile_ReadInt(&loader->file);
    new_player->heading = heading;
    VCALL(new_player->camera, CAMERA_SET_YAW)(new_player->camera, heading);
    box_min_x = TextFile_ReadInt(&loader->file);
    box_min_z = -(int)TextFile_ReadInt(&loader->file);
    box_min_y = TextFile_ReadInt(&loader->file);
    box_max_x = TextFile_ReadInt(&loader->file);
    box_max_z = -(int)TextFile_ReadInt(&loader->file);
    box_max_y = (int)TextFile_ReadInt(&loader->file);
    new_player->height = 0xb0000;
    far_z = box_max_z;
    near_z = 0xb0000;
    if (box_max_z < box_min_z) {
      far_z = box_min_z;
      near_z = box_max_z;
    }
    point.x = box_max_y;
    point.y = far_z;
    if (box_max_z < box_min_z) {
      box_min_z = near_z;
    }
    BoundingBox_Set((BoundingBox *)((int)new_player + 176), box_min_x, box_min_y, (AnyData *)box_min_z, box_max_x,
                    (AnyData *)point.x, (AnyData *)point.y);
    Enemy_UpdatePatrolLength((Enemy7 *)new_player);
  }
  LevelLoader_SkipRecord(loader);
  TextFile_ReadString(&loader->file, text, 100);
  STRCMP(text, end_marker);
}

void LevelLoader_ReadPortals(LevelLoader *loader) {
  char text[104];
  char full_name[100];
  Point7 point;
  int record_count;
  unsigned int i;
  Sector *sector;
  BoundingBox *new_portal;
  AnyData *box_min_x;
  int box_min_z;
  AnyData *box_min_y;
  AnyData *box_max_x;
  int box_max_z;
  AnyData *box_max_y;
  int far_z;
  BoundingBox *portal;
  int near_z;

  record_count = (int)TextFile_ReadInt(&loader->file);
  AT(int, text, 100) = (int)loader->level_name;
  point.unknown_c = record_count & 255;
  for (i = 0; i < (unsigned int)point.unknown_c; i = (i + 1) & 255) {
    TextFile_ReadLine(&loader->file, text, 100);
    if (STRCMP(text, "undefined") != 0) {
      STRCPY(full_name, AT(int, text, 100));
      STRCAT(full_name, path_separator);
      STRCAT(full_name, text);
      sector = Game_FindSectorByName(GetApp()->game, full_name);
      if (sector != NULL) {
        new_portal = operator_new(148);
        if (new_portal != NULL) {
          Array_Construct((int)&new_portal->offset, (int)new_portal + 120, 12, (int)Vec3_Create);
        }
        sector->vita_chamber = (RevivePoint *)new_portal;
        point.angle_x = TextFile_ReadInt(&loader->file);
        point.far_z = -(int)TextFile_ReadInt(&loader->file);
        point.angle_x_2 = (AnyData *)((int)TextFile_ReadInt(&loader->file) - 0xa0000);
        Vec3_Copy((Vec3 *)sector->vita_chamber, (Vec3 *)&point);
        point.far_z = (int)TextFile_ReadInt(&loader->file);
        point.angle_x_2 = (AnyData *)-(int)TextFile_ReadInt(&loader->file);
        point.angle_x = TextFile_ReadInt(&loader->file);
        Vec3_Copy((Vec3 *)&sector->vita_chamber->angle_x, (Vec3 *)&point);
        box_min_x = TextFile_ReadInt(&loader->file);
        box_min_z = -(int)TextFile_ReadInt(&loader->file);
        box_min_y = TextFile_ReadInt(&loader->file);
        box_max_x = TextFile_ReadInt(&loader->file);
        box_max_z = -(int)TextFile_ReadInt(&loader->file);
        box_max_y = TextFile_ReadInt(&loader->file);
        far_z = box_max_z;
        if (box_max_z < box_min_z) {
          far_z = box_min_z;
          near_z = box_max_z;
        }
        point.angle_x_2 = box_max_y;
        point.far_z = far_z;
        point.angle_x = box_max_x;
        portal = (BoundingBox *)sector->vita_chamber;
        if (box_max_z < box_min_z) {
          box_min_z = near_z;
        }
        BoundingBox_Set((BoundingBox *)&portal->offset, box_min_x, box_min_y, (AnyData *)box_min_z, point.angle_x,
                        point.angle_x_2, (AnyData *)point.far_z);
      }
    }
  }
}

void LevelLoader_ReadProp(LevelLoader *loader, Entity *prop) {
  char text[100];
  Vec3 point;
  AnyData *angle_y;
  AnyData *angle_z;
  AnyData *angle_x;
  MethodOffsets *methods;
  int method;
  AnyData *box_min_x;
  int box_min_z;
  int box_min_y;
  AnyData *box_max_x;
  int box_max_z;
  int box_max_y;
  unsigned int attack_index;
  Attack *attack;
  unsigned short first_attack_kind;
  signed char is_first_melee;
  Entity *this_prop;
  Entity *first_tube;
  Entity *second_tube;
  int swap;

  this_prop = prop;
  VCALL(this_prop, ENTITY_GET_NAME)(this_prop);
  Entity_SetType((EntityView5 *)prop, 25);
  prop->unknown_17c = (signed char)(int)TextFile_ReadInt(&loader->file);
  Prop_LoadModel((MedicalLever *)prop);
  point.x = (int)TextFile_ReadInt(&loader->file);
  point.z = -(int)TextFile_ReadInt(&loader->file);
  point.y = (int)TextFile_ReadInt(&loader->file);
  Entity_SetPosition((EntityPosition *)prop, &point);
  prop->unknown_254 = (Entity *)point.x;
  prop->unknown_258 = point.y;
  prop->unknown_25c = point.z;
  Vec3_Copy((Vec3 *)&prop->unknown_248, &point);
  angle_y = TextFile_ReadInt(&loader->file);
  prop->angle_x = angle_y;
  angle_z = TextFile_ReadInt(&loader->file);
  prop->angle_x_3 = angle_z;
  angle_x = TextFile_ReadInt(&loader->file);
  prop->angle_x_2 = angle_x;
  if (prop->animated_model != NULL) {
    VCALL(prop->animated_model, MODEL_SET_ROTATION)(prop->animated_model, angle_x, angle_y, angle_z);
  } else if (prop->unknown_274 != NULL) {
    methods = prop->unknown_274->methods;
    method = (int)methods->method;
    ((Function)(method + (int)methods))(prop->unknown_274, angle_x, angle_y, angle_z);
  }
  if (prop->unknown_17c == 46) {
    VCALL(prop->unknown_274, ENTITY_IS_HACKED)(prop->unknown_274, 0, 0, 0);
  }
  box_min_x = TextFile_ReadInt(&loader->file);
  box_min_z = -(int)TextFile_ReadInt(&loader->file);
  box_min_y = (int)TextFile_ReadInt(&loader->file);
  box_max_x = TextFile_ReadInt(&loader->file);
  box_max_z = -(int)TextFile_ReadInt(&loader->file);
  box_max_y = (int)TextFile_ReadInt(&loader->file);
  if (box_max_z < box_min_z) {
    swap = box_min_z;
    box_min_z = box_max_z;
    box_max_z = swap;
  }
  point.y = box_max_z;
  point.x = box_max_y;
  BoundingBox_Set((BoundingBox *)((int)prop + 176), box_min_x, (AnyData *)box_min_y, (AnyData *)box_min_z, box_max_x,
                  (AnyData *)point.x, (AnyData *)point.y);
  prop->height = (char *)AbsInt(box_max_y - box_min_y);
  prop->unknown_288 = (int)TextFile_ReadInt(&loader->file);
  if (prop->unknown_284 != 0) {
    AT(int, prop, 372) = 1;
    attack_index = 0;
    do {
      attack = (Attack *)((int)prop + attack_index * 8);
      attack->unknown_14c = (int)TextFile_ReadInt(&loader->file);
      attack->unknown_14e = (int)TextFile_ReadInt(&loader->file);
      attack->unknown_150 = (int)TextFile_ReadInt(&loader->file);
      attack->unknown_152 = (int)TextFile_ReadInt(&loader->file);
      attack_index = (attack_index + 1) & 255;
      prop->unknown_178 = 0;
    } while (attack_index < 3);
    first_attack_kind = prop->first_attack_kind;
    if ((first_attack_kind == 1 || first_attack_kind == 0) && (prop->unknown_156 == 1 || prop->unknown_156 == 0) &&
        (prop->unknown_15e == 1 || prop->unknown_15e == 0)) {
      prop->unknown_164 = 0;
    } else {
      prop->unknown_164 = 1;
    }
    is_first_melee = first_attack_kind == 1 || first_attack_kind == 0;
    prop->unknown_164 = 1;
    if (!is_first_melee) {
      prop->unknown_168 = 0;
    } else {
      prop->unknown_168 = 1;
    }
    if (prop->unknown_156 != 1 && prop->unknown_156 != 0) {
      prop->unknown_16c = 0;
    } else {
      prop->unknown_16c = 1;
    }
    if (prop->unknown_15e != 1 && prop->unknown_15e != 0) {
      prop->unknown_170 = 0;
    } else {
      prop->unknown_170 = 1;
    }
  }
  TextFile_ReadLine(&loader->file, text, 100);
  SetNameIfLongEnough((Machine2 *)prop, text);
  TextFile_ReadLine(&loader->file, text, 100);
  if (STRCMP(text, "true") == 0) {
    prop->is_active_2 = 0;
  } else {
    prop->is_active_2 = 1;
  }
  if (GetApp()->game->level_number == 4) {
    first_tube = prop;
    if (STRCMP(VCALL(first_tube, ENTITY_GET_NAME)(first_tube), "Prop_Pnemo_Tubes_1") != 0) {
      second_tube = prop;
      if (STRCMP(VCALL(second_tube, ENTITY_GET_NAME)(second_tube), "Prop_Pnemo_Tubes_2") != 0) {
        goto after_tube_check;
      }
    }
    prop->unknown_284 = 0;
  }
after_tube_check:;
  if (prop->unknown_17c == 22) {
    prop->unknown_28c = (int)TextFile_ReadInt(&loader->file);
    prop->unknown_28a = (int)TextFile_ReadInt(&loader->file);
  }
  TextFile_ReadLine(&loader->file, text, 100);
  if (STRCMP(text, "true") != 0) {
    prop->is_hidden = 0;
  } else {
    prop->is_active_2 = 1;
    prop->is_hidden = 1;
  }
}

int LevelLoader_ReadSector(LevelLoader *loader) {
  char name[100];
  char path[100];
  short index;
  Sector *sector;
  Sector **sectors;
  AnyData *box_min_x;
  int box_min_z;
  AnyData *box_min_y;
  AnyData *box_max_x;
  int box_max_z;
  AnyData *box_max_y;
  int far_z;
  Sector **box_sectors;
  int near_z;
  Sector **empty_sectors;
  unsigned short loaded_count;
  short file_count;
  signed char file_count_byte;

  index = loader->loaded_sector_count;
  TextFile_ReadLine(&loader->file, name, 100);
  sector = Sector_Create(NULL, name);
  sectors = loader->sectors;
  sectors[index] = sector;
  Sector_LoadModel(sector, sectors);
  Log_Print(GetApp()->game->engine->log, (char *)table_54, 1);
  box_min_x = TextFile_ReadInt(&loader->file);
  box_min_z = -(int)TextFile_ReadInt(&loader->file);
  box_min_y = TextFile_ReadInt(&loader->file);
  box_max_x = TextFile_ReadInt(&loader->file);
  box_max_z = -(int)TextFile_ReadInt(&loader->file);
  box_max_y = TextFile_ReadInt(&loader->file);
  far_z = box_max_z;
  box_sectors = loader->sectors;
  if (box_max_z < box_min_z) {
    far_z = box_min_z;
    near_z = box_max_z;
    box_min_z = near_z;
  }
  BoundingBox_Set((BoundingBox *)((int)box_sectors[index] + 624), box_min_x, box_min_y, (AnyData *)box_min_z, box_max_x,
                  box_max_y, (AnyData *)far_z);
  file_count = 0;
  TextFile_ReadString(&loader->file, name, 100);
  if (STRCMP(name, "undefined") == 0) {
    empty_sectors = loader->sectors;
    empty_sectors[index]->neighbor_count = 0;
  } else {
    do {
      file_count_byte = (signed char)file_count;
      if (STRCMP(name, table_54) == 0) {
        break;
      }
      STRCPY(path, loader->level_name);
      STRCAT(path, path_separator);
      STRCAT(path, name);
      Sector_SetModelName((int)loader->sectors[index], file_count, (int)path);
      TextFile_ReadString(&loader->file, name, 100);
      file_count = (short)((unsigned short)file_count + 1);
      file_count_byte = (signed char)((unsigned short)file_count + 1);
    } while (STRCMP(name, "none") != 0);
    *(signed char *)&loader->sectors[index]->neighbor_count = file_count_byte;
  }
  if (STRCMP(name, "none") != 0) {
    TextFile_ReadLine(&loader->file, name, 100);
  }
  loaded_count = loader->loaded_sector_count;
  loader->loaded_sector_count = loaded_count + 1;
  if ((short)(loaded_count + 1) >= loader->sector_count) {
    return 1;
  }
  return 0;
}

void LevelLoader_ReadSecurityBot(LevelLoader *loader, Bot7 *bot) {
  char text[100];
  Vec3 point;
  AnyData *angle_x;
  AnyData *angle_z;
  AnyData *box_min_x;
  int box_min_z;
  int box_min_y;
  int box_max_z;
  int box_max_y;
  int box_max_x;
  int skipped_point_count;
  int i;
  BrewHelpers *helpers;
  Function copy_text;
  int swap;

  Entity_SetType((EntityView5 *)bot, 4);
  SecurityBot_SetHackStatus((Bot5 *)bot, TextFile_ReadInt(&loader->file));
  bot->unknown_258 = (int)TextFile_ReadInt(&loader->file);
  bot->unknown_25a = (int)TextFile_ReadInt(&loader->file);
  point.x = (int)TextFile_ReadInt(&loader->file);
  point.z = -(int)TextFile_ReadInt(&loader->file);
  point.y = (int)TextFile_ReadInt(&loader->file);
  Entity_SetPosition((EntityPosition *)bot, &point);
  Vec3_Copy(&bot->offset, &point);
  angle_x = TextFile_ReadInt(&loader->file);
  angle_z = TextFile_ReadInt(&loader->file);
  VCALL(bot->unknown_140, 36)(bot->unknown_140, TextFile_ReadInt(&loader->file), angle_x, -(int)angle_z);
  box_min_x = TextFile_ReadInt(&loader->file);
  box_min_z = -(int)TextFile_ReadInt(&loader->file);
  box_min_y = (int)TextFile_ReadInt(&loader->file);
  point.z = (int)TextFile_ReadInt(&loader->file);
  box_max_z = -(int)TextFile_ReadInt(&loader->file);
  box_max_y = (int)TextFile_ReadInt(&loader->file);
  box_max_x = point.z;
  if (box_max_z < box_min_z) {
    swap = box_max_z;
    box_max_z = box_min_z;
    box_min_z = swap;
  }
  point.x = box_max_y;
  point.y = box_max_z;
  BoundingBox_Set((BoundingBox *)((int)bot + 176), box_min_x, (AnyData *)box_min_y, (AnyData *)box_min_z,
                  (AnyData *)box_max_x, (AnyData *)point.x, (AnyData *)point.y);
  bot->unknown_90 = (char *)AbsInt(box_max_y - box_min_y);
  Enemy_UpdatePatrolLength((Enemy7 *)bot);
  TextFile_ReadString(&loader->file, text, 100);
  SecurityBot_SetName((SecurityBot *)bot, text);
  skipped_point_count = (int)TextFile_ReadInt(&loader->file);
  for (i = 0; i < skipped_point_count; i++) {
    TextFile_ReadInt(&loader->file);
    TextFile_ReadInt(&loader->file);
    TextFile_ReadInt(&loader->file);
  }
  TextFile_ReadString(&loader->file, text, 100);
  if ((unsigned int)(STRLEN(text) & 255) > 1) {
    helpers = GET_HELPER();
    copy_text = helpers->strcpy;
    copy_text(bot->unknown_18c, text);
  }
  TextFile_NextLine(&loader->file);
  TextFile_NextLine(&loader->file);
  TextFile_NextLine(&loader->file);
  TextFile_NextLine(&loader->file);
  TextFile_NextLine(&loader->file);
  TextFile_NextLine(&loader->file);
  TextFile_NextLine(&loader->file);
  TextFile_NextLine(&loader->file);
  TextFile_NextLine(&loader->file);
  TextFile_NextLine(&loader->file);
  TextFile_NextLine(&loader->file);
  TextFile_NextLine(&loader->file);
  TextFile_NextLine(&loader->file);
  bot->unknown_25c = (int)TextFile_ReadInt(&loader->file);
}

void LevelLoader_ReadSecurityCamera(LevelLoader *loader, Camera15 *camera) {
  char text[100];
  Vec3 point;
  AnyData *angle_x;
  AnyData *angle_z;
  AnyData *box_min_x;
  int box_min_z;
  int box_min_y;
  AnyData *box_max_x;
  int box_max_z;
  int box_max_y;
  unsigned int attack_index;
  Attack2 *attack;
  AnyData *view_min_x;
  int view_min_z;
  AnyData *view_min_y;
  AnyData *view_max_x;
  int view_max_z;
  int view_max_y;
  int view_far_z;
  int view_near_z;
  int swap;

  Entity_SetType((EntityView5 *)camera, 5);
  camera->unknown_25c = (int)TextFile_ReadInt(&loader->file);
  camera->unknown_258 = (int)TextFile_ReadInt(&loader->file);
  camera->unknown_25a = (int)TextFile_ReadInt(&loader->file);
  point.x = (int)TextFile_ReadInt(&loader->file);
  point.z = -(int)TextFile_ReadInt(&loader->file);
  point.y = (int)TextFile_ReadInt(&loader->file);
  Entity_SetPosition((EntityPosition *)camera, &point);
  angle_x = TextFile_ReadInt(&loader->file);
  angle_z = TextFile_ReadInt(&loader->file);
  VCALL(camera->unknown_140, 36)(camera->unknown_140, TextFile_ReadInt(&loader->file), angle_x, -(int)angle_z);
  box_min_x = TextFile_ReadInt(&loader->file);
  box_min_z = -(int)TextFile_ReadInt(&loader->file);
  box_min_y = (int)TextFile_ReadInt(&loader->file);
  box_max_x = TextFile_ReadInt(&loader->file);
  box_max_z = -(int)TextFile_ReadInt(&loader->file);
  box_max_y = (int)TextFile_ReadInt(&loader->file);
  if (box_max_z < box_min_z) {
    swap = box_min_z;
    box_min_z = box_max_z;
    box_max_z = swap;
  }
  point.y = box_max_z;
  point.x = box_max_y;
  BoundingBox_Set((BoundingBox *)((int)camera + 176), box_min_x, (AnyData *)box_min_y, (AnyData *)box_min_z, box_max_x,
                  (AnyData *)point.x, (AnyData *)point.y);
  camera->unknown_90 = (char *)AbsInt(box_max_y - box_min_y);
  Enemy_UpdatePatrolLength((Enemy7 *)camera);
  attack_index = 0;
  do {
    attack = (Attack2 *)((int)camera + attack_index * 8);
    attack->unknown_324 = (int)TextFile_ReadInt(&loader->file);
    attack->unknown_326 = (int)TextFile_ReadInt(&loader->file);
    attack->unknown_328 = (int)TextFile_ReadInt(&loader->file);
    attack->unknown_32a = (int)TextFile_ReadInt(&loader->file);
    attack_index = (attack_index + 1) & 255;
  } while (attack_index < 3);
  TextFile_ReadString(&loader->file, text, 100);
  SecurityCamera_SetTargetName((Camera8 *)camera, text);
  view_min_x = TextFile_ReadInt(&loader->file);
  view_min_z = -(int)TextFile_ReadInt(&loader->file);
  view_min_y = TextFile_ReadInt(&loader->file);
  view_max_x = TextFile_ReadInt(&loader->file);
  view_max_z = -(int)TextFile_ReadInt(&loader->file);
  view_max_y = (int)TextFile_ReadInt(&loader->file);
  view_far_z = view_max_z;
  if (view_max_z < view_min_z) {
    view_far_z = view_min_z;
    view_near_z = view_max_z;
  }
  point.x = view_max_y;
  point.y = view_far_z;
  if (view_max_z < view_min_z) {
    view_min_z = view_near_z;
  }
  BoundingBox_Set(&camera->coder, view_min_x, view_min_y, (AnyData *)view_min_z, view_max_x, (AnyData *)point.x,
                  (AnyData *)point.y);
}

void LevelLoader_ReadThuggishSplicer(LevelLoader *loader, Splicer20 *splicer) {
  char text[100];
  Vec3 point;
  AnyData *angle_x;
  AnyData *angle_z;
  AnyData *box_min_x;
  int box_min_z;
  int box_min_y;
  AnyData *box_max_x;
  int box_max_z;
  int box_max_y;
  int point_count;
  int i;
  unsigned int attack_index;
  Attack *attack;
  unsigned short first_attack_kind;
  signed char is_first_melee;
  BrewHelpers *helpers;
  Function copy_text;
  int swap;

  point.x = (int)TextFile_ReadInt(&loader->file);
  point.z = -(int)TextFile_ReadInt(&loader->file);
  point.y = (int)TextFile_ReadInt(&loader->file);
  Entity_SetPosition((EntityPosition *)splicer, &point);
  Enemy_AddPatrolPoint((Enemy16 *)splicer, &point);
  angle_x = TextFile_ReadInt(&loader->file);
  angle_z = TextFile_ReadInt(&loader->file);
  VCALL(splicer->unknown_228, 36)(splicer->unknown_228, TextFile_ReadInt(&loader->file), angle_x, -(int)angle_z);
  box_min_x = TextFile_ReadInt(&loader->file);
  box_min_z = -(int)TextFile_ReadInt(&loader->file);
  box_min_y = (int)TextFile_ReadInt(&loader->file);
  box_max_x = TextFile_ReadInt(&loader->file);
  box_max_z = -(int)TextFile_ReadInt(&loader->file);
  box_max_y = (int)TextFile_ReadInt(&loader->file);
  if (box_max_z < box_min_z) {
    swap = box_min_z;
    box_min_z = box_max_z;
    box_max_z = swap;
  }
  point.y = box_max_z;
  point.x = box_max_y;
  BoundingBox_Set((BoundingBox *)((int)splicer + 804), box_min_x, (AnyData *)box_min_y, (AnyData *)box_min_z, box_max_x,
                  (AnyData *)point.x, (AnyData *)point.y);
  splicer->unknown_90 = (char *)AbsInt(box_max_y - box_min_y);
  Enemy_UpdatePatrolLength((Enemy7 *)splicer);
  point_count = (int)TextFile_ReadInt(&loader->file);
  for (i = 0; i < point_count; i++) {
    point.x = (int)TextFile_ReadInt(&loader->file);
    point.z = -(int)TextFile_ReadInt(&loader->file);
    point.y = (int)TextFile_ReadInt(&loader->file);
    if (point_count != 1 || Vec3_Equals(&point, splicer->offset) == 0) {
      Enemy_AddPatrolPoint((Enemy16 *)splicer, &point);
    }
  }
  attack_index = 0;
  do {
    attack = (Attack *)((int)splicer + attack_index * 8);
    attack->unknown_240 = (int)TextFile_ReadInt(&loader->file);
    attack->unknown_242 = (int)TextFile_ReadInt(&loader->file);
    attack->unknown_244 = (int)TextFile_ReadInt(&loader->file);
    attack->unknown_246 = (int)TextFile_ReadInt(&loader->file);
    attack_index = (attack_index + 1) & 255;
    splicer->unknown_26c = 0;
  } while (attack_index < 3);
  first_attack_kind = splicer->first_attack_kind;
  if ((first_attack_kind == 1 || first_attack_kind == 0) && (splicer->unknown_24a == 1 || splicer->unknown_24a == 0) &&
      (splicer->unknown_252 == 1 || splicer->unknown_252 == 0)) {
    splicer->unknown_258 = 0;
  } else {
    splicer->unknown_258 = 1;
  }
  is_first_melee = first_attack_kind == 1 || first_attack_kind == 0;
  splicer->unknown_258 = 1;
  if (!is_first_melee) {
    splicer->unknown_25c = 0;
  } else {
    splicer->unknown_25c = 1;
  }
  if (splicer->unknown_24a != 1 && splicer->unknown_24a != 0) {
    splicer->unknown_260 = 0;
  } else {
    splicer->unknown_260 = 1;
  }
  if (splicer->unknown_252 != 1 && splicer->unknown_252 != 0) {
    splicer->unknown_264 = 0;
  } else {
    splicer->unknown_264 = 1;
  }
  TextFile_ReadLine(&loader->file, text, 100);
  Splicer_AttachMask3((Splicer8 *)splicer, ATOI(text) & 255);
  TextFile_ReadLine(&loader->file, text, 100);
  if ((unsigned int)(STRLEN(text) & 255) > 1) {
    helpers = GET_HELPER();
    copy_text = helpers->strcpy;
    copy_text(splicer->unknown_3a0, text);
  }
  TextFile_ReadLine(&loader->file, text, 100);
  if (STRCMP(text, "false") == 0) {
    splicer->unknown_7c = 0;
  } else {
    splicer->unknown_7c = 1;
  }
  Enemy_PlaceForCutscene((Enemy3 *)splicer);
}

// Reads a trigger area and the list of things that happen when the player steps into it.
void LevelLoader_ReadTrigger(LevelLoader *loader, TriggerZone *trigger) {
  char text[100];
  int corner[4];
  Vec3 end_corner;
  Vec3 direction;
  char cleared_text[64];
  char scene_file[100];
  int is_flag_set;
  short repeat_value;
  int action_total;
  int i;
  TriggerAction *action;
  unsigned int needed_count;
  unsigned int new_capacity;
  int action_slot;
  CheckEntry *delay_slot;
  CheckEntry *duration_slot;
  CheckEntry *message_slot;
  TriggerAction *message_action;
  BrewHelpers *helpers;
  int move_first_offset;
  CheckEntry *move_slot;
  int move_second_offset;
  BrewHelpers *helpers2;
  CheckEntry *show_slot;
  short render_repeat;
  CheckEntry *hide_slot;
  CheckEntry *scene_slot;
  int scene_number;
  int saved_position;
  int saved_data;
  int saved_length;
  int is_fourth_scene;
  TriggerAction **door_actions;
  CheckEntry *door_slot;
  TriggerAction *plain_action;
  TriggerAction **spawn_actions;
  CheckEntry *spawn_slot;
  TriggerAction *text_action;
  CheckEntry *load_slot;
  TriggerAction **exit_actions;
  CheckEntry *exit_slot;
  TriggerAction *late_action;
  TriggerAction **entry_actions;
  CheckEntry *entry_slot;
  CheckEntry *radio_slot;
  CheckEntry *first_value_slot;
  CheckEntry *second_value_slot;
  TriggerAction **objective_actions;
  CheckEntry *objective_slot;
  TriggerAction **lower_actions;
  CheckEntry *lower_slot;
  TriggerAction **resume_actions;
  CheckEntry *resume_slot;
  TriggerAction **lock_actions;
  CheckEntry *lock_slot;
  TriggerAction **unlock_actions;
  CheckEntry *unlock_slot;
  TriggerAction **remove_door_actions;
  CheckEntry *remove_door_slot;
  TriggerAction **light_actions;
  CheckEntry *light_slot;
  TriggerAction **acquire_actions;
  CheckEntry *acquire_slot;
  TriggerAction **enable_actions;
  CheckEntry *enable_slot;
  CheckEntry *disable_slot;
  TriggerAction **open_cover_actions;
  CheckEntry *open_cover_slot;
  TriggerAction **close_cover_actions;
  CheckEntry *close_cover_slot;
  TriggerAction **after_scene_actions;
  CheckEntry *after_scene_slot;
  TriggerAction **airlock_off_actions;
  CheckEntry *airlock_off_slot;
  TriggerAction **waterfall_actions;
  CheckEntry *waterfall_slot;
  TriggerAction **lever_actions;
  CheckEntry *lever_slot;
  TriggerAction **airlock_on_actions;
  CheckEntry *airlock_on_slot;
  TriggerAction **light_on_actions;
  CheckEntry *light_on_slot;
  TriggerAction **light_off_actions;
  CheckEntry *light_off_slot;
  TriggerAction **foot_light_actions;
  CheckEntry *foot_light_slot;
  CheckEntry *play_sound_slot;
  CheckEntry *stop_sound_slot;
  CheckEntry *sister_slot;
  CheckEntry *drop_slot;
  int zero;
  int low_z;
  int high_z;
  BrewHelpers *helpers3;
  short text_type;
  short late_type;
  short plain_type;
  short message_type;
  int *count_field;

  Entity_SetType((EntityView5 *)trigger, 24);
  is_flag_set = (int)TextFile_ReadInt(&loader->file);
  if (is_flag_set != 0) {
    is_flag_set = 1;
  }
  trigger->is_repeating = is_flag_set;
  repeat_value = (short)(int)TextFile_ReadInt(&loader->file);
  if (repeat_value == 0) {
    repeat_value = 1;
  }
  trigger->repeat_value = repeat_value;
  action_total = (int)TextFile_ReadInt(&loader->file);
  corner[3] = (short)action_total;
  trigger->action_total = action_total;
  if (corner[3] != 0) {
    count_field = &trigger->action_count;
    *count_field = 0;
    for (i = 0; i < corner[3]; i = (short)(i + 1)) {
      action = TriggerAction_Create(NULL);
      needed_count = trigger->action_count + 1;
      if (*(unsigned int *)&trigger->action_capacity < needed_count) {
        new_capacity = trigger->action_capacity + trigger->action_growth;
        trigger->action_capacity = new_capacity;
        if (new_capacity < needed_count) {
          trigger->action_capacity = needed_count;
        }
        trigger->actions = REALLOC(trigger->actions, trigger->action_capacity * 4);
      }
      action_slot = trigger->action_count;
      trigger->action_count = action_slot + 1;
      trigger->actions[action_slot] = action;
      STRCPY(cleared_text, table_54);
      TextFile_ReadString(&loader->file, text, 100);
      TriggerZone_SetActionName((int)trigger, i, (int)text);
      if (STRCMP(text, "MESSAGE") == 0) {
        delay_slot = (CheckEntry *)&trigger->actions[i];
        TriggerAction_SetDelay(delay_slot->action, (short)(int)TextFile_ReadInt(&loader->file));
        duration_slot = (CheckEntry *)&trigger->actions[i];
        TriggerAction_SetRepeatCount(duration_slot->action, (short)(int)TextFile_ReadInt(&loader->file));
        trigger->angle_x = TextFile_ReadInt(&loader->file);
        message_slot = (CheckEntry *)&trigger->actions[i];
        message_action = message_slot->action;
        message_type = 0;
        message_action->kind = message_type;
      } else if (STRCMP(text, "MOVE") == 0) {
        TextFile_ReadString(&loader->file, text, 100);
        helpers = GET_HELPER();
        move_first_offset = (int)trigger + 25 * i * 4;
        if ((unsigned int)(STRLEN(text) & 255) > 1) {
          helpers->strcpy(move_first_offset + 1376, text);
        } else {
          helpers->strcpy(move_first_offset + 1376, "none");
        }
        move_slot = (CheckEntry *)&trigger->actions[i];
        move_slot->action->kind = 2;
        TextFile_ReadString(&loader->file, text, 100);
        move_second_offset = (int)trigger + 25 * i * 4;
        helpers2 = GET_HELPER();
        if ((unsigned int)(STRLEN(text) & 255) > 1) {
          helpers2->strcpy(move_second_offset + 1876, text);
        } else {
          helpers2->strcpy(move_second_offset + 1876, "none");
        }
      read_timing:;
        first_value_slot = (CheckEntry *)&trigger->actions[i];
        TriggerAction_SetDelay(first_value_slot->action, (short)(int)TextFile_ReadInt(&loader->file));
        second_value_slot = (CheckEntry *)&trigger->actions[i];
        TriggerAction_SetRepeatCount(second_value_slot->action, (short)(int)TextFile_ReadInt(&loader->file));
      } else if (STRCMP(text, "RENDER_ON") == 0) {
        TextFile_ReadString(&loader->file, text, 100);
        show_slot = (CheckEntry *)&trigger->actions[i];
        show_slot->action->kind = 3;
        trigger->start_delay = (int)TextFile_ReadInt(&loader->file);
        render_repeat = (short)(int)TextFile_ReadInt(&loader->file);
        if (render_repeat == 0) {
          render_repeat = 1;
        }
      set_repeat:;
        trigger->repeat_value = render_repeat;
      read_target:;
        TextFile_ReadLine(&loader->file, text, 100);
        TriggerZone_SetTargetName((int)trigger, i, (int)text);
      } else {
        if (STRCMP(text, "RENDER_OFF") == 0) {
          TextFile_ReadString(&loader->file, text, 100);
          hide_slot = (CheckEntry *)&trigger->actions[i];
          hide_slot->action->kind = 4;
          trigger->start_delay = (int)TextFile_ReadInt(&loader->file);
          render_repeat = (short)(int)TextFile_ReadInt(&loader->file);
          if (render_repeat == 0) {
            render_repeat = 1;
          }
          goto set_repeat;
        }
        if (STRCMP(text, "CUT_SCENE") == 0) {
          scene_slot = (CheckEntry *)&trigger->actions[i];
          scene_slot->action->kind = 5;
          scene_number = (int)TextFile_ReadInt(&loader->file);
          if ((short)scene_number < 100) {
            STRCPY(scene_file, (int)loader + (short)scene_number * 30 + 5);
            saved_position = loader->file.read_position;
            saved_data = (int)loader->file.data;
            saved_length = (int)loader->file.length;
            if ((short)scene_number != 4) {
              is_fourth_scene = 0;
            } else {
              is_fourth_scene = 1;
            }
            LevelLoader_LoadCutscene(loader, (Model *)PlayingScreen_Create(NULL, scene_file, is_fourth_scene));
            loader->unknown_4 = (signed char)(loader->unknown_4 + 1);
            loader->file.data = (char *)saved_data;
            loader->file.length = (AnyData *)saved_length;
            loader->file.read_position = saved_position;
            SPRINTF(text, "%d", (short)scene_number);
          store_target:;
            TriggerZone_SetTargetName((int)trigger, i, (int)text);
            goto read_timing;
          }
          SPRINTF(text, "%d", (short)scene_number);
          TriggerZone_SetTargetName((int)trigger, i, (int)text);
          TextFile_ReadInt(&loader->file);
          TextFile_ReadInt(&loader->file);
        } else if (STRCMP(text, "DOOR_OPEN") == 0) {
          door_actions = trigger->actions;
          door_slot = (CheckEntry *)&door_actions[i];
          plain_action = door_slot->action;
          plain_type = 6;
        set_plain_type:;
          plain_action->kind = plain_type;
        read_plain_target:;
          TextFile_ReadString(&loader->file, text, 100);
          TriggerZone_SetTargetName((int)trigger, i, (int)text);
        } else {
          if (STRCMP(text, "SPAWN") == 0) {
            spawn_actions = trigger->actions;
            spawn_slot = (CheckEntry *)&spawn_actions[i];
            text_action = spawn_slot->action;
            text_type = 7;
          set_text_type:;
            text_action->kind = text_type;
            TextFile_ReadString(&loader->file, text, 100);
            goto store_target;
          }
          if (STRCMP(text, "ON_LEVEL_LOAD") == 0) {
            load_slot = (CheckEntry *)&trigger->actions[i];
            load_slot->action->kind = 1;
            TextFile_ReadString(&loader->file, text, 100);
            if ((unsigned int)(STRLEN(text) & 255) > 1) {
              STRCPY((int)trigger + 25 * i * 4 + 376, text);
            }
          } else {
            if (STRCMP(text, "ON_LEVEL_EXIT") == 0) {
              exit_actions = trigger->actions;
              exit_slot = (CheckEntry *)&exit_actions[i];
              late_action = exit_slot->action;
              late_type = 8;
            set_late_type:;
              late_action->kind = late_type;
              goto read_target;
            }
            if (STRCMP(text, "ON_LEVEL_ENTRY") == 0) {
              entry_actions = trigger->actions;
              entry_slot = (CheckEntry *)&entry_actions[i];
              late_action = entry_slot->action;
              late_type = 14;
              goto set_late_type;
            }
            if (STRCMP(text, "RADIO_MESSAGE") == 0) {
              radio_slot = (CheckEntry *)&trigger->actions[i];
              text_action = radio_slot->action;
              text_type = 9;
              goto set_text_type;
            }
            if (STRCMP(text, "OBJECTIVE") == 0) {
              objective_actions = trigger->actions;
              objective_slot = (CheckEntry *)&objective_actions[i];
              plain_action = objective_slot->action;
              plain_type = 10;
              goto set_plain_type;
            }
            if (STRCMP(text, "LOWER_WEAPON") == 0) {
              lower_actions = trigger->actions;
              lower_slot = (CheckEntry *)&lower_actions[i];
              message_action = lower_slot->action;
              message_type = 11;
              message_action->kind = message_type;
            } else if (STRCMP(text, "DROP_WEAPON") == 0) {
            drop_weapon:;
              drop_slot = (CheckEntry *)&trigger->actions[i];
              message_action = drop_slot->action;
              message_type = 12;
              message_action->kind = message_type;
            } else if (STRCMP(text, "RESUME_WEAPON") == 0) {
              resume_actions = trigger->actions;
              resume_slot = (CheckEntry *)&resume_actions[i];
              message_action = resume_slot->action;
              message_type = 13;
              message_action->kind = message_type;
            } else {
              if (STRCMP(text, "LOCK_DOOR") == 0) {
                lock_actions = trigger->actions;
                lock_slot = (CheckEntry *)&lock_actions[i];
                late_action = lock_slot->action;
                late_type = 15;
                goto set_late_type;
              }
              if (STRCMP(text, "UNLOCK_DOOR") == 0) {
                unlock_actions = trigger->actions;
                unlock_slot = (CheckEntry *)&unlock_actions[i];
                late_action = unlock_slot->action;
                late_type = 16;
                goto set_late_type;
              }
              if (STRCMP(text, "REMOVE_DOOR") == 0) {
                remove_door_actions = trigger->actions;
                remove_door_slot = (CheckEntry *)&remove_door_actions[i];
                late_action = remove_door_slot->action;
                late_type = 20;
                goto set_late_type;
              }
              if (STRCMP(text, "LIGHT_EFFECT") == 0) {
                light_actions = trigger->actions;
                light_slot = (CheckEntry *)&light_actions[i];
                message_action = light_slot->action;
                message_type = 17;
                message_action->kind = message_type;
              } else if (STRCMP(text, "REMOVE_WEAPONS") != 0) {
                if (STRCMP(text, "AQUIRE_WEAPONS") == 0) {
                  acquire_actions = trigger->actions;
                  acquire_slot = (CheckEntry *)&acquire_actions[i];
                  message_action = acquire_slot->action;
                  message_type = 21;
                  message_action->kind = message_type;
                } else {
                  if (STRCMP(text, "ENABLE_TRIGGER") == 0) {
                    enable_actions = trigger->actions;
                    enable_slot = (CheckEntry *)&enable_actions[i];
                    late_action = enable_slot->action;
                    late_type = 18;
                    goto set_late_type;
                  }
                  if (STRCMP(text, "DISABLE_TRIGGER") == 0) {
                    disable_slot = (CheckEntry *)&trigger->actions[i];
                    late_action = disable_slot->action;
                    late_type = 19;
                    goto set_late_type;
                  }
                  if (STRCMP(text, "OPEN_SLIT_COVER") == 0) {
                    open_cover_actions = trigger->actions;
                    open_cover_slot = (CheckEntry *)&open_cover_actions[i];
                    plain_action = open_cover_slot->action;
                    plain_type = 22;
                    goto set_plain_type;
                  }
                  if (STRCMP(text, "CLOSE_SLIT_COVER") == 0) {
                    close_cover_actions = trigger->actions;
                    close_cover_slot = (CheckEntry *)&close_cover_actions[i];
                    plain_action = close_cover_slot->action;
                    plain_type = 23;
                    goto set_plain_type;
                  }
                  if (STRCMP(text, "LEVEL_1A_AFTER_CUTSCENE") == 0) {
                    after_scene_actions = trigger->actions;
                    after_scene_slot = (CheckEntry *)&after_scene_actions[i];
                    message_action = after_scene_slot->action;
                    message_type = 24;
                    message_action->kind = message_type;
                  } else if (STRCMP(text, "LEVEL_1A_AIRLOCK_DEACT") == 0) {
                    airlock_off_actions = trigger->actions;
                    airlock_off_slot = (CheckEntry *)&airlock_off_actions[i];
                    message_action = airlock_off_slot->action;
                    message_type = 26;
                    message_action->kind = message_type;
                  } else if (STRCMP(text, "LEVEL_1B_WATERFALL") == 0) {
                    waterfall_actions = trigger->actions;
                    waterfall_slot = (CheckEntry *)&waterfall_actions[i];
                    message_action = waterfall_slot->action;
                    message_type = 27;
                    message_action->kind = message_type;
                  } else if (STRCMP(text, "LEVEL_2A_LEVER_ACT") == 0) {
                    lever_actions = trigger->actions;
                    lever_slot = (CheckEntry *)&lever_actions[i];
                    message_action = lever_slot->action;
                    message_type = 28;
                    message_action->kind = message_type;
                  } else if (STRCMP(text, "LEVEL_1A_AIRLOCK_ACT") == 0) {
                    airlock_on_actions = trigger->actions;
                    airlock_on_slot = (CheckEntry *)&airlock_on_actions[i];
                    message_action = airlock_on_slot->action;
                    message_type = 29;
                    message_action->kind = message_type;
                  } else if (STRCMP(text, "LEVEL_2B_SHOTGUN_SEQ_LIGHT_ON") == 0) {
                    light_on_actions = trigger->actions;
                    light_on_slot = (CheckEntry *)&light_on_actions[i];
                    message_action = light_on_slot->action;
                    message_type = 31;
                    message_action->kind = message_type;
                  } else if (STRCMP(text, "LEVEL_2B_SHOTGUN_SEQ_LIGHT_OFF") == 0) {
                    light_off_actions = trigger->actions;
                    light_off_slot = (CheckEntry *)&light_off_actions[i];
                    message_action = light_off_slot->action;
                    message_type = 30;
                    message_action->kind = message_type;
                  } else if (STRCMP(text, "FOOT_LIGHT_AUTO_LOCK") == 0) {
                    foot_light_actions = trigger->actions;
                    foot_light_slot = (CheckEntry *)&foot_light_actions[i];
                    message_action = foot_light_slot->action;
                    message_type = 32;
                    message_action->kind = message_type;
                  } else {
                    if (STRCMP(text, "PLAY_SND") == 0) {
                      play_sound_slot = (CheckEntry *)&trigger->actions[i];
                      play_sound_slot->action->kind = 25;
                      goto read_plain_target;
                    }
                    if (STRCMP(text, "STOP_SOUND") == 0) {
                      stop_sound_slot = (CheckEntry *)&trigger->actions[i];
                      plain_action = stop_sound_slot->action;
                      plain_type = 33;
                      goto set_plain_type;
                    }
                    if (STRCMP(text, "ANOTHER_LITTLESISTER") == 0) {
                      sister_slot = (CheckEntry *)&trigger->actions[i];
                      message_action = sister_slot->action;
                      message_type = 34;
                      message_action->kind = message_type;
                    }
                  }
                }
              } else {
                goto drop_weapon;
              }
            }
          }
        }
      }
    }
  }
  *corner = (int)TextFile_ReadInt(&loader->file);
  corner[2] = -(int)TextFile_ReadInt(&loader->file);
  corner[1] = (int)TextFile_ReadInt(&loader->file);
  Entity_SetPosition((EntityPosition *)trigger, (Vec3 *)corner);
  zero = 0;
  TextFile_ReadInt(&loader->file);
  TextFile_ReadInt(&loader->file);
  TextFile_ReadInt(&loader->file);
  *corner = (int)TextFile_ReadInt(&loader->file);
  corner[2] = -(int)TextFile_ReadInt(&loader->file);
  corner[1] = (int)TextFile_ReadInt(&loader->file);
  end_corner.x = (int)TextFile_ReadInt(&loader->file);
  end_corner.z = -(int)TextFile_ReadInt(&loader->file);
  end_corner.y = (int)TextFile_ReadInt(&loader->file);
  if (end_corner.z < corner[2]) {
    low_z = end_corner.z;
    high_z = corner[2];
    corner[2] = low_z;
    end_corner.z = high_z;
  }
  TriggerZone_SetMinCorner(trigger, (Corner *)corner);
  TriggerZone_SetMaxCorner(trigger, &end_corner);
  BoundingBox_Set(&trigger->bounds, (AnyData *)*corner, (AnyData *)corner[1], (AnyData *)corner[2],
                  (AnyData *)end_corner.x, (AnyData *)end_corner.y, (AnyData *)end_corner.z);
  Vec3_Subtract(&direction, &end_corner, (Vec3 *)corner);
  Vec3_Length(&direction);
  TextFile_ReadString(&loader->file, text, 100);
  TriggerZone_SetName(trigger, text);
  if (TextFile_ReadInt(&loader->file) == NULL) {
    TriggerZone_Enable((Trigger *)trigger);
  } else {
    TriggerZone_Disable((Trigger4 *)trigger);
  }
  TextFile_ReadString(&loader->file, text, 100);
  TextFile_ReadString(&loader->file, text, 100);
  helpers3 = GET_HELPER();
  if (STRCMP(text, "true") == 0) {
    Level_AddActiveEntity(helpers3->GetAppInstance()->game->level, (Entity *)trigger);
  } else {
    Level_AddActiveEntity(helpers3->GetAppInstance()->game->level, (Entity *)trigger);
    trigger->is_stunned = zero;
  }
}

void LevelLoader_ReadTurret(LevelLoader *loader, Turret *turret) {
  char text[100];
  Vec3 point;
  AnyData *angle_x;
  int angle_z;
  AnyData *angle_y;
  AnyData *box_min_x;
  int box_min_z;
  int box_min_y;
  AnyData *box_max_x;
  int box_max_z;
  int box_max_y;
  unsigned int attack_index;
  Attack3 *attack;
  unsigned short attack_kind;
  int second_box;
  AnyData *view_min_x;
  int view_min_z;
  AnyData *view_min_y;
  AnyData *view_max_x;
  int view_max_z;
  int view_max_y;
  int swap;
  int view_swap;

  Entity_SetType((EntityView5 *)turret, 6);
  Turret_Load(turret, TextFile_ReadInt(&loader->file));
  point.x = (int)TextFile_ReadInt(&loader->file);
  point.z = -(int)TextFile_ReadInt(&loader->file);
  point.y = (int)TextFile_ReadInt(&loader->file);
  Entity_SetPosition((EntityPosition *)turret, &point);
  angle_x = TextFile_ReadInt(&loader->file);
  angle_z = -(int)TextFile_ReadInt(&loader->file);
  angle_y = TextFile_ReadInt(&loader->file);
  VCALL(turret->model, MODEL_SET_ROTATION)(turret->model, angle_y, angle_x, angle_z);
  VCALL(turret->base_model, MODEL_SET_ROTATION)(turret->base_model, angle_y, angle_x, angle_z);
  Turret_CopyRotationToBase((Turret4 *)turret);
  box_min_x = TextFile_ReadInt(&loader->file);
  box_min_z = -(int)TextFile_ReadInt(&loader->file);
  box_min_y = (int)TextFile_ReadInt(&loader->file);
  box_max_x = TextFile_ReadInt(&loader->file);
  box_max_z = -(int)TextFile_ReadInt(&loader->file);
  box_max_y = (int)TextFile_ReadInt(&loader->file);
  if (box_max_z < box_min_z) {
    swap = box_min_z;
    box_min_z = box_max_z;
    box_max_z = swap;
  }
  point.y = box_max_z;
  point.x = box_max_y;
  BoundingBox_Set((BoundingBox *)((int)turret + 176), box_min_x, (AnyData *)box_min_y, (AnyData *)box_min_z, box_max_x,
                  (AnyData *)point.x, (AnyData *)point.y);
  Enemy_UpdatePatrolLength((Enemy7 *)turret);
  turret->height = (char *)AbsInt(box_max_y - box_min_y);
  turret->unknown_350 = 0;
  attack_index = 0;
  do {
    attack = (Attack3 *)((int)turret + attack_index * 8);
    attack->unknown_324 = (int)TextFile_ReadInt(&loader->file);
    attack->attack_kind = (int)TextFile_ReadInt(&loader->file);
    attack->unknown_328 = (int)TextFile_ReadInt(&loader->file);
    attack->unknown_32a = (int)TextFile_ReadInt(&loader->file);
    attack_kind = attack->attack_kind;
    if (attack_kind == 1 || attack_kind == 0) {
      if (attack_index == 0) {
        turret->unknown_340 = 1;
      } else if (attack_index == 1) {
        turret->unknown_344 = 1;
      } else if (attack_index == 2) {
        turret->unknown_348 = 1;
      }
    } else if (attack_index == 0) {
      turret->unknown_340 = 0;
    } else if (attack_index == 1) {
      turret->unknown_344 = 0;
    } else if (attack_index == 2) {
      turret->unknown_348 = 0;
    }
    attack_index = (attack_index + 1) & 255;
  } while (attack_index < 3);
  if ((turret->unknown_326 == 1 || turret->unknown_326 == 0) &&
      (turret->unknown_32e == 1 || turret->unknown_32e == 0) &&
      (turret->unknown_336 == 1 || turret->unknown_336 == 0)) {
    turret->unknown_33c = 0;
  } else {
    turret->unknown_33c = 1;
  }
  turret->unknown_33c = 1;
  TextFile_ReadString(&loader->file, text, 100);
  second_box = (int)turret + 608;
  if (STRCMP(text, "none") == 0) {
    point.x = 0;
    point.y = 0;
    view_min_x = NULL;
    view_min_y = NULL;
    view_min_z = 0;
    view_max_x = NULL;
  } else {
    view_min_x = (AnyData *)ATOI(text);
    view_min_z = -(int)TextFile_ReadInt(&loader->file);
    view_min_y = TextFile_ReadInt(&loader->file);
    view_max_x = TextFile_ReadInt(&loader->file);
    view_max_z = -(int)TextFile_ReadInt(&loader->file);
    view_max_y = (int)TextFile_ReadInt(&loader->file);
    if (view_max_z < view_min_z) {
      view_swap = view_max_z;
      view_max_z = view_min_z;
      view_min_z = view_swap;
    }
    point.x = view_max_y;
    point.y = view_max_z;
  }
  BoundingBox_Set((BoundingBox *)second_box, view_min_x, view_min_y, (AnyData *)view_min_z, view_max_x,
                  (AnyData *)point.x, (AnyData *)point.y);
  TextFile_ReadInt(&loader->file);
  Turret_SetState(turret, 0);
  turret->unknown_258 = (int)TextFile_ReadInt(&loader->file);
  turret->unknown_25a = (int)TextFile_ReadInt(&loader->file);
  TextFile_NextLine(&loader->file);
  turret->unknown_25c = (int)TextFile_ReadInt(&loader->file);
}

// Reads a vending machine and the list of things it sells.
void LevelLoader_ReadVendingMachine(LevelLoader *loader, VendingMachine *machine) {
  AnyData text;
  int item_name;
  AnyData *number_text;
  int *line_text;
  int part_text;
  AnyData *machine_number;
  AnyData *angle_x;
  AnyData *angle_z;
  AnyData *box_min_x;
  int box_min_z;
  AnyData *box_min_y;
  int box_max_x;
  int box_max_z;
  AnyData *box_max_y;
  int far_z;
  int near_z;
  int item_index;
  int line_length;
  int *old_line;
  NameBuffer *first_delimiter;
  NameBuffer *second_delimiter;
  NameBuffer *third_delimiter;
  int finished_name_part;
  int finished_price_part;
  int price;
  int finished_quantity_part;
  int quantity;
  int finished_type_part;
  int item_type;
  int *finished_line;
  AnyData *finished_number;
  int finished_name;

  Entity_SetType((EntityView5 *)machine, 23);
  machine_number = TextFile_ReadInt(&loader->file);
  text.unknown_68 = (Block36 *)((int)machine + 256);
  machine->machine_kind = (int)machine_number - 1;
  VendingMachine_LoadModel(machine, (int)machine + 256);
  line_text = (int *)TextFile_ReadInt(&loader->file);
  item_name = -(int)TextFile_ReadInt(&loader->file);
  number_text = TextFile_ReadInt(&loader->file);
  Entity_SetPosition((EntityPosition *)machine, (Vec3 *)&line_text);
  CollisionWorld_UpdateEntitySector(GetApp()->game->level->collision, (Entity *)machine);
  angle_x = TextFile_ReadInt(&loader->file);
  angle_z = TextFile_ReadInt(&loader->file);
  VCALL(machine->model, MODEL_SET_ROTATION)(machine->model, TextFile_ReadInt(&loader->file), angle_x, -(int)angle_z);
  box_min_x = TextFile_ReadInt(&loader->file);
  box_min_z = -(int)TextFile_ReadInt(&loader->file);
  box_min_y = TextFile_ReadInt(&loader->file);
  box_max_x = (int)TextFile_ReadInt(&loader->file);
  box_max_z = -(int)TextFile_ReadInt(&loader->file);
  box_max_y = TextFile_ReadInt(&loader->file);
  machine->box_min_z = box_min_z;
  machine->box_max_x = box_max_x;
  machine->angle_x_3 = box_max_y;
  machine->box_max_z = box_max_z;
  far_z = box_max_z;
  near_z = 0;
  if (box_max_z < box_min_z) {
    far_z = box_min_z;
    near_z = box_max_z;
  }
  machine->angle_x = box_min_x;
  machine->angle_x_2 = box_min_y;
  part_text = far_z;
  if (box_max_z < box_min_z) {
    box_min_z = near_z;
  }
  BoundingBox_Set((BoundingBox *)((int)machine + 524), box_min_x, box_min_y, (AnyData *)box_min_z, (AnyData *)box_max_x,
                  box_max_y, (AnyData *)part_text);
  item_index = 0;
  TextFile_ReadString(&loader->file, (char *)&text, 100);
  item_name = 0;
  number_text = NULL;
  line_text = NULL;
  if (STRCMP(&text, "undefined") != 0 && STRCMP(&text, "none") != 0) {
    while (STRCMP(&text, table_54) != 0) {
      part_text = (int)&text;
      line_length = (int)String_TextLength((String *)&line_text, (char *)&text);
      if (line_text == NULL || (unsigned int)String_Capacity((String *)&line_text) < (unsigned int)line_length) {
        old_line = line_text;
        FREE(old_line);
        if (String_Allocate((String *)&line_text, line_length) == NULL) {
          goto line_copied;
        }
      }
      *line_text = (unsigned int)line_length;
      String_CopyChars((String *)&line_text, (char *)part_text);
    line_copied:;
      if (!1) {
        operator_delete_array((int)&text);
      }
      first_delimiter = (NameBuffer *)String_Find((String *)&line_text, (char *)item_delimiter, 0);
      text.unknown_64 = (short)(int)first_delimiter + 1;
      second_delimiter =
          (NameBuffer *)String_Find((String *)&line_text, (char *)item_delimiter, (short)(int)first_delimiter + 1);
      third_delimiter =
          (NameBuffer *)String_Find((String *)&line_text, (char *)item_delimiter, (short)(int)second_delimiter + 1);
      String_Substring((String *)&part_text, (String *)&line_text, 0, (short)(int)first_delimiter);
      String_Assign((BoundingBox *)&item_name, &part_text);
      finished_name_part = part_text;
      FREE(finished_name_part);
      String_Substring((String *)&part_text, (String *)&line_text, text.unknown_64, (short)(int)second_delimiter);
      String_Assign((BoundingBox *)&number_text, &part_text);
      finished_price_part = part_text;
      FREE(finished_price_part);
      price = ((short (*)())GET_HELPER()->atoi)(String_GetText((String *)&number_text));
      String_Substring((String *)&part_text, (String *)&line_text, (short)(int)second_delimiter + 1,
                       (short)(int)third_delimiter);
      String_Assign((BoundingBox *)&number_text, &part_text);
      finished_quantity_part = part_text;
      FREE(finished_quantity_part);
      quantity = (short)((short (*)())GET_HELPER()->atoi)(String_GetText((String *)&number_text));
      String_Substring((String *)&part_text, (String *)&line_text, (short)(int)third_delimiter + 1,
                       String_GetLength((String *)&line_text));
      String_Assign((BoundingBox *)&number_text, &part_text);
      finished_type_part = part_text;
      FREE(finished_type_part);
      item_type = ((short (*)())GET_HELPER()->atoi)(String_GetText((String *)&number_text));
      if (quantity < 1) {
        quantity = 1;
      }
      VendingMachine_AddItem(machine, item_index, (String *)&item_name, (short)price, quantity, (short)item_type);
      item_index = (short)(item_index + 1);
      TextFile_ReadString(&loader->file, (char *)&text, 100);
    }
    text.unknown_68->item_count = item_index;
    text.unknown_68->unknown_90 = 0;
  }
  machine->unknown_29c = (int)TextFile_ReadInt(&loader->file);
  machine->unknown_2a0 = (int)TextFile_ReadInt(&loader->file);
  machine->unknown_29e = (int)TextFile_ReadInt(&loader->file);
  finished_line = line_text;
  FREE(finished_line);
  finished_number = number_text;
  FREE(finished_number);
  finished_name = item_name;
  FREE(finished_name);
}

void LevelLoader_ReadWater(LevelLoader *loader, Water *water) {
  Vec3 point;
  int end_point[3];
  int low_z;
  int high_z;
  int patch_count;
  int i;

  point.x = (int)TextFile_ReadInt(&loader->file);
  point.z = -(int)TextFile_ReadInt(&loader->file);
  point.y = (int)TextFile_ReadInt(&loader->file);
  Entity_SetPosition((EntityPosition *)water, &point);
  TextFile_ReadInt(&loader->file);
  TextFile_ReadInt(&loader->file);
  TextFile_ReadInt(&loader->file);
  point.x = (int)TextFile_ReadInt(&loader->file);
  point.z = -(int)TextFile_ReadInt(&loader->file);
  point.y = (int)TextFile_ReadInt(&loader->file);
  *end_point = (int)TextFile_ReadInt(&loader->file);
  end_point[2] = -(int)TextFile_ReadInt(&loader->file);
  end_point[1] = (int)TextFile_ReadInt(&loader->file);
  if (end_point[2] < point.z) {
    low_z = end_point[2];
    high_z = point.z;
    point.z = low_z;
    end_point[2] = high_z;
  }
  Water_SetMinCorner(water, &point);
  Water_SetMaxCorner(water, (Corner *)end_point);
  BoundingBox_Set((BoundingBox *)((int)water + 344), (AnyData *)point.x, (AnyData *)point.y, (AnyData *)point.z,
                  (AnyData *)*end_point, (AnyData *)end_point[1], (AnyData *)end_point[2]);
  patch_count = (int)TextFile_ReadInt(&loader->file);
  if (patch_count > 0) {
    Water_AllocateVertices(water, patch_count);
    for (i = 0; i < patch_count; i = (short)(i + 1)) {
      water->vertices->offset[i].x = (int)TextFile_ReadInt(&loader->file);
      water->vertices->offset[i].z = -(int)TextFile_ReadInt(&loader->file);
      water->vertices->offset[i].y = (int)TextFile_ReadInt(&loader->file);
    }
  } else {
    Water_AllocateVertices(water, 1);
    water->vertices->offset[0].x = 0;
    water->vertices->offset[0].z = 0;
    water->vertices->offset[0].y = 0;
  }
}

int LevelLoader_SetLevelName(LevelLoader *loader, char *name) { return STRCPY(loader->level_name, name); }

void LevelLoader_SkipRecord(LevelLoader *loader) {
  char line[500];

  TextFile_ReadString(&loader->file, line, 500);
  while (STRCMP(line, item_delimiter) != 0) {
    TextFile_ReadLine(&loader->file, line, 500);
  }
}

// Throws away everything in the current level before the next one loads.
AnyData *LevelLoader_Destroy(LevelLoader *loader, int should_free) {
  int entity_count;
  int index;
  int i;
  int k;
  Sector *sector;
  int *sector_methods;
  int sector_destroy;
  AnyData *result;
  Game *game;
  unsigned int j;
  Entity **entities;
  Entity *next;
  EntitySlot *slot;
  int *entity_methods;
  int entity_destroy;

  index = 0;
  entity_count = *(int *)&GetApp()->game->entity_count;
  for (; index < (short)entity_count; index = (short)(index + 1)) {
    slot = (EntitySlot *)&GetApp()->game->entities[index];
    if (slot->entity != NULL) {
      entity_methods = slot->entity->methods;
      entity_destroy = *entity_methods;
      ((Function)(entity_destroy + (int)entity_methods))(slot->entity, 1);
    }
  }
  for (i = 0; i < (short)entity_count; i = (short)(i + 1)) {
    game = GetApp()->game;
    for (j = 1; game->entity_count > j; j = j + 1) {
      entities = game->entities;
      next = entities[j];
      *(int *)((int)&entities[j] - 4) = (int)next;
    }
    *(int *)&game->entity_count = *(int *)&game->entity_count - 1;
  }
  if (loader->sectors != NULL) {
    for (k = 0; loader->sector_count > k; k = (short)(k + 1)) {
      sector = loader->sectors[k];
      if (sector != NULL) {
        sector_methods = sector->triangle_count;
        sector_destroy = *sector_methods;
        ((Function)(sector_destroy + (int)sector_methods))(sector, 1);
      }
    }
    if (loader->sectors != NULL) {
      operator_delete_array((int)loader->sectors);
      loader->sectors = NULL;
    }
  }
  *(int *)&GetApp()->game->entity_count = 0;
  GetApp()->game->pending_sector_list.count = 0;
  GetApp()->game->sectors.count = 0;
  GetApp()->game->water_sectors.count = 0;
  Array_Destruct((int)loader + 864, (int)loader + 684, -12, (int)PointSlot_Destroy);
  result = TextFile_Destroy(&loader->file, 0);
  if (should_free != 0) {
    return (AnyData *)operator_delete((int)loader);
  }
  return result;
}

LevelPoints *LevelPoints_Create(LevelPoints *points, int kind) {
  if (points == NULL) {
    points = (LevelPoints *)operator_new(28);
    if (points == NULL) {
      points = NULL;
      return points;
    }
  }
  points->methods = (int)LevelPoints_methods;
  *(int *)&points->vec3_list = (int)Vec3List_methods;
  points->vec3_list.growth = 16;
  points->vec3_list.capacity = 0;
  points->vec3_list.items = MALLOC(0);
  points->vec3_list.count = 0;
  points->vec3_list.count = 0;
  points->kind = kind;
  LevelPoints_Load(points);
  return points;
}

int LevelPoints_Add(LevelPoints *points, Vec3 *point) {
  Vec3 copy;

  copy.x = point->x;
  copy.y = point->y;
  copy.z = point->z;
  Vec3List_Append(&points->vec3_list, &copy);
  return 0;
}

int LevelPoints_Load(LevelPoints *points) {
  char file_name[500];
  int name;
  int point[2];
  int name_text[2];
  int *files;
  int file;
  int old_name;
  int old_line;
  int file_size;
  int header_size;
  int i;
  int *header_reader;
  int *size_reader;
  int *position_reader;
  int *closer;
  int *x_reader;
  int *y_reader;
  int *z_reader;

  files = GetApp()->game->engine->files;
  SPRINTF(file_name, "points_%d.data", GetApp()->game->level_number);
  point[1] = (int)file_name;
  name = 0;
  name_text[1] = (int)file_name;
  *point = 0;
  *name_text = (int)file_name;
  String_AssignLimited((String *)&name, (ImageSource *)name_text, 0);
  if (*point != 0) {
    operator_delete_array(name_text[1]);
  }
  file = VCALL(files, FILE_OPEN)(files, &name, 1);
  old_name = name;
  FREE(old_name);
  if (file == 0) {
    return 0;
  }
  header_reader = files;
  VCALL(header_reader, 40)(&name, header_reader, file);
  old_line = name;
  FREE(old_line);
  size_reader = files;
  file_size = VCALL(size_reader, 36)(size_reader, file);
  position_reader = files;
  header_size = VCALL(position_reader, 36)(position_reader, file);
  for (i = 0; i < file_size - header_size; i++) {
    x_reader = files;
    *point = VCALL(x_reader, 36)(x_reader, file);
    y_reader = files;
    point[1] = VCALL(y_reader, 36)(y_reader, file);
    z_reader = files;
    name = VCALL(z_reader, 36)(z_reader, file);
    LevelPoints_Add(points, (Vec3 *)point);
  }
  closer = files;
  VCALL(closer, 8)(closer, file);
  return 0;
}

int LevelPoints_Destroy(LevelPoints *points, int should_free) {
  int data;

  points->methods = (int)LevelPoints_methods;
  points->vec3_list.count = 0;
  *(int *)&points->vec3_list = (int)Vec3List_methods;
  data = (int)points->vec3_list.items;
  if (data != 0) {
    data = FREE(data);
    points->vec3_list.items = NULL;
  }
  if (should_free != 0) {
    return operator_delete((int)points);
  }
  return data;
}
