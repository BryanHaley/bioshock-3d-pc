// The pipe puzzle for hacking machines.

#include "bioshock.h"

// Builds every picture the hacking game needs and reads its tile descriptions.
HackingGame *HackingGame_Create(HackingGame *hacking) {
  int path[2];
  int source[2];
  char *file_name;
  int shade_corner_4[2];
  Vec3 shade_corner_3;
  Vec3 shade_corner_2;
  int tile_path;
  int corner_x;
  Position corner;
  int scratch[62];
  Engine *engine;
  Quad *backdrop;
  int finished_backdrop_name;
  int backdrop_height;
  int backdrop_width;
  Quad *second_backdrop;
  int finished_tiles_name;
  int second_height;
  int second_width;
  Quad *pipes_screen;
  int finished_pipes_name;
  int pipes_height;
  int pipes_width;
  Quad *cursor;
  int finished_cursor_name;
  Quad *entry_arrow;
  int finished_entry_name;
  Quad *exit_arrow;
  int finished_exit_name;
  Quad *flash;
  int finished_flash_name;
  Quad *menu_panel;
  int finished_menu_name;
  App *app;
  Quad *highlight;
  int finished_highlight_name;
  Quad *button;
  int finished_button_name;
  Quad *speed_marker;
  int finished_marker_name;
  WalletSprite *wallet;
  int finished_wallet_name;
  App *app2;
  int screen_height;
  int wallet_height;
  App *app3;
  TutorialSprite *tutorial;
  int finished_tutorial_name;
  TutorialSprite *last_tutorial;
  int finished_last_tutorial_name;
  ResultPanel *result_panel;
  int finished_result_name;
  App *app4;
  int result_screen_height;
  int result_height;
  App *app5;
  App *app6;
  int shade_screen_width;
  int shade_panel_width;
  App *app7;
  App *app8;
  int second_screen_width;
  int second_panel_width;
  App *app9;
  App *app10;
  int third_screen_width;
  int third_panel_width;
  App *app11;
  App *app12;
  int fourth_screen_width;
  int fourth_panel_width;
  App *app13;
  App *app14;
  int shade_height;
  App *app15;
  SisterPicture *sister_picture;
  int finished_sister_name;
  int panel_y;
  Quad *held_sprite;
  int finished_held_name;
  Quad *held_flow_sprite;
  int finished_held_flow_name;
  int column;
  Quad *tile_sprite;
  int row;
  PipeTile *tile;
  int finished_tile_name;
  Quad *tile_flow_sprite;
  int finished_tile_flow_name;
  Quad *tile_cover_sprite;
  int finished_tile_cover_name;
  TileSprite *tile_extra_sprite;
  int finished_tile_extra_name;
  AnyData *description_count;
  int i;
  int description;

  if (hacking == NULL) {
    hacking = (HackingGame *)operator_new(10108);
    if (hacking == NULL) {
      hacking = NULL;
      return hacking;
    }
  }
  Array_Construct((int)hacking + 1752, (int)hacking + 4632, 80, (int)HackingTile_Initialise);
  HackingTile_Initialise((Tile *)((int)hacking + 4632));
  engine = GetApp()->engine;
  backdrop = (Quad *)Sprite_Create(NULL, engine);
  hacking->backdrop = backdrop;
  *path = 0;
  *source = (int)"hack_bg.png";
  source[1] = 0;
  file_name = "hack_bg.png";
  String_AssignLimited((String *)path, (ImageSource *)&file_name, 0);
  if (source[1] != 0) {
    operator_delete_array(*source);
  }
  VCALL(backdrop, QUAD_LOAD_TEXTURE)(backdrop, path, 1);
  finished_backdrop_name = *path;
  FREE(finished_backdrop_name);
  backdrop_height = VCALL(engine->renderer, RENDERER_GET_HEIGHT)(engine->renderer);
  backdrop_width = VCALL(engine->renderer, RENDERER_GET_WIDTH)(engine->renderer);
  *scratch = backdrop_height * 0x10000;
  Sprite_SetSize(hacking->backdrop, 0, 0, backdrop_width * 0x10000, *scratch);
  Sprite_SetPosition(hacking->backdrop, 0, 0);
  second_backdrop = (Quad *)Sprite_Create(NULL, engine);
  hacking->quad = second_backdrop;
  String_CreateFromTextC((String *)path, "hack_tiles_25x25.png", NULL);
  VCALL(second_backdrop, QUAD_LOAD_TEXTURE)(second_backdrop, path, 1);
  finished_tiles_name = *path;
  FREE(finished_tiles_name);
  second_height = VCALL(engine->renderer, RENDERER_GET_HEIGHT)(engine->renderer);
  second_width = VCALL(engine->renderer, RENDERER_GET_WIDTH)(engine->renderer);
  *scratch = second_height * 0x10000;
  Sprite_SetSize(hacking->quad, 0, 0, second_width * 0x10000, *scratch);
  pipes_screen = (Quad *)Sprite_Create(NULL, engine);
  hacking->quad_2 = pipes_screen;
  String_CreateFromTextF((String *)path, "hack_screen_pipes.png", NULL);
  VCALL(pipes_screen, QUAD_LOAD_TEXTURE)(pipes_screen, path, 1);
  finished_pipes_name = *path;
  FREE(finished_pipes_name);
  pipes_height = VCALL(engine->renderer, RENDERER_GET_HEIGHT)(engine->renderer);
  pipes_width = VCALL(engine->renderer, RENDERER_GET_WIDTH)(engine->renderer);
  *scratch = pipes_height * 0x10000;
  Sprite_SetSize(hacking->quad_2, 0, 0, pipes_width * 0x10000, *scratch);
  cursor = (Quad *)Sprite_Create(NULL, engine);
  hacking->cursor_sprite = cursor;
  String_CreateFromTextC((String *)path, "hack_tiles_25x25.png", NULL);
  VCALL(cursor, QUAD_LOAD_TEXTURE)(cursor, path, 1);
  finished_cursor_name = *path;
  FREE(finished_cursor_name);
  *scratch = 0x170000;
  Sprite_SetSize(hacking->cursor_sprite, 0, 0, 0x1b0000, *scratch);
  *scratch = 8192000;
  Sprite_SetTextureRect(hacking->cursor_sprite, 0x4b0000, 0x640000, 0x640000, *scratch);
  hacking->cursor_sprite->is_blended = 1;
  hacking->cursor_sprite->blend_mode = 1;
  entry_arrow = (Quad *)Sprite_Create(NULL, engine);
  hacking->entry_arrow = entry_arrow;
  String_CreateFromTextC((String *)path, "hack_tiles_25x25.png", NULL);
  VCALL(entry_arrow, QUAD_LOAD_TEXTURE)(entry_arrow, path, 1);
  finished_entry_name = *path;
  FREE(finished_entry_name);
  *scratch = 0x190000;
  Sprite_SetSize(hacking->entry_arrow, 0, 0, 0x190000, *scratch);
  *scratch = 0xaf0000;
  Sprite_SetTextureRect(hacking->entry_arrow, 0x4b0000, 0x960000, 0x640000, *scratch);
  hacking->entry_arrow->is_blended = 1;
  hacking->entry_arrow->blend_mode = 1;
  exit_arrow = (Quad *)Sprite_Create(NULL, engine);
  hacking->exit_arrow = exit_arrow;
  String_CreateFromTextC((String *)path, "hack_tiles_25x25.png", NULL);
  VCALL(exit_arrow, QUAD_LOAD_TEXTURE)(exit_arrow, path, 1);
  finished_exit_name = *path;
  FREE(finished_exit_name);
  *scratch = 0x190000;
  Sprite_SetSize(hacking->exit_arrow, 0, 0, 0x190000, *scratch);
  hacking->exit_arrow->is_blended = 1;
  hacking->exit_arrow->blend_mode = 1;
  flash = (Quad *)Sprite_Create(NULL, engine);
  hacking->flash_sprite = flash;
  String_CreateFromTextC((String *)path, "hack_tiles_25x25.png", NULL);
  VCALL(flash, QUAD_LOAD_TEXTURE)(flash, path, 1);
  finished_flash_name = *path;
  FREE(finished_flash_name);
  *scratch = 0x170000;
  Sprite_SetSize(hacking->flash_sprite, 0, 0, 0x1b0000, *scratch);
  *scratch = 0x640000;
  Sprite_SetTextureRect(hacking->flash_sprite, 0, 0x4b0000, 0x190000, *scratch);
  hacking->flash_sprite->is_blended = 1;
  hacking->flash_sprite->blend_mode = 1;
  menu_panel = (Quad *)Sprite_Create(NULL, engine);
  hacking->menu_panel = menu_panel;
  String_CreateFromTextF((String *)path, "hack_screen_pipes.png", NULL);
  VCALL(menu_panel, QUAD_LOAD_TEXTURE)(menu_panel, path, 1);
  finished_menu_name = *path;
  FREE(finished_menu_name);
  *scratch = 0x9c0000;
  Sprite_SetTextureRect(hacking->menu_panel, 0x10000, 0, 0xd20000, *scratch);
  *scratch = 0x9c0000;
  Sprite_SetSize(hacking->menu_panel, 0, 0, 0xd10000, *scratch);
  app = GetApp();
  Sprite_SetPosition(
      hacking->menu_panel, 0x10000,
      ((VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer) - (hacking->menu_panel->height >> 16)) >>
       1) *
          0x10000);
  hacking->menu_panel->is_blended = 1;
  hacking->menu_panel->blend_mode = 1;
  highlight = (Quad *)Sprite_Create(NULL, engine);
  hacking->button_highlight = highlight;
  String_CreateFromTextF((String *)path, "hack_screen_pipes.png", NULL);
  VCALL(highlight, QUAD_LOAD_TEXTURE)(highlight, path, 1);
  finished_highlight_name = *path;
  FREE(finished_highlight_name);
  *scratch = 0xb00000;
  Sprite_SetTextureRect(hacking->button_highlight, 0x30000, 0x9e0000, 0x680000, *scratch);
  Sprite_SetPosition(hacking->button_highlight, 0, 0);
  hacking->button_highlight->is_blended = 1;
  hacking->button_highlight->blend_mode = 1;
  button = (Quad *)Sprite_Create(NULL, engine);
  hacking->button_sprite = button;
  String_CreateFromTextF((String *)path, "hack_screen_pipes.png", NULL);
  VCALL(button, QUAD_LOAD_TEXTURE)(button, path, 1);
  finished_button_name = *path;
  FREE(finished_button_name);
  *scratch = 0xb00000;
  Sprite_SetTextureRect(hacking->button_sprite, 0x6c0000, 0x9e0000, 0xd20000, *scratch);
  Sprite_SetPosition(hacking->button_sprite, 0, 0);
  hacking->button_sprite->is_blended = 1;
  hacking->button_sprite->blend_mode = 1;
  speed_marker = (Quad *)Sprite_Create(NULL, engine);
  hacking->speed_marker = speed_marker;
  String_CreateFromTextF((String *)path, "hack_screen_pipes.png", NULL);
  VCALL(speed_marker, QUAD_LOAD_TEXTURE)(speed_marker, path, 1);
  finished_marker_name = *path;
  FREE(finished_marker_name);
  *scratch = 0xf0000;
  Sprite_SetTextureRect(hacking->speed_marker, 0xd40000, 0x40000, 0xd90000, *scratch);
  *scratch = 0xb0000;
  Sprite_SetSize(hacking->speed_marker, 0, 0, 0x50000, *scratch);
  Sprite_SetPosition(hacking->speed_marker, 0, 0);
  hacking->speed_marker->is_blended = 1;
  hacking->speed_marker->blend_mode = 1;
  wallet = (WalletSprite *)Sprite_Create(NULL, GetApp()->game->engine);
  hacking->wallet_sprite = wallet;
  String_CreateFromTextC((String *)path, "dollers_adams_gb.png", NULL);
  VCALL(wallet, QUAD_LOAD_TEXTURE)(wallet, path, 1);
  finished_wallet_name = *path;
  FREE(finished_wallet_name);
  *scratch = 0x220000;
  Sprite_SetSize((Quad *)hacking->wallet_sprite, 0, 0, 0x380000, *scratch);
  *scratch = 0x220000;
  Sprite_SetTextureRect((Quad *)hacking->wallet_sprite, 0, 0, 0x380000, *scratch);
  app2 = GetApp();
  screen_height = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer);
  wallet_height = hacking->wallet_sprite->unknown_f0;
  app3 = GetApp();
  Sprite_SetPosition((Quad *)hacking->wallet_sprite,
                     (VCALL(app3->game->renderer, RENDERER_GET_WIDTH)(app3->game->renderer) - 10 -
                      (hacking->wallet_sprite->unknown_ec >> 16)) *
                         0x10000,
                     ((screen_height >> 1) - (wallet_height >> 16)) * 0x10000);
  hacking->wallet_sprite->unknown_b8 = 1;
  hacking->wallet_sprite->unknown_bc = 1;
  tutorial = (TutorialSprite *)Sprite_Create(NULL, engine);
  hacking->tutorial_sprite = tutorial;
  String_CreateFromTextF((String *)path, "hack_game_help_01.png", NULL);
  VCALL(tutorial, QUAD_LOAD_TEXTURE)(tutorial, path, 0);
  finished_tutorial_name = *path;
  FREE(finished_tutorial_name);
  *scratch = 0x7f0000;
  Sprite_SetTextureRect((Quad *)hacking->tutorial_sprite, 0, 0, 0xde0000, *scratch);
  *scratch = 0x7f0000;
  Sprite_SetSize((Quad *)hacking->tutorial_sprite, 0, 0, 0xde0000, *scratch);
  Sprite_SetPosition((Quad *)hacking->tutorial_sprite, 0, 0);
  hacking->tutorial_sprite->unknown_b8 = 1;
  hacking->tutorial_sprite->unknown_bc = 1;
  last_tutorial = (TutorialSprite *)Sprite_Create(NULL, engine);
  hacking->last_tutorial_sprite = last_tutorial;
  *path = 0;
  *source = (int)"hack_vm_hp_loot.png";
  source[1] = 0;
  file_name = "hack_vm_hp_loot.png";
  String_AssignLimited((String *)path, (ImageSource *)&file_name, 0);
  if (source[1] != 0) {
    operator_delete_array(*source);
  }
  VCALL(last_tutorial, QUAD_LOAD_TEXTURE)(last_tutorial, path, 1);
  finished_last_tutorial_name = *path;
  FREE(finished_last_tutorial_name);
  *scratch = 0x800000;
  Sprite_SetTextureRect((Quad *)hacking->last_tutorial_sprite, 0, 0, 0xde0000, *scratch);
  *scratch = 0x800000;
  Sprite_SetSize((Quad *)hacking->last_tutorial_sprite, 0, 0, 0xde0000, *scratch);
  Sprite_SetPosition((Quad *)hacking->last_tutorial_sprite, 0, 0);
  hacking->last_tutorial_sprite->unknown_b8 = 1;
  hacking->last_tutorial_sprite->unknown_bc = 1;
  result_panel = (ResultPanel *)Sprite_Create(NULL, engine);
  hacking->result_panel = result_panel;
  String_CreateFromTextC((String *)path, "vc_lil_sis_pipes.png", NULL);
  VCALL(result_panel, QUAD_LOAD_TEXTURE)(result_panel, path, 1);
  finished_result_name = *path;
  FREE(finished_result_name);
  *scratch = 0x9f0000;
  Sprite_SetTextureRect((Quad *)hacking->result_panel, 0, 0, 0x1000000, *scratch);
  *scratch = 0x9f0000;
  Sprite_SetSize((Quad *)hacking->result_panel, 0, 0, 0x1000000, *scratch);
  app4 = GetApp();
  result_screen_height = VCALL(app4->game->renderer, RENDERER_GET_HEIGHT)(app4->game->renderer);
  result_height = hacking->result_panel->unknown_f0;
  app5 = GetApp();
  Sprite_SetPosition((Quad *)hacking->result_panel,
                     (VCALL(app5->game->renderer, RENDERER_GET_WIDTH)(app5->game->renderer) -
                      (hacking->result_panel->unknown_ec >> 16)) *
                             0x10000 >>
                         1,
                     (result_screen_height - (result_height >> 16)) * 0x10000 >> 1);
  hacking->result_panel->unknown_b8 = 1;
  hacking->result_panel->unknown_bc = 1;
  hacking->result_animation = Quad_Create(NULL, GetApp()->game->engine);
  app6 = GetApp();
  shade_screen_width = VCALL(app6->game->renderer, RENDERER_GET_WIDTH)(app6->game->renderer);
  shade_panel_width = hacking->result_panel->unknown_ec;
  app7 = GetApp();
  source[1] = (VCALL(app7->game->renderer, RENDERER_GET_HEIGHT)(app7->game->renderer) -
               (hacking->result_panel->unknown_f0 >> 16)) *
                  0x10000 >>
              1;
  *path = 0;
  *source = (shade_screen_width - (shade_panel_width >> 16)) * 0x10000 >> 1;
  app8 = GetApp();
  second_screen_width = VCALL(app8->game->renderer, RENDERER_GET_WIDTH)(app8->game->renderer);
  second_panel_width = hacking->result_panel->unknown_ec;
  app9 = GetApp();
  shade_corner_4[1] = ((VCALL(app9->game->renderer, RENDERER_GET_HEIGHT)(app9->game->renderer) -
                        (hacking->result_panel->unknown_f0 >> 16)) >>
                       (hacking->result_panel->unknown_f0 >> 16) + 1) *
                      0x10000;
  file_name = NULL;
  *shade_corner_4 = (second_screen_width - (second_panel_width >> 16)) * 0x10000 >> 1;
  app10 = GetApp();
  third_screen_width = VCALL(app10->game->renderer, RENDERER_GET_WIDTH)(app10->game->renderer);
  third_panel_width = hacking->result_panel->unknown_ec;
  app11 = GetApp();
  shade_corner_3.y = (VCALL(app11->game->renderer, RENDERER_GET_HEIGHT)(app11->game->renderer) -
                      (hacking->result_panel->unknown_f0 >> 16)) *
                         0x10000 >>
                     1;
  shade_corner_3.z = 0;
  shade_corner_3.x = ((third_screen_width - (third_panel_width >> 16)) >> (third_panel_width >> 16) + 1) * 0x10000;
  app12 = GetApp();
  fourth_screen_width = VCALL(app12->game->renderer, RENDERER_GET_WIDTH)(app12->game->renderer);
  fourth_panel_width = hacking->result_panel->unknown_ec;
  app13 = GetApp();
  shade_corner_2.y = ((VCALL(app13->game->renderer, RENDERER_GET_HEIGHT)(app13->game->renderer) -
                       (hacking->result_panel->unknown_f0 >> 16)) >>
                      (hacking->result_panel->unknown_f0 >> 16) + 1) *
                     0x10000;
  shade_corner_2.z = 0;
  shade_corner_2.x = ((fourth_screen_width - (fourth_panel_width >> 16)) >> (fourth_panel_width >> 16) + 1) * 0x10000;
  Quad_SetTranslation(hacking->result_animation, 0, 0, 0);
  *scratch = 0;
  Quad_SetColour(hacking->result_animation, 54480, 34374, 10377, *scratch);
  *scratch = (int)shade_corner_4;
  Quad_SetCorners(hacking->result_animation, (Vec3 *)source, &shade_corner_2, &shade_corner_3, (Vec3 *)*scratch);
  app14 = GetApp();
  shade_height = VCALL(app14->game->engine->renderer, RENDERER_GET_HEIGHT)(app14->game->engine->renderer);
  app15 = GetApp();
  Quad_SetScale(hacking->result_animation,
                VCALL(app15->game->engine->renderer, RENDERER_GET_WIDTH)(app15->game->engine->renderer) * 0x10000,
                shade_height * 0x10000, 0x10000);
  hacking->result_animation->blend_mode = 1;
  hacking->result_animation->is_blended = 1;
  sister_picture = (SisterPicture *)Sprite_Create(NULL, engine);
  hacking->sister_picture = sister_picture;
  String_CreateFromTextC((String *)&tile_path, "vc_lil_sis_pipes.png", NULL);
  VCALL(sister_picture, ENTITY_HANDLE_MESSAGE)(sister_picture, &tile_path, 1);
  finished_sister_name = tile_path;
  FREE(finished_sister_name);
  *scratch = 0x9f0000;
  Sprite_SetTextureRect((Quad *)hacking->sister_picture, 0, 0, 0x1000000, *scratch);
  *scratch = 0x9f0000;
  Sprite_SetSize((Quad *)hacking->sister_picture, 0, 0, 0x1000000, *scratch);
  Sprite_GetPosition(&corner, (AdamSprite *)hacking->result_panel);
  panel_y = corner.y;
  Sprite_GetPosition((Position *)&corner_x, (AdamSprite *)hacking->result_panel);
  Sprite_SetPosition((Quad *)hacking->sister_picture, (corner_x >> 16) + 30 << 16, (panel_y >> 16) + 30 << 16);
  hacking->sister_picture->unknown_b8 = 1;
  hacking->sister_picture->unknown_bc = 1;
  held_sprite = (Quad *)Sprite_Create(NULL, engine);
  hacking->held_tile_sprite = held_sprite;
  String_CreateFromTextC((String *)&tile_path, "hack_tiles_25x25.png", NULL);
  VCALL(held_sprite, QUAD_LOAD_TEXTURE)(held_sprite, &tile_path, 1);
  finished_held_name = tile_path;
  FREE(finished_held_name);
  *scratch = 0x170000;
  Sprite_SetSize(hacking->held_tile_sprite, 0, 0, 0x1b0000, *scratch);
  *scratch = 0x190000;
  Sprite_SetTextureRect(hacking->held_tile_sprite, 0, 0, 0x190000, *scratch);
  Sprite_SetPosition(hacking->held_tile_sprite, 0x340000, 0xa70000);
  hacking->held_tile_sprite->is_blended = 1;
  hacking->held_tile_sprite->blend_mode = 1;
  held_flow_sprite = (Quad *)Sprite_Create(NULL, engine);
  hacking->held_flow_sprite = held_flow_sprite;
  String_CreateFromTextC((String *)&tile_path, "hack_tiles_25x25.png", NULL);
  VCALL(held_flow_sprite, QUAD_LOAD_TEXTURE)(held_flow_sprite, &tile_path, 1);
  finished_held_flow_name = tile_path;
  FREE(finished_held_flow_name);
  *scratch = 0x170000;
  Sprite_SetSize(hacking->held_flow_sprite, 0, 0, 0x1b0000, *scratch);
  *scratch = 0x320000;
  Sprite_SetTextureRect(hacking->held_flow_sprite, 0, 0x190000, 0x190000, *scratch);
  Sprite_SetPosition(hacking->held_flow_sprite, 0x340000, 0xa70000);
  hacking->held_flow_sprite->is_blended = 1;
  hacking->held_flow_sprite->blend_mode = 1;
  column = 0;
  do {
    path[1] = (int)&hacking->column_tiles[column];
    row = 0;
    do {
      tile_sprite = (Quad *)Sprite_Create(NULL, engine);
      tile = (PipeTile *)(path[1] + row * 80);
      tile->sprite_2 = tile_sprite;
      String_CreateFromTextC((String *)&tile_path, "hack_tiles_25x25.png", NULL);
      VCALL(tile_sprite, QUAD_LOAD_TEXTURE)(tile_sprite, &tile_path, 1);
      finished_tile_name = tile_path;
      FREE(finished_tile_name);
      tile_flow_sprite = (Quad *)Sprite_Create(NULL, engine);
      tile->flow_sprite = tile_flow_sprite;
      String_CreateFromTextC((String *)&tile_path, "hack_tiles_25x25.png", NULL);
      VCALL(tile_flow_sprite, QUAD_LOAD_TEXTURE)(tile_flow_sprite, &tile_path, 1);
      finished_tile_flow_name = tile_path;
      FREE(finished_tile_flow_name);
      tile_cover_sprite = (Quad *)Sprite_Create(NULL, engine);
      tile->cover_sprite = tile_cover_sprite;
      String_CreateFromTextC((String *)&tile_path, "hack_tiles_25x25.png", NULL);
      VCALL(tile_cover_sprite, QUAD_LOAD_TEXTURE)(tile_cover_sprite, &tile_path, 1);
      finished_tile_cover_name = tile_path;
      FREE(finished_tile_cover_name);
      tile_extra_sprite = (TileSprite *)Sprite_Create(NULL, engine);
      tile->tile_sprite = tile_extra_sprite;
      String_CreateFromTextC((String *)&tile_path, "hack_tiles_25x25.png", NULL);
      VCALL(tile_extra_sprite, QUAD_LOAD_TEXTURE)(tile_extra_sprite, &tile_path, 1);
      finished_tile_extra_name = tile_path;
      FREE(finished_tile_extra_name);
      row = (short)(row + 1);
    } while (row < 6);
    column = (short)(column + 1);
  } while (column < 6);
  hacking->unknown_1319 = 0;
  hacking->menu_selection = 0;
  TextFile_Create((TextFile *)scratch);
  if (TextFile_Open((TextFile *)scratch, "minigame_tile.txt") != NULL) {
    description_count = TextFile_ReadInt((TextFile *)scratch);
    for (i = 1; i <= (short)(int)description_count; i++) {
      description = i * 251 + (int)hacking;
      TextFile_ReadLine((TextFile *)scratch, (char *)(description + 7114), 50);
      TextFile_ReadLine((TextFile *)scratch, (char *)(description + 6914), 1000);
    }
  }
  hacking->result = 0;
  hacking->is_menu_open = 1;
  hacking->unknown_2769 = 0;
  hacking->option_count = 0;
  hacking->tutorial_page = 0;
  hacking->is_overloaded = 0;
  hacking->is_alarm_triggered = 0;
  hacking->unknown_276c = 0;
  hacking->unknown_12c4 = 80;
  hacking->unknown_12c0 = 0;
  hacking->unknown_12c8 = 0;
  hacking->unknown_12cc = 0;
  hacking->unknown_12d0 = 0;
  hacking->unknown_12d4 = 0;
  TextFile_Destroy((TextFile *)scratch, 0);
  return hacking;
}

