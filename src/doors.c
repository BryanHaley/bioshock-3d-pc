// Doors, lifts and locks.

#include "bioshock.h"

Door *Door_Create(Door *door, char *name) {
  if (door == NULL) {
    door = (Door *)operator_new(1324);
    if (door == NULL) {
      door = NULL;
      return door;
    }
  }
  EntityBase_Create((EntityBase *)door, name);
  door->methods = (int)Door_methods;
  Array_Construct((int)door + 388, (int)door + 484, 12, (int)Vec3_Create);
  door->unknown_4e8 = (int)IntList_methods2;
  door->list_growth = 16;
  door->list_capacity = 0;
  door->list_items = (int)MALLOC(0);
  door->list_count = 0;
  door->unknown_158 = 0;
  door->opener = (Opener *)Game_FindEntityByName(GetApp()->game, "player");
  door->radius = 0xa0000;
  door->is_active = 1;
  door->offset = NULL;
  door->is_moving = 0;
  door->is_locked = NULL;
  door->yaw = 0;
  door->is_sound_pending = 1;
  return door;
}

int Door_HandleMessage(Door *door, EntityMessage *command) {
  unsigned char code;
  Cover2 *cover;
  unsigned char door_kind;
  Enemy *splicer;
  Door *this_door;

  code = command->kind;
  if (code == 46) {
    door->is_locked = (LevelView *)1;
  } else if (code <= 46) {
    if (code != 17 && code != 18 && code == 25 && door->kind != 9 && door->kind != 5 &&
        (door->open_state == 0 || door->open_state == 2)) {
      Level_QueueSectorChange(GetApp()->game->level, door->opener, door);
      door->open_state = 3;
      door->open_timer = 80;
      if (GetApp()->game->level_number == 1) {
        door->open_timer = 105;
      }
      if (door->kind == 6) {
        cover = (Cover2 *)Game_FindEntityByName(GetApp()->game, "Prop_slit_cover_1");
        if (cover != NULL) {
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)door, (Entity *)cover, 0, 58, NULL);
          cover->unknown_218 = 30;
        }
      }
    }
  } else {
    switch (code) {
    case 56:
      door->is_solid = 0;
    default:
      break;
    case 47:
      door->open_state = 0;
      GetApp()->game->level->unknown_148 = 0;
      door->is_locked = NULL;
      if (GetApp()->game->level_number == 4) {
        this_door = door;
        if (STRCMP(VCALL(this_door, ENTITY_GET_NAME)(this_door), "Prop_door_square_7") == 0) {
          door->is_solid = 0;
          GetApp()->game->level->unknown_148 = 0;
        }
      }
      if (GetApp()->game->level_number != 4) {
        return 0;
      }
      door_kind = *(signed char *)&door->kind;
      if (door_kind != 6) {
        return 0;
      }
      splicer = (Enemy *)Game_FindEntityByName(GetApp()->game, "Splicer_DrGrossman_1");
      if (splicer != NULL) {
        splicer->is_solid = 0;
      }
      break;
    }
  }
  return 0;
}

int Door_HandleVisitor(Door *door, Visitor *visitor) {
  Vec3 visitor_position;
  Vec3 player_position;
  App *app;
  unsigned char visitor_type;
  int list_count;
  Cover *cover;
  App *(*get_app)();
  App *app2;
  App *app3;
  Entity *slit_cover;
  Visitor *visitor_object;

  GetApp();
  if (visitor != NULL) {
    visitor_object = visitor;
    VCALL(visitor_object, ENTITY_GET_POSITION)(&visitor_position, visitor_object);
    visitor_position.y += 0x50000;
    app = GetApp();
    VCALL(app->game->level->player, ENTITY_GET_POSITION)(&player_position, app->game->level->player);
    player_position.y += 0x50000;
    if (door->is_locked == NULL &&
        (Bounds_ContainsPoint((Bounds2 *)((int)door + 388), &visitor_position) != 0 || door->open_timer > 0)) {
      door->has_visitor = 1;
      visitor_type = visitor->visitor_type;
      if (door->open_timer <= 0) {
        if (visitor_type != 0) {
          door->open_timer = 50;
        }
        if (door->open_state != 0 && door->open_state != 2) {
          list_count = door->list_count;
          if (list_count == GetApp()->game->water_sectors.count) {
            return 1;
          }
        }
        Level_QueueSectorChange(GetApp()->game->level, (Opener *)visitor, door);
        if (door->kind == 6) {
          cover = (Cover *)Game_FindEntityByName(GetApp()->game, "Prop_slit_cover_1");
          if (cover != NULL) {
            SendEntityEvent(GetApp()->game->dispatcher, (Entity *)door, (Entity *)cover, 0, 58, NULL);
            cover->unknown_218 = 30;
          }
        }
        if (door->open_state == 0 &&
            (STRCMP(door->name, "Prop_door_square_2") != 0 || GetApp()->game->level_number != 1)) {
          get_app = GET_HELPER()->GetAppInstance;
          if (door->kind == 3 || door->kind == 1) {
            app2 = get_app();
            VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 17);
          } else {
            app3 = get_app();
            VCALL(app3->game->sound, SOUND_PLAY)(app3->game->sound, 1);
          }
        }
        door->open_state = 3;
        if (door->kind == 6) {
          slit_cover = Game_FindEntityByName(GetApp()->game, "Prop_slit_cover_1");
          if (slit_cover != NULL) {
            SendEntityEvent(GetApp()->game->dispatcher, (Entity *)door, slit_cover, 0, 58, NULL);
          }
        }
      }
      return 1;
    }
    if (door->has_visitor != 0 && door->open_state == 0) {
      GetApp();
      Game_IsEntityInWater(GetApp()->game, (EntityView4 *)door);
      door->has_visitor = 0;
      GetApp()->game->level->unknown_148 = 0;
    }
  }
  return 0;
}

void Door_LoadGlowModel(Door *door, char *file_name, int scale) {
  Model *model;
  Model *glow;
  int fixed_scale;

  model = Model_Create(NULL, GetApp()->game->engine);
  door->glow_model = model;
  Model_Load((ModelView *)model, file_name);
  VCALL(door->glow_model, MODEL_SET_SCALE)(door->glow_model, 0, 0, 0);
  VCALL(door->glow_model, MODEL_SET_ROTATION)(door->glow_model, 0, 0, 0);
  glow = door->glow_model;
  fixed_scale = scale * 0x10000;
  glow->scale_x = fixed_scale;
  glow->scale_y = fixed_scale;
  glow->scale_z = fixed_scale;
}

Model *Door_LoadModel(Door *door) {
  Model *model;
  char *file_name;
  Door *this_door;

  model = Model_Create(NULL, GetApp()->game->engine);
  door->model = model;
  if (door->kind <= 9) {
    file_name = "door_square.m3d";
    switch (door->kind) {
    case 1:
      Model_Load((ModelView *)model, "door_slider.m3d");
      model = Model_Create(NULL, GetApp()->game->engine);
      door->second_model = model;
      file_name = "door_slider.m3d";
      Model_Load((ModelView *)model, file_name);
      break;
    case 3:
      Model_Load((ModelView *)model, "door_thin.m3d");
      model = Model_Create(NULL, GetApp()->game->engine);
      door->second_model = model;
      file_name = "door_thin.m3d";
      Model_Load((ModelView *)model, file_name);
      break;
    case 4:
      file_name = "door_alpha_square.m3d";
      Model_Load((ModelView *)model, file_name);
      break;
    case 6:
      Model_Load((ModelView *)model, "door_with_slit.m3d");
      Door_LoadGlowModel(door, "door_with_slit_glow.m3d", 2);
      break;
    case 9:
      Model_Load((ModelView *)model, "bathy_door.m3d");
      door->offset = (LevelView *)-5898240;
      break;
    case 2:
    case 5:
    case 7:
    case 8:
      Model_Load((ModelView *)model, file_name);
      break;
    case 0:
      door->kind = 5;
      break;
    }
  } else {
    door->kind = 5;
  }
  door->open_state = 0;
  VCALL(door->model, MODEL_SET_SCALE)(door->model, 0, 0, 0);
  VCALL(door->model, MODEL_SET_ROTATION)(door->model, 0, 0, 0);
  if (door->second_model != NULL) {
    VCALL(door->second_model, MODEL_SET_SCALE)(door->second_model, 0, 0, 0);
    VCALL(door->second_model, MODEL_SET_ROTATION)(door->second_model, 0xb40000, 0, 0);
  }
  door->position = (int)&door->position_x;
  if (GetApp()->game->level_number == 0) {
    this_door = door;
    if (STRCMP(VCALL(this_door, ENTITY_GET_NAME)(this_door), "Prop_door_square_4") == 0) {
      door->is_locked = (LevelView *)1;
    }
  }
  if (door->model != NULL) {
    Model_SetYaw(door->model, door->yaw);
  }
  if (door->second_model != NULL) {
    return Model_SetYaw(door->second_model, door->yaw);
  }
  return door->second_model;
}

