// The pause menu: map, goals, messages, weapons, plasmids and saving.

#include "bioshock.h"

PauseMenu *PauseMenu_Create(PauseMenu *menu) {
  if (menu == NULL) {
    menu = (PauseMenu *)operator_new(0x181cc);
    if (menu == NULL) {
      menu = NULL;
      return menu;
    }
  }
  menu->methods[0] = (int)PauseMenu_methods;
  PauseMenu_Initialise(menu);
  GetApp()->game->screens->is_first_options = 1;
  return menu;
}

Vec3 *PauseMenu_CreateMapSprites(PauseMenu *pause_menu) {
  int name;
  int name_parts[3];
  Quad *map_background;
  int background_name;
  App *app;
  int height;
  App *app2;
  int width;
  Popup2 *popup;
  int popup_name;
  App *app3;
  int popup_width;
  Quad *button_icons;
  int icons_name;
  Quad *radio_icon;
  int radio_name;

  if (pause_menu->map_background != NULL) {
    VCALL(pause_menu->map_background, OBJECT_DESTROY)(pause_menu->map_background, 1);
    pause_menu->map_background = NULL;
  }
  map_background = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
  pause_menu->map_background = (int *)map_background;
  name = 0;
  name_parts[1] = (int)"map_bg.png";
  name_parts[2] = 0;
  *name_parts = (int)"map_bg.png";
  String_AssignLimited((String *)&name, (ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator_delete_array(name_parts[1]);
  }
  VCALL(map_background, QUAD_LOAD_TEXTURE)(map_background, &name, 1);
  background_name = name;
  FREE(background_name);
  app = GetApp();
  height = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
  app2 = GetApp();
  width = VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer);
  *name_parts = height * 0x10000;
  Sprite_SetSize((Quad *)pause_menu->map_background, 0, 0, width * 0x10000, *name_parts);
  if (pause_menu->map_popup != NULL) {
    VCALL(pause_menu->map_popup, OBJECT_DESTROY)(pause_menu->map_popup, 1);
    pause_menu->map_popup = NULL;
  }
  popup = (Popup2 *)Sprite_Create(NULL, GetApp()->game->engine);
  pause_menu->map_popup = (int *)popup;
  String_CreateLimited2_2((String *)&name, "pop_up_map.png", NULL);
  VCALL(popup, 12)(popup, &name, 1);
  popup_name = name;
  FREE(popup_name);
  app3 = GetApp();
  popup_width = VCALL(app3->game->engine->renderer, RENDERER_GET_WIDTH)(app3->game->engine->renderer);
  *name_parts = 0x70000;
  Sprite_SetSize((Quad *)pause_menu->map_popup, 0, 0, popup_width * 0x10000, *name_parts);
  *name_parts = 0xf20000;
  Sprite_SetTextureRect((Quad *)pause_menu->map_popup, 0, 0xeb0000, 0x1000000, *name_parts);
  pause_menu->map_popup[46] = 1;
  AT(unsigned char, pause_menu->map_popup, 188) = 1;
  if (pause_menu->button_icons != NULL) {
    VCALL(pause_menu->button_icons, QUAD_DESTROY)(pause_menu->button_icons, 1);
    pause_menu->button_icons = NULL;
  }
  button_icons = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
  pause_menu->button_icons = (int *)button_icons;
  String_CreateFromTextC((String *)&name, "dollers_adams_gb.png", NULL);
  VCALL(button_icons, QUAD_LOAD_TEXTURE)(button_icons, &name, 1);
  icons_name = name;
  FREE(icons_name);
  *name_parts = 0xd0000;
  Sprite_SetSize((Quad *)pause_menu->button_icons, 0, 0, 0xe0000, *name_parts);
  pause_menu->button_icons[46] = 1;
  if (pause_menu->radio_icon != NULL) {
    VCALL(pause_menu->radio_icon, QUAD_DESTROY)(pause_menu->radio_icon, 1);
    pause_menu->radio_icon = NULL;
  }
  radio_icon = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
  pause_menu->radio_icon = (int *)radio_icon;
  String_CreateLimited3((String *)&name, "radio_msg_map_menu.png", NULL);
  VCALL(radio_icon, QUAD_LOAD_TEXTURE)(radio_icon, &name, 1);
  radio_name = name;
  FREE(radio_name);
  *name_parts = 0x140000;
  Sprite_SetSize((Quad *)pause_menu->radio_icon, 0, 0, 0x120000, *name_parts);
  *name_parts = 0xd40000;
  Sprite_SetTextureRect((Quad *)pause_menu->radio_icon, 0xa70000, 0xc00000, 0xbc0000, *name_parts);
  return Sprite_SetPosition((Quad *)pause_menu->radio_icon, 0x960000, 0x60000);
}

Vec3 *PauseMenu_CreateSisterSprite(PauseMenu *pause_menu) {
  int name;
  SisterSprite *sprite;
  int name_data;
  App *app;
  int height;
  App *app2;

  sprite = (SisterSprite *)Sprite_Create(NULL, GetApp()->game->engine);
  pause_menu->sister_sprite = sprite;
  String_CreateFromTextC((String *)&name, "vc_lil_sis_pipes.png", NULL);
  VCALL(sprite, QUAD_LOAD_TEXTURE)(sprite, &name, 1);
  name_data = name;
  FREE(name_data);
  Sprite_SetSize((Quad *)pause_menu->sister_sprite, 0, 0, 0x400000, 0x400000);
  Sprite_SetTextureRect((Quad *)pause_menu->sister_sprite, 0, 0xc00000, 0x400000, 0x1000000);
  app = GetApp();
  height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
  app2 = GetApp();
  return Sprite_SetPosition((Quad *)pause_menu->sister_sprite,
                            (VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer) >> 1) - 32 << 16,
                            (height >> 1) - 32 << 16);
}

int PauseMenu_DrawAmmoPages(PauseMenu *pause_menu) {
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
  Sprite_SetSize(pause_menu->frame->top_banner, 0, 0,
                 VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer) * 0x10000,
                 0x2a0000);
  pause_menu->frame->top_banner->is_blended = 1;
  pause_menu->frame->top_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->top_banner, 0);
  app2 = GetApp();
  Sprite_SetSize(pause_menu->frame->bottom_banner, 0, 0,
                 VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) * 0x10000,
                 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(pause_menu->frame->bottom_banner, 0,
                     (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) - 22)
                         << 16);
  pause_menu->frame->bottom_banner->is_blended = 1;
  pause_menu->frame->bottom_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->bottom_banner, 0);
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
  Quad_SetCorners(pause_menu->frame->shade, &corner_a, &corner_b, &corner_c, &corner_d);
  Quad_SetColour(pause_menu->frame->shade, 1, 1, 1, 1);
  VCALL(pause_menu->frame->shade, QUAD_RENDER)(pause_menu->frame->shade);
  Sprite_Render((Quad *)pause_menu->radio_icon, 0);
  switch (pause_menu->selection) {
  default:
    break;
  case 1:
    if (pause_menu->is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    TextDrawer_DrawScrollingText(app4->game->text, 25, 50, 16, 0, 13);
    break;
  case 2:
    if (pause_menu->is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    TextDrawer_DrawScrollingText(app4->game->text, 25, 50, 16, 0, 13);
    break;
  case 3:
    if (pause_menu->is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    TextDrawer_DrawScrollingText(app4->game->text, 25, 50, 16, 0, 13);
    break;
  case 4:
    if (pause_menu->is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    TextDrawer_DrawScrollingText(app4->game->text, 25, 50, 16, 0, 13);
    break;
  case 5:
    if (pause_menu->is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    TextDrawer_DrawScrollingText(app4->game->text, 25, 50, 16, 0, 13);
    break;
  case 6:
    if (pause_menu->is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    TextDrawer_DrawScrollingText(app4->game->text, 25, 50, 16, 0, 13);
    break;
  case 7:
    if (pause_menu->is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    TextDrawer_DrawScrollingText(app4->game->text, 25, 50, 16, 0, 13);
    break;
  case 8:
    if (pause_menu->is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    TextDrawer_DrawScrollingText(app4->game->text, 25, 50, 16, 0, 13);
    break;
  case 9:
    if (pause_menu->is_ammo_entry_open == 0) {
      break;
    }
    app4 = GetApp();
    TextDrawer_DrawScrollingText(app4->game->text, 25, 50, 16, 0, 13);
    break;
  case 10:
    if (pause_menu->is_ammo_entry_open != 0) {
      app4 = GetApp();
      TextDrawer_DrawScrollingText(app4->game->text, 25, 50, 16, 0, 13);
    }
  case 0:
    break;
  }
  app5 = GetApp();
  height = VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer);
  app6 = GetApp();
  width = VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "CLOSE (RSK)", width - 75, height - 12, 10, 0);
  selection = pause_menu->selection;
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
    if (pause_menu->is_ammo_entry_open == 0) {
      Sprite_SetTextureRect((Quad *)pause_menu->button_icons, 0x110000, 0xf20000, 0x1e0000, 0x1010000);
      app7 = GetApp();
      icon_y = (char *)((VCALL(app7->game->renderer, RENDERER_GET_HEIGHT)(app7->game->renderer) >> 1) - 105 << 16);
      app8 = GetApp();
      icon_width = VCALL(app8->game->renderer, RENDERER_GET_WIDTH)(app8->game->renderer);
    next_step:;
      Sprite_SetPosition((Quad *)pause_menu->button_icons, (icon_width >> 1) * 0x10000, (int)icon_y);
      Sprite_Render((Quad *)pause_menu->button_icons, 0);
      if (pause_menu->is_ammo_entry_open != 0) {
        return 0;
      }
      app11 = GetApp();
      select_height = VCALL(app11->game->engine->renderer, RENDERER_GET_HEIGHT)(app11->game->engine->renderer);
      app12 = GetApp();
      select_width = VCALL(app12->game->engine->renderer, RENDERER_GET_WIDTH)(app12->game->engine->renderer);
      TextDrawer_DrawText(GetApp()->game->text, "SELECT", (select_width >> 1) - 110, select_height - 12, 10, 1);
      if (half == 0) {
        visible_rows = 8;
        PauseMenu_DrawRowBars(pause_menu, visible_rows);
      } else if (half == 1) {
        visible_rows = 2;
        PauseMenu_DrawRowBars(pause_menu, visible_rows);
      }
      if (pause_menu->is_ammo_entry_open == 0) {
        Sprite_SetTextureRect((Quad *)pause_menu->highlight_bar, 0, 0xdc0000, 0x1000000, 0xed0000);
        Sprite_SetPosition((Quad *)pause_menu->highlight_bar, 0x80000, (19 * row + 46) << 16);
        Sprite_Render((Quad *)pause_menu->highlight_bar, 0);
        if (pause_menu->is_ammo_entry_open == 0) {
          lower_row = 1;
          upper_row = 1;
          if (half == 0) {
            do {
              TextDrawer_DrawText(GetApp()->game->text,
                                  (char *)((int)pause_menu + 105 * (upper_row + half * 8) * 16 + 90), 0,
                                  19 * upper_row + 49, 2, 1);
              upper_row = (short)(upper_row + 1);
            } while (upper_row < 9);
          } else {
            do {
              TextDrawer_DrawText(GetApp()->game->text,
                                  (char *)((int)pause_menu + 105 * (lower_row + half * 8) * 16 + 90), 0,
                                  19 * lower_row + 49, 2, 1);
              lower_row = (short)(lower_row + 1);
            } while (lower_row < 3);
          }
        }
      }
    }
  } else {
    half = 0;
    if (pause_menu->is_ammo_entry_open == 0) {
      Sprite_SetTextureRect((Quad *)pause_menu->button_icons, 0x200000, 0xf20000, 0x2d0000, 0x1010000);
      app9 = GetApp();
      icon_y = (char *)((VCALL(app9->game->renderer, RENDERER_GET_HEIGHT)(app9->game->renderer) - 65) << 16);
      app10 = GetApp();
      icon_width = VCALL(app10->game->renderer, RENDERER_GET_WIDTH)(app10->game->renderer);
      goto next_step;
    }
  }
  return 0;
}

int PauseMenu_DrawAudioDiaries(PauseMenu *pause_menu) {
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
  Sprite_SetSize(pause_menu->frame->top_banner, 0, 0,
                 VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer) * 0x10000,
                 0x2a0000);
  pause_menu->frame->top_banner->is_blended = 1;
  pause_menu->frame->top_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->top_banner, 0);
  app2 = GetApp();
  Sprite_SetSize(pause_menu->frame->bottom_banner, 0, 0,
                 VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) * 0x10000,
                 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(pause_menu->frame->bottom_banner, 0,
                     (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) - 22)
                         << 16);
  pause_menu->frame->bottom_banner->is_blended = 1;
  pause_menu->frame->bottom_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->bottom_banner, 0);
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
  Quad_SetCorners(pause_menu->frame->shade, &corner_a, &corner_b, &corner_c, &corner_d);
  Quad_SetColour(pause_menu->frame->shade, 1, 1, 1, 1);
  VCALL(pause_menu->frame->shade, QUAD_RENDER)(pause_menu->frame->shade);
  Sprite_Render((Quad *)pause_menu->radio_icon, 0);
  for (i = 1; GetApp()->game->audio_diary_count >= i; i++) {
    Sprite_SetTextureRect((Quad *)pause_menu->highlight_bar, 0, 0xee0000, 0x1000000, 0xff0000);
    Sprite_SetPosition((Quad *)pause_menu->highlight_bar, 0x80000, (19 * i + 46) << 16);
    Sprite_Render((Quad *)pause_menu->highlight_bar, 0);
  }
  app4 = GetApp();
  height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  app5 = GetApp();
  width = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "CLOSE (RSK)", width - 75, height - 12, 10, 0);
  helpers = GET_HELPER();
  if (*(unsigned short *)&GetApp()->game->audio_diary_count != 0) {
    app6 = helpers->GetAppInstance();
    select_height = VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer);
    app7 = GetApp();
    select_width = VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "SELECT", (select_width >> 1) - 110, select_height - 12, 10, 1);
    Sprite_SetTextureRect((Quad *)pause_menu->highlight_bar, 0, 0xdc0000, 0x1000000, 0xed0000);
    Sprite_SetPosition((Quad *)pause_menu->highlight_bar, 0x80000,
                       (19 * *(unsigned short *)&pause_menu->selection + 46) << 16);
    Sprite_Render((Quad *)pause_menu->highlight_bar, 0);
  } else {
    app8 = helpers->GetAppInstance();
    empty_height = VCALL(app8->game->engine->renderer, RENDERER_GET_HEIGHT)(app8->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "No Audio Diaries Collected", 0,
                        (int)(empty_height + (empty_height >> 31)) >> 1, 16, 1);
  }
  for (j = 1; GetApp()->game->audio_diary_count >= j; j++) {
    diary_id = *(short *)((int)pause_menu + j * 2 + 0x105c8);
    app9 = GetApp();
    title_height = VCALL(app9->game->engine->renderer, RENDERER_GET_HEIGHT)(app9->game->engine->renderer);
    row_offset = 19 * j;
    entry = diary_id * 1105 + (int)pause_menu;
    TextDrawer_DrawText(GetApp()->game->text, (char *)(entry + 0x105fa), 25,
                        row_offset + ((int)(title_height + (title_height >> 31)) >> 1) - 100, 2, 0);
    app10 = GetApp();
    speaker_height = VCALL(app10->game->engine->renderer, RENDERER_GET_HEIGHT)(app10->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, (char *)(entry + 0x10a19), 110,
                        row_offset + ((int)(speaker_height + (speaker_height >> 31)) >> 1) - 100, 2, 0);
  }
  return 0;
}

int PauseMenu_DrawAudioDiaryText(PauseMenu *pause_menu) {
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
  Sprite_SetSize(pause_menu->frame->top_banner, 0, 0,
                 VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer) * 0x10000,
                 0x2a0000);
  pause_menu->frame->top_banner->is_blended = 1;
  pause_menu->frame->top_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->top_banner, 0);
  app2 = GetApp();
  Sprite_SetSize(pause_menu->frame->bottom_banner, 0, 0,
                 VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) * 0x10000,
                 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(pause_menu->frame->bottom_banner, 0,
                     (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) - 22)
                         << 16);
  pause_menu->frame->bottom_banner->is_blended = 1;
  pause_menu->frame->bottom_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->bottom_banner, 0);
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
  Quad_SetCorners(pause_menu->frame->shade, &corner_a, &corner_b, &corner_c, &corner_d);
  Quad_SetColour(pause_menu->frame->shade, 1, 1, 1, 1);
  VCALL(pause_menu->frame->shade, QUAD_RENDER)(pause_menu->frame->shade);
  Sprite_Render((Quad *)pause_menu->radio_icon, 0);
  app4 = GetApp();
  height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  app5 = GetApp();
  width = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "CLOSE (RSK)", width - 75, height - 12, 10, 0);
  TextDrawer_DrawScrollingText(GetApp()->game->text, 25, 50, 16, 0, 13);
  return 0;
}

int PauseMenu_DrawControls(PauseMenu *pause_menu) {
  App *app;
  int width;
  App *app2;
  int height;
  App *app3;
  int prompt_height;
  App *app4;
  int prompt_x;

  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app = GetApp();
  width = VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "CONTROLS", (width >> 1) - 20, 25, 15, 1);
  app2 = GetApp();
  height = VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer);
  TextDrawer_DrawScrollingText(GetApp()->game->text, 30, height - 225, 10, 1, 12);
  app3 = GetApp();
  prompt_height = VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer);
  app4 = GetApp();
  prompt_x = (VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer) >> 1) + 125;
  TextDrawer_DrawText(GetApp()->game->text, "Press OK", prompt_x, prompt_height - 20, 10, 1);
  return 0;
}

int PauseMenu_DrawDownloadStatus(PauseMenu *pause_menu) {
  char label[16];
  char number_text[8];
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

  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app = GetApp();
  title_height = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Dat Required", 0, (title_height >> 1) - 40, 14, 1);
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
      required_height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
      TextDrawer_DrawText(GetApp()->game->text, label, 0, (required_height >> 1) + required_count * 10 - 20, 10, 1);
    }
    required_id = (short)(required_id + 1);
  }
  app2 = GetApp();
  available_y = (VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer) >> 1) + 40;
  TextDrawer_DrawText(GetApp()->game->text, "Dat Available", 0, available_y, 14, 1);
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
      row_y = (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) >> 1) +
              available_count * 10 + 50;
      TextDrawer_DrawText(GetApp()->game->text, label, 0, row_y, 10, 1);
    }
    available_id = (short)(available_id + 1);
  }
  return 1;
}

int PauseMenu_DrawGoals(PauseMenu *pause_menu) {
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
  Sprite_SetSize(pause_menu->frame->top_banner, 0, 0,
                 VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer) * 0x10000,
                 0x2a0000);
  pause_menu->frame->top_banner->is_blended = 1;
  pause_menu->frame->top_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->top_banner, 0);
  app2 = GetApp();
  Sprite_SetSize(pause_menu->frame->bottom_banner, 0, 0,
                 VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) * 0x10000,
                 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(pause_menu->frame->bottom_banner, 0,
                     (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) - 22)
                         << 16);
  pause_menu->frame->bottom_banner->is_blended = 1;
  pause_menu->frame->bottom_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->bottom_banner, 0);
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
  Quad_SetCorners(pause_menu->frame->shade, &corner_a, &corner_b, &corner_c, &corner_d);
  Quad_SetColour(pause_menu->frame->shade, 1, 1, 1, 1);
  VCALL(pause_menu->frame->shade, QUAD_RENDER)(pause_menu->frame->shade);
  Sprite_Render((Quad *)pause_menu->radio_icon, 0);
  if (pause_menu->is_goal_open == 0) {
    if (pause_menu->goal_count != 0) {
      PauseMenu_DrawRowBars(pause_menu, pause_menu->goal_count);
      Sprite_SetTextureRect((Quad *)pause_menu->highlight_bar, 0, 0xdc0000, 0x1000000, 0xed0000);
      Sprite_SetPosition((Quad *)pause_menu->highlight_bar, 0x80000,
                         (19 * *(unsigned short *)&pause_menu->selection + 65) << 16);
      Sprite_Render((Quad *)pause_menu->highlight_bar, 0);
      for (i = 0; pause_menu->goal_count > i; i++) {
        TextDrawer_DrawText(GetApp()->game->text, (char *)((int)pause_menu + 75 * i * 2 + 0x1727d), 0, 19 * i + 68, 2,
                            1);
      }
    } else {
      TextDrawer_DrawText(GetApp()->game->text, "No current goals.", 0, 87, 21, 1);
    }
  } else {
    TextDrawer_DrawScrollingText(GetApp()->game->text, 25, 50, 16, 0, 20);
  }
  app4 = GetApp();
  height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  app5 = GetApp();
  width = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "CLOSE (RSK)", width - 75, height - 12, 10, 0);
  return 1;
}

int PauseMenu_DrawHelpIndex(PauseMenu *pause_menu) {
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
  Sprite_SetSize(pause_menu->frame->top_banner, 0, 0,
                 VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer) * 0x10000,
                 0x2a0000);
  pause_menu->frame->top_banner->is_blended = 1;
  pause_menu->frame->top_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->top_banner, 0);
  app2 = GetApp();
  Sprite_SetSize(pause_menu->frame->bottom_banner, 0, 0,
                 VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) * 0x10000,
                 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(pause_menu->frame->bottom_banner, 0,
                     (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) - 22)
                         << 16);
  pause_menu->frame->bottom_banner->is_blended = 1;
  pause_menu->frame->bottom_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->bottom_banner, 0);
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
  Quad_SetCorners(pause_menu->frame->shade, &corner_a, &corner_b, &corner_c, &corner_d);
  Quad_SetColour(pause_menu->frame->shade, 1, 1, 1, 1);
  VCALL(pause_menu->frame->shade, QUAD_RENDER)(pause_menu->frame->shade);
  Sprite_Render((Quad *)pause_menu->radio_icon, 0);
  app4 = GetApp();
  height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  app5 = GetApp();
  width = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "CLOSE (RSK)", width - 75, height - 12, 10, 0);
  app6 = GetApp();
  height_2 = VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer);
  app7 = GetApp();
  width_2 = VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "SELECT", (width_2 >> 1) - 110, height_2 - 12, 10, 1);
  PauseMenu_DrawRowBars(pause_menu, pause_menu->entry_count);
  Sprite_SetTextureRect((Quad *)pause_menu->highlight_bar, 0, 0xdc0000, 0x1000000, 0xed0000);
  Sprite_SetPosition((Quad *)pause_menu->highlight_bar, 0x80000,
                     (19 * *(unsigned short *)&pause_menu->selection + 46) << 16);
  Sprite_Render((Quad *)pause_menu->highlight_bar, 0);
  TextDrawer_DrawText(GetApp()->game->text, "NOTES", 0, 68, 2, 1);
  TextDrawer_DrawText(GetApp()->game->text, "WORLD OF RAPTURE", 0, 87, 2, 1);
  TextDrawer_DrawText(GetApp()->game->text, "SNACKS AND MEDICINALS", 0, 106, 2, 1);
  TextDrawer_DrawText(GetApp()->game->text, "WEAPONS", 0, 125, 2, 1);
  TextDrawer_DrawText(GetApp()->game->text, "AMMO", 0, 144, 2, 1);
  TextDrawer_DrawText(GetApp()->game->text, "SECURITY SYSTEM", 0, 163, 2, 1);
  return 1;
}

