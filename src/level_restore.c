// Puts everything in a level back the way a saved game left it, after the first enemies are done.

#include "bioshock.h"

// Stands for "stay where the level put him".
#define NO_SAVED_POSITION ((int)0xff5a98e4)
#define READ_RECORD(kind, record, size) ((kind *)ReadRecord(files, file, record, size))

/* Reads one saved record and finds the thing in the level that it's about. */
static Entity *ReadRecord(int *files, int file, char *record, int size) {
  VCALL(files, FILE_READ)(files, file, record, size);
  return Game_FindEntityByName(GetApp()->game, record);
}

static void RestoreSteinman(LevelView2 *level, SaveGame *save, int *files, int file) {
  Steinman *steinman;

  steinman = READ_RECORD(Steinman, save->steinman_record, 136);
  if (steinman == NULL) {
    return;
  }
  if (level->unknown_297 == 0) {
    steinman->is_solid = save->unknown_22c;
    steinman->is_active_2 = save->unknown_234;
    steinman->is_glowing = save->unknown_238;
    steinman->move_speed = save->unknown_23c;
    if (save->unknown_23c == 0) {
      steinman->is_dying = 1;
    }
    steinman->target_2 = save->unknown_240;
    if (save->offset_4.x != NO_SAVED_POSITION) {
      Entity_SetPosition((EntityPosition *)steinman, &save->offset_4);
    }
    VCALL(steinman, ENTITY_UPDATE_FLOOR_HEIGHT)(steinman);
  }
  if (save->unknown_230 != 0) {
    Steinman_SetState(steinman, 9);
  }
}

static void RestoreLeadheadSplicer(SaveGame *save, int *files, int file) {
  LeadheadSplicer *splicer;

  splicer = READ_RECORD(LeadheadSplicer, save->leadhead_record, 132);
  if (splicer == NULL) {
    return;
  }
  splicer->is_solid = save->unknown_2b4;
  splicer->is_active_2 = save->unknown_2bc;
  Entity_SetPosition((EntityPosition *)splicer, &save->offset_5);
  AT(int, splicer, 0x258) = save->unknown_2c0;
  splicer->player_2 = save->unknown_2c4;
  if (save->unknown_2c4 == 0) {
    AT(int, splicer, 0x8c) = 1;
  }
  VCALL(splicer, ENTITY_UPDATE_FLOOR_HEIGHT)(splicer);
  if (save->unknown_2b8 != 0) {
    LeadheadSplicer_SetState(splicer, 10);
  }
}

static void RestoreNitroSplicer(SaveGame *save, int *files, int file) {
  NitroSplicer *splicer;

  splicer = READ_RECORD(NitroSplicer, save->nitro_record, 132);
  if (splicer == NULL) {
    return;
  }
  splicer->is_solid = save->unknown_338;
  splicer->is_active_2 = save->unknown_340;
  Entity_SetPosition((EntityPosition *)splicer, &save->offset_6);
  splicer->loot_count = save->unknown_344;
  splicer->patience = save->unknown_348;
  if (save->unknown_348 == 0) {
    splicer->is_dying = 1;
  }
  VCALL(splicer, ENTITY_UPDATE_FLOOR_HEIGHT)(splicer);
  if (save->unknown_33c != 0) {
    NitroSplicer_SetState(splicer, 19);
  }
}

static void RestoreTrigger(LevelView2 *level, SaveGame *save, int *files, int file) {
  TriggerZone *zone;
  int i;
  int kind;

  zone = READ_RECORD(TriggerZone, save->trigger_record, 108);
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
    kind = AT(unsigned short, zone->actions[i], 4);
    if (kind == 24) {
      TriggerAction_EndOpeningCutscene((int)level->coder, (Trigger *)zone);
    } else if (kind == 17) {
      TriggerAction_PlayLightEffect((int)level->coder, (Trigger *)zone);
    }
  }
}

static void RestoreDoor(SaveGame *save, int *files, int file) {
  Door *door;

  door = READ_RECORD(Door, save->door_record, 108);
  if (door != NULL) {
    door->is_solid = save->unknown_420;
    door->is_locked = (LevelView *)save->unknown_41c;
  }
}

static void RestoreProp(LevelView2 *level, SaveGame *save, int *files, int file) {
  Prop *prop;

  prop = READ_RECORD(Prop, save->prop_record, 124);
  if (prop == NULL) {
    return;
  }
  prop->is_solid = save->unknown_488;
  prop->unknown_20c = save->unknown_490;
  prop->unknown_208 = save->unknown_48c;
  prop->is_active_2 = save->unknown_494;
  AT(int, prop, 0x290) = save->unknown_498;
  prop->unknown_164 = save->unknown_49c;
  if (prop->unknown_164 == 0 && prop->is_usable != 0) {
    STRCPY(prop->hint_text, "");
  }
  if (GetApp()->game->level_number == 2 && prop->prop_kind == 40 &&
      STRCMP(VCALL(prop, ENTITY_GET_NAME)(prop), "Prop_lever_1") == 0 && level->unknown_154 != 0) {
    prop->unknown_208 = 0;
  }
  if (prop->prop_kind == 22) {
    STRCPY(prop->hint_text, AT(int, prop, 0x290) == 0 ? "Hack (0)" : "Search (0)");
  }
}