int Door_Render(Door *door) {
  OpenerPosition opener_position;
  Vec3 player_position;
  Vec3 *model_position;
  App *app;
  App *app2;
  Lock *lock;
  Model *model;
  Model *glow;
  int scale_y;
  int scale_z;
  App *app3;
  App *app4;
  App *app5;
  int message_y;
  App *app6;
  int message_x;
  App *app7;
  App *app8;
  App *app9;
  Model *this_model;
  Door *this_door;

  if (door->kind == 5 || (GetApp()->game->level_number == 1 && STRCMP(door->name, "Prop_door_square_2") == 0)) {
    return 0;
  }
  model_position = (Vec3 *)&door->model->position;
  model_position->x = door->position_x;
  model_position->y = door->position_y;
  model_position->z = door->position_z;
  VCALL(door->model, MODEL_SET_ROTATION)(door->model, door->angle_x_3, door->angle_y, door->angle_z);
  if (door->model != NULL) {
    Model_SetYaw(door->model, door->yaw);
  }
  if (door->second_model != NULL) {
    Model_SetYaw(door->second_model, door->yaw);
  }
  VCALL(door->model, MODEL_UPDATE)(door->model, 0, 1);
  if (door->second_model != NULL) {
    if (door->open_state == 0) {
      Vec3_Copy((Vec3 *)&door->second_model->position, (Vec3 *)door->position);
    }
    VCALL(door->second_model, MODEL_UPDATE)(door->second_model, 0, 1);
  }
  if (door->open_state != 1) {
    app = GetApp();
    VCALL(app->game->renderer, RENDERER_DRAW_MODEL)(app->game->renderer, door->model, 1);
    if (door->second_model != NULL) {
      app2 = GetApp();
      VCALL(app2->game->renderer, RENDERER_DRAW_MODEL)(app2->game->renderer, door->second_model, 1);
    }
  }
  if (door->glow_model != NULL) {
    lock = (Lock *)Game_FindEntityByName(GetApp()->game, "Lock_1");
    if (lock != NULL && door->kind == 6 && lock->is_solid != 0) {
      model = door->model;
      this_model = model;
      VCALL(this_model, MODEL_SET_ROTATION)(this_model, (int)model->angle_x + 0xb40000, model->angle_y, model->angle_z);
      Vec3_Copy((Vec3 *)&door->glow_model->position, (Vec3 *)door->position);
      glow = door->glow_model;
      scale_y = door->model->scale_y;
      scale_z = door->model->scale_z;
      glow->scale_x = door->model->scale_x;
      glow->scale_y = scale_y;
      glow->scale_z = scale_z;
      VCALL(door->glow_model, MODEL_SET_ROTATION)(door->glow_model, door->model->angle_x, door->model->angle_y,
                                                  door->model->angle_z);
      VCALL(door->glow_model, MODEL_UPDATE)(door->glow_model, 0, 1);
      app3 = GetApp();
      VCALL(app3->game->renderer, RENDERER_DRAW_MODEL)(app3->game->renderer, door->glow_model, 1);
    }
  }
  if (door->opener == NULL) {
    return 0;
  }
  VCALL(door->opener, 28)(&opener_position, door->opener);
  opener_position.unknown_4 += 0x50000;
  app4 = GetApp();
  VCALL(app4->game->level->player, ENTITY_GET_POSITION)(&player_position, app4->game->level->player);
  player_position.y += 0x50000;
  if (door->is_locked == NULL || Bounds_ContainsPoint((Bounds2 *)((int)door + 388), &player_position) == 0) {
    return 0;
  }
  GetApp();
  if (GetApp()->game->level_number == 1) {
    this_door = door;
    if (STRCMP(VCALL(this_door, ENTITY_GET_NAME)(this_door), "Prop_door_thin_1") == 0) {
      goto done;
    }
  }
  GetApp();
  if (GetApp()->game->level_number == 4 && (door->kind == 4 || door->kind == 6)) {
    return 0;
  }
  GetApp();
  if (GetApp()->game->level_number != 5) {
    GetApp();
    if (GetApp()->game->level_number != 6) {
    show_locked_hint:;
      if (door->opener->unknown_238 == NULL) {
        app5 = GetApp();
        message_y = (short)((VCALL(app5->game->renderer, RENDERER_GET_HEIGHT)(app5->game->renderer) >> 1) + 20);
        app6 = GetApp();
        message_x = (short)((VCALL(app6->game->renderer, RENDERER_GET_WIDTH)(app6->game->renderer) >> 1) - 10);
        app7 = GetApp();
      } else {
        if (door->opener->unknown_238->unknown_74 != 0) {
          return 0;
        }
        app8 = GetApp();
        message_y = (short)((VCALL(app8->game->renderer, RENDERER_GET_HEIGHT)(app8->game->renderer) >> 1) + 20);
        app9 = GetApp();
        message_x = (short)((VCALL(app9->game->renderer, RENDERER_GET_WIDTH)(app9->game->renderer) >> 1) - 10);
        app7 = GetApp();
      }
      HintText_Show(app7->game->level->hints, "This door is currently locked.", message_x, message_y, 2, 16, 1);
      goto done;
    }
  }
  if (door->kind == 4) {
    return 0;
  }
  goto show_locked_hint;
done:;
  return 0;
}

int Door_Reset(void) { return 0; }

void Door_SetAreaEnd(Door *door, SecondPoint *point) {
  AnyData *y;
  int z;

  y = point->angle_x_2;
  z = point->third_z;
  door->angle_x = point->angle_x;
  door->angle_x_2 = y;
  door->z_2 = z;
}

void Door_SetAreaStart(Door *door, Vec3 *point) {
  int y;
  int z;

  y = point->y;
  z = point->z;
  door->unknown_200 = point->x;
  door->y = y;
  door->z = z;
}

int Door_TurnSecondModel(int door, int angle) {
  Model *second_model;
  signed char is_first_quarter;
  int rotate;
  Model *model;

  second_model = (Model *)AT(int, door, 356);
  if (second_model != NULL) {
    model = second_model;
    VCALL(model, MODEL_SET_SCALE)(model, 0, 0, 0);
    is_first_quarter = (unsigned int)((angle >> 16) + 99) < 19;
    rotate = AT(int, *(int *)AT(int, door, 356), 36) + *(int *)AT(int, door, 356);
    if (!(!is_first_quarter && (unsigned int)((angle >> 16) - 81) >= 19)) {
      return ((Function)rotate)(AT(int, door, 356), 0x10e0000, 0, 0);
    }
    return ((Function)rotate)(AT(int, door, 356), 0xb40000, 0, 0);
  }
  return 0;
}

int Door_Update(Door *door) {
  Door_UpdateMovement(door);
  return 0;
}

void Door_UpdateFloorHeight(void) {}

