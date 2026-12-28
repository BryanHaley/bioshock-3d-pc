// Reads a level's text files and creates what they describe.

#include "bioshock.h"

LevelLoader::LevelLoader() {
  TextFile_Create(&file);
  Array_Construct((int)(ColumnTiles **)((int)&file + 276), (int)&unknown_36c, 12, (int)Vec3_Create);
  load_stage = 0;
  SPRINTF(((char *)((int)this + 35)), "steinmancutscene.lvl");
  SPRINTF(((char *)((int)this + 65)), "jonnycutscene.lvl");
  SPRINTF(((char *)((int)this + 95)), "theatercutscene.lvl");
  SPRINTF(((char *)((int)this + 125)), "tenenbaumcutscene.lvl");
  SPRINTF(((char *)((int)this + 155)), "littlesisterpoke.lvl");
  SPRINTF(((char *)((int)this + 185)), "atlaswalk.lvl");
  SPRINTF(((char *)((int)this + 215)), "atlassplicerdebrisfall.lvl");
  unknown_4 = 0;
}

void LevelLoader::AddBathysphereDoor() {
  Vec3 position;
  Door *door;

  door = new Door("bathy_door");
  door->SetType(26);
  door->kind = 9;
  door->DoorLoadModel();
  position.x = 0x1b8eb43;
  position.y = -4114513;
  position.z = -23289069;
  door->SetPosition(&position);
  door->position_x.x = position.x;
  door->position_x.y = position.y;
  door->position_x.z = position.z;
  door->model->SetRotation(0, 0, 0);
  door->angle_y = NULL;
  door->angle_x_3 = NULL;
  door->angle_z = 0;
  door->is_locked = (Level *)1;
}

int LevelLoader::CopyLevelName(char *output) { return STRCPY(output, ((char *)((int)this + 320))); }

int LevelLoader::GetSceneFileName(int scene) { return (int)this + scene * 30 + 5; }

