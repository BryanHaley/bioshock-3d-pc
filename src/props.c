// Things that lie around in a level and can be moved or broken.

#include "bioshock.h"

Prop *Prop_Create(Prop *prop, char *name, int is_static) {
  int basis;

  if (prop == NULL) {
    prop = (Prop *)operator_new(904);
    if (prop == NULL) {
      prop = NULL;
      return prop;
    }
  }
  EntityBase_Create((EntityBase *)prop, name);
  prop->prop = prop;
  prop->unknown_148 = 0;
  prop->unknown_178 = 0;
  prop->methods = (int)Prop_methods;
  prop->unknown_18c = 0;
  basis = (int)prop + 384;
  prop->player_view = (PlayerView18 *)Game_FindEntityByName(GetApp()->game, "player");
  prop->radius = 0xa0000;
  prop->unknown_20c = 0;
  prop->unknown_208 = 0;
  prop->unknown_1a0 = 0;
  prop->unknown_198 = 0;
  prop->is_active = 1;
  prop->has_glow = 1 - is_static;
  prop->unknown_19c = 0;
  prop->is_in_reach = 0;
  prop->unknown_2a0 = 0;
  prop->spin_frame = 0;
  prop->unknown_218 = 0;
  prop->facing = basis;
  prop->right = basis;
  return prop;
}

void Prop_BounceOffSurface(Prop *prop, TraceHit *hit, Vec3 *position, int unused_mode) {
  Vec3 side_axis;
  Vec3 surface_normal;
  Vec3 reflected;
  Vec3 cross;
  int normal_x;
  int new_z;

  prop->has_bounced = 1;
  prop->is_flying = 1;
  Entity_SetPosition((EntityPosition *)prop, &prop->previous_position);
  normal_x = hit->normal.x;
  if ((int)Vec3_Dot(&prop->flight_direction, &hit->normal) > 0) {
    surface_normal.x = -normal_x;
    surface_normal.y = -hit->normal.y;
    surface_normal.z = -hit->normal.z;
    Vec3_Cross(&cross, &prop->flight_direction, &surface_normal);
    Vec3_Copy(&side_axis, &cross);
    Vec3_Cross(&cross, &side_axis, &prop->flight_direction);
    Vec3_Copy(&reflected, &cross);
    if ((int)Vec3_Dot(&prop->flight_direction, &reflected) > 0) {
    flip_direction:;
      prop->flight_direction.x = -reflected.x;
      prop->flight_direction.y = -reflected.y;
      new_z = -reflected.z;
    } else {
    keep_direction:;
      prop->flight_direction.x = reflected.x;
      prop->flight_direction.y = reflected.y;
      new_z = reflected.z;
    }
  } else {
    surface_normal.x = normal_x;
    surface_normal.y = hit->normal.y;
    surface_normal.z = hit->normal.z;
    Vec3_Cross(&cross, &prop->flight_direction, &surface_normal);
    Vec3_Copy(&side_axis, &cross);
    Vec3_Cross(&cross, &side_axis, &prop->flight_direction);
    Vec3_Copy(&reflected, &cross);
    if ((int)Vec3_Dot(&prop->flight_direction, &reflected) > 0) {
      goto flip_direction;
    }
    goto keep_direction;
  }
  prop->flight_direction.z = new_z;
}

// Moves a thrown object, bouncing it off walls and hurting whatever it hits.
void Prop_Fly(Prop *prop) {
  Vec3 position;
  Vec3 target_position;
  Motion *motion;
  int direction_x;
  int start_x;
  int step_length;
  TraceHit *hit;
  int floor_y;
  PlayerPosition *player_position;
  int new_y;
  int events;
  App *app;
  Entity *target;
  unsigned char target_type;
  Effects *first_effects;
  Effects *effects;
  int damage;
  unsigned int splicer_index;
  int events_damage;

  motion = (Motion *)&prop->position;
  Vec3_Copy(&motion->offset_3, motion->offset);
  Vec3_Copy(&position, &motion->offset_3);
  direction_x = prop->flight_direction.x;
  start_x = position.x;
  if (prop->has_bounced == 0) {
    step_length = 15360;
  } else {
    step_length = 3072;
  }
  position.x = start_x + ((direction_x >> 6) * step_length >> 10) * 64;
  position.y += ((prop->flight_direction.y >> 6) * step_length >> 10) * 64;
  position.z += ((prop->flight_direction.z >> 6) * step_length >> 10) * 64;
  if ((int)CollisionMap_GetDistance((CollisionMap *)GetApp()->game->level->collision->tree, &position,
                                    &prop->throw_start) >= 0x690000 ||
      prop->has_bounced != 0) {
    position.y -= 0x30000;
  }
  Entity_SetPosition((EntityPosition *)prop, &position);
  hit = CollisionMap_TraceShot((CollisionMap *)GetApp()->game->level->collision->tree, &motion->offset_3,
                               prop->position, (Entity *)prop->player_view, 0);
  if (hit->kind == 1) {
    if (AbsInt(hit->normal.x) < hit->normal.y && AbsInt(hit->normal.z) < hit->normal.y) {
      prop->has_bounced = 0;
      prop->is_flying = 0;
      Entity_SetPosition((EntityPosition *)prop, &motion->offset_3);
      if (AbsInt(prop->previous_position.y - prop->floor_height) <= 0x30000) {
        floor_y = prop->floor_height;
        prop->position->y = floor_y;
      }
      CollisionWorld_UpdateEntitySector(GetApp()->game->level->collision, (Entity *)prop);
      switch (prop->prop_kind) {
      case 19:
        VCALL(prop->model, MODEL_SET_ROTATION)(prop->model, 0, 0x5a0000, 0);
        break;
      case 12:
        VCALL(prop->model, MODEL_SET_ROTATION)(prop->model, 0, 0x5a0000, 0);
        break;
      }
    } else {
      Prop_BounceOffSurface(prop, hit, &position, 3);
    }
  } else {
    if (hit->kind != 2) {
      return;
    }
    VCALL(hit->entity, ENTITY_GET_POSITION)(&target_position, hit->entity);
    Vec3_Copy(&position, &target_position);
    position.x -= ((prop->flight_direction.x >> 6) * 2048 >> 10) * 64;
    position.z -= ((prop->flight_direction.z >> 6) * 2048 >> 10) * 64;
    if (AbsInt(position.y - prop->player_view->player_position->unknown_4) <= 0x20000) {
      player_position = prop->player_view->player_position;
      position.y = player_position->unknown_4;
    }
    prop->has_bounced = 0;
    prop->is_flying = 0;
    if (hit->entity->type == 26) {
      new_y = position.y - 0x30000;
      position.y = new_y;
    } else if (hit->entity->type == 23) {
      new_y = position.y - 0x50000;
      position.y = new_y;
    }
    Entity_SetPosition((EntityPosition *)prop, &position);
    if (hit->entity->type == 4 || hit->entity->type == 5 || hit->entity->type == 30) {
      events = GetApp()->game->dispatcher;
      target_position.x = 0;
      SendEntityEvent(events, (Entity *)prop, (Entity *)prop, 0, 22, (char *)target_position.x);
    }
    switch (prop->prop_kind) {
    case 19:
      VCALL(prop->model, MODEL_SET_ROTATION)(prop->model, 0, 0x5a0000, 0);
      break;
    case 12:
      VCALL(prop->model, MODEL_SET_ROTATION)(prop->model, 0, 0x5a0000, 0);
      break;
    }
    CollisionWorld_UpdateEntitySector(GetApp()->game->level->collision, (Entity *)prop);
    app = GetApp();
    VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 48);
    target = hit->entity;
    target_type = *(signed char *)&target->type;
    if ((unsigned int)(target_type - 2) < 5 && target->is_active_2 != 0) {
      switch (target_type) {
      case 6:
        prop->hit_damage = AT(unsigned char, GetApp()->game->level->values, 103);
        first_effects = GetApp()->game->level->effects;
        VCALL(hit->entity, ENTITY_GET_POSITION)(&target_position, hit->entity);
        Effects_Add(first_effects, 9, &target_position, 2, NULL);
        break;
      case 2:
        damage = AT(unsigned char, GetApp()->game->level->values, 82);
        prop->hit_damage = damage;
        break;
      case 4:
        prop->hit_damage = AT(unsigned char, GetApp()->game->level->values, 124);
        effects = GetApp()->game->level->effects;
        VCALL(hit->entity, ENTITY_GET_POSITION)(&target_position, hit->entity);
        Effects_Add(effects, 9, &target_position, 2, NULL);
        Prop_BounceOffSurface(prop, hit, &position, 3);
        break;
      case 5:
        prop->hit_damage = AT(unsigned char, GetApp()->game->level->values, 145);
        effects = GetApp()->game->level->effects;
        VCALL(hit->entity, ENTITY_GET_POSITION)(&target_position, hit->entity);
        Effects_Add(effects, 9, &target_position, 2, NULL);
        Prop_BounceOffSurface(prop, hit, &position, 3);
        break;
      }
    } else {
      splicer_index = target_type - 10;
      if (splicer_index < 7 && target->is_active_2 != 0) {
        switch (splicer_index) {
        default:
          break;
        case 0:
          damage = AT(unsigned char, GetApp()->game->level->values, 166);
          prop->hit_damage = damage;
          break;
        case 1:
          damage = AT(unsigned char, GetApp()->game->level->values, 187);
          prop->hit_damage = damage;
          break;
        case 4:
          damage = AT(unsigned char, GetApp()->game->level->values, 19);
          prop->hit_damage = damage;
          break;
        case 6:
          damage = AT(unsigned char, GetApp()->game->level->values, 40);
          prop->hit_damage = damage;
          break;
        case 5:
          damage = AT(unsigned char, GetApp()->game->level->values, 61);
          prop->hit_damage = damage;
        case 2:
        case 3:
          break;
        }
      }
    }
    events_damage = GetApp()->game->dispatcher;
    target_position.x = (int)&prop->hit_damage;
    SendEntityEvent(events_damage, (Entity *)prop->player_view, hit->entity, 0, 17, (char *)target_position.x);
  }
}