// Opens and closes a door, sliding or lifting its leaves according to the kind of door.
LevelView *Door_UpdateMovement(Door *door) {
  Position8 position;
  Entity *slit_cover;
  int event_manager;
  LevelView *lock;
  App *app;
  LevelView *slam_offset;
  LevelView *result;
  LevelView *slow_offset;
  int slow_is_behind;
  int shifted_z;
  LevelView *slow_closing_leaf;
  int slow_closing_behind;
  int slow_closing_z;
  LevelView *slow_closing_new_z;
  App *app2;
  LevelView *heavy_offset;
  int heavy_is_behind;
  LevelView *heavy_new_z;
  LevelView *heavy_closing_leaf;
  int heavy_closing_behind;
  int heavy_closing_z;
  LevelView *heavy_closing_new_z;
  LevelView *lift_offset;
  LevelView *lower_offset;
  LevelView *slide_offset;
  LevelView *opening_leaf;
  int opening_behind;
  int opening_z;
  LevelView *opening_new_z;
  int second_behind;
  int second_z;
  LevelView *second_leaf;
  LevelView *second_new_z;
  LevelView *closing_leaf;
  int closing_behind;
  int closing_z;
  LevelView *closing_new_z;
  int closing_second_behind;
  int closing_second_z;
  LevelView *closing_second_leaf;
  LevelView *closing_second_new_z;
  int half_gap;
  Door *door_self;
  Door *door_named;
  Door *door_checked;

  if (door->open_timer > 0) {
    door->open_timer--;
  }
  if (Door_HandleVisitor(door, (Visitor *)door->opener) == 0) {
    if (door->open_state == 1 || door->open_state == 3) {
      GetApp();
      if (GetApp()->game->level_number == 1) {
        door_self = door;
        if (STRCMP(VCALL(door_self, ENTITY_GET_NAME)(door_self), "Prop_door_slider_1") == 0) {
          door->open_state = 4;
        } else {
          door->open_state = 2;
        }
      } else {
        door->open_state = 2;
      }
      if (door->kind == 4 || door->kind == 7) {
        GetApp()->game->level->unknown_148 = 0;
        door->is_solid = 0;
      }
      if (door->kind == 6) {
        slit_cover = Game_FindEntityByName(GetApp()->game, "Prop_slit_cover_1");
        if (slit_cover != NULL) {
          event_manager = GetApp()->game->dispatcher;
          position.unknown_0 = 59;
          position.unknown_4 = NULL;
          SendEntityEvent(event_manager, (Entity *)door, slit_cover, 0, position.unknown_0, position.unknown_4);
        }
      }
    }
    if (GetApp()->game->level_number == 1) {
      door_named = door;
      if (STRCMP(VCALL(door_named, ENTITY_GET_NAME)(door_named), "Prop_door_slider_2") == 0) {
        lock = door->is_locked;
        if (lock == NULL) {
          door->open_state = 3;
          *(int *)door->position = (int)door->closed_x - ((door->slide_x >> 6) * 4096 >> 10) * 64;
          AT(int, door->position, 8) = (int)door->closed_z - ((door->slide_z >> 6) * 4096 >> 10) * 64;
          if (door->second_model != NULL) {
            door->second_model->position =
                (CameraNode *)((int)door->closed_x + ((door->slide_x >> 6) * 4096 >> 10) * 64);
            door->second_model->result = (int)door->closed_z + ((door->slide_z >> 6) * 4096 >> 10) * 64;
          }
        }
      }
    }
  }
  if (door->kind <= 9) {
    result = (LevelView *)1;
    switch (door->kind) {
    case 9:
      if (door->open_timer > 0) {
        if (door->is_sound_pending != 0) {
          app = GetApp();
          VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 19);
          door->is_sound_pending = 0;
        }
        slam_offset = (LevelView *)((int)door->offset + 0x40000);
        door->offset = slam_offset;
        if ((int)slam_offset > 0) {
          door->offset = NULL;
        }
        VCALL(door->model, MODEL_SET_ROTATION)(door->model, door->offset, 0, 0);
        door->open_timer = 50;
      } else {
        door->offset = (LevelView *)-5898240;
        VCALL(door->model, MODEL_SET_ROTATION)(door->model, -5898240, 0, 0);
      }
      result = door->offset;
      door->angle_x_3 = (AnyData *)result;
    case 0:
    case 5:
      break;
    case 1:
    case 3:
      switch (door->open_state) {
      default:
        result = (LevelView *)1;
        break;
      case 0:
        *(int *)door->position = (int)door->closed_x;
        AT(int, door->position, 8) = (int)door->closed_z;
        result = (LevelView *)door->second_model;
        if (result == NULL) {
          break;
        }
        result->unknown_44 = (int)door->closed_x;
        result = door->closed_z;
        door->second_model->result = (int)result;
        break;
      case 1:
        *(int *)door->position = (int)door->closed_x - (24576 * (door->slide_x >> 6) >> 10) * 64;
        AT(int, door->position, 8) = (int)door->closed_z - (24576 * (door->slide_z >> 6) >> 10) * 64;
        result = (LevelView *)door->second_model;
        if (result == NULL) {
          break;
        }
        half_gap = 24576;
      place_second_leaf:;
        result->unknown_44 = (int)door->closed_x + ((door->slide_x >> 6) * half_gap >> 10) * 64;
        result = (LevelView *)((int)door->closed_z + ((door->slide_z >> 6) * half_gap >> 10) * 64);
        door->second_model->result = (int)result;
        break;
      case 2:
        *(int *)door->position = (int)door->closed_x - (((int)door->offset >> 6) * (door->slide_x >> 6) >> 10) * 64;
        VCALL(door->opener, 28)(&position, door->opener);
        closing_leaf = (LevelView *)door->position;
        if (position.unknown_8 < closing_leaf->closing_new_z) {
          closing_behind = 1;
        } else {
          closing_behind = 0;
        }
        closing_z = (int)door->closed_z - (((int)door->offset >> 6) * (door->slide_z >> 6) >> 10) * 64;
        if (closing_behind == 0) {
          closing_new_z = (LevelView *)(closing_z - 0x10000);
        } else {
          closing_new_z = (LevelView *)(closing_z + 0x10000);
        }
        closing_leaf->closing_new_z = (int)closing_new_z;
        if (door->second_model != NULL) {
          door->second_model->position =
              (CameraNode *)((int)door->closed_x + (((int)door->offset >> 6) * (door->slide_x >> 6) >> 10) * 64);
          VCALL(door->opener, 28)(&position, door->opener);
          if (position.unknown_8 < AT(int, door->position, 8)) {
            closing_second_behind = 1;
          } else {
            closing_second_behind = 0;
          }
          closing_second_z = (int)door->closed_z + (((int)door->offset >> 6) * (door->slide_z >> 6) >> 10) * 64;
          closing_second_leaf = (LevelView *)door->second_model;
          if (closing_second_behind != 0) {
            closing_second_new_z = (LevelView *)(closing_second_z + 0x10000);
          } else {
            closing_second_new_z = (LevelView *)(closing_second_z - 0x10000);
          }
          closing_second_leaf->load_step = (int)closing_second_new_z;
        }
        result = (LevelView *)((int)door->offset - 0x40000);
        door->offset = result;
        if ((int)result >= 0) {
          break;
        }
        door->open_state = 0;
        door->offset = NULL;
        app2 = GetApp();
        result = app2->game->level;
        result->unknown_148 = 0;
        break;
      case 3:
        slide_offset = (LevelView *)((int)door->offset + 0x40000);
        door->offset = slide_offset;
        if ((int)slide_offset > 0x180000) {
          door->open_state = 1;
          door->offset = (LevelView *)0x190000;
        }
        *(int *)door->position = (int)door->closed_x - (((int)door->offset >> 6) * (door->slide_x >> 6) >> 10) * 64;
        VCALL(door->opener, 28)(&position, door->opener);
        opening_leaf = (LevelView *)door->position;
        if (position.unknown_8 < opening_leaf->closing_new_z) {
          opening_behind = 1;
        } else {
          opening_behind = 0;
        }
        opening_z = (int)door->closed_z - (((int)door->offset >> 6) * (door->slide_z >> 6) >> 10) * 64;
        if (opening_behind == 0) {
          opening_new_z = (LevelView *)(opening_z - 0x10000);
        } else {
          opening_new_z = (LevelView *)(opening_z + 0x10000);
        }
        opening_leaf->closing_new_z = (int)opening_new_z;
        if (door->second_model != NULL) {
          door->second_model->position =
              (CameraNode *)((int)door->closed_x + (((int)door->offset >> 6) * (door->slide_x >> 6) >> 10) * 64);
          VCALL(door->opener, 28)(&position, door->opener);
          if (position.unknown_8 < AT(int, door->position, 8)) {
            second_behind = 1;
          } else {
            second_behind = 0;
          }
          second_z = (int)door->closed_z + (((int)door->offset >> 6) * (door->slide_z >> 6) >> 10) * 64;
          second_leaf = (LevelView *)door->second_model;
          if (second_behind != 0) {
            second_new_z = (LevelView *)(second_z + 0x10000);
          } else {
            second_new_z = (LevelView *)(second_z - 0x10000);
          }
          second_leaf->load_step = (int)second_new_z;
        }
        result = (LevelView *)GetApp()->game->level_number;
        if ((int)result != 1) {
          break;
        }
        door_checked = door;
        result = (LevelView *)STRCMP(VCALL(door_checked, ENTITY_GET_NAME)(door_checked), "Prop_door_slider_2");
        if (result != NULL) {
          break;
        }
        result = door->is_locked;
        if (result != NULL) {
          break;
        }
        door->open_state = 3;
        *(int *)door->position = (int)door->closed_x - (6144 * (door->slide_x >> 6) >> 10) * 64;
        AT(int, door->position, 8) = (int)door->closed_z - (6144 * (door->slide_z >> 6) >> 10) * 64;
        result = (LevelView *)door->second_model;
        if (result == NULL) {
          break;
        }
        half_gap = 6144;
        goto place_second_leaf;
      case 4:
        *(int *)door->position = (int)door->closed_x - (24576 * (door->slide_x >> 6) >> 10) * 64;
        AT(int, door->position, 8) = (int)door->closed_z - (24576 * (door->slide_z >> 6) >> 10) * 64;
        result = (LevelView *)door->second_model;
        half_gap = 24576;
        if (result == NULL) {
          break;
        }
        goto place_second_leaf;
      }
      break;
    case 2:
    case 4:
    case 6:
      if (door->open_state == 0) {
        result = door->closed_y;
        AT(int, door->position, 4) = (int)result;
      } else if (door->open_state == 1) {
        result = (LevelView *)((int)door->closed_y + 0x210000);
        AT(int, door->position, 4) = (int)result;
      } else if (door->open_state != 2) {
        result = (LevelView *)1;
        if (door->open_state == 3) {
          lift_offset = (LevelView *)((int)door->offset + 0x40000);
          door->offset = lift_offset;
          if ((int)lift_offset > 0x200000) {
            door->open_state = 1;
            door->offset = (LevelView *)0x210000;
          }
        apply_height:;
          result = (LevelView *)((int)door->closed_y + (int)door->offset);
          AT(int, door->position, 4) = (int)result;
        }
      } else {
        lower_offset = (LevelView *)((int)door->offset - 0x40000);
        door->offset = lower_offset;
        if ((int)lower_offset < 0) {
          door->open_state = 0;
          door->offset = NULL;
          GetApp()->game->level->unknown_148 = 0;
        }
        goto apply_height;
      }
      break;
    case 7:
      if (door->open_state != 0) {
        if (door->open_state != 1) {
          if (door->open_state != 2) {
            result = (LevelView *)1;
            if (door->open_state == 3) {
              heavy_offset = (LevelView *)((int)door->offset + 0x20000);
              door->offset = heavy_offset;
              if ((int)heavy_offset > 0x180000) {
                door->open_state = 1;
                door->offset = (LevelView *)0x190000;
              }
              *(int *)door->position =
                  (int)door->closed_x - (((int)door->offset >> 6) * (door->slide_x >> 6) >> 10) * 64;
              VCALL(door->opener, 28)(&position, door->opener);
              result = (LevelView *)door->position;
              if (position.unknown_8 < result->closing_new_z) {
                heavy_is_behind = 1;
              } else {
                heavy_is_behind = 0;
              }
              shifted_z = (int)door->closed_z - (((int)door->offset >> 6) * (door->slide_z >> 6) >> 10) * 64;
              if (heavy_is_behind != 0) {
              nudge_forward:;
                heavy_new_z = (LevelView *)(shifted_z + 0x10000);
              } else {
              nudge_back:;
                heavy_new_z = (LevelView *)(shifted_z - 0x10000);
              }
              result->closing_new_z = (int)heavy_new_z;
            }
          } else {
            *(int *)door->position = (int)door->closed_x - (((int)door->offset >> 6) * (door->slide_x >> 6) >> 10) * 64;
            VCALL(door->opener, 28)(&position, door->opener);
            heavy_closing_leaf = (LevelView *)door->position;
            if (position.unknown_8 < heavy_closing_leaf->closing_new_z) {
              heavy_closing_behind = 1;
            } else {
              heavy_closing_behind = 0;
            }
            heavy_closing_z = (int)door->closed_z - (((int)door->offset >> 6) * (door->slide_z >> 6) >> 10) * 64;
            if (heavy_closing_behind == 0) {
              heavy_closing_new_z = (LevelView *)(heavy_closing_z - 0x10000);
            } else {
              heavy_closing_new_z = (LevelView *)(heavy_closing_z + 0x10000);
            }
            heavy_closing_leaf->closing_new_z = (int)heavy_closing_new_z;
            result = (LevelView *)((int)door->offset - 0x20000);
            door->offset = result;
            if ((int)result < 0) {
              door->open_state = 0;
              door->offset = NULL;
              app2 = GetApp();
              result = app2->game->level;
              result->unknown_148 = 0;
            }
          }
        } else {
          *(int *)door->position = (int)door->closed_x + (24576 * (door->slide_x >> 6) >> 10) * 64;
          result = (LevelView *)((int)door->closed_z + (24576 * (door->slide_z >> 6) >> 10) * 64);
          AT(int, door->position, 8) = (int)result;
        }
      } else {
      snap_closed:;
        *(int *)door->position = (int)door->closed_x;
        result = door->closed_z;
        AT(int, door->position, 8) = (int)result;
      }
      break;
    case 8:
      if (door->open_state != 0) {
        if (door->open_state != 1) {
          if (door->open_state != 2) {
            result = (LevelView *)1;
            if (door->open_state == 3) {
              slow_offset = (LevelView *)((int)door->offset + 0x10000);
              door->offset = slow_offset;
              if ((int)slow_offset > 0x180000) {
                door->open_state = 1;
                door->offset = (LevelView *)0x190000;
              }
              *(int *)door->position =
                  (int)door->closed_x + (((int)door->offset >> 6) * (door->slide_x >> 6) >> 10) * 64;
              VCALL(door->opener, 28)(&position, door->opener);
              result = (LevelView *)door->position;
              if (position.unknown_8 < result->closing_new_z) {
                slow_is_behind = 1;
              } else {
                slow_is_behind = 0;
              }
              shifted_z = (int)door->closed_z + (((int)door->offset >> 6) * (door->slide_z >> 6) >> 10) * 64;
              if (slow_is_behind != 0) {
                goto nudge_forward;
              }
              goto nudge_back;
            }
          } else {
            *(int *)door->position = (int)door->closed_x + (((int)door->offset >> 6) * (door->slide_x >> 6) >> 10) * 64;
            VCALL(door->opener, 28)(&position, door->opener);
            slow_closing_leaf = (LevelView *)door->position;
            if (position.unknown_8 < slow_closing_leaf->closing_new_z) {
              slow_closing_behind = 1;
            } else {
              slow_closing_behind = 0;
            }
            slow_closing_z = (int)door->closed_z + (((int)door->offset >> 6) * (door->slide_z >> 6) >> 10) * 64;
            if (slow_closing_behind == 0) {
              slow_closing_new_z = (LevelView *)(slow_closing_z - 0x10000);
            } else {
              slow_closing_new_z = (LevelView *)(slow_closing_z + 0x10000);
            }
            slow_closing_leaf->closing_new_z = (int)slow_closing_new_z;
            result = (LevelView *)((int)door->offset - 0x10000);
            door->offset = result;
            if ((int)result < 0) {
              door->open_state = 0;
              door->offset = NULL;
              app2 = GetApp();
              result = app2->game->level;
              result->unknown_148 = 0;
            }
          }
        } else {
          *(int *)door->position = (int)door->closed_x - (24576 * (door->slide_x >> 6) >> 10) * 64;
          result = (LevelView *)((int)door->closed_z - (24576 * (door->slide_z >> 6) >> 10) * 64);
          AT(int, door->position, 8) = (int)result;
        }
      } else {
        goto snap_closed;
      }
      break;
    }
  } else {
    result = (LevelView *)1;
  }
  return result;
}

