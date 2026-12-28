// The wrench, pistol, shotgun, machine gun and grenade launcher.

#include "bioshock.h"

void Weapon::AttachToHand(Player *player) {
  if (is_attached == 0 && player != NULL) {
    player->hand_model->AttachToBone(player->hand_model->GetBone(0), (Attachment *)model, 32);
    is_attached = 1;
  }
}

int Weapon::SetName(char *name) {
  STRLEN(name);
  return STRCPY(((char *)((int)this + 40)), name);
}

Weapon::~Weapon() {
  Model *model;

  if (flash_frame_count != NULL) {
    operator delete[](flash_frame_count);
    flash_frame_count = NULL;
  }
  if (flash_frame != NULL) {
    operator delete[](flash_frame);
    flash_frame = NULL;
  }
  if (is_attached == 0) {
    model = this->model;
    if (model != NULL) {
      delete model;
      this->model = NULL;
      return;
    }
    return;
  }
}

WeaponWheel::WeaponWheel(Player *player) {
  Array_Construct((int)&slot0_position, (int)&slot5_position, 28, (int)SmallRecord_Construct);
  Array_Construct((int)&slot5_position, (int)&wheel_sprite, 28, (int)SmallRecord_Construct);
  this->player = player;
  Init();
}

// Draws the weapon or plasmid picker while it slides open and shut.
int WeaponWheel::Draw(int unused) {
  Vec3 inset;
  Vec3 point;
  Player *player;
  App *app;
  App *app2;
  App *app3;
  int bottom_height;
  App *app4;
  int bar_width;
  App *app5;
  App *app6;
  int move_height;
  App *app7;
  int move_width;
  TextDrawer *move_font;
  App *app8;
  int press_height;
  App *app9;
  int press_width;
  TextDrawer *press_font;
  int new_reveal;
  unsigned short old_reveal;
  int i;
  WheelSlot *selected_slot;
  Sprite *sprite;
  WheelSlot *slot;
  Weapon *weapon;
  unsigned char is_owned;
  Sprite *icon;
  int j;
  WheelSlot *selected_plasmid_slot;
  Sprite *plasmid_sprite;
  WheelSlot *plasmid_slot;
  Sprite *plasmid_picture;
  short full_reveal;
  short next_reveal;

  player = this->player;
  selected_weapon = &player->weapon_index;
  mode = &player->active_hand;
  selected_plasmid = &player->plasmid_index;
  cursor_sprite->SetTextureRect(0x10000, 0xf30000, 0xf0000, 0x1000000);
  app = GetApp();
  Sprite_SetPosition(cursor_sprite, 0x370000, (app->game->renderer->GetHeight() >> 1) + 60 << 16);
  cursor_sprite->SpriteRender(0);
  cursor_sprite->SetTextureRect(0x2f0000, 0xf30000, 0x3d0000, 0x1000000);
  app2 = GetApp();
  Sprite_SetPosition(cursor_sprite, 0xbe0000, (app2->game->renderer->GetHeight() >> 1) + 60 << 16);
  cursor_sprite->SpriteRender(0);
  app3 = GetApp();
  bottom_height = app3->game->engine->renderer->GetHeight();
  GetApp()->game->level->hud->dialogue_panel->SetTranslation(0, (bottom_height - 60) << 16, 1);
  app4 = GetApp();
  bar_width = app4->game->engine->renderer->GetWidth();
  GetApp()->game->level->hud->dialogue_panel->SetScale(bar_width * 0x10000, 0x230000, 0x10000);
  app5 = GetApp();
  app5->game->level->hud->dialogue_panel->Render();
  app6 = GetApp();
  move_height = app6->game->engine->renderer->GetHeight();
  app7 = GetApp();
  move_width = app7->game->engine->renderer->GetWidth();
  move_font = GetApp()->game->text;
  point.x = 1;
  move_font->DrawText("Use 4/left and 6/right to move", move_width - 162, move_height - 60, 21, point.x);
  app8 = GetApp();
  press_height = app8->game->engine->renderer->GetHeight();
  app9 = GetApp();
  press_width = app9->game->engine->renderer->GetWidth();
  press_font = GetApp()->game->text;
  point.x = 1;
  press_font->DrawText("and press 5/OK to confirm selection", press_width - 150, press_height - 45, 21, point.x);
  if (animation_state == 0) {
    reveal = 0;
    animation_state = 1;
  draw_open:;
    if (*mode == 1) {
    draw_weapons:;
      wheel_sprite->SetSize(0, 0, 0x2f0000, 0x2d0000);
      wheel_sprite->SetTextureRect(0x810000, 0xc50000, 0xb00000, 0xf20000);
      Sprite_SetPosition(wheel_sprite, 0x660000, 0x9f0000);
      wheel_sprite->SpriteRender(0);
      wheel_sprite->SetSize(0, 0, 0x270000, 0x270000);
      wheel_sprite->SetTextureRect(0xb20000, 0xd90000, 0xd90000, 0x1000000);
      Sprite_SetPosition(wheel_sprite, 0x6a0000, 0xa30000);
      wheel_sprite->SpriteRender(0);
      SetIcon(*selected_weapon & 255);
      Sprite_SetPosition(icon_sprite, 0x6a0000, 0xa30000);
      icon_sprite->SpriteRender(0);
      for (i = 0; reveal / 10 > i; i = (i + 1) & 255) {
        if (*selected_weapon == i) {
          wheel_sprite->SetSize(0, 0, 0x2f0000, 0x2d0000);
          wheel_sprite->SetTextureRect(0x810000, 0xc50000, 0xb00000, 0xf20000);
          selected_slot = (WheelSlot *)((int)this + i * 28);
          inset.x = 0x20000;
          inset.z = 0;
          inset.y = 0x20000;
          point.Subtract(&selected_slot->position, &inset);
          wheel_sprite->MoveTo(&point);
          wheel_sprite->SpriteRender(0);
          wheel_sprite->SetSize(0, 0, 0x270000, 0x270000);
          wheel_sprite->SetTextureRect(0xb20000, 0xd90000, 0xd90000, 0x1000000);
          inset.x = 0x20000;
          inset.z = 0;
          inset.y = 0x20000;
          point.Add(&selected_slot->position, &inset);
          wheel_sprite->MoveTo(&point);
          wheel_sprite->SpriteRender(0);
          SetIcon(i);
          icon_sprite->MoveTo(&selected_slot->highlight);
          sprite = icon_sprite;
        } else {
          wheel_sprite->SetSize(0, 0, 0x270000, 0x270000);
          wheel_sprite->SetTextureRect(0xb20000, 0xd90000, 0xd90000, 0x1000000);
          slot = (WheelSlot *)((int)this + i * 28);
          inset.x = 0x10000;
          inset.z = 0;
          inset.y = 0x10000;
          point.Add(&slot->position, &inset);
          wheel_sprite->MoveTo(&point);
          wheel_sprite->SpriteRender(0);
          weapon = (Weapon *)*(int *)((int)this->player + i * 4 + 504);
          if (weapon != NULL) {
            is_owned = *(signed char *)&weapon->is_owned;
            if (is_owned != 0) {
              SetIcon(i);
              icon_sprite->MoveTo(&slot->highlight);
              icon = icon_sprite;
            } else {
              goto empty_slot;
            }
          } else {
          empty_slot:;
            wheel_sprite->SetSize(0, 0, 0x200000, 0x200000);
            wheel_sprite->SetTextureRect(0xde0000, 0x10000, 0xfe0000, 0x210000);
            inset.z = 0;
            inset.y = 0x10000;
            inset.x = 0x20000;
            point.Add(&slot->highlight, &inset);
            wheel_sprite->MoveTo(&point);
            icon = wheel_sprite;
          }
          icon->SpriteRender(0);
          wheel_sprite->SetSize(0, 0, 0x240000, 0x240000);
          wheel_sprite->SetTextureRect(0xdb0000, 0xb40000, 0xff0000, 0xd80000);
          inset.x = 0x40000;
          inset.z = 0;
          inset.y = 0x40000;
          point.Add(&slot->position, &inset);
          wheel_sprite->MoveTo(&point);
          sprite = wheel_sprite;
        }
        sprite->SpriteRender(0);
      }
    } else {
    draw_plasmids:;
      if (*mode == 2) {
        wheel_sprite->SetSize(0, 0, 0x2f0000, 0x2d0000);
        wheel_sprite->SetTextureRect(0x810000, 0xc50000, 0xb00000, 0xf20000);
        Sprite_SetPosition(wheel_sprite, 0x660000, 0xac0000);
        wheel_sprite->SpriteRender(0);
        wheel_sprite->SetSize(0, 0, 0x270000, 0x270000);
        wheel_sprite->SetTextureRect(0xb20000, 0xd90000, 0xd90000, 0x1000000);
        Sprite_SetPosition(wheel_sprite, 0x6a0000, 0xb10000);
        wheel_sprite->SpriteRender(0);
        SetIcon(*selected_plasmid & 255);
        Sprite_SetPosition(icon_sprite, 0x6c0000, 0xb30000);
        icon_sprite->SpriteRender(0);
        for (j = 0; reveal / 10 > j; j = (j + 1) & 255) {
          if ((unsigned int)j <= 2) {
            if (*selected_plasmid == j) {
              wheel_sprite->SetSize(0, 0, 0x2f0000, 0x2d0000);
              wheel_sprite->SetTextureRect(0x810000, 0xc50000, 0xb00000, 0xf20000);
              selected_plasmid_slot = (WheelSlot *)((int)this + j * 28);
              inset.x = 0x40000;
              inset.z = 0;
              inset.y = 0x40000;
              point.Subtract(&selected_plasmid_slot->plasmid_position, &inset);
              wheel_sprite->MoveTo(&point);
              wheel_sprite->SpriteRender(0);
              wheel_sprite->SetSize(0, 0, 0x270000, 0x270000);
              wheel_sprite->SetTextureRect(0xb20000, 0xd90000, 0xd90000, 0x1000000);
              inset.x = 0;
              inset.y = 0;
              inset.z = 0;
              point.Add(&selected_plasmid_slot->plasmid_position, &inset);
              wheel_sprite->MoveTo(&point);
              wheel_sprite->SpriteRender(0);
              SetIcon(j);
              Sprite_SetPosition(icon_sprite, selected_plasmid_slot->plasmid_position.x + 0x20000,
                                 selected_plasmid_slot->plasmid_position.y + 0x20000);
              plasmid_sprite = icon_sprite;
            } else {
              wheel_sprite->SetSize(0, 0, 0x270000, 0x270000);
              wheel_sprite->SetTextureRect(0xb20000, 0xd90000, 0xd90000, 0x1000000);
              plasmid_slot = (WheelSlot *)((int)this + j * 28);
              inset.x = 0;
              inset.y = 0;
              inset.z = 0;
              point.Add(&plasmid_slot->plasmid_position, &inset);
              wheel_sprite->MoveTo(&point);
              wheel_sprite->SpriteRender(0);
              if (AT(unsigned char, *(int *)((int)this->player + j * 4 + 524), 86) == 0) {
                wheel_sprite->SetSize(0, 0, 0x200000, 0x200000);
                wheel_sprite->SetTextureRect(0xde0000, 0x10000, 0xfe0000, 0x210000);
                Sprite_SetPosition(wheel_sprite, plasmid_slot->plasmid_position.x + 0x40000,
                                   plasmid_slot->plasmid_position.y + 0x30000);
                plasmid_picture = wheel_sprite;
              } else {
                SetIcon(j);
                Sprite_SetPosition(icon_sprite, plasmid_slot->plasmid_position.x + 0x20000,
                                   plasmid_slot->plasmid_position.y + 0x20000);
                plasmid_picture = icon_sprite;
              }
              plasmid_picture->SpriteRender(0);
              wheel_sprite->SetSize(0, 0, 0x240000, 0x240000);
              wheel_sprite->SetTextureRect(0xdb0000, 0xb40000, 0xff0000, 0xd80000);
              inset.x = 0x20000;
              inset.z = 0;
              inset.y = 0x20000;
              point.Add(&plasmid_slot->plasmid_position, &inset);
              wheel_sprite->MoveTo(&point);
              plasmid_sprite = wheel_sprite;
            }
            plasmid_sprite->SpriteRender(0);
          }
        }
      }
    }
  } else {
    switch (animation_state) {
    case 3:
      new_reveal = *(unsigned short *)&reveal - 5;
      reveal = new_reveal;
      if ((short)new_reveal <= 0) {
        reveal = 0;
        animation_state = 0;
        GetApp()->game->level->ChangeState(35, 0);
      }
    default:
      goto draw_open;
    case 1:
      old_reveal = reveal;
      reveal = old_reveal + 5;
      if (*mode == 1) {
        if ((short)(old_reveal + 5) >= 50) {
          if ((short)(old_reveal + 5) <= 50) {
            next_reveal = 0;
          } else {
          finish_opening:;
            next_reveal = 1;
          }
          reveal = next_reveal;
          animation_state = 2;
          goto draw_open;
        }
        goto draw_weapons;
      }
      if ((short)(old_reveal + 5) <= 30) {
        goto draw_plasmids;
      }
      goto finish_opening;
    case 2:
      if (*mode == 1) {
        full_reveal = 50;
      } else {
        full_reveal = 30;
      }
      reveal = full_reveal;
      goto draw_open;
    }
  }
  return 0;
}