// Reads a cutscene: who is in it, where they walk and what happens at each step.
void LevelLoader::LoadCutscene(PlayingScreen *cutscene) {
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
  ThuggishSplicer *splicer;
  int splicer_skip_count;
  int i;
  int point_count;
  int j;
  unsigned int attack_index;
  Attack *attack;
  unsigned short first_attack_kind;
  signed char is_first_melee;
  Steinman *boss;
  int boss_skip_count;
  int k;
  int boss_point_count;
  int m;
  LittleSister *sister;
  AnyData *daddy_health;
  BigDaddy *daddy;
  int daddy_skip_count;
  int n;
  Tenenbaum *tenenbaum;
  int tenenbaum_skip_count;
  int p;
  AnyData *prop_kind;
  Prop *prop;
  int prop_skip_count;
  int q;
  int prop_point_count;
  int prop_point;
  AnyData *tube_kind;
  Prop *tube;
  int tube_skip_count;
  int tube_skip_index;
  int tube_point_count;
  int tube_point;
  int *prop_flag;
  int *tube_flag;

  if (file.Open(((char *)((int)cutscene + 380))) == NULL) {
    return;
  }
  file.read_position = 0;
  duration = file.ReadInt();
  AT(int, text, 100) = (int)cutscene + 256;
  *(short *)&cutscene->cutscene_id = (int)duration;
  actor_count = (int)file.ReadInt();
  AT(short, AT(int, text, 100), 88) = actor_count;
  index = 0;
  cutscene->actors = (Actors **)operator new[]((short)actor_count * 4);
  for (; AT(short, AT(int, text, 100), 88) > index; index = (short)(index + 1)) {
    file.ReadString(text, 100);
    if (STRCMP(text, actor_marker) == 0) {
      file.ReadString(text, 100);
      if (STRCMP(text, "SPLICER") == 0) {
        file.ReadString(text, 100);
        first_value = file.ReadInt();
        second_value = file.ReadInt();
        splicer = new ThuggishSplicer(text, 1);
        cutscene->actors[index] = (Actors *)splicer;
        splicer->model_4 = (int)cutscene;
        splicer->SplicerLoadModels((short)(int)second_value, (short)(int)first_value);
        splicer->is_active = 0;
        point.x = (int)file.ReadInt();
        point.z = -(int)file.ReadInt();
        point.y = (int)file.ReadInt();
        splicer->SetPosition(&point);
        point.x = (int)file.ReadInt();
        point.z = -(int)file.ReadInt();
        point.y = (int)file.ReadInt();
        splicer_skip_count = (int)file.ReadInt();
        for (i = 0; i < (short)splicer_skip_count; i = (short)(i + 1)) {
        }
        point_count = (int)file.ReadInt();
        for (j = 0; j < point_count; j++) {
          point.x = (int)file.ReadInt();
          point.z = -(int)file.ReadInt();
          point.y = (int)file.ReadInt();
          splicer->AddPatrolPoint(&point);
        }
        file.NextLine();
        file.ReadInt();
        attack_index = 0;
        do {
          attack = (Attack *)((int)splicer + attack_index * 8);
          attack->unknown_240 = (int)file.ReadInt();
          attack->unknown_242 = (int)file.ReadInt();
          attack->unknown_244 = (int)file.ReadInt();
          attack->unknown_246 = (int)file.ReadInt();
          attack_index = (attack_index + 1) & 255;
          splicer->unknown_26c = 0;
        } while (attack_index < 3);
        first_attack_kind = AT(short, splicer, 578);
        if ((first_attack_kind == 1 || first_attack_kind == 0) &&
            (AT(unsigned short, splicer, 586) == 1 || AT(unsigned short, splicer, 586) == 0) &&
            (AT(unsigned short, splicer, 594) == 1 || AT(unsigned short, splicer, 594) == 0)) {
          splicer->loot_count = 0;
        } else {
          splicer->loot_count = 1;
        }
        is_first_melee = first_attack_kind == 1 || first_attack_kind == 0;
        splicer->loot_count = 1;
        if (is_first_melee) {
          splicer->idle_state = 1;
        } else {
          splicer->idle_state = 0;
        }
        if (AT(unsigned short, splicer, 586) == 1 || AT(unsigned short, splicer, 586) == 0) {
          splicer->unknown_260 = 1;
        } else {
          splicer->unknown_260 = 0;
        }
        if (AT(unsigned short, splicer, 594) == 1 || AT(unsigned short, splicer, 594) == 0) {
          splicer->unknown_264 = 1;
        } else {
          splicer->unknown_264 = 0;
        }
        SkipRecord();
      } else if (STRCMP(text, "STEINMAN") == 0) {
        file.ReadString(text, 100);
        boss = new Steinman("Splicer_Boss_Steinman_1", 1);
        cutscene->actors[index] = (Actors *)boss;
        boss->is_active = 0;
        point.x = (int)file.ReadInt();
        point.z = -(int)file.ReadInt();
        point.y = (int)file.ReadInt();
        boss->SetPosition(&point);
        point.x = (int)file.ReadInt();
        point.y = (int)file.ReadInt();
        point.z = (int)file.ReadInt();
        boss_skip_count = (int)file.ReadInt();
        for (k = 0; k < (short)boss_skip_count; k = (short)(k + 1)) {
        }
        boss_point_count = (int)file.ReadInt();
        for (m = 0; m < boss_point_count; m++) {
          point.x = (int)file.ReadInt();
          point.z = -(int)file.ReadInt();
          point.y = (int)file.ReadInt();
          boss->AddPoint(&point);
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
        boss->is_glowing = 1;
        SkipRecord();
      } else if (STRCMP(text, "LITTLE_SISTER") == 0) {
        file.ReadString(text, 100);
        sister = new LittleSister(text, 1);
        cutscene->actors[index] = (Actors *)sister;
        sister->SetType(8);
        point.x = (int)file.ReadInt();
        point.z = -(int)file.ReadInt();
        point.y = (int)file.ReadInt();
        sister->SetPosition(&point);
        point.x = (int)file.ReadInt();
        point.y = (int)file.ReadInt();
        point.z = (int)file.ReadInt();
        SkipRecord();
      } else if (STRCMP(text, "BIG_DADDY") == 0) {
        daddy_health = file.ReadInt();
        file.ReadString(text, 100);
        daddy = new BigDaddy(text, 1);
        cutscene->actors[index] = (Actors *)daddy;
        daddy->SetType(2);
        daddy->LoadModel((AnyData *)(short)(int)daddy_health);
        point.x = (int)file.ReadInt();
        point.z = -(int)file.ReadInt();
        point.y = (int)file.ReadInt();
        daddy->SetPosition(&point);
        point.x = (int)file.ReadInt();
        point.y = (int)file.ReadInt();
        point.z = (int)file.ReadInt();
        daddy->model->SetRotation(point.x, point.y, point.z);
        daddy_skip_count = (int)file.ReadInt();
        for (n = 0; n < (short)daddy_skip_count; n = (short)(n + 1)) {
        }
        SkipRecord();
      } else if (STRCMP(text, "TENENBAUM") == 0) {
        file.ReadString(text, 100);
        tenenbaum = new Tenenbaum("Tenebaum");
        cutscene->actors[index] = (Actors *)tenenbaum;
        point.x = (int)file.ReadInt();
        point.z = -(int)file.ReadInt();
        point.y = (int)file.ReadInt();
        tenenbaum->SetPosition(&point);
        point.x = (int)file.ReadInt();
        point.y = (int)file.ReadInt();
        point.z = (int)file.ReadInt();
        tenenbaum_skip_count = (int)file.ReadInt();
        for (p = 0; p < (short)tenenbaum_skip_count; p = (short)(p + 1)) {
        }
        SkipRecord();
      }
      if (STRCMP(text, "PROP") == 0) {
        file.ReadString(text, 100);
        prop_kind = file.ReadInt();
        prop = new Prop(text, 1);
        cutscene->actors[index] = (Actors *)prop;
        prop->SetType(25);
        prop->prop_kind = (signed char)(int)prop_kind;
        prop->PropLoadModel();
        prop_flag = &prop->is_active;
        *prop_flag = 0;
        point.x = (int)file.ReadInt();
        point.z = -(int)file.ReadInt();
        point.y = (int)file.ReadInt();
        prop->SetPosition(&point);
        point.x = (int)file.ReadInt();
        point.z = -(int)file.ReadInt();
        point.y = (int)file.ReadInt();
        prop_skip_count = (int)file.ReadInt();
        for (q = 0; q < (short)prop_skip_count; q = (short)(q + 1)) {
        }
        prop_point_count = (int)file.ReadInt();
        prop_point = 0;
        while (prop_point < prop_point_count) {
          point.x = (int)file.ReadInt();
          point.z = -(int)file.ReadInt();
          prop_point++;
          point.y = (int)file.ReadInt();
        }
        SkipRecord();
      }
      if (STRCMP(text, "PNEMOTUBE") == 0) {
        file.ReadString(text, 100);
        tube_kind = file.ReadInt();
        tube = new Prop(text, 1);
        cutscene->actors[index] = (Actors *)tube;
        tube->SetType(25);
        tube->prop_kind = (signed char)(int)tube_kind;
        tube->PropLoadModel();
        tube_flag = &tube->is_active;
        *tube_flag = 0;
        file.ReadInt();
        file.ReadInt();
        file.ReadInt();
        file.ReadInt();
        file.ReadInt();
        file.ReadInt();
        tube_skip_count = (int)file.ReadInt();
        for (tube_skip_index = 0; tube_skip_index < (short)tube_skip_count;
             tube_skip_index = (short)(tube_skip_index + 1)) {
        }
        tube_point_count = (int)file.ReadInt();
        for (tube_point = 0; tube_point < tube_point_count; tube_point++) {
          file.ReadInt();
          file.ReadInt();
          file.ReadInt();
        }
        SkipRecord();
      }
    }
  }
  AT(short, AT(int, text, 100), 90) = (int)file.ReadInt();
  step_count = (int)file.ReadInt();
  AT(short, AT(int, text, 100), 92) = step_count;
  point.x = 0;
  step = 0;
  cutscene->steps = (Steps2 *)Array_New((short)step_count, 208, 1, (int)CutsceneStep_Create, point.x);
  for (; AT(short, AT(int, text, 100), 92) > step; step = (short)(step + 1)) {
    file.ReadString(text, 100);
    if (STRCMP(text, actor_marker) == 0) {
      step_slot = 13 * step;
      *(short *)((int)cutscene->steps + step_slot * 16 + 156) = (int)file.ReadInt();
      second_id_index = 0;
      *(int *)((int)cutscene->steps + step_slot * 16 + 4) = (int)file.ReadInt();
      for (; *(int *)((int)cutscene->steps + step_slot * 16 + 4) > second_id_index;
           second_id_index = (short)(second_id_index + 1)) {
        *(int *)((int)cutscene->steps + step_slot * 16 + second_id_index * 4 + 32) = (int)file.ReadInt();
      }
      first_id_index = 0;
      *(int *)((int)cutscene->steps + step_slot * 16) = (int)file.ReadInt();
      for (; *(int *)((int)cutscene->steps + step_slot * 16) > first_id_index;
           first_id_index = (short)(first_id_index + 1)) {
        *(int *)((int)cutscene->steps + step_slot * 16 + first_id_index * 4 + 8) = (int)file.ReadInt();
      }
      file.ReadString(text, 100);
      STRCPY((int)cutscene->steps + step_slot * 16 + 56, text);
      move_index = 0;
      *(short *)((int)cutscene->steps + step_slot * 16 + 158) = (int)file.ReadInt();
      for (; *(short *)((int)cutscene->steps + step_slot * 16 + 158) > move_index;
           move_index = (short)(move_index + 1)) {
        *(int *)((int)cutscene->steps + step_slot * 16 + move_index * 16 + 164) = (int)file.ReadInt();
        *(int *)((int)cutscene->steps + step_slot * 16 + move_index * 16 + 168) = (int)file.ReadInt();
        *(int *)((int)cutscene->steps + step_slot * 16 + move_index * 16 + 172) = (int)file.ReadInt();
      }
      SkipRecord();
    }
  }
  AT(short, AT(int, text, 100), 94) = (int)file.ReadInt();
  if (AT(unsigned short, AT(int, text, 100), 94) - 65280 != 255) {
    file.ReadLine(text, 100);
    STRCPY(((char *)((int)cutscene + 360)), text);
  }
}

// Loads a level a piece at a time, one step per call, so the loading screen can keep drawing.
int LevelLoader::LoadObjects(char *file_name) {
  char text[100];
  unsigned short stage;
  TextFile *file;
  int sector_count;
  unsigned int variant_count;
  unsigned int i;
  Level *level_number;
  Entity *enemy;
  Entity *object;
  App *app;
  AnyData *first_value;
  AnyData *second_value;
  int kind;
  AnyData *third_value;
  NitroSplicer *nitro_splicer;
  BigDaddy *big_daddy;
  GoalMarker *path_set;
  short next_stage;

  GetApp()->game->engine->log->Print((char *)table_54, 1);
  stage = load_stage;
  file = &this->file;
  if (stage == 0) {
    unknown_4 = 0;
    if (file->Open(file_name) != NULL) {
      load_stage = 1;
    }
  } else if (stage == 1) {
    load_stage = 2;
  } else if (stage == 2) {
    file->ReadLine(text, 100);
    file->ReadLine(text, 100);
    GetApp()->game->engine->log->Print((char *)table_54, 1);
    ReadLevelName();
    sector_count = (int)file->ReadInt();
    this->sector_count = sector_count;
    sectors = (Sector **)operator new[]((short)sector_count * 4);
    loaded_sector_count = 0;
    load_stage = 3;
  } else if (stage == 3) {
    GetApp()->game->engine->log->Print((char *)table_54, 1);
    if (ReadSector() != 0) {
      load_stage = 4;
    }
  } else if (stage == 4) {
    GetApp()->game->engine->log->Print((char *)table_54, 1);
    file->ReadLine(text, 100);
    ReadPortals();
    SkipRecord();
    file->NextLine();
    load_stage = 5;
  } else if (stage == 5) {
    variant_count = (int)file->ReadInt() & 255;
    for (i = 0; i < variant_count; i = (i + 1) & 255) {
      if (GetApp()->game->level->coming_back == i || variant_count == 1) {
        ReadPlayer();
      } else {
        file->ReadLine(text, 100);
        SkipRecord();
        file->NextLine();
      }
    }
    AT(ColumnTiles *, &this->file, 272) = NULL;
    load_stage = 6;
  } else if (stage == 6) {
    GetApp();
    object_count = (int)file->ReadInt();
    level_number = (Level *)GetApp()->game->level_number;
    loaded_object_count = 0;
    if (level_number == NULL) {
      AddBathysphereDoor();
    }
    loaded_path_count = 0;
    GetApp()->game->engine->log->Print((char *)table_54, 1);
    next_stage = (short)(*(unsigned short *)&load_stage + 1);
    load_stage = next_stage;
  } else if (loaded_object_count != object_count) {
    file->ReadString(text, 100);
    if (STRCMP(text, actor_marker) == 0) {
      file->ReadString(text, 100);
      GetApp()->game->engine->log->Print((char *)table_54, 1);
      GetApp()->game->engine->log->Print((char *)table_54, 1);
      GetApp()->game->engine->log->Print((char *)table_54, 1);
      if (STRCMP(text, "box_bigdaddy_bouncer") == 0 || STRCMP(text, "box_bigdaddy_rosie") == 0) {
        file->ReadString(text, 100);
        big_daddy = new BigDaddy(text, 0);
        ReadBigDaddy(big_daddy);
        big_daddy->is_hidden = 0;
      } else if (STRCMP(text, "box_littlesister") == 0) {
        file->ReadString(text, 100);
        ReadLittleSister(new LittleSister(text, 0));
      } else if (STRCMP(text, "box_splicer_babyjane") == 0 || STRCMP(text, "box_splicer_bread") == 0 ||
                 STRCMP(text, "box_splicer_ladysmith") == 0 || STRCMP(text, "box_splicer_dr_grossman") == 0) {
        file->ReadString(text, 100);
        first_value = file->ReadInt();
        second_value = file->ReadInt();
        kind = (int)file->ReadInt();
        third_value = file->ReadInt();
        switch ((short)kind) {
        case 4:
          nitro_splicer = new NitroSplicer(text);
          nitro_splicer->variant_2 = kind;
          nitro_splicer->Load((short)(int)first_value, (AnyData *)(short)(int)third_value);
          nitro_splicer->is_hidden = 1;
          ReadNitroSplicer(nitro_splicer);
          nitro_splicer->unknown_268 = 1;
          break;
        case 1:
          enemy = new ThuggishSplicer(text, 0);
          AT(short, enemy, 792) = kind;
          enemy->SplicerLoadModels((short)(int)first_value, (short)(int)third_value);
          AT(unsigned char, enemy, 1028) = (signed char)((short)(int)second_value - 1);
          ReadThuggishSplicer(enemy);
        activate_splicer:;
          AT(int, enemy, 616) = 1;
          enemy->is_hidden = 1;
          break;
        case 2:
          enemy = new LeadheadSplicer(text);
          AT(short, enemy, 744) = kind;
          enemy->LeadheadSplicerLoad((short)(int)first_value, (AnyData *)(short)(int)third_value);
          ReadLeadheadSplicer(enemy);
          goto activate_splicer;
        case 3:
          enemy = new NitroSplicer(text);
          AT(short, enemy, 912) = kind;
          enemy->Load((short)(int)first_value, (AnyData *)(short)(int)third_value);
          ReadNitroSplicer(enemy);
          goto activate_splicer;
        }
      } else if (STRCMP(text, "CUTSCENE") != 0) {
        if (STRCMP(text, "Box_securitybot") == 0) {
          file->ReadString(text, 100);
          enemy = new SecurityBot(text);
          ReadSecurityBot(enemy);
          enemy->is_hidden = 1;
        } else if (STRCMP(text, "Box_securitycamera") == 0) {
          file->ReadString(text, 100);
          enemy = new SecurityCamera(text);
          ReadSecurityCamera(enemy);
          enemy->is_hidden = 1;
        } else if (STRCMP(text, "box_zTRIGGER") == 0) {
          file->ReadString(text, 100);
          ReadTrigger(new TriggerZone(text));
        } else if (STRCMP(text, "box_turret") == 0) {
          file->ReadString(text, 100);
          enemy = new Turret(text);
          ReadTurret((Turret *)enemy);
          enemy->is_hidden = 1;
        } else if (STRCMP(text, "door") == 0) {
          file->ReadString(text, 100);
          file->ReadString(text, 100);
          object = new Door(text);
          ReadDoor(object);
          app = GetApp();
          app->game->level->collision->UpdateEntitySector(object);
        } else if (STRCMP(text, "props") == 0) {
          file->ReadString(text, 100);
          file->ReadString(text, 100);
          object = (Door *)new Prop(text, 0);
          ReadProp(object);
          app = GetApp();
          app->game->level->collision->UpdateEntitySector(object);
        } else if (STRCMP(text, "water") == 0) {
          file->ReadString(text, 100);
          file->ReadString(text, 100);
          ReadWater(new Water(text));
        } else if (STRCMP(text, "oil") == 0) {
          file->ReadString(text, 100);
          file->ReadString(text, 100);
          ReadOilSlick(new OilSlick(text));
        } else if (STRCMP(text, "stair") != 0) {
          if (STRCMP(text, "Lock") == 0) {
            file->ReadString(text, 100);
            object = (Door *)new Lock(text);
            ReadLock((Lock *)object);
            app = GetApp();
            app->game->level->collision->UpdateEntitySector(object);
          } else if (STRCMP(text, "vendingMachine") == 0) {
            file->ReadString(text, 100);
            ReadVendingMachine(VendingMachine_Create(NULL, text));
          } else if (STRCMP(text, "GeneticMode") == 0) {
            file->ReadString(text, 100);
            ReadGeneMachine(new GeneMachine(text, 0));
          }
        }
      }
      SkipRecord();
    }
    file->ReadString(text, 100);
    STRCMP(text, end_marker);
    loaded_object_count = *(unsigned short *)&loaded_object_count + 1;
  } else {
    if (*(unsigned short *)&loaded_path_count == 0) {
      GetApp()->game->FindEntityByName("player")->SetType(0);
      path_count = (int)file->ReadInt();
    }
    if (*(unsigned short *)&loaded_path_count == *(unsigned short *)&path_count) {
      loaded_object_count = 0;
      return 1;
    }
    file->ReadString(text, 100);
    if (STRCMP(text, actor_marker) == 0) {
      file->ReadString(text, 100);
      if (*(unsigned short *)&loaded_path_count == 0) {
        path_set = new GoalMarker(text);
        AT(int, GetApp()->game->FindEntityByName("player"), 1024) = (int)path_set;
      }
      ReadPathEntry((Path *)AT(int, GetApp()->game->FindEntityByName("player"), 1024));
      SkipRecord();
    }
    file->ReadString(text, 100);
    STRCMP(text, end_marker);
    loaded_path_count = *(unsigned short *)&loaded_path_count + 1;
  }
  return 0;
}

void LevelLoader::LoadSectorValues(char *file_name) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char line[52];
    int file[68];
  } together;
  auto &line = together.line;
  auto &file = together.file;
#else
  int file[68];
  char line[52];