Quad *Door_Destroy(Door *door, int should_free) {
  Quad *result;

  door->methods = (int)Door_methods;
  door->list_count = 0;
  if (door->glow_model != NULL) {
    VCALL(door->glow_model, MODEL_DESTROY)(door->glow_model, 1);
    door->glow_model = NULL;
  }
  if (door->model != NULL) {
    VCALL(door->model, MODEL_DESTROY)(door->model, 1);
    door->model = NULL;
  }
  if (door->second_model != NULL) {
    VCALL(door->second_model, MODEL_DESTROY)(door->second_model, 1);
    door->second_model = NULL;
  }
  door->unknown_4e8 = (int)IntList_methods2;
  if (door->list_items != 0) {
    FREE(door->list_items);
    door->list_items = 0;
  }
  Array_Destruct((int)door + 472, (int)&door->closed_x, -12, (int)PointSlot_Destroy);
  result = EntityBase_Destroy((EntityBase *)door, 0);
  if (should_free != 0) {
    return (Quad *)operator_delete((int)door);
  }
  return result;
}

Lock *Lock_Create(Lock *lock, char *name) {
  int *door_slot;
  int *radius_slot;

  if (lock == NULL) {
    lock = (Lock *)operator_new(580);
    if (lock == NULL) {
      lock = NULL;
      return lock;
    }
  }
  EntityBase_Create((EntityBase *)lock, name);
  lock->methods = (int)Lock_methods;
  door_slot = (int *)&lock->door;
  *door_slot = 0;
  lock->position = (Vec3 *)((int)lock + 332);
  radius_slot = &lock->radius;
  *radius_slot = 0x30000;
  return lock;
}