int WeaponWheel::Init() {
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
  Vec3 highlight;
  Player *player;
  Sprite *wheel_sprite;
  int wheel_chars;
  Sprite *cursor_sprite;
  int cursor_chars;
  int chars0;
  int chars1;
  int chars2;
  int chars3;
  int chars4;
  int chars5;
  int chars6;
  int chars7;

  animation_state = 0;
  player = this->player;
  selected_weapon = &player->weapon_index;
  mode = &player->active_hand;
  selected_plasmid = &player->plasmid_index;
  wheel_sprite = new Sprite(GetApp()->game->engine);
  this->wheel_sprite = wheel_sprite;
  String_CreateFromTextC((String *)&name, "dollers_adams_gb.png", NULL);
  VCALL(wheel_sprite, QUAD_LOAD_TEXTURE)(wheel_sprite, &name, 1);
  wheel_chars = name;
  FREE(wheel_chars);
  this->wheel_sprite->is_blended = 1;
  this->wheel_sprite->blend_mode = 1;
  cursor_sprite = new Sprite(GetApp()->game->engine);
  this->cursor_sprite = cursor_sprite;
  String_CreateFromTextC((String *)&name, "dollers_adams_gb.png", NULL);
  VCALL(cursor_sprite, QUAD_LOAD_TEXTURE)(cursor_sprite, &name, 1);
  cursor_chars = name;
  FREE(cursor_chars);
  this->cursor_sprite->SetSize(0, 0, 0xe0000, 0xd0000);
  this->cursor_sprite->is_blended = 1;
  *point = 0xa20000;
  point[1] = 0xa10000;
  name = 0;
  slot0_position.Copy2((Vec3 *)point);
  String_CreateFromTextD((String *)&name, "Wrench", NULL);
  ((BoundingBox *)((int)this + 24))->StringAssign(&name);
  chars0 = name;
  FREE(chars0);
  *point = 0x40000;
  point[1] = 0x40000;
  highlight.Add(&slot0_position, (Vec3 *)point);
  slot0_highlight.Copy2(&highlight);
  *point = 0x940000;
  point[1] = 0x780000;
  slot1_position.Copy2((Vec3 *)point);
  String_CreateFromTextD((String *)&name, "Wrench", NULL);
  ((BoundingBox *)((int)this + 52))->StringAssign(&name);
  chars1 = name;
  FREE(chars1);
  *point = 0x40000;
  point[1] = 0x40000;
  highlight.Add(&slot1_position, (Vec3 *)point);
  slot1_highlight.Copy2(&highlight);
  *point = 0x6a0000;
  point[1] = 0x6a0000;
  slot2_position.Copy2((Vec3 *)point);
  String_CreateFromTextD((String *)&name, "Wrench", NULL);
  ((BoundingBox *)((int)this + 80))->StringAssign(&name);
  chars2 = name;
  FREE(chars2);
  *point = 0x40000;
  point[1] = 0x40000;
  highlight.Add(&slot2_position, (Vec3 *)point);
  slot2_highlight.Copy2(&highlight);
  *point = 0x3f0000;
  point[1] = 0x780000;
  slot3_position.Copy2((Vec3 *)point);
  String_CreateFromTextD((String *)&name, "Wrench", NULL);
  ((BoundingBox *)((int)this + 108))->StringAssign(&name);
  chars3 = name;
  FREE(chars3);
  *point = 0x40000;
  point[1] = 0x40000;
  highlight.Add(&slot3_position, (Vec3 *)point);
  slot3_highlight.Copy2(&highlight);
  *point = 0x310000;
  point[1] = 0xa10000;
  slot4_position.Copy2((Vec3 *)point);
  String_CreateFromTextD((String *)&name, "Wrench", NULL);
  ((BoundingBox *)((int)this + 136))->StringAssign(&name);
  chars4 = name;
  FREE(chars4);
  *point = 0x40000;
  point[1] = 0x40000;
  highlight.Add(&slot4_position, (Vec3 *)point);
  slot4_highlight.Copy2(&highlight);
  *point = 0x9e0000;
  point[1] = 0x860000;
  slot5_position.Copy2((Vec3 *)point);
  String_CreateFromTextD((String *)&name, "Wrench", NULL);
  ((BoundingBox *)((int)this + 164))->StringAssign(&name);
  chars5 = name;
  FREE(chars5);
  *point = 0x40000;
  point[1] = 0x40000;
  highlight.Add(&slot0_position, (Vec3 *)point);
  slot5_highlight.Copy2(&highlight);
  *point = 0x6a0000;
  point[1] = 0x6a0000;
  slot6_position.Copy2((Vec3 *)point);
  String_CreateFromTextD((String *)&name, "Wrench", NULL);
  ((BoundingBox *)((int)this + 192))->StringAssign(&name);
  chars6 = name;
  FREE(chars6);
  *point = 0x40000;
  point[1] = 0x40000;
  highlight.Add(&slot1_position, (Vec3 *)point);
  slot6_highlight.Copy2(&highlight);
  *point = 0x360000;
  point[1] = 0x860000;
  slot7_position.Copy2((Vec3 *)point);
  String_CreateFromTextD((String *)&name, "Wrench", NULL);
  ((BoundingBox *)((int)this + 220))->StringAssign(&name);
  chars7 = name;
  FREE(chars7);
  *point = 0x40000;
  point[1] = 0x40000;
  highlight.Add(&slot2_position, (Vec3 *)point);
  slot7_highlight.Copy2(&highlight);
  return 0;
}