// Runs the pages shown after finishing a level, fading from one to the next.
int PauseMenu_DrawLevelComplete(PauseMenu *pause_menu) {
  int save_name;
  ModelPosition model_position;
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
  int *file_manager;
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
  int *writer_a;
  int *writer_b;
  int *writer_c;
  int *closer;

  Quad_SetColour(GetApp()->game->level->fade_quad, 1, 1, 1, 1);
  GetApp()->game->level->fade_quad->is_blended = 0;
  app = GetApp();
  VCALL(app->game->level->fade_quad, QUAD_RENDER)(app->game->level->fade_quad);
  switch (pause_menu->shown_page) {
  default:
  update_fade:;
    fade = pause_menu->page_scroll + 4096;
    pause_menu->page_scroll = fade;
    if (fade > 0x10000) {
      pause_menu->page_scroll = 0x1000a;
    }
    if (pause_menu->shown_page == 0) {
      break;
    }
    current_fade = pause_menu->page_scroll;
    if (current_fade <= 0 || current_fade >= 65526) {
      break;
    }
    TextDrawer_Flush(GetApp()->game->text, 0);
    double_fade = pause_menu->page_scroll * 2;
    fade_distance = 0x10000 - double_fade;
    if (fade_distance < 0) {
      fade_distance = double_fade - 0x10000;
    }
    Quad_SetColour(GetApp()->game->level->fade_quad, 0, 0, 0, 0x10000 - fade_distance);
    GetApp()->game->level->fade_quad->is_blended = 1;
    app75 = GetApp();
    VCALL(app75->game->level->fade_quad, QUAD_RENDER)(app75->game->level->fade_quad);
    if (pause_menu->page_scroll <= 32768) {
      break;
    }
    *(signed char *)&pause_menu->shown_page = *(signed char *)&pause_menu->requested_page;
    break;
  case 0:
    pause_menu->page_scroll = 0x10000;
    pause_menu->shown_page = 1;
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
    VCALL(app59->game->sound, SOUND_STOP)(app59->game->sound);
    Sprite_Render(GetApp()->game->screens->pause_background, 0);
    app60 = GetApp();
    height_19 = VCALL(app60->game->engine->renderer, RENDERER_GET_HEIGHT)(app60->game->engine->renderer);
    app61 = GetApp();
    column_x_14 = (VCALL(app61->game->engine->renderer, RENDERER_GET_WIDTH)(app61->game->engine->renderer) >> 1) + 125;
    TextDrawer_DrawText(GetApp()->game->text, "LEVEL COMPLETE", column_x_14, height_19 - 250, 14, 1);
    app62 = GetApp();
    height_20 = VCALL(app62->game->engine->renderer, RENDERER_GET_HEIGHT)(app62->game->engine->renderer);
    app63 = GetApp();
    width = VCALL(app63->game->engine->renderer, RENDERER_GET_WIDTH)(app63->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "Text Diaries Collected   : ", (width >> 1) - 90, (height_20 >> 1) - 10,
                        10, 0);
    diary_total = GetApp()->game->text_diary_total;
    SPRINTF(diary_text, " %01d Of %01d ", GetApp()->game->audio_diary_count, diary_total);
    app64 = GetApp();
    height_21 = VCALL(app64->game->engine->renderer, RENDERER_GET_HEIGHT)(app64->game->engine->renderer);
    app65 = GetApp();
    column_x_15 = (VCALL(app65->game->engine->renderer, RENDERER_GET_WIDTH)(app65->game->engine->renderer) >> 1) + 50;
    TextDrawer_DrawText(GetApp()->game->text, diary_text, column_x_15, (height_21 >> 1) - 10, 10, 0);
    app66 = GetApp();
    row_y = (VCALL(app66->game->engine->renderer, RENDERER_GET_HEIGHT)(app66->game->engine->renderer) >> 1) + 10;
    app67 = GetApp();
    width_2 = VCALL(app67->game->engine->renderer, RENDERER_GET_WIDTH)(app67->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "Gene Tonics Collected  : ", (width_2 >> 1) - 90, row_y, 10, 0);
    tonic_total = GetApp()->game->level->tonic_total;
    SPRINTF(tonic_text, " %01d Of %01d ", GetApp()->game->level->tonics_collected, tonic_total);
    app68 = GetApp();
    row_y_2 = (VCALL(app68->game->engine->renderer, RENDERER_GET_HEIGHT)(app68->game->engine->renderer) >> 1) + 10;
    app69 = GetApp();
    column_x_16 = (VCALL(app69->game->engine->renderer, RENDERER_GET_WIDTH)(app69->game->engine->renderer) >> 1) + 50;
    TextDrawer_DrawText(GetApp()->game->text, tonic_text, column_x_16, row_y_2, 10, 0);
    app70 = GetApp();
    height_22 = VCALL(app70->game->engine->renderer, RENDERER_GET_HEIGHT)(app70->game->engine->renderer);
    app71 = GetApp();
    column_x_17 = (VCALL(app71->game->engine->renderer, RENDERER_GET_WIDTH)(app71->game->engine->renderer) >> 1) + 125;
    TextDrawer_DrawText(GetApp()->game->text, "Press OK", column_x_17, height_22 - 20, 10, 1);
    app72 = GetApp();
    if (VCALL(app72->game->input, INPUT_IS_KEY_DOWN)(app72->game->input, KEY_SELECT) != 0) {
      if (GetApp()->game->level_number < 7) {
        GetApp()->game->radio_message_count = 0;
        GetApp()->game->audio_diary_count = 0;
        GetApp()->game->level->total_harvested = 0;
        *(unsigned char *)&GetApp()->game->level->total_rescued = 0;
        GetApp()->game->level->little_sister_count = 0;
        GetApp()->game->level->tonics_collected = 0;
        helpers = GET_HELPER();
        if (DownloadManager_RequireLevelFiles(GetApp()->game->downloads, 0) != 0) {
          helpers->GetAppInstance()->game->level->is_first_choice = 1;
          Level_ChangeState(GetApp()->game->level, 26, 10);
          Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
        } else {
          Level_ChangeState(helpers->GetAppInstance()->game->level, 21, 10);
        consume_ok:;
          Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
          goto check_back;
        }
      } else {
        PauseMenu_SetPage(pause_menu, 2);
        goto consume_ok;
      }
    } else {
    check_back:;
      app73 = GetApp();
      if (VCALL(app73->game->input, INPUT_IS_KEY_DOWN)(app73->game->input, KEY_CLEAR) != 0) {
        if (GetApp()->game->state != 3) {
          app74 = GetApp();
          VCALL(app74->game->input, INPUT_CLEAR_ALL_KEYS)(app74->game->input);
        }
        Game_SetState((GameState *)GetApp()->game, 3);
        app8 = GetApp();
        Game_QueueKeyRelease(app8->game, KEY_CLEAR);
      }
      goto update_fade;
    }
    break;
  case 2:
    app51 = GetApp();
    VCALL(app51->game->sound, SOUND_PLAY)(app51->game->sound, 82);
    app52 = GetApp();
    Sprite_SetSize((Quad *)pause_menu->banner_sprite, 0, 0,
                   VCALL(app52->game->renderer, RENDERER_GET_WIDTH)(app52->game->renderer) * 0x10000, 0xaa0000);
    Sprite_SetPosition((Quad *)pause_menu->banner_sprite, 0, 0x1e0000);
    Sprite_SetSize((Quad *)pause_menu->character_sprite, 0, 0, 0xaa0000, 0xaa0000);
    app53 = GetApp();
    Sprite_SetPosition((Quad *)pause_menu->character_sprite,
                       ((VCALL(app53->game->renderer, RENDERER_GET_WIDTH)(app53->game->renderer) -
                         (AT(int, pause_menu->character_sprite, 236) >> 16)) >>
                        1) *
                           0x10000,
                       0x1e0000);
    AnimatedSprite_SetPosition((Sprite *)pause_menu->character_sprite, 0, NULL,
                               (char *)pause_menu->character_position.z);
    position_source = (Vec3 *)((int)pause_menu->character_sprite + 140);
    model_position.unknown_0 = position_source->x;
    model_position.unknown_4 = position_source->y;
    save_name = position_source->z;
    Vec3_Copy(&pause_menu->character_position, (Vec3 *)&model_position);
    if (pause_menu->is_confirmed == 0) {
      app54 = GetApp();
      height_18 = VCALL(app54->game->engine->renderer, RENDERER_GET_HEIGHT)(app54->game->engine->renderer);
      app55 = GetApp();
      column_x_13 =
          (VCALL(app55->game->engine->renderer, RENDERER_GET_WIDTH)(app55->game->engine->renderer) >> 1) + 125;
      TextDrawer_DrawText(GetApp()->game->text, "Press OK to go to Fort Frolic", column_x_13, height_18 - 30, 10, 1);
    }
    if (pause_menu->is_confirmed != 0) {
      if (pause_menu->page_timer == 40) {
        pause_menu->page_timer = 0;
        PauseMenu_SetPage(pause_menu, 3);
      }
      if (pause_menu->page_timer >= 40) {
        pause_menu->page_timer = 0;
      } else {
        pause_menu->page_timer++;
      }
      if (pause_menu->page_timer < 15) {
        scrolled_y = (char *)(pause_menu->character_position.z + 0x140000);
      } else {
        scrolled_y = (char *)(pause_menu->character_position.z + 0x320000);
      }
      pause_menu->character_position.z = (int)scrolled_y;
    }
    Sprite_Render((Quad *)pause_menu->banner_sprite, 0);
    Sprite_Render((Quad *)pause_menu->character_sprite, 1);
    app56 = GetApp();
    if (VCALL(app56->game->input, INPUT_IS_KEY_DOWN)(app56->game->input, KEY_SELECT) != 0) {
      pause_menu->is_confirmed = 1;
      Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
    }
    app57 = GetApp();
    if (VCALL(app57->game->input, INPUT_IS_KEY_DOWN)(app57->game->input, KEY_CLEAR) != 0) {
      if (GetApp()->game->state != 3) {
        app58 = GetApp();
        VCALL(app58->game->input, INPUT_CLEAR_ALL_KEYS)(app58->game->input);
      }
      Game_SetState((GameState *)GetApp()->game, 3);
      app8 = GetApp();
      Game_QueueKeyRelease(app8->game, KEY_CLEAR);
    }
    goto update_fade;
  case 3:
    app40 = GetApp();
    VCALL(app40->game->sound, SOUND_PLAY)(app40->game->sound, 82);
    app41 = GetApp();
    height_12 = VCALL(app41->game->engine->renderer, RENDERER_GET_HEIGHT)(app41->game->engine->renderer);
    app42 = GetApp();
    column_x_12 = (VCALL(app42->game->engine->renderer, RENDERER_GET_WIDTH)(app42->game->engine->renderer) >> 1) + 125;
    TextDrawer_DrawText(GetApp()->game->text, "FORT FROLIC", column_x_12, height_12 - 235, 13, 1);
    app43 = GetApp();
    height_13 = VCALL(app43->game->renderer, RENDERER_GET_HEIGHT)(app43->game->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "Why worship a flag or a God, when we", 10, height_13 - 100, 10, 0);
    app44 = GetApp();
    height_14 = VCALL(app44->game->renderer, RENDERER_GET_HEIGHT)(app44->game->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "can worship that which is best in us:", 10, height_14 - 85, 10, 0);
    app45 = GetApp();
    height_15 = VCALL(app45->game->renderer, RENDERER_GET_HEIGHT)(app45->game->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "our will to be great.", 10, height_15 - 70, 10, 0);
    app46 = GetApp();
    height_16 = VCALL(app46->game->renderer, RENDERER_GET_HEIGHT)(app46->game->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "- Andrew Ryan", 140, height_16 - 50, 10, 0);
    app47 = GetApp();
    height_17 = VCALL(app47->game->renderer, RENDERER_GET_HEIGHT)(app47->game->renderer);
    app48 = GetApp();
    Sprite_SetSize((Quad *)pause_menu->quote_backdrop, 0, 0,
                   VCALL(app48->game->renderer, RENDERER_GET_WIDTH)(app48->game->renderer) * 0x10000,
                   height_17 * 0x10000);
    Sprite_Render((Quad *)pause_menu->quote_backdrop, 0);
    old_time = pause_menu->page_timer;
    time = old_time + 1;
    pause_menu->page_timer = time;
    if (old_time == 99) {
      pause_menu->is_confirmed = 0;
      time = 0;
      next_page = 4;
      pause_menu->page_timer = time;
      PauseMenu_SetPage(pause_menu, next_page);
    }
    app49 = GetApp();
    if (VCALL(app49->game->input, INPUT_IS_KEY_DOWN)(app49->game->input, KEY_CLEAR) != 0) {
      if (GetApp()->game->state != 3) {
        app50 = GetApp();
        VCALL(app50->game->input, INPUT_CLEAR_ALL_KEYS)(app50->game->input);
      }
      Game_SetState((GameState *)GetApp()->game, 3);
      app8 = GetApp();
      Game_QueueKeyRelease(app8->game, KEY_CLEAR);
    }
    goto update_fade;
  case 4:
    app33 = GetApp();
    VCALL(app33->game->sound, SOUND_PLAY)(app33->game->sound, 82);
    app34 = GetApp();
    screen_width = VCALL(app34->game->renderer, RENDERER_GET_WIDTH)(app34->game->renderer);
    app35 = GetApp();
    Sprite_SetSize((Quad *)pause_menu->results_backdrop, 0, 0,
                   VCALL(app35->game->renderer, RENDERER_GET_WIDTH)(app35->game->renderer) * 0x10000,
                   screen_width * 0x10000);
    Sprite_Render((Quad *)pause_menu->results_backdrop, 0);
    if (pause_menu->is_confirmed == 0) {
      pause_menu->is_confirmed = 1;
      hud = GetApp()->game->level->hud;
      *(short *)((int)hud + GetApp()->game->level->hud->pending_dialogue_count * 8 + 0x111ec) = 13;
      app36 = GetApp();
      *(signed char *)&app36->game->level->hud->pending_dialogue_count =
          app36->game->level->hud->pending_dialogue_count + 1;
      Hud_Update(GetApp()->game->level->hud);
    }
    if (GetApp()->game->level->hud->is_radio_shown == 0 && GetApp()->game->level->hud->pending_dialogue_count == 0) {
      message_shown = pause_menu->is_message_shown;
      if (message_shown == 0) {
        pause_menu->is_message_shown = 1;
        Hud_ShowHint(GetApp()->game->level->hud);
        app37 = GetApp();
        VCALL(app37->game->sound, SOUND_PLAY)(app37->game->sound, 76);
      }
    }
    Hud_Update(GetApp()->game->level->hud);
    message_time = pause_menu->page_timer + 1;
    pause_menu->page_timer = message_time;
    if (message_time - 256 == 19) {
      pause_menu->page_timer = 0;
      PauseMenu_SetPage(pause_menu, 5);
    }
    app38 = GetApp();
    if (VCALL(app38->game->input, INPUT_IS_KEY_DOWN)(app38->game->input, KEY_CLEAR) != 0) {
      if (GetApp()->game->state != 3) {
        app39 = GetApp();
        VCALL(app39->game->input, INPUT_CLEAR_ALL_KEYS)(app39->game->input);
      }
      Game_SetState((GameState *)GetApp()->game, 3);
      app8 = GetApp();
      Game_QueueKeyRelease(app8->game, KEY_CLEAR);
    }
    goto update_fade;
  case 5:
    app9 = GetApp();
    VCALL(app9->game->sound, SOUND_PLAY)(app9->game->sound, 82);
    Sprite_Render(GetApp()->game->screens->pause_background, 0);
    app10 = GetApp();
    height_2 = VCALL(app10->game->engine->renderer, RENDERER_GET_HEIGHT)(app10->game->engine->renderer);
    app11 = GetApp();
    column_x_2 = (VCALL(app11->game->engine->renderer, RENDERER_GET_WIDTH)(app11->game->engine->renderer) >> 1) + 125;
    TextDrawer_DrawText(GetApp()->game->text, "End of Part 1", column_x_2, height_2 - 250, 14, 1);
    app12 = GetApp();
    height_3 = VCALL(app12->game->engine->renderer, RENDERER_GET_HEIGHT)(app12->game->engine->renderer);
    app13 = GetApp();
    column_x_3 = (VCALL(app13->game->engine->renderer, RENDERER_GET_WIDTH)(app13->game->engine->renderer) >> 1) + 125;
    TextDrawer_DrawText(GetApp()->game->text, "Find and kill Ryan!", column_x_3, height_3 - 210, 21, 1);
    app14 = GetApp();
    height_4 = VCALL(app14->game->engine->renderer, RENDERER_GET_HEIGHT)(app14->game->engine->renderer);
    app15 = GetApp();
    column_x_4 = (VCALL(app15->game->engine->renderer, RENDERER_GET_WIDTH)(app15->game->engine->renderer) >> 1) + 125;
    TextDrawer_DrawText(GetApp()->game->text, "Uncover the dark secrets", column_x_4, height_4 - 195, 21, 1);
    app16 = GetApp();
    height_5 = VCALL(app16->game->engine->renderer, RENDERER_GET_HEIGHT)(app16->game->engine->renderer);
    app17 = GetApp();
    column_x_5 = (VCALL(app17->game->engine->renderer, RENDERER_GET_WIDTH)(app17->game->engine->renderer) >> 1) + 125;
    TextDrawer_DrawText(GetApp()->game->text, "of the city!", column_x_5, height_5 - 180, 21, 1);
    app18 = GetApp();
    height_6 = VCALL(app18->game->engine->renderer, RENDERER_GET_HEIGHT)(app18->game->engine->renderer);
    app19 = GetApp();
    column_x_6 = (VCALL(app19->game->engine->renderer, RENDERER_GET_WIDTH)(app19->game->engine->renderer) >> 1) + 125;
    TextDrawer_DrawText(GetApp()->game->text, "Fulfill your destiny!", column_x_6, height_6 - 165, 21, 1);
    app20 = GetApp();
    height_7 = VCALL(app20->game->engine->renderer, RENDERER_GET_HEIGHT)(app20->game->engine->renderer);
    app21 = GetApp();
    column_x_7 = (VCALL(app21->game->engine->renderer, RENDERER_GET_WIDTH)(app21->game->engine->renderer) >> 1) + 125;
    TextDrawer_DrawText(GetApp()->game->text, "Download the final act", column_x_7, height_7 - 120, 21, 1);
    app22 = GetApp();
    height_8 = VCALL(app22->game->engine->renderer, RENDERER_GET_HEIGHT)(app22->game->engine->renderer);
    app23 = GetApp();
    column_x_8 = (VCALL(app23->game->engine->renderer, RENDERER_GET_WIDTH)(app23->game->engine->renderer) >> 1) + 125;
    TextDrawer_DrawText(GetApp()->game->text, "of this game - ", column_x_8, height_8 - 105, 21, 1);
    app24 = GetApp();
    height_9 = VCALL(app24->game->engine->renderer, RENDERER_GET_HEIGHT)(app24->game->engine->renderer);
    app25 = GetApp();
    column_x_9 = (VCALL(app25->game->engine->renderer, RENDERER_GET_WIDTH)(app25->game->engine->renderer) >> 1) + 125;
    TextDrawer_DrawText(GetApp()->game->text, "BioShock 3D - The Finale - ", column_x_9, height_9 - 90, 21, 1);
    app26 = GetApp();
    height_10 = VCALL(app26->game->engine->renderer, RENDERER_GET_HEIGHT)(app26->game->engine->renderer);
    app27 = GetApp();
    column_x_10 = (VCALL(app27->game->engine->renderer, RENDERER_GET_WIDTH)(app27->game->engine->renderer) >> 1) + 125;
    TextDrawer_DrawText(GetApp()->game->text, "to continue your adventure.", column_x_10, height_10 - 75, 21, 1);
    app28 = GetApp();
    height_11 = VCALL(app28->game->engine->renderer, RENDERER_GET_HEIGHT)(app28->game->engine->renderer);
    app29 = GetApp();
    column_x_11 = (VCALL(app29->game->engine->renderer, RENDERER_GET_WIDTH)(app29->game->engine->renderer) >> 1) + 125;
    TextDrawer_DrawText(GetApp()->game->text, "Press OK", column_x_11, height_11 - 20, 10, 1);
    if (GetApp()->game->level->is_part_finished == 0) {
      GetApp()->game->level->is_part_finished = 1;
      SaveGame_WritePlayer(GetApp()->game->save, 100);
    }
    file_manager = GetApp()->game->engine->files;
    String_CreateLimited((String *)&save_name, "savedata.dat", NULL);
    save_file = VCALL(file_manager, FILE_OPEN)(file_manager, &save_name, 2);
    save_name_data = save_name;
    FREE(save_name_data);
    memcpy(save_marker, "NEW", 20);
    writer_a = file_manager;
    VCALL(writer_a, 16)(writer_a, save_file, save_marker, 10);
    writer_b = file_manager;
    VCALL(writer_b, 16)(writer_b, save_file, "NOT1", 10);
    writer_c = file_manager;
    VCALL(writer_c, 16)(writer_c, save_file, "NOT2", 10);
    closer = file_manager;
    VCALL(closer, 8)(closer, save_file);
    app30 = GetApp();
    if (VCALL(app30->game->input, INPUT_IS_KEY_DOWN)(app30->game->input, KEY_SELECT) != 0) {
      PauseMenu_SetPage(pause_menu, 6);
      Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
    }
    app31 = GetApp();
    if (VCALL(app31->game->input, INPUT_IS_KEY_DOWN)(app31->game->input, KEY_CLEAR) != 0) {
      if (GetApp()->game->state != 3) {
        app32 = GetApp();
        VCALL(app32->game->input, INPUT_CLEAR_ALL_KEYS)(app32->game->input);
      }
      Game_SetState((GameState *)GetApp()->game, 3);
      app8 = GetApp();
      Game_QueueKeyRelease(app8->game, KEY_CLEAR);
    }
    goto update_fade;
  case 6:
    app2 = GetApp();
    VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 82);
    Sprite_Render(GetApp()->game->screens->pause_background, 0);
    app3 = GetApp();
    height = VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer);
    app4 = GetApp();
    column_x = (VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer) >> 1) + 125;
    TextDrawer_DrawText(GetApp()->game->text, "PASSWORD", column_x, height - 250, 14, 1);
    Game_DrawPassword(GetApp()->game);
    app5 = GetApp();
    if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SELECT) != 0) {
      GetApp()->game->level->tonics_collected = 0;
      Game_SetState((GameState *)GetApp()->game, 4);
      ScreenManager_ChangeScreen(GetApp()->game->screens, 4);
      Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
    }
    app6 = GetApp();
    if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_CLEAR) != 0) {
      if (GetApp()->game->state != 3) {
        app7 = GetApp();
        VCALL(app7->game->input, INPUT_CLEAR_ALL_KEYS)(app7->game->input);
      }
      Game_SetState((GameState *)GetApp()->game, 3);
      app8 = GetApp();
      Game_QueueKeyRelease(app8->game, KEY_CLEAR);
    }
    goto update_fade;
  }
  return 1;
}

int PauseMenu_DrawLoadConfirm(PauseMenu *pause_menu) {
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

  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app = GetApp();
  title_height = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Your current progress will be lost, ", 0, (title_height >> 1) - 20, 14, 1);
  app2 = GetApp();
  question_height = VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Are you sure you want to continue\?", 0, question_height >> 1, 14, 1);
  helpers = GET_HELPER();
  if (*(unsigned short *)&pause_menu->selection == 1) {
    app3 = helpers->GetAppInstance();
    yes_y = (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) >> 1) + 25;
    app4 = GetApp();
    yes_x = VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer) >> 1;
    yes_style = 13;
    yes_drawer = GetApp()->game->text;
  } else {
    app5 = helpers->GetAppInstance();
    yes_y = (VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer) >> 1) + 25;
    app6 = GetApp();
    yes_x = VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer) >> 1;
    yes_drawer = GetApp()->game->text;
    yes_style = 14;
  }
  TextDrawer_DrawText(yes_drawer, "YES", yes_x, yes_y, yes_style, 1);
  helpers2 = GET_HELPER();
  if (*(unsigned short *)&pause_menu->selection == 2) {
    app7 = helpers2->GetAppInstance();
    no_y = (VCALL(app7->game->engine->renderer, RENDERER_GET_HEIGHT)(app7->game->engine->renderer) >> 1) + 40;
    app8 = GetApp();
    no_x = VCALL(app8->game->engine->renderer, RENDERER_GET_WIDTH)(app8->game->engine->renderer) >> 1;
    no_style = 13;
    no_drawer = GetApp()->game->text;
  } else {
    app9 = helpers2->GetAppInstance();
    no_y = (VCALL(app9->game->engine->renderer, RENDERER_GET_HEIGHT)(app9->game->engine->renderer) >> 1) + 40;
    app10 = GetApp();
    no_x = VCALL(app10->game->engine->renderer, RENDERER_GET_WIDTH)(app10->game->engine->renderer) >> 1;
    no_drawer = GetApp()->game->text;
    no_style = 14;
  }
  TextDrawer_DrawText(no_drawer, "NO", no_x, no_y, no_style, 1);
  return 1;
}