// Handles using or hitting a lock: opens its door and fires the linked story triggers.
int Lock_HandleMessage(Lock *lock, EntityMessage *message) {
  Vec3 camera_target;
  Vec3 lock_position;
  Vec3 player_forward;
  Vec3 to_lock;
  Vec3 player_position;
  Vec3 temp_vector;
  char *door_name;
  BrewHelpers *helpers;
  unsigned char lock_kind;
  Door *found_door;
  int events;
  FirstTrigger *first_trigger;
  SecondTrigger *second_trigger;
  ThirdTrigger *third_trigger;
  Door *hit_door;
  PlayerEntity *player_entity;
  char *trigger_name;
  unsigned char door_kind;
  int events_with_key;
  Entity *target;
  App *app;
  int events_unlock;
  int events_target;
  int ammo_amount;
  BrewHelpers *helpers2;
  Game *game;
  char *zone_name;
  Entity *zone;
  int events_trigger;
  Entity *extra_zone;
  int events_second;
  Lock *self_lock;
  Lock *self_again;

  door_name = lock->door_name;
  helpers = GET_HELPER();
  switch (*(unsigned char *)&message->kind) {
  case 18:
    if (lock->lock_kind != 5 && lock->lock_kind != 6) {
      if (helpers->GetAppInstance()->game->level_number == 4) {
        lock_kind = *(signed char *)&lock->lock_kind;
        if (lock_kind == 4) {
          return 0;
        }
      }
      if (lock->door == NULL) {
        found_door = (Door *)Game_FindEntityByName(GetApp()->game, door_name);
        lock->door = found_door;
        if (found_door == NULL) {
          goto after_open;
        }
      }
      lock->door->is_locked = NULL;
      lock->is_dead = 1;
      if (GetApp()->game->level_number != 0) {
        lock->is_solid = 0;
      }
      events = GetApp()->game->dispatcher;
      temp_vector.x = 0;
      SendEntityEvent(events, (Entity *)lock, (Entity *)lock->door, 0, 25, (char *)temp_vector.x);
      Player_StopVoiceLine((PlayerView8 *)GetApp()->game->level->player);
      if (GetApp()->game->level_number == 0) {
        first_trigger = (FirstTrigger *)Game_FindEntityByName(GetApp()->game, "zTRIGGER_13");
        if (first_trigger != NULL) {
          first_trigger->unknown_74 = 0;
        }
        second_trigger = (SecondTrigger *)Game_FindEntityByName(GetApp()->game, "zTRIGGER_24");
        if (second_trigger != NULL) {
          second_trigger->unknown_74 = 0;
        }
        third_trigger = (ThirdTrigger *)Game_FindEntityByName(GetApp()->game, "zTRIGGER_31");
        if (third_trigger != NULL) {
          third_trigger->unknown_74 = 0;
        }
      }
    after_open:;
      if (GetApp()->game->level_number == 0) {
        GetApp()->game->level->unknown_74 = 0;
        GetApp()->game->level->is_door_tip_ready = 0;
      }
    }
    return 0;
  case 17:
    if (lock->lock_kind == 1) {
      if (lock->door == NULL) {
        hit_door = (Door *)Game_FindEntityByName(helpers->GetAppInstance()->game, door_name);
        lock->door = hit_door;
        if (hit_door == NULL) {
          return 0;
        }
      }
      lock->is_dead = 1;
      player_entity = (PlayerEntity *)Game_FindEntityByName(GetApp()->game, "player");
      trigger_name = lock->trigger_name;
      door_kind = *(signed char *)&lock->door->kind;
      if (lock->animated_model_2 != NULL) {
        if (door_kind == 5) {
          lock->door->is_solid = 0;
        }
        events_with_key = GetApp()->game->dispatcher;
        temp_vector.x = 0;
        SendEntityEvent(events_with_key, (Entity *)lock, (Entity *)lock->door, 0, 25, (char *)temp_vector.x);
        lock->door->is_locked = NULL;
        Player_StopVoiceLine((PlayerView8 *)GetApp()->game->level->player);
        if (STRCMP(trigger_name, "none") != 0 && STRCMP(trigger_name, "undefined") != 0) {
          target = Game_FindEntityByName(GetApp()->game, trigger_name);
          if (target != NULL) {
            app = GetApp();
            events_target = app->game->dispatcher;
            temp_vector.x = 0;
            SendEntityEvent(events_target, (Entity *)lock, target, 0, 38, (char *)temp_vector.x);
          }
        }
      } else {
        if (door_kind == 5) {
          lock->door->is_solid = 0;
        }
        events_unlock = GetApp()->game->dispatcher;
        temp_vector.x = 0;
        SendEntityEvent(events_unlock, (Entity *)lock, (Entity *)lock->door, 0, 25, (char *)temp_vector.x);
        lock->door->is_locked = NULL;
        lock->is_solid = 0;
        Player_StopVoiceLine((PlayerView8 *)GetApp()->game->level->player);
        TutorialBox_Clear(GetApp()->game->level->tutorial);
        if (STRCMP(trigger_name, "none") != 0 && STRCMP(trigger_name, "undefined") != 0) {
          target = Game_FindEntityByName(GetApp()->game, trigger_name);
          if (target != NULL) {
            app = GetApp();
            events_target = app->game->dispatcher;
            temp_vector.x = 0;
            SendEntityEvent(events_target, (Entity *)lock, target, 0, 38, (char *)temp_vector.x);
          }
        }
      }
      if (GetApp()->game->level_number == 0) {
        self_lock = lock;
        if (STRCMP(VCALL(self_lock, ENTITY_GET_NAME)(self_lock), "Lock_1") == 0) {
          Player_StopVoiceLine((PlayerView8 *)player_entity);
          TutorialBox_Clear(GetApp()->game->level->tutorial);
          if (player_entity->unknown_90 > 0x30000) {
            ammo_amount = GetApp()->game->level->tutorial->text_page + 12;
            TutorialBox_Show(GetApp()->game->level->tutorial, 30, ammo_amount);
          }
          Player_StartVoiceLine((PlayerView9 *)player_entity, 14, 360);
          GetApp()->game->level->unknown_80 = 1;
          AnimatedModel_ResumeAnimation(lock->animated_model_2, 1, 0);
        }
      }
      return 0;
    }
    if (lock->lock_kind == 4 && helpers->GetAppInstance()->game->level_number == 4 &&
        GetApp()->game->level->player->has_used_override != 0) {
      GetApp()->game->level->player->has_used_override = 0;
      if (GetApp()->game->current_level != 5 || GetApp()->game->level->difficulty_step >= 3) {
        lock->unknown_240 = (int *)Game_FindEntityByName(GetApp()->game, "player");
        Camera_GetViewPosition(&temp_vector, GetApp()->game->level->camera);
        Vec3_Copy(&camera_target, &temp_vector);
        VCALL(lock->unknown_240, 28)(&temp_vector, lock->unknown_240);
        Vec3_Copy(&player_position, &temp_vector);
        self_again = lock;
        VCALL(self_again, ENTITY_GET_POSITION)(&temp_vector, self_again);
        Vec3_Copy(&lock_position, &temp_vector);
        Vec3_Subtract(&temp_vector, &lock_position, &player_position);
        Vec3_Copy(&to_lock, &temp_vector);
        to_lock.y = 0;
        Vec3_Normalize(&to_lock);
        Entity_GetFacing(&temp_vector, (Entity *)lock->unknown_240);
        Vec3_Copy(&player_forward, &temp_vector);
        player_forward.y = 0;
        if ((int)CollisionWorld_GetDistance(GetApp()->game->level->collision, &camera_target, &lock_position) <
                0x190000 &&
            GetApp()->game->level_number == 4 &&
            (unsigned int)((int)ArcCos((int)Vec3_Dot(&to_lock, &player_forward)) >> 16) < 40) {
          lock->is_solid = 0;
          lock->is_active = 0;
          Player_StopVoiceLine((PlayerView8 *)GetApp()->game->level->player);
          TutorialBox_Clear(GetApp()->game->level->tutorial);
          Game_FindEntityByName(GetApp()->game, "player");
          helpers2 = GET_HELPER();
          if (GetApp()->game->level->difficulty_step >= 3) {
            game = helpers2->GetAppInstance()->game;
            zone_name = "zTRIGGER_28";
          } else {
            game = helpers2->GetAppInstance()->game;
            zone_name = "zTRIGGER_27";
          }
          zone = Game_FindEntityByName(game, zone_name);
          if (zone != NULL) {
            events_trigger = GetApp()->game->dispatcher;
            temp_vector.x = 0;
            SendEntityEvent(events_trigger, (Entity *)lock, zone, 0, 38, (char *)temp_vector.x);
          }
          extra_zone = Game_FindEntityByName(GetApp()->game, "zTRIGGER_7");
          if (extra_zone != NULL) {
            events_second = GetApp()->game->dispatcher;
            temp_vector.x = 0;
            SendEntityEvent(events_second, (Entity *)lock, extra_zone, 0, 38, (char *)temp_vector.x);
          }
        }
      }
    }
    return 0;
  default:
    return 0;
  }
}

