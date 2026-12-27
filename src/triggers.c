// Invisible zones that make things happen, and those things.

#include "bioshock.h"

TriggerAction *TriggerAction_Create(TriggerAction *action) {
  if (action == NULL) {
    action = (TriggerAction *)operator_new(6);
    if (action == NULL) {
      return action;
    }
  }
  action->repeat_count = 1;
  return action;
}

int TriggerAction_AcquireWeapons(int handler_owner, Entity *trigger) {
  BrewHelpers *helpers;
  BrewHelpers *helpers2;

  helpers = (BrewHelpers *)GetApp()->game->level->player;
  SendEntityEvent(GetApp()->game->dispatcher, trigger, (Entity *)helpers, 0, 57, NULL);
  helpers2 = (BrewHelpers *)GetApp()->game->level->player;
  SendEntityEvent(GetApp()->game->dispatcher, trigger, (Entity *)helpers2, 0, 62, NULL);
  return 1;
}

int TriggerAction_AddTarget(Action *action) {
  Vec3List_Append(&action->vec3_list, action->unknown_4->offset);
  return 0;
}

int TriggerAction_AutoLockOnSplicer(void) {
  Vec3 to_splicer;
  Vec3 position;
  Vec3 player_position;
  int *splicer;
  App *app;
  int player_y;
  int splicer_y;
  int player_z;
  int splicer_z;
  Vec3 *facing;
  int *splicer_object;

  splicer = (int *)Game_FindEntityByName(GetApp()->game, "box_splicer_cutscene_5");
  if (splicer != NULL && GetApp()->game->level->player->is_walking != 0) {
    splicer_object = splicer;
    VCALL(splicer_object, ENTITY_GET_POSITION)(&position, splicer_object);
    app = GetApp();
    VCALL(app->game->level->player, ENTITY_GET_POSITION)(&player_position, app->game->level->player);
    player_y = player_position.y;
    splicer_y = position.y;
    player_z = player_position.z;
    splicer_z = position.z;
    to_splicer.x = position.x - player_position.x;
    to_splicer.y = splicer_y - player_y;
    to_splicer.z = splicer_z - player_z;
    facing = GetApp()->game->level->player->facing;
    position.x = facing->x;
    position.y = facing->y;
    position.z = facing->z;
    Vec3_Normalize(&to_splicer);
    if ((int)ArcCos((int)Vec3_Dot(&to_splicer, &position)) >> 16 < 60) {
      Camera_SetForward(GetApp()->game->level->player->camera, to_splicer.x, to_splicer.y, to_splicer.z);
      Camera_UpdateAxes(GetApp()->game->level->player->camera, 1);
      Camera_UpdateAxes(GetApp()->game->level->player->camera, 2);
    }
  }
  return 1;
}

int TriggerAction_CloseSlitCover(int handler_owner, Trigger *trigger) {
  char name[100];
  Entity *target;

  Trigger_GetActionTarget(trigger, trigger->action_index, name);
  target = Game_FindEntityByName(GetApp()->game, name);
  if (target != NULL) {
    SendEntityEvent(GetApp()->game->dispatcher, (Entity *)trigger, target, 0, 59, NULL);
  }
  return 1;
}

int TriggerAction_DisableTrigger(int handler_owner, Trigger *trigger) {
  char name[100];
  Target8 *target;
  int index;
  Entity *next_target;
  Trigger *trigger_object;

  Trigger_GetActionTarget(trigger, trigger->action_index, name);
  target = (Target8 *)Game_FindEntityByName(GetApp()->game, name);
  if (target != NULL) {
    TriggerZone_Disable((Trigger4 *)target);
    target->unknown_1130 = 0;
    index = 0;
    while (trigger->action_count > index) {
      Trigger_GetActionName(trigger, index, name);
      if (STRCMP(name, "RADIO_MESSAGE") != 0) {
        index = (index + 1) & 255;
        continue;
      }
      goto after_radio;
    }
    if (!0) {
      Trigger_GetTargetName(trigger, name);
      next_target = Game_FindEntityByName(GetApp()->game, name);
      if (next_target != NULL) {
        SendEntityEvent(GetApp()->game->dispatcher, next_target, next_target, 0, 38, NULL);
      }
    }
  }
after_radio:;
  if (GetApp()->game->level_number == 0) {
    trigger_object = trigger;
    if (STRCMP(VCALL(trigger_object, ENTITY_GET_NAME)(trigger_object), "zTRIGGER_23") == 0 &&
        GetApp()->game->level->unknown_80 != 0) {
      GetApp()->game->level->unknown_80 = 0;
      Player_StopVoiceLine((PlayerView8 *)GetApp()->game->level->player);
    }
  }
  return 1;
}

int TriggerAction_DropWeapon(int handler_owner, Entity *trigger) {
  BrewHelpers *helpers;
  BrewHelpers *helpers2;

  helpers = (BrewHelpers *)GetApp()->game->level->player;
  SendEntityEvent(GetApp()->game->dispatcher, trigger, (Entity *)helpers, 0, 42, NULL);
  helpers2 = (BrewHelpers *)GetApp()->game->level->player;
  SendEntityEvent(GetApp()->game->dispatcher, trigger, (Entity *)helpers2, 0, 62, NULL);
  return 1;
}

Entity *TriggerAction_EnableTrigger(int handler_owner, Trigger *trigger) {
  char name[100];
  Entity *target;
  int index;
  Entity *next_target;
  LevelView *level;
  int weapon;
  Trigger *trigger_object;

  Trigger_GetActionTarget(trigger, trigger->action_index, name);
  target = Game_FindEntityByName(GetApp()->game, name);
  if (target == NULL) {
    return target;
  }
  TriggerZone_Enable((Trigger *)target);
  index = 0;
  while (trigger->action_count > index) {
    Trigger_GetActionName(trigger, index, name);
    if (STRCMP(name, "RADIO_MESSAGE") != 0) {
      index = (index + 1) & 255;
      continue;
    }
  after_radio:;
    if (GetApp()->game->level_number == 0) {
      trigger_object = trigger;
      if (STRCMP(VCALL(trigger_object, ENTITY_GET_NAME)(trigger_object), "zTRIGGER_3") == 0 &&
          GetApp()->game->level->unknown_80 != 0) {
        level = GetApp()->game->level;
        level->tip_zone_min_x = trigger->unknown_1214;
        level->tip_zone_min_y = trigger->unknown_1218;
        level->tip_zone_min_z = trigger->unknown_121c;
        level->tip_zone_max_x = trigger->unknown_1220;
        level->tip_zone_max_y = trigger->unknown_1224;
        level->tip_zone_max_z = trigger->unknown_1228;
        BoundingBox_BuildCorners((BoundingBox *)&level->unknown_90);
        weapon = GetApp()->game->level->player->pending_tip;
        if (weapon != 14) {
          Player_StartVoiceLine((PlayerView9 *)GetApp()->game->level->player, 14, 360);
        }
      }
    }
    return (Entity *)1;
  }
  if (!0) {
    Trigger_GetTargetName(trigger, name);
    next_target = Game_FindEntityByName(GetApp()->game, name);
    if (next_target != NULL) {
      SendEntityEvent(GetApp()->game->dispatcher, next_target, next_target, 0, 38, NULL);
    }
  }
  goto after_radio;
}

int TriggerAction_EndOpeningCutscene(int handler_owner, Trigger *trigger) {
  Sector *sector;
  unsigned int i;
  int offset;
  Material *material;
  unsigned int frame;
  FrameEntry *frame_entry;
  FrameEntry *frame_entry2;

  sector = Game_FindSectorByName(GetApp()->game, "01_welcome_to_rapture_a_sector01");
  VCALL(sector->model, MODEL_UPDATE)(sector->model, 0, 1);
  for (i = 0; sector->model->unknown_88 > i; i = (i + 1) & 255) {
    offset = 123 * i;
    if (STRCMP(String_GetText((String *)((int)sector->model->unknown_90 + offset * 4 + 128)), "jonycutscene") == 0) {
      Level_OpenPrompt(sector->model, 1, i);
      material = (Material *)((int)sector->model->unknown_90 + offset * 4);
      frame = material->second_current & 255;
      if (material->unknown_1a8 > frame && frame != -1) {
        frame_entry = (FrameEntry *)&material->frame_data[frame];
        AT(int, frame_entry->frame_data, 28) = 0;
        frame_entry2 = (FrameEntry *)(*(int *)((int)sector->model->unknown_90 + offset * 4 + 420) + frame * 4);
        frame_entry2->frame_data->toggled = 0;
        if (trigger->unknown_74 == 0) {
          AnimatedModel_SetKeyEventValue((AnimatedModel *)sector->model, 4,
                                         AnimatedModel_GetFrameCount((AnimatedModel *)sector->model, 4, i) - 1, i);
        }
      }
    }
  }
  return 1;
}

int TriggerAction_GetDelay(TriggerAction *action, AnyData *unused) { return action->delay; }

int TriggerAction_GetRepeatCount(TriggerAction *action) { return action->repeat_count; }

