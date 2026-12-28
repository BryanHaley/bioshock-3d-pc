// Doors, lifts and locks.

#include "bioshock.h"

Door::Door(char *name) : Entity(name) {
  Array_Construct((int)this + 388, (int)this + 484, 12, (int)Vec3_Create);
  AT(int, this, 1256) = (int)IntList_methods2;
  unknown_4e8.nav_node_growth = 16;
  unknown_4e8.nav_node_capacity = 0;
  AT(int, this, 1260) = (int)MALLOC(0);
  unknown_4e8.nav_node_count = 0;
  unknown_158 = 0;
  opener = (AnimatedEntity *)GetApp()->game->FindEntityByName("player");
  radius = 0xa0000;
  is_active = 1;
  offset = NULL;
  is_moving = 0;
  is_locked = NULL;
  yaw = 0;
  is_sound_pending = 1;
}

int Door::HandleMessage(EntityMessage *command, int) {
  unsigned char code;
  Cover2 *cover;
  unsigned char door_kind;
  Enemy *splicer;
  Door *this_door;

  code = command->kind;
  if (code == 46) {
    is_locked = (Level *)1;
  } else if (code <= 46) {
    if (code != 17 && code != 18 && code == 25 && kind != 9 && kind != 5 && (open_state == 0 || open_state == 2)) {
      GetApp()->game->level->QueueSectorChange(opener, this);
      open_state = 3;
      open_timer = 80;
      if (GetApp()->game->level_number == 1) {
        open_timer = 105;
      }
      if (kind == 6) {
        cover = (Cover2 *)GetApp()->game->FindEntityByName("Prop_slit_cover_1");
        if (cover != NULL) {
          SendEntityEvent((int)GetApp()->game->dispatcher, this, (Entity *)cover, 0, 58, NULL);
          cover->unknown_218 = 30;
        }
      }
    }
  } else {
    switch (code) {
    case 56:
      is_solid = 0;
    default:
      break;
    case 47:
      open_state = 0;
      GetApp()->game->level->unknown_148 = 0;
      is_locked = NULL;
      if (GetApp()->game->level_number == 4) {
        this_door = this;
        if (STRCMP(this_door->GetName(), "Prop_door_square_7") == 0) {
          is_solid = 0;
          GetApp()->game->level->unknown_148 = 0;
        }
      }
      if (GetApp()->game->level_number != 4) {
        return 0;
      }
      door_kind = *(signed char *)&kind;
      if (door_kind != 6) {
        return 0;
      }
      splicer = (Enemy *)GetApp()->game->FindEntityByName("Splicer_DrGrossman_1");
      if (splicer != NULL) {
        splicer->is_solid = 0;
      }
      break;
    }
  }
  return 0;
}

int Door::HandleVisitor(AnimatedEntity *visitor) {
  Vec3 visitor_position;
  Vec3 player_position;
  App *app;
  unsigned char visitor_type;
  int list_count;
  Cover *cover;
  App *(*get_app)(...);
  App *app2;
  App *app3;
  Entity *slit_cover;
  AnimatedEntity *visitor_object;

  GetApp();
  if (visitor != NULL) {
    visitor_object = visitor;
    GET_POSITION(visitor_object, &visitor_position);
    visitor_position.y += 0x50000;
    app = GetApp();
    GET_POSITION(app->game->level->player, &player_position);
    player_position.y += 0x50000;
    if (is_locked == NULL &&
        (((TriggerZone *)((int)this + 388))->ContainsPoint(&visitor_position) != 0 || open_timer > 0)) {
      has_visitor = 1;
      visitor_type = *(signed char *)&visitor->type;
      if (open_timer <= 0) {
        if (visitor_type != 0) {
          open_timer = 50;
        }
        if (open_state != 0 && open_state != 2) {
          list_count = unknown_4e8.nav_node_count;
          if (list_count == (*(Sectors *)&GetApp()->game->list_4).count) {
            return 1;
          }
        }
        GetApp()->game->level->QueueSectorChange(visitor, this);
        if (kind == 6) {
          cover = (Cover *)GetApp()->game->FindEntityByName("Prop_slit_cover_1");
          if (cover != NULL) {
            SendEntityEvent((int)GetApp()->game->dispatcher, this, (Entity *)cover, 0, 58, NULL);
            cover->unknown_218 = 30;
          }
        }
        if (open_state == 0 &&
            (STRCMP(((char *)((int)this + 8)), "Prop_door_square_2") != 0 || GetApp()->game->level_number != 1)) {
          get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
          if (kind == 3 || kind == 1) {
            app2 = get_app();
            app2->game->sound->Play(17);
          } else {
            app3 = get_app();
            app3->game->sound->Play(1);
          }
        }
        open_state = 3;
        if (kind == 6) {
          slit_cover = GetApp()->game->FindEntityByName("Prop_slit_cover_1");
          if (slit_cover != NULL) {
            SendEntityEvent((int)GetApp()->game->dispatcher, this, slit_cover, 0, 58, NULL);
          }
        }
      }
      return 1;
    }
    if (has_visitor != 0 && open_state == 0) {
      GetApp();
      GetApp()->game->IsEntityInWater(this);
      has_visitor = 0;
      GetApp()->game->level->unknown_148 = 0;
    }
  }
  return 0;
}

void Entity::LoadGlowModel(char *file_name, int scale) {
  Model *model;
  Model *glow;
  int fixed_scale;

  model = new Model(GetApp()->game->engine);
  AT(Model *, this, 324) = model;
  Model_Load((ModelView *)model, file_name);
  AT(Model *, this, 324)->SetScale(0, 0, 0);
  AT(Model *, this, 324)->SetRotation(0, 0, 0);
  glow = AT(Model *, this, 324);
  fixed_scale = scale * 0x10000;
  glow->scale_x = fixed_scale;
  glow->scale_y = fixed_scale;
  glow->scale_z = fixed_scale;
}