void Lock_Ignore(int unused, TriggerZone *trigger) {}

void Lock_LoadGlowModel(Lock *lock, char *file_name, int scale) {
  AnimatedModel *new_model;
  AnimatedModel *glow_model;
  int fixed_scale;

  new_model = (AnimatedModel *)Model_Create(NULL, GetApp()->game->engine);
  lock->light_model = (Model *)new_model;
  Model_Load((ModelView *)new_model, file_name);
  VCALL(lock->light_model, MODEL_SET_SCALE)(lock->light_model, 0, 0, 0);
  VCALL(lock->light_model, MODEL_SET_ROTATION)(lock->light_model, 0, 0, 0);
  glow_model = (AnimatedModel *)lock->light_model;
  fixed_scale = scale * 0x10000;
  glow_model->scale_x = (char *)fixed_scale;
  glow_model->scale_y = (char *)fixed_scale;
  glow_model->scale_z = (char *)fixed_scale;
}

Position11 **Lock_LoadModels(Lock *lock) {
  int file_name;
  int name_text[3];
  BrewHelpers *helpers;
  AnimatedModel *spark_rubble;
  int old_name;
  int *rubble_model_2;
  AnimatedModel *spark_model;
  AnimatedModel *wrench_rubble;
  int old_name_2;
  App *app;
  int *chain_model;
  AnimatedModel *rubble;
  LevelView *level_number;
  AnimatedModel *rubble_model;
  Vec3 *position;
  AnimatedModel *rubble_object;

  helpers = GET_HELPER();
  switch (lock->lock_kind) {
  default:
  next_step:;
    app = helpers->GetAppInstance();
    chain_model = (int *)Model_Create(NULL, app->game->engine);
    lock->model = (Model *)chain_model;
    Model_Load((ModelView *)chain_model, "lock_chain.m3d");
    Lock_LoadGlowModel(lock, "lock_glow.m3d", 2);
    break;
  case 1:
    if (helpers->GetAppInstance()->game->level_number == 0) {
      wrench_rubble = AnimatedModel_Create(NULL, GetApp()->game->engine);
      lock->animated_model_2 = wrench_rubble;
      AnimatedModel_Load(wrench_rubble, "rubble_wrench_hit.m3d");
      file_name = 0;
      name_text[1] = (int)"rubble_wrench_hit.a3d";
      name_text[2] = 0;
      *name_text = (int)"rubble_wrench_hit.a3d";
      String_AssignLimited((String *)&file_name, (ImageSource *)name_text, 0);
      if (name_text[2] != 0) {
        operator_delete_array(name_text[1]);
      }
      AnimatedModel_AddAnimationName(lock->animated_model_2, (String *)&file_name);
      old_name_2 = file_name;
      FREE(old_name_2);
      AnimatedModel_PlayAnimationSlot(lock->animated_model_2, 0, 1);
      AnimatedModel_SetKeyEventValue(lock->animated_model_2, 1, 0, 0);
      AnimatedModel_PauseAnimation(lock->animated_model_2, 1, 0);
      lock->radius = 0xa0000;
    }
    app = GetApp();
    chain_model = (int *)Model_Create(NULL, app->game->engine);
    lock->model = (Model *)chain_model;
    Model_Load((ModelView *)chain_model, "lock_chain.m3d");
    Lock_LoadGlowModel(lock, "lock_glow.m3d", 2);
    break;
  case 2:
    lock->model = Model_Create(NULL, helpers->GetAppInstance()->game->engine);
    if (GetApp()->game->level_number == 0) {
      Model_Load((ModelView *)lock->model, "switch.m3d");
      spark_model = (AnimatedModel *)Model_Create(NULL, GetApp()->game->engine);
      lock->light_model = (Model *)spark_model;
      Model_Load((ModelView *)spark_model, "bioshock_spark.m3d");
      VCALL(lock->light_model, MODEL_SET_SCALE)(lock->light_model, 0, 0, 0);
      VCALL(lock->light_model, MODEL_SET_ROTATION)(lock->light_model, 0, 0, 0);
    } else {
      Model_Load((ModelView *)lock->model, "lock_chain.m3d");
      Lock_LoadGlowModel(lock, "lock_glow.m3d", 2);
    }
    lock->animated_model_2 = NULL;
    break;
  case 6:
    spark_rubble = AnimatedModel_Create(NULL, helpers->GetAppInstance()->game->engine);
    lock->animated_model_2 = spark_rubble;
    AnimatedModel_Load(spark_rubble, "rubble_1.m3d");
    file_name = 0;
    name_text[1] = (int)"rubble_1.a3d";
    name_text[2] = 0;
    *name_text = (int)"rubble_1.a3d";
    String_AssignLimited((String *)&file_name, (ImageSource *)name_text, 0);
    if (name_text[2] != 0) {
      operator_delete_array(name_text[1]);
    }
    AnimatedModel_AddAnimationName(lock->animated_model_2, (String *)&file_name);
    old_name = file_name;
    FREE(old_name);
    AnimatedModel_PlayAnimationSlot(lock->animated_model_2, 0, 1);
    AnimatedModel_SetKeyEventValue(lock->animated_model_2, 1, 0, 0);
    AnimatedModel_PauseAnimation(lock->animated_model_2, 1, 0);
    lock->height = 0x20000;
    break;
  case 5:
    rubble_model_2 = (int *)Model_Create(NULL, helpers->GetAppInstance()->game->engine);
    lock->model = (Model *)rubble_model_2;
    Model_Load((ModelView *)rubble_model_2, "rubble2.m3d");
    lock->animated_model_2 = NULL;
    break;
  case 4:
    lock->radius = 0xa0000;
    lock->animated_model_2 = NULL;
    break;
  case 0:
  case 3:
    goto next_step;
  }
  if (lock->model != NULL) {
    VCALL(lock->model, MODEL_SET_SCALE)(lock->model, 0, 0, 0);
    VCALL(lock->model, MODEL_SET_ROTATION)(lock->model, 0, 0, 0);
    lock->position = (Vec3 *)&lock->model->position;
  }
  rubble = lock->animated_model_2;
  if (rubble != NULL) {
    rubble_object = rubble;
    VCALL(rubble_object, MODEL_SET_SCALE)(rubble_object, 0, 0, 0);
    VCALL(lock->animated_model_2, MODEL_SET_ROTATION)(lock->animated_model_2, 0, 0, 0);
    level_number = (LevelView *)GetApp()->game->level_number;
    if (level_number != NULL) {
      rubble_model = lock->animated_model_2;
      lock->position = (Vec3 *)&rubble_model->position;
      return &rubble_model->position;
    }
    lock = (Lock *)&lock->position;
    position = (Vec3 *)lock->methods;
    rubble_model = lock->animated_model;
    return (Position11 **)Vec3_Copy((Vec3 *)&rubble_model->position, position);
  }
  return NULL;
}