#endif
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
  if (((TextFile *)file)->Open(file_name) != NULL) {
    sector_count = (int)((TextFile *)file)->ReadInt();
    if ((*(Sectors *)&GetApp()->game->list_3).count == (short)sector_count) {
      for (i = 0; i < (short)sector_count; i = (short)(i + 1)) {
        ((TextFile *)file)->ReadString(line, 2);
        ((TextFile *)file)->ReadLine(line, 10);
        first_value = (int)((TextFile *)file)->ReadInt();
        first_entry = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[i];
        first_entry->sector->unknown_300 = first_value * 0x10000;
        second_value = (int)((TextFile *)file)->ReadInt();
        second_entry = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[i];
        second_entry->sector->unknown_304 = second_value * 0x10000;
        ((TextFile *)file)->ReadString(line, 2);
      }
      point_count = (int)((TextFile *)file)->ReadInt();
      for (j = 0; j < (short)point_count; j = (short)(j + 1)) {
        ((TextFile *)file)->ReadString(line, 2);
        x = (int)((TextFile *)file)->ReadInt();
        z = (int)((TextFile *)file)->ReadInt();
        *(short *)((int)this + j * 2 + 876) = (int)((TextFile *)file)->ReadInt();
        point = (Point4 *)((int)this + j * 12);
        point->unknown_2b8 = x * 0x10000;
        point->unknown_2bc = z * 0x10000;
        ((TextFile *)file)->ReadString(line, 2);
      }
    }
  }
  ((TextFile *)file)->Destroy(0);
}

void LevelLoader::ReadBigDaddy(BigDaddy *big_daddy) {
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

  big_daddy->SetType(2);
  big_daddy->LoadModel(file.ReadInt());
  big_daddy->SetState((short)(int)file.ReadInt());
  file.ReadString(text, 100);
  BigDaddy_SetTargetName((int)big_daddy, (int)text);
  point.x = (int)file.ReadInt();
  point.z = -(int)file.ReadInt();
  point.y = (int)file.ReadInt();
  big_daddy->SetPosition(&point);
  big_daddy->AddPatrolPoint(&point);
  file.ReadInt();
  file.ReadInt();
  file.ReadInt();
  min_x = file.ReadInt();
  min_z = -(int)file.ReadInt();
  min_y = (int)file.ReadInt();
  max_x = file.ReadInt();
  max_z = -(int)file.ReadInt();
  max_y = (int)file.ReadInt();
  if (max_z < min_z) {
    swap = min_z;
    min_z = max_z;
    max_z = swap;
  }
  point.y = max_z;
  point.x = max_y;
  ((BoundingBox *)((int)big_daddy + 176))
      ->Set(min_x, (AnyData *)min_y, (AnyData *)min_z, max_x, (AnyData *)point.x, (AnyData *)point.y);
  big_daddy->height = (int)(char *)AbsInt(max_y - min_y);
  big_daddy->UpdatePatrolLength();
  point_count = (int)file.ReadInt();
  for (i = 0; i < point_count; i++) {
    point.x = (int)file.ReadInt();
    point.z = -(int)file.ReadInt();
    point.y = (int)file.ReadInt();
    big_daddy->AddPatrolPoint(&point);
  }
  file.ReadString(text, 100);
  if (STRCMP(text, "false") != 0) {
    big_daddy->is_active = 0;
    big_daddy->is_active_2 = 1;
  } else {
    big_daddy->is_active_2 = 0;
    big_daddy->is_active = 1;
  }
  file.ReadString(text, 100);
  attack_index = 0;
  do {
    attack = (Attack *)((int)big_daddy + attack_index * 8);
    attack->unknown_240 = (int)file.ReadInt();
    attack->unknown_242 = (int)file.ReadInt();
    attack->unknown_244 = (int)file.ReadInt();
    attack->unknown_246 = (int)file.ReadInt();
    attack_index = (attack_index + 1) & 255;
    big_daddy->unknown_26c = 0;
  } while (attack_index < 3);
  first_attack_kind = AT(short, big_daddy, 578);
  if ((first_attack_kind == 1 || first_attack_kind == 0) &&
      (AT(unsigned short, big_daddy, 586) == 1 || AT(unsigned short, big_daddy, 586) == 0) &&
      (AT(unsigned short, big_daddy, 594) == 1 || AT(unsigned short, big_daddy, 594) == 0)) {
    big_daddy->loot_count = 0;
  } else {
    big_daddy->loot_count = 1;
  }
  is_first_melee = first_attack_kind == 1 || first_attack_kind == 0;
  big_daddy->loot_count = 1;
  if (!is_first_melee) {
    big_daddy->idle_state = 0;
  } else {
    big_daddy->idle_state = 1;
  }
  if (AT(unsigned short, big_daddy, 586) != 1 && AT(unsigned short, big_daddy, 586) != 0) {
    big_daddy->unknown_260 = 0;
  } else {
    big_daddy->unknown_260 = 1;
  }
  if (AT(unsigned short, big_daddy, 594) != 1 && AT(unsigned short, big_daddy, 594) != 0) {
    big_daddy->unknown_264 = 0;
  } else {
    big_daddy->unknown_264 = 1;
  }
}

void LevelLoader::ReadDoor(Entity *door) {
  char text[100];
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int second_point[3];
    Vec3 point;
    char file_path[100];
  } together;
  auto &second_point = together.second_point;
  auto &point = together.point;
  auto &file_path = together.file_path;
#else
  char file_path[100];
  Vec3 point;
  int second_point[3];
#endif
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
  Entity *this_door;

  door->SetType(26);
  file.ReadInt();
  AT(unsigned char, door, 373) = (signed char)(int)file.ReadInt();
  door->DoorLoadModel();
  point.x = (int)file.ReadInt();
  point.z = -(int)file.ReadInt();
  point.y = (int)file.ReadInt();
  door->SetPosition(&point);
  zero = 0;
  AT(int, door, 1284) = point.x;
  AT(int, door, 1288) = point.y;
  AT(int, door, 1292) = point.z;
  angle_y = file.ReadInt();
  AT(AnyData *, door, 1296) = angle_y;
  angle_z = -(int)file.ReadInt();
  AT(int, door, 1304) = angle_z;
  angle_x = file.ReadInt();
  AT(AnyData *, door, 1300) = angle_x;
  AT(Model *, door, 320)->SetRotation((int)angle_x, (int)angle_y, angle_z);
  Door_TurnSecondModel((int)door, (int)angle_x);
  point.x = (int)file.ReadInt();
  point.z = -(int)file.ReadInt();
  point.y = (int)file.ReadInt();
  door->SetAreaStart(&point);
  *second_point = (int)file.ReadInt();
  second_point[2] = -(int)file.ReadInt();
  second_point[1] = (int)file.ReadInt();
  door->SetAreaEnd((SecondPoint *)second_point);
  trigger_box = (int)door + 388;
  if (AT(unsigned char, door, 373) != 5) {
    box[3] = (int)file.ReadInt();
    box_min_z = -(int)file.ReadInt();
    box[4] = (int)file.ReadInt();
    box_max_x = file.ReadInt();
    box_max_z = -(int)file.ReadInt();
    box_max_y = file.ReadInt();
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
    ((BoundingBox *)trigger_box)
        ->Set((AnyData *)box[3], (AnyData *)box[4], (AnyData *)box_min_z, (AnyData *)*box, (AnyData *)box[1],
              (AnyData *)box[2]);
    this_door = door;
    GET_POSITION(this_door, (Vec3 *)box);
    ((Vec3 *)(BaseEngine **)((int)door + 376))->Copy2((Vec3 *)box);
    pitch = AT(Model *, door, 320)->yaw;
    heading = (int)AT(Model *, door, 320)->pitch;
    if ((int)pitch >= 0x1680000) {
      pitch = (CameraNode *)((int)pitch - 0x1680000);
    }
    if ((int)pitch < 0) {
      pitch = (CameraNode *)((int)pitch + 0x1680000);
    }
    ((CameraNode *)(0x5a0000 - heading))->FixedSin();
    AT(Model *, door, 320)->pitch->FixedSin();
    cos_pitch = (int)((CameraNode *)(0x5a0000 - (int)pitch))->FixedSin();
    sin_pitch = pitch->FixedSin();
    cos_roll = (int)((CameraNode *)(0x5a0000 - (int)AT(Model *, door, 320)->roll))->FixedSin();
    small_cos_pitch = cos_pitch >> 6;
    AT(int, door, 1248) = (small_cos_pitch * ((int)AT(Model *, door, 320)->roll->FixedSin() >> 6) >> 10) * 64;
    AT(int, door, 1252) = -(int)sin_pitch;
    AT(int, door, 1244) = (small_cos_pitch * (cos_roll >> 6) >> 10) * 64;
  } else {
    size_y = (AnyData *)second_point[1];
    size_z = second_point[2];
    *box = *second_point;
    box[1] = (int)size_y;
    box[2] = size_z;
    ((BoundingBox *)trigger_box)
        ->Set((AnyData *)point.x, (AnyData *)point.y, (AnyData *)point.z, (AnyData *)*box, (AnyData *)box[1],
              (AnyData *)box[2]);
  }
  file_count = 0;
  if (AT(unsigned char, door, 373) != 5) {
    file.ReadString(text, 100);
    if (STRCMP(text, "undefined") != 0) {
      while (STRCMP(text, table_54) != 0) {
        STRCPY(file_path, ((char *)((int)this + 320)));
        STRCAT(file_path, path_separator);
        STRCAT(file_path, text);
        Door_SetTextureName((int)door, file_count, (int)file_path);
        file.ReadString(text, 100);
        file_count = (short)((unsigned short)file_count + 1);
      }
      AT(unsigned char, door, 536) = (signed char)file_count;
    } else {
      AT(unsigned char, door, 536) = 0;
    }
  } else {
    AT(unsigned char, door, 536) = 0;
  }
  file.ReadString(text, 100);
  file.ReadString(text, 100);
  file.ReadString(text, 100);
  if (STRCMP(text, "undefined") != 0 && STRCMP(text, table_55) != 0) {
    AT(Level *, door, 364) = (Level *)1;
  } else {
    AT(Level *, door, 364) = (Level *)zero;
  }
  file.ReadString(text, 100);
  if (STRCMP(text, "undefined") == 0) {
    AT(unsigned char, door, 1280) = 0;
  } else {
    AT(unsigned char, door, 1280) = (signed char)(ATOI(text) - 1);
  }
}

void LevelLoader::ReadGeneMachine(GeneMachine *machine) {
  int argument1_value;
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

  machine->SetType(31);
  file.ReadLine(text, 100);
  machine->category = (signed char)(int)file.ReadInt();
  ((VoidFunction)GeneMachine_SetTonic)(machine, (short)(int)file.ReadInt());
  machine->LoadModel(text);
  point.x = (int)file.ReadInt();
  point.z = -(int)file.ReadInt();
  point.y = (int)file.ReadInt();
  machine->SetPosition(&point);
  zero = 0;
  angle_x = file.ReadInt();
  angle_z = file.ReadInt();
  argument1_value = (int)file.ReadInt();
  machine->model->SetRotation(argument1_value, (int)angle_x, (int)angle_z);
  box_min_x = file.ReadInt();
  box_min_z = -(int)file.ReadInt();
  box_min_y = file.ReadInt();
  box_max_x = file.ReadInt();
  box_max_z = -(int)file.ReadInt();
  box_max_y = (int)file.ReadInt();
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
  ((BoundingBox *)((int)machine + 176))
      ->Set(box_min_x, box_min_y, (AnyData *)box_min_z, box_max_x, (AnyData *)point.x, (AnyData *)point.y);
  file.ReadLine(text, 100);
  machine->SetNameIfLongEnough(text);
  file.ReadLine(text, 100);
  if (STRCMP(text, "true") != 0) {
    machine->is_hidden = zero;
  } else {
    machine->is_active_2 = 1;
    machine->is_hidden = 1;
  }
}