int TriggerAction_LightWaterfall(void) {
  Sector *sector;
  unsigned int i;
  SecondSector *second_sector;
  unsigned int j;
  ThirdSector *third_sector;
  unsigned int k;

  if (GetApp()->game->level_number == 1) {
    sector = Game_FindSectorByName(GetApp()->game, "01_welcome_to_rapture_b_sector14");
    if (sector->model != NULL) {
      for (i = 0; sector->model->unknown_88 > i; i = (i + 1) & 255) {
        if (STRCMP(String_GetText((String *)((int)sector->model->unknown_90 + 123 * i * 4 + 128)),
                   "waterfalllighting") == 0) {
          AnimatedModel_PauseAnimation((AnimatedModel *)sector->model, 2, i);
          Level_OpenPrompt(sector->model, 1, i);
        }
      }
    }
    second_sector = (SecondSector *)Game_FindSectorByName(GetApp()->game, "01_welcome_to_rapture_b_sector13");
    if (second_sector->animated_model != NULL) {
      for (j = 0; second_sector->animated_model->part_count > j; j = (j + 1) & 255) {
        if (STRCMP(String_GetText((String *)((int)second_sector->animated_model->parts + 123 * j * 4 + 128)),
                   "waterfalllighting") == 0) {
          AnimatedModel_PauseAnimation(second_sector->animated_model, 2, j);
          Level_OpenPrompt((LevelView *)second_sector->animated_model, 1, j);
        }
      }
    }
    third_sector = (ThirdSector *)Game_FindSectorByName(GetApp()->game, "01_welcome_to_rapture_b_sector16");
    if (third_sector->animated_model != NULL) {
      for (k = 0; third_sector->animated_model->part_count > k; k = (k + 1) & 255) {
        if (STRCMP(String_GetText((String *)((int)third_sector->animated_model->parts + 123 * k * 4 + 128)),
                   "waterfalllighting") == 0) {
          AnimatedModel_PauseAnimation(third_sector->animated_model, 2, k);
          Level_OpenPrompt((LevelView *)third_sector->animated_model, 1, k);
        }
      }
    }
  }
  return 1;
}

int TriggerAction_LockDoor(int handler_owner, Trigger *trigger) {
  char name[100];
  Entity *door;
  int index;
  Entity *target;
  Trigger *trigger_object;

  Trigger_GetActionTarget(trigger, trigger->action_index, name);
  door = Game_FindEntityByName(GetApp()->game, name);
  GetApp();
  if (GetApp()->game->level_number == 3) {
    trigger_object = trigger;
    if (STRCMP(VCALL(trigger_object, ENTITY_GET_NAME)(trigger_object), "zTRIGGER_15") == 0 &&
        GetApp()->game->level->unknown_154 != 0) {
      return 0;
    }
  }
  if (door != NULL) {
    SendEntityEvent(GetApp()->game->dispatcher, (Entity *)trigger, door, 0, 46, NULL);
  }
  index = 0;
  while (trigger->action_count > index) {
    Trigger_GetActionName(trigger, index, name);
    if (STRCMP(name, "RADIO_MESSAGE") != 0) {
      index = (index + 1) & 255;
      continue;
    }
    return 1;
  }
  if (!0) {
    Trigger_GetTargetName(trigger, name);
    target = Game_FindEntityByName(GetApp()->game, name);
    if (target != NULL) {
      SendEntityEvent(GetApp()->game->dispatcher, target, target, 0, 38, NULL);
    }
  }
  return 1;
}

int TriggerAction_LowerWeapon(int handler_owner, Trigger *trigger) {
  char name[100];
  BrewHelpers *helpers;
  int index;
  Entity *target;

  helpers = (BrewHelpers *)GetApp()->game->level->player;
  SendEntityEvent(GetApp()->game->dispatcher, (Entity *)trigger, (Entity *)helpers, 0, 43, NULL);
  index = 0;
  while (trigger->action_count > index) {
    Trigger_GetActionName(trigger, index, name);
    if (STRCMP(name, "RADIO_MESSAGE") != 0) {
      index = (index + 1) & 255;
      continue;
    }
    return 1;
  }
  if (!0) {
    Trigger_GetTargetName(trigger, name);
    target = Game_FindEntityByName(GetApp()->game, name);
    if (target != NULL) {
      SendEntityEvent(GetApp()->game->dispatcher, target, target, 0, 38, NULL);
    }
  }
  return 1;
}

// Sends the player to the spot marked by the named object.
int TriggerAction_MovePlayer(int handler_owner, Trigger *trigger) {
  Text *text;
  char name[100];
  FreedText *new_text;
  char *name_pointer;
  Vec3 *position;
  Vec3 *argument;
  Entity *player;
  int length;
  Text *old_text;
  FreedText *freed_text;
  FreedText *freed_text2;
  FreedText *freed_text3;
  int *marker;
  Vec3 *destination;
  int messages;
  int index;
  Entity *target;
  int messages2;
  Text *last_text;
  int result;
  int *marker_object;

  player = Game_FindEntityByName(GetApp()->game, "player");
  text = NULL;
  Trigger_GetActionFirstValue(trigger, trigger->action_index, name);
  name_pointer = name;
  String_CreateFromTextRef((String *)&new_text, (ImageSource *)&name_pointer, NULL);
  if ((int)&text != (int)&new_text) {
    if (new_text != NULL) {
      length = new_text->length;
    } else {
      length = 0;
    }
    if (text == NULL || (unsigned int)text->unknown_4 < (unsigned int)length) {
      old_text = text;
      FREE(old_text);
      if (String_Allocate((String *)&text, length) == NULL) {
        goto next_step;
      }
    }
    text->angle_x = (AnyData *)length;
    String_CopyChars((String *)&text, new_text->unknown_8);
  }
next_step:;
  freed_text = new_text;
  FREE(freed_text);
  new_text = NULL;
  position = (Vec3 *)table_53;
  name_pointer = NULL;
  argument = (Vec3 *)table_53;
  String_AssignLimited((String *)&new_text, (ImageSource *)&argument, 0);
  if (name_pointer != NULL) {
    operator_delete_array((int)position);
  }
  String_Append((String *)&text, (String *)&new_text);
  freed_text2 = new_text;
  FREE(freed_text2);
  Trigger_GetActionSecondValue(trigger, trigger->action_index, name);
  name_pointer = name;
  String_CreateFromTextRef((String *)&new_text, (ImageSource *)&name_pointer, NULL);
  String_Append((String *)&text, (String *)&new_text);
  freed_text3 = new_text;
  FREE(freed_text3);
  marker = (int *)Game_FindEntityByName(GetApp()->game, name);
  destination = Vec3_Create(NULL);
  marker_object = marker;
  VCALL(marker_object, 28)(&position, marker_object);
  Vec3_Copy(destination, (Vec3 *)&position);
  messages = GetApp()->game->dispatcher;
  argument = destination;
  SendEntityEvent(messages, (Entity *)trigger, player, 0, 16, (char *)argument);
  if (destination != NULL) {
    operator_delete((int)destination);
  }
  index = 0;
  while (trigger->action_count > index) {
    Trigger_GetActionName(trigger, index, name);
    if (STRCMP(name, "RADIO_MESSAGE") != 0) {
      index = (index + 1) & 255;
      continue;
    }
    last_text = text;
    result = 1;
    FREE(last_text);
    return result;
  }
  if (!0) {
    Trigger_GetTargetName(trigger, name);
    target = Game_FindEntityByName(GetApp()->game, name);
    if (target != NULL) {
      messages2 = GetApp()->game->dispatcher;
      argument = NULL;
      SendEntityEvent(messages2, target, target, 0, 38, (char *)argument);
      last_text = text;
      result = 1;
      FREE(last_text);
      return result;
    }
    last_text = text;
    result = 1;
    FREE(last_text);
    return result;
  }
  last_text = text;
  result = 1;
  FREE(last_text);
  return result;
}

int TriggerAction_OnLevelLoad(int handler_owner, Trigger2 *trigger) {
  char name[100];
  Entity *target;

  TriggerZone_GetActionText(trigger, trigger->unknown_14c, name);
  target = Game_FindEntityByName(GetApp()->game, name);
  if (target != NULL) {
    SendEntityEvent(GetApp()->game->dispatcher, (Entity *)trigger, target, 0, 14, NULL);
  }
  return 1;
}

int TriggerAction_OpenDoor(int handler_owner, Trigger *trigger) {
  char name[100];
  Entity *door;
  int index;
  Entity *target;

  Trigger_GetActionTarget(trigger, trigger->action_index, name);
  door = Game_FindEntityByName(GetApp()->game, name);
  if (door != NULL) {
    SendEntityEvent(GetApp()->game->dispatcher, (Entity *)trigger, door, 0, 25, NULL);
  }
  index = 0;
  while (trigger->action_count > index) {
    Trigger_GetActionName(trigger, index, name);
    if (STRCMP(name, "RADIO_MESSAGE") != 0) {
      index = (index + 1) & 255;
      continue;
    }
    return 1;
  }
  if (!0) {
    Trigger_GetTargetName(trigger, name);
    target = Game_FindEntityByName(GetApp()->game, name);
    if (target != NULL) {
      SendEntityEvent(GetApp()->game->dispatcher, target, target, 0, 38, NULL);
    }
  }
  return 1;
}

int TriggerAction_OpenSlitCover(int handler_owner, Trigger *trigger) {
  char name[100];
  Entity *target;

  Trigger_GetActionTarget(trigger, trigger->action_index, name);
  target = Game_FindEntityByName(GetApp()->game, name);
  if (target != NULL) {
    SendEntityEvent(GetApp()->game->dispatcher, (Entity *)trigger, target, 0, 58, NULL);
  }
  return 1;
}