int Prop_HandleMessage(Prop *prop, EntityMessage *message) {
  Vec3 direction;
  unsigned char message_kind;
  SwingState *swing_state;
  UseState *use_state;

  message_kind = message->kind;
  if (message_kind == 30) {
    prop->is_active_2 = 1;
    prop->unknown_20c = 1;
  } else if (message_kind <= 30) {
    if (message_kind == 20) {
      prop->swing_state = 1;
    } else {
      switch (message_kind) {
      case 22:
        swing_state = (SwingState *)&prop->swing_state;
        swing_state->unknown_0 = 0;
        swing_state->unknown_8 = 1;
      default:
        break;
      case 21:
        prop->is_flying = 1;
        Entity_GetFacing(&direction, message->sender);
        Vec3_Copy(&prop->offset, &direction);
        prop->swing_state = 0;
        break;
      }
    }
  } else if (message_kind == 58) {
    prop->use_state = 1;
    prop->unknown_220 = 0;
    prop->unknown_214 = 0;
  } else if (message_kind == 59) {
    use_state = (UseState *)&prop->use_state;
    use_state->unknown_0 = 0;
    use_state->unknown_4 = 1;
  }
  return 1;
}

void Prop_LoadGlowModel(Prop4 *prop, char *file_name, int scale) {
  AnimatedModel *new_model;
  AnimatedModel *glow_model;
  int fixed_scale;

  new_model = (AnimatedModel *)Model_Create(NULL, GetApp()->game->engine);
  prop->animated_model = new_model;
  Model_Load((ModelView *)new_model, file_name);
  VCALL(prop->animated_model, MODEL_SET_SCALE)(prop->animated_model, 0, 0, 0);
  VCALL(prop->animated_model, MODEL_SET_ROTATION)(prop->animated_model, 0, 0, 0);
  glow_model = prop->animated_model;
  fixed_scale = scale * 0x10000;
  glow_model->scale_x = (char *)fixed_scale;
  glow_model->scale_y = (char *)fixed_scale;
  glow_model->scale_z = (char *)fixed_scale;
}

