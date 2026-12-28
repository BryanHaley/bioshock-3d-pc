// Puts everything in a level back the way a saved game left it, after the first enemies are done.

#include "bioshock.h"

// Stands for "stay where the level put him".
#define NO_SAVED_POSITION ((int)0xff5a98e4)
#define READ_RECORD(kind, record, size) ((kind *)ReadRecord(files, file, record, size))

/* Reads one saved record and finds the thing in the level that it's about. */
static Entity *ReadRecord(FileManager *files, int file, char *record, int size) {
  files->Read(file, (int)record, size);
  return GetApp()->game->FindEntityByName(record);
}

static void RestoreSteinman(Level *level, SaveGame *save, FileManager *files, int file) {
  Steinman *steinman;

  steinman = READ_RECORD(Steinman, ((char *)((int)save + 444)), 136);
  if (steinman == NULL) {
    return;
  }
  if (level->flag == 0) {
    steinman->is_solid = save->unknown_22c;
    steinman->is_active_2 = save->unknown_234;
    steinman->is_glowing = save->unknown_238;
    steinman->move_speed = save->unknown_23c;
    if (save->unknown_23c == 0) {
      steinman->is_dying = 1;
    }
    steinman->target_2 = save->unknown_240;
    if (save->offset_4.x != NO_SAVED_POSITION) {
      steinman->SetPosition(&save->offset_4);
    }
    steinman->UpdateFloorHeight();
  }
  if (save->unknown_230 != 0) {
    steinman->SetState(9);
  }
}

static void RestoreLeadheadSplicer(SaveGame *save, FileManager *files, int file) {
  LeadheadSplicer *splicer;

  splicer = READ_RECORD(LeadheadSplicer, ((char *)((int)save + 580)), 132);
  if (splicer == NULL) {
    return;
  }
  splicer->is_solid = save->unknown_2b4;
  splicer->is_active_2 = save->unknown_2bc;
  splicer->SetPosition(&save->offset_5);
  splicer->loot_count = save->unknown_2c0;
  splicer->player_2_2 = save->unknown_2c4;
  if (save->unknown_2c4 == 0) {
    splicer->is_dying = 1;
  }
  splicer->UpdateFloorHeight();
  if (save->unknown_2b8 != 0) {
    splicer->LeadheadSplicerSetState(10);
  }
}

static void RestoreNitroSplicer(SaveGame *save, FileManager *files, int file) {
  NitroSplicer *splicer;

  splicer = READ_RECORD(NitroSplicer, ((char *)((int)save + 712)), 132);
  if (splicer == NULL) {
    return;
  }
  splicer->is_solid = save->unknown_338;
  splicer->is_active_2 = save->unknown_340;
  splicer->SetPosition(&save->offset_6);
  splicer->loot_count = save->unknown_344;
  splicer->patience = save->unknown_348;
  if (save->unknown_348 == 0) {
    splicer->is_dying = 1;
  }
  splicer->UpdateFloorHeight();
  if (save->unknown_33c != 0) {
    splicer->NitroSplicerSetState(19);
  }
}

static void RestoreTrigger(Level *level, SaveGame *save, FileManager *files, int file) {
  TriggerZone *zone;
  int i;
  int kind;

  zone = READ_RECORD(TriggerZone, ((char *)((int)save + 844)), 108);
  if (zone == NULL) {
    return;
  }
  zone->is_solid = save->unknown_3b0;
  zone->is_entered = save->has_item;
  // A trigger that's still waiting needs nothing more. One that went off shows its lasting effects again.
  if (zone->is_solid != 0 && zone->is_entered == 0) {
    return;
  }
  for (i = 0; i < zone->action_total; i++) {
    kind = *(unsigned short *)&zone->actions[i]->kind;
    if (kind == 24) {
      TriggerAction_EndOpeningCutscene((int)level->coder, (Trigger *)zone);
    } else if (kind == 17) {
      TriggerAction_PlayLightEffect((int)level->coder, (Trigger *)zone);
    }
  }
}

static void RestoreDoor(SaveGame *save, FileManager *files, int file) {
  Door *door;

  door = READ_RECORD(Door, ((char *)((int)save + 952)), 108);
  if (door != NULL) {
    door->is_solid = save->unknown_420;
    door->is_locked = (Level *)save->unknown_41c;
  }
}