void LevelLoader::ReadLeadheadSplicer(Entity *splicer) {
  int argument1_value;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int text[16];
    int difference[3];
    Vec3 direction;
    Vec3 point;
  } together;
  auto &text = together.text;
  auto &difference = together.difference;
  auto &direction = together.direction;
  auto &point = together.point;
#else
  Vec3 point;
  Vec3 direction;
  int difference[3];
  int text[16];
#endif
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

  point.x = (int)file.ReadInt();
  point.z = -(int)file.ReadInt();
  point.y = (int)file.ReadInt();
  splicer->SetPosition(&point);
  splicer->AddPatrolPoint(&point);
  angle_x = file.ReadInt();
  angle_z = file.ReadInt();
  argument1_value = (int)file.ReadInt();
  AT(AnimatedModel *, splicer, 552)->SetRotation(argument1_value, (int)angle_x, -(int)angle_z);
  box_min_x = file.ReadInt();
  box_min_z = -(int)file.ReadInt();
  box_min_y = (int)file.ReadInt();
  box_max_x = file.ReadInt();
  box_max_z = -(int)file.ReadInt();
  box_max_y = (int)file.ReadInt();
  if (box_max_z < box_min_z) {
    swap = box_min_z;
    box_min_z = box_max_z;
    box_max_z = swap;
  }
  text[2] = box_max_z;
  text[1] = box_max_y;
  *text = (int)box_max_x;
  ((BoundingBox *)((int)splicer + 176))
      ->Set(box_min_x, (AnyData *)box_min_y, (AnyData *)box_min_z, (AnyData *)*text, (AnyData *)text[1],
            (AnyData *)text[2]);
  splicer->height = (int)(char *)AbsInt(box_max_y - box_min_y);
  splicer->UpdatePatrolLength();
  point_count = (int)file.ReadInt();
  for (i = 0; i < point_count; i++) {
    point.x = (int)file.ReadInt();
    point.z = -(int)file.ReadInt();
    point.y = (int)file.ReadInt();
    if (i == 0) {
      ((Vec3 *)difference)->Subtract(&point, splicer->position);
      direction.Copy2((Vec3 *)difference);
      direction.Normalize();
      AT(AnimatedModel *, splicer, 552)->FaceDirection(&direction);
    }
    if (point_count != 1 || point.Equals(AT(Vec3 *, splicer, 448)) == 0) {
      splicer->AddPatrolPoint(&point);
    }
  }
  AT(short, splicer, 620) = 0;
  attack_index = 0;
  do {
    attack = (Attack *)((int)splicer + attack_index * 8);
    attack->unknown_240 = (int)file.ReadInt();
    attack->unknown_242 = (int)file.ReadInt();
    attack->unknown_244 = (int)file.ReadInt();
    attack->unknown_246 = (int)file.ReadInt();
    attack_index = (attack_index + 1) & 255;
    AT(short, splicer, 620) = 0;
  } while (attack_index < 3);
  first_attack_kind = AT(short, splicer, 578);
  if ((first_attack_kind == 1 || first_attack_kind == 0) &&
      (AT(unsigned short, splicer, 586) == 1 || AT(unsigned short, splicer, 586) == 0) &&
      (AT(unsigned short, splicer, 594) == 1 || AT(unsigned short, splicer, 594) == 0)) {
    AT(int, splicer, 600) = 0;
  } else {
    AT(int, splicer, 600) = 1;
  }
  is_first_melee = first_attack_kind == 1 || first_attack_kind == 0;
  AT(int, splicer, 600) = 1;
  if (!is_first_melee) {
    AT(int, splicer, 604) = 0;
  } else {
    AT(int, splicer, 604) = 1;
  }
  if (AT(unsigned short, splicer, 586) != 1 && AT(unsigned short, splicer, 586) != 0) {
    AT(int, splicer, 608) = 0;
  } else {
    AT(int, splicer, 608) = 1;
  }
  if (AT(unsigned short, splicer, 594) != 1 && AT(unsigned short, splicer, 594) != 0) {
    AT(int, splicer, 612) = 0;
  } else {
    AT(int, splicer, 612) = 1;
  }
  file.ReadString((char *)text, 100);
  splicer->AttachMask2(ATOI(text) & 255);
  file.ReadString((char *)text, 100);
  if ((unsigned int)(STRLEN(text) & 255) > 1) {
    helpers = (BrewHelpers *)GET_HELPER();
    copy_text = helpers->strcpy;
    copy_text(((char *)((int)splicer + 824)), text);
  }
  file.ReadString((char *)text, 100);
  if (STRCMP(text, "false") == 0) {
    splicer->is_active_2 = 0;
  } else {
    splicer->is_active_2 = 1;
  }
}

void LevelLoader::ReadLevelName() {
  char line[100];

  file.ReadLine(line, 100);
  SetLevelName(line);
}

void LevelLoader::ReadLittleSister(LittleSister *sister) {
  int argument1_value;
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

  sister->SetType(8);
  file.ReadInt();
  sister->ChangeState((int)file.ReadInt() - 1);
  point.x = (int)file.ReadInt();
  point.z = -(int)file.ReadInt();
  point.y = (int)file.ReadInt();
  sister->SetPosition(&point);
  sister->AddPatrolPoint(&point);
  sister->model->Update(0, 1);
  angle_x = file.ReadInt();
  angle_z = file.ReadInt();
  argument1_value = (int)file.ReadInt();
  sister->model->SetRotation(argument1_value, (int)angle_x, -(int)angle_z);
  box_min_x = file.ReadInt();
  box_min_z = -(int)file.ReadInt();
  box_min_y = (int)file.ReadInt();
  box_max_x = file.ReadInt();
  box_max_z = -(int)file.ReadInt();
  box_max_y = (int)file.ReadInt();
  if (box_max_z < box_min_z) {
    swap = box_min_z;
    box_min_z = box_max_z;
    box_max_z = swap;
  }
  point.y = box_max_z;
  point.x = box_max_y;
  ((BoundingBox *)((int)sister + 176))
      ->Set(box_min_x, (AnyData *)box_min_y, (AnyData *)box_min_z, box_max_x, (AnyData *)point.x, (AnyData *)point.y);
  sister->height = (int)(char *)AbsInt(box_max_y - box_min_y);
  sister->UpdatePatrolLength();
  point_count = (int)file.ReadInt();
  for (i = 0; i < point_count; i++) {
    point.x = (int)file.ReadInt();
    point.z = -(int)file.ReadInt();
    point.y = (int)file.ReadInt();
    sister->AddPatrolPoint(&point);
  }
  file.ReadString(text, 100);
  sister->SetTargetName(text);
  file.ReadString(text, 100);
  file.ReadString(text, 100);
  file.ReadString(text, 100);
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

void LevelLoader::ReadLock(Entity *lock) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int second_point[3];
    Vec3 point;
    char text[100];
  } together;
  auto &second_point = together.second_point;
  auto &point = together.point;
  auto &text = together.text;
#else
  char text[100];
  Vec3 point;
  int second_point[3];
#endif
  AnyData *angle_x;
  int angle_z;
  AnyData *angle_y;
  int zero;
  BrewHelpers *helpers;
  Function copy_text;

  lock->SetType(30);
  AT(unsigned char, lock, 344) = (signed char)(int)file.ReadInt();
  lock->LoadModels();
  file.ReadLine(text, 100);
  STRCPY(((char *)((int)lock + 472)), text);
  point.x = (int)file.ReadInt();
  point.z = -(int)file.ReadInt();
  point.y = (int)file.ReadInt();
  lock->SetPosition(&point);
  angle_x = file.ReadInt();
  angle_z = -(int)file.ReadInt();
  angle_y = file.ReadInt();
  if (AT(Model *, lock, 320) != NULL) {
    AT(Model *, lock, 320)->SetRotation((int)angle_y, (int)angle_x, angle_z);
  }
  if (AT(AnimatedModel *, lock, 328) != NULL) {
    AT(AnimatedModel *, lock, 328)->SetRotation((int)angle_y, (int)angle_x, angle_z);
  }
  *second_point = (int)file.ReadInt();
  second_point[2] = -(int)file.ReadInt();
  second_point[1] = (int)file.ReadInt();
  lock->SetFirstVector((Matrix *)second_point);
  *second_point = (int)file.ReadInt();
  second_point[2] = -(int)file.ReadInt();
  second_point[1] = (int)file.ReadInt();
  lock->SetSecondVector((Matrix *)second_point);
  zero = 0;
  file.ReadInt();
  file.ReadString(text, 100);
  if ((unsigned int)(STRLEN(text) & 255) > 1) {
    helpers = (BrewHelpers *)GET_HELPER();
    copy_text = helpers->strcpy;
    copy_text(((char *)((int)lock + 345)), text);
  }
  file.ReadLine(text, 100);
  if (STRCMP(text, "true") != 0) {
    lock->is_hidden = zero;
  } else {
    lock->is_active_2 = 1;
    lock->is_hidden = 1;
  }
}

void LevelLoader::ReadNitroSplicer(Entity *splicer) {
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
  Entity *this_splicer;
  Entity *same_splicer;
  int swap;

  point.x = (int)file.ReadInt();
  point.z = -(int)file.ReadInt();
  point.y = (int)file.ReadInt();
  splicer->SetPosition(&point);
  kind = AT(short, splicer, 912);
  if (kind == 4) {
    this_splicer = splicer;
    if (STRCMP(this_splicer->GetName(), "Splicer_DrGrossman_1") == 0) {
      point.x = 0;
      point.z = 0;
      point.y = 0;
      splicer->SetPosition(&point);
    }
  }
  splicer->AddPatrolPoint(&point);
  angle_x = file.ReadInt();
  angle_z = file.ReadInt();
  VCALL(AT(int *, splicer, 552), 36)(AT(int *, splicer, 552), file.ReadInt(), angle_x, -(int)angle_z);
  kind_again = AT(short, splicer, 912);
  if (kind_again == 4) {
    same_splicer = splicer;
    if (STRCMP(same_splicer->GetName(), "Splicer_DrGrossman_1") == 0) {
      VCALL(AT(int *, splicer, 552), 36)(AT(int *, splicer, 552), 0, 0, 0);
    }
  }
  box_min_x = file.ReadInt();
  box_min_z = -(int)file.ReadInt();
  box_min_y = (int)file.ReadInt();
  point.z = (int)file.ReadInt();
  box_max_z = -(int)file.ReadInt();
  box_max_y = (int)file.ReadInt();
  box_max_x = point.z;
  if (box_max_z < box_min_z) {
    swap = box_max_z;
    box_max_z = box_min_z;
    box_min_z = swap;
  }
  point.x = box_max_y;
  point.y = box_max_z;
  ((BoundingBox *)((int)splicer + 176))
      ->Set(box_min_x, (AnyData *)box_min_y, (AnyData *)box_min_z, (AnyData *)box_max_x, (AnyData *)point.x,
            (AnyData *)point.y);
  splicer->height = (int)(char *)AbsInt(box_max_y - box_min_y);
  splicer->UpdatePatrolLength();
  point_count = (int)file.ReadInt();
  for (i = 0; i < point_count; i++) {
    point.x = (int)file.ReadInt();
    point.z = -(int)file.ReadInt();
    point.y = (int)file.ReadInt();
    splicer->AddPatrolPoint(&point);
  }
  attack_index = 0;
  do {
    attack = (Attack *)((int)splicer + attack_index * 8);
    attack->unknown_240 = (int)file.ReadInt();
    attack->unknown_242 = (int)file.ReadInt();
    attack->unknown_244 = (int)file.ReadInt();
    attack->unknown_246 = (int)file.ReadInt();
    attack_index = (attack_index + 1) & 255;
    AT(short, splicer, 620) = 0;
  } while (attack_index < 3);
  file.ReadLine(text, 100);
  splicer->AttachMask(ATOI(text) & 255);
  file.ReadLine(text, 100);
  if ((unsigned int)(STRLEN(text) & 255) > 1) {
    helpers = (BrewHelpers *)GET_HELPER();
    copy_text = helpers->strcpy;
    copy_text(((char *)((int)splicer + 808)), text);
  }
  file.ReadLine(text, 100);
  if (STRCMP(text, "false") == 0) {
    splicer->is_active_2 = 0;
  } else {
    splicer->is_active_2 = 1;
  }
  first_attack_kind = AT(short, splicer, 578);
  if ((first_attack_kind == 1 || first_attack_kind == 0) &&
      (AT(unsigned short, splicer, 586) == 1 || AT(unsigned short, splicer, 586) == 0) &&
      (AT(unsigned short, splicer, 594) == 1 || AT(unsigned short, splicer, 594) == 0)) {
    AT(int, splicer, 600) = 0;
  } else {
    AT(int, splicer, 600) = 1;
  }
  is_first_melee = first_attack_kind == 1 || first_attack_kind == 0;
  AT(int, splicer, 600) = 1;
  if (!is_first_melee) {
    AT(int, splicer, 604) = 0;
  } else {
    AT(int, splicer, 604) = 1;
  }
  if (AT(unsigned short, splicer, 586) != 1 && AT(unsigned short, splicer, 586) != 0) {
    AT(int, splicer, 608) = 0;
  } else {
    AT(int, splicer, 608) = 1;
  }
  if (AT(unsigned short, splicer, 594) != 1 && AT(unsigned short, splicer, 594) != 0) {
    AT(int, splicer, 612) = 0;
  } else {
    AT(int, splicer, 612) = 1;
  }
}