// Gives each thing lying in the level its model, its name and the prompt shown next to it.
int Prop_LoadModel(MedicalLever *prop) {
  int animation_name;
  int animation_text[2];
  char *animation_chars;
  int scene_text[3];
  char unknown_name[12];
  int position;
  int result;
  unsigned char prop_type;
  BrewHelpers *helpers;
  AnimatedModel *wrench_model;
  AnimatedModel *model;
  BrewHelpers *helpers2;
  Function copy_string;
  AnimatedModel *corpse_model;
  int old_text;
  AnimatedModel *lever_model;
  int old_text2;
  App *app;
  BrewHelpers *helpers3;
  Function copy_lever_name;
  BrewHelpers *helpers4;
  Function copy_lever_name_2;
  AnimatedModel *revolver_model;
  AnimatedModel *launcher_model;
  AnimatedModel *machine_gun_model;
  AnimatedModel *shotgun_model;
  char *file_name;
  AnimatedModel *blast_model;
  AnimatedModel *submarine_model;
  int old_text3;
  AnimatedModel *tube_model;
  char *old_name;
  AnimatedModel *second_pipe_model;
  int old_text4;
  AnimatedModel *first_pipe_model;
  int old_text5;
  AnimatedModel *big_daddy_model;
  int old_text6;
  int *glow_model;
  MedicalLever *prop_object;
  MedicalLever *tube_object;
  MedicalLever *other_tube_object;
  MedicalLever *smuggler_lever;
  MedicalLever *medical_lever;
  MedicalLever *medical_lever_2;
  MedicalLever *unknown_prop;
  int *glow_object;

  prop->unknown_284 = 0;
  prop->animated_model = (AnimatedModel *)Model_Create(NULL, GetApp()->game->engine);
  STRCPY(prop->unknown_2c0, empty_text2);
  STRCPY(prop->unknown_324, empty_text2);
  prop_object = prop;
  position = (int)prop + 596;
  if (STRCMP(VCALL(prop_object, ENTITY_GET_NAME)(prop_object), "Electrobolt_1") == 0) {
    Model_Load((ModelView *)prop->animated_model, "liquor_bottle.m3d");
    VCALL(prop->animated_model, MODEL_SET_SCALE)(prop->animated_model, 0, 0, 0);
    result = VCALL(prop->animated_model, MODEL_SET_ROTATION)(prop->animated_model, 0, 0, 0);
    prop->position = position;
    return result;
  }
  prop_type = prop->prop_type;
  if (prop_type != 27) {
    if (prop_type <= 27) {
      switch (prop_type - 2) {
      default:
        Model_Load((ModelView *)prop->animated_model, "first_aid_kit.m3d");
        unknown_prop = prop;
        SPRINTF(unknown_name, "Unknown %s", VCALL(unknown_prop, ENTITY_GET_NAME)(unknown_prop));
        STRCPY(prop->unknown_2c0, unknown_name);
        break;
      case 0:
        model = prop->animated_model;
        file_name = "liquor_bottle.m3d";
        Model_Load((ModelView *)model, file_name);
        break;
      case 16:
        Model_Load((ModelView *)prop->animated_model, "wrench.m3d");
        wrench_model = prop->animated_model;
        wrench_model->scale_x = (char *)0x20000;
        wrench_model->scale_y = (char *)0x20000;
        wrench_model->scale_z = (char *)0x20000;
        Prop_LoadGlowModel((Prop4 *)prop, "wrench_glow.m3d", 2);
        STRCPY(prop->unknown_2c0, "Wrench");
        STRCPY(prop->unknown_324, "Pick Up (0)");
        break;
      case 1:
        Model_Load((ModelView *)prop->animated_model, "first_aid_kit.m3d");
        STRCPY(prop->unknown_2c0, "First Aid Kit");
        STRCPY(prop->unknown_324, "Pick Up (0)");
        break;
      case 3:
        Model_Load((ModelView *)prop->animated_model, "dollar_bills.m3d");
        STRCPY(prop->unknown_2c0, "Dollars");
        STRCPY(prop->unknown_324, "Pick Up (0)");
        break;
      case 4:
        model = prop->animated_model;
        file_name = "door.m3d";
        Model_Load((ModelView *)model, file_name);
        break;
      case 5:
        Model_Load((ModelView *)prop->animated_model, "eve_hypo_syringes.m3d");
        STRCPY(prop->unknown_2c0, "EVE Hypo");
        STRCPY(prop->unknown_324, "Pick Up (0)");
        break;
      case 6:
        Model_Load((ModelView *)prop->animated_model, "pep_bar.m3d");
        STRCPY(prop->unknown_2c0, "Pep Bar");
        STRCPY(prop->unknown_324, "Eat (0)");
        break;
      case 8:
        Model_Load((ModelView *)prop->animated_model, "short_wave_radio.m3d");
        Prop_LoadGlowModel((Prop4 *)prop, "short_wave_radio_glow.m3d", 1);
        STRCPY(prop->unknown_2c0, "Short Wave Radio");
        STRCPY(prop->unknown_324, "Pick Up (0)");
        break;
      case 11:
        model = prop->animated_model;
        file_name = "vita_chamber.m3d";
        Model_Load((ModelView *)model, file_name);
        break;
      case 23:
        Model_Load((ModelView *)prop->animated_model, "audio_diary.m3d");
        Prop_LoadGlowModel((Prop4 *)prop, "audio_diary_glow.m3d", 1);
        STRCPY(prop->unknown_2c0, "Audio Diary");
        STRCPY(prop->unknown_324, "Pick Up (0)");
        break;
      case 19:
        Model_Load((ModelView *)prop->animated_model, "coffee_flask.m3d");
        STRCPY(prop->unknown_2c0, "Coffee Flask");
        STRCPY(prop->unknown_324, "Drink (0)");
        break;
      case 9:
        Model_Load((ModelView *)prop->animated_model, "storage_crate.m3d");
        STRCPY(prop->unknown_2c0, "Storage Crate");
        STRCPY(prop->unknown_2c0, "Storage Crate");
        STRCPY(prop->unknown_324, "Search (0)");
      mark_crate:;
        prop->unknown_284 = 1;
        prop->unknown_3c = 0;
        break;
      case 10:
        Model_Load((ModelView *)prop->animated_model, "trash_can.m3d");
        STRCPY(prop->unknown_2c0, "Trash Can");
        STRCPY(prop->unknown_324, "Search (0)");
      mark_searchable:;
        prop->unknown_284 = 1;
        break;
      case 17:
        Model_Load((ModelView *)prop->animated_model, "cash_register.m3d");
        STRCPY(prop->unknown_2c0, "Cash Register");
        STRCPY(prop->unknown_324, "Search (0)");
        goto mark_searchable;
      case 20:
        Model_Load((ModelView *)prop->animated_model, "safe.m3d");
        STRCPY(prop->unknown_2c0, "SAFE");
        helpers = GET_HELPER();
        if (prop->unknown_290 == 0) {
          helpers->strcpy(prop->unknown_324, "Hack (0)");
        } else {
          helpers->strcpy(prop->unknown_324, "Search (0)");
        }
        goto mark_searchable;
      case 7:
        Model_Load((ModelView *)prop->animated_model, "pneumo_tubes.m3d");
        Prop_LoadGlowModel((Prop4 *)prop, "pneumo_tubes_glow.m3d", 1);
        STRCPY(prop->unknown_2c0, "Pneumo Tube");
        STRCPY(prop->unknown_324, "Search (0)");
        prop->unknown_284 = 1;
        if (GetApp()->game->level_number != 4) {
          break;
        }
        tube_object = prop;
        if (STRCMP(VCALL(tube_object, 24)(tube_object), "Prop_Pnemo_Tubes_1") == 0) {
          STRCPY(prop->unknown_324, empty_text2);
        } else {
          other_tube_object = prop;
          if (STRCMP(VCALL(other_tube_object, 24)(other_tube_object), "Prop_Pnemo_Tubes_2") == 0) {
            helpers2 = GET_HELPER();
            copy_string = helpers2->strcpy;
            copy_string(prop->unknown_324, "Collect Weapon (0)");
          }
        }
        break;
      case 21:
        Model_Load((ModelView *)prop->animated_model, "teddy_bear.m3d");
        Prop_LoadGlowModel((Prop4 *)prop, "teddy_bear_glow.m3d", 1);
        STRCPY(prop->unknown_2c0, "Teddy Bear");
        STRCPY(prop->unknown_324, "Search (0)");
        prop->unknown_284 = 1;
        prop->unknown_29c = 0;
        break;
      case 12:
        Model_Load((ModelView *)prop->animated_model, "smugglers_crate.m3d");
        STRCPY(prop->unknown_2c0, "Smuggler's Crate");
        STRCPY(prop->unknown_324, "Search (0)");
        goto mark_crate;
      case 24:
        Model_Load((ModelView *)prop->animated_model, "bandages.m3d");
        STRCPY(prop->unknown_2c0, "Bandages");
        STRCPY(prop->unknown_324, "Pick Up (0)");
      case 2:
        break;
      case 13:
      case 14:
      case 15:
      case 18:
      case 22:
        Model_Load((ModelView *)prop->animated_model, "first_aid_kit.m3d");
        unknown_prop = prop;
        SPRINTF(unknown_name, "Unknown %s", VCALL(unknown_prop, ENTITY_GET_NAME)(unknown_prop));
        STRCPY(prop->unknown_2c0, unknown_name);
        break;
      }
    } else if (prop_type != 42) {
      if (prop_type <= 42) {
        switch (prop_type - 28) {
        default:
          Model_Load((ModelView *)prop->animated_model, "first_aid_kit.m3d");
          unknown_prop = prop;
          SPRINTF(unknown_name, "Unknown %s", VCALL(unknown_prop, ENTITY_GET_NAME)(unknown_prop));
          STRCPY(prop->unknown_2c0, unknown_name);
          break;
        case 8:
          Model_Load((ModelView *)prop->animated_model, "oo_buck.m3d");
          STRCPY(prop->unknown_2c0, "00 Buck");
          STRCPY(prop->unknown_324, "Pick Up (0)");
          break;
        case 3:
          Model_Load((ModelView *)prop->animated_model, "revolver.m3d");
          revolver_model = prop->animated_model;
          revolver_model->scale_x = (char *)0x10000;
          revolver_model->scale_y = (char *)0x10000;
          revolver_model->scale_z = (char *)0x10000;
          STRCPY(prop->unknown_2c0, "Revolver");
          STRCPY(prop->unknown_324, "Pick Up (0)");
          Prop_LoadGlowModel((Prop4 *)prop, "revolver_glow.m3d", 2);
          break;
        case 1:
          Model_Load((ModelView *)prop->animated_model, "machinegun.m3d");
          machine_gun_model = prop->animated_model;
          machine_gun_model->scale_x = (char *)0x20000;
          machine_gun_model->scale_y = (char *)0x20000;
          machine_gun_model->scale_z = (char *)0x20000;
          Prop_LoadGlowModel((Prop4 *)prop, "machinegun_glow.m3d", 2);
          STRCPY(prop->unknown_2c0, "Machine Gun");
          STRCPY(prop->unknown_324, "Pick Up (0)");
          break;
        case 4:
          Model_Load((ModelView *)prop->animated_model, "machine _gun_rounds.m3d");
          STRCPY(prop->unknown_2c0, "Machinegun Rounds");
          STRCPY(prop->unknown_324, "Pick Up (0)");
          break;
        case 5:
          Model_Load((ModelView *)prop->animated_model, "pistol_gun_rounds.m3d");
          STRCPY(prop->unknown_2c0, "Pistol Rounds");
          STRCPY(prop->unknown_324, "Pick Up (0)");
          break;
        case 0:
          Model_Load((ModelView *)prop->animated_model, "shotgun.m3d");
          shotgun_model = prop->animated_model;
          shotgun_model->scale_x = (char *)0x20000;
          shotgun_model->scale_y = (char *)0x20000;
          shotgun_model->scale_z = (char *)0x20000;
          Prop_LoadGlowModel((Prop4 *)prop, "shot_gun_glow.m3d", 2);
          STRCPY(prop->unknown_2c0, "Shot Gun");
          STRCPY(prop->unknown_324, "Pick Up (0)");
          break;
        case 2:
          Model_Load((ModelView *)prop->animated_model, "grenadelauncher.m3d");
          launcher_model = prop->animated_model;
          launcher_model->scale_x = (char *)0x20000;
          launcher_model->scale_y = (char *)0x20000;
          launcher_model->scale_z = (char *)0x20000;
          Prop_LoadGlowModel((Prop4 *)prop, "grenade_launcher_glow.m3d", 2);
          STRCPY(prop->unknown_2c0, "Grenade Launcher");
          STRCPY(prop->unknown_324, "Pick Up (0)");
          break;
        case 12:
          if (prop->animated_model != NULL) {
            VCALL(prop->animated_model, MODEL_DESTROY)(prop->animated_model, 1);
            prop->animated_model = NULL;
          }
          lever_model = AnimatedModel_Create(NULL, GetApp()->game->engine);
          prop->animated_model_2 = lever_model;
          AnimatedModel_Load(lever_model, "lever.m3d");
          VCALL(prop->animated_model_2, MODEL_SET_SCALE)(prop->animated_model_2, 0, 0, 0);
          VCALL(prop->animated_model_2, MODEL_SET_ROTATION)(prop->animated_model_2, 0, 0, 0);
          prop->position = (int)&prop->animated_model_2->position;
          animation_name = 0;
          *animation_text = (int)"lever.a3d";
          animation_text[1] = 0;
          animation_chars = "lever.a3d";
          String_AssignLimited((String *)&animation_name, (ImageSource *)&animation_chars, 0);
          if (animation_text[1] != 0) {
            operator_delete_array(*animation_text);
          }
          AnimatedModel_AddAnimationName(prop->animated_model_2, (String *)&animation_name);
          old_text2 = animation_name;
          FREE(old_text2);
          AnimatedModel_PlayAnimationSlot(prop->animated_model_2, 0, 0);
          prop->unknown_27c = 3;
          AnimatedModel_SetKeyEventValue(prop->animated_model_2, 1, 1, 0);
          AnimatedModel_PauseAnimation(prop->animated_model_2, 1, 0);
          Prop_LoadGlowModel((Prop4 *)prop, "emergency_lever_glow.m3d", 2);
          app = GetApp();
          switch (app->game->level_number) {
          case 6:
            smuggler_lever = prop;
            if (STRCMP(VCALL(smuggler_lever, 24)(smuggler_lever), "Prop_lever_1") == 0) {
              helpers3 = GET_HELPER();
              copy_lever_name = helpers3->strcpy;
              copy_lever_name(prop->unknown_2c0, "Lever");
            }
            break;
          case 2:
            medical_lever = prop;
            if (STRCMP(VCALL(medical_lever, 24)(medical_lever), "Prop_lever_1") == 0) {
              STRCPY(prop->unknown_2c0, "Lever");
            } else {
              medical_lever_2 = prop;
              if (STRCMP(VCALL(medical_lever_2, 24)(medical_lever_2), "Prop_lever_2") == 0) {
                helpers4 = GET_HELPER();
                copy_lever_name_2 = helpers4->strcpy;
                copy_lever_name_2(prop->unknown_2c0, "Lever");
              }
            }
            break;
          }
          break;
        case 13:
          if (prop->animated_model != NULL) {
            VCALL(prop->animated_model, MODEL_DESTROY)(prop->animated_model, 1);
            prop->animated_model = NULL;
          }
          corpse_model = AnimatedModel_Create(NULL, GetApp()->game->engine);
          prop->animated_model_2 = corpse_model;
          AnimatedModel_Load(corpse_model, "ladysmith_splicer_idle.m3d");
          *animation_text = 0x10000;
          animation_text[1] = 0;
          animation_name = 0;
          AnimatedModel_SetRight(prop->animated_model_2, (Vec3 *)animation_text);
          *animation_text = 0;
          animation_text[1] = 0;
          animation_name = 0x10000;
          AnimatedModel_SetForward(prop->animated_model_2, (Vec3 *)animation_text);
          *animation_text = 0;
          animation_text[1] = 0x10000;
          animation_name = 0;
          AnimatedModel_SetUp(prop->animated_model_2, (Vec3 *)animation_text);
          VCALL(prop->animated_model_2, MODEL_SET_SCALE)(prop->animated_model_2, 0, 0, 0);
          VCALL(prop->animated_model_2, MODEL_SET_ROTATION)(prop->animated_model_2, 0, 0, 0);
          prop->position = (int)&prop->animated_model_2->position;
          *animation_text = (int)"thuggish_splicer_die.a3d";
          animation_text[1] = 0;
          animation_chars = "thuggish_splicer_die.a3d";
          String_AssignLimited((String *)&animation_name, (ImageSource *)&animation_chars, 0);
          if (animation_text[1] != 0) {
            operator_delete_array(*animation_text);
          }
          AnimatedModel_AddAnimationName(prop->animated_model_2, (String *)&animation_name);
          old_text = animation_name;
          FREE(old_text);
          AnimatedModel_PlayAnimationSlot(prop->animated_model_2, 0, 0);
          AnimatedModel_SetKeyEventValue(prop->animated_model_2, 1, 1, 0);
          prop->unknown_284 = 1;
          STRCPY(prop->unknown_324, "Search (0)");
          STRCPY(prop->unknown_2c0, "Corpse");
          VCALL(prop->animated_model_2, MODEL_UPDATE)(prop->animated_model_2, 0, 1);
          prop->unknown_78 = 1;
          break;
        case 11:
          Model_Load((ModelView *)prop->animated_model, "auto_hack_tool.m3d");
          STRCPY(prop->unknown_2c0, "Auto Hack Tool");
          STRCPY(prop->unknown_324, "Pick Up (0)");
          break;
        case 6:
        case 7:
        case 9:
        case 10:
          Model_Load((ModelView *)prop->animated_model, "first_aid_kit.m3d");
          unknown_prop = prop;
          SPRINTF(unknown_name, "Unknown %s", VCALL(unknown_prop, ENTITY_GET_NAME)(unknown_prop));
          STRCPY(prop->unknown_2c0, unknown_name);
          break;
        }
      } else if (prop_type == 47) {
        model = prop->animated_model;
        file_name = "submarine_rubble.m3d";
        Model_Load((ModelView *)model, file_name);
      } else if (prop_type <= 47) {
        if (prop_type != 43) {
          if (prop_type == 44) {
            model = prop->animated_model;
            file_name = "door_alpha_square.m3d";
            Model_Load((ModelView *)model, file_name);
          } else if (prop_type == 45) {
            model = prop->animated_model;
            file_name = "slit_cover.m3d";
            Model_Load((ModelView *)model, file_name);
          } else if (prop_type == 46) {
            if (prop->animated_model != NULL) {
              VCALL(prop->animated_model, MODEL_DESTROY)(prop->animated_model, 1);
              prop->animated_model = NULL;
            }
            blast_model = (AnimatedModel *)Model_Create(NULL, GetApp()->game->engine);
            prop->animated_model = blast_model;
            Model_Load((ModelView *)blast_model, "submarine_blast.m3d");
            submarine_model = AnimatedModel_Create(NULL, GetApp()->game->engine);
            prop->animated_model_2 = submarine_model;
            AnimatedModel_Load(submarine_model, "submarine_smugglers_hideout_cut_scene_02.m3d");
            VCALL(prop->animated_model_2, MODEL_SET_SCALE)(prop->animated_model_2, 0, 0, 0);
            VCALL(prop->animated_model_2, MODEL_SET_ROTATION)(prop->animated_model_2, 0, 0, 0);
            prop->position = position;
            animation_name = 0;
            *animation_text = (int)"submarine_smugglers_hideout_cut_scene_02.a3d";
            animation_text[1] = 0;
            animation_chars = "submarine_smugglers_hideout_cut_scene_02.a3d";
            String_AssignLimited((String *)&animation_name, (ImageSource *)&animation_chars, 0);
            if (animation_text[1] != 0) {
              operator_delete_array(*animation_text);
            }
            AnimatedModel_AddAnimationName(prop->animated_model_2, (String *)&animation_name);
            old_text3 = animation_name;
            FREE(old_text3);
            AnimatedModel_PlayAnimationSlot(prop->animated_model_2, 0, 0);
            Vec3_Copy((Vec3 *)&prop->animated_model->position, (Vec3 *)&prop->animated_model_2->position);
            AnimatedModel_SetKeyEventValue(prop->animated_model_2, 1, 1, 0);
            AnimatedModel_PauseAnimation(prop->animated_model_2, 1, 0);
            prop->unknown_280 = 0;
            Model_ToggleMeshFrames(prop->animated_model, 4);
          } else {
            Model_Load((ModelView *)prop->animated_model, "first_aid_kit.m3d");
            unknown_prop = prop;
            SPRINTF(unknown_name, "Unknown %s", VCALL(unknown_prop, ENTITY_GET_NAME)(unknown_prop));
            STRCPY(prop->unknown_2c0, unknown_name);
          }
        } else {
          Model_Load((ModelView *)prop->animated_model, "liquor_bottle.m3d");
          SPRINTF(unknown_name, table_56);
          STRCPY(prop->unknown_2c0, unknown_name);
          prop->unknown_3c = 0;
        }
      } else {
        switch (prop_type) {
        case 200:
          if (prop->animated_model != NULL) {
            VCALL(prop->animated_model, MODEL_DESTROY)(prop->animated_model, 1);
            prop->animated_model = NULL;
          }
          tube_model = AnimatedModel_Create(NULL, GetApp()->game->engine);
          prop->animated_model_2 = tube_model;
          AnimatedModel_Load(tube_model, "pueumo_tube_theatre_murder_cut_scene.m3d");
          VCALL(prop->animated_model_2, MODEL_SET_SCALE)(prop->animated_model_2, 0, 0, 0);
          VCALL(prop->animated_model_2, MODEL_SET_ROTATION)(prop->animated_model_2, 0, 0, 0);
          prop->position = (int)prop + 72;
          *animation_text = -8912896;
          animation_name = -4629520;
          animation_text[1] = 0x160d40;
          Entity_SetPosition((EntityPosition *)prop, (Vec3 *)animation_text);
          Game_FindEntityByName(GetApp()->game, "footlight_pnemotube")->is_active_2 = 1;
          animation_chars = NULL;
          scene_text[1] = (int)"pueumo_tube_theatre_murder_cut_scene.a3d";
          scene_text[2] = 0;
          *scene_text = (int)"pueumo_tube_theatre_murder_cut_scene.a3d";
          String_AssignLimited((String *)&animation_chars, (ImageSource *)scene_text, 0);
          if (scene_text[2] != 0) {
            operator_delete_array(scene_text[1]);
          }
          AnimatedModel_AddAnimationName(prop->animated_model_2, (String *)&animation_chars);
          old_name = animation_chars;
          FREE(old_name);
          AnimatedModel_PlayAnimationSlot(prop->animated_model_2, 0, 0);
          VCALL(prop->animated_model_2, MODEL_UPDATE)(prop->animated_model_2, 0, 1);
          AnimatedModel_PauseAnimation(prop->animated_model_2, 1, 0);
          break;
        case 100:
          if (prop->animated_model != NULL) {
            VCALL(prop->animated_model, MODEL_DESTROY)(prop->animated_model, 1);
            prop->animated_model = NULL;
          }
          first_pipe_model = AnimatedModel_Create(NULL, GetApp()->game->engine);
          prop->animated_model_2 = first_pipe_model;
          AnimatedModel_Load(first_pipe_model, "pipe_smugglers_hideout_cut_scene_02.m3d");
          VCALL(prop->animated_model_2, MODEL_SET_SCALE)(prop->animated_model_2, 0, 0, 0);
          VCALL(prop->animated_model_2, MODEL_SET_ROTATION)(prop->animated_model_2, 0, 0, 0);
          prop->position = (int)&prop->animated_model_2->position;
          Game_FindEntityByName(GetApp()->game, "box_rod")->is_active_2 = 1;
          animation_name = 0;
          *animation_text = (int)"pipe_smugglers_hideout_cut_scene_02.a3d";
          animation_text[1] = 0;
          animation_chars = "pipe_smugglers_hideout_cut_scene_02.a3d";
          String_AssignLimited((String *)&animation_name, (ImageSource *)&animation_chars, 0);
          if (animation_text[1] != 0) {
            operator_delete_array(*animation_text);
          }
          AnimatedModel_AddAnimationName(prop->animated_model_2, (String *)&animation_name);
          old_text5 = animation_name;
          FREE(old_text5);
          AnimatedModel_PlayAnimationSlot(prop->animated_model_2, 0, 0);
          VCALL(prop->animated_model_2, MODEL_UPDATE)(prop->animated_model_2, 0, 1);
          AnimatedModel_PauseAnimation(prop->animated_model_2, 1, 0);
          break;
        case 150:
          if (prop->animated_model != NULL) {
            VCALL(prop->animated_model, MODEL_DESTROY)(prop->animated_model, 1);
            prop->animated_model = NULL;
          }
          second_pipe_model = AnimatedModel_Create(NULL, GetApp()->game->engine);
          prop->animated_model_2 = second_pipe_model;
          AnimatedModel_Load(second_pipe_model, "pipe_smugglers_hideout_cut_scene_02.m3d");
          VCALL(prop->animated_model_2, MODEL_SET_SCALE)(prop->animated_model_2, 0, 0, 0);
          VCALL(prop->animated_model_2, MODEL_SET_ROTATION)(prop->animated_model_2, 0, 0, 0);
          prop->position = (int)&prop->animated_model_2->position;
          Game_FindEntityByName(GetApp()->game, "box_rod_2")->is_active_2 = 1;
          animation_name = 0;
          *animation_text = (int)"pipe_smugglers_hideout_cut_scene_02_second_pipe.a3d";
          animation_text[1] = 0;
          animation_chars = "pipe_smugglers_hideout_cut_scene_02_second_pipe.a3d";
          String_AssignLimited((String *)&animation_name, (ImageSource *)&animation_chars, 0);
          if (animation_text[1] != 0) {
            operator_delete_array(*animation_text);
          }
          AnimatedModel_AddAnimationName(prop->animated_model_2, (String *)&animation_name);
          old_text4 = animation_name;
          FREE(old_text4);
          AnimatedModel_PlayAnimationSlot(prop->animated_model_2, 0, 0);
          VCALL(prop->animated_model_2, MODEL_UPDATE)(prop->animated_model_2, 0, 1);
          AnimatedModel_PauseAnimation(prop->animated_model_2, 1, 0);
          break;
        case 99:
          Model_Load((ModelView *)prop->animated_model, "lock_box.m3d");
          STRCPY(prop->unknown_2c0, empty_text2);
          STRCPY(prop->unknown_324, "Search (0)");
          goto mark_searchable;
        default:
          Model_Load((ModelView *)prop->animated_model, "first_aid_kit.m3d");
          unknown_prop = prop;
          SPRINTF(unknown_name, "Unknown %s", VCALL(unknown_prop, ENTITY_GET_NAME)(unknown_prop));
          STRCPY(prop->unknown_2c0, unknown_name);
          break;
        }
      }
    } else {
      if (prop->animated_model != NULL) {
        VCALL(prop->animated_model, MODEL_DESTROY)(prop->animated_model, 1);
        prop->animated_model = NULL;
      }
      big_daddy_model = AnimatedModel_Create(NULL, GetApp()->game->engine);
      prop->animated_model_2 = big_daddy_model;
      AnimatedModel_Load(big_daddy_model, "bigdaddy_bouncer_alert.m3d");
      *animation_text = 0x10000;
      animation_text[1] = 0;
      animation_name = 0;
      AnimatedModel_SetRight(prop->animated_model_2, (Vec3 *)animation_text);
      *animation_text = 0;
      animation_text[1] = 0;
      animation_name = 0x10000;
      AnimatedModel_SetForward(prop->animated_model_2, (Vec3 *)animation_text);
      *animation_text = 0;
      animation_text[1] = 0x10000;
      animation_name = 0;
      AnimatedModel_SetUp(prop->animated_model_2, (Vec3 *)animation_text);
      VCALL(prop->animated_model_2, MODEL_SET_SCALE)(prop->animated_model_2, 0, 0, 0);
      VCALL(prop->animated_model_2, MODEL_SET_ROTATION)(prop->animated_model_2, 0, 0, 0);
      prop->position = (int)&prop->animated_model_2->position;
      *animation_text = (int)"bigdaddy_bouncer_die_pose.a3d";
      animation_text[1] = 0;
      animation_chars = "bigdaddy_bouncer_die_pose.a3d";
      String_AssignLimited((String *)&animation_name, (ImageSource *)&animation_chars, 0);
      if (animation_text[1] != 0) {
        operator_delete_array(*animation_text);
      }
      AnimatedModel_AddAnimationName(prop->animated_model_2, (String *)&animation_name);
      old_text6 = animation_name;
      FREE(old_text6);
      AnimatedModel_PlayAnimationSlot(prop->animated_model_2, 0, 0);
      AnimatedModel_SetKeyEventValue(prop->animated_model_2, 1, 1, 0);
      prop->unknown_284 = 1;
      STRCPY(prop->unknown_324, "Search (0)");
      STRCPY(prop->unknown_2c0, "Corpse Big Daddy");
      prop->unknown_78 = 1;
    }
  } else {
    Model_Load((ModelView *)prop->animated_model, "potato_chip.m3d");
    STRCPY(prop->unknown_2c0, "Potato Chips");
    STRCPY(prop->unknown_324, "Eat (0)");
  }
  if (prop->animated_model != NULL) {
    VCALL(prop->animated_model, MODEL_SET_SCALE)(prop->animated_model, 0, 0, 0);
    VCALL(prop->animated_model, MODEL_SET_ROTATION)(prop->animated_model, 0, 0, 0);
    prop->position = (int)&prop->animated_model->position;
  }
  glow_model = prop->glow_model;
  if (glow_model != NULL) {
    glow_object = glow_model;
    VCALL(glow_object, 48)(glow_object, 0, 0, 0);
    return VCALL(prop->glow_model, MODEL_SET_ROTATION)(prop->glow_model, 0, 0, 0);
  }
  return 0;
}

