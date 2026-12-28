// The level map screen.

#include "bioshock.h"

MapScreen::MapScreen() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int work[2];
    int file_name;
  } together;
  auto &work = together.work;
  auto &file_name = together.file_name;
#else
  int file_name;
  int work[2];
#endif
  Vec3 *centre;
  GameEngine *engine;
  int zero;
  Sprite *banner;
  int old_name;
  App *app;
  int banner_width;
  Sprite *footer;
  int old_name2;
  App *app2;
  int footer_width;
  App *app3;
  Sprite *player_marker;
  int old_name3;
  Sprite *first_marker;
  int old_name4;
  Sprite *second_marker;
  int old_name5;
  Sprite *third_marker;
  int old_name6;
  Sprite *fourth_marker;
  int old_name7;
  int screen_width;

  centre = &this->centre;
  engine = GetApp()->engine;
  zero = 0;
  arrow_frame = 0;
  zoom = 1;
  marker_size = 256;
  banner = new Sprite(GetApp()->game->engine);
  top_banner = banner;
  String_CreateLimited2_2((String *)&file_name, "pop_up_map.png", NULL);
  VCALL(banner, QUAD_LOAD_TEXTURE)(banner, &file_name, 1);
  old_name = file_name;
  FREE(old_name);
  app = GetApp();
  banner_width = app->game->engine->renderer->GetWidth();
  *work = 0x2a0000;
  top_banner->SetSize(0, 0, banner_width * 0x10000, *work);
  *work = 0xf20000;
  top_banner->SetTextureRect(0, 0xc80000, 0x1000000, *work);
  Sprite_SetPosition(top_banner, 0, 0);
  top_banner->is_blended = 1;
  top_banner->blend_mode = 1;
  footer = new Sprite(GetApp()->game->engine);
  bottom_banner = footer;
  String_CreateLimited2_2((String *)&file_name, "pop_up_map.png", NULL);
  VCALL(footer, QUAD_LOAD_TEXTURE)(footer, &file_name, 1);
  old_name2 = file_name;
  FREE(old_name2);
  app2 = GetApp();
  footer_width = app2->game->engine->renderer->GetWidth();
  *work = 0xa0000;
  bottom_banner->SetSize(0, 0, footer_width * 0x10000, *work);
  *work = 0xff0000;
  bottom_banner->SetTextureRect(0, 0xf50000, 0x1000000, *work);
  app3 = GetApp();
  Sprite_SetPosition(bottom_banner, 0, (app3->game->engine->renderer->GetHeight() - 22) << 16);
  bottom_banner->is_blended = 1;
  bottom_banner->blend_mode = 1;
  player_marker = new Sprite(GetApp()->game->engine);
  this->player_marker = player_marker;
  String_CreateLimited3((String *)&file_name, "radio_msg_map_menu.png", NULL);
  VCALL(player_marker, QUAD_LOAD_TEXTURE)(player_marker, &file_name, 1);
  old_name3 = file_name;
  FREE(old_name3);
  *work = 0x70000;
  this->player_marker->SetSize(0, 0, 0x70000, *work);
  *work = 0x6f0000;
  this->player_marker->SetTextureRect(0x1c0000, 0x680000, 0x230000, *work);
  this->player_marker->is_blended = 1;
  this->player_marker->blend_mode = 1;
  first_marker = new Sprite(engine);
  this->first_marker = first_marker;
  String_CreateLimited3((String *)&file_name, "radio_msg_map_menu.png", NULL);
  VCALL(first_marker, 12)(first_marker, &file_name, 1);
  old_name4 = file_name;
  FREE(old_name4);
  *work = 0x20000;
  this->first_marker->SetSize(0, 0, 0x20000, *work);
  *work = 0x7a0000;
  this->first_marker->SetTextureRect(0x250000, 0x780000, 0x270000, *work);
  this->first_marker->is_blended = 1;
  this->first_marker->blend_mode = 1;
  second_marker = new Sprite(engine);
  this->second_marker = second_marker;
  String_CreateLimited3((String *)&file_name, "radio_msg_map_menu.png", NULL);
  VCALL(second_marker, 12)(second_marker, &file_name, 1);
  old_name5 = file_name;
  FREE(old_name5);
  *work = 0x40000;
  this->second_marker->SetSize(0, 0, 0x40000, *work);
  *work = 0x800000;
  this->second_marker->SetTextureRect(0x240000, 0x7c0000, 0x280000, *work);
  this->second_marker->is_blended = 1;
  this->second_marker->blend_mode = 1;
  third_marker = new Sprite(engine);
  this->third_marker = third_marker;
  String_CreateLimited3((String *)&file_name, "radio_msg_map_menu.png", NULL);
  VCALL(third_marker, 12)(third_marker, &file_name, 1);
  old_name6 = file_name;
  FREE(old_name6);
  *work = 0x60000;
  this->third_marker->SetSize(0, 0, 0x60000, *work);
  *work = 0x880000;
  this->third_marker->SetTextureRect(0x240000, 0x820000, 0x2a0000, *work);
  this->third_marker->is_blended = 1;
  this->third_marker->blend_mode = 1;
  fourth_marker = new Sprite(engine);
  this->fourth_marker = fourth_marker;
  String_CreateLimited3((String *)&file_name, "radio_msg_map_menu.png", NULL);
  VCALL(fourth_marker, 12)(fourth_marker, &file_name, 1);
  old_name7 = file_name;
  FREE(old_name7);
  *work = 0x80000;
  this->fourth_marker->SetSize(0, 0, 0x80000, *work);
  *work = 0x940000;
  this->fourth_marker->SetTextureRect(0x240000, 0x8c0000, 0x2c0000, *work);
  this->fourth_marker->is_blended = 1;
  this->fourth_marker->blend_mode = 1;
  shade = new Quad(GetApp()->game->engine);
  help_x = 28;
  help_y = 190;
  screen_width = engine->renderer->GetWidth();
  work[1] = engine->renderer->GetHeight() * 0x10000;
  file_name = zero;
  *work = screen_width * 0x10000;
  ((Vec3 *)this)->Copy2((Vec3 *)work);
  ((Vec3 *)work)->Scale((Vec3 *)this, 32768);
  centre->Copy2((Vec3 *)work);
  visible = 1;
}