void LevelLoader::ReadOilSlick(OilSlick *slick) {
  Vec3 point;
  EndPoint end_point;
  int low_z;
  int high_z;
  int patch_count;
  int i;

  point.x = (int)file.ReadInt();
  point.z = -(int)file.ReadInt();
  point.y = (int)file.ReadInt() + 0xa0000;
  slick->SetPosition(&point);
  file.ReadInt();
  file.ReadInt();
  file.ReadInt();
  point.x = (int)file.ReadInt();
  point.z = -(int)file.ReadInt();
  point.y = (int)file.ReadInt();
  end_point.angle_x = file.ReadInt();
  end_point.low_z = -(int)file.ReadInt();
  end_point.angle_x_2 = file.ReadInt();
  if (end_point.low_z < point.z) {
    low_z = end_point.low_z;
    high_z = point.z;
    point.z = low_z;
    end_point.low_z = high_z;
  }
  slick->SetAreaStart2(&point);
  slick->SetAreaEnd2(&end_point);
  ((BoundingBox *)((int)slick + 320))
      ->Set((AnyData *)point.x, (AnyData *)point.y, (AnyData *)point.z, end_point.angle_x, end_point.angle_x_2,
            (AnyData *)end_point.low_z);
  patch_count = (int)file.ReadInt();
  if (patch_count > 0) {
    slick->CreatePatches(patch_count);
    for (i = 0; i < patch_count; i = (short)(i + 1)) {
      slick->patches->offset[i].x = (int)file.ReadInt();
      slick->patches->offset[i].z = -(int)file.ReadInt();
      slick->patches->offset[i].y = (int)file.ReadInt();
    }
  } else {
    slick->CreatePatches(1);
    slick->patches->offset[0].x = 0;
    slick->patches->offset[0].z = 0;
    slick->patches->offset[0].y = 0;
  }
}

void LevelLoader::ReadPathEntry(Path *path) {
  char name[100];
  Point2 point;
  int point_count;
  int i;

  point_count = (int)file.ReadInt();
  for (i = 0; i < point_count; i++) {
    point.angle_x = file.ReadInt();
    point.z = -(int)file.ReadInt();
    point.angle_x_2 = file.ReadInt();
    CutscenePath_AddPoint(path, &point, loaded_path_count);
  }
  file.ReadString(name, 100);
  CutscenePath_SetTrackTarget(path, name, loaded_path_count, (int)file.ReadInt() & 255);
}

void LevelLoader::ReadPlayer() {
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

  new_player = new Player("player");
  if (new_player->pistol != NULL) {
    pistol_upgraded = *(signed char *)&new_player->pistol->is_owned;
    if (pistol_upgraded != 0) {
      new_player->inventory.pistol_ammo = GetApp()->game->level->values->pistol_ammo_pickup;
    }
  }
  if (new_player->machine_gun != NULL) {
    machine_gun_upgraded = *(signed char *)&new_player->machine_gun->is_owned;
    if (machine_gun_upgraded != 0) {
      new_player->inventory.machine_gun_ammo = GetApp()->game->level->values->machine_gun_ammo_pickup;
    }
  }
  if (new_player->shotgun != NULL) {
    shotgun_upgraded = *(signed char *)&new_player->shotgun->is_owned;
    if (shotgun_upgraded != 0) {
      new_player->inventory.shotgun_ammo = GetApp()->game->level->values->shotgun_ammo_pickup;
    }
  }
  if (new_player->grenade_launcher != NULL) {
    launcher_upgraded = *(signed char *)&new_player->grenade_launcher->is_owned;
    if (launcher_upgraded != 0) {
      new_player->inventory.grenade_ammo = GetApp()->game->level->values->grenade_ammo_pickup;
    }
  }
  new_player->UpdateWeapons();
  file.ReadString(text, 100);
  if (STRCMP(text, actor_marker) == 0) {
    point.x = (int)file.ReadInt();
    point.z = -(int)file.ReadInt();
    point.y = (int)file.ReadInt() - 0xa0000;
    new_player->SetPosition(&point);
    file.ReadInt();
    file.ReadInt();
    heading = file.ReadInt();
    new_player->heading = heading;
    new_player->camera->SetYaw((CameraNode *)heading);
    box_min_x = file.ReadInt();
    box_min_z = -(int)file.ReadInt();
    box_min_y = file.ReadInt();
    box_max_x = file.ReadInt();
    box_max_z = -(int)file.ReadInt();
    box_max_y = (int)file.ReadInt();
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
    ((BoundingBox *)((int)new_player + 176))
        ->Set(box_min_x, box_min_y, (AnyData *)box_min_z, box_max_x, (AnyData *)point.x, (AnyData *)point.y);
    new_player->UpdatePatrolLength();
  }
  SkipRecord();
  file.ReadString(text, 100);
  STRCMP(text, end_marker);
}

void LevelLoader::ReadPortals() {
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

  record_count = (int)file.ReadInt();
  AT(int, text, 100) = (int)((char *)((int)this + 320));
  point.unknown_c = record_count & 255;
  for (i = 0; i < (unsigned int)point.unknown_c; i = (i + 1) & 255) {
    file.ReadLine(text, 100);
    if (STRCMP(text, "undefined") != 0) {
      STRCPY(full_name, AT(int, text, 100));
      STRCAT(full_name, path_separator);
      STRCAT(full_name, text);
      sector = GetApp()->game->FindSectorByName(full_name);
      if (sector != NULL) {
        new_portal = (BoundingBox *)operator new(148);
        if (new_portal != NULL) {
          Array_Construct((int)&new_portal->offset, (int)new_portal + 120, 12, (int)Vec3_Create);
        }
        sector->vita_chamber = (RevivePoint *)new_portal;
        point.angle_x = file.ReadInt();
        point.far_z = -(int)file.ReadInt();
        point.angle_x_2 = (AnyData *)((int)file.ReadInt() - 0xa0000);
        ((Vec3 *)sector->vita_chamber)->Copy2((Vec3 *)&point);
        point.far_z = (int)file.ReadInt();
        point.angle_x_2 = (AnyData *)-(int)file.ReadInt();
        point.angle_x = file.ReadInt();
        ((Vec3 *)&sector->vita_chamber->angle_x)->Copy2((Vec3 *)&point);
        box_min_x = file.ReadInt();
        box_min_z = -(int)file.ReadInt();
        box_min_y = file.ReadInt();
        box_max_x = file.ReadInt();
        box_max_z = -(int)file.ReadInt();
        box_max_y = file.ReadInt();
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
        ((BoundingBox *)&portal->offset)
            ->Set(box_min_x, box_min_y, (AnyData *)box_min_z, point.angle_x, point.angle_x_2, (AnyData *)point.far_z);
      }
    }
  }
}

void LevelLoader::ReadProp(Entity *prop) {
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
  this_prop->GetName();
  prop->SetType(25);
  AT(unsigned char, prop, 380) = (signed char)(int)file.ReadInt();
  prop->PropLoadModel();
  point.x = (int)file.ReadInt();
  point.z = -(int)file.ReadInt();
  point.y = (int)file.ReadInt();
  prop->SetPosition(&point);
  AT(Entity *, prop, 596) = (Entity *)point.x;
  AT(int, prop, 600) = point.y;
  AT(int, prop, 604) = point.z;
  ((Vec3 *)(int *)((int)prop + 584))->Copy2(&point);
  angle_y = file.ReadInt();
  AT(AnyData *, prop, 608) = angle_y;
  angle_z = file.ReadInt();
  AT(AnyData *, prop, 616) = angle_z;
  angle_x = file.ReadInt();
  AT(AnyData *, prop, 612) = angle_x;
  if (AT(AnimatedModel *, prop, 624) != NULL) {
    AT(AnimatedModel *, prop, 624)->SetRotation((int)angle_x, (int)angle_y, (int)angle_z);
  } else if (AT(Block162 *, prop, 628) != NULL) {
    methods = AT(Block162 *, prop, 628)->methods;
    method = (int)methods->method;
    METHOD(METHOD_ADDRESS(method, methods))(AT(Block162 *, prop, 628), angle_x, angle_y, angle_z);
  }
  if (AT(unsigned char, prop, 380) == 46) {
    VCALL(AT(Block162 *, prop, 628), ENTITY_IS_HACKED)(AT(Block162 *, prop, 628), 0, 0, 0);
  }
  box_min_x = file.ReadInt();
  box_min_z = -(int)file.ReadInt();
  box_min_y = (int)file.ReadInt();
  box_max_x = file.ReadInt();
  box_max_z = -(int)file.ReadInt();
  box_max_y = (int)file.ReadInt();
  if (box_max_z < box_min_z) {
    swap = box_min_z;
    box_min_z = box_max_z;
    box_max_z = swap;
  }
  point.y = box_max_z;
  point.x = box_max_y;
  ((BoundingBox *)((int)prop + 176))
      ->Set(box_min_x, (AnyData *)box_min_y, (AnyData *)box_min_z, box_max_x, (AnyData *)point.x, (AnyData *)point.y);
  prop->height = (int)(char *)AbsInt(box_max_y - box_min_y);
  AT(short, prop, 648) = (int)file.ReadInt();
  if (AT(int, prop, 644) != 0) {
    AT(int, prop, 372) = 1;
    attack_index = 0;
    do {
      attack = (Attack *)((int)prop + attack_index * 8);
      attack->unknown_14c = (int)file.ReadInt();
      attack->unknown_14e = (int)file.ReadInt();
      attack->unknown_150 = (int)file.ReadInt();
      attack->unknown_152 = (int)file.ReadInt();
      attack_index = (attack_index + 1) & 255;
      AT(short, prop, 376) = 0;
    } while (attack_index < 3);
    first_attack_kind = AT(short, prop, 334);
    if ((first_attack_kind == 1 || first_attack_kind == 0) &&
        (AT(unsigned short, prop, 342) == 1 || AT(unsigned short, prop, 342) == 0) &&
        (AT(unsigned short, prop, 350) == 1 || AT(unsigned short, prop, 350) == 0)) {
      AT(int, prop, 356) = 0;
    } else {
      AT(int, prop, 356) = 1;
    }
    is_first_melee = first_attack_kind == 1 || first_attack_kind == 0;
    AT(int, prop, 356) = 1;
    if (!is_first_melee) {
      AT(int, prop, 360) = 0;
    } else {
      AT(int, prop, 360) = 1;
    }
    if (AT(unsigned short, prop, 342) != 1 && AT(unsigned short, prop, 342) != 0) {
      AT(int, prop, 364) = 0;
    } else {
      AT(int, prop, 364) = 1;
    }
    if (AT(unsigned short, prop, 350) != 1 && AT(unsigned short, prop, 350) != 0) {
      AT(int, prop, 368) = 0;
    } else {
      AT(int, prop, 368) = 1;
    }
  }
  file.ReadLine(text, 100);
  prop->SetNameIfLongEnough(text);
  file.ReadLine(text, 100);
  if (STRCMP(text, "true") == 0) {
    prop->is_active_2 = 0;
  } else {
    prop->is_active_2 = 1;
  }
  if (GetApp()->game->level_number == 4) {
    first_tube = prop;
    if (STRCMP(first_tube->GetName(), "Prop_Pnemo_Tubes_1") != 0) {
      second_tube = prop;
      if (STRCMP(second_tube->GetName(), "Prop_Pnemo_Tubes_2") != 0) {
        goto after_tube_check;
      }
    }
    AT(int, prop, 644) = 0;
  }
after_tube_check:;
  if (AT(unsigned char, prop, 380) == 22) {
    AT(short, prop, 652) = (int)file.ReadInt();
    AT(short, prop, 650) = (int)file.ReadInt();
  }
  file.ReadLine(text, 100);
  if (STRCMP(text, "true") != 0) {
    prop->is_hidden = 0;
  } else {
    prop->is_active_2 = 1;
    prop->is_hidden = 1;
  }
}