// Starts a cutscene: numbers over 100 are the submarine ride, others are looked up by name.
int TriggerAction_PlayCutscene(int handler_owner, Trigger *trigger) {
  char name[100];
  short number;
  int camera_file;
  char *owns_text;
  int message[2];
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  int messages;
  BrewHelpers *helpers3;
  BrewHelpers *helpers4;
  int messages2;
  Camera *new_camera;
  Camera *camera;
  int old_text;
  Camera *camera2;
  App *app;
  int screen_height;
  App *app2;
  int screen_width;
  Engine *engine;
  BrewHelpers *helpers5;
  int messages3;
  Model *cutscene;
  int old_text2;
  Camera *cutscene_camera;
  int field_of_view;
  App *app3;
  int screen_height2;
  App *app4;
  int screen_width2;

  Trigger_GetActionTarget(trigger, trigger->action_index, name);
  number = ((short (*)())GET_HELPER()->atoi)(name);
  if (number > 100) {
    helpers = (BrewHelpers *)GetApp()->game->level->player;
    helpers2 = (BrewHelpers *)GetApp()->game->level->player;
    messages = GetApp()->game->dispatcher;
    *message = 43;
    message[1] = 0;
    SendEntityEvent(messages, (Entity *)helpers2, (Entity *)helpers, 0, *message, (char *)message[1]);
    helpers3 = (BrewHelpers *)GetApp()->game->level->player;
    helpers4 = (BrewHelpers *)GetApp()->game->level->player;
    messages2 = GetApp()->game->dispatcher;
    *message = 39;
    message[1] = 0;
    SendEntityEvent(messages2, (Entity *)helpers4, (Entity *)helpers3, 0, *message, (char *)message[1]);
    new_camera = Camera_Create(NULL, GetApp()->game->engine);
    GetApp()->game->level->cutscene_camera = new_camera;
    camera = GetApp()->game->level->cutscene_camera;
    camera_file = 0;
    message[1] = (int)"submarine_cam.cam";
    owns_text = NULL;
    *message = (int)"submarine_cam.cam";
    String_AssignLimited((String *)&camera_file, (ImageSource *)message, 0);
    if (owns_text != NULL) {
      operator_delete_array(message[1]);
    }
    Camera_LoadAnimation(camera, &camera_file);
    old_text = camera_file;
    FREE(old_text);
    Camera_PlayAnimation(GetApp()->game->level->cutscene_camera, 0, 0, 0);
    camera2 = GetApp()->game->level->cutscene_camera;
    app = GetApp();
    screen_height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
    app2 = GetApp();
    screen_width = VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer);
    *message = 32768;
    message[1] = 0x3200000;
    VCALL(camera2, CAMERA_SET_PERSPECTIVE)(camera2, screen_width * 0x10000, screen_height * 0x10000, 0x3c0000, *message,
                                           message[1]);
    engine = GetApp()->game->engine;
    engine->camera = GetApp()->game->level->cutscene_camera;
    Level_ChangeState(GetApp()->game->level, 32, 10);
  } else {
    SPRINTF(name, "%c", LevelLoader_GetSceneFileName(GetApp()->game->level->loader, number));
    STRCPY(name, LevelLoader_GetSceneFileName(GetApp()->game->level->loader, number));
    helpers5 = (BrewHelpers *)GetApp()->game->level->player;
    messages3 = GetApp()->game->dispatcher;
    *message = 60;
    message[1] = (int)&number;
    SendEntityEvent(messages3, (Entity *)trigger, (Entity *)helpers5, 0, *message, (char *)message[1]);
    cutscene = (Model *)Game_FindEntityByName(GetApp()->game, name);
    Game_SetStateFlag(GetApp()->game, 8);
    cutscene->unknown_150 = 1;
    GetApp()->game->level->unknown_15c = 1;
    if (cutscene->unknown_80 != 0 && GetApp()->game->level->player->unknown_274 == 0) {
      GetApp()->game->level->player->unknown_274 = 1;
      cutscene->camera = Camera_Create(NULL, GetApp()->game->engine);
      owns_text = cutscene->owns_text;
      String_CreateFromTextRef((String *)&camera_file, (ImageSource *)&owns_text, NULL);
      Camera_LoadAnimation(cutscene->camera, &camera_file);
      old_text2 = camera_file;
      FREE(old_text2);
      Camera_PlayAnimation(cutscene->camera, 0, 1, 0);
      cutscene_camera = cutscene->camera;
      field_of_view = cutscene_camera->planes->unknown_100;
      app3 = GetApp();
      screen_height2 = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
      app4 = GetApp();
      screen_width2 = VCALL(app4->game->renderer, RENDERER_GET_WIDTH)(app4->game->renderer);
      *message = 32768;
      message[1] = 0x3e80000;
      VCALL(cutscene_camera, CAMERA_SET_PERSPECTIVE)(cutscene_camera, screen_width2 * 0x10000, screen_height2 * 0x10000,
                                                     field_of_view, *message, message[1]);
      GetApp()->game->engine->camera = cutscene->camera;
    }
  }
  return 1;
}

int TriggerAction_PlayLightEffect(int handler_owner, Trigger *trigger) {
  BrewHelpers *helpers;
  Door *door;
  BrewHelpers *helpers2;
  BrewHelpers *helpers3;
  Sector *sector;
  unsigned int i;

  helpers = GET_HELPER();
  if (GetApp()->game->level_number == 0) {
    door = (Door *)Game_FindEntityByName(helpers->GetAppInstance()->game, "bathy_door");
    if (door != NULL) {
      door->open_timer = 50;
    }
    helpers2 = (BrewHelpers *)GetApp()->game->level->player;
    helpers3 = (BrewHelpers *)GetApp()->game->level->player;
    SendEntityEvent(GetApp()->game->dispatcher, (Entity *)helpers3, (Entity *)helpers2, 0, 41, NULL);
    Game_ClearPauseOverride(GetApp()->game);
    if (trigger->unknown_74 == 0) {
      door->offset = (LevelView *)trigger->unknown_74;
    }
  } else if (helpers->GetAppInstance()->game->level->unknown_154 == 0) {
    sector = Game_FindSectorByName(GetApp()->game, "02_medical_pevilion_a_sector03");
    for (i = 0; sector->model->unknown_88 > i; i++) {
      if (STRCMP(String_GetText((String *)((int)sector->model->unknown_90 + 123 * i * 4 + 128)),
                 "01_leveractivation") == 0) {
        AnimatedModel_PauseAnimation((AnimatedModel *)sector->model, 2, i);
        AnimatedModel_PauseAnimation((AnimatedModel *)sector->model, 4, i);
        Level_OpenPrompt(sector->model, 1, i);
      }
    }
    GetApp()->game->level->unknown_16b = 2;
  }
  return 1;
}

int TriggerAction_QueueRadioMessage(int handler_owner, Trigger *trigger) {
  char name[100];
  int message;
  Hud *hud;
  int number;
  Hud *hud_again;
  App *app;

  Trigger_GetActionTarget(trigger, trigger->action_index, name);
  message = ((short (*)())GET_HELPER()->atoi)(name);
  hud = GetApp()->game->level->hud;
  *(short *)((int)hud + GetApp()->game->level->hud->pending_dialogue_count * 8 + 0x111ec) = message;
  if (GetApp()->game->level_number == 0) {
    number = ATOI(name);
    if (number != 0 && number != 1 && number != 2 && number == 3) {
      Player_StartVoiceLine((PlayerView9 *)Game_FindEntityByName(GetApp()->game, "player"), 50, 0);
    }
  }
  hud_again = GetApp()->game->level->hud;
  *(int *)((int)hud_again + GetApp()->game->level->hud->pending_dialogue_count * 8 + 0x111f0) = (int)trigger;
  app = GetApp();
  *(signed char *)&app->game->level->hud->pending_dialogue_count = app->game->level->hud->pending_dialogue_count + 1;
  return 1;
}

int TriggerAction_RemoveDoor(int handler_owner, Trigger *trigger) {
  char name[100];
  Entity *target;

  Trigger_GetActionTarget(trigger, trigger->action_index, name);
  target = Game_FindEntityByName(GetApp()->game, name);
  if (target != NULL) {
    SendEntityEvent(GetApp()->game->dispatcher, (Entity *)trigger, target, 0, 56, NULL);
  }
  return 1;
}

void TriggerAction_SetDelay(TriggerAction *action, int delay) { action->delay = delay; }

// Shows the new objective; two special numbers also unlock a door or work a lever.
int TriggerAction_SetObjective(int handler_owner, Trigger *trigger) {
  char text[100];
  int number;
  short shown_number;
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  short lock_number;
  Lock *lock;
  LockTrigger *lock_trigger;
  int is_set;
  short lever_number;
  Lever *lever;
  short plain_number;
  short big_number;
  App *app;
  App *app2;
  int index;
  Entity *target;

  Trigger_GetActionTarget(trigger, trigger->action_index, text);
  number = ((short (*)())GET_HELPER()->atoi)(text);
  GetApp()->game->level->hud->message_id = number;
  if (GetApp()->game->level->hud->message_id < 100) {
    shown_number = GetApp()->game->level->hud->message_id;
    GetApp()->game->level->hud->shown_number = (signed char)shown_number;
  }
  helpers = GET_HELPER();
  if (GetApp()->game->level->player->guide_arrow != NULL) {
    helpers2 = GET_HELPER();
    if (helpers->GetAppInstance()->game->level->hud->message_id >= 100) {
      helpers2->GetAppInstance();
      if (GetApp()->game->level_number == 4 && *(unsigned short *)&GetApp()->game->level->hud->message_id == 121) {
        if (GetApp()->game->level->difficulty_step >= 3) {
          lock_number = GetApp()->game->level->hud->message_id;
          GuideArrow_SelectRoute(GetApp()->game->level->player->guide_arrow, lock_number % 100);
          lock = (Lock *)Game_FindEntityByName(GetApp()->game, "Lock_1");
          lock_trigger = (LockTrigger *)Game_FindEntityByName(GetApp()->game, "zTRIGGER_28");
          if (lock != NULL) {
            is_set = lock_trigger->is_set;
            if (is_set != 0) {
              lock->is_solid = 1;
            }
          }
        }
      } else {
        GetApp();
        if (GetApp()->game->level_number == 2 && *(unsigned short *)&GetApp()->game->level->hud->message_id == 137) {
          if (GetApp()->game->level->unknown_154 != 0) {
            lever_number = GetApp()->game->level->hud->message_id;
            GuideArrow_SelectRoute(GetApp()->game->level->player->guide_arrow, lever_number % 100);
            lever = (Lever *)Game_FindEntityByName(GetApp()->game, "Prop_lever_1");
            if (lever != NULL) {
              lever->unknown_13c = 1;
            }
          }
        } else {
          plain_number = GetApp()->game->level->hud->message_id;
          GuideArrow_SelectRoute(GetApp()->game->level->player->guide_arrow, plain_number % 100);
        }
      }
    } else {
      big_number = helpers2->GetAppInstance()->game->level->hud->message_id;
      GuideArrow_SelectRoute(GetApp()->game->level->player->guide_arrow, big_number);
      app = GetApp();
      VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 76);
    }
  } else {
    app2 = helpers->GetAppInstance();
    VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 76);
  }
  index = 0;
  while (trigger->action_count > index) {
    Trigger_GetActionName(trigger, index, text);
    if (STRCMP(text, "RADIO_MESSAGE") != 0) {
      index = (index + 1) & 255;
      continue;
    }
  send_radio:;
    Trigger_GetTargetName(trigger, text);
    target = Game_FindEntityByName(GetApp()->game, text);
    if (target != NULL) {
      SendEntityEvent(GetApp()->game->dispatcher, target, target, 0, 38, NULL);
    }
  show_popup:;
    if (GetApp()->game->level->hud->message_id < 100) {
      Hud_ShowHint(GetApp()->game->level->hud);
      GetApp()->game->level->hud->hint_trigger = trigger;
    }
    return 1;
  }
  if (!1) {
    goto send_radio;
  }
  goto show_popup;
}