int HackingGame_AnimateLeak(HackingGame2 *hacking) {
  short frame;
  unsigned short ticks;
  int frame_x;

  frame = hacking->leak_frame;
  if (frame >= 5) {
    return 1;
  }
  ticks = hacking->leak_ticks;
  hacking->leak_ticks = ticks + 10;
  if ((short)(ticks + 10) % 10 == 0) {
    hacking->leak_frame = frame + 1;
  }
  if (hacking->leak_sprite != NULL) {
    Sprite_SetSize(hacking->leak_sprite, 0, 0, 0x1b0000, 0x170000);
    frame_x = 25 * *(unsigned short *)&hacking->leak_frame;
    Sprite_SetTextureRect(hacking->leak_sprite, frame_x * 0x10000, 0x4b0000, (frame_x + 25) << 16, 0x640000);
    hacking->needs_redraw = 1;
  }
  return 0;
}

void HackingGame_CheckFlowShape(Hacking2 *hacking) {
  switch (PipeTile_GetShape(
              (unsigned char *)((int)hacking + hacking->unknown_12bc * 480 + hacking->unknown_12be * 80 + 1752)) -
          2) {
  default:;
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
    break;
  }
}

int HackingGame_EnterNextTile(HackingGame2 *hacking) {
  PipeTile *row_pointer;
  Quad *flowing_texture;
  Quad *other_texture;

  row_pointer = (PipeTile *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80);
  if (row_pointer->is_fixed == 0) {
    return 0;
  }
  switch (PipeTile_GetShape((unsigned char *)((int)row_pointer + 1752)) - 2) {
  default:
    break;
  case 5:
    switch ((unsigned int)hacking->next_direction) {
    case 0:
    next_step:;
      *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1792) = 1;
      *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1796) = 1;
      hacking->flow_direction = 0;
      return 1;
    case 2:
    next_step_2:;
      *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1792) = 1;
      *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1796) = 1;
      hacking->flow_direction = 1;
      return 1;
    }
    break;
  case 4:
    if (hacking->next_direction == 1) {
      *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1792) = 1;
      *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1796) = 1;
      hacking->flow_direction = 3;
      return 1;
    }
    if (hacking->next_direction != 3) {
      return 0;
    }
    *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1792) = 1;
    *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1796) = 1;
    hacking->flow_direction = 2;
    return 1;
  case 3:
    if (hacking->next_direction == 2) {
    next_step_3:;
      *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1792) = 1;
      *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1796) = 1;
      flowing_texture = hacking->quad;
    next_step_4:;
      AT(int, *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1784), 224) =
          (int)flowing_texture->texture;
      hacking->flow_direction = 1;
      return 1;
    }
    if (hacking->next_direction != 1) {
      break;
    }
  next_step_5:;
    *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1792) = 1;
    *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1796) = 1;
    other_texture = hacking->assets;
  next_step_6:;
    AT(int, *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1784), 224) =
        (int)other_texture->texture;
    hacking->flow_direction = 0;
    return 1;
  case 2:
    if (hacking->next_direction == 1) {
      *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1792) = 1;
      *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1796) = 1;
      flowing_texture = hacking->assets;
      goto next_step_4;
    }
    if (hacking->next_direction != 0) {
      break;
    }
    *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1792) = 1;
    *(int *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1796) = 1;
    other_texture = hacking->quad;
    goto next_step_6;
  case 0:
    switch (hacking->next_direction) {
    case 2:
      goto next_step_3;
    case 3:
      goto next_step;
    }
    break;
  case 1:
    if (hacking->next_direction == 3) {
      goto next_step_2;
    }
    if (hacking->next_direction == 0) {
      goto next_step_5;
    }
    break;
  case 11:
    hacking->unknown_1324 = 1;
    break;
  case 10:
    hacking->alarm_on_failure = 1;
  case 6:
  case 7:
  case 8:
  case 9:
    break;
  }
  return 0;
}

HackingGame2 *HackingGame_IsAtExit(HackingGame2 *hacking, int unused, int unused_too, int unused_also) {
  int shape_up;
  int shape_right;
  int shape_down;
  int shape_left;

  if (hacking->unknown_26ca < 6) {
    shape_up = PipeTile_GetShape(
        (unsigned char *)((int)hacking + hacking->unknown_12b4 * 480 + hacking->exit_column * 80 + 1752));
    if (shape_up == 2 || shape_up == 5 || shape_up == 7) {
      return (HackingGame2 *)1;
    }
  } else if ((unsigned int)(hacking->unknown_26ca - 6) < 6) {
    shape_right = PipeTile_GetShape(
        (unsigned char *)((int)hacking + hacking->unknown_12b4 * 480 + hacking->exit_column * 80 + 1752));
    if (shape_right == 2 || shape_right == 3 || shape_right == 6) {
      return (HackingGame2 *)1;
    }
  } else if ((unsigned int)(hacking->unknown_26ca - 12) < 6) {
    shape_down = PipeTile_GetShape(
        (unsigned char *)((int)hacking + hacking->unknown_12b4 * 480 + hacking->exit_column * 80 + 1752));
    if (shape_down == 3 || shape_down == 4 || shape_down == 7) {
      return (HackingGame2 *)1;
    }
  } else {
    if ((unsigned int)(hacking->unknown_26ca - 18) >= 6) {
      return hacking;
    }
    shape_left = PipeTile_GetShape(
        (unsigned char *)((int)hacking + hacking->unknown_12b4 * 480 + hacking->exit_column * 80 + 1752));
    if (shape_left == 4 || shape_left == 5 || shape_left == 6) {
      return (HackingGame2 *)1;
    }
  }
  return NULL;
}

void HackingGame_MarkTileFilled(Hacking2 *hacking) {
  int tile;
  int shape;

  switch (PipeTile_GetShape(
              (unsigned char *)((int)hacking + hacking->unknown_12b0 * 480 + hacking->unknown_12b2 * 80 + 1752)) -
          2) {
  default:
    break;
  case 5:
    if (hacking->unknown_1300 != 1 && hacking->unknown_1300 != 3) {
      break;
    }
    tile = (int)hacking + hacking->unknown_12b0 * 480 + hacking->unknown_12b2 * 80 + 1752;
    shape = 6;
    PipeTile_SetShape((unsigned char *)tile, shape);
    return;
  case 4:
    if (hacking->unknown_1300 != 0 && hacking->unknown_1300 != 2) {
      return;
    }
    tile = (int)hacking + hacking->unknown_12b0 * 480 + hacking->unknown_12b2 * 80 + 1752;
    shape = 7;
    PipeTile_SetShape((unsigned char *)tile, shape);
    return;
  case 3:
    if (hacking->unknown_1300 == 1) {
      PipeTile_SetShape(
          (unsigned char *)((int)hacking + hacking->unknown_12b0 * 480 + hacking->unknown_12b2 * 80 + 1752), 6);
    }
    if (hacking->unknown_1300 != 2) {
      return;
    }
    tile = (int)hacking + hacking->unknown_12b0 * 480 + hacking->unknown_12b2 * 80 + 1752;
    shape = 7;
    PipeTile_SetShape((unsigned char *)tile, shape);
    return;
  case 2:
    if (hacking->unknown_1300 == 1) {
      PipeTile_SetShape(
          (unsigned char *)((int)hacking + hacking->unknown_12b0 * 480 + hacking->unknown_12b2 * 80 + 1752), 6);
    }
    if (hacking->unknown_1300 != 0) {
      return;
    }
    tile = (int)hacking + hacking->unknown_12b0 * 480 + hacking->unknown_12b2 * 80 + 1752;
    shape = 7;
    PipeTile_SetShape((unsigned char *)tile, shape);
    return;
  case 0:
    if (hacking->unknown_1300 == 3) {
      PipeTile_SetShape(
          (unsigned char *)((int)hacking + hacking->unknown_12b0 * 480 + hacking->unknown_12b2 * 80 + 1752), 6);
    }
    if (hacking->unknown_1300 != 2) {
      return;
    }
    tile = (int)hacking + hacking->unknown_12b0 * 480 + hacking->unknown_12b2 * 80 + 1752;
    shape = 7;
    PipeTile_SetShape((unsigned char *)tile, shape);
    return;
  case 1:
    if (hacking->unknown_1300 == 3) {
      PipeTile_SetShape(
          (unsigned char *)((int)hacking + hacking->unknown_12b0 * 480 + hacking->unknown_12b2 * 80 + 1752), 6);
    }
    if (hacking->unknown_1300 != 0) {
      return;
    }
    tile = (int)hacking + hacking->unknown_12b0 * 480 + hacking->unknown_12b2 * 80 + 1752;
    shape = 7;
    PipeTile_SetShape((unsigned char *)tile, shape);
    return;
  }
}

int HackingGame_PickRandom(HackingGame *hacking, int *values, unsigned int count) {
  unsigned int random_value;

  AEE_GETRAND(&random_value, 4);
  return values[(random_value % 10 + AEE_GETUPTIMEMS()) % count];
}

void HackingGame_PlaceEndpoints(HackingGame *hacking) {
  int edge_table[12];
  short entry;
  int entry_offset;
  CameraNode *arrow_x;
  Quad *arrow;
  int right_offset;
  RightRow *right_row;
  int arrow_y;
  int bottom_offset;
  BottomStep *bottom_step;
  int left_offset;
  LeftStep *left_step;
  short current_column;
  short current_row;
  short exit;
  CameraNode *exit_x;
  Quad *exit_sprite;
  int exit_right_offset;
  int exit_y;
  int exit_bottom_offset;
  ExitLeftStep *exit_left_step;

  memcpy(edge_table, &border_positions, 48);
  entry = AT(short, hacking, 9928);
  if (entry < 6) {
    AT(short, hacking, 4784) = 0;
    entry_offset = entry % 6;
    AT(short, hacking, 4786) = entry_offset;
    HackingGame_StartFlow(hacking, entry_offset);
    Sprite_SetTextureRect((Quad *)AT(int, hacking, 4728), 0xaf0000, 0x4b0000, 0xc80000, 0x640000);
    arrow_x = (CameraNode *)((27 * AT(unsigned short, hacking, 9928) + AT(unsigned short, hacking, 9928)) * 0x10000 +
                             0x250000);
    arrow = (Quad *)AT(int, hacking, 4728);
    arrow_y = 0x160000;
    Sprite_SetPosition(arrow, (int)arrow_x, arrow_y);
  } else if (entry < 12) {
    right_offset = entry % 6;
    AT(short, hacking, 4784) = right_offset;
    AT(short, hacking, 4786) = 5;
    HackingGame_StartFlow(hacking, right_offset);
    Sprite_SetTextureRect((Quad *)AT(int, hacking, 4728), 0xc80000, 0x4b0000, 0xe10000, 0x640000);
    right_row = (RightRow *)(AT(short, hacking, 9928) % 6);
    arrow_y = ((int)right_row * 23 + (int)right_row) * 0x10000 + 0x2a0000;
    arrow = (Quad *)AT(int, hacking, 4728);
    arrow_x = (CameraNode *)0xcc0000;
    Sprite_SetPosition(arrow, (int)arrow_x, arrow_y);
  } else if (entry < 18) {
    AT(short, hacking, 4784) = 5;
    bottom_offset = entry % 6;
    AT(short, hacking, 4786) = 5 - bottom_offset;
    HackingGame_StartFlow(hacking, bottom_offset);
    Sprite_SetTextureRect((Quad *)AT(int, hacking, 4728), 0x960000, 0x4b0000, 0xaf0000, 0x640000);
    bottom_step = (BottomStep *)(5 - AT(short, hacking, 9928) % 6);
    arrow_x = (CameraNode *)(((int)bottom_step * 27 + (int)bottom_step) * 0x10000 + 0x250000);
    arrow = (Quad *)AT(int, hacking, 4728);
    arrow_y = 0xbe0000;
    Sprite_SetPosition(arrow, (int)arrow_x, arrow_y);
  } else if (entry < 24) {
    left_offset = entry % 6;
    AT(short, hacking, 4784) = 5 - left_offset;
    AT(short, hacking, 4786) = 0;
    HackingGame_StartFlow(hacking, left_offset);
    Sprite_SetTextureRect((Quad *)AT(int, hacking, 4728), 0xe10000, 0x4b0000, 0xfa0000, 0x640000);
    left_step = (LeftStep *)(5 - AT(short, hacking, 9928) % 6);
    arrow_y = ((int)left_step * 23 + (int)left_step) * 0x10000 + 0x2a0000;
    arrow = (Quad *)AT(int, hacking, 4728);
    arrow_x = (CameraNode *)0x90000;
    Sprite_SetPosition(arrow, (int)arrow_x, arrow_y);
  }
  current_column = AT(short, hacking, 4784);
  AT(short, hacking, 4796) = current_column;
  current_row = AT(short, hacking, 4786);
  AT(short, hacking, 4798) = current_row;
  *(int *)((int)hacking + current_column * 480 + current_row * 80 + 1792) = 1;
  *(int *)((int)hacking + AT(short, hacking, 4796) * 480 + AT(short, hacking, 4798) * 80 + 1796) = 1;
  *(int *)((int)hacking + AT(short, hacking, 4796) * 480 + AT(short, hacking, 4798) * 80 + 1768) = 1;
  exit = AT(short, hacking, 9930);
  if (exit < 6) {
    AT(short, hacking, 4788) = 0;
    AT(short, hacking, 4790) = exit % 6;
    Sprite_SetTextureRect((Quad *)AT(int, hacking, 4732), 0xaf0000, 0x640000, 0xc80000, 8192000);
    exit_x = (CameraNode *)((27 * AT(unsigned short, hacking, 9930) + AT(unsigned short, hacking, 9930)) * 0x10000 +
                            0x250000);
    exit_sprite = (Quad *)AT(int, hacking, 4732);
    exit_y = 0x130000;
    Sprite_SetPosition(exit_sprite, (int)exit_x, exit_y);
  } else if ((unsigned int)(exit - 6) < 6) {
    AT(short, hacking, 4788) = exit % 6;
    AT(short, hacking, 4790) = 5;
    Sprite_SetTextureRect((Quad *)AT(int, hacking, 4732), 8192000, 0x640000, 0x960000, 8192000);
    exit_right_offset = AT(short, hacking, 9930) % 6;
    exit_y = (23 * exit_right_offset + exit_right_offset) * 0x10000 + 0x2a0000;
    exit_x = (CameraNode *)(exit_right_offset * 0x10000 + 0xca0000);
  place_exit_arrow:;
    exit_sprite = (Quad *)AT(int, hacking, 4732);
    Sprite_SetPosition(exit_sprite, (int)exit_x, exit_y);
  } else {
    if ((unsigned int)(exit - 12) < 6) {
      AT(short, hacking, 4788) = 5;
      AT(short, hacking, 4790) = 5 - exit % 6;
      Sprite_SetTextureRect((Quad *)AT(int, hacking, 4732), 0x960000, 0x640000, 0xaf0000, 8192000);
      exit_bottom_offset = 5 - AT(short, hacking, 9930) % 6;
      exit_y = exit_bottom_offset * 0x10000 + 0xbb0000;
      exit_x = (CameraNode *)((27 * exit_bottom_offset + exit_bottom_offset) * 0x10000 + 0x250000);
      goto place_exit_arrow;
    }
    if ((unsigned int)(exit - 18) < 6) {
      AT(short, hacking, 4788) = 5 - exit % 6;
      AT(short, hacking, 4790) = 0;
      Sprite_SetTextureRect((Quad *)AT(int, hacking, 4732), 0x640000, 0x640000, 8192000, 8192000);
      exit_left_step = (ExitLeftStep *)(5 - AT(short, hacking, 9930) % 6);
      exit_y = ((int)exit_left_step * 23 + (int)exit_left_step) * 0x10000 + 0x2a0000;
      exit_sprite = (Quad *)AT(int, hacking, 4732);
      exit_x = (CameraNode *)0x70000;
      Sprite_SetPosition(exit_sprite, (int)exit_x, exit_y);
    }
  }
  HackingGame_UpdateHelpText((Hacking *)hacking);
}

