// Things that lie around in a level and can be moved or broken.

#include "bioshock.h"

Prop::Prop(char *name, int is_static) : PropBase(name) {
  int basis;

  unknown_18c = 0;
  basis = (int)this + 384;
  player = (Player *)GetApp()->game->FindEntityByName("player");
  radius = 0xa0000;
  is_in_use = 0;
  is_collected = 0;
  unknown_1a0 = 0;
  unknown_198 = 0;
  is_active = 1;
  has_glow = 1 - is_static;
  unknown_19c = 0;
  is_in_reach.x = 0;
  is_in_reach.z = 0;
  spin_frame = 0;
  timer = 0;
  facing = (Vec3 *)basis;
  right = (Vec3 *)basis;
}

void Prop::BounceOffSurface(RayHit *hit, Vec3 *position, int unused_mode) {
  Vec3 side_axis;
  Vec3 surface_normal;
  Vec3 reflected;
  Vec3 cross;
  int normal_x;
  int new_z;

  has_bounced = 1;
  is_flying = 1;
  SetPosition(&previous_position_2);
  normal_x = hit->normal.x;
  if ((int)flight_direction.Dot(&hit->normal) > 0) {
    surface_normal.x = -normal_x;
    surface_normal.y = -hit->normal.y;
    surface_normal.z = -hit->normal.z;
    cross.Cross(&flight_direction, &surface_normal);
    side_axis.Copy2(&cross);
    cross.Cross(&side_axis, &flight_direction);
    reflected.Copy2(&cross);
    if ((int)flight_direction.Dot(&reflected) > 0) {
    flip_direction:;
      flight_direction.x = -reflected.x;
      flight_direction.y = -reflected.y;
      new_z = -reflected.z;
    } else {
    keep_direction:;
      flight_direction.x = reflected.x;
      flight_direction.y = reflected.y;
      new_z = reflected.z;
    }
  } else {
    surface_normal.x = normal_x;
    surface_normal.y = hit->normal.y;
    surface_normal.z = hit->normal.z;
    cross.Cross(&flight_direction, &surface_normal);
    side_axis.Copy2(&cross);
    cross.Cross(&side_axis, &flight_direction);
    reflected.Copy2(&cross);
    if ((int)flight_direction.Dot(&reflected) > 0) {
      goto flip_direction;
    }
    goto keep_direction;
  }
  flight_direction.z = new_z;
}

// Moves a thrown object, bouncing it off walls and hurting whatever it hits.
void Prop::Fly() {
  Vec3 position;
  Vec3 target_position;
  Motion *motion;
  int direction_x;
  int start_x;
  int step_length;
  RayHit *hit;
  int floor_y;
  PlayerPosition *player_position;
  int new_y;
  int events;
  App *app;
  Entity *target;
  unsigned char target_type;
  RecordTable *first_effects;
  RecordTable *effects;
  int damage;
  unsigned int splicer_index;
  int events_damage;

  motion = (Motion *)&this->position;
  motion->offset_3.Copy2(motion->offset);
  position.Copy2(&motion->offset_3);
  direction_x = flight_direction.x;
  start_x = position.x;
  if (has_bounced == 0) {
    step_length = 15360;
  } else {
    step_length = 3072;
  }
  position.x = start_x + ((direction_x >> 6) * step_length >> 10) * 64;
  position.y += ((flight_direction.y >> 6) * step_length >> 10) * 64;
  position.z += ((flight_direction.z >> 6) * step_length >> 10) * 64;
  if ((int)GetApp()->game->level->collision->tree->GetDistance(&position, &throw_start) >= 0x690000 ||
      has_bounced != 0) {
    position.y -= 0x30000;
  }
  SetPosition(&position);
  hit = GetApp()->game->level->collision->tree->TraceShot(&motion->offset_3, this->position, player, 0);
  if (hit->kind == 1) {
    if (AbsInt(hit->normal.x) < hit->normal.y && AbsInt(hit->normal.z) < hit->normal.y) {
      has_bounced = 0;
      is_flying = 0;
      SetPosition(&motion->offset_3);
      if (AbsInt(previous_position_2.y - unknown_248.y) <= 0x30000) {
        floor_y = unknown_248.y;
        this->position->y = floor_y;
      }
      GetApp()->game->level->collision->UpdateEntitySector(this);
      switch (prop_kind) {
      case 19:
        model->SetRotation(0, 0x5a0000, 0);
        break;
      case 12:
        model->SetRotation(0, 0x5a0000, 0);
        break;
      }
    } else {
      BounceOffSurface(hit, &position, 3);
    }
  } else {
    if (hit->kind != 2) {
      return;
    }
    GET_POSITION(hit->entity, &target_position);
    position.Copy2(&target_position);
    position.x -= ((flight_direction.x >> 6) * 2048 >> 10) * 64;
    position.z -= ((flight_direction.z >> 6) * 2048 >> 10) * 64;
    if (AbsInt(position.y - player->position->y) <= 0x20000) {
      player_position = (PlayerPosition *)player->position;
      position.y = player_position->unknown_4;
    }
    has_bounced = 0;
    is_flying = 0;
    if (hit->entity->type == 26) {
      new_y = position.y - 0x30000;
      position.y = new_y;
    } else if (hit->entity->type == 23) {
      new_y = position.y - 0x50000;
      position.y = new_y;
    }
    SetPosition(&position);
    if (hit->entity->type == 4 || hit->entity->type == 5 || hit->entity->type == 30) {
      events = (int)GetApp()->game->dispatcher;
      target_position.x = 0;
      SendEntityEvent(events, this, this, 0, 22, (char *)target_position.x);
    }
    switch (prop_kind) {
    case 19:
      model->SetRotation(0, 0x5a0000, 0);
      break;
    case 12:
      model->SetRotation(0, 0x5a0000, 0);
      break;
    }
    GetApp()->game->level->collision->UpdateEntitySector(this);
    app = GetApp();
    app->game->sound->Play(48);
    target = hit->entity;
    target_type = *(signed char *)&target->type;
    if ((unsigned int)(target_type - 2) < 5 && target->is_active_2 != 0) {
      switch (target_type) {
      case 6:
        hit_damage = AT(unsigned char, GetApp()->game->level->values, 103);
        first_effects = GetApp()->game->level->effects;
        GET_POSITION(hit->entity, &target_position);
        first_effects->Add(9, &target_position, 2, NULL);
        break;
      case 2:
        damage = AT(unsigned char, GetApp()->game->level->values, 82);
        hit_damage = damage;
        break;
      case 4:
        hit_damage = AT(unsigned char, GetApp()->game->level->values, 124);
        effects = GetApp()->game->level->effects;
        GET_POSITION(hit->entity, &target_position);
        effects->Add(9, &target_position, 2, NULL);
        BounceOffSurface(hit, &position, 3);
        break;
      case 5:
        hit_damage = AT(unsigned char, GetApp()->game->level->values, 145);
        effects = GetApp()->game->level->effects;
        GET_POSITION(hit->entity, &target_position);
        effects->Add(9, &target_position, 2, NULL);
        BounceOffSurface(hit, &position, 3);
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
          hit_damage = damage;
          break;
        case 1:
          damage = AT(unsigned char, GetApp()->game->level->values, 187);
          hit_damage = damage;
          break;
        case 4:
          damage = AT(unsigned char, GetApp()->game->level->values, 19);
          hit_damage = damage;
          break;
        case 6:
          damage = AT(unsigned char, GetApp()->game->level->values, 40);
          hit_damage = damage;
          break;
        case 5:
          damage = AT(unsigned char, GetApp()->game->level->values, 61);
          hit_damage = damage;
        case 2:
        case 3:
          break;
        }
      }
    }
    events_damage = (int)GetApp()->game->dispatcher;
    target_position.x = (int)&hit_damage;
    SendEntityEvent(events_damage, player, hit->entity, 0, 17, (char *)target_position.x);
  }
}

int Prop::HandleMessage(EntityMessage *message, int) {
  Vec3 direction;
  unsigned char message_kind;
  SwingState *swing_state;
  UseState *use_state;

  message_kind = message->kind;
  if (message_kind == 30) {
    is_active_2 = 1;
    is_in_use = 1;
  } else if (message_kind <= 30) {
    if (message_kind == 20) {
      this->swing_state = 1;
    } else {
      switch (message_kind) {
      case 22:
        swing_state = (SwingState *)&this->swing_state;
        swing_state->unknown_0 = 0;
        swing_state->unknown_8 = 1;
      default:
        break;
      case 21:
        is_flying = 1;
        Entity_GetFacing(&direction, message->sender);
        offset.Copy2(&direction);
        this->swing_state = 0;
        break;
      }
    }
  } else if (message_kind == 58) {
    this->use_state = 1;
    chosen = 0;
    unknown_214 = 0;
  } else if (message_kind == 59) {
    use_state = (UseState *)&this->use_state;
    use_state->unknown_0 = 0;
    use_state->unknown_4 = 1;
  }
  return 1;
}