void WeaponWheel::SetIcon(unsigned int slot) {
  BrewHelpers *helpers;
  Level *level;
  int icon_id;

  helpers = (BrewHelpers *)GET_HELPER();
  if (*mode == 1) {
    switch (slot) {
    default:
      break;
    case 0:
      icon_id = 21;
      level = helpers->GetAppInstance()->game->level;
      icon_sprite = level->GetIconSprite(icon_id, 36);
      break;
    case 1:
      icon_id = 22;
      level = helpers->GetAppInstance()->game->level;
      icon_sprite = level->GetIconSprite(icon_id, 36);
      break;
    case 2:
      icon_id = 23;
      level = helpers->GetAppInstance()->game->level;
      icon_sprite = level->GetIconSprite(icon_id, 36);
      break;
    case 3:
      icon_id = 24;
      level = helpers->GetAppInstance()->game->level;
      icon_sprite = level->GetIconSprite(icon_id, 36);
      break;
    case 4:
      icon_id = 25;
      level = helpers->GetAppInstance()->game->level;
      icon_sprite = level->GetIconSprite(icon_id, 36);
      break;
    }
  } else {
    if (*mode != 2) {
      return;
    }
    switch ((unsigned int)slot) {
    case 2:
      icon_id = 28;
      level = helpers->GetAppInstance()->game->level;
      icon_sprite = level->GetIconSprite(icon_id, 36);
      break;
    case 0:
      icon_id = 26;
      level = helpers->GetAppInstance()->game->level;
      icon_sprite = level->GetIconSprite(icon_id, 36);
      break;
    case 1:
      level = helpers->GetAppInstance()->game->level;
      icon_id = 27;
      icon_sprite = level->GetIconSprite(icon_id, 36);
      break;
    }
  }
}