// Draws the pause menu with money, Adam and the Little Sister tally, offering Load only if a save exists.
int PauseMenu_DrawMainMenu(PauseMenu *pause_menu) {
  char amount_text[8];
  char digits[100];
  int amount;
  int scratch[4];
  int save_name;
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
  int *file_manager;
  int save_file;
  int save_name_data;
  App *app8;
  App *app9;
  unsigned short top_selection;
  App *(*get_app)();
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
  App *(*get_app_2)();
  TextDrawer *drawer_8;
  App *(*get_app_3)();
  int style_8;
  char *label;
  BrewHelpers *helpers13;
  App *app10;
  App *app11;
  App *(*get_app_4)();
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
  App *(*get_app_5)();
  App *app12;
  App *app13;
  App *(*get_app_6)();
  TextDrawer *drawer_14;
  int style_14;
  BrewHelpers *helpers18;
  TextDrawer *drawer_15;
  int style_15;
  BrewHelpers *helpers19;
  TextDrawer *drawer_16;
  int style_16;
  unsigned short low_auto_lock;
  App *(*get_app_7)();
  TextDrawer *drawer_17;
  App *(*get_app_8)();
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
  VCALL(app->game->sound, SOUND_STOP)(app->game->sound);
  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  if (PauseMenu_UpdateResume(pause_menu, 0) != 0) {
    return 0;
  }
  Sprite_SetSize((Quad *)pause_menu->money_icons, 0, 0, 0x380000, 0x220000);
  Sprite_SetTextureRect((Quad *)pause_menu->money_icons, 0, 0, 0x380000, 0x220000);
  Sprite_SetPosition((Quad *)pause_menu->money_icons, 0x50000, 0xa0000);
  pause_menu->money_icons[46] = 1;
  AT(unsigned char, pause_menu->money_icons, 188) = 1;
  Sprite_Render((Quad *)pause_menu->money_icons, 0);
  Sprite_SetSize((Quad *)pause_menu->money_icons, 0, 0, 0x470000, 0x1b0000);
  Sprite_SetTextureRect((Quad *)pause_menu->money_icons, 0x3a0000, 0, 0x810000, 0x1b0000);
  Sprite_SetPosition((Quad *)pause_menu->money_icons, 0xa70000, 0xc0000);
  pause_menu->money_icons[46] = 1;
  AT(unsigned char, pause_menu->money_icons, 188) = 1;
  Sprite_Render((Quad *)pause_menu->money_icons, 0);
  helpers = GET_HELPER();
  if (GetApp()->game->level->player->dollars < 10) {
    SPRINTF(amount_text, "000%d", helpers->GetAppInstance()->game->level->player->dollars);
  } else {
    helpers2 = GET_HELPER();
    if (helpers->GetAppInstance()->game->level->player->dollars < 100) {
      SPRINTF(amount_text, "00%d", helpers2->GetAppInstance()->game->level->player->dollars);
    } else {
      helpers3 = GET_HELPER();
      if (helpers2->GetAppInstance()->game->level->player->dollars < 1000) {
        SPRINTF(amount_text, "0%d", helpers3->GetAppInstance()->game->level->player->dollars);
      } else {
        SPRINTF(amount_text, "%d", helpers3->GetAppInstance()->game->level->player->dollars);
      }
    }
  }
  scratch[3] = (int)amount_text;
  amount = 0;
  scratch[1] = (int)amount_text;
  scratch[2] = 0;
  *scratch = (int)amount_text;
  String_AssignLimited((String *)&amount, (ImageSource *)scratch, 0);
  if (scratch[2] != 0) {
    operator_delete_array(scratch[1]);
  }
  STRCPY(digits, String_GetText((String *)&amount));
  dollar_digit = 0;
  do {
    app2 = GetApp();
    dollar_y = 20 * VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer);
    app3 = GetApp();
    dollar_x = 12 * VCALL(app3->game->engine->renderer, RENDERER_GET_WIDTH)(app3->game->engine->renderer);
    TextDrawer_DrawTextShadowed(GetApp()->game->text, digits[dollar_digit],
                                ((int)(dollar_x + ((unsigned int)(dollar_x >> 31) >> 24)) >> 8) + dollar_digit * 12,
                                (int)(dollar_y + ((unsigned int)(dollar_y >> 31) >> 24)) >> 8, 17, NULL);
    dollar_digit = (short)(dollar_digit + 1);
  } while (dollar_digit < 4);
  amount_text[6] = 0;
  STRCPY(digits, blank_goal_text);
  String_AssignText((String *)&amount, (char *)blank_goal_text);
  helpers4 = GET_HELPER();
  if (GetApp()->game->level->player->adam < 10) {
    SPRINTF(amount_text, "000%d", helpers4->GetAppInstance()->game->level->player->adam);
  } else {
    helpers5 = GET_HELPER();
    if (helpers4->GetAppInstance()->game->level->player->adam < 100) {
      SPRINTF(amount_text, "00%d", helpers5->GetAppInstance()->game->level->player->adam);
    } else {
      helpers6 = GET_HELPER();
      if (helpers5->GetAppInstance()->game->level->player->adam < 1000) {
        SPRINTF(amount_text, "0%d", helpers6->GetAppInstance()->game->level->player->adam);
      } else {
        SPRINTF(amount_text, "%d", helpers6->GetAppInstance()->game->level->player->adam);
      }
    }
  }
  String_AssignText((String *)&amount, amount_text);
  STRCPY(digits, String_GetText((String *)&amount));
  adam_digit = 0;
  do {
    app4 = GetApp();
    adam_y = 18 * VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
    app5 = GetApp();
    adam_x = 198 * VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
    TextDrawer_DrawTextShadowed(GetApp()->game->text, digits[adam_digit],
                                ((int)(adam_x + ((unsigned int)(adam_x >> 31) >> 24)) >> 8) + adam_digit * 12,
                                (int)(adam_y + ((unsigned int)(adam_y >> 31) >> 24)) >> 8, 17, NULL);
    adam_digit = (short)(adam_digit + 1);
  } while (adam_digit < 4);
  remaining_sisters = GetApp()->game->level->little_sister_count;
  scratch[3] = GetApp()->game->level->total_harvested;
  second_sister_count = GetApp()->game->level->total_rescued;
  app6 = GetApp();
  icon_x = (VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer) >> 1) - 18;
  for (i = 0; (unsigned int)i < (unsigned int)scratch[3]; i = (unsigned int)i + 1 & 255) {
    pause_menu->sister_icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, 46, 36);
    app19 = GetApp();
    first_height = VCALL(app19->game->engine->renderer, RENDERER_GET_HEIGHT)(app19->game->engine->renderer);
    app20 = GetApp();
    first_width = VCALL(app20->game->engine->renderer, RENDERER_GET_WIDTH)(app20->game->engine->renderer) * icon_x;
    Sprite_SetPosition(pause_menu->sister_icon,
                       ((int)(first_width + ((unsigned int)(first_width >> 31) >> 24)) >> 8) * 0x10000,
                       (first_height - 55) << 16);
    Sprite_Render(pause_menu->sister_icon, 0);
    remaining_sisters = (remaining_sisters - 1) & 255;
    icon_x += 36;
  }
  for (j = 0; j < second_sister_count; j = (j + 1) & 255) {
    pause_menu->sister_icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, 47, 36);
    app17 = GetApp();
    second_height = VCALL(app17->game->engine->renderer, RENDERER_GET_HEIGHT)(app17->game->engine->renderer);
    app18 = GetApp();
    second_width = VCALL(app18->game->engine->renderer, RENDERER_GET_WIDTH)(app18->game->engine->renderer) * icon_x;
    Sprite_SetPosition(pause_menu->sister_icon,
                       ((int)(second_width + ((unsigned int)(second_width >> 31) >> 24)) >> 8) * 0x10000,
                       (second_height - 55) << 16);
    Sprite_Render(pause_menu->sister_icon, 0);
    remaining_sisters = (remaining_sisters - 1) & 255;
    icon_x += 36;
  }
  for (k = 0; k < remaining_sisters; k = (short)(k + 1)) {
    pause_menu->sister_icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, 48, 36);
    app15 = GetApp();
    other_height = VCALL(app15->game->engine->renderer, RENDERER_GET_HEIGHT)(app15->game->engine->renderer);
    app16 = GetApp();
    other_width = VCALL(app16->game->engine->renderer, RENDERER_GET_WIDTH)(app16->game->engine->renderer) * icon_x;
    Sprite_SetPosition(pause_menu->sister_icon,
                       ((int)(other_width + ((unsigned int)(other_width >> 31) >> 24)) >> 8) * 0x10000,
                       (other_height - 55) << 16);
    Sprite_Render(pause_menu->sister_icon, 0);
    icon_x += 36;
  }
  if ((remaining_sisters | scratch[3] | second_sister_count) != 0) {
    app7 = GetApp();
    screen_height = VCALL(app7->game->engine->renderer, RENDERER_GET_HEIGHT)(app7->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "Little Sisters In This Level", 0, screen_height - 13, 13, 1);
  }
  file_manager = GetApp()->game->engine->files;
  String_CreateLimited((String *)&save_name, "savedata.dat", NULL);
  save_file = VCALL(file_manager, FILE_OPEN)(file_manager, &save_name, 2);
  save_name_data = save_name;
  FREE(save_name_data);
  app8 = GetApp();
  VCALL(app8->game->engine->files, FILE_SEEK)(app8->game->engine->files, save_file, 0, 30);
  app9 = GetApp();
  VCALL(app9->game->engine->files, FILE_READ)(app9->game->engine->files, save_file, scratch, 10);
  top_selection = pause_menu->selection;
  if (STRCMP(scratch, "SAVED") != 0) {
    get_app = GET_HELPER()->GetAppInstance;
    if (top_selection == 1) {
      style = 13;
      drawer = get_app()->game->text;
    } else {
      drawer = get_app()->game->text;
      style = 14;
    }
    TextDrawer_DrawText(drawer, "RESUME", 0, 70, style, 1);
    helpers7 = GET_HELPER();
    if (*(unsigned short *)&pause_menu->selection == 2) {
      style_2 = 13;
      drawer_2 = helpers7->GetAppInstance()->game->text;
    } else {
      drawer_2 = helpers7->GetAppInstance()->game->text;
      style_2 = 14;
    }
    TextDrawer_DrawText(drawer_2, "MAP", 0, 90, style_2, 1);
    helpers8 = GET_HELPER();
    if (*(unsigned short *)&pause_menu->selection == 3) {
      style_3 = 13;
      drawer_3 = helpers8->GetAppInstance()->game->text;
    } else {
      drawer_3 = helpers8->GetAppInstance()->game->text;
      style_3 = 14;
    }
    TextDrawer_DrawText(drawer_3, "GOALS", 0, 110, style_3, 1);
    helpers9 = GET_HELPER();
    if (*(unsigned short *)&pause_menu->selection == 4) {
      style_4 = 13;
      drawer_4 = helpers9->GetAppInstance()->game->text;
    } else {
      drawer_4 = helpers9->GetAppInstance()->game->text;
      style_4 = 14;
    }
    TextDrawer_DrawText(drawer_4, "MESSAGES", 0, 130, style_4, 1);
    helpers10 = GET_HELPER();
    if (*(unsigned short *)&pause_menu->selection == 5) {
      style_5 = 13;
      drawer_5 = helpers10->GetAppInstance()->game->text;
    } else {
      drawer_5 = helpers10->GetAppInstance()->game->text;
      style_5 = 14;
    }
    TextDrawer_DrawText(drawer_5, "HELP", 0, 150, style_5, 1);
    if (GetApp()->game->level_number < 7) {
      helpers11 = GET_HELPER();
      if (*(unsigned short *)&pause_menu->selection == 6) {
        style_6 = 13;
        drawer_6 = helpers11->GetAppInstance()->game->text;
      } else {
        drawer_6 = helpers11->GetAppInstance()->game->text;
        style_6 = 14;
      }
      TextDrawer_DrawText(drawer_6, "SAVE", 0, 170, style_6, 1);
    } else {
      TextDrawer_SetGreyedOut(GetApp()->game->text);
      TextDrawer_DrawText(GetApp()->game->text, "SAVE", 0, 170, 14, 1);
      TextDrawer_ClearGreyedOut(GetApp()->game->text);
    }
    helpers12 = GET_HELPER();
    if (*(unsigned short *)&pause_menu->selection == 7) {
      style_7 = 13;
      drawer_7 = helpers12->GetAppInstance()->game->text;
    } else {
      drawer_7 = helpers12->GetAppInstance()->game->text;
      style_7 = 14;
    }
    TextDrawer_DrawText(drawer_7, "OPTIONS", 0, 190, style_7, 1);
    top_auto_lock = pause_menu->is_auto_lock_on;
    if (*(unsigned short *)&pause_menu->selection == 8) {
      get_app_2 = GET_HELPER()->GetAppInstance;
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
      get_app_3 = GET_HELPER()->GetAppInstance;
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
    TextDrawer_DrawText(drawer_8, label, 0, 210, style_8, 1);
    helpers13 = GET_HELPER();
    if (*(unsigned short *)&pause_menu->selection == 9) {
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
    get_app_4 = GET_HELPER()->GetAppInstance;
    if (top_selection == 1) {
      style_9 = 13;
      drawer_9 = get_app_4()->game->text;
    } else {
      drawer_9 = get_app_4()->game->text;
      style_9 = 14;
    }
    TextDrawer_DrawText(drawer_9, "RESUME", 0, 50, style_9, 1);
    helpers14 = GET_HELPER();
    if (*(unsigned short *)&pause_menu->selection == 2) {
      style_10 = 13;
      drawer_10 = helpers14->GetAppInstance()->game->text;
    } else {
      drawer_10 = helpers14->GetAppInstance()->game->text;
      style_10 = 14;
    }
    TextDrawer_DrawText(drawer_10, "MAP", 0, 70, style_10, 1);
    helpers15 = GET_HELPER();
    if (*(unsigned short *)&pause_menu->selection == 3) {
      style_11 = 13;
      drawer_11 = helpers15->GetAppInstance()->game->text;
    } else {
      drawer_11 = helpers15->GetAppInstance()->game->text;
      style_11 = 14;
    }
    TextDrawer_DrawText(drawer_11, "GOALS", 0, 90, style_11, 1);
    helpers16 = GET_HELPER();
    if (*(unsigned short *)&pause_menu->selection == 4) {
      style_12 = 13;
      drawer_12 = helpers16->GetAppInstance()->game->text;
    } else {
      drawer_12 = helpers16->GetAppInstance()->game->text;
      style_12 = 14;
    }
    TextDrawer_DrawText(drawer_12, "MESSAGES", 0, 110, style_12, 1);
    helpers17 = GET_HELPER();
    if (*(unsigned short *)&pause_menu->selection == 5) {
      style_13 = 13;
      drawer_13 = helpers17->GetAppInstance()->game->text;
    } else {
      drawer_13 = helpers17->GetAppInstance()->game->text;
      style_13 = 14;
    }
    TextDrawer_DrawText(drawer_13, "HELP", 0, 130, style_13, 1);
    low_selection = pause_menu->selection;
    if (GetApp()->game->level_number < 7) {
      get_app_5 = GET_HELPER()->GetAppInstance;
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
      get_app_6 = GET_HELPER()->GetAppInstance;
      if (low_selection == 6) {
        app12 = get_app_6();
        drawer_14 = app12->game->text;
        style_14 = 13;
      } else {
        TextDrawer_SetColour(get_app_6()->game->text, 0, 255, 0, 0);
        app13 = GetApp();
        drawer_14 = app13->game->text;
        style_14 = 14;
      }
    }
    TextDrawer_DrawText(drawer_14, "SAVE", 0, 150, style_14, 1);
    helpers18 = GET_HELPER();
    if (*(unsigned short *)&pause_menu->selection == 7) {
      style_15 = 13;
      drawer_15 = helpers18->GetAppInstance()->game->text;
    } else {
      drawer_15 = helpers18->GetAppInstance()->game->text;
      style_15 = 14;
    }
    TextDrawer_DrawText(drawer_15, "LOAD", 0, 170, style_15, 1);
    helpers19 = GET_HELPER();
    if (*(unsigned short *)&pause_menu->selection == 8) {
      style_16 = 13;
      drawer_16 = helpers19->GetAppInstance()->game->text;
    } else {
      drawer_16 = helpers19->GetAppInstance()->game->text;
      style_16 = 14;
    }
    TextDrawer_DrawText(drawer_16, "OPTIONS", 0, 190, style_16, 1);
    low_auto_lock = pause_menu->is_auto_lock_on;
    if (*(unsigned short *)&pause_menu->selection == 9) {
      get_app_7 = GET_HELPER()->GetAppInstance;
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
      get_app_8 = GET_HELPER()->GetAppInstance;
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
    TextDrawer_DrawText(drawer_17, label_2, 0, 210, style_17, 1);
    helpers20 = GET_HELPER();
    if (*(unsigned short *)&pause_menu->selection == 10) {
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
  TextDrawer_DrawText(last_drawer, last_label, 0, 230, last_style, 1);
  if (save_file != 0) {
    app14 = GetApp();
    VCALL(app14->game->engine->files, FILE_CLOSE)(app14->game->engine->files, save_file);
  }
  amount_data = amount;
  result = 1;
  FREE(amount_data);
  return result;
}

int PauseMenu_DrawMap(PauseMenu *pause_menu) {
  int strip_y;
  App *app;
  App *app2;

  Sprite_Render((Quad *)pause_menu->map_background, 0);
  MapScreen_Render(pause_menu->frame);
  strip_y = 42;
  do {
    Sprite_SetPosition((Quad *)pause_menu->map_popup, 0, strip_y * 0x10000);
    pause_menu->map_popup[46] = 1;
    AT(unsigned char, pause_menu->map_popup, 188) = 1;
    Sprite_Render((Quad *)pause_menu->map_popup, 0);
    strip_y += 6;
  } while (strip_y <= 276);
  if (pause_menu->button_icons != NULL) {
    Sprite_SetTextureRect((Quad *)pause_menu->button_icons, 0x10000, 0xf30000, 0xf0000, 0x1000000);
    app = GetApp();
    Sprite_SetPosition((Quad *)pause_menu->button_icons, 0x6b0000,
                       (VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer) >> 1) - 138 << 16);
    Sprite_Render((Quad *)pause_menu->button_icons, 0);
    Sprite_SetTextureRect((Quad *)pause_menu->button_icons, 0x2f0000, 0xf30000, 0x3d0000, 0x1000000);
    app2 = GetApp();
    Sprite_SetPosition((Quad *)pause_menu->button_icons, 0xde0000,
                       (VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer) >> 1) - 138 << 16);
    Sprite_Render((Quad *)pause_menu->button_icons, 0);
  }
  return 0;
}

int PauseMenu_DrawMapLegend(PauseMenu *pause_menu) {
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
  VCALL(app->game->level->fade_quad, QUAD_RENDER)(app->game->level->fade_quad);
  Sprite_SetTextureRect((Quad *)pause_menu->legend_icons, 0xda0000, 0x20000, 0xfc0000, 0x240000);
  Sprite_SetPosition((Quad *)pause_menu->legend_icons, 0x140000, 0x500000);
  Sprite_Render((Quad *)pause_menu->legend_icons, 0);
  Sprite_SetTextureRect((Quad *)pause_menu->legend_icons, 0xda0000, 0x260000, 0xfc0000, 0x490000);
  Sprite_SetPosition((Quad *)pause_menu->legend_icons, 0x140000, 0x780000);
  Sprite_Render((Quad *)pause_menu->legend_icons, 0);
  Sprite_SetTextureRect((Quad *)pause_menu->legend_icons, 0xdb0000, 0x4a0000, 0xfd0000, 0x6c0000);
  Sprite_SetPosition((Quad *)pause_menu->legend_icons, 0x140000, 0xa00000);
  Sprite_Render((Quad *)pause_menu->legend_icons, 0);
  Sprite_SetTextureRect((Quad *)pause_menu->legend_icons, 0xd80000, 0x6c0000, 0xfa0000, 0x8e0000);
  Sprite_SetPosition((Quad *)pause_menu->legend_icons, 0x140000, 0xc80000);
  Sprite_Render((Quad *)pause_menu->legend_icons, 0);
  Sprite_SetTextureRect((Quad *)pause_menu->legend_icons, 0xd80000, 0x8b0000, 0xfa0000, 0xad0000);
  Sprite_SetPosition((Quad *)pause_menu->legend_icons, 0x140000, 0xeb0000);
  Sprite_Render((Quad *)pause_menu->legend_icons, 0);
  TextDrawer_DrawText(GetApp()->game->text, "LEGENDS", 40, 50, 14, 1);
  app2 = GetApp();
  height = VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer);
  app3 = GetApp();
  width = VCALL(app3->game->engine->renderer, RENDERER_GET_WIDTH)(app3->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Gatherer's Garden", width - 150, height - 205, 16, 0);
  app4 = GetApp();
  height_2 = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  app5 = GetApp();
  width_2 = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Bot Shutdown Panel", width_2 - 150, height_2 - 165, 16, 0);
  app6 = GetApp();
  height_3 = VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer);
  app7 = GetApp();
  width_3 = VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Gene Bank", width_3 - 150, height_3 - 125, 16, 0);
  app8 = GetApp();
  height_4 = VCALL(app8->game->engine->renderer, RENDERER_GET_HEIGHT)(app8->game->engine->renderer);
  app9 = GetApp();
  width_4 = VCALL(app9->game->engine->renderer, RENDERER_GET_WIDTH)(app9->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Vending Machine", width_4 - 150, height_4 - 85, 16, 0);
  app10 = GetApp();
  height_5 = VCALL(app10->game->engine->renderer, RENDERER_GET_HEIGHT)(app10->game->engine->renderer);
  app11 = GetApp();
  width_5 = VCALL(app11->game->engine->renderer, RENDERER_GET_WIDTH)(app11->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Current Goal", width_5 - 150, height_5 - 45, 16, 0);
  app12 = GetApp();
  height_6 = VCALL(app12->game->engine->renderer, RENDERER_GET_HEIGHT)(app12->game->engine->renderer);
  app13 = GetApp();
  width_6 = VCALL(app13->game->engine->renderer, RENDERER_GET_WIDTH)(app13->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "BACK (RSK)", width_6 - 75, height_6 - 12, 10, 0);
  return 1;
}

int PauseMenu_DrawMessagesIndex(PauseMenu *pause_menu) {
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
  Sprite_SetSize(pause_menu->frame->top_banner, 0, 0,
                 VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer) * 0x10000,
                 0x2a0000);
  pause_menu->frame->top_banner->is_blended = 1;
  pause_menu->frame->top_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->top_banner, 0);
  app2 = GetApp();
  Sprite_SetSize(pause_menu->frame->bottom_banner, 0, 0,
                 VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) * 0x10000,
                 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(pause_menu->frame->bottom_banner, 0,
                     (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) - 22)
                         << 16);
  pause_menu->frame->bottom_banner->is_blended = 1;
  pause_menu->frame->bottom_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->bottom_banner, 0);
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
  Quad_SetCorners(pause_menu->frame->shade, &corner_a, &corner_b, &corner_c, &corner_d);
  Quad_SetColour(pause_menu->frame->shade, 1, 1, 1, 1);
  VCALL(pause_menu->frame->shade, QUAD_RENDER)(pause_menu->frame->shade);
  Sprite_Render((Quad *)pause_menu->radio_icon, 0);
  app4 = GetApp();
  height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  app5 = GetApp();
  width = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "CLOSE (RSK)", width - 75, height - 12, 10, 0);
  app6 = GetApp();
  height_2 = VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer);
  app7 = GetApp();
  width_2 = VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "SELECT", (width_2 >> 1) - 110, height_2 - 12, 10, 1);
  PauseMenu_DrawRowBars(pause_menu, 2);
  Sprite_SetTextureRect((Quad *)pause_menu->highlight_bar, 0, 0xdc0000, 0x1000000, 0xed0000);
  Sprite_SetPosition((Quad *)pause_menu->highlight_bar, 0x80000,
                     (19 * *(unsigned short *)&pause_menu->selection + 46) << 16);
  Sprite_Render((Quad *)pause_menu->highlight_bar, 0);
  app8 = GetApp();
  width_3 = VCALL(app8->game->engine->renderer, RENDERER_GET_WIDTH)(app8->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "RADIO MESSAGES", (width_3 >> 1) - 20, 68, 2, 1);
  app9 = GetApp();
  width_4 = VCALL(app9->game->engine->renderer, RENDERER_GET_WIDTH)(app9->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "AUDIO DIARIES", (width_4 >> 1) - 20, 87, 2, 1);
  return 1;
}

int PauseMenu_DrawNotes(PauseMenu *pause_menu) {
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
  Sprite_SetSize(pause_menu->frame->top_banner, 0, 0,
                 VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer) * 0x10000,
                 0x2a0000);
  pause_menu->frame->top_banner->is_blended = 1;
  pause_menu->frame->top_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->top_banner, 0);
  app2 = GetApp();
  Sprite_SetSize(pause_menu->frame->bottom_banner, 0, 0,
                 VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) * 0x10000,
                 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(pause_menu->frame->bottom_banner, 0,
                     (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) - 22)
                         << 16);
  pause_menu->frame->bottom_banner->is_blended = 1;
  pause_menu->frame->bottom_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->bottom_banner, 0);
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
  Quad_SetCorners(pause_menu->frame->shade, &corner_a, &corner_b, &corner_c, &corner_d);
  Quad_SetColour(pause_menu->frame->shade, 1, 1, 1, 1);
  VCALL(pause_menu->frame->shade, QUAD_RENDER)(pause_menu->frame->shade);
  Sprite_Render((Quad *)pause_menu->radio_icon, 0);
  app4 = GetApp();
  height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  app5 = GetApp();
  width = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "CLOSE (RSK)", width - 75, height - 12, 10, 0);
  if (pause_menu->is_note_open == 0) {
    app6 = GetApp();
    height_2 = VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer);
    app7 = GetApp();
    width_2 = VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "SELECT", (width_2 >> 1) - 110, height_2 - 12, 10, 1);
    PauseMenu_DrawRowBars(pause_menu, pause_menu->entry_count);
  }
  switch (pause_menu->selection) {
  default:
  next_step:;
    if (pause_menu->is_note_open != 0) {
      break;
    }
  next_step_2:;
    Sprite_SetTextureRect((Quad *)pause_menu->highlight_bar, 0, 0xdc0000, 0x1000000, 0xed0000);
    Sprite_SetPosition((Quad *)pause_menu->highlight_bar, 0x80000,
                       (19 * *(unsigned short *)&pause_menu->selection + 46) << 16);
    Sprite_Render((Quad *)pause_menu->highlight_bar, 0);
    if (pause_menu->is_note_open != 0) {
      break;
    }
    row = 1;
    do {
      TextDrawer_DrawText(GetApp()->game->text, (char *)((int)pause_menu + 105 * row * 16 + 90), 0, 19 * row + 49, 2,
                          1);
      row = (short)(row + 1);
    } while (row < 6);
    break;
  case 1:
    if (pause_menu->is_note_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
      goto next_step;
    }
    goto next_step_2;
  case 2:
    if (pause_menu->is_note_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
      goto next_step;
    }
    goto next_step_2;
  case 3:
    if (pause_menu->is_note_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
      goto next_step;
    }
    goto next_step_2;
  case 4:
    if (pause_menu->is_note_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
      goto next_step;
    }
    goto next_step_2;
  case 5:
    if (pause_menu->is_note_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
    } else {
      goto next_step_2;
    }
  case 0:
    goto next_step;
  }
  return 0;
}

int PauseMenu_DrawOptions(PauseMenu *pause_menu) {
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

  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app = GetApp();
  height_a = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
  app2 = GetApp();
  title_x = (VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) >> 1) + 125;
  TextDrawer_DrawText(GetApp()->game->text, "OPTIONS", title_x, height_a - 250, 14, 1);
  app3 = GetApp();
  height = VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer);
  app4 = GetApp();
  width = VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "VOLUME", ((int)(width + (width >> 31)) >> 1) - 70,
                      (int)(height + (height >> 31)) >> 1, 14, 0);
  app5 = GetApp();
  height_2 = VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer);
  controls_y = ((int)(height_2 + (height_2 >> 31)) >> 1) + 25;
  app6 = GetApp();
  width_2 = VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "VIEW CONTROLS", ((int)(width_2 + (width_2 >> 31)) >> 1) - 70, controls_y,
                      14, 0);
  switch (pause_menu->option_selection) {
  case 1:
    app7 = GetApp();
    height_3 = VCALL(app7->game->engine->renderer, RENDERER_GET_HEIGHT)(app7->game->engine->renderer);
    selected_y = ((int)(height_3 + (height_3 >> 31)) >> 1) + 25;
    app8 = GetApp();
    width_3 = VCALL(app8->game->engine->renderer, RENDERER_GET_WIDTH)(app8->game->engine->renderer);
    selected_x = ((int)(width_3 + (width_3 >> 31)) >> 1) - 70;
    drawer = GetApp()->game->text;
    selected_label = "VIEW CONTROLS";
    TextDrawer_DrawText(drawer, selected_label, selected_x, selected_y, 13, 0);
    break;
  case 0:
    app9 = GetApp();
    height_4 = VCALL(app9->game->engine->renderer, RENDERER_GET_HEIGHT)(app9->game->engine->renderer);
    selected_y = (int)(height_4 + (height_4 >> 31)) >> 1;
    app10 = GetApp();
    width_4 = VCALL(app10->game->engine->renderer, RENDERER_GET_WIDTH)(app10->game->engine->renderer);
    selected_x = ((int)(width_4 + (width_4 >> 31)) >> 1) - 70;
    drawer = GetApp()->game->text;
    selected_label = "VOLUME";
    TextDrawer_DrawText(drawer, selected_label, selected_x, selected_y, 13, 0);
    break;
  }
  Sprite_SetSize((Quad *)pause_menu->slider_sprite, 0, 0, 0x710000, 0x30000);
  Sprite_SetTextureRect((Quad *)pause_menu->slider_sprite, 0x350000, 0xd60000, 0xa60000, 0xd90000);
  app11 = GetApp();
  height_5 = VCALL(app11->game->engine->renderer, RENDERER_GET_HEIGHT)(app11->game->engine->renderer);
  app12 = GetApp();
  width_5 = VCALL(app12->game->engine->renderer, RENDERER_GET_WIDTH)(app12->game->engine->renderer);
  Sprite_SetPosition((Quad *)pause_menu->slider_sprite, ((int)(width_5 + (width_5 >> 31)) >> 1) - 10 << 16,
                     ((int)(height_5 + (height_5 >> 31)) >> 1) + 3 << 16);
  Sprite_Render((Quad *)pause_menu->slider_sprite, 0);
  Sprite_SetSize((Quad *)pause_menu->slider_sprite, 0, 0, 0xe0000, 0xe0000);
  Sprite_SetTextureRect((Quad *)pause_menu->slider_sprite, 0x240000, 0x680000, 0x320000, 0x760000);
  app13 = GetApp();
  height_6 = VCALL(app13->game->engine->renderer, RENDERER_GET_HEIGHT)(app13->game->engine->renderer);
  app14 = GetApp();
  width_6 = VCALL(app14->game->engine->renderer, RENDERER_GET_WIDTH)(app14->game->engine->renderer);
  Sprite_SetPosition((Quad *)pause_menu->slider_sprite,
                     (*(unsigned short *)&pause_menu->volume_level * 20 + ((int)(width_6 + (width_6 >> 31)) >> 1) - 10)
                         << 16,
                     ((int)(height_6 + (height_6 >> 31)) >> 1) * 0x10000);
  Sprite_Render((Quad *)pause_menu->slider_sprite, 0);
  return 1;
}