static void RestoreProp(Level *level, SaveGame *save, FileManager *files, int file) {
  Prop *prop;

  prop = READ_RECORD(Prop, ((char *)((int)save + 1060)), 124);
  if (prop == NULL) {
    return;
  }
  prop->is_solid = save->unknown_488;
  prop->is_in_use = save->unknown_490;
  prop->is_collected = save->unknown_48c;
  prop->is_active_2 = save->unknown_494;
  AT(int, prop, 0x290) = save->unknown_498;
  prop->unknown_164 = (Model *)save->unknown_49c;
  if (prop->unknown_164 == NULL && prop->is_usable != 0) {
    STRCPY(((char *)((int)prop + 804)), "");
  }
  if (GetApp()->game->level_number == 2 && prop->prop_kind == 40 && STRCMP(prop->GetName(), "Prop_lever_1") == 0 &&
      level->unknown_154 != 0) {
    prop->is_collected = 0;
  }
  if (prop->prop_kind == 22) {
    STRCPY(((char *)((int)prop + 804)), AT(int, prop, 0x290) == 0 ? "Hack (0)" : "Search (0)");
  }
}

static void RestoreSecurityBot(SaveGame *save, FileManager *files, int file) {
  SecurityBot *bot;
  Entity *target;

  bot = READ_RECORD(SecurityBot, ((char *)((int)save + 1184)), 272);
  if (bot == NULL) {
    return;
  }
  target = GetApp()->game->FindEntityByName(((char *)((int)save + 1284)));
  if (target != NULL) {
    bot->target = (Model *)(int *)target;
  }
  bot->SetPosition(&save->offset_7);
  bot->is_solid = save->unknown_574;
  bot->is_dead = save->unknown_578;
  bot->is_waiting = save->unknown_580;
  bot->is_active_2 = save->unknown_57c;
  bot->is_stunned = save->unknown_594;
  bot->sees_target = save->unknown_590;
  bot->SetHealth(save->unknown_58c);
  bot->state_timer = save->unknown_598;
  bot->is_active = save->unknown_5a0;
  bot->is_awake = save->unknown_5a4;
  bot->hack_status = (unsigned char)save->unknown_58a;
  bot->SetState((unsigned char)save->unknown_5a8);
  bot->alarm_countdown = save->unknown_5ac;
  GetApp()->game->level->show_countdown = bot->alarm_countdown < 60 && bot->is_active_2 != 0;
}

static void RestoreTurret(SaveGame *save, FileManager *files, int file) {
  Turret *turret;
  Entity *target;

  turret = READ_RECORD(Turret, ((char *)((int)save + 1456)), 244);
  if (turret == NULL) {
    return;
  }
  target = GetApp()->game->FindEntityByName(((char *)((int)save + 1556)));
  if (target != NULL) {
    turret->target = (Model *)target;
  }
  turret->is_solid = save->unknown_678;
  turret->is_dead = save->unknown_67c;
  turret->is_active_2 = save->unknown_680;
  turret->is_stunned = save->unknown_690;
  turret->sees_target = save->unknown_68c;
  turret->SetHealth(save->unknown_688);
  turret->state_timer = save->unknown_694;
  turret->hack_status = (unsigned char)save->unknown_686;
  turret->TurretSetState((unsigned char)save->unknown_69c);
  turret->unknown_33c = save->unknown_6a0;
}

static void RestoreSecurityCamera(SaveGame *save, FileManager *files, int file) {
  SecurityCamera *camera;
  Entity *target;

  camera = READ_RECORD(SecurityCamera, ((char *)((int)save + 1700)), 252);
  if (camera == NULL) {
    return;
  }
  target = GetApp()->game->FindEntityByName(((char *)((int)save + 1800)));
  if (target != NULL) {
    camera->target = (Model *)(int)target;
  }
  camera->is_solid = save->unknown_76c;
  camera->is_dead = save->unknown_770;
  camera->is_active_2 = save->unknown_774;
  camera->is_stunned = save->unknown_784;
  camera->sees_target = save->unknown_780;
  camera->SetHealth(save->unknown_77c);
  camera->state_timer = save->unknown_788;
  camera->hack_status = (unsigned char)save->unknown_77a;
  camera->SetState((unsigned char)save->unknown_798);
  camera->alarm_raised.y = save->unknown_794;
  camera->alarm_raised.x = save->unknown_790;
  camera->alarm_raised.z = save->unknown_79c;
  if (camera->is_dead != 0) {
    camera->SetState(8);
  }
}