int Lock_Render(Lock *lock) {
  BrewHelpers *helpers;
  App *app;
  App *app2;
  Door *door;
  int is_door_locked;
  Model *light;
  int rotation_y;
  int rotation_z;
  App *app3;
  App *app4;
  Door *other_door;
  int is_other_locked;
  Model *other_light;
  int other_rotation_y;
  int other_rotation_z;
  App *app5;
  Lock *self_lock;

  helpers = GET_HELPER();
  if (lock->animated_model_2 != NULL) {
    app = helpers->GetAppInstance();
    VCALL(app->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app->game->renderer, lock->animated_model_2, 1);
  } else if (lock->model != NULL) {
    if (lock->lock_kind == 1 && helpers->GetAppInstance()->game->level_number == 0) {
      VCALL(lock->model, MODEL_SET_ROTATION)(lock->model, 0, 0, 0);
    }
    if (GetApp()->game->level_number == 1) {
      self_lock = lock;
      if (STRCMP(VCALL(self_lock, ENTITY_GET_NAME)(self_lock), "Lock_1") == 0) {
        VCALL(lock->model, MODEL_SET_ROTATION)(lock->model, 0xb40000, 0, 0);
        app2 = GetApp();
        VCALL(app2->game->renderer, RENDERER_DRAW_MODEL)(app2->game->renderer, lock->model, 1);
        if (lock->light_model != NULL) {
          door = lock->door;
          if (door != NULL) {
            is_door_locked = (int)door->is_locked;
            if (is_door_locked != 0) {
              VCALL(lock->light_model, MODEL_SET_SCALE)(lock->light_model, lock->position->x, lock->position->y,
                                                        lock->position->z);
              light = lock->light_model;
              rotation_y = lock->model->scale_y;
              rotation_z = lock->model->scale_z;
              light->scale_x = lock->model->scale_x;
              light->scale_y = rotation_y;
              light->scale_z = rotation_z;
              VCALL(lock->light_model, MODEL_SET_ROTATION)(lock->light_model, lock->model->angle_x,
                                                           lock->model->angle_y, lock->model->angle_z);
              VCALL(lock->light_model, MODEL_UPDATE)(lock->light_model, 0, 1);
              app3 = GetApp();
              VCALL(app3->game->renderer, RENDERER_DRAW_MODEL)(app3->game->renderer, lock->light_model, 1);
            }
          }
        }
      }
    }
    if (GetApp()->game->level_number == 0 || GetApp()->game->level_number == 3 || GetApp()->game->level_number == 5 ||
        GetApp()->game->level_number == 6) {
      if (GetApp()->game->level_number == 3) {
        VCALL(lock->model, MODEL_SET_ROTATION)(lock->model, 0, 0, 0);
        VCALL(lock->model, MODEL_UPDATE)(lock->model, 0, 1);
      }
      app4 = GetApp();
      VCALL(app4->game->renderer, RENDERER_DRAW_MODEL)(app4->game->renderer, lock->model, 1);
      if (lock->light_model != NULL) {
        other_door = lock->door;
        if (other_door != NULL) {
          is_other_locked = (int)other_door->is_locked;
          if (is_other_locked != 0) {
            VCALL(lock->light_model, MODEL_SET_SCALE)(lock->light_model, lock->position->x, lock->position->y,
                                                      lock->position->z);
            other_light = lock->light_model;
            other_rotation_y = lock->model->scale_y;
            other_rotation_z = lock->model->scale_z;
            other_light->scale_x = lock->model->scale_x;
            other_light->scale_y = other_rotation_y;
            other_light->scale_z = other_rotation_z;
            VCALL(lock->light_model, MODEL_SET_ROTATION)(lock->light_model, lock->model->angle_x, lock->model->angle_y,
                                                         lock->model->angle_z);
            VCALL(lock->light_model, MODEL_UPDATE)(lock->light_model, 0, 1);
            app5 = GetApp();
            VCALL(app5->game->renderer, RENDERER_DRAW_MODEL)(app5->game->renderer, lock->light_model, 1);
          }
        }
      }
    }
  }
  return 0;
}

int Lock_Reset(void) { return 0; }

void Lock_SetFirstVector(Lock *lock, Vector *vector) {
  AnyData *y;
  int z;

  y = vector->y;
  z = vector->z;
  lock->angle_x = vector->x;
  lock->angle_x_2 = y;
  lock->z = z;
}

void Lock_SetSecondVector(Lock *lock, Vector *vector) {
  AnyData *y;
  int z;

  y = vector->y;
  z = vector->z;
  lock->angle_x_3 = vector->x;
  lock->angle_x_4 = y;
  lock->z_2 = z;
}