int PauseMenu_DrawOverwriteConfirm(PauseMenu *pause_menu) {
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

  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app = GetApp();
  title_height = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "OVERWRITE EXISTING FILE\?", 0, title_height >> 1, 14, 1);
  helpers = GET_HELPER();
  if (*(unsigned short *)&pause_menu->selection == 1) {
    app2 = helpers->GetAppInstance();
    yes_y = (VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer) >> 1) + 15;
    app3 = GetApp();
    yes_x = VCALL(app3->game->engine->renderer, RENDERER_GET_WIDTH)(app3->game->engine->renderer) >> 1;
    yes_style = 13;
    yes_drawer = GetApp()->game->text;
  } else {
    app4 = helpers->GetAppInstance();
    yes_y = (VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer) >> 1) + 15;
    app5 = GetApp();
    yes_x = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer) >> 1;
    yes_drawer = GetApp()->game->text;
    yes_style = 14;
  }
  TextDrawer_DrawText(yes_drawer, "YES", yes_x, yes_y, yes_style, 1);
  helpers2 = GET_HELPER();
  if (*(unsigned short *)&pause_menu->selection == 2) {
    app6 = helpers2->GetAppInstance();
    no_y = (VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer) >> 1) + 30;
    app7 = GetApp();
    no_x = VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer) >> 1;
    no_style = 13;
    no_drawer = GetApp()->game->text;
  } else {
    app8 = helpers2->GetAppInstance();
    no_y = (VCALL(app8->game->engine->renderer, RENDERER_GET_HEIGHT)(app8->game->engine->renderer) >> 1) + 30;
    app9 = GetApp();
    no_x = VCALL(app9->game->engine->renderer, RENDERER_GET_WIDTH)(app9->game->engine->renderer) >> 1;
    no_drawer = GetApp()->game->text;
    no_style = 14;
  }
  TextDrawer_DrawText(no_drawer, "NO", no_x, no_y, no_style, 1);
  return 1;
}

int PauseMenu_DrawPhotograph(PauseMenu *pause_menu) {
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
  screen_height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
  app2 = GetApp();
  Sprite_SetSize((Quad *)pause_menu->sister_sprite, 0, 0,
                 (VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer) >> 3) * 0x10000,
                 (screen_height >> 3) * 0x10000);
  Sprite_SetTextureRect((Quad *)pause_menu->sister_sprite, 0, 0xc00000, 0x400000, 0x1000000);
  app3 = GetApp();
  Sprite_SetPosition((Quad *)pause_menu->sister_sprite, 0x50000,
                     (VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer) - 90) << 16);
  pause_menu->sister_sprite->unknown_bc = 1;
  pause_menu->sister_sprite->unknown_b8 = 1;
  app4 = GetApp();
  view_height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  Quad_SetTranslation(GetApp()->game->level->hud->dialogue_panel, 0x280000, (view_height - 87) << 16, 0);
  app5 = GetApp();
  VCALL(app5->game->level->hud->dialogue_panel, QUAD_RENDER)(app5->game->level->hud->dialogue_panel);
  SPRINTF(caption, "Photograph #%d", GetApp()->game->level->difficulty_step);
  Sprite_Render((Quad *)pause_menu->sister_sprite, 0);
  app6 = GetApp();
  name_height = VCALL(app6->game->renderer, RENDERER_GET_HEIGHT)(app6->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Special Nitro Splicer", 45, name_height - 83, 10, 0);
  app7 = GetApp();
  caption_height = VCALL(app7->game->renderer, RENDERER_GET_HEIGHT)(app7->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, caption, 45, caption_height - 70, 10, 0);
  return 1;
}

int PauseMenu_DrawRadioMessageText(PauseMenu *pause_menu) {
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
  Sprite_SetSize(pause_menu->frame->top_banner, 0, 0,
                 VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer) * 0x10000,
                 0x2a0000);
  pause_menu->frame->top_banner->is_blended = 1;
  pause_menu->frame->top_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->top_banner, 0);
  app2 = GetApp();
  Sprite_SetSize(pause_menu->frame->bottom_banner, 0, 0,
                 VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) * 0x10000,
                 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(pause_menu->frame->bottom_banner, 0,
                     (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) - 22)
                         << 16);
  pause_menu->frame->bottom_banner->is_blended = 1;
  pause_menu->frame->bottom_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->bottom_banner, 0);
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
  Quad_SetCorners(pause_menu->frame->shade, &corner_a, &corner_b, &corner_c, &corner_d);
  Quad_SetColour(pause_menu->frame->shade, 1, 1, 1, 1);
  VCALL(pause_menu->frame->shade, QUAD_RENDER)(pause_menu->frame->shade);
  Sprite_Render((Quad *)pause_menu->radio_icon, 0);
  app4 = GetApp();
  height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  app5 = GetApp();
  width = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "CLOSE (RSK)", width - 75, height - 12, 10, 0);
  TextDrawer_DrawScrollingText(GetApp()->game->text, 25, 50, 16, 0, 13);
  return 0;
}

int PauseMenu_DrawRadioMessages(PauseMenu *pause_menu) {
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
  Sprite_SetSize(pause_menu->frame->top_banner, 0, 0,
                 VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer) * 0x10000,
                 0x2a0000);
  pause_menu->frame->top_banner->is_blended = 1;
  pause_menu->frame->top_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->top_banner, 0);
  app2 = GetApp();
  Sprite_SetSize(pause_menu->frame->bottom_banner, 0, 0,
                 VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) * 0x10000,
                 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(pause_menu->frame->bottom_banner, 0,
                     (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) - 22)
                         << 16);
  pause_menu->frame->bottom_banner->is_blended = 1;
  pause_menu->frame->bottom_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->bottom_banner, 0);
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
  Quad_SetCorners(pause_menu->frame->shade, &corner_a, &corner_b, &corner_c, &corner_d);
  Quad_SetColour(pause_menu->frame->shade, 1, 1, 1, 1);
  VCALL(pause_menu->frame->shade, QUAD_RENDER)(pause_menu->frame->shade);
  Sprite_Render((Quad *)pause_menu->radio_icon, 0);
  app4 = GetApp();
  height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  app5 = GetApp();
  width = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "CLOSE (RSK)", width - 75, height - 12, 10, 0);
  if (GetApp()->game->radio_message_count > 8 && pause_menu->selection <= 8) {
    Sprite_SetTextureRect((Quad *)pause_menu->button_icons, 0x200000, 0xf20000, 0x2d0000, 0x1010000);
    app6 = GetApp();
    arrow_y = (char *)((VCALL(app6->game->renderer, RENDERER_GET_HEIGHT)(app6->game->renderer) - 65) << 16);
    app7 = GetApp();
    width_2 = VCALL(app7->game->renderer, RENDERER_GET_WIDTH)(app7->game->renderer);
    Sprite_SetPosition((Quad *)pause_menu->button_icons, (width_2 >> 1) * 0x10000, (int)arrow_y);
    Sprite_Render((Quad *)pause_menu->button_icons, 0);
  work_out_row:;
    if (pause_menu->selection > 8) {
      row = (short)(pause_menu->selection -
                    ((int)(pause_menu->selection + ((unsigned int)(pause_menu->selection >> 31) >> 29)) >> 3) * 8);
      if (row == 0) {
        row = 8;
      }
    } else {
    use_selection_as_row:;
      row = pause_menu->selection;
    }
  } else {
    if (GetApp()->game->radio_message_count > 8) {
      if (pause_menu->selection > 8) {
        Sprite_SetTextureRect((Quad *)pause_menu->button_icons, 0x110000, 0xf20000, 0x1e0000, 0x1010000);
        app8 = GetApp();
        arrow_y = (char *)((VCALL(app8->game->renderer, RENDERER_GET_HEIGHT)(app8->game->renderer) >> 1) - 105 << 16);
        app9 = GetApp();
        width_2 = VCALL(app9->game->renderer, RENDERER_GET_WIDTH)(app9->game->renderer);
        Sprite_SetPosition((Quad *)pause_menu->button_icons, (width_2 >> 1) * 0x10000, (int)arrow_y);
        Sprite_Render((Quad *)pause_menu->button_icons, 0);
      } else {
        goto use_selection_as_row;
      }
    }
    goto work_out_row;
  }
  if ((unsigned int)(pause_menu->selection - 9) <= 7) {
    half = 1;
    row_count = (short)(*(unsigned short *)&GetApp()->game->radio_message_count - 8);
  } else {
    if (pause_menu->selection > 16) {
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
  PauseMenu_DrawRowBars(pause_menu, row_count);
  row_spacing = 19;
  helpers = GET_HELPER();
  if (*(unsigned short *)&GetApp()->game->radio_message_count != 0) {
    app10 = helpers->GetAppInstance();
    height_2 = VCALL(app10->game->engine->renderer, RENDERER_GET_HEIGHT)(app10->game->engine->renderer);
    app11 = GetApp();
    width_3 = VCALL(app11->game->engine->renderer, RENDERER_GET_WIDTH)(app11->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "SELECT", (width_3 >> 1) - 110, height_2 - 12, 10, 1);
    Sprite_SetTextureRect((Quad *)pause_menu->highlight_bar, 0, 0xdc0000, 0x1000000, 0xed0000);
    Sprite_SetPosition((Quad *)pause_menu->highlight_bar, 0x80000, (row_spacing * row + 46) << 16);
    Sprite_Render((Quad *)pause_menu->highlight_bar, 0);
  } else {
    app12 = helpers->GetAppInstance();
    empty_height = VCALL(app12->game->engine->renderer, RENDERER_GET_HEIGHT)(app12->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "No Radio Messages Available", 0,
                        (int)(empty_height + (empty_height >> 31)) >> 1, 16, 1);
  }
  list_index = 1;
  do {
    message_number = list_index + half * 8;
    if (GetApp()->game->radio_message_count < message_number) {
      break;
    }
    app13 = GetApp();
    title_height = VCALL(app13->game->engine->renderer, RENDERER_GET_HEIGHT)(app13->game->engine->renderer);
    row_offset = 19 * list_index;
    order_slot = (PauseMenu *)((int)pause_menu + message_number * 2);
    TextDrawer_DrawText(GetApp()->game->text,
                        (char *)((int)pause_menu + 415 * order_slot->radio_message_order * 2 + 33816), 30,
                        row_offset + ((int)(title_height + (title_height >> 31)) >> 1) - 100, 2, 0);
    app14 = GetApp();
    sender_height = VCALL(app14->game->engine->renderer, RENDERER_GET_HEIGHT)(app14->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text,
                        (char *)((int)pause_menu + 415 * order_slot->radio_message_order * 2 + 34591), 108,
                        row_offset + ((int)(sender_height + (sender_height >> 31)) >> 1) - 100, 2, 0);
    list_index++;
  } while (list_index <= 8);
  return 0;
}

void PauseMenu_DrawRowBars(PauseMenu *pause_menu, int row_count) {
  int i;

  Sprite_SetTextureRect((Quad *)pause_menu->highlight_bar, 0, 0xee0000, 0x1000000, 0xff0000);
  for (i = 0; i < row_count; i = (short)(i + 1)) {
    Sprite_SetPosition((Quad *)pause_menu->highlight_bar, 0x80000, (19 * i + 65) << 16);
    Sprite_Render((Quad *)pause_menu->highlight_bar, 0);
  }
}

int PauseMenu_DrawSaveBeforeExitConfirm(PauseMenu *pause_menu) {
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

  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app = GetApp();
  title_height = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "SAVE YOUR CURRENT GAME BEFORE EXITING\?", 0, title_height >> 1, 14, 1);
  helpers = GET_HELPER();
  if (*(unsigned short *)&pause_menu->selection == 1) {
    app2 = helpers->GetAppInstance();
    yes_y = (VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer) >> 1) + 15;
    app3 = GetApp();
    yes_x = VCALL(app3->game->engine->renderer, RENDERER_GET_WIDTH)(app3->game->engine->renderer) >> 1;
    yes_style = 13;
    yes_drawer = GetApp()->game->text;
  } else {
    app4 = helpers->GetAppInstance();
    yes_y = (VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer) >> 1) + 15;
    app5 = GetApp();
    yes_x = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer) >> 1;
    yes_drawer = GetApp()->game->text;
    yes_style = 14;
  }
  TextDrawer_DrawText(yes_drawer, "YES", yes_x, yes_y, yes_style, 1);
  helpers2 = GET_HELPER();
  if (*(unsigned short *)&pause_menu->selection == 2) {
    app6 = helpers2->GetAppInstance();
    no_y = (VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer) >> 1) + 30;
    app7 = GetApp();
    no_x = VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer) >> 1;
    no_style = 13;
    no_drawer = GetApp()->game->text;
  } else {
    app8 = helpers2->GetAppInstance();
    no_y = (VCALL(app8->game->engine->renderer, RENDERER_GET_HEIGHT)(app8->game->engine->renderer) >> 1) + 30;
    app9 = GetApp();
    no_x = VCALL(app9->game->engine->renderer, RENDERER_GET_WIDTH)(app9->game->engine->renderer) >> 1;
    no_drawer = GetApp()->game->text;
    no_style = 14;
  }
  TextDrawer_DrawText(no_drawer, "NO", no_x, no_y, no_style, 1);
  return 1;
}

int PauseMenu_DrawSaveBeforeMenuConfirm(PauseMenu *pause_menu) {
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

  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app = GetApp();
  title_height = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "SAVE YOUR CURRENT GAME", 0, (title_height >> 1) - 15, 14, 1);
  app2 = GetApp();
  question_height = VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "BEFORE EXITING\?", 0, question_height >> 1, 14, 1);
  helpers = GET_HELPER();
  if (*(unsigned short *)&pause_menu->selection == 1) {
    app3 = helpers->GetAppInstance();
    yes_y = (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) >> 1) + 15;
    app4 = GetApp();
    yes_x = VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer) >> 1;
    yes_style = 13;
    yes_drawer = GetApp()->game->text;
  } else {
    app5 = helpers->GetAppInstance();
    yes_y = (VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer) >> 1) + 15;
    app6 = GetApp();
    yes_x = VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer) >> 1;
    yes_drawer = GetApp()->game->text;
    yes_style = 14;
  }
  TextDrawer_DrawText(yes_drawer, "YES", yes_x, yes_y, yes_style, 1);
  helpers2 = GET_HELPER();
  if (*(unsigned short *)&pause_menu->selection == 2) {
    app7 = helpers2->GetAppInstance();
    no_y = (VCALL(app7->game->engine->renderer, RENDERER_GET_HEIGHT)(app7->game->engine->renderer) >> 1) + 30;
    app8 = GetApp();
    no_x = VCALL(app8->game->engine->renderer, RENDERER_GET_WIDTH)(app8->game->engine->renderer) >> 1;
    no_style = 13;
    no_drawer = GetApp()->game->text;
  } else {
    app9 = helpers2->GetAppInstance();
    no_y = (VCALL(app9->game->engine->renderer, RENDERER_GET_HEIGHT)(app9->game->engine->renderer) >> 1) + 30;
    app10 = GetApp();
    no_x = VCALL(app10->game->engine->renderer, RENDERER_GET_WIDTH)(app10->game->engine->renderer) >> 1;
    no_drawer = GetApp()->game->text;
    no_style = 14;
  }
  TextDrawer_DrawText(no_drawer, "NO", no_x, no_y, no_style, 1);
  return 1;
}

// Shows the saving message with growing dots, then says the game was saved.
int PauseMenu_DrawSaving(PauseMenu *pause_menu) {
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

  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  if (pause_menu->is_save_suspended != 0) {
    app = GetApp();
    height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "RESUME", 0, height >> 1, 13, 1);
    return 0;
  }
  if (pause_menu->save_timer >= 50) {
    app2 = GetApp();
    height_2 = VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "You've successfully saved your file!", 0, height_2 >> 1, 14, 1);
    app3 = GetApp();
    height_3 = VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer);
    app4 = GetApp();
    column_x = (VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer) >> 1) + 125;
    TextDrawer_DrawText(GetApp()->game->text, "Press OK", column_x, height_3 - 20, 10, 1);
    if (pause_menu->save_timer >= 50) {
      goto finished;
    }
  }
  app5 = GetApp();
  height_4 = VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer);
  app6 = GetApp();
  column_x_2 = (VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer) >> 1) + 125;
  TextDrawer_DrawText(GetApp()->game->text, "[ Do not press the End key", column_x_2, height_4 - 80, 10, 1);
  app7 = GetApp();
  height_5 = VCALL(app7->game->engine->renderer, RENDERER_GET_HEIGHT)(app7->game->engine->renderer);
  app8 = GetApp();
  column_x_3 = (VCALL(app8->game->engine->renderer, RENDERER_GET_WIDTH)(app8->game->engine->renderer) >> 1) + 125;
  TextDrawer_DrawText(GetApp()->game->text, "or switch off the phone. ]", column_x_3, height_5 - 65, 10, 1);
  app9 = GetApp();
  height_6 = VCALL(app9->game->engine->renderer, RENDERER_GET_HEIGHT)(app9->game->engine->renderer);
  app10 = GetApp();
  width = VCALL(app10->game->engine->renderer, RENDERER_GET_WIDTH)(app10->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "SAVING", (width >> 1) - 30, height_6 >> 1, 14, 0);
  save_time = pause_menu->save_timer;
  if (save_time > 5 && save_time <= 15) {
    app11 = GetApp();
    text_y = VCALL(app11->game->engine->renderer, RENDERER_GET_HEIGHT)(app11->game->engine->renderer) >> 1;
    app12 = GetApp();
    text_x = (VCALL(app12->game->engine->renderer, RENDERER_GET_WIDTH)(app12->game->engine->renderer) >> 1) - 30;
    drawer = GetApp()->game->text;
    dots_text = "SAVING .";
  } else if (save_time > 15 && save_time <= 25) {
    app13 = GetApp();
    text_y = VCALL(app13->game->engine->renderer, RENDERER_GET_HEIGHT)(app13->game->engine->renderer) >> 1;
    app14 = GetApp();
    text_x = (VCALL(app14->game->engine->renderer, RENDERER_GET_WIDTH)(app14->game->engine->renderer) >> 1) - 30;
    drawer = GetApp()->game->text;
    dots_text = "SAVING . .";
  } else if (save_time > 25 && save_time <= 35) {
    app15 = GetApp();
    text_y = VCALL(app15->game->engine->renderer, RENDERER_GET_HEIGHT)(app15->game->engine->renderer) >> 1;
    app16 = GetApp();
    text_x = (VCALL(app16->game->engine->renderer, RENDERER_GET_WIDTH)(app16->game->engine->renderer) >> 1) - 30;
    drawer = GetApp()->game->text;
    dots_text = "SAVING . . .";
  } else if (save_time > 35 && save_time <= 45) {
    app17 = GetApp();
    text_y = VCALL(app17->game->engine->renderer, RENDERER_GET_HEIGHT)(app17->game->engine->renderer) >> 1;
    app18 = GetApp();
    text_x = (VCALL(app18->game->engine->renderer, RENDERER_GET_WIDTH)(app18->game->engine->renderer) >> 1) - 30;
    drawer = GetApp()->game->text;
    dots_text = "SAVING . . . .";
  } else {
    if (save_time <= 45) {
      return 1;
    }
    app19 = GetApp();
    text_y = VCALL(app19->game->engine->renderer, RENDERER_GET_HEIGHT)(app19->game->engine->renderer) >> 1;
    app20 = GetApp();
    text_x = (VCALL(app20->game->engine->renderer, RENDERER_GET_WIDTH)(app20->game->engine->renderer) >> 1) - 30;
    drawer = GetApp()->game->text;
    dots_text = "SAVING . . . . .";
  }
  TextDrawer_DrawText(drawer, dots_text, text_x, text_y, 14, 0);
finished:;
  return 1;
}

int PauseMenu_DrawSecurityPages(PauseMenu *pause_menu) {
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
  Sprite_SetSize(pause_menu->frame->top_banner, 0, 0,
                 VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer) * 0x10000,
                 0x2a0000);
  pause_menu->frame->top_banner->is_blended = 1;
  pause_menu->frame->top_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->top_banner, 0);
  app2 = GetApp();
  Sprite_SetSize(pause_menu->frame->bottom_banner, 0, 0,
                 VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) * 0x10000,
                 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(pause_menu->frame->bottom_banner, 0,
                     (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) - 22)
                         << 16);
  pause_menu->frame->bottom_banner->is_blended = 1;
  pause_menu->frame->bottom_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->bottom_banner, 0);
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
  Quad_SetCorners(pause_menu->frame->shade, &corner_a, &corner_b, &corner_c, &corner_d);
  Quad_SetColour(pause_menu->frame->shade, 1, 1, 1, 1);
  VCALL(pause_menu->frame->shade, QUAD_RENDER)(pause_menu->frame->shade);
  Sprite_Render((Quad *)pause_menu->radio_icon, 0);
  app4 = GetApp();
  height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  app5 = GetApp();
  width = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "CLOSE (RSK)", width - 75, height - 12, 10, 0);
  if (pause_menu->is_security_entry_open == 0) {
    app6 = GetApp();
    height_2 = VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer);
    app7 = GetApp();
    width_2 = VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "SELECT", (width_2 >> 1) - 110, height_2 - 12, 10, 1);
    PauseMenu_DrawRowBars(pause_menu, pause_menu->entry_count);
  }
  switch (pause_menu->selection) {
  default:
  done:;
    if (pause_menu->is_security_entry_open != 0) {
      break;
    }
  draw_list:;
    Sprite_SetTextureRect((Quad *)pause_menu->highlight_bar, 0, 0xdc0000, 0x1000000, 0xed0000);
    Sprite_SetPosition((Quad *)pause_menu->highlight_bar, 0x80000,
                       (19 * *(unsigned short *)&pause_menu->selection + 46) << 16);
    Sprite_Render((Quad *)pause_menu->highlight_bar, 0);
    if (pause_menu->is_security_entry_open != 0) {
      break;
    }
    row = 1;
    do {
      TextDrawer_DrawText(GetApp()->game->text, (char *)((int)pause_menu + 105 * row * 16 + 90), 0, 19 * row + 49, 2,
                          1);
      row = (short)(row + 1);
    } while (row < 6);
    break;
  case 1:
    if (pause_menu->is_security_entry_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 2:
    if (pause_menu->is_security_entry_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 3:
    if (pause_menu->is_security_entry_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 4:
    if (pause_menu->is_security_entry_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 5:
    if (pause_menu->is_security_entry_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
    } else {
      goto draw_list;
    }
  case 0:
    goto done;
  }
  return 0;
}

int PauseMenu_DrawSnackPages(PauseMenu *pause_menu) {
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
  Sprite_SetSize(pause_menu->frame->top_banner, 0, 0,
                 VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer) * 0x10000,
                 0x2a0000);
  pause_menu->frame->top_banner->is_blended = 1;
  pause_menu->frame->top_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->top_banner, 0);
  app2 = GetApp();
  Sprite_SetSize(pause_menu->frame->bottom_banner, 0, 0,
                 VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) * 0x10000,
                 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(pause_menu->frame->bottom_banner, 0,
                     (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) - 22)
                         << 16);
  pause_menu->frame->bottom_banner->is_blended = 1;
  pause_menu->frame->bottom_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->bottom_banner, 0);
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
  Quad_SetCorners(pause_menu->frame->shade, &corner_a, &corner_b, &corner_c, &corner_d);
  Quad_SetColour(pause_menu->frame->shade, 1, 1, 1, 1);
  VCALL(pause_menu->frame->shade, QUAD_RENDER)(pause_menu->frame->shade);
  Sprite_Render((Quad *)pause_menu->radio_icon, 0);
  app4 = GetApp();
  height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  app5 = GetApp();
  width = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "CLOSE (RSK)", width - 75, height - 12, 10, 0);
  if (pause_menu->is_snack_entry_open == 0) {
    app6 = GetApp();
    height_2 = VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer);
    app7 = GetApp();
    width_2 = VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "SELECT", (width_2 >> 1) - 110, height_2 - 12, 10, 1);
    PauseMenu_DrawRowBars(pause_menu, pause_menu->entry_count);
  }
  switch (pause_menu->selection) {
  default:
  done:;
    if (pause_menu->is_snack_entry_open != 0) {
      break;
    }
  draw_list:;
    Sprite_SetTextureRect((Quad *)pause_menu->highlight_bar, 0, 0xdc0000, 0x1000000, 0xed0000);
    Sprite_SetPosition((Quad *)pause_menu->highlight_bar, 0x80000,
                       (19 * *(unsigned short *)&pause_menu->selection + 46) << 16);
    Sprite_Render((Quad *)pause_menu->highlight_bar, 0);
    if (pause_menu->is_snack_entry_open != 0) {
      break;
    }
    row = 1;
    do {
      TextDrawer_DrawText(GetApp()->game->text, (char *)((int)pause_menu + 105 * row * 16 + 90), 0, 19 * row + 49, 2,
                          1);
      row = (short)(row + 1);
    } while (row < 6);
    break;
  case 1:
    if (pause_menu->is_snack_entry_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 2:
    if (pause_menu->is_snack_entry_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 3:
    if (pause_menu->is_snack_entry_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 4:
    if (pause_menu->is_snack_entry_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 5:
    if (pause_menu->is_snack_entry_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
    } else {
      goto draw_list;
    }
  case 0:
    goto done;
  }
  return 0;
}

int PauseMenu_DrawSpecialAmmoHint(PauseMenu *pause_menu, int unused_value) {
  int name;
  Sprite2 *sprite;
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
    if (pause_menu->ammo_hint_box == NULL) {
      sprite = (Sprite2 *)Sprite_Create(NULL, GetApp()->game->engine);
      pause_menu->ammo_hint_box = (int *)sprite;
      String_CreateFromTextC((String *)&name, "vc_lil_sis_pipes.png", NULL);
      VCALL(sprite, QUAD_LOAD_TEXTURE)(sprite, &name, 1);
      name_data = name;
      FREE(name_data);
      Sprite_SetSize((Quad *)pause_menu->ammo_hint_box, 0, 0, 0xf90000, 0xad0000);
      Sprite_SetTextureRect((Quad *)pause_menu->ammo_hint_box, 0, 0, 0xf90000, 0xad0000);
      app = GetApp();
      Sprite_SetPosition((Quad *)pause_menu->ammo_hint_box, -327680,
                         ((VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer) - 157) >> 1) * 0x10000);
      pause_menu->ammo_hint_box[46] = 1;
      AT(unsigned char, pause_menu->ammo_hint_box, 188) = 1;
    }
    Sprite_Render((Quad *)pause_menu->ammo_hint_box, 0);
    app2 = GetApp();
    height_1 = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer);
    text_1 = GetApp()->game->text;
    name = 1;
    TextDrawer_DrawText(text_1, "You got SPECIAL AMMO!", 20, height_1 - 180, 10, name);
    app3 = GetApp();
    height_2 = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
    text_2 = GetApp()->game->text;
    TextDrawer_DrawText(text_2, "Press left key to CHANGE", 20, height_2 - 160, 10, name);
    app4 = GetApp();
    height_3 = VCALL(app4->game->renderer, RENDERER_GET_HEIGHT)(app4->game->renderer);
    text_3 = GetApp()->game->text;
    TextDrawer_DrawText(text_3, "AMMO type.", 20, height_3 - 145, 10, name);
    app5 = GetApp();
    height_4 = VCALL(app5->game->renderer, RENDERER_GET_HEIGHT)(app5->game->renderer);
    text_4 = GetApp()->game->text;
    TextDrawer_DrawText(text_4, "Pick the right ammo for the", 20, height_4 - 120, 10, name);
    app6 = GetApp();
    height_5 = VCALL(app6->game->renderer, RENDERER_GET_HEIGHT)(app6->game->renderer);
    text_5 = GetApp()->game->text;
    TextDrawer_DrawText(text_5, "right enemy!", 20, height_5 - 105, 10, name);
    app7 = GetApp();
    height_6 = VCALL(app7->game->renderer, RENDERER_GET_HEIGHT)(app7->game->renderer);
    text_6 = GetApp()->game->text;
    TextDrawer_DrawText(text_6, "Press OK", 20, height_6 - 20, 10, name);
  }
  return 1;
}