void TriggerAction_SetRepeatCount(TriggerAction *action, int count) {
  short value;

  value = (short)count;
  if (count == 0) {
    value = 1;
  }
  action->repeat_count = value;
}

// Shows the trigger's on-screen message, then sets off any linked radio message or target.
int TriggerAction_ShowMessage(int handler_owner, Trigger *trigger) {
  char name[100];
  int message_id;
  unsigned short first_page;
  int player_value;
  signed char should_close;
  int player_value_level_1;
  int level_1_message;
  int level_3_message;
  int index;
  Entity *target;

  message_id = trigger->message_id;
  first_page = GetApp()->game->level->tutorial->text_page;
  TutorialBox_QueueTip(GetApp()->game->level->tutorial, (short)(first_page + message_id - 1));
  if (GetApp()->game->level_number == 0) {
    player_value = GetApp()->game->level->player->height;
    GetApp();
    should_close = player_value == 0xb0000;
    if (player_value >= 0xb0000) {
      should_close = trigger->message_id == 14;
    }
    if (should_close) {
      TutorialBox_Clear(GetApp()->game->level->tutorial);
    }
  }
  if (GetApp()->game->level_number == 1) {
    player_value_level_1 = GetApp()->game->level->player->height;
    GetApp();
    if (player_value_level_1 <= 0x30000) {
      level_1_message = trigger->message_id;
      if (level_1_message == 4) {
        TutorialBox_Clear(GetApp()->game->level->tutorial);
      }
    }
  }
  if (GetApp()->game->level_number == 3) {
    GetApp();
    if (GetApp()->game->level->player->height == 0x30000) {
      level_3_message = trigger->message_id;
      if (level_3_message == 3) {
        TutorialBox_Clear(GetApp()->game->level->tutorial);
      }
    }
  }
  index = 0;
  while (trigger->action_count > index) {
    Trigger_GetActionName(trigger, index, name);
    if (STRCMP(name, "RADIO_MESSAGE") != 0) {
      index = (index + 1) & 255;
      continue;
    }
    return 1;
  }
  if (!0) {
    Trigger_GetTargetName(trigger, name);
    target = Game_FindEntityByName(GetApp()->game, name);
    if (target != NULL) {
      SendEntityEvent(GetApp()->game->dispatcher, target, target, 0, 38, NULL);
    }
  }
  return 1;
}

int TriggerAction_Spawn(int handler_owner, Trigger *trigger) {
  char name[100];
  Entity *spawned;
  int index;
  Entity *target;

  Trigger_GetActionTarget(trigger, trigger->action_index, name);
  spawned = Game_FindEntityByName(GetApp()->game, name);
  if (spawned != NULL) {
    SendEntityEvent(GetApp()->game->dispatcher, (Entity *)trigger, spawned, 0, 30, NULL);
  }
  index = 0;
  while (trigger->action_count > index) {
    Trigger_GetActionName(trigger, index, name);
    if (STRCMP(name, "RADIO_MESSAGE") != 0) {
      index = (index + 1) & 255;
      continue;
    }
    return 1;
  }
  if (!0) {
    Trigger_GetTargetName(trigger, name);
    target = Game_FindEntityByName(GetApp()->game, name);
    if (target != NULL) {
      SendEntityEvent(GetApp()->game->dispatcher, target, target, 0, 38, NULL);
    }
  }
  return 1;
}

int TriggerAction_StopSound(int handler_owner, Trigger *trigger) {
  char name[100];
  App *app;

  Trigger_GetActionTarget(trigger, trigger->action_index, name);
  ATOI(name);
  app = GetApp();
  VCALL(app->game->sound, SOUND_STOP_ALL)(app->game->sound, 0);
  return 1;
}

int TriggerAction_SwitchAirlock(int handler_owner, Trigger *trigger) {
  Action *action;
  Sector *sector;
  unsigned int i;
  Action *action_again;
  SectorAgain *sector_again;
  unsigned int j;

  if (GetApp()->game->level_number == 0) {
    action = (Action *)((int)trigger->unknown_158 + trigger->action_index * 4);
    if (action->unknown_0->unknown_4 == 29) {
      sector = Game_FindSectorByName(GetApp()->game, "01_welcome_to_rapture_a_sector09");
      for (i = 0; sector->model->unknown_88 > i; i = (i + 1) & 255) {
        if (STRCMP(String_GetText((String *)((int)sector->model->unknown_90 + 123 * i * 4 + 128)), "air_lock_area") ==
            0) {
          AnimatedModel_PauseAnimation((AnimatedModel *)sector->model, 2, i);
          Level_OpenPrompt(sector->model, 0, i);
        }
      }
    }
    action_again = (Action *)((int)trigger->unknown_158 + trigger->action_index * 4);
    if (action_again->unknown_0->unknown_4 == 26) {
      sector_again = (SectorAgain *)Game_FindSectorByName(GetApp()->game, "01_welcome_to_rapture_a_sector09");
      for (j = 0; sector_again->animated_model->part_count > j; j = (j + 1) & 255) {
        if (STRCMP(String_GetText((String *)((int)sector_again->animated_model->parts + 123 * j * 4 + 128)),
                   "air_lock_area") == 0) {
          AnimatedModel_PauseAnimation(sector_again->animated_model, 2, j);
          Level_OpenPrompt((LevelView *)sector_again->animated_model, 1, j);
        }
      }
    }
  }
  return 1;
}

int TriggerAction_SwitchShotgunLight(int handler_owner, Trigger *trigger) {
  Action *action;
  Sector *sector;
  unsigned int i;
  Action *action_again;
  SectorAgain *sector_again;
  unsigned int j;

  if (GetApp()->game->level_number == 3) {
    action = (Action *)((int)trigger->unknown_158 + trigger->action_index * 4);
    if (action->unknown_0->unknown_4 == 30) {
      sector = Game_FindSectorByName(GetApp()->game, "02_medical_pevilion_b_sector13");
      for (i = 0; sector->model->unknown_88 > i; i = (i + 1) & 255) {
        AnimatedModel_PauseAnimation((AnimatedModel *)sector->model, 2, i);
        Level_OpenPrompt(sector->model, 1, i);
      }
    }
    action_again = (Action *)((int)trigger->unknown_158 + trigger->action_index * 4);
    if (action_again->unknown_0->unknown_4 == 31) {
      sector_again = (SectorAgain *)Game_FindSectorByName(GetApp()->game, "02_medical_pevilion_b_sector13");
      for (j = 0; sector_again->animated_model->part_count > j; j = (j + 1) & 255) {
        AnimatedModel_PauseAnimation(sector_again->animated_model, 2, j);
        Level_OpenPrompt((LevelView *)sector_again->animated_model, 0, j);
      }
    }
  }
  return 1;
}

int TriggerAction_UnlockDoor(int handler_owner, Trigger *trigger) {
  char name[100];
  Entity *door;
  int index;
  Entity *target;

  Trigger_GetActionTarget(trigger, trigger->action_index, name);
  door = Game_FindEntityByName(GetApp()->game, name);
  if (door != NULL) {
    SendEntityEvent(GetApp()->game->dispatcher, (Entity *)trigger, door, 0, 47, NULL);
  }
  index = 0;
  while (trigger->action_count > index) {
    Trigger_GetActionName(trigger, index, name);
    if (STRCMP(name, "RADIO_MESSAGE") != 0) {
      index = (index + 1) & 255;
      continue;
    }
    return 1;
  }
  if (!0) {
    Trigger_GetTargetName(trigger, name);
    target = Game_FindEntityByName(GetApp()->game, name);
    if (target != NULL) {
      SendEntityEvent(GetApp()->game->dispatcher, target, target, 0, 38, NULL);
    }
  }
  return 1;
}

TriggerAction *TriggerAction_Destroy(TriggerAction *action, int free_memory) {
  if (free_memory == 0) {
    return action;
  }
  return (TriggerAction *)operator_delete((int)action);
}

TriggerZone *TriggerZone_Create(TriggerZone *zone, char *name) {
  Vec3 *own_position;

  if (zone == NULL) {
    zone = (TriggerZone *)operator_new(4652);
    if (zone == NULL) {
      zone = NULL;
      return zone;
    }
  }
  EntityBase_Create((EntityBase *)zone, name);
  zone->methods = (int)TriggerZone_methods;
  zone->unknown_144 = 0;
  zone->start_delay = 0;
  zone->repeat_value = 0;
  zone->unknown_154 = (int)TriggerTargetList_methods;
  zone->action_capacity = 0;
  zone->action_growth = 16;
  zone->actions = MALLOC(0);
  zone->action_count = 0;
  own_position = (Vec3 *)((int)zone + 364);
  *(int *)&zone->action_handlers = (int)TriggerActionList_methods;
  zone->action_handlers.new_capacity = 0;
  zone->action_handlers.unknown_10 = 16;
  zone->action_handlers.value = MALLOC(0);
  zone->action_handlers.index = 0;
  zone->is_repeating = 0;
  Array_Construct((int)&zone->bounds, (int)&zone->bounds.min_x, 12, (int)Vec3_Create);
  zone->level_events = GetApp()->game->level->scratch_buffer;
  zone->radius = 0x320000;
  zone->action_count = 0;
  zone->position = own_position;
  zone->player = (Player *)Game_FindEntityByName(GetApp()->game, "player");
  return zone;
}