// Draws the prop and, when the player is close, the button prompt that goes with it.
int Prop_Render(int prop) {
  unsigned char prop_kind;
  BrewHelpers *helpers;
  App *app;
  App *app2;
  int is_solid;
  int is_visible;
  Model *model;
  App *app3;
  char *prompt_detail;
  char *prompt_text;
  BrewHelpers *helpers2;
  App *app4;
  App *app5;
  BrewHelpers *helpers3;
  TutorialBox *tutorial_box;
  BrewHelpers *helpers4;
  BrewHelpers *helpers5;
  App *app6;
  App *(*get_app)();
  App *app7;
  int page;
  App *app8;
  Model *effect;
  int rotation_y;
  int rotation_z;
  int set_position;
  AnimatedModel *anchor;
  int z;
  int model_rotation_y;
  int model_rotation_z;
  App *app9;
  App *app10;
  App *app11;
  App *app12;
  Model *swinging_model;
  Prop *self_prop;
  Prop *self_again;

  prop_kind = AT(signed char, prop, 380);
  if (prop_kind == 46) {
    helpers = GET_HELPER();
    if (AT(int, prop, 640) != 0) {
      if (helpers->GetAppInstance()->game->level->draw_mode == 0 || GetApp()->game->level->draw_mode == 1) {
        app = GetApp();
        VCALL(app->game->renderer, RENDERER_DRAW_MODEL)(app->game->renderer, AT(int, prop, 624), 1);
      }
    } else if (helpers->GetAppInstance()->game->level->draw_mode == 0 || GetApp()->game->level->draw_mode == 1) {
      app2 = GetApp();
      VCALL(app2->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app2->game->renderer, AT(int, prop, 628), 1);
    }
  } else {
    if (prop_kind == 43) {
      return 0;
    }
    is_solid = AT(int, prop, 124);
    if (is_solid == 0) {
      return 0;
    }
    is_visible = AT(int, prop, 60);
    if (is_visible == 0) {
      return 0;
    }
    if (prop_kind != 11) {
      model = (Model *)AT(int, prop, 624);
      if (model != NULL) {
        if (prop_kind == 39) {
          swinging_model = model;
          VCALL(swinging_model, MODEL_SET_ROTATION)(swinging_model, AT(int, prop, 608), AT(int, prop, 612),
                                                    AT(int, prop, 616));
        }
        if (GetApp()->game->level->draw_mode == 0 || GetApp()->game->level->draw_mode == 1) {
          app3 = GetApp();
          VCALL(app3->game->renderer, RENDERER_DRAW_MODEL)(app3->game->renderer, AT(int, prop, 624), 1);
        }
      }
    }
    if (AT(int, prop, 644) != 0 && (AT(unsigned char, prop, 380) == 42 || AT(unsigned char, prop, 380) == 41)) {
      AnimatedModel_SetKeyEventValue((AnimatedModel *)AT(int, prop, 628), 1, AT(short, prop, 648), 0);
      VCALL(AT(int, prop, 628), 20)(AT(int, prop, 628), 0, 1);
    }
    if (AT(int, prop, 664) == 0) {
      AT(int, prop, 328) = AT(int, prop, 664);
    } else {
      prompt_detail = (char *)(prop + 804);
      prompt_text = (char *)(prop + 704);
      if (AT(int, prop, 644) != 0) {
        if (AT(int, prop, 328) == 0) {
          if (AT(unsigned char, prop, 380) == 23) {
            helpers2 = GET_HELPER();
            if (AT(int, prop, 668) == 0) {
              app4 = helpers2->GetAppInstance();
            use_box_page_three:;
              tutorial_box = app4->game->level->tutorial;
              page = 3;
            show_page:;
            } else {
              app5 = helpers2->GetAppInstance();
            use_box_page_nine:;
              tutorial_box = app5->game->level->tutorial;
              page = 9;
            show_empty_detail:;
              prompt_detail = (char *)empty_text2;
            }
            TutorialBox_DrawPage(tutorial_box, prompt_text, prompt_detail, page);
          } else {
            if (AT(int, prop, 372) != 0) {
              app4 = GetApp();
              goto use_box_page_three;
            }
            helpers3 = GET_HELPER();
            if (AT(int, prop, 356) != 0) {
              app4 = helpers3->GetAppInstance();
              goto use_box_page_three;
            }
            app5 = helpers3->GetAppInstance();
            goto use_box_page_nine;
          }
        }
      } else {
        self_prop = (Prop *)prop;
        if (STRCMP(VCALL(self_prop, ENTITY_GET_NAME)(self_prop), "Prop_lever_1") == 0) {
          if (GetApp()->game->level_number == 6) {
            helpers4 = GET_HELPER();
            if (AnimatedModel_GetCurrentFrame((AnimatedModel *)AT(int, prop, 628), 1, 0) == 3) {
              page = 8;
              tutorial_box = helpers4->GetAppInstance()->game->level->tutorial;
              goto show_empty_detail;
            }
            helpers4->strcpy(prompt_text, empty_text2);
            page = 9;
            tutorial_box = GetApp()->game->level->tutorial;
            prompt_detail = (char *)empty_text2;
            TutorialBox_DrawPage(tutorial_box, prompt_text, prompt_detail, page);
          } else if (AnimatedModel_GetCurrentFrame((AnimatedModel *)AT(int, prop, 628), 1, 0) == 3) {
            if (GetApp()->game->level->unknown_154 != 0) {
              page = 7;
              tutorial_box = GetApp()->game->level->tutorial;
            } else {
              helpers5 = GET_HELPER();
              if (AT(int, prop, 520) == 0) {
                page = 5;
                tutorial_box = helpers5->GetAppInstance()->game->level->tutorial;
              } else {
                app6 = helpers5->GetAppInstance();
                tutorial_box = app6->game->level->tutorial;
                page = 2;
              }
            }
            goto show_empty_detail;
          }
        } else {
          self_again = (Prop *)prop;
          if (STRCMP(VCALL(self_again, ENTITY_GET_NAME)(self_again), "Prop_lever_2") == 0) {
            if (AnimatedModel_GetCurrentFrame((AnimatedModel *)AT(int, prop, 628), 1, 0) == 3 &&
                GetApp()->game->level->unknown_154 == 0) {
              page = 6;
              tutorial_box = GetApp()->game->level->tutorial;
            } else {
              app6 = GetApp();
              tutorial_box = app6->game->level->tutorial;
              page = 2;
            }
            goto show_empty_detail;
          }
          if (AT(unsigned char, prop, 380) == 43) {
            app5 = GetApp();
            goto use_box_page_nine;
          }
          get_app = GET_HELPER()->GetAppInstance;
          if (AT(unsigned char, prop, 380) == 25) {
            prompt_text = GetDiaryTitle((char *)prop, AT(short, prop, 648), AT(short, get_app()->game, 540));
            app7 = GetApp();
          } else {
            app7 = get_app();
          }
          tutorial_box = app7->game->level->tutorial;
          page = 2;
          goto show_page;
        }
      }
    }
    if (AT(int, prop, 628) != 0 && (GetApp()->game->level->draw_mode == 0 || GetApp()->game->level->draw_mode == 1)) {
      app8 = GetApp();
      VCALL(app8->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app8->game->renderer, AT(int, prop, 628), 1);
    }
    if (AT(int, prop, 632) != 0) {
      Vec3_Copy((Vec3 *)(AT(int, prop, 632) + 68), (Vec3 *)AT(int, prop, 104));
      effect = (Model *)AT(int, prop, 632);
      if (AT(unsigned char, prop, 380) == 40) {
        rotation_y = AT(int, AT(int, prop, 628), 96);
        rotation_z = AT(int, AT(int, prop, 628), 100);
        effect->scale_x = AT(int, AT(int, prop, 628), 92);
        effect->scale_y = rotation_y;
        effect->scale_z = rotation_z;
        set_position = AT(int, *(int *)AT(int, prop, 632), 36) + *(int *)AT(int, prop, 632);
        anchor = (AnimatedModel *)AT(int, prop, 628);
        z = (int)anchor->roll + 0x5a0000;
        if (GetApp()->game->level_number == 6) {
          ((Function)set_position)(AT(int, prop, 632), (int)anchor->yaw - 0x5a0000, (int)anchor->pitch - 0x5a0000, z);
        } else {
          ((Function)set_position)(AT(int, prop, 632), (int)anchor->yaw - 0x5a0000, anchor->pitch, z);
        }
      } else {
        model_rotation_y = AT(int, AT(int, prop, 624), 96);
        model_rotation_z = AT(int, AT(int, prop, 624), 100);
        effect->scale_x = AT(int, AT(int, prop, 624), 92);
        effect->scale_y = model_rotation_y;
        effect->scale_z = model_rotation_z;
        VCALL(AT(int, prop, 632), 36)(AT(int, prop, 632), AT(int, AT(int, prop, 624), 172),
                                      AT(int, AT(int, prop, 624), 176), AT(int, AT(int, prop, 624), 180));
      }
      VCALL(AT(int, prop, 632), 20)(AT(int, prop, 632), 0, 1);
      if (AT(unsigned char, prop, 380) == 9) {
        if (GetApp()->game->level->unknown_158 != 0 &&
            (GetApp()->game->level->draw_mode == 0 || GetApp()->game->level->draw_mode == 1)) {
          app9 = GetApp();
          VCALL(app9->game->renderer, RENDERER_DRAW_MODEL)(app9->game->renderer, AT(int, prop, 632), 1);
        }
      } else if (AT(unsigned char, prop, 380) == 23) {
        if (AT(int, prop, 668) == 0 &&
            (GetApp()->game->level->draw_mode == 0 || GetApp()->game->level->draw_mode == 1)) {
          app10 = GetApp();
          VCALL(app10->game->renderer, RENDERER_DRAW_MODEL)(app10->game->renderer, AT(int, prop, 632), 1);
        }
      } else if (AT(unsigned char, prop, 380) == 40) {
        if (AT(int, prop, 668) == 0 &&
            (GetApp()->game->level->draw_mode == 0 || GetApp()->game->level->draw_mode == 1)) {
          app11 = GetApp();
          VCALL(app11->game->renderer, RENDERER_DRAW_MODEL)(app11->game->renderer, AT(int, prop, 632), 1);
        }
      } else if (GetApp()->game->level->draw_mode == 0 || GetApp()->game->level->draw_mode == 1) {
        app12 = GetApp();
        VCALL(app12->game->renderer, RENDERER_DRAW_MODEL)(app12->game->renderer, AT(int, prop, 632), 1);
      }
    }
  }
  return 0;
}