int PauseMenu_DrawWeaponPages(PauseMenu *pause_menu) {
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
  Sprite_SetSize(pause_menu->frame->top_banner, 0, 0,
                 VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer) * 0x10000,
                 0x2a0000);
  pause_menu->frame->top_banner->is_blended = 1;
  pause_menu->frame->top_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->top_banner, 0);
  app2 = GetApp();
  Sprite_SetSize(pause_menu->frame->bottom_banner, 0, 0,
                 VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) * 0x10000,
                 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(pause_menu->frame->bottom_banner, 0,
                     (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) - 22)
                         << 16);
  pause_menu->frame->bottom_banner->is_blended = 1;
  pause_menu->frame->bottom_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->bottom_banner, 0);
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
  Quad_SetCorners(pause_menu->frame->shade, &corner_a, &corner_b, &corner_c, &corner_d);
  Quad_SetColour(pause_menu->frame->shade, 1, 1, 1, 1);
  VCALL(pause_menu->frame->shade, QUAD_RENDER)(pause_menu->frame->shade);
  Sprite_Render((Quad *)pause_menu->radio_icon, 0);
  app4 = GetApp();
  height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  app5 = GetApp();
  width = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "CLOSE (RSK)", width - 75, height - 12, 10, 0);
  if (pause_menu->is_weapon_entry_open == 0) {
    app6 = GetApp();
    height_2 = VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer);
    app7 = GetApp();
    width_2 = VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "SELECT", (width_2 >> 1) - 110, height_2 - 12, 10, 1);
    PauseMenu_DrawRowBars(pause_menu, pause_menu->entry_count);
  }
  switch (pause_menu->selection) {
  default:
  done:;
    if (pause_menu->is_weapon_entry_open != 0) {
      break;
    }
  draw_list:;
    Sprite_SetTextureRect((Quad *)pause_menu->highlight_bar, 0, 0xdc0000, 0x1000000, 0xed0000);
    Sprite_SetPosition((Quad *)pause_menu->highlight_bar, 0x80000,
                       (19 * *(unsigned short *)&pause_menu->selection + 46) << 16);
    Sprite_Render((Quad *)pause_menu->highlight_bar, 0);
    if (pause_menu->is_weapon_entry_open != 0) {
      break;
    }
    row = 1;
    do {
      TextDrawer_DrawText(GetApp()->game->text, (char *)((int)pause_menu + 105 * row * 16 + 90), 0, 19 * row + 49, 2,
                          1);
      row = (short)(row + 1);
    } while (row < 6);
    break;
  case 1:
    if (pause_menu->is_weapon_entry_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 2:
    if (pause_menu->is_weapon_entry_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 3:
    if (pause_menu->is_weapon_entry_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 4:
    if (pause_menu->is_weapon_entry_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
      goto done;
    }
    goto draw_list;
  case 5:
    if (pause_menu->is_weapon_entry_open != 0) {
      app8 = GetApp();
      TextDrawer_DrawScrollingText(app8->game->text, 25, 50, 16, 0, 13);
    } else {
      goto draw_list;
    }
  case 0:
    goto done;
  }
  return 0;
}

int PauseMenu_DrawWorldPages(PauseMenu *pause_menu) {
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
  Sprite_SetSize(pause_menu->frame->top_banner, 0, 0,
                 VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer) * 0x10000,
                 0x2a0000);
  pause_menu->frame->top_banner->is_blended = 1;
  pause_menu->frame->top_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->top_banner, 0);
  app2 = GetApp();
  Sprite_SetSize(pause_menu->frame->bottom_banner, 0, 0,
                 VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) * 0x10000,
                 0xa0000);
  app3 = GetApp();
  Sprite_SetPosition(pause_menu->frame->bottom_banner, 0,
                     (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) - 22)
                         << 16);
  pause_menu->frame->bottom_banner->is_blended = 1;
  pause_menu->frame->bottom_banner->blend_mode = 1;
  Sprite_Render(pause_menu->frame->bottom_banner, 0);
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
  Quad_SetCorners(pause_menu->frame->shade, &corner_a, &corner_b, &corner_c, &corner_d);
  Quad_SetColour(pause_menu->frame->shade, 1, 1, 1, 1);
  VCALL(pause_menu->frame->shade, QUAD_RENDER)(pause_menu->frame->shade);
  Sprite_Render((Quad *)pause_menu->radio_icon, 0);
  app4 = GetApp();
  height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  app5 = GetApp();
  width = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "CLOSE (RSK)", width - 75, height - 12, 10, 0);
  switch (pause_menu->selection) {
  default:
  work_out_row:;
    if (pause_menu->selection > 8) {
    wrap_row:;
      row = (short)(pause_menu->selection -
                    ((int)(pause_menu->selection + ((unsigned int)(pause_menu->selection >> 31) >> 29)) >> 3) * 8);
      if (row == 0) {
        row = 8;
      }
    } else {
      row = pause_menu->selection;
    }
    break;
  case 1:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
      goto work_out_row;
    }
    row = pause_menu->selection;
    break;
  case 2:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
      goto work_out_row;
    }
    row = pause_menu->selection;
    break;
  case 3:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
      goto work_out_row;
    }
    row = pause_menu->selection;
    break;
  case 4:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
      goto work_out_row;
    }
    row = pause_menu->selection;
    break;
  case 5:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
      goto work_out_row;
    }
    row = pause_menu->selection;
    break;
  case 6:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
      goto work_out_row;
    }
    row = pause_menu->selection;
    break;
  case 7:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
      goto work_out_row;
    }
    row = pause_menu->selection;
    break;
  case 8:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
      goto work_out_row;
    }
    row = pause_menu->selection;
    break;
  case 9:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 10:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 11:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 12:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 13:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 14:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 15:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 16:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 17:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
      goto work_out_row;
    }
    goto wrap_row;
  case 18:
    if (pause_menu->is_world_entry_open != 0) {
      app6 = GetApp();
      TextDrawer_DrawScrollingText(app6->game->text, 25, 50, 16, 0, 13);
    } else {
      goto wrap_row;
    }
  case 0:
    goto work_out_row;
  }
  if ((unsigned int)(pause_menu->selection - 9) <= 7) {
    half = 1;
    if (pause_menu->is_world_entry_open == 0) {
      Sprite_SetTextureRect((Quad *)pause_menu->button_icons, 0x200000, 0xf20000, 0x2d0000, 0x1010000);
      app7 = GetApp();
      screen_height = VCALL(app7->game->renderer, RENDERER_GET_HEIGHT)(app7->game->renderer);
      app8 = GetApp();
      Sprite_SetPosition((Quad *)pause_menu->button_icons,
                         (VCALL(app8->game->renderer, RENDERER_GET_WIDTH)(app8->game->renderer) >> 1) * 0x10000,
                         (screen_height - 65) << 16);
      Sprite_Render((Quad *)pause_menu->button_icons, 0);
      Sprite_SetTextureRect((Quad *)pause_menu->button_icons, 0x110000, 0xf20000, 0x1e0000, 0x1010000);
      app9 = GetApp();
      arrow_y = (char *)((VCALL(app9->game->renderer, RENDERER_GET_HEIGHT)(app9->game->renderer) >> 1) - 105 << 16);
      app10 = GetApp();
      arrow_width = VCALL(app10->game->renderer, RENDERER_GET_WIDTH)(app10->game->renderer);
    draw_arrow:;
      Sprite_SetPosition((Quad *)pause_menu->button_icons, (arrow_width >> 1) * 0x10000, (int)arrow_y);
      Sprite_Render((Quad *)pause_menu->button_icons, 0);
      if (pause_menu->is_world_entry_open == 0) {
        app15 = GetApp();
        select_height = VCALL(app15->game->engine->renderer, RENDERER_GET_HEIGHT)(app15->game->engine->renderer);
        app16 = GetApp();
        select_width = VCALL(app16->game->engine->renderer, RENDERER_GET_WIDTH)(app16->game->engine->renderer);
        TextDrawer_DrawText(GetApp()->game->text, "SELECT", (select_width >> 1) - 110, select_height - 12, 10, 1);
        if (half != 2) {
          visible_rows = 8;
        } else {
          visible_rows = 1;
        }
        PauseMenu_DrawRowBars(pause_menu, visible_rows);
        if (pause_menu->is_world_entry_open == 0) {
          Sprite_SetTextureRect((Quad *)pause_menu->highlight_bar, 0, 0xdc0000, 0x1000000, 0xed0000);
          Sprite_SetPosition((Quad *)pause_menu->highlight_bar, 0x80000, (19 * row + 46) << 16);
          Sprite_Render((Quad *)pause_menu->highlight_bar, 0);
          if (pause_menu->is_world_entry_open == 0) {
            list_index = 1;
            do {
              if (list_index > 2 && half == 2) {
                break;
              }
              TextDrawer_DrawText(GetApp()->game->text,
                                  (char *)((int)pause_menu + 105 * (list_index + half * 8) * 16 + 90), 0,
                                  19 * list_index + 49, 2, 1);
              list_index = (short)(list_index + 1);
            } while (list_index < 9);
          }
        }
      }
    }
  } else if (pause_menu->selection > 16) {
    half = 2;
    if (pause_menu->is_world_entry_open == 0) {
      Sprite_SetTextureRect((Quad *)pause_menu->button_icons, 0x110000, 0xf20000, 0x1e0000, 0x1010000);
      app11 = GetApp();
      arrow_y = (char *)((VCALL(app11->game->renderer, RENDERER_GET_HEIGHT)(app11->game->renderer) >> 1) - 105 << 16);
      app12 = GetApp();
      arrow_width = VCALL(app12->game->renderer, RENDERER_GET_WIDTH)(app12->game->renderer);
      goto draw_arrow;
    }
  } else {
    half = 0;
    if (pause_menu->is_world_entry_open == 0) {
      Sprite_SetTextureRect((Quad *)pause_menu->button_icons, 0x200000, 0xf20000, 0x2d0000, 0x1010000);
      app13 = GetApp();
      arrow_y = (char *)((VCALL(app13->game->renderer, RENDERER_GET_HEIGHT)(app13->game->renderer) - 65) << 16);
      app14 = GetApp();
      arrow_width = VCALL(app14->game->renderer, RENDERER_GET_WIDTH)(app14->game->renderer);
      goto draw_arrow;
    }
  }
  return 0;
}

int PauseMenu_HandleInput(Menu *menu) {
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
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    if (menu->unknown_4 == 1) {
      menu->unknown_4 = 0;
      menu->unknown_8 = 1;
    } else {
      goto done;
    }
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    if (menu->unknown_8 == 1) {
      menu->unknown_8 = 0;
      menu->unknown_4 = 1;
    } else {
      goto done;
    }
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_SELECT) != 0) {
    app4 = GetApp();
    VCALL(app4->game->sound, SOUND_PLAY)(app4->game->sound, 80);
    helpers = GET_HELPER();
    if (menu->unknown_8 == 1) {
      helpers2 = GET_HELPER();
      if (helpers->GetAppInstance()->game->screens->previous_screen == 3) {
        screen = 3;
        screens = helpers2->GetAppInstance()->game->screens;
      } else {
        screen = 4;
        screens = helpers2->GetAppInstance()->game->screens;
      }
      ScreenManager_ChangeScreen(screens, screen);
    } else {
      Game_Quit(helpers->GetAppInstance()->game);
    }
  }
  app5 = GetApp();
  if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_CLEAR) != 0) {
    helpers3 = GET_HELPER();
    if (GetApp()->game->screens->previous_screen == 3) {
      back_screen = 3;
      back_screens = helpers3->GetAppInstance()->game->screens;
    } else {
      back_screen = 4;
      back_screens = helpers3->GetAppInstance()->game->screens;
    }
    ScreenManager_ChangeScreen(back_screens, back_screen);
  }
  app6 = GetApp();
  VCALL(app6->game->input, INPUT_CLEAR_ALL_KEYS)(app6->game->input);
done:;
  return 1;
}

int PauseMenu_Initialise(PauseMenu *pause_menu) {
  int file_name;
  int name_parts[3];
  HighlightBar *radio_sprite;
  int old_text;
  int *money_sprite;
  int old_text2;
  LegendIcons *pipes_sprite;
  int old_text3;
  BannerSprite *cutscene_sprite;
  int old_text4;
  App *app;
  CharacterSprite *portrait_sprite;
  int old_text5;
  QuoteBackdrop *loading_sprite;
  int old_text6;
  App *app2;
  int loading_width;
  App *app3;
  ResultsBackdrop *ending_sprite;
  int old_text7;
  App *app4;
  int ending_width;
  App *app5;

  radio_sprite = (HighlightBar *)Sprite_Create(NULL, GetApp()->game->engine);
  pause_menu->highlight_bar = radio_sprite;
  String_CreateLimited3((String *)&file_name, "radio_msg_map_menu.png", NULL);
  VCALL(radio_sprite, QUAD_LOAD_TEXTURE)(radio_sprite, &file_name, 1);
  old_text = file_name;
  FREE(old_text);
  Sprite_SetSize((Quad *)pause_menu->highlight_bar, 0, 0, 0xe10000, 0x110000);
  Sprite_SetTextureRect((Quad *)pause_menu->highlight_bar, 0, 0xee0000, 0x1000000, 0xff0000);
  pause_menu->highlight_bar->unknown_b8 = 1;
  pause_menu->highlight_bar->unknown_bc = 1;
  money_sprite = (int *)Sprite_Create(NULL, GetApp()->game->engine);
  pause_menu->money_icons = money_sprite;
  String_CreateFromTextC((String *)&file_name, "dollers_adams_gb.png", NULL);
  VCALL(money_sprite, QUAD_LOAD_TEXTURE)(money_sprite, &file_name, 1);
  old_text2 = file_name;
  FREE(old_text2);
  pipes_sprite = (LegendIcons *)Sprite_Create(NULL, GetApp()->game->engine);
  pause_menu->legend_icons = pipes_sprite;
  file_name = 0;
  name_parts[1] = (int)"hack_screen_pipes.png";
  name_parts[2] = 0;
  *name_parts = (int)"hack_screen_pipes.png";
  String_AssignLimited((String *)&file_name, (ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator_delete_array(name_parts[1]);
  }
  VCALL(pipes_sprite, QUAD_LOAD_TEXTURE)(pipes_sprite, &file_name, 1);
  old_text3 = file_name;
  FREE(old_text3);
  Sprite_SetSize((Quad *)pause_menu->legend_icons, 0, 0, 0x220000, 0x220000);
  pause_menu->legend_icons->unknown_b8 = 1;
  pause_menu->legend_icons->unknown_bc = 1;
  if (GetApp()->game->level_number >= 6) {
    cutscene_sprite = (BannerSprite *)Sprite_Create(NULL, GetApp()->game->engine);
    pause_menu->banner_sprite = cutscene_sprite;
    name_parts[1] = (int)"cutscene1_16_17.png";
    name_parts[2] = 0;
    *name_parts = (int)"cutscene1_16_17.png";
    String_AssignLimited((String *)&file_name, (ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator_delete_array(name_parts[1]);
    }
    VCALL(cutscene_sprite, QUAD_LOAD_TEXTURE)(cutscene_sprite, &file_name, 1);
    old_text4 = file_name;
    FREE(old_text4);
    Sprite_SetTextureRect((Quad *)pause_menu->banner_sprite, 0, 0, 0xf00000, 8192000);
    app = GetApp();
    Sprite_SetSize((Quad *)pause_menu->banner_sprite, 0, 0,
                   VCALL(app->game->renderer, RENDERER_GET_WIDTH)(app->game->renderer) * 0x10000, 8192000);
    Sprite_SetPosition((Quad *)pause_menu->banner_sprite, 0, 0x140000);
    pause_menu->banner_sprite->unknown_b8 = 1;
    pause_menu->banner_sprite->unknown_bc = 1;
    portrait_sprite = (CharacterSprite *)Sprite_Create(NULL, GetApp()->game->engine);
    pause_menu->character_sprite = portrait_sprite;
    name_parts[1] = (int)"cutscene1_16a.png";
    name_parts[2] = 0;
    *name_parts = (int)"cutscene1_16a.png";
    String_AssignLimited((String *)&file_name, (ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator_delete_array(name_parts[1]);
    }
    VCALL(portrait_sprite, QUAD_LOAD_TEXTURE)(portrait_sprite, &file_name, 1);
    old_text5 = file_name;
    FREE(old_text5);
    Sprite_SetTextureRect((Quad *)pause_menu->character_sprite, 0, 0, 0xcf0000, 0xcd0000);
    Sprite_SetSize((Quad *)pause_menu->character_sprite, 0, 0, 0x220000, 0x220000);
    pause_menu->character_sprite->unknown_b8 = 1;
    pause_menu->character_sprite->unknown_bc = 1;
    loading_sprite = (QuoteBackdrop *)Sprite_Create(NULL, GetApp()->game->engine);
    pause_menu->quote_backdrop = loading_sprite;
    name_parts[1] = (int)"loading_screen.png";
    name_parts[2] = 0;
    *name_parts = (int)"loading_screen.png";
    String_AssignLimited((String *)&file_name, (ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator_delete_array(name_parts[1]);
    }
    VCALL(loading_sprite, QUAD_LOAD_TEXTURE)(loading_sprite, &file_name, 1);
    old_text6 = file_name;
    FREE(old_text6);
    Sprite_SetTextureRect((Quad *)pause_menu->quote_backdrop, 0, 0, 0x1000000, 0x1000000);
    app2 = GetApp();
    loading_width = VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer);
    app3 = GetApp();
    Sprite_SetSize((Quad *)pause_menu->quote_backdrop, 0, 0,
                   VCALL(app3->game->renderer, RENDERER_GET_WIDTH)(app3->game->renderer) * 0x10000,
                   loading_width * 0x10000);
    pause_menu->quote_backdrop->unknown_b8 = 1;
    pause_menu->quote_backdrop->unknown_bc = 1;
    ending_sprite = (ResultsBackdrop *)Sprite_Create(NULL, GetApp()->game->engine);
    pause_menu->results_backdrop = ending_sprite;
    String_CreateLimited2_2((String *)&file_name, "fortprolic.png", NULL);
    VCALL(ending_sprite, QUAD_LOAD_TEXTURE)(ending_sprite, &file_name, 1);
    old_text7 = file_name;
    FREE(old_text7);
    Sprite_SetTextureRect((Quad *)pause_menu->results_backdrop, 0, 0, 0xd10000, 0xeb0000);
    app4 = GetApp();
    ending_width = VCALL(app4->game->renderer, RENDERER_GET_WIDTH)(app4->game->renderer);
    app5 = GetApp();
    Sprite_SetSize((Quad *)pause_menu->results_backdrop, 0, 0,
                   VCALL(app5->game->renderer, RENDERER_GET_WIDTH)(app5->game->renderer) * 0x10000,
                   (ending_width - 50) << 16);
    pause_menu->results_backdrop->unknown_b8 = 1;
    pause_menu->results_backdrop->unknown_bc = 1;
  }
  GetApp()->game->is_paused = 0;
  GetApp()->game->quit_to_menu = 0;
  pause_menu->unknown_14 = 0;
  pause_menu->page = 0;
  pause_menu->selection = 1;
  pause_menu->is_auto_lock_on = 1;
  pause_menu->save_timer = 0;
  pause_menu->unknown_181c0 = 0;
  pause_menu->is_save_suspended = 0;
  pause_menu->page_timer = 0;
  pause_menu->is_confirmed = 0;
  pause_menu->is_message_shown = 0;
  pause_menu->shown_page = 0;
  return 0;
}

void PauseMenu_LoadAudioDiaries(PauseMenu *pause_menu) {
  char line[100];
  int file[68];
  AnyData *count;
  int i;
  int entry;

  TextFile_Create((TextFile *)file);
  STRCPY(line, "audiodiary.txt");
  if (TextFile_Open((TextFile *)file, line) != NULL) {
    pause_menu->entry_count = GetApp()->game->audio_diary_count;
    count = TextFile_ReadInt((TextFile *)file);
    for (i = 1; i <= (short)(int)count; i++) {
      TextFile_ReadString((TextFile *)file, line, 20);
      entry = i * 1105 + (int)pause_menu;
      TextFile_ReadLine((TextFile *)file, (char *)(entry + 0x105fa), 25);
      TextFile_ReadLine((TextFile *)file, (char *)(entry + 0x10a19), 30);
      TextFile_ReadLine((TextFile *)file, (char *)(entry + 0x10631), 600);
    }
  }
  TextFile_Destroy((TextFile *)file, 0);
}

void PauseMenu_LoadControlsText(PauseMenu *pause_menu) {
  int file[68];
  char text[1000];
  AnyData *length;

  TextFile_Create((TextFile *)file);
  if (TextFile_Open((TextFile *)file, "controls.txt") != NULL) {
    STRCPY(text, file[2]);
    length = (AnyData *)STRLEN(text);
    *(signed char *)((int)text + STRLEN(text) - 8) = 0;
    TextDrawer_WrapText(GetApp()->game->text, text, (unsigned int)length);
  }
  TextFile_Destroy((TextFile *)file, 0);
}

// Finds the entry for a goal in the help file and fills the goals page with its text.
void PauseMenu_LoadGoalText(PauseMenu *menu, unsigned int goal_id) {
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
    tag_end = *(const int *)&empty_text_4;
    tag.unknown_0 = *(const int *)&goal_tag_template;
    tag.tag_end = tag_end;
    SPRINTF(&tag, "G%d", goal_id);
    goal_slot = 0;
    if (TextFile_Open((TextFile *)text_file, "goals_help_page.txt") != NULL) {
      page_count = (int)TextFile_ReadInt((TextFile *)text_file);
      page_index = 0;
      GetApp()->game->level->pause_menu->goal_count = 0;
      for (; page_index < (unsigned int)(page_count & 255); page_index = (page_index + 1) & 255) {
        TextFile_ReadLine((TextFile *)text_file, line, 200);
        if (STRCMP(&tag, line) == 0) {
          TextFile_ReadLine((TextFile *)text_file, line, 200);
          line_count = (int)TextFile_ReadInt((TextFile *)text_file);
          GetApp()->game->level->pause_menu->goal_count = (signed char)line_count;
          while (STRCMP("WASTE", line) != 0) {
            TextFile_ReadLine((TextFile *)text_file, line, 200);
            goal_number = ATOI(line) - 1;
            if (goal_number < 5) {
              goal_slot = goal_number & 255;
              TextFile_ReadLine((TextFile *)text_file, line, 200);
              title_offset = 75 * goal_slot;
              SPRINTF((int)GetApp()->game->level->pause_menu + title_offset * 2 + 0x1727d, blank_goal_text);
              SPRINTF((int)GetApp()->game->level->pause_menu + 125 * goal_slot * 4 + 0x17601, blank_goal_text);
              if (STRCMP("WASTE", line) != 0) {
                title_menu = GetApp()->game->level->pause_menu;
                SPRINTF((int)GetApp()->game->level->pause_menu + title_offset * 2 + 0x1727d, "%s%s\r\n",
                        (int)title_menu + title_offset * 2 + 0x1727d, line);
              }
              TextFile_ReadLine((TextFile *)text_file, line, 200);
            }
            if (STRCMP("WASTE", line) == 0) {
              continue;
            }
            body_offset = 125 * goal_slot;
            body_menu = GetApp()->game->level->pause_menu;
            SPRINTF((int)GetApp()->game->level->pause_menu + body_offset * 4 + 0x17601, "%s%s\r\n",
                    (int)body_menu + body_offset * 4 + 0x17601, line);
          }
          TextFile_NextLine((TextFile *)text_file);
          break;
        }
        do {
          TextFile_ReadLine((TextFile *)text_file, line, 200);
        } while (STRCMP("WASTE", line) != 0);
        TextFile_NextLine((TextFile *)text_file);
      }
    }
    TextFile_Destroy((TextFile *)text_file, 0);
  }
}

void PauseMenu_LoadHelpPages(PauseMenu *pause_menu, int section) {
  int file[68];
  char file_name[52];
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
  if (TextFile_Open((TextFile *)file, file_name) != NULL) {
    for (i = 1; i <= section; i++) {
      entry = (int)pause_menu + 105 * i * 16;
      TextFile_ReadLine((TextFile *)file, (char *)(entry + 60), 30);
      TextFile_ReadLine((TextFile *)file, (char *)(entry + 90), 50);
      TextFile_ReadLine((TextFile *)file, (char *)(entry + 140), 1600);
    }
  }
  TextFile_Destroy((TextFile *)file, 0);
}

void PauseMenu_LoadRadioMessages(PauseMenu *pause_menu) {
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
  if (TextFile_Open((TextFile *)file, line) != NULL) {
    pause_menu->entry_count = GetApp()->game->radio_message_count;
    count = TextFile_ReadInt((TextFile *)file);
    for (i = 1; i <= (short)(int)count; i++) {
      TextFile_ReadString((TextFile *)file, line, 20);
      entry = (int)pause_menu + 415 * i * 2;
      TextFile_ReadLine((TextFile *)file, (char *)(entry + 33816), 30);
      TextFile_ReadLine((TextFile *)file, (char *)(entry + 34591), 35);
      TextFile_ReadLine((TextFile *)file, (char *)(entry + 33871), 420);
    }
  }
  TextFile_Destroy((TextFile *)file, 0);
}

int PauseMenu_PollClearKey(PauseMenu *pause_menu, int event, int event_data) {
  App *app;

  app = GetApp();
  VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_CLEAR);
  return 1;
}

int PauseMenu_PollSelectKey(PauseMenu *pause_menu, int event, int event_data) {
  App *app;

  app = GetApp();
  VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_SELECT);
  return 1;
}