int TriggerZone_CheckEntered(Bounds2 *zone) {
  int was_inside;

  if (TriggerZone_IsPlayerNear(zone) != 0) {
    was_inside = zone->player_inside;
    if (TriggerZone_ContainsPlayer(zone) != 0) {
      if (was_inside == 0) {
        zone->player_inside = 1;
        return 1;
      }
    } else if (was_inside != 0) {
      zone->player_inside = 0;
    }
  }
  return 0;
}

int TriggerZone_ContainsPlayer(Bounds2 *zone) {
  Vec3 position;
  App *app;

  app = GetApp();
  VCALL(app->game->level->player, ENTITY_GET_POSITION)(&position, app->game->level->player);
  return Bounds_ContainsPoint(zone, &position);
}

void TriggerZone_Disable(Trigger4 *trigger) { trigger->unknown_114c = 1; }

void TriggerZone_Enable(Trigger *trigger) { trigger->unknown_114c = 0; }

// Turns a trigger's action number into the function that carries it out.
void TriggerZone_GetActionHandler(int trigger, unsigned int action, int kind, int *handler_out) {
  int handler;

  if (kind == 0) {
    if (action <= 34) {
      handler = (int)TriggerAction_ShowMessage;
      switch (action) {
      case 1:
        handler = (int)TriggerAction_OnLevelLoad;
        *handler_out = handler;
        break;
      case 3:
        handler = (int)TriggerAction_Accept2;
        *handler_out = handler;
        break;
      case 4:
        handler = (int)TriggerAction_Accept;
        *handler_out = handler;
        break;
      case 2:
        handler = (int)TriggerAction_MovePlayer;
        *handler_out = handler;
        break;
      case 5:
        handler = (int)TriggerAction_PlayCutscene;
        *handler_out = handler;
        break;
      case 6:
        handler = (int)TriggerAction_OpenDoor;
        *handler_out = handler;
        break;
      case 7:
        handler = (int)TriggerAction_Spawn;
        *handler_out = handler;
        break;
      case 8:
        handler = (int)Trigger_GoToNextLevel;
        *handler_out = handler;
        break;
      case 9:
        handler = (int)TriggerAction_QueueRadioMessage;
        *handler_out = handler;
        break;
      case 10:
        handler = (int)TriggerAction_SetObjective;
        *handler_out = handler;
        break;
      case 11:
        handler = (int)TriggerAction_LowerWeapon;
        *handler_out = handler;
        break;
      case 12:
        handler = (int)TriggerAction_DropWeapon;
        *handler_out = handler;
        break;
      case 13:
        handler = (int)TriggerAction_Accept3;
        *handler_out = handler;
        break;
      case 14:
        handler = (int)Trigger_ReturnToPreviousLevel;
        *handler_out = handler;
        break;
      case 15:
        handler = (int)TriggerAction_LockDoor;
        *handler_out = handler;
        break;
      case 16:
        handler = (int)TriggerAction_UnlockDoor;
        *handler_out = handler;
        break;
      case 17:
        handler = (int)TriggerAction_PlayLightEffect;
        *handler_out = handler;
        break;
      case 18:
        handler = (int)TriggerAction_EnableTrigger;
        *handler_out = handler;
        break;
      case 19:
        handler = (int)TriggerAction_DisableTrigger;
        *handler_out = handler;
        break;
      case 20:
        handler = (int)TriggerAction_RemoveDoor;
        *handler_out = handler;
        break;
      case 21:
        handler = (int)TriggerAction_AcquireWeapons;
        *handler_out = handler;
        break;
      case 22:
        handler = (int)TriggerAction_OpenSlitCover;
        *handler_out = handler;
        break;
      case 23:
        handler = (int)TriggerAction_CloseSlitCover;
        *handler_out = handler;
        break;
      case 24:
        handler = (int)TriggerAction_EndOpeningCutscene;
        *handler_out = handler;
        break;
      case 27:
        handler = (int)TriggerAction_LightWaterfall;
        *handler_out = handler;
        break;
      case 26:
      case 29:
        *handler_out = (int)TriggerAction_SwitchAirlock;
        break;
      case 30:
      case 31:
        *handler_out = (int)TriggerAction_SwitchShotgunLight;
        break;
      case 25:
      case 28:
        *handler_out = (int)TriggerAction_Ignore;
        break;
      case 32:
        handler = (int)TriggerAction_AutoLockOnSplicer;
        *handler_out = handler;
        break;
      case 33:
        handler = (int)TriggerAction_StopSound;
        *handler_out = handler;
        break;
      case 34:
        handler = (int)TriggerAction_ShowLevelExit;
        *handler_out = handler;
        break;
      case 0:
        *handler_out = handler;
        break;
      }
    }
  } else {
    handler = (int)TriggerAction_ShowMessage;
    if (action != 0) {
      return;
    }
    *handler_out = handler;
  }
}

int TriggerZone_GetActionText(Trigger2 *trigger, int index, char *text_out) {
  return STRCPY(text_out, (int)trigger + 25 * index * 4 + 376);
}

int TriggerZone_IsPlayerNear(Bounds2 *zone) {
  Vec3 position;
  App *app;

  app = GetApp();
  VCALL(app->game->level->player, ENTITY_GET_POSITION)(&position, app->game->level->player);
  return Bounds_ContainsPoint((Bounds2 *)((int)zone + 120), &position);
}

void TriggerZone_SetMaxCorner(TriggerZone *zone, Vec3 *corner) {
  int y;
  int z;

  y = corner->y;
  z = corner->z;
  zone->max_corner = corner->x;
  zone->y = y;
  zone->z_2 = z;
}

void TriggerZone_SetMinCorner(TriggerZone *zone, Corner *corner) {
  AnyData *y;
  int z;

  y = corner->y;
  z = (int)corner->z;
  zone->min_corner = corner->x;
  zone->angle_x_2 = y;
  zone->z = z;
}

int TriggerZone_SetName(TriggerZone *zone, char *name) {
  unsigned int length;
  BrewHelpers *helpers;
  Function copy_function;

  length = STRLEN(name) & 255;
  if (length > 1) {
    helpers = GET_HELPER();
    copy_function = helpers->strcpy;
    return copy_function(zone->name, name);
  }
  return length;
}