void Entity::PropLoadGlowModel(char *file_name, int scale) {
  Model *new_model;
  Model *glow_model;
  int fixed_scale;

  new_model = (AnimatedModel *)new Model(GetApp()->game->engine);
  AT(AnimatedModel *, this, 632) = (AnimatedModel *)new_model;
  Model_Load((ModelView *)new_model, file_name);
  AT(AnimatedModel *, this, 632)->SetScale(0, 0, 0);
  AT(AnimatedModel *, this, 632)->SetRotation(0, 0, 0);
  glow_model = AT(AnimatedModel *, this, 632);
  fixed_scale = scale * 0x10000;
  glow_model->scale_x = (int)(char *)fixed_scale;
  glow_model->scale_y = (int)(char *)fixed_scale;
  glow_model->scale_z = (int)(char *)fixed_scale;
}

// Gives each thing lying in the level its model, its name and the prompt shown next to it.
int Entity::PropLoadModel() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int animation_text[2];
    int animation_name;
  } together;
  auto &animation_text = together.animation_text;
  auto &animation_name = together.animation_name;
#else
  int animation_name;
  int animation_text[2];
#endif
  char *animation_chars;
  int scene_text[3];
  char unknown_name[12];
  int position;
  int result;
  unsigned char prop_type;
  BrewHelpers *helpers;
  Model *wrench_model;
  Model *model;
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
  Model *revolver_model;
  Model *launcher_model;
  Model *machine_gun_model;
  Model *shotgun_model;
  char *file_name;
  Model *blast_model;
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
  Model *glow_model;
  Entity *prop_object;
  Entity *tube_object;
  Entity *other_tube_object;
  Entity *smuggler_lever;
  Entity *medical_lever;
  Entity *medical_lever_2;
  Entity *unknown_prop;
  Model *glow_object;

  AT(int, this, 644) = 0;
  AT(AnimatedModel *, this, 624) = (AnimatedModel *)new Model(GetApp()->game->engine);
  STRCPY(((char *)((int)this + 704)), empty_text2);
  STRCPY(((char *)((int)this + 804)), empty_text2);
  prop_object = this;
  position = (int)this + 596;
  if (STRCMP(VCALL(prop_object, ENTITY_GET_NAME)(prop_object), "Electrobolt_1") == 0) {
    Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "liquor_bottle.m3d");
    VCALL(AT(AnimatedModel *, this, 624), MODEL_SET_SCALE)(AT(AnimatedModel *, this, 624), 0, 0, 0);
    result = VCALL(AT(AnimatedModel *, this, 624), MODEL_SET_ROTATION)(AT(AnimatedModel *, this, 624), 0, 0, 0);
    this->position = (Vec3 *)position;
    return result;
  }
  prop_type = AT(signed char, this, 380);
  if (prop_type != 27) {
    if (prop_type <= 27) {
      switch (prop_type - 2) {
      default:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "first_aid_kit.m3d");
        unknown_prop = this;
        SPRINTF(unknown_name, "Unknown %s", VCALL(unknown_prop, ENTITY_GET_NAME)(unknown_prop));
        STRCPY(((char *)((int)this + 704)), unknown_name);
        break;
      case 0:
        model = AT(AnimatedModel *, this, 624);
        file_name = "liquor_bottle.m3d";
        Model_Load((ModelView *)model, file_name);
        break;
      case 16:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "wrench.m3d");
        wrench_model = AT(AnimatedModel *, this, 624);
        wrench_model->scale_x = (int)(char *)0x20000;
        wrench_model->scale_y = (int)(char *)0x20000;
        wrench_model->scale_z = (int)(char *)0x20000;
        PropLoadGlowModel("wrench_glow.m3d", 2);
        STRCPY(((char *)((int)this + 704)), "Wrench");
        STRCPY(((char *)((int)this + 804)), "Pick Up (0)");
        break;
      case 1:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "first_aid_kit.m3d");
        STRCPY(((char *)((int)this + 704)), "First Aid Kit");
        STRCPY(((char *)((int)this + 804)), "Pick Up (0)");
        break;
      case 3:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "dollar_bills.m3d");
        STRCPY(((char *)((int)this + 704)), "Dollars");
        STRCPY(((char *)((int)this + 804)), "Pick Up (0)");
        break;
      case 4:
        model = AT(AnimatedModel *, this, 624);
        file_name = "door.m3d";
        Model_Load((ModelView *)model, file_name);
        break;
      case 5:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "eve_hypo_syringes.m3d");
        STRCPY(((char *)((int)this + 704)), "EVE Hypo");
        STRCPY(((char *)((int)this + 804)), "Pick Up (0)");
        break;
      case 6:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "pep_bar.m3d");
        STRCPY(((char *)((int)this + 704)), "Pep Bar");
        STRCPY(((char *)((int)this + 804)), "Eat (0)");
        break;
      case 8:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "short_wave_radio.m3d");
        PropLoadGlowModel("short_wave_radio_glow.m3d", 1);
        STRCPY(((char *)((int)this + 704)), "Short Wave Radio");
        STRCPY(((char *)((int)this + 804)), "Pick Up (0)");
        break;
      case 11:
        model = AT(AnimatedModel *, this, 624);
        file_name = "vita_chamber.m3d";
        Model_Load((ModelView *)model, file_name);
        break;
      case 23:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "audio_diary.m3d");
        PropLoadGlowModel("audio_diary_glow.m3d", 1);
        STRCPY(((char *)((int)this + 704)), "Audio Diary");
        STRCPY(((char *)((int)this + 804)), "Pick Up (0)");
        break;
      case 19:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "coffee_flask.m3d");
        STRCPY(((char *)((int)this + 704)), "Coffee Flask");
        STRCPY(((char *)((int)this + 804)), "Drink (0)");
        break;
      case 9:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "storage_crate.m3d");
        STRCPY(((char *)((int)this + 704)), "Storage Crate");
        STRCPY(((char *)((int)this + 704)), "Storage Crate");
        STRCPY(((char *)((int)this + 804)), "Search (0)");
      mark_crate:;
        AT(int, this, 644) = 1;
        is_active = 0;
        break;
      case 10:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "trash_can.m3d");
        STRCPY(((char *)((int)this + 704)), "Trash Can");
        STRCPY(((char *)((int)this + 804)), "Search (0)");
      mark_searchable:;
        AT(int, this, 644) = 1;
        break;
      case 17:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "cash_register.m3d");
        STRCPY(((char *)((int)this + 704)), "Cash Register");
        STRCPY(((char *)((int)this + 804)), "Search (0)");
        goto mark_searchable;
      case 20:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "safe.m3d");
        STRCPY(((char *)((int)this + 704)), "SAFE");
        helpers = (BrewHelpers *)GET_HELPER();
        if (AT(int, this, 656) == 0) {
          helpers->strcpy(((char *)((int)this + 804)), "Hack (0)");
        } else {
          helpers->strcpy(((char *)((int)this + 804)), "Search (0)");
        }
        goto mark_searchable;
      case 7:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "pneumo_tubes.m3d");
        PropLoadGlowModel("pneumo_tubes_glow.m3d", 1);
        STRCPY(((char *)((int)this + 704)), "Pneumo Tube");
        STRCPY(((char *)((int)this + 804)), "Search (0)");
        AT(int, this, 644) = 1;
        if (GetApp()->game->level_number != 4) {
          break;
        }
        tube_object = this;
        if (STRCMP(VCALL(tube_object, 24)(tube_object), "Prop_Pnemo_Tubes_1") == 0) {
          STRCPY(((char *)((int)this + 804)), empty_text2);
        } else {
          other_tube_object = this;
          if (STRCMP(VCALL(other_tube_object, 24)(other_tube_object), "Prop_Pnemo_Tubes_2") == 0) {
            helpers2 = (BrewHelpers *)GET_HELPER();
            copy_string = helpers2->strcpy;
            copy_string(((char *)((int)this + 804)), "Collect Weapon (0)");
          }
        }
        break;
      case 21:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "teddy_bear.m3d");
        PropLoadGlowModel("teddy_bear_glow.m3d", 1);
        STRCPY(((char *)((int)this + 704)), "Teddy Bear");
        STRCPY(((char *)((int)this + 804)), "Search (0)");
        AT(int, this, 644) = 1;
        AT(int, this, 668) = 0;
        break;
      case 12:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "smugglers_crate.m3d");
        STRCPY(((char *)((int)this + 704)), "Smuggler's Crate");
        STRCPY(((char *)((int)this + 804)), "Search (0)");
        goto mark_crate;
      case 24:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "bandages.m3d");
        STRCPY(((char *)((int)this + 704)), "Bandages");
        STRCPY(((char *)((int)this + 804)), "Pick Up (0)");
      case 2:
        break;
      case 13:
      case 14:
      case 15:
      case 18:
      case 22:
        Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "first_aid_kit.m3d");
        unknown_prop = this;
        SPRINTF(unknown_name, "Unknown %s", VCALL(unknown_prop, ENTITY_GET_NAME)(unknown_prop));
        STRCPY(((char *)((int)this + 704)), unknown_name);
        break;
      }
    } else if (prop_type != 42) {
      if (prop_type <= 42) {
        switch (prop_type - 28) {
        default:
          Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "first_aid_kit.m3d");
          unknown_prop = this;
          SPRINTF(unknown_name, "Unknown %s", VCALL(unknown_prop, ENTITY_GET_NAME)(unknown_prop));
          STRCPY(((char *)((int)this + 704)), unknown_name);
          break;
        case 8:
          Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "oo_buck.m3d");
          STRCPY(((char *)((int)this + 704)), "00 Buck");
          STRCPY(((char *)((int)this + 804)), "Pick Up (0)");
          break;
        case 3:
          Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "revolver.m3d");
          revolver_model = AT(AnimatedModel *, this, 624);
          revolver_model->scale_x = (int)(char *)0x10000;
          revolver_model->scale_y = (int)(char *)0x10000;
          revolver_model->scale_z = (int)(char *)0x10000;
          STRCPY(((char *)((int)this + 704)), "Revolver");
          STRCPY(((char *)((int)this + 804)), "Pick Up (0)");
          PropLoadGlowModel("revolver_glow.m3d", 2);
          break;
        case 1:
          Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "machinegun.m3d");
          machine_gun_model = AT(AnimatedModel *, this, 624);
          machine_gun_model->scale_x = (int)(char *)0x20000;
          machine_gun_model->scale_y = (int)(char *)0x20000;
          machine_gun_model->scale_z = (int)(char *)0x20000;
          PropLoadGlowModel("machinegun_glow.m3d", 2);
          STRCPY(((char *)((int)this + 704)), "Machine Gun");
          STRCPY(((char *)((int)this + 804)), "Pick Up (0)");
          break;
        case 4:
          Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "machine _gun_rounds.m3d");
          STRCPY(((char *)((int)this + 704)), "Machinegun Rounds");
          STRCPY(((char *)((int)this + 804)), "Pick Up (0)");
          break;
        case 5:
          Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "pistol_gun_rounds.m3d");
          STRCPY(((char *)((int)this + 704)), "Pistol Rounds");
          STRCPY(((char *)((int)this + 804)), "Pick Up (0)");
          break;
        case 0:
          Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "shotgun.m3d");
          shotgun_model = AT(AnimatedModel *, this, 624);
          shotgun_model->scale_x = (int)(char *)0x20000;
          shotgun_model->scale_y = (int)(char *)0x20000;
          shotgun_model->scale_z = (int)(char *)0x20000;
          PropLoadGlowModel("shot_gun_glow.m3d", 2);
          STRCPY(((char *)((int)this + 704)), "Shot Gun");
          STRCPY(((char *)((int)this + 804)), "Pick Up (0)");
          break;
        case 2:
          Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "grenadelauncher.m3d");
          launcher_model = AT(AnimatedModel *, this, 624);
          launcher_model->scale_x = (int)(char *)0x20000;
          launcher_model->scale_y = (int)(char *)0x20000;
          launcher_model->scale_z = (int)(char *)0x20000;
          PropLoadGlowModel("grenade_launcher_glow.m3d", 2);
          STRCPY(((char *)((int)this + 704)), "Grenade Launcher");
          STRCPY(((char *)((int)this + 804)), "Pick Up (0)");
          break;
        case 12:
          if (AT(AnimatedModel *, this, 624) != NULL) {
            VCALL(AT(AnimatedModel *, this, 624), MODEL_DESTROY)(AT(AnimatedModel *, this, 624), 1);
            AT(AnimatedModel *, this, 624) = NULL;
          }
          lever_model = new AnimatedModel(GetApp()->game->engine);
          AT(AnimatedModel *, this, 628) = lever_model;
          lever_model->Load("lever.m3d");
          VCALL(AT(AnimatedModel *, this, 628), MODEL_SET_SCALE)(AT(AnimatedModel *, this, 628), 0, 0, 0);
          VCALL(AT(AnimatedModel *, this, 628), MODEL_SET_ROTATION)(AT(AnimatedModel *, this, 628), 0, 0, 0);
          this->position = (Vec3 *)(int)&AT(AnimatedModel *, this, 628)->position;
          animation_name = 0;
          *animation_text = (int)"lever.a3d";
          animation_text[1] = 0;
          animation_chars = "lever.a3d";
          ((String *)&animation_name)->AssignLimited((ImageSource *)&animation_chars, 0);
          if (animation_text[1] != 0) {
            operator delete[]((void *)*animation_text);
          }
          AT(AnimatedModel *, this, 628)->AddAnimationName((String *)&animation_name);
          old_text2 = animation_name;
          FREE(old_text2);
          AT(AnimatedModel *, this, 628)->PlayAnimationSlot(0, 0);
          AT(unsigned char, this, 636) = 3;
          AT(AnimatedModel *, this, 628)->SetKeyEventValue(1, 1, 0);
          AT(AnimatedModel *, this, 628)->PauseAnimation(1, 0);
          PropLoadGlowModel("emergency_lever_glow.m3d", 2);
          app = GetApp();
          switch (app->game->level_number) {
          case 6:
            smuggler_lever = this;
            if (STRCMP(VCALL(smuggler_lever, 24)(smuggler_lever), "Prop_lever_1") == 0) {
              helpers3 = (BrewHelpers *)GET_HELPER();
              copy_lever_name = helpers3->strcpy;
              copy_lever_name(((char *)((int)this + 704)), "Lever");
            }
            break;
          case 2:
            medical_lever = this;
            if (STRCMP(VCALL(medical_lever, 24)(medical_lever), "Prop_lever_1") == 0) {
              STRCPY(((char *)((int)this + 704)), "Lever");
            } else {
              medical_lever_2 = this;
              if (STRCMP(VCALL(medical_lever_2, 24)(medical_lever_2), "Prop_lever_2") == 0) {
                helpers4 = (BrewHelpers *)GET_HELPER();
                copy_lever_name_2 = helpers4->strcpy;
                copy_lever_name_2(((char *)((int)this + 704)), "Lever");
              }
            }
            break;
          }
          break;
        case 13:
          if (AT(AnimatedModel *, this, 624) != NULL) {
            VCALL(AT(AnimatedModel *, this, 624), MODEL_DESTROY)(AT(AnimatedModel *, this, 624), 1);
            AT(AnimatedModel *, this, 624) = NULL;
          }
          corpse_model = new AnimatedModel(GetApp()->game->engine);
          AT(AnimatedModel *, this, 628) = corpse_model;
          corpse_model->Load("ladysmith_splicer_idle.m3d");
          *animation_text = 0x10000;
          animation_text[1] = 0;
          animation_name = 0;
          AT(AnimatedModel *, this, 628)->SetRight((Vec3 *)animation_text);
          *animation_text = 0;
          animation_text[1] = 0;
          animation_name = 0x10000;
          AT(AnimatedModel *, this, 628)->SetForward((Vec3 *)animation_text);
          *animation_text = 0;
          animation_text[1] = 0x10000;
          animation_name = 0;
          AT(AnimatedModel *, this, 628)->SetUp((Vec3 *)animation_text);
          VCALL(AT(AnimatedModel *, this, 628), MODEL_SET_SCALE)(AT(AnimatedModel *, this, 628), 0, 0, 0);
          VCALL(AT(AnimatedModel *, this, 628), MODEL_SET_ROTATION)(AT(AnimatedModel *, this, 628), 0, 0, 0);
          this->position = (Vec3 *)(int)&AT(AnimatedModel *, this, 628)->position;
          *animation_text = (int)"thuggish_splicer_die.a3d";
          animation_text[1] = 0;
          animation_chars = "thuggish_splicer_die.a3d";
          ((String *)&animation_name)->AssignLimited((ImageSource *)&animation_chars, 0);
          if (animation_text[1] != 0) {
            operator delete[]((void *)*animation_text);
          }
          AT(AnimatedModel *, this, 628)->AddAnimationName((String *)&animation_name);
          old_text = animation_name;
          FREE(old_text);
          AT(AnimatedModel *, this, 628)->PlayAnimationSlot(0, 0);
          AT(AnimatedModel *, this, 628)->SetKeyEventValue(1, 1, 0);
          AT(int, this, 644) = 1;
          STRCPY(((char *)((int)this + 804)), "Search (0)");
          STRCPY(((char *)((int)this + 704)), "Corpse");
          VCALL(AT(AnimatedModel *, this, 628), MODEL_UPDATE)(AT(AnimatedModel *, this, 628), 0, 1);
          is_dead = 1;
          break;
        case 11:
          Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "auto_hack_tool.m3d");
          STRCPY(((char *)((int)this + 704)), "Auto Hack Tool");
          STRCPY(((char *)((int)this + 804)), "Pick Up (0)");
          break;
        case 6:
        case 7:
        case 9:
        case 10:
          Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "first_aid_kit.m3d");
          unknown_prop = this;
          SPRINTF(unknown_name, "Unknown %s", VCALL(unknown_prop, ENTITY_GET_NAME)(unknown_prop));
          STRCPY(((char *)((int)this + 704)), unknown_name);
          break;
        }
      } else if (prop_type == 47) {
        model = AT(AnimatedModel *, this, 624);
        file_name = "submarine_rubble.m3d";
        Model_Load((ModelView *)model, file_name);
      } else if (prop_type <= 47) {
        if (prop_type != 43) {
          if (prop_type == 44) {
            model = AT(AnimatedModel *, this, 624);
            file_name = "door_alpha_square.m3d";
            Model_Load((ModelView *)model, file_name);
          } else if (prop_type == 45) {
            model = AT(AnimatedModel *, this, 624);
            file_name = "slit_cover.m3d";
            Model_Load((ModelView *)model, file_name);
          } else if (prop_type == 46) {
            if (AT(AnimatedModel *, this, 624) != NULL) {
              VCALL(AT(AnimatedModel *, this, 624), MODEL_DESTROY)(AT(AnimatedModel *, this, 624), 1);
              AT(AnimatedModel *, this, 624) = NULL;
            }
            blast_model = (AnimatedModel *)new Model(GetApp()->game->engine);
            AT(AnimatedModel *, this, 624) = (AnimatedModel *)blast_model;
            Model_Load((ModelView *)blast_model, "submarine_blast.m3d");
            submarine_model = new AnimatedModel(GetApp()->game->engine);
            AT(AnimatedModel *, this, 628) = submarine_model;
            submarine_model->Load("submarine_smugglers_hideout_cut_scene_02.m3d");
            VCALL(AT(AnimatedModel *, this, 628), MODEL_SET_SCALE)(AT(AnimatedModel *, this, 628), 0, 0, 0);
            VCALL(AT(AnimatedModel *, this, 628), MODEL_SET_ROTATION)(AT(AnimatedModel *, this, 628), 0, 0, 0);
            this->position = (Vec3 *)position;
            animation_name = 0;
            *animation_text = (int)"submarine_smugglers_hideout_cut_scene_02.a3d";
            animation_text[1] = 0;
            animation_chars = "submarine_smugglers_hideout_cut_scene_02.a3d";
            ((String *)&animation_name)->AssignLimited((ImageSource *)&animation_chars, 0);
            if (animation_text[1] != 0) {
              operator delete[]((void *)*animation_text);
            }
            AT(AnimatedModel *, this, 628)->AddAnimationName((String *)&animation_name);
            old_text3 = animation_name;
            FREE(old_text3);
            AT(AnimatedModel *, this, 628)->PlayAnimationSlot(0, 0);
            ((Vec3 *)&AT(AnimatedModel *, this, 624)->position)
                ->Copy2((Vec3 *)&AT(AnimatedModel *, this, 628)->position);
            AT(AnimatedModel *, this, 628)->SetKeyEventValue(1, 1, 0);
            AT(AnimatedModel *, this, 628)->PauseAnimation(1, 0);
            AT(int, this, 640) = 0;
            AT(AnimatedModel *, this, 624)->ToggleMeshFrames(4);
          } else {
            Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "first_aid_kit.m3d");
            unknown_prop = this;
            SPRINTF(unknown_name, "Unknown %s", VCALL(unknown_prop, ENTITY_GET_NAME)(unknown_prop));
            STRCPY(((char *)((int)this + 704)), unknown_name);
          }
        } else {
          Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "liquor_bottle.m3d");
          SPRINTF(unknown_name, table_56);
          STRCPY(((char *)((int)this + 704)), unknown_name);
          is_active = 0;
        }
      } else {
        switch (prop_type) {
        case 200:
          if (AT(AnimatedModel *, this, 624) != NULL) {
            VCALL(AT(AnimatedModel *, this, 624), MODEL_DESTROY)(AT(AnimatedModel *, this, 624), 1);
            AT(AnimatedModel *, this, 624) = NULL;
          }
          tube_model = new AnimatedModel(GetApp()->game->engine);
          AT(AnimatedModel *, this, 628) = tube_model;
          tube_model->Load("pueumo_tube_theatre_murder_cut_scene.m3d");
          VCALL(AT(AnimatedModel *, this, 628), MODEL_SET_SCALE)(AT(AnimatedModel *, this, 628), 0, 0, 0);
          VCALL(AT(AnimatedModel *, this, 628), MODEL_SET_ROTATION)(AT(AnimatedModel *, this, 628), 0, 0, 0);
          this->position = (Vec3 *)((int)this + 72);
          *animation_text = -8912896;
          animation_name = -4629520;
          animation_text[1] = 0x160d40;
          SetPosition((Vec3 *)animation_text);
          GetApp()->game->FindEntityByName("footlight_pnemotube")->is_active_2 = 1;
          animation_chars = NULL;
          scene_text[1] = (int)"pueumo_tube_theatre_murder_cut_scene.a3d";
          scene_text[2] = 0;
          *scene_text = (int)"pueumo_tube_theatre_murder_cut_scene.a3d";
          ((String *)&animation_chars)->AssignLimited((ImageSource *)scene_text, 0);
          if (scene_text[2] != 0) {
            operator delete[]((void *)scene_text[1]);
          }
          AT(AnimatedModel *, this, 628)->AddAnimationName((String *)&animation_chars);
          old_name = animation_chars;
          FREE(old_name);
          AT(AnimatedModel *, this, 628)->PlayAnimationSlot(0, 0);
          VCALL(AT(AnimatedModel *, this, 628), MODEL_UPDATE)(AT(AnimatedModel *, this, 628), 0, 1);
          AT(AnimatedModel *, this, 628)->PauseAnimation(1, 0);
          break;
        case 100:
          if (AT(AnimatedModel *, this, 624) != NULL) {
            VCALL(AT(AnimatedModel *, this, 624), MODEL_DESTROY)(AT(AnimatedModel *, this, 624), 1);
            AT(AnimatedModel *, this, 624) = NULL;
          }
          first_pipe_model = new AnimatedModel(GetApp()->game->engine);
          AT(AnimatedModel *, this, 628) = first_pipe_model;
          first_pipe_model->Load("pipe_smugglers_hideout_cut_scene_02.m3d");
          VCALL(AT(AnimatedModel *, this, 628), MODEL_SET_SCALE)(AT(AnimatedModel *, this, 628), 0, 0, 0);
          VCALL(AT(AnimatedModel *, this, 628), MODEL_SET_ROTATION)(AT(AnimatedModel *, this, 628), 0, 0, 0);
          this->position = (Vec3 *)(int)&AT(AnimatedModel *, this, 628)->position;
          GetApp()->game->FindEntityByName("box_rod")->is_active_2 = 1;
          animation_name = 0;
          *animation_text = (int)"pipe_smugglers_hideout_cut_scene_02.a3d";
          animation_text[1] = 0;
          animation_chars = "pipe_smugglers_hideout_cut_scene_02.a3d";
          ((String *)&animation_name)->AssignLimited((ImageSource *)&animation_chars, 0);
          if (animation_text[1] != 0) {
            operator delete[]((void *)*animation_text);
          }
          AT(AnimatedModel *, this, 628)->AddAnimationName((String *)&animation_name);
          old_text5 = animation_name;
          FREE(old_text5);
          AT(AnimatedModel *, this, 628)->PlayAnimationSlot(0, 0);
          VCALL(AT(AnimatedModel *, this, 628), MODEL_UPDATE)(AT(AnimatedModel *, this, 628), 0, 1);
          AT(AnimatedModel *, this, 628)->PauseAnimation(1, 0);
          break;
        case 150:
          if (AT(AnimatedModel *, this, 624) != NULL) {
            VCALL(AT(AnimatedModel *, this, 624), MODEL_DESTROY)(AT(AnimatedModel *, this, 624), 1);
            AT(AnimatedModel *, this, 624) = NULL;
          }
          second_pipe_model = new AnimatedModel(GetApp()->game->engine);
          AT(AnimatedModel *, this, 628) = second_pipe_model;
          second_pipe_model->Load("pipe_smugglers_hideout_cut_scene_02.m3d");
          VCALL(AT(AnimatedModel *, this, 628), MODEL_SET_SCALE)(AT(AnimatedModel *, this, 628), 0, 0, 0);
          VCALL(AT(AnimatedModel *, this, 628), MODEL_SET_ROTATION)(AT(AnimatedModel *, this, 628), 0, 0, 0);
          this->position = (Vec3 *)(int)&AT(AnimatedModel *, this, 628)->position;
          GetApp()->game->FindEntityByName("box_rod_2")->is_active_2 = 1;
          animation_name = 0;
          *animation_text = (int)"pipe_smugglers_hideout_cut_scene_02_second_pipe.a3d";
          animation_text[1] = 0;
          animation_chars = "pipe_smugglers_hideout_cut_scene_02_second_pipe.a3d";
          ((String *)&animation_name)->AssignLimited((ImageSource *)&animation_chars, 0);
          if (animation_text[1] != 0) {
            operator delete[]((void *)*animation_text);
          }
          AT(AnimatedModel *, this, 628)->AddAnimationName((String *)&animation_name);
          old_text4 = animation_name;
          FREE(old_text4);
          AT(AnimatedModel *, this, 628)->PlayAnimationSlot(0, 0);
          VCALL(AT(AnimatedModel *, this, 628), MODEL_UPDATE)(AT(AnimatedModel *, this, 628), 0, 1);
          AT(AnimatedModel *, this, 628)->PauseAnimation(1, 0);
          break;
        case 99:
          Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "lock_box.m3d");
          STRCPY(((char *)((int)this + 704)), empty_text2);
          STRCPY(((char *)((int)this + 804)), "Search (0)");
          goto mark_searchable;
        default:
          Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "first_aid_kit.m3d");
          unknown_prop = this;
          SPRINTF(unknown_name, "Unknown %s", VCALL(unknown_prop, ENTITY_GET_NAME)(unknown_prop));
          STRCPY(((char *)((int)this + 704)), unknown_name);
          break;
        }
      }
    } else {
      if (AT(AnimatedModel *, this, 624) != NULL) {
        VCALL(AT(AnimatedModel *, this, 624), MODEL_DESTROY)(AT(AnimatedModel *, this, 624), 1);
        AT(AnimatedModel *, this, 624) = NULL;
      }
      big_daddy_model = new AnimatedModel(GetApp()->game->engine);
      AT(AnimatedModel *, this, 628) = big_daddy_model;
      big_daddy_model->Load("bigdaddy_bouncer_alert.m3d");
      *animation_text = 0x10000;
      animation_text[1] = 0;
      animation_name = 0;
      AT(AnimatedModel *, this, 628)->SetRight((Vec3 *)animation_text);
      *animation_text = 0;
      animation_text[1] = 0;
      animation_name = 0x10000;
      AT(AnimatedModel *, this, 628)->SetForward((Vec3 *)animation_text);
      *animation_text = 0;
      animation_text[1] = 0x10000;
      animation_name = 0;
      AT(AnimatedModel *, this, 628)->SetUp((Vec3 *)animation_text);
      VCALL(AT(AnimatedModel *, this, 628), MODEL_SET_SCALE)(AT(AnimatedModel *, this, 628), 0, 0, 0);
      VCALL(AT(AnimatedModel *, this, 628), MODEL_SET_ROTATION)(AT(AnimatedModel *, this, 628), 0, 0, 0);
      this->position = (Vec3 *)(int)&AT(AnimatedModel *, this, 628)->position;
      *animation_text = (int)"bigdaddy_bouncer_die_pose.a3d";
      animation_text[1] = 0;
      animation_chars = "bigdaddy_bouncer_die_pose.a3d";
      ((String *)&animation_name)->AssignLimited((ImageSource *)&animation_chars, 0);
      if (animation_text[1] != 0) {
        operator delete[]((void *)*animation_text);
      }
      AT(AnimatedModel *, this, 628)->AddAnimationName((String *)&animation_name);
      old_text6 = animation_name;
      FREE(old_text6);
      AT(AnimatedModel *, this, 628)->PlayAnimationSlot(0, 0);
      AT(AnimatedModel *, this, 628)->SetKeyEventValue(1, 1, 0);
      AT(int, this, 644) = 1;
      STRCPY(((char *)((int)this + 804)), "Search (0)");
      STRCPY(((char *)((int)this + 704)), "Corpse Big Daddy");
      is_dead = 1;
    }
  } else {
    Model_Load((ModelView *)AT(AnimatedModel *, this, 624), "potato_chip.m3d");
    STRCPY(((char *)((int)this + 704)), "Potato Chips");
    STRCPY(((char *)((int)this + 804)), "Eat (0)");
  }
  if (AT(AnimatedModel *, this, 624) != NULL) {
    VCALL(AT(AnimatedModel *, this, 624), MODEL_SET_SCALE)(AT(AnimatedModel *, this, 624), 0, 0, 0);
    VCALL(AT(AnimatedModel *, this, 624), MODEL_SET_ROTATION)(AT(AnimatedModel *, this, 624), 0, 0, 0);
    this->position = (Vec3 *)(int)&AT(AnimatedModel *, this, 624)->position;
  }
  glow_model = (Model *)AT(int *, this, 632);
  if (glow_model != NULL) {
    glow_object = glow_model;
    VCALL(glow_object, 48)(glow_object, 0, 0, 0);
    return VCALL(AT(int *, this, 632), MODEL_SET_ROTATION)(AT(int *, this, 632), 0, 0, 0);
  }
  return 0;
}