int PauseMenu_Render(PauseMenu *pause_menu, int unused_value) {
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

  map_page = *(signed char *)&pause_menu->page;
  switch ((unsigned int)map_page) {
  default:
    Sprite_Render((Quad *)pause_menu->map_background, 0);
    strip_y = 42;
    do {
      Sprite_SetPosition((Quad *)pause_menu->map_popup, 0, strip_y * 0x10000);
      pause_menu->map_popup[46] = 1;
      AT(unsigned char, pause_menu->map_popup, 188) = 1;
      Sprite_Render((Quad *)pause_menu->map_popup, 0);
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
  switch (pause_menu->page) {
  default:
    break;
  case 1:
    PauseMenu_DrawMainMenu(pause_menu);
    break;
  case 23:
    PauseMenu_DrawPhotograph(pause_menu);
    break;
  case 2:
    PauseMenu_DrawOptions(pause_menu);
    break;
  case 3:
    PauseMenu_DrawGoals(pause_menu);
    break;
  case 4:
    PauseMenu_DrawMessagesIndex(pause_menu);
    break;
  case 6:
    PauseMenu_DrawHelpIndex(pause_menu);
    break;
  case 7:
    PauseMenu_DrawRadioMessages(pause_menu);
    break;
  case 8:
    PauseMenu_DrawAudioDiaries(pause_menu);
    break;
  case 9:
    PauseMenu_DrawRadioMessageText(pause_menu);
    break;
  case 10:
    PauseMenu_DrawAudioDiaryText(pause_menu);
    break;
  case 11:
    PauseMenu_DrawNotes(pause_menu);
    break;
  case 12:
    PauseMenu_DrawWorldPages(pause_menu);
    break;
  case 13:
    PauseMenu_DrawSnackPages(pause_menu);
    break;
  case 14:
    PauseMenu_DrawWeaponPages(pause_menu);
    break;
  case 15:
    PauseMenu_DrawAmmoPages(pause_menu);
    break;
  case 16:
    PauseMenu_DrawSecurityPages(pause_menu);
    break;
  case 5:
    PauseMenu_DrawControls(pause_menu);
    break;
  case 18:
    PauseMenu_DrawMap(pause_menu);
    break;
  case 19:
    PauseMenu_DrawOverwriteConfirm(pause_menu);
    break;
  case 20:
    PauseMenu_DrawSaving(pause_menu);
    break;
  case 21:
    PauseMenu_DrawSaveBeforeMenuConfirm(pause_menu);
    break;
  case 22:
    PauseMenu_DrawSaveBeforeExitConfirm(pause_menu);
    break;
  case 24:
    PauseMenu_DrawLevelComplete(pause_menu);
    break;
  case 25:
    PauseMenu_DrawLoadConfirm(pause_menu);
    break;
  case 26:
    PauseMenu_DrawDownloadStatus(pause_menu);
    break;
  case 27:
    PauseMenu_DrawMapLegend(pause_menu);
  case 0:
  case 17:
    break;
  }
  overlay_page = *(signed char *)&pause_menu->page;
  switch ((unsigned int)overlay_page) {
  default:
    if (pause_menu->button_icons != NULL) {
      if (*(unsigned short *)&pause_menu->title_id != 1) {
        Sprite_SetTextureRect((Quad *)pause_menu->button_icons, 0x10000, 0xf30000, 0xf0000, 0x1000000);
        app = GetApp();
        Sprite_SetPosition((Quad *)pause_menu->button_icons, 0x6b0000,
                           (VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer) >> 1) - 138 << 16);
        Sprite_Render((Quad *)pause_menu->button_icons, 0);
        if (*(unsigned short *)&pause_menu->title_id == 4) {
          goto draw_back_hint;
        }
      }
      Sprite_SetTextureRect((Quad *)pause_menu->button_icons, 0x2f0000, 0xf30000, 0x3d0000, 0x1000000);
      app2 = GetApp();
      Sprite_SetPosition((Quad *)pause_menu->button_icons, 0xde0000,
                         (VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer) >> 1) - 138 << 16);
      Sprite_Render((Quad *)pause_menu->button_icons, 0);
    draw_back_hint:;
      if (pause_menu->page != 18) {
        app3 = GetApp();
        screen_height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
        TextDrawer_DrawText(GetApp()->game->text, "BACK (LSK)", 5, screen_height - 12, 10, 0);
      }
    }
    switch (pause_menu->title_id) {
    case 4:
      drawer = GetApp()->game->text;
      title = "HELP";
      title_x = 42;
      TextDrawer_DrawText(drawer, title, title_x, 17, 15, 0);
      break;
    case 1:
      drawer = GetApp()->game->text;
      title = "GOALS";
      title_x = 40;
      TextDrawer_DrawText(drawer, title, title_x, 17, 15, 0);
      break;
    case 3:
      drawer = GetApp()->game->text;
      title = "MESSAGES";
      title_x = 30;
      TextDrawer_DrawText(drawer, title, title_x, 17, 15, 0);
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

int PauseMenu_SetPage(PauseMenu *pause_menu, int page) {
  if (pause_menu->requested_page != page) {
    pause_menu->requested_page = (signed char)page;
    pause_menu->page_scroll = 0;
  }
  return (int)pause_menu + 32768;
}

int PauseMenu_Update(PauseMenu *pause_menu) {
  unsigned char page;

  GetApp()->game->is_paused = 1;
  switch (*(signed char *)&pause_menu->page) {
  default:
    PauseMenu_UpdateTabs(pause_menu, 1);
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
  page = *(signed char *)&pause_menu->page;
  switch (page) {
  default:
    break;
  case 1:
    pause_menu->entry_count = 6;
    PauseMenu_UpdateMainMenu(pause_menu, 6, page);
    break;
  case 23:
    PauseMenu_PollSelectKey(pause_menu, 6, page);
    break;
  case 2:
    pause_menu->entry_count = 9;
    PauseMenu_UpdateOptions(pause_menu, 6, page);
    break;
  case 3:
    PauseMenu_UpdateGoals(pause_menu, 6, page);
    break;
  case 4:
    pause_menu->entry_count = 2;
    PauseMenu_UpdateMessagesIndex(pause_menu, 6, page);
    break;
  case 6:
    pause_menu->entry_count = 6;
    PauseMenu_UpdateHelpIndex(pause_menu, 6, page);
    break;
  case 7:
    PauseMenu_UpdateRadioMessages(pause_menu, 6, page);
    break;
  case 8:
    PauseMenu_UpdateAudioDiaries(pause_menu, 6, page);
    break;
  case 9:
    PauseMenu_UpdateRadioMessageText(pause_menu, 6, page);
    break;
  case 10:
    PauseMenu_UpdateAudioDiaryText(pause_menu, 6, page);
    break;
  case 11:
    pause_menu->entry_count = 5;
    PauseMenu_UpdateNotes(pause_menu, 6, page);
    break;
  case 12:
    pause_menu->entry_count = 17;
    PauseMenu_UpdateWorldPages(pause_menu, 6, page);
    break;
  case 13:
    pause_menu->entry_count = 5;
    PauseMenu_UpdateSnackPages(pause_menu, 6, page);
    break;
  case 14:
    pause_menu->entry_count = 5;
    PauseMenu_UpdateWeaponPages(pause_menu, 6, page);
    break;
  case 15:
    PauseMenu_UpdateAmmoPages(pause_menu, 6, page);
    break;
  case 16:
    pause_menu->entry_count = 5;
    PauseMenu_UpdateSecurityPages(pause_menu, 6, page);
    break;
  case 5:
    PauseMenu_UpdateControls(pause_menu, 6, page);
    break;
  case 18:
    pause_menu->entry_count = 5;
    PauseMenu_UpdateMap(pause_menu, 6, page);
    break;
  case 19:
    PauseMenu_UpdateOverwriteConfirm(pause_menu, 6, page);
    break;
  case 20:
    PauseMenu_UpdateSaving(pause_menu, 6, page);
    break;
  case 21:
    PauseMenu_UpdateSaveBeforeMenuConfirm(pause_menu, 6, page);
    break;
  case 22:
    PauseMenu_UpdateSaveBeforeExitConfirm(pause_menu, 6, page);
    break;
  case 24:
    PauseMenu_PollClearKey(pause_menu, 6, page);
    break;
  case 25:
    PauseMenu_UpdateLoadConfirm(pause_menu, 6, page);
    break;
  case 27:
    PauseMenu_UpdateMapLegend(pause_menu, 6, page);
  case 0:
  case 17:
  case 26:
    break;
  }
  return 0;
}

int PauseMenu_UpdateAmmoPages(PauseMenu *pause_menu, int event, int event_data) {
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
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0 &&
      pause_menu->is_ammo_entry_open == 0) {
    if (*(unsigned short *)&pause_menu->selection != 10) {
      old_selection = pause_menu->selection;
      pause_menu->selection = old_selection + 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0 &&
      pause_menu->is_ammo_entry_open == 0) {
    if (*(unsigned short *)&pause_menu->selection != 1) {
      previous_selection = pause_menu->selection;
      pause_menu->selection = previous_selection - 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_CLEAR) == 0) {
    app4 = GetApp();
    if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SOFT_LEFT) == 0) {
      goto check_select;
    }
  }
  if (pause_menu->is_ammo_entry_open == 0) {
    pause_menu->selection = 5;
    pause_menu->page = 6;
  } else {
    pause_menu->is_ammo_entry_open = 0;
  }
  Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
check_select:;
  app5 = GetApp();
  is_open = 1;
  if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SELECT) != 0 &&
      pause_menu->is_ammo_entry_open == 0) {
    TextDrawer_ResetScroll(GetApp()->game->text);
    TextDrawer_SetFontStyle(GetApp()->game->text, 16);
    TextDrawer_WrapText(GetApp()->game->text, (char *)((int)pause_menu + 105 * pause_menu->selection * 16 + 140), 180);
    pause_menu->is_ammo_entry_open = is_open;
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  app6 = GetApp();
  if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_SOFT_RIGHT) != 0) {
    pause_menu->selection = 1;
    pause_menu->page = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  }
  app7 = GetApp();
  VCALL(app7->game->input, INPUT_CLEAR_ALL_KEYS)(app7->game->input);
  return 0;
}

int PauseMenu_UpdateAudioDiaries(PauseMenu *pause_menu, int event, int event_data) {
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
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    if (*(unsigned short *)&pause_menu->selection != *(unsigned short *)&pause_menu->entry_count) {
      old_selection = pause_menu->selection;
      pause_menu->selection = old_selection + 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    if (*(unsigned short *)&pause_menu->selection != 1) {
      previous_selection = pause_menu->selection;
      pause_menu->selection = previous_selection - 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_CLEAR) == 0) {
    app4 = GetApp();
    if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SOFT_LEFT) == 0) {
      goto check_select;
    }
  }
  pause_menu->selection = 2;
  pause_menu->page = 4;
  Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
check_select:;
  if (*(unsigned short *)&GetApp()->game->audio_diary_count != 0) {
    app5 = GetApp();
    if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SELECT) != 0) {
      TextDrawer_SetFontStyle(GetApp()->game->text, 16);
      TextDrawer_WrapText(GetApp()->game->text,
                          (char *)((int)pause_menu +
                                   *(short *)((int)pause_menu + pause_menu->selection * 2 + 0x105c8) * 1105 + 0x10631),
                          180);
      TextDrawer_ResetScroll(GetApp()->game->text);
      pause_menu->page = 10;
      Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
    }
  }
  app6 = GetApp();
  if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_SOFT_RIGHT) != 0) {
    pause_menu->selection = 1;
    pause_menu->page = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  }
  app7 = GetApp();
  VCALL(app7->game->input, INPUT_CLEAR_ALL_KEYS)(app7->game->input);
  return 0;
}

int PauseMenu_UpdateAudioDiaryText(PauseMenu *pause_menu, int event, int event_data) {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    TextDrawer_ScrollDown(GetApp()->game->text);
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    TextDrawer_ScrollUp(GetApp()->game->text);
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_CLEAR) == 0) {
    app4 = GetApp();
    if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  pause_menu->page = 8;
  Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
check_menu_key:;
  app5 = GetApp();
  if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SOFT_RIGHT) != 0) {
    pause_menu->selection = 1;
    pause_menu->page = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  }
  return 0;
}

int PauseMenu_UpdateControls(PauseMenu *pause_menu, int event, int event_data) {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    TextDrawer_ScrollDown(GetApp()->game->text);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    TextDrawer_ScrollUp(GetApp()->game->text);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_CLEAR) != 0) {
    pause_menu->option_selection = 1;
    pause_menu->selection = 1;
    pause_menu->page = 2;
    Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SELECT) != 0) {
    pause_menu->option_selection = 0;
    pause_menu->selection = 0;
    pause_menu->volume_level = 5;
    pause_menu->page = 2;
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  app5 = GetApp();
  VCALL(app5->game->input, INPUT_CLEAR_ALL_KEYS)(app5->game->input);
  return 0;
}

int PauseMenu_UpdateGoals(PauseMenu *pause_menu, int event, int event_data) {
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
  if (pause_menu->is_goal_open == 0 && pause_menu->goal_count != 0) {
    app = GetApp();
    if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
      if (pause_menu->selection < 0) {
        new_selection = (short)(pause_menu->goal_count - 1);
        pause_menu->selection = new_selection;
      } else if (pause_menu->selection >= pause_menu->goal_count) {
        new_selection = (short)(pause_menu->goal_count - 1);
        pause_menu->selection = new_selection;
      } else if (pause_menu->selection < pause_menu->goal_count - 1) {
        new_selection = (short)(pause_menu->selection + 1);
        pause_menu->selection = new_selection;
      }
      Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
    }
    app2 = GetApp();
    if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
      current = pause_menu->selection;
      if (current < 0) {
        current = pause_menu->goal_count;
        pause_menu->selection = (unsigned short)current - 1;
      } else if (*(unsigned short *)&pause_menu->selection != 0 && current > 0) {
        pause_menu->selection = (unsigned short)current - 1;
      }
      Game_QueueKeyRelease(GetApp()->game, KEY_UP);
    }
    app3 = GetApp();
    if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_SELECT) != 0) {
      pause_menu->is_goal_open = opened;
      TextDrawer_SetFontStyle(GetApp()->game->text, 16);
      TextDrawer_WrapText(GetApp()->game->text, (char *)((int)pause_menu + 125 * pause_menu->selection * 4 + 0x17601),
                          180);
      Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
    }
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_CLEAR) == 0) {
    app5 = GetApp();
    if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
  if (pause_menu->is_goal_open == 0) {
    pause_menu->selection = 1;
    pause_menu->page = 1;
  } else {
    pause_menu->is_goal_open = closed;
  }
check_menu_key:;
  app6 = GetApp();
  if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_SOFT_RIGHT) != 0) {
    pause_menu->selection = 1;
    pause_menu->page = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  }
  return 1;
}

int PauseMenu_UpdateHelpIndex(PauseMenu *pause_menu, int event, int event_data) {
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
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    if (*(unsigned short *)&pause_menu->selection != 6) {
      old_selection = pause_menu->selection;
      pause_menu->selection = old_selection + 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    if (*(unsigned short *)&pause_menu->selection != 1) {
      previous_selection = pause_menu->selection;
      pause_menu->selection = previous_selection - 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_SELECT) != 0) {
    switch (pause_menu->selection) {
    default:
      break;
    case 1:
      pause_menu->selection = 1;
      PauseMenu_LoadHelpPages(pause_menu, 11);
      new_page = 11;
      *(signed char *)&pause_menu->page = new_page;
      break;
    case 2:
      pause_menu->selection = 1;
      PauseMenu_LoadHelpPages(pause_menu, 12);
      new_page = 12;
      *(signed char *)&pause_menu->page = new_page;
      break;
    case 3:
      pause_menu->selection = 1;
      PauseMenu_LoadHelpPages(pause_menu, 13);
      new_page = 13;
      *(signed char *)&pause_menu->page = new_page;
      break;
    case 4:
      pause_menu->selection = 1;
      PauseMenu_LoadHelpPages(pause_menu, 14);
      new_page = 14;
      *(signed char *)&pause_menu->page = new_page;
      break;
    case 5:
      pause_menu->selection = 1;
      PauseMenu_LoadHelpPages(pause_menu, 15);
      new_page = 15;
      *(signed char *)&pause_menu->page = new_page;
      break;
    case 6:
      pause_menu->selection = 1;
      PauseMenu_LoadHelpPages(pause_menu, 16);
      new_page = 16;
      *(signed char *)&pause_menu->page = new_page;
    case 0:
      break;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_CLEAR) == 0) {
    app5 = GetApp();
    if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  pause_menu->page = 1;
  Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
check_menu_key:;
  app6 = GetApp();
  if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_SOFT_RIGHT) != 0) {
    pause_menu->selection = 1;
    pause_menu->page = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  }
  return 1;
}

