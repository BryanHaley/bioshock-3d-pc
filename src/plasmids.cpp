// Electro Bolt, Incinerate and Telekinesis.

#include "bioshock.h"

// Grabs the enemy or object the player is aiming at, or throws the one already held.
void Telekinesis_Use(int telekinesis) {
  Vec3 eye_position;
  int hit_position[3];
  Vec3 reach_position;
  Vec3 camera_position;
  Vec3 direction;
  int work[3];
  Entity *no_entity;
  BrewHelpers *helpers;
  App *app;
  char *camera_x;
  Vec3 *camera_offset;
  int offset_x;
  int offset_y;
  char *camera_y;
  Eye *eye;
  CameraDirection *camera_direction;
  CollisionWorld *collision;
  RayHit *hit;
  App *app2;
  CollisionWorld *second_collision;
  RayHit *second_hit;
  int game_events;
  int release_events;

  no_entity = NULL;
  helpers = (BrewHelpers *)GET_HELPER();
  if (AT(unsigned char, telekinesis, 87) == 1) {
    app = helpers->GetAppInstance();
    camera_x = (char *)app->game->level->camera->position.x;
    camera_offset = (Vec3 *)((int)app->game->level->camera + 256);
    offset_x = camera_offset->x;
    offset_y = camera_offset->y;
    camera_y = (char *)app->game->level->camera->position.y;
    eye_position.z = app->game->level->camera->position.z + camera_offset->z;
    eye_position.x = (int)&camera_x[offset_x];
    eye_position.y = (int)&camera_y[offset_y];
    GET_POSITION(AT(int, telekinesis, 28), (Vec3 *)hit_position);
    reach_position.x = eye_position.x;
    reach_position.y = eye_position.y;
    reach_position.z = eye_position.z;
    eye = (Eye *)AT(int, AT(int, telekinesis, 28), 112);
    *work = eye->work;
    work[1] = eye->unknown_4;
    work[2] = eye->unknown_8;
    camera_position.Copy2((Vec3 *)work);
    camera_direction = (CameraDirection *)&GetApp()->game->level->camera->forward;
    *work = (int)camera_direction->work;
    work[1] = (int)camera_direction->unknown_4;
    work[2] = camera_direction->unknown_8;
    direction.Copy2((Vec3 *)work);
    reach_position.x += direction.x * 256;
    reach_position.y += direction.y * 256;
    reach_position.z += direction.z * 256;
    collision = GetApp()->game->level->collision;
    *work = 1;
    hit = collision->TraceShot(&eye_position, &reach_position, (Shooter *)AT(int, telekinesis, 28), (char *)*work);
    AT(int, telekinesis, 32) = (int)hit;
    if (hit->kind != 1) {
      if (hit->kind == 2) {
        GetApp()->game->level->AddActiveEntity((TriggerZone *)(Entity *)AT(int, AT(int, telekinesis, 32), 4));
        app2 = GetApp();
      grab_entity:;
        game_events = (int)app2->game->dispatcher;
        *work = 20;
        work[1] = 0;
        SendEntityEvent(game_events, (Entity *)AT(int, telekinesis, 28), (Entity *)AT(int, AT(int, telekinesis, 32), 4),
                        0, *work, (char *)work[1]);
        AT(int, AT(int, telekinesis, 28), 564) = AT(int, AT(int, telekinesis, 32), 4);
      } else if (hit->kind == 0) {
        eye_position.y += 0x20000;
        reach_position.Copy2(&eye_position);
        reach_position.x += direction.x * 256;
        reach_position.y += direction.y * 256;
        reach_position.z += direction.z * 256;
        second_collision = GetApp()->game->level->collision;
        *work = 1;
        second_hit = second_collision->TraceShot(&eye_position, &reach_position, (Shooter *)AT(int, telekinesis, 28),
                                                 (char *)*work);
        AT(int, telekinesis, 32) = (int)second_hit;
        if (second_hit->kind != 1 && second_hit->kind == 2) {
          GetApp()->game->level->AddActiveEntity((TriggerZone *)(Entity *)AT(int, AT(int, telekinesis, 32), 4));
          app2 = GetApp();
          goto grab_entity;
        }
      }
    }
    AT(unsigned char, telekinesis, 87) = 0;
  } else {
    if (AT(unsigned char, telekinesis, 87) != 2) {
      return;
    }
    release_events = (int)helpers->GetAppInstance()->game->dispatcher;
    *work = 21;
    work[1] = 0;
    SendEntityEvent(release_events, (Entity *)AT(int, telekinesis, 28),
                    (Entity *)AT(int, AT(int, telekinesis, 28), 564), 0, *work, (char *)work[1]);
    AT(unsigned char, telekinesis, 87) = 0;
    AT(int, AT(int, telekinesis, 28), 564) = (int)no_entity;
    ((GeneSlots *)(AT(int, telekinesis, 28) + 320))->AddEve(-GetApp()->game->level->values->plasmid_eve_cost);
  }
}