static void RestoreSecurityBot(SaveGame *save, int *files, int file) {
  SecurityBot *bot;
  Entity *target;

  bot = READ_RECORD(SecurityBot, save->bot_record, 272);
  if (bot == NULL) {
    return;
  }
  target = Game_FindEntityByName(GetApp()->game, save->unknown_504);
  if (target != NULL) {
    bot->target = (int *)target;
  }
  Entity_SetPosition((EntityPosition *)bot, &save->offset_7);
  bot->is_solid = save->unknown_574;
  bot->is_dead = save->unknown_578;
  bot->is_waiting = save->unknown_580;
  bot->is_active_2 = save->unknown_57c;
  bot->is_stunned = save->unknown_594;
  bot->unknown_2e8 = save->unknown_590;
  Entity_SetHealth((Entity *)bot, save->unknown_58c);
  bot->unknown_154 = save->unknown_598;
  bot->is_active = save->unknown_5a0;
  bot->is_awake = save->unknown_5a4;
  bot->hack_status = (unsigned char)save->unknown_58a;
  SecurityBot_SetState(bot, (unsigned char)save->unknown_5a8);
  bot->alarm_countdown = save->unknown_5ac;
  GetApp()->game->level->show_countdown = bot->alarm_countdown < 60 && bot->is_active_2 != 0;
}

static void RestoreTurret(SaveGame *save, int *files, int file) {
  Turret *turret;
  Entity *target;

  turret = READ_RECORD(Turret, save->turret_record, 244);
  if (turret == NULL) {
    return;
  }
  target = Game_FindEntityByName(GetApp()->game, save->unknown_614);
  if (target != NULL) {
    turret->target = target;
  }
  turret->is_solid = save->unknown_678;
  turret->is_dead = save->unknown_67c;
  turret->is_active_2 = save->unknown_680;
  turret->is_stunned = save->unknown_690;
  turret->unknown_2e8 = save->unknown_68c;
  Entity_SetHealth((Entity *)turret, save->unknown_688);
  turret->unknown_154 = save->unknown_694;
  turret->hack_status = (unsigned char)save->unknown_686;
  Turret_SetState(turret, (unsigned char)save->unknown_69c);
  turret->unknown_33c = save->unknown_6a0;
}

static void RestoreSecurityCamera(SaveGame *save, int *files, int file) {
  SecurityCamera *camera;
  Entity *target;

  camera = READ_RECORD(SecurityCamera, save->camera_record, 252);
  if (camera == NULL) {
    return;
  }
  target = Game_FindEntityByName(GetApp()->game, save->unknown_708);
  if (target != NULL) {
    camera->unknown_2d8 = (int)target;
  }
  AT(int, camera, 0x74) = save->unknown_76c;
  camera->is_dead = save->unknown_770;
  camera->is_active_2 = save->unknown_774;
  camera->is_stunned = save->unknown_784;
  AT(int, camera, 0x2e8) = save->unknown_780;
  Entity_SetHealth((Entity *)camera, save->unknown_77c);
  AT(int, camera, 0x154) = save->unknown_788;
  camera->allegiance = (unsigned char)save->unknown_77a;
  SecurityCamera_SetState(camera, (unsigned char)save->unknown_798);
  camera->unknown_39c = save->unknown_794;
  camera->unknown_398 = save->unknown_790;
  camera->unknown_3a0 = save->unknown_79c;
  if (camera->is_dead != 0) {
    SecurityCamera_SetState(camera, 8);
  }
}

/* Shows a lock as already opened if the door it belongs to is gone. */
static void OpenLockOfDoor(Lock *lock, char *door_name) {
  Entity *door;
  AnimatedModel *model;

  door = Game_FindEntityByName(GetApp()->game, door_name);
  if (door == NULL || lock == NULL || door->is_solid != 0) {
    return;
  }
  model = lock->animated_model_2;
  if (model != NULL) {
    AnimatedModel_SetKeyEventValue(model, 1, AnimatedModel_GetFrameCount(model, 1, 0) - 1, 0);
    VCALL(model, MODEL_UPDATE)(model, 0, 1);
    lock->is_hidden = 0;
  }
}

static void RestoreLock(SaveGame *save, int *files, int file) {
  Lock *lock;
  Game *game;

  lock = READ_RECORD(Lock, save->lock_record, 104);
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
    if (STRCMP(save->lock_record, "Lock_2") == 0) {
      OpenLockOfDoor(lock, "Prop_door_square_5");
    }
    if (STRCMP(save->lock_record, "Lock_1") == 0) {
      OpenLockOfDoor(lock, "Prop_door_square_4");
    }
  }
}

static void RestoreGeneMachine(SaveGame *save, int *files, int file) {
  GeneMachine *machine;

  machine = READ_RECORD(GeneMachine, save->gene_machine_record, 116);
  if (machine != NULL) {
    machine->is_solid = save->unknown_86c;
    machine->is_in_use = save->unknown_874;
    machine->unknown_208 = save->unknown_870;
    machine->is_active_2 = save->unknown_878;
  }
}