// Draws the prop and, when the player is close, the button prompt that goes with it.
int Prop::Render() {
  unsigned char prop_kind;
  BrewHelpers *helpers;
  App *app;
  App *app2;
  int is_solid;
  int is_visible;
  Model *model;
  App *app3;
  char *prompt_detail;
  Prop *prompt_text;
  BrewHelpers *helpers2;
  App *app4;
  App *app5;
  BrewHelpers *helpers3;
  HelpText *tutorial_box;
  BrewHelpers *helpers4;
  BrewHelpers *helpers5;
  App *app6;
  App *(*get_app)(...);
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

  prop_kind = *(signed char *)&this->prop_kind;
  if (prop_kind == 46) {
    helpers = (BrewHelpers *)GET_HELPER();
    if (has_glow != 0) {
      if (helpers->GetAppInstance()->game->level->draw_mode == 0 || GetApp()->game->level->draw_mode == 1) {
        app = GetApp();
        app->game->renderer->DrawModel(this->model, 1);
      }
    } else if (helpers->GetAppInstance()->game->level->draw_mode == 0 || GetApp()->game->level->draw_mode == 1) {
      app2 = GetApp();
      app2->game->renderer->DrawScaledModel(animated_model, 1);
    }
  } else {
    if (prop_kind == 43) {
      return 0;
    }
    is_solid = is_active_2;
    if (is_solid == 0) {
      return 0;
    }
    is_visible = is_active;
    if (is_visible == 0) {
      return 0;
    }
    if (prop_kind != 11) {
      model = this->model;
      if (model != NULL) {
        if (prop_kind == 39) {
          swinging_model = model;
          swinging_model->SetRotation(AT(int, this, 608), AT(int, this, 612), AT(int, this, 616));
        }
        if (GetApp()->game->level->draw_mode == 0 || GetApp()->game->level->draw_mode == 1) {
          app3 = GetApp();
          app3->game->renderer->DrawModel(this->model, 1);
        }
      }
    }
    if (is_usable != 0 && (this->prop_kind == 42 || this->prop_kind == 41)) {
      animated_model->SetKeyEventValue(1, amount, 0);
      animated_model->Update(0, 1);
    }
    if (is_in_reach.x == 0) {
      unknown_148 = (AnimatedModel *)is_in_reach.x;
    } else {
      prompt_detail = (char *)((int)this + 804);
      prompt_text = (Prop *)(char *)((int)this + 704);
      if (is_usable != 0) {
        if (unknown_148 == NULL) {
          if (this->prop_kind == 23) {
            helpers2 = (BrewHelpers *)GET_HELPER();
            if (is_in_reach.y == 0) {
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
            tutorial_box->DrawPage(prompt_text, (Prop *)prompt_detail, page);
          } else {
            if (AT(int, this, 372) != 0) {
              app4 = GetApp();
              goto use_box_page_three;
            }
            helpers3 = (BrewHelpers *)GET_HELPER();
            if (unknown_164 != NULL) {
              app4 = helpers3->GetAppInstance();
              goto use_box_page_three;
            }
            app5 = helpers3->GetAppInstance();
            goto use_box_page_nine;
          }
        }
      } else {
        self_prop = this;
        if (STRCMP(self_prop->GetName(), "Prop_lever_1") == 0) {
          if (GetApp()->game->level_number == 6) {
            helpers4 = (BrewHelpers *)GET_HELPER();
            if (animated_model->GetCurrentFrame(1, 0) == 3) {
              page = 8;
              tutorial_box = helpers4->GetAppInstance()->game->level->tutorial;
              goto show_empty_detail;
            }
            helpers4->strcpy(prompt_text, empty_text2);
            page = 9;
            tutorial_box = GetApp()->game->level->tutorial;
            prompt_detail = (char *)empty_text2;
            tutorial_box->DrawPage(prompt_text, (Prop *)prompt_detail, page);
          } else if (animated_model->GetCurrentFrame(1, 0) == 3) {
            if (GetApp()->game->level->unknown_154 != 0) {
              page = 7;
              tutorial_box = GetApp()->game->level->tutorial;
            } else {
              helpers5 = (BrewHelpers *)GET_HELPER();
              if (is_collected == 0) {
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
          self_again = this;
          if (STRCMP(self_again->GetName(), "Prop_lever_2") == 0) {
            if (animated_model->GetCurrentFrame(1, 0) == 3 && GetApp()->game->level->unknown_154 == 0) {
              page = 6;
              tutorial_box = GetApp()->game->level->tutorial;
            } else {
              app6 = GetApp();
              tutorial_box = app6->game->level->tutorial;
              page = 2;
            }
            goto show_empty_detail;
          }
          if (this->prop_kind == 43) {
            app5 = GetApp();
            goto use_box_page_nine;
          }
          get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
          if (this->prop_kind == 25) {
            prompt_text = ((Prop *)(char *)this)->GetDiaryTitle(amount, AT(short, get_app()->game, 540));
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
    if (animated_model != NULL && (GetApp()->game->level->draw_mode == 0 || GetApp()->game->level->draw_mode == 1)) {
      app8 = GetApp();
      app8->game->renderer->DrawScaledModel(animated_model, 1);
    }
    if (model_2 != NULL) {
      ((Vec3 *)((int)model_2 + 68))->Copy2(position);
      effect = model_2;
      if (this->prop_kind == 40) {
        rotation_y = animated_model->scale_y;
        rotation_z = animated_model->scale_z;
        effect->scale_x = animated_model->scale_x;
        effect->scale_y = rotation_y;
        effect->scale_z = rotation_z;
        set_position = METHOD_ADDRESS(AT(int, *(int *)model_2, 36), *(int *)model_2);
        anchor = animated_model;
        z = (int)anchor->roll + 0x5a0000;
        if (GetApp()->game->level_number == 6) {
          METHOD(set_position)(model_2, (int)anchor->yaw - 0x5a0000, (int)anchor->pitch - 0x5a0000, z);
        } else {
          METHOD(set_position)(model_2, (int)anchor->yaw - 0x5a0000, anchor->pitch, z);
        }
      } else {
        model_rotation_y = this->model->scale_y;
        model_rotation_z = this->model->scale_z;
        effect->scale_x = this->model->scale_x;
        effect->scale_y = model_rotation_y;
        effect->scale_z = model_rotation_z;
        model_2->SetRotation((int)this->model->yaw, (int)this->model->pitch, (int)this->model->roll);
      }
      model_2->Update(0, 1);
      if (this->prop_kind == 9) {
        if (GetApp()->game->level->unknown_158 != 0 &&
            (GetApp()->game->level->draw_mode == 0 || GetApp()->game->level->draw_mode == 1)) {
          app9 = GetApp();
          app9->game->renderer->DrawModel(model_2, 1);
        }
      } else if (this->prop_kind == 23) {
        if (is_in_reach.y == 0 && (GetApp()->game->level->draw_mode == 0 || GetApp()->game->level->draw_mode == 1)) {
          app10 = GetApp();
          app10->game->renderer->DrawModel(model_2, 1);
        }
      } else if (this->prop_kind == 40) {
        if (is_in_reach.y == 0 && (GetApp()->game->level->draw_mode == 0 || GetApp()->game->level->draw_mode == 1)) {
          app11 = GetApp();
          app11->game->renderer->DrawModel(model_2, 1);
        }
      } else if (GetApp()->game->level->draw_mode == 0 || GetApp()->game->level->draw_mode == 1) {
        app12 = GetApp();
        app12->game->renderer->DrawModel(model_2, 1);
      }
    }
  }
  return 0;
}

int Prop::Reset() { return 0; }

int Prop::StartAnimation() {
  (*(AnimatedModel **)&type)->Update(0, 1);
  (*(AnimatedModel **)&type)->IsAnimationFinished(1, 0);
  return 0;
}

// Runs a level object each frame: its hints, its use by the player and the story events it sets off.
int Prop::Update(BaseEngine *) {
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

  if (this->is_solid != 0) {
    is_solid = is_active_2;
    if (is_solid != 0) {
      if (this->prop_kind == 23) {
        if (unknown_164 == NULL) {
          this->is_in_reach.y = 1;
        }
        if (GetApp()->game->level_number == 4) {
          GetApp();
          if (GetApp()->game->level->sisters_rescued < 3) {
            is_active = 0;
            return 0;
          }
          is_active = 1;
        }
      }
      is_active = GetApp()->game->IsPointInWater(this->position);
      if (this->prop_kind == 42 && GetApp()->game->level_number == 1) {
        position.x = -12093656;
        position.y = 58497;
        position.z = 0x10aa55c;
        SetPosition(&position);
        this->is_usable = 1;
      }
      if (is_active != 0) {
        this->is_in_reach.x = IsPlayerFacing();
      }
      is_in_reach = this->is_in_reach.x;
      if (is_in_reach != 0 || (int)this->player->use_target == (int)this) {
        this->is_in_reach.x = this->player->SetUseTarget(is_in_reach, this);
        if (GetApp()->game->level->player->is_controls_locked != 0 &&
            *(unsigned short *)&GetApp()->game->level->player->unknown_1ec == 4) {
          this->is_in_reach.x = 0;
        }
      }
      if (unknown_2b0 != 0) {
        position.Copy2(this->position);
        position.y = this->player->position->y;
        SetPosition(&position);
        unknown_2b0 = 0;
        GetApp()->game->level->collision->UpdateEntitySector(this);
        switch (this->prop_kind) {
        case 19:
          VCALL(this->model, MODEL_SET_ROTATION)(this->model, 0, 0x5a0000, 0);
          break;
        case 12:
          VCALL(this->model, MODEL_SET_ROTATION)(this->model, 0, 0x5a0000, 0);
          break;
        }
      finish_update:;
        if (is_active == 0) {
          is_in_use = 0;
        } else {
          is_in_use = CheckZeroKeyPress();
        }
        if (swing_state == 0) {
          is_moving = 0;
        }
        if (this->prop_kind == 40) {
          self_first = this;
          if (STRCMP(self_first->GetName(), "Prop_lever_1") != 0) {
            self_second = this;
            if (STRCMP(self_second->GetName(), "Prop_lever_2") != 0) {
              goto check_story;
            }
          }
          if (is_collected != 0) {
            is_in_use = 0;
            unknown_27c = 0;
            this->animated_model->ResumeAnimation(1, 0);
            this->animated_model->SetKeyEventValue(1, unknown_27c, 0);
            this->animated_model->PauseAnimation(1, 0);
            is_hidden = 0;
            this->is_in_reach.y = 1;
          }
        }
      check_story:;
        hint_text = ((char *)((int)this + 804));
        if (GetApp()->game->level_number == 4) {
          if (this->prop_kind == 30) {
            story_trigger = (StoryTrigger *)GetApp()->game->FindEntityByName("zTRIGGER_8");
            if (story_trigger != NULL) {
              model = this->model;
              model->scale_x = 0x10000;
              model->scale_y = 0x10000;
              model->scale_z = 0x10000;
              VCALL(this->model, MODEL_ROTATE)(this->model, 0, 0, 0);
              if (story_trigger->unknown_74 == 0) {
                spin_frame = this->spin_frame;
                if (spin_frame < 35) {
                  this->spin_frame = spin_frame + 1;
                  if ((short)(spin_frame + 1) < 11) {
                    gear_model_a = this->model;
                    self_a = this;
                    GET_POSITION(self_a, &other_vector);
                    first_z = other_vector.z;
                    self_b = this;
                    GET_POSITION(self_b, &temp_vector);
                    first_y = temp_vector.y;
                    self_c = this;
                    GET_POSITION(self_c, &position);
                    VCALL(gear_model_a, MODEL_SET_SCALE)(gear_model_a, position.x, first_y, first_z - 0x10000);
                  } else if ((short)(spin_frame + 1) < 35) {
                    gear_model_b = this->model;
                    self_d = this;
                    GET_POSITION(self_d, &other_vector);
                    second_z = other_vector.z;
                    self_e = this;
                    GET_POSITION(self_e, &temp_vector);
                    second_y = temp_vector.y;
                    self_f = this;
                    GET_POSITION(self_f, &position);
                    VCALL(gear_model_b, MODEL_SET_SCALE)(gear_model_b, position.x + 0x10000, second_y, second_z);
                  } else if (*(unsigned short *)&this->spin_frame == 35) {
                    gear_model_c = this->model;
                    self_g = this;
                    GET_POSITION(self_g, &other_vector);
                    third_z = other_vector.z;
                    self_h = this;
                    GET_POSITION(self_h, &temp_vector);
                    third_y = temp_vector.y;
                    self_i = this;
                    GET_POSITION(self_i, &position);
                    VCALL(gear_model_c, MODEL_SET_SCALE)(gear_model_c, position.x + 0x20000, third_y - 0x20000,
                                                         third_z);
                  }
                }
              }
            }
          }
          if (this->prop_kind == 45) {
            UpdateRisingObject();
          }
          if (this->prop_kind == 9) {
            self_tubes = this;
            if (STRCMP(self_tubes->GetName(), "Prop_Pnemo_Tubes_1") == 0) {
              if (GetApp()->game->FindEntityByName("zTRIGGER_23")->is_solid == 0 &&
                  *(unsigned short *)&GetApp()->game->level->hud->message_id == 22) {
                STRCPY(hint_text, "Send Weapon (0)");
                GetApp()->game->level->unknown_158 = 1;
              } else {
                STRCPY(hint_text, empty_text2);
                GetApp()->game->level->unknown_158 = 0;
              }
            }
            self_tubes_again = this;
            if (STRCMP(self_tubes_again->GetName(), "Prop_Pnemo_Tubes_2") == 0) {
              helpers = (BrewHelpers *)GET_HELPER();
              if (GetApp()->game->FindEntityByName("zTRIGGER_25")->is_solid != 0) {
                helpers->strcpy(hint_text, "Collect Weapon (0)");
                GetApp()->game->level->unknown_158 = 1;
              } else {
                helpers->strcpy(hint_text, empty_text2);
                GetApp()->game->level->unknown_158 = 0;
              }
            }
          }
        }
        if (this->prop_kind == 9 && GetApp()->game->level_number == 0) {
          helpers2 = (BrewHelpers *)GET_HELPER();
          if (this->player->inventory.IsOutOfEve() != 0) {
            helpers3 = (BrewHelpers *)GET_HELPER();
            if (AT(SpriteSheet *, helpers2->GetAppInstance()->game->FindEntityByName("Lock_2"), 572)->unknown_16c !=
                0) {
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
        if (this->prop_kind == 46) {
          if (this->model != NULL) {
            has_glow = this->has_glow;
            if (has_glow != 0) {
              VCALL(this->model, MODEL_UPDATE)(this->model, 0, 1);
            }
          }
          frame = this->animated_model->GetCurrentFrame(1, 0);
          this->animated_model->GetFrameCount(1, 0);
          this->animated_model->ResumeAnimation(1, 0);
          VCALL(this->animated_model, MODEL_UPDATE)(this->animated_model, 0, 1);
          if (this->has_glow != 0 && *(int *)&GetApp()->game->level->unknown_88 == 0) {
            GetApp()->game->level->unknown_84 = 1;
            *(int *)&GetApp()->game->level->unknown_88 = 1;
          }
          if (this->animated_model->GetFrameCount(1, 0) == (short)frame - 1) {
            this->animated_model->SetKeyEventValue(1, 0, 0);
            this->animated_model->PlayAnimationSlot(0, 1);
          }
        }
        if (this->prop_kind == 100) {
          VCALL(this->animated_model, MODEL_UPDATE)(this->animated_model, 0, 1);
        }
        if (this->prop_kind == 150) {
          VCALL(this->animated_model, MODEL_UPDATE)(this->animated_model, 0, 1);
        }
        if (this->prop_kind == 200) {
          VCALL(this->animated_model, MODEL_UPDATE)(this->animated_model, 0, 1);
        }
        if (is_in_use != 0 && this->is_usable == 0) {
          if (this->prop_kind == 40) {
            app2 = GetApp();
            VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 18);
          } else if (this->prop_kind != 7 && this->prop_kind != 3) {
            app3 = GetApp();
            VCALL(app3->game->sound, SOUND_PLAY)(app3->game->sound, 2);
          }
          self_wrench = this;
          if (STRCMP(self_wrench->GetName(), "wrench_1") == 0) {
            SendEntityEvent((int)GetApp()->game->dispatcher, this, this->player, 0, 31, NULL);
            is_in_use = 0;
            is_collected = 1;
            this->is_solid = 0;
            GetApp()->game->level->messages->Add("Wrench", 1);
          update_lever:;
            animated_model = this->animated_model;
            if (animated_model != NULL && (this->prop_kind == 40 || this->prop_kind == 41)) {
              animated_model->SetKeyEventValue(1, unknown_27c, 0);
              VCALL(this->animated_model, MODEL_UPDATE)(this->animated_model, 0, 1);
            }
            return 0;
          }
          prop_kind = *(signed char *)&this->prop_kind;
          trigger_name = ((char *)((int)this + 420));
          if (prop_kind != 22) {
            if (prop_kind <= 22) {
              switch (prop_kind - 2) {
              default:
                break;
              case 8:
                this->is_solid = 0;
                break;
              case 7:
                if (GetApp()->game->level_number == 4) {
                  self_send = this;
                  if (STRCMP(self_send->GetName(), "Prop_Pnemo_Tubes_1") == 0) {
                    first_trigger = GetApp()->game->FindEntityByName("zTRIGGER_20");
                    second_trigger = (SecondTrigger *)GetApp()->game->FindEntityByName("zTRIGGER_23");
                    if (first_trigger != NULL && second_trigger->unknown_74 == 0) {
                      SendEntityEvent((int)GetApp()->game->dispatcher, this, first_trigger, 0, 38, NULL);
                      STRCPY(hint_text, empty_text2);
                    }
                  } else {
                    self_collect = this;
                    if (STRCMP(self_collect->GetName(), "Prop_Pnemo_Tubes_2") == 0) {
                      collect_trigger = GetApp()->game->FindEntityByName("zTRIGGER_25");
                      if (collect_trigger != NULL) {
                        SendEntityEvent((int)GetApp()->game->dispatcher, this, collect_trigger, 0, 38, NULL);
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
                Collect(1);
                break;
              }
            } else if (prop_kind != 39) {
              if (prop_kind <= 39) {
                switch (prop_kind) {
                case 30:
                  spinning_model = this->model;
                  self_spin_a = this;
                  GET_POSITION(self_spin_a, &other_vector);
                  spin_z = other_vector.z + 0x10000;
                  self_spin_b = this;
                  GET_POSITION(self_spin_b, &temp_vector);
                  spin_y = temp_vector.y;
                  self_spin_c = this;
                  GET_POSITION(self_spin_c, &position);
                  VCALL(spinning_model, MODEL_SET_SCALE)(spinning_model, position.x, spin_y, spin_z);
                  break;
                case 25:
                  note_id = 0;
                  GetApp()->game->level->hud->dialogue_id = amount;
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
                  helpers4 = (BrewHelpers *)GET_HELPER();
                  if (GetApp()->game->level->hud->dialogue_id < 100) {
                    ammo_item = helpers4->GetAppInstance()->game->level->hud->dialogue_id;
                    GetApp()->game->level->hud->QueueDiary(ammo_item);
                    GetApp()->game->level->hud->has_waiting_diary = 1;
                  } else {
                    helpers4->GetAppInstance()->game->level->hud->ShowDiary();
                  }
                  Collect(1);
                  break;
                }
              } else if (prop_kind == 40) {
                if (GetApp()->game->level->unknown_154 != 0) {
                  self_lever = this;
                  if (STRCMP(self_lever->GetName(), "Prop_lever_2") == 0) {
                    return 0;
                  }
                }
                target = GetApp()->game->FindEntityByName(trigger_name);
                unknown_27c = 0;
                this->animated_model->ResumeAnimation(1, 0);
                this->animated_model->GetCurrentFrame(1, 0);
                this->animated_model->SetKeyEventValue(1, unknown_27c, 0);
                this->animated_model->GetCurrentFrame(1, 0);
                this->animated_model->PauseAnimation(1, 0);
                this->animated_model->GetCurrentFrame(1, 0);
                is_collected = 1;
                GetApp();
                if (GetApp()->game->level_number != 2) {
                  GetApp();
                  if (GetApp()->game->level_number != 3) {
                    is_hidden = 0;
                    if (target != NULL) {
                      app6 = GetApp();
                      SendEntityEvent((int)app6->game->dispatcher, this, target, 0, 38, NULL);
                    }
                    goto fire_target;
                  }
                }
                if (GetApp()->game->level->unknown_154 != 0) {
                  is_hidden = 0;
                  trigger_eight = GetApp()->game->FindEntityByName("zTRIGGER_8");
                  if (trigger_eight != NULL) {
                    SendEntityEvent((int)GetApp()->game->dispatcher, this, trigger_eight, 0, 38, NULL);
                  }
                  target = GetApp()->game->FindEntityByName("zTRIGGER_10");
                  if (target != NULL) {
                    app6 = GetApp();
                    SendEntityEvent((int)app6->game->dispatcher, this, target, 0, 38, NULL);
                  }
                } else if (GetApp()->game->level->unknown_154 == 0) {
                  is_hidden = 0;
                  if (target != NULL) {
                    app6 = GetApp();
                    SendEntityEvent((int)app6->game->dispatcher, this, target, 0, 38, NULL);
                  }
                }
              }
            }
          }
        fire_target:;
          if (STRCMP(trigger_name, "none") != 0 && STRCMP(trigger_name, "undefined") != 0) {
            linked_target = GetApp()->game->FindEntityByName(trigger_name);
            if (linked_target != NULL) {
              SendEntityEvent((int)GetApp()->game->dispatcher, this, linked_target, 0, 38, NULL);
            }
          }
          SendEntityEvent((int)GetApp()->game->dispatcher, this, this->player, 0, 8, NULL);
          goto update_lever;
        }
        if (this->is_in_reach.x != 0) {
          is_usable = this->is_usable;
          if (is_usable != 0) {
            SendEntityEvent((int)GetApp()->game->dispatcher, this, this->player, 0, 51, NULL);
            GetApp()->game->level->unknown_128 = 1;
          }
        }
        goto update_lever;
      }
      if (is_flying != 0) {
        Fly();
        if (is_flying != 0) {
          this->model->pitch = (CameraNode *)0x280000;
          rotation_x = (int *)&this->model->yaw;
          *rotation_x += 0xa0000;
          rotation_z = (int *)&this->model->roll;
          *rotation_z += 0x140000;
        }
        VCALL(this->model, MODEL_UPDATE)(this->model, 0, 1);
        return 0;
      }
      if (swing_state != 0) {
        if (AT(unsigned char, this->player->hands->current_state, 184) != 8) {
          SendEntityEvent((int)GetApp()->game->dispatcher, this, this, 0, 22, NULL);
        }
        Camera_GetViewPosition(&temp_vector, GetApp()->game->level->camera);
        position.Copy2(&temp_vector);
        is_moving = 0;
        player = (PlayerView18 *)this->player;
        if (this->prop_kind == 12 || this->prop_kind == 23) {
          Entity_GetFacing(&temp_vector, (Entity *)player);
          position.x += ((temp_vector.x >> 6) * 16384 >> 10) * 64;
          Entity_GetFacing(&temp_vector, this->player);
          position.y += ((temp_vector.y >> 6) * 16384 >> 10) * 64;
          Entity_GetFacing(&temp_vector, this->player);
          forward_z = (temp_vector.z >> 6) * 16384;
        } else {
          Entity_GetFacing(&temp_vector, (Entity *)player);
          position.x += (11264 * (temp_vector.x >> 6) >> 10) * 64;
          Entity_GetFacing(&temp_vector, this->player);
          position.y += (11264 * (temp_vector.y >> 6) >> 10) * 64;
          Entity_GetFacing(&temp_vector, this->player);
          forward_z = 11264 * (temp_vector.z >> 6);
        }
        position.z += (forward_z >> 10) * 64;
        SetPosition(&position);
        Entity_GetFacing(&temp_vector, this->player);
        flight_direction.Copy2(&temp_vector);
        throw_start.Copy2(&position);
        this->model->pitch = (CameraNode *)0x280000;
        held_rotation_x = (int *)&this->model->yaw;
        *held_rotation_x += 0xa0000;
        held_rotation_z = (int *)&this->model->roll;
        *held_rotation_z += 0x140000;
        VCALL(this->model, MODEL_UPDATE)(this->model, 0, 1);
      }
      goto finish_update;
    }
  }
  return 0;
}

int Prop::UpdateFloorHeight() {}

Prop::~Prop() {
  if (model != NULL) {
    delete model;
    model = NULL;
  }
  if (model_2 != NULL) {
    delete model_2;
    model_2 = NULL;
  }
  if (animated_model != NULL) {
    delete animated_model;
    animated_model = NULL;
  }
}

PointMarker *PointMarker_Create(PointMarker *marker, Vec3 *position) {
  int x;
  int y;
  int z;

  x = position->x;
  y = position->y;
  z = position->z;
  if (marker == NULL) {
    marker = (PointMarker *)operator new(348);
    if (marker == NULL) {
      marker = NULL;
      return marker;
    }
  }
#ifdef PC
  CONSTRUCT(marker, BasicEntity, ("point"));
#else
  CONSTRUCT(marker, Entity, ("point"));
#endif
  AT(int, marker, 0) = (int)PointMarker_methods;
  marker->position = &marker->x;
  marker->right = (Vec3 *)((int)marker + 332);
  marker->radius = 0x90000;
  marker->x.x = x;
  marker->x.y = y;
  marker->x.z = z;
  marker->facing = (Vec3 *)((int)marker + 332);
  marker->SetType(3);
  return marker;
}

int PointMarker::HandleMessage(EntityMessage *message, int) {
  MessageData *data;
  int new_height;

  if (*(unsigned char *)&message->kind == 1) {
    data = message->data;
    new_height = data->contact_point.y + 0x10000;
  } else {
    if (*(unsigned char *)&message->kind != 3) {
      return 0;
    }
    new_height = floor_height;
  }
  x.y = new_height;
  return 0;
}

int PointMarker::Render() {
  Vec3 box_min;
  Vec3 box_max;
  int x;
  int y;
  int z;
  CollisionWorld *collision;

  x = position->x;
  y = position->y;
  z = position->z;
  collision = GetApp()->game->level->collision;
  box_min.x = x - 0x10000;
  box_min.y = y - 0x10000;
  box_min.z = z - 0x10000;
  box_max.x = x + 0x10000;
  box_max.y = y + 0x10000;
  box_max.z = z + 0x10000;
  collision->DrawDebugShape(&box_min, &box_max);
  return 0;
}

int PointMarker::Reset() { return 0; }

int PointMarker::Update(BaseEngine *) {
  PointMarker *self_marker;

  is_active = 1;
  self_marker = this;
  self_marker->UpdateFloorHeight();
  return 0;
}

int PointMarker::UpdateFloorHeight() { floor_height = x.y - 0x30000; }

PointMarker::~PointMarker() {}

// Moves an object along a fixed path in step with its animation.
void Entity::FollowFallPath() {
  int offset_x;
  int offset_y;
  int offset_z;

  if (AT(AnimatedModel *, this, 552)->GetAnimationSlot() != 10) {
    return;
  }
  switch (AT(AnimatedModel *, this, 552)->GetCurrentFrame(1, 0) - 1) {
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
  SetOffset(offset_x, offset_y, offset_z);
}

void Entity::SetOffset(int offset_x, int offset_y, int offset_z) {
  Vec3 offset;
  Vec3 position;

  offset.z = -offset_y;
  offset.x = offset_x;
  offset.y = offset_z;
  position.Add(this->position, &offset);
  this->position->Copy2(&position);
}