/* Shows a lock as already opened if the door it belongs to is gone. */
static void OpenLockOfDoor(Lock *lock, char *door_name) {
  Entity *door;
  AnimatedModel *model;

  door = GetApp()->game->FindEntityByName(door_name);
  if (door == NULL || lock == NULL || door->is_solid != 0) {
    return;
  }
  model = lock->animated_model_2;
  if (model != NULL) {
    model->SetKeyEventValue(1, model->GetFrameCount(1, 0) - 1, 0);
    model->Update(0, 1);
    lock->is_hidden = 0;
  }
}

static void RestoreLock(SaveGame *save, FileManager *files, int file) {
  Lock *lock;
  Game *game;

  lock = READ_RECORD(Lock, ((char *)((int)save + 1952)), 104);
  game = GetApp()->game;
  if (lock != NULL) {
    lock->is_solid = save->unknown_804;
    if (lock->is_solid == 0 && game->level_number == 4 && game->level->difficulty_step >= 3) {
      lock->is_solid = 1;
    }
  }
  if (game->level_number == 0) {
    OpenLockOfDoor(lock, "Prop_door_square_5");
  }
  if (game->level_number == 3) {
    if (STRCMP(((char *)((int)save + 1952)), "Lock_2") == 0) {
      OpenLockOfDoor(lock, "Prop_door_square_5");
    }
    if (STRCMP(((char *)((int)save + 1952)), "Lock_1") == 0) {
      OpenLockOfDoor(lock, "Prop_door_square_4");
    }
  }
}

static void RestoreGeneMachine(SaveGame *save, FileManager *files, int file) {
  GeneMachine *machine;

  machine = READ_RECORD(GeneMachine, ((char *)((int)save + 2056)), 116);
  if (machine != NULL) {
    machine->is_solid = save->unknown_86c;
    machine->is_in_use = save->unknown_874;
    machine->is_collected = save->unknown_870;
    machine->is_active_2 = save->unknown_878;
  }
}

static void RestoreVendingMachine(SaveGame *save, FileManager *files, int file) {
  VendingMachine *machine;

  machine = READ_RECORD(VendingMachine, ((char *)((int)save + 2172)), 101);
  if (machine != NULL) {
    machine->unknown_2a2 = save->unknown_8e0;
  }
}

/* A player who had died comes back with some health, and the level's things start over. */
static void RevivePlayer(Level *level) {
  unsigned int i;
  Entity *entity;

  for (i = 0; i < *(unsigned int *)&GetApp()->game->list_2.entities_2.count; i++) {
    entity = GetApp()->game->list_2.entities_2.items[i];
    entity->Reset();
  }
  PlayerStats_ApplyUpgrades((Stats *)&level->player->inventory);
  level->player->invulnerable_timer = 50;
  for (i = 0; i < *(unsigned int *)&GetApp()->game->list_3.sectors.count; i++) {
    AT(Vec3 *, (*(int **)&GetApp()->game->list_3.sectors.items)[i], 0x2e8) = level->player->position;
  }
}

static void TellPlayerAbout(Level *level, Entity *trigger) {
  SendEntityEvent((int)GetApp()->game->dispatcher, level->player, trigger, 0, 38, NULL);
}

/* Switches a trigger on. Returns NULL if the level doesn't have it. */
static Entity *SwitchOnTrigger(char *name) {
  Entity *trigger;

  trigger = GetApp()->game->FindEntityByName(name);
  if (trigger != NULL) {
    trigger->is_solid = 1;
  }
  return trigger;
}

static Entity *StartAtTrigger(Level *level, char *name, int height) {
  Entity *trigger;
  Vec3 position;

  trigger = SwitchOnTrigger(name);
  if (trigger != NULL) {
    GET_POSITION(trigger, &position);
    position.z += height;
    level->player->SetPosition(&position);
  }
  return trigger;
}