int LevelLoader::ReadSector() {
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

  index = loaded_sector_count;
  file.ReadLine(name, 100);
  sector = new Sector(name);
  sectors = this->sectors;
  sectors[index] = sector;
  sector->LoadModel(sectors);
  GetApp()->game->engine->log->Print((char *)table_54, 1);
  box_min_x = file.ReadInt();
  box_min_z = -(int)file.ReadInt();
  box_min_y = file.ReadInt();
  box_max_x = file.ReadInt();
  box_max_z = -(int)file.ReadInt();
  box_max_y = file.ReadInt();
  far_z = box_max_z;
  box_sectors = this->sectors;
  if (box_max_z < box_min_z) {
    far_z = box_min_z;
    near_z = box_max_z;
    box_min_z = near_z;
  }
  ((BoundingBox *)((int)box_sectors[index] + 624))
      ->Set(box_min_x, box_min_y, (AnyData *)box_min_z, box_max_x, box_max_y, (AnyData *)far_z);
  file_count = 0;
  file.ReadString(name, 100);
  if (STRCMP(name, "undefined") == 0) {
    empty_sectors = this->sectors;
    empty_sectors[index]->neighbor_count = 0;
  } else {
    do {
      file_count_byte = (signed char)file_count;
      if (STRCMP(name, table_54) == 0) {
        break;
      }
      STRCPY(path, ((char *)((int)this + 320)));
      STRCAT(path, path_separator);
      STRCAT(path, name);
      Sector_SetModelName((int)this->sectors[index], file_count, (int)path);
      file.ReadString(name, 100);
      file_count = (short)((unsigned short)file_count + 1);
      file_count_byte = (signed char)((unsigned short)file_count + 1);
    } while (STRCMP(name, "none") != 0);
    *(signed char *)&this->sectors[index]->neighbor_count = file_count_byte;
  }
  if (STRCMP(name, "none") != 0) {
    file.ReadLine(name, 100);
  }
  loaded_count = loaded_sector_count;
  loaded_sector_count = loaded_count + 1;
  if ((short)(loaded_count + 1) >= sector_count) {
    return 1;
  }
  return 0;
}

void LevelLoader::ReadSecurityBot(Entity *bot) {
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

  bot->SetType(4);
  bot->SetHackStatus(file.ReadInt());
  AT(short, bot, 600) = (int)file.ReadInt();
  AT(short, bot, 602) = (int)file.ReadInt();
  point.x = (int)file.ReadInt();
  point.z = -(int)file.ReadInt();
  point.y = (int)file.ReadInt();
  bot->SetPosition(&point);
  ((Vec3 *)((int)bot + 920))->Copy2(&point);
  angle_x = file.ReadInt();
  angle_z = file.ReadInt();
  VCALL(AT(int *, bot, 320), 36)(AT(int *, bot, 320), file.ReadInt(), angle_x, -(int)angle_z);
  box_min_x = file.ReadInt();
  box_min_z = -(int)file.ReadInt();
  box_min_y = (int)file.ReadInt();
  point.z = (int)file.ReadInt();
  box_max_z = -(int)file.ReadInt();
  box_max_y = (int)file.ReadInt();
  box_max_x = point.z;
  if (box_max_z < box_min_z) {
    swap = box_max_z;
    box_max_z = box_min_z;
    box_min_z = swap;
  }
  point.x = box_max_y;
  point.y = box_max_z;
  ((BoundingBox *)((int)bot + 176))
      ->Set(box_min_x, (AnyData *)box_min_y, (AnyData *)box_min_z, (AnyData *)box_max_x, (AnyData *)point.x,
            (AnyData *)point.y);
  bot->height = (int)(char *)AbsInt(box_max_y - box_min_y);
  bot->UpdatePatrolLength();
  file.ReadString(text, 100);
  ((SecurityBot *)bot)->SecurityBotSetName(text);
  skipped_point_count = (int)file.ReadInt();
  for (i = 0; i < skipped_point_count; i++) {
    file.ReadInt();
    file.ReadInt();
    file.ReadInt();
  }
  file.ReadString(text, 100);
  if ((unsigned int)(STRLEN(text) & 255) > 1) {
    helpers = (BrewHelpers *)GET_HELPER();
    copy_text = helpers->strcpy;
    copy_text(((char *)((int)bot + 396)), text);
  }
  file.NextLine();
  file.NextLine();
  file.NextLine();
  file.NextLine();
  file.NextLine();
  file.NextLine();
  file.NextLine();
  file.NextLine();
  file.NextLine();
  file.NextLine();
  file.NextLine();
  file.NextLine();
  file.NextLine();
  AT(short, bot, 604) = (int)file.ReadInt();
}

void LevelLoader::ReadSecurityCamera(Entity *camera) {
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

  camera->SetType(5);
  AT(short, camera, 604) = (int)file.ReadInt();
  AT(short, camera, 600) = (int)file.ReadInt();
  AT(short, camera, 602) = (int)file.ReadInt();
  point.x = (int)file.ReadInt();
  point.z = -(int)file.ReadInt();
  point.y = (int)file.ReadInt();
  camera->SetPosition(&point);
  angle_x = file.ReadInt();
  angle_z = file.ReadInt();
  VCALL(AT(int *, camera, 320), 36)(AT(int *, camera, 320), file.ReadInt(), angle_x, -(int)angle_z);
  box_min_x = file.ReadInt();
  box_min_z = -(int)file.ReadInt();
  box_min_y = (int)file.ReadInt();
  box_max_x = file.ReadInt();
  box_max_z = -(int)file.ReadInt();
  box_max_y = (int)file.ReadInt();
  if (box_max_z < box_min_z) {
    swap = box_min_z;
    box_min_z = box_max_z;
    box_max_z = swap;
  }
  point.y = box_max_z;
  point.x = box_max_y;
  ((BoundingBox *)((int)camera + 176))
      ->Set(box_min_x, (AnyData *)box_min_y, (AnyData *)box_min_z, box_max_x, (AnyData *)point.x, (AnyData *)point.y);
  camera->height = (int)(char *)AbsInt(box_max_y - box_min_y);
  camera->UpdatePatrolLength();
  attack_index = 0;
  do {
    attack = (Attack2 *)((int)camera + attack_index * 8);
    attack->unknown_324 = (int)file.ReadInt();
    attack->unknown_326 = (int)file.ReadInt();
    attack->unknown_328 = (int)file.ReadInt();
    attack->unknown_32a = (int)file.ReadInt();
    attack_index = (attack_index + 1) & 255;
  } while (attack_index < 3);
  file.ReadString(text, 100);
  camera->SecurityCameraSetTargetName(text);
  view_min_x = file.ReadInt();
  view_min_z = -(int)file.ReadInt();
  view_min_y = file.ReadInt();
  view_max_x = file.ReadInt();
  view_max_z = -(int)file.ReadInt();
  view_max_y = (int)file.ReadInt();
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
  ((BoundingBox *)((int)camera + 608))
      ->Set(view_min_x, view_min_y, (AnyData *)view_min_z, view_max_x, (AnyData *)point.x, (AnyData *)point.y);
}

void LevelLoader::ReadThuggishSplicer(Entity *splicer) {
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

  point.x = (int)file.ReadInt();
  point.z = -(int)file.ReadInt();
  point.y = (int)file.ReadInt();
  splicer->SetPosition(&point);
  splicer->AddPatrolPoint(&point);
  angle_x = file.ReadInt();
  angle_z = file.ReadInt();
  VCALL(AT(int *, splicer, 552), 36)(AT(int *, splicer, 552), file.ReadInt(), angle_x, -(int)angle_z);
  box_min_x = file.ReadInt();
  box_min_z = -(int)file.ReadInt();
  box_min_y = (int)file.ReadInt();
  box_max_x = file.ReadInt();
  box_max_z = -(int)file.ReadInt();
  box_max_y = (int)file.ReadInt();
  if (box_max_z < box_min_z) {
    swap = box_min_z;
    box_min_z = box_max_z;
    box_max_z = swap;
  }
  point.y = box_max_z;
  point.x = box_max_y;
  ((BoundingBox *)((int)splicer + 804))
      ->Set(box_min_x, (AnyData *)box_min_y, (AnyData *)box_min_z, box_max_x, (AnyData *)point.x, (AnyData *)point.y);
  splicer->height = (int)(char *)AbsInt(box_max_y - box_min_y);
  splicer->UpdatePatrolLength();
  point_count = (int)file.ReadInt();
  for (i = 0; i < point_count; i++) {
    point.x = (int)file.ReadInt();
    point.z = -(int)file.ReadInt();
    point.y = (int)file.ReadInt();
    if (point_count != 1 || point.Equals(AT(Vec3 *, splicer, 448)) == 0) {
      splicer->AddPatrolPoint(&point);
    }
  }
  attack_index = 0;
  do {
    attack = (Attack *)((int)splicer + attack_index * 8);
    attack->unknown_240 = (int)file.ReadInt();
    attack->unknown_242 = (int)file.ReadInt();
    attack->unknown_244 = (int)file.ReadInt();
    attack->unknown_246 = (int)file.ReadInt();
    attack_index = (attack_index + 1) & 255;
    AT(short, splicer, 620) = 0;
  } while (attack_index < 3);
  first_attack_kind = AT(short, splicer, 578);
  if ((first_attack_kind == 1 || first_attack_kind == 0) &&
      (AT(unsigned short, splicer, 586) == 1 || AT(unsigned short, splicer, 586) == 0) &&
      (AT(unsigned short, splicer, 594) == 1 || AT(unsigned short, splicer, 594) == 0)) {
    AT(int, splicer, 600) = 0;
  } else {
    AT(int, splicer, 600) = 1;
  }
  is_first_melee = first_attack_kind == 1 || first_attack_kind == 0;
  AT(int, splicer, 600) = 1;
  if (!is_first_melee) {
    AT(int, splicer, 604) = 0;
  } else {
    AT(int, splicer, 604) = 1;
  }
  if (AT(unsigned short, splicer, 586) != 1 && AT(unsigned short, splicer, 586) != 0) {
    AT(int, splicer, 608) = 0;
  } else {
    AT(int, splicer, 608) = 1;
  }
  if (AT(unsigned short, splicer, 594) != 1 && AT(unsigned short, splicer, 594) != 0) {
    AT(int, splicer, 612) = 0;
  } else {
    AT(int, splicer, 612) = 1;
  }
  file.ReadLine(text, 100);
  splicer->AttachMask3(ATOI(text) & 255);
  file.ReadLine(text, 100);
  if ((unsigned int)(STRLEN(text) & 255) > 1) {
    helpers = (BrewHelpers *)GET_HELPER();
    copy_text = helpers->strcpy;
    copy_text(((char *)((int)splicer + 928)), text);
  }
  file.ReadLine(text, 100);
  if (STRCMP(text, "false") == 0) {
    splicer->is_active_2 = 0;
  } else {
    splicer->is_active_2 = 1;
  }
  splicer->PlaceForCutscene();
}