int Prop_Reset(void) { return 0; }

int Prop_StartAnimation(Prop2 *prop) {
  VCALL(prop->animated_model, MODEL_UPDATE)(prop->animated_model, 0, 1);
  AnimatedModel_IsAnimationFinished(prop->animated_model, 1, 0);
  return 0;
}

// Runs a level object each frame: its hints, its use by the player and the story events it sets off.
int Prop_Update(Prop *prop) {
  Vec3 position;
  Vec3 temp_vector;
  Vec3 other_vector;
  int is_solid;
  int is_in_reach;
  int *rotation_x;
  int *rotation_z;
  PlayerView18 *player;
  int forward_z;
  int *held_rotation_x;
  int *held_rotation_z;
  char *hint_text;
  StoryTrigger *story_trigger;
  Model *model;
  short spin_frame;
  Model *gear_model_a;
  int first_z;
  int first_y;
  Model *gear_model_b;
  int second_z;
  int second_y;
  Model *gear_model_c;
  int third_z;
  int third_y;
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  BrewHelpers *helpers3;
  App *app;
  int has_glow;
  int frame;
  App *app2;
  App *app3;
  unsigned char prop_kind;
  char *trigger_name;
  Entity *first_trigger;
  SecondTrigger *second_trigger;
  Entity *collect_trigger;
  Model *spinning_model;
  int spin_z;
  int spin_y;
  int note_id;
  App *app4;
  int level_note;
  int note_index;
  int is_known;
  App *app5;
  PauseMenu *pause_menu;
  BrewHelpers *helpers4;
  short ammo_item;
  int next_note;
  Entity *target;
  App *app6;
  Entity *trigger_eight;
  Entity *linked_target;
  int is_usable;
  AnimatedModel *animated_model;
  Prop *self_first;
  Prop *self_second;
  Prop *self_a;
  Prop *self_b;
  Prop *self_c;
  Prop *self_d;
  Prop *self_e;
  Prop *self_f;
  Prop *self_g;
  Prop *self_h;
  Prop *self_i;
  Prop *self_tubes;
  Prop *self_tubes_again;
  Prop *self_wrench;
  Prop *self_send;
  Prop *self_collect;
  Prop *self_spin_a;
  Prop *self_spin_b;
  Prop *self_spin_c;
  Prop *self_lever;

  if (prop->is_solid != 0) {
    is_solid = prop->is_active_2;
    if (is_solid != 0) {
      if (prop->prop_kind == 23) {
        if (prop->unknown_164 == 0) {
          prop->unknown_29c = 1;
        }
        if (GetApp()->game->level_number == 4) {
          GetApp();
          if (GetApp()->game->level->sisters_rescued < 3) {
            prop->is_active = 0;
            return 0;
          }
          prop->is_active = 1;
        }
      }
      prop->is_active = Game_IsPointInWater(GetApp()->game, prop->position);
      if (prop->prop_kind == 42 && GetApp()->game->level_number == 1) {
        position.x = -12093656;
        position.y = 58497;
        position.z = 0x10aa55c;
        Entity_SetPosition((EntityPosition *)prop, &position);
        prop->is_usable = 1;
      }
      if (prop->is_active != 0) {
        prop->is_in_reach = Entity_IsPlayerFacing((EntityObject *)prop);
      }
      is_in_reach = prop->is_in_reach;
      if (is_in_reach != 0 || AT(int, prop->player_view, 568) == (int)prop) {
        prop->is_in_reach = Player_SetUseTarget((PlayerView20 *)prop->player_view, is_in_reach, (UseTarget *)prop);
        if (GetApp()->game->level->player->is_controls_locked != 0 &&
            *(unsigned short *)&GetApp()->game->level->player->unknown_1ec == 4) {
          prop->is_in_reach = 0;
        }
      }
      if (prop->unknown_2b0 != 0) {
        Vec3_Copy(&position, prop->position);
        position.y = prop->player_view->player_position->unknown_4;
        Entity_SetPosition((EntityPosition *)prop, &position);
        prop->unknown_2b0 = 0;
        CollisionWorld_UpdateEntitySector(GetApp()->game->level->collision, (Entity *)prop);
        switch (prop->prop_kind) {
        case 19:
          VCALL(prop->model, MODEL_SET_ROTATION)(prop->model, 0, 0x5a0000, 0);
          break;
        case 12:
          VCALL(prop->model, MODEL_SET_ROTATION)(prop->model, 0, 0x5a0000, 0);
          break;
        }
      finish_update:;
        if (prop->is_active == 0) {
          prop->unknown_20c = 0;
        } else {
          prop->unknown_20c = CheckZeroKeyPress((Owner2 *)prop);
        }
        if (prop->swing_state == 0) {
          prop->is_moving = 0;
        }
        if (prop->prop_kind == 40) {
          self_first = prop;
          if (STRCMP(VCALL(self_first, ENTITY_GET_NAME)(self_first), "Prop_lever_1") != 0) {
            self_second = prop;
            if (STRCMP(VCALL(self_second, ENTITY_GET_NAME)(self_second), "Prop_lever_2") != 0) {
              goto check_story;
            }
          }
          if (prop->unknown_208 != 0) {
            prop->unknown_20c = 0;
            prop->unknown_27c = 0;
            AnimatedModel_ResumeAnimation(prop->animated_model, 1, 0);
            AnimatedModel_SetKeyEventValue(prop->animated_model, 1, prop->unknown_27c, 0);
            AnimatedModel_PauseAnimation(prop->animated_model, 1, 0);
            prop->is_hidden = 0;
            prop->unknown_29c = 1;
          }
        }
      check_story:;
        hint_text = prop->hint_text;
        if (GetApp()->game->level_number == 4) {
          if (prop->prop_kind == 30) {
            story_trigger = (StoryTrigger *)Game_FindEntityByName(GetApp()->game, "zTRIGGER_8");
            if (story_trigger != NULL) {
              model = prop->model;
              model->scale_x = 0x10000;
              model->scale_y = 0x10000;
              model->scale_z = 0x10000;
              VCALL(prop->model, MODEL_ROTATE)(prop->model, 0, 0, 0);
              if (story_trigger->unknown_74 == 0) {
                spin_frame = prop->spin_frame;
                if (spin_frame < 35) {
                  prop->spin_frame = spin_frame + 1;
                  if ((short)(spin_frame + 1) < 11) {
                    gear_model_a = prop->model;
                    self_a = prop;
                    VCALL(self_a, ENTITY_GET_POSITION)(&other_vector, self_a);
                    first_z = other_vector.z;
                    self_b = prop;
                    VCALL(self_b, ENTITY_GET_POSITION)(&temp_vector, self_b);
                    first_y = temp_vector.y;
                    self_c = prop;
                    VCALL(self_c, ENTITY_GET_POSITION)(&position, self_c);
                    VCALL(gear_model_a, MODEL_SET_SCALE)(gear_model_a, position.x, first_y, first_z - 0x10000);
                  } else if ((short)(spin_frame + 1) < 35) {
                    gear_model_b = prop->model;
                    self_d = prop;
                    VCALL(self_d, ENTITY_GET_POSITION)(&other_vector, self_d);
                    second_z = other_vector.z;
                    self_e = prop;
                    VCALL(self_e, ENTITY_GET_POSITION)(&temp_vector, self_e);
                    second_y = temp_vector.y;
                    self_f = prop;
                    VCALL(self_f, ENTITY_GET_POSITION)(&position, self_f);
                    VCALL(gear_model_b, MODEL_SET_SCALE)(gear_model_b, position.x + 0x10000, second_y, second_z);
                  } else if (*(unsigned short *)&prop->spin_frame == 35) {
                    gear_model_c = prop->model;
                    self_g = prop;
                    VCALL(self_g, ENTITY_GET_POSITION)(&other_vector, self_g);
                    third_z = other_vector.z;
                    self_h = prop;
                    VCALL(self_h, ENTITY_GET_POSITION)(&temp_vector, self_h);
                    third_y = temp_vector.y;
                    self_i = prop;
                    VCALL(self_i, ENTITY_GET_POSITION)(&position, self_i);
                    VCALL(gear_model_c, MODEL_SET_SCALE)(gear_model_c, position.x + 0x20000, third_y - 0x20000,
                                                         third_z);
                  }
                }
              }
            }
          }
          if (prop->prop_kind == 45) {
            Entity_UpdateRisingObject((Entity *)prop);
          }
          if (prop->prop_kind == 9) {
            self_tubes = prop;
            if (STRCMP(VCALL(self_tubes, ENTITY_GET_NAME)(self_tubes), "Prop_Pnemo_Tubes_1") == 0) {
              if (Game_FindEntityByName(GetApp()->game, "zTRIGGER_23")->is_solid == 0 &&
                  *(unsigned short *)&GetApp()->game->level->hud->message_id == 22) {
                STRCPY(hint_text, "Send Weapon (0)");
                GetApp()->game->level->unknown_158 = 1;
              } else {
                STRCPY(hint_text, empty_text2);
                GetApp()->game->level->unknown_158 = 0;
              }
            }
            self_tubes_again = prop;
            if (STRCMP(VCALL(self_tubes_again, ENTITY_GET_NAME)(self_tubes_again), "Prop_Pnemo_Tubes_2") == 0) {
              helpers = GET_HELPER();
              if (Game_FindEntityByName(GetApp()->game, "zTRIGGER_25")->is_solid != 0) {
                helpers->strcpy(hint_text, "Collect Weapon (0)");
                GetApp()->game->level->unknown_158 = 1;
              } else {
                helpers->strcpy(hint_text, empty_text2);
                GetApp()->game->level->unknown_158 = 0;
              }
            }
          }
        }
        if (prop->prop_kind == 9 && GetApp()->game->level_number == 0) {
          helpers2 = GET_HELPER();
          if (Inventory_IsOutOfEve(&prop->player_view->inventory) != 0) {
            helpers3 = GET_HELPER();
            if (Game_FindEntityByName(helpers2->GetAppInstance()->game, "Lock_2")->sprite_sheet->unknown_16c != 0) {
              helpers3->GetAppInstance()->game->level->unknown_158 = 1;
            } else {
              app = helpers3->GetAppInstance();
              app->game->level->unknown_158 = 0;
            }
          } else {
            app = helpers2->GetAppInstance();
            app->game->level->unknown_158 = 0;
          }
        }
        if (prop->prop_kind == 46) {
          if (prop->model != NULL) {
            has_glow = prop->has_glow;
            if (has_glow != 0) {
              VCALL(prop->model, MODEL_UPDATE)(prop->model, 0, 1);
            }
          }
          frame = AnimatedModel_GetCurrentFrame(prop->animated_model, 1, 0);
          AnimatedModel_GetFrameCount(prop->animated_model, 1, 0);
          AnimatedModel_ResumeAnimation(prop->animated_model, 1, 0);
          VCALL(prop->animated_model, MODEL_UPDATE)(prop->animated_model, 0, 1);
          if (prop->has_glow != 0 && *(int *)&GetApp()->game->level->unknown_88 == 0) {
            GetApp()->game->level->unknown_84 = 1;
            *(int *)&GetApp()->game->level->unknown_88 = 1;
          }
          if (AnimatedModel_GetFrameCount(prop->animated_model, 1, 0) == (short)frame - 1) {
            AnimatedModel_SetKeyEventValue(prop->animated_model, 1, 0, 0);
            AnimatedModel_PlayAnimationSlot(prop->animated_model, 0, 1);
          }
        }
        if (prop->prop_kind == 100) {
          VCALL(prop->animated_model, MODEL_UPDATE)(prop->animated_model, 0, 1);
        }
        if (prop->prop_kind == 150) {
          VCALL(prop->animated_model, MODEL_UPDATE)(prop->animated_model, 0, 1);
        }
        if (prop->prop_kind == 200) {
          VCALL(prop->animated_model, MODEL_UPDATE)(prop->animated_model, 0, 1);
        }
        if (prop->unknown_20c != 0 && prop->is_usable == 0) {
          if (prop->prop_kind == 40) {
            app2 = GetApp();
            VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 18);
          } else if (prop->prop_kind != 7 && prop->prop_kind != 3) {
            app3 = GetApp();
            VCALL(app3->game->sound, SOUND_PLAY)(app3->game->sound, 2);
          }
          self_wrench = prop;
          if (STRCMP(VCALL(self_wrench, ENTITY_GET_NAME)(self_wrench), "wrench_1") == 0) {
            SendEntityEvent(GetApp()->game->dispatcher, (Entity *)prop, (Entity *)prop->player_view, 0, 31, NULL);
            prop->unknown_20c = 0;
            prop->unknown_208 = 1;
            prop->is_solid = 0;
            PickupMessages_Add(GetApp()->game->level->messages, "Wrench", 1);
          update_lever:;
            animated_model = prop->animated_model;
            if (animated_model != NULL && (prop->prop_kind == 40 || prop->prop_kind == 41)) {
              AnimatedModel_SetKeyEventValue(animated_model, 1, prop->unknown_27c, 0);
              VCALL(prop->animated_model, MODEL_UPDATE)(prop->animated_model, 0, 1);
            }
            return 0;
          }
          prop_kind = *(signed char *)&prop->prop_kind;
          trigger_name = prop->trigger_name;
          if (prop_kind != 22) {
            if (prop_kind <= 22) {
              switch (prop_kind - 2) {
              default:
                break;
              case 8:
                prop->is_solid = 0;
                break;
              case 7:
                if (GetApp()->game->level_number == 4) {
                  self_send = prop;
                  if (STRCMP(VCALL(self_send, ENTITY_GET_NAME)(self_send), "Prop_Pnemo_Tubes_1") == 0) {
                    first_trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_20");
                    second_trigger = (SecondTrigger *)Game_FindEntityByName(GetApp()->game, "zTRIGGER_23");
                    if (first_trigger != NULL && second_trigger->unknown_74 == 0) {
                      SendEntityEvent(GetApp()->game->dispatcher, (Entity *)prop, first_trigger, 0, 38, NULL);
                      STRCPY(hint_text, empty_text2);
                    }
                  } else {
                    self_collect = prop;
                    if (STRCMP(VCALL(self_collect, ENTITY_GET_NAME)(self_collect), "Prop_Pnemo_Tubes_2") == 0) {
                      collect_trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_25");
                      if (collect_trigger != NULL) {
                        SendEntityEvent(GetApp()->game->dispatcher, (Entity *)prop, collect_trigger, 0, 38, NULL);
                        STRCPY(hint_text, empty_text2);
                      }
                    }
                  }
                }
              case 1:
              case 2:
              case 3:
              case 4:
              case 5:
              case 6:
              case 9:
              case 10:
              case 11:
                break;
              case 0:
                Loot_Collect((Loot *)prop, 1);
                break;
              }
            } else if (prop_kind != 39) {
              if (prop_kind <= 39) {
                switch (prop_kind) {
                case 30:
                  spinning_model = prop->model;
                  self_spin_a = prop;
                  VCALL(self_spin_a, ENTITY_GET_POSITION)(&other_vector, self_spin_a);
                  spin_z = other_vector.z + 0x10000;
                  self_spin_b = prop;
                  VCALL(self_spin_b, ENTITY_GET_POSITION)(&temp_vector, self_spin_b);
                  spin_y = temp_vector.y;
                  self_spin_c = prop;
                  VCALL(self_spin_c, ENTITY_GET_POSITION)(&position, self_spin_c);
                  VCALL(spinning_model, MODEL_SET_SCALE)(spinning_model, position.x, spin_y, spin_z);
                  break;
                case 25:
                  note_id = 0;
                  GetApp()->game->level->hud->dialogue_id = prop->unknown_288;
                  app4 = GetApp();
                  switch (app4->game->level_number) {
                  default:
                    break;
                  case 0:
                  case 1:
                    level_note = *(unsigned short *)&GetApp()->game->level->hud->dialogue_id;
                    note_id = level_note & 255;
                    break;
                  case 2:
                  case 3:
                    level_note = *(unsigned short *)&GetApp()->game->level->hud->dialogue_id + 2;
                    note_id = level_note & 255;
                    break;
                  case 4:
                  case 5:
                    level_note = *(unsigned short *)&GetApp()->game->level->hud->dialogue_id + 9;
                    note_id = level_note & 255;
                    break;
                  case 6:
                    level_note = *(unsigned short *)&GetApp()->game->level->hud->dialogue_id + 16;
                    note_id = level_note & 255;
                    break;
                  }
                  note_index = 0;
                  is_known = 0;
                  while (GetApp()->game->audio_diary_count > note_index) {
                    next_note = (short)(note_index + 1);
                    if (*(short *)((int)GetApp()->game->level->pause_menu + note_index * 2 + 0x105c8) != note_id) {
                      note_index = next_note;
                      continue;
                    }
                    note_index = next_note;
                    is_known = 1;
                  }
                  if (is_known == 0) {
                    app5 = GetApp();
                    app5->game->audio_diary_count = *(unsigned short *)&app5->game->audio_diary_count + 1;
                    pause_menu = GetApp()->game->level->pause_menu;
                    *(short *)((int)pause_menu + GetApp()->game->audio_diary_count * 2 + 0x105c8) = note_id;
                  }
                  helpers4 = GET_HELPER();
                  if (GetApp()->game->level->hud->dialogue_id < 100) {
                    ammo_item = helpers4->GetAppInstance()->game->level->hud->dialogue_id;
                    Hud_QueueDiary(GetApp()->game->level->hud, ammo_item);
                    GetApp()->game->level->hud->has_waiting_diary = 1;
                  } else {
                    Hud_ShowDiary(helpers4->GetAppInstance()->game->level->hud);
                  }
                  Loot_Collect((Loot *)prop, 1);
                  break;
                }
              } else if (prop_kind == 40) {
                if (GetApp()->game->level->unknown_154 != 0) {
                  self_lever = prop;
                  if (STRCMP(VCALL(self_lever, ENTITY_GET_NAME)(self_lever), "Prop_lever_2") == 0) {
                    return 0;
                  }
                }
                target = Game_FindEntityByName(GetApp()->game, trigger_name);
                prop->unknown_27c = 0;
                AnimatedModel_ResumeAnimation(prop->animated_model, 1, 0);
                AnimatedModel_GetCurrentFrame(prop->animated_model, 1, 0);
                AnimatedModel_SetKeyEventValue(prop->animated_model, 1, prop->unknown_27c, 0);
                AnimatedModel_GetCurrentFrame(prop->animated_model, 1, 0);
                AnimatedModel_PauseAnimation(prop->animated_model, 1, 0);
                AnimatedModel_GetCurrentFrame(prop->animated_model, 1, 0);
                prop->unknown_208 = 1;
                GetApp();
                if (GetApp()->game->level_number != 2) {
                  GetApp();
                  if (GetApp()->game->level_number != 3) {
                    prop->is_hidden = 0;
                    if (target != NULL) {
                      app6 = GetApp();
                      SendEntityEvent(app6->game->dispatcher, (Entity *)prop, target, 0, 38, NULL);
                    }
                    goto fire_target;
                  }
                }
                if (GetApp()->game->level->unknown_154 != 0) {
                  prop->is_hidden = 0;
                  trigger_eight = Game_FindEntityByName(GetApp()->game, "zTRIGGER_8");
                  if (trigger_eight != NULL) {
                    SendEntityEvent(GetApp()->game->dispatcher, (Entity *)prop, trigger_eight, 0, 38, NULL);
                  }
                  target = Game_FindEntityByName(GetApp()->game, "zTRIGGER_10");
                  if (target != NULL) {
                    app6 = GetApp();
                    SendEntityEvent(app6->game->dispatcher, (Entity *)prop, target, 0, 38, NULL);
                  }
                } else if (GetApp()->game->level->unknown_154 == 0) {
                  prop->is_hidden = 0;
                  if (target != NULL) {
                    app6 = GetApp();
                    SendEntityEvent(app6->game->dispatcher, (Entity *)prop, target, 0, 38, NULL);
                  }
                }
              }
            }
          }
        fire_target:;
          if (STRCMP(trigger_name, "none") != 0 && STRCMP(trigger_name, "undefined") != 0) {
            linked_target = Game_FindEntityByName(GetApp()->game, trigger_name);
            if (linked_target != NULL) {
              SendEntityEvent(GetApp()->game->dispatcher, (Entity *)prop, linked_target, 0, 38, NULL);
            }
          }
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)prop, (Entity *)prop->player_view, 0, 8, NULL);
          goto update_lever;
        }
        if (prop->is_in_reach != 0) {
          is_usable = prop->is_usable;
          if (is_usable != 0) {
            SendEntityEvent(GetApp()->game->dispatcher, (Entity *)prop, (Entity *)prop->player_view, 0, 51, NULL);
            GetApp()->game->level->unknown_128 = 1;
          }
        }
        goto update_lever;
      }
      if (prop->is_flying != 0) {
        Prop_Fly(prop);
        if (prop->is_flying != 0) {
          prop->model->angle_y = 0x280000;
          rotation_x = (int *)&prop->model->angle_x;
          *rotation_x += 0xa0000;
          rotation_z = (int *)&prop->model->angle_z;
          *rotation_z += 0x140000;
        }
        VCALL(prop->model, MODEL_UPDATE)(prop->model, 0, 1);
        return 0;
      }
      if (prop->swing_state != 0) {
        if (AT(unsigned char, AT(int, AT(int, prop->player_view, 448), 8), 184) != 8) {
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)prop, (Entity *)prop, 0, 22, NULL);
        }
        Camera_GetViewPosition(&temp_vector, GetApp()->game->level->camera);
        Vec3_Copy(&position, &temp_vector);
        prop->is_moving = 0;
        player = prop->player_view;
        if (prop->prop_kind == 12 || prop->prop_kind == 23) {
          Entity_GetFacing(&temp_vector, (Entity *)player);
          position.x += ((temp_vector.x >> 6) * 16384 >> 10) * 64;
          Entity_GetFacing(&temp_vector, (Entity *)prop->player_view);
          position.y += ((temp_vector.y >> 6) * 16384 >> 10) * 64;
          Entity_GetFacing(&temp_vector, (Entity *)prop->player_view);
          forward_z = (temp_vector.z >> 6) * 16384;
        } else {
          Entity_GetFacing(&temp_vector, (Entity *)player);
          position.x += (11264 * (temp_vector.x >> 6) >> 10) * 64;
          Entity_GetFacing(&temp_vector, (Entity *)prop->player_view);
          position.y += (11264 * (temp_vector.y >> 6) >> 10) * 64;
          Entity_GetFacing(&temp_vector, (Entity *)prop->player_view);
          forward_z = 11264 * (temp_vector.z >> 6);
        }
        position.z += (forward_z >> 10) * 64;
        Entity_SetPosition((EntityPosition *)prop, &position);
        Entity_GetFacing(&temp_vector, (Entity *)prop->player_view);
        Vec3_Copy(&prop->flight_direction, &temp_vector);
        Vec3_Copy(&prop->throw_start, &position);
        prop->model->angle_y = 0x280000;
        held_rotation_x = (int *)&prop->model->angle_x;
        *held_rotation_x += 0xa0000;
        held_rotation_z = (int *)&prop->model->angle_z;
        *held_rotation_z += 0x140000;
        VCALL(prop->model, MODEL_UPDATE)(prop->model, 0, 1);
      }
      goto finish_update;
    }
  }
  return 0;
}