void MapScreen::AdvanceArrowFrame() {
  arrow_frame = *(unsigned short *)&arrow_frame + 1;
  if (*(unsigned short *)&arrow_frame == 4) {
    arrow_frame = 1;
  }
}

void MapScreen::LoadMapImage(unsigned int level_index, int unused) {
  int file_name;
  int name_parts[3];
  GameEngine *engine;
  Sprite *map_sprite;
  int old_name;
  Sprite *map_sprite2;
  int old_name2;
  Sprite *map_sprite3;
  int old_name3;
  Sprite *map_sprite4;
  int old_name4;
  Sprite *map_sprite5;
  int old_name5;
  Sprite *map_sprite6;
  int old_name6;
  Sprite *map_sprite7;
  int old_name7;

  engine = GetApp()->engine;
  if (this->map_sprite != NULL) {
    this->map_sprite = NULL;
  }
  this->map_sprite = new Sprite(engine);
  switch (level_index) {
  default:
    break;
  case 0:
    map_sprite7 = this->map_sprite;
    String_CreateLimited((String *)&file_name, "level_1a.png", NULL);
    map_sprite7->LoadTexture((String *)&file_name, 1);
    old_name7 = file_name;
    FREE(old_name7);
    this->map_sprite->SetSize(0, 0, 0x1000000, 0x1000000);
    break;
  case 1:
    map_sprite6 = this->map_sprite;
    String_CreateLimited((String *)&file_name, "level_1b.png", NULL);
    map_sprite6->LoadTexture((String *)&file_name, 1);
    old_name6 = file_name;
    FREE(old_name6);
    this->map_sprite->SetSize(0, 0, 0x1000000, 0x1000000);
    break;
  case 2:
    map_sprite5 = this->map_sprite;
    String_CreateLimited((String *)&file_name, "level_2a.png", NULL);
    map_sprite5->LoadTexture((String *)&file_name, 1);
    old_name5 = file_name;
    FREE(old_name5);
    this->map_sprite->SetSize(0, 0, 0x1000000, 0x1000000);
    break;
  case 3:
    map_sprite4 = this->map_sprite;
    String_CreateLimited((String *)&file_name, "level_2b.png", NULL);
    map_sprite4->LoadTexture((String *)&file_name, 1);
    old_name4 = file_name;
    FREE(old_name4);
    this->map_sprite->SetSize(0, 0, 0x1000000, 0x1000000);
    break;
  case 4:
    map_sprite3 = this->map_sprite;
    String_CreateLimited((String *)&file_name, "level_3a.png", NULL);
    map_sprite3->LoadTexture((String *)&file_name, 1);
    old_name3 = file_name;
    FREE(old_name3);
    this->map_sprite->SetSize(0, 0, 0x1000000, 0x1000000);
    break;
  case 5:
    map_sprite2 = this->map_sprite;
    String_CreateLimited((String *)&file_name, "level_3b.png", NULL);
    map_sprite2->LoadTexture((String *)&file_name, 1);
    old_name2 = file_name;
    FREE(old_name2);
    this->map_sprite->SetSize(0, 0, 0x1000000, 0x1000000);
    break;
  case 6:
    map_sprite = this->map_sprite;
    file_name = 0;
    name_parts[1] = (int)"level_4.png";
    name_parts[2] = 0;
    *name_parts = (int)"level_4.png";
    ((String *)&file_name)->AssignLimited((ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator delete[]((void *)name_parts[1]);
    }
    map_sprite->LoadTexture((String *)&file_name, 1);
    old_name = file_name;
    FREE(old_name);
    this->map_sprite->SetSize(0, 0, 0x1000000, 0x1000000);
    break;
  }
  this->map_sprite->is_blended = 1;
  this->map_sprite->blend_mode = 1;
}

void MapScreen::Open(unsigned int level_index) {
  Vec3 offset;
  Vec3 *origin;
  BrewHelpers *helpers;
  int *sector_list;
  short route;
  int index;
  unsigned short route_id;
  int origin_y;
  int player_y;
  int origin_z;
  int player_z;
  short marker_size;
  int top;
  int x;
  short size;

  origin = &player_offset;
  helpers = (BrewHelpers *)GET_HELPER();
  if ((*(Sectors *)&GetApp()->game->list_4).count == 0) {
    sector_list = (int *)&helpers->GetAppInstance()->game->list_3;
  } else {
    sector_list = (int *)&helpers->GetAppInstance()->game->list_4;
  }
  origin->Copy2((Vec3 *)(*(int *)sector_list[1] + 768));
  if (GetApp()->game->level->player->guide_arrow != NULL) {
    index = 0;
    route = GetApp()->game->level->player->guide_arrow->route;
    do {
      route_id = *(short *)((int)GetApp()->game->level->loader + index * 2 + 876);
      if (route_id == *(unsigned short *)((int)GetApp()->game->level->player->guide_arrow + route * 28 + 158)) {
        break;
      }
      index = (short)(index + 1);
    } while (index < 15);
    target_offset.Copy2((Vec3 *)((int)GetApp()->game->level->loader + index * 12 + 696));
  }
  origin_y = player_offset.y;
  player_y = centre.y;
  origin_z = player_offset.z;
  player_z = centre.z;
  offset.x = centre.x - player_offset.x;
  offset.y = player_y - origin_y;
  offset.z = player_z - origin_z;
  map_position.Copy2(&offset);
  if (level_index <= 6) {
    size = 256;
    switch (level_index) {
    case 0:
      size = 160;
      break;
    case 1:
      size = 255;
      break;
    case 2:
      size = 170;
      break;
    case 3:
      size = 218;
      break;
    case 4:
      size = 208;
      break;
    case 5:
      size = 206;
    case 6:
      break;
    }
  } else {
    size = 256;
  }
  this->marker_size = size;
  marker_size = this->marker_size;
  top = 42 - (marker_size + 46);
  zoom_base = top + 256;
  zoomed_top_limit = 42 - (marker_size * 2 + 46) + 256;
  if (map_position.x > 0xb0000) {
    x = 0xb0000;
    map_position.x = x;
  } else if (map_position.x < -1572864) {
    x = -1572864;
    map_position.x = x;
  }
  if (map_position.y < (short)(top + 256) * 0x10000) {
    map_position.y = (short)(top + 256) * 0x10000;
  }
  if (map_position.y > 0x1e0000) {
    map_position.y = 0x1e0000;
  }
  LoadMapImage(level_index, 46);
  this->level_index = (signed char)level_index;
  visible = 1;
}

int MapScreen::Render() {
  Vec3 top_left;
  Vec3 bottom_left;
  Vec3 top_right;
  Vec3 bottom_right;
  BrewHelpers *helpers;
  Level *level_number;
  int y;
  char *marker_y;
  int x;
  CameraNode *marker_x;
  int frame;
  int frame_offset;
  char *arrow_y;
  CameraNode *arrow_x;
  Level *zoomed_level_number;
  int zoomed_y;
  char *zoomed_marker_y;
  int zoomed_x;
  CameraNode *zoomed_marker_x;
  App *app;
  int close_height;
  App *app2;
  int close_width;
  App *app3;
  int legend_height;
  App *app4;
  int legend_width;
  App *app5;
  int legend_x;

  if (visible != 0) {
    Sprite_SetPosition(map_sprite, map_position.x, map_position.y);
    map_sprite->SpriteRender(0);
    AdvanceArrowFrame();
    helpers = (BrewHelpers *)GET_HELPER();
    if (*(unsigned short *)&zoom == 1) {
      level_number = (Level *)helpers->GetAppInstance()->game->level_number;
      y = map_position.y;
      x = map_position.x;
      if (level_number != NULL) {
        marker_y = (char *)(y + target_offset.y);
        marker_x = (CameraNode *)(x + target_offset.x);
      } else {
        marker_y = (char *)(y + 0x6e0000);
        marker_x = (CameraNode *)(x + 0x190000);
      }
      Sprite_SetPosition(player_marker, (int)marker_x, (int)marker_y);
      frame = arrow_frame;
      frame_offset = frame - 1;
      arrow_y = (char *)(map_position.y + player_offset.y - frame_offset * 0x10000);
      arrow_x = (CameraNode *)(map_position.x + player_offset.x);
    } else {
      zoomed_level_number = (Level *)helpers->GetAppInstance()->game->level_number;
      zoomed_y = map_position.y;
      zoomed_x = map_position.x;
      if (zoomed_level_number != NULL) {
        zoomed_marker_y = (char *)(zoomed_y + target_offset.y * 2);
        zoomed_marker_x = (CameraNode *)(zoomed_x + target_offset.x * 2);
      } else {
        zoomed_marker_y = (char *)(zoomed_y + 0xdc0000);
        zoomed_marker_x = (CameraNode *)(zoomed_x + 0x320000);
      }
      Sprite_SetPosition(player_marker, (int)zoomed_marker_x, (int)zoomed_marker_y);
      frame = arrow_frame;
      frame_offset = frame - 1;
      arrow_y = (char *)(map_position.y + player_offset.y * 2 - frame_offset * 0x10000);
      arrow_x = (CameraNode *)(map_position.x + player_offset.x * 2);
    }
    Sprite_SetPosition((Quad *)*(int *)((int)this + frame * 4 + 84), (int)arrow_x - frame_offset * 0x10000,
                       (int)arrow_y);
    ((Quad *)*(int *)((int)this + arrow_frame * 4 + 84))->SpriteRender(0);
    player_marker->SpriteRender(0);
    top_banner->SpriteRender(0);
    top_left.x = 0;
    top_left.y = 0xf00000;
    top_left.z = 0;
    bottom_left.x = 0;
    bottom_left.y = 0x12c0000;
    bottom_left.z = 0;
    top_right.x = 0x1000000;
    top_right.y = 0xf00000;
    bottom_right.x = 0x1000000;
    bottom_right.y = 0x12c0000;
    top_right.z = 0;
    bottom_right.z = 0;
    shade->SetCorners(&top_left, &bottom_left, &top_right, &bottom_right);
    shade->SetColour(1, 1, 1, 1);
    shade->Render();
    bottom_banner->SpriteRender(0);
    GetApp()->game->level->pause_menu->radio_icon->SpriteRender(0);
    GetApp()->game->text->DrawText("Use the 2, 4, 6, 8 keys to move up, left,", help_x - 15, help_y + 55, 10, 0);
    GetApp()->game->text->DrawText("right and down respectively to explore the", help_x - 15, help_y + 65, 10, 0);
    GetApp()->game->text->DrawText("map. Use 0 key to zoom in and out.", help_x - 15, help_y + 75, 10, 0);
    GetApp()->game->text->DrawText("MAP", 44, 17, 15, 0);
    app = GetApp();
    close_height = app->game->engine->renderer->GetHeight();
    app2 = GetApp();
    close_width = app2->game->engine->renderer->GetWidth();
    GetApp()->game->text->DrawText("CLOSE (RSK)", close_width - 75, close_height - 12, 10, 0);
    app3 = GetApp();
    legend_height = app3->game->engine->renderer->GetHeight();
    app4 = GetApp();
    legend_width = app4->game->engine->renderer->GetWidth();
    app5 = GetApp();
    legend_x = legend_width - app5->game->engine->renderer->GetWidth() + 2;
    GetApp()->game->text->DrawText("LEGEND (LSK)", legend_x, legend_height - 12, 10, 0);
  }
  return 1;
}

int MapScreen::Update(int elapsed) {
  Vec3 *origin;
  BrewHelpers *helpers;
  int *sector_list;
  short route;
  int index;
  unsigned short route_id;
  App *app;
  int zoomed_y;
  unsigned int zoom_delta;
  unsigned short zoom_base;
  App *app2;
  int scroll_y;
  signed char at_bottom;
  App *app3;
  unsigned short top_limit;
  int up_scroll_y;
  App *app4;
  int scroll_x;
  signed char at_right;
  App *app5;
  App *app6;
  int zoomed_scroll_y;
  signed char zoomed_at_bottom;
  App *app7;
  unsigned short zoomed_top_limit;
  int zoomed_up_scroll_y;
  App *app8;
  int zoomed_right_x;
  App *app9;
  int zoomed_scroll_x;
  signed char zoomed_at_left;
  App *app10;

  origin = &player_offset;
  helpers = (BrewHelpers *)GET_HELPER();
  if ((*(Sectors *)&GetApp()->game->list_4).count == 0) {
    sector_list = (int *)&helpers->GetAppInstance()->game->list_3;
  } else {
    sector_list = (int *)&helpers->GetAppInstance()->game->list_4;
  }
  origin->Copy2((Vec3 *)(*(int *)sector_list[1] + 768));
  if (GetApp()->game->level->player->guide_arrow != NULL) {
    index = 0;
    route = GetApp()->game->level->player->guide_arrow->route;
    do {
      route_id = *(short *)((int)GetApp()->game->level->loader + index * 2 + 876);
      if (route_id == *(unsigned short *)((int)GetApp()->game->level->player->guide_arrow + route * 28 + 158)) {
        break;
      }
      index = (short)(index + 1);
    } while (index < 15);
    target_offset.Copy2((Vec3 *)((int)GetApp()->game->level->loader + index * 12 + 696));
  }
  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_0) != 0) {
    if (*(unsigned short *)&zoom == 1) {
      zoom = 2;
      map_sprite->SetSize(0, 0, 0x2000000, 0x2000000);
      map_position.x = -9437184;
      if (map_position.y != this->zoom_base * 0x10000) {
        zoomed_y = ((map_position.y >> 16) - this->zoom_base) * 2 + *(unsigned short *)&this->zoomed_top_limit;
      } else {
        zoomed_y = *(unsigned short *)&this->zoomed_top_limit;
      }
      map_position.y = zoomed_y * 0x10000;
    } else {
      zoom = 1;
      map_sprite->SetSize(0, 0, 0x1000000, 0x1000000);
      map_position.x = 0xb0000;
      if (level_index == 0) {
        map_position.y = 0x1e0000;
      } else {
        if (map_position.y != this->zoomed_top_limit * 0x10000) {
          zoom_delta = (map_position.y >> 16) - this->zoomed_top_limit;
          zoom_base = this->zoom_base;
          zoomed_y = zoom_base + ((int)(zoom_delta + (zoom_delta >> 31)) >> 1);
        } else {
          zoomed_y = *(unsigned short *)&this->zoom_base;
        }
        map_position.y = zoomed_y * 0x10000;
      }
    }
    GetApp()->game->QueueKeyRelease(KEY_0);
  }
  if (visible != 0) {
    if (*(unsigned short *)&zoom == 1) {
      app2 = GetApp();
      scroll_y = app2->game->input->IsKeyDown(KEY_2);
      at_bottom = scroll_y >= 0;
      if (scroll_y != 0) {
        scroll_y = map_position.y;
        at_bottom = scroll_y >= 0x1e0000;
      }
      if (!at_bottom) {
        map_position.y = scroll_y + 0x60000;
      }
      app3 = GetApp();
      if (app3->game->input->IsKeyDown(KEY_8) != 0) {
        top_limit = this->zoom_base;
        up_scroll_y = map_position.y;
        if (up_scroll_y > top_limit * 0x10000) {
          map_position.y = up_scroll_y - 0x60000;
        }
      }
      app4 = GetApp();
      scroll_x = app4->game->input->IsKeyDown(KEY_4);
      at_right = scroll_x >= 0;
      if (scroll_x != 0) {
        scroll_x = map_position.x;
        at_right = scroll_x >= 0xb0000;
      }
      if (!at_right) {
        map_position.x = scroll_x + 0x60000;
      }
      app5 = GetApp();
      if (app5->game->input->IsKeyDown(KEY_6) != 0) {
        if (map_position.x > -1572864) {
          map_position.x -= 0x60000;
        } else {
        clamp_left:;
          if (map_position.x < -1572864) {
            map_position.x = -1572864;
          }
          goto clamp_vertical;
        }
      }
      if (map_position.x > 0xb0000) {
        map_position.x = 0xb0000;
      } else {
        goto clamp_left;
      }
    clamp_vertical:;
      if (map_position.y < this->zoom_base * 0x10000) {
        map_position.y = this->zoom_base * 0x10000;
      }
      if (map_position.y > 0x1e0000) {
        map_position.y = 0x1e0000;
      }
    } else if (*(unsigned short *)&zoom == 2) {
      app6 = GetApp();
      zoomed_scroll_y = app6->game->input->IsKeyDown(KEY_2);
      zoomed_at_bottom = zoomed_scroll_y >= 0;
      if (zoomed_scroll_y != 0) {
        zoomed_scroll_y = map_position.y;
        zoomed_at_bottom = zoomed_scroll_y >= 0x1e0000;
      }
      if (!zoomed_at_bottom) {
        map_position.y = zoomed_scroll_y + 0x60000;
      }
      app7 = GetApp();
      if (app7->game->input->IsKeyDown(KEY_8) != 0) {
        zoomed_top_limit = this->zoomed_top_limit;
        zoomed_up_scroll_y = map_position.y;
        if (zoomed_up_scroll_y > zoomed_top_limit * 0x10000) {
          map_position.y = zoomed_up_scroll_y - 0x60000;
        }
      }
      app8 = GetApp();
      if (app8->game->input->IsKeyDown(KEY_6) != 0) {
        zoomed_right_x = map_position.x;
        if (zoomed_right_x > -18350080) {
          map_position.x = zoomed_right_x - 0x60000;
        }
      }
      app9 = GetApp();
      zoomed_scroll_x = app9->game->input->IsKeyDown(KEY_4);
      zoomed_at_left = zoomed_scroll_x >= 0;
      if (zoomed_scroll_x != 0) {
        zoomed_scroll_x = map_position.x;
        zoomed_at_left = zoomed_scroll_x >= 0xb0000;
      }
      if (!zoomed_at_left) {
        map_position.x = zoomed_scroll_x + 0x60000;
      }
      if (map_position.x > 0xb0000) {
        map_position.x = 0xb0000;
      } else if (map_position.x < -18350080) {
        map_position.x = -18350080;
      }
      if (map_position.y < this->zoomed_top_limit * 0x10000) {
        map_position.y = this->zoomed_top_limit * 0x10000;
      }
      if (map_position.y > 0x1e0000) {
        map_position.y = 0x1e0000;
      }
    }
  }
  app10 = GetApp();
  if (app10->game->input->IsKeyDown(KEY_SOFT_LEFT) != 0) {
    GetApp()->game->level->pause_menu->page = 27;
    GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
  }
  return 1;
}

MapScreen::~MapScreen() {
  int marker_index;
  Slot2 *slot;
  int *marker;
  int *doomed;

  if (map_sprite != NULL) {
    delete map_sprite;
    map_sprite = NULL;
  }
  if (top_banner != NULL) {
    delete top_banner;
    top_banner = NULL;
  }
  if (bottom_banner != NULL) {
    delete bottom_banner;
    bottom_banner = NULL;
  }
  if (unknown_68 != NULL) {
    VCALL(unknown_68, OBJECT_DESTROY)(unknown_68, 1);
    unknown_68 = NULL;
  }
  if (shade != NULL) {
    delete shade;
    shade = NULL;
  }
  if (player_marker != NULL) {
    delete player_marker;
    player_marker = NULL;
  }
  marker_index = 0;
  do {
    slot = (Slot2 *)((int)this + marker_index * 4);
    marker = (int *)slot->effect_slot.unknown_0;
    if (marker != NULL) {
      doomed = marker;
      marker = (int *)VCALL(doomed, OBJECT_DESTROY)(doomed, 1);
      slot->effect_slot.unknown_0 = 0;
    }
    marker_index++;
  } while (marker_index < 4);
}