// When the player steps in, runs the zone's list of scripted actions in turn, with their delays and repeats.
int TriggerZone_Update(TriggerZone *zone) {
  Vec3 player_position;
  int found_index;
  int to_player[2];
  Vec3 temp_vector;
  int done_count;
  int is_entered;
  int index;
  CheckEntry *entry;
  int is_looping;
  unsigned int action;
  unsigned int counted;
  unsigned int checked;
  char *zone_name;
  CheckEntry *check_entry;
  int delay;
  int action_total;
  TriggerAction **action_list;
  unsigned short first_action;
  Vec3 *zone_position;
  int dx;
  int zone_y;
  int player_y;
  int zone_z;
  int player_z;
  Vec3 *forward;
  int angle;
  HintText *hints;
  App *app;
  int events;
  CheckEntry *finished_entry;
  AnyData *remaining;
  int *handler_slot;
  CheckEntry *timer_entry;
  CheckEntry *count_entry;
  int repeats;
  int *handler;
  CheckEntry *repeat_entry;
  CheckEntry *done_entry;
  int repeats_again;
  int level_events;
  CheckEntry *delay_entry;
  TriggerZone *self_zone;

  VCALL(zone->player, ENTITY_GET_POSITION)(&player_position, zone->player);
  done_count = 0;
  if (player_position.x >= (int)zone->bounds.min_x && player_position.x <= (int)zone->bounds.max_x &&
      player_position.y >= (int)zone->bounds.min_y && player_position.y <= (int)zone->bounds.max_y &&
      player_position.z >= (int)zone->bounds.min_z && player_position.z <= (int)zone->bounds.max_z) {
    is_entered = zone->is_entered;
    if (is_entered == 0) {
      index = 0;
      while (zone->action_total > index) {
        entry = (CheckEntry *)&zone->actions[index];
        TriggerZone_GetActionHandler(zone->level_events, entry->action->kind, 0, &found_index);
        if (*(unsigned int *)&zone->action_handlers.index < (unsigned int)zone->action_total) {
          IntList_Add(&zone->action_handlers, found_index);
        }
        index = (short)(index + 1);
        zone->is_moving = 0;
      }
    }
  }
  if (zone->is_solid == 0) {
    if (zone->start_delay <= 0) {
      zone->start_delay = 0;
      zone->is_solid = 1;
    } else {
      zone->start_delay = zone->start_delay - 1;
    }
  } else if (zone->repeat_value <= 0) {
    is_looping = zone->is_repeating;
    if (is_looping == 0) {
      zone->repeat_value = 0;
      zone->unknown_144 = 1;
    } else {
      goto run_actions;
    }
  } else {
  run_actions:;
    action = 0;
    delay = 1;
    for (; *(unsigned int *)&zone->action_handlers.index > action; action = (short)(action + 1)) {
      handler_slot = &zone->action_handlers.value[action];
      if (*handler_slot != 0) {
        timer_entry = (CheckEntry *)&zone->actions[action];
        if (TriggerAction_GetDelay(timer_entry->action, (AnyData *)delay) == 0) {
          count_entry = (CheckEntry *)&zone->actions[action];
          if (TriggerAction_GetRepeatCount(count_entry->action) <= 0) {
            repeats = zone->is_repeating;
            if (repeats == 0) {
              goto next_delay;
            }
          }
          zone->action = action;
          handler = &zone->action_handlers.value[action];
          ((Function)*handler)(zone->level_events, zone);
          repeat_entry = (CheckEntry *)&zone->actions[action];
          if (repeat_entry->action->repeat_count > 0) {
            repeat_entry->action->repeat_count = repeat_entry->action->repeat_count - 1;
          }
          done_entry = (CheckEntry *)&zone->actions[action];
          if (TriggerAction_GetRepeatCount(done_entry->action) <= 0) {
            repeats_again = zone->is_repeating;
            if (repeats_again == 0) {
              level_events = zone->level_events;
              Lock_Ignore(level_events, zone);
            }
          }
        }
      next_delay:;
        delay_entry = (CheckEntry *)&zone->actions[action];
        delay = delay_entry->action->delay;
        if (delay > 0) {
          delay = delay - 1;
          delay_entry->action->delay = delay;
        }
      }
    }
    counted = 0;
    while (*(unsigned int *)&zone->action_handlers.index > counted) {
      finished_entry = (CheckEntry *)&zone->actions[counted];
      remaining = (AnyData *)TriggerAction_GetRepeatCount(finished_entry->action);
      counted = (short)(counted + 1);
      if (remaining == NULL) {
        done_count = (done_count + 1) << 16;
      } else {
        continue;
      }
      done_count = done_count >> 16;
    }
    if (zone->action_handlers.index == done_count && done_count != 0 && zone->is_repeating == 0) {
      zone->is_solid = 0;
      checked = 0;
      while (*(unsigned int *)&zone->action_handlers.index > checked) {
        check_entry = (CheckEntry *)&zone->actions[checked];
        switch (*(unsigned short *)&check_entry->action->kind) {
        default:
          if (GetApp()->game->level->hud->is_radio_shown != 1) {
            checked = (short)(checked + 1);
            continue;
          }
        case 8:
        case 17:
        case 24:
        case 34:
          goto after_actions;
        }
      }
      if (!0) {
        self_zone = zone;
        zone_name = (char *)VCALL(self_zone, ENTITY_GET_NAME)(self_zone);
        STRCPY(GetApp()->game->level->message_text, zone_name);
      }
    }
  after_actions:;
    if (zone->is_repeating == 1 && zone->action_handlers.index != 0) {
      zone->action_handlers.index = 0;
    }
  }
  zone->is_moving = 0;
  if (GetApp()->game->level_number == 0) {
    action_total = zone->action_count;
    if (action_total == 1) {
      action_list = zone->actions;
      first_action = (*action_list)->kind;
      if (first_action == 8) {
        zone_position = zone->position;
        VCALL(zone->player, ENTITY_GET_POSITION)(&temp_vector, zone->player);
        dx = zone_position->x - temp_vector.x;
        zone_y = zone_position->y;
        player_y = temp_vector.y;
        zone_z = zone_position->z;
        player_z = temp_vector.z;
        *to_player = dx;
        to_player[1] = zone_y - player_y;
        found_index = zone_z - player_z;
        if ((((long long)found_index >> 1) * ((long long)found_index >> 1) >> 14) +
                (((long long)dx >> 1) * ((long long)dx >> 1) >> 14) <
            *(const long long *)&table_41) {
          to_player[1] = 0;
          Vec3_Normalize((Vec3 *)to_player);
          forward = zone->player->facing;
          temp_vector.x = forward->x;
          temp_vector.y = forward->y;
          temp_vector.z = forward->z;
          angle = GetSignedAngle((Vec3 *)to_player, &temp_vector);
          if (angle < 0) {
            angle = -angle;
          }
          if (angle <= 0x140000) {
            hints = GetApp()->game->level->hints;
            temp_vector.x = 2;
            temp_vector.y = 16;
            temp_vector.z = 1;
            HintText_Show(hints, "Enter the Elevator ", 100, 100, temp_vector.x, temp_vector.y, temp_vector.z);
            app = GetApp();
            if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_SELECT) != 0) {
              events = GetApp()->game->dispatcher;
              temp_vector.x = 38;
              temp_vector.y = 0;
              SendEntityEvent(events, (Entity *)zone, (Entity *)zone, 0, temp_vector.x, (char *)temp_vector.y);
            }
          }
        }
      }
    }
  }
  return 1;
}

Quad *TriggerZone_Destroy(TriggerZone *zone, int free_memory) {
  int action_count;
  unsigned int i;
  int *handler_list;
  Quad *result;
  CheckEntry *entry;
  CheckEntry *entry_again;

  zone->methods = (int)TriggerZone_methods;
  action_count = zone->action_count;
  for (i = 0; i < (unsigned int)(action_count & 255); i = (i + 1) & 255) {
    entry = (CheckEntry *)&zone->actions[i];
    if (entry->action != NULL) {
      TriggerAction_Destroy(entry->action, 1);
      entry_again = (CheckEntry *)&zone->actions[i];
      entry_again->action = NULL;
    }
  }
  handler_list = (int *)&zone->action_handlers;
  zone->action_count = 0;
  zone->action_handlers.index = 0;
  Array_Destruct((int)&zone->bounds.offset_6, (int)&zone->name[88], -12, (int)PointSlot_Destroy);
  *handler_list = (int)TriggerActionList_methods;
  if (zone->action_handlers.value != NULL) {
    FREE(zone->action_handlers.value);
    zone->action_handlers.value = NULL;
  }
  zone->unknown_154 = (int)TriggerTargetList_methods;
  if (zone->actions != NULL) {
    FREE(zone->actions);
    zone->actions = NULL;
  }
  result = EntityBase_Destroy((EntityBase *)zone, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)zone);
  }
  return result;
}

int Trigger_Activate(Trigger3 *trigger) {
  Entity *target;

  trigger->unknown_78 = 1;
  if (STRCMP(trigger->unknown_338, "none") != 0 && STRCMP(trigger->unknown_338, "undefined") != 0) {
    target = Game_FindEntityByName(GetApp()->game, trigger->unknown_338);
    if (target != NULL) {
      SendEntityEvent(GetApp()->game->dispatcher, (Entity *)trigger, target, 0, 38, NULL);
    }
  }
  AnimatedModel_PauseAnimation(trigger->animated_model, 1, 0);
  return 1;
}

int Trigger_DrawDebugPoint(Trigger *trigger, Vec3 *point) {
  Vec3 minimum;
  Vec3 maximum;
  int x;
  int y;
  int z;
  CollisionWorld *collision;

  x = point->x;
  y = point->y;
  z = point->z;
  collision = GetApp()->game->level->collision;
  minimum.x = x - 0x10000;
  minimum.y = y - 0x10000;
  minimum.z = z - 0x10000;
  maximum.x = x + 0x10000;
  maximum.y = y + 0x10000;
  maximum.z = z + 0x10000;
  CollisionWorld_DrawDebugShape(collision, &minimum, &maximum);
  return 0;
}

int Trigger_DrawDebugPoints(Trigger *trigger) {
  unsigned int i;

  for (i = 0; trigger->point_count > i; i++) {
    Trigger_DrawDebugPoint(trigger, &trigger->points[i]);
  }
  return 0;
}

int Trigger_GetActionFirstValue(Trigger *trigger, int index, char *output) {
  return STRCPY(output, (int)trigger + 25 * index * 4 + 1376);
}

int Trigger_GetActionName(Trigger *trigger, int index, char *output) {
  return STRCPY(output, (int)trigger + 25 * index * 4 + 2376);
}

int Trigger_GetActionSecondValue(Trigger *trigger, int index, char *output) {
  return STRCPY(output, (int)trigger + 25 * index * 4 + 1876);
}

int Trigger_GetActionTarget(Trigger *trigger, int index, char *output) {
  return STRCPY(output, (int)trigger + 25 * index * 4 + 3376);
}

int Trigger_GetTargetName(Trigger *trigger, char *output) { return STRCPY(output, trigger->target_name); }