void Prop_UpdateFloorHeight(void) {}

Quad *Prop_Destroy(Prop *prop, int free_memory) {
  Quad *result;

  prop->methods = (int)Prop_methods;
  if (prop->model != NULL) {
    VCALL(prop->model, MODEL_DESTROY)(prop->model, 1);
    prop->model = NULL;
  }
  if (prop->effect_model != NULL) {
    VCALL(prop->effect_model, MODEL_DESTROY)(prop->effect_model, 1);
    prop->effect_model = NULL;
  }
  if (prop->animated_model != NULL) {
    VCALL(prop->animated_model, MODEL_DESTROY)(prop->animated_model, 1);
    prop->animated_model = NULL;
  }
  result = EntityBase_Destroy((EntityBase *)prop, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)prop);
  }
  return result;
}

PointMarker *PointMarker_Create(PointMarker *marker, Vec3 *position) {
  int x;
  int y;
  int z;

  x = position->x;
  y = position->y;
  z = position->z;
  if (marker == NULL) {
    marker = (PointMarker *)operator_new(348);
    if (marker == NULL) {
      marker = NULL;
      return marker;
    }
  }
  EntityBase_Create((EntityBase *)marker, "point");
  marker->methods = (int)PointMarker_methods;
  marker->position = (Vec3 *)&marker->x;
  marker->right = (int)marker + 332;
  marker->radius = 0x90000;
  marker->x = x;
  marker->height = y;
  marker->z = z;
  marker->facing = (int)marker + 332;
  Entity_SetType((EntityView5 *)marker, 3);
  return marker;
}