static void RestoreVendingMachine(SaveGame *save, int *files, int file) {
  VendingMachine *machine;

  machine = READ_RECORD(VendingMachine, save->vending_machine_record, 101);
  if (machine != NULL) {
    machine->unknown_2a2 = save->unknown_8e0;
  }
}

/* A player who had died comes back with some health, and the level's things start over. */
static void RevivePlayer(LevelView2 *level) {
  unsigned int i;
  Entity *entity;

  for (i = 0; i < AT(unsigned int, GetApp()->game, 0x20); i++) {
    entity = AT(Entity **, GetApp()->game, 0x1c)[i];
    VCALL(entity, ENTITY_RESET)(entity);
  }
  PlayerStats_ApplyUpgrades((Stats *)&level->player->inventory);
  level->player->invulnerable_timer = 50;
  for (i = 0; i < AT(unsigned int, GetApp()->game, 0x34); i++) {
    AT(Vec3 *, AT(int *, GetApp()->game, 0x30)[i], 0x2e8) = level->player->position;
  }
}

static void TellPlayerAbout(LevelView2 *level, Entity *trigger) {
  SendEntityEvent(GetApp()->game->dispatcher, (Entity *)level->player, trigger, 0, 38, NULL);
}

/* Switches a trigger on. Returns NULL if the level doesn't have it. */
static Entity *SwitchOnTrigger(char *name) {
  Entity *trigger;

  trigger = Game_FindEntityByName(GetApp()->game, name);
  if (trigger != NULL) {
    trigger->is_solid = 1;
  }
  return trigger;
}

static Entity *StartAtTrigger(LevelView2 *level, char *name, int height) {
  Entity *trigger;
  Vec3 position;

  trigger = SwitchOnTrigger(name);
  if (trigger != NULL) {
    VCALL(trigger, ENTITY_GET_POSITION)(&position, trigger);
    position.z += height;
    Entity_SetPosition((EntityPosition *)level->player, &position);
  }
  return trigger;
}

static void PrepareBabyJane(LevelView2 *level) {
  Entity *entity;
  AnimatedModel *model;

  entity = SwitchOnTrigger("zTRIGGER_20");
  if (entity == NULL) {
    return;
  }
  TellPlayerAbout(level, entity);
  entity = Game_FindEntityByName(GetApp()->game, "box_splicer_babyjane01");
  if (entity != NULL) {
    entity->is_solid = 0;
  }
  entity = Game_FindEntityByName(GetApp()->game, "Prop_lever_1");
  if (entity == NULL) {
    return;
  }
  model = ((Prop *)entity)->animated_model;
  if (model != NULL) {
    AnimatedModel_ResumeAnimation(model, 1, 0);
    ((Prop *)entity)->unknown_27c = 0;
    AnimatedModel_SetKeyEventValue(model, 1, 0, 0);
    AnimatedModel_GetCurrentFrame(model, 1, 0);
    VCALL(model, MODEL_UPDATE)(model, 0, 1);
  }
}

/* Puts the player where the part of the level they had reached begins. */
static void PlacePlayer(LevelView2 *level) {
  Entity *trigger;

  switch (level->unknown_297) {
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
    if (AT(unsigned char, level, 0x294) != 1) {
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
static void RepeatLastTrigger(LevelView2 *level) {
  TriggerZone *zone;
  int i;
  int kind;

  zone = (TriggerZone *)Game_FindEntityByName(GetApp()->game, level->unknown_184);
  if (zone == NULL) {
    return;
  }
  for (i = 0; i < zone->action_total; i++) {
    kind = AT(unsigned short, zone->actions[i], 4);
    if (kind == 9 || kind == 10) {
      TellPlayerAbout(level, (Entity *)zone);
    }
  }
}

void Level_RestoreRemaining(LevelView2 *level, int *files, int file) {
  SaveGame *save;
  int i;

  save = GetApp()->game->save;
  for (i = 0; i < save->steinman_count; i++) {
    RestoreSteinman(level, save, files, file);
  }
  for (i = 0; i < save->leadhead_count; i++) {
    RestoreLeadheadSplicer(save, files, file);
  }
  for (i = 0; i < save->nitro_count; i++) {
    RestoreNitroSplicer(save, files, file);
  }
  for (i = 0; i < save->trigger_count; i++) {
    RestoreTrigger(level, save, files, file);
  }
  for (i = 0; i < save->door_count; i++) {
    RestoreDoor(save, files, file);
  }
  for (i = 0; i < save->prop_count; i++) {
    RestoreProp(level, save, files, file);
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
  VCALL(files, FILE_READ)(files, file, (int)save + 3820, 100);
  VCALL(files, FILE_CLOSE)(files, file);
  if (PlayerStats_Get((int)&level->player->inventory, 5) <= 0) {
    RevivePlayer(level);
  }
  if (level->unknown_297 == 0) {
    RepeatLastTrigger(level);
  } else if (GetApp()->game->unknown_230 == 1 || GetApp()->game->unknown_230 == 2) {
    PlacePlayer(level);
  }
}