// Reads a trigger area and the list of things that happen when the player steps into it.
void LevelLoader::ReadTrigger(TriggerZone *trigger) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char scene_file[100];
    char cleared_text[64];
    Vec3 direction;
    Vec3 end_corner;
    int corner[4];
    char text[100];
  } together;
  auto &scene_file = together.scene_file;
  auto &cleared_text = together.cleared_text;
  auto &direction = together.direction;
  auto &end_corner = together.end_corner;
  auto &corner = together.corner;
  auto &text = together.text;
#else
  char text[100];
  int corner[4];
  Vec3 end_corner;
  Vec3 direction;
  char cleared_text[64];
  char scene_file[100];
#endif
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

  trigger->SetType(24);
  is_flag_set = (int)file.ReadInt();
  if (is_flag_set != 0) {
    is_flag_set = 1;
  }
  trigger->is_repeating = is_flag_set;
  repeat_value = (short)(int)file.ReadInt();
  if (repeat_value == 0) {
    repeat_value = 1;
  }
  trigger->repeat_value = repeat_value;
  action_total = (int)file.ReadInt();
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
        trigger->actions = (TriggerAction **)REALLOC(trigger->actions, trigger->action_capacity * 4);
      }
      action_slot = trigger->action_count;
      trigger->action_count = action_slot + 1;
      trigger->actions[action_slot] = action;
      STRCPY(cleared_text, table_54);
      file.ReadString(text, 100);
      TriggerZone_SetActionName((int)trigger, i, (int)text);
      if (STRCMP(text, "MESSAGE") == 0) {
        delay_slot = (CheckEntry *)&trigger->actions[i];
        delay_slot->action->SetDelay((short)(int)file.ReadInt());
        duration_slot = (CheckEntry *)&trigger->actions[i];
        duration_slot->action->SetRepeatCount((short)(int)file.ReadInt());
        trigger->angle_x = file.ReadInt();
        message_slot = (CheckEntry *)&trigger->actions[i];
        message_action = message_slot->action;
        message_type = 0;
        message_action->kind = message_type;
      } else if (STRCMP(text, "MOVE") == 0) {
        file.ReadString(text, 100);
        helpers = (BrewHelpers *)GET_HELPER();
        move_first_offset = (int)trigger + 25 * i * 4;
        if ((unsigned int)(STRLEN(text) & 255) > 1) {
          helpers->strcpy(move_first_offset + 1376, text);
        } else {
          helpers->strcpy(move_first_offset + 1376, "none");
        }
        move_slot = (CheckEntry *)&trigger->actions[i];
        move_slot->action->kind = 2;
        file.ReadString(text, 100);
        move_second_offset = (int)trigger + 25 * i * 4;
        helpers2 = (BrewHelpers *)GET_HELPER();
        if ((unsigned int)(STRLEN(text) & 255) > 1) {
          helpers2->strcpy(move_second_offset + 1876, text);
        } else {
          helpers2->strcpy(move_second_offset + 1876, "none");
        }
      read_timing:;
        first_value_slot = (CheckEntry *)&trigger->actions[i];
        first_value_slot->action->SetDelay((short)(int)file.ReadInt());
        second_value_slot = (CheckEntry *)&trigger->actions[i];
        second_value_slot->action->SetRepeatCount((short)(int)file.ReadInt());
      } else if (STRCMP(text, "RENDER_ON") == 0) {
        file.ReadString(text, 100);
        show_slot = (CheckEntry *)&trigger->actions[i];
        show_slot->action->kind = 3;
        trigger->start_delay = (int)file.ReadInt();
        render_repeat = (short)(int)file.ReadInt();
        if (render_repeat == 0) {
          render_repeat = 1;
        }
      set_repeat:;
        trigger->repeat_value = render_repeat;
      read_target:;
        file.ReadLine(text, 100);
        TriggerZone_SetTargetName((int)trigger, i, (int)text);
      } else {
        if (STRCMP(text, "RENDER_OFF") == 0) {
          file.ReadString(text, 100);
          hide_slot = (CheckEntry *)&trigger->actions[i];
          hide_slot->action->kind = 4;
          trigger->start_delay = (int)file.ReadInt();
          render_repeat = (short)(int)file.ReadInt();
          if (render_repeat == 0) {
            render_repeat = 1;
          }
          goto set_repeat;
        }
        if (STRCMP(text, "CUT_SCENE") == 0) {
          scene_slot = (CheckEntry *)&trigger->actions[i];
          scene_slot->action->kind = 5;
          scene_number = (int)file.ReadInt();
          if ((short)scene_number < 100) {
            STRCPY(scene_file, (int)this + (short)scene_number * 30 + 5);
            saved_position = file.read_position;
            saved_data = (int)file.data;
            saved_length = (int)file.length;
            if ((short)scene_number != 4) {
              is_fourth_scene = 0;
            } else {
              is_fourth_scene = 1;
            }
            LoadCutscene((PlayingScreen *)(Model *)new PlayingScreen(scene_file, is_fourth_scene));
            unknown_4 = (signed char)(unknown_4 + 1);
            file.data = (char *)saved_data;
            file.length = (AnyData *)saved_length;
            file.read_position = saved_position;
            SPRINTF(text, "%d", (short)scene_number);
          store_target:;
            TriggerZone_SetTargetName((int)trigger, i, (int)text);
            goto read_timing;
          }
          SPRINTF(text, "%d", (short)scene_number);
          TriggerZone_SetTargetName((int)trigger, i, (int)text);
          file.ReadInt();
          file.ReadInt();
        } else if (STRCMP(text, "DOOR_OPEN") == 0) {
          door_actions = trigger->actions;
          door_slot = (CheckEntry *)&door_actions[i];
          plain_action = door_slot->action;
          plain_type = 6;
        set_plain_type:;
          plain_action->kind = plain_type;
        read_plain_target:;
          file.ReadString(text, 100);
          TriggerZone_SetTargetName((int)trigger, i, (int)text);
        } else {
          if (STRCMP(text, "SPAWN") == 0) {
            spawn_actions = trigger->actions;
            spawn_slot = (CheckEntry *)&spawn_actions[i];
            text_action = spawn_slot->action;
            text_type = 7;
          set_text_type:;
            text_action->kind = text_type;
            file.ReadString(text, 100);
            goto store_target;
          }
          if (STRCMP(text, "ON_LEVEL_LOAD") == 0) {
            load_slot = (CheckEntry *)&trigger->actions[i];
            load_slot->action->kind = 1;
            file.ReadString(text, 100);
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
  *corner = (int)file.ReadInt();
  corner[2] = -(int)file.ReadInt();
  corner[1] = (int)file.ReadInt();
  trigger->SetPosition((Vec3 *)corner);
  zero = 0;
  file.ReadInt();
  file.ReadInt();
  file.ReadInt();
  *corner = (int)file.ReadInt();
  corner[2] = -(int)file.ReadInt();
  corner[1] = (int)file.ReadInt();
  end_corner.x = (int)file.ReadInt();
  end_corner.z = -(int)file.ReadInt();
  end_corner.y = (int)file.ReadInt();
  if (end_corner.z < corner[2]) {
    low_z = end_corner.z;
    high_z = corner[2];
    corner[2] = low_z;
    end_corner.z = high_z;
  }
  trigger->SetMinCorner((Corner *)corner);
  trigger->SetMaxCorner(&end_corner);
  trigger->bounds.Set((AnyData *)*corner, (AnyData *)corner[1], (AnyData *)corner[2], (AnyData *)end_corner.x,
                      (AnyData *)end_corner.y, (AnyData *)end_corner.z);
  direction.Subtract(&end_corner, (Vec3 *)corner);
  direction.Length();
  file.ReadString(text, 100);
  trigger->SetName2(text);
  if (file.ReadInt() == NULL) {
    trigger->Enable();
  } else {
    trigger->Disable();
  }
  file.ReadString(text, 100);
  file.ReadString(text, 100);
  helpers3 = (BrewHelpers *)GET_HELPER();
  if (STRCMP(text, "true") == 0) {
    helpers3->GetAppInstance()->game->level->AddActiveEntity(trigger);
  } else {
    helpers3->GetAppInstance()->game->level->AddActiveEntity(trigger);
    trigger->is_stunned = zero;
  }
}

void LevelLoader::ReadTurret(Entity *turret) {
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

  turret->SetType(6);
  turret->TurretLoad(file.ReadInt());
  point.x = (int)file.ReadInt();
  point.z = -(int)file.ReadInt();
  point.y = (int)file.ReadInt();
  turret->SetPosition(&point);
  angle_x = file.ReadInt();
  angle_z = -(int)file.ReadInt();
  angle_y = file.ReadInt();
  AT(AnimatedModel *, turret, 320)->SetRotation((int)angle_y, (int)angle_x, angle_z);
  AT(Model *, turret, 864)->SetRotation((int)angle_y, (int)angle_x, angle_z);
  turret->CopyRotationToBase();
  box_min_x = file.ReadInt();
  box_min_z = -(int)file.ReadInt();
  box_min_y = (int)file.ReadInt();
  box_max_x = file.ReadInt();
  box_max_z = -(int)file.ReadInt();
  box_max_y = (int)file.ReadInt();
  if (box_max_z < box_min_z) {
    swap = box_min_z;
    box_min_z = box_max_z;
    box_max_z = swap;
  }
  point.y = box_max_z;
  point.x = box_max_y;
  ((BoundingBox *)((int)turret + 176))
      ->Set(box_min_x, (AnyData *)box_min_y, (AnyData *)box_min_z, box_max_x, (AnyData *)point.x, (AnyData *)point.y);
  turret->UpdatePatrolLength();
  turret->height = (int)(char *)AbsInt(box_max_y - box_min_y);
  AT(short, turret, 848) = 0;
  attack_index = 0;
  do {
    attack = (Attack3 *)((int)turret + attack_index * 8);
    attack->unknown_324 = (int)file.ReadInt();
    attack->attack_kind = (int)file.ReadInt();
    attack->unknown_328 = (int)file.ReadInt();
    attack->unknown_32a = (int)file.ReadInt();
    attack_kind = attack->attack_kind;
    if (attack_kind == 1 || attack_kind == 0) {
      if (attack_index == 0) {
        AT(int, turret, 832) = 1;
      } else if (attack_index == 1) {
        AT(int, turret, 836) = 1;
      } else if (attack_index == 2) {
        AT(int, turret, 840) = 1;
      }
    } else if (attack_index == 0) {
      AT(int, turret, 832) = 0;
    } else if (attack_index == 1) {
      AT(int, turret, 836) = 0;
    } else if (attack_index == 2) {
      AT(int, turret, 840) = 0;
    }
    attack_index = (attack_index + 1) & 255;
  } while (attack_index < 3);
  if ((AT(unsigned short, turret, 806) == 1 || AT(unsigned short, turret, 806) == 0) &&
      (AT(unsigned short, turret, 814) == 1 || AT(unsigned short, turret, 814) == 0) &&
      (AT(unsigned short, turret, 822) == 1 || AT(unsigned short, turret, 822) == 0)) {
    AT(int, turret, 828) = 0;
  } else {
    AT(int, turret, 828) = 1;
  }
  AT(int, turret, 828) = 1;
  file.ReadString(text, 100);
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
    view_min_z = -(int)file.ReadInt();
    view_min_y = file.ReadInt();
    view_max_x = file.ReadInt();
    view_max_z = -(int)file.ReadInt();
    view_max_y = (int)file.ReadInt();
    if (view_max_z < view_min_z) {
      view_swap = view_max_z;
      view_max_z = view_min_z;
      view_min_z = view_swap;
    }
    point.x = view_max_y;
    point.y = view_max_z;
  }
  ((BoundingBox *)second_box)
      ->Set(view_min_x, view_min_y, (AnyData *)view_min_z, view_max_x, (AnyData *)point.x, (AnyData *)point.y);
  file.ReadInt();
  turret->TurretSetState(0);
  AT(short, turret, 600) = (int)file.ReadInt();
  AT(short, turret, 602) = (int)file.ReadInt();
  file.NextLine();
  AT(short, turret, 604) = (int)file.ReadInt();
}

// Reads a vending machine and the list of things it sells.
void LevelLoader::ReadVendingMachine(VendingMachine *machine) {
  int argument1_value;
  AnyData text;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int *line_text;
    AnyData *number_text;
    int item_name;
  } together;
  auto &line_text = together.line_text;
  auto &number_text = together.number_text;
  auto &item_name = together.item_name;
#else
  int item_name;
  AnyData *number_text;
  int *line_text;
#endif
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

  machine->SetType(23);
  machine_number = file.ReadInt();
  text.unknown_68 = (Block36 *)((int)machine + 256);
  machine->machine_kind = (int)machine_number - 1;
  machine->LoadModel((int)machine + 256);
  line_text = (int *)file.ReadInt();
  item_name = -(int)file.ReadInt();
  number_text = file.ReadInt();
  machine->SetPosition((Vec3 *)&line_text);
  GetApp()->game->level->collision->UpdateEntitySector(machine);
  angle_x = file.ReadInt();
  angle_z = file.ReadInt();
  argument1_value = (int)file.ReadInt();
  machine->model->SetRotation(argument1_value, (int)angle_x, -(int)angle_z);
  box_min_x = file.ReadInt();
  box_min_z = -(int)file.ReadInt();
  box_min_y = file.ReadInt();
  box_max_x = (int)file.ReadInt();
  box_max_z = -(int)file.ReadInt();
  box_max_y = file.ReadInt();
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
  ((BoundingBox *)((int)machine + 524))
      ->Set(box_min_x, box_min_y, (AnyData *)box_min_z, (AnyData *)box_max_x, box_max_y, (AnyData *)part_text);
  item_index = 0;
  file.ReadString((char *)&text, 100);
  item_name = 0;
  number_text = NULL;
  line_text = NULL;
  if (STRCMP(&text, "undefined") != 0 && STRCMP(&text, "none") != 0) {
    while (STRCMP(&text, table_54) != 0) {
      part_text = (int)&text;
      line_length = (int)((String *)&line_text)->TextLength((char *)&text);
      if (line_text == NULL || (unsigned int)((String *)&line_text)->Capacity() < (unsigned int)line_length) {
        old_line = line_text;
        FREE(old_line);
        if (((String *)&line_text)->Allocate(line_length) == NULL) {
          goto line_copied;
        }
      }
      *line_text = (unsigned int)line_length;
      ((String *)&line_text)->CopyChars((char *)part_text);
    line_copied:;
      if (!1) {
        operator delete[]((void *)(int)&text);
      }
      first_delimiter = (NameBuffer *)((String *)&line_text)->Find((char *)item_delimiter, 0);
      text.unknown_64 = (short)(int)first_delimiter + 1;
      second_delimiter =
          (NameBuffer *)((String *)&line_text)->Find((char *)item_delimiter, (short)(int)first_delimiter + 1);
      third_delimiter =
          (NameBuffer *)((String *)&line_text)->Find((char *)item_delimiter, (short)(int)second_delimiter + 1);
      ((String *)&part_text)->Substring((String *)&line_text, 0, (short)(int)first_delimiter);
      ((BoundingBox *)&item_name)->StringAssign(&part_text);
      finished_name_part = part_text;
      FREE(finished_name_part);
      ((String *)&part_text)->Substring((String *)&line_text, text.unknown_64, (short)(int)second_delimiter);
      ((BoundingBox *)&number_text)->StringAssign(&part_text);
      finished_price_part = part_text;
      FREE(finished_price_part);
      price = ((short (*)(...))GET_HELPER()->atoi)(((String *)&number_text)->GetText());
      ((String *)&part_text)
          ->Substring((String *)&line_text, (short)(int)second_delimiter + 1, (short)(int)third_delimiter);
      ((BoundingBox *)&number_text)->StringAssign(&part_text);
      finished_quantity_part = part_text;
      FREE(finished_quantity_part);
      quantity = (short)((short (*)(...))GET_HELPER()->atoi)(((String *)&number_text)->GetText());
      ((String *)&part_text)
          ->Substring((String *)&line_text, (short)(int)third_delimiter + 1, ((String *)&line_text)->GetLength());
      ((BoundingBox *)&number_text)->StringAssign(&part_text);
      finished_type_part = part_text;
      FREE(finished_type_part);
      item_type = ((short (*)(...))GET_HELPER()->atoi)(((String *)&number_text)->GetText());
      if (quantity < 1) {
        quantity = 1;
      }
      machine->AddItem(item_index, (String *)&item_name, (short)price, quantity, (short)item_type);
      item_index = (short)(item_index + 1);
      file.ReadString((char *)&text, 100);
    }
    text.unknown_68->item_count = item_index;
    text.unknown_68->unknown_90 = 0;
  }
  machine->unknown_29c = (int)file.ReadInt();
  machine->unknown_2a0 = (int)file.ReadInt();
  machine->unknown_29e = (int)file.ReadInt();
  finished_line = line_text;
  FREE(finished_line);
  finished_number = number_text;
  FREE(finished_number);
  finished_name = item_name;
  FREE(finished_name);
}