int PointMarker_HandleMessage(PointMarker *marker, EntityMessage *message) {
  MessageData *data;
  int new_height;

  if (*(unsigned char *)&message->kind == 1) {
    data = message->data;
    new_height = data->contact_point.y + 0x10000;
  } else {
    if (*(unsigned char *)&message->kind != 3) {
      return 0;
    }
    new_height = marker->floor_height;
  }
  marker->height = new_height;
  return 0;
}

int PointMarker_Render(PointMarker *marker) {
  Vec3 box_min;
  Vec3 box_max;
  int x;
  int y;
  int z;
  CollisionWorld *collision;

  x = marker->position->x;
  y = marker->position->y;
  z = marker->position->z;
  collision = GetApp()->game->level->collision;
  box_min.x = x - 0x10000;
  box_min.y = y - 0x10000;
  box_min.z = z - 0x10000;
  box_max.x = x + 0x10000;
  box_max.y = y + 0x10000;
  box_max.z = z + 0x10000;
  CollisionWorld_DrawDebugShape(collision, &box_min, &box_max);
  return 0;
}

int PointMarker_Reset(void) { return 0; }

int PointMarker_Update(PointMarker *marker) {
  PointMarker *self_marker;

  marker->is_active = 1;
  self_marker = marker;
  VCALL(self_marker, 16)(self_marker);
  return 0;
}