WeaponWheel::~WeaponWheel() {
  Quad *result;

  if (wheel_sprite != NULL) {
    delete wheel_sprite;
    wheel_sprite = NULL;
  }
  if (icon_sprite != NULL) {
    delete icon_sprite;
    icon_sprite = NULL;
  }
  if (cursor_sprite != NULL) {
    delete cursor_sprite;
    cursor_sprite = NULL;
  }
  Array_Destruct((int)&slot7_position, (int)&slot4_position, -28, (int)WheelSlot_Destroy);
  result = (Quad *)Array_Destruct((int)&slot4_position, (int)this - 16, -28, (int)WheelSlot_Destroy);
}

AmmoPanel::AmmoPanel(Player *player) {
  this->player = player;
  Init();
}

// Draws the box showing which ammo or plasmid is in hand and how many rounds are left.
int AmmoPanel::Draw() {
  Player *player;
  Weapon *weapon;
  Sprite *grenade_icon;
  unsigned int shotgun_index;
  Sprite *shotgun_icon;
  int buck_text_y;
  char *buck_marker_y;
  int buck_marker_x;
  unsigned int machine_gun_index;
  Sprite *machine_gun_icon;
  int auto_text_y;
  char *auto_marker_y;
  int auto_marker_x;
  unsigned int pistol_index;
  Sprite *pistol_icon;
  int pistol_text_y;
  char *pistol_marker_y;
  int pistol_marker_x;
  WeaponAmmo *ammo;
  Sprite *plasmid_icon;
  char *plasmid_icon_y;
  int plasmid_icon_x;
  Level *level;
  int icon_id;

  if (GetApp()->game->level->state == 1 || GetApp()->game->level->hud->is_radio_shown != 0 ||
      GetApp()->game->level->hud->is_diary_shown != 0) {
    return 0;
  }
  player = this->player;
  if (player->active_hand == 1) {
#ifdef PC
    HudAnchor anchor(HUD_START, HUD_START);
#endif
    weapon = (Weapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
    switch (player->weapon_index) {
    default:
      break;
    case 1:
      pistol_icon = NULL;
      panel_sprite->SetSize(0, 0, 0x780000, 0x2c0000);
      panel_sprite->SetTextureRect(0, 0xc20000, 0x780000, 0xee0000);
      Sprite_SetPosition(panel_sprite, x * 0x10000, y * 0x10000);
      panel_sprite->SpriteRender(0);
      panel_sprite->SetSize(0, 0, 0x280000, 0x200000);
      panel_sprite->SetTextureRect(0x3f0000, 0xc80000, 0x630000, 0xe80000);
      Sprite_SetPosition(panel_sprite, (x + 110) << 16, (y + 6) << 16);
      panel_sprite->SpriteRender(0);
      icon_sprite->SpriteRender(0);
      pistol_index = 0;
      do {
        switch ((unsigned int)pistol_index) {
        case 2:
          pistol_icon = GetApp()->game->level->GetIconSprite(13, 17);
          Sprite_SetPosition(pistol_icon, (x + 16) << 16, (y + 26) << 16);
          if (AT(int, weapon, 140) != 0) {
            break;
          }
        grey_pistol_icon:;
          pistol_icon->SetColour(32768, 32768, 32768, 0x10000);
          break;
        case 0:
          pistol_icon = GetApp()->game->level->GetIconSprite(11, 17);
          Sprite_SetPosition(pistol_icon, (x + 2) << 16, (y + 13) << 16);
          if (AT(int, weapon, 108) != 0) {
            break;
          }
          goto grey_pistol_icon;
        case 1:
          pistol_icon = GetApp()->game->level->GetIconSprite(12, 17);
          Sprite_SetPosition(pistol_icon, (x + 16) << 16, (y + 1) << 16);
          if (AT(int, weapon, 124) != 0) {
            break;
          }
          goto grey_pistol_icon;
        }
        icon_sprite->SetSize(0, 0, 0x1d0000, 0x1d0000);
        icon_sprite->SetTextureRect(0xe10000, 0xa20000, 0xfe0000, 0xbf0000);
        switch ((unsigned int)AT(unsigned char, weapon, 148)) {
        case 2:
          GetApp()->game->text->DrawText("Anti-personnel Pistol", x + text_offset_x, y + text_offset_y, 10, 0);
          pistol_text_y = y + 21;
        mark_pistol_ammo:;
          pistol_marker_y = (char *)(pistol_text_y * 0x10000);
          pistol_marker_x = x + 10;
          Sprite_SetPosition(icon_sprite, pistol_marker_x * 0x10000, (int)pistol_marker_y);
          break;
        case 0:
          GetApp()->game->text->DrawText("Pistol Rounds", x + text_offset_x, y + text_offset_y, 10, 0);
          pistol_marker_y = (char *)((y + 8) << 16);
          pistol_marker_x = x - 5;
          Sprite_SetPosition(icon_sprite, pistol_marker_x * 0x10000, (int)pistol_marker_y);
          break;
        case 1:
          GetApp()->game->text->DrawText("Armor-piercing Pistol", x + text_offset_x, y + text_offset_y, 10, 0);
          pistol_text_y = y - 5;
          goto mark_pistol_ammo;
        }
        pistol_icon->SpriteRender(0);
        pistol_icon->SetColour(0x10000, 0x10000, 0x10000, 0x10000);
        pistol_index = (pistol_index + 1) & 255;
      } while (pistol_index < 3);
      break;
    case 3:
      shotgun_icon = NULL;
      panel_sprite->SetSize(0, 0, 0x780000, 0x2c0000);
      panel_sprite->SetTextureRect(0, 0xc20000, 0x780000, 0xee0000);
      Sprite_SetPosition(panel_sprite, x * 0x10000, y * 0x10000);
      panel_sprite->SpriteRender(0);
      panel_sprite->SetSize(0, 0, 0x280000, 0x200000);
      panel_sprite->SetTextureRect(0x3f0000, 0xc80000, 0x630000, 0xe80000);
      Sprite_SetPosition(panel_sprite, (x + 110) << 16, (y + 6) << 16);
      panel_sprite->SpriteRender(0);
      icon_sprite->SpriteRender(0);
      shotgun_index = 0;
      do {
        switch ((unsigned int)shotgun_index) {
        case 2:
          shotgun_icon = GetApp()->game->level->GetIconSprite(16, 17);
          Sprite_SetPosition(shotgun_icon, (x + 16) << 16, (y + 26) << 16);
          if (AT(int, weapon, 140) != 0) {
            break;
          }
        grey_shotgun_icon:;
          shotgun_icon->SetColour(32768, 32768, 32768, 0x10000);
          break;
        case 0:
          shotgun_icon = GetApp()->game->level->GetIconSprite(14, 17);
          Sprite_SetPosition(shotgun_icon, (x + 1) << 16, (y + 13) << 16);
          if (AT(int, weapon, 108) != 0) {
            break;
          }
          goto grey_shotgun_icon;
        case 1:
          shotgun_icon = GetApp()->game->level->GetIconSprite(15, 17);
          Sprite_SetPosition(shotgun_icon, (x + 16) << 16, (y + 1) << 16);
          if (AT(int, weapon, 124) != 0) {
            break;
          }
          goto grey_shotgun_icon;
        }
        icon_sprite->SetSize(0, 0, 0x1d0000, 0x1d0000);
        icon_sprite->SetTextureRect(0xe10000, 0xa20000, 0xfe0000, 0xbf0000);
        switch ((unsigned int)AT(unsigned char, weapon, 148)) {
        case 2:
          GetApp()->game->text->DrawText("Exploding Buck", x + text_offset_x, y + text_offset_y, 10, 0);
          buck_text_y = y + 21;
        mark_buck:;
          buck_marker_y = (char *)(buck_text_y * 0x10000);
          buck_marker_x = x + 10;
          Sprite_SetPosition(icon_sprite, buck_marker_x * 0x10000, (int)buck_marker_y);
          break;
        case 0:
          GetApp()->game->text->DrawText("00 buck", x + text_offset_x, y + text_offset_y, 10, 0);
          buck_marker_y = (char *)((y + 8) << 16);
          buck_marker_x = x - 5;
          Sprite_SetPosition(icon_sprite, buck_marker_x * 0x10000, (int)buck_marker_y);
          break;
        case 1:
          GetApp()->game->text->DrawText("Electric Buck", x + text_offset_x, y + text_offset_y, 10, 0);
          buck_text_y = y - 5;
          goto mark_buck;
        }
        shotgun_icon->SpriteRender(0);
        shotgun_icon->SetColour(0x10000, 0x10000, 0x10000, 0x10000);
        shotgun_index = (shotgun_index + 1) & 255;
      } while (shotgun_index < 3);
      break;
    case 2:
      machine_gun_icon = NULL;
      panel_sprite->SetSize(0, 0, 0x780000, 0x2c0000);
      panel_sprite->SetTextureRect(0, 0xc20000, 0x780000, 0xee0000);
      Sprite_SetPosition(panel_sprite, x * 0x10000, y * 0x10000);
      panel_sprite->SpriteRender(0);
      panel_sprite->SetSize(0, 0, 0x280000, 0x200000);
      panel_sprite->SetTextureRect(0x3f0000, 0xc80000, 0x630000, 0xe80000);
      Sprite_SetPosition(panel_sprite, (x + 110) << 16, (y + 6) << 16);
      panel_sprite->SpriteRender(0);
      icon_sprite->SpriteRender(0);
      machine_gun_index = 0;
      do {
        switch ((unsigned int)machine_gun_index) {
        case 2:
          machine_gun_icon = GetApp()->game->level->GetIconSprite(18, 17);
          Sprite_SetPosition(machine_gun_icon, (x + 16) << 16, (y + 1) << 16);
          if (AT(int, weapon, 140) != 0) {
            break;
          }
          machine_gun_icon->SetColour(32768, 32768, 32768, 0x10000);
          break;
        case 0:
          machine_gun_icon = GetApp()->game->level->GetIconSprite(17, 17);
          Sprite_SetPosition(machine_gun_icon, (x + 1) << 16, (y + 13) << 16);
          if (AT(int, weapon, 108) != 0) {
            break;
          }
          machine_gun_icon->SetColour(32768, 32768, 32768, 0x10000);
          break;
        case 1:
          machine_gun_icon = GetApp()->game->level->GetIconSprite(19, 17);
          Sprite_SetPosition(machine_gun_icon, (x + 16) << 16, (y + 26) << 16);
          if (AT(int, weapon, 124) != 0) {
            break;
          }
          machine_gun_icon->SetColour(32768, 32768, 32768, 0x10000);
          break;
        }
        icon_sprite->SetSize(0, 0, 0x1d0000, 0x1d0000);
        icon_sprite->SetTextureRect(0xe10000, 0xa20000, 0xfe0000, 0xbf0000);
        switch ((unsigned int)AT(unsigned char, weapon, 148)) {
        case 2:
          GetApp()->game->text->DrawText("Antipersonnel Auto", x + text_offset_x, y + text_offset_y, 10, 0);
          auto_text_y = y - 5;
        mark_auto:;
          auto_marker_y = (char *)(auto_text_y * 0x10000);
          auto_marker_x = x + 10;
          Sprite_SetPosition(icon_sprite, auto_marker_x * 0x10000, (int)auto_marker_y);
          break;
        case 0:
          GetApp()->game->text->DrawText("Machine Gun Rounds", x + text_offset_x, y + text_offset_y, 10, 0);
          auto_marker_y = (char *)((y + 8) << 16);
          auto_marker_x = x - 5;
          Sprite_SetPosition(icon_sprite, auto_marker_x * 0x10000, (int)auto_marker_y);
          break;
        case 1:
          GetApp()->game->text->DrawText("Armor-piercing Auto", x + text_offset_x, y + text_offset_y, 10, 0);
          auto_text_y = y + 21;
          goto mark_auto;
        }
        machine_gun_icon->SpriteRender(0);
        machine_gun_icon->SetColour(0x10000, 0x10000, 0x10000, 0x10000);
        machine_gun_index = (machine_gun_index + 1) & 255;
      } while (machine_gun_index < 3);
      break;
    case 4:
      icon_sprite->SetSize(0, 0, 0x500000, 0x1d0000);
      icon_sprite->SetTextureRect(0x380000, 0xa10000, 0x880000, 0xbe0000);
      Sprite_SetPosition(icon_sprite, x * 0x10000, (y + 7) << 16);
      icon_sprite->SpriteRender(0);
      GetApp()->game->text->DrawText("Frag Grenade", x + text_offset_x - 7, y + text_offset_y, 10, 0);
      grenade_icon = GetApp()->game->level->GetIconSprite(20, 22);
      Sprite_SetPosition(grenade_icon, (x + 2) << 16, (y + 9) << 16);
      grenade_icon->SpriteRender(0);
    case 0:
      break;
    }
    if (this->player->weapon_index != 0) {
      ammo = (WeaponAmmo *)((int)weapon + AT(unsigned char, weapon, 148) * 16);
      SPRINTF(((char *)((int)this + 20)), "%2d - %2d", ammo->loaded_rounds, ammo->reserve_rounds);
      GetApp()->game->text->DrawText(((char *)((int)this + 20)), x + count_offset_x, y + count_offset_y, 10, 0);
    }
  } else {
    if (player->active_hand != 2) {
      return 0;
    }
#ifdef PC
    HudAnchor anchor(HUD_END, HUD_START);
#endif
    icon_sprite->SetSize(0, 0, 0x500000, 0x1d0000);
    icon_sprite->SetTextureRect(0x8d0000, 0xa10000, 0xdd0000, 0xbe0000);
    Sprite_SetPosition(icon_sprite, (plasmid_x + 14) << 16, (plasmid_y + 2) << 16);
    icon_sprite->SpriteRender(0);
    switch ((unsigned int)this->player->plasmid_index) {
    case 2:
      GetApp()->game->text->DrawText("Telekinesis", plasmid_x + count_offset_x + 2, plasmid_y + count_offset_y, 10, 0);
      plasmid_icon = GetApp()->game->level->GetIconSprite(28, 21);
      plasmid_icon_y = (char *)((plasmid_y + 5) << 16);
      plasmid_icon_x = plasmid_x + 16;
      Sprite_SetPosition(plasmid_icon, plasmid_icon_x * 0x10000, (int)plasmid_icon_y);
      plasmid_icon->SpriteRender(0);
      break;
    case 0:
      GetApp()->game->text->DrawText("Electro Bolt", plasmid_x + count_offset_x + 2, plasmid_y + count_offset_y, 10, 0);
      icon_id = 26;
      level = GetApp()->game->level;
    draw_plasmid_icon:;
      plasmid_icon = level->GetIconSprite(icon_id, 21);
      plasmid_icon_y = (char *)((plasmid_y + 5) << 16);
      plasmid_icon_x = plasmid_x + 18;
      Sprite_SetPosition(plasmid_icon, plasmid_icon_x * 0x10000, (int)plasmid_icon_y);
      plasmid_icon->SpriteRender(0);
      break;
    case 1:
      GetApp()->game->text->DrawText(" Incinerate!", plasmid_x + count_offset_x + 2, plasmid_y + count_offset_y, 10, 0);
      level = GetApp()->game->level;
      icon_id = 27;
      goto draw_plasmid_icon;
    }
  }
  return 0;
}

int AmmoPanel::Init() {
  int image_name;
  int name_parts[3];
  Sprite *panel_sprite;
  int image_chars;
  Sprite *icon_sprite;
  int icon_chars;
  App *app;
  App *app2;
  App *app3;

  panel_sprite = new Sprite(GetApp()->game->engine);
  this->panel_sprite = panel_sprite;
  String_CreateFromTextC((String *)&image_name, "dollers_adams_gb.png", NULL);
  VCALL(panel_sprite, QUAD_LOAD_TEXTURE)(panel_sprite, &image_name, 1);
  image_chars = image_name;
  FREE(image_chars);
  icon_sprite = new Sprite(GetApp()->game->engine);
  this->icon_sprite = icon_sprite;
  image_name = 0;
  name_parts[1] = (int)"radio_msg_map_menu.png";
  name_parts[2] = 0;
  *name_parts = (int)"radio_msg_map_menu.png";
  ((String *)&image_name)->AssignLimited((ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator delete[]((void *)name_parts[1]);
  }
  VCALL(icon_sprite, QUAD_LOAD_TEXTURE)(icon_sprite, &image_name, 1);
  icon_chars = image_name;
  FREE(icon_chars);
  x = 10;
  app = GetApp();
  y = (signed char)(app->game->engine->renderer->GetHeight() - 50);
  app2 = GetApp();
  plasmid_x = (signed char)(app2->game->engine->renderer->GetWidth() - 110);
  app3 = GetApp();
  plasmid_y = (signed char)(app3->game->engine->renderer->GetHeight() - 50);
  *name_parts = 0x2c0000;
  this->panel_sprite->SetSize(0, 0, 0x780000, *name_parts);
  *name_parts = 0xee0000;
  this->panel_sprite->SetTextureRect(0, 0xc20000, 0x780000, *name_parts);
  Sprite_SetPosition(this->panel_sprite, x * 0x10000, y * 0x10000);
  this->panel_sprite->is_blended = 1;
  this->panel_sprite->blend_mode = 1;
  this->icon_sprite->is_blended = 1;
  this->icon_sprite->blend_mode = 1;
  count_offset_x = 40;
  count_offset_y = 12;
  text_offset_x = 36;
  text_offset_y = 24;
  return 0;
}

AmmoPanel::~AmmoPanel() {
  Sprite *result;
  Sprite *icon;

  if (panel_sprite != NULL) {
    delete panel_sprite;
    panel_sprite = NULL;
  }
  result = icon_sprite;
  if (result != NULL) {
    icon = result;
    delete icon;
    icon_sprite = NULL;
  }
}

void WheelSlot_Destroy(int slot, int free_memory) {
  int result;

  String_Destroy((String *)(slot + 12), 0);
  if (free_memory != 0) {
    operator delete((void *)slot);
    return;
  }
  return;
}