// Loads the sprites, sparks and water bolt that the player's powers draw.
void RecordTable::Load() {
  int sprite_name;
  int name_parts[3];
  int slot;
  TexturedQuad *flame_sprite;
  int old_name;
  ElectroEffect *splicer_effect;
  int splicer_slot;
  ElectroEffect *bot_effect;
  int bot_slot;
  ElectroEffect *daddy_effect;
  int daddy_slot;
  ElectroEffect *camera_effect;
  int camera_slot;
  ElectroEffect *turret_effect;
  int turret_slot;
  ElectroEffect *spark_effect;
  int spark_slot;
  WaterBolt *bolt;
  Model *model;
  int bolt_slot;

  free_slot = 0;
  slot = 0;
  do {
    *(short *)((int)this + slot * 2 + 2) = 0;
    slot++;
    turret_shocks = NULL;
  } while (slot < 20);
  flame_sprite = new TexturedQuad(GetApp()->game->engine);
  particle_quad = flame_sprite;
  sprite_name = 0;
  name_parts[1] = (int)"sprite_encinerat.png";
  name_parts[2] = 0;
  *name_parts = (int)"sprite_encinerat.png";
  ((String *)&sprite_name)->AssignLimited((ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator delete[]((void *)name_parts[1]);
  }
  VCALL(flame_sprite, QUAD_LOAD_TEXTURE)(flame_sprite, &sprite_name, 1);
  old_name = sprite_name;
  FREE(old_name);
  particle_quad->is_translate_first = 1;
  particle_quad->is_blended = 1;
  splicer_slot = 0;
  splicer_shocks = (EffectModel **)(ElectroEffect **)operator new[](12);
  do {
    splicer_effect = new ElectroEffect(1);
    splicer_shocks[splicer_slot] = (EffectModel *)splicer_effect;
    splicer_effect->unknown_8 = 1;
    splicer_slot = (short)(splicer_slot + 1);
  } while (splicer_slot < 3);
  bot_slot = 0;
  water_sparks = (EffectModel **)(ElectroEffect **)operator new[](4);
  do {
    bot_effect = new ElectroEffect(3);
    water_sparks[bot_slot] = (EffectModel *)bot_effect;
    bot_effect->unknown_8 = 1;
    bot_slot = (short)(bot_slot + 1);
  } while (bot_slot < 1);
  if (GetApp()->game->level_number > 2) {
    daddy_slot = 0;
    turret_shocks = (EffectModel **)(ElectroEffect **)operator new[](8);
    do {
      daddy_effect = new ElectroEffect(2);
      turret_shocks[daddy_slot] = (EffectModel *)daddy_effect;
      daddy_effect->unknown_8 = 1;
      daddy_slot = (short)(daddy_slot + 1);
    } while (daddy_slot < 2);
    camera_slot = 0;
    bot_shocks = (EffectModel **)(ElectroEffect **)operator new[](4);
    do {
      camera_effect = new ElectroEffect(4);
      bot_shocks[camera_slot] = (EffectModel *)camera_effect;
      camera_effect->unknown_8 = 1;
      camera_slot = (short)(camera_slot + 1);
    } while (camera_slot < 1);
    turret_slot = 0;
    camera_shocks = (EffectModel **)(ElectroEffect **)operator new[](4);
    do {
      turret_effect = new ElectroEffect(5);
      camera_shocks[turret_slot] = (EffectModel *)turret_effect;
      turret_effect->unknown_8 = 1;
      turret_slot = (short)(turret_slot + 1);
    } while (turret_slot < 1);
    spark_slot = 0;
    big_daddy_shocks = (EffectModel **)(ElectroEffect **)operator new[](4);
    do {
      spark_effect = new ElectroEffect(6);
      big_daddy_shocks[spark_slot] = (EffectModel *)spark_effect;
      spark_effect->unknown_8 = 1;
      spark_slot = (short)(spark_slot + 1);
    } while (spark_slot < 1);
  }
  bolt_slot = 0;
  water_bolts = (WaterBolts **)(WaterBolt **)operator new[](4);
  do {
    bolt = (WaterBolt *)operator new(16);
    if (bolt != NULL) {
      model = new Model(GetApp()->game->engine);
      bolt->model = model;
      Model_Load((ModelView *)model, "water_bolt.m3d");
      bolt->unknown_c = 60;
    }
    water_bolts[bolt_slot] = (WaterBolts *)bolt;
    bolt_slot = (short)(bolt_slot + 1);
    bolt->unknown_4 = 1;
  } while (bolt_slot < 1);
  sprites = (Sprites2 *)(int)operator new[](80);
  player = (PlayerView19 *)GetApp()->game->FindEntityByName("player");
  active_count = 0;
}