void PointMarker_UpdateFloorHeight(PointMarker *marker) { marker->floor_height = marker->height - 0x30000; }

Quad *PointMarker_Destroy(PointMarker *marker, int free_memory) {
  Quad *result;

  marker->methods = (int)PointMarker_methods;
  result = EntityBase_Destroy((EntityBase *)marker, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)marker);
  }
  return result;
}

// Moves an object along a fixed path in step with its animation.
void ScriptedModel_FollowFallPath(Entity *object) {
  int offset_x;
  int offset_y;
  int offset_z;

  if (AnimatedModel_GetAnimationSlot(object->model) != 10) {
    return;
  }
  switch (AnimatedModel_GetCurrentFrame(object->model, 1, 0) - 1) {
  default:
    return;
  case 1:
    offset_x = 0;
    offset_y = 0;
    offset_z = 0;
    break;
  case 2:
    offset_x = 27983;
    offset_y = -60601;
    offset_z = -23704;
    break;
  case 3:
    offset_x = 7696;
    offset_y = -34046;
    offset_z = -143640;
    break;
  case 4:
    offset_x = -48744;
    offset_y = 0x11fd0;
    offset_z = -315971;
    break;
  case 5:
    offset_x = -109480;
    offset_y = 0x3dfbf;
    offset_z = -555119;
    break;
  case 6:
    offset_x = -174396;
    offset_y = 0x464bc;
    offset_z = -839507;
    break;
  case 7:
    offset_x = -224173;
    offset_y = 0x2fb81;
    offset_z = -1126026;
    break;
  case 8:
    offset_x = -183244;
    offset_y = 0x17877;
    offset_z = -1375836;
    break;
  case 9:
    offset_x = -130853;
    offset_y = 32429;
    offset_z = -1534727;
    break;
  case 10:
    offset_x = -119750;
    offset_y = 2142;
    offset_z = -1579146;
    break;
  case 11:
    offset_x = -112848;
    offset_y = 6152;
    offset_z = -1548789;
    break;
  case 12:
    offset_x = -113109;
    offset_y = 48406;
    offset_z = -1499895;
    break;
  case 13:
    offset_x = -169639;
    offset_y = 0x12836;
    offset_z = -1447266;
    break;
  case 14:
    offset_x = -230719;
    offset_y = 0x15b22;
    offset_z = -1382711;
    break;
  case 15:
    offset_x = -257252;
    offset_y = 0x15a55;
    offset_z = -1325418;
    break;
  case 16:
    offset_x = -234841;
    offset_y = 59836;
    offset_z = -1284216;
    break;
  case 17:
    offset_x = -207319;
    offset_y = 38493;
    offset_z = -1234854;
    break;
  case 18:
    offset_x = -190739;
    offset_y = 3242;
    offset_z = -1167782;
    break;
  case 19:
    offset_x = -193875;
    offset_y = -1834;
    offset_z = -1122055;
    break;
  case 20:
    offset_x = -209868;
    offset_y = -239;
    offset_z = -1093837;
    break;
  case 0:
    return;
  }
  ScriptedModel_SetOffset(object, offset_x, offset_y, offset_z);
}

void ScriptedModel_SetOffset(Entity *object, int offset_x, int offset_y, int offset_z) {
  Vec3 offset;
  Vec3 position;

  offset.z = -offset_y;
  offset.x = offset_x;
  offset.y = offset_z;
  Vec3_Add(&position, object->position, &offset);
  Vec3_Copy(object->position, &position);
}