static void PrepareBabyJane(Level *level) {
  Entity *entity;
  AnimatedModel *model;

  entity = SwitchOnTrigger("zTRIGGER_20");
  if (entity == NULL) {
    return;
  }
  TellPlayerAbout(level, entity);
  entity = GetApp()->game->FindEntityByName("box_splicer_babyjane01");
  if (entity != NULL) {
    entity->is_solid = 0;
  }
  entity = GetApp()->game->FindEntityByName("Prop_lever_1");
  if (entity == NULL) {
    return;
  }
  model = ((Prop *)entity)->animated_model;
  if (model != NULL) {
    model->ResumeAnimation(1, 0);
    ((Prop *)entity)->unknown_27c = 0;
    model->SetKeyEventValue(1, 0, 0);
    model->GetCurrentFrame(1, 0);
    model->Update(0, 1);
  }
}

/* Puts the player where the part of the level they had reached begins. */
static void PlacePlayer(Level *level) {
  Entity *trigger;

  switch (level->flag) {
  case 1:
    if (AT(unsigned char, level, 0x292) == 0) {
      trigger = StartAtTrigger(level, "zTRIGGER_1", 80 << 14);
      if (trigger != NULL) {
        TellPlayerAbout(level, trigger);
      }
    }
    break;
  case 2:
    if (AT(unsigned char, level, 0x291) == 0) {
      SwitchOnTrigger("zTRIGGER_4");
    }
    break;
  case 3:
    if (AT(unsigned char, level, 0x292) == 0) {
      StartAtTrigger(level, "zTRIGGER_2", 0);
    }
    break;
  case 4:
    if (AT(unsigned char, level, 0x293) == 0) {
      StartAtTrigger(level, "zTRIGGER_6", 0);
    }
    break;
  case 5:
    if (level->unknown_294 != 1) {
      StartAtTrigger(level, "zTRIGGER_10", 0);
    }
    break;
  case 6:
    if (AT(unsigned char, level, 0x295) == 0 && SwitchOnTrigger("zTRIGGER_19") != NULL) {
      SwitchOnTrigger("zTRIGGER_11");
    }
    break;
  case 7:
    if (AT(unsigned char, level, 0x296) == 0) {
      PrepareBabyJane(level);
    }
    break;
  }
}

/* Repeats the message of the trigger that the player was standing in. */
static void RepeatLastTrigger(Level *level) {
  TriggerZone *zone;
  int i;
  int kind;

  zone = (TriggerZone *)GetApp()->game->FindEntityByName(((char *)((int)level + 388)));
  if (zone == NULL) {
    return;
  }
  for (i = 0; i < zone->action_total; i++) {
    kind = *(unsigned short *)&zone->actions[i]->kind;
    if (kind == 9 || kind == 10) {
      TellPlayerAbout(level, zone);
    }
  }
}

void Level::RestoreRemaining(FileManager *files, int file) {
  SaveGame *save;
  int i;

  save = GetApp()->game->save;
  for (i = 0; i < save->steinman_count; i++) {
    RestoreSteinman(this, save, files, file);
  }
  for (i = 0; i < save->leadhead_count; i++) {
    RestoreLeadheadSplicer(save, files, file);
  }
  for (i = 0; i < save->nitro_count; i++) {
    RestoreNitroSplicer(save, files, file);
  }
  for (i = 0; i < save->trigger_count; i++) {
    RestoreTrigger(this, save, files, file);
  }
  for (i = 0; i < save->door_count; i++) {
    RestoreDoor(save, files, file);
  }
  for (i = 0; i < save->prop_count; i++) {
    RestoreProp(this, save, files, file);
  }
  for (i = 0; i < save->bot_count; i++) {
    RestoreSecurityBot(save, files, file);
  }
  for (i = 0; i < save->turret_count; i++) {
    RestoreTurret(save, files, file);
  }
  for (i = 0; i < save->camera_count; i++) {
    RestoreSecurityCamera(save, files, file);
  }
  for (i = 0; i < save->lock_count; i++) {
    RestoreLock(save, files, file);
  }
  for (i = 0; i < save->gene_machine_count; i++) {
    RestoreGeneMachine(save, files, file);
  }
  for (i = 0; i < save->vending_machine_count; i++) {
    RestoreVendingMachine(save, files, file);
  }
  files->Read(file, (int)save + 3820, 100);
  files->Close((File *)file);
  if (PlayerStats_Get((int)&player->inventory, 5) <= 0) {
    RevivePlayer(this);
  }
  if (flag == 0) {
    RepeatLastTrigger(this);
  } else if (GetApp()->game->unknown_230 == 1 || GetApp()->game->unknown_230 == 2) {
    PlacePlayer(this);
  }
}
