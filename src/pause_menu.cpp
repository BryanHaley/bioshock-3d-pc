// The pause menu: map, goals, messages, weapons, plasmids and saving.

#include "bioshock.h"

PauseMenu::PauseMenu() {
  Initialise();
  GetApp()->game->screens->is_first_options = 1;
}

Vec3 *PauseMenu::CreateMapSprites() {
  int name;
  int name_parts[3];
  Sprite *map_background;
  int background_name;
  App *app;
  int height;
  App *app2;
  int width;
  Sprite *popup;
  int popup_name;
  App *app3;
  int popup_width;
  Sprite *button_icons;
  int icons_name;
  Sprite *radio_icon;
  int radio_name;

  if (this->map_background != NULL) {
    delete this->map_background;
    this->map_background = NULL;
  }
  map_background = new Sprite(GetApp()->game->engine);
  this->map_background = (Sprite *)(int *)map_background;
  name = 0;
  name_parts[1] = (int)"map_bg.png";
  name_parts[2] = 0;
  *name_parts = (int)"map_bg.png";
  ((String *)&name)->AssignLimited((ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator delete[]((void *)name_parts[1]);
  }
  VCALL(map_background, QUAD_LOAD_TEXTURE)(map_background, &name, 1);
  background_name = name;
  FREE(background_name);
  app = GetApp();
  height = app->game->engine->renderer->GetHeight();
  app2 = GetApp();
  width = app2->game->engine->renderer->GetWidth();
  *name_parts = height * 0x10000;
  this->map_background->SetSize(0, 0, width * 0x10000, *name_parts);
  if (map_popup != NULL) {
    delete map_popup;
    map_popup = NULL;
  }
  popup = new Sprite(GetApp()->game->engine);
  map_popup = (Sprite *)(int *)popup;
  String_CreateLimited2_2((String *)&name, "pop_up_map.png", NULL);
  VCALL(popup, 12)(popup, &name, 1);
  popup_name = name;
  FREE(popup_name);
  app3 = GetApp();
  popup_width = app3->game->engine->renderer->GetWidth();
  *name_parts = 0x70000;
  map_popup->SetSize(0, 0, popup_width * 0x10000, *name_parts);
  *name_parts = 0xf20000;
  map_popup->SetTextureRect(0, 0xeb0000, 0x1000000, *name_parts);
  ((int *)map_popup)[46] = 1;
  map_popup->blend_mode = 1;
  if (this->button_icons != NULL) {
    delete this->button_icons;
    this->button_icons = NULL;
  }
  button_icons = new Sprite(GetApp()->game->engine);
  this->button_icons = (Sprite *)(int *)button_icons;
  String_CreateFromTextC((String *)&name, "dollers_adams_gb.png", NULL);
  VCALL(button_icons, QUAD_LOAD_TEXTURE)(button_icons, &name, 1);
  icons_name = name;
  FREE(icons_name);
  *name_parts = 0xd0000;
  this->button_icons->SetSize(0, 0, 0xe0000, *name_parts);
  ((int *)this->button_icons)[46] = 1;
  if (this->radio_icon != NULL) {
    delete this->radio_icon;
    this->radio_icon = NULL;
  }
  radio_icon = new Sprite(GetApp()->game->engine);
  this->radio_icon = (Sprite *)(int *)radio_icon;
  String_CreateLimited3((String *)&name, "radio_msg_map_menu.png", NULL);
  VCALL(radio_icon, QUAD_LOAD_TEXTURE)(radio_icon, &name, 1);
  radio_name = name;
  FREE(radio_name);
  *name_parts = 0x140000;
  this->radio_icon->SetSize(0, 0, 0x120000, *name_parts);
  *name_parts = 0xd40000;
  this->radio_icon->SetTextureRect(0xa70000, 0xc00000, 0xbc0000, *name_parts);
  return Sprite_SetPosition(this->radio_icon, 0x960000, 0x60000);
}

Vec3 *PauseMenu::CreateSisterSprite() {
  int name;
  Sprite *sprite;
  int name_data;
  App *app;
  int height;
  App *app2;

  sprite = new Sprite(GetApp()->game->engine);
  sister_sprite = sprite;
  String_CreateFromTextC((String *)&name, "vc_lil_sis_pipes.png", NULL);
  sprite->LoadTexture((String *)&name, 1);
  name_data = name;
  FREE(name_data);
  sister_sprite->SetSize(0, 0, 0x400000, 0x400000);
  sister_sprite->SetTextureRect(0, 0xc00000, 0x400000, 0x1000000);
  app = GetApp();
  height = app->game->renderer->GetHeight();
  app2 = GetApp();
  return Sprite_SetPosition(sister_sprite, (app2->game->renderer->GetWidth() >> 1) - 32 << 16,
                            (height >> 1) - 32 << 16);
}

int PauseMenu::DrawAmmoPages() {
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_d;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  int height;
  App *app6;
  int width;
  int selection;
  int row;
  int half;
  App *app7;
  char *icon_y;
  App *app8;
  int icon_width;
  App *app9;
  App *app10;
  App *app11;
  int select_height;
  App *app12;
  int select_width;
  int visible_rows;
  int upper_row;
  int lower_row;

  app = GetApp();
  frame->top_banner->SetSize(0, 0, app->game->engine->renderer->GetWidth() * 0x10000, 0x2a0000);
  frame->top_banner->is_blended = 1;
  frame->top_banner->blend_mode = 1;
  frame->top_banner->SpriteRender(0);
  app2 = GetApp();
  frame->bottom_banner->SetSize(0, 0, app2->game->engine->renderer->GetWidth() * 0x10000, 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(frame->bottom_banner, 0, (app3->game->engine->renderer->GetHeight() - 22) << 16);
  frame->bottom_banner->is_blended = 1;
  frame->bottom_banner->blend_mode = 1;
  frame->bottom_banner->SpriteRender(0);
  corner_a.x = 0;
  corner_a.y = 0x11b0000;
  corner_a.z = 0;
  corner_b.x = 0;
  corner_b.y = 0x12c0000;
  corner_b.z = 0;
  corner_c.y = 0x11b0000;
  corner_c.x = 0x1000000;
  corner_d.x = 0x1000000;
  corner_c.z = 0;
  corner_d.z = 0;
  corner_d.y = 0x12c0000;
  frame->shade->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
  frame->shade->SetColour(1, 1, 1, 1);
  frame->shade->Render();
  radio_icon->SpriteRender(0);
  switch (this->selection) {
  default:
    break;
  case 1:
    if (is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    app4->game->text->DrawScrollingText(25, 50, 16, 0, 13);
    break;
  case 2:
    if (is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    app4->game->text->DrawScrollingText(25, 50, 16, 0, 13);
    break;
  case 3:
    if (is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    app4->game->text->DrawScrollingText(25, 50, 16, 0, 13);
    break;
  case 4:
    if (is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    app4->game->text->DrawScrollingText(25, 50, 16, 0, 13);
    break;
  case 5:
    if (is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    app4->game->text->DrawScrollingText(25, 50, 16, 0, 13);
    break;
  case 6:
    if (is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    app4->game->text->DrawScrollingText(25, 50, 16, 0, 13);
    break;
  case 7:
    if (is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    app4->game->text->DrawScrollingText(25, 50, 16, 0, 13);
    break;
  case 8:
    if (is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    app4->game->text->DrawScrollingText(25, 50, 16, 0, 13);
    break;
  case 9:
    if (is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    app4->game->text->DrawScrollingText(25, 50, 16, 0, 13);
    break;
  case 10:
    if (is_ammo_entry_open != 0) {
      app4 = GetApp();
      app4->game->text->DrawScrollingText(25, 50, 16, 0, 13);
    }
  case 0:
    break;
  }
  app5 = GetApp();
  height = app5->game->engine->renderer->GetHeight();
  app6 = GetApp();
  width = app6->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("CLOSE (RSK)", width - 75, height - 12, 10, 0);
  selection = this->selection;
  if (selection <= 8) {
    row = selection;
  } else {
    row = (short)(selection - ((int)(selection + ((unsigned int)(selection >> 31) >> 29)) >> 3) * 8);
    if (row == 0) {
      row = 8;
    }
  }
  if ((unsigned int)(selection - 9) <= 7) {
    half = 1;
    if (is_ammo_entry_open == 0) {
      button_icons->SetTextureRect(0x110000, 0xf20000, 0x1e0000, 0x1010000);
      app7 = GetApp();
      icon_y = (char *)((app7->game->renderer->GetHeight() >> 1) - 105 << 16);
      app8 = GetApp();
      icon_width = app8->game->renderer->GetWidth();
    next_step:;
      Sprite_SetPosition(button_icons, (icon_width >> 1) * 0x10000, (int)icon_y);
      button_icons->SpriteRender(0);
      if (is_ammo_entry_open != 0) {
        return 0;
      }
      app11 = GetApp();
      select_height = app11->game->engine->renderer->GetHeight();
      app12 = GetApp();
      select_width = app12->game->engine->renderer->GetWidth();
      GetApp()->game->text->DrawText("SELECT", (select_width >> 1) - 110, select_height - 12, 10, 1);
      if (half == 0) {
        visible_rows = 8;
        DrawRowBars(visible_rows);
      } else if (half == 1) {
        visible_rows = 2;
        DrawRowBars(visible_rows);
      }
      if (is_ammo_entry_open == 0) {
        highlight_bar->SetTextureRect(0, 0xdc0000, 0x1000000, 0xed0000);
        Sprite_SetPosition(highlight_bar, 0x80000, (19 * row + 46) << 16);
        highlight_bar->SpriteRender(0);
        if (is_ammo_entry_open == 0) {
          lower_row = 1;
          upper_row = 1;
          if (half == 0) {
            do {
              GetApp()->game->text->DrawText((char *)((int)this + 105 * (upper_row + half * 8) * 16 + 90), 0,
                                             19 * upper_row + 49, 2, 1);
              upper_row = (short)(upper_row + 1);
            } while (upper_row < 9);
          } else {
            do {
              GetApp()->game->text->DrawText((char *)((int)this + 105 * (lower_row + half * 8) * 16 + 90), 0,
                                             19 * lower_row + 49, 2, 1);
              lower_row = (short)(lower_row + 1);
            } while (lower_row < 3);
          }
        }
      }
    }
  } else {
    half = 0;
    if (is_ammo_entry_open == 0) {
      button_icons->SetTextureRect(0x200000, 0xf20000, 0x2d0000, 0x1010000);
      app9 = GetApp();
      icon_y = (char *)((app9->game->renderer->GetHeight() - 65) << 16);
      app10 = GetApp();
      icon_width = app10->game->renderer->GetWidth();
      goto next_step;
    }
  }
  return 0;
}

int PauseMenu::DrawAudioDiaries() {
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_d;
  App *app;
  App *app2;
  App *app3;
  int i;
  App *app4;
  int height;
  App *app5;
  int width;
  BrewHelpers *helpers;
  App *app6;
  int select_height;
  App *app7;
  int select_width;
  App *app8;
  unsigned int empty_height;
  int j;
  short diary_id;
  App *app9;
  unsigned int title_height;
  int row_offset;
  int entry;
  App *app10;
  unsigned int speaker_height;

  app = GetApp();
  frame->top_banner->SetSize(0, 0, app->game->engine->renderer->GetWidth() * 0x10000, 0x2a0000);
  frame->top_banner->is_blended = 1;
  frame->top_banner->blend_mode = 1;
  frame->top_banner->SpriteRender(0);
  app2 = GetApp();
  frame->bottom_banner->SetSize(0, 0, app2->game->engine->renderer->GetWidth() * 0x10000, 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(frame->bottom_banner, 0, (app3->game->engine->renderer->GetHeight() - 22) << 16);
  frame->bottom_banner->is_blended = 1;
  frame->bottom_banner->blend_mode = 1;
  frame->bottom_banner->SpriteRender(0);
  corner_a.x = 0;
  corner_a.z = 0;
  corner_a.y = 0x11b0000;
  corner_b.x = 0;
  corner_b.y = 0x12c0000;
  corner_b.z = 0;
  corner_c.x = 0x1000000;
  corner_c.y = 0x11b0000;
  corner_c.z = 0;
  corner_d.x = 0x1000000;
  corner_d.y = 0x12c0000;
  corner_d.z = 0;
  frame->shade->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
  frame->shade->SetColour(1, 1, 1, 1);
  frame->shade->Render();
  radio_icon->SpriteRender(0);
  for (i = 1; GetApp()->game->audio_diary_count >= i; i++) {
    highlight_bar->SetTextureRect(0, 0xee0000, 0x1000000, 0xff0000);
    Sprite_SetPosition(highlight_bar, 0x80000, (19 * i + 46) << 16);
    highlight_bar->SpriteRender(0);
  }
  app4 = GetApp();
  height = app4->game->engine->renderer->GetHeight();
  app5 = GetApp();
  width = app5->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("CLOSE (RSK)", width - 75, height - 12, 10, 0);
  helpers = (BrewHelpers *)GET_HELPER();
  if (*(unsigned short *)&GetApp()->game->audio_diary_count != 0) {
    app6 = helpers->GetAppInstance();
    select_height = app6->game->engine->renderer->GetHeight();
    app7 = GetApp();
    select_width = app7->game->engine->renderer->GetWidth();
    GetApp()->game->text->DrawText("SELECT", (select_width >> 1) - 110, select_height - 12, 10, 1);
    highlight_bar->SetTextureRect(0, 0xdc0000, 0x1000000, 0xed0000);
    Sprite_SetPosition(highlight_bar, 0x80000, (19 * *(unsigned short *)&selection + 46) << 16);
    highlight_bar->SpriteRender(0);
  } else {
    app8 = helpers->GetAppInstance();
    empty_height = app8->game->engine->renderer->GetHeight();
    GetApp()->game->text->DrawText("No Audio Diaries Collected", 0, (int)(empty_height + (empty_height >> 31)) >> 1, 16,
                                   1);
  }
  for (j = 1; GetApp()->game->audio_diary_count >= j; j++) {
    diary_id = *(short *)((int)this + j * 2 + 0x105c8);
    app9 = GetApp();
    title_height = app9->game->engine->renderer->GetHeight();
    row_offset = 19 * j;
    entry = diary_id * 1105 + (int)this;
    GetApp()->game->text->DrawText((char *)(entry + 0x105fa), 25,
                                   row_offset + ((int)(title_height + (title_height >> 31)) >> 1) - 100, 2, 0);
    app10 = GetApp();
    speaker_height = app10->game->engine->renderer->GetHeight();
    GetApp()->game->text->DrawText((char *)(entry + 0x10a19), 110,
                                   row_offset + ((int)(speaker_height + (speaker_height >> 31)) >> 1) - 100, 2, 0);
  }
  return 0;
}

int PauseMenu::DrawAudioDiaryText() {
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_d;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  int height;
  App *app5;
  int width;

  app = GetApp();
  frame->top_banner->SetSize(0, 0, app->game->engine->renderer->GetWidth() * 0x10000, 0x2a0000);
  frame->top_banner->is_blended = 1;
  frame->top_banner->blend_mode = 1;
  frame->top_banner->SpriteRender(0);
  app2 = GetApp();
  frame->bottom_banner->SetSize(0, 0, app2->game->engine->renderer->GetWidth() * 0x10000, 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(frame->bottom_banner, 0, (app3->game->engine->renderer->GetHeight() - 22) << 16);
  frame->bottom_banner->is_blended = 1;
  frame->bottom_banner->blend_mode = 1;
  frame->bottom_banner->SpriteRender(0);
  corner_a.x = 0;
  corner_a.z = 0;
  corner_a.y = 0x11b0000;
  corner_b.x = 0;
  corner_b.y = 0x12c0000;
  corner_b.z = 0;
  corner_c.x = 0x1000000;
  corner_c.y = 0x11b0000;
  corner_c.z = 0;
  corner_d.x = 0x1000000;
  corner_d.y = 0x12c0000;
  corner_d.z = 0;
  frame->shade->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
  frame->shade->SetColour(1, 1, 1, 1);
  frame->shade->Render();
  radio_icon->SpriteRender(0);
  app4 = GetApp();
  height = app4->game->engine->renderer->GetHeight();
  app5 = GetApp();
  width = app5->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("CLOSE (RSK)", width - 75, height - 12, 10, 0);
  GetApp()->game->text->DrawScrollingText(25, 50, 16, 0, 13);
  return 0;
}

int PauseMenu::DrawControls() {
  App *app;
  int width;
  App *app2;
  int height;
  App *app3;
  int prompt_height;
  App *app4;
  int prompt_x;

  GetApp()->game->screens->pause_background->SpriteRender(0);
  app = GetApp();
  width = app->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("CONTROLS", (width >> 1) - 20, 25, 15, 1);
  app2 = GetApp();
  height = app2->game->engine->renderer->GetHeight();
  GetApp()->game->text->DrawScrollingText(30, height - 225, 10, 1, 12);
  app3 = GetApp();
  prompt_height = app3->game->engine->renderer->GetHeight();
  app4 = GetApp();
  prompt_x = (app4->game->engine->renderer->GetWidth() >> 1) + 125;
  GetApp()->game->text->DrawText("Press OK", prompt_x, prompt_height - 20, 10, 1);
  return 0;
}

int PauseMenu::DrawDownloadStatus() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char number_text[8];
    char label[16];
  } together;
  auto &number_text = together.number_text;
  auto &label = together.label;
#else
  char label[16];
  char number_text[8];
#endif
  App *app;
  int title_height;
  int required_id;
  App *app2;
  int available_y;
  int available_id;
  int available_count;
  App *app3;
  int row_y;
  int required_count;
  App *app4;
  int required_height;

  GetApp()->game->screens->pause_background->SpriteRender(0);
  app = GetApp();
  title_height = app->game->engine->renderer->GetHeight();
  GetApp()->game->text->DrawText("Dat Required", 0, (title_height >> 1) - 40, 14, 1);
  required_id = 1;
  required_count = 0;
  for (;;) {
    GetApp();
    if (required_id >= 8) {
      break;
    }
    GetApp();
    if (*(unsigned char *)((int)GetApp()->game->downloads + required_id + 60) == 2) {
      required_count = (required_count + 1) & 255;
      SPRINTF(number_text, "%d", required_id);
      STRCPY(label, "dat ");
      STRCAT(label, number_text);
      app4 = GetApp();
      required_height = app4->game->engine->renderer->GetHeight();
      GetApp()->game->text->DrawText(label, 0, (required_height >> 1) + required_count * 10 - 20, 10, 1);
    }
    required_id = (short)(required_id + 1);
  }
  app2 = GetApp();
  available_y = (app2->game->engine->renderer->GetHeight() >> 1) + 40;
  GetApp()->game->text->DrawText("Dat Available", 0, available_y, 14, 1);
  available_id = 1;
  available_count = 0;
  for (;;) {
    GetApp();
    if (available_id >= 8) {
      break;
    }
    GetApp();
    if (*(unsigned char *)((int)GetApp()->game->downloads + available_id + 60) == 1) {
      available_count = (available_count + 1) & 255;
      SPRINTF(number_text, "%d", available_id);
      STRCPY(label, "dat ");
      STRCAT(label, number_text);
      app3 = GetApp();
      row_y = (app3->game->engine->renderer->GetHeight() >> 1) + available_count * 10 + 50;
      GetApp()->game->text->DrawText(label, 0, row_y, 10, 1);
    }
    available_id = (short)(available_id + 1);
  }
  return 1;
}

int PauseMenu::DrawGoals() {
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_d;
  App *app;
  App *app2;
  App *app3;
  int i;
  App *app4;
  int height;
  App *app5;
  int width;

  app = GetApp();
  frame->top_banner->SetSize(0, 0, app->game->engine->renderer->GetWidth() * 0x10000, 0x2a0000);
  frame->top_banner->is_blended = 1;
  frame->top_banner->blend_mode = 1;
  frame->top_banner->SpriteRender(0);
  app2 = GetApp();
  frame->bottom_banner->SetSize(0, 0, app2->game->engine->renderer->GetWidth() * 0x10000, 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(frame->bottom_banner, 0, (app3->game->engine->renderer->GetHeight() - 22) << 16);
  frame->bottom_banner->is_blended = 1;
  frame->bottom_banner->blend_mode = 1;
  frame->bottom_banner->SpriteRender(0);
  corner_a.x = 0;
  corner_a.z = 0;
  corner_a.y = 0x11b0000;
  corner_b.x = 0;
  corner_b.y = 0x12c0000;
  corner_b.z = 0;
  corner_d.x = 0x1000000;
  corner_c.x = 0x1000000;
  corner_c.y = 0x11b0000;
  corner_c.z = 0;
  corner_d.y = 0x12c0000;
  corner_d.z = 0;
  frame->shade->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
  frame->shade->SetColour(1, 1, 1, 1);
  frame->shade->Render();
  radio_icon->SpriteRender(0);
  if (is_goal_open == 0) {
    if (goal_count != 0) {
      DrawRowBars(goal_count);
      highlight_bar->SetTextureRect(0, 0xdc0000, 0x1000000, 0xed0000);
      Sprite_SetPosition(highlight_bar, 0x80000, (19 * *(unsigned short *)&selection + 65) << 16);
      highlight_bar->SpriteRender(0);
      for (i = 0; goal_count > i; i++) {
        GetApp()->game->text->DrawText((char *)((int)this + 75 * i * 2 + 0x1727d), 0, 19 * i + 68, 2, 1);
      }
    } else {
      GetApp()->game->text->DrawText("No current goals.", 0, 87, 21, 1);
    }
  } else {
    GetApp()->game->text->DrawScrollingText(25, 50, 16, 0, 20);
  }
  app4 = GetApp();
  height = app4->game->engine->renderer->GetHeight();
  app5 = GetApp();
  width = app5->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("CLOSE (RSK)", width - 75, height - 12, 10, 0);
  return 1;
}

int PauseMenu::DrawHelpIndex() {
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_d;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  int height;
  App *app5;
  int width;
  App *app6;
  int height_2;
  App *app7;
  int width_2;

  app = GetApp();
  frame->top_banner->SetSize(0, 0, app->game->engine->renderer->GetWidth() * 0x10000, 0x2a0000);
  frame->top_banner->is_blended = 1;
  frame->top_banner->blend_mode = 1;
  frame->top_banner->SpriteRender(0);
  app2 = GetApp();
  frame->bottom_banner->SetSize(0, 0, app2->game->engine->renderer->GetWidth() * 0x10000, 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(frame->bottom_banner, 0, (app3->game->engine->renderer->GetHeight() - 22) << 16);
  frame->bottom_banner->is_blended = 1;
  frame->bottom_banner->blend_mode = 1;
  frame->bottom_banner->SpriteRender(0);
  corner_a.x = 0;
  corner_a.z = 0;
  corner_a.y = 0x11b0000;
  corner_b.x = 0;
  corner_b.y = 0x12c0000;
  corner_b.z = 0;
  corner_c.x = 0x1000000;
  corner_c.y = 0x11b0000;
  corner_c.z = 0;
  corner_d.x = 0x1000000;
  corner_d.y = 0x12c0000;
  corner_d.z = 0;
  frame->shade->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
  frame->shade->SetColour(1, 1, 1, 1);
  frame->shade->Render();
  radio_icon->SpriteRender(0);
  app4 = GetApp();
  height = app4->game->engine->renderer->GetHeight();
  app5 = GetApp();
  width = app5->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("CLOSE (RSK)", width - 75, height - 12, 10, 0);
  app6 = GetApp();
  height_2 = app6->game->engine->renderer->GetHeight();
  app7 = GetApp();
  width_2 = app7->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("SELECT", (width_2 >> 1) - 110, height_2 - 12, 10, 1);
  DrawRowBars(entry_count);
  highlight_bar->SetTextureRect(0, 0xdc0000, 0x1000000, 0xed0000);
  Sprite_SetPosition(highlight_bar, 0x80000, (19 * *(unsigned short *)&selection + 46) << 16);
  highlight_bar->SpriteRender(0);
  GetApp()->game->text->DrawText("NOTES", 0, 68, 2, 1);
  GetApp()->game->text->DrawText("WORLD OF RAPTURE", 0, 87, 2, 1);
  GetApp()->game->text->DrawText("SNACKS AND MEDICINALS", 0, 106, 2, 1);
  GetApp()->game->text->DrawText("WEAPONS", 0, 125, 2, 1);
  GetApp()->game->text->DrawText("AMMO", 0, 144, 2, 1);
  GetApp()->game->text->DrawText("SECURITY SYSTEM", 0, 163, 2, 1);
  return 1;
}

// Runs the pages shown after finishing a level, fading from one to the next.
int PauseMenu::DrawLevelComplete() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    ModelPosition model_position;
    int save_name;
  } together;
  auto &model_position = together.model_position;
  auto &save_name = together.save_name;
#else
  int save_name;
  ModelPosition model_position;
#endif
  int save_marker[2];
  char diary_text[80];
  char tonic_text[100];
  App *app;
  App *app2;
  App *app3;
  int height;
  App *app4;
  int column_x;
  App *app5;
  App *app6;
  App *app7;
  App *app8;
  App *app9;
  App *app10;
  int height_2;
  App *app11;
  int column_x_2;
  App *app12;
  int height_3;
  App *app13;
  int column_x_3;
  App *app14;
  int height_4;
  App *app15;
  int column_x_4;
  App *app16;
  int height_5;
  App *app17;
  int column_x_5;
  App *app18;
  int height_6;
  App *app19;
  int column_x_6;
  App *app20;
  int height_7;
  App *app21;
  int column_x_7;
  App *app22;
  int height_8;
  App *app23;
  int column_x_8;
  App *app24;
  int height_9;
  App *app25;
  int column_x_9;
  App *app26;
  int height_10;
  App *app27;
  int column_x_10;
  App *app28;
  int height_11;
  App *app29;
  int column_x_11;
  FileManager *file_manager;
  int save_file;
  int save_name_data;
  App *app30;
  App *app31;
  App *app32;
  App *app33;
  App *app34;
  int screen_width;
  App *app35;
  Hud *hud;
  App *app36;
  int message_shown;
  App *app37;
  int message_time;
  App *app38;
  App *app39;
  App *app40;
  App *app41;
  int height_12;
  App *app42;
  int column_x_12;
  App *app43;
  int height_13;
  App *app44;
  int height_14;
  App *app45;
  int height_15;
  App *app46;
  int height_16;
  App *app47;
  int height_17;
  App *app48;
  int old_time;
  int time;
  int next_page;
  App *app49;
  App *app50;
  App *app51;
  App *app52;
  App *app53;
  Vec3 *position_source;
  App *app54;
  int height_18;
  App *app55;
  int column_x_13;
  char *scrolled_y;
  App *app56;
  App *app57;
  App *app58;
  App *app59;
  App *app60;
  int height_19;
  App *app61;
  int column_x_14;
  App *app62;
  int height_20;
  App *app63;
  int width;
  short diary_total;
  App *app64;
  int height_21;
  App *app65;
  int column_x_15;
  App *app66;
  int row_y;
  App *app67;
  int width_2;
  int tonic_total;
  App *app68;
  int row_y_2;
  App *app69;
  int column_x_16;
  App *app70;
  int height_22;
  App *app71;
  int column_x_17;
  App *app72;
  BrewHelpers *helpers;
  App *app73;
  App *app74;
  int fade;
  int current_fade;
  int double_fade;
  int fade_distance;
  App *app75;
  FileManager *writer_a;
  FileManager *writer_b;
  FileManager *writer_c;
  FileManager *closer;

  GetApp()->game->level->fade_quad->SetColour(1, 1, 1, 1);
  GetApp()->game->level->fade_quad->is_blended = 0;
  app = GetApp();
  app->game->level->fade_quad->Render();
  switch (shown_page) {
  default:
  update_fade:;
    fade = page_scroll + 4096;
    page_scroll = fade;
    if (fade > 0x10000) {
      page_scroll = 0x1000a;
    }
    if (shown_page == 0) {
      break;
    }
    current_fade = page_scroll;
    if (current_fade <= 0 || current_fade >= 65526) {
      break;
    }
    GetApp()->game->text->Flush(0);
    double_fade = page_scroll * 2;
    fade_distance = 0x10000 - double_fade;
    if (fade_distance < 0) {
      fade_distance = double_fade - 0x10000;
    }
    GetApp()->game->level->fade_quad->SetColour(0, 0, 0, 0x10000 - fade_distance);
    GetApp()->game->level->fade_quad->is_blended = 1;
    app75 = GetApp();
    app75->game->level->fade_quad->Render();
    if (page_scroll <= 32768) {
      break;
    }
    *(signed char *)&shown_page = *(signed char *)&requested_page;
    break;
  case 0:
    page_scroll = 0x10000;
    shown_page = 1;
    goto update_fade;
  case 1:
    if (GetApp()->game->level->hud->is_radio_shown != 0) {
      GetApp()->game->level->hud->is_radio_shown = 0;
      GetApp()->game->level->hud->pending_dialogue_count = 0;
      GetApp()->game->level->hud->pending_dialogue_index = 0;
    }
    if (GetApp()->game->level->hud->is_diary_shown != 0) {
      GetApp()->game->level->hud->is_diary_shown = 0;
    }
    app59 = GetApp();
    app59->game->sound->Stop();
    GetApp()->game->screens->pause_background->SpriteRender(0);
    app60 = GetApp();
    height_19 = app60->game->engine->renderer->GetHeight();
    app61 = GetApp();
    column_x_14 = (app61->game->engine->renderer->GetWidth() >> 1) + 125;
    GetApp()->game->text->DrawText("LEVEL COMPLETE", column_x_14, height_19 - 250, 14, 1);
    app62 = GetApp();
    height_20 = app62->game->engine->renderer->GetHeight();
    app63 = GetApp();
    width = app63->game->engine->renderer->GetWidth();
    GetApp()->game->text->DrawText("Text Diaries Collected   : ", (width >> 1) - 90, (height_20 >> 1) - 10, 10, 0);
    diary_total = GetApp()->game->text_diary_total;
    SPRINTF(diary_text, " %01d Of %01d ", GetApp()->game->audio_diary_count, diary_total);
    app64 = GetApp();
    height_21 = app64->game->engine->renderer->GetHeight();
    app65 = GetApp();
    column_x_15 = (app65->game->engine->renderer->GetWidth() >> 1) + 50;
    GetApp()->game->text->DrawText(diary_text, column_x_15, (height_21 >> 1) - 10, 10, 0);
    app66 = GetApp();
    row_y = (app66->game->engine->renderer->GetHeight() >> 1) + 10;
    app67 = GetApp();
    width_2 = app67->game->engine->renderer->GetWidth();
    GetApp()->game->text->DrawText("Gene Tonics Collected  : ", (width_2 >> 1) - 90, row_y, 10, 0);
    tonic_total = GetApp()->game->level->tonic_total;
    SPRINTF(tonic_text, " %01d Of %01d ", GetApp()->game->level->tonics_collected, tonic_total);
    app68 = GetApp();
    row_y_2 = (app68->game->engine->renderer->GetHeight() >> 1) + 10;
    app69 = GetApp();
    column_x_16 = (app69->game->engine->renderer->GetWidth() >> 1) + 50;
    GetApp()->game->text->DrawText(tonic_text, column_x_16, row_y_2, 10, 0);
    app70 = GetApp();
    height_22 = app70->game->engine->renderer->GetHeight();
    app71 = GetApp();
    column_x_17 = (app71->game->engine->renderer->GetWidth() >> 1) + 125;
    GetApp()->game->text->DrawText("Press OK", column_x_17, height_22 - 20, 10, 1);
    app72 = GetApp();
    if (app72->game->input->IsKeyDown(KEY_SELECT) != 0) {
      if (GetApp()->game->level_number < 7) {
        GetApp()->game->radio_message_count = 0;
        GetApp()->game->audio_diary_count = 0;
        GetApp()->game->level->total_harvested = 0;
        *(unsigned char *)&GetApp()->game->level->total_rescued = 0;
        GetApp()->game->level->little_sister_count = 0;
        GetApp()->game->level->tonics_collected = 0;
        helpers = (BrewHelpers *)GET_HELPER();
        if (GetApp()->game->downloads->RequireLevelFiles(0) != 0) {
          helpers->GetAppInstance()->game->level->is_first_choice = 1;
          GetApp()->game->level->ChangeState(26, 10);
          GetApp()->game->QueueKeyRelease(KEY_SELECT);
        } else {
          helpers->GetAppInstance()->game->level->ChangeState(21, 10);
        consume_ok:;
          GetApp()->game->QueueKeyRelease(KEY_SELECT);
          goto check_back;
        }
      } else {
        SetPage(2);
        goto consume_ok;
      }
    } else {
    check_back:;
      app73 = GetApp();
      if (app73->game->input->IsKeyDown(KEY_CLEAR) != 0) {
        if (GetApp()->game->state != 3) {
          app74 = GetApp();
          app74->game->input->ClearAllKeys();
        }
        GetApp()->game->SetState(3);
        app8 = GetApp();
        app8->game->QueueKeyRelease(KEY_CLEAR);
      }
      goto update_fade;
    }
    break;
  case 2:
    app51 = GetApp();
    app51->game->sound->Play(82);
    app52 = GetApp();
    banner_sprite->SetSize(0, 0, app52->game->renderer->GetWidth() * 0x10000, 0xaa0000);
    Sprite_SetPosition(banner_sprite, 0, 0x1e0000);
    character_sprite->SetSize(0, 0, 0xaa0000, 0xaa0000);
    app53 = GetApp();
    Sprite_SetPosition(character_sprite,
                       ((app53->game->renderer->GetWidth() - (character_sprite->width >> 16)) >> 1) * 0x10000,
                       0x1e0000);
    character_sprite->SetPosition(0, NULL, (char *)character_position.z);
    position_source = (Vec3 *)((int)character_sprite + 140);
    model_position.unknown_0 = position_source->x;
    model_position.unknown_4 = position_source->y;
    save_name = position_source->z;
    character_position.Copy2((Vec3 *)&model_position);
    if (is_confirmed == 0) {
      app54 = GetApp();
      height_18 = app54->game->engine->renderer->GetHeight();
      app55 = GetApp();
      column_x_13 = (app55->game->engine->renderer->GetWidth() >> 1) + 125;
      GetApp()->game->text->DrawText("Press OK to go to Fort Frolic", column_x_13, height_18 - 30, 10, 1);
    }
    if (is_confirmed != 0) {
      if (page_timer == 40) {
        page_timer = 0;
        SetPage(3);
      }
      if (page_timer >= 40) {
        page_timer = 0;
      } else {
        page_timer++;
      }
      if (page_timer < 15) {
        scrolled_y = (char *)(character_position.z + 0x140000);
      } else {
        scrolled_y = (char *)(character_position.z + 0x320000);
      }
      character_position.z = (int)scrolled_y;
    }
    banner_sprite->SpriteRender(0);
    character_sprite->SpriteRender(1);
    app56 = GetApp();
    if (app56->game->input->IsKeyDown(KEY_SELECT) != 0) {
      is_confirmed = 1;
      GetApp()->game->QueueKeyRelease(KEY_SELECT);
    }
    app57 = GetApp();
    if (app57->game->input->IsKeyDown(KEY_CLEAR) != 0) {
      if (GetApp()->game->state != 3) {
        app58 = GetApp();
        app58->game->input->ClearAllKeys();
      }
      GetApp()->game->SetState(3);
      app8 = GetApp();
      app8->game->QueueKeyRelease(KEY_CLEAR);
    }
    goto update_fade;
  case 3:
    app40 = GetApp();
    app40->game->sound->Play(82);
    app41 = GetApp();
    height_12 = app41->game->engine->renderer->GetHeight();
    app42 = GetApp();
    column_x_12 = (app42->game->engine->renderer->GetWidth() >> 1) + 125;
    GetApp()->game->text->DrawText("FORT FROLIC", column_x_12, height_12 - 235, 13, 1);
    app43 = GetApp();
    height_13 = app43->game->renderer->GetHeight();
    GetApp()->game->text->DrawText("Why worship a flag or a God, when we", 10, height_13 - 100, 10, 0);
    app44 = GetApp();
    height_14 = app44->game->renderer->GetHeight();
    GetApp()->game->text->DrawText("can worship that which is best in us:", 10, height_14 - 85, 10, 0);
    app45 = GetApp();
    height_15 = app45->game->renderer->GetHeight();
    GetApp()->game->text->DrawText("our will to be great.", 10, height_15 - 70, 10, 0);
    app46 = GetApp();
    height_16 = app46->game->renderer->GetHeight();
    GetApp()->game->text->DrawText("- Andrew Ryan", 140, height_16 - 50, 10, 0);
    app47 = GetApp();
    height_17 = app47->game->renderer->GetHeight();
    app48 = GetApp();
    quote_backdrop->SetSize(0, 0, app48->game->renderer->GetWidth() * 0x10000, height_17 * 0x10000);
    quote_backdrop->SpriteRender(0);
    old_time = page_timer;
    time = old_time + 1;
    page_timer = time;
    if (old_time == 99) {
      is_confirmed = 0;
      time = 0;
      next_page = 4;
      page_timer = time;
      SetPage(next_page);
    }
    app49 = GetApp();
    if (app49->game->input->IsKeyDown(KEY_CLEAR) != 0) {
      if (GetApp()->game->state != 3) {
        app50 = GetApp();
        app50->game->input->ClearAllKeys();
      }
      GetApp()->game->SetState(3);
      app8 = GetApp();
      app8->game->QueueKeyRelease(KEY_CLEAR);
    }
    goto update_fade;
  case 4:
    app33 = GetApp();
    app33->game->sound->Play(82);
    app34 = GetApp();
    screen_width = app34->game->renderer->GetWidth();
    app35 = GetApp();
    results_backdrop->SetSize(0, 0, app35->game->renderer->GetWidth() * 0x10000, screen_width * 0x10000);
    results_backdrop->SpriteRender(0);
    if (is_confirmed == 0) {
      is_confirmed = 1;
      hud = GetApp()->game->level->hud;
      *(short *)((int)hud + GetApp()->game->level->hud->pending_dialogue_count * 8 + 0x111ec) = 13;
      app36 = GetApp();
      *(signed char *)&app36->game->level->hud->pending_dialogue_count =
          app36->game->level->hud->pending_dialogue_count + 1;
      GetApp()->game->level->hud->Update();
    }
    if (GetApp()->game->level->hud->is_radio_shown == 0 && GetApp()->game->level->hud->pending_dialogue_count == 0) {
      message_shown = is_message_shown;
      if (message_shown == 0) {
        is_message_shown = 1;
        GetApp()->game->level->hud->ShowHint();
        app37 = GetApp();
        app37->game->sound->Play(76);
      }
    }
    GetApp()->game->level->hud->Update();
    message_time = page_timer + 1;
    page_timer = message_time;
    if (message_time - 256 == 19) {
      page_timer = 0;
      SetPage(5);
    }
    app38 = GetApp();
    if (app38->game->input->IsKeyDown(KEY_CLEAR) != 0) {
      if (GetApp()->game->state != 3) {
        app39 = GetApp();
        app39->game->input->ClearAllKeys();
      }
      GetApp()->game->SetState(3);
      app8 = GetApp();
      app8->game->QueueKeyRelease(KEY_CLEAR);
    }
    goto update_fade;
  case 5:
    app9 = GetApp();
    app9->game->sound->Play(82);
    GetApp()->game->screens->pause_background->SpriteRender(0);
    app10 = GetApp();
    height_2 = app10->game->engine->renderer->GetHeight();
    app11 = GetApp();
    column_x_2 = (app11->game->engine->renderer->GetWidth() >> 1) + 125;
    GetApp()->game->text->DrawText("End of Part 1", column_x_2, height_2 - 250, 14, 1);
    app12 = GetApp();
    height_3 = app12->game->engine->renderer->GetHeight();
    app13 = GetApp();
    column_x_3 = (app13->game->engine->renderer->GetWidth() >> 1) + 125;
    GetApp()->game->text->DrawText("Find and kill Ryan!", column_x_3, height_3 - 210, 21, 1);
    app14 = GetApp();
    height_4 = app14->game->engine->renderer->GetHeight();
    app15 = GetApp();
    column_x_4 = (app15->game->engine->renderer->GetWidth() >> 1) + 125;
    GetApp()->game->text->DrawText("Uncover the dark secrets", column_x_4, height_4 - 195, 21, 1);
    app16 = GetApp();
    height_5 = app16->game->engine->renderer->GetHeight();
    app17 = GetApp();
    column_x_5 = (app17->game->engine->renderer->GetWidth() >> 1) + 125;
    GetApp()->game->text->DrawText("of the city!", column_x_5, height_5 - 180, 21, 1);
    app18 = GetApp();
    height_6 = app18->game->engine->renderer->GetHeight();
    app19 = GetApp();
    column_x_6 = (app19->game->engine->renderer->GetWidth() >> 1) + 125;
    GetApp()->game->text->DrawText("Fulfill your destiny!", column_x_6, height_6 - 165, 21, 1);
    app20 = GetApp();
    height_7 = app20->game->engine->renderer->GetHeight();
    app21 = GetApp();
    column_x_7 = (app21->game->engine->renderer->GetWidth() >> 1) + 125;
    GetApp()->game->text->DrawText("Download the final act", column_x_7, height_7 - 120, 21, 1);
    app22 = GetApp();
    height_8 = app22->game->engine->renderer->GetHeight();
    app23 = GetApp();
    column_x_8 = (app23->game->engine->renderer->GetWidth() >> 1) + 125;
    GetApp()->game->text->DrawText("of this game - ", column_x_8, height_8 - 105, 21, 1);
    app24 = GetApp();
    height_9 = app24->game->engine->renderer->GetHeight();
    app25 = GetApp();
    column_x_9 = (app25->game->engine->renderer->GetWidth() >> 1) + 125;
    GetApp()->game->text->DrawText("BioShock 3D - The Finale - ", column_x_9, height_9 - 90, 21, 1);
    app26 = GetApp();
    height_10 = app26->game->engine->renderer->GetHeight();
    app27 = GetApp();
    column_x_10 = (app27->game->engine->renderer->GetWidth() >> 1) + 125;
    GetApp()->game->text->DrawText("to continue your adventure.", column_x_10, height_10 - 75, 21, 1);
    app28 = GetApp();
    height_11 = app28->game->engine->renderer->GetHeight();
    app29 = GetApp();
    column_x_11 = (app29->game->engine->renderer->GetWidth() >> 1) + 125;
    GetApp()->game->text->DrawText("Press OK", column_x_11, height_11 - 20, 10, 1);
    if (GetApp()->game->level->is_part_finished == 0) {
      GetApp()->game->level->is_part_finished = 1;
      GetApp()->game->save->WritePlayer(100);
    }
    file_manager = GetApp()->game->engine->files;
    String_CreateLimited((String *)&save_name, "savedata.dat", NULL);
    save_file = file_manager->Open(&save_name, 2);
    save_name_data = save_name;
    FREE(save_name_data);
    memcpy(save_marker, "NEW", 20);
    writer_a = file_manager;
    writer_a->Write(save_file, (int)save_marker, 10);
    writer_b = file_manager;
    writer_b->Write(save_file, (int)"NOT1", 10);
    writer_c = file_manager;
    writer_c->Write(save_file, (int)"NOT2", 10);
    closer = file_manager;
    closer->Close((File *)save_file);
    app30 = GetApp();
    if (app30->game->input->IsKeyDown(KEY_SELECT) != 0) {
      SetPage(6);
      GetApp()->game->QueueKeyRelease(KEY_SELECT);
    }
    app31 = GetApp();
    if (app31->game->input->IsKeyDown(KEY_CLEAR) != 0) {
      if (GetApp()->game->state != 3) {
        app32 = GetApp();
        app32->game->input->ClearAllKeys();
      }
      GetApp()->game->SetState(3);
      app8 = GetApp();
      app8->game->QueueKeyRelease(KEY_CLEAR);
    }
    goto update_fade;
  case 6:
    app2 = GetApp();
    app2->game->sound->Play(82);
    GetApp()->game->screens->pause_background->SpriteRender(0);
    app3 = GetApp();
    height = app3->game->engine->renderer->GetHeight();
    app4 = GetApp();
    column_x = (app4->game->engine->renderer->GetWidth() >> 1) + 125;
    GetApp()->game->text->DrawText("PASSWORD", column_x, height - 250, 14, 1);
    GetApp()->game->DrawPassword();
    app5 = GetApp();
    if (app5->game->input->IsKeyDown(KEY_SELECT) != 0) {
      GetApp()->game->level->tonics_collected = 0;
      GetApp()->game->SetState(4);
      GetApp()->game->screens->ChangeScreen(4);
      GetApp()->game->QueueKeyRelease(KEY_SELECT);
    }
    app6 = GetApp();
    if (app6->game->input->IsKeyDown(KEY_CLEAR) != 0) {
      if (GetApp()->game->state != 3) {
        app7 = GetApp();
        app7->game->input->ClearAllKeys();
      }
      GetApp()->game->SetState(3);
      app8 = GetApp();
      app8->game->QueueKeyRelease(KEY_CLEAR);
    }
    goto update_fade;
  }
  return 1;
}

int PauseMenu::DrawLoadConfirm() {
  App *app;
  int title_height;
  App *app2;
  int question_height;
  BrewHelpers *helpers;
  App *app3;
  int yes_y;
  App *app4;
  int yes_x;
  TextDrawer *yes_drawer;
  App *app5;
  App *app6;
  int yes_style;
  BrewHelpers *helpers2;
  App *app7;
  int no_y;
  App *app8;
  int no_x;
  TextDrawer *no_drawer;
  App *app9;
  App *app10;
  int no_style;

  GetApp()->game->screens->pause_background->SpriteRender(0);
  app = GetApp();
  title_height = app->game->engine->renderer->GetHeight();
  GetApp()->game->text->DrawText("Your current progress will be lost, ", 0, (title_height >> 1) - 20, 14, 1);
  app2 = GetApp();
  question_height = app2->game->engine->renderer->GetHeight();
  GetApp()->game->text->DrawText("Are you sure you want to continue\?", 0, question_height >> 1, 14, 1);
  helpers = (BrewHelpers *)GET_HELPER();
  if (*(unsigned short *)&selection == 1) {
    app3 = helpers->GetAppInstance();
    yes_y = (app3->game->engine->renderer->GetHeight() >> 1) + 25;
    app4 = GetApp();
    yes_x = app4->game->engine->renderer->GetWidth() >> 1;
    yes_style = 13;
    yes_drawer = GetApp()->game->text;
  } else {
    app5 = helpers->GetAppInstance();
    yes_y = (app5->game->engine->renderer->GetHeight() >> 1) + 25;
    app6 = GetApp();
    yes_x = app6->game->engine->renderer->GetWidth() >> 1;
    yes_drawer = GetApp()->game->text;
    yes_style = 14;
  }
  yes_drawer->DrawText("YES", yes_x, yes_y, yes_style, 1);
  helpers2 = (BrewHelpers *)GET_HELPER();
  if (*(unsigned short *)&selection == 2) {
    app7 = helpers2->GetAppInstance();
    no_y = (app7->game->engine->renderer->GetHeight() >> 1) + 40;
    app8 = GetApp();
    no_x = app8->game->engine->renderer->GetWidth() >> 1;
    no_style = 13;
    no_drawer = GetApp()->game->text;
  } else {
    app9 = helpers2->GetAppInstance();
    no_y = (app9->game->engine->renderer->GetHeight() >> 1) + 40;
    app10 = GetApp();
    no_x = app10->game->engine->renderer->GetWidth() >> 1;
    no_drawer = GetApp()->game->text;
    no_style = 14;
  }
  no_drawer->DrawText("NO", no_x, no_y, no_style, 1);
  return 1;
}

// Draws the pause menu with money, Adam and the Little Sister tally, offering Load only if a save exists.
int PauseMenu::DrawMainMenu() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int save_name;
    int scratch[4];
    int amount;
    char digits[100];
    char amount_text[8];
  } together;
  auto &save_name = together.save_name;
  auto &scratch = together.scratch;
  auto &amount = together.amount;
  auto &digits = together.digits;
  auto &amount_text = together.amount_text;
#else
  char amount_text[8];
  char digits[100];
  int amount;
  int scratch[4];
  int save_name;
#endif
  App *app;
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  BrewHelpers *helpers3;
  App *app2;
  int dollar_y;
  App *app3;
  int dollar_x;
  int dollar_digit;
  BrewHelpers *helpers4;
  BrewHelpers *helpers5;
  BrewHelpers *helpers6;
  App *app4;
  int adam_y;
  App *app5;
  int adam_x;
  int adam_digit;
  int remaining_sisters;
  unsigned char second_sister_count;
  App *app6;
  int icon_x;
  int i;
  unsigned int j;
  int k;
  App *app7;
  int screen_height;
  FileManager *file_manager;
  int save_file;
  int save_name_data;
  App *app8;
  App *app9;
  unsigned short top_selection;
  App *(*get_app)(...);
  TextDrawer *drawer;
  int style;
  BrewHelpers *helpers7;
  TextDrawer *drawer_2;
  int style_2;
  BrewHelpers *helpers8;
  TextDrawer *drawer_3;
  int style_3;
  BrewHelpers *helpers9;
  TextDrawer *drawer_4;
  int style_4;
  BrewHelpers *helpers10;
  TextDrawer *drawer_5;
  int style_5;
  BrewHelpers *helpers11;
  TextDrawer *drawer_6;
  int style_6;
  BrewHelpers *helpers12;
  TextDrawer *drawer_7;
  int style_7;
  unsigned short top_auto_lock;
  App *(*get_app_2)(...);
  TextDrawer *drawer_8;
  App *(*get_app_3)(...);
  int style_8;
  char *label;
  BrewHelpers *helpers13;
  App *app10;
  App *app11;
  App *(*get_app_4)(...);
  TextDrawer *drawer_9;
  int style_9;
  BrewHelpers *helpers14;
  TextDrawer *drawer_10;
  int style_10;
  BrewHelpers *helpers15;
  TextDrawer *drawer_11;
  int style_11;
  BrewHelpers *helpers16;
  TextDrawer *drawer_12;
  int style_12;
  BrewHelpers *helpers17;
  TextDrawer *drawer_13;
  int style_13;
  unsigned short low_selection;
  App *(*get_app_5)(...);
  App *app12;
  App *app13;
  App *(*get_app_6)(...);
  TextDrawer *drawer_14;
  int style_14;
  BrewHelpers *helpers18;
  TextDrawer *drawer_15;
  int style_15;
  BrewHelpers *helpers19;
  TextDrawer *drawer_16;
  int style_16;
  unsigned short low_auto_lock;
  App *(*get_app_7)(...);
  TextDrawer *drawer_17;
  App *(*get_app_8)(...);
  int style_17;
  char *label_2;
  BrewHelpers *helpers20;
  TextDrawer *last_drawer;
  int last_style;
  char *last_label;
  App *app14;
  int amount_data;
  int result;
  App *app15;
  int other_height;
  App *app16;
  int other_width;
  App *app17;
  int second_height;
  App *app18;
  int second_width;
  App *app19;
  int first_height;
  App *app20;
  int first_width;

  app = GetApp();
  app->game->sound->Stop();
  GetApp()->game->screens->pause_background->SpriteRender(0);
  if (UpdateResume(0) != 0) {
    return 0;
  }
  money_icons->SetSize(0, 0, 0x380000, 0x220000);
  money_icons->SetTextureRect(0, 0, 0x380000, 0x220000);
  Sprite_SetPosition(money_icons, 0x50000, 0xa0000);
  ((int *)money_icons)[46] = 1;
  money_icons->blend_mode = 1;
  money_icons->SpriteRender(0);
  money_icons->SetSize(0, 0, 0x470000, 0x1b0000);
  money_icons->SetTextureRect(0x3a0000, 0, 0x810000, 0x1b0000);
  Sprite_SetPosition(money_icons, 0xa70000, 0xc0000);
  ((int *)money_icons)[46] = 1;
  money_icons->blend_mode = 1;
  money_icons->SpriteRender(0);
  helpers = (BrewHelpers *)GET_HELPER();
  if (GetApp()->game->level->player->inventory.dollars < 10) {
    SPRINTF(amount_text, "000%d", helpers->GetAppInstance()->game->level->player->inventory.dollars);
  } else {
    helpers2 = (BrewHelpers *)GET_HELPER();
    if (helpers->GetAppInstance()->game->level->player->inventory.dollars < 100) {
      SPRINTF(amount_text, "00%d", helpers2->GetAppInstance()->game->level->player->inventory.dollars);
    } else {
      helpers3 = (BrewHelpers *)GET_HELPER();
      if (helpers2->GetAppInstance()->game->level->player->inventory.dollars < 1000) {
        SPRINTF(amount_text, "0%d", helpers3->GetAppInstance()->game->level->player->inventory.dollars);
      } else {
        SPRINTF(amount_text, "%d", helpers3->GetAppInstance()->game->level->player->inventory.dollars);
      }
    }
  }
  scratch[3] = (int)amount_text;
  amount = 0;
  scratch[1] = (int)amount_text;
  scratch[2] = 0;
  *scratch = (int)amount_text;
  ((String *)&amount)->AssignLimited((ImageSource *)scratch, 0);
  if (scratch[2] != 0) {
    operator delete[]((void *)scratch[1]);
  }
  STRCPY(digits, ((String *)&amount)->GetText());
  dollar_digit = 0;
  do {
    app2 = GetApp();
    dollar_y = 20 * app2->game->engine->renderer->GetHeight();
    app3 = GetApp();
    dollar_x = 12 * app3->game->engine->renderer->GetWidth();
    GetApp()->game->text->DrawTextShadowed(
        digits[dollar_digit], ((int)(dollar_x + ((unsigned int)(dollar_x >> 31) >> 24)) >> 8) + dollar_digit * 12,
        (int)(dollar_y + ((unsigned int)(dollar_y >> 31) >> 24)) >> 8, 17, NULL);
    dollar_digit = (short)(dollar_digit + 1);
  } while (dollar_digit < 4);
  amount_text[6] = 0;
  STRCPY(digits, blank_goal_text);
  ((String *)&amount)->AssignText((char *)blank_goal_text);
  helpers4 = (BrewHelpers *)GET_HELPER();
  if (GetApp()->game->level->player->inventory.adam < 10) {
    SPRINTF(amount_text, "000%d", helpers4->GetAppInstance()->game->level->player->inventory.adam);
  } else {
    helpers5 = (BrewHelpers *)GET_HELPER();
    if (helpers4->GetAppInstance()->game->level->player->inventory.adam < 100) {
      SPRINTF(amount_text, "00%d", helpers5->GetAppInstance()->game->level->player->inventory.adam);
    } else {
      helpers6 = (BrewHelpers *)GET_HELPER();
      if (helpers5->GetAppInstance()->game->level->player->inventory.adam < 1000) {
        SPRINTF(amount_text, "0%d", helpers6->GetAppInstance()->game->level->player->inventory.adam);
      } else {
        SPRINTF(amount_text, "%d", helpers6->GetAppInstance()->game->level->player->inventory.adam);
      }
    }
  }
  ((String *)&amount)->AssignText(amount_text);
  STRCPY(digits, ((String *)&amount)->GetText());
  adam_digit = 0;
  do {
    app4 = GetApp();
    adam_y = 18 * app4->game->engine->renderer->GetHeight();
    app5 = GetApp();
    adam_x = 198 * app5->game->engine->renderer->GetWidth();
    GetApp()->game->text->DrawTextShadowed(
        digits[adam_digit], ((int)(adam_x + ((unsigned int)(adam_x >> 31) >> 24)) >> 8) + adam_digit * 12,
        (int)(adam_y + ((unsigned int)(adam_y >> 31) >> 24)) >> 8, 17, NULL);
    adam_digit = (short)(adam_digit + 1);
  } while (adam_digit < 4);
  remaining_sisters = GetApp()->game->level->little_sister_count;
  scratch[3] = GetApp()->game->level->total_harvested;
  second_sister_count = GetApp()->game->level->total_rescued;
  app6 = GetApp();
  icon_x = (app6->game->engine->renderer->GetWidth() >> 1) - 18;
  for (i = 0; (unsigned int)i < (unsigned int)scratch[3]; i = (unsigned int)i + 1 & 255) {
    sister_icon = GetApp()->game->level->GetIconSprite(46, 36);
    app19 = GetApp();
    first_height = app19->game->engine->renderer->GetHeight();
    app20 = GetApp();
    first_width = app20->game->engine->renderer->GetWidth() * icon_x;
    Sprite_SetPosition(sister_icon, ((int)(first_width + ((unsigned int)(first_width >> 31) >> 24)) >> 8) * 0x10000,
                       (first_height - 55) << 16);
    sister_icon->SpriteRender(0);
    remaining_sisters = (remaining_sisters - 1) & 255;
    icon_x += 36;
  }
  for (j = 0; j < second_sister_count; j = (j + 1) & 255) {
    sister_icon = GetApp()->game->level->GetIconSprite(47, 36);
    app17 = GetApp();
    second_height = app17->game->engine->renderer->GetHeight();
    app18 = GetApp();
    second_width = app18->game->engine->renderer->GetWidth() * icon_x;
    Sprite_SetPosition(sister_icon, ((int)(second_width + ((unsigned int)(second_width >> 31) >> 24)) >> 8) * 0x10000,
                       (second_height - 55) << 16);
    sister_icon->SpriteRender(0);
    remaining_sisters = (remaining_sisters - 1) & 255;
    icon_x += 36;
  }
  for (k = 0; k < remaining_sisters; k = (short)(k + 1)) {
    sister_icon = GetApp()->game->level->GetIconSprite(48, 36);
    app15 = GetApp();
    other_height = app15->game->engine->renderer->GetHeight();
    app16 = GetApp();
    other_width = app16->game->engine->renderer->GetWidth() * icon_x;
    Sprite_SetPosition(sister_icon, ((int)(other_width + ((unsigned int)(other_width >> 31) >> 24)) >> 8) * 0x10000,
                       (other_height - 55) << 16);
    sister_icon->SpriteRender(0);
    icon_x += 36;
  }
  if ((remaining_sisters | scratch[3] | second_sister_count) != 0) {
    app7 = GetApp();
    screen_height = app7->game->engine->renderer->GetHeight();
    GetApp()->game->text->DrawText("Little Sisters In This Level", 0, screen_height - 13, 13, 1);
  }
  file_manager = GetApp()->game->engine->files;
  String_CreateLimited((String *)&save_name, "savedata.dat", NULL);
  save_file = file_manager->Open(&save_name, 2);
  save_name_data = save_name;
  FREE(save_name_data);
  app8 = GetApp();
  app8->game->engine->files->Seek(save_file, 0, 30);
  app9 = GetApp();
  app9->game->engine->files->Read(save_file, (int)scratch, 10);
  top_selection = selection;
  if (STRCMP(scratch, "SAVED") != 0) {
    get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
    if (top_selection == 1) {
      style = 13;
      drawer = get_app()->game->text;
    } else {
      drawer = get_app()->game->text;
      style = 14;
    }
    drawer->DrawText("RESUME", 0, 70, style, 1);
    helpers7 = (BrewHelpers *)GET_HELPER();
    if (*(unsigned short *)&selection == 2) {
      style_2 = 13;
      drawer_2 = helpers7->GetAppInstance()->game->text;
    } else {
      drawer_2 = helpers7->GetAppInstance()->game->text;
      style_2 = 14;
    }
    drawer_2->DrawText("MAP", 0, 90, style_2, 1);
    helpers8 = (BrewHelpers *)GET_HELPER();
    if (*(unsigned short *)&selection == 3) {
      style_3 = 13;
      drawer_3 = helpers8->GetAppInstance()->game->text;
    } else {
      drawer_3 = helpers8->GetAppInstance()->game->text;
      style_3 = 14;
    }
    drawer_3->DrawText("GOALS", 0, 110, style_3, 1);
    helpers9 = (BrewHelpers *)GET_HELPER();
    if (*(unsigned short *)&selection == 4) {
      style_4 = 13;
      drawer_4 = helpers9->GetAppInstance()->game->text;
    } else {
      drawer_4 = helpers9->GetAppInstance()->game->text;
      style_4 = 14;
    }
    drawer_4->DrawText("MESSAGES", 0, 130, style_4, 1);
    helpers10 = (BrewHelpers *)GET_HELPER();
    if (*(unsigned short *)&selection == 5) {
      style_5 = 13;
      drawer_5 = helpers10->GetAppInstance()->game->text;
    } else {
      drawer_5 = helpers10->GetAppInstance()->game->text;
      style_5 = 14;
    }
    drawer_5->DrawText("HELP", 0, 150, style_5, 1);
    if (GetApp()->game->level_number < 7) {
      helpers11 = (BrewHelpers *)GET_HELPER();
      if (*(unsigned short *)&selection == 6) {
        style_6 = 13;
        drawer_6 = helpers11->GetAppInstance()->game->text;
      } else {
        drawer_6 = helpers11->GetAppInstance()->game->text;
        style_6 = 14;
      }
      drawer_6->DrawText("SAVE", 0, 170, style_6, 1);
    } else {
      GetApp()->game->text->SetGreyedOut();
      GetApp()->game->text->DrawText("SAVE", 0, 170, 14, 1);
      GetApp()->game->text->ClearGreyedOut();
    }
    helpers12 = (BrewHelpers *)GET_HELPER();
    if (*(unsigned short *)&selection == 7) {
      style_7 = 13;
      drawer_7 = helpers12->GetAppInstance()->game->text;
    } else {
      drawer_7 = helpers12->GetAppInstance()->game->text;
      style_7 = 14;
    }
    drawer_7->DrawText("OPTIONS", 0, 190, style_7, 1);
    top_auto_lock = is_auto_lock_on;
    if (*(unsigned short *)&selection == 8) {
      get_app_2 = (App * (*)(...)) GET_HELPER()->GetAppInstance;
      if (top_auto_lock == 1) {
        style_8 = 13;
        drawer_8 = get_app_2()->game->text;
        label = "AutoLock On";
      } else {
        style_8 = 13;
        drawer_8 = get_app_2()->game->text;
        label = "AutoLock Off";
      }
    } else {
      get_app_3 = (App * (*)(...)) GET_HELPER()->GetAppInstance;
      if (top_auto_lock == 1) {
        drawer_8 = get_app_3()->game->text;
        style_8 = 14;
        label = "AutoLock On";
      } else {
        drawer_8 = get_app_3()->game->text;
        style_8 = 14;
        label = "AutoLock Off";
      }
    }
    drawer_8->DrawText(label, 0, 210, style_8, 1);
    helpers13 = (BrewHelpers *)GET_HELPER();
    if (*(unsigned short *)&selection == 9) {
      app10 = helpers13->GetAppInstance();
      last_label = "QUIT TO MAIN MENU";
      last_drawer = app10->game->text;
      last_style = 13;
    } else {
      app11 = helpers13->GetAppInstance();
      last_label = "QUIT TO MAIN MENU";
      last_drawer = app11->game->text;
      last_style = 14;
    }
  } else {
    get_app_4 = (App * (*)(...)) GET_HELPER()->GetAppInstance;
    if (top_selection == 1) {
      style_9 = 13;
      drawer_9 = get_app_4()->game->text;
    } else {
      drawer_9 = get_app_4()->game->text;
      style_9 = 14;
    }
    drawer_9->DrawText("RESUME", 0, 50, style_9, 1);
    helpers14 = (BrewHelpers *)GET_HELPER();
    if (*(unsigned short *)&selection == 2) {
      style_10 = 13;
      drawer_10 = helpers14->GetAppInstance()->game->text;
    } else {
      drawer_10 = helpers14->GetAppInstance()->game->text;
      style_10 = 14;
    }
    drawer_10->DrawText("MAP", 0, 70, style_10, 1);
    helpers15 = (BrewHelpers *)GET_HELPER();
    if (*(unsigned short *)&selection == 3) {
      style_11 = 13;
      drawer_11 = helpers15->GetAppInstance()->game->text;
    } else {
      drawer_11 = helpers15->GetAppInstance()->game->text;
      style_11 = 14;
    }
    drawer_11->DrawText("GOALS", 0, 90, style_11, 1);
    helpers16 = (BrewHelpers *)GET_HELPER();
    if (*(unsigned short *)&selection == 4) {
      style_12 = 13;
      drawer_12 = helpers16->GetAppInstance()->game->text;
    } else {
      drawer_12 = helpers16->GetAppInstance()->game->text;
      style_12 = 14;
    }
    drawer_12->DrawText("MESSAGES", 0, 110, style_12, 1);
    helpers17 = (BrewHelpers *)GET_HELPER();
    if (*(unsigned short *)&selection == 5) {
      style_13 = 13;
      drawer_13 = helpers17->GetAppInstance()->game->text;
    } else {
      drawer_13 = helpers17->GetAppInstance()->game->text;
      style_13 = 14;
    }
    drawer_13->DrawText("HELP", 0, 130, style_13, 1);
    low_selection = selection;
    if (GetApp()->game->level_number < 7) {
      get_app_5 = (App * (*)(...)) GET_HELPER()->GetAppInstance;
      if (low_selection == 6) {
        app12 = get_app_5();
        drawer_14 = app12->game->text;
        style_14 = 13;
      } else {
        app13 = get_app_5();
        drawer_14 = app13->game->text;
        style_14 = 14;
      }
    } else {
      get_app_6 = (App * (*)(...)) GET_HELPER()->GetAppInstance;
      if (low_selection == 6) {
        app12 = get_app_6();
        drawer_14 = app12->game->text;
        style_14 = 13;
      } else {
        get_app_6()->game->text->SetColour(0, 255, 0, 0);
        app13 = GetApp();
        drawer_14 = app13->game->text;
        style_14 = 14;
      }
    }
    drawer_14->DrawText("SAVE", 0, 150, style_14, 1);
    helpers18 = (BrewHelpers *)GET_HELPER();
    if (*(unsigned short *)&selection == 7) {
      style_15 = 13;
      drawer_15 = helpers18->GetAppInstance()->game->text;
    } else {
      drawer_15 = helpers18->GetAppInstance()->game->text;
      style_15 = 14;
    }
    drawer_15->DrawText("LOAD", 0, 170, style_15, 1);
    helpers19 = (BrewHelpers *)GET_HELPER();
    if (*(unsigned short *)&selection == 8) {
      style_16 = 13;
      drawer_16 = helpers19->GetAppInstance()->game->text;
    } else {
      drawer_16 = helpers19->GetAppInstance()->game->text;
      style_16 = 14;
    }
    drawer_16->DrawText("OPTIONS", 0, 190, style_16, 1);
    low_auto_lock = is_auto_lock_on;
    if (*(unsigned short *)&selection == 9) {
      get_app_7 = (App * (*)(...)) GET_HELPER()->GetAppInstance;
      if (low_auto_lock == 1) {
        style_17 = 13;
        drawer_17 = get_app_7()->game->text;
        label_2 = "AutoLock On";
      } else {
        style_17 = 13;
        drawer_17 = get_app_7()->game->text;
        label_2 = "AutoLock Off";
      }
    } else {
      get_app_8 = (App * (*)(...)) GET_HELPER()->GetAppInstance;
      if (low_auto_lock == 1) {
        drawer_17 = get_app_8()->game->text;
        style_17 = 14;
        label_2 = "AutoLock On";
      } else {
        drawer_17 = get_app_8()->game->text;
        style_17 = 14;
        label_2 = "AutoLock Off";
      }
    }
    drawer_17->DrawText(label_2, 0, 210, style_17, 1);
    helpers20 = (BrewHelpers *)GET_HELPER();
    if (*(unsigned short *)&selection == 10) {
      app10 = helpers20->GetAppInstance();
      last_label = "QUIT_TO_MAIN_MENU";
      last_drawer = app10->game->text;
      last_style = 13;
    } else {
      app11 = helpers20->GetAppInstance();
      last_label = "QUIT_TO_MAIN_MENU";
      last_drawer = app11->game->text;
      last_style = 14;
    }
  }
  last_drawer->DrawText(last_label, 0, 230, last_style, 1);
  if (save_file != 0) {
    app14 = GetApp();
    app14->game->engine->files->Close((File *)save_file);
  }
  amount_data = amount;
  result = 1;
  FREE(amount_data);
  return result;
}

int PauseMenu::DrawMap() {
  int strip_y;
  App *app;
  App *app2;

  map_background->SpriteRender(0);
  frame->Render();
  strip_y = 42;
  do {
    Sprite_SetPosition(map_popup, 0, strip_y * 0x10000);
    ((int *)map_popup)[46] = 1;
    map_popup->blend_mode = 1;
    map_popup->SpriteRender(0);
    strip_y += 6;
  } while (strip_y <= 276);
  if (button_icons != NULL) {
    button_icons->SetTextureRect(0x10000, 0xf30000, 0xf0000, 0x1000000);
    app = GetApp();
    Sprite_SetPosition(button_icons, 0x6b0000, (app->game->renderer->GetHeight() >> 1) - 138 << 16);
    button_icons->SpriteRender(0);
    button_icons->SetTextureRect(0x2f0000, 0xf30000, 0x3d0000, 0x1000000);
    app2 = GetApp();
    Sprite_SetPosition(button_icons, 0xde0000, (app2->game->renderer->GetHeight() >> 1) - 138 << 16);
    button_icons->SpriteRender(0);
  }
  return 0;
}

int PauseMenu::DrawMapLegend() {
  App *app;
  App *app2;
  int height;
  App *app3;
  int width;
  App *app4;
  int height_2;
  App *app5;
  int width_2;
  App *app6;
  int height_3;
  App *app7;
  int width_3;
  App *app8;
  int height_4;
  App *app9;
  int width_4;
  App *app10;
  int height_5;
  App *app11;
  int width_5;
  App *app12;
  int height_6;
  App *app13;
  int width_6;

  app = GetApp();
  app->game->level->fade_quad->Render();
  legend_icons->SetTextureRect(0xda0000, 0x20000, 0xfc0000, 0x240000);
  Sprite_SetPosition(legend_icons, 0x140000, 0x500000);
  legend_icons->SpriteRender(0);
  legend_icons->SetTextureRect(0xda0000, 0x260000, 0xfc0000, 0x490000);
  Sprite_SetPosition(legend_icons, 0x140000, 0x780000);
  legend_icons->SpriteRender(0);
  legend_icons->SetTextureRect(0xdb0000, 0x4a0000, 0xfd0000, 0x6c0000);
  Sprite_SetPosition(legend_icons, 0x140000, 0xa00000);
  legend_icons->SpriteRender(0);
  legend_icons->SetTextureRect(0xd80000, 0x6c0000, 0xfa0000, 0x8e0000);
  Sprite_SetPosition(legend_icons, 0x140000, 0xc80000);
  legend_icons->SpriteRender(0);
  legend_icons->SetTextureRect(0xd80000, 0x8b0000, 0xfa0000, 0xad0000);
  Sprite_SetPosition(legend_icons, 0x140000, 0xeb0000);
  legend_icons->SpriteRender(0);
  GetApp()->game->text->DrawText("LEGENDS", 40, 50, 14, 1);
  app2 = GetApp();
  height = app2->game->engine->renderer->GetHeight();
  app3 = GetApp();
  width = app3->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("Gatherer's Garden", width - 150, height - 205, 16, 0);
  app4 = GetApp();
  height_2 = app4->game->engine->renderer->GetHeight();
  app5 = GetApp();
  width_2 = app5->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("Bot Shutdown Panel", width_2 - 150, height_2 - 165, 16, 0);
  app6 = GetApp();
  height_3 = app6->game->engine->renderer->GetHeight();
  app7 = GetApp();
  width_3 = app7->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("Gene Bank", width_3 - 150, height_3 - 125, 16, 0);
  app8 = GetApp();
  height_4 = app8->game->engine->renderer->GetHeight();
  app9 = GetApp();
  width_4 = app9->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("Vending Machine", width_4 - 150, height_4 - 85, 16, 0);
  app10 = GetApp();
  height_5 = app10->game->engine->renderer->GetHeight();
  app11 = GetApp();
  width_5 = app11->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("Current Goal", width_5 - 150, height_5 - 45, 16, 0);
  app12 = GetApp();
  height_6 = app12->game->engine->renderer->GetHeight();
  app13 = GetApp();
  width_6 = app13->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("BACK (RSK)", width_6 - 75, height_6 - 12, 10, 0);
  return 1;
}

int PauseMenu::DrawMessagesIndex() {
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_d;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  int height;
  App *app5;
  int width;
  App *app6;
  int height_2;
  App *app7;
  int width_2;
  App *app8;
  int width_3;
  App *app9;
  int width_4;

  app = GetApp();
  frame->top_banner->SetSize(0, 0, app->game->engine->renderer->GetWidth() * 0x10000, 0x2a0000);
  frame->top_banner->is_blended = 1;
  frame->top_banner->blend_mode = 1;
  frame->top_banner->SpriteRender(0);
  app2 = GetApp();
  frame->bottom_banner->SetSize(0, 0, app2->game->engine->renderer->GetWidth() * 0x10000, 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(frame->bottom_banner, 0, (app3->game->engine->renderer->GetHeight() - 22) << 16);
  frame->bottom_banner->is_blended = 1;
  frame->bottom_banner->blend_mode = 1;
  frame->bottom_banner->SpriteRender(0);
  corner_a.x = 0;
  corner_a.z = 0;
  corner_a.y = 0x11b0000;
  corner_b.x = 0;
  corner_b.y = 0x12c0000;
  corner_b.z = 0;
  corner_c.x = 0x1000000;
  corner_c.y = 0x11b0000;
  corner_c.z = 0;
  corner_d.x = 0x1000000;
  corner_d.y = 0x12c0000;
  corner_d.z = 0;
  frame->shade->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
  frame->shade->SetColour(1, 1, 1, 1);
  frame->shade->Render();
  radio_icon->SpriteRender(0);
  app4 = GetApp();
  height = app4->game->engine->renderer->GetHeight();
  app5 = GetApp();
  width = app5->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("CLOSE (RSK)", width - 75, height - 12, 10, 0);
  app6 = GetApp();
  height_2 = app6->game->engine->renderer->GetHeight();
  app7 = GetApp();
  width_2 = app7->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("SELECT", (width_2 >> 1) - 110, height_2 - 12, 10, 1);
  DrawRowBars(2);
  highlight_bar->SetTextureRect(0, 0xdc0000, 0x1000000, 0xed0000);
  Sprite_SetPosition(highlight_bar, 0x80000, (19 * *(unsigned short *)&selection + 46) << 16);
  highlight_bar->SpriteRender(0);
  app8 = GetApp();
  width_3 = app8->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("RADIO MESSAGES", (width_3 >> 1) - 20, 68, 2, 1);
  app9 = GetApp();
  width_4 = app9->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("AUDIO DIARIES", (width_4 >> 1) - 20, 87, 2, 1);
  return 1;
}

int PauseMenu::DrawNotes() {
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_d;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  int height;
  App *app5;
  int width;
  App *app6;
  int height_2;
  App *app7;
  int width_2;
  App *app8;
  int row;

  app = GetApp();
  frame->top_banner->SetSize(0, 0, app->game->engine->renderer->GetWidth() * 0x10000, 0x2a0000);
  frame->top_banner->is_blended = 1;
  frame->top_banner->blend_mode = 1;
  frame->top_banner->SpriteRender(0);
  app2 = GetApp();
  frame->bottom_banner->SetSize(0, 0, app2->game->engine->renderer->GetWidth() * 0x10000, 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(frame->bottom_banner, 0, (app3->game->engine->renderer->GetHeight() - 22) << 16);
  frame->bottom_banner->is_blended = 1;
  frame->bottom_banner->blend_mode = 1;
  frame->bottom_banner->SpriteRender(0);
  corner_a.x = 0;
  corner_a.y = 0x11b0000;
  corner_a.z = 0;
  corner_b.x = 0;
  corner_b.y = 0x12c0000;
  corner_b.z = 0;
  corner_c.y = 0x11b0000;
  corner_c.x = 0x1000000;
  corner_d.x = 0x1000000;
  corner_c.z = 0;
  corner_d.z = 0;
  corner_d.y = 0x12c0000;
  frame->shade->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
  frame->shade->SetColour(1, 1, 1, 1);
  frame->shade->Render();
  radio_icon->SpriteRender(0);
  app4 = GetApp();
  height = app4->game->engine->renderer->GetHeight();
  app5 = GetApp();
  width = app5->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("CLOSE (RSK)", width - 75, height - 12, 10, 0);
  if (is_note_open == 0) {
    app6 = GetApp();
    height_2 = app6->game->engine->renderer->GetHeight();
    app7 = GetApp();
    width_2 = app7->game->engine->renderer->GetWidth();
    GetApp()->game->text->DrawText("SELECT", (width_2 >> 1) - 110, height_2 - 12, 10, 1);
    DrawRowBars(entry_count);
  }
  switch (selection) {
  default:
  next_step:;
    if (is_note_open != 0) {
      break;
    }
  next_step_2:;
    highlight_bar->SetTextureRect(0, 0xdc0000, 0x1000000, 0xed0000);
    Sprite_SetPosition(highlight_bar, 0x80000, (19 * *(unsigned short *)&selection + 46) << 16);
    highlight_bar->SpriteRender(0);
    if (is_note_open != 0) {
      break;
    }
    row = 1;
    do {
      GetApp()->game->text->DrawText((char *)((int)this + 105 * row * 16 + 90), 0, 19 * row + 49, 2, 1);
      row = (short)(row + 1);
    } while (row < 6);
    break;
  case 1:
    if (is_note_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto next_step;
    }
    goto next_step_2;
  case 2:
    if (is_note_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto next_step;
    }
    goto next_step_2;
  case 3:
    if (is_note_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto next_step;
    }
    goto next_step_2;
  case 4:
    if (is_note_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto next_step;
    }
    goto next_step_2;
  case 5:
    if (is_note_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
    } else {
      goto next_step_2;
    }
  case 0:
    goto next_step;
  }
  return 0;
}

int PauseMenu::DrawOptions() {
  App *app;
  int height_a;
  App *app2;
  int title_x;
  App *app3;
  unsigned int height;
  App *app4;
  unsigned int width;
  App *app5;
  unsigned int height_2;
  int controls_y;
  App *app6;
  unsigned int width_2;
  App *app7;
  unsigned int height_3;
  int selected_y;
  App *app8;
  unsigned int width_3;
  int selected_x;
  TextDrawer *drawer;
  App *app9;
  unsigned int height_4;
  App *app10;
  unsigned int width_4;
  char *selected_label;
  App *app11;
  unsigned int height_5;
  App *app12;
  unsigned int width_5;
  App *app13;
  unsigned int height_6;
  App *app14;
  unsigned int width_6;

  GetApp()->game->screens->pause_background->SpriteRender(0);
  app = GetApp();
  height_a = app->game->engine->renderer->GetHeight();
  app2 = GetApp();
  title_x = (app2->game->engine->renderer->GetWidth() >> 1) + 125;
  GetApp()->game->text->DrawText("OPTIONS", title_x, height_a - 250, 14, 1);
  app3 = GetApp();
  height = app3->game->engine->renderer->GetHeight();
  app4 = GetApp();
  width = app4->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("VOLUME", ((int)(width + (width >> 31)) >> 1) - 70,
                                 (int)(height + (height >> 31)) >> 1, 14, 0);
  app5 = GetApp();
  height_2 = app5->game->engine->renderer->GetHeight();
  controls_y = ((int)(height_2 + (height_2 >> 31)) >> 1) + 25;
  app6 = GetApp();
  width_2 = app6->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("VIEW CONTROLS", ((int)(width_2 + (width_2 >> 31)) >> 1) - 70, controls_y, 14, 0);
  switch (option_selection) {
  case 1:
    app7 = GetApp();
    height_3 = app7->game->engine->renderer->GetHeight();
    selected_y = ((int)(height_3 + (height_3 >> 31)) >> 1) + 25;
    app8 = GetApp();
    width_3 = app8->game->engine->renderer->GetWidth();
    selected_x = ((int)(width_3 + (width_3 >> 31)) >> 1) - 70;
    drawer = GetApp()->game->text;
    selected_label = "VIEW CONTROLS";
    drawer->DrawText(selected_label, selected_x, selected_y, 13, 0);
    break;
  case 0:
    app9 = GetApp();
    height_4 = app9->game->engine->renderer->GetHeight();
    selected_y = (int)(height_4 + (height_4 >> 31)) >> 1;
    app10 = GetApp();
    width_4 = app10->game->engine->renderer->GetWidth();
    selected_x = ((int)(width_4 + (width_4 >> 31)) >> 1) - 70;
    drawer = GetApp()->game->text;
    selected_label = "VOLUME";
    drawer->DrawText(selected_label, selected_x, selected_y, 13, 0);
    break;
  }
  slider_sprite->SetSize(0, 0, 0x710000, 0x30000);
  slider_sprite->SetTextureRect(0x350000, 0xd60000, 0xa60000, 0xd90000);
  app11 = GetApp();
  height_5 = app11->game->engine->renderer->GetHeight();
  app12 = GetApp();
  width_5 = app12->game->engine->renderer->GetWidth();
  Sprite_SetPosition(slider_sprite, ((int)(width_5 + (width_5 >> 31)) >> 1) - 10 << 16,
                     ((int)(height_5 + (height_5 >> 31)) >> 1) + 3 << 16);
  slider_sprite->SpriteRender(0);
  slider_sprite->SetSize(0, 0, 0xe0000, 0xe0000);
  slider_sprite->SetTextureRect(0x240000, 0x680000, 0x320000, 0x760000);
  app13 = GetApp();
  height_6 = app13->game->engine->renderer->GetHeight();
  app14 = GetApp();
  width_6 = app14->game->engine->renderer->GetWidth();
  Sprite_SetPosition(slider_sprite,
                     (*(unsigned short *)&volume_level * 20 + ((int)(width_6 + (width_6 >> 31)) >> 1) - 10) << 16,
                     ((int)(height_6 + (height_6 >> 31)) >> 1) * 0x10000);
  slider_sprite->SpriteRender(0);
  return 1;
}

int PauseMenu::DrawOverwriteConfirm() {
  App *app;
  int title_height;
  BrewHelpers *helpers;
  App *app2;
  int yes_y;
  App *app3;
  int yes_x;
  TextDrawer *yes_drawer;
  App *app4;
  App *app5;
  int yes_style;
  BrewHelpers *helpers2;
  App *app6;
  int no_y;
  App *app7;
  int no_x;
  TextDrawer *no_drawer;
  App *app8;
  App *app9;
  int no_style;

  GetApp()->game->screens->pause_background->SpriteRender(0);
  app = GetApp();
  title_height = app->game->engine->renderer->GetHeight();
  GetApp()->game->text->DrawText("OVERWRITE EXISTING FILE\?", 0, title_height >> 1, 14, 1);
  helpers = (BrewHelpers *)GET_HELPER();
  if (*(unsigned short *)&selection == 1) {
    app2 = helpers->GetAppInstance();
    yes_y = (app2->game->engine->renderer->GetHeight() >> 1) + 15;
    app3 = GetApp();
    yes_x = app3->game->engine->renderer->GetWidth() >> 1;
    yes_style = 13;
    yes_drawer = GetApp()->game->text;
  } else {
    app4 = helpers->GetAppInstance();
    yes_y = (app4->game->engine->renderer->GetHeight() >> 1) + 15;
    app5 = GetApp();
    yes_x = app5->game->engine->renderer->GetWidth() >> 1;
    yes_drawer = GetApp()->game->text;
    yes_style = 14;
  }
  yes_drawer->DrawText("YES", yes_x, yes_y, yes_style, 1);
  helpers2 = (BrewHelpers *)GET_HELPER();
  if (*(unsigned short *)&selection == 2) {
    app6 = helpers2->GetAppInstance();
    no_y = (app6->game->engine->renderer->GetHeight() >> 1) + 30;
    app7 = GetApp();
    no_x = app7->game->engine->renderer->GetWidth() >> 1;
    no_style = 13;
    no_drawer = GetApp()->game->text;
  } else {
    app8 = helpers2->GetAppInstance();
    no_y = (app8->game->engine->renderer->GetHeight() >> 1) + 30;
    app9 = GetApp();
    no_x = app9->game->engine->renderer->GetWidth() >> 1;
    no_drawer = GetApp()->game->text;
    no_style = 14;
  }
  no_drawer->DrawText("NO", no_x, no_y, no_style, 1);
  return 1;
}

int PauseMenu::DrawPhotograph() {
  char caption[28];
  App *app;
  int screen_height;
  App *app2;
  App *app3;
  App *app4;
  int view_height;
  App *app5;
  App *app6;
  int name_height;
  App *app7;
  int caption_height;

  app = GetApp();
  screen_height = app->game->renderer->GetHeight();
  app2 = GetApp();
  sister_sprite->SetSize(0, 0, (app2->game->renderer->GetWidth() >> 3) * 0x10000, (screen_height >> 3) * 0x10000);
  sister_sprite->SetTextureRect(0, 0xc00000, 0x400000, 0x1000000);
  app3 = GetApp();
  Sprite_SetPosition(sister_sprite, 0x50000, (app3->game->renderer->GetHeight() - 90) << 16);
  sister_sprite->blend_mode = 1;
  sister_sprite->is_blended = 1;
  app4 = GetApp();
  view_height = app4->game->engine->renderer->GetHeight();
  GetApp()->game->level->hud->dialogue_panel->SetTranslation(0x280000, (view_height - 87) << 16, 0);
  app5 = GetApp();
  app5->game->level->hud->dialogue_panel->Render();
  SPRINTF(caption, "Photograph #%d", GetApp()->game->level->difficulty_step);
  sister_sprite->SpriteRender(0);
  app6 = GetApp();
  name_height = app6->game->renderer->GetHeight();
  GetApp()->game->text->DrawText("Special Nitro Splicer", 45, name_height - 83, 10, 0);
  app7 = GetApp();
  caption_height = app7->game->renderer->GetHeight();
  GetApp()->game->text->DrawText(caption, 45, caption_height - 70, 10, 0);
  return 1;
}

int PauseMenu::DrawRadioMessageText() {
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_d;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  int height;
  App *app5;
  int width;

  app = GetApp();
  frame->top_banner->SetSize(0, 0, app->game->engine->renderer->GetWidth() * 0x10000, 0x2a0000);
  frame->top_banner->is_blended = 1;
  frame->top_banner->blend_mode = 1;
  frame->top_banner->SpriteRender(0);
  app2 = GetApp();
  frame->bottom_banner->SetSize(0, 0, app2->game->engine->renderer->GetWidth() * 0x10000, 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(frame->bottom_banner, 0, (app3->game->engine->renderer->GetHeight() - 22) << 16);
  frame->bottom_banner->is_blended = 1;
  frame->bottom_banner->blend_mode = 1;
  frame->bottom_banner->SpriteRender(0);
  corner_a.x = 0;
  corner_a.z = 0;
  corner_a.y = 0x11b0000;
  corner_b.x = 0;
  corner_b.y = 0x12c0000;
  corner_b.z = 0;
  corner_c.x = 0x1000000;
  corner_c.y = 0x11b0000;
  corner_c.z = 0;
  corner_d.x = 0x1000000;
  corner_d.y = 0x12c0000;
  corner_d.z = 0;
  frame->shade->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
  frame->shade->SetColour(1, 1, 1, 1);
  frame->shade->Render();
  radio_icon->SpriteRender(0);
  app4 = GetApp();
  height = app4->game->engine->renderer->GetHeight();
  app5 = GetApp();
  width = app5->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("CLOSE (RSK)", width - 75, height - 12, 10, 0);
  GetApp()->game->text->DrawScrollingText(25, 50, 16, 0, 13);
  return 0;
}

int PauseMenu::DrawRadioMessages() {
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_d;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  int height;
  App *app5;
  int width;
  App *app6;
  char *arrow_y;
  App *app7;
  int width_2;
  App *app8;
  App *app9;
  int row;
  int half;
  int row_count;
  int row_spacing;
  BrewHelpers *helpers;
  App *app10;
  int height_2;
  App *app11;
  int width_3;
  App *app12;
  unsigned int empty_height;
  int list_index;
  int message_number;
  App *app13;
  unsigned int title_height;
  int row_offset;
  PauseMenu *order_slot;
  App *app14;
  unsigned int sender_height;

  app = GetApp();
  frame->top_banner->SetSize(0, 0, app->game->engine->renderer->GetWidth() * 0x10000, 0x2a0000);
  frame->top_banner->is_blended = 1;
  frame->top_banner->blend_mode = 1;
  frame->top_banner->SpriteRender(0);
  app2 = GetApp();
  frame->bottom_banner->SetSize(0, 0, app2->game->engine->renderer->GetWidth() * 0x10000, 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(frame->bottom_banner, 0, (app3->game->engine->renderer->GetHeight() - 22) << 16);
  frame->bottom_banner->is_blended = 1;
  frame->bottom_banner->blend_mode = 1;
  frame->bottom_banner->SpriteRender(0);
  corner_a.y = 0x11b0000;
  corner_a.x = 0;
  corner_a.z = 0;
  corner_b.x = 0;
  corner_b.y = 0x12c0000;
  corner_c.x = 0x1000000;
  corner_c.y = 0x11b0000;
  corner_b.z = 0;
  corner_c.z = 0;
  corner_d.x = 0x1000000;
  corner_d.y = 0x12c0000;
  corner_d.z = 0;
  frame->shade->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
  frame->shade->SetColour(1, 1, 1, 1);
  frame->shade->Render();
  radio_icon->SpriteRender(0);
  app4 = GetApp();
  height = app4->game->engine->renderer->GetHeight();
  app5 = GetApp();
  width = app5->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("CLOSE (RSK)", width - 75, height - 12, 10, 0);
  if (GetApp()->game->radio_message_count > 8 && selection <= 8) {
    button_icons->SetTextureRect(0x200000, 0xf20000, 0x2d0000, 0x1010000);
    app6 = GetApp();
    arrow_y = (char *)((app6->game->renderer->GetHeight() - 65) << 16);
    app7 = GetApp();
    width_2 = app7->game->renderer->GetWidth();
    Sprite_SetPosition(button_icons, (width_2 >> 1) * 0x10000, (int)arrow_y);
    button_icons->SpriteRender(0);
  work_out_row:;
    if (selection > 8) {
      row = (short)(selection - ((int)(selection + ((unsigned int)(selection >> 31) >> 29)) >> 3) * 8);
      if (row == 0) {
        row = 8;
      }
    } else {
    use_selection_as_row:;
      row = selection;
    }
  } else {
    if (GetApp()->game->radio_message_count > 8) {
      if (selection > 8) {
        button_icons->SetTextureRect(0x110000, 0xf20000, 0x1e0000, 0x1010000);
        app8 = GetApp();
        arrow_y = (char *)((app8->game->renderer->GetHeight() >> 1) - 105 << 16);
        app9 = GetApp();
        width_2 = app9->game->renderer->GetWidth();
        Sprite_SetPosition(button_icons, (width_2 >> 1) * 0x10000, (int)arrow_y);
        button_icons->SpriteRender(0);
      } else {
        goto use_selection_as_row;
      }
    }
    goto work_out_row;
  }
  if ((unsigned int)(selection - 9) <= 7) {
    half = 1;
    row_count = (short)(*(unsigned short *)&GetApp()->game->radio_message_count - 8);
  } else {
    if (selection > 16) {
      half = 2;
    } else {
      half = 0;
    }
    if (GetApp()->game->radio_message_count > 8) {
      row_count = 8;
    } else {
      row_count = GetApp()->game->radio_message_count;
    }
  }
  DrawRowBars(row_count);
  row_spacing = 19;
  helpers = (BrewHelpers *)GET_HELPER();
  if (*(unsigned short *)&GetApp()->game->radio_message_count != 0) {
    app10 = helpers->GetAppInstance();
    height_2 = app10->game->engine->renderer->GetHeight();
    app11 = GetApp();
    width_3 = app11->game->engine->renderer->GetWidth();
    GetApp()->game->text->DrawText("SELECT", (width_3 >> 1) - 110, height_2 - 12, 10, 1);
    highlight_bar->SetTextureRect(0, 0xdc0000, 0x1000000, 0xed0000);
    Sprite_SetPosition(highlight_bar, 0x80000, (row_spacing * row + 46) << 16);
    highlight_bar->SpriteRender(0);
  } else {
    app12 = helpers->GetAppInstance();
    empty_height = app12->game->engine->renderer->GetHeight();
    GetApp()->game->text->DrawText("No Radio Messages Available", 0, (int)(empty_height + (empty_height >> 31)) >> 1,
                                   16, 1);
  }
  list_index = 1;
  do {
    message_number = list_index + half * 8;
    if (GetApp()->game->radio_message_count < message_number) {
      break;
    }
    app13 = GetApp();
    title_height = app13->game->engine->renderer->GetHeight();
    row_offset = 19 * list_index;
    order_slot = (PauseMenu *)((int)this + message_number * 2);
    GetApp()->game->text->DrawText((char *)((int)this + 415 * order_slot->radio_message_order * 2 + 33816), 30,
                                   row_offset + ((int)(title_height + (title_height >> 31)) >> 1) - 100, 2, 0);
    app14 = GetApp();
    sender_height = app14->game->engine->renderer->GetHeight();
    GetApp()->game->text->DrawText((char *)((int)this + 415 * order_slot->radio_message_order * 2 + 34591), 108,
                                   row_offset + ((int)(sender_height + (sender_height >> 31)) >> 1) - 100, 2, 0);
    list_index++;
  } while (list_index <= 8);
  return 0;
}

void PauseMenu::DrawRowBars(int row_count) {
  int i;

  highlight_bar->SetTextureRect(0, 0xee0000, 0x1000000, 0xff0000);
  for (i = 0; i < row_count; i = (short)(i + 1)) {
    Sprite_SetPosition(highlight_bar, 0x80000, (19 * i + 65) << 16);
    highlight_bar->SpriteRender(0);
  }
}

int PauseMenu::DrawSaveBeforeExitConfirm() {
  App *app;
  int title_height;
  BrewHelpers *helpers;
  App *app2;
  int yes_y;
  App *app3;
  int yes_x;
  TextDrawer *yes_drawer;
  App *app4;
  App *app5;
  int yes_style;
  BrewHelpers *helpers2;
  App *app6;
  int no_y;
  App *app7;
  int no_x;
  TextDrawer *no_drawer;
  App *app8;
  App *app9;
  int no_style;

  GetApp()->game->screens->pause_background->SpriteRender(0);
  app = GetApp();
  title_height = app->game->engine->renderer->GetHeight();
  GetApp()->game->text->DrawText("SAVE YOUR CURRENT GAME BEFORE EXITING\?", 0, title_height >> 1, 14, 1);
  helpers = (BrewHelpers *)GET_HELPER();
  if (*(unsigned short *)&selection == 1) {
    app2 = helpers->GetAppInstance();
    yes_y = (app2->game->engine->renderer->GetHeight() >> 1) + 15;
    app3 = GetApp();
    yes_x = app3->game->engine->renderer->GetWidth() >> 1;
    yes_style = 13;
    yes_drawer = GetApp()->game->text;
  } else {
    app4 = helpers->GetAppInstance();
    yes_y = (app4->game->engine->renderer->GetHeight() >> 1) + 15;
    app5 = GetApp();
    yes_x = app5->game->engine->renderer->GetWidth() >> 1;
    yes_drawer = GetApp()->game->text;
    yes_style = 14;
  }
  yes_drawer->DrawText("YES", yes_x, yes_y, yes_style, 1);
  helpers2 = (BrewHelpers *)GET_HELPER();
  if (*(unsigned short *)&selection == 2) {
    app6 = helpers2->GetAppInstance();
    no_y = (app6->game->engine->renderer->GetHeight() >> 1) + 30;
    app7 = GetApp();
    no_x = app7->game->engine->renderer->GetWidth() >> 1;
    no_style = 13;
    no_drawer = GetApp()->game->text;
  } else {
    app8 = helpers2->GetAppInstance();
    no_y = (app8->game->engine->renderer->GetHeight() >> 1) + 30;
    app9 = GetApp();
    no_x = app9->game->engine->renderer->GetWidth() >> 1;
    no_drawer = GetApp()->game->text;
    no_style = 14;
  }
  no_drawer->DrawText("NO", no_x, no_y, no_style, 1);
  return 1;
}

int PauseMenu::DrawSaveBeforeMenuConfirm() {
  App *app;
  int title_height;
  App *app2;
  int question_height;
  BrewHelpers *helpers;
  App *app3;
  int yes_y;
  App *app4;
  int yes_x;
  TextDrawer *yes_drawer;
  App *app5;
  App *app6;
  int yes_style;
  BrewHelpers *helpers2;
  App *app7;
  int no_y;
  App *app8;
  int no_x;
  TextDrawer *no_drawer;
  App *app9;
  App *app10;
  int no_style;

  GetApp()->game->screens->pause_background->SpriteRender(0);
  app = GetApp();
  title_height = app->game->engine->renderer->GetHeight();
  GetApp()->game->text->DrawText("SAVE YOUR CURRENT GAME", 0, (title_height >> 1) - 15, 14, 1);
  app2 = GetApp();
  question_height = app2->game->engine->renderer->GetHeight();
  GetApp()->game->text->DrawText("BEFORE EXITING\?", 0, question_height >> 1, 14, 1);
  helpers = (BrewHelpers *)GET_HELPER();
  if (*(unsigned short *)&selection == 1) {
    app3 = helpers->GetAppInstance();
    yes_y = (app3->game->engine->renderer->GetHeight() >> 1) + 15;
    app4 = GetApp();
    yes_x = app4->game->engine->renderer->GetWidth() >> 1;
    yes_style = 13;
    yes_drawer = GetApp()->game->text;
  } else {
    app5 = helpers->GetAppInstance();
    yes_y = (app5->game->engine->renderer->GetHeight() >> 1) + 15;
    app6 = GetApp();
    yes_x = app6->game->engine->renderer->GetWidth() >> 1;
    yes_drawer = GetApp()->game->text;
    yes_style = 14;
  }
  yes_drawer->DrawText("YES", yes_x, yes_y, yes_style, 1);
  helpers2 = (BrewHelpers *)GET_HELPER();
  if (*(unsigned short *)&selection == 2) {
    app7 = helpers2->GetAppInstance();
    no_y = (app7->game->engine->renderer->GetHeight() >> 1) + 30;
    app8 = GetApp();
    no_x = app8->game->engine->renderer->GetWidth() >> 1;
    no_style = 13;
    no_drawer = GetApp()->game->text;
  } else {
    app9 = helpers2->GetAppInstance();
    no_y = (app9->game->engine->renderer->GetHeight() >> 1) + 30;
    app10 = GetApp();
    no_x = app10->game->engine->renderer->GetWidth() >> 1;
    no_drawer = GetApp()->game->text;
    no_style = 14;
  }
  no_drawer->DrawText("NO", no_x, no_y, no_style, 1);
  return 1;
}

// Shows the saving message with growing dots, then says the game was saved.
int PauseMenu::DrawSaving() {
  App *app;
  int height;
  App *app2;
  int height_2;
  App *app3;
  int height_3;
  App *app4;
  int column_x;
  App *app5;
  int height_4;
  App *app6;
  int column_x_2;
  App *app7;
  int height_5;
  App *app8;
  int column_x_3;
  App *app9;
  int height_6;
  App *app10;
  int width;
  short save_time;
  App *app11;
  int text_y;
  App *app12;
  int text_x;
  TextDrawer *drawer;
  App *app13;
  App *app14;
  App *app15;
  App *app16;
  App *app17;
  App *app18;
  App *app19;
  App *app20;
  char *dots_text;

  GetApp()->game->screens->pause_background->SpriteRender(0);
  if (is_save_suspended != 0) {
    app = GetApp();
    height = app->game->renderer->GetHeight();
    GetApp()->game->text->DrawText("RESUME", 0, height >> 1, 13, 1);
    return 0;
  }
  if (save_timer >= 50) {
    app2 = GetApp();
    height_2 = app2->game->engine->renderer->GetHeight();
    GetApp()->game->text->DrawText("You've successfully saved your file!", 0, height_2 >> 1, 14, 1);
    app3 = GetApp();
    height_3 = app3->game->engine->renderer->GetHeight();
    app4 = GetApp();
    column_x = (app4->game->engine->renderer->GetWidth() >> 1) + 125;
    GetApp()->game->text->DrawText("Press OK", column_x, height_3 - 20, 10, 1);
    if (save_timer >= 50) {
      goto finished;
    }
  }
  app5 = GetApp();
  height_4 = app5->game->engine->renderer->GetHeight();
  app6 = GetApp();
  column_x_2 = (app6->game->engine->renderer->GetWidth() >> 1) + 125;
  GetApp()->game->text->DrawText("[ Do not press the End key", column_x_2, height_4 - 80, 10, 1);
  app7 = GetApp();
  height_5 = app7->game->engine->renderer->GetHeight();
  app8 = GetApp();
  column_x_3 = (app8->game->engine->renderer->GetWidth() >> 1) + 125;
  GetApp()->game->text->DrawText("or switch off the phone. ]", column_x_3, height_5 - 65, 10, 1);
  app9 = GetApp();
  height_6 = app9->game->engine->renderer->GetHeight();
  app10 = GetApp();
  width = app10->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("SAVING", (width >> 1) - 30, height_6 >> 1, 14, 0);
  save_time = save_timer;
  if (save_time > 5 && save_time <= 15) {
    app11 = GetApp();
    text_y = app11->game->engine->renderer->GetHeight() >> 1;
    app12 = GetApp();
    text_x = (app12->game->engine->renderer->GetWidth() >> 1) - 30;
    drawer = GetApp()->game->text;
    dots_text = "SAVING .";
  } else if (save_time > 15 && save_time <= 25) {
    app13 = GetApp();
    text_y = app13->game->engine->renderer->GetHeight() >> 1;
    app14 = GetApp();
    text_x = (app14->game->engine->renderer->GetWidth() >> 1) - 30;
    drawer = GetApp()->game->text;
    dots_text = "SAVING . .";
  } else if (save_time > 25 && save_time <= 35) {
    app15 = GetApp();
    text_y = app15->game->engine->renderer->GetHeight() >> 1;
    app16 = GetApp();
    text_x = (app16->game->engine->renderer->GetWidth() >> 1) - 30;
    drawer = GetApp()->game->text;
    dots_text = "SAVING . . .";
  } else if (save_time > 35 && save_time <= 45) {
    app17 = GetApp();
    text_y = app17->game->engine->renderer->GetHeight() >> 1;
    app18 = GetApp();
    text_x = (app18->game->engine->renderer->GetWidth() >> 1) - 30;
    drawer = GetApp()->game->text;
    dots_text = "SAVING . . . .";
  } else {
    if (save_time <= 45) {
      return 1;
    }
    app19 = GetApp();
    text_y = app19->game->engine->renderer->GetHeight() >> 1;
    app20 = GetApp();
    text_x = (app20->game->engine->renderer->GetWidth() >> 1) - 30;
    drawer = GetApp()->game->text;
    dots_text = "SAVING . . . . .";
  }
  drawer->DrawText(dots_text, text_x, text_y, 14, 0);
finished:;
  return 1;
}

int PauseMenu::DrawSecurityPages() {
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_d;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  int height;
  App *app5;
  int width;
  App *app6;
  int height_2;
  App *app7;
  int width_2;
  App *app8;
  int row;

  app = GetApp();
  frame->top_banner->SetSize(0, 0, app->game->engine->renderer->GetWidth() * 0x10000, 0x2a0000);
  frame->top_banner->is_blended = 1;
  frame->top_banner->blend_mode = 1;
  frame->top_banner->SpriteRender(0);
  app2 = GetApp();
  frame->bottom_banner->SetSize(0, 0, app2->game->engine->renderer->GetWidth() * 0x10000, 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(frame->bottom_banner, 0, (app3->game->engine->renderer->GetHeight() - 22) << 16);
  frame->bottom_banner->is_blended = 1;
  frame->bottom_banner->blend_mode = 1;
  frame->bottom_banner->SpriteRender(0);
  corner_a.x = 0;
  corner_a.y = 0x11b0000;
  corner_a.z = 0;
  corner_b.x = 0;
  corner_b.y = 0x12c0000;
  corner_b.z = 0;
  corner_c.y = 0x11b0000;
  corner_c.x = 0x1000000;
  corner_d.x = 0x1000000;
  corner_c.z = 0;
  corner_d.z = 0;
  corner_d.y = 0x12c0000;
  frame->shade->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
  frame->shade->SetColour(1, 1, 1, 1);
  frame->shade->Render();
  radio_icon->SpriteRender(0);
  app4 = GetApp();
  height = app4->game->engine->renderer->GetHeight();
  app5 = GetApp();
  width = app5->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("CLOSE (RSK)", width - 75, height - 12, 10, 0);
  if (is_security_entry_open == 0) {
    app6 = GetApp();
    height_2 = app6->game->engine->renderer->GetHeight();
    app7 = GetApp();
    width_2 = app7->game->engine->renderer->GetWidth();
    GetApp()->game->text->DrawText("SELECT", (width_2 >> 1) - 110, height_2 - 12, 10, 1);
    DrawRowBars(entry_count);
  }
  switch (selection) {
  default:
  done:;
    if (is_security_entry_open != 0) {
      break;
    }
  draw_list:;
    highlight_bar->SetTextureRect(0, 0xdc0000, 0x1000000, 0xed0000);
    Sprite_SetPosition(highlight_bar, 0x80000, (19 * *(unsigned short *)&selection + 46) << 16);
    highlight_bar->SpriteRender(0);
    if (is_security_entry_open != 0) {
      break;
    }
    row = 1;
    do {
      GetApp()->game->text->DrawText((char *)((int)this + 105 * row * 16 + 90), 0, 19 * row + 49, 2, 1);
      row = (short)(row + 1);
    } while (row < 6);
    break;
  case 1:
    if (is_security_entry_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 2:
    if (is_security_entry_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 3:
    if (is_security_entry_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 4:
    if (is_security_entry_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 5:
    if (is_security_entry_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
    } else {
      goto draw_list;
    }
  case 0:
    goto done;
  }
  return 0;
}

int PauseMenu::DrawSnackPages() {
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_d;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  int height;
  App *app5;
  int width;
  App *app6;
  int height_2;
  App *app7;
  int width_2;
  App *app8;
  int row;

  app = GetApp();
  frame->top_banner->SetSize(0, 0, app->game->engine->renderer->GetWidth() * 0x10000, 0x2a0000);
  frame->top_banner->is_blended = 1;
  frame->top_banner->blend_mode = 1;
  frame->top_banner->SpriteRender(0);
  app2 = GetApp();
  frame->bottom_banner->SetSize(0, 0, app2->game->engine->renderer->GetWidth() * 0x10000, 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(frame->bottom_banner, 0, (app3->game->engine->renderer->GetHeight() - 22) << 16);
  frame->bottom_banner->is_blended = 1;
  frame->bottom_banner->blend_mode = 1;
  frame->bottom_banner->SpriteRender(0);
  corner_a.x = 0;
  corner_a.y = 0x11b0000;
  corner_a.z = 0;
  corner_b.x = 0;
  corner_b.y = 0x12c0000;
  corner_b.z = 0;
  corner_c.y = 0x11b0000;
  corner_c.x = 0x1000000;
  corner_d.x = 0x1000000;
  corner_c.z = 0;
  corner_d.z = 0;
  corner_d.y = 0x12c0000;
  frame->shade->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
  frame->shade->SetColour(1, 1, 1, 1);
  frame->shade->Render();
  radio_icon->SpriteRender(0);
  app4 = GetApp();
  height = app4->game->engine->renderer->GetHeight();
  app5 = GetApp();
  width = app5->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("CLOSE (RSK)", width - 75, height - 12, 10, 0);
  if (is_snack_entry_open == 0) {
    app6 = GetApp();
    height_2 = app6->game->engine->renderer->GetHeight();
    app7 = GetApp();
    width_2 = app7->game->engine->renderer->GetWidth();
    GetApp()->game->text->DrawText("SELECT", (width_2 >> 1) - 110, height_2 - 12, 10, 1);
    DrawRowBars(entry_count);
  }
  switch (selection) {
  default:
  done:;
    if (is_snack_entry_open != 0) {
      break;
    }
  draw_list:;
    highlight_bar->SetTextureRect(0, 0xdc0000, 0x1000000, 0xed0000);
    Sprite_SetPosition(highlight_bar, 0x80000, (19 * *(unsigned short *)&selection + 46) << 16);
    highlight_bar->SpriteRender(0);
    if (is_snack_entry_open != 0) {
      break;
    }
    row = 1;
    do {
      GetApp()->game->text->DrawText((char *)((int)this + 105 * row * 16 + 90), 0, 19 * row + 49, 2, 1);
      row = (short)(row + 1);
    } while (row < 6);
    break;
  case 1:
    if (is_snack_entry_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 2:
    if (is_snack_entry_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 3:
    if (is_snack_entry_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 4:
    if (is_snack_entry_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 5:
    if (is_snack_entry_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
    } else {
      goto draw_list;
    }
  case 0:
    goto done;
  }
  return 0;
}

int PauseMenu::DrawSpecialAmmoHint(int unused_value) {
  int name;
  Sprite *sprite;
  int name_data;
  App *app;
  App *app2;
  int height_1;
  TextDrawer *text_1;
  App *app3;
  int height_2;
  TextDrawer *text_2;
  App *app4;
  int height_3;
  TextDrawer *text_3;
  App *app5;
  int height_4;
  TextDrawer *text_4;
  App *app6;
  int height_5;
  TextDrawer *text_5;
  App *app7;
  int height_6;
  TextDrawer *text_6;

  if (GetApp()->game->level->is_pistol_ammo_tip_shown != 0 ||
      GetApp()->game->level->is_machine_gun_ammo_tip_shown != 0 ||
      GetApp()->game->level->is_shotgun_ammo_tip_shown != 0) {
    if (ammo_hint_box == NULL) {
      sprite = new Sprite(GetApp()->game->engine);
      ammo_hint_box = (Sprite *)(int *)sprite;
      String_CreateFromTextC((String *)&name, "vc_lil_sis_pipes.png", NULL);
      VCALL(sprite, QUAD_LOAD_TEXTURE)(sprite, &name, 1);
      name_data = name;
      FREE(name_data);
      ammo_hint_box->SetSize(0, 0, 0xf90000, 0xad0000);
      ammo_hint_box->SetTextureRect(0, 0, 0xf90000, 0xad0000);
      app = GetApp();
      Sprite_SetPosition(ammo_hint_box, -327680, ((app->game->renderer->GetHeight() - 157) >> 1) * 0x10000);
      ((int *)ammo_hint_box)[46] = 1;
      ammo_hint_box->blend_mode = 1;
    }
    ammo_hint_box->SpriteRender(0);
    app2 = GetApp();
    height_1 = app2->game->renderer->GetHeight();
    text_1 = GetApp()->game->text;
    name = 1;
    text_1->DrawText("You got SPECIAL AMMO!", 20, height_1 - 180, 10, name);
    app3 = GetApp();
    height_2 = app3->game->renderer->GetHeight();
    text_2 = GetApp()->game->text;
    text_2->DrawText("Press left key to CHANGE", 20, height_2 - 160, 10, name);
    app4 = GetApp();
    height_3 = app4->game->renderer->GetHeight();
    text_3 = GetApp()->game->text;
    text_3->DrawText("AMMO type.", 20, height_3 - 145, 10, name);
    app5 = GetApp();
    height_4 = app5->game->renderer->GetHeight();
    text_4 = GetApp()->game->text;
    text_4->DrawText("Pick the right ammo for the", 20, height_4 - 120, 10, name);
    app6 = GetApp();
    height_5 = app6->game->renderer->GetHeight();
    text_5 = GetApp()->game->text;
    text_5->DrawText("right enemy!", 20, height_5 - 105, 10, name);
    app7 = GetApp();
    height_6 = app7->game->renderer->GetHeight();
    text_6 = GetApp()->game->text;
    text_6->DrawText("Press OK", 20, height_6 - 20, 10, name);
  }
  return 1;
}

int PauseMenu::DrawWeaponPages() {
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_d;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  int height;
  App *app5;
  int width;
  App *app6;
  int height_2;
  App *app7;
  int width_2;
  App *app8;
  int row;

  app = GetApp();
  frame->top_banner->SetSize(0, 0, app->game->engine->renderer->GetWidth() * 0x10000, 0x2a0000);
  frame->top_banner->is_blended = 1;
  frame->top_banner->blend_mode = 1;
  frame->top_banner->SpriteRender(0);
  app2 = GetApp();
  frame->bottom_banner->SetSize(0, 0, app2->game->engine->renderer->GetWidth() * 0x10000, 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(frame->bottom_banner, 0, (app3->game->engine->renderer->GetHeight() - 22) << 16);
  frame->bottom_banner->is_blended = 1;
  frame->bottom_banner->blend_mode = 1;
  frame->bottom_banner->SpriteRender(0);
  corner_a.x = 0;
  corner_a.y = 0x11b0000;
  corner_a.z = 0;
  corner_b.x = 0;
  corner_b.y = 0x12c0000;
  corner_b.z = 0;
  corner_c.y = 0x11b0000;
  corner_c.x = 0x1000000;
  corner_d.x = 0x1000000;
  corner_c.z = 0;
  corner_d.z = 0;
  corner_d.y = 0x12c0000;
  frame->shade->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
  frame->shade->SetColour(1, 1, 1, 1);
  frame->shade->Render();
  radio_icon->SpriteRender(0);
  app4 = GetApp();
  height = app4->game->engine->renderer->GetHeight();
  app5 = GetApp();
  width = app5->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("CLOSE (RSK)", width - 75, height - 12, 10, 0);
  if (is_weapon_entry_open == 0) {
    app6 = GetApp();
    height_2 = app6->game->engine->renderer->GetHeight();
    app7 = GetApp();
    width_2 = app7->game->engine->renderer->GetWidth();
    GetApp()->game->text->DrawText("SELECT", (width_2 >> 1) - 110, height_2 - 12, 10, 1);
    DrawRowBars(entry_count);
  }
  switch (selection) {
  default:
  done:;
    if (is_weapon_entry_open != 0) {
      break;
    }
  draw_list:;
    highlight_bar->SetTextureRect(0, 0xdc0000, 0x1000000, 0xed0000);
    Sprite_SetPosition(highlight_bar, 0x80000, (19 * *(unsigned short *)&selection + 46) << 16);
    highlight_bar->SpriteRender(0);
    if (is_weapon_entry_open != 0) {
      break;
    }
    row = 1;
    do {
      GetApp()->game->text->DrawText((char *)((int)this + 105 * row * 16 + 90), 0, 19 * row + 49, 2, 1);
      row = (short)(row + 1);
    } while (row < 6);
    break;
  case 1:
    if (is_weapon_entry_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 2:
    if (is_weapon_entry_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 3:
    if (is_weapon_entry_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 4:
    if (is_weapon_entry_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 5:
    if (is_weapon_entry_open != 0) {
      app8 = GetApp();
      app8->game->text->DrawScrollingText(25, 50, 16, 0, 13);
    } else {
      goto draw_list;
    }
  case 0:
    goto done;
  }
  return 0;
}

int PauseMenu::DrawWorldPages() {
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_d;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  int height;
  App *app5;
  int width;
  App *app6;
  int row;
  int half;
  App *app7;
  int screen_height;
  App *app8;
  App *app9;
  char *arrow_y;
  App *app10;
  int arrow_width;
  App *app11;
  App *app12;
  App *app13;
  App *app14;
  App *app15;
  int select_height;
  App *app16;
  int select_width;
  int visible_rows;
  int list_index;

  app = GetApp();
  frame->top_banner->SetSize(0, 0, app->game->engine->renderer->GetWidth() * 0x10000, 0x2a0000);
  frame->top_banner->is_blended = 1;
  frame->top_banner->blend_mode = 1;
  frame->top_banner->SpriteRender(0);
  app2 = GetApp();
  frame->bottom_banner->SetSize(0, 0, app2->game->engine->renderer->GetWidth() * 0x10000, 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(frame->bottom_banner, 0, (app3->game->engine->renderer->GetHeight() - 22) << 16);
  frame->bottom_banner->is_blended = 1;
  frame->bottom_banner->blend_mode = 1;
  frame->bottom_banner->SpriteRender(0);
  corner_a.x = 0;
  corner_a.y = 0x11b0000;
  corner_a.z = 0;
  corner_b.x = 0;
  corner_b.y = 0x12c0000;
  corner_b.z = 0;
  corner_c.y = 0x11b0000;
  corner_c.x = 0x1000000;
  corner_d.x = 0x1000000;
  corner_c.z = 0;
  corner_d.z = 0;
  corner_d.y = 0x12c0000;
  frame->shade->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
  frame->shade->SetColour(1, 1, 1, 1);
  frame->shade->Render();
  radio_icon->SpriteRender(0);
  app4 = GetApp();
  height = app4->game->engine->renderer->GetHeight();
  app5 = GetApp();
  width = app5->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("CLOSE (RSK)", width - 75, height - 12, 10, 0);
  switch (selection) {
  default:
  work_out_row:;
    if (selection > 8) {
    wrap_row:;
      row = (short)(selection - ((int)(selection + ((unsigned int)(selection >> 31) >> 29)) >> 3) * 8);
      if (row == 0) {
        row = 8;
      }
    } else {
      row = selection;
    }
    break;
  case 1:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto work_out_row;
    }
    row = selection;
    break;
  case 2:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto work_out_row;
    }
    row = selection;
    break;
  case 3:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto work_out_row;
    }
    row = selection;
    break;
  case 4:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto work_out_row;
    }
    row = selection;
    break;
  case 5:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto work_out_row;
    }
    row = selection;
    break;
  case 6:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto work_out_row;
    }
    row = selection;
    break;
  case 7:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto work_out_row;
    }
    row = selection;
    break;
  case 8:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto work_out_row;
    }
    row = selection;
    break;
  case 9:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 10:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 11:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 12:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 13:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 14:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 15:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 16:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 17:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 18:
    if (is_world_entry_open != 0) {
      app6 = GetApp();
      app6->game->text->DrawScrollingText(25, 50, 16, 0, 13);
    } else {
      goto wrap_row;
    }
  case 0:
    goto work_out_row;
  }
  if ((unsigned int)(selection - 9) <= 7) {
    half = 1;
    if (is_world_entry_open == 0) {
      button_icons->SetTextureRect(0x200000, 0xf20000, 0x2d0000, 0x1010000);
      app7 = GetApp();
      screen_height = app7->game->renderer->GetHeight();
      app8 = GetApp();
      Sprite_SetPosition(button_icons, (app8->game->renderer->GetWidth() >> 1) * 0x10000, (screen_height - 65) << 16);
      button_icons->SpriteRender(0);
      button_icons->SetTextureRect(0x110000, 0xf20000, 0x1e0000, 0x1010000);
      app9 = GetApp();
      arrow_y = (char *)((app9->game->renderer->GetHeight() >> 1) - 105 << 16);
      app10 = GetApp();
      arrow_width = app10->game->renderer->GetWidth();
    draw_arrow:;
      Sprite_SetPosition(button_icons, (arrow_width >> 1) * 0x10000, (int)arrow_y);
      button_icons->SpriteRender(0);
      if (is_world_entry_open == 0) {
        app15 = GetApp();
        select_height = app15->game->engine->renderer->GetHeight();
        app16 = GetApp();
        select_width = app16->game->engine->renderer->GetWidth();
        GetApp()->game->text->DrawText("SELECT", (select_width >> 1) - 110, select_height - 12, 10, 1);
        if (half != 2) {
          visible_rows = 8;
        } else {
          visible_rows = 1;
        }
        DrawRowBars(visible_rows);
        if (is_world_entry_open == 0) {
          highlight_bar->SetTextureRect(0, 0xdc0000, 0x1000000, 0xed0000);
          Sprite_SetPosition(highlight_bar, 0x80000, (19 * row + 46) << 16);
          highlight_bar->SpriteRender(0);
          if (is_world_entry_open == 0) {
            list_index = 1;
            do {
              if (list_index > 2 && half == 2) {
                break;
              }
              GetApp()->game->text->DrawText((char *)((int)this + 105 * (list_index + half * 8) * 16 + 90), 0,
                                             19 * list_index + 49, 2, 1);
              list_index = (short)(list_index + 1);
            } while (list_index < 9);
          }
        }
      }
    }
  } else if (selection > 16) {
    half = 2;
    if (is_world_entry_open == 0) {
      button_icons->SetTextureRect(0x110000, 0xf20000, 0x1e0000, 0x1010000);
      app11 = GetApp();
      arrow_y = (char *)((app11->game->renderer->GetHeight() >> 1) - 105 << 16);
      app12 = GetApp();
      arrow_width = app12->game->renderer->GetWidth();
      goto draw_arrow;
    }
  } else {
    half = 0;
    if (is_world_entry_open == 0) {
      button_icons->SetTextureRect(0x200000, 0xf20000, 0x2d0000, 0x1010000);
      app13 = GetApp();
      arrow_y = (char *)((app13->game->renderer->GetHeight() - 65) << 16);
      app14 = GetApp();
      arrow_width = app14->game->renderer->GetWidth();
      goto draw_arrow;
    }
  }
  return 0;
}

int QuitConfirmScreen::Update(int) {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  ScreenManager *screens;
  int screen;
  App *app5;
  BrewHelpers *helpers3;
  ScreenManager *back_screens;
  int back_screen;
  App *app6;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    if (unknown_4 == 1) {
      unknown_4 = 0;
      unknown_8 = 1;
    } else {
      goto done;
    }
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
    if (unknown_8 == 1) {
      unknown_8 = 0;
      unknown_4 = 1;
    } else {
      goto done;
    }
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_SELECT) != 0) {
    app4 = GetApp();
    app4->game->sound->Play(80);
    helpers = (BrewHelpers *)GET_HELPER();
    if (unknown_8 == 1) {
      helpers2 = (BrewHelpers *)GET_HELPER();
      if (helpers->GetAppInstance()->game->screens->previous_screen == 3) {
        screen = 3;
        screens = helpers2->GetAppInstance()->game->screens;
      } else {
        screen = 4;
        screens = helpers2->GetAppInstance()->game->screens;
      }
      screens->ChangeScreen(screen);
    } else {
      helpers->GetAppInstance()->game->Quit();
    }
  }
  app5 = GetApp();
  if (app5->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    helpers3 = (BrewHelpers *)GET_HELPER();
    if (GetApp()->game->screens->previous_screen == 3) {
      back_screen = 3;
      back_screens = helpers3->GetAppInstance()->game->screens;
    } else {
      back_screen = 4;
      back_screens = helpers3->GetAppInstance()->game->screens;
    }
    back_screens->ChangeScreen(back_screen);
  }
  app6 = GetApp();
  app6->game->input->ClearAllKeys();
done:;
  return 1;
}

int PauseMenu::Initialise() {
  int file_name;
  int name_parts[3];
  Sprite *radio_sprite;
  int old_text;
  Sprite *money_sprite;
  int old_text2;
  Sprite *pipes_sprite;
  int old_text3;
  Sprite *cutscene_sprite;
  int old_text4;
  App *app;
  Sprite *portrait_sprite;
  int old_text5;
  Sprite *loading_sprite;
  int old_text6;
  App *app2;
  int loading_width;
  App *app3;
  Sprite *ending_sprite;
  int old_text7;
  App *app4;
  int ending_width;
  App *app5;

  radio_sprite = new Sprite(GetApp()->game->engine);
  highlight_bar = radio_sprite;
  String_CreateLimited3((String *)&file_name, "radio_msg_map_menu.png", NULL);
  VCALL(radio_sprite, QUAD_LOAD_TEXTURE)(radio_sprite, &file_name, 1);
  old_text = file_name;
  FREE(old_text);
  highlight_bar->SetSize(0, 0, 0xe10000, 0x110000);
  highlight_bar->SetTextureRect(0, 0xee0000, 0x1000000, 0xff0000);
  highlight_bar->is_blended = 1;
  highlight_bar->blend_mode = 1;
  money_sprite = (Sprite *)(int *)new Sprite(GetApp()->game->engine);
  money_icons = money_sprite;
  String_CreateFromTextC((String *)&file_name, "dollers_adams_gb.png", NULL);
  VCALL(money_sprite, QUAD_LOAD_TEXTURE)(money_sprite, &file_name, 1);
  old_text2 = file_name;
  FREE(old_text2);
  pipes_sprite = new Sprite(GetApp()->game->engine);
  legend_icons = pipes_sprite;
  file_name = 0;
  name_parts[1] = (int)"hack_screen_pipes.png";
  name_parts[2] = 0;
  *name_parts = (int)"hack_screen_pipes.png";
  ((String *)&file_name)->AssignLimited((ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator delete[]((void *)name_parts[1]);
  }
  VCALL(pipes_sprite, QUAD_LOAD_TEXTURE)(pipes_sprite, &file_name, 1);
  old_text3 = file_name;
  FREE(old_text3);
  legend_icons->SetSize(0, 0, 0x220000, 0x220000);
  legend_icons->is_blended = 1;
  legend_icons->blend_mode = 1;
  if (GetApp()->game->level_number >= 6) {
    cutscene_sprite = new Sprite(GetApp()->game->engine);
    banner_sprite = cutscene_sprite;
    name_parts[1] = (int)"cutscene1_16_17.png";
    name_parts[2] = 0;
    *name_parts = (int)"cutscene1_16_17.png";
    ((String *)&file_name)->AssignLimited((ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator delete[]((void *)name_parts[1]);
    }
    VCALL(cutscene_sprite, QUAD_LOAD_TEXTURE)(cutscene_sprite, &file_name, 1);
    old_text4 = file_name;
    FREE(old_text4);
    banner_sprite->SetTextureRect(0, 0, 0xf00000, 8192000);
    app = GetApp();
    banner_sprite->SetSize(0, 0, app->game->renderer->GetWidth() * 0x10000, 8192000);
    Sprite_SetPosition(banner_sprite, 0, 0x140000);
    banner_sprite->is_blended = 1;
    banner_sprite->blend_mode = 1;
    portrait_sprite = new Sprite(GetApp()->game->engine);
    character_sprite = portrait_sprite;
    name_parts[1] = (int)"cutscene1_16a.png";
    name_parts[2] = 0;
    *name_parts = (int)"cutscene1_16a.png";
    ((String *)&file_name)->AssignLimited((ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator delete[]((void *)name_parts[1]);
    }
    VCALL(portrait_sprite, QUAD_LOAD_TEXTURE)(portrait_sprite, &file_name, 1);
    old_text5 = file_name;
    FREE(old_text5);
    character_sprite->SetTextureRect(0, 0, 0xcf0000, 0xcd0000);
    character_sprite->SetSize(0, 0, 0x220000, 0x220000);
    character_sprite->is_blended = 1;
    character_sprite->blend_mode = 1;
    loading_sprite = new Sprite(GetApp()->game->engine);
    quote_backdrop = loading_sprite;
    name_parts[1] = (int)"loading_screen.png";
    name_parts[2] = 0;
    *name_parts = (int)"loading_screen.png";
    ((String *)&file_name)->AssignLimited((ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator delete[]((void *)name_parts[1]);
    }
    VCALL(loading_sprite, QUAD_LOAD_TEXTURE)(loading_sprite, &file_name, 1);
    old_text6 = file_name;
    FREE(old_text6);
    quote_backdrop->SetTextureRect(0, 0, 0x1000000, 0x1000000);
    app2 = GetApp();
    loading_width = app2->game->renderer->GetWidth();
    app3 = GetApp();
    quote_backdrop->SetSize(0, 0, app3->game->renderer->GetWidth() * 0x10000, loading_width * 0x10000);
    quote_backdrop->is_blended = 1;
    quote_backdrop->blend_mode = 1;
    ending_sprite = new Sprite(GetApp()->game->engine);
    results_backdrop = ending_sprite;
    String_CreateLimited2_2((String *)&file_name, "fortprolic.png", NULL);
    VCALL(ending_sprite, QUAD_LOAD_TEXTURE)(ending_sprite, &file_name, 1);
    old_text7 = file_name;
    FREE(old_text7);
    results_backdrop->SetTextureRect(0, 0, 0xd10000, 0xeb0000);
    app4 = GetApp();
    ending_width = app4->game->renderer->GetWidth();
    app5 = GetApp();
    results_backdrop->SetSize(0, 0, app5->game->renderer->GetWidth() * 0x10000, (ending_width - 50) << 16);
    results_backdrop->is_blended = 1;
    results_backdrop->blend_mode = 1;
  }
  GetApp()->game->is_paused = 0;
  GetApp()->game->quit_to_menu = 0;
  unknown_14 = 0;
  page = 0;
  selection = 1;
  is_auto_lock_on = 1;
  save_timer = 0;
  unknown_181c0 = 0;
  is_save_suspended = 0;
  page_timer = 0;
  is_confirmed = 0;
  is_message_shown = 0;
  shown_page = 0;
  return 0;
}

void PauseMenu::LoadAudioDiaries() {
  char line[100];
  int file[68];
  AnyData *count;
  int i;
  int entry;

  TextFile_Create((TextFile *)file);
  STRCPY(line, "audiodiary.txt");
  if (((TextFile *)file)->Open(line) != NULL) {
    entry_count = GetApp()->game->audio_diary_count;
    count = ((TextFile *)file)->ReadInt();
    for (i = 1; i <= (short)(int)count; i++) {
      ((TextFile *)file)->ReadString(line, 20);
      entry = i * 1105 + (int)this;
      ((TextFile *)file)->ReadLine((char *)(entry + 0x105fa), 25);
      ((TextFile *)file)->ReadLine((char *)(entry + 0x10a19), 30);
      ((TextFile *)file)->ReadLine((char *)(entry + 0x10631), 600);
    }
  }
  ((TextFile *)file)->Destroy(0);
}

void PauseMenu::LoadControlsText() {
  int file[68];
  char text[1000];
  AnyData *length;

  TextFile_Create((TextFile *)file);
  if (((TextFile *)file)->Open("controls.txt") != NULL) {
    STRCPY(text, file[2]);
    length = (AnyData *)STRLEN(text);
    *(signed char *)((int)text + STRLEN(text) - 8) = 0;
    GetApp()->game->text->WrapText(text, (unsigned int)length);
  }
  ((TextFile *)file)->Destroy(0);
}

// Finds the entry for a goal in the help file and fills the goals page with its text.
void PauseMenu::LoadGoalText(unsigned int goal_id) {
  char line[500];
  int text_file[68];
  Tag tag;
  int tag_end;
  int goal_slot;
  int page_count;
  unsigned int page_index;
  int line_count;
  unsigned int goal_number;
  int title_offset;
  PauseMenu *title_menu;
  int body_offset;
  PauseMenu *body_menu;

  if (!(goal_id == 0 || goal_id >= 50)) {
    TextFile_Create((TextFile *)text_file);
    tag_end = *&empty_text_4;
    tag.unknown_0 = *&goal_tag_template;
    tag.tag_end = tag_end;
    SPRINTF(&tag, "G%d", goal_id);
    goal_slot = 0;
    if (((TextFile *)text_file)->Open("goals_help_page.txt") != NULL) {
      page_count = (int)((TextFile *)text_file)->ReadInt();
      page_index = 0;
      GetApp()->game->level->pause_menu->goal_count = 0;
      for (; page_index < (unsigned int)(page_count & 255); page_index = (page_index + 1) & 255) {
        ((TextFile *)text_file)->ReadLine(line, 200);
        if (STRCMP(&tag, line) == 0) {
          ((TextFile *)text_file)->ReadLine(line, 200);
          line_count = (int)((TextFile *)text_file)->ReadInt();
          GetApp()->game->level->pause_menu->goal_count = (signed char)line_count;
          while (STRCMP("WASTE", line) != 0) {
            ((TextFile *)text_file)->ReadLine(line, 200);
            goal_number = ATOI(line) - 1;
            if (goal_number < 5) {
              goal_slot = goal_number & 255;
              ((TextFile *)text_file)->ReadLine(line, 200);
              title_offset = 75 * goal_slot;
              SPRINTF((int)GetApp()->game->level->pause_menu + title_offset * 2 + 0x1727d, blank_goal_text);
              SPRINTF((int)GetApp()->game->level->pause_menu + 125 * goal_slot * 4 + 0x17601, blank_goal_text);
              if (STRCMP("WASTE", line) != 0) {
                title_menu = GetApp()->game->level->pause_menu;
                SPRINTF((int)GetApp()->game->level->pause_menu + title_offset * 2 + 0x1727d, "%s%s\r\n",
                        (int)title_menu + title_offset * 2 + 0x1727d, line);
              }
              ((TextFile *)text_file)->ReadLine(line, 200);
            }
            if (STRCMP("WASTE", line) == 0) {
              continue;
            }
            body_offset = 125 * goal_slot;
            body_menu = GetApp()->game->level->pause_menu;
            SPRINTF((int)GetApp()->game->level->pause_menu + body_offset * 4 + 0x17601, "%s%s\r\n",
                    (int)body_menu + body_offset * 4 + 0x17601, line);
          }
          ((TextFile *)text_file)->NextLine();
          break;
        }
        do {
          ((TextFile *)text_file)->ReadLine(line, 200);
        } while (STRCMP("WASTE", line) != 0);
        ((TextFile *)text_file)->NextLine();
      }
    }
    ((TextFile *)text_file)->Destroy(0);
  }
}

void PauseMenu::LoadHelpPages(int section) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char file_name[52];
    int file[68];
  } together;
  auto &file_name = together.file_name;
  auto &file = together.file;
#else
  int file[68];
  char file_name[52];
#endif
  int i;
  int entry;

  TextFile_Create((TextFile *)file);
  switch (section - 11) {
  default:
    break;
  case 0:
    section = 5;
    STRCPY(file_name, "notes.txt");
    break;
  case 1:
    section = 17;
    STRCPY(file_name, "welcome_to_rapture2.txt");
    break;
  case 2:
    section = 5;
    STRCPY(file_name, "snacks_and_medicinals.txt");
    break;
  case 3:
    section = 5;
    STRCPY(file_name, "weapons.txt");
    break;
  case 4:
    section = 10;
    STRCPY(file_name, "ammo.txt");
    break;
  case 5:
    section = 5;
    STRCPY(file_name, "security_system.txt");
    break;
  }
  if (((TextFile *)file)->Open(file_name) != NULL) {
    for (i = 1; i <= section; i++) {
      entry = (int)this + 105 * i * 16;
      ((TextFile *)file)->ReadLine((char *)(entry + 60), 30);
      ((TextFile *)file)->ReadLine((char *)(entry + 90), 50);
      ((TextFile *)file)->ReadLine((char *)(entry + 140), 1600);
    }
  }
  ((TextFile *)file)->Destroy(0);
}

void PauseMenu::LoadRadioMessages() {
  char line[100];
  int file[68];
  App *app;
  AnyData *count;
  int i;
  int entry;

  TextFile_Create((TextFile *)file);
  app = GetApp();
  switch (app->game->level_number) {
  default:
    break;
  case 0:
  case 1:
    STRCPY(line, "radiomessageslevel1.txt");
    break;
  case 2:
  case 3:
    STRCPY(line, "radiomessageslevel2.txt");
    break;
  case 4:
  case 5:
    STRCPY(line, "radiomessageslevel3.txt");
    break;
  case 6:
    STRCPY(line, "radiomessageslevel4.txt");
    break;
  }
  if (((TextFile *)file)->Open(line) != NULL) {
    entry_count = GetApp()->game->radio_message_count;
    count = ((TextFile *)file)->ReadInt();
    for (i = 1; i <= (short)(int)count; i++) {
      ((TextFile *)file)->ReadString(line, 20);
      entry = (int)this + 415 * i * 2;
      ((TextFile *)file)->ReadLine((char *)(entry + 33816), 30);
      ((TextFile *)file)->ReadLine((char *)(entry + 34591), 35);
      ((TextFile *)file)->ReadLine((char *)(entry + 33871), 420);
    }
  }
  ((TextFile *)file)->Destroy(0);
}

int PauseMenu::PollClearKey(int event, int event_data) {
  App *app;

  app = GetApp();
  app->game->input->IsKeyDown(KEY_CLEAR);
  return 1;
}

int PauseMenu::PollSelectKey(int event, int event_data) {
  App *app;

  app = GetApp();
  app->game->input->IsKeyDown(KEY_SELECT);
  return 1;
}

int PauseMenu::Render(int unused_value) {
  unsigned char map_page;
  int strip_y;
  unsigned char overlay_page;
  App *app;
  App *app2;
  App *app3;
  int screen_height;
  TextDrawer *drawer;
  char *title;
  int title_x;

  map_page = *(signed char *)&page;
  switch ((unsigned int)map_page) {
  default:
    map_background->SpriteRender(0);
    strip_y = 42;
    do {
      Sprite_SetPosition(map_popup, 0, strip_y * 0x10000);
      ((int *)map_popup)[46] = 1;
      map_popup->blend_mode = 1;
      map_popup->SpriteRender(0);
      strip_y += 6;
    } while (strip_y <= 276);
  case 0:
  case 1:
  case 2:
  case 5:
  case 19:
  case 20:
  case 21:
  case 22:
  case 23:
  case 24:
  case 25:
  case 26:
  case 27:
    break;
  }
  switch (page) {
  default:
    break;
  case 1:
    DrawMainMenu();
    break;
  case 23:
    DrawPhotograph();
    break;
  case 2:
    DrawOptions();
    break;
  case 3:
    DrawGoals();
    break;
  case 4:
    DrawMessagesIndex();
    break;
  case 6:
    DrawHelpIndex();
    break;
  case 7:
    DrawRadioMessages();
    break;
  case 8:
    DrawAudioDiaries();
    break;
  case 9:
    DrawRadioMessageText();
    break;
  case 10:
    DrawAudioDiaryText();
    break;
  case 11:
    DrawNotes();
    break;
  case 12:
    DrawWorldPages();
    break;
  case 13:
    DrawSnackPages();
    break;
  case 14:
    DrawWeaponPages();
    break;
  case 15:
    DrawAmmoPages();
    break;
  case 16:
    DrawSecurityPages();
    break;
  case 5:
    DrawControls();
    break;
  case 18:
    DrawMap();
    break;
  case 19:
    DrawOverwriteConfirm();
    break;
  case 20:
    DrawSaving();
    break;
  case 21:
    DrawSaveBeforeMenuConfirm();
    break;
  case 22:
    DrawSaveBeforeExitConfirm();
    break;
  case 24:
    DrawLevelComplete();
    break;
  case 25:
    DrawLoadConfirm();
    break;
  case 26:
    DrawDownloadStatus();
    break;
  case 27:
    DrawMapLegend();
  case 0:
  case 17:
    break;
  }
  overlay_page = *(signed char *)&page;
  switch ((unsigned int)overlay_page) {
  default:
    if (button_icons != NULL) {
      if (*(unsigned short *)&title_id != 1) {
        button_icons->SetTextureRect(0x10000, 0xf30000, 0xf0000, 0x1000000);
        app = GetApp();
        Sprite_SetPosition(button_icons, 0x6b0000, (app->game->renderer->GetHeight() >> 1) - 138 << 16);
        button_icons->SpriteRender(0);
        if (*(unsigned short *)&title_id == 4) {
          goto draw_back_hint;
        }
      }
      button_icons->SetTextureRect(0x2f0000, 0xf30000, 0x3d0000, 0x1000000);
      app2 = GetApp();
      Sprite_SetPosition(button_icons, 0xde0000, (app2->game->renderer->GetHeight() >> 1) - 138 << 16);
      button_icons->SpriteRender(0);
    draw_back_hint:;
      if (page != 18) {
        app3 = GetApp();
        screen_height = app3->game->renderer->GetHeight();
        GetApp()->game->text->DrawText("BACK (LSK)", 5, screen_height - 12, 10, 0);
      }
    }
    switch (title_id) {
    case 4:
      drawer = GetApp()->game->text;
      title = "HELP";
      title_x = 42;
      drawer->DrawText(title, title_x, 17, 15, 0);
      break;
    case 1:
      drawer = GetApp()->game->text;
      title = "GOALS";
      title_x = 40;
      drawer->DrawText(title, title_x, 17, 15, 0);
      break;
    case 3:
      drawer = GetApp()->game->text;
      title = "MESSAGES";
      title_x = 30;
      drawer->DrawText(title, title_x, 17, 15, 0);
      break;
    }
  case 0:
  case 1:
  case 2:
  case 5:
  case 19:
  case 20:
  case 21:
  case 22:
  case 23:
  case 24:
  case 25:
  case 26:
  case 27:
    break;
  }
  return 0;
}

int PauseMenu::SetPage(int page) {
  if (requested_page != page) {
    requested_page = (signed char)page;
    page_scroll = 0;
  }
  return (int)this + 32768;
}

int PauseMenu::Update() {
  unsigned char page;

  GetApp()->game->is_paused = 1;
  switch (*(signed char *)&this->page) {
  default:
    UpdateTabs(1);
  case 1:
  case 2:
  case 5:
  case 19:
  case 20:
  case 21:
  case 22:
  case 23:
  case 24:
  case 25:
  case 26:
  case 27:
    break;
  }
  page = *(signed char *)&this->page;
  switch (page) {
  default:
    break;
  case 1:
    entry_count = 6;
    UpdateMainMenu(6, page);
    break;
  case 23:
    PollSelectKey(6, page);
    break;
  case 2:
    entry_count = 9;
    UpdateOptions(6, page);
    break;
  case 3:
    UpdateGoals(6, page);
    break;
  case 4:
    entry_count = 2;
    UpdateMessagesIndex(6, page);
    break;
  case 6:
    entry_count = 6;
    UpdateHelpIndex(6, page);
    break;
  case 7:
    UpdateRadioMessages(6, page);
    break;
  case 8:
    UpdateAudioDiaries(6, page);
    break;
  case 9:
    UpdateRadioMessageText(6, page);
    break;
  case 10:
    UpdateAudioDiaryText(6, page);
    break;
  case 11:
    entry_count = 5;
    UpdateNotes(6, page);
    break;
  case 12:
    entry_count = 17;
    UpdateWorldPages(6, page);
    break;
  case 13:
    entry_count = 5;
    UpdateSnackPages(6, page);
    break;
  case 14:
    entry_count = 5;
    UpdateWeaponPages(6, page);
    break;
  case 15:
    UpdateAmmoPages(6, page);
    break;
  case 16:
    entry_count = 5;
    UpdateSecurityPages(6, page);
    break;
  case 5:
    UpdateControls(6, page);
    break;
  case 18:
    entry_count = 5;
    UpdateMap(6, page);
    break;
  case 19:
    UpdateOverwriteConfirm(6, page);
    break;
  case 20:
    UpdateSaving(6, page);
    break;
  case 21:
    UpdateSaveBeforeMenuConfirm(6, page);
    break;
  case 22:
    UpdateSaveBeforeExitConfirm(6, page);
    break;
  case 24:
    PollClearKey(6, page);
    break;
  case 25:
    UpdateLoadConfirm(6, page);
    break;
  case 27:
    UpdateMapLegend(6, page);
  case 0:
  case 17:
  case 26:
    break;
  }
  return 0;
}

int PauseMenu::UpdateAmmoPages(int event, int event_data) {
  App *app;
  unsigned short old_selection;
  App *app2;
  unsigned short previous_selection;
  App *app3;
  App *app4;
  App *app5;
  int is_open;
  App *app6;
  App *app7;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0 && is_ammo_entry_open == 0) {
    if (*(unsigned short *)&selection != 10) {
      old_selection = selection;
      selection = old_selection + 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0 && is_ammo_entry_open == 0) {
    if (*(unsigned short *)&selection != 1) {
      previous_selection = selection;
      selection = previous_selection - 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_CLEAR) == 0) {
    app4 = GetApp();
    if (app4->game->input->IsKeyDown(KEY_SOFT_LEFT) == 0) {
      goto check_select;
    }
  }
  if (is_ammo_entry_open == 0) {
    selection = 5;
    page = 6;
  } else {
    is_ammo_entry_open = 0;
  }
  GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
check_select:;
  app5 = GetApp();
  is_open = 1;
  if (app5->game->input->IsKeyDown(KEY_SELECT) != 0 && is_ammo_entry_open == 0) {
    GetApp()->game->text->ResetScroll();
    GetApp()->game->text->SetFontStyle(16);
    GetApp()->game->text->WrapText((char *)((int)this + 105 * selection * 16 + 140), 180);
    is_ammo_entry_open = is_open;
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
  }
  app6 = GetApp();
  if (app6->game->input->IsKeyDown(KEY_SOFT_RIGHT) != 0) {
    selection = 1;
    page = 1;
    GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  }
  app7 = GetApp();
  app7->game->input->ClearAllKeys();
  return 0;
}

int PauseMenu::UpdateAudioDiaries(int event, int event_data) {
  App *app;
  unsigned short old_selection;
  App *app2;
  unsigned short previous_selection;
  App *app3;
  App *app4;
  App *app5;
  App *app6;
  App *app7;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    if (*(unsigned short *)&selection != *(unsigned short *)&entry_count) {
      old_selection = selection;
      selection = old_selection + 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
    if (*(unsigned short *)&selection != 1) {
      previous_selection = selection;
      selection = previous_selection - 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_CLEAR) == 0) {
    app4 = GetApp();
    if (app4->game->input->IsKeyDown(KEY_SOFT_LEFT) == 0) {
      goto check_select;
    }
  }
  selection = 2;
  page = 4;
  GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
check_select:;
  if (*(unsigned short *)&GetApp()->game->audio_diary_count != 0) {
    app5 = GetApp();
    if (app5->game->input->IsKeyDown(KEY_SELECT) != 0) {
      GetApp()->game->text->SetFontStyle(16);
      GetApp()->game->text->WrapText(
          (char *)((int)this + *(short *)((int)this + selection * 2 + 0x105c8) * 1105 + 0x10631), 180);
      GetApp()->game->text->ResetScroll();
      page = 10;
      GetApp()->game->QueueKeyRelease(KEY_SELECT);
    }
  }
  app6 = GetApp();
  if (app6->game->input->IsKeyDown(KEY_SOFT_RIGHT) != 0) {
    selection = 1;
    page = 1;
    GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  }
  app7 = GetApp();
  app7->game->input->ClearAllKeys();
  return 0;
}

int PauseMenu::UpdateAudioDiaryText(int event, int event_data) {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    GetApp()->game->text->ScrollDown();
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
    GetApp()->game->text->ScrollUp();
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_CLEAR) == 0) {
    app4 = GetApp();
    if (app4->game->input->IsKeyDown(KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  page = 8;
  GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
check_menu_key:;
  app5 = GetApp();
  if (app5->game->input->IsKeyDown(KEY_SOFT_RIGHT) != 0) {
    selection = 1;
    page = 1;
    GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  }
  return 0;
}

int PauseMenu::UpdateControls(int event, int event_data) {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    GetApp()->game->text->ScrollDown();
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
    GetApp()->game->text->ScrollUp();
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    option_selection = 1;
    selection = 1;
    page = 2;
    GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_SELECT) != 0) {
    option_selection = 0;
    selection = 0;
    volume_level = 5;
    page = 2;
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
  }
  app5 = GetApp();
  app5->game->input->ClearAllKeys();
  return 0;
}

int PauseMenu::UpdateGoals(int event, int event_data) {
  int closed;
  int opened;
  App *app;
  App *app2;
  short current;
  App *app3;
  App *app4;
  App *app5;
  App *app6;
  short new_selection;

  closed = 0;
  opened = 1;
  if (is_goal_open == 0 && goal_count != 0) {
    app = GetApp();
    if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
      if (selection < 0) {
        new_selection = (short)(goal_count - 1);
        selection = new_selection;
      } else if (selection >= goal_count) {
        new_selection = (short)(goal_count - 1);
        selection = new_selection;
      } else if (selection < goal_count - 1) {
        new_selection = (short)(selection + 1);
        selection = new_selection;
      }
      GetApp()->game->QueueKeyRelease(KEY_DOWN);
    }
    app2 = GetApp();
    if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
      current = selection;
      if (current < 0) {
        current = goal_count;
        selection = (unsigned short)current - 1;
      } else if (*(unsigned short *)&selection != 0 && current > 0) {
        selection = (unsigned short)current - 1;
      }
      GetApp()->game->QueueKeyRelease(KEY_UP);
    }
    app3 = GetApp();
    if (app3->game->input->IsKeyDown(KEY_SELECT) != 0) {
      is_goal_open = opened;
      GetApp()->game->text->SetFontStyle(16);
      GetApp()->game->text->WrapText((char *)((int)this + 125 * selection * 4 + 0x17601), 180);
      GetApp()->game->QueueKeyRelease(KEY_SELECT);
    }
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_CLEAR) == 0) {
    app5 = GetApp();
    if (app5->game->input->IsKeyDown(KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
  if (is_goal_open == 0) {
    selection = 1;
    page = 1;
  } else {
    is_goal_open = closed;
  }
check_menu_key:;
  app6 = GetApp();
  if (app6->game->input->IsKeyDown(KEY_SOFT_RIGHT) != 0) {
    selection = 1;
    page = 1;
    GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  }
  return 1;
}

int PauseMenu::UpdateHelpIndex(int event, int event_data) {
  App *app;
  unsigned short old_selection;
  App *app2;
  unsigned short previous_selection;
  App *app3;
  App *app4;
  App *app5;
  App *app6;
  signed char new_page;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    if (*(unsigned short *)&selection != 6) {
      old_selection = selection;
      selection = old_selection + 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
    if (*(unsigned short *)&selection != 1) {
      previous_selection = selection;
      selection = previous_selection - 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_SELECT) != 0) {
    switch (selection) {
    default:
      break;
    case 1:
      selection = 1;
      LoadHelpPages(11);
      new_page = 11;
      *(signed char *)&page = new_page;
      break;
    case 2:
      selection = 1;
      LoadHelpPages(12);
      new_page = 12;
      *(signed char *)&page = new_page;
      break;
    case 3:
      selection = 1;
      LoadHelpPages(13);
      new_page = 13;
      *(signed char *)&page = new_page;
      break;
    case 4:
      selection = 1;
      LoadHelpPages(14);
      new_page = 14;
      *(signed char *)&page = new_page;
      break;
    case 5:
      selection = 1;
      LoadHelpPages(15);
      new_page = 15;
      *(signed char *)&page = new_page;
      break;
    case 6:
      selection = 1;
      LoadHelpPages(16);
      new_page = 16;
      *(signed char *)&page = new_page;
    case 0:
      break;
    }
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_CLEAR) == 0) {
    app5 = GetApp();
    if (app5->game->input->IsKeyDown(KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  page = 1;
  GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
check_menu_key:;
  app6 = GetApp();
  if (app6->game->input->IsKeyDown(KEY_SOFT_RIGHT) != 0) {
    selection = 1;
    page = 1;
    GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  }
  return 1;
}

// On yes, reads the saved game back in and starts loading its level.
int PauseMenu::UpdateLoadConfirm(int event, int event_data) {
  int save_header[25];
  int save_name;
  App *app;
  unsigned short old_selection;
  App *app2;
  unsigned short previous_selection;
  App *app3;
  App *app4;
  App *app5;
  FileManager *file_manager;
  int save_file;
  int save_name_data;
  App *app6;
  App *app7;
  FileManager *reader;
  short saved_level;
  App *app8;
  BrewHelpers *helpers;
  Level *level;
  App *app9;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    if (*(unsigned short *)&selection != 2) {
      old_selection = selection;
      selection = old_selection + 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    if (*(unsigned short *)&selection != 1) {
      previous_selection = selection;
      selection = previous_selection - 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_CLEAR) != 0) {
    page = 1;
    selection = 1;
    GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SELECT) != 0) {
    app5 = GetApp();
    VCALL(app5->game->sound, SOUND_PLAY)(app5->game->sound, 80);
    switch (selection) {
    case 2:
      selection = 1;
      page = 1;
    default:
      break;
    case 1:
      file_manager = GetApp()->game->engine->files;
      String_CreateLimited((String *)&save_name, "savedata.dat", NULL);
      save_file = VCALL(file_manager, FILE_OPEN)(file_manager, &save_name, 1);
      save_name_data = save_name;
      FREE(save_name_data);
      app6 = GetApp();
      VCALL(app6->game->engine->files, FILE_SEEK)(app6->game->engine->files, save_file, 0, 22000);
      app7 = GetApp();
      VCALL(app7->game->engine->files, FILE_READ)(app7->game->engine->files, save_file, save_header, 100);
      reader = GetApp()->game->engine->files;
      VCALL(reader, 24)(reader, save_file, &GetApp()->game->save->offset_8, 1432);
      saved_level = GetApp()->game->save->level_number;
      GetApp()->game->level_number = saved_level;
      GetApp()->game->unknown_230 = 2;
      app8 = GetApp();
      VCALL(app8->game->engine->files, FILE_CLOSE)(app8->game->engine->files, save_file);
      GetApp()->game->level->level_view_2 = (Level *)1;
      helpers = (BrewHelpers *)GET_HELPER();
      if (GetApp()->game->downloads->RequireLevelFiles(0) != 0) {
        helpers->GetAppInstance()->game->level->is_first_choice = 1;
        level = GetApp()->game->level;
        GetApp();
        level->ChangeState(26, 10);
      } else {
        helpers->GetAppInstance()->game->needs_cleanup = 1;
        GetApp()->game->SetState(0);
      }
      break;
    }
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
  }
  app9 = GetApp();
  app9->game->input->ClearAllKeys();
  return 1;
}

// Handles keys on the top pause menu, which has a Load entry only when a save exists.
int PauseMenu::UpdateMainMenu(int event, int event_data) {
  char save_header[16];
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char save_check[8];
    int save_name;
  } together;
  auto &save_check = together.save_check;
  auto &save_name = together.save_name;
#else
  int save_name;
  char save_check[8];
#endif
  int other_save_name;
  FileManager *file_manager;
  int save_file;
  int save_name_data;
  App *app;
  App *app2;
  int compare_result;
  BrewHelpers *helpers;
  App *app3;
  unsigned short old_selection;
  App *app4;
  App *app5;
  App *app6;
  BrewHelpers *helpers2;
  Sprite *slider;
  int slider_name_data;
  Sprite *icon;
  CameraNode *icon_x;
  MapScreen *map_frame;
  int map_level;
  App *app7;
  App *app8;
  unsigned short upper_selection;
  App *app9;
  App *app10;
  App *app11;
  FileManager *other_file_manager;
  int other_name_data;
  App *app12;
  App *app13;
  App *app14;
  App *app15;
  App *app16;
  BrewHelpers *helpers3;
  Sprite *other_slider;
  int other_slider_name_data;
  Sprite *other_icon;
  CameraNode *other_icon_x;
  MapScreen *other_map_frame;
  int other_map_level;
  App *app17;
  App *app18;
  short wrapped_selection;
  signed char next_page;
  short low_wrapped_selection;
  signed char low_next_page;

  is_note_open = 0;
  is_world_entry_open = 0;
  is_snack_entry_open = 0;
  is_weapon_entry_open = 0;
  is_ammo_entry_open = 0;
  is_security_entry_open = 0;
  if (UpdateResume(1) != 0) {
    return 0;
  }
  file_manager = GetApp()->game->engine->files;
  String_CreateLimited((String *)&save_name, "savedata.dat", NULL);
  save_file = VCALL(file_manager, FILE_OPEN)(file_manager, &save_name, 2);
  save_name_data = save_name;
  FREE(save_name_data);
  app = GetApp();
  VCALL(app->game->engine->files, FILE_SEEK)(app->game->engine->files, save_file, 0, 30);
  app2 = GetApp();
  VCALL(app2->game->engine->files, FILE_READ)(app2->game->engine->files, save_file, save_header, 10);
  compare_result = STRCMP(save_header, "SAVED");
  AT(int, save_header, 12) = (int)this + 0x17000;
  helpers = (BrewHelpers *)GET_HELPER();
  if (compare_result != 0) {
    app3 = helpers->GetAppInstance();
    if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_DOWN) != 0) {
      if (*(unsigned short *)&selection != 9) {
        old_selection = selection;
        selection = old_selection + 1;
      } else {
        selection = 1;
      }
    }
    app4 = GetApp();
    if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_UP) != 0) {
      if (*(unsigned short *)&selection != 1) {
        wrapped_selection = (short)(*(unsigned short *)&selection - 1);
      } else {
        wrapped_selection = 9;
      }
      selection = wrapped_selection;
    }
    app5 = GetApp();
    if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_CLEAR) != 0) {
      if (radio_icon != NULL) {
        delete radio_icon;
        radio_icon = NULL;
      }
      if (map_background != NULL) {
        delete map_background;
        map_background = NULL;
      }
      if (frame != NULL) {
        delete frame;
        frame = NULL;
      }
      if (button_icons != NULL) {
        delete button_icons;
        button_icons = NULL;
      }
      selection = 1;
      page = 0;
      GetApp()->game->is_paused = 0;
      GetApp()->game->level->ReturnToPreviousState();
    }
    app6 = GetApp();
    if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_SELECT) != 0) {
      switch (selection) {
      default:
        break;
      case 1:
        if (radio_icon != NULL) {
          delete radio_icon;
          radio_icon = NULL;
        }
        if (map_background != NULL) {
          delete map_background;
          map_background = NULL;
        }
        if (frame != NULL) {
          delete frame;
          frame = NULL;
        }
        if (button_icons != NULL) {
          delete button_icons;
          button_icons = NULL;
        }
        selection = 1;
        page = 0;
        GetApp()->game->is_paused = 0;
        GetApp()->game->level->ReturnToPreviousState();
        break;
      case 2:
        title_id = 2;
        CreateMapSprites();
        if (frame != NULL) {
          delete frame;
          frame = NULL;
        }
        frame = new MapScreen();
        page = 18;
        if (GetApp()->game->level_number == 0) {
          map_frame = frame;
          map_level = 0;
          map_frame->Open(map_level);
        } else if (GetApp()->game->level_number == 1) {
          map_frame = frame;
          map_level = 1;
          map_frame->Open(map_level);
        } else if (GetApp()->game->level_number == 2) {
          map_frame = frame;
          map_level = 2;
          map_frame->Open(map_level);
        } else if (GetApp()->game->level_number == 3) {
          map_frame = frame;
          map_level = 3;
          map_frame->Open(map_level);
        } else if (GetApp()->game->level_number == 4) {
          map_frame = frame;
          map_level = 4;
          map_frame->Open(map_level);
        } else if (GetApp()->game->level_number == 5) {
          map_frame = frame;
          map_level = 5;
          map_frame->Open(map_level);
        } else if (GetApp()->game->level_number == 6) {
          map_frame = frame;
          map_level = 6;
          map_frame->Open(map_level);
        }
        break;
      case 6:
        selection = 1;
        save_timer = 1;
        if (GetApp()->game->level_number < 7) {
          is_save_suspended = 0;
          next_page = 20;
          *(signed char *)&page = next_page;
        }
        break;
      case 7:
        option_selection = 0;
        selection = 0;
        helpers2 = (BrewHelpers *)GET_HELPER();
        if (GetApp()->game->screens->is_first_options != 0) {
          volume_level = helpers2->GetAppInstance()->game->sound->volume / 20;
          GetApp()->game->screens->is_first_options = 0;
        } else {
          volume_level = helpers2->GetAppInstance()->game->sound->volume / 20;
        }
        if (GetApp()->game->is_sound_on == 0) {
          volume_level = 0;
        }
        if (slider_sprite != NULL) {
          delete slider_sprite;
          slider_sprite = NULL;
        }
        slider = new Sprite(GetApp()->game->engine);
        slider_sprite = (Sprite *)(int *)slider;
        String_CreateLimited3((String *)&save_name, "radio_msg_map_menu.png", NULL);
        VCALL(slider, QUAD_LOAD_TEXTURE)(slider, &save_name, 1);
        slider_name_data = save_name;
        FREE(slider_name_data);
        ((int *)slider_sprite)[46] = 1;
        slider_sprite->blend_mode = 1;
        page = 2;
        break;
      case 8:
        if (*(unsigned short *)&is_auto_lock_on == 1) {
          is_auto_lock_on = 2;
          GetApp()->game->level->player->is_auto_aim_on = 0;
        } else {
          is_auto_lock_on = 1;
          GetApp()->game->level->player->is_auto_aim_on = 1;
        }
        break;
      case 9:
        selection = 1;
        next_page = 21;
        *(signed char *)&page = next_page;
        break;
      case 3:
        title_id = 1;
        CreateMapSprites();
        if (frame != NULL) {
          delete frame;
          frame = NULL;
        }
        frame = new MapScreen();
        page = 3;
        selection = AT(unsigned char, AT(int, save_header, 12), 636) - 1;
        radio_icon->SetSize(0, 0, 0x120000, 0x140000);
        radio_icon->SetTextureRect(0x910000, 0xc00000, 0xa60000, 0xd40000);
        is_goal_open = 0;
        icon = radio_icon;
        icon_x = (CameraNode *)0x820000;
        Sprite_SetPosition(icon, (int)icon_x, 0x60000);
        break;
      case 4:
        title_id = 3;
        CreateMapSprites();
        if (frame != NULL) {
          delete frame;
          frame = NULL;
        }
        frame = new MapScreen();
        page = 4;
        selection = 1;
        radio_icon->SetSize(0, 0, 0x120000, 0x140000);
        radio_icon->SetTextureRect(0xd30000, 0xc00000, 0xe80000, 0xd40000);
        icon = radio_icon;
        icon_x = (CameraNode *)0xaf0000;
        Sprite_SetPosition(icon, (int)icon_x, 0x60000);
        break;
      case 5:
        title_id = 4;
        CreateMapSprites();
        if (frame != NULL) {
          delete frame;
          frame = NULL;
        }
        frame = new MapScreen();
        selection = 1;
        page = 6;
        radio_icon->SetSize(0, 0, 0x120000, 0x140000);
        radio_icon->SetTextureRect(0xbd0000, 0xc00000, 0xd20000, 0xd40000);
        icon = radio_icon;
        icon_x = (CameraNode *)0xc30000;
        Sprite_SetPosition(icon, (int)icon_x, 0x60000);
      case 0:
        break;
      }
    }
    if (save_file != 0) {
      app7 = GetApp();
      VCALL(app7->game->engine->files, FILE_CLOSE)(app7->game->engine->files, save_file);
    }
  } else {
    app8 = helpers->GetAppInstance();
    if (VCALL(app8->game->input, INPUT_IS_KEY_DOWN)(app8->game->input, KEY_DOWN) != 0) {
      if (*(unsigned short *)&selection != 10) {
        upper_selection = selection;
        selection = upper_selection + 1;
      } else {
        selection = 1;
      }
      if (save_file != 0) {
        app9 = GetApp();
        VCALL(app9->game->engine->files, FILE_CLOSE)(app9->game->engine->files, save_file);
        save_file = 0;
      }
    }
    app10 = GetApp();
    if (VCALL(app10->game->input, INPUT_IS_KEY_DOWN)(app10->game->input, KEY_UP) != 0) {
      if (save_file != 0) {
        app11 = GetApp();
        VCALL(app11->game->engine->files, FILE_CLOSE)(app11->game->engine->files, save_file);
      }
      other_file_manager = GetApp()->game->engine->files;
      String_CreateLimited((String *)&other_save_name, "savedata.dat", NULL);
      save_file = VCALL(other_file_manager, FILE_OPEN)(other_file_manager, &other_save_name, 2);
      other_name_data = other_save_name;
      FREE(other_name_data);
      app12 = GetApp();
      VCALL(app12->game->engine->files, FILE_SEEK)(app12->game->engine->files, save_file, 0, 30);
      app13 = GetApp();
      VCALL(app13->game->engine->files, FILE_READ)(app13->game->engine->files, save_file, save_check, 10);
      if (STRCMP(save_check, "SAVED") != 0 && *(unsigned short *)&selection == 5) {
        selection = 4;
      }
      if (*(unsigned short *)&selection != 1) {
        low_wrapped_selection = (short)(*(unsigned short *)&selection - 1);
      } else {
        low_wrapped_selection = 10;
      }
      selection = low_wrapped_selection;
      if (save_file != 0) {
        app14 = GetApp();
        VCALL(app14->game->engine->files, FILE_CLOSE)(app14->game->engine->files, save_file);
        save_file = 0;
      }
    }
    app15 = GetApp();
    if (VCALL(app15->game->input, INPUT_IS_KEY_DOWN)(app15->game->input, KEY_CLEAR) != 0) {
      if (radio_icon != NULL) {
        delete radio_icon;
        radio_icon = NULL;
      }
      if (map_background != NULL) {
        delete map_background;
        map_background = NULL;
      }
      if (frame != NULL) {
        delete frame;
        frame = NULL;
      }
      if (button_icons != NULL) {
        delete button_icons;
        button_icons = NULL;
      }
      selection = 1;
      page = 0;
      GetApp()->game->is_paused = 0;
      GetApp()->game->level->ReturnToPreviousState();
    }
    app16 = GetApp();
    if (VCALL(app16->game->input, INPUT_IS_KEY_DOWN)(app16->game->input, KEY_SELECT) != 0) {
      switch (selection) {
      default:
        break;
      case 1:
        if (radio_icon != NULL) {
          delete radio_icon;
          radio_icon = NULL;
        }
        if (map_background != NULL) {
          delete map_background;
          map_background = NULL;
        }
        if (frame != NULL) {
          delete frame;
          frame = NULL;
        }
        if (button_icons != NULL) {
          delete button_icons;
          button_icons = NULL;
        }
        selection = 1;
        page = 0;
        GetApp()->game->is_paused = 0;
        GetApp()->game->level->ReturnToPreviousState();
        break;
      case 2:
        title_id = 2;
        CreateMapSprites();
        if (frame != NULL) {
          delete frame;
          frame = NULL;
        }
        frame = new MapScreen();
        page = 18;
        if (GetApp()->game->level_number == 0) {
          other_map_frame = frame;
          other_map_level = 0;
          other_map_frame->Open(other_map_level);
        } else if (GetApp()->game->level_number == 1) {
          other_map_frame = frame;
          other_map_level = 1;
          other_map_frame->Open(other_map_level);
        } else if (GetApp()->game->level_number == 2) {
          other_map_frame = frame;
          other_map_level = 2;
          other_map_frame->Open(other_map_level);
        } else if (GetApp()->game->level_number == 3) {
          other_map_frame = frame;
          other_map_level = 3;
          other_map_frame->Open(other_map_level);
        } else if (GetApp()->game->level_number == 4) {
          other_map_frame = frame;
          other_map_level = 4;
          other_map_frame->Open(other_map_level);
        } else if (GetApp()->game->level_number == 5) {
          other_map_frame = frame;
          other_map_level = 5;
          other_map_frame->Open(other_map_level);
        } else if (GetApp()->game->level_number == 6) {
          other_map_frame = frame;
          other_map_level = 6;
          other_map_frame->Open(other_map_level);
        }
        break;
      case 6:
        selection = 1;
        save_timer = 1;
        if (GetApp()->game->level_number < 7) {
          low_next_page = 19;
          *(signed char *)&page = low_next_page;
        }
        break;
      case 7:
        selection = 1;
        low_next_page = 25;
        *(signed char *)&page = low_next_page;
        break;
      case 8:
        option_selection = 0;
        selection = 0;
        helpers3 = (BrewHelpers *)GET_HELPER();
        if (GetApp()->game->screens->is_first_options != 0) {
          volume_level = helpers3->GetAppInstance()->game->sound->volume / 20;
          GetApp()->game->screens->is_first_options = 0;
        } else {
          volume_level = helpers3->GetAppInstance()->game->sound->volume / 20;
        }
        if (GetApp()->game->is_sound_on == 0) {
          volume_level = 0;
        }
        if (slider_sprite != NULL) {
          delete slider_sprite;
          slider_sprite = NULL;
        }
        other_slider = new Sprite(GetApp()->game->engine);
        slider_sprite = (Sprite *)(int *)other_slider;
        String_CreateLimited3((String *)&save_name, "radio_msg_map_menu.png", NULL);
        VCALL(other_slider, QUAD_LOAD_TEXTURE)(other_slider, &save_name, 1);
        other_slider_name_data = save_name;
        FREE(other_slider_name_data);
        ((int *)slider_sprite)[46] = 1;
        slider_sprite->blend_mode = 1;
        page = 2;
        break;
      case 9:
        if (*(unsigned short *)&is_auto_lock_on == 1) {
          is_auto_lock_on = 2;
          GetApp()->game->level->player->is_auto_aim_on = 0;
        } else {
          is_auto_lock_on = 1;
          GetApp()->game->level->player->is_auto_aim_on = 1;
        }
        break;
      case 10:
        selection = 1;
        low_next_page = 21;
        *(signed char *)&page = low_next_page;
        break;
      case 3:
        title_id = 1;
        CreateMapSprites();
        if (frame != NULL) {
          delete frame;
          frame = NULL;
        }
        frame = new MapScreen();
        page = 3;
        selection = AT(unsigned char, AT(int, save_header, 12), 636) - 1;
        radio_icon->SetSize(0, 0, 0x120000, 0x140000);
        radio_icon->SetTextureRect(0x910000, 0xc00000, 0xa60000, 0xd40000);
        is_goal_open = 0;
        other_icon = radio_icon;
        other_icon_x = (CameraNode *)0x820000;
        Sprite_SetPosition(other_icon, (int)other_icon_x, 0x60000);
        break;
      case 4:
        title_id = 3;
        CreateMapSprites();
        if (frame != NULL) {
          delete frame;
          frame = NULL;
        }
        frame = new MapScreen();
        page = 4;
        selection = 1;
        radio_icon->SetSize(0, 0, 0x120000, 0x140000);
        radio_icon->SetTextureRect(0xd30000, 0xc00000, 0xe80000, 0xd40000);
        other_icon = radio_icon;
        other_icon_x = (CameraNode *)0xaf0000;
        Sprite_SetPosition(other_icon, (int)other_icon_x, 0x60000);
        break;
      case 5:
        title_id = 4;
        CreateMapSprites();
        if (frame != NULL) {
          delete frame;
          frame = NULL;
        }
        frame = new MapScreen();
        selection = 1;
        page = 6;
        radio_icon->SetSize(0, 0, 0x120000, 0x140000);
        radio_icon->SetTextureRect(0xbd0000, 0xc00000, 0xd20000, 0xd40000);
        other_icon = radio_icon;
        other_icon_x = (CameraNode *)0xc30000;
        Sprite_SetPosition(other_icon, (int)other_icon_x, 0x60000);
      case 0:
        break;
      }
    }
    if (save_file != 0) {
      app17 = GetApp();
      VCALL(app17->game->engine->files, FILE_CLOSE)(app17->game->engine->files, save_file);
    }
  }
  app18 = GetApp();
  app18->game->input->ClearAllKeys();
  return 1;
}

int PauseMenu::UpdateMap(int event, int event_data) {
  App *app;
  App *app2;

  frame->Update(0);
  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_CLEAR) == 0) {
    app2 = GetApp();
    if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_SOFT_RIGHT) == 0) {
      return 0;
    }
  }
  selection = 1;
  page = 1;
  GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  return 0;
}

int PauseMenu::UpdateMapLegend(int event, int event_data) {
  App *app;
  App *app2;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_SOFT_RIGHT) != 0) {
    page = 18;
    GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    selection = 1;
    page = 1;
    GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  }
  return 1;
}

int PauseMenu::UpdateMessagesIndex(int event, int event_data) {
  App *app;
  unsigned short old_selection;
  App *app2;
  unsigned short previous_selection;
  App *app3;
  App *app4;
  App *app5;
  unsigned short choice;
  App *app6;
  App *app7;
  signed char new_page;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    if (*(unsigned short *)&selection != 2) {
      old_selection = selection;
      selection = old_selection + 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
    if (*(unsigned short *)&selection != 1) {
      previous_selection = selection;
      selection = previous_selection - 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_CLEAR) == 0) {
    app4 = GetApp();
    if (app4->game->input->IsKeyDown(KEY_SOFT_LEFT) == 0) {
      goto check_select;
    }
  }
  selection = 1;
  page = 1;
  GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
check_select:;
  app5 = GetApp();
  if (app5->game->input->IsKeyDown(KEY_SELECT) != 0) {
    choice = selection;
    selection = 1;
    if (choice == 1) {
      LoadRadioMessages();
      new_page = 7;
    } else {
      LoadAudioDiaries();
      new_page = 8;
    }
    *(signed char *)&page = new_page;
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
  }
  app6 = GetApp();
  if (app6->game->input->IsKeyDown(KEY_SOFT_RIGHT) != 0) {
    selection = 1;
    page = 1;
    GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  }
  app7 = GetApp();
  app7->game->input->ClearAllKeys();
  return 1;
}

int PauseMenu::UpdateNotes(int event, int event_data) {
  App *app;
  unsigned short old_selection;
  App *app2;
  unsigned short previous_selection;
  App *app3;
  int scrolls_down;
  App *app4;
  int scrolls_up;
  App *app5;
  int is_open;
  App *app6;
  App *app7;
  App *app8;
  App *app9;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0 && is_note_open == 0) {
    if (*(unsigned short *)&selection != 5) {
      old_selection = selection;
      selection = old_selection + 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0 && is_note_open == 0) {
    if (*(unsigned short *)&selection != 1) {
      previous_selection = selection;
      selection = previous_selection - 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_DOWN) != 0) {
    scrolls_down = is_note_open;
    if (scrolls_down != 0) {
      GetApp()->game->text->ScrollDown();
      GetApp()->game->QueueKeyRelease(KEY_DOWN);
    }
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_UP) != 0) {
    scrolls_up = is_note_open;
    if (scrolls_up != 0) {
      GetApp()->game->text->ScrollUp();
      GetApp()->game->QueueKeyRelease(KEY_UP);
    }
  }
  app5 = GetApp();
  is_open = 1;
  if (app5->game->input->IsKeyDown(KEY_SELECT) != 0 && is_note_open == 0) {
    GetApp()->game->text->ResetScroll();
    GetApp()->game->text->SetFontStyle(16);
    GetApp()->game->text->WrapText((char *)((int)this + 105 * selection * 16 + 140), 180);
    is_note_open = is_open;
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
  }
  app6 = GetApp();
  if (app6->game->input->IsKeyDown(KEY_CLEAR) == 0) {
    app7 = GetApp();
    if (app7->game->input->IsKeyDown(KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  if (is_note_open == 0) {
    selection = 1;
    page = 6;
  } else {
    is_note_open = 0;
  }
  GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
check_menu_key:;
  app8 = GetApp();
  if (app8->game->input->IsKeyDown(KEY_SOFT_RIGHT) != 0) {
    selection = 1;
    page = 1;
    GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  }
  app9 = GetApp();
  app9->game->input->ClearAllKeys();
  return 0;
}

int PauseMenu::UpdateOptions(int event, int event_data) {
  App *app;
  unsigned short old_selection;
  App *app2;
  int is_on;
  int upper_selection;
  App *app3;
  App *app4;
  unsigned short old_volume;
  App *app5;
  int new_volume;
  App *app6;
  BrewHelpers *helpers;
  App *app7;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    if (option_selection != 1) {
      old_selection = selection;
      selection = old_selection + 1;
      option_selection = (signed char)(old_selection + 1);
    } else {
      selection = 0;
      option_selection = 0;
    }
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app2 = GetApp();
  is_on = 1;
  if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
    if (option_selection != 0) {
      upper_selection = *(unsigned short *)&selection - 1;
      selection = upper_selection;
      option_selection = (signed char)upper_selection;
    } else {
      selection = 1;
      option_selection = 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_SELECT) != 0) {
    if (option_selection == 1) {
      page = 5;
      LoadControlsText();
    }
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_RIGHT) != 0) {
    if (option_selection == 0) {
      old_volume = volume_level;
      volume_level = old_volume + 1;
      if ((short)(old_volume + 1) % 6 == 0) {
        volume_level = 5;
      }
      GetApp()->game->sound->SetVolume2(20 * volume_level);
    }
    GetApp()->game->QueueKeyRelease(KEY_RIGHT);
  }
  app5 = GetApp();
  if (app5->game->input->IsKeyDown(KEY_LEFT) != 0) {
    if (option_selection == 0) {
      new_volume = *(unsigned short *)&volume_level - 1;
      volume_level = new_volume;
      if ((short)new_volume < 0) {
        volume_level = 0;
      }
      GetApp()->game->sound->SetVolume2(20 * volume_level);
    }
    GetApp()->game->QueueKeyRelease(KEY_LEFT);
  }
  app6 = GetApp();
  if (app6->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    if (slider_sprite != NULL) {
      delete slider_sprite;
      slider_sprite = NULL;
    }
    page = 1;
    selection = 1;
    GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  }
  helpers = (BrewHelpers *)GET_HELPER();
  if (volume_level <= 0) {
    helpers->GetAppInstance()->game->is_sound_on = 0;
  } else {
    helpers->GetAppInstance()->game->is_sound_on = is_on;
  }
  app7 = GetApp();
  app7->game->input->ClearAllKeys();
  return 1;
}

int PauseMenu::UpdateOverwriteConfirm(int event, int event_data) {
  App *app;
  unsigned short old_selection;
  App *app2;
  unsigned short previous_selection;
  App *app3;
  App *app4;
  App *app5;
  App *app6;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    if (*(unsigned short *)&selection != 2) {
      old_selection = selection;
      selection = old_selection + 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
    if (*(unsigned short *)&selection != 1) {
      previous_selection = selection;
      selection = previous_selection - 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    page = 1;
    selection = 1;
    GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_SELECT) != 0) {
    app5 = GetApp();
    app5->game->sound->Play(80);
    if (selection == 1) {
      selection = 1;
      page = 20;
      is_save_suspended = 0;
    } else if (selection == 2) {
      selection = 1;
      page = 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
  }
  app6 = GetApp();
  app6->game->input->ClearAllKeys();
  return 1;
}

int PauseMenu::UpdateRadioMessageText(int event, int event_data) {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    GetApp()->game->text->ScrollDown();
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
    GetApp()->game->text->ScrollUp();
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_CLEAR) == 0) {
    app4 = GetApp();
    if (app4->game->input->IsKeyDown(KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  page = 7;
  GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
check_menu_key:;
  app5 = GetApp();
  if (app5->game->input->IsKeyDown(KEY_SOFT_RIGHT) != 0) {
    selection = 1;
    page = 1;
    GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  }
  return 0;
}

int PauseMenu::UpdateRadioMessages(int event, int event_data) {
  App *app;
  unsigned short old_selection;
  App *app2;
  unsigned short previous_selection;
  App *app3;
  App *app4;
  App *app5;
  App *app6;
  App *app7;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    if (*(unsigned short *)&selection != *(unsigned short *)&entry_count) {
      old_selection = selection;
      selection = old_selection + 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
    if (*(unsigned short *)&selection != 1) {
      previous_selection = selection;
      selection = previous_selection - 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_CLEAR) == 0) {
    app4 = GetApp();
    if (app4->game->input->IsKeyDown(KEY_SOFT_LEFT) == 0) {
      goto check_select;
    }
  }
  selection = 1;
  page = 4;
  GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
check_select:;
  if (*(unsigned short *)&GetApp()->game->radio_message_count != 0) {
    app5 = GetApp();
    if (app5->game->input->IsKeyDown(KEY_SELECT) != 0) {
      GetApp()->game->text->SetFontStyle(16);
      GetApp()->game->text->WrapText(
          (char *)((int)this + 415 * *(short *)((int)this + selection * 2 + 33756) * 2 + 33871), 180);
      GetApp()->game->text->ResetScroll();
      page = 9;
      GetApp()->game->QueueKeyRelease(KEY_SELECT);
    }
  }
  app6 = GetApp();
  if (app6->game->input->IsKeyDown(KEY_SOFT_RIGHT) != 0) {
    selection = 1;
    page = 1;
    GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  }
  app7 = GetApp();
  app7->game->input->ClearAllKeys();
  return 0;
}

int PauseMenu::UpdateResume(int handle_input) {
  App *app;
  App *app2;
  BrewHelpers *helpers;
  TextDrawer *text_drawer;
  int style;

  if (GetApp()->game->IsPauseBlocked() != 0) {
    return 0;
  }
  if (handle_input != 0) {
    selection = 1;
    app = GetApp();
    if (app->game->input->IsKeyDown(KEY_CLEAR) != 0) {
      selection = 1;
      page = 0;
      GetApp()->game->is_paused = 0;
      GetApp()->game->level->ReturnToPreviousState();
      GetApp()->game->QueueKeyRelease(KEY_CLEAR);
    }
    app2 = GetApp();
    if (app2->game->input->IsKeyDown(KEY_SELECT) != 0) {
      if (radio_icon != NULL) {
        delete radio_icon;
        radio_icon = NULL;
      }
      if (map_background != NULL) {
        delete map_background;
        map_background = NULL;
      }
      if (frame != NULL) {
        delete frame;
        frame = NULL;
      }
      if (button_icons != NULL) {
        delete button_icons;
        button_icons = NULL;
      }
      selection = 1;
      page = 0;
      GetApp()->game->is_paused = 0;
      GetApp()->game->level->ReturnToPreviousState();
      GetApp()->game->QueueKeyRelease(KEY_SELECT);
    }
  } else {
    helpers = (BrewHelpers *)GET_HELPER();
    if (*(unsigned short *)&selection == 1) {
      style = 13;
      text_drawer = helpers->GetAppInstance()->game->text;
    } else {
      text_drawer = helpers->GetAppInstance()->game->text;
      style = 14;
    }
    text_drawer->DrawText("RESUME", 0, 150, style, 1);
  }
  return 1;
}

int PauseMenu::UpdateSaveBeforeExitConfirm(int event, int event_data) {
  App *app;
  unsigned short old_selection;
  App *app2;
  unsigned short previous_selection;
  App *app3;
  App *app4;
  App *app5;
  App *app6;
  App *app7;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    if (*(unsigned short *)&selection != 2) {
      old_selection = selection;
      selection = old_selection + 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
    if (*(unsigned short *)&selection != 1) {
      previous_selection = selection;
      selection = previous_selection - 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    page = 1;
    selection = 8;
    GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_SELECT) != 0) {
    app5 = GetApp();
    app5->game->sound->Play(80);
    switch (selection) {
    case 2:
      selection = 1;
      GetApp()->game->SetState(4);
      app6 = GetApp();
      app6->game->Quit();
      break;
    case 1:
      selection = 1;
      GetApp()->game->save->Write(0);
      GetApp()->game->save->WritePlayer(0);
      GetApp()->game->SetState(4);
      app6 = GetApp();
      app6->game->Quit();
      break;
    }
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
  }
  app7 = GetApp();
  app7->game->input->ClearAllKeys();
  return 1;
}

int PauseMenu::UpdateSaveBeforeMenuConfirm(int event, int event_data) {
  App *app;
  unsigned short old_selection;
  App *app2;
  unsigned short previous_selection;
  App *app3;
  App *app4;
  App *app5;
  App *app6;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    if (*(unsigned short *)&selection != 2) {
      old_selection = selection;
      selection = old_selection + 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
    if (*(unsigned short *)&selection != 1) {
      previous_selection = selection;
      selection = previous_selection - 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    page = 1;
    selection = 1;
    GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_SELECT) != 0) {
    app5 = GetApp();
    app5->game->sound->Play(80);
    switch (selection) {
    case 2:
      selection = 2;
      GetApp()->game->screens->ChangeScreen(4);
      GetApp()->game->SetState(4);
      break;
    case 1:
      selection = 1;
      GetApp()->game->save->Write(10);
      GetApp()->game->save->WritePlayer(10);
      GetApp()->game->SetState(4);
      GetApp()->game->screens->ChangeScreen(4);
      break;
    }
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
  }
  app6 = GetApp();
  app6->game->input->ClearAllKeys();
  return 1;
}

int PauseMenu::UpdateSaving(int event, int event_data) {
  App *app;
  App *app2;
  int is_suspending;
  BrewHelpers *helpers;
  App *app3;
  App *app4;
  App *app5;
  App *app6;

  if (is_save_suspended != 0) {
    app = GetApp();
    if (app->game->input->IsKeyDown(KEY_SELECT) != 0) {
      is_save_suspended = 0;
      GetApp()->game->QueueKeyRelease(KEY_SELECT);
    }
    app2 = GetApp();
    if (app2->game->input->IsKeyDown(KEY_CLEAR) != 0) {
      is_save_suspended = 0;
      GetApp()->game->QueueKeyRelease(KEY_CLEAR);
    }
    return 0;
  }
  save_timer = *(unsigned short *)&save_timer + 1;
  if (*(unsigned short *)&save_timer == 6) {
    GetApp()->game->save->Write(10);
    GetApp()->game->save->WritePlayer(10);
  }
  is_suspending = 1;
  helpers = (BrewHelpers *)GET_HELPER();
  if (save_timer >= 50) {
    app3 = helpers->GetAppInstance();
    if (app3->game->input->IsKeyDown(KEY_SELECT) != 0) {
      is_save_suspended = 0;
      page = 1;
      GetApp()->game->QueueKeyRelease(KEY_SELECT);
    }
    app4 = GetApp();
    if (app4->game->input->IsKeyDown(KEY_CLEAR) != 0) {
      is_save_suspended = 0;
      page = 1;
      app5 = GetApp();
      app5->game->QueueKeyRelease(KEY_CLEAR);
    }
  } else {
    app6 = helpers->GetAppInstance();
    if (app6->game->input->IsKeyDown(KEY_CLEAR) != 0) {
      is_save_suspended = is_suspending;
      app5 = GetApp();
      app5->game->QueueKeyRelease(KEY_CLEAR);
    }
  }
  if (save_timer > 60) {
    save_timer = 50;
  }
  return 1;
}

int PauseMenu::UpdateSecurityPages(int event, int event_data) {
  App *app;
  unsigned short old_selection;
  App *app2;
  unsigned short previous_selection;
  App *app3;
  int scrolls_down;
  App *app4;
  int scrolls_up;
  App *app5;
  int is_open;
  App *app6;
  App *app7;
  App *app8;
  App *app9;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0 && is_security_entry_open == 0) {
    if (*(unsigned short *)&selection != 5) {
      old_selection = selection;
      selection = old_selection + 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0 && is_security_entry_open == 0) {
    if (*(unsigned short *)&selection != 1) {
      previous_selection = selection;
      selection = previous_selection - 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_DOWN) != 0) {
    scrolls_down = is_security_entry_open;
    if (scrolls_down != 0) {
      GetApp()->game->text->ScrollDown();
      GetApp()->game->QueueKeyRelease(KEY_DOWN);
    }
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_UP) != 0) {
    scrolls_up = is_security_entry_open;
    if (scrolls_up != 0) {
      GetApp()->game->text->ScrollUp();
      GetApp()->game->QueueKeyRelease(KEY_UP);
    }
  }
  app5 = GetApp();
  is_open = 1;
  if (app5->game->input->IsKeyDown(KEY_SELECT) != 0 && is_security_entry_open == 0) {
    GetApp()->game->text->ResetScroll();
    GetApp()->game->text->SetFontStyle(16);
    GetApp()->game->text->WrapText((char *)((int)this + 105 * selection * 16 + 140), 180);
    is_security_entry_open = is_open;
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
  }
  app6 = GetApp();
  if (app6->game->input->IsKeyDown(KEY_CLEAR) == 0) {
    app7 = GetApp();
    if (app7->game->input->IsKeyDown(KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  if (is_security_entry_open == 0) {
    selection = 6;
    page = 6;
  } else {
    is_security_entry_open = 0;
  }
  GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
check_menu_key:;
  app8 = GetApp();
  if (app8->game->input->IsKeyDown(KEY_SOFT_RIGHT) != 0) {
    selection = 1;
    page = 1;
    GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  }
  app9 = GetApp();
  app9->game->input->ClearAllKeys();
  return 0;
}

int PauseMenu::UpdateSnackPages(int event, int event_data) {
  App *app;
  unsigned short old_selection;
  App *app2;
  unsigned short previous_selection;
  App *app3;
  int is_open;
  App *app4;
  App *app5;
  App *app6;
  App *app7;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0 && is_snack_entry_open == 0) {
    if (*(unsigned short *)&selection != 5) {
      old_selection = selection;
      selection = old_selection + 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0 && is_snack_entry_open == 0) {
    if (*(unsigned short *)&selection != 1) {
      previous_selection = selection;
      selection = previous_selection - 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app3 = GetApp();
  is_open = 1;
  if (app3->game->input->IsKeyDown(KEY_SELECT) != 0 && is_snack_entry_open == 0) {
    GetApp()->game->text->ResetScroll();
    GetApp()->game->text->SetFontStyle(16);
    GetApp()->game->text->WrapText((char *)((int)this + 105 * selection * 16 + 140), 180);
    is_snack_entry_open = is_open;
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_CLEAR) == 0) {
    app5 = GetApp();
    if (app5->game->input->IsKeyDown(KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  if (is_snack_entry_open == 0) {
    selection = 3;
    page = 6;
  } else {
    is_snack_entry_open = 0;
  }
  GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
check_menu_key:;
  app6 = GetApp();
  if (app6->game->input->IsKeyDown(KEY_SOFT_RIGHT) != 0) {
    selection = 1;
    page = 1;
    GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  }
  app7 = GetApp();
  app7->game->input->ClearAllKeys();
  return 0;
}

int PauseMenu::UpdateSpecialAmmoHint(int event) {
  App *app;
  App *app2;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_SELECT) != 0) {
    GetApp()->game->level->ChangeState(35, 1);
    if (ammo_hint_box != NULL) {
      delete ammo_hint_box;
      ammo_hint_box = NULL;
    }
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    page = 1;
    GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  }
  return 1;
}

// Moves between the map, goals, messages and help tabs with left and right.
int PauseMenu::UpdateTabs(int event) {
  App *app;
  int previous_tab;
  Sprite *left_icon;
  MapScreen *left_map_frame;
  int left_level;
  int left_icon_x;
  App *app2;
  unsigned short old_tab;
  Sprite *right_icon;
  MapScreen *right_map_frame;
  int right_level;
  CameraNode *right_icon_x;
  App *app3;
  App *app4;
  int soft_key_pressed;
  App *app5;

  if (page != 27) {
    app = GetApp();
    if (app->game->input->IsKeyDown(KEY_LEFT) != 0) {
      if (*(unsigned short *)&title_id != 1) {
        previous_tab = *(unsigned short *)&title_id - 1;
        title_id = previous_tab;
        switch ((short)previous_tab) {
        case 4:
          selection = 1;
          page = 6;
          radio_icon->SetSize(0, 0, 0x120000, 0x140000);
          radio_icon->SetTextureRect(0xbd0000, 0xc00000, 0xd20000, 0xd40000);
          left_icon = radio_icon;
          left_icon_x = 0xc30000;
          Sprite_SetPosition(left_icon, left_icon_x, 0x60000);
          break;
        case 1:
          selection = goal_count - 1;
          page = 3;
          radio_icon->SetSize(0, 0, 0x120000, 0x140000);
          radio_icon->SetTextureRect(0x910000, 0xc00000, 0xa60000, 0xd40000);
          is_goal_open = 0;
          left_icon = radio_icon;
          left_icon_x = 0x820000;
          Sprite_SetPosition(left_icon, left_icon_x, 0x60000);
          break;
        case 2:
          page = 18;
          if (GetApp()->game->level_number == 0) {
            left_map_frame = frame;
            left_level = 0;
            left_map_frame->Open(left_level);
          } else if (GetApp()->game->level_number == 1) {
            left_map_frame = frame;
            left_level = 1;
            left_map_frame->Open(left_level);
          } else if (GetApp()->game->level_number == 2) {
            left_map_frame = frame;
            left_level = 2;
            left_map_frame->Open(left_level);
          } else if (GetApp()->game->level_number == 3) {
            left_map_frame = frame;
            left_level = 3;
            left_map_frame->Open(left_level);
          } else if (GetApp()->game->level_number == 4) {
            left_map_frame = frame;
            left_level = 4;
            left_map_frame->Open(left_level);
          } else if (GetApp()->game->level_number == 5) {
            left_map_frame = frame;
            left_level = 5;
            left_map_frame->Open(left_level);
          } else if (GetApp()->game->level_number == 6) {
            left_map_frame = frame;
            left_level = 6;
            left_map_frame->Open(left_level);
          }
          radio_icon->SetSize(0, 0, 0x120000, 0x140000);
          radio_icon->SetTextureRect(0xa70000, 0xc00000, 0xbc0000, 0xd40000);
          left_icon = radio_icon;
          left_icon_x = 0x960000;
          Sprite_SetPosition(left_icon, left_icon_x, 0x60000);
          break;
        case 3:
          selection = 1;
          page = 4;
          radio_icon->SetSize(0, 0, 0x120000, 0x140000);
          radio_icon->SetTextureRect(0xd30000, 0xc00000, 0xe80000, 0xd40000);
          left_icon = radio_icon;
          left_icon_x = 0xaf0000;
          Sprite_SetPosition(left_icon, left_icon_x, 0x60000);
          break;
        }
      }
      GetApp()->game->QueueKeyRelease(KEY_LEFT);
    }
    app2 = GetApp();
    if (app2->game->input->IsKeyDown(KEY_RIGHT) != 0) {
      if (*(unsigned short *)&title_id != 4) {
        old_tab = title_id;
        title_id = old_tab + 1;
        switch ((short)(old_tab + 1)) {
        case 4:
          selection = 1;
          page = 6;
          radio_icon->SetSize(0, 0, 0x120000, 0x140000);
          radio_icon->SetTextureRect(0xbd0000, 0xc00000, 0xd20000, 0xd40000);
          right_icon = radio_icon;
          right_icon_x = (CameraNode *)0xc30000;
          Sprite_SetPosition(right_icon, (int)right_icon_x, 0x60000);
          break;
        case 1:
          selection = goal_count - 1;
          page = 3;
          radio_icon->SetSize(0, 0, 0x120000, 0x140000);
          radio_icon->SetTextureRect(0x910000, 0xc00000, 0xa60000, 0xd40000);
          Sprite_SetPosition(radio_icon, 0x820000, 0x60000);
          is_goal_open = 0;
          break;
        case 2:
          page = 18;
          if (GetApp()->game->level_number == 0) {
            right_map_frame = frame;
            right_level = 0;
            right_map_frame->Open(right_level);
          } else if (GetApp()->game->level_number == 1) {
            right_map_frame = frame;
            right_level = 1;
            right_map_frame->Open(right_level);
          } else if (GetApp()->game->level_number == 2) {
            right_map_frame = frame;
            right_level = 2;
            right_map_frame->Open(right_level);
          } else if (GetApp()->game->level_number == 3) {
            right_map_frame = frame;
            right_level = 3;
            right_map_frame->Open(right_level);
          } else if (GetApp()->game->level_number == 4) {
            right_map_frame = frame;
            right_level = 4;
            right_map_frame->Open(right_level);
          } else if (GetApp()->game->level_number == 5) {
            right_map_frame = frame;
            right_level = 5;
            right_map_frame->Open(right_level);
          } else if (GetApp()->game->level_number == 6) {
            right_map_frame = frame;
            right_level = 6;
            right_map_frame->Open(right_level);
          }
          radio_icon->SetSize(0, 0, 0x120000, 0x140000);
          radio_icon->SetTextureRect(0xa70000, 0xc00000, 0xbc0000, 0xd40000);
          right_icon = radio_icon;
          right_icon_x = (CameraNode *)0x960000;
          Sprite_SetPosition(right_icon, (int)right_icon_x, 0x60000);
          break;
        case 3:
          selection = 1;
          page = 4;
          radio_icon->SetSize(0, 0, 0x120000, 0x140000);
          radio_icon->SetTextureRect(0xd30000, 0xc00000, 0xe80000, 0xd40000);
          right_icon = radio_icon;
          right_icon_x = (CameraNode *)0xaf0000;
          Sprite_SetPosition(right_icon, (int)right_icon_x, 0x60000);
          break;
        }
      }
      GetApp()->game->QueueKeyRelease(KEY_RIGHT);
    }
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_CLEAR) == 0) {
    app4 = GetApp();
    soft_key_pressed = app4->game->input->IsKeyDown(KEY_SOFT_RIGHT);
    if (soft_key_pressed == 0) {
      return 0;
    }
  }
  if (page == 18 || page == 4 || page == 6) {
    selection = 1;
    page = 1;
    GetApp()->game->QueueKeyRelease(KEY_CLEAR);
    GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
    app5 = GetApp();
    return app5->game->input->ClearAllKeys();
  }
  return page;
}

int PauseMenu::UpdateWeaponPages(int event, int event_data) {
  App *app;
  App *app2;
  App *app3;
  unsigned short old_selection;
  App *app4;
  unsigned short previous_selection;
  App *app5;
  int is_open;
  App *app6;
  App *app7;
  App *app8;
  int toggled;
  App *app9;

  if (is_weapon_entry_open != 0) {
    app = GetApp();
    if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
      GetApp()->game->text->ScrollDown();
      GetApp()->game->QueueKeyRelease(KEY_DOWN);
    }
    app2 = GetApp();
    if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
      GetApp()->game->text->ScrollUp();
      GetApp()->game->QueueKeyRelease(KEY_UP);
    }
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_DOWN) != 0 && is_weapon_entry_open == 0) {
    if (*(unsigned short *)&selection != 5) {
      old_selection = selection;
      selection = old_selection + 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_UP) != 0 && is_weapon_entry_open == 0) {
    if (*(unsigned short *)&selection != 1) {
      previous_selection = selection;
      selection = previous_selection - 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app5 = GetApp();
  is_open = 1;
  if (app5->game->input->IsKeyDown(KEY_SELECT) != 0 && is_weapon_entry_open == 0) {
    GetApp()->game->text->ResetScroll();
    GetApp()->game->text->SetFontStyle(16);
    GetApp()->game->text->WrapText((char *)((int)this + 105 * selection * 16 + 140), 180);
    is_weapon_entry_open = is_open;
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
  }
  app6 = GetApp();
  if (app6->game->input->IsKeyDown(KEY_CLEAR) == 0) {
    app7 = GetApp();
    if (app7->game->input->IsKeyDown(KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  if (is_weapon_entry_open == 0) {
    selection = 4;
    page = 6;
  } else {
    is_weapon_entry_open = 0;
  }
  GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
check_menu_key:;
  app8 = GetApp();
  if (app8->game->input->IsKeyDown(KEY_SOFT_RIGHT) != 0) {
    selection = 1;
    toggled = 1 - is_weapon_entry_open;
    if (1 < *(unsigned int *)&is_weapon_entry_open) {
      toggled = 0;
    }
    is_weapon_entry_open = toggled;
    page = 1;
    GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  }
  app9 = GetApp();
  app9->game->input->ClearAllKeys();
  return 0;
}

int PauseMenu::UpdateWorldPages(int event, int event_data) {
  App *app;
  unsigned short old_selection;
  App *app2;
  int scrolls_down;
  App *app3;
  int scrolls_up;
  App *app4;
  unsigned short previous_selection;
  App *app5;
  int is_open;
  App *app6;
  App *app7;
  App *app8;
  int toggled;
  App *app9;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0 && is_world_entry_open == 0) {
    if (*(unsigned short *)&selection != 17) {
      old_selection = selection;
      selection = old_selection + 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_DOWN) != 0) {
    scrolls_down = is_world_entry_open;
    if (scrolls_down != 0) {
      GetApp()->game->text->ScrollDown();
      GetApp()->game->QueueKeyRelease(KEY_DOWN);
    }
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_UP) != 0) {
    scrolls_up = is_world_entry_open;
    if (scrolls_up != 0) {
      GetApp()->game->text->ScrollUp();
      GetApp()->game->QueueKeyRelease(KEY_UP);
    }
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_UP) != 0 && is_world_entry_open == 0) {
    if (*(unsigned short *)&selection != 1) {
      previous_selection = selection;
      selection = previous_selection - 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app5 = GetApp();
  is_open = 1;
  if (app5->game->input->IsKeyDown(KEY_SELECT) != 0 && is_world_entry_open == 0) {
    GetApp()->game->text->ResetScroll();
    GetApp()->game->text->SetFontStyle(16);
    GetApp()->game->text->WrapText((char *)((int)this + 105 * selection * 16 + 140), 180);
    is_world_entry_open = is_open;
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
  }
  app6 = GetApp();
  if (app6->game->input->IsKeyDown(KEY_CLEAR) == 0) {
    app7 = GetApp();
    if (app7->game->input->IsKeyDown(KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  if (is_world_entry_open == 0) {
    selection = 2;
    page = 6;
  } else {
    is_world_entry_open = 0;
  }
  GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
check_menu_key:;
  app8 = GetApp();
  if (app8->game->input->IsKeyDown(KEY_SOFT_RIGHT) != 0) {
    selection = 1;
    toggled = 1 - is_world_entry_open;
    if (1 < *(unsigned int *)&is_world_entry_open) {
      toggled = 0;
    }
    is_world_entry_open = toggled;
    page = 1;
    GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  }
  app9 = GetApp();
  app9->game->input->ClearAllKeys();
  return 0;
}

PauseMenu::~PauseMenu() {
  Sprite *result;
  Sprite *child;

  if (highlight_bar != NULL) {
    delete highlight_bar;
    highlight_bar = NULL;
  }
  if (frame != NULL) {
    delete frame;
    frame = NULL;
  }
  if (radio_icon != NULL) {
    delete radio_icon;
    radio_icon = NULL;
  }
  if (slider_sprite != NULL) {
    delete slider_sprite;
    slider_sprite = NULL;
  }
  if (map_background != NULL) {
    delete map_background;
    map_background = NULL;
  }
  if (button_icons != NULL) {
    delete button_icons;
    button_icons = NULL;
  }
  if (map_popup != NULL) {
    delete map_popup;
    map_popup = NULL;
  }
  if (money_icons != NULL) {
    delete money_icons;
    money_icons = NULL;
  }
  if (legend_icons != NULL) {
    delete legend_icons;
    legend_icons = NULL;
  }
  if (banner_sprite != NULL) {
    delete banner_sprite;
    banner_sprite = NULL;
  }
  if (character_sprite != NULL) {
    delete character_sprite;
    character_sprite = NULL;
  }
  if (quote_backdrop != NULL) {
    delete quote_backdrop;
    quote_backdrop = NULL;
  }
  if (results_backdrop != NULL) {
    delete results_backdrop;
    results_backdrop = NULL;
  }
  result = ammo_hint_box;
  if (result != NULL) {
    child = result;
    delete child;
    ammo_hint_box = NULL;
  }
}

ResumePrompt::ResumePrompt() {
  unknown_1 = 0;
  unknown_2 = 0;
}

int ResumePrompt::Draw() {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;

  app = GetApp();
  app->game->sound->Stop();
  app2 = GetApp();
  app2->game->renderer->BeginFrame();
  app3 = GetApp();
  app3->game->renderer->Begin2D();
  GetApp()->game->screens->pause_background->SpriteRender(0);
  unknown_2 = 0;
  GetApp()->game->text->DrawText("RESUME", 0, 150, 13, 1);
  app4 = GetApp();
  app4->game->renderer->End2D();
  GetApp()->game->text->Flush(0);
  app5 = GetApp();
  app5->game->renderer->EndFrame();
  return 1;
}

int ResumePrompt::Update(int unused_value) {
  App *app;
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  App *app2;
  BrewHelpers *helpers3;
  App *app3;
  App *app4;
  Level *level;
  int next_state;
  App *app5;
  App *app6;
  BrewHelpers *helpers4;
  App *app7;
  Level *ok_level;
  int ok_state;
  App *app8;

  app = GetApp();
  helpers = (BrewHelpers *)GET_HELPER();
  if (app->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    helpers2 = (BrewHelpers *)GET_HELPER();
    if (helpers->GetAppInstance()->game->level_number >= 7) {
      helpers2->GetAppInstance()->game->SetState(2);
      app2 = GetApp();
      app2->game->input->ClearKey(KEY_CLEAR);
    } else if (helpers2->GetAppInstance()->game->level->state == 25 || GetApp()->game->level->state == 26 ||
               GetApp()->game->level->state == 27 || GetApp()->game->level->state == 28 ||
               GetApp()->game->level->state == 29) {
      GetApp()->game->SetState(2);
      if (GetApp()->game->level->state == 25 || GetApp()->game->level->state == 27) {
        next_state = 29;
        level = GetApp()->game->level;
      } else {
        level = GetApp()->game->level;
        next_state = 26;
      }
      level->ChangeState(next_state, 10);
      app5 = GetApp();
      app5->game->input->ClearKey(KEY_CLEAR);
    } else {
      helpers3 = (BrewHelpers *)GET_HELPER();
      if (GetApp()->game->level->state == 17) {
        helpers3->GetAppInstance()->game->level->ChangeState(17, 10);
        GetApp()->game->SetState(2);
        app3 = GetApp();
        app3->game->input->ClearKey(KEY_CLEAR);
      } else {
        helpers3->GetAppInstance()->game->RestorePreviousState();
        app4 = GetApp();
        app4->game->input->ClearKey(KEY_CLEAR);
      }
    }
  } else {
    app6 = helpers->GetAppInstance();
    if (app6->game->input->IsKeyDown(KEY_SELECT) == 0) {
      return 1;
    }
    helpers4 = (BrewHelpers *)GET_HELPER();
    if (GetApp()->game->level_number >= 7) {
      app7 = helpers4->GetAppInstance();
      app7->game->SetState(2);
    } else if (helpers4->GetAppInstance()->game->level->state == 25 || GetApp()->game->level->state == 26 ||
               GetApp()->game->level->state == 27 || GetApp()->game->level->state == 28 ||
               GetApp()->game->level->state == 29) {
      if (GetApp()->game->level->state == 29 || GetApp()->game->level->state == 25 ||
          GetApp()->game->level->state == 27) {
        ok_state = 29;
        ok_level = GetApp()->game->level;
      } else {
        ok_level = GetApp()->game->level;
        ok_state = 26;
      }
      ok_level->ChangeState(ok_state, 10);
      app7 = GetApp();
      app7->game->SetState(2);
    } else if (GetApp()->game->level->state == 17) {
      GetApp()->game->level->ChangeState(17, 10);
      app7 = GetApp();
      app7->game->SetState(2);
    } else {
      GetApp()->game->RestorePreviousState();
    }
    app8 = GetApp();
    app8->game->input->ClearAllKeys();
  }
  return 0;
}

ResumePrompt::~ResumePrompt() {}