// Saves and moves the player on to the next level, with a fade.
int Trigger_GoToNextLevel(int unused, Trigger *trigger) {
  char text[100];
  Color colour;
  char *file_name;
  int target_level;
  LevelView *current_level;
  App *app;
  App *app2;
  BrewHelpers *helpers;
  App *(*get_app)();
  BrewHelpers *helpers2;
  LevelView *level;
  int fade_frames;
  int *files;
  int file;
  char *old_name;
  App *app3;
  int second_file;
  char *old_name2;
  int third_file;
  char *old_name3;
  int index;
  Entity *entity;
  int game_events;
  int *files_copy;
  int *files_copy2;
  int *files_copy3;
  int *files_copy4;
  int *files_copy5;
  int *files_copy6;
  int *files_copy7;
  int *files_copy8;
  int *files_copy9;
  int *files_copy10;
  int *files_copy11;
  int *files_copy12;

  if (GetApp()->game->level->state == 18 && GetApp()->game->level->previous_state == 16) {
    return 1;
  }
  STRCPY(GetApp()->game->level->message_text, text_inegun_m3d);
  if (GetApp()->game->level->unknown_2cc != 0) {
    return 1;
  }
  GetApp()->game->level->unknown_2cc = 1;
  if (GetApp()->game->level_number >= 7) {
    trigger->unknown_74 = 0;
    return 0;
  }
  Trigger_GetActionTarget(trigger, trigger->action_index, text);
  target_level = ((short (*)())GET_HELPER()->atoi)(text);
  current_level = (LevelView *)GetApp()->game->level_number;
  *(short *)&GetApp()->game->current_level = (int)current_level;
  GetApp();
  if (GetApp()->game->current_level == 0 ||
      (GetApp()->game->current_level == 2 && GetApp()->game->level->unknown_154 == 0 && (short)target_level != 5) ||
      GetApp()->game->current_level == 4) {
    app2 = GetApp();
    helpers = GET_HELPER();
    get_app = helpers->GetAppInstance;
    if (app2->game->current_level == 4 && (short)target_level == 7) {
      Level_ChangeState(get_app()->game->level, 17, 10);
      ((void (*)())Level_Update)(GetApp()->game->level);
      GetApp()->game->level->unknown_1ec = 1;
    } else {
      Level_ChangeState(get_app()->game->level, 30, 10);
      app = GetApp();
      ((void (*)())Level_Update)(app->game->level);
    }
  } else {
    if (GetApp()->game->current_level == 2 && GetApp()->game->level->unknown_154 != 0 && (short)target_level != 5) {
      Level_ChangeState(GetApp()->game->level, 30, 10);
      app = GetApp();
    } else {
      Level_ChangeState(GetApp()->game->level, 17, 10);
      GetApp()->game->level->unknown_1ec = 1;
      if ((short)target_level == 8) {
        GetApp()->game->level->unknown_1ec = 0;
      }
      app = GetApp();
    }
    ((void (*)())Level_Update)(app->game->level);
  }
  colour.alpha = 255;
  colour.red = 0;
  colour.green = 0;
  colour.blue = 0;
  helpers2 = GET_HELPER();
  if (GetApp()->game->level_number >= 6) {
    fade_frames = 15;
    level = helpers2->GetAppInstance()->game->level;
  } else {
    fade_frames = 25;
    level = helpers2->GetAppInstance()->game->level;
  }
  StartScreenFlash((Flash *)level, &colour, fade_frames);
  if (GetApp()->game->level_number < 6) {
    SaveGame_WritePlayer(GetApp()->game->save, 0);
    files = GetApp()->game->engine->files;
    if (GetApp()->game->level_number == 2 && (short)target_level == 5) {
      String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
      file = VCALL(files, FILE_OPEN)(files, &file_name, 2);
      old_name = file_name;
      FREE(old_name);
      files_copy = files;
      VCALL(files_copy, 32)(files_copy, file, 0, 10);
      files_copy2 = files;
      VCALL(files_copy2, 16)(files_copy2, file, "NOT1", 10);
      files_copy3 = files;
      VCALL(files_copy3, 16)(files_copy3, file, "NOT2", 10);
      files_copy4 = files;
      VCALL(files_copy4, 8)(files_copy4, file);
      GetApp()->game->level->unknown_154 = 0;
    } else {
      app3 = GetApp();
      if (app3->game->level_number == 4 && (short)target_level == 7) {
        String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
        second_file = VCALL(files, FILE_OPEN)(files, &file_name, 2);
        old_name2 = file_name;
        FREE(old_name2);
        files_copy5 = files;
        VCALL(files_copy5, 32)(files_copy5, second_file, 0, 10);
        files_copy6 = files;
        VCALL(files_copy6, 16)(files_copy6, second_file, "NOT1", 10);
        files_copy7 = files;
        VCALL(files_copy7, 16)(files_copy7, second_file, "NOT2", 10);
        files_copy8 = files;
        VCALL(files_copy8, 8)(files_copy8, second_file);
      } else {
        String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
        third_file = VCALL(files, FILE_OPEN)(files, &file_name, 2);
        old_name3 = file_name;
        FREE(old_name3);
        files_copy9 = files;
        VCALL(files_copy9, 32)(files_copy9, third_file, 0, 10);
        if (GetApp()->game->level_number > 1) {
          files_copy10 = files;
          VCALL(files_copy10, 16)(files_copy10, third_file, "EXIST1", 10);
          files_copy11 = files;
          VCALL(files_copy11, 8)(files_copy11, third_file);
          SaveGame_Write(GetApp()->game->save, 1);
        } else {
          files_copy12 = files;
          VCALL(files_copy12, 8)(files_copy12, third_file);
        }
      }
    }
  }
  GetApp()->game->level_number = (short)target_level - 1;
  GetApp()->game->level->load_step = 0;
  index = 0;
  GetApp()->game->level->coming_back = 0;
  while (trigger->action_count > index) {
    Trigger_GetActionName(trigger, index, text);
    if (STRCMP(text, "RADIO_MESSAGE") != 0) {
      index = (index + 1) & 255;
      continue;
    }
    return 1;
  }
  if (!0) {
    Trigger_GetTargetName(trigger, text);
    entity = Game_FindEntityByName(GetApp()->game, text);
    if (entity != NULL) {
      game_events = GetApp()->game->dispatcher;
      file_name = NULL;
      SendEntityEvent(game_events, entity, entity, 0, 38, file_name);
    }
  }
  return 1;
}

// Saves and goes back to the level the player came from.
int Trigger_ReturnToPreviousLevel(int unused, Trigger *trigger) {
  char text[100];
  Color colour;
  char *file_name;
  int target_level;
  LevelView *current_level;
  App *app;
  int *files;
  int file;
  char *old_name;
  int files_methods;
  int second_file;
  char *old_name2;
  int index;
  Entity *entity;
  int game_events;
  int *files_copy;
  int *files_copy2;
  int *files_copy3;
  int *files_copy4;
  int *files_copy5;
  int *files_copy6;

  if (GetApp()->game->level->state != 18 || GetApp()->game->level->previous_state != 16) {
    STRCPY(GetApp()->game->level->message_text, text_inegun_m3d);
    if (GetApp()->game->level->unknown_2cc == 0) {
      GetApp()->game->level->unknown_2cc = 1;
      Trigger_GetActionTarget(trigger, trigger->action_index, text);
      target_level = ((short (*)())GET_HELPER()->atoi)(text);
      current_level = (LevelView *)GetApp()->game->level_number;
      *(short *)&GetApp()->game->current_level = (int)current_level;
      if (GetApp()->game->current_level == 3 || GetApp()->game->current_level == 5) {
        Level_ChangeState(GetApp()->game->level, 30, 10);
        app = GetApp();
      } else {
        GetApp()->game->level->unknown_1ec = 1;
        Level_ChangeState(GetApp()->game->level, 17, 10);
        app = GetApp();
      }
      ((void (*)())Level_Update)(app->game->level);
      colour.green = 0;
      colour.blue = 0;
      colour.red = 0;
      colour.alpha = 255;
      StartScreenFlash((Flash *)GetApp()->game->level, &colour, 25);
      SaveGame_WritePlayer(GetApp()->game->save, 0);
      files = GetApp()->game->engine->files;
      String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
      file = VCALL(files, FILE_OPEN)(files, &file_name, 2);
      old_name = file_name;
      FREE(old_name);
      files_copy = files;
      VCALL(files_copy, 32)(files_copy, file, 0, 20);
      files_methods = *files;
      if (GetApp()->game->level_number > 1) {
        ((Function)(AT(int, files_methods, 16) + files_methods))(files, file, "EXIST2", 10);
        files_copy2 = files;
        VCALL(files_copy2, 8)(files_copy2, file);
        SaveGame_Write(GetApp()->game->save, 2);
      } else {
        ((Function)(AT(int, files_methods, 8) + files_methods))(files, file);
      }
      if (GetApp()->game->level_number == 2 && (short)target_level == 5) {
        String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
        second_file = VCALL(files, FILE_OPEN)(files, &file_name, 2);
        old_name2 = file_name;
        FREE(old_name2);
        files_copy3 = files;
        VCALL(files_copy3, 32)(files_copy3, second_file, 0, 10);
        files_copy4 = files;
        VCALL(files_copy4, 16)(files_copy4, second_file, "NOT1", 10);
        files_copy5 = files;
        VCALL(files_copy5, 16)(files_copy5, second_file, "NOT2", 10);
        files_copy6 = files;
        VCALL(files_copy6, 8)(files_copy6, second_file);
      }
      GetApp()->game->level_number = (short)target_level - 1;
      GetApp()->game->level->load_step = 0;
      index = 0;
      GetApp()->game->level->coming_back = 1;
      while (trigger->action_count > index) {
        Trigger_GetActionName(trigger, index, text);
        if (STRCMP(text, "RADIO_MESSAGE") != 0) {
          index = (index + 1) & 255;
          continue;
        }
        return 1;
      }
      if (!0) {
        Trigger_GetTargetName(trigger, text);
        entity = Game_FindEntityByName(GetApp()->game, text);
        if (entity != NULL) {
          game_events = GetApp()->game->dispatcher;
          file_name = NULL;
          SendEntityEvent(game_events, entity, entity, 0, 38, file_name);
        }
      }
    }
  }
  return 1;
}

int Trigger_SetLevelFlag(Trigger *trigger) {
  LevelView *level;

  level = GetApp()->game->level;
  level->unknown_114 = 0;
  level->unknown_138 = 1;
  trigger->unknown_78 = 1;
  return 0;
}

int Checkpoints_Render(Checkpoints *list, int show_message) {
  int i;

  if (show_message != 0) {
    if (list->message_timer > 2) {
      if (list->message_timer < 8) {
        TextDrawer_DrawText(GetApp()->game->text, "Checkpoint Save...", 140, 130, 21, 1);
        return VCALL(list->banner, QUAD_RENDER)(list->banner);
      }
      return list->message_timer;
    }
    return list->message_timer;
  }
  for (i = 0; list->count > i; i++) {
    Checkpoint_DebugDraw((Bounds2 *)((int)list + 61 * i * 4));
  }
  return list->count;
}

void Checkpoints_Update(Checkpoints *list) {
  int i;
  int timer;

  for (i = 0; list->count > i; i++) {
    if (TriggerZone_CheckEntered((Bounds2 *)((int)list + 61 * i * 4)) == 0) {
      list->player_inside = 0;
    } else {
      list->player_inside = 1;
      list->message_timer = 10;
    }
  }
  timer = *(unsigned char *)&list->message_timer - 1;
  list->message_timer = timer;
  if ((signed char)timer < 0 || (signed char)timer > 100) {
    list->message_timer = 0;
  }
  if (*(unsigned char *)&list->message_timer == 5) {
    SaveGame_Write(GetApp()->game->save, 0);
    SaveGame_WritePlayer(GetApp()->game->save, 0);
    return;
  }
}

Quad *Checkpoints_Destroy(Checkpoints *checkpoints, int free_memory) {
  Quad *result;

  if (checkpoints->banner != NULL) {
    VCALL(checkpoints->banner, QUAD_DESTROY)(checkpoints->banner, 1);
    checkpoints->banner = NULL;
  }
  result = (Quad *)Array_Destruct((int)&checkpoints->bounds[9], (int)checkpoints - 244, -244, (int)BoxPair_Destroy);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)checkpoints);
  }
  return result;
}