// On yes, reads the saved game back in and starts loading its level.
int PauseMenu_UpdateLoadConfirm(PauseMenu *pause_menu, int event, int event_data) {
  int save_header[25];
  int save_name;
  App *app;
  unsigned short old_selection;
  App *app2;
  unsigned short previous_selection;
  App *app3;
  App *app4;
  App *app5;
  int *file_manager;
  int save_file;
  int save_name_data;
  App *app6;
  App *app7;
  int *reader;
  short saved_level;
  App *app8;
  BrewHelpers *helpers;
  LevelView *level;
  App *app9;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    if (*(unsigned short *)&pause_menu->selection != 2) {
      old_selection = pause_menu->selection;
      pause_menu->selection = old_selection + 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    if (*(unsigned short *)&pause_menu->selection != 1) {
      previous_selection = pause_menu->selection;
      pause_menu->selection = previous_selection - 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_CLEAR) != 0) {
    pause_menu->page = 1;
    pause_menu->selection = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SELECT) != 0) {
    app5 = GetApp();
    VCALL(app5->game->sound, SOUND_PLAY)(app5->game->sound, 80);
    switch (pause_menu->selection) {
    case 2:
      pause_menu->selection = 1;
      pause_menu->page = 1;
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
      GetApp()->game->level->level_view = (LevelView *)1;
      helpers = GET_HELPER();
      if (DownloadManager_RequireLevelFiles(GetApp()->game->downloads, 0) != 0) {
        helpers->GetAppInstance()->game->level->is_first_choice = 1;
        level = GetApp()->game->level;
        GetApp();
        Level_ChangeState(level, 26, 10);
      } else {
        helpers->GetAppInstance()->game->is_loading_save = 1;
        Game_SetState((GameState *)GetApp()->game, 0);
      }
      break;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  app9 = GetApp();
  VCALL(app9->game->input, INPUT_CLEAR_ALL_KEYS)(app9->game->input);
  return 1;
}

// Handles keys on the top pause menu, which has a Load entry only when a save exists.
int PauseMenu_UpdateMainMenu(PauseMenu *pause_menu, int event, int event_data) {
  char save_header[16];
  int save_name;
  char save_check[8];
  int other_save_name;
  int *file_manager;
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
  Quad *slider;
  int slider_name_data;
  Quad *icon;
  CameraNode *icon_x;
  MapScreen *map_frame;
  int map_level;
  App *app7;
  App *app8;
  unsigned short upper_selection;
  App *app9;
  App *app10;
  App *app11;
  int *other_file_manager;
  int other_name_data;
  App *app12;
  App *app13;
  App *app14;
  App *app15;
  App *app16;
  BrewHelpers *helpers3;
  Quad *other_slider;
  int other_slider_name_data;
  Quad *other_icon;
  CameraNode *other_icon_x;
  MapScreen *other_map_frame;
  int other_map_level;
  App *app17;
  App *app18;
  short wrapped_selection;
  signed char next_page;
  short low_wrapped_selection;
  signed char low_next_page;

  pause_menu->is_note_open = 0;
  pause_menu->is_world_entry_open = 0;
  pause_menu->is_snack_entry_open = 0;
  pause_menu->is_weapon_entry_open = 0;
  pause_menu->is_ammo_entry_open = 0;
  pause_menu->is_security_entry_open = 0;
  if (PauseMenu_UpdateResume(pause_menu, 1) != 0) {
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
  AT(int, save_header, 12) = (int)pause_menu + 0x17000;
  helpers = GET_HELPER();
  if (compare_result != 0) {
    app3 = helpers->GetAppInstance();
    if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_DOWN) != 0) {
      if (*(unsigned short *)&pause_menu->selection != 9) {
        old_selection = pause_menu->selection;
        pause_menu->selection = old_selection + 1;
      } else {
        pause_menu->selection = 1;
      }
    }
    app4 = GetApp();
    if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_UP) != 0) {
      if (*(unsigned short *)&pause_menu->selection != 1) {
        wrapped_selection = (short)(*(unsigned short *)&pause_menu->selection - 1);
      } else {
        wrapped_selection = 9;
      }
      pause_menu->selection = wrapped_selection;
    }
    app5 = GetApp();
    if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_CLEAR) != 0) {
      if (pause_menu->radio_icon != NULL) {
        VCALL(pause_menu->radio_icon, QUAD_DESTROY)(pause_menu->radio_icon, 1);
        pause_menu->radio_icon = NULL;
      }
      if (pause_menu->map_background != NULL) {
        VCALL(pause_menu->map_background, OBJECT_DESTROY)(pause_menu->map_background, 1);
        pause_menu->map_background = NULL;
      }
      if (pause_menu->frame != NULL) {
        MapScreen_Destroy(pause_menu->frame, 1);
        pause_menu->frame = NULL;
      }
      if (pause_menu->button_icons != NULL) {
        VCALL(pause_menu->button_icons, QUAD_DESTROY)(pause_menu->button_icons, 1);
        pause_menu->button_icons = NULL;
      }
      pause_menu->selection = 1;
      pause_menu->page = 0;
      GetApp()->game->is_paused = 0;
      Level_ReturnToPreviousState(GetApp()->game->level);
    }
    app6 = GetApp();
    if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_SELECT) != 0) {
      switch (pause_menu->selection) {
      default:
        break;
      case 1:
        if (pause_menu->radio_icon != NULL) {
          VCALL(pause_menu->radio_icon, QUAD_DESTROY)(pause_menu->radio_icon, 1);
          pause_menu->radio_icon = NULL;
        }
        if (pause_menu->map_background != NULL) {
          VCALL(pause_menu->map_background, OBJECT_DESTROY)(pause_menu->map_background, 1);
          pause_menu->map_background = NULL;
        }
        if (pause_menu->frame != NULL) {
          MapScreen_Destroy(pause_menu->frame, 1);
          pause_menu->frame = NULL;
        }
        if (pause_menu->button_icons != NULL) {
          VCALL(pause_menu->button_icons, QUAD_DESTROY)(pause_menu->button_icons, 1);
          pause_menu->button_icons = NULL;
        }
        pause_menu->selection = 1;
        pause_menu->page = 0;
        GetApp()->game->is_paused = 0;
        Level_ReturnToPreviousState(GetApp()->game->level);
        break;
      case 2:
        pause_menu->title_id = 2;
        PauseMenu_CreateMapSprites(pause_menu);
        if (pause_menu->frame != NULL) {
          MapScreen_Destroy(pause_menu->frame, 1);
          pause_menu->frame = NULL;
        }
        pause_menu->frame = MapScreen_Create(NULL);
        pause_menu->page = 18;
        if (GetApp()->game->level_number == 0) {
          map_frame = pause_menu->frame;
          map_level = 0;
          MapScreen_Open(map_frame, map_level);
        } else if (GetApp()->game->level_number == 1) {
          map_frame = pause_menu->frame;
          map_level = 1;
          MapScreen_Open(map_frame, map_level);
        } else if (GetApp()->game->level_number == 2) {
          map_frame = pause_menu->frame;
          map_level = 2;
          MapScreen_Open(map_frame, map_level);
        } else if (GetApp()->game->level_number == 3) {
          map_frame = pause_menu->frame;
          map_level = 3;
          MapScreen_Open(map_frame, map_level);
        } else if (GetApp()->game->level_number == 4) {
          map_frame = pause_menu->frame;
          map_level = 4;
          MapScreen_Open(map_frame, map_level);
        } else if (GetApp()->game->level_number == 5) {
          map_frame = pause_menu->frame;
          map_level = 5;
          MapScreen_Open(map_frame, map_level);
        } else if (GetApp()->game->level_number == 6) {
          map_frame = pause_menu->frame;
          map_level = 6;
          MapScreen_Open(map_frame, map_level);
        }
        break;
      case 6:
        pause_menu->selection = 1;
        pause_menu->save_timer = 1;
        if (GetApp()->game->level_number < 7) {
          pause_menu->is_save_suspended = 0;
          next_page = 20;
          *(signed char *)&pause_menu->page = next_page;
        }
        break;
      case 7:
        pause_menu->option_selection = 0;
        pause_menu->selection = 0;
        helpers2 = GET_HELPER();
        if (GetApp()->game->screens->is_first_options != 0) {
          pause_menu->volume_level = helpers2->GetAppInstance()->game->sound->volume / 20;
          GetApp()->game->screens->is_first_options = 0;
        } else {
          pause_menu->volume_level = helpers2->GetAppInstance()->game->sound->volume / 20;
        }
        if (GetApp()->game->is_sound_on == 0) {
          pause_menu->volume_level = 0;
        }
        if (pause_menu->slider_sprite != NULL) {
          VCALL(pause_menu->slider_sprite, QUAD_DESTROY)(pause_menu->slider_sprite, 1);
          pause_menu->slider_sprite = NULL;
        }
        slider = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
        pause_menu->slider_sprite = (int *)slider;
        String_CreateLimited3((String *)&save_name, "radio_msg_map_menu.png", NULL);
        VCALL(slider, QUAD_LOAD_TEXTURE)(slider, &save_name, 1);
        slider_name_data = save_name;
        FREE(slider_name_data);
        pause_menu->slider_sprite[46] = 1;
        AT(unsigned char, pause_menu->slider_sprite, 188) = 1;
        pause_menu->page = 2;
        break;
      case 8:
        if (*(unsigned short *)&pause_menu->is_auto_lock_on == 1) {
          pause_menu->is_auto_lock_on = 2;
          GetApp()->game->level->player->is_auto_aim_on = 0;
        } else {
          pause_menu->is_auto_lock_on = 1;
          GetApp()->game->level->player->is_auto_aim_on = 1;
        }
        break;
      case 9:
        pause_menu->selection = 1;
        next_page = 21;
        *(signed char *)&pause_menu->page = next_page;
        break;
      case 3:
        pause_menu->title_id = 1;
        PauseMenu_CreateMapSprites(pause_menu);
        if (pause_menu->frame != NULL) {
          MapScreen_Destroy(pause_menu->frame, 1);
          pause_menu->frame = NULL;
        }
        pause_menu->frame = MapScreen_Create(NULL);
        pause_menu->page = 3;
        pause_menu->selection = AT(unsigned char, AT(int, save_header, 12), 636) - 1;
        Sprite_SetSize((Quad *)pause_menu->radio_icon, 0, 0, 0x120000, 0x140000);
        Sprite_SetTextureRect((Quad *)pause_menu->radio_icon, 0x910000, 0xc00000, 0xa60000, 0xd40000);
        pause_menu->is_goal_open = 0;
        icon = (Quad *)pause_menu->radio_icon;
        icon_x = (CameraNode *)0x820000;
        Sprite_SetPosition(icon, (int)icon_x, 0x60000);
        break;
      case 4:
        pause_menu->title_id = 3;
        PauseMenu_CreateMapSprites(pause_menu);
        if (pause_menu->frame != NULL) {
          MapScreen_Destroy(pause_menu->frame, 1);
          pause_menu->frame = NULL;
        }
        pause_menu->frame = MapScreen_Create(NULL);
        pause_menu->page = 4;
        pause_menu->selection = 1;
        Sprite_SetSize((Quad *)pause_menu->radio_icon, 0, 0, 0x120000, 0x140000);
        Sprite_SetTextureRect((Quad *)pause_menu->radio_icon, 0xd30000, 0xc00000, 0xe80000, 0xd40000);
        icon = (Quad *)pause_menu->radio_icon;
        icon_x = (CameraNode *)0xaf0000;
        Sprite_SetPosition(icon, (int)icon_x, 0x60000);
        break;
      case 5:
        pause_menu->title_id = 4;
        PauseMenu_CreateMapSprites(pause_menu);
        if (pause_menu->frame != NULL) {
          MapScreen_Destroy(pause_menu->frame, 1);
          pause_menu->frame = NULL;
        }
        pause_menu->frame = MapScreen_Create(NULL);
        pause_menu->selection = 1;
        pause_menu->page = 6;
        Sprite_SetSize((Quad *)pause_menu->radio_icon, 0, 0, 0x120000, 0x140000);
        Sprite_SetTextureRect((Quad *)pause_menu->radio_icon, 0xbd0000, 0xc00000, 0xd20000, 0xd40000);
        icon = (Quad *)pause_menu->radio_icon;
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
      if (*(unsigned short *)&pause_menu->selection != 10) {
        upper_selection = pause_menu->selection;
        pause_menu->selection = upper_selection + 1;
      } else {
        pause_menu->selection = 1;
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
      if (STRCMP(save_check, "SAVED") != 0 && *(unsigned short *)&pause_menu->selection == 5) {
        pause_menu->selection = 4;
      }
      if (*(unsigned short *)&pause_menu->selection != 1) {
        low_wrapped_selection = (short)(*(unsigned short *)&pause_menu->selection - 1);
      } else {
        low_wrapped_selection = 10;
      }
      pause_menu->selection = low_wrapped_selection;
      if (save_file != 0) {
        app14 = GetApp();
        VCALL(app14->game->engine->files, FILE_CLOSE)(app14->game->engine->files, save_file);
        save_file = 0;
      }
    }
    app15 = GetApp();
    if (VCALL(app15->game->input, INPUT_IS_KEY_DOWN)(app15->game->input, KEY_CLEAR) != 0) {
      if (pause_menu->radio_icon != NULL) {
        VCALL(pause_menu->radio_icon, QUAD_DESTROY)(pause_menu->radio_icon, 1);
        pause_menu->radio_icon = NULL;
      }
      if (pause_menu->map_background != NULL) {
        VCALL(pause_menu->map_background, OBJECT_DESTROY)(pause_menu->map_background, 1);
        pause_menu->map_background = NULL;
      }
      if (pause_menu->frame != NULL) {
        MapScreen_Destroy(pause_menu->frame, 1);
        pause_menu->frame = NULL;
      }
      if (pause_menu->button_icons != NULL) {
        VCALL(pause_menu->button_icons, QUAD_DESTROY)(pause_menu->button_icons, 1);
        pause_menu->button_icons = NULL;
      }
      pause_menu->selection = 1;
      pause_menu->page = 0;
      GetApp()->game->is_paused = 0;
      Level_ReturnToPreviousState(GetApp()->game->level);
    }
    app16 = GetApp();
    if (VCALL(app16->game->input, INPUT_IS_KEY_DOWN)(app16->game->input, KEY_SELECT) != 0) {
      switch (pause_menu->selection) {
      default:
        break;
      case 1:
        if (pause_menu->radio_icon != NULL) {
          VCALL(pause_menu->radio_icon, QUAD_DESTROY)(pause_menu->radio_icon, 1);
          pause_menu->radio_icon = NULL;
        }
        if (pause_menu->map_background != NULL) {
          VCALL(pause_menu->map_background, OBJECT_DESTROY)(pause_menu->map_background, 1);
          pause_menu->map_background = NULL;
        }
        if (pause_menu->frame != NULL) {
          MapScreen_Destroy(pause_menu->frame, 1);
          pause_menu->frame = NULL;
        }
        if (pause_menu->button_icons != NULL) {
          VCALL(pause_menu->button_icons, QUAD_DESTROY)(pause_menu->button_icons, 1);
          pause_menu->button_icons = NULL;
        }
        pause_menu->selection = 1;
        pause_menu->page = 0;
        GetApp()->game->is_paused = 0;
        Level_ReturnToPreviousState(GetApp()->game->level);
        break;
      case 2:
        pause_menu->title_id = 2;
        PauseMenu_CreateMapSprites(pause_menu);
        if (pause_menu->frame != NULL) {
          MapScreen_Destroy(pause_menu->frame, 1);
          pause_menu->frame = NULL;
        }
        pause_menu->frame = MapScreen_Create(NULL);
        pause_menu->page = 18;
        if (GetApp()->game->level_number == 0) {
          other_map_frame = pause_menu->frame;
          other_map_level = 0;
          MapScreen_Open(other_map_frame, other_map_level);
        } else if (GetApp()->game->level_number == 1) {
          other_map_frame = pause_menu->frame;
          other_map_level = 1;
          MapScreen_Open(other_map_frame, other_map_level);
        } else if (GetApp()->game->level_number == 2) {
          other_map_frame = pause_menu->frame;
          other_map_level = 2;
          MapScreen_Open(other_map_frame, other_map_level);
        } else if (GetApp()->game->level_number == 3) {
          other_map_frame = pause_menu->frame;
          other_map_level = 3;
          MapScreen_Open(other_map_frame, other_map_level);
        } else if (GetApp()->game->level_number == 4) {
          other_map_frame = pause_menu->frame;
          other_map_level = 4;
          MapScreen_Open(other_map_frame, other_map_level);
        } else if (GetApp()->game->level_number == 5) {
          other_map_frame = pause_menu->frame;
          other_map_level = 5;
          MapScreen_Open(other_map_frame, other_map_level);
        } else if (GetApp()->game->level_number == 6) {
          other_map_frame = pause_menu->frame;
          other_map_level = 6;
          MapScreen_Open(other_map_frame, other_map_level);
        }
        break;
      case 6:
        pause_menu->selection = 1;
        pause_menu->save_timer = 1;
        if (GetApp()->game->level_number < 7) {
          low_next_page = 19;
          *(signed char *)&pause_menu->page = low_next_page;
        }
        break;
      case 7:
        pause_menu->selection = 1;
        low_next_page = 25;
        *(signed char *)&pause_menu->page = low_next_page;
        break;
      case 8:
        pause_menu->option_selection = 0;
        pause_menu->selection = 0;
        helpers3 = GET_HELPER();
        if (GetApp()->game->screens->is_first_options != 0) {
          pause_menu->volume_level = helpers3->GetAppInstance()->game->sound->volume / 20;
          GetApp()->game->screens->is_first_options = 0;
        } else {
          pause_menu->volume_level = helpers3->GetAppInstance()->game->sound->volume / 20;
        }
        if (GetApp()->game->is_sound_on == 0) {
          pause_menu->volume_level = 0;
        }
        if (pause_menu->slider_sprite != NULL) {
          VCALL(pause_menu->slider_sprite, QUAD_DESTROY)(pause_menu->slider_sprite, 1);
          pause_menu->slider_sprite = NULL;
        }
        other_slider = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
        pause_menu->slider_sprite = (int *)other_slider;
        String_CreateLimited3((String *)&save_name, "radio_msg_map_menu.png", NULL);
        VCALL(other_slider, QUAD_LOAD_TEXTURE)(other_slider, &save_name, 1);
        other_slider_name_data = save_name;
        FREE(other_slider_name_data);
        pause_menu->slider_sprite[46] = 1;
        AT(unsigned char, pause_menu->slider_sprite, 188) = 1;
        pause_menu->page = 2;
        break;
      case 9:
        if (*(unsigned short *)&pause_menu->is_auto_lock_on == 1) {
          pause_menu->is_auto_lock_on = 2;
          GetApp()->game->level->player->is_auto_aim_on = 0;
        } else {
          pause_menu->is_auto_lock_on = 1;
          GetApp()->game->level->player->is_auto_aim_on = 1;
        }
        break;
      case 10:
        pause_menu->selection = 1;
        low_next_page = 21;
        *(signed char *)&pause_menu->page = low_next_page;
        break;
      case 3:
        pause_menu->title_id = 1;
        PauseMenu_CreateMapSprites(pause_menu);
        if (pause_menu->frame != NULL) {
          MapScreen_Destroy(pause_menu->frame, 1);
          pause_menu->frame = NULL;
        }
        pause_menu->frame = MapScreen_Create(NULL);
        pause_menu->page = 3;
        pause_menu->selection = AT(unsigned char, AT(int, save_header, 12), 636) - 1;
        Sprite_SetSize((Quad *)pause_menu->radio_icon, 0, 0, 0x120000, 0x140000);
        Sprite_SetTextureRect((Quad *)pause_menu->radio_icon, 0x910000, 0xc00000, 0xa60000, 0xd40000);
        pause_menu->is_goal_open = 0;
        other_icon = (Quad *)pause_menu->radio_icon;
        other_icon_x = (CameraNode *)0x820000;
        Sprite_SetPosition(other_icon, (int)other_icon_x, 0x60000);
        break;
      case 4:
        pause_menu->title_id = 3;
        PauseMenu_CreateMapSprites(pause_menu);
        if (pause_menu->frame != NULL) {
          MapScreen_Destroy(pause_menu->frame, 1);
          pause_menu->frame = NULL;
        }
        pause_menu->frame = MapScreen_Create(NULL);
        pause_menu->page = 4;
        pause_menu->selection = 1;
        Sprite_SetSize((Quad *)pause_menu->radio_icon, 0, 0, 0x120000, 0x140000);
        Sprite_SetTextureRect((Quad *)pause_menu->radio_icon, 0xd30000, 0xc00000, 0xe80000, 0xd40000);
        other_icon = (Quad *)pause_menu->radio_icon;
        other_icon_x = (CameraNode *)0xaf0000;
        Sprite_SetPosition(other_icon, (int)other_icon_x, 0x60000);
        break;
      case 5:
        pause_menu->title_id = 4;
        PauseMenu_CreateMapSprites(pause_menu);
        if (pause_menu->frame != NULL) {
          MapScreen_Destroy(pause_menu->frame, 1);
          pause_menu->frame = NULL;
        }
        pause_menu->frame = MapScreen_Create(NULL);
        pause_menu->selection = 1;
        pause_menu->page = 6;
        Sprite_SetSize((Quad *)pause_menu->radio_icon, 0, 0, 0x120000, 0x140000);
        Sprite_SetTextureRect((Quad *)pause_menu->radio_icon, 0xbd0000, 0xc00000, 0xd20000, 0xd40000);
        other_icon = (Quad *)pause_menu->radio_icon;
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
  VCALL(app18->game->input, INPUT_CLEAR_ALL_KEYS)(app18->game->input);
  return 1;
}

int PauseMenu_UpdateMap(PauseMenu *pause_menu, int event, int event_data) {
  App *app;
  App *app2;

  MapScreen_Update(pause_menu->frame, 0);
  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_CLEAR) == 0) {
    app2 = GetApp();
    if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_SOFT_RIGHT) == 0) {
      return 0;
    }
  }
  pause_menu->selection = 1;
  pause_menu->page = 1;
  Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  return 0;
}

int PauseMenu_UpdateMapLegend(PauseMenu *pause_menu, int event, int event_data) {
  App *app;
  App *app2;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_SOFT_RIGHT) != 0) {
    pause_menu->page = 18;
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_CLEAR) != 0) {
    pause_menu->selection = 1;
    pause_menu->page = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  }
  return 1;
}

int PauseMenu_UpdateMessagesIndex(PauseMenu *pause_menu, int event, int event_data) {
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
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    if (*(unsigned short *)&pause_menu->selection != 2) {
      old_selection = pause_menu->selection;
      pause_menu->selection = old_selection + 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    if (*(unsigned short *)&pause_menu->selection != 1) {
      previous_selection = pause_menu->selection;
      pause_menu->selection = previous_selection - 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_CLEAR) == 0) {
    app4 = GetApp();
    if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SOFT_LEFT) == 0) {
      goto check_select;
    }
  }
  pause_menu->selection = 1;
  pause_menu->page = 1;
  Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
check_select:;
  app5 = GetApp();
  if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SELECT) != 0) {
    choice = pause_menu->selection;
    pause_menu->selection = 1;
    if (choice == 1) {
      PauseMenu_LoadRadioMessages(pause_menu);
      new_page = 7;
    } else {
      PauseMenu_LoadAudioDiaries(pause_menu);
      new_page = 8;
    }
    *(signed char *)&pause_menu->page = new_page;
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  app6 = GetApp();
  if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_SOFT_RIGHT) != 0) {
    pause_menu->selection = 1;
    pause_menu->page = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  }
  app7 = GetApp();
  VCALL(app7->game->input, INPUT_CLEAR_ALL_KEYS)(app7->game->input);
  return 1;
}

int PauseMenu_UpdateNotes(PauseMenu *pause_menu, int event, int event_data) {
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
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0 && pause_menu->is_note_open == 0) {
    if (*(unsigned short *)&pause_menu->selection != 5) {
      old_selection = pause_menu->selection;
      pause_menu->selection = old_selection + 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0 && pause_menu->is_note_open == 0) {
    if (*(unsigned short *)&pause_menu->selection != 1) {
      previous_selection = pause_menu->selection;
      pause_menu->selection = previous_selection - 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_DOWN) != 0) {
    scrolls_down = pause_menu->is_note_open;
    if (scrolls_down != 0) {
      TextDrawer_ScrollDown(GetApp()->game->text);
      Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
    }
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_UP) != 0) {
    scrolls_up = pause_menu->is_note_open;
    if (scrolls_up != 0) {
      TextDrawer_ScrollUp(GetApp()->game->text);
      Game_QueueKeyRelease(GetApp()->game, KEY_UP);
    }
  }
  app5 = GetApp();
  is_open = 1;
  if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SELECT) != 0 &&
      pause_menu->is_note_open == 0) {
    TextDrawer_ResetScroll(GetApp()->game->text);
    TextDrawer_SetFontStyle(GetApp()->game->text, 16);
    TextDrawer_WrapText(GetApp()->game->text, (char *)((int)pause_menu + 105 * pause_menu->selection * 16 + 140), 180);
    pause_menu->is_note_open = is_open;
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  app6 = GetApp();
  if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_CLEAR) == 0) {
    app7 = GetApp();
    if (VCALL(app7->game->input, INPUT_IS_KEY_DOWN)(app7->game->input, KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  if (pause_menu->is_note_open == 0) {
    pause_menu->selection = 1;
    pause_menu->page = 6;
  } else {
    pause_menu->is_note_open = 0;
  }
  Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
check_menu_key:;
  app8 = GetApp();
  if (VCALL(app8->game->input, INPUT_IS_KEY_DOWN)(app8->game->input, KEY_SOFT_RIGHT) != 0) {
    pause_menu->selection = 1;
    pause_menu->page = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  }
  app9 = GetApp();
  VCALL(app9->game->input, INPUT_CLEAR_ALL_KEYS)(app9->game->input);
  return 0;
}

int PauseMenu_UpdateOptions(PauseMenu *pause_menu, int event, int event_data) {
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
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    if (pause_menu->option_selection != 1) {
      old_selection = pause_menu->selection;
      pause_menu->selection = old_selection + 1;
      pause_menu->option_selection = (signed char)(old_selection + 1);
    } else {
      pause_menu->selection = 0;
      pause_menu->option_selection = 0;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app2 = GetApp();
  is_on = 1;
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    if (pause_menu->option_selection != 0) {
      upper_selection = *(unsigned short *)&pause_menu->selection - 1;
      pause_menu->selection = upper_selection;
      pause_menu->option_selection = (signed char)upper_selection;
    } else {
      pause_menu->selection = 1;
      pause_menu->option_selection = 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_SELECT) != 0) {
    if (pause_menu->option_selection == 1) {
      pause_menu->page = 5;
      PauseMenu_LoadControlsText(pause_menu);
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_RIGHT) != 0) {
    if (pause_menu->option_selection == 0) {
      old_volume = pause_menu->volume_level;
      pause_menu->volume_level = old_volume + 1;
      if ((short)(old_volume + 1) % 6 == 0) {
        pause_menu->volume_level = 5;
      }
      SoundPlayer_SetVolume(GetApp()->game->sound, 20 * pause_menu->volume_level);
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_RIGHT);
  }
  app5 = GetApp();
  if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_LEFT) != 0) {
    if (pause_menu->option_selection == 0) {
      new_volume = *(unsigned short *)&pause_menu->volume_level - 1;
      pause_menu->volume_level = new_volume;
      if ((short)new_volume < 0) {
        pause_menu->volume_level = 0;
      }
      SoundPlayer_SetVolume(GetApp()->game->sound, 20 * pause_menu->volume_level);
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_LEFT);
  }
  app6 = GetApp();
  if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_CLEAR) != 0) {
    if (pause_menu->slider_sprite != NULL) {
      VCALL(pause_menu->slider_sprite, QUAD_DESTROY)(pause_menu->slider_sprite, 1);
      pause_menu->slider_sprite = NULL;
    }
    pause_menu->page = 1;
    pause_menu->selection = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  }
  helpers = GET_HELPER();
  if (pause_menu->volume_level <= 0) {
    helpers->GetAppInstance()->game->is_sound_on = 0;
  } else {
    helpers->GetAppInstance()->game->is_sound_on = is_on;
  }
  app7 = GetApp();
  VCALL(app7->game->input, INPUT_CLEAR_ALL_KEYS)(app7->game->input);
  return 1;
}

int PauseMenu_UpdateOverwriteConfirm(PauseMenu *pause_menu, int event, int event_data) {
  App *app;
  unsigned short old_selection;
  App *app2;
  unsigned short previous_selection;
  App *app3;
  App *app4;
  App *app5;
  App *app6;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    if (*(unsigned short *)&pause_menu->selection != 2) {
      old_selection = pause_menu->selection;
      pause_menu->selection = old_selection + 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    if (*(unsigned short *)&pause_menu->selection != 1) {
      previous_selection = pause_menu->selection;
      pause_menu->selection = previous_selection - 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_CLEAR) != 0) {
    pause_menu->page = 1;
    pause_menu->selection = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SELECT) != 0) {
    app5 = GetApp();
    VCALL(app5->game->sound, SOUND_PLAY)(app5->game->sound, 80);
    if (pause_menu->selection == 1) {
      pause_menu->selection = 1;
      pause_menu->page = 20;
      pause_menu->is_save_suspended = 0;
    } else if (pause_menu->selection == 2) {
      pause_menu->selection = 1;
      pause_menu->page = 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  app6 = GetApp();
  VCALL(app6->game->input, INPUT_CLEAR_ALL_KEYS)(app6->game->input);
  return 1;
}

int PauseMenu_UpdateRadioMessageText(PauseMenu *pause_menu, int event, int event_data) {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    TextDrawer_ScrollDown(GetApp()->game->text);
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    TextDrawer_ScrollUp(GetApp()->game->text);
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_CLEAR) == 0) {
    app4 = GetApp();
    if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  pause_menu->page = 7;
  Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
check_menu_key:;
  app5 = GetApp();
  if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SOFT_RIGHT) != 0) {
    pause_menu->selection = 1;
    pause_menu->page = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  }
  return 0;
}

int PauseMenu_UpdateRadioMessages(PauseMenu *pause_menu, int event, int event_data) {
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
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    if (*(unsigned short *)&pause_menu->selection != *(unsigned short *)&pause_menu->entry_count) {
      old_selection = pause_menu->selection;
      pause_menu->selection = old_selection + 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    if (*(unsigned short *)&pause_menu->selection != 1) {
      previous_selection = pause_menu->selection;
      pause_menu->selection = previous_selection - 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_CLEAR) == 0) {
    app4 = GetApp();
    if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SOFT_LEFT) == 0) {
      goto check_select;
    }
  }
  pause_menu->selection = 1;
  pause_menu->page = 4;
  Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
check_select:;
  if (*(unsigned short *)&GetApp()->game->radio_message_count != 0) {
    app5 = GetApp();
    if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SELECT) != 0) {
      TextDrawer_SetFontStyle(GetApp()->game->text, 16);
      TextDrawer_WrapText(
          GetApp()->game->text,
          (char *)((int)pause_menu + 415 * *(short *)((int)pause_menu + pause_menu->selection * 2 + 33756) * 2 + 33871),
          180);
      TextDrawer_ResetScroll(GetApp()->game->text);
      pause_menu->page = 9;
      Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
    }
  }
  app6 = GetApp();
  if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_SOFT_RIGHT) != 0) {
    pause_menu->selection = 1;
    pause_menu->page = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  }
  app7 = GetApp();
  VCALL(app7->game->input, INPUT_CLEAR_ALL_KEYS)(app7->game->input);
  return 0;
}

int PauseMenu_UpdateResume(PauseMenu *pause_menu, int handle_input) {
  App *app;
  App *app2;
  BrewHelpers *helpers;
  TextDrawer *text_drawer;
  int style;

  if (Game_IsPauseBlocked(GetApp()->game) != 0) {
    return 0;
  }
  if (handle_input != 0) {
    pause_menu->selection = 1;
    app = GetApp();
    if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_CLEAR) != 0) {
      pause_menu->selection = 1;
      pause_menu->page = 0;
      GetApp()->game->is_paused = 0;
      Level_ReturnToPreviousState(GetApp()->game->level);
      Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
    }
    app2 = GetApp();
    if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_SELECT) != 0) {
      if (pause_menu->radio_icon != NULL) {
        VCALL(pause_menu->radio_icon, QUAD_DESTROY)(pause_menu->radio_icon, 1);
        pause_menu->radio_icon = NULL;
      }
      if (pause_menu->map_background != NULL) {
        VCALL(pause_menu->map_background, OBJECT_DESTROY)(pause_menu->map_background, 1);
        pause_menu->map_background = NULL;
      }
      if (pause_menu->frame != NULL) {
        MapScreen_Destroy(pause_menu->frame, 1);
        pause_menu->frame = NULL;
      }
      if (pause_menu->button_icons != NULL) {
        VCALL(pause_menu->button_icons, QUAD_DESTROY)(pause_menu->button_icons, 1);
        pause_menu->button_icons = NULL;
      }
      pause_menu->selection = 1;
      pause_menu->page = 0;
      GetApp()->game->is_paused = 0;
      Level_ReturnToPreviousState(GetApp()->game->level);
      Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
    }
  } else {
    helpers = GET_HELPER();
    if (*(unsigned short *)&pause_menu->selection == 1) {
      style = 13;
      text_drawer = helpers->GetAppInstance()->game->text;
    } else {
      text_drawer = helpers->GetAppInstance()->game->text;
      style = 14;
    }
    TextDrawer_DrawText(text_drawer, "RESUME", 0, 150, style, 1);
  }
  return 1;
}

int PauseMenu_UpdateSaveBeforeExitConfirm(PauseMenu *pause_menu, int event, int event_data) {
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
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    if (*(unsigned short *)&pause_menu->selection != 2) {
      old_selection = pause_menu->selection;
      pause_menu->selection = old_selection + 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    if (*(unsigned short *)&pause_menu->selection != 1) {
      previous_selection = pause_menu->selection;
      pause_menu->selection = previous_selection - 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_CLEAR) != 0) {
    pause_menu->page = 1;
    pause_menu->selection = 8;
    Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SELECT) != 0) {
    app5 = GetApp();
    VCALL(app5->game->sound, SOUND_PLAY)(app5->game->sound, 80);
    switch (pause_menu->selection) {
    case 2:
      pause_menu->selection = 1;
      Game_SetState((GameState *)GetApp()->game, 4);
      app6 = GetApp();
      Game_Quit(app6->game);
      break;
    case 1:
      pause_menu->selection = 1;
      SaveGame_Write(GetApp()->game->save, 0);
      SaveGame_WritePlayer(GetApp()->game->save, 0);
      Game_SetState((GameState *)GetApp()->game, 4);
      app6 = GetApp();
      Game_Quit(app6->game);
      break;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  app7 = GetApp();
  VCALL(app7->game->input, INPUT_CLEAR_ALL_KEYS)(app7->game->input);
  return 1;
}

int PauseMenu_UpdateSaveBeforeMenuConfirm(PauseMenu *pause_menu, int event, int event_data) {
  App *app;
  unsigned short old_selection;
  App *app2;
  unsigned short previous_selection;
  App *app3;
  App *app4;
  App *app5;
  App *app6;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    if (*(unsigned short *)&pause_menu->selection != 2) {
      old_selection = pause_menu->selection;
      pause_menu->selection = old_selection + 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    if (*(unsigned short *)&pause_menu->selection != 1) {
      previous_selection = pause_menu->selection;
      pause_menu->selection = previous_selection - 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_CLEAR) != 0) {
    pause_menu->page = 1;
    pause_menu->selection = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SELECT) != 0) {
    app5 = GetApp();
    VCALL(app5->game->sound, SOUND_PLAY)(app5->game->sound, 80);
    switch (pause_menu->selection) {
    case 2:
      pause_menu->selection = 2;
      ScreenManager_ChangeScreen(GetApp()->game->screens, 4);
      Game_SetState((GameState *)GetApp()->game, 4);
      break;
    case 1:
      pause_menu->selection = 1;
      SaveGame_Write(GetApp()->game->save, 10);
      SaveGame_WritePlayer(GetApp()->game->save, 10);
      Game_SetState((GameState *)GetApp()->game, 4);
      ScreenManager_ChangeScreen(GetApp()->game->screens, 4);
      break;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  app6 = GetApp();
  VCALL(app6->game->input, INPUT_CLEAR_ALL_KEYS)(app6->game->input);
  return 1;
}

int PauseMenu_UpdateSaving(PauseMenu *pause_menu, int event, int event_data) {
  App *app;
  App *app2;
  int is_suspending;
  BrewHelpers *helpers;
  App *app3;
  App *app4;
  App *app5;
  App *app6;

  if (pause_menu->is_save_suspended != 0) {
    app = GetApp();
    if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_SELECT) != 0) {
      pause_menu->is_save_suspended = 0;
      Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
    }
    app2 = GetApp();
    if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_CLEAR) != 0) {
      pause_menu->is_save_suspended = 0;
      Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
    }
    return 0;
  }
  pause_menu->save_timer = *(unsigned short *)&pause_menu->save_timer + 1;
  if (*(unsigned short *)&pause_menu->save_timer == 6) {
    SaveGame_Write(GetApp()->game->save, 10);
    SaveGame_WritePlayer(GetApp()->game->save, 10);
  }
  is_suspending = 1;
  helpers = GET_HELPER();
  if (pause_menu->save_timer >= 50) {
    app3 = helpers->GetAppInstance();
    if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_SELECT) != 0) {
      pause_menu->is_save_suspended = 0;
      pause_menu->page = 1;
      Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
    }
    app4 = GetApp();
    if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_CLEAR) != 0) {
      pause_menu->is_save_suspended = 0;
      pause_menu->page = 1;
      app5 = GetApp();
      Game_QueueKeyRelease(app5->game, KEY_CLEAR);
    }
  } else {
    app6 = helpers->GetAppInstance();
    if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_CLEAR) != 0) {
      pause_menu->is_save_suspended = is_suspending;
      app5 = GetApp();
      Game_QueueKeyRelease(app5->game, KEY_CLEAR);
    }
  }
  if (pause_menu->save_timer > 60) {
    pause_menu->save_timer = 50;
  }
  return 1;
}