void LevelLoader::ReadWater(Water *water) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int end_point[3];
    Vec3 point;
  } together;
  auto &end_point = together.end_point;
  auto &point = together.point;
#else
  Vec3 point;
  int end_point[3];
#endif
  int low_z;
  int high_z;
  int patch_count;
  int i;

  point.x = (int)file.ReadInt();
  point.z = -(int)file.ReadInt();
  point.y = (int)file.ReadInt();
  water->SetPosition(&point);
  file.ReadInt();
  file.ReadInt();
  file.ReadInt();
  point.x = (int)file.ReadInt();
  point.z = -(int)file.ReadInt();
  point.y = (int)file.ReadInt();
  *end_point = (int)file.ReadInt();
  end_point[2] = -(int)file.ReadInt();
  end_point[1] = (int)file.ReadInt();
  if (end_point[2] < point.z) {
    low_z = end_point[2];
    high_z = point.z;
    point.z = low_z;
    end_point[2] = high_z;
  }
  water->SetMinCorner(&point);
  water->SetMaxCorner((Corner *)end_point);
  ((BoundingBox *)((int)water + 344))
      ->Set((AnyData *)point.x, (AnyData *)point.y, (AnyData *)point.z, (AnyData *)*end_point, (AnyData *)end_point[1],
            (AnyData *)end_point[2]);
  patch_count = (int)file.ReadInt();
  if (patch_count > 0) {
    water->AllocateVertices(patch_count);
    for (i = 0; i < patch_count; i = (short)(i + 1)) {
      water->vertices->offset[i].x = (int)file.ReadInt();
      water->vertices->offset[i].z = -(int)file.ReadInt();
      water->vertices->offset[i].y = (int)file.ReadInt();
    }
  } else {
    water->AllocateVertices(1);
    water->vertices->offset[0].x = 0;
    water->vertices->offset[0].z = 0;
    water->vertices->offset[0].y = 0;
  }
}

int LevelLoader::SetLevelName(char *name) { return STRCPY(((char *)((int)this + 320)), name); }

void LevelLoader::SkipRecord() {
  char line[500];

  file.ReadString(line, 500);
  while (STRCMP(line, item_delimiter) != 0) {
    file.ReadLine(line, 500);
  }
}

// Throws away everything in the current level before the next one loads.
LevelLoader::~LevelLoader() {
  int entity_count;
  int index;
  int i;
  int k;
  Sector *sector;
  Game *game;
  unsigned int j;
  Entity **entities;
  Entity *next;
  EntitySlot *slot;

  index = 0;
  entity_count = *&GetApp()->game->list.entities_2.count;
  for (; index < (short)entity_count; index = (short)(index + 1)) {
    slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[index];
    delete slot->entity;
  }
  for (i = 0; i < (short)entity_count; i = (short)(i + 1)) {
    game = GetApp()->game;
    for (j = 1; *(unsigned int *)&game->list.entities_2.count > j; j = j + 1) {
      entities = game->list.entities_2.items;
      next = entities[j];
      *(int *)((int)&entities[j] - 4) = (int)next;
    }
    *&game->list.entities_2.count = *&game->list.entities_2.count - 1;
  }
  if (sectors != NULL) {
    for (k = 0; sector_count > k; k = (short)(k + 1)) {
      sector = sectors[k];
      delete sector;
    }
    if (sectors != NULL) {
      operator delete[]((void *)(int)sectors);
      sectors = NULL;
    }
  }
  *&GetApp()->game->list.entities_2.count = 0;
  (*(PendingSectorList *)&GetApp()->game->list_2).count = 0;
  (*(Sectors *)&GetApp()->game->list_3).count = 0;
  (*(Sectors *)&GetApp()->game->list_4).count = 0;
  Array_Destruct((int)this + 864, (int)this + 684, -12, (int)PointSlot_Destroy);
  file.Destroy(0);
}

LevelPoints::LevelPoints(int kind) {
  *(int *)&vec3_list = (int)Vec3List_methods;
  vec3_list.growth = 16;
  vec3_list.capacity = 0;
  vec3_list.waypoints = (Vec3 *)MALLOC(0);
  vec3_list.path_length = 0;
  vec3_list.path_length = 0;
  this->kind = kind;
  Load();
}

int LevelPoints::Add(Vec3 *point) {
  Vec3 copy;

  copy.x = point->x;
  copy.y = point->y;
  copy.z = point->z;
  vec3_list.Append(&copy);
  return 0;
}

int LevelPoints::Load() {
  char file_name[500];
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int point[2];
    int name;
  } together;
  auto &point = together.point;
  auto &name = together.name;
#else
  int name;
  int point[2];
#endif
  int name_text[2];
  FileManager *files;
  int file;
  int old_name;
  int old_line;
  int file_size;
  int header_size;
  int i;
  FileManager *header_reader;
  FileManager *size_reader;
  FileManager *position_reader;
  FileManager *closer;
  FileManager *x_reader;
  FileManager *y_reader;
  FileManager *z_reader;

  files = GetApp()->game->engine->files;
  SPRINTF(file_name, "points_%d.data", GetApp()->game->level_number);
  point[1] = (int)file_name;
  name = 0;
  name_text[1] = (int)file_name;
  *point = 0;
  *name_text = (int)file_name;
  ((String *)&name)->AssignLimited((ImageSource *)name_text, 0);
  if (*point != 0) {
    operator delete[]((void *)name_text[1]);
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
    Add((Vec3 *)point);
  }
  closer = files;
  VCALL(closer, 8)(closer, file);
  return 0;
}

LevelPoints::~LevelPoints() {
  int data;

  vec3_list.path_length = 0;
  *(int *)&vec3_list = (int)Vec3List_methods;
  data = (int)vec3_list.waypoints;
  if (data != 0) {
    data = FREE(data);
    vec3_list.waypoints = NULL;
  }
}