int Lock_Update(Lock *lock) {
  AnimatedModel *model;
  int frame_count;
  int other_frame_count;
  Door *door;
  int is_locked;
  AnimatedModel *first_level_model;

  if (GetApp()->game->level_number == 2 || GetApp()->game->level_number == 3 || GetApp()->game->level_number == 4) {
    Lock_UpdateHints(lock);
  }
  if (lock->animated_model_2 != NULL) {
    model = lock->animated_model_2;
    if (GetApp()->game->level_number == 0) {
      first_level_model = model;
      VCALL(first_level_model, MODEL_UPDATE)(first_level_model, 0, 1);
      VCALL(lock->animated_model_2, MODEL_SET_POSITION)(lock->animated_model_2, lock->position);
      frame_count = AnimatedModel_GetFrameCount(lock->animated_model_2, 1, 0);
      if (frame_count - 1 == AnimatedModel_GetCurrentFrame(lock->animated_model_2, 1, 0)) {
        AnimatedModel_PauseAnimation(lock->animated_model_2, 1, 0);
      }
    } else if (model != NULL) {
      other_frame_count = AnimatedModel_GetFrameCount(model, 1, 0);
      if (other_frame_count - 1 == AnimatedModel_GetCurrentFrame(lock->animated_model_2, 1, 0)) {
        AnimatedModel_PauseAnimation(lock->animated_model_2, 1, 0);
      }
      VCALL(lock->animated_model_2, MODEL_UPDATE)(lock->animated_model_2, 0, 1);
    }
  }
  if (lock->door == NULL) {
    door = (Door *)Game_FindEntityByName(GetApp()->game, lock->door_name);
    lock->door = door;
    if (door != NULL) {
      is_locked = lock->is_solid;
      if (is_locked != 0) {
        is_locked = 1;
      }
      door->is_locked = (LevelView *)is_locked;
    }
  }
  return 0;
}

void Lock_UpdateFloorHeight(void) {}

// Shows the right voice line and sign when the player is near certain locks.
LevelView *Lock_UpdateHints(Lock *lock) {
  Vec3 camera_position;
  Vec3 lock_position;
  Vec3 player_forward;
  Vec3 to_lock;
  Vec3 player_position;
  Vec3 temp_vector;
  int height_difference;
  int voice_line;
  int one;
  BrewHelpers *helpers;
  App *app;
  int screen_height;
  App *app2;
  int screen_width;
  HintText *hints;
  short tip_index;
  App *app3;
  App *app4;
  int other_height;
  App *app5;
  int other_width;
  HintText *other_hints;
  short other_tip_index;
  App *app6;
  App *app7;
  LevelView *distance;
  App *app8;
  Lock *self_lock;

  lock->unknown_240 = (int *)Game_FindEntityByName(GetApp()->game, "player");
  Camera_GetViewPosition(&temp_vector, GetApp()->game->level->camera);
  Vec3_Copy(&camera_position, &temp_vector);
  VCALL(lock->unknown_240, 28)(&temp_vector, lock->unknown_240);
  Vec3_Copy(&player_position, &temp_vector);
  self_lock = lock;
  VCALL(self_lock, ENTITY_GET_POSITION)(&temp_vector, self_lock);
  Vec3_Copy(&lock_position, &temp_vector);
  Vec3_Subtract(&temp_vector, &lock_position, &player_position);
  Vec3_Copy(&to_lock, &temp_vector);
  to_lock.y = 0;
  Vec3_Normalize(&to_lock);
  Entity_GetFacing(&temp_vector, (Entity *)lock->unknown_240);
  Vec3_Copy(&player_forward, &temp_vector);
  player_forward.y = 0;
  if (lock->lock_kind == 5) {
    if ((int)CollisionWorld_GetDistance(GetApp()->game->level->collision, &camera_position, &lock_position) <
        0x4b0000) {
      height_difference = camera_position.y - lock_position.y;
      if (height_difference < 0) {
        height_difference = -height_difference;
      }
      if (height_difference < 0x190000) {
        if (GetApp()->game->level->player->is_tip_pending == 0) {
          Player_StartVoiceLine((PlayerView9 *)GetApp()->game->level->player, 1, 360);
        }
      } else {
        goto next_step;
      }
    } else {
    next_step:;
      voice_line = GetApp()->game->level->player->pending_tip;
      if (voice_line == 1 && GetApp()->game->level->player->is_tip_pending != 0) {
        Player_StopVoiceLine((PlayerView8 *)GetApp()->game->level->player);
      }
    }
  }
  if (lock->lock_kind == 4) {
    if ((int)CollisionWorld_GetDistance(GetApp()->game->level->collision, &camera_position, &lock_position) <
        0x190000) {
      if ((unsigned int)((int)ArcCos((int)Vec3_Dot(&to_lock, &player_forward)) >> 16) >= 40) {
        return NULL;
      }
      if (GetApp()->game->level_number == 4) {
        one = 1;
        helpers = GET_HELPER();
        if (GetApp()->game->current_level == 5) {
          if (helpers->GetAppInstance()->game->level->difficulty_step >= 3) {
            app = GetApp();
            screen_height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
            app2 = GetApp();
            screen_width = VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer);
            hints = GetApp()->game->level->hints;
            temp_vector.x = 13;
            temp_vector.y = 1;
            HintText_Show(hints, "FONTAINE FISHERIES' ENTRANCE", (short)((screen_width >> 1) - 10),
                          (short)((screen_height >> 1) + 60), 2, temp_vector.x, temp_vector.y);
            tip_index = GetApp()->game->level->tutorial->text_page;
            HelpText_ShowTip((HelpText3 *)GetApp()->game->level->tutorial, tip_index - 1);
            app3 = GetApp();
            app3->game->level->can_override = one;
          }
        } else {
          app4 = helpers->GetAppInstance();
          other_height = VCALL(app4->game->renderer, RENDERER_GET_HEIGHT)(app4->game->renderer);
          app5 = GetApp();
          other_width = VCALL(app5->game->renderer, RENDERER_GET_WIDTH)(app5->game->renderer);
          other_hints = GetApp()->game->level->hints;
          temp_vector.x = 13;
          temp_vector.y = 1;
          HintText_Show(other_hints, "FONTAINE FISHERIES' ENTRANCE", (short)((other_width >> 1) - 10),
                        (short)((other_height >> 1) + 60), 2, temp_vector.x, temp_vector.y);
          other_tip_index = GetApp()->game->level->tutorial->text_page;
          HelpText_ShowTip((HelpText3 *)GetApp()->game->level->tutorial, other_tip_index - 1);
          app3 = GetApp();
          app3->game->level->can_override = one;
        }
        if (GetApp()->game->level->player->is_tip_pending == 0) {
          Player_StartVoiceLine((PlayerView9 *)GetApp()->game->level->player, 1, 0);
          GetApp()->game->level->player->tip_timer = 365;
        }
      }
    } else {
      Player_StopVoiceLine((PlayerView8 *)GetApp()->game->level->player);
      GetApp()->game->level->can_override = 0;
    }
  }
  if (lock->lock_kind == 1) {
    app6 = GetApp();
    if (app6->game->level->player->active_hand != 0) {
      app7 = GetApp();
      if (app7->game->level_number == 1) {
        distance = CollisionWorld_GetDistance(GetApp()->game->level->collision, &camera_position, &lock_position);
        if ((int)distance < 0x4b0000) {
          app8 = GetApp();
          if (app8->game->level->player->is_tip_pending == 0) {
            return (LevelView *)Player_StartVoiceLine((PlayerView9 *)GetApp()->game->level->player, 53, 0);
          }
          return (LevelView *)app8->game->level->player->is_tip_pending;
        }
        return distance;
      }
      return (LevelView *)app7->game->level_number;
    }
    return (LevelView *)app6->game->level->player->active_hand;
  }
  return (LevelView *)lock->lock_kind;
}

Quad *Lock_Destroy(Lock *lock, int free_memory) {
  Quad *result;

  lock->methods = (int)Lock_methods;
  if (lock->model != NULL) {
    VCALL(lock->model, MODEL_DESTROY)(lock->model, 1);
    lock->model = NULL;
  }
  if (lock->animated_model_2 != NULL) {
    VCALL(lock->animated_model_2, MODEL_DESTROY)(lock->animated_model_2, 1);
    lock->animated_model_2 = NULL;
  }
  if (lock->light_model != NULL) {
    VCALL(lock->light_model, MODEL_DESTROY)(lock->light_model, 1);
    lock->light_model = NULL;
  }
  result = EntityBase_Destroy((EntityBase *)lock, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)lock);
  }
  return result;
}