int HackingGame_Release(int *holder, int free_memory) {
  int result;

  result = *holder;
  if (result != 0) {
    HackingGame_DestroyParts(result, 1);
    *holder = 0;
    result = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)holder);
  }
  return result;
}

// Draws the hacking game: its help pages, start menu, pipe board and the win or lose message.
int HackingGame_Render(HackingGame *hacking, int unused) {
  TileOffset tile_offset;
  Position tile_position;
  char dollar_digits[28];
  char text[12];
  int digit_string;
  Position corner;
  char *digit_text;
  int wallet_corner[2];
  Buttons buttons;
  char auto_hack_text[104];
  App *app;
  unsigned int failure_page_height;
  char *page_y;
  App *app2;
  int screen_width;
  TutorialSprite *page_sprite;
  App *app3;
  unsigned int second_page_height;
  App *app4;
  App *app5;
  unsigned int first_page_height;
  App *app6;
  App *app7;
  TutorialSprite *shown_page;
  App *app8;
  int prompt_y;
  App *app9;
  BrewHelpers *helpers;
  App *app10;
  App *app11;
  BrewHelpers *helpers2;
  BrewHelpers *helpers3;
  BrewHelpers *helpers4;
  char *digit_chars;
  int wallet_y;
  unsigned int digit;
  int digit_x;
  int icon_count;
  Quad *speed_icon;
  Quad *alarm_icon;
  Quad *overload_icon;
  unsigned char menu_target_type;
  int i;
  unsigned char buyout_target_type;
  BrewHelpers *helpers5;
  BrewHelpers *helpers6;
  unsigned char auto_target_type;
  unsigned char hint_target_type;
  TextDrawer *hint_drawer;
  char *hint;
  BrewHelpers *helpers7;
  TextDrawer *speed_drawer;
  int hint_y;
  App *app12;
  int upper_screen_height;
  App *app13;
  int lower_screen_height;
  int finished_digits;
  Button *button;
  BrewHelpers *helpers8;
  TextDrawer *failure_drawer;
  unsigned char success_target_type;
  TextDrawer *success_drawer;
  char *success_hint;
  App *app14;
  int half_height;
  char *failure_reason;
  int message_x;
  int message_y;
  int message_size;
  App *app15;
  TextDrawer *prompt_drawer;
  int j;
  BrewHelpers *helpers9;
  App *app16;
  int line_y;
  App *app17;
  App *app18;
  App *app19;
  int screen_height;
  int row;
  int column;
  PipeTile *tile;
  int piece;
  Quad *end_sprite;
  int end_left;
  int end_top;
  int end_right;
  int end_bottom;
  Quad *flow_target;
  short selected_row_a;
  Quad *sprite_a;
  short selected_column_a;
  short selected_row_b;
  short selected_row_c;
  int left_a;
  int top_a;
  int right_a;
  int bottom_a;
  Quad *flow;
  short selected_row_d;
  Quad *sprite_b;
  short selected_column_b;
  short selected_row_e;
  short selected_row_f;
  int left_b;
  int top_b;
  int right_b;
  int bottom_b;
  short selected_row_g;
  Quad *sprite_c;
  int top_c;
  int bottom_c;
  short selected_row_h;
  Quad *sprite_d;
  int top_d;
  int bottom_d;
  short selected_row_i;
  Quad *sprite_e;
  int left_e;
  int top_e;
  int bottom_e;
  short selected_row_j;
  Quad *sprite_f;
  int top_f;
  int bottom_f;
  int flow_left;
  int flow_right;
  int flash_on;
  App *app20;
  char *prompt;
  int prompt_x;
  int prompt_alignment;

  if (hacking->is_tutorial_shown != 0) {
    switch ((unsigned int)hacking->tutorial_page) {
    case 2:
      Sprite_SetTextureRect((Quad *)hacking->last_tutorial_sprite, 0, 0, 0xdf0000, 0x800000);
      app = GetApp();
      failure_page_height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
      page_y = (char *)(((int)(failure_page_height + (failure_page_height >> 31)) >> 1) - 64 << 16);
      app2 = GetApp();
      screen_width = VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer);
      page_sprite = hacking->last_tutorial_sprite;
      Sprite_SetPosition((Quad *)page_sprite, (screen_width - (page_sprite->unknown_ec >> 16)) * 0x10000 >> 1,
                         (int)page_y);
      break;
    case 0:
      Sprite_SetTextureRect((Quad *)hacking->tutorial_sprite, 0, 0, 0xdf0000, 0x800000);
      app5 = GetApp();
      first_page_height = VCALL(app5->game->renderer, RENDERER_GET_HEIGHT)(app5->game->renderer);
      page_y = (char *)(((int)(first_page_height + (first_page_height >> 31)) >> 1) - 64 << 16);
      app6 = GetApp();
      screen_width = VCALL(app6->game->renderer, RENDERER_GET_WIDTH)(app6->game->renderer);
    place_first_page:;
      page_sprite = hacking->tutorial_sprite;
      Sprite_SetPosition((Quad *)page_sprite, (screen_width - (page_sprite->unknown_ec >> 16)) * 0x10000 >> 1,
                         (int)page_y);
      break;
    case 1:
      Sprite_SetTextureRect((Quad *)hacking->tutorial_sprite, 0, 0x800000, 0xdf0000, 0x1000000);
      app3 = GetApp();
      second_page_height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
      page_y = (char *)(((int)(second_page_height + (second_page_height >> 31)) >> 1) - 64 << 16);
      app4 = GetApp();
      screen_width = VCALL(app4->game->renderer, RENDERER_GET_WIDTH)(app4->game->renderer);
      goto place_first_page;
    }
    app7 = GetApp();
    VCALL(app7->game->renderer, RENDERER_SET_DEPTH_TEST)(app7->game->renderer, 0, 0, 0, 0);
    if (hacking->tutorial_page > 1) {
      shown_page = hacking->last_tutorial_sprite;
    } else {
      shown_page = hacking->tutorial_sprite;
    }
    Sprite_Render((Quad *)shown_page, 0);
    app8 = GetApp();
    prompt_y = VCALL(app8->game->renderer, RENDERER_GET_HEIGHT)(app8->game->renderer) - 15;
    app9 = GetApp();
    prompt_drawer = app9->game->text;
    prompt = "Press OK";
    prompt_x = 0;
    prompt_alignment = 1;
  draw_prompt:;
    TextDrawer_DrawText(prompt_drawer, prompt, prompt_x, prompt_y, 10, prompt_alignment);
  } else {
    helpers = GET_HELPER();
    if (hacking->is_menu_open != 0) {
      app10 = helpers->GetAppInstance();
      VCALL(app10->game->renderer, RENDERER_SET_DEPTH_TEST)(app10->game->renderer, 0, 0, 0, 0);
      Sprite_SetTextureRect(hacking->menu_panel, 0x10000, 0, 0xd20000, 0x9c0000);
      Sprite_SetSize(hacking->menu_panel, 0, 0, 0xf00000, 0x9c0000);
      Sprite_SetPosition(hacking->menu_panel, 0x10000, 0);
      Sprite_Render(hacking->menu_panel, 0);
      Sprite_SetPosition(hacking->speed_marker, (hacking->speed_bar_width + 50) << 16, 0x6f0000);
      Sprite_Render(hacking->speed_marker, 0);
      app11 = GetApp();
      Sprite_SetPosition((Quad *)hacking->wallet_sprite,
                         0x780000 - ((int)(hacking->wallet_sprite->unknown_ec +
                                           (*(unsigned int *)&hacking->wallet_sprite->unknown_ec >> 31)) >>
                                     1),
                         (VCALL(app11->game->engine->renderer, RENDERER_GET_WIDTH)(app11->game->engine->renderer) - 15)
                             << 16);
      Sprite_Render((Quad *)hacking->wallet_sprite, 0);
      helpers2 = GET_HELPER();
      if (GetApp()->game->level->player->dollars < 10) {
        SPRINTF(dollar_digits, "000%d", helpers2->GetAppInstance()->game->level->player->dollars);
      } else {
        helpers3 = GET_HELPER();
        if (helpers2->GetAppInstance()->game->level->player->dollars < 100) {
          SPRINTF(dollar_digits, "00%d", helpers3->GetAppInstance()->game->level->player->dollars);
        } else {
          helpers4 = GET_HELPER();
          if (helpers3->GetAppInstance()->game->level->player->dollars < 1000) {
            SPRINTF(dollar_digits, "0%d", helpers4->GetAppInstance()->game->level->player->dollars);
          } else {
            SPRINTF(dollar_digits, "%d", helpers4->GetAppInstance()->game->level->player->dollars);
          }
        }
      }
      corner.z = dollar_digits;
      digit_string = 0;
      corner.x = (int)dollar_digits;
      corner.y = 0;
      digit_text = dollar_digits;
      String_AssignLimited((String *)&digit_string, (ImageSource *)&digit_text, 0);
      if (corner.y != 0) {
        operator_delete_array(corner.x);
      }
      if (digit_string != 0) {
        digit_chars = (char *)(digit_string + 8);
      } else {
        digit_chars = NULL;
      }
      STRCPY(text, digit_chars);
      digit = 0;
      do {
        Sprite_GetPosition((Position *)wallet_corner, (AdamSprite *)hacking->wallet_sprite);
        wallet_y = wallet_corner[1];
        Sprite_GetPosition(&corner, (AdamSprite *)hacking->wallet_sprite);
        digit_x = (corner.x >> 16) + digit * 12 + 7;
        TextDrawer_DrawTextShadowed(GetApp()->game->text, text[digit], digit_x, (wallet_y >> 16) + 13, 17, NULL);
        digit = (digit + 1) & 255;
      } while (digit < 4);
      icon_count = 0;
      if (GetApp()->game->level->shop->player->has_speedy_hacker != 0) {
        speed_icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, 40, 32);
        Sprite_GetPosition(&corner, (AdamSprite *)hacking->menu_panel);
        Sprite_SetPosition(speed_icon, 0x3d0000, (corner.y >> 16) + 5 << 16);
        Sprite_Render(speed_icon, 0);
        icon_count = 1;
      }
      if (GetApp()->game->level->shop->player->has_alarm_expert != 0) {
        alarm_icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, 49, 30);
        Sprite_GetPosition(&corner, (AdamSprite *)hacking->menu_panel);
        Sprite_SetPosition(alarm_icon, (23 * icon_count * 2 + 61) << 16, (corner.y >> 16) + 5 << 16);
        Sprite_Render(alarm_icon, 0);
        icon_count = (icon_count + 1) & 255;
      }
      if (GetApp()->game->level->shop->player->has_focused_hacker != 0) {
        overload_icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, 41, 32);
        Sprite_GetPosition(&corner, (AdamSprite *)hacking->menu_panel);
        Sprite_SetPosition(overload_icon, (23 * icon_count * 2 + 61) << 16, (corner.y >> 16) + 5 << 16);
        Sprite_Render(overload_icon, 0);
      }
      Sprite_SetTextureRect(hacking->button_sprite, 0x6c0000, 0x9e0000, 0xdc0000, 0xb00000);
      Sprite_SetSize(hacking->button_sprite, 0, 0, 0x700000, 0x110000);
      Sprite_SetSize(hacking->button_highlight, 0, 0, 0x6c0000, 0x110000);
      __rt_memclr(&buttons, 48);
      buttons.button[0].camera_node = (CameraNode *)0x50000;
      buttons.button[0].unknown_4 = (char *)0xaa0000;
      buttons.unknown_c = 0x780000;
      wallet_corner[1] = 0xc80000;
      *wallet_corner = 0x50000;
      corner.x = 0x780000;
      buttons.unknown_10 = 0xaa0000;
      AT(int, auto_hack_text, 100) = 4;
      corner.y = 0xc80000;
      if (GetApp()->game->level_number == 2) {
        menu_target_type = hacking->target->type;
        if (menu_target_type == 4) {
          AT(int, auto_hack_text, 100) = 2;
        }
      }
      for (i = 0; i < AT(int, auto_hack_text, 100); i = (short)(i + 1)) {
        button = &buttons.button[i];
        tile_offset.unknown_10 = i * 3;
        Sprite_SetPosition(hacking->button_sprite, (int)buttons.button[i].camera_node, (int)button->unknown_4);
        Sprite_Render(hacking->button_sprite, 0);
        if (hacking->menu_selection == i) {
          Sprite_SetPosition(hacking->button_highlight, *(int *)((int)&buttons + tile_offset.unknown_10 * 4),
                             (int)button->unknown_4);
          Sprite_Render(hacking->button_highlight, 0);
        }
      }
      TextDrawer_DrawText(GetApp()->game->text, "HACK", 45, 174, 10, 0);
      TextDrawer_DrawText(GetApp()->game->text, "CANCEL", 150, 174, 10, 0);
      SPRINTF(text, "BUY OUT (%d$)", hacking->buyout_cost);
      if (GetApp()->game->level_number == 2) {
        buyout_target_type = hacking->target->type;
        if (buyout_target_type == 4) {
          goto draw_auto_hack;
        }
      }
      helpers5 = GET_HELPER();
      if (hacking->can_buy_out != 0) {
        TextDrawer_DrawText(helpers5->GetAppInstance()->game->text, text, 20, 204, 10, 0);
      } else {
        TextDrawer_SetGreyedOut(helpers5->GetAppInstance()->game->text);
        TextDrawer_DrawText(GetApp()->game->text, text, 20, 204, 10, 0);
        TextDrawer_ClearGreyedOut(GetApp()->game->text);
      }
    draw_auto_hack:;
      SPRINTF(auto_hack_text, "AUTO HACK (%d)", GetApp()->game->level->player->bonus_item_count);
      helpers6 = GET_HELPER();
      if (GetApp()->game->level->shop->player->bonus_item_count > 0) {
        TextDrawer_DrawText(helpers6->GetAppInstance()->game->text, auto_hack_text, 132, 204, 10, 0);
      } else {
        if (helpers6->GetAppInstance()->game->level_number == 2) {
          auto_target_type = hacking->target->type;
          if (auto_target_type == 4) {
            goto draw_target_hint;
          }
        }
        TextDrawer_SetGreyedOut(GetApp()->game->text);
        TextDrawer_DrawText(GetApp()->game->text, auto_hack_text, 132, 204, 10, 0);
        TextDrawer_ClearGreyedOut(GetApp()->game->text);
      }
    draw_target_hint:;
      hint_target_type = hacking->target->type;
      if (hint_target_type != 6) {
        if (hint_target_type <= 6) {
          switch (hint_target_type) {
          case 5:
            hint_drawer = GetApp()->game->text;
            hint = "Hacked Cameras work for you, spotting enemies and sending a Security Bot after them.";
            TextDrawer_WrapText(hint_drawer, hint, 190);
            break;
          case 4:
            hint_drawer = GetApp()->game->text;
            hint = "Hacked Security Bots are friendly and will attack your enemies.";
            TextDrawer_WrapText(hint_drawer, hint, 190);
            break;
          }
        } else {
          switch (hint_target_type) {
          case 25:
            hint_drawer = GetApp()->game->text;
            hint = "RESULT OF SUCCESSFUL HACK: Safe becomes unlocked.";
            TextDrawer_WrapText(hint_drawer, hint, 190);
            break;
          case 23:
            hint_drawer = GetApp()->game->text;
            hint = "RESULT OF SUCCESSFUL HACK: More items available, and all prices reduced.";
            TextDrawer_WrapText(hint_drawer, hint, 190);
            break;
          }
        }
      } else {
        hint_drawer = GetApp()->game->text;
        hint = "Hacked Turrets are friendly and will attack your enemies.";
        TextDrawer_WrapText(hint_drawer, hint, 190);
      }
      helpers7 = GET_HELPER();
      if (*(unsigned short *)&GetApp()->game->text->line_count == 2) {
        speed_drawer = helpers7->GetAppInstance()->game->text;
        hint_y = 60;
        TextDrawer_DrawAllLines(speed_drawer, 45, hint_y, 12, 1);
      } else if (*(unsigned short *)&helpers7->GetAppInstance()->game->text->line_count == 3) {
        speed_drawer = GetApp()->game->text;
        hint_y = 50;
        TextDrawer_DrawAllLines(speed_drawer, 45, hint_y, 12, 1);
      }
      app12 = GetApp();
      upper_screen_height = VCALL(app12->game->renderer, RENDERER_GET_HEIGHT)(app12->game->renderer);
      TextDrawer_DrawText(GetApp()->game->text, "Use Arrow keys to navigate and", 56, upper_screen_height - 30, 10, 1);
      app13 = GetApp();
      lower_screen_height = VCALL(app13->game->renderer, RENDERER_GET_HEIGHT)(app13->game->renderer);
      TextDrawer_DrawText(GetApp()->game->text, "Press OK to select an option.", 56, lower_screen_height - 15, 10, 1);
      finished_digits = digit_string;
      FREE(finished_digits);
    } else {
      if (hacking->result != 0) {
        if (hacking->result == 2) {
          Sprite_SetTextureRect((Quad *)hacking->result_panel, 0, 0, 0x1000000, 0xb30000);
          VCALL(hacking->result_animation, QUAD_RENDER)(hacking->result_animation);
          Sprite_Render((Quad *)hacking->result_panel, 0);
          TextDrawer_DrawText(GetApp()->game->text, "HACK FAILED", 80, 105, 14, 1);
          if (hacking->is_alarm_triggered != 0) {
            TextDrawer_WrapText(GetApp()->game->text, "Bot released due to security alaram being activated.", 168);
            TextDrawer_DrawAllLines(GetApp()->game->text, 70, 145, 12, 1);
          } else {
            helpers8 = GET_HELPER();
            if (hacking->is_overloaded != 0) {
              message_size = 12;
              failure_drawer = helpers8->GetAppInstance()->game->text;
              failure_reason = "Machine has OVERLOADED.";
            } else {
              message_size = 12;
              failure_drawer = helpers8->GetAppInstance()->game->text;
              failure_reason = "Machine has short circuited";
            }
            message_x = 70;
            message_y = 145;
            TextDrawer_DrawText(failure_drawer, failure_reason, message_x, message_y, message_size, 1);
          }
        } else if (hacking->result == 1) {
          success_target_type = hacking->target->type;
          if (success_target_type != 6) {
            if (success_target_type <= 6) {
              switch (success_target_type) {
              case 5:
                success_drawer = helpers->GetAppInstance()->game->text;
                success_hint = "Hacked Cameras work for you, spotting enemies and sending a Security Bot after them.";
                TextDrawer_WrapText(success_drawer, success_hint, 168);
                break;
              case 4:
                success_drawer = helpers->GetAppInstance()->game->text;
                success_hint = "Hacked Security Bots are friendly and will attack your enemies.";
                TextDrawer_WrapText(success_drawer, success_hint, 168);
                break;
              }
            } else {
              switch (success_target_type) {
              case 25:
                success_drawer = helpers->GetAppInstance()->game->text;
                success_hint = "RESULT OF SUCCESSFUL HACK: Safe becomes unlocked.";
                TextDrawer_WrapText(success_drawer, success_hint, 168);
                break;
              case 23:
                success_drawer = helpers->GetAppInstance()->game->text;
                success_hint = "RESULT OF SUCCESSFUL HACK: More items available, and all prices reduced.";
                TextDrawer_WrapText(success_drawer, success_hint, 168);
                break;
              }
            }
          } else {
            success_drawer = helpers->GetAppInstance()->game->text;
            success_hint = "Hacked Turrets  are friendly and will attack your enemies.";
            TextDrawer_WrapText(success_drawer, success_hint, 168);
          }
          Sprite_SetTextureRect((Quad *)hacking->result_panel, 0, 0, 0x1000000, 0xb30000);
          VCALL(hacking->result_animation, QUAD_RENDER)(hacking->result_animation);
          Sprite_Render((Quad *)hacking->result_panel, 0);
          app14 = GetApp();
          half_height = VCALL(app14->game->renderer, RENDERER_GET_HEIGHT)(app14->game->renderer);
          TextDrawer_DrawAllLines(GetApp()->game->text, (hacking->result_panel->unknown_74 >> 16) + 35,
                                  half_height >> 1, 12, 1);
          message_size = 14;
          failure_drawer = GetApp()->game->text;
          failure_reason = "HACK SUCCESSFUL";
          message_x = 80;
          message_y = 105;
          TextDrawer_DrawText(failure_drawer, failure_reason, message_x, message_y, message_size, 1);
        }
        app15 = GetApp();
        prompt_y = VCALL(app15->game->renderer, RENDERER_GET_HEIGHT)(app15->game->renderer) - 20;
        app9 = GetApp();
        prompt_drawer = app9->game->text;
        prompt = "Press OK";
        prompt_x = 0;
        prompt_alignment = 1;
      } else {
        Sprite_Render(hacking->backdrop, 0);
        if (*(int *)((int)hacking + hacking->cursor_row * 480 + hacking->cursor_column * 80 + 1768) != 0) {
          for (j = 0; hacking->message_line_count > j; j = (signed char)(j + 1)) {
            helpers9 = GET_HELPER();
            if (hacking->unknown_276c == 0) {
              app16 = helpers9->GetAppInstance();
              line_y = VCALL(app16->game->renderer, RENDERER_GET_HEIGHT)(app16->game->renderer) + (j * 16 - j) - 78;
              app17 = GetApp();
            } else {
              app18 = helpers9->GetAppInstance();
              line_y = VCALL(app18->game->renderer, RENDERER_GET_HEIGHT)(app18->game->renderer) + (j * 16 - j) - 85;
              app17 = GetApp();
            }
            TextDrawer_DrawText(app17->game->text, (char *)((int)hacking + 25 * j * 8 + 4913), 70, line_y, 10, 0);
          }
        } else {
          app19 = GetApp();
          screen_height = VCALL(app19->game->renderer, RENDERER_GET_HEIGHT)(app19->game->renderer);
          TextDrawer_DrawText(GetApp()->game->text, "Press (5) to reveal.", 70, screen_height - 78, 10, 0);
        }
        row = 0;
        do {
          tile_offset.column_tiles = &hacking->column_tiles[row];
          column = 0;
          do {
            tile = (PipeTile *)((int)tile_offset.column_tiles + column * 80);
            piece = (int)tile + 1752;
            switch (PipeTile_GetShape((unsigned char *)piece) - 2) {
            default:
              break;
            case 5:
              if (PipeTile_GetVariant((Tile *)piece) == 1) {
                if (hacking->cursor_column == column) {
                  selected_row_a = hacking->cursor_row;
                  if (selected_row_a == row) {
                    sprite_a = tile->sprite_2;
                    top_a = 0x320000;
                    bottom_a = 0x4b0000;
                  } else {
                    sprite_a = tile->sprite_2;
                    top_a = 0;
                    bottom_a = 0x190000;
                  }
                } else {
                  sprite_a = tile->sprite_2;
                  top_a = 0;
                  bottom_a = 0x190000;
                }
                left_a = 0x960000;
                right_a = 0xaf0000;
              } else {
                selected_column_a = hacking->cursor_column;
                if (PipeTile_GetVariant((Tile *)piece) == 2) {
                  if (selected_column_a == column) {
                    selected_row_b = hacking->cursor_row;
                    if (selected_row_b == row) {
                      sprite_a = tile->sprite_2;
                      top_a = 0x320000;
                      bottom_a = 0x4b0000;
                    } else {
                      sprite_a = tile->sprite_2;
                      top_a = 0;
                      bottom_a = 0x190000;
                    }
                  } else {
                    sprite_a = tile->sprite_2;
                    top_a = 0;
                    bottom_a = 0x190000;
                  }
                  left_a = 0xe10000;
                  right_a = 0xfa0000;
                } else {
                  if (selected_column_a == column) {
                    selected_row_c = hacking->cursor_row;
                    if (selected_row_c == row) {
                      sprite_a = tile->sprite_2;
                      top_a = 0x320000;
                      bottom_a = 0x4b0000;
                    } else {
                      sprite_a = tile->sprite_2;
                      top_a = 0;
                      bottom_a = 0x190000;
                    }
                  } else {
                    sprite_a = tile->sprite_2;
                    top_a = 0;
                    bottom_a = 0x190000;
                  }
                  left_a = 0;
                  right_a = 0x190000;
                }
              }
              Sprite_SetTextureRect(sprite_a, left_a, top_a, right_a, bottom_a);
              PipeTile_GetPosition(&tile_position, piece);
              Vec3_Copy((Vec3 *)&tile_offset, (Vec3 *)&tile_position);
              Sprite_SetPosition(tile->sprite_2, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              Sprite_SetPosition(tile->cover_sprite, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              if (PipeTile_GetVariant((Tile *)piece) == 1) {
                flow = tile->flow_sprite;
                flow_left = 0x960000;
                flow_right = 0xaf0000;
              } else {
                flow = tile->flow_sprite;
                if (PipeTile_GetVariant((Tile *)piece) == 2) {
                  flow_left = 0xe10000;
                  flow_right = 0xfa0000;
                } else {
                  flow_left = 0;
                  flow_right = 0x190000;
                }
              }
            draw_flow:;
              Sprite_SetTextureRect(flow, flow_left, 0x190000, flow_right, 0x320000);
              flow_target = tile->flow_sprite;
              Sprite_SetPosition(flow_target, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              break;
            case 4:
              if (PipeTile_GetVariant((Tile *)piece) == 1) {
                if (hacking->cursor_column == column) {
                  selected_row_d = hacking->cursor_row;
                  if (selected_row_d == row) {
                    sprite_b = tile->sprite_2;
                    top_b = 0x320000;
                    bottom_b = 0x4b0000;
                  } else {
                    sprite_b = tile->sprite_2;
                    top_b = 0;
                    bottom_b = 0x190000;
                  }
                } else {
                  sprite_b = tile->sprite_2;
                  top_b = 0;
                  bottom_b = 0x190000;
                }
                left_b = 0xaf0000;
                right_b = 0xc80000;
              } else {
                selected_column_b = hacking->cursor_column;
                if (PipeTile_GetVariant((Tile *)piece) == 2) {
                  if (selected_column_b == column) {
                    selected_row_e = hacking->cursor_row;
                    if (selected_row_e == row) {
                      sprite_b = tile->sprite_2;
                      top_b = 0x320000;
                      bottom_b = 0x4b0000;
                    } else {
                      sprite_b = tile->sprite_2;
                      top_b = 0;
                      bottom_b = 0x190000;
                    }
                  } else {
                    sprite_b = tile->sprite_2;
                    top_b = 0;
                    bottom_b = 0x190000;
                  }
                  left_b = 0xc80000;
                  right_b = 0xe10000;
                } else {
                  if (selected_column_b == column) {
                    selected_row_f = hacking->cursor_row;
                    if (selected_row_f == row) {
                      sprite_b = tile->sprite_2;
                      top_b = 0x320000;
                      bottom_b = 0x4b0000;
                    } else {
                      sprite_b = tile->sprite_2;
                      top_b = 0;
                      bottom_b = 0x190000;
                    }
                  } else {
                    sprite_b = tile->sprite_2;
                    top_b = 0;
                    bottom_b = 0x190000;
                  }
                  left_b = 0x190000;
                  right_b = 0x320000;
                }
              }
              Sprite_SetTextureRect(sprite_b, left_b, top_b, right_b, bottom_b);
              PipeTile_GetPosition(&tile_position, piece);
              Vec3_Copy((Vec3 *)&tile_offset, (Vec3 *)&tile_position);
              Sprite_SetPosition(tile->sprite_2, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              Sprite_SetPosition(tile->cover_sprite, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              if (PipeTile_GetVariant((Tile *)piece) == 1) {
                flow = tile->flow_sprite;
                flow_left = 0xaf0000;
                flow_right = 0xc80000;
              } else {
                flow = tile->flow_sprite;
                if (PipeTile_GetVariant((Tile *)piece) == 2) {
                  flow_left = 0xc80000;
                  flow_right = 0xe10000;
                } else {
                  flow_left = 0x190000;
                  flow_right = 0x320000;
                }
              }
              goto draw_flow;
            case 3:
              if (hacking->cursor_column == column) {
                selected_row_g = hacking->cursor_row;
                if (selected_row_g == row) {
                  sprite_c = tile->sprite_2;
                  top_c = 0x320000;
                  bottom_c = 0x4b0000;
                } else {
                  sprite_c = tile->sprite_2;
                  top_c = 0;
                  bottom_c = 0x190000;
                }
              } else {
                sprite_c = tile->sprite_2;
                top_c = 0;
                bottom_c = 0x190000;
              }
              Sprite_SetTextureRect(sprite_c, 0x320000, top_c, 0x4b0000, bottom_c);
              PipeTile_GetPosition(&tile_position, piece);
              Vec3_Copy((Vec3 *)&tile_offset, (Vec3 *)&tile_position);
              Sprite_SetPosition(tile->sprite_2, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              Sprite_SetPosition(tile->cover_sprite, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              flow = tile->flow_sprite;
              flow_left = 0x320000;
              flow_right = 0x4b0000;
              goto draw_flow;
            case 2:
              if (hacking->cursor_column == column) {
                selected_row_h = hacking->cursor_row;
                if (selected_row_h == row) {
                  sprite_d = tile->sprite_2;
                  top_d = 0x320000;
                  bottom_d = 0x4b0000;
                } else {
                  sprite_d = tile->sprite_2;
                  top_d = 0;
                  bottom_d = 0x190000;
                }
              } else {
                sprite_d = tile->sprite_2;
                top_d = 0;
                bottom_d = 0x190000;
              }
              Sprite_SetTextureRect(sprite_d, 0x4b0000, top_d, 0x640000, bottom_d);
              PipeTile_GetPosition(&tile_position, piece);
              Vec3_Copy((Vec3 *)&tile_offset, (Vec3 *)&tile_position);
              Sprite_SetPosition(tile->sprite_2, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              Sprite_SetPosition(tile->cover_sprite, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              flow = tile->flow_sprite;
              flow_left = 0x4b0000;
              flow_right = 0x640000;
              goto draw_flow;
            case 0:
              if (hacking->cursor_column == column) {
                selected_row_j = hacking->cursor_row;
                if (selected_row_j == row) {
                  sprite_f = tile->sprite_2;
                  top_f = 0x320000;
                  bottom_f = 0x4b0000;
                } else {
                  sprite_f = tile->sprite_2;
                  top_f = 0;
                  bottom_f = 0x190000;
                }
              } else {
                sprite_f = tile->sprite_2;
                top_f = 0;
                bottom_f = 0x190000;
              }
              Sprite_SetTextureRect(sprite_f, 0x640000, top_f, 8192000, bottom_f);
              PipeTile_GetPosition(&tile_position, piece);
              Vec3_Copy((Vec3 *)&tile_offset, (Vec3 *)&tile_position);
              Sprite_SetPosition(tile->sprite_2, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              Sprite_SetPosition(tile->cover_sprite, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              flow = tile->flow_sprite;
              flow_left = 0x640000;
              flow_right = 8192000;
              goto draw_flow;
            case 1:
              if (hacking->cursor_column == column) {
                selected_row_i = hacking->cursor_row;
                if (selected_row_i == row) {
                  sprite_e = tile->sprite_2;
                  left_e = 0x780000;
                  top_e = 0x320000;
                  bottom_e = 0x4b0000;
                } else {
                  sprite_e = tile->sprite_2;
                  left_e = 8192000;
                  top_e = 0;
                  bottom_e = 0x190000;
                }
              } else {
                sprite_e = tile->sprite_2;
                left_e = 8192000;
                top_e = 0;
                bottom_e = 0x190000;
              }
              Sprite_SetTextureRect(sprite_e, left_e, top_e, 0x960000, bottom_e);
              PipeTile_GetPosition(&tile_position, piece);
              Vec3_Copy((Vec3 *)&tile_offset, (Vec3 *)&tile_position);
              Sprite_SetPosition(tile->sprite_2, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              Sprite_SetPosition(tile->cover_sprite, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              flow = tile->flow_sprite;
              flow_left = 8192000;
              flow_right = 0x960000;
              goto draw_flow;
            case 10:
              PipeTile_GetPosition(&tile_position, piece);
              Vec3_Copy((Vec3 *)&tile_offset, (Vec3 *)&tile_position);
              end_sprite = tile->sprite_2;
              end_left = 0x320000;
              end_top = 0x640000;
              end_right = 0x4b0000;
              end_bottom = 8192000;
            draw_end_tile:;
              Sprite_SetTextureRect(end_sprite, end_left, end_top, end_right, end_bottom);
              Sprite_SetPosition(tile->sprite_2, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              flow_target = tile->cover_sprite;
              Sprite_SetPosition(flow_target, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              break;
            case 11:
              PipeTile_GetPosition(&tile_position, piece);
              Vec3_Copy((Vec3 *)&tile_offset, (Vec3 *)&tile_position);
              end_sprite = tile->sprite_2;
              end_left = 0;
              end_top = 0x4b0000;
              end_right = 0x190000;
              end_bottom = 0x640000;
              goto draw_end_tile;
            case 6:
            case 7:
            case 8:
            case 9:
              break;
            }
            MenuScreen_Render((Screen4 *)piece);
            column = (short)(column + 1);
          } while (column < 6);
          row = (short)(row + 1);
        } while (row < 6);
        if (hacking->unknown_1304 != 0) {
          flash_on = hacking->flash_on;
          if (flash_on != 0) {
            Sprite_Render(hacking->flash_sprite, 0);
          }
        }
        Sprite_SetPosition(hacking->held_tile_sprite, 0x190000, 0xe10000);
        Sprite_SetPosition(hacking->held_flow_sprite, 0x190000, 0xe10000);
        MenuScreen_Render((Screen4 *)((int)hacking + 4632));
        Sprite_Render(hacking->cursor_sprite, 0);
        Sprite_Render(hacking->entry_arrow, 0);
        Sprite_Render(hacking->exit_arrow, 0);
        app20 = GetApp();
        prompt_y = VCALL(app20->game->renderer, RENDERER_GET_HEIGHT)(app20->game->renderer) - 23;
        prompt_alignment = 0;
        prompt_drawer = GetApp()->game->text;
        prompt = "OK-Increase Flow Speed";
        prompt_x = 60;
      }
      goto draw_prompt;
    }
  }
  return 1;
}

void HackingGame_SetFlowSpeed(Hacking3 *hacking, int difficulty, int value) {
  int row;
  TileRow *tile_row;
  int column;

  hacking->value = value;
  row = 0;
  do {
    tile_row = &hacking->tile_row[row];
    column = 0;
    do {
      if (difficulty == 1) {
        *(short *)((int)tile_row + column * 80 + 1816) = 45;
      } else if (difficulty == 2) {
        *(short *)((int)tile_row + column * 80 + 1816) = 50;
      } else if (difficulty == 3) {
        *(short *)((int)tile_row + column * 80 + 1816) = 55;
      }
      column = (short)(column + 1);
    } while (column < 6);
    row = (short)(row + 1);
  } while (row < 6);
}

void HackingGame_SetUpSprites(HackingGame *hacking) {
  int tiles_file_name;
  Engine *engine;
  int backdrop_height;
  int second_height;
  int third_height;
  App *app;
  App *app2;
  int screen_height;
  int panel_height;
  App *app3;
  App *app4;
  int banner_screen_height;
  int banner_height;
  App *app5;
  Quad *tiles_sprite;
  int finished_name;

  Game_SetStateFlag(GetApp()->game, 100);
  engine = GetApp()->engine;
  hacking->unknown_1319 = 0;
  hacking->menu_selection = 0;
  hacking->result = 0;
  hacking->is_menu_open = 1;
  hacking->unknown_2769 = 0;
  hacking->option_count = 0;
  hacking->tutorial_page = 0;
  hacking->is_overloaded = 0;
  hacking->is_alarm_triggered = 0;
  hacking->unknown_276c = 0;
  hacking->unknown_12c0 = 0;
  hacking->unknown_12c4 = 80;
  hacking->unknown_12c8 = 0;
  hacking->unknown_12cc = 0;
  hacking->unknown_12d0 = 0;
  hacking->unknown_12d4 = 0;
  hacking->cursor_row = 0;
  hacking->start_row = 0;
  hacking->end_row = 0;
  hacking->unknown_12b8 = 0;
  hacking->unknown_132c = 1;
  hacking->unknown_12ba = 0;
  hacking->unknown_12be = 0;
  hacking->unknown_1304 = 0;
  hacking->unknown_1308 = 0;
  backdrop_height = VCALL(engine->renderer, RENDERER_GET_HEIGHT)(engine->renderer);
  Sprite_SetSize(hacking->backdrop, 0, 0, VCALL(engine->renderer, RENDERER_GET_WIDTH)(engine->renderer) * 0x10000,
                 backdrop_height * 0x10000);
  Sprite_SetPosition(hacking->backdrop, 0, 0);
  second_height = VCALL(engine->renderer, RENDERER_GET_HEIGHT)(engine->renderer);
  Sprite_SetSize(hacking->quad, 0, 0, VCALL(engine->renderer, RENDERER_GET_WIDTH)(engine->renderer) * 0x10000,
                 second_height * 0x10000);
  third_height = VCALL(engine->renderer, RENDERER_GET_HEIGHT)(engine->renderer);
  Sprite_SetSize(hacking->quad_2, 0, 0, VCALL(engine->renderer, RENDERER_GET_WIDTH)(engine->renderer) * 0x10000,
                 third_height * 0x10000);
  Sprite_SetSize(hacking->cursor_sprite, 0, 0, 0x1b0000, 0x170000);
  Sprite_SetTextureRect(hacking->cursor_sprite, 0x4b0000, 0x640000, 0x640000, 8192000);
  hacking->cursor_sprite->is_blended = 1;
  hacking->cursor_sprite->blend_mode = 1;
  Sprite_SetSize(hacking->entry_arrow, 0, 0, 0x190000, 0x190000);
  Sprite_SetTextureRect(hacking->entry_arrow, 0x4b0000, 0x960000, 0x640000, 0xaf0000);
  hacking->entry_arrow->is_blended = 1;
  hacking->entry_arrow->blend_mode = 1;
  Sprite_SetSize(hacking->exit_arrow, 0, 0, 0x190000, 0x190000);
  hacking->exit_arrow->is_blended = 1;
  hacking->exit_arrow->blend_mode = 1;
  Sprite_SetSize(hacking->flash_sprite, 0, 0, 0x1b0000, 0x170000);
  Sprite_SetTextureRect(hacking->flash_sprite, 0, 0x4b0000, 0x190000, 0x640000);
  hacking->flash_sprite->is_blended = 1;
  hacking->flash_sprite->blend_mode = 1;
  Sprite_SetTextureRect(hacking->menu_panel, 0x10000, 0, 0xd20000, 0x9c0000);
  Sprite_SetSize(hacking->menu_panel, 0, 0, 0xd10000, 0x9c0000);
  app = GetApp();
  Sprite_SetPosition(
      hacking->menu_panel, 0x10000,
      ((VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer) - (hacking->menu_panel->height >> 16)) >>
       1) *
          0x10000);
  hacking->menu_panel->is_blended = 1;
  hacking->menu_panel->blend_mode = 1;
  Sprite_SetTextureRect(hacking->button_highlight, 0x30000, 0x9e0000, 0x680000, 0xb00000);
  Sprite_SetSize(hacking->button_highlight, 0, 0, 0x650000, 0x110000);
  Sprite_SetPosition(hacking->button_highlight, 0, 0);
  hacking->button_highlight->is_blended = 1;
  hacking->button_highlight->blend_mode = 1;
  Sprite_SetTextureRect(hacking->button_sprite, 0x6c0000, 0x9e0000, 0xd20000, 0xb00000);
  Sprite_SetPosition(hacking->button_sprite, 0, 0);
  hacking->button_sprite->is_blended = 1;
  hacking->button_sprite->blend_mode = 1;
  Sprite_SetTextureRect(hacking->speed_marker, 0xd40000, 0x40000, 0xd90000, 0xf0000);
  Sprite_SetSize(hacking->speed_marker, 0, 0, 0x50000, 0xb0000);
  Sprite_SetPosition(hacking->speed_marker, 0, 0);
  hacking->speed_marker->is_blended = 1;
  hacking->speed_marker->blend_mode = 1;
  Sprite_SetSize((Quad *)hacking->wallet_sprite, 0, 0, 0x380000, 0x220000);
  Sprite_SetTextureRect((Quad *)hacking->wallet_sprite, 0, 0, 0x380000, 0x220000);
  app2 = GetApp();
  screen_height = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer);
  panel_height = hacking->wallet_sprite->unknown_f0;
  app3 = GetApp();
  Sprite_SetPosition((Quad *)hacking->wallet_sprite,
                     (VCALL(app3->game->renderer, RENDERER_GET_WIDTH)(app3->game->renderer) - 10 -
                      (hacking->wallet_sprite->unknown_ec >> 16)) *
                         0x10000,
                     ((screen_height >> 1) - (panel_height >> 16)) * 0x10000);
  hacking->wallet_sprite->unknown_b8 = 1;
  hacking->wallet_sprite->unknown_bc = 1;
  Sprite_SetTextureRect((Quad *)hacking->tutorial_sprite, 0, 0, 0xde0000, 0x7f0000);
  Sprite_SetSize((Quad *)hacking->tutorial_sprite, 0, 0, 0xde0000, 0x7f0000);
  Sprite_SetPosition((Quad *)hacking->tutorial_sprite, 0, 0);
  hacking->tutorial_sprite->unknown_b8 = 1;
  hacking->tutorial_sprite->unknown_bc = 1;
  Sprite_SetTextureRect((Quad *)hacking->last_tutorial_sprite, 0, 0, 0xde0000, 0x800000);
  Sprite_SetSize((Quad *)hacking->last_tutorial_sprite, 0, 0, 0xde0000, 0x800000);
  Sprite_SetPosition((Quad *)hacking->last_tutorial_sprite, 0, 0);
  hacking->last_tutorial_sprite->unknown_b8 = 1;
  hacking->last_tutorial_sprite->unknown_bc = 1;
  Sprite_SetTextureRect((Quad *)hacking->result_panel, 0, 0, 0x1000000, 0x9d0000);
  Sprite_SetSize((Quad *)hacking->result_panel, 0, 0, 0x1000000, 0x9d0000);
  app4 = GetApp();
  banner_screen_height = VCALL(app4->game->renderer, RENDERER_GET_HEIGHT)(app4->game->renderer);
  banner_height = hacking->result_panel->unknown_f0;
  app5 = GetApp();
  Sprite_SetPosition((Quad *)hacking->result_panel,
                     (VCALL(app5->game->renderer, RENDERER_GET_WIDTH)(app5->game->renderer) -
                      (hacking->result_panel->unknown_ec >> 16)) *
                             0x10000 >>
                         1,
                     (banner_screen_height - (banner_height >> 16)) * 0x10000 >> 1);
  hacking->result_panel->unknown_b8 = 1;
  hacking->result_panel->unknown_bc = 1;
  Sprite_SetSize(hacking->held_tile_sprite, 0, 0, 0x1b0000, 0x170000);
  Sprite_SetTextureRect(hacking->held_tile_sprite, 0, 0, 0x190000, 0x190000);
  Sprite_SetPosition(hacking->held_tile_sprite, 0x340000, 0xa70000);
  hacking->held_tile_sprite->is_blended = 1;
  hacking->held_tile_sprite->blend_mode = 1;
  tiles_sprite = hacking->held_flow_sprite;
  String_CreateFromTextC((String *)&tiles_file_name, "hack_tiles_25x25.png", NULL);
  VCALL(tiles_sprite, QUAD_LOAD_TEXTURE)(tiles_sprite, &tiles_file_name, 1);
  finished_name = tiles_file_name;
  FREE(finished_name);
  Sprite_SetSize(hacking->held_flow_sprite, 0, 0, 0x1b0000, 0x170000);
  Sprite_SetTextureRect(hacking->held_flow_sprite, 0, 0x190000, 0x190000, 0x320000);
  Sprite_SetPosition(hacking->held_flow_sprite, 0x340000, 0xa70000);
  hacking->held_flow_sprite->is_blended = 1;
  hacking->held_flow_sprite->blend_mode = 1;
}

void HackingGame_Shuffle(HackingGame *hacking, int *values, int count) {
  int last;
  int pass;
  int first_slot;
  int filled;
  int value;
  int slot;
  int index;
  int differences;
  int next;

  last = count - 1;
  pass = 0;
  differences = 0;
  do {
    first_slot = pass * count;
    filled = 0;
    while (last != filled) {
      value = HackingGame_PickRandom(hacking, values, last);
      if (filled == 0) {
        *(int *)((int)hacking + pass * count * 4 + 9936) = value;
        filled = 1;
      } else {
        slot = pass * count + filled;
        index = first_slot;
        while (slot > index) {
          next = index + 1;
          if (*(int *)((int)hacking + index * 4 + 9936) != value) {
            differences++;
          } else {
            differences--;
          }
          index = next;
        }
        if (differences == filled) {
          *(int *)((int)hacking + slot * 4 + 9936) = value;
          filled++;
        }
        differences = 0;
      }
    }
    pass++;
  } while (pass < 1);
}

// Reads a hacking board from a text file, shuffles the pipes and makes it easier if the player owns the right tonics.
void HackingGame_Start(HackingGame *hacking, int difficulty, int board_number, LootTarget *target, int buyout_cost) {
  int board_file[76];
  int layout[18];
  int pieces[18];
  char label[28];
  int movable_kinds[36];
  int shuffled_order[36];
  int list_file[68];
  int random_value;
  int scratch;
  int dollars_left;
  unsigned char options;
  unsigned char options_before_auto_hack;
  int column;
  ColumnTiles *column_tiles;
  int row;
  PipeTile *hard_tile;
  SpeedTile *speed_tile;
  PipeTile *medium_tile;
  int layout_column;
  int layout_row;
  AnyData *board_count;
  int i;
  int layout_value;
  short layout_index;
  int piece;
  int piece_column;
  int piece_row;
  short piece_index;
  int load_column;
  int load_row;
  short *piece_source;
  PipeTile *new_tile;
  int new_piece;
  int fixed_flag;
  short start_row;
  short end_row;
  int movable_flag;
  int movable_count;
  int overload_column;
  int overloads_replaced;
  int overload_row;
  int overload_piece;
  int alarm_column;
  int alarms_replaced;
  int alarm_row;
  int alarm_piece;
  int next_shuffled;
  int fill_column;
  int fill_row;
  PipeTile *fill_tile;
  int fill_piece;
  int is_movable;
  int tile_y;
  int draw_row;
  PipeTile *draw_tile;
  int draw_piece;
  Quad *end_sprite;
  int left;
  int top;
  int right;
  int next_column;
  signed char speed;
  short speed_value;
  int *tile_flag;

  hacking->target = target;
  hacking->board_number = board_number;
  hacking->buyout_cost = buyout_cost;
  hacking->option_count = 2;
  if (difficulty == 1) {
    speed = 2;
    *(signed char *)&hacking->speed = speed;
  } else {
    switch (difficulty) {
    case 3:
      hacking->speed = 32;
      if (GetApp()->game->level->shop->player->has_speedy_hacker != 0) {
        hacking->speed = 16;
      }
      break;
    case 2:
      hacking->speed = 16;
      if (GetApp()->game->level->shop->player->has_speedy_hacker == 0) {
        break;
      }
      speed = 8;
      *(signed char *)&hacking->speed = speed;
      break;
    }
  }
  if (*(unsigned short *)&hacking->buyout_cost != 0) {
    dollars_left = GetApp()->game->level->player->dollars - hacking->buyout_cost;
    if (dollars_left != 0 && dollars_left >= 0) {
      hacking->can_buy_out = 1;
      options = *(signed char *)&hacking->option_count;
      hacking->option_count = (signed char)(options + 1);
    } else {
      hacking->can_buy_out = 0;
    }
  } else {
    hacking->can_buy_out = 0;
  }
  column = 0;
  if (GetApp()->game->level->shop->player->bonus_item_count > 0) {
    options_before_auto_hack = *(signed char *)&hacking->option_count;
    hacking->option_count = (signed char)(options_before_auto_hack + 1);
  }
  do {
    column_tiles = &hacking->column_tiles[column];
    row = 0;
    do {
      if (difficulty == 1) {
        *(short *)((int)column_tiles + row * 80 + 1816) = 30;
      } else {
        switch (difficulty) {
        case 3:
          hard_tile = (PipeTile *)((int)column_tiles + row * 80);
          speed_tile = (SpeedTile *)&hard_tile->has_flow;
          hard_tile->unknown_718 = 43;
          if (GetApp()->game->level->shop->player->has_speedy_hacker != 0) {
            speed_value = 39;
            speed_tile->speed_value = speed_value;
          }
          break;
        case 2:
          medium_tile = (PipeTile *)((int)column_tiles + row * 80);
          speed_tile = (SpeedTile *)&medium_tile->has_flow;
          medium_tile->unknown_718 = 38;
          if (GetApp()->game->level->shop->player->has_speedy_hacker == 0) {
            break;
          }
          speed_value = 33;
          speed_tile->speed_value = speed_value;
          break;
        }
      }
      row = (short)(row + 1);
    } while (row < 6);
    column = (short)(column + 1);
  } while (column < 6);
  GetApp();
  TextFile_Create((TextFile *)board_file);
  hacking->unknown_1330 = 0;
  hacking->cursor_row = 0;
  hacking->start_row = 0;
  hacking->end_row = 0;
  hacking->unknown_12b8 = 0;
  hacking->unknown_132c = 1;
  hacking->unknown_12ba = 0;
  hacking->unknown_1304 = 0;
  hacking->unknown_12be = 0;
  hacking->flash_on = 0;
  hacking->unknown_1264 = 0;
  layout_column = 0;
  layout_row = 0;
  HackingPiece_SetFilled((Piece *)((int)hacking + 4632), 0);
  PipeTile_SetShape((unsigned char *)((int)hacking + 4632), 7);
  TextFile_Create((TextFile *)list_file);
  if (TextFile_Open((TextFile *)list_file, "minigamelevel.txt") != NULL) {
    board_count = TextFile_ReadInt((TextFile *)list_file);
    for (i = 1; i <= (short)(int)board_count; i++) {
      TextFile_ReadString((TextFile *)list_file, label, 5);
      TextFile_ReadLine((TextFile *)list_file, (char *)((int)hacking + 25 * i * 2), 50);
    }
  }
  if (TextFile_Open((TextFile *)board_file, (char *)((int)hacking + 25 * hacking->board_number * 2)) != NULL) {
    TextFile_ReadInt((TextFile *)board_file);
    layout_index = 0;
    do {
      layout_value = (int)TextFile_ReadInt((TextFile *)board_file);
      if (layout_value != 15 && layout_value != 0 && layout_value != 1) {
        *(short *)((int)layout + layout_column * 12 + layout_row * 2) = layout_value;
        layout_row = (short)(layout_row + 1);
        if (layout_row >= 6) {
          layout_column = (short)(layout_column + 1);
          layout_row = 0;
        }
      }
      layout_index = (short)((unsigned short)layout_index + 1);
    } while (layout_index < 64);
    TextFile_ReadInt((TextFile *)board_file);
    piece_column = 0;
    piece_row = 0;
    piece_index = 0;
    do {
      piece = (int)TextFile_ReadInt((TextFile *)board_file);
      switch ((unsigned int)piece) {
      case 1:
        hacking->start_column = piece_column;
        hacking->start_row = piece_row;
        break;
      default:
        *(short *)((int)pieces + piece_row * 12 + piece_column * 2) = piece;
        piece_column = (short)(piece_column + 1);
        if (piece_column >= 6) {
          piece_row = (short)(piece_row + 1);
          piece_column = 0;
        }
      case 0:
      case 15:
        break;
      }
      piece_index = (short)((unsigned short)piece_index + 1);
    } while (piece_index < 64);
    hacking->entry_position = (int)TextFile_ReadInt((TextFile *)board_file);
    hacking->exit_position = (int)TextFile_ReadInt((TextFile *)board_file);
  }
  load_column = 0;
  movable_count = 0;
  do {
    board_file[75] = (int)layout + load_column * 12;
    board_file[74] = (int)pieces + load_column * 12;
    board_file[73] = (int)&hacking->column_tiles[load_column];
    load_row = 0;
    do {
      AEE_GETRAND(&random_value, 1);
      AEE_GETRAND(&scratch, 1);
      piece_source = (short *)(board_file[74] + load_row * 2);
      board_file[72] = (int)piece_source;
      new_tile = (PipeTile *)(board_file[73] + load_row * 80);
      new_piece = (int)new_tile + 1752;
      PipeTile_SetShape((unsigned char *)new_piece, *(unsigned short *)&*piece_source & 255);
      fixed_flag = *(short *)(board_file[75] + load_row * 2) % 14;
      if (fixed_flag != 0) {
        fixed_flag = 1;
      }
      new_tile->is_fixed = fixed_flag;
      new_tile->unknown_6fc = 0;
      new_tile->has_flow = 0;
      new_tile->unknown_704 = 0;
      new_tile->was_filled_down = 0;
      if (hacking->start_column == load_column) {
        start_row = hacking->start_row;
        if (start_row == load_row) {
        endpoint_tile:;
          new_tile->movable_flag = 0;
          goto piece_chosen;
        }
      }
      if (hacking->end_column == load_column) {
        end_row = hacking->end_row;
        if (end_row == load_row) {
          goto endpoint_tile;
        }
      }
      new_tile->movable_flag = 1;
    piece_chosen:;
      if (PipeTile_GetShape((unsigned char *)new_piece) == 11) {
        PipeTile_SetShape((unsigned char *)new_piece, 7);
        HackingPiece_SetFilled((Piece *)new_piece, 1);
      }
      if (PipeTile_GetShape((unsigned char *)new_piece) == 9) {
        PipeTile_SetShape((unsigned char *)new_piece, 7);
        HackingPiece_SetFilled((Piece *)new_piece, 2);
      }
      if (PipeTile_GetShape((unsigned char *)new_piece) == 10) {
        PipeTile_SetShape((unsigned char *)new_piece, 6);
        HackingPiece_SetFilled((Piece *)new_piece, 1);
      }
      if (PipeTile_GetShape((unsigned char *)new_piece) == 8) {
        PipeTile_SetShape((unsigned char *)new_piece, 6);
        HackingPiece_SetFilled((Piece *)new_piece, 2);
      }
      if (PipeTile_GetShape((unsigned char *)new_piece) != 12 && PipeTile_GetShape((unsigned char *)new_piece) != 13) {
        movable_flag = new_tile->movable_flag;
        if (movable_flag != 0) {
          movable_kinds[movable_count] = *(short *)board_file[72];
          shuffled_order[movable_count] = movable_count;
          movable_count++;
        }
      }
      load_row = (short)(load_row + 1);
    } while (load_row < 6);
    load_column = (short)(load_column + 1);
  } while (load_column < 6);
  AEE_GETRAND(&random_value, 1);
  AEE_GETRAND(&scratch, 1);
  if (GetApp()->game->level->shop->player->has_alarm_expert != 0 ||
      GetApp()->game->level->shop->player->has_focused_hacker != 0) {
    *(unsigned char *)&scratch = (signed char)((*(unsigned char *)&scratch & 1) + 1);
  }
  if (GetApp()->game->level->shop->player->has_focused_hacker != 0) {
    overload_column = 0;
    overloads_replaced = 0;
    do {
      board_file[71] = (int)&hacking->column_tiles[overload_column];
      overload_row = 0;
      do {
        if (overloads_replaced < *(unsigned char *)&scratch) {
          overload_piece = board_file[71] + overload_row * 80 + 1752;
          if (PipeTile_GetShape((unsigned char *)overload_piece) == 13) {
            PipeTile_SetShape((unsigned char *)overload_piece, *(unsigned char *)&random_value % 7 + 2);
            overloads_replaced = (short)(overloads_replaced + 1);
          }
        }
        overload_row = (short)(overload_row + 1);
      } while (overload_row < 6);
      overload_column = (short)(overload_column + 1);
    } while (overload_column < 6);
  } else if (GetApp()->game->level->shop->player->has_alarm_expert != 0) {
    alarm_column = 0;
    alarms_replaced = 0;
    do {
      board_file[70] = (int)&hacking->column_tiles[alarm_column];
      alarm_row = 0;
      do {
        if (alarms_replaced < *(unsigned char *)&scratch) {
          alarm_piece = board_file[70] + alarm_row * 80 + 1752;
          if (PipeTile_GetShape((unsigned char *)alarm_piece) == 12) {
            PipeTile_SetShape((unsigned char *)alarm_piece, *(unsigned char *)&random_value % 7 + 2);
            alarms_replaced = (short)(alarms_replaced + 1);
          }
        }
        alarm_row = (short)(alarm_row + 1);
      } while (alarm_row < 6);
      alarm_column = (short)(alarm_column + 1);
    } while (alarm_column < 6);
  }
  next_shuffled = 0;
  HackingGame_Shuffle(hacking, shuffled_order, movable_count);
  fill_column = 0;
  do {
    board_file[69] = (int)&hacking->column_tiles[fill_column];
    fill_row = 0;
    do {
      fill_tile = (PipeTile *)(board_file[69] + fill_row * 80);
      fill_piece = (int)fill_tile + 1752;
      if (fill_tile->is_fixed == 0 && PipeTile_GetShape((unsigned char *)fill_piece) != 12 &&
          PipeTile_GetShape((unsigned char *)fill_piece) != 13) {
        is_movable = fill_tile->movable_flag;
        if (is_movable != 0) {
          PipeTile_SetShape((unsigned char *)fill_piece,
                            movable_kinds[*(int *)((int)hacking + next_shuffled * 4 + 9936)] & 255);
          next_shuffled = (short)(next_shuffled + 1);
          if (PipeTile_GetShape((unsigned char *)fill_piece) == 11) {
            PipeTile_SetShape((unsigned char *)fill_piece, 7);
            HackingPiece_SetFilled((Piece *)fill_piece, 1);
            hacking->speed = (signed char)(hacking->speed + 1);
          }
          if (PipeTile_GetShape((unsigned char *)fill_piece) == 9) {
            PipeTile_SetShape((unsigned char *)fill_piece, 7);
            HackingPiece_SetFilled((Piece *)fill_piece, 2);
            hacking->speed = (signed char)(hacking->speed - 1);
          }
          if (PipeTile_GetShape((unsigned char *)fill_piece) == 10) {
            PipeTile_SetShape((unsigned char *)fill_piece, 6);
            HackingPiece_SetFilled((Piece *)fill_piece, 1);
            hacking->speed = (signed char)(hacking->speed + 1);
          }
          if (PipeTile_GetShape((unsigned char *)fill_piece) == 8) {
            PipeTile_SetShape((unsigned char *)fill_piece, 6);
            HackingPiece_SetFilled((Piece *)fill_piece, 2);
            hacking->speed = (signed char)(hacking->speed - 1);
          }
        }
      }
      fill_row = (short)(fill_row + 1);
    } while (fill_row < 6);
    fill_column = (short)(fill_column + 1);
  } while (fill_column < 6);
  HackingGame_PlaceEndpoints(hacking);
  Sprite_SetPosition(hacking->cursor_sprite, 0x250000, 0x2a0000);
  hacking->cursor_column = 0;
  hacking->cursor_row = 0;
  scratch = 0x170000;
  Sprite_SetSize(hacking->held_tile_sprite, 0, 0, 0x1b0000, scratch);
  scratch = 0x190000;
  Sprite_SetTextureRect(hacking->held_tile_sprite, 0, 0, 0x190000, scratch);
  Sprite_SetPosition(hacking->held_tile_sprite, 0x340000, 0xa70000);
  hacking->held_tile_sprite->is_blended = 1;
  hacking->held_tile_sprite->blend_mode = 1;
  scratch = 0x170000;
  Sprite_SetSize(hacking->held_flow_sprite, 0, 0, 0x1b0000, scratch);
  scratch = 0x320000;
  Sprite_SetTextureRect(hacking->held_flow_sprite, 0, 0x190000, 0x190000, scratch);
  Sprite_SetPosition(hacking->held_flow_sprite, 0x340000, 0xa70000);
  hacking->held_flow_sprite->is_blended = 1;
  hacking->held_flow_sprite->blend_mode = 1;
  random_value = 0;
  do {
    tile_y = 23 * random_value;
    board_file[68] = (int)&hacking->column_tiles[random_value];
    draw_row = 0;
    do {
      draw_tile = (PipeTile *)(board_file[68] + draw_row * 80);
      tile_flag = (int *)((int)draw_tile + 1828);
      *tile_flag = 0;
      draw_tile->unknown_710 = 60;
      draw_tile->unknown_720 = 2;
      draw_piece = (int)draw_tile + 1752;
      draw_tile->unknown_714 = 0;
      switch (PipeTile_GetShape((unsigned char *)draw_piece) - 2) {
      default:
        break;
      case 5:
        scratch = 0x170000;
        Sprite_SetSize(draw_tile->sprite_2, 0, 0, 0x1b0000, scratch);
        GridCell_SetPosition((Cell *)draw_piece, (short)(27 * draw_row), (short)tile_y);
        draw_tile->sprite_2->is_blended = 1;
        draw_tile->sprite_2->blend_mode = 1;
        scratch = 0x170000;
        Sprite_SetSize(draw_tile->flow_sprite, 0, 0, 0x1b0000, scratch);
        draw_tile->flow_sprite->is_blended = 1;
        draw_tile->flow_sprite->blend_mode = 1;
        scratch = 0x170000;
        Sprite_SetSize(draw_tile->cover_sprite, 0, 0, 0x1b0000, scratch);
        scratch = 8192000;
        Sprite_SetTextureRect(draw_tile->cover_sprite, 0, 0x640000, 0x190000, scratch);
        draw_tile->cover_sprite->is_blended = 1;
        draw_tile->cover_sprite->blend_mode = 1;
        scratch = 0x170000;
        Sprite_SetSize((Quad *)draw_tile->tile_sprite, 0, 0, 0x1b0000, scratch);
        scratch = 0x9b0000;
        Sprite_SetTextureRect((Quad *)draw_tile->tile_sprite, 0x190000, 0x960000, 0x320000, scratch);
        draw_tile->tile_sprite->unknown_b8 = 1;
        draw_tile->tile_sprite->unknown_bc = 1;
        hacking->unknown_1264 = 1;
        break;
      case 0:
      case 1:
      case 2:
      case 3:
      case 4:
        scratch = 0x170000;
        Sprite_SetSize(draw_tile->sprite_2, 0, 0, 0x1b0000, scratch);
        draw_tile->sprite_2->is_blended = 1;
        draw_tile->sprite_2->blend_mode = 1;
        GridCell_SetPosition((Cell *)draw_piece, (short)(27 * draw_row), (short)tile_y);
        scratch = 0x170000;
        Sprite_SetSize(draw_tile->flow_sprite, 0, 0, 0x1b0000, scratch);
        draw_tile->flow_sprite->is_blended = 1;
        draw_tile->flow_sprite->blend_mode = 1;
        scratch = 0x170000;
        Sprite_SetSize(draw_tile->cover_sprite, 0, 0, 0x1b0000, scratch);
        scratch = 8192000;
        Sprite_SetTextureRect(draw_tile->cover_sprite, 0, 0x640000, 0x190000, scratch);
        draw_tile->cover_sprite->is_blended = 1;
        draw_tile->cover_sprite->blend_mode = 1;
        scratch = 0x170000;
        Sprite_SetSize((Quad *)draw_tile->tile_sprite, 0, 0, 0x1b0000, scratch);
        draw_tile->tile_sprite->unknown_b8 = 1;
        draw_tile->tile_sprite->unknown_bc = 1;
        hacking->unknown_1264 = 1;
        break;
      case 10:
        scratch = 0x170000;
        Sprite_SetSize(draw_tile->sprite_2, 0, 0, 0x1b0000, scratch);
        draw_tile->sprite_2->is_blended = 1;
        draw_tile->sprite_2->blend_mode = 1;
        scratch = 8192000;
        end_sprite = draw_tile->sprite_2;
        left = 0x320000;
        top = 0x640000;
        right = 0x4b0000;
      draw_end_tile:;
        Sprite_SetTextureRect(end_sprite, left, top, right, scratch);
        GridCell_SetPosition((Cell *)draw_piece, (short)(27 * draw_row), (short)tile_y);
        scratch = 0x170000;
        Sprite_SetSize(draw_tile->cover_sprite, 0, 0, 0x1b0000, scratch);
        scratch = 8192000;
        Sprite_SetTextureRect(draw_tile->cover_sprite, 0, 0x640000, 0x190000, scratch);
        draw_tile->cover_sprite->is_blended = 1;
        draw_tile->cover_sprite->blend_mode = 1;
        draw_tile->unknown_704 = 1;
        hacking->speed = (signed char)(hacking->speed + 1);
        break;
      case 11:
        scratch = 0x170000;
        Sprite_SetSize(draw_tile->sprite_2, 0, 0, 0x1b0000, scratch);
        draw_tile->sprite_2->is_blended = 1;
        draw_tile->sprite_2->blend_mode = 1;
        scratch = 0x640000;
        end_sprite = draw_tile->sprite_2;
        left = 0;
        top = 0x4b0000;
        right = 0x190000;
        goto draw_end_tile;
      case 6:
      case 7:
      case 8:
      case 9:
        break;
      }
      draw_row = (short)(draw_row + 1);
    } while (draw_row < 6);
    next_column = random_value + 1;
    random_value = (short)next_column;
  } while ((short)next_column < 6);
  hacking->speed_bar_width = (signed char)((unsigned int)(124 * hacking->speed) / 40);
  TextFile_Destroy((TextFile *)list_file, 0);
  TextFile_Destroy((TextFile *)board_file, 0);
}

void HackingGame_StartFlow(HackingGame *hacking, int offset) {
  if (hacking->entry_position < 6) {
    hacking->entry_side = 0;
    switch (PipeTile_GetShape(
                (unsigned char *)((int)hacking + hacking->start_column * 480 + hacking->start_row * 80 + 1752)) -
            2) {
    default:
      break;
    case 0:
    case 3:
      AT(int, *(int *)((int)hacking + hacking->start_column * 480 + hacking->start_row * 80 + 1784), 224) =
          (int)hacking->quad_2->texture;
      hacking->flow_direction = 1;
    case 4:
      break;
    case 1:
      hacking->flow_direction = 2;
      break;
    case 2:
      hacking->flow_direction = 3;
      break;
    case 5:
      hacking->flow_direction = 1;
      break;
    }
  } else if (hacking->entry_position < 12) {
    hacking->entry_side = 1;
    switch (PipeTile_GetShape(
                (unsigned char *)((int)hacking + hacking->start_column * 480 + hacking->start_row * 80 + 1752)) -
            2) {
    default:;
    case 3:
    case 5:
      break;
    case 4:
      hacking->flow_direction = 2;
      break;
    case 0:
    case 2:
      hacking->flow_direction = 0;
      break;
    case 1:
      hacking->flow_direction = 1;
      break;
    }
  } else if (hacking->entry_position < 18) {
    hacking->entry_side = 2;
    switch (PipeTile_GetShape(
                (unsigned char *)((int)hacking + hacking->start_column * 480 + hacking->start_row * 80 + 1752)) -
            2) {
    default:;
    case 4:
      break;
    case 2:
      AT(int, *(int *)((int)hacking + hacking->start_column * 480 + hacking->start_row * 80 + 1784), 224) =
          (int)hacking->quad_2->texture;
      hacking->flow_direction = 0;
      break;
    case 0:
      hacking->flow_direction = 2;
      break;
    case 1:
    case 5:
      hacking->flow_direction = 0;
      break;
    case 3:
      hacking->flow_direction = 3;
      break;
    }
  } else {
    if (hacking->entry_position >= 24) {
      return;
    }
    hacking->entry_side = 3;
    switch (PipeTile_GetShape(
                (unsigned char *)((int)hacking + hacking->start_column * 480 + hacking->start_row * 80 + 1752)) -
            2) {
    default:
      break;
    case 1:
      hacking->flow_direction = 0;
      break;
    case 3:
    case 4:
      hacking->flow_direction = 3;
      break;
    case 0:
    case 2:
      hacking->flow_direction = 1;
      break;
    }
  }
}

Vec3 *HackingGame_SwapTile(HackingGame2 *hacking) {
  int next_shape;
  int next_variant;
  int cursor_shape;
  int cursor_variant;
  Quad *sprite;
  Quad *first_sprite;
  Quad *second_sprite;
  int left;
  int top;
  int right;
  int bottom;

  next_shape = PipeTile_GetShape((unsigned char *)&hacking->tile);
  next_variant = PipeTile_GetVariant(&hacking->tile);
  cursor_shape = PipeTile_GetShape(
      (unsigned char *)((int)hacking + hacking->cursor_row * 480 + hacking->cursor_column * 80 + 1752));
  cursor_variant =
      PipeTile_GetVariant((Tile *)((int)hacking + hacking->cursor_row * 480 + hacking->cursor_column * 80 + 1752));
  PipeTile_SetShape((unsigned char *)((int)hacking + hacking->cursor_row * 480 + hacking->cursor_column * 80 + 1752),
                    next_shape);
  HackingPiece_SetFilled((Piece *)((int)hacking + hacking->cursor_row * 480 + hacking->cursor_column * 80 + 1752),
                         next_variant);
  HackingPiece_SetFilled((Piece *)&hacking->tile, cursor_variant);
  PipeTile_SetShape((unsigned char *)&hacking->tile, cursor_shape);
  switch (PipeTile_GetShape((unsigned char *)&hacking->tile) - 2) {
  default:
    break;
  case 5:
    if (PipeTile_GetVariant(&hacking->tile) == 1) {
      Sprite_SetTextureRect((Quad *)hacking->tile.unknown_18, 0x960000, 0x190000, 0xaf0000, 0x320000);
      sprite = (Quad *)hacking->tile.unknown_14;
      left = 0x960000;
      top = 0;
      right = 0xaf0000;
      bottom = 0x190000;
    } else {
      first_sprite = (Quad *)hacking->tile.unknown_14;
      if (PipeTile_GetVariant(&hacking->tile) == 2) {
        Sprite_SetTextureRect(first_sprite, 0xe10000, 0, 0xfa0000, 0x190000);
        sprite = (Quad *)hacking->tile.unknown_18;
        left = 0xe10000;
        top = 0x190000;
        right = 0xfa0000;
      } else {
        Sprite_SetTextureRect(first_sprite, 0, 0, 0x190000, 0x190000);
        sprite = (Quad *)hacking->tile.unknown_18;
        left = 0;
        top = 0x190000;
        right = 0x190000;
      }
      bottom = 0x320000;
    }
    Sprite_SetTextureRect(sprite, left, top, right, bottom);
    break;
  case 4:
    if (PipeTile_GetVariant(&hacking->tile) == 1) {
      Sprite_SetTextureRect((Quad *)hacking->tile.unknown_14, 0xaf0000, 0, 0xc80000, 0x190000);
      sprite = (Quad *)hacking->tile.unknown_18;
      left = 0xaf0000;
      top = 0x190000;
      right = 0xc80000;
    } else {
      second_sprite = (Quad *)hacking->tile.unknown_14;
      if (PipeTile_GetVariant(&hacking->tile) == 2) {
        Sprite_SetTextureRect(second_sprite, 0xc80000, 0, 0xe10000, 0x190000);
        sprite = (Quad *)hacking->tile.unknown_18;
        left = 0xc80000;
        top = 0x190000;
        right = 0xe10000;
      } else {
        Sprite_SetTextureRect(second_sprite, 0x190000, 0, 0x320000, 0x190000);
        sprite = (Quad *)hacking->tile.unknown_18;
        left = 0x190000;
        top = 0x190000;
        right = 0x320000;
      }
    }
    bottom = 0x320000;
    Sprite_SetTextureRect(sprite, left, top, right, bottom);
    break;
  case 3:
    Sprite_SetTextureRect((Quad *)hacking->tile.unknown_14, 0x320000, 0, 0x4b0000, 0x190000);
    sprite = (Quad *)hacking->tile.unknown_18;
    left = 0x320000;
    top = 0x190000;
    right = 0x4b0000;
    bottom = 0x320000;
    Sprite_SetTextureRect(sprite, left, top, right, bottom);
    break;
  case 2:
    Sprite_SetTextureRect((Quad *)hacking->tile.unknown_14, 0x4b0000, 0, 0x640000, 0x190000);
    sprite = (Quad *)hacking->tile.unknown_18;
    left = 0x4b0000;
    top = 0x190000;
    right = 0x640000;
    bottom = 0x320000;
    Sprite_SetTextureRect(sprite, left, top, right, bottom);
    break;
  case 0:
    Sprite_SetTextureRect((Quad *)hacking->tile.unknown_14, 0x640000, 0, 8192000, 0x190000);
    sprite = (Quad *)hacking->tile.unknown_18;
    left = 0x640000;
    top = 0x190000;
    right = 8192000;
    bottom = 0x320000;
    Sprite_SetTextureRect(sprite, left, top, right, bottom);
    break;
  case 1:
    Sprite_SetTextureRect((Quad *)hacking->tile.unknown_14, 8192000, 0, 0x960000, 0x190000);
    sprite = (Quad *)hacking->tile.unknown_18;
    left = 8192000;
    top = 0x190000;
    right = 0x960000;
    bottom = 0x320000;
    Sprite_SetTextureRect(sprite, left, top, right, bottom);
    break;
  }
  Sprite_SetPosition((Quad *)hacking->tile.unknown_14, 0x340000, 0xa70000);
  return Sprite_SetPosition((Quad *)hacking->tile.unknown_18, 0x340000, 0xa70000);
}

HackingGame2 *HackingGame_TickStartDelay(HackingGame2 *hacking, int unused) {
  unsigned short ticks;

  ticks = hacking->leak_ticks;
  hacking->leak_ticks = ticks + 1;
  if ((short)(ticks + 1) > 60) {
    hacking->leak_ticks = 0;
    hacking->is_waiting_to_start = 0;
    return (HackingGame2 *)((int)hacking + 4096);
  }
  return hacking;
}

// Runs the pipe puzzle for hacking: the opening menu, moving and swapping tiles, the flowing liquid and the win or lose
// result.
int HackingGame_Update(HackingGame2 *hacking, int unused) {
  HackingScratch scratch;
  Position position;
  BrewHelpers *helpers;
  App *app;
  App *app2;
  App *app3;
  unsigned char tool_volume;
  BrewHelpers *helpers2;
  App *app4;
  App *app5;
  unsigned char refused_volume;
  unsigned char cancel_volume;
  unsigned char cancel_volume_again;
  VendingMachine *cancelled_device;
  App *app6;
  App *app7;
  App *app8;
  App *app9;
  App *app10;
  App *app11;
  unsigned char success_volume;
  unsigned char vending_volume;
  App *app12;
  Entity *bot;
  unsigned char failure_volume;
  App *app13;
  VendingMachine *won_device;
  AnyData *text_y;
  TextDrawer *text;
  char *message;
  unsigned char reward_health;
  unsigned char reward_eve;
  VendingMachine *lost_device;
  App *app14;
  App *app15;
  VendingMachine *quit_device;
  App *app16;
  App *app17;
  App *app18;
  App *app19;
  App *app20;
  App *app21;
  App *app22;
  App *app23;
  App *app24;
  PipeTile *cursor_tile;
  App *app25;
  App *app26;
  App *app27;
  int down_held;
  App *app28;
  int left_held;
  App *app29;
  int right_held;
  App *app30;
  int up_held;
  int row;
  App *app31;
  App *app32;
  int column;
  PipeTile *tile;
  int tile_pointer;
  int was_filled_down;
  char *sprite_y;
  TileSprite *tile_sprite;
  int was_filled_across;
  CameraNode *sprite_x;
  int was_filled_bend_c;
  int was_filled_bend_a;
  int was_filled_bend_b;
  int reached_exit;
  int was_filled_bend_d;
  App *app33;
  App *app34;
  short next_row;
  short next_column;

  helpers = GET_HELPER();
  if (hacking->is_showing_tutorial != 0) {
    app = helpers->GetAppInstance();
    if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_SELECT) != 0) {
      ((void (*)())Game_QueueKeyRelease)(GetApp()->game, KEY_SELECT);
      hacking->tutorial_page = (signed char)(hacking->tutorial_page + 1);
    }
    if (hacking->tutorial_page > 2) {
      GetApp()->game->level->unknown_1f4 = 0;
      hacking->is_showing_tutorial = 0;
    }
  check_quit:;
    app33 = GetApp();
    if (VCALL(app33->game->input, INPUT_IS_KEY_DOWN)(app33->game->input, KEY_CLEAR) != 0) {
      Level_ChangeState(GetApp()->game->level, 10, 10);
      app34 = GetApp();
      VCALL(app34->game->input, INPUT_CLEAR_ALL_KEYS)(app34->game->input);
    }
  } else {
    if (hacking->is_menu_open != 0) {
      app2 = helpers->GetAppInstance();
      if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_SELECT) != 0) {
        ((void (*)())Game_QueueKeyRelease)(GetApp()->game, KEY_SELECT);
        switch ((unsigned int)hacking->menu_choice) {
        case 3:
          if (GetApp()->game->level->shop->player->bonus_item_count > 0) {
            app3 = GetApp();
            app3->game->level->shop->player->bonus_item_count =
                *(unsigned short *)&app3->game->level->shop->player->bonus_item_count - 1;
            hacking->is_menu_open = 0;
            hacking->result = 1;
          }
          tool_volume = GetApp()->game->level->values->dialog_rumble;
          Game_SetStateFlag(GetApp()->game, tool_volume);
          break;
        case 0:
          if (GetApp()->game->level_number == 2 && GetApp()->game->level->unknown_1f4 == 1 &&
              GetApp()->game->level->unknown_74 == 0) {
            hacking->is_showing_tutorial = 1;
          }
          app6 = GetApp();
          VCALL(app6->game->sound, SOUND_PLAY)(app6->game->sound, 23);
          hacking->is_menu_open = 0;
          break;
        case 1:
          cancel_volume = GetApp()->game->level->values->dialog_rumble;
          Game_SetStateFlag(GetApp()->game, cancel_volume);
          Level_ChangeState(GetApp()->game->level, 35, 1);
          cancel_volume_again = GetApp()->game->level->values->dialog_rumble;
          Game_SetStateFlag(GetApp()->game, cancel_volume_again);
          cancelled_device = hacking->device;
          if (cancelled_device->type == 4 || cancelled_device->type == 5 || cancelled_device->type == 6) {
            cancelled_device->unknown_149 = 0;
          } else if (cancelled_device->type == 23) {
            cancelled_device->unknown_2a2 = 0;
          }
          break;
        case 2:
          helpers2 = GET_HELPER();
          if (hacking->can_buy_out != 0) {
            app4 = helpers2->GetAppInstance();
          buy_out:;
            ((void (*)())Inventory_SpendDollars)((Inventory *)&app4->game->level->player->inventory,
                                                 hacking->buy_out_price);
            hacking->is_menu_open = 0;
            hacking->result = 1;
          } else if (helpers2->GetAppInstance()->game->level->shop->player->bonus_item_count > 0) {
            app5 = GetApp();
            app5->game->level->shop->player->bonus_item_count =
                *(unsigned short *)&app5->game->level->shop->player->bonus_item_count - 1;
            hacking->is_menu_open = 0;
            hacking->result = 1;
          } else {
            if (hacking->can_buy_out != 0 && GetApp()->game->level->shop->player->bonus_item_count > 0) {
              app4 = GetApp();
              goto buy_out;
            }
            refused_volume = GetApp()->game->level->values->dialog_rumble;
            Game_SetStateFlag(GetApp()->game, refused_volume);
            Level_ChangeState(GetApp()->game->level, 35, 1);
          }
          break;
        }
      }
      app7 = GetApp();
      if (VCALL(app7->game->input, INPUT_IS_KEY_DOWN)(app7->game->input, KEY_LEFT) != 0) {
        if (hacking->menu_choice == 0) {
          hacking->menu_choice = 1;
        } else if (hacking->menu_choice == 1) {
          hacking->menu_choice = 0;
        } else if (hacking->menu_choice == 2) {
          if (hacking->menu_size == 4) {
            hacking->menu_choice = 3;
          }
        } else if (hacking->menu_choice == 3 && hacking->can_buy_out != 0) {
          hacking->menu_choice = 2;
        }
        ((void (*)())Game_QueueKeyRelease)(GetApp()->game, KEY_LEFT);
      }
      app8 = GetApp();
      if (VCALL(app8->game->input, INPUT_IS_KEY_DOWN)(app8->game->input, KEY_RIGHT) != 0) {
        if (hacking->menu_choice == 0) {
          hacking->menu_choice = 1;
        } else if (hacking->menu_choice == 1) {
          hacking->menu_choice = 0;
        } else if (hacking->menu_choice == 2 && GetApp()->game->level->shop->player->bonus_item_count > 0) {
          hacking->menu_choice = 3;
        } else if (hacking->menu_choice == 3 && hacking->can_buy_out != 0) {
          hacking->menu_choice = 2;
        }
        ((void (*)())Game_QueueKeyRelease)(GetApp()->game, KEY_RIGHT);
      }
      app9 = GetApp();
      if (VCALL(app9->game->input, INPUT_IS_KEY_DOWN)(app9->game->input, KEY_UP) != 0) {
        if (hacking->menu_choice == 0) {
          if (hacking->can_buy_out != 0) {
            hacking->menu_choice = 2;
          }
        } else if (hacking->menu_choice == 2) {
          hacking->menu_choice = 0;
        } else if (hacking->menu_choice == 1 && GetApp()->game->level->shop->player->bonus_item_count > 0) {
          hacking->menu_choice = 3;
        } else if (hacking->menu_choice == 3) {
          hacking->menu_choice = 1;
        }
        ((void (*)())Game_QueueKeyRelease)(GetApp()->game, KEY_UP);
      }
      app10 = GetApp();
      if (VCALL(app10->game->input, INPUT_IS_KEY_DOWN)(app10->game->input, KEY_DOWN) != 0) {
        if (hacking->menu_choice == 0) {
          if (hacking->can_buy_out != 0) {
            hacking->menu_choice = 2;
          }
        } else if (hacking->menu_choice == 2) {
          hacking->menu_choice = 0;
        } else if (hacking->menu_choice == 1 && GetApp()->game->level->shop->player->bonus_item_count > 0) {
          hacking->menu_choice = 3;
        } else if (hacking->menu_choice == 3) {
          hacking->menu_choice = 1;
        }
        ((void (*)())Game_QueueKeyRelease)(GetApp()->game, KEY_DOWN);
      }
      goto check_quit;
    }
    if (hacking->result_stage != 0) {
      app11 = helpers->GetAppInstance();
      if (VCALL(app11->game->input, INPUT_IS_KEY_DOWN)(app11->game->input, KEY_SELECT) != 0) {
        ((void (*)())Game_QueueKeyRelease)(GetApp()->game, KEY_SELECT);
        if (hacking->result_stage == 1) {
          Level_ChangeState(GetApp()->game->level, 35, 1);
          success_volume = GetApp()->game->level->values->dialog_rumble;
          Game_SetStateFlag(GetApp()->game, success_volume);
          switch (hacking->device->type) {
          case 25:
            hacking->device->box_max_x = 1;
            STRCPY(hacking->device->unknown_324, "Search (0)");
            break;
          case 23:
            vending_volume = GetApp()->game->level->values->dialog_rumble;
            Game_SetStateFlag(GetApp()->game, vending_volume);
            Level_ChangeState(GetApp()->game->level, 7, 1);
            Shop_Open((Shop3 *)GetApp()->game->level->shop, hacking->device);
            app12 = GetApp();
            VCALL(app12->game->sound, SOUND_PLAY)(app12->game->sound, 6);
            break;
          }
        } else if (hacking->result_stage == 2) {
          if (hacking->alarm_on_failure != 0) {
            bot = Game_FindEntityByName(GetApp()->game, "MiniGame_Bot");
            if (bot != NULL) {
              ((void (*)())SecurityBot_ActivateOnce)((SecurityBot *)bot);
            }
          }
          Level_ChangeState(GetApp()->game->level, 35, 1);
          failure_volume = GetApp()->game->level->values->dialog_rumble;
          Game_SetStateFlag(GetApp()->game, failure_volume);
          if (GetApp()->game->level->player->health < 10) {
            GetApp()->game->level->player->health = 10;
            GetApp()->game->level->player->is_dead = 0;
          }
          if (GetApp()->game->level->player->health <= 20 && GetApp()->game->level->player->medkit_count <= 0) {
            ((void (*)())TutorialBox_Show)(GetApp()->game->level->tutorial, 60, 6);
          }
        }
      }
      goto check_quit;
    }
    if (hacking->result == 1) {
      app13 = helpers->GetAppInstance();
      VCALL(app13->game->sound, SOUND_PLAY)(app13->game->sound, 76);
      won_device = hacking->device;
      switch (won_device->type) {
      case 23:
        won_device->unknown_2a2 = 2;
        text_y = (AnyData *)((hacking->panel_sprite->unknown_ec >> 16) - 100);
        text = GetApp()->game->text;
        message = "RESULT OF SUCCESSFUL HACK: More items available, and all prices reduced.";
        ((void (*)())TextDrawer_WrapText)(text, message, (unsigned int)text_y);
        break;
      case 6:
        won_device->unknown_149 = 2;
        text_y = (AnyData *)((hacking->panel_sprite->unknown_ec >> 16) - 70);
        text = GetApp()->game->text;
        message = "Hacked Turrets  are friendly and will attack your enemies.";
        ((void (*)())TextDrawer_WrapText)(text, message, (unsigned int)text_y);
        break;
      case 4:
        won_device->unknown_149 = 2;
        text_y = (AnyData *)((hacking->panel_sprite->unknown_ec >> 16) - 70);
        text = GetApp()->game->text;
        message = "Hacked Security Bots are friendly and will attack your enemies.";
        ((void (*)())TextDrawer_WrapText)(text, message, (unsigned int)text_y);
        break;
      case 5:
        won_device->unknown_149 = 2;
        text_y = (AnyData *)((hacking->panel_sprite->unknown_ec >> 16) - 70);
        text = GetApp()->game->text;
        message = "Hacked Cameras work for you, spotting enemies and sending a Security Bot after them.";
        ((void (*)())TextDrawer_WrapText)(text, message, (unsigned int)text_y);
        break;
      }
      if (GetApp()->game->level->shop->player->has_hackers_delight != 0) {
        reward_health = GetApp()->game->level->values->unknown_da;
        ((void (*)())Player_ChangeHealth)((PlayerView4 *)&GetApp()->game->level->player->inventory, reward_health, 0);
        reward_eve = GetApp()->game->level->values->unknown_db;
        ((void (*)())Player_AddEve)((PlayerView5 *)&GetApp()->game->level->player->inventory, reward_eve);
      }
      hacking->result_stage = 1;
      goto check_quit;
    }
    if (hacking->result == 2) {
      lost_device = hacking->device;
      if (lost_device->type == 4 || lost_device->type == 5 || lost_device->type == 6) {
        lost_device->unknown_149 = 3;
      } else if (lost_device->type == 23) {
        lost_device->unknown_2a2 = 3;
      }
      if (GetApp()->game->level->player->health > 10) {
        ((void (*)())Player_ChangeHealth)((PlayerView4 *)&GetApp()->game->level->player->inventory, -30, 0);
        if (GetApp()->game->level->player->health < 10) {
          GetApp()->game->level->player->health = 10;
          GetApp()->game->level->player->is_dead = 0;
        }
        app14 = GetApp();
        VCALL(app14->game->sound, SOUND_PLAY)(app14->game->sound, 54);
      }
      hacking->result_stage = 2;
      goto check_quit;
    }
    if (hacking->result == 0) {
      if (hacking->is_waiting_to_start != 0) {
        ((void (*)())HackingGame_TickStartDelay)(hacking, hacking->result);
      }
      app15 = GetApp();
      if (VCALL(app15->game->input, INPUT_IS_KEY_DOWN)(app15->game->input, KEY_CLEAR) != 0) {
        hacking->result_stage = 2;
        ((void (*)())Game_QueueKeyRelease)(GetApp()->game, KEY_CLEAR);
        quit_device = hacking->device;
        if (quit_device->type == 4 || quit_device->type == 5 || quit_device->type == 6) {
          quit_device->unknown_149 = 3;
        } else if (quit_device->type == 23) {
          quit_device->unknown_2a2 = 3;
        }
        if (GetApp()->game->level->player->health > 10) {
          ((void (*)())Player_ChangeHealth)((PlayerView4 *)&GetApp()->game->level->player->inventory, -30, 0);
          if (GetApp()->game->level->player->health < 10) {
            GetApp()->game->level->player->health = 10;
            GetApp()->game->level->player->is_dead = 0;
          }
          app16 = GetApp();
          VCALL(app16->game->sound, SOUND_PLAY)(app16->game->sound, 54);
        }
        hacking->result = 2;
        app17 = GetApp();
        VCALL(app17->game->input, INPUT_CLEAR_ALL_KEYS)(app17->game->input);
      }
      if (hacking->is_input_locked == 0) {
        AEE_GETTIMEMS();
        app18 = GetApp();
        VCALL(app18->game->input, INPUT_GET_LAST_KEY)(app18->game->input);
        app19 = GetApp();
        VCALL(app19->game->input, INPUT_IS_KEY_DOWN)(app19->game->input, KEY_6);
        app20 = GetApp();
        if (VCALL(app20->game->input, INPUT_IS_ANY_KEY_DOWN)(app20->game->input, KEY_8) == 0) {
          app21 = GetApp();
          if (VCALL(app21->game->input, INPUT_IS_ANY_KEY_DOWN)(app21->game->input, KEY_4) == 0) {
            app22 = GetApp();
            if (VCALL(app22->game->input, INPUT_IS_ANY_KEY_DOWN)(app22->game->input, KEY_6) == 0) {
              app23 = GetApp();
              if (VCALL(app23->game->input, INPUT_IS_ANY_KEY_DOWN)(app23->game->input, KEY_2) == 0) {
                goto read_keys;
              }
            }
          }
        }
        hacking->last_move_time = 0;
        hacking->left_repeating = 0;
        hacking->right_repeating = 0;
        hacking->up_repeating = 0;
        hacking->down_repeating = 0;
        hacking->can_repeat = 0;
      read_keys:;
        app24 = GetApp();
        if (VCALL(app24->game->input, INPUT_IS_KEY_DOWN)(app24->game->input, KEY_5) != 0) {
          hacking->has_moved = 1;
          hacking->left_repeating = 0;
          hacking->up_repeating = 0;
          hacking->down_repeating = 0;
          hacking->right_repeating = 0;
          hacking->can_repeat = 0;
          ((void (*)())Game_QueueKeyRelease)(GetApp()->game, KEY_5);
          cursor_tile = (PipeTile *)((int)hacking + hacking->cursor_row * 480 + hacking->cursor_column * 80);
          if (cursor_tile->is_fixed == 0) {
            app25 = GetApp();
            VCALL(app25->game->sound, SOUND_PLAY)(app25->game->sound, 20);
            *(int *)((int)hacking + hacking->cursor_row * 480 + hacking->cursor_column * 80 + 1768) = 1;
            HackingGame_UpdateHelpText((Hacking *)hacking);
          } else if (cursor_tile->unknown_704 == 0) {
            app26 = GetApp();
            VCALL(app26->game->sound, SOUND_PLAY)(app26->game->sound, 21);
            ((void (*)())HackingGame_SwapTile)(hacking);
            HackingGame_UpdateHelpText((Hacking *)hacking);
          }
        }
        app27 = GetApp();
        if (VCALL(app27->game->input, INPUT_IS_KEY_DOWN)(app27->game->input, KEY_8) != 0) {
          hacking->has_moved = 1;
          hacking->left_repeating = 0;
          hacking->right_repeating = 0;
          hacking->up_repeating = 0;
          if ((unsigned int)(AEE_GETTIMEMS() - hacking->last_move_time) > 750 && hacking->can_repeat != 0) {
            hacking->can_repeat = 0;
            hacking->down_repeating = 1;
            hacking->last_move_time = AEE_GETTIMEMS();
          }
          if (hacking->down_repeating != 0) {
            AEE_GETTIMEMS();
          }
          hacking->last_move_time = AEE_GETTIMEMS();
          if (hacking->can_repeat == 0) {
            down_held = hacking->down_repeating;
            if (down_held == 0) {
              hacking->can_repeat = 1;
            }
          }
          if (hacking->cursor_row < 5) {
            hacking->cursor_row++;
            Sprite_GetPosition(&position, hacking->cursor_sprite);
            ((void (*)())Vec3_Copy)((Vec3 *)&scratch, (Vec3 *)&position);
            ((void (*)())Sprite_SetPosition)((Quad *)hacking->cursor_sprite, (int)scratch.camera_node,
                                             (int)&scratch.unknown_4[1572864]);
            HackingGame_UpdateHelpText((Hacking *)hacking);
          }
          ((void (*)())Game_QueueKeyRelease)(GetApp()->game, KEY_8);
        }
        app28 = GetApp();
        if (VCALL(app28->game->input, INPUT_IS_KEY_DOWN)(app28->game->input, KEY_4) != 0) {
          hacking->has_moved = 1;
          hacking->right_repeating = 0;
          hacking->up_repeating = 0;
          hacking->down_repeating = 0;
          if ((unsigned int)(AEE_GETTIMEMS() - hacking->last_move_time) > 750 && hacking->can_repeat != 0) {
            hacking->can_repeat = 0;
            hacking->left_repeating = 1;
            hacking->last_move_time = AEE_GETTIMEMS();
          }
          if (hacking->left_repeating != 0) {
            AEE_GETTIMEMS();
          }
          hacking->last_move_time = AEE_GETTIMEMS();
          if (hacking->can_repeat == 0) {
            left_held = hacking->left_repeating;
            if (left_held == 0) {
              hacking->can_repeat = 1;
            }
          }
          if (hacking->cursor_column > 0) {
            hacking->cursor_column--;
            Sprite_GetPosition(&position, hacking->cursor_sprite);
            ((void (*)())Vec3_Copy)((Vec3 *)&scratch, (Vec3 *)&position);
            ((void (*)())Sprite_SetPosition)((Quad *)hacking->cursor_sprite, (int)scratch.camera_node - 0x1c0000,
                                             (int)scratch.unknown_4);
          }
          HackingGame_UpdateHelpText((Hacking *)hacking);
          ((void (*)())Game_QueueKeyRelease)(GetApp()->game, KEY_4);
        }
        app29 = GetApp();
        if (VCALL(app29->game->input, INPUT_IS_KEY_DOWN)(app29->game->input, KEY_6) != 0) {
          hacking->has_moved = 1;
          hacking->left_repeating = 0;
          hacking->up_repeating = 0;
          hacking->down_repeating = 0;
          if ((unsigned int)(AEE_GETTIMEMS() - hacking->last_move_time) > 750 && hacking->can_repeat != 0) {
            hacking->can_repeat = 0;
            hacking->right_repeating = 1;
            hacking->last_move_time = AEE_GETTIMEMS();
          }
          if (hacking->right_repeating != 0) {
            AEE_GETTIMEMS();
          }
          hacking->last_move_time = AEE_GETTIMEMS();
          if (hacking->can_repeat == 0) {
            right_held = hacking->right_repeating;
            if (right_held == 0) {
              hacking->can_repeat = 1;
            }
          }
          if (hacking->cursor_column < 5) {
            hacking->cursor_column++;
            Sprite_GetPosition(&position, hacking->cursor_sprite);
            ((void (*)())Vec3_Copy)((Vec3 *)&scratch, (Vec3 *)&position);
            ((void (*)())Sprite_SetPosition)((Quad *)hacking->cursor_sprite, (int)scratch.camera_node->unknown_1c0000,
                                             (int)scratch.unknown_4);
          }
          HackingGame_UpdateHelpText((Hacking *)hacking);
          ((void (*)())Game_QueueKeyRelease)(GetApp()->game, KEY_6);
        }
        app30 = GetApp();
        if (VCALL(app30->game->input, INPUT_IS_KEY_DOWN)(app30->game->input, KEY_2) != 0) {
          hacking->has_moved = 1;
          hacking->left_repeating = 0;
          hacking->right_repeating = 0;
          hacking->down_repeating = 0;
          if ((unsigned int)(AEE_GETTIMEMS() - hacking->last_move_time) > 750 && hacking->can_repeat != 0) {
            hacking->can_repeat = 0;
            hacking->up_repeating = 1;
            hacking->last_move_time = AEE_GETTIMEMS();
          }
          if (hacking->up_repeating != 0) {
            AEE_GETTIMEMS();
          }
          hacking->last_move_time = AEE_GETTIMEMS();
          if (hacking->can_repeat == 0) {
            up_held = hacking->up_repeating;
            if (up_held == 0) {
              hacking->can_repeat = 1;
            }
          }
          if (hacking->cursor_row > 0) {
            hacking->cursor_row--;
            Sprite_GetPosition(&position, hacking->cursor_sprite);
            ((void (*)())Vec3_Copy)((Vec3 *)&scratch, (Vec3 *)&position);
            ((void (*)())Sprite_SetPosition)((Quad *)hacking->cursor_sprite, (int)scratch.camera_node,
                                             (int)scratch.unknown_4 - 0x180000);
          }
          HackingGame_UpdateHelpText((Hacking *)hacking);
          ((void (*)())Game_QueueKeyRelease)(GetApp()->game, KEY_2);
        }
      }
      if (hacking->is_leaking != 0) {
        if (HackingGame_AnimateLeak(hacking) != 0) {
          hacking->result = 2;
        }
        PipeTile_GetPosition(&position, (int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1752);
        ((void (*)())Vec3_Copy)((Vec3 *)&scratch, (Vec3 *)&position);
        ((void (*)())Sprite_SetPosition)(hacking->leak_sprite, (int)scratch.camera_node * 0x10000 + 0x250000,
                                         (int)scratch.unknown_4 * 0x10000 + 0x2a0000);
      }
      row = 0;
      do {
        scratch.tiles = &hacking->tiles[row];
        column = 0;
        do {
          app31 = GetApp();
          if (VCALL(app31->game->input, INPUT_IS_KEY_DOWN)(app31->game->input, KEY_SELECT) != 0) {
            ((void (*)())Game_QueueKeyRelease)(GetApp()->game, KEY_SELECT);
            app32 = GetApp();
            VCALL(app32->game->sound, SOUND_PLAY)(app32->game->sound, 22);
            hacking->tile.unknown_3c = 1;
            *(int *)((int)scratch.tiles + column * 80 + 1812) = 1;
            if (hacking->is_waiting_to_start != 0) {
              hacking->is_waiting_to_start = 0;
              hacking->leak_ticks = 0;
            }
          fill_tile:;
            tile = (PipeTile *)((int)scratch.tiles + column * 80);
            tile_pointer = (int)tile + 1752;
            switch (PipeTile_GetShape((unsigned char *)tile_pointer) - 2) {
            default:
              goto next_tile;
            case 5:
              if (tile->has_flow != 0 && hacking->is_leaking == 0) {
                PipeTile_GetPosition(&position, tile_pointer);
                ((void (*)())Vec3_Copy)((Vec3 *)&scratch, (Vec3 *)&position);
                tile->tile_sprite->quad = hacking->assets->texture;
                if (((Function)PipeTile_FillStraightDown)(tile_pointer, hacking->flow_direction) != 0 &&
                    tile->has_flow == 1) {
                  was_filled_down = tile->was_filled_down;
                  if (was_filled_down == 0) {
                    if (HackingGame_HasReachedExit(hacking) != 0) {
                      hacking->is_leaking = 0;
                      hacking->has_reached_exit = 1;
                      hacking->result = 1;
                      tile->was_filled_down = 1;
                    }
                    if (hacking->flow_direction == 1) {
                      hacking->next_direction = 2;
                      if (hacking->flow_row < 5) {
                        next_row = (short)(hacking->flow_row + 1);
                        hacking->flow_row = next_row;
                      } else {
                        hacking->is_leaking = 1;
                      }
                    } else {
                      hacking->next_direction = 0;
                      if (hacking->flow_row > 0) {
                        next_row = (short)(hacking->flow_row - 1);
                        hacking->flow_row = next_row;
                      } else {
                        hacking->is_leaking = 1;
                      }
                    }
                    if (HackingGame_EnterNextTile(hacking) == 0) {
                      hacking->is_leaking = 1;
                      PipeTile_GetShape(
                          (unsigned char *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1752));
                    }
                    tile->was_filled_down = 1;
                  }
                }
                if (hacking->flow_direction == 0) {
                  sprite_y = (char *)((20 - tile->unknown_6fc + ((int)scratch.unknown_4 + row)) * 0x10000 + 0x2a0000);
                  tile_sprite = tile->tile_sprite;
                } else {
                place_sprite:;
                  tile_sprite = tile->tile_sprite;
                  sprite_y = (char *)((int)&scratch.unknown_4[row] * 0x10000 + 0x2a0000);
                }
                sprite_x = (CameraNode *)(((int)scratch.camera_node + column) * 0x10000 + 0x250000);
                ((void (*)())Sprite_SetPosition)((Quad *)tile_sprite, (int)sprite_x, (int)sprite_y);
              }
              goto next_tile;
            case 4:
              if (tile->has_flow != 0 && hacking->is_leaking == 0) {
                PipeTile_GetPosition(&position, tile_pointer);
                ((void (*)())Vec3_Copy)((Vec3 *)&scratch, (Vec3 *)&position);
                tile->tile_sprite->quad = hacking->assets->texture;
                if (PipeTile_FillStraightAcross((PipeTile *)tile_pointer, hacking->flow_direction) != 0 &&
                    tile->has_flow == 1) {
                  was_filled_across = tile->was_filled_down;
                  if (was_filled_across == 0) {
                    if (HackingGame_HasReachedExit(hacking) != 0) {
                      hacking->is_leaking = 0;
                      hacking->has_reached_exit = 1;
                      hacking->result = 1;
                      tile->was_filled_down = 1;
                    }
                    if (hacking->flow_direction == 2) {
                      hacking->next_direction = 3;
                      if (hacking->flow_column > 0) {
                        next_column = (short)(hacking->flow_column - 1);
                        hacking->flow_column = next_column;
                      } else {
                        hacking->is_leaking = 1;
                      }
                    } else {
                      hacking->next_direction = 1;
                      if (hacking->flow_column < 5) {
                        next_column = (short)(hacking->flow_column + 1);
                        hacking->flow_column = next_column;
                      } else {
                        hacking->is_leaking = 1;
                      }
                    }
                    if (HackingGame_EnterNextTile(hacking) == 0) {
                      hacking->is_leaking = 1;
                      PipeTile_GetShape(
                          (unsigned char *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1752));
                    }
                    tile->was_filled_down = 1;
                  }
                }
                if (hacking->flow_direction == 2) {
                  sprite_x = (CameraNode *)((20 - tile->unknown_6fc + ((int)scratch.camera_node + column)) * 0x10000 +
                                            0x250000);
                  tile_sprite = tile->tile_sprite;
                  sprite_y = (char *)((int)&scratch.unknown_4[row] * 0x10000 + 0x2a0000);
                  ((void (*)())Sprite_SetPosition)((Quad *)tile_sprite, (int)sprite_x, (int)sprite_y);
                } else {
                  goto place_sprite;
                }
              }
              goto next_tile;
            case 3:
              if (tile->has_flow != 0 && hacking->is_leaking == 0) {
                PipeTile_GetPosition(&position, tile_pointer);
                ((void (*)())Vec3_Copy)((Vec3 *)&scratch, (Vec3 *)&position);
                if (((Function)PipeTile_FillBendC)(tile_pointer, hacking->flow_direction) != 0 && tile->has_flow == 1) {
                  was_filled_bend_c = tile->was_filled_down;
                  if (was_filled_bend_c == 0) {
                    if (HackingGame_HasReachedExit(hacking) != 0) {
                      hacking->is_leaking = 0;
                      hacking->has_reached_exit = 1;
                      hacking->result = 1;
                      tile->was_filled_down = 1;
                    }
                    if (hacking->flow_direction == 1) {
                      hacking->next_direction = 3;
                      if (hacking->flow_column > 0) {
                        hacking->flow_column--;
                      } else {
                        hacking->is_leaking = 1;
                      }
                    } else {
                      hacking->next_direction = 0;
                      if (hacking->flow_row > 0) {
                        hacking->flow_row--;
                      } else {
                        hacking->is_leaking = 1;
                      }
                    }
                    if (HackingGame_EnterNextTile(hacking) == 0) {
                      hacking->is_leaking = 1;
                      PipeTile_GetShape(
                          (unsigned char *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1752));
                    }
                  mark_filled:;
                    tile->was_filled_down = 1;
                  }
                }
                goto place_sprite;
              }
              goto next_tile;
            case 2:
              if (tile->has_flow != 0 && hacking->is_leaking == 0) {
                PipeTile_GetPosition(&position, tile_pointer);
                ((void (*)())Vec3_Copy)((Vec3 *)&scratch, (Vec3 *)&position);
                if (((Function)PipeTile_FillBendA)(tile_pointer, hacking->flow_direction) != 0 && tile->has_flow == 1) {
                  was_filled_bend_a = tile->was_filled_down;
                  if (was_filled_bend_a == 0) {
                    if (HackingGame_HasReachedExit(hacking) != 0) {
                      hacking->is_leaking = 0;
                      hacking->has_reached_exit = 1;
                      hacking->result = 1;
                      tile->was_filled_down = 1;
                    }
                    if (hacking->flow_direction == 0) {
                      hacking->next_direction = 3;
                      if (hacking->flow_column > 0) {
                        hacking->flow_column--;
                      } else {
                        hacking->is_leaking = 1;
                      }
                    } else {
                      hacking->next_direction = 2;
                      if (hacking->flow_row < 5) {
                        hacking->flow_row++;
                      } else {
                        hacking->is_leaking = 1;
                      }
                    }
                    if (HackingGame_EnterNextTile(hacking) == 0) {
                      hacking->is_leaking = 1;
                      PipeTile_GetShape(
                          (unsigned char *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1752));
                    }
                    goto mark_filled;
                  }
                }
                goto place_sprite;
              }
              goto next_tile;
            case 0:
              if (tile->has_flow != 0 && hacking->is_leaking == 0) {
                PipeTile_GetPosition(&position, tile_pointer);
                ((void (*)())Vec3_Copy)((Vec3 *)&scratch, (Vec3 *)&position);
                if (((Function)PipeTile_FillBendD)(tile_pointer, hacking->flow_direction) != 0 && tile->has_flow == 1) {
                  was_filled_bend_d = tile->was_filled_down;
                  if (was_filled_bend_d == 0) {
                    if (HackingGame_HasReachedExit(hacking) != 0) {
                      hacking->is_leaking = 0;
                      hacking->has_reached_exit = 1;
                      hacking->result = 1;
                      tile->was_filled_down = 1;
                    }
                    if (hacking->flow_direction == 0) {
                      hacking->next_direction = 0;
                      if (hacking->flow_row > 0) {
                        hacking->flow_row--;
                      } else {
                        hacking->is_leaking = 1;
                      }
                    } else {
                      hacking->next_direction = 1;
                      if (hacking->flow_column < 5) {
                        hacking->flow_column++;
                      } else {
                        hacking->is_leaking = 1;
                      }
                    }
                    if (HackingGame_EnterNextTile(hacking) == 0) {
                      hacking->is_leaking = 1;
                      PipeTile_GetShape(
                          (unsigned char *)((int)hacking + hacking->flow_row * 480 + hacking->flow_column * 80 + 1752));
                    }
                    goto mark_filled;
                  }
                }
                goto place_sprite;
              }
              goto next_tile;
            case 1:
              if (tile->has_flow != 0 && hacking->is_leaking == 0) {
                PipeTile_GetPosition(&position, tile_pointer);
                ((void (*)())Vec3_Copy)((Vec3 *)&scratch, (Vec3 *)&position);
                if (((Function)PipeTile_FillBendB)(tile_pointer, hacking->flow_direction) != 0 && tile->has_flow == 1) {
                  was_filled_bend_b = tile->was_filled_down;
                  if (was_filled_bend_b == 0) {
                    if (HackingGame_HasReachedExit(hacking) != 0) {
                      hacking->is_leaking = 0;
                      hacking->has_reached_exit = 1;
                      hacking->result = 1;
                      *(int *)((int)hacking + row * 480 + column * 80 + 1804) = 1;
                      return 1;
                    }
                    if (hacking->flow_direction == 1) {
                      hacking->next_direction = 2;
                      if (hacking->flow_row < 5) {
                        hacking->flow_row++;
                      } else {
                        hacking->is_leaking = 1;
                      }
                    } else {
                      hacking->next_direction = 1;
                      if (hacking->flow_column < 5) {
                        hacking->flow_column++;
                      } else {
                        hacking->is_leaking = 1;
                      }
                    }
                    if (HackingGame_EnterNextTile(hacking) == 0) {
                      reached_exit = hacking->has_reached_exit;
                      if (reached_exit == 0) {
                        hacking->is_leaking = 1;
                        PipeTile_GetShape((unsigned char *)((int)hacking + hacking->flow_row * 480 +
                                                            hacking->flow_column * 80 + 1752));
                      }
                    }
                    goto mark_filled;
                  }
                }
                goto place_sprite;
              }
              goto next_tile;
            }
          }
          if (hacking->is_waiting_to_start == 0) {
            goto fill_tile;
          }
        next_tile:;
          column = (short)(column + 1);
        } while (column < 6);
        row = (short)(row + 1);
      } while (row < 6);
    }
    goto check_quit;
  }
  return 1;
}

void HackingGame_UpdateHelpText(Hacking *hacking) {
  App *app;
  int next_shape;
  RowPointer *row_pointer;
  short column;
  int tile_pointer;
  short row;
  int current_column;
  int shape;
  char *help_text;
  unsigned int shape_index;
  char *straight_text;
  char *bend_text;
  char *other_text;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_1) != 0) {
    next_shape =
        PipeTile_GetShape((unsigned char *)((int)hacking + hacking->unknown_12ae * 480 + hacking->column * 80 + 1752)) +
        1;
    row_pointer = (RowPointer *)&hacking->unknown_0[hacking->unknown_12ae];
    if (next_shape < 14) {
      column = hacking->column;
      tile_pointer = (int)&row_pointer[column];
      current_column = next_shape;
      shape = current_column & 255;
    } else {
      row = hacking->column;
      current_column = row * 5;
      tile_pointer = (int)&row_pointer[row];
      shape = 0;
    }
    PipeTile_SetShape((unsigned char *)(tile_pointer + 1752), shape);
  }
  TextDrawer_SetFontStyle(GetApp()->game->text, 10);
  if (hacking->unknown_276c == 0) {
    help_text = hacking->help_text;
  } else {
    shape_index =
        PipeTile_GetShape((unsigned char *)((int)hacking + hacking->unknown_12ae * 480 + hacking->column * 80 + 1752)) -
        2;
    straight_text = (char *)((int)hacking + 7918);
    bend_text = (char *)((int)hacking + 7667);
    other_text = (char *)((int)hacking + 7416);
    help_text = (char *)((int)hacking + 7165);
    switch (shape_index) {
    default:
      break;
    case 5:
      if (PipeTile_GetVariant((Tile *)((int)hacking + hacking->unknown_12ae * 480 + hacking->column * 80 + 1752)) ==
          1) {
      next_step:;
        help_text = straight_text;
      } else if (PipeTile_GetVariant(
                     (Tile *)((int)hacking + hacking->unknown_12ae * 480 + hacking->column * 80 + 1752)) == 2) {
      next_step_2:;
        help_text = bend_text;
      } else {
      next_step_3:;
        help_text = other_text;
      }
      break;
    case 4:
      if (PipeTile_GetVariant((Tile *)((int)hacking + hacking->unknown_12ae * 480 + hacking->column * 80 + 1752)) !=
          1) {
        if (PipeTile_GetVariant((Tile *)((int)hacking + hacking->unknown_12ae * 480 + hacking->column * 80 + 1752)) ==
            2) {
          goto next_step_2;
        }
        goto next_step_3;
      }
      goto next_step;
    case 10:
      help_text = (char *)((int)hacking + 8169);
      break;
    case 11:
      help_text = (char *)((int)hacking + 8420);
    case 0:
    case 1:
    case 2:
    case 3:
    case 6:
    case 7:
    case 8:
    case 9:
      break;
    }
  }
  hacking->unknown_1b01 = HackingGame_WrapHelpText(hacking, help_text);
}

int HackingGame_WrapHelpText(Hacking *hacking, char *text) {
  unsigned short position;
  WordInfo info;
  char space_text[4];
  char line[1600];
  char word[252];
  LineWidth2 *line_width;
  int is_newline_pending;
  int line_count;
  int index;
  unsigned int letter_index;
  Font *font;
  int word_width;
  int new_width;
  int is_forced_break;
  BrewHelpers *helpers;
  Function append_index;
  FirstSlot *first_slot;
  FirstSlot *second_slot;
  FirstSlot *third_slot;
  FirstSlot *fourth_slot;

  space_text[1] = 0;
  *space_text = 32;
  line_width = NULL;
  is_newline_pending = 0;
  line_count = 0;
  MEMSET(line, 0, 1600);
  MEMSET(word, 0, 250);
  *(short *)&info = ((short (*)())GET_HELPER()->strlen)(text);
  *line = 0;
  index = 0;
  do {
    *(unsigned char *)((int)hacking + 25 * index * 8 + 4913) = 0;
    index = (signed char)(index + 1);
  } while (index < 10);
  position = 0;
  is_forced_break = 0;
  for (; position <= info.text_length; position++) {
    word_width = 0;
    letter_index = 0;
    info.word_length = Text_ReadWord(hacking, text, word, &info, &position);
    for (; letter_index < *(unsigned int *)&info.word_length && word[letter_index] != 0;
         letter_index = (letter_index + 1) & 255) {
      font = GetApp()->game->small_font;
      word_width = TextDrawer_GetCharWidth(GetApp()->game->text, font, word[letter_index]) + word_width;
    }
    is_newline_pending = (is_newline_pending + 1) & -65537;
    if (text[position] == 92) {
      if (is_newline_pending != 0) {
        is_newline_pending = 0;
        is_forced_break = 1;
      } else {
        *(unsigned char *)((int)hacking + 25 * line_count * 8 + 4913) = 0;
        line_count = (line_count + 1) & -65537;
      }
      position++;
    }
    new_width = (int)line_width + word_width;
    if ((unsigned int)(new_width + is_newline_pending * 5) <= 160) {
      STRCAT(line, word);
      if (is_forced_break == 0) {
        helpers = GET_HELPER();
        append_index = helpers->strcat;
        append_index(line, space_text);
      }
      line_width = (LineWidth2 *)((unsigned int)((new_width + 1) << 16) >> 16);
      if (is_forced_break == 1) {
        first_slot = (FirstSlot *)((int)hacking + 25 * line_count * 8);
        first_slot->unknown_1331[0] = 0;
        STRCPY(first_slot->unknown_1331, line);
        line_count = (line_count + 1) & -65537;
        *line = 0;
        is_newline_pending = 0;
        line_width = NULL;
        is_forced_break = 0;
      }
    } else {
      second_slot = (FirstSlot *)((int)hacking + 25 * line_count * 8);
      second_slot->unknown_1331[0] = 0;
      STRCPY(second_slot->unknown_1331, line);
      *line = 0;
      STRCPY(line, word);
      STRCAT(line, space_text);
      line_width = (LineWidth2 *)((unsigned int)((word_width + 1) << 16) >> 16);
      if (is_forced_break == 1) {
        line_count = (line_count + 1) & -65537;
        third_slot = (FirstSlot *)((int)hacking + 25 * line_count * 8);
        third_slot->unknown_1331[0] = 0;
        STRCPY(third_slot->unknown_1331, line);
        *line = 0;
        is_forced_break = 0;
      }
      line_count = (line_count + 1) & -65537;
      is_newline_pending = 1;
    }
    if (position == info.text_length) {
      fourth_slot = (FirstSlot *)((int)hacking + 25 * line_count * 8);
      fourth_slot->unknown_1331[0] = 0;
      STRCPY(fourth_slot->unknown_1331, line);
      line_count = (line_count + 1) & -65537;
    }
  }
  return line_count & 255;
}

Quad *HackingGame_Destroy(HackingGame *hacking, int should_free) {
  int column;
  int row;
  PipeTile *tile;
  Quad *sprite;
  Quad *flow_sprite;
  Quad *cover_sprite;
  TileSprite *extra_sprite;
  Quad *result;
  Quad *old_sprite;
  Quad *old_flow_sprite;
  Quad *old_cover_sprite;
  TileSprite *old_extra_sprite;

  if (hacking->backdrop != NULL) {
    VCALL(hacking->backdrop, QUAD_DESTROY)(hacking->backdrop, 1);
    hacking->backdrop = NULL;
  }
  if (hacking->quad != NULL) {
    VCALL(hacking->quad, QUAD_DESTROY)(hacking->quad, 1);
    hacking->quad = NULL;
  }
  if (hacking->quad_2 != NULL) {
    VCALL(hacking->quad_2, QUAD_DESTROY)(hacking->quad_2, 1);
    hacking->quad_2 = NULL;
  }
  if (hacking->entry_arrow != NULL) {
    VCALL(hacking->entry_arrow, QUAD_DESTROY)(hacking->entry_arrow, 1);
    hacking->entry_arrow = NULL;
  }
  if (hacking->exit_arrow != NULL) {
    VCALL(hacking->exit_arrow, QUAD_DESTROY)(hacking->exit_arrow, 1);
    hacking->exit_arrow = NULL;
  }
  if (hacking->tutorial_sprite != NULL) {
    VCALL(hacking->tutorial_sprite, QUAD_DESTROY)(hacking->tutorial_sprite, 1);
    hacking->tutorial_sprite = NULL;
  }
  if (hacking->last_tutorial_sprite != NULL) {
    VCALL(hacking->last_tutorial_sprite, QUAD_DESTROY)(hacking->last_tutorial_sprite, 1);
    hacking->last_tutorial_sprite = NULL;
  }
  if (hacking->result_panel != NULL) {
    VCALL(hacking->result_panel, QUAD_DESTROY)(hacking->result_panel, 1);
    hacking->result_panel = NULL;
  }
  if (hacking->result_animation != NULL) {
    VCALL(hacking->result_animation, QUAD_DESTROY)(hacking->result_animation, 1);
    hacking->result_animation = NULL;
  }
  if (hacking->menu_panel != NULL) {
    VCALL(hacking->menu_panel, QUAD_DESTROY)(hacking->menu_panel, 1);
    hacking->menu_panel = NULL;
  }
  if (hacking->cursor_sprite != NULL) {
    VCALL(hacking->cursor_sprite, QUAD_DESTROY)(hacking->cursor_sprite, 1);
    hacking->cursor_sprite = NULL;
  }
  if (hacking->button_sprite != NULL) {
    VCALL(hacking->button_sprite, QUAD_DESTROY)(hacking->button_sprite, 1);
    hacking->button_sprite = NULL;
  }
  if (hacking->button_highlight != NULL) {
    VCALL(hacking->button_highlight, QUAD_DESTROY)(hacking->button_highlight, 1);
    hacking->button_highlight = NULL;
  }
  if (hacking->speed_marker != NULL) {
    VCALL(hacking->speed_marker, QUAD_DESTROY)(hacking->speed_marker, 1);
    hacking->speed_marker = NULL;
  }
  if (hacking->sister_picture != NULL) {
    VCALL(hacking->sister_picture, ENTITY_DESTROY)(hacking->sister_picture, 1);
    hacking->sister_picture = NULL;
  }
  if (hacking->flash_sprite != NULL) {
    VCALL(hacking->flash_sprite, QUAD_DESTROY)(hacking->flash_sprite, 1);
    hacking->flash_sprite = NULL;
  }
  if (hacking->wallet_sprite != NULL) {
    VCALL(hacking->wallet_sprite, QUAD_DESTROY)(hacking->wallet_sprite, 1);
    hacking->wallet_sprite = NULL;
  }
  column = 0;
  do {
    row = 0;
    do {
      tile = (PipeTile *)((int)hacking + column * 480 + row * 80);
      sprite = tile->sprite_2;
      if (sprite != NULL) {
        old_sprite = sprite;
        VCALL(old_sprite, QUAD_DESTROY)(old_sprite, 1);
        tile->sprite_2 = NULL;
      }
      flow_sprite = tile->flow_sprite;
      if (flow_sprite != NULL) {
        old_flow_sprite = flow_sprite;
        VCALL(old_flow_sprite, QUAD_DESTROY)(old_flow_sprite, 1);
        tile->flow_sprite = NULL;
      }
      cover_sprite = tile->cover_sprite;
      if (cover_sprite != NULL) {
        old_cover_sprite = cover_sprite;
        VCALL(old_cover_sprite, QUAD_DESTROY)(old_cover_sprite, 1);
        tile->cover_sprite = NULL;
      }
      extra_sprite = tile->tile_sprite;
      if (extra_sprite != NULL) {
        old_extra_sprite = extra_sprite;
        VCALL(old_extra_sprite, QUAD_DESTROY)(old_extra_sprite, 1);
        tile->tile_sprite = NULL;
      }
      row = (short)(row + 1);
    } while (row < 6);
    column = (short)(column + 1);
  } while (column < 6);
  if (hacking->held_tile_sprite != NULL) {
    VCALL(hacking->held_tile_sprite, QUAD_DESTROY)(hacking->held_tile_sprite, 1);
    hacking->held_tile_sprite = NULL;
  }
  if (hacking->held_flow_sprite != NULL) {
    VCALL(hacking->held_flow_sprite, QUAD_DESTROY)(hacking->held_flow_sprite, 1);
    hacking->held_flow_sprite = NULL;
  }
  Countdown_ResetAndDestroy((Countdown *)((int)hacking + 4632), 0);
  result = (Quad *)Array_Destruct((int)hacking + 4552, (int)hacking + 1672, -80, (int)Countdown_ResetAndDestroy);
  if (should_free != 0) {
    return (Quad *)operator_delete((int)hacking);
  }
  return result;
}

Quad *HackingGame_DestroyParts(int hacking, int free_memory) {
  Quad *result;

  Array_Destruct(hacking + 0x9d074, hacking + 3188, -16, (int)PipeLink_Destroy);
  result = (Quad *)Array_Destruct(hacking + 3188, hacking - 12, -16, (int)PipeNode_Destroy);
  if (free_memory != 0) {
    return (Quad *)operator_delete(hacking);
  }
  return result;
}

int Hackable_StartHacking(Target9 *target) {
  short difficulty_a;
  short difficulty_b;
  short difficulty_c;
  HackingGame *hacking_game;

  if (target->unknown_78 != 0) {
    target->unknown_84 = 0;
    return 0;
  }
  difficulty_a = target->difficulty_a;
  difficulty_b = target->difficulty_b;
  difficulty_c = target->difficulty_c;
  Level_ChangeState(GetApp()->game->level, 6, 10);
  if (GetApp()->game->level->hacking == NULL) {
    hacking_game = HackingGame_Create(NULL);
    GetApp()->game->level->hacking = hacking_game;
  }
  HackingGame_SetUpSprites(GetApp()->game->level->hacking);
  HackingGame_Start(GetApp()->game->level->hacking, difficulty_a, difficulty_b, (LootTarget *)target, difficulty_c);
  target->unknown_84 = 0;
  target->unknown_149 = 1;
  return 1;
}

int Hackable_Update(Target4 *target) {
  int is_in_range;
  App *app;
  Target4 *self_target;
  Target4 *drawn_target;

  AnimatedModel_SetAnimationSpeed(target->animated_model, 1);
  if (target->unknown_4 != 4) {
    if (target->unknown_84 != 0) {
      is_in_range = target->is_in_range;
      if (is_in_range != 0) {
        app = GetApp();
        if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_0) != 0) {
          Game_QueueKeyRelease(GetApp()->game, KEY_0);
          Hackable_StartHacking((Target9 *)target);
        }
      }
    }
    Hackable_UpdatePrompt((Entity *)target);
  } else if (target->unknown_394 == 0) {
    Hackable_UpdatePrompt((Entity *)target);
  }
  self_target = target;
  VCALL(self_target, 44)(self_target);
  VCALL(target->animated_model, MODEL_UPDATE)(target->animated_model, 0, 1);
  drawn_target = target;
  return VCALL(drawn_target, 40)(drawn_target);
}

void Hackable_UpdatePrompt(Entity *target) {
  Vec3 offset;
  Vec3 position;
  Vec3 player_position;
  unsigned char status;
  int is_hacked;
  int still_hacked;
  Entity *self_target;

  status = *(signed char *)&target->unknown_149;
  if (target->unknown_308 == 0) {
    is_hacked = (int)target->is_dead;
    if (is_hacked == 0 && status != 2) {
      target->unknown_308 = target->unknown_248;
    }
  }
  if (status == 2) {
    target->unknown_308 = 0;
    target->found_target->last_hit_target = NULL;
  }
  if ((int)target->found_target->last_hit_target == (int)target) {
    self_target = target;
    VCALL(self_target, ENTITY_GET_POSITION)(&position, self_target);
    VCALL(target->found_target, ENTITY_GET_POSITION)(&player_position, target->found_target);
    Vec3_Subtract(&offset, &position, &player_position);
    offset.x >>= 8;
    offset.z >>= 8;
    Entity_GetFacing(&position, target->found_target);
    offset.y = 0;
    position.y = 0;
    Vec3_Normalize(&offset);
    Vec3_Normalize(&position);
    if ((int)ArcCos((int)Vec3_Dot(&offset, &position)) >> 16 <= 15) {
      still_hacked = (int)target->is_dead;
      if (still_hacked == 0) {
        return;
      }
    }
    target->found_target->last_hit_target = NULL;
    return;
  }
}