Model *Entity::DoorLoadModel() {
  Model *model;
  char *file_name;
  Entity *this_door;

  model = new Model(GetApp()->game->engine);
  AT(Model *, this, 320) = model;
  if (AT(unsigned char, this, 373) <= 9) {
    file_name = "door_square.m3d";
    switch (AT(unsigned char, this, 373)) {
    case 1:
      Model_Load((ModelView *)model, "door_slider.m3d");
      model = new Model(GetApp()->game->engine);
      AT(Model *, this, 356) = model;
      file_name = "door_slider.m3d";
      Model_Load((ModelView *)model, file_name);
      break;
    case 3:
      Model_Load((ModelView *)model, "door_thin.m3d");
      model = new Model(GetApp()->game->engine);
      AT(Model *, this, 356) = model;
      file_name = "door_thin.m3d";
      Model_Load((ModelView *)model, file_name);
      break;
    case 4:
      file_name = "door_alpha_square.m3d";
      Model_Load((ModelView *)model, file_name);
      break;
    case 6:
      Model_Load((ModelView *)model, "door_with_slit.m3d");
      LoadGlowModel("door_with_slit_glow.m3d", 2);
      break;
    case 9:
      Model_Load((ModelView *)model, "bathy_door.m3d");
      AT(Level *, this, 540) = (Level *)-5898240;
      break;
    case 2:
    case 5:
    case 7:
    case 8:
      Model_Load((ModelView *)model, file_name);
      break;
    case 0:
      AT(unsigned char, this, 373) = 5;
      break;
    }
  } else {
    AT(unsigned char, this, 373) = 5;
  }
  AT(unsigned char, this, 372) = 0;
  AT(Model *, this, 320)->SetScale(0, 0, 0);
  AT(Model *, this, 320)->SetRotation(0, 0, 0);
  if (AT(Model *, this, 356) != NULL) {
    AT(Model *, this, 356)->SetScale(0, 0, 0);
    AT(Model *, this, 356)->SetRotation(0xb40000, 0, 0);
  }
  position = (Vec3 *)(int)(int *)((int)this + 1284);
  if (GetApp()->game->level_number == 0) {
    this_door = this;
    if (STRCMP(this_door->GetName(), "Prop_door_square_4") == 0) {
      AT(Level *, this, 364) = (Level *)1;
    }
  }
  if (AT(Model *, this, 320) != NULL) {
    AT(Model *, this, 320)->SetYaw3(AT(unsigned char, this, 1280));
  }
  if (AT(Model *, this, 356) != NULL) {
    return AT(Model *, this, 356)->SetYaw3(AT(unsigned char, this, 1280));
  }
  return AT(Model *, this, 356);
}

int Door::Render() {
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

  if (kind == 5 ||
      (GetApp()->game->level_number == 1 && STRCMP(((char *)((int)this + 8)), "Prop_door_square_2") == 0)) {
    return 0;
  }
  model_position = (Vec3 *)&this->model->position;
  model_position->x = position_x.x;
  model_position->y = position_x.y;
  model_position->z = position_x.z;
  this->model->SetRotation((int)angle_x_3, (int)angle_y, angle_z);
  if (this->model != NULL) {
    this->model->SetYaw3(yaw);
  }
  if (second_model != NULL) {
    second_model->SetYaw3(yaw);
  }
  this->model->Update(0, 1);
  if (second_model != NULL) {
    if (open_state == 0) {
      ((Vec3 *)&second_model->position)->Copy2(position);
    }
    second_model->Update(0, 1);
  }
  if (open_state != 1) {
    app = GetApp();
    app->game->renderer->DrawModel(this->model, 1);
    if (second_model != NULL) {
      app2 = GetApp();
      app2->game->renderer->DrawModel(second_model, 1);
    }
  }
  if (glow_model != NULL) {
    lock = (Lock *)GetApp()->game->FindEntityByName("Lock_1");
    if (lock != NULL && kind == 6 && lock->is_solid != 0) {
      model = this->model;
      this_model = model;
      this_model->SetRotation((int)model->yaw + 0xb40000, (int)model->pitch, (int)model->roll);
      ((Vec3 *)&glow_model->position)->Copy2(position);
      glow = glow_model;
      scale_y = this->model->scale_y;
      scale_z = this->model->scale_z;
      glow->scale_x = this->model->scale_x;
      glow->scale_y = scale_y;
      glow->scale_z = scale_z;
      glow_model->SetRotation((int)this->model->yaw, (int)this->model->pitch, (int)this->model->roll);
      glow_model->Update(0, 1);
      app3 = GetApp();
      app3->game->renderer->DrawModel(glow_model, 1);
    }
  }
  if (opener == NULL) {
    return 0;
  }
  GET_POSITION(opener, (Vec3 *)&opener_position);
  opener_position.unknown_4 += 0x50000;
  app4 = GetApp();
  GET_POSITION(app4->game->level->player, &player_position);
  player_position.y += 0x50000;
  if (is_locked == NULL || ((TriggerZone *)((int)this + 388))->ContainsPoint(&player_position) == 0) {
    return 0;
  }
  GetApp();
  if (GetApp()->game->level_number == 1) {
    this_door = this;
    if (STRCMP(this_door->GetName(), "Prop_door_thin_1") == 0) {
      goto done;
    }
  }
  GetApp();
  if (GetApp()->game->level_number == 4 && (kind == 4 || kind == 6)) {
    return 0;
  }
  GetApp();
  if (GetApp()->game->level_number != 5) {
    GetApp();
    if (GetApp()->game->level_number != 6) {
    show_locked_hint:;
      if (opener->player == NULL) {
        app5 = GetApp();
        message_y = (short)((app5->game->renderer->GetHeight() >> 1) + 20);
        app6 = GetApp();
        message_x = (short)((app6->game->renderer->GetWidth() >> 1) - 10);
        app7 = GetApp();
      } else {
        if (opener->player->is_solid != 0) {
          return 0;
        }
        app8 = GetApp();
        message_y = (short)((app8->game->renderer->GetHeight() >> 1) + 20);
        app9 = GetApp();
        message_x = (short)((app9->game->renderer->GetWidth() >> 1) - 10);
        app7 = GetApp();
      }
      app7->game->level->hints->Show((Prop *)"This door is currently locked.", message_x, message_y, 2, 16, 1);
      goto done;
    }
  }
  if (kind == 4) {
    return 0;
  }
  goto show_locked_hint;
done:;
  return 0;
}

int Door::Reset() { return 0; }

void Entity::SetAreaEnd(SecondPoint *point) {
  AnyData *y;
  int z;

  y = point->angle_x_2;
  z = point->third_z;
  AT(AnyData *, this, 524) = point->angle_x;
  AT(AnyData *, this, 528) = y;
  AT(int, this, 532) = z;
}

void Entity::SetAreaStart(Vec3 *point) {
  int y;
  int z;

  y = point->y;
  z = point->z;
  AT(int, this, 512) = point->x;
  AT(int, this, 516) = y;
  AT(int, this, 520) = z;
}

int Door_TurnSecondModel(int door, int angle) {
  Model *second_model;
  signed char is_first_quarter;
  int rotate;
  Model *model;

  second_model = (Model *)AT(int, door, 356);
  if (second_model != NULL) {
    model = second_model;
    model->SetScale(0, 0, 0);
    is_first_quarter = (unsigned int)((angle >> 16) + 99) < 19;
    rotate = METHOD_ADDRESS(AT(int, *(int *)AT(int, door, 356), 36), *(int *)AT(int, door, 356));
    if (!(!is_first_quarter && (unsigned int)((angle >> 16) - 81) >= 19)) {
      return METHOD(rotate)(AT(int, door, 356), 0x10e0000, 0, 0);
    }
    return METHOD(rotate)(AT(int, door, 356), 0xb40000, 0, 0);
  }
  return 0;
}

