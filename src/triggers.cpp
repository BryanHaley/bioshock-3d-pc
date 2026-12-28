// Invisible zones that make things happen, and those things.

#include "bioshock.h"

TriggerAction *TriggerAction_Create(TriggerAction *action) {
  if (action == NULL) {
    action = (TriggerAction *)operator new(6);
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
  SendEntityEvent((int)GetApp()->game->dispatcher, trigger, (Entity *)helpers, 0, 57, NULL);
  helpers2 = (BrewHelpers *)GetApp()->game->level->player;
  SendEntityEvent((int)GetApp()->game->dispatcher, trigger, (Entity *)helpers2, 0, 62, NULL);
  return 1;
}

int TriggerAction::AddTarget() {
  ((PointList *)((int)this + 8))->Append((*(Block94 **)&kind)->offset);
  return 0;
}

int TriggerAction_AutoLockOnSplicer() {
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

  splicer = (int *)GetApp()->game->FindEntityByName("box_splicer_cutscene_5");
  if (splicer != NULL && GetApp()->game->level->player->is_walking != 0) {
    splicer_object = splicer;
    GET_POSITION(splicer_object, &position);
    app = GetApp();
    GET_POSITION(app->game->level->player, &player_position);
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
    to_splicer.Normalize();
    if ((int)ArcCos((int)to_splicer.Dot(&position)) >> 16 < 60) {
      ((Camera *)GetApp()->game->level->player->camera)->SetForward(to_splicer.x, to_splicer.y, to_splicer.z);
      ((Camera *)GetApp()->game->level->player->camera)->UpdateAxes(1);
      ((Camera *)GetApp()->game->level->player->camera)->UpdateAxes(2);
    }
  }
  return 1;
}

int TriggerAction_CloseSlitCover(int handler_owner, Trigger *trigger) {
  char name[100];
  Entity *target;

  Trigger_GetActionTarget(trigger, trigger->action_index, name);
  target = GetApp()->game->FindEntityByName(name);
  if (target != NULL) {
    SendEntityEvent((int)GetApp()->game->dispatcher, (Entity *)trigger, target, 0, 59, NULL);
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
  target = (Target8 *)GetApp()->game->FindEntityByName(name);
  if (target != NULL) {
    ((TriggerZone *)target)->Disable();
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
      next_target = GetApp()->game->FindEntityByName(name);
      if (next_target != NULL) {
        SendEntityEvent((int)GetApp()->game->dispatcher, next_target, next_target, 0, 38, NULL);
      }
    }
  }
after_radio:;
  if (GetApp()->game->level_number == 0) {
    trigger_object = trigger;
    if (STRCMP(VCALL(trigger_object, ENTITY_GET_NAME)(trigger_object), "zTRIGGER_23") == 0 &&
        GetApp()->game->level->unknown_80 != 0) {
      GetApp()->game->level->unknown_80 = 0;
      GetApp()->game->level->player->StopVoiceLine();
    }
  }
  return 1;
}

int TriggerAction_DropWeapon(int handler_owner, Entity *trigger) {
  BrewHelpers *helpers;
  BrewHelpers *helpers2;

  helpers = (BrewHelpers *)GetApp()->game->level->player;
  SendEntityEvent((int)GetApp()->game->dispatcher, trigger, (Entity *)helpers, 0, 42, NULL);
  helpers2 = (BrewHelpers *)GetApp()->game->level->player;
  SendEntityEvent((int)GetApp()->game->dispatcher, trigger, (Entity *)helpers2, 0, 62, NULL);
  return 1;
}

Entity *TriggerAction_EnableTrigger(int handler_owner, Trigger *trigger) {
  char name[100];
  Entity *target;
  int index;
  Entity *next_target;
  Level *level;
  int weapon;
  Trigger *trigger_object;

  Trigger_GetActionTarget(trigger, trigger->action_index, name);
  target = GetApp()->game->FindEntityByName(name);
  if (target == NULL) {
    return target;
  }
  ((TriggerZone *)target)->Enable();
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
        ((BoundingBox *)&level->unknown_90)->BuildCorners();
        weapon = GetApp()->game->level->player->pending_tip;
        if (weapon != 14) {
          GetApp()->game->level->player->StartVoiceLine(14, 360);
        }
      }
    }
    return (Entity *)1;
  }
  if (!0) {
    Trigger_GetTargetName(trigger, name);
    next_target = GetApp()->game->FindEntityByName(name);
    if (next_target != NULL) {
      SendEntityEvent((int)GetApp()->game->dispatcher, next_target, next_target, 0, 38, NULL);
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

  sector = GetApp()->game->FindSectorByName("01_welcome_to_rapture_a_sector01");
  sector->model->Update(0, 1);
  for (i = 0; sector->model->part_count > i; i = (i + 1) & 255) {
    offset = 123 * i;
    if (STRCMP(((String *)((int)sector->model->meshes + offset * 4 + 128))->GetText(), "jonycutscene") == 0) {
      sector->model->OpenPrompt(1, i);
      material = (Material *)((int)sector->model->meshes + offset * 4);
      frame = material->second_current & 255;
      if (material->unknown_1a8 > frame && frame != -1) {
        frame_entry = (FrameEntry *)&material->frame_data[frame];
        AT(int, frame_entry->frame_data, 28) = 0;
        frame_entry2 = (FrameEntry *)(*(int *)((int)sector->model->meshes + offset * 4 + 420) + frame * 4);
        frame_entry2->frame_data->toggled = 0;
        if (trigger->unknown_74 == 0) {
          ((AnimatedModel *)sector->model)
              ->SetKeyEventValue(4, ((AnimatedModel *)sector->model)->GetFrameCount(4, i) - 1, i);
        }
      }
    }
  }
  return 1;
}

int TriggerAction::GetDelay(AnyData *unused) { return delay; }

int TriggerAction::GetRepeatCount() { return repeat_count; }

int TriggerAction_LightWaterfall() {
  Sector *sector;
  unsigned int i;
  SecondSector *second_sector;
  unsigned int j;
  ThirdSector *third_sector;
  unsigned int k;

  if (GetApp()->game->level_number == 1) {
    sector = GetApp()->game->FindSectorByName("01_welcome_to_rapture_b_sector14");
    if (sector->model != NULL) {
      for (i = 0; sector->model->part_count > i; i = (i + 1) & 255) {
        if (STRCMP(((String *)((int)sector->model->meshes + 123 * i * 4 + 128))->GetText(), "waterfalllighting") == 0) {
          ((AnimatedModel *)sector->model)->PauseAnimation(2, i);
          sector->model->OpenPrompt(1, i);
        }
      }
    }
    second_sector = (SecondSector *)GetApp()->game->FindSectorByName("01_welcome_to_rapture_b_sector13");
    if (second_sector->animated_model != NULL) {
      for (j = 0; second_sector->animated_model->part_count > j; j = (j + 1) & 255) {
        if (STRCMP(((String *)((int)second_sector->animated_model->meshes + 123 * j * 4 + 128))->GetText(),
                   "waterfalllighting") == 0) {
          second_sector->animated_model->PauseAnimation(2, j);
          ((Model *)(Level *)second_sector->animated_model)->OpenPrompt(1, j);
        }
      }
    }
    third_sector = (ThirdSector *)GetApp()->game->FindSectorByName("01_welcome_to_rapture_b_sector16");
    if (third_sector->animated_model != NULL) {
      for (k = 0; third_sector->animated_model->part_count > k; k = (k + 1) & 255) {
        if (STRCMP(((String *)((int)third_sector->animated_model->meshes + 123 * k * 4 + 128))->GetText(),
                   "waterfalllighting") == 0) {
          third_sector->animated_model->PauseAnimation(2, k);
          ((Model *)(Level *)third_sector->animated_model)->OpenPrompt(1, k);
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
  door = GetApp()->game->FindEntityByName(name);
  GetApp();
  if (GetApp()->game->level_number == 3) {
    trigger_object = trigger;
    if (STRCMP(VCALL(trigger_object, ENTITY_GET_NAME)(trigger_object), "zTRIGGER_15") == 0 &&
        GetApp()->game->level->unknown_154 != 0) {
      return 0;
    }
  }
  if (door != NULL) {
    SendEntityEvent((int)GetApp()->game->dispatcher, (Entity *)trigger, door, 0, 46, NULL);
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
    target = GetApp()->game->FindEntityByName(name);
    if (target != NULL) {
      SendEntityEvent((int)GetApp()->game->dispatcher, target, target, 0, 38, NULL);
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
  SendEntityEvent((int)GetApp()->game->dispatcher, (Entity *)trigger, (Entity *)helpers, 0, 43, NULL);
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
    target = GetApp()->game->FindEntityByName(name);
    if (target != NULL) {
      SendEntityEvent((int)GetApp()->game->dispatcher, target, target, 0, 38, NULL);
    }
  }
  return 1;
}

// Sends the player to the spot marked by the named object.
int TriggerAction_MovePlayer(int handler_owner, Trigger *trigger) {
  TextDrawer *text;
  char name[100];
#ifdef PC
  // The game relies on these being side by side.
  struct {
    Vec3 *position;
    char *name_pointer;
    FreedText *new_text;
  } together;
  auto &position = together.position;
  auto &name_pointer = together.name_pointer;
  auto &new_text = together.new_text;
#else
  FreedText *new_text;
  char *name_pointer;
  Vec3 *position;
#endif
  Vec3 *argument;
  Entity *player;
  int length;
  TextDrawer *old_text;
  FreedText *freed_text;
  FreedText *freed_text2;
  FreedText *freed_text3;
  int *marker;
  Vec3 *destination;
  int messages;
  int index;
  Entity *target;
  int messages2;
  TextDrawer *last_text;
  int result;
  int *marker_object;

  player = GetApp()->game->FindEntityByName("player");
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
    if (text == NULL || (unsigned int)*(int *)&text->visible_line_count < (unsigned int)length) {
      old_text = text;
      FREE(old_text);
      if (((String *)&text)->Allocate(length) == NULL) {
        goto next_step;
      }
    }
    *(AnyData **)&text->font_style = (AnyData *)length;
    ((String *)&text)->CopyChars(new_text->unknown_8);
  }
next_step:;
  freed_text = new_text;
  FREE(freed_text);
  new_text = NULL;
  position = (Vec3 *)table_53;
  name_pointer = NULL;
  argument = (Vec3 *)table_53;
  ((String *)&new_text)->AssignLimited((ImageSource *)&argument, 0);
  if (name_pointer != NULL) {
    operator delete[]((void *)(int)position);
  }
  ((String *)&text)->Append((String *)&new_text);
  freed_text2 = new_text;
  FREE(freed_text2);
  Trigger_GetActionSecondValue(trigger, trigger->action_index, name);
  name_pointer = name;
  String_CreateFromTextRef((String *)&new_text, (ImageSource *)&name_pointer, NULL);
  ((String *)&text)->Append((String *)&new_text);
  freed_text3 = new_text;
  FREE(freed_text3);
  marker = (int *)GetApp()->game->FindEntityByName(name);
  destination = Vec3_Create(NULL);
  marker_object = marker;
  GET_POSITION(marker_object, (Vec3 *)&position);
  destination->Copy2((Vec3 *)&position);
  messages = (int)GetApp()->game->dispatcher;
  argument = destination;
  SendEntityEvent(messages, (Entity *)trigger, player, 0, 16, (char *)argument);
  if (destination != NULL) {
    operator delete((void *)(int)destination);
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
    target = GetApp()->game->FindEntityByName(name);
    if (target != NULL) {
      messages2 = (int)GetApp()->game->dispatcher;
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

int TriggerAction_OnLevelLoad(int handler_owner, TriggerZone *trigger) {
  char name[100];
  Entity *target;

  trigger->GetActionText(trigger->action, name);
  target = GetApp()->game->FindEntityByName(name);
  if (target != NULL) {
    SendEntityEvent((int)GetApp()->game->dispatcher, trigger, target, 0, 14, NULL);
  }
  return 1;
}

int TriggerAction_OpenDoor(int handler_owner, Trigger *trigger) {
  char name[100];
  Entity *door;
  int index;
  Entity *target;

  Trigger_GetActionTarget(trigger, trigger->action_index, name);
  door = GetApp()->game->FindEntityByName(name);
  if (door != NULL) {
    SendEntityEvent((int)GetApp()->game->dispatcher, (Entity *)trigger, door, 0, 25, NULL);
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
    target = GetApp()->game->FindEntityByName(name);
    if (target != NULL) {
      SendEntityEvent((int)GetApp()->game->dispatcher, target, target, 0, 38, NULL);
    }
  }
  return 1;
}

int TriggerAction_OpenSlitCover(int handler_owner, Trigger *trigger) {
  char name[100];
  Entity *target;

  Trigger_GetActionTarget(trigger, trigger->action_index, name);
  target = GetApp()->game->FindEntityByName(name);
  if (target != NULL) {
    SendEntityEvent((int)GetApp()->game->dispatcher, (Entity *)trigger, target, 0, 58, NULL);
  }
  return 1;
}

// Starts a cutscene: numbers over 100 are the submarine ride, others are looked up by name.
int TriggerAction_PlayCutscene(int handler_owner, Trigger *trigger) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int message[2];
    char *owns_text;
    int camera_file;
    alignas(4) short number;
    char name[100];
  } together;
  auto &message = together.message;
  auto &owns_text = together.owns_text;
  auto &camera_file = together.camera_file;
  auto &number = together.number;
  auto &name = together.name;
#else
  char name[100];
  short number;
  int camera_file;
  char *owns_text;
  int message[2];
#endif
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
  GameEngine *engine;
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
  number = ((short (*)(...))GET_HELPER()->atoi)(name);
  if (number > 100) {
    helpers = (BrewHelpers *)GetApp()->game->level->player;
    helpers2 = (BrewHelpers *)GetApp()->game->level->player;
    messages = (int)GetApp()->game->dispatcher;
    *message = 43;
    message[1] = 0;
    SendEntityEvent(messages, (Entity *)helpers2, (Entity *)helpers, 0, *message, (char *)message[1]);
    helpers3 = (BrewHelpers *)GetApp()->game->level->player;
    helpers4 = (BrewHelpers *)GetApp()->game->level->player;
    messages2 = (int)GetApp()->game->dispatcher;
    *message = 39;
    message[1] = 0;
    SendEntityEvent(messages2, (Entity *)helpers4, (Entity *)helpers3, 0, *message, (char *)message[1]);
    new_camera = new Camera(GetApp()->game->engine);
    GetApp()->game->level->cutscene_camera = new_camera;
    camera = GetApp()->game->level->cutscene_camera;
    camera_file = 0;
    message[1] = (int)"submarine_cam.cam";
    owns_text = NULL;
    *message = (int)"submarine_cam.cam";
    ((String *)&camera_file)->AssignLimited((ImageSource *)message, 0);
    if (owns_text != NULL) {
      operator delete[]((void *)message[1]);
    }
    camera->LoadAnimation(&camera_file);
    old_text = camera_file;
    FREE(old_text);
    GetApp()->game->level->cutscene_camera->PlayAnimation(0, 0, 0);
    camera2 = GetApp()->game->level->cutscene_camera;
    app = GetApp();
    screen_height = app->game->renderer->GetHeight();
    app2 = GetApp();
    screen_width = app2->game->renderer->GetWidth();
    *message = 32768;
    message[1] = 0x3200000;
    VCALL(camera2, CAMERA_SET_PERSPECTIVE)(camera2, screen_width * 0x10000, screen_height * 0x10000, 0x3c0000, *message,
                                           message[1]);
    engine = GetApp()->game->engine;
    engine->camera = GetApp()->game->level->cutscene_camera;
    GetApp()->game->level->ChangeState(32, 10);
  } else {
    SPRINTF(name, "%c", GetApp()->game->level->loader->GetSceneFileName(number));
    STRCPY(name, GetApp()->game->level->loader->GetSceneFileName(number));
    helpers5 = (BrewHelpers *)GetApp()->game->level->player;
    messages3 = (int)GetApp()->game->dispatcher;
    *message = 60;
    message[1] = (int)&number;
    SendEntityEvent(messages3, (Entity *)trigger, (Entity *)helpers5, 0, *message, (char *)message[1]);
    cutscene = (Model *)GetApp()->game->FindEntityByName(name);
    GetApp()->game->SetStateFlag(8);
    AT(int, cutscene, 336) = 1;
    GetApp()->game->level->unknown_15c = 1;
    if (cutscene->name.data != NULL && GetApp()->game->level->player->unknown_274 == 0) {
      GetApp()->game->level->player->unknown_274 = 1;
      AT(Camera *, cutscene, 340) = new Camera(GetApp()->game->engine);
      owns_text = ((char *)((int)cutscene + 360));
      String_CreateFromTextRef((String *)&camera_file, (ImageSource *)&owns_text, NULL);
      AT(Camera *, cutscene, 340)->LoadAnimation(&camera_file);
      old_text2 = camera_file;
      FREE(old_text2);
      AT(Camera *, cutscene, 340)->PlayAnimation(0, 1, 0);
      cutscene_camera = AT(Camera *, cutscene, 340);
      field_of_view = cutscene_camera->projection->unknown_100;
      app3 = GetApp();
      screen_height2 = app3->game->renderer->GetHeight();
      app4 = GetApp();
      screen_width2 = app4->game->renderer->GetWidth();
      *message = 32768;
      message[1] = 0x3e80000;
      VCALL(cutscene_camera, CAMERA_SET_PERSPECTIVE)(cutscene_camera, screen_width2 * 0x10000, screen_height2 * 0x10000,
                                                     field_of_view, *message, message[1]);
      GetApp()->game->engine->camera = AT(Camera *, cutscene, 340);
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

  helpers = (BrewHelpers *)GET_HELPER();
  if (GetApp()->game->level_number == 0) {
    door = (Door *)helpers->GetAppInstance()->game->FindEntityByName("bathy_door");
    if (door != NULL) {
      door->open_timer = 50;
    }
    helpers2 = (BrewHelpers *)GetApp()->game->level->player;
    helpers3 = (BrewHelpers *)GetApp()->game->level->player;
    SendEntityEvent((int)GetApp()->game->dispatcher, (Entity *)helpers3, (Entity *)helpers2, 0, 41, NULL);
    GetApp()->game->ClearPauseOverride();
    if (trigger->unknown_74 == 0) {
      door->offset = (Level *)trigger->unknown_74;
    }
  } else if (helpers->GetAppInstance()->game->level->unknown_154 == 0) {
    sector = GetApp()->game->FindSectorByName("02_medical_pevilion_a_sector03");
    for (i = 0; sector->model->part_count > i; i++) {
      if (STRCMP(((String *)((int)sector->model->meshes + 123 * i * 4 + 128))->GetText(), "01_leveractivation") == 0) {
        ((AnimatedModel *)sector->model)->PauseAnimation(2, i);
        ((AnimatedModel *)sector->model)->PauseAnimation(4, i);
        sector->model->OpenPrompt(1, i);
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
  message = ((short (*)(...))GET_HELPER()->atoi)(name);
  hud = GetApp()->game->level->hud;
  *(short *)((int)hud + GetApp()->game->level->hud->pending_dialogue_count * 8 + 0x111ec) = message;
  if (GetApp()->game->level_number == 0) {
    number = ATOI(name);
    if (number != 0 && number != 1 && number != 2 && number == 3) {
      ((Player *)GetApp()->game->FindEntityByName("player"))->StartVoiceLine(50, 0);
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
  target = GetApp()->game->FindEntityByName(name);
  if (target != NULL) {
    SendEntityEvent((int)GetApp()->game->dispatcher, (Entity *)trigger, target, 0, 56, NULL);
  }
  return 1;
}

void TriggerAction::SetDelay(int delay) { this->delay = delay; }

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
  number = ((short (*)(...))GET_HELPER()->atoi)(text);
  GetApp()->game->level->hud->message_id = number;
  if (GetApp()->game->level->hud->message_id < 100) {
    shown_number = GetApp()->game->level->hud->message_id;
    GetApp()->game->level->hud->shown_number = (signed char)shown_number;
  }
  helpers = (BrewHelpers *)GET_HELPER();
  if (GetApp()->game->level->player->guide_arrow != NULL) {
    helpers2 = (BrewHelpers *)GET_HELPER();
    if (helpers->GetAppInstance()->game->level->hud->message_id >= 100) {
      helpers2->GetAppInstance();
      if (GetApp()->game->level_number == 4 && *(unsigned short *)&GetApp()->game->level->hud->message_id == 121) {
        if (GetApp()->game->level->difficulty_step >= 3) {
          lock_number = GetApp()->game->level->hud->message_id;
          GuideArrow_SelectRoute(GetApp()->game->level->player->guide_arrow, lock_number % 100);
          lock = (Lock *)GetApp()->game->FindEntityByName("Lock_1");
          lock_trigger = (LockTrigger *)GetApp()->game->FindEntityByName("zTRIGGER_28");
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
            lever = (Lever *)GetApp()->game->FindEntityByName("Prop_lever_1");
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
      app->game->sound->Play(76);
    }
  } else {
    app2 = helpers->GetAppInstance();
    app2->game->sound->Play(76);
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
    target = GetApp()->game->FindEntityByName(text);
    if (target != NULL) {
      SendEntityEvent((int)GetApp()->game->dispatcher, target, target, 0, 38, NULL);
    }
  show_popup:;
    if (GetApp()->game->level->hud->message_id < 100) {
      GetApp()->game->level->hud->ShowHint();
      GetApp()->game->level->hud->hint_trigger = trigger;
    }
    return 1;
  }
  if (!1) {
    goto send_radio;
  }
  goto show_popup;
}

void TriggerAction::SetRepeatCount(int count) {
  short value;

  value = (short)count;
  if (count == 0) {
    value = 1;
  }
  repeat_count = value;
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
  GetApp()->game->level->tutorial->QueueTip((short)(first_page + message_id - 1));
  if (GetApp()->game->level_number == 0) {
    player_value = GetApp()->game->level->player->height;
    GetApp();
    should_close = player_value == 0xb0000;
    if (player_value >= 0xb0000) {
      should_close = trigger->message_id == 14;
    }
    if (should_close) {
      GetApp()->game->level->tutorial->Clear();
    }
  }
  if (GetApp()->game->level_number == 1) {
    player_value_level_1 = GetApp()->game->level->player->height;
    GetApp();
    if (player_value_level_1 <= 0x30000) {
      level_1_message = trigger->message_id;
      if (level_1_message == 4) {
        GetApp()->game->level->tutorial->Clear();
      }
    }
  }
  if (GetApp()->game->level_number == 3) {
    GetApp();
    if (GetApp()->game->level->player->height == 0x30000) {
      level_3_message = trigger->message_id;
      if (level_3_message == 3) {
        GetApp()->game->level->tutorial->Clear();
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
    target = GetApp()->game->FindEntityByName(name);
    if (target != NULL) {
      SendEntityEvent((int)GetApp()->game->dispatcher, target, target, 0, 38, NULL);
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
  spawned = GetApp()->game->FindEntityByName(name);
  if (spawned != NULL) {
    SendEntityEvent((int)GetApp()->game->dispatcher, (Entity *)trigger, spawned, 0, 30, NULL);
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
    target = GetApp()->game->FindEntityByName(name);
    if (target != NULL) {
      SendEntityEvent((int)GetApp()->game->dispatcher, target, target, 0, 38, NULL);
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
  app->game->sound->StopAll(0);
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
      sector = GetApp()->game->FindSectorByName("01_welcome_to_rapture_a_sector09");
      for (i = 0; sector->model->part_count > i; i = (i + 1) & 255) {
        if (STRCMP(((String *)((int)sector->model->meshes + 123 * i * 4 + 128))->GetText(), "air_lock_area") == 0) {
          ((AnimatedModel *)sector->model)->PauseAnimation(2, i);
          sector->model->OpenPrompt(0, i);
        }
      }
    }
    action_again = (Action *)((int)trigger->unknown_158 + trigger->action_index * 4);
    if (action_again->unknown_0->unknown_4 == 26) {
      sector_again = (SectorAgain *)GetApp()->game->FindSectorByName("01_welcome_to_rapture_a_sector09");
      for (j = 0; sector_again->animated_model->part_count > j; j = (j + 1) & 255) {
        if (STRCMP(((String *)((int)sector_again->animated_model->meshes + 123 * j * 4 + 128))->GetText(),
                   "air_lock_area") == 0) {
          sector_again->animated_model->PauseAnimation(2, j);
          ((Model *)(Level *)sector_again->animated_model)->OpenPrompt(1, j);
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
      sector = GetApp()->game->FindSectorByName("02_medical_pevilion_b_sector13");
      for (i = 0; sector->model->part_count > i; i = (i + 1) & 255) {
        ((AnimatedModel *)sector->model)->PauseAnimation(2, i);
        sector->model->OpenPrompt(1, i);
      }
    }
    action_again = (Action *)((int)trigger->unknown_158 + trigger->action_index * 4);
    if (action_again->unknown_0->unknown_4 == 31) {
      sector_again = (SectorAgain *)GetApp()->game->FindSectorByName("02_medical_pevilion_b_sector13");
      for (j = 0; sector_again->animated_model->part_count > j; j = (j + 1) & 255) {
        sector_again->animated_model->PauseAnimation(2, j);
        ((Model *)(Level *)sector_again->animated_model)->OpenPrompt(0, j);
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
  door = GetApp()->game->FindEntityByName(name);
  if (door != NULL) {
    SendEntityEvent((int)GetApp()->game->dispatcher, (Entity *)trigger, door, 0, 47, NULL);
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
    target = GetApp()->game->FindEntityByName(name);
    if (target != NULL) {
      SendEntityEvent((int)GetApp()->game->dispatcher, target, target, 0, 38, NULL);
    }
  }
  return 1;
}

TriggerAction::~TriggerAction() {}

TriggerZone::TriggerZone(char *name) : Entity(name) {
  Vec3 *own_position;

  unknown_144 = 0;
  start_delay = 0;
  repeat_value = 0;
  unknown_154 = (int)TriggerTargetList_methods;
  action_capacity = 0;
  action_growth = 16;
  actions = (TriggerAction **)MALLOC(0);
  action_count = 0;
  own_position = (Vec3 *)((int)this + 364);
  *(int *)&action_handlers = (int)TriggerActionList_methods;
  action_handlers.new_capacity = 0;
  action_handlers.unknown_10 = 16;
  action_handlers.value = (int *)MALLOC(0);
  action_handlers.index = 0;
  is_repeating = 0;
  Array_Construct((int)&bounds, (int)&bounds.min_x, 12, (int)Vec3_Create);
  level_events = GetApp()->game->level->coder;
  radius = 0x320000;
  action_count = 0;
  position = own_position;
  player = (Player *)GetApp()->game->FindEntityByName("player");
}

int TriggerZone::CheckEntered() {
  int was_inside;

  if (IsPlayerNear() != 0) {
    was_inside = player_inside;
    if (ContainsPlayer() != 0) {
      if (was_inside == 0) {
        player_inside = 1;
        return 1;
      }
    } else if (was_inside != 0) {
      player_inside = 0;
    }
  }
  return 0;
}

int TriggerZone::ContainsPlayer() {
  Vec3 position;
  App *app;

  app = GetApp();
  GET_POSITION(app->game->level->player, &position);
  return ContainsPoint(&position);
}

void TriggerZone::Disable() { is_entered = 1; }

void TriggerZone::Enable() { is_entered = 0; }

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

int TriggerZone::GetActionText(int index, char *text_out) { return STRCPY(text_out, (int)this + 25 * index * 4 + 376); }

int TriggerZone::IsPlayerNear() {
  Vec3 position;
  App *app;

  app = GetApp();
  GET_POSITION(app->game->level->player, &position);
  return ((TriggerZone *)((int)this + 120))->ContainsPoint(&position);
}

void TriggerZone::SetMaxCorner(Vec3 *corner) {
  int y;
  int z;

  y = corner->y;
  z = corner->z;
  max_corner = corner->x;
  this->y = y;
  z_2 = z;
}

void TriggerZone::SetMinCorner(Corner *corner) {
  AnyData *y;
  int z;

  y = corner->y;
  z = (int)corner->z;
  min_corner = corner->x;
  angle_x_2 = y;
  this->z = z;
}

int TriggerZone::SetName2(char *name) {
  unsigned int length;
  BrewHelpers *helpers;
  Function copy_function;

  length = STRLEN(name) & 255;
  if (length > 1) {
    helpers = (BrewHelpers *)GET_HELPER();
    copy_function = helpers->strcpy;
    return copy_function(((char *)((int)this + 4432)), name);
  }
  return length;
}

// When the player steps in, runs the zone's list of scripted actions in turn, with their delays and repeats.
int TriggerZone::Update(BaseEngine *) {
  Vec3 player_position;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int to_player[2];
    int found_index;
  } together;
  auto &to_player = together.to_player;
  auto &found_index = together.found_index;
#else
  int found_index;
  int to_player[2];
#endif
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

  GET_POSITION(player, &player_position);
  done_count = 0;
  if (player_position.x >= (int)bounds.min_x && player_position.x <= (int)bounds.max_x &&
      player_position.y >= (int)bounds.min_y && player_position.y <= (int)bounds.max_y &&
      player_position.z >= (int)bounds.min_z && player_position.z <= (int)bounds.max_z) {
    is_entered = this->is_entered;
    if (is_entered == 0) {
      index = 0;
      while (this->action_total > index) {
        entry = (CheckEntry *)&actions[index];
        TriggerZone_GetActionHandler((int)this->level_events, entry->action->kind, 0, &found_index);
        if (*(unsigned int *)&action_handlers.index < (unsigned int)this->action_total) {
          IntList_Add(&action_handlers, found_index);
        }
        index = (short)(index + 1);
        is_moving = 0;
      }
    }
  }
  if (is_solid == 0) {
    if (start_delay <= 0) {
      start_delay = 0;
      is_solid = 1;
    } else {
      start_delay = start_delay - 1;
    }
  } else if (repeat_value <= 0) {
    is_looping = is_repeating;
    if (is_looping == 0) {
      repeat_value = 0;
      unknown_144 = 1;
    } else {
      goto run_actions;
    }
  } else {
  run_actions:;
    action = 0;
    delay = 1;
    for (; *(unsigned int *)&action_handlers.index > action; action = (short)(action + 1)) {
      handler_slot = &action_handlers.value[action];
      if (*handler_slot != 0) {
        timer_entry = (CheckEntry *)&actions[action];
        if (timer_entry->action->GetDelay((AnyData *)delay) == 0) {
          count_entry = (CheckEntry *)&actions[action];
          if (count_entry->action->GetRepeatCount() <= 0) {
            repeats = is_repeating;
            if (repeats == 0) {
              goto next_delay;
            }
          }
          this->action = action;
          handler = &action_handlers.value[action];
          ((Function)*handler)(this->level_events, this);
          repeat_entry = (CheckEntry *)&actions[action];
          if (repeat_entry->action->repeat_count > 0) {
            repeat_entry->action->repeat_count = repeat_entry->action->repeat_count - 1;
          }
          done_entry = (CheckEntry *)&actions[action];
          if (done_entry->action->GetRepeatCount() <= 0) {
            repeats_again = is_repeating;
            if (repeats_again == 0) {
              level_events = (int)this->level_events;
              Lock_Ignore(level_events, this);
            }
          }
        }
      next_delay:;
        delay_entry = (CheckEntry *)&actions[action];
        delay = delay_entry->action->delay;
        if (delay > 0) {
          delay = delay - 1;
          delay_entry->action->delay = delay;
        }
      }
    }
    counted = 0;
    while (*(unsigned int *)&action_handlers.index > counted) {
      finished_entry = (CheckEntry *)&actions[counted];
      remaining = (AnyData *)finished_entry->action->GetRepeatCount();
      counted = (short)(counted + 1);
      if (remaining == NULL) {
        done_count = (done_count + 1) << 16;
      } else {
        continue;
      }
      done_count = done_count >> 16;
    }
    if (action_handlers.index == done_count && done_count != 0 && is_repeating == 0) {
      is_solid = 0;
      checked = 0;
      while (*(unsigned int *)&action_handlers.index > checked) {
        check_entry = (CheckEntry *)&actions[checked];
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
        self_zone = this;
        zone_name = self_zone->GetName();
        STRCPY(((char *)((int)GetApp()->game->level + 388)), zone_name);
      }
    }
  after_actions:;
    if (is_repeating == 1 && action_handlers.index != 0) {
      action_handlers.index = 0;
    }
  }
  is_moving = 0;
  if (GetApp()->game->level_number == 0) {
    action_total = action_count;
    if (action_total == 1) {
      action_list = actions;
      first_action = (*action_list)->kind;
      if (first_action == 8) {
        zone_position = position;
        GET_POSITION(player, &temp_vector);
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
            *&table_41) {
          to_player[1] = 0;
          ((Vec3 *)to_player)->Normalize();
          forward = player->facing;
          temp_vector.x = forward->x;
          temp_vector.y = forward->y;
          temp_vector.z = forward->z;
          angle = ((Vec3 *)to_player)->GetSignedAngle(&temp_vector);
          if (angle < 0) {
            angle = -angle;
          }
          if (angle <= 0x140000) {
            hints = GetApp()->game->level->hints;
            temp_vector.x = 2;
            temp_vector.y = 16;
            temp_vector.z = 1;
            hints->Show((Prop *)"Enter the Elevator ", 100, 100, temp_vector.x, temp_vector.y, temp_vector.z);
            app = GetApp();
            if (app->game->input->IsKeyDown(KEY_SELECT) != 0) {
              events = (int)GetApp()->game->dispatcher;
              temp_vector.x = 38;
              temp_vector.y = 0;
              SendEntityEvent(events, this, this, 0, temp_vector.x, (char *)temp_vector.y);
            }
          }
        }
      }
    }
  }
  return 1;
}

TriggerZone::~TriggerZone() {
  int action_count;
  unsigned int i;
  int *handler_list;
  CheckEntry *entry;
  CheckEntry *entry_again;

  action_count = this->action_count;
  for (i = 0; i < (unsigned int)(action_count & 255); i = (i + 1) & 255) {
    entry = (CheckEntry *)&actions[i];
    if (entry->action != NULL) {
      delete entry->action;
      entry_again = (CheckEntry *)&actions[i];
      entry_again->action = NULL;
    }
  }
  handler_list = (int *)&action_handlers;
  this->action_count = 0;
  action_handlers.index = 0;
  Array_Destruct((int)&bounds.offset_6, (int)&((char *)((int)this + 4432))[88], -12, (int)PointSlot_Destroy);
  *handler_list = (int)TriggerActionList_methods;
  if (action_handlers.value != NULL) {
    FREE(action_handlers.value);
    action_handlers.value = NULL;
  }
  unknown_154 = (int)TriggerTargetList_methods;
  if (actions != NULL) {
    FREE(actions);
    actions = NULL;
  }
}

int Trigger_Activate(LeadheadSplicer *trigger) {
  Entity *target;

  trigger->is_dead = 1;
  if (STRCMP(((char *)((int)trigger + 824)), "none") != 0 && STRCMP(((char *)((int)trigger + 824)), "undefined") != 0) {
    target = GetApp()->game->FindEntityByName(((char *)((int)trigger + 824)));
    if (target != NULL) {
      SendEntityEvent((int)GetApp()->game->dispatcher, trigger, target, 0, 38, NULL);
    }
  }
  trigger->model->PauseAnimation(1, 0);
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
  collision->DrawDebugShape(&minimum, &maximum);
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
  Level *current_level;
  App *app;
  App *app2;
  BrewHelpers *helpers;
  App *(*get_app)(...);
  BrewHelpers *helpers2;
  Level *level;
  int fade_frames;
  FileManager *files;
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
  FileManager *files_copy;
  FileManager *files_copy2;
  FileManager *files_copy3;
  FileManager *files_copy4;
  FileManager *files_copy5;
  FileManager *files_copy6;
  FileManager *files_copy7;
  FileManager *files_copy8;
  FileManager *files_copy9;
  FileManager *files_copy10;
  FileManager *files_copy11;
  FileManager *files_copy12;

  if (GetApp()->game->level->state == 18 && GetApp()->game->level->previous_state == 16) {
    return 1;
  }
  STRCPY(((char *)((int)GetApp()->game->level + 388)), text_inegun_m3d);
  if (GetApp()->game->level->unknown_2cc != 0) {
    return 1;
  }
  GetApp()->game->level->unknown_2cc = 1;
  if (GetApp()->game->level_number >= 7) {
    trigger->unknown_74 = 0;
    return 0;
  }
  Trigger_GetActionTarget(trigger, trigger->action_index, text);
  target_level = ((short (*)(...))GET_HELPER()->atoi)(text);
  current_level = (Level *)GetApp()->game->level_number;
  *(short *)&GetApp()->game->current_level = (int)current_level;
  GetApp();
  if (GetApp()->game->current_level == 0 ||
      (GetApp()->game->current_level == 2 && GetApp()->game->level->unknown_154 == 0 && (short)target_level != 5) ||
      GetApp()->game->current_level == 4) {
    app2 = GetApp();
    helpers = (BrewHelpers *)GET_HELPER();
    get_app = helpers->GetAppInstance;
    if (app2->game->current_level == 4 && (short)target_level == 7) {
      get_app()->game->level->ChangeState(17, 10);
      ((VoidFunction)Level_Update)(GetApp()->game->level);
      GetApp()->game->level->unknown_1ec = 1;
    } else {
      get_app()->game->level->ChangeState(30, 10);
      app = GetApp();
      ((VoidFunction)Level_Update)(app->game->level);
    }
  } else {
    if (GetApp()->game->current_level == 2 && GetApp()->game->level->unknown_154 != 0 && (short)target_level != 5) {
      GetApp()->game->level->ChangeState(30, 10);
      app = GetApp();
    } else {
      GetApp()->game->level->ChangeState(17, 10);
      GetApp()->game->level->unknown_1ec = 1;
      if ((short)target_level == 8) {
        GetApp()->game->level->unknown_1ec = 0;
      }
      app = GetApp();
    }
    ((VoidFunction)Level_Update)(app->game->level);
  }
  colour.alpha = 255;
  colour.red = 0;
  colour.green = 0;
  colour.blue = 0;
  helpers2 = (BrewHelpers *)GET_HELPER();
  if (GetApp()->game->level_number >= 6) {
    fade_frames = 15;
    level = helpers2->GetAppInstance()->game->level;
  } else {
    fade_frames = 25;
    level = helpers2->GetAppInstance()->game->level;
  }
  level->StartScreenFlash(&colour, fade_frames);
  if (GetApp()->game->level_number < 6) {
    GetApp()->game->save->WritePlayer(0);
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
          GetApp()->game->save->Write(1);
        } else {
          files_copy12 = files;
          VCALL(files_copy12, 8)(files_copy12, third_file);
        }
      }
    }
  }
  GetApp()->game->level_number = (short)target_level - 1;
  GetApp()->game->level->unknown_44.z = 0;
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
    entity = GetApp()->game->FindEntityByName(text);
    if (entity != NULL) {
      game_events = (int)GetApp()->game->dispatcher;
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
  Level *current_level;
  App *app;
  FileManager *files;
  int file;
  char *old_name;
  int second_file;
  char *old_name2;
  int index;
  Entity *entity;
  int game_events;
  FileManager *files_copy;
  FileManager *files_copy2;
  FileManager *files_copy3;
  FileManager *files_copy4;
  FileManager *files_copy5;
  FileManager *files_copy6;

  if (GetApp()->game->level->state != 18 || GetApp()->game->level->previous_state != 16) {
    STRCPY(((char *)((int)GetApp()->game->level + 388)), text_inegun_m3d);
    if (GetApp()->game->level->unknown_2cc == 0) {
      GetApp()->game->level->unknown_2cc = 1;
      Trigger_GetActionTarget(trigger, trigger->action_index, text);
      target_level = ((short (*)(...))GET_HELPER()->atoi)(text);
      current_level = (Level *)GetApp()->game->level_number;
      *(short *)&GetApp()->game->current_level = (int)current_level;
      if (GetApp()->game->current_level == 3 || GetApp()->game->current_level == 5) {
        GetApp()->game->level->ChangeState(30, 10);
        app = GetApp();
      } else {
        GetApp()->game->level->unknown_1ec = 1;
        GetApp()->game->level->ChangeState(17, 10);
        app = GetApp();
      }
      ((VoidFunction)Level_Update)(app->game->level);
      colour.green = 0;
      colour.blue = 0;
      colour.red = 0;
      colour.alpha = 255;
      GetApp()->game->level->StartScreenFlash(&colour, 25);
      GetApp()->game->save->WritePlayer(0);
      files = GetApp()->game->engine->files;
      String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
      file = files->Open((int *)&file_name, 2);
      old_name = file_name;
      FREE(old_name);
      files_copy = files;
      files_copy->Seek(file, 0, 20);
      if (GetApp()->game->level_number > 1) {
        files->Write(file, (int)"EXIST2", 10);
        files_copy2 = files;
        files_copy2->Close((File *)file);
        GetApp()->game->save->Write(2);
      } else {
        files->Close((File *)file);
      }
      if (GetApp()->game->level_number == 2 && (short)target_level == 5) {
        String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
        second_file = files->Open((int *)&file_name, 2);
        old_name2 = file_name;
        FREE(old_name2);
        files_copy3 = files;
        files_copy3->Seek(second_file, 0, 10);
        files_copy4 = files;
        files_copy4->Write(second_file, (int)"NOT1", 10);
        files_copy5 = files;
        files_copy5->Write(second_file, (int)"NOT2", 10);
        files_copy6 = files;
        files_copy6->Close((File *)second_file);
      }
      GetApp()->game->level_number = (short)target_level - 1;
      GetApp()->game->level->unknown_44.z = 0;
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
        entity = GetApp()->game->FindEntityByName(text);
        if (entity != NULL) {
          game_events = (int)GetApp()->game->dispatcher;
          file_name = NULL;
          SendEntityEvent(game_events, entity, entity, 0, 38, file_name);
        }
      }
    }
  }
  return 1;
}

int Trigger_SetLevelFlag(Player *trigger) {
  Level *level;

  level = GetApp()->game->level;
  level->unknown_114 = 0;
  level->unknown_138 = 1;
  trigger->is_dead = 1;
  return 0;
}

int Checkpoints_Render(Checkpoints *list, int show_message) {
  int i;

  if (show_message != 0) {
    if (list->message_timer > 2) {
      if (list->message_timer < 8) {
        GetApp()->game->text->DrawText("Checkpoint Save...", 140, 130, 21, 1);
        return VCALL(list->banner, QUAD_RENDER)(list->banner);
      }
      return list->message_timer;
    }
    return list->message_timer;
  }
  for (i = 0; list->count > i; i++) {
    ((TriggerZone *)((int)list + 61 * i * 4))->DebugDraw();
  }
  return list->count;
}

void Checkpoints_Update(Checkpoints *list) {
  int i;
  int timer;

  for (i = 0; list->count > i; i++) {
    if (((TriggerZone *)((int)list + 61 * i * 4))->CheckEntered() == 0) {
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
    GetApp()->game->save->Write(0);
    GetApp()->game->save->WritePlayer(0);
    return;
  }
}

void Checkpoints_Destroy(Checkpoints *checkpoints, int free_memory) {
  Quad *result;

  if (checkpoints->banner != NULL) {
    VCALL(checkpoints->banner, QUAD_DESTROY)(checkpoints->banner, 1);
    checkpoints->banner = NULL;
  }
  result = (Quad *)Array_Destruct((int)&((Bounds2 *)checkpoints->bounds)[9], (int)checkpoints - 244, -244,
                                  (int)BoxPair_Destroy);
  if (free_memory != 0) {
    operator delete((void *)(int)checkpoints);
    return;
  }
  return;
}

AreaTransitions::AreaTransitions() {
  Vec3 corner_1;
  Vec3 corner_2;
  Vec3 corner_3;
  Vec3 corner_4;

  Array_Construct((int)this, (int)&fade_quad, 244, (int)BoxPair_Create);
  fade_quad = new Quad(GetApp()->game->engine);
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
  fade_quad->SetColour(0, 0, 0, 0x10000);
  fade_quad->SetCorners(&corner_1, &corner_2, &corner_3, &corner_4);
  fade_quad->blend_mode = 1;
  fade_quad->is_blended = 1;
  Load(1);
}

void AreaTransitions::Load(int unused) {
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
    ((TextFile *)file)->Open(file_name);
    break;
  case 1:
    file_name = "01_welcome_to_rapture_b.as";
    ((TextFile *)file)->Open(file_name);
    break;
  case 2:
    file_name = "02_medical_pevilion_a.as";
    ((TextFile *)file)->Open(file_name);
    break;
  case 3:
    file_name = "02_medical_pevilion_b.as";
    ((TextFile *)file)->Open(file_name);
    break;
  case 4:
    file_name = "03_neptunes_bounty_a.as";
    ((TextFile *)file)->Open(file_name);
    break;
  case 5:
    file_name = "03_neptunes_bounty_b.as";
    ((TextFile *)file)->Open(file_name);
    break;
  case 6:
    file_name = "04_smugglers_hideout.as";
    ((TextFile *)file)->Open(file_name);
    break;
  }
  ((TextFile *)file)->NextLine();
  pair_count = ((TextFile *)file)->ReadInt();
  file[68] = (int)this + 2304;
  box_pair_count = (signed char)(int)pair_count;
  for (i = 0; AT(signed char, file[68], 145) > i; i = (signed char)(i + 1)) {
    ((TextFile *)file)->NextLine();
    entry = (BoundingBox *)((int)this + 61 * i * 4);
    AT(int, entry, 240) = 1;
    first_x = ((TextFile *)file)->ReadInt();
    first_z = -(int)((TextFile *)file)->ReadInt();
    first_y = ((TextFile *)file)->ReadInt();
    first_end_x = ((TextFile *)file)->ReadInt();
    first_end_z = -(int)((TextFile *)file)->ReadInt();
    first_end_y = ((TextFile *)file)->ReadInt();
    first_max_z = first_end_z;
    if (first_end_z < first_z) {
      first_max_z = first_z;
      first_min_z = first_end_z;
      first_z = first_min_z;
    }
    ((BoundingBox *)((int)entry + 120))
        ->Set(first_x, first_y, (AnyData *)first_z, first_end_x, first_end_y, (AnyData *)first_max_z);
    second_x = ((TextFile *)file)->ReadInt();
    second_z = -(int)((TextFile *)file)->ReadInt();
    second_y = ((TextFile *)file)->ReadInt();
    second_end_x = ((TextFile *)file)->ReadInt();
    second_end_z = -(int)((TextFile *)file)->ReadInt();
    second_end_y = ((TextFile *)file)->ReadInt();
    second_max_z = second_end_z;
    if (second_end_z < second_z) {
      second_max_z = second_z;
      second_min_z = second_end_z;
      second_z = second_min_z;
    }
    entry->Set(second_x, second_y, (AnyData *)second_z, second_end_x, second_end_y, (AnyData *)second_max_z);
    ((TextFile *)file)->NextLine();
  }
  ((TextFile *)file)->Destroy(0);
}

TriggerSounds *TriggerSounds_Create(TriggerSounds *sounds) {
  if (sounds == NULL) {
    sounds = (TriggerSounds *)operator new(1500);
    if (sounds == NULL) {
      sounds = NULL;
      return sounds;
    }
  }
  TriggerSounds_Load(sounds);
  return sounds;
}

TriggerSounds *TriggerSounds_Load(TriggerSounds *sounds) {
  int file[68];
  char line[100];
  int count;
  int i;

  if (sounds == NULL) {
    sounds = (TriggerSounds *)operator new(1500);
    if (sounds == NULL) {
      sounds = NULL;
    } else {
      goto load;
    }
  } else {
  load:;
    TextFile_Create((TextFile *)file);
    if (((TextFile *)file)->Open("trigger_sounds.txt") != NULL) {
      count = (int)((TextFile *)file)->ReadInt();
      for (i = 1; i <= (count & 255); i++) {
        ((TextFile *)file)->ReadString(line, 5);
        ((TextFile *)file)->ReadLine((char *)((int)sounds + 25 * i * 4), 100);
      }
    }
    ((TextFile *)file)->Destroy(0);
  }
  return sounds;
}

void TriggerZone::DebugDraw() {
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

  min_y = this->min_y;
  min_z = (int)position;
  collision = GetApp()->game->level->collision;
  from.x = min_x;
  from.y = min_y;
  from.z = min_z;
  to_y = this->min_y;
  to_z = (int)position;
  to.x = (int)right;
  to.y = to_y;
  to.z = to_z;
  collision->DrawDebugShape(&from, &to);
  second_min_y = this->second_min_y;
  second_min_z = this->second_min_z;
  second_collision = GetApp()->game->level->collision;
  from.x = unknown_d8;
  from.y = second_min_y;
  from.z = second_min_z;
  second_to_y = this->second_min_y;
  second_to_z = this->second_min_z;
  to.x = unknown_e4;
  to.y = second_to_y;
  to.z = second_to_z;
  second_collision->DrawDebugShape(&from, &to);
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
  is_start = event->unknown_4.Equals((String *)&start_name);
  start_text = start_name;
  FREE(start_text);
  if (is_start != 0) {
    sector = GetApp()->game->FindSectorByName("01_welcome_to_rapture_a_sector01");
    index = 0;
    GetApp()->game->level->unknown_68 = 1;
    for (; sector->model->part_count > index; index = (index + 1) & 255) {
      if (STRCMP(((String *)((int)sector->model->meshes + 123 * index * 4 + 128))->CStr(), "jonycutscene") == 0) {
        sector->model->OpenPrompt(1, index);
      }
    }
  } else {
    String_CreateFromTextA((String *)&stop_name, "stop_light", NULL);
    is_stop = event->unknown_4.Equals((String *)&stop_name);
    stop_text = stop_name;
    FREE(stop_text);
    if (is_stop == 0) {
      return;
    }
    stop_sector = (StopSector *)GetApp()->game->FindSectorByName("01_welcome_to_rapture_a_sector01");
    stop_index = 0;
    GetApp()->game->level->unknown_68 = 0;
    for (; stop_sector->unknown_2ec->unknown_88 > stop_index; stop_index = (stop_index + 1) & 255) {
      if (STRCMP(((String *)((int)stop_sector->unknown_2ec->unknown_90 + 123 * stop_index * 4 + 128))->CStr(),
                 "jonycutscene") == 0) {
        ((Model *)(Level *)stop_sector->unknown_2ec)->OpenPrompt(0, stop_index);
      }
    }
  }
}

void IntList::Add(int first, IntList *second) {
  *(int *)((int)this + AT(int, this, 180) * 8 + 20) = first;
  *(int *)((int)this + AT(int, this, 180) * 8 + 24) = (int)second;
  AT(int, this, 180)++;
}