int PauseMenu_UpdateSecurityPages(PauseMenu *pause_menu, int event, int event_data) {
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
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0 &&
      pause_menu->is_security_entry_open == 0) {
    if (*(unsigned short *)&pause_menu->selection != 5) {
      old_selection = pause_menu->selection;
      pause_menu->selection = old_selection + 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0 &&
      pause_menu->is_security_entry_open == 0) {
    if (*(unsigned short *)&pause_menu->selection != 1) {
      previous_selection = pause_menu->selection;
      pause_menu->selection = previous_selection - 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_DOWN) != 0) {
    scrolls_down = pause_menu->is_security_entry_open;
    if (scrolls_down != 0) {
      TextDrawer_ScrollDown(GetApp()->game->text);
      Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
    }
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_UP) != 0) {
    scrolls_up = pause_menu->is_security_entry_open;
    if (scrolls_up != 0) {
      TextDrawer_ScrollUp(GetApp()->game->text);
      Game_QueueKeyRelease(GetApp()->game, KEY_UP);
    }
  }
  app5 = GetApp();
  is_open = 1;
  if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SELECT) != 0 &&
      pause_menu->is_security_entry_open == 0) {
    TextDrawer_ResetScroll(GetApp()->game->text);
    TextDrawer_SetFontStyle(GetApp()->game->text, 16);
    TextDrawer_WrapText(GetApp()->game->text, (char *)((int)pause_menu + 105 * pause_menu->selection * 16 + 140), 180);
    pause_menu->is_security_entry_open = is_open;
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  app6 = GetApp();
  if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_CLEAR) == 0) {
    app7 = GetApp();
    if (VCALL(app7->game->input, INPUT_IS_KEY_DOWN)(app7->game->input, KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  if (pause_menu->is_security_entry_open == 0) {
    pause_menu->selection = 6;
    pause_menu->page = 6;
  } else {
    pause_menu->is_security_entry_open = 0;
  }
  Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
check_menu_key:;
  app8 = GetApp();
  if (VCALL(app8->game->input, INPUT_IS_KEY_DOWN)(app8->game->input, KEY_SOFT_RIGHT) != 0) {
    pause_menu->selection = 1;
    pause_menu->page = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  }
  app9 = GetApp();
  VCALL(app9->game->input, INPUT_CLEAR_ALL_KEYS)(app9->game->input);
  return 0;
}

int PauseMenu_UpdateSnackPages(PauseMenu *pause_menu, int event, int event_data) {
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
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0 &&
      pause_menu->is_snack_entry_open == 0) {
    if (*(unsigned short *)&pause_menu->selection != 5) {
      old_selection = pause_menu->selection;
      pause_menu->selection = old_selection + 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0 &&
      pause_menu->is_snack_entry_open == 0) {
    if (*(unsigned short *)&pause_menu->selection != 1) {
      previous_selection = pause_menu->selection;
      pause_menu->selection = previous_selection - 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app3 = GetApp();
  is_open = 1;
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_SELECT) != 0 &&
      pause_menu->is_snack_entry_open == 0) {
    TextDrawer_ResetScroll(GetApp()->game->text);
    TextDrawer_SetFontStyle(GetApp()->game->text, 16);
    TextDrawer_WrapText(GetApp()->game->text, (char *)((int)pause_menu + 105 * pause_menu->selection * 16 + 140), 180);
    pause_menu->is_snack_entry_open = is_open;
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_CLEAR) == 0) {
    app5 = GetApp();
    if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  if (pause_menu->is_snack_entry_open == 0) {
    pause_menu->selection = 3;
    pause_menu->page = 6;
  } else {
    pause_menu->is_snack_entry_open = 0;
  }
  Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
check_menu_key:;
  app6 = GetApp();
  if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_SOFT_RIGHT) != 0) {
    pause_menu->selection = 1;
    pause_menu->page = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  }
  app7 = GetApp();
  VCALL(app7->game->input, INPUT_CLEAR_ALL_KEYS)(app7->game->input);
  return 0;
}

int PauseMenu_UpdateSpecialAmmoHint(PauseMenu *pause_menu, int event) {
  App *app;
  App *app2;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_SELECT) != 0) {
    Level_ChangeState(GetApp()->game->level, 35, 1);
    if (pause_menu->ammo_hint_box != NULL) {
      VCALL(pause_menu->ammo_hint_box, OBJECT_DESTROY)(pause_menu->ammo_hint_box, 1);
      pause_menu->ammo_hint_box = NULL;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_CLEAR) != 0) {
    pause_menu->page = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  }
  return 1;
}

// Moves between the map, goals, messages and help tabs with left and right.
int PauseMenu_UpdateTabs(PauseMenu *pause_menu, int event) {
  App *app;
  int previous_tab;
  Quad *left_icon;
  MapScreen *left_map_frame;
  int left_level;
  int left_icon_x;
  App *app2;
  unsigned short old_tab;
  Quad *right_icon;
  MapScreen *right_map_frame;
  int right_level;
  CameraNode *right_icon_x;
  App *app3;
  App *app4;
  int soft_key_pressed;
  App *app5;

  if (pause_menu->page != 27) {
    app = GetApp();
    if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_LEFT) != 0) {
      if (*(unsigned short *)&pause_menu->title_id != 1) {
        previous_tab = *(unsigned short *)&pause_menu->title_id - 1;
        pause_menu->title_id = previous_tab;
        switch ((short)previous_tab) {
        case 4:
          pause_menu->selection = 1;
          pause_menu->page = 6;
          Sprite_SetSize((Quad *)pause_menu->radio_icon, 0, 0, 0x120000, 0x140000);
          Sprite_SetTextureRect((Quad *)pause_menu->radio_icon, 0xbd0000, 0xc00000, 0xd20000, 0xd40000);
          left_icon = (Quad *)pause_menu->radio_icon;
          left_icon_x = 0xc30000;
          Sprite_SetPosition(left_icon, left_icon_x, 0x60000);
          break;
        case 1:
          pause_menu->selection = pause_menu->goal_count - 1;
          pause_menu->page = 3;
          Sprite_SetSize((Quad *)pause_menu->radio_icon, 0, 0, 0x120000, 0x140000);
          Sprite_SetTextureRect((Quad *)pause_menu->radio_icon, 0x910000, 0xc00000, 0xa60000, 0xd40000);
          pause_menu->is_goal_open = 0;
          left_icon = (Quad *)pause_menu->radio_icon;
          left_icon_x = 0x820000;
          Sprite_SetPosition(left_icon, left_icon_x, 0x60000);
          break;
        case 2:
          pause_menu->page = 18;
          if (GetApp()->game->level_number == 0) {
            left_map_frame = pause_menu->frame;
            left_level = 0;
            MapScreen_Open(left_map_frame, left_level);
          } else if (GetApp()->game->level_number == 1) {
            left_map_frame = pause_menu->frame;
            left_level = 1;
            MapScreen_Open(left_map_frame, left_level);
          } else if (GetApp()->game->level_number == 2) {
            left_map_frame = pause_menu->frame;
            left_level = 2;
            MapScreen_Open(left_map_frame, left_level);
          } else if (GetApp()->game->level_number == 3) {
            left_map_frame = pause_menu->frame;
            left_level = 3;
            MapScreen_Open(left_map_frame, left_level);
          } else if (GetApp()->game->level_number == 4) {
            left_map_frame = pause_menu->frame;
            left_level = 4;
            MapScreen_Open(left_map_frame, left_level);
          } else if (GetApp()->game->level_number == 5) {
            left_map_frame = pause_menu->frame;
            left_level = 5;
            MapScreen_Open(left_map_frame, left_level);
          } else if (GetApp()->game->level_number == 6) {
            left_map_frame = pause_menu->frame;
            left_level = 6;
            MapScreen_Open(left_map_frame, left_level);
          }
          Sprite_SetSize((Quad *)pause_menu->radio_icon, 0, 0, 0x120000, 0x140000);
          Sprite_SetTextureRect((Quad *)pause_menu->radio_icon, 0xa70000, 0xc00000, 0xbc0000, 0xd40000);
          left_icon = (Quad *)pause_menu->radio_icon;
          left_icon_x = 0x960000;
          Sprite_SetPosition(left_icon, left_icon_x, 0x60000);
          break;
        case 3:
          pause_menu->selection = 1;
          pause_menu->page = 4;
          Sprite_SetSize((Quad *)pause_menu->radio_icon, 0, 0, 0x120000, 0x140000);
          Sprite_SetTextureRect((Quad *)pause_menu->radio_icon, 0xd30000, 0xc00000, 0xe80000, 0xd40000);
          left_icon = (Quad *)pause_menu->radio_icon;
          left_icon_x = 0xaf0000;
          Sprite_SetPosition(left_icon, left_icon_x, 0x60000);
          break;
        }
      }
      Game_QueueKeyRelease(GetApp()->game, KEY_LEFT);
    }
    app2 = GetApp();
    if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_RIGHT) != 0) {
      if (*(unsigned short *)&pause_menu->title_id != 4) {
        old_tab = pause_menu->title_id;
        pause_menu->title_id = old_tab + 1;
        switch ((short)(old_tab + 1)) {
        case 4:
          pause_menu->selection = 1;
          pause_menu->page = 6;
          Sprite_SetSize((Quad *)pause_menu->radio_icon, 0, 0, 0x120000, 0x140000);
          Sprite_SetTextureRect((Quad *)pause_menu->radio_icon, 0xbd0000, 0xc00000, 0xd20000, 0xd40000);
          right_icon = (Quad *)pause_menu->radio_icon;
          right_icon_x = (CameraNode *)0xc30000;
          Sprite_SetPosition(right_icon, (int)right_icon_x, 0x60000);
          break;
        case 1:
          pause_menu->selection = pause_menu->goal_count - 1;
          pause_menu->page = 3;
          Sprite_SetSize((Quad *)pause_menu->radio_icon, 0, 0, 0x120000, 0x140000);
          Sprite_SetTextureRect((Quad *)pause_menu->radio_icon, 0x910000, 0xc00000, 0xa60000, 0xd40000);
          Sprite_SetPosition((Quad *)pause_menu->radio_icon, 0x820000, 0x60000);
          pause_menu->is_goal_open = 0;
          break;
        case 2:
          pause_menu->page = 18;
          if (GetApp()->game->level_number == 0) {
            right_map_frame = pause_menu->frame;
            right_level = 0;
            MapScreen_Open(right_map_frame, right_level);
          } else if (GetApp()->game->level_number == 1) {
            right_map_frame = pause_menu->frame;
            right_level = 1;
            MapScreen_Open(right_map_frame, right_level);
          } else if (GetApp()->game->level_number == 2) {
            right_map_frame = pause_menu->frame;
            right_level = 2;
            MapScreen_Open(right_map_frame, right_level);
          } else if (GetApp()->game->level_number == 3) {
            right_map_frame = pause_menu->frame;
            right_level = 3;
            MapScreen_Open(right_map_frame, right_level);
          } else if (GetApp()->game->level_number == 4) {
            right_map_frame = pause_menu->frame;
            right_level = 4;
            MapScreen_Open(right_map_frame, right_level);
          } else if (GetApp()->game->level_number == 5) {
            right_map_frame = pause_menu->frame;
            right_level = 5;
            MapScreen_Open(right_map_frame, right_level);
          } else if (GetApp()->game->level_number == 6) {
            right_map_frame = pause_menu->frame;
            right_level = 6;
            MapScreen_Open(right_map_frame, right_level);
          }
          Sprite_SetSize((Quad *)pause_menu->radio_icon, 0, 0, 0x120000, 0x140000);
          Sprite_SetTextureRect((Quad *)pause_menu->radio_icon, 0xa70000, 0xc00000, 0xbc0000, 0xd40000);
          right_icon = (Quad *)pause_menu->radio_icon;
          right_icon_x = (CameraNode *)0x960000;
          Sprite_SetPosition(right_icon, (int)right_icon_x, 0x60000);
          break;
        case 3:
          pause_menu->selection = 1;
          pause_menu->page = 4;
          Sprite_SetSize((Quad *)pause_menu->radio_icon, 0, 0, 0x120000, 0x140000);
          Sprite_SetTextureRect((Quad *)pause_menu->radio_icon, 0xd30000, 0xc00000, 0xe80000, 0xd40000);
          right_icon = (Quad *)pause_menu->radio_icon;
          right_icon_x = (CameraNode *)0xaf0000;
          Sprite_SetPosition(right_icon, (int)right_icon_x, 0x60000);
          break;
        }
      }
      Game_QueueKeyRelease(GetApp()->game, KEY_RIGHT);
    }
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_CLEAR) == 0) {
    app4 = GetApp();
    soft_key_pressed = VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SOFT_RIGHT);
    if (soft_key_pressed == 0) {
      return 0;
    }
  }
  if (pause_menu->page == 18 || pause_menu->page == 4 || pause_menu->page == 6) {
    pause_menu->selection = 1;
    pause_menu->page = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
    app5 = GetApp();
    return VCALL(app5->game->input, INPUT_CLEAR_ALL_KEYS)(app5->game->input);
  }
  return pause_menu->page;
}

int PauseMenu_UpdateWeaponPages(PauseMenu *pause_menu, int event, int event_data) {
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

  if (pause_menu->is_weapon_entry_open != 0) {
    app = GetApp();
    if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
      TextDrawer_ScrollDown(GetApp()->game->text);
      Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
    }
    app2 = GetApp();
    if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
      TextDrawer_ScrollUp(GetApp()->game->text);
      Game_QueueKeyRelease(GetApp()->game, KEY_UP);
    }
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_DOWN) != 0 &&
      pause_menu->is_weapon_entry_open == 0) {
    if (*(unsigned short *)&pause_menu->selection != 5) {
      old_selection = pause_menu->selection;
      pause_menu->selection = old_selection + 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_UP) != 0 &&
      pause_menu->is_weapon_entry_open == 0) {
    if (*(unsigned short *)&pause_menu->selection != 1) {
      previous_selection = pause_menu->selection;
      pause_menu->selection = previous_selection - 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app5 = GetApp();
  is_open = 1;
  if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SELECT) != 0 &&
      pause_menu->is_weapon_entry_open == 0) {
    TextDrawer_ResetScroll(GetApp()->game->text);
    TextDrawer_SetFontStyle(GetApp()->game->text, 16);
    TextDrawer_WrapText(GetApp()->game->text, (char *)((int)pause_menu + 105 * pause_menu->selection * 16 + 140), 180);
    pause_menu->is_weapon_entry_open = is_open;
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  app6 = GetApp();
  if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_CLEAR) == 0) {
    app7 = GetApp();
    if (VCALL(app7->game->input, INPUT_IS_KEY_DOWN)(app7->game->input, KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  if (pause_menu->is_weapon_entry_open == 0) {
    pause_menu->selection = 4;
    pause_menu->page = 6;
  } else {
    pause_menu->is_weapon_entry_open = 0;
  }
  Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
check_menu_key:;
  app8 = GetApp();
  if (VCALL(app8->game->input, INPUT_IS_KEY_DOWN)(app8->game->input, KEY_SOFT_RIGHT) != 0) {
    pause_menu->selection = 1;
    toggled = 1 - pause_menu->is_weapon_entry_open;
    if (1 < *(unsigned int *)&pause_menu->is_weapon_entry_open) {
      toggled = 0;
    }
    pause_menu->is_weapon_entry_open = toggled;
    pause_menu->page = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  }
  app9 = GetApp();
  VCALL(app9->game->input, INPUT_CLEAR_ALL_KEYS)(app9->game->input);
  return 0;
}

int PauseMenu_UpdateWorldPages(PauseMenu *pause_menu, int event, int event_data) {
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
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0 &&
      pause_menu->is_world_entry_open == 0) {
    if (*(unsigned short *)&pause_menu->selection != 17) {
      old_selection = pause_menu->selection;
      pause_menu->selection = old_selection + 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_DOWN) != 0) {
    scrolls_down = pause_menu->is_world_entry_open;
    if (scrolls_down != 0) {
      TextDrawer_ScrollDown(GetApp()->game->text);
      Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
    }
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_UP) != 0) {
    scrolls_up = pause_menu->is_world_entry_open;
    if (scrolls_up != 0) {
      TextDrawer_ScrollUp(GetApp()->game->text);
      Game_QueueKeyRelease(GetApp()->game, KEY_UP);
    }
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_UP) != 0 &&
      pause_menu->is_world_entry_open == 0) {
    if (*(unsigned short *)&pause_menu->selection != 1) {
      previous_selection = pause_menu->selection;
      pause_menu->selection = previous_selection - 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app5 = GetApp();
  is_open = 1;
  if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SELECT) != 0 &&
      pause_menu->is_world_entry_open == 0) {
    TextDrawer_ResetScroll(GetApp()->game->text);
    TextDrawer_SetFontStyle(GetApp()->game->text, 16);
    TextDrawer_WrapText(GetApp()->game->text, (char *)((int)pause_menu + 105 * pause_menu->selection * 16 + 140), 180);
    pause_menu->is_world_entry_open = is_open;
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  app6 = GetApp();
  if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_CLEAR) == 0) {
    app7 = GetApp();
    if (VCALL(app7->game->input, INPUT_IS_KEY_DOWN)(app7->game->input, KEY_SOFT_LEFT) == 0) {
      goto check_menu_key;
    }
  }
  if (pause_menu->is_world_entry_open == 0) {
    pause_menu->selection = 2;
    pause_menu->page = 6;
  } else {
    pause_menu->is_world_entry_open = 0;
  }
  Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
check_menu_key:;
  app8 = GetApp();
  if (VCALL(app8->game->input, INPUT_IS_KEY_DOWN)(app8->game->input, KEY_SOFT_RIGHT) != 0) {
    pause_menu->selection = 1;
    toggled = 1 - pause_menu->is_world_entry_open;
    if (1 < *(unsigned int *)&pause_menu->is_world_entry_open) {
      toggled = 0;
    }
    pause_menu->is_world_entry_open = toggled;
    pause_menu->page = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  }
  app9 = GetApp();
  VCALL(app9->game->input, INPUT_CLEAR_ALL_KEYS)(app9->game->input);
  return 0;
}

int *PauseMenu_Destroy(PauseMenu *menu, int free_memory) {
  int *result;
  int *child;

  menu->methods[0] = (int)PauseMenu_methods;
  if (menu->highlight_bar != NULL) {
    VCALL(menu->highlight_bar, OBJECT_DESTROY)(menu->highlight_bar, 1);
    menu->highlight_bar = NULL;
  }
  if (menu->frame != NULL) {
    MapScreen_Destroy(menu->frame, 1);
    menu->frame = NULL;
  }
  if (menu->radio_icon != NULL) {
    VCALL(menu->radio_icon, QUAD_DESTROY)(menu->radio_icon, 1);
    menu->radio_icon = NULL;
  }
  if (menu->slider_sprite != NULL) {
    VCALL(menu->slider_sprite, QUAD_DESTROY)(menu->slider_sprite, 1);
    menu->slider_sprite = NULL;
  }
  if (menu->map_background != NULL) {
    VCALL(menu->map_background, OBJECT_DESTROY)(menu->map_background, 1);
    menu->map_background = NULL;
  }
  if (menu->button_icons != NULL) {
    VCALL(menu->button_icons, QUAD_DESTROY)(menu->button_icons, 1);
    menu->button_icons = NULL;
  }
  if (menu->map_popup != NULL) {
    VCALL(menu->map_popup, OBJECT_DESTROY)(menu->map_popup, 1);
    menu->map_popup = NULL;
  }
  if (menu->money_icons != NULL) {
    VCALL(menu->money_icons, QUAD_DESTROY)(menu->money_icons, 1);
    menu->money_icons = NULL;
  }
  if (menu->legend_icons != NULL) {
    VCALL(menu->legend_icons, QUAD_DESTROY)(menu->legend_icons, 1);
    menu->legend_icons = NULL;
  }
  if (menu->banner_sprite != NULL) {
    VCALL(menu->banner_sprite, QUAD_DESTROY)(menu->banner_sprite, 1);
    menu->banner_sprite = NULL;
  }
  if (menu->character_sprite != NULL) {
    VCALL(menu->character_sprite, QUAD_DESTROY)(menu->character_sprite, 1);
    menu->character_sprite = NULL;
  }
  if (menu->quote_backdrop != NULL) {
    VCALL(menu->quote_backdrop, QUAD_DESTROY)(menu->quote_backdrop, 1);
    menu->quote_backdrop = NULL;
  }
  if (menu->results_backdrop != NULL) {
    VCALL(menu->results_backdrop, QUAD_DESTROY)(menu->results_backdrop, 1);
    menu->results_backdrop = NULL;
  }
  result = menu->ammo_hint_box;
  if (result != NULL) {
    child = result;
    result = (int *)VCALL(child, OBJECT_DESTROY)(child, 1);
    menu->ammo_hint_box = NULL;
  }
  if (free_memory != 0) {
    return (int *)operator_delete((int)menu);
  }
  return result;
}

ResumePrompt *ResumePrompt_Create(ResumePrompt *prompt) {
  if (prompt == NULL) {
    prompt = (ResumePrompt *)operator_new(4);
    if (prompt == NULL) {
      return prompt;
    }
  }
  prompt->unknown_1 = 0;
  prompt->unknown_2 = 0;
  return prompt;
}

int ResumePrompt_Draw(ResumePrompt *prompt) {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;

  app = GetApp();
  VCALL(app->game->sound, SOUND_STOP)(app->game->sound);
  app2 = GetApp();
  VCALL(app2->game->renderer, RENDERER_BEGIN_FRAME)(app2->game->renderer);
  app3 = GetApp();
  VCALL(app3->game->renderer, RENDERER_BEGIN_2D)(app3->game->renderer);
  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  prompt->unknown_2 = 0;
  TextDrawer_DrawText(GetApp()->game->text, "RESUME", 0, 150, 13, 1);
  app4 = GetApp();
  VCALL(app4->game->renderer, RENDERER_END_2D)(app4->game->renderer);
  TextDrawer_Flush(GetApp()->game->text, 0);
  app5 = GetApp();
  VCALL(app5->game->renderer, RENDERER_END_FRAME)(app5->game->renderer);
  return 1;
}

int ResumePrompt_Update(ResumePrompt *prompt, int unused_value) {
  App *app;
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  App *app2;
  BrewHelpers *helpers3;
  App *app3;
  App *app4;
  LevelView *level;
  int next_state;
  App *app5;
  App *app6;
  BrewHelpers *helpers4;
  App *app7;
  LevelView *ok_level;
  int ok_state;
  App *app8;

  app = GetApp();
  helpers = GET_HELPER();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_CLEAR) != 0) {
    helpers2 = GET_HELPER();
    if (helpers->GetAppInstance()->game->level_number >= 7) {
      Game_SetState((GameState *)helpers2->GetAppInstance()->game, 2);
      app2 = GetApp();
      VCALL(app2->game->input, INPUT_CLEAR_KEY)(app2->game->input, KEY_CLEAR);
    } else if (helpers2->GetAppInstance()->game->level->state == 25 || GetApp()->game->level->state == 26 ||
               GetApp()->game->level->state == 27 || GetApp()->game->level->state == 28 ||
               GetApp()->game->level->state == 29) {
      Game_SetState((GameState *)GetApp()->game, 2);
      if (GetApp()->game->level->state == 25 || GetApp()->game->level->state == 27) {
        next_state = 29;
        level = GetApp()->game->level;
      } else {
        level = GetApp()->game->level;
        next_state = 26;
      }
      Level_ChangeState(level, next_state, 10);
      app5 = GetApp();
      VCALL(app5->game->input, INPUT_CLEAR_KEY)(app5->game->input, KEY_CLEAR);
    } else {
      helpers3 = GET_HELPER();
      if (GetApp()->game->level->state == 17) {
        Level_ChangeState(helpers3->GetAppInstance()->game->level, 17, 10);
        Game_SetState((GameState *)GetApp()->game, 2);
        app3 = GetApp();
        VCALL(app3->game->input, INPUT_CLEAR_KEY)(app3->game->input, KEY_CLEAR);
      } else {
        Game_RestorePreviousState(helpers3->GetAppInstance()->game);
        app4 = GetApp();
        VCALL(app4->game->input, INPUT_CLEAR_KEY)(app4->game->input, KEY_CLEAR);
      }
    }
  } else {
    app6 = helpers->GetAppInstance();
    if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_SELECT) == 0) {
      return 1;
    }
    helpers4 = GET_HELPER();
    if (GetApp()->game->level_number >= 7) {
      app7 = helpers4->GetAppInstance();
      Game_SetState((GameState *)app7->game, 2);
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
      Level_ChangeState(ok_level, ok_state, 10);
      app7 = GetApp();
      Game_SetState((GameState *)app7->game, 2);
    } else if (GetApp()->game->level->state == 17) {
      Level_ChangeState(GetApp()->game->level, 17, 10);
      app7 = GetApp();
      Game_SetState((GameState *)app7->game, 2);
    } else {
      Game_RestorePreviousState(GetApp()->game);
    }
    app8 = GetApp();
    VCALL(app8->game->input, INPUT_CLEAR_ALL_KEYS)(app8->game->input);
  }
  return 0;
}

ResumePrompt *ResumePrompt_Destroy(ResumePrompt *prompt, int should_free) {
  if (should_free == 0) {
    return prompt;
  }
  return (ResumePrompt *)operator_delete((int)prompt);
}