BoundingBox *AreaTransitions_Create(BoundingBox *transitions) {
  Vec3 corner_1;
  Vec3 corner_2;
  Vec3 corner_3;
  Vec3 corner_4;

  if (transitions == NULL) {
    transitions = operator_new(2452);
    if (transitions == NULL) {
      transitions = NULL;
      return transitions;
    }
  }
  Array_Construct((int)transitions, (int)&transitions->fade_quad, 244, (int)BoxPair_Create);
  transitions->fade_quad = Quad_Create(NULL, GetApp()->game->engine);
  corner_1.x = 0;
  corner_1.y = 0x780000;
  corner_1.z = 0;
  corner_2.x = 0;
  corner_2.y = 0xa00000;
  corner_2.z = 0;
  corner_3.x = 0x1900000;
  corner_3.y = 0x780000;
  corner_3.z = 0;
  corner_4.x = 0x1900000;
  corner_4.y = 0xa00000;
  corner_4.z = 0;
  Quad_SetColour(transitions->fade_quad, 0, 0, 0, 0x10000);
  Quad_SetCorners(transitions->fade_quad, &corner_1, &corner_2, &corner_3, &corner_4);
  transitions->fade_quad->blend_mode = 1;
  transitions->fade_quad->is_blended = 1;
  AreaTransitions_Load(transitions, 1);
  return transitions;
}

void AreaTransitions_Load(BoundingBox *transitions, int unused) {
  int file[69];
  App *app;
  char *file_name;
  AnyData *pair_count;
  int i;
  BoundingBox *entry;
  AnyData *first_x;
  int first_z;
  AnyData *first_y;
  AnyData *first_end_x;
  int first_end_z;
  AnyData *first_end_y;
  int first_max_z;
  int first_min_z;
  AnyData *second_x;
  int second_z;
  AnyData *second_y;
  AnyData *second_end_x;
  int second_end_z;
  AnyData *second_end_y;
  int second_max_z;
  int second_min_z;

  TextFile_Create((TextFile *)file);
  app = GetApp();
  switch (app->game->level_number) {
  default:
    break;
  case 0:
    file_name = "01_welcome_to_rapture_a.as";
    TextFile_Open((TextFile *)file, file_name);
    break;
  case 1:
    file_name = "01_welcome_to_rapture_b.as";
    TextFile_Open((TextFile *)file, file_name);
    break;
  case 2:
    file_name = "02_medical_pevilion_a.as";
    TextFile_Open((TextFile *)file, file_name);
    break;
  case 3:
    file_name = "02_medical_pevilion_b.as";
    TextFile_Open((TextFile *)file, file_name);
    break;
  case 4:
    file_name = "03_neptunes_bounty_a.as";
    TextFile_Open((TextFile *)file, file_name);
    break;
  case 5:
    file_name = "03_neptunes_bounty_b.as";
    TextFile_Open((TextFile *)file, file_name);
    break;
  case 6:
    file_name = "04_smugglers_hideout.as";
    TextFile_Open((TextFile *)file, file_name);
    break;
  }
  TextFile_NextLine((TextFile *)file);
  pair_count = TextFile_ReadInt((TextFile *)file);
  file[68] = (int)transitions + 2304;
  transitions->box_pair_count = (signed char)(int)pair_count;
  for (i = 0; AT(signed char, file[68], 145) > i; i = (signed char)(i + 1)) {
    TextFile_NextLine((TextFile *)file);
    entry = (BoundingBox *)((int)transitions + 61 * i * 4);
    entry->is_active = 1;
    first_x = TextFile_ReadInt((TextFile *)file);
    first_z = -(int)TextFile_ReadInt((TextFile *)file);
    first_y = TextFile_ReadInt((TextFile *)file);
    first_end_x = TextFile_ReadInt((TextFile *)file);
    first_end_z = -(int)TextFile_ReadInt((TextFile *)file);
    first_end_y = TextFile_ReadInt((TextFile *)file);
    first_max_z = first_end_z;
    if (first_end_z < first_z) {
      first_max_z = first_z;
      first_min_z = first_end_z;
      first_z = first_min_z;
    }
    BoundingBox_Set((BoundingBox *)((int)entry + 120), first_x, first_y, (AnyData *)first_z, first_end_x, first_end_y,
                    (AnyData *)first_max_z);
    second_x = TextFile_ReadInt((TextFile *)file);
    second_z = -(int)TextFile_ReadInt((TextFile *)file);
    second_y = TextFile_ReadInt((TextFile *)file);
    second_end_x = TextFile_ReadInt((TextFile *)file);
    second_end_z = -(int)TextFile_ReadInt((TextFile *)file);
    second_end_y = TextFile_ReadInt((TextFile *)file);
    second_max_z = second_end_z;
    if (second_end_z < second_z) {
      second_max_z = second_z;
      second_min_z = second_end_z;
      second_z = second_min_z;
    }
    BoundingBox_Set(entry, second_x, second_y, (AnyData *)second_z, second_end_x, second_end_y,
                    (AnyData *)second_max_z);
    TextFile_NextLine((TextFile *)file);
  }
  TextFile_Destroy((TextFile *)file, 0);
}

BoundingBox *TriggerSounds_Create(BoundingBox *sounds) {
  if (sounds == NULL) {
    sounds = operator_new(1500);
    if (sounds == NULL) {
      sounds = NULL;
      return sounds;
    }
  }
  TriggerSounds_Load(sounds);
  return sounds;
}

BoundingBox *TriggerSounds_Load(BoundingBox *sounds) {
  int file[68];
  char line[100];
  int count;
  int i;

  if (sounds == NULL) {
    sounds = operator_new(1500);
    if (sounds == NULL) {
      sounds = NULL;
    } else {
      goto load;
    }
  } else {
  load:;
    TextFile_Create((TextFile *)file);
    if (TextFile_Open((TextFile *)file, "trigger_sounds.txt") != NULL) {
      count = (int)TextFile_ReadInt((TextFile *)file);
      for (i = 1; i <= (count & 255); i++) {
        TextFile_ReadString((TextFile *)file, line, 5);
        TextFile_ReadLine((TextFile *)file, (char *)((int)sounds + 25 * i * 4), 100);
      }
    }
    TextFile_Destroy((TextFile *)file, 0);
  }
  return sounds;
}

void Checkpoint_DebugDraw(Bounds2 *checkpoint) {
  Vec3 from;
  Vec3 to;
  int min_y;
  int min_z;
  CollisionWorld *collision;
  int to_y;
  int to_z;
  int second_min_y;
  int second_min_z;
  CollisionWorld *second_collision;
  int second_to_y;
  int second_to_z;

  min_y = checkpoint->min_y;
  min_z = checkpoint->min_z;
  collision = GetApp()->game->level->collision;
  from.x = checkpoint->min_x;
  from.y = min_y;
  from.z = min_z;
  to_y = checkpoint->min_y;
  to_z = checkpoint->min_z;
  to.x = checkpoint->max_x;
  to.y = to_y;
  to.z = to_z;
  CollisionWorld_DrawDebugShape(collision, &from, &to);
  second_min_y = checkpoint->second_min_y;
  second_min_z = checkpoint->second_min_z;
  second_collision = GetApp()->game->level->collision;
  from.x = checkpoint->unknown_d8;
  from.y = second_min_y;
  from.z = second_min_z;
  second_to_y = checkpoint->second_min_y;
  second_to_z = checkpoint->second_min_z;
  to.x = checkpoint->unknown_e4;
  to.y = second_to_y;
  to.z = second_to_z;
  CollisionWorld_DrawDebugShape(second_collision, &from, &to);
}

void CutsceneLights_OnAnimationEvent(int unused, AnimationEvent *event) {
  int start_name;
  int stop_name;
  int is_start;
  int start_text;
  Sector *sector;
  unsigned int index;
  int is_stop;
  int stop_text;
  StopSector *stop_sector;
  unsigned int stop_index;

  if (event->unknown_0 == 2 || event->unknown_0 != 3 || GetApp()->game->level_number != 0) {
    return;
  }
  String_CreateFromTextB((String *)&start_name, "start_light", NULL);
  is_start = String_Equals(&event->unknown_4, (String *)&start_name);
  start_text = start_name;
  FREE(start_text);
  if (is_start != 0) {
    sector = Game_FindSectorByName(GetApp()->game, "01_welcome_to_rapture_a_sector01");
    index = 0;
    GetApp()->game->level->unknown_68 = 1;
    for (; sector->model->unknown_88 > index; index = (index + 1) & 255) {
      if (STRCMP(String_CStr((String *)((int)sector->model->unknown_90 + 123 * index * 4 + 128)), "jonycutscene") ==
          0) {
        Level_OpenPrompt(sector->model, 1, index);
      }
    }
  } else {
    String_CreateFromTextA((String *)&stop_name, "stop_light", NULL);
    is_stop = String_Equals(&event->unknown_4, (String *)&stop_name);
    stop_text = stop_name;
    FREE(stop_text);
    if (is_stop == 0) {
      return;
    }
    stop_sector = (StopSector *)Game_FindSectorByName(GetApp()->game, "01_welcome_to_rapture_a_sector01");
    stop_index = 0;
    GetApp()->game->level->unknown_68 = 0;
    for (; stop_sector->unknown_2ec->unknown_88 > stop_index; stop_index = (stop_index + 1) & 255) {
      if (STRCMP(String_CStr((String *)((int)stop_sector->unknown_2ec->unknown_90 + 123 * stop_index * 4 + 128)),
                 "jonycutscene") == 0) {
        Level_OpenPrompt((LevelView *)stop_sector->unknown_2ec, 0, stop_index);
      }
    }
  }
}

void ScriptList_Add(List *list, int first, List *second) {
  *(int *)((int)list + list->unknown_b4 * 8 + 20) = first;
  *(int *)((int)list + list->unknown_b4 * 8 + 24) = (int)second;
  list->unknown_b4++;
}