int Door::Update(BaseEngine *) {
  UpdateMovement();
  return 0;
}

int Door::UpdateFloorHeight() {}

// Opens and closes a door, sliding or lifting its leaves according to the kind of door.
Level *Door::UpdateMovement() {
  Position8 position;
  Entity *slit_cover;
  int event_manager;
  Level *lock;
  App *app;
  Level *slam_offset;
  Level *result;
  Level *slow_offset;
  int slow_is_behind;
  int shifted_z;
  Vec3 *slow_closing_leaf;
  int slow_closing_behind;
  int slow_closing_z;
  Level *slow_closing_new_z;
  App *app2;
  Level *heavy_offset;
  int heavy_is_behind;
  Level *heavy_new_z;
  Vec3 *heavy_closing_leaf;
  int heavy_closing_behind;
  int heavy_closing_z;
  Level *heavy_closing_new_z;
  Level *lift_offset;
  Level *lower_offset;
  Level *slide_offset;
  Vec3 *opening_leaf;
  int opening_behind;
  int opening_z;
  Level *opening_new_z;
  int second_behind;
  int second_z;
  Model *second_leaf;
  Level *second_new_z;
  Vec3 *closing_leaf;
  int closing_behind;
  int closing_z;
  Level *closing_new_z;
  int closing_second_behind;
  int closing_second_z;
  Model *closing_second_leaf;
  Level *closing_second_new_z;
  int half_gap;
  Door *door_self;
  Door *door_named;
  Door *door_checked;

  if (open_timer > 0) {
    open_timer--;
  }
  if (HandleVisitor(opener) == 0) {
    if (open_state == 1 || open_state == 3) {
      GetApp();
      if (GetApp()->game->level_number == 1) {
        door_self = this;
        if (STRCMP(door_self->GetName(), "Prop_door_slider_1") == 0) {
          open_state = 4;
        } else {
          open_state = 2;
        }
      } else {
        open_state = 2;
      }
      if (kind == 4 || kind == 7) {
        GetApp()->game->level->unknown_148 = 0;
        is_solid = 0;
      }
      if (kind == 6) {
        slit_cover = GetApp()->game->FindEntityByName("Prop_slit_cover_1");
        if (slit_cover != NULL) {
          event_manager = (int)GetApp()->game->dispatcher;
          position.unknown_0 = 59;
          position.unknown_4 = NULL;
          SendEntityEvent(event_manager, this, slit_cover, 0, position.unknown_0, position.unknown_4);
        }
      }
    }
    if (GetApp()->game->level_number == 1) {
      door_named = this;
      if (STRCMP(door_named->GetName(), "Prop_door_slider_2") == 0) {
        lock = is_locked;
        if (lock == NULL) {
          open_state = 3;
          *(int *)this->position = (int)closed_x - ((slide_x >> 6) * 4096 >> 10) * 64;
          this->position->z = (int)closed_z - ((slide_z >> 6) * 4096 >> 10) * 64;
          if (second_model != NULL) {
            second_model->position = (Position11 *)(CameraNode *)((int)closed_x + ((slide_x >> 6) * 4096 >> 10) * 64);
            second_model->position_z = (PositionZ3 *)((int)closed_z + ((slide_z >> 6) * 4096 >> 10) * 64);
          }
        }
      }
    }
  }
  if (kind <= 9) {
    result = (Level *)1;
    switch (kind) {
    case 9:
      if (open_timer > 0) {
        if (is_sound_pending != 0) {
          app = GetApp();
          app->game->sound->Play(19);
          is_sound_pending = 0;
        }
        slam_offset = (Level *)((int)offset + 0x40000);
        offset = slam_offset;
        if ((int)slam_offset > 0) {
          offset = NULL;
        }
        model->SetRotation((int)offset, 0, 0);
        open_timer = 50;
      } else {
        offset = (Level *)-5898240;
        model->SetRotation(-5898240, 0, 0);
      }
      result = offset;
      angle_x_3 = (AnyData *)result;
    case 0:
    case 5:
      break;
    case 1:
    case 3:
      switch (open_state) {
      default:
        result = (Level *)1;
        break;
      case 0:
        *(int *)this->position = (int)closed_x;
        this->position->z = (int)closed_z;
        result = (Level *)second_model;
        if (result == NULL) {
          break;
        }
        result->unknown_44.x = (int)closed_x;
        result = closed_z;
        second_model->position_z = (PositionZ3 *)(int)result;
        break;
      case 1:
        *(int *)this->position = (int)closed_x - (24576 * (slide_x >> 6) >> 10) * 64;
        this->position->z = (int)closed_z - (24576 * (slide_z >> 6) >> 10) * 64;
        result = (Level *)second_model;
        if (result == NULL) {
          break;
        }
        half_gap = 24576;
      place_second_leaf:;
        result->unknown_44.x = (int)closed_x + ((slide_x >> 6) * half_gap >> 10) * 64;
        result = (Level *)((int)closed_z + ((slide_z >> 6) * half_gap >> 10) * 64);
        second_model->position_z = (PositionZ3 *)(int)result;
        break;
      case 2:
        *(int *)this->position = (int)closed_x - (((int)offset >> 6) * (slide_x >> 6) >> 10) * 64;
        GET_POSITION(opener, (Vec3 *)&position);
        closing_leaf = (Vec3 *)(Level *)this->position;
        if (position.unknown_8 < closing_leaf->z) {
          closing_behind = 1;
        } else {
          closing_behind = 0;
        }
        closing_z = (int)closed_z - (((int)offset >> 6) * (slide_z >> 6) >> 10) * 64;
        if (closing_behind == 0) {
          closing_new_z = (Level *)(closing_z - 0x10000);
        } else {
          closing_new_z = (Level *)(closing_z + 0x10000);
        }
        closing_leaf->z = (int)closing_new_z;
        if (second_model != NULL) {
          second_model->position =
              (Position11 *)(CameraNode *)((int)closed_x + (((int)offset >> 6) * (slide_x >> 6) >> 10) * 64);
          GET_POSITION(opener, (Vec3 *)&position);
          if (position.unknown_8 < this->position->z) {
            closing_second_behind = 1;
          } else {
            closing_second_behind = 0;
          }
          closing_second_z = (int)closed_z + (((int)offset >> 6) * (slide_z >> 6) >> 10) * 64;
          closing_second_leaf = (Model *)(Level *)second_model;
          if (closing_second_behind != 0) {
            closing_second_new_z = (Level *)(closing_second_z + 0x10000);
          } else {
            closing_second_new_z = (Level *)(closing_second_z - 0x10000);
          }
          closing_second_leaf->position_z = (PositionZ3 *)(int)closing_second_new_z;
        }
        result = (Level *)((int)offset - 0x40000);
        offset = result;
        if ((int)result >= 0) {
          break;
        }
        open_state = 0;
        offset = NULL;
        app2 = GetApp();
        result = app2->game->level;
        result->unknown_148 = 0;
        break;
      case 3:
        slide_offset = (Level *)((int)offset + 0x40000);
        offset = slide_offset;
        if ((int)slide_offset > 0x180000) {
          open_state = 1;
          offset = (Level *)0x190000;
        }
        *(int *)this->position = (int)closed_x - (((int)offset >> 6) * (slide_x >> 6) >> 10) * 64;
        GET_POSITION(opener, (Vec3 *)&position);
        opening_leaf = (Vec3 *)(Level *)this->position;
        if (position.unknown_8 < opening_leaf->z) {
          opening_behind = 1;
        } else {
          opening_behind = 0;
        }
        opening_z = (int)closed_z - (((int)offset >> 6) * (slide_z >> 6) >> 10) * 64;
        if (opening_behind == 0) {
          opening_new_z = (Level *)(opening_z - 0x10000);
        } else {
          opening_new_z = (Level *)(opening_z + 0x10000);
        }
        opening_leaf->z = (int)opening_new_z;
        if (second_model != NULL) {
          second_model->position =
              (Position11 *)(CameraNode *)((int)closed_x + (((int)offset >> 6) * (slide_x >> 6) >> 10) * 64);
          GET_POSITION(opener, (Vec3 *)&position);
          if (position.unknown_8 < this->position->z) {
            second_behind = 1;
          } else {
            second_behind = 0;
          }
          second_z = (int)closed_z + (((int)offset >> 6) * (slide_z >> 6) >> 10) * 64;
          second_leaf = (Model *)(Level *)second_model;
          if (second_behind != 0) {
            second_new_z = (Level *)(second_z + 0x10000);
          } else {
            second_new_z = (Level *)(second_z - 0x10000);
          }
          second_leaf->position_z = (PositionZ3 *)(int)second_new_z;
        }
        result = (Level *)GetApp()->game->level_number;
        if ((int)result != 1) {
          break;
        }
        door_checked = this;
        result = (Level *)STRCMP(door_checked->GetName(), "Prop_door_slider_2");
        if (result != NULL) {
          break;
        }
        result = is_locked;
        if (result != NULL) {
          break;
        }
        open_state = 3;
        *(int *)this->position = (int)closed_x - (6144 * (slide_x >> 6) >> 10) * 64;
        this->position->z = (int)closed_z - (6144 * (slide_z >> 6) >> 10) * 64;
        result = (Level *)second_model;
        if (result == NULL) {
          break;
        }
        half_gap = 6144;
        goto place_second_leaf;
      case 4:
        *(int *)this->position = (int)closed_x - (24576 * (slide_x >> 6) >> 10) * 64;
        this->position->z = (int)closed_z - (24576 * (slide_z >> 6) >> 10) * 64;
        result = (Level *)second_model;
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
      if (open_state == 0) {
        result = closed_y;
        this->position->y = (int)result;
      } else if (open_state == 1) {
        result = (Level *)((int)closed_y + 0x210000);
        this->position->y = (int)result;
      } else if (open_state != 2) {
        result = (Level *)1;
        if (open_state == 3) {
          lift_offset = (Level *)((int)offset + 0x40000);
          offset = lift_offset;
          if ((int)lift_offset > 0x200000) {
            open_state = 1;
            offset = (Level *)0x210000;
          }
        apply_height:;
          result = (Level *)((int)closed_y + (int)offset);
          this->position->y = (int)result;
        }
      } else {
        lower_offset = (Level *)((int)offset - 0x40000);
        offset = lower_offset;
        if ((int)lower_offset < 0) {
          open_state = 0;
          offset = NULL;
          GetApp()->game->level->unknown_148 = 0;
        }
        goto apply_height;
      }
      break;
    case 7:
      if (open_state != 0) {
        if (open_state != 1) {
          if (open_state != 2) {
            result = (Level *)1;
            if (open_state == 3) {
              heavy_offset = (Level *)((int)offset + 0x20000);
              offset = heavy_offset;
              if ((int)heavy_offset > 0x180000) {
                open_state = 1;
                offset = (Level *)0x190000;
              }
              *(int *)this->position = (int)closed_x - (((int)offset >> 6) * (slide_x >> 6) >> 10) * 64;
              GET_POSITION(opener, (Vec3 *)&position);
              result = (Level *)this->position;
              if (position.unknown_8 < result->closing_new_z) {
                heavy_is_behind = 1;
              } else {
                heavy_is_behind = 0;
              }
              shifted_z = (int)closed_z - (((int)offset >> 6) * (slide_z >> 6) >> 10) * 64;
              if (heavy_is_behind != 0) {
              nudge_forward:;
                heavy_new_z = (Level *)(shifted_z + 0x10000);
              } else {
              nudge_back:;
                heavy_new_z = (Level *)(shifted_z - 0x10000);
              }
              result->closing_new_z = (int)heavy_new_z;
            }
          } else {
            *(int *)this->position = (int)closed_x - (((int)offset >> 6) * (slide_x >> 6) >> 10) * 64;
            GET_POSITION(opener, (Vec3 *)&position);
            heavy_closing_leaf = (Vec3 *)(Level *)this->position;
            if (position.unknown_8 < heavy_closing_leaf->z) {
              heavy_closing_behind = 1;
            } else {
              heavy_closing_behind = 0;
            }
            heavy_closing_z = (int)closed_z - (((int)offset >> 6) * (slide_z >> 6) >> 10) * 64;
            if (heavy_closing_behind == 0) {
              heavy_closing_new_z = (Level *)(heavy_closing_z - 0x10000);
            } else {
              heavy_closing_new_z = (Level *)(heavy_closing_z + 0x10000);
            }
            heavy_closing_leaf->z = (int)heavy_closing_new_z;
            result = (Level *)((int)offset - 0x20000);
            offset = result;
            if ((int)result < 0) {
              open_state = 0;
              offset = NULL;
              app2 = GetApp();
              result = app2->game->level;
              result->unknown_148 = 0;
            }
          }
        } else {
          *(int *)this->position = (int)closed_x + (24576 * (slide_x >> 6) >> 10) * 64;
          result = (Level *)((int)closed_z + (24576 * (slide_z >> 6) >> 10) * 64);
          this->position->z = (int)result;
        }
      } else {
      snap_closed:;
        *(int *)this->position = (int)closed_x;
        result = closed_z;
        this->position->z = (int)result;
      }
      break;
    case 8:
      if (open_state != 0) {
        if (open_state != 1) {
          if (open_state != 2) {
            result = (Level *)1;
            if (open_state == 3) {
              slow_offset = (Level *)((int)offset + 0x10000);
              offset = slow_offset;
              if ((int)slow_offset > 0x180000) {
                open_state = 1;
                offset = (Level *)0x190000;
              }
              *(int *)this->position = (int)closed_x + (((int)offset >> 6) * (slide_x >> 6) >> 10) * 64;
              GET_POSITION(opener, (Vec3 *)&position);
              result = (Level *)this->position;
              if (position.unknown_8 < result->closing_new_z) {
                slow_is_behind = 1;
              } else {
                slow_is_behind = 0;
              }
              shifted_z = (int)closed_z + (((int)offset >> 6) * (slide_z >> 6) >> 10) * 64;
              if (slow_is_behind != 0) {
                goto nudge_forward;
              }
              goto nudge_back;
            }
          } else {
            *(int *)this->position = (int)closed_x + (((int)offset >> 6) * (slide_x >> 6) >> 10) * 64;
            GET_POSITION(opener, (Vec3 *)&position);
            slow_closing_leaf = (Vec3 *)(Level *)this->position;
            if (position.unknown_8 < slow_closing_leaf->z) {
              slow_closing_behind = 1;
            } else {
              slow_closing_behind = 0;
            }
            slow_closing_z = (int)closed_z + (((int)offset >> 6) * (slide_z >> 6) >> 10) * 64;
            if (slow_closing_behind == 0) {
              slow_closing_new_z = (Level *)(slow_closing_z - 0x10000);
            } else {
              slow_closing_new_z = (Level *)(slow_closing_z + 0x10000);
            }
            slow_closing_leaf->z = (int)slow_closing_new_z;
            result = (Level *)((int)offset - 0x10000);
            offset = result;
            if ((int)result < 0) {
              open_state = 0;
              offset = NULL;
              app2 = GetApp();
              result = app2->game->level;
              result->unknown_148 = 0;
            }
          }
        } else {
          *(int *)this->position = (int)closed_x - (24576 * (slide_x >> 6) >> 10) * 64;
          result = (Level *)((int)closed_z - (24576 * (slide_z >> 6) >> 10) * 64);
          this->position->z = (int)result;
        }
      } else {
        goto snap_closed;
      }
      break;
    }
  } else {
    result = (Level *)1;
  }
  return result;
}

Door::~Door() {
  unknown_4e8.nav_node_count = 0;
  if (glow_model != NULL) {
    delete glow_model;
    glow_model = NULL;
  }
  if (model != NULL) {
    delete model;
    model = NULL;
  }
  if (second_model != NULL) {
    delete second_model;
    second_model = NULL;
  }
  AT(int, this, 1256) = (int)IntList_methods2;
  if (AT(int, this, 1260) != 0) {
    FREE(AT(int, this, 1260));
    AT(int, this, 1260) = 0;
  }
  Array_Destruct((int)this + 472, (int)&closed_x, -12, (int)PointSlot_Destroy);
}

Lock::Lock(char *name) : Entity(name) {
  int *door_slot;
  int *radius_slot;

  door_slot = (int *)&door;
  *door_slot = 0;
  position = (Vec3 *)((int)this + 332);
  radius_slot = &radius;
  *radius_slot = 0x30000;
}

// Handles using or hitting a lock: opens its door and fires the linked story triggers.
int Lock::HandleMessage(EntityMessage *message, int) {
  Vec3 camera_target;
  Vec3 lock_position;
  Vec3 player_forward;
  Vec3 to_lock;
  Vec3 player_position;
  Vec3 temp_vector;
  Vec3 *door_name;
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

  door_name = (Vec3 *)((char *)((int)this + 472));
  helpers = (BrewHelpers *)GET_HELPER();
  switch (*(unsigned char *)&message->kind) {
  case 18:
    if (this->lock_kind != 5 && this->lock_kind != 6) {
      if (helpers->GetAppInstance()->game->level_number == 4) {
        lock_kind = *(signed char *)&this->lock_kind;
        if (lock_kind == 4) {
          return 0;
        }
      }
      if (door == NULL) {
        found_door = (Door *)GetApp()->game->FindEntityByName((char *)door_name);
        door = found_door;
        if (found_door == NULL) {
          goto after_open;
        }
      }
      door->is_locked = NULL;
      is_dead = 1;
      if (GetApp()->game->level_number != 0) {
        is_solid = 0;
      }
      events = (int)GetApp()->game->dispatcher;
      temp_vector.x = 0;
      SendEntityEvent(events, this, door, 0, 25, (char *)temp_vector.x);
      GetApp()->game->level->player->StopVoiceLine();
      if (GetApp()->game->level_number == 0) {
        first_trigger = (FirstTrigger *)GetApp()->game->FindEntityByName("zTRIGGER_13");
        if (first_trigger != NULL) {
          first_trigger->unknown_74 = 0;
        }
        second_trigger = (SecondTrigger *)GetApp()->game->FindEntityByName("zTRIGGER_24");
        if (second_trigger != NULL) {
          second_trigger->unknown_74 = 0;
        }
        third_trigger = (ThirdTrigger *)GetApp()->game->FindEntityByName("zTRIGGER_31");
        if (third_trigger != NULL) {
          third_trigger->unknown_74 = 0;
        }
      }
    after_open:;
      if (GetApp()->game->level_number == 0) {
        GetApp()->game->level->level_view = 0;
        GetApp()->game->level->is_door_tip_ready = 0;
      }
    }
    return 0;
  case 17:
    if (this->lock_kind == 1) {
      if (door == NULL) {
        hit_door = (Door *)helpers->GetAppInstance()->game->FindEntityByName((char *)door_name);
        door = hit_door;
        if (hit_door == NULL) {
          return 0;
        }
      }
      is_dead = 1;
      player_entity = (PlayerEntity *)GetApp()->game->FindEntityByName("player");
      trigger_name = ((char *)((int)this + 345));
      door_kind = *(signed char *)&door->kind;
      if (animated_model_2 != NULL) {
        if (door_kind == 5) {
          door->is_solid = 0;
        }
        events_with_key = (int)GetApp()->game->dispatcher;
        temp_vector.x = 0;
        SendEntityEvent(events_with_key, this, door, 0, 25, (char *)temp_vector.x);
        door->is_locked = NULL;
        GetApp()->game->level->player->StopVoiceLine();
        if (STRCMP(trigger_name, "none") != 0 && STRCMP(trigger_name, "undefined") != 0) {
          target = GetApp()->game->FindEntityByName(trigger_name);
          if (target != NULL) {
            app = GetApp();
            events_target = (int)app->game->dispatcher;
            temp_vector.x = 0;
            SendEntityEvent(events_target, this, target, 0, 38, (char *)temp_vector.x);
          }
        }
      } else {
        if (door_kind == 5) {
          door->is_solid = 0;
        }
        events_unlock = (int)GetApp()->game->dispatcher;
        temp_vector.x = 0;
        SendEntityEvent(events_unlock, this, door, 0, 25, (char *)temp_vector.x);
        door->is_locked = NULL;
        is_solid = 0;
        GetApp()->game->level->player->StopVoiceLine();
        GetApp()->game->level->tutorial->Clear();
        if (STRCMP(trigger_name, "none") != 0 && STRCMP(trigger_name, "undefined") != 0) {
          target = GetApp()->game->FindEntityByName(trigger_name);
          if (target != NULL) {
            app = GetApp();
            events_target = (int)app->game->dispatcher;
            temp_vector.x = 0;
            SendEntityEvent(events_target, this, target, 0, 38, (char *)temp_vector.x);
          }
        }
      }
      if (GetApp()->game->level_number == 0) {
        self_lock = this;
        if (STRCMP(self_lock->GetName(), "Lock_1") == 0) {
          ((Player *)player_entity)->StopVoiceLine();
          GetApp()->game->level->tutorial->Clear();
          if (player_entity->unknown_90 > 0x30000) {
            ammo_amount = GetApp()->game->level->tutorial->text_page + 12;
            GetApp()->game->level->tutorial->Show(30, ammo_amount);
          }
          ((Player *)player_entity)->StartVoiceLine(14, 360);
          GetApp()->game->level->unknown_80 = 1;
          animated_model_2->ResumeAnimation(1, 0);
        }
      }
      return 0;
    }
    if (this->lock_kind == 4 && helpers->GetAppInstance()->game->level_number == 4 &&
        GetApp()->game->level->player->has_used_override != 0) {
      GetApp()->game->level->player->has_used_override = 0;
      if (GetApp()->game->current_level != 5 || GetApp()->game->level->difficulty_step >= 3) {
        unknown_240 = (int *)GetApp()->game->FindEntityByName("player");
        Camera_GetViewPosition(&temp_vector, GetApp()->game->level->camera);
        camera_target.Copy2(&temp_vector);
        GET_POSITION(unknown_240, &temp_vector);
        player_position.Copy2(&temp_vector);
        self_again = this;
        GET_POSITION(self_again, &temp_vector);
        lock_position.Copy2(&temp_vector);
        temp_vector.Subtract(&lock_position, &player_position);
        to_lock.Copy2(&temp_vector);
        to_lock.y = 0;
        to_lock.Normalize();
        Entity_GetFacing(&temp_vector, (Entity *)unknown_240);
        player_forward.Copy2(&temp_vector);
        player_forward.y = 0;
        if ((int)GetApp()->game->level->collision->GetDistance(&camera_target, &lock_position) < 0x190000 &&
            GetApp()->game->level_number == 4 &&
            (unsigned int)((int)ArcCos((int)to_lock.Dot(&player_forward)) >> 16) < 40) {
          is_solid = 0;
          is_active = 0;
          GetApp()->game->level->player->StopVoiceLine();
          GetApp()->game->level->tutorial->Clear();
          GetApp()->game->FindEntityByName("player");
          helpers2 = (BrewHelpers *)GET_HELPER();
          if (GetApp()->game->level->difficulty_step >= 3) {
            game = helpers2->GetAppInstance()->game;
            zone_name = "zTRIGGER_28";
          } else {
            game = helpers2->GetAppInstance()->game;
            zone_name = "zTRIGGER_27";
          }
          zone = game->FindEntityByName(zone_name);
          if (zone != NULL) {
            events_trigger = (int)GetApp()->game->dispatcher;
            temp_vector.x = 0;
            SendEntityEvent(events_trigger, this, zone, 0, 38, (char *)temp_vector.x);
          }
          extra_zone = GetApp()->game->FindEntityByName("zTRIGGER_7");
          if (extra_zone != NULL) {
            events_second = (int)GetApp()->game->dispatcher;
            temp_vector.x = 0;
            SendEntityEvent(events_second, this, extra_zone, 0, 38, (char *)temp_vector.x);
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

void Entity::LockLoadGlowModel(char *file_name, int scale) {
  Model *new_model;
  AnimatedModel *glow_model;
  int fixed_scale;

  new_model = (AnimatedModel *)new Model(GetApp()->game->engine);
  AT(Model *, this, 324) = new_model;
  Model_Load((ModelView *)new_model, file_name);
  AT(Model *, this, 324)->SetScale(0, 0, 0);
  AT(Model *, this, 324)->SetRotation(0, 0, 0);
  glow_model = (AnimatedModel *)AT(Model *, this, 324);
  fixed_scale = scale * 0x10000;
  glow_model->scale_x = (int)(char *)fixed_scale;
  glow_model->scale_y = (int)(char *)fixed_scale;
  glow_model->scale_z = (int)(char *)fixed_scale;
}

Vec3 *Entity::LoadModels() {
  Entity *lock = this;
  int file_name;
  int name_text[3];
  BrewHelpers *helpers;
  AnimatedModel *spark_rubble;
  int old_name;
  Model *rubble_model_2;
  Model *spark_model;
  AnimatedModel *wrench_rubble;
  int old_name_2;
  App *app;
  Model *chain_model;
  AnimatedModel *rubble;
  Level *level_number;
  AnimatedModel *rubble_model;
  Vec3 *position;
  AnimatedModel *rubble_object;

  helpers = (BrewHelpers *)GET_HELPER();
  switch (AT(unsigned char, lock, 344)) {
  default:
  next_step:;
    app = helpers->GetAppInstance();
    chain_model = (Model *)(int *)new Model(app->game->engine);
    AT(Model *, lock, 320) = chain_model;
    Model_Load((ModelView *)chain_model, "lock_chain.m3d");
    lock->LockLoadGlowModel("lock_glow.m3d", 2);
    break;
  case 1:
    if (helpers->GetAppInstance()->game->level_number == 0) {
      wrench_rubble = new AnimatedModel(GetApp()->game->engine);
      AT(AnimatedModel *, lock, 328) = wrench_rubble;
      wrench_rubble->Load("rubble_wrench_hit.m3d");
      file_name = 0;
      name_text[1] = (int)"rubble_wrench_hit.a3d";
      name_text[2] = 0;
      *name_text = (int)"rubble_wrench_hit.a3d";
      ((String *)&file_name)->AssignLimited((ImageSource *)name_text, 0);
      if (name_text[2] != 0) {
        operator delete[]((void *)name_text[1]);
      }
      AT(AnimatedModel *, lock, 328)->AddAnimationName((String *)&file_name);
      old_name_2 = file_name;
      FREE(old_name_2);
      AT(AnimatedModel *, lock, 328)->PlayAnimationSlot(0, 1);
      AT(AnimatedModel *, lock, 328)->SetKeyEventValue(1, 0, 0);
      AT(AnimatedModel *, lock, 328)->PauseAnimation(1, 0);
      lock->radius = 0xa0000;
    }
    app = GetApp();
    chain_model = (Model *)(int *)new Model(app->game->engine);
    AT(Model *, lock, 320) = chain_model;
    Model_Load((ModelView *)chain_model, "lock_chain.m3d");
    lock->LockLoadGlowModel("lock_glow.m3d", 2);
    break;
  case 2:
    AT(Model *, lock, 320) = new Model(helpers->GetAppInstance()->game->engine);
    if (GetApp()->game->level_number == 0) {
      Model_Load((ModelView *)AT(Model *, lock, 320), "switch.m3d");
      spark_model = (AnimatedModel *)new Model(GetApp()->game->engine);
      AT(Model *, lock, 324) = spark_model;
      Model_Load((ModelView *)spark_model, "bioshock_spark.m3d");
      AT(Model *, lock, 324)->SetScale(0, 0, 0);
      AT(Model *, lock, 324)->SetRotation(0, 0, 0);
    } else {
      Model_Load((ModelView *)AT(Model *, lock, 320), "lock_chain.m3d");
      lock->LockLoadGlowModel("lock_glow.m3d", 2);
    }
    AT(AnimatedModel *, lock, 328) = NULL;
    break;
  case 6:
    spark_rubble = new AnimatedModel(helpers->GetAppInstance()->game->engine);
    AT(AnimatedModel *, lock, 328) = spark_rubble;
    spark_rubble->Load("rubble_1.m3d");
    file_name = 0;
    name_text[1] = (int)"rubble_1.a3d";
    name_text[2] = 0;
    *name_text = (int)"rubble_1.a3d";
    ((String *)&file_name)->AssignLimited((ImageSource *)name_text, 0);
    if (name_text[2] != 0) {
      operator delete[]((void *)name_text[1]);
    }
    AT(AnimatedModel *, lock, 328)->AddAnimationName((String *)&file_name);
    old_name = file_name;
    FREE(old_name);
    AT(AnimatedModel *, lock, 328)->PlayAnimationSlot(0, 1);
    AT(AnimatedModel *, lock, 328)->SetKeyEventValue(1, 0, 0);
    AT(AnimatedModel *, lock, 328)->PauseAnimation(1, 0);
    lock->height = 0x20000;
    break;
  case 5:
    rubble_model_2 = (Model *)(int *)new Model(helpers->GetAppInstance()->game->engine);
    AT(Model *, lock, 320) = rubble_model_2;
    Model_Load((ModelView *)rubble_model_2, "rubble2.m3d");
    AT(AnimatedModel *, lock, 328) = NULL;
    break;
  case 4:
    lock->radius = 0xa0000;
    AT(AnimatedModel *, lock, 328) = NULL;
    break;
  case 0:
  case 3:
    goto next_step;
  }
  if (AT(Model *, lock, 320) != NULL) {
    AT(Model *, lock, 320)->SetScale(0, 0, 0);
    AT(Model *, lock, 320)->SetRotation(0, 0, 0);
    lock->position = (Vec3 *)&AT(Model *, lock, 320)->position;
  }
  rubble = AT(AnimatedModel *, lock, 328);
  if (rubble != NULL) {
    rubble_object = rubble;
    rubble_object->SetScale(0, 0, 0);
    AT(AnimatedModel *, lock, 328)->SetRotation(0, 0, 0);
    level_number = (Level *)GetApp()->game->level_number;
    if (level_number != NULL) {
      rubble_model = AT(AnimatedModel *, lock, 328);
      lock->position = (Vec3 *)&rubble_model->position;
      return (Vec3 *)&rubble_model->position;
    }
    lock = (Lock *)&lock->position;
    position = (Vec3 *)AT(int, lock, 0);
    rubble_model = (AnimatedModel *)lock->second_min_z;
    return (Vec3 *)(Position11 **)((Vec3 *)&rubble_model->position)->Copy2(position);
  }
  return NULL;
}

int Lock::Render() {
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

  helpers = (BrewHelpers *)GET_HELPER();
  if (animated_model_2 != NULL) {
    app = helpers->GetAppInstance();
    app->game->renderer->DrawScaledModel(animated_model_2, 1);
  } else if (model != NULL) {
    if (lock_kind == 1 && helpers->GetAppInstance()->game->level_number == 0) {
      model->SetRotation(0, 0, 0);
    }
    if (GetApp()->game->level_number == 1) {
      self_lock = this;
      if (STRCMP(self_lock->GetName(), "Lock_1") == 0) {
        model->SetRotation(0xb40000, 0, 0);
        app2 = GetApp();
        app2->game->renderer->DrawModel(model, 1);
        if (light_model != NULL) {
          door = this->door;
          if (door != NULL) {
            is_door_locked = (int)door->is_locked;
            if (is_door_locked != 0) {
              light_model->SetScale(position->x, position->y, position->z);
              light = light_model;
              rotation_y = model->scale_y;
              rotation_z = model->scale_z;
              light->scale_x = model->scale_x;
              light->scale_y = rotation_y;
              light->scale_z = rotation_z;
              light_model->SetRotation((int)model->yaw, (int)model->pitch, (int)model->roll);
              light_model->Update(0, 1);
              app3 = GetApp();
              app3->game->renderer->DrawModel(light_model, 1);
            }
          }
        }
      }
    }
    if (GetApp()->game->level_number == 0 || GetApp()->game->level_number == 3 || GetApp()->game->level_number == 5 ||
        GetApp()->game->level_number == 6) {
      if (GetApp()->game->level_number == 3) {
        model->SetRotation(0, 0, 0);
        model->Update(0, 1);
      }
      app4 = GetApp();
      app4->game->renderer->DrawModel(model, 1);
      if (light_model != NULL) {
        other_door = this->door;
        if (other_door != NULL) {
          is_other_locked = (int)other_door->is_locked;
          if (is_other_locked != 0) {
            light_model->SetScale(position->x, position->y, position->z);
            other_light = light_model;
            other_rotation_y = model->scale_y;
            other_rotation_z = model->scale_z;
            other_light->scale_x = model->scale_x;
            other_light->scale_y = other_rotation_y;
            other_light->scale_z = other_rotation_z;
            light_model->SetRotation((int)model->yaw, (int)model->pitch, (int)model->roll);
            light_model->Update(0, 1);
            app5 = GetApp();
            app5->game->renderer->DrawModel(light_model, 1);
          }
        }
      }
    }
  }
  return 0;
}

int Lock::Reset() { return 0; }

void Entity::SetFirstVector(Matrix *vector) {
  AnyData *y;
  int z;

  y = (AnyData *)vector->m;
  z = vector->m_2;
  AT(AnyData *, this, 448) = AT(AnyData *, vector, 0);
  AT(AnyData *, this, 452) = y;
  AT(int, this, 456) = z;
}

void Entity::SetSecondVector(Matrix *vector) {
  AnyData *y;
  int z;

  y = (AnyData *)vector->m;
  z = vector->m_2;
  AT(AnyData *, this, 460) = AT(AnyData *, vector, 0);
  AT(AnyData *, this, 464) = y;
  AT(int, this, 468) = z;
}

int Lock::Update(BaseEngine *) {
  AnimatedModel *model;
  int frame_count;
  int other_frame_count;
  Door *door;
  int is_locked;
  AnimatedModel *first_level_model;

  if (GetApp()->game->level_number == 2 || GetApp()->game->level_number == 3 || GetApp()->game->level_number == 4) {
    UpdateHints();
  }
  if (animated_model_2 != NULL) {
    model = animated_model_2;
    if (GetApp()->game->level_number == 0) {
      first_level_model = model;
      first_level_model->Update(0, 1);
      animated_model_2->SetTranslation(position);
      frame_count = animated_model_2->GetFrameCount(1, 0);
      if (frame_count - 1 == animated_model_2->GetCurrentFrame(1, 0)) {
        animated_model_2->PauseAnimation(1, 0);
      }
    } else if (model != NULL) {
      other_frame_count = model->GetFrameCount(1, 0);
      if (other_frame_count - 1 == animated_model_2->GetCurrentFrame(1, 0)) {
        animated_model_2->PauseAnimation(1, 0);
      }
      animated_model_2->Update(0, 1);
    }
  }
  if (this->door == NULL) {
    door = (Door *)GetApp()->game->FindEntityByName(((char *)((int)this + 472)));
    this->door = door;
    if (door != NULL) {
      is_locked = is_solid;
      if (is_locked != 0) {
        is_locked = 1;
      }
      door->is_locked = (Level *)is_locked;
    }
  }
  return 0;
}

int Lock::UpdateFloorHeight() {}

// Shows the right voice line and sign when the player is near certain locks.
Level *Lock::UpdateHints() {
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
  Level *distance;
  App *app8;
  Lock *self_lock;

  unknown_240 = (int *)GetApp()->game->FindEntityByName("player");
  Camera_GetViewPosition(&temp_vector, GetApp()->game->level->camera);
  camera_position.Copy2(&temp_vector);
  GET_POSITION(unknown_240, &temp_vector);
  player_position.Copy2(&temp_vector);
  self_lock = this;
  GET_POSITION(self_lock, &temp_vector);
  lock_position.Copy2(&temp_vector);
  temp_vector.Subtract(&lock_position, &player_position);
  to_lock.Copy2(&temp_vector);
  to_lock.y = 0;
  to_lock.Normalize();
  Entity_GetFacing(&temp_vector, (Entity *)unknown_240);
  player_forward.Copy2(&temp_vector);
  player_forward.y = 0;
  if (lock_kind == 5) {
    if ((int)GetApp()->game->level->collision->GetDistance(&camera_position, &lock_position) < 0x4b0000) {
      height_difference = camera_position.y - lock_position.y;
      if (height_difference < 0) {
        height_difference = -height_difference;
      }
      if (height_difference < 0x190000) {
        if (GetApp()->game->level->player->is_tip_pending == 0) {
          GetApp()->game->level->player->StartVoiceLine(1, 360);
        }
      } else {
        goto next_step;
      }
    } else {
    next_step:;
      voice_line = GetApp()->game->level->player->pending_tip;
      if (voice_line == 1 && GetApp()->game->level->player->is_tip_pending != 0) {
        GetApp()->game->level->player->StopVoiceLine();
      }
    }
  }
  if (lock_kind == 4) {
    if ((int)GetApp()->game->level->collision->GetDistance(&camera_position, &lock_position) < 0x190000) {
      if ((unsigned int)((int)ArcCos((int)to_lock.Dot(&player_forward)) >> 16) >= 40) {
        return NULL;
      }
      if (GetApp()->game->level_number == 4) {
        one = 1;
        helpers = (BrewHelpers *)GET_HELPER();
        if (GetApp()->game->current_level == 5) {
          if (helpers->GetAppInstance()->game->level->difficulty_step >= 3) {
            app = GetApp();
            screen_height = app->game->renderer->GetHeight();
            app2 = GetApp();
            screen_width = app2->game->renderer->GetWidth();
            hints = GetApp()->game->level->hints;
            temp_vector.x = 13;
            temp_vector.y = 1;
            hints->Show((Prop *)"FONTAINE FISHERIES' ENTRANCE", (short)((screen_width >> 1) - 10),
                        (short)((screen_height >> 1) + 60), 2, temp_vector.x, temp_vector.y);
            tip_index = GetApp()->game->level->tutorial->text_page;
            GetApp()->game->level->tutorial->ShowTip(tip_index - 1);
            app3 = GetApp();
            app3->game->level->can_override = one;
          }
        } else {
          app4 = helpers->GetAppInstance();
          other_height = app4->game->renderer->GetHeight();
          app5 = GetApp();
          other_width = app5->game->renderer->GetWidth();
          other_hints = GetApp()->game->level->hints;
          temp_vector.x = 13;
          temp_vector.y = 1;
          other_hints->Show((Prop *)"FONTAINE FISHERIES' ENTRANCE", (short)((other_width >> 1) - 10),
                            (short)((other_height >> 1) + 60), 2, temp_vector.x, temp_vector.y);
          other_tip_index = GetApp()->game->level->tutorial->text_page;
          GetApp()->game->level->tutorial->ShowTip(other_tip_index - 1);
          app3 = GetApp();
          app3->game->level->can_override = one;
        }
        if (GetApp()->game->level->player->is_tip_pending == 0) {
          GetApp()->game->level->player->StartVoiceLine(1, 0);
          GetApp()->game->level->player->tip_timer = 365;
        }
      }
    } else {
      GetApp()->game->level->player->StopVoiceLine();
      GetApp()->game->level->can_override = 0;
    }
  }
  if (lock_kind == 1) {
    app6 = GetApp();
    if (app6->game->level->player->active_hand != 0) {
      app7 = GetApp();
      if (app7->game->level_number == 1) {
        distance = GetApp()->game->level->collision->GetDistance(&camera_position, &lock_position);
        if ((int)distance < 0x4b0000) {
          app8 = GetApp();
          if (app8->game->level->player->is_tip_pending == 0) {
            return (Level *)GetApp()->game->level->player->StartVoiceLine(53, 0);
          }
          return (Level *)app8->game->level->player->is_tip_pending;
        }
        return distance;
      }
      return (Level *)app7->game->level_number;
    }
    return (Level *)app6->game->level->player->active_hand;
  }
  return (Level *)lock_kind;
}

Lock::~Lock() {
  if (model != NULL) {
    delete model;
    model = NULL;
  }
  if (animated_model_2 != NULL) {
    delete animated_model_2;
    animated_model_2 = NULL;
  }
  if (light_model != NULL) {
    delete light_model;
    light_model = NULL;
  }
}
