// The pipe puzzle for hacking machines.

#include "bioshock.h"

// Builds every picture the hacking game needs and reads its tile descriptions.
HackingGame::HackingGame() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int scratch[62];
    Position corner;
    int corner_x;
    int tile_path;
    Vec3 shade_corner_2;
    Vec3 shade_corner_3;
    int shade_corner_4[2];
    char *file_name;
    int source[2];
    int path[2];
  } together;
  auto &scratch = together.scratch;
  auto &corner = together.corner;
  auto &corner_x = together.corner_x;
  auto &tile_path = together.tile_path;
  auto &shade_corner_2 = together.shade_corner_2;
  auto &shade_corner_3 = together.shade_corner_3;
  auto &shade_corner_4 = together.shade_corner_4;
  auto &file_name = together.file_name;
  auto &source = together.source;
  auto &path = together.path;
#else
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
#endif
  GameEngine *engine;
  Sprite *backdrop;
  int finished_backdrop_name;
  int backdrop_height;
  int backdrop_width;
  Sprite *second_backdrop;
  int finished_tiles_name;
  int second_height;
  int second_width;
  Sprite *pipes_screen;
  int finished_pipes_name;
  int pipes_height;
  int pipes_width;
  Sprite *cursor;
  int finished_cursor_name;
  Sprite *entry_arrow;
  int finished_entry_name;
  Sprite *exit_arrow;
  int finished_exit_name;
  Sprite *flash;
  int finished_flash_name;
  Sprite *menu_panel;
  int finished_menu_name;
  App *app;
  Sprite *highlight;
  int finished_highlight_name;
  Sprite *button;
  int finished_button_name;
  Sprite *speed_marker;
  int finished_marker_name;
  Sprite *wallet;
  int finished_wallet_name;
  App *app2;
  int screen_height;
  int wallet_height;
  App *app3;
  Sprite *tutorial;
  int finished_tutorial_name;
  Sprite *last_tutorial;
  int finished_last_tutorial_name;
  Sprite *result_panel;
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
  Sprite *sister_picture;
  int finished_sister_name;
  int panel_y;
  Sprite *held_sprite;
  int finished_held_name;
  Sprite *held_flow_sprite;
  int finished_held_flow_name;
  int column;
  Sprite *tile_sprite;
  int row;
  PipeTile *tile;
  int finished_tile_name;
  Sprite *tile_flow_sprite;
  int finished_tile_flow_name;
  Sprite *tile_cover_sprite;
  int finished_tile_cover_name;
  Sprite *tile_extra_sprite;
  int finished_tile_extra_name;
  AnyData *description_count;
  int i;
  int description;

  Array_Construct((int)this + 1752, (int)this + 4632, 80, (int)HackingTile_Initialise);
  HackingTile_Initialise((HackingTile *)((int)this + 4632));
  engine = GetApp()->engine;
  backdrop = new Sprite(engine);
  this->backdrop = backdrop;
  *path = 0;
  *source = (int)"hack_bg.png";
  source[1] = 0;
  file_name = "hack_bg.png";
  ((String *)path)->AssignLimited((ImageSource *)&file_name, 0);
  if (source[1] != 0) {
    operator delete[]((void *)*source);
  }
  VCALL(backdrop, QUAD_LOAD_TEXTURE)(backdrop, path, 1);
  finished_backdrop_name = *path;
  FREE(finished_backdrop_name);
  backdrop_height = VCALL(engine->renderer, RENDERER_GET_HEIGHT)(engine->renderer);
  backdrop_width = VCALL(engine->renderer, RENDERER_GET_WIDTH)(engine->renderer);
  *scratch = backdrop_height * 0x10000;
  this->backdrop->SetSize(0, 0, backdrop_width * 0x10000, *scratch);
  Sprite_SetPosition(this->backdrop, 0, 0);
  second_backdrop = new Sprite(engine);
  quad = second_backdrop;
  String_CreateFromTextC((String *)path, "hack_tiles_25x25.png", NULL);
  VCALL(second_backdrop, QUAD_LOAD_TEXTURE)(second_backdrop, path, 1);
  finished_tiles_name = *path;
  FREE(finished_tiles_name);
  second_height = VCALL(engine->renderer, RENDERER_GET_HEIGHT)(engine->renderer);
  second_width = VCALL(engine->renderer, RENDERER_GET_WIDTH)(engine->renderer);
  *scratch = second_height * 0x10000;
  quad->SetSize(0, 0, second_width * 0x10000, *scratch);
  pipes_screen = new Sprite(engine);
  quad_2 = pipes_screen;
  String_CreateFromTextF((String *)path, "hack_screen_pipes.png", NULL);
  VCALL(pipes_screen, QUAD_LOAD_TEXTURE)(pipes_screen, path, 1);
  finished_pipes_name = *path;
  FREE(finished_pipes_name);
  pipes_height = VCALL(engine->renderer, RENDERER_GET_HEIGHT)(engine->renderer);
  pipes_width = VCALL(engine->renderer, RENDERER_GET_WIDTH)(engine->renderer);
  *scratch = pipes_height * 0x10000;
  quad_2->SetSize(0, 0, pipes_width * 0x10000, *scratch);
  cursor = new Sprite(engine);
  cursor_sprite = cursor;
  String_CreateFromTextC((String *)path, "hack_tiles_25x25.png", NULL);
  VCALL(cursor, QUAD_LOAD_TEXTURE)(cursor, path, 1);
  finished_cursor_name = *path;
  FREE(finished_cursor_name);
  *scratch = 0x170000;
  cursor_sprite->SetSize(0, 0, 0x1b0000, *scratch);
  *scratch = 8192000;
  cursor_sprite->SetTextureRect(0x4b0000, 0x640000, 0x640000, *scratch);
  cursor_sprite->is_blended = 1;
  cursor_sprite->blend_mode = 1;
  entry_arrow = new Sprite(engine);
  this->entry_arrow = entry_arrow;
  String_CreateFromTextC((String *)path, "hack_tiles_25x25.png", NULL);
  VCALL(entry_arrow, QUAD_LOAD_TEXTURE)(entry_arrow, path, 1);
  finished_entry_name = *path;
  FREE(finished_entry_name);
  *scratch = 0x190000;
  this->entry_arrow->SetSize(0, 0, 0x190000, *scratch);
  *scratch = 0xaf0000;
  this->entry_arrow->SetTextureRect(0x4b0000, 0x960000, 0x640000, *scratch);
  this->entry_arrow->is_blended = 1;
  this->entry_arrow->blend_mode = 1;
  exit_arrow = new Sprite(engine);
  this->exit_arrow = exit_arrow;
  String_CreateFromTextC((String *)path, "hack_tiles_25x25.png", NULL);
  VCALL(exit_arrow, QUAD_LOAD_TEXTURE)(exit_arrow, path, 1);
  finished_exit_name = *path;
  FREE(finished_exit_name);
  *scratch = 0x190000;
  this->exit_arrow->SetSize(0, 0, 0x190000, *scratch);
  this->exit_arrow->is_blended = 1;
  this->exit_arrow->blend_mode = 1;
  flash = new Sprite(engine);
  flash_sprite = flash;
  String_CreateFromTextC((String *)path, "hack_tiles_25x25.png", NULL);
  VCALL(flash, QUAD_LOAD_TEXTURE)(flash, path, 1);
  finished_flash_name = *path;
  FREE(finished_flash_name);
  *scratch = 0x170000;
  flash_sprite->SetSize(0, 0, 0x1b0000, *scratch);
  *scratch = 0x640000;
  flash_sprite->SetTextureRect(0, 0x4b0000, 0x190000, *scratch);
  flash_sprite->is_blended = 1;
  flash_sprite->blend_mode = 1;
  menu_panel = new Sprite(engine);
  this->menu_panel = menu_panel;
  String_CreateFromTextF((String *)path, "hack_screen_pipes.png", NULL);
  VCALL(menu_panel, QUAD_LOAD_TEXTURE)(menu_panel, path, 1);
  finished_menu_name = *path;
  FREE(finished_menu_name);
  *scratch = 0x9c0000;
  this->menu_panel->SetTextureRect(0x10000, 0, 0xd20000, *scratch);
  *scratch = 0x9c0000;
  this->menu_panel->SetSize(0, 0, 0xd10000, *scratch);
  app = GetApp();
  Sprite_SetPosition(
      this->menu_panel, 0x10000,
      ((VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer) - (this->menu_panel->height >> 16)) >> 1) *
          0x10000);
  this->menu_panel->is_blended = 1;
  this->menu_panel->blend_mode = 1;
  highlight = new Sprite(engine);
  button_highlight = highlight;
  String_CreateFromTextF((String *)path, "hack_screen_pipes.png", NULL);
  VCALL(highlight, QUAD_LOAD_TEXTURE)(highlight, path, 1);
  finished_highlight_name = *path;
  FREE(finished_highlight_name);
  *scratch = 0xb00000;
  button_highlight->SetTextureRect(0x30000, 0x9e0000, 0x680000, *scratch);
  Sprite_SetPosition(button_highlight, 0, 0);
  button_highlight->is_blended = 1;
  button_highlight->blend_mode = 1;
  button = new Sprite(engine);
  button_sprite = button;
  String_CreateFromTextF((String *)path, "hack_screen_pipes.png", NULL);
  VCALL(button, QUAD_LOAD_TEXTURE)(button, path, 1);
  finished_button_name = *path;
  FREE(finished_button_name);
  *scratch = 0xb00000;
  button_sprite->SetTextureRect(0x6c0000, 0x9e0000, 0xd20000, *scratch);
  Sprite_SetPosition(button_sprite, 0, 0);
  button_sprite->is_blended = 1;
  button_sprite->blend_mode = 1;
  speed_marker = new Sprite(engine);
  this->speed_marker = speed_marker;
  String_CreateFromTextF((String *)path, "hack_screen_pipes.png", NULL);
  VCALL(speed_marker, QUAD_LOAD_TEXTURE)(speed_marker, path, 1);
  finished_marker_name = *path;
  FREE(finished_marker_name);
  *scratch = 0xf0000;
  this->speed_marker->SetTextureRect(0xd40000, 0x40000, 0xd90000, *scratch);
  *scratch = 0xb0000;
  this->speed_marker->SetSize(0, 0, 0x50000, *scratch);
  Sprite_SetPosition(this->speed_marker, 0, 0);
  this->speed_marker->is_blended = 1;
  this->speed_marker->blend_mode = 1;
  wallet = new Sprite(GetApp()->game->engine);
  wallet_sprite = wallet;
  String_CreateFromTextC((String *)path, "dollers_adams_gb.png", NULL);
  VCALL(wallet, QUAD_LOAD_TEXTURE)(wallet, path, 1);
  finished_wallet_name = *path;
  FREE(finished_wallet_name);
  *scratch = 0x220000;
  wallet_sprite->SetSize(0, 0, 0x380000, *scratch);
  *scratch = 0x220000;
  wallet_sprite->SetTextureRect(0, 0, 0x380000, *scratch);
  app2 = GetApp();
  screen_height = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer);
  wallet_height = wallet_sprite->height;
  app3 = GetApp();
  Sprite_SetPosition(
      wallet_sprite,
      (VCALL(app3->game->renderer, RENDERER_GET_WIDTH)(app3->game->renderer) - 10 - (wallet_sprite->width >> 16)) *
          0x10000,
      ((screen_height >> 1) - (wallet_height >> 16)) * 0x10000);
  wallet_sprite->is_blended = 1;
  wallet_sprite->blend_mode = 1;
  tutorial = new Sprite(engine);
  tutorial_sprite = tutorial;
  String_CreateFromTextF((String *)path, "hack_game_help_01.png", NULL);
  VCALL(tutorial, QUAD_LOAD_TEXTURE)(tutorial, path, 0);
  finished_tutorial_name = *path;
  FREE(finished_tutorial_name);
  *scratch = 0x7f0000;
  tutorial_sprite->SetTextureRect(0, 0, 0xde0000, *scratch);
  *scratch = 0x7f0000;
  tutorial_sprite->SetSize(0, 0, 0xde0000, *scratch);
  Sprite_SetPosition(tutorial_sprite, 0, 0);
  tutorial_sprite->is_blended = 1;
  tutorial_sprite->blend_mode = 1;
  last_tutorial = new Sprite(engine);
  last_tutorial_sprite = last_tutorial;
  *path = 0;
  *source = (int)"hack_vm_hp_loot.png";
  source[1] = 0;
  file_name = "hack_vm_hp_loot.png";
  ((String *)path)->AssignLimited((ImageSource *)&file_name, 0);
  if (source[1] != 0) {
    operator delete[]((void *)*source);
  }
  VCALL(last_tutorial, QUAD_LOAD_TEXTURE)(last_tutorial, path, 1);
  finished_last_tutorial_name = *path;
  FREE(finished_last_tutorial_name);
  *scratch = 0x800000;
  last_tutorial_sprite->SetTextureRect(0, 0, 0xde0000, *scratch);
  *scratch = 0x800000;
  last_tutorial_sprite->SetSize(0, 0, 0xde0000, *scratch);
  Sprite_SetPosition(last_tutorial_sprite, 0, 0);
  last_tutorial_sprite->is_blended = 1;
  last_tutorial_sprite->blend_mode = 1;
  result_panel = new Sprite(engine);
  this->result_panel = result_panel;
  String_CreateFromTextC((String *)path, "vc_lil_sis_pipes.png", NULL);
  VCALL(result_panel, QUAD_LOAD_TEXTURE)(result_panel, path, 1);
  finished_result_name = *path;
  FREE(finished_result_name);
  *scratch = 0x9f0000;
  this->result_panel->SetTextureRect(0, 0, 0x1000000, *scratch);
  *scratch = 0x9f0000;
  this->result_panel->SetSize(0, 0, 0x1000000, *scratch);
  app4 = GetApp();
  result_screen_height = VCALL(app4->game->renderer, RENDERER_GET_HEIGHT)(app4->game->renderer);
  result_height = this->result_panel->height;
  app5 = GetApp();
  Sprite_SetPosition(
      this->result_panel,
      (VCALL(app5->game->renderer, RENDERER_GET_WIDTH)(app5->game->renderer) - (this->result_panel->width >> 16)) *
              0x10000 >>
          1,
      (result_screen_height - (result_height >> 16)) * 0x10000 >> 1);
  this->result_panel->is_blended = 1;
  this->result_panel->blend_mode = 1;
  result_animation = new Quad(GetApp()->game->engine);
  app6 = GetApp();
  shade_screen_width = VCALL(app6->game->renderer, RENDERER_GET_WIDTH)(app6->game->renderer);
  shade_panel_width = this->result_panel->width;
  app7 = GetApp();
  source[1] =
      (VCALL(app7->game->renderer, RENDERER_GET_HEIGHT)(app7->game->renderer) - (this->result_panel->height >> 16)) *
          0x10000 >>
      1;
  *path = 0;
  *source = (shade_screen_width - (shade_panel_width >> 16)) * 0x10000 >> 1;
  app8 = GetApp();
  second_screen_width = VCALL(app8->game->renderer, RENDERER_GET_WIDTH)(app8->game->renderer);
  second_panel_width = this->result_panel->width;
  app9 = GetApp();
  shade_corner_4[1] =
      ((VCALL(app9->game->renderer, RENDERER_GET_HEIGHT)(app9->game->renderer) - (this->result_panel->height >> 16)) >>
       (this->result_panel->height >> 16) + 1) *
      0x10000;
  file_name = NULL;
  *shade_corner_4 = (second_screen_width - (second_panel_width >> 16)) * 0x10000 >> 1;
  app10 = GetApp();
  third_screen_width = VCALL(app10->game->renderer, RENDERER_GET_WIDTH)(app10->game->renderer);
  third_panel_width = this->result_panel->width;
  app11 = GetApp();
  shade_corner_3.y =
      (VCALL(app11->game->renderer, RENDERER_GET_HEIGHT)(app11->game->renderer) - (this->result_panel->height >> 16)) *
          0x10000 >>
      1;
  shade_corner_3.z = 0;
  shade_corner_3.x = ((third_screen_width - (third_panel_width >> 16)) >> (third_panel_width >> 16) + 1) * 0x10000;
  app12 = GetApp();
  fourth_screen_width = VCALL(app12->game->renderer, RENDERER_GET_WIDTH)(app12->game->renderer);
  fourth_panel_width = this->result_panel->width;
  app13 = GetApp();
  shade_corner_2.y = ((VCALL(app13->game->renderer, RENDERER_GET_HEIGHT)(app13->game->renderer) -
                       (this->result_panel->height >> 16)) >>
                      (this->result_panel->height >> 16) + 1) *
                     0x10000;
  shade_corner_2.z = 0;
  shade_corner_2.x = ((fourth_screen_width - (fourth_panel_width >> 16)) >> (fourth_panel_width >> 16) + 1) * 0x10000;
  result_animation->SetTranslation(0, 0, 0);
  *scratch = 0;
  result_animation->SetColour(54480, 34374, 10377, *scratch);
  *scratch = (int)shade_corner_4;
  result_animation->SetCorners((Vec3 *)source, &shade_corner_2, &shade_corner_3, (Vec3 *)*scratch);
  app14 = GetApp();
  shade_height = VCALL(app14->game->engine->renderer, RENDERER_GET_HEIGHT)(app14->game->engine->renderer);
  app15 = GetApp();
  result_animation->SetScale(VCALL(app15->game->engine->renderer, RENDERER_GET_WIDTH)(app15->game->engine->renderer) *
                                 0x10000,
                             shade_height * 0x10000, 0x10000);
  result_animation->blend_mode = 1;
  result_animation->is_blended = 1;
  sister_picture = new Sprite(engine);
  this->sister_picture = sister_picture;
  String_CreateFromTextC((String *)&tile_path, "vc_lil_sis_pipes.png", NULL);
  VCALL(sister_picture, ENTITY_HANDLE_MESSAGE)(sister_picture, &tile_path, 1);
  finished_sister_name = tile_path;
  FREE(finished_sister_name);
  *scratch = 0x9f0000;
  this->sister_picture->SetTextureRect(0, 0, 0x1000000, *scratch);
  *scratch = 0x9f0000;
  this->sister_picture->SetSize(0, 0, 0x1000000, *scratch);
  Sprite_GetPosition(&corner, this->result_panel);
  panel_y = corner.y;
  Sprite_GetPosition((Position *)&corner_x, this->result_panel);
  Sprite_SetPosition(this->sister_picture, (corner_x >> 16) + 30 << 16, (panel_y >> 16) + 30 << 16);
  this->sister_picture->is_blended = 1;
  this->sister_picture->blend_mode = 1;
  held_sprite = new Sprite(engine);
  this->tile.held_tile_sprite = held_sprite;
  String_CreateFromTextC((String *)&tile_path, "hack_tiles_25x25.png", NULL);
  VCALL(held_sprite, QUAD_LOAD_TEXTURE)(held_sprite, &tile_path, 1);
  finished_held_name = tile_path;
  FREE(finished_held_name);
  *scratch = 0x170000;
  this->tile.held_tile_sprite->SetSize(0, 0, 0x1b0000, *scratch);
  *scratch = 0x190000;
  this->tile.held_tile_sprite->SetTextureRect(0, 0, 0x190000, *scratch);
  Sprite_SetPosition(this->tile.held_tile_sprite, 0x340000, 0xa70000);
  this->tile.held_tile_sprite->is_blended = 1;
  this->tile.held_tile_sprite->blend_mode = 1;
  held_flow_sprite = new Sprite(engine);
  this->tile.held_flow_sprite = held_flow_sprite;
  String_CreateFromTextC((String *)&tile_path, "hack_tiles_25x25.png", NULL);
  VCALL(held_flow_sprite, QUAD_LOAD_TEXTURE)(held_flow_sprite, &tile_path, 1);
  finished_held_flow_name = tile_path;
  FREE(finished_held_flow_name);
  *scratch = 0x170000;
  this->tile.held_flow_sprite->SetSize(0, 0, 0x1b0000, *scratch);
  *scratch = 0x320000;
  this->tile.held_flow_sprite->SetTextureRect(0, 0x190000, 0x190000, *scratch);
  Sprite_SetPosition(this->tile.held_flow_sprite, 0x340000, 0xa70000);
  this->tile.held_flow_sprite->is_blended = 1;
  this->tile.held_flow_sprite->blend_mode = 1;
  column = 0;
  do {
    path[1] = (int)&((ColumnTiles *)((int)this + 0))[column];
    row = 0;
    do {
      tile_sprite = new Sprite(engine);
      tile = (PipeTile *)(path[1] + row * 80);
      tile->sprite_2 = tile_sprite;
      String_CreateFromTextC((String *)&tile_path, "hack_tiles_25x25.png", NULL);
      VCALL(tile_sprite, QUAD_LOAD_TEXTURE)(tile_sprite, &tile_path, 1);
      finished_tile_name = tile_path;
      FREE(finished_tile_name);
      tile_flow_sprite = new Sprite(engine);
      tile->flow_sprite = tile_flow_sprite;
      String_CreateFromTextC((String *)&tile_path, "hack_tiles_25x25.png", NULL);
      VCALL(tile_flow_sprite, QUAD_LOAD_TEXTURE)(tile_flow_sprite, &tile_path, 1);
      finished_tile_flow_name = tile_path;
      FREE(finished_tile_flow_name);
      tile_cover_sprite = new Sprite(engine);
      tile->cover_sprite = tile_cover_sprite;
      String_CreateFromTextC((String *)&tile_path, "hack_tiles_25x25.png", NULL);
      VCALL(tile_cover_sprite, QUAD_LOAD_TEXTURE)(tile_cover_sprite, &tile_path, 1);
      finished_tile_cover_name = tile_path;
      FREE(finished_tile_cover_name);
      tile_extra_sprite = new Sprite(engine);
      tile->tile_sprite = tile_extra_sprite;
      String_CreateFromTextC((String *)&tile_path, "hack_tiles_25x25.png", NULL);
      VCALL(tile_extra_sprite, QUAD_LOAD_TEXTURE)(tile_extra_sprite, &tile_path, 1);
      finished_tile_extra_name = tile_path;
      FREE(finished_tile_extra_name);
      row = (short)(row + 1);
    } while (row < 6);
    column = (short)(column + 1);
  } while (column < 6);
  unknown_1319 = 0;
  menu_choice = 0;
  TextFile_Create((TextFile *)scratch);
  if (((TextFile *)scratch)->Open("minigame_tile.txt") != NULL) {
    description_count = ((TextFile *)scratch)->ReadInt();
    for (i = 1; i <= (short)(int)description_count; i++) {
      description = i * 251 + (int)this;
      ((TextFile *)scratch)->ReadLine((char *)(description + 7114), 50);
      ((TextFile *)scratch)->ReadLine((char *)(description + 6914), 1000);
    }
  }
  result_stage = 0;
  is_menu_open = 1;
  unknown_2769 = 0;
  option_count = 0;
  tutorial_page = 0;
  is_overloaded = 0;
  is_alarm_triggered = 0;
  has_moved = 0;
  unknown_12c4 = 80;
  last_move_time = 0;
  left_repeating = 0;
  right_repeating = 0;
  up_repeating = 0;
  down_repeating = 0;
  ((TextFile *)scratch)->Destroy(0);
}

int HackingGame::AnimateLeak() {
  short frame;
  unsigned short ticks;
  int frame_x;

  frame = leak_frame;
  if (frame >= 5) {
    return 1;
  }
  ticks = leak_ticks;
  leak_ticks = ticks + 10;
  if ((short)(ticks + 10) % 10 == 0) {
    leak_frame = frame + 1;
  }
  if (flash_sprite != NULL) {
    flash_sprite->SetSize(0, 0, 0x1b0000, 0x170000);
    frame_x = 25 * *(unsigned short *)&leak_frame;
    flash_sprite->SetTextureRect(frame_x * 0x10000, 0x4b0000, (frame_x + 25) << 16, 0x640000);
    flash_on = 1;
  }
  return 0;
}

void HackingGame::CheckFlowShape() {
  switch (((HackingTile *)(unsigned char *)((int)this + flow_row * 480 + flow_column * 80 + 1752))->GetShape() - 2) {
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

int HackingGame::EnterNextTile() {
  PipeTile *row_pointer;
  Sprite *flowing_texture;
  Sprite *other_texture;

  row_pointer = (PipeTile *)((int)this + flow_row * 480 + flow_column * 80);
  if (row_pointer->is_fixed == 0) {
    return 0;
  }
  switch (((HackingTile *)(unsigned char *)((int)row_pointer + 1752))->GetShape() - 2) {
  default:
    break;
  case 5:
    switch ((unsigned int)next_direction) {
    case 0:
    next_step:;
      *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1792) = 1;
      *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1796) = 1;
      flow_direction = 0;
      return 1;
    case 2:
    next_step_2:;
      *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1792) = 1;
      *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1796) = 1;
      flow_direction = 1;
      return 1;
    }
    break;
  case 4:
    if (next_direction == 1) {
      *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1792) = 1;
      *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1796) = 1;
      flow_direction = 3;
      return 1;
    }
    if (next_direction != 3) {
      return 0;
    }
    *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1792) = 1;
    *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1796) = 1;
    flow_direction = 2;
    return 1;
  case 3:
    if (next_direction == 2) {
    next_step_3:;
      *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1792) = 1;
      *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1796) = 1;
      flowing_texture = quad_2;
    next_step_4:;
      AT(int, *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1784), 224) = (int)flowing_texture->texture;
      flow_direction = 1;
      return 1;
    }
    if (next_direction != 1) {
      break;
    }
  next_step_5:;
    *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1792) = 1;
    *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1796) = 1;
    other_texture = quad;
  next_step_6:;
    AT(int, *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1784), 224) = (int)other_texture->texture;
    flow_direction = 0;
    return 1;
  case 2:
    if (next_direction == 1) {
      *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1792) = 1;
      *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1796) = 1;
      flowing_texture = quad;
      goto next_step_4;
    }
    if (next_direction != 0) {
      break;
    }
    *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1792) = 1;
    *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1796) = 1;
    other_texture = quad_2;
    goto next_step_6;
  case 0:
    switch (next_direction) {
    case 2:
      goto next_step_3;
    case 3:
      goto next_step;
    }
    break;
  case 1:
    if (next_direction == 3) {
      goto next_step_2;
    }
    if (next_direction == 0) {
      goto next_step_5;
    }
    break;
  case 11:
    is_overloaded = 1;
    break;
  case 10:
    is_alarm_triggered = 1;
  case 6:
  case 7:
  case 8:
  case 9:
    break;
  }
  return 0;
}

HackingGame *HackingGame::IsAtExit(int unused, int unused_too, int unused_also) {
  int shape_up;
  int shape_right;
  int shape_down;
  int shape_left;

  if (exit_position < 6) {
    shape_up = ((HackingTile *)(unsigned char *)((int)this + end_column * 480 + exit_column * 80 + 1752))->GetShape();
    if (shape_up == 2 || shape_up == 5 || shape_up == 7) {
      return (HackingGame *)1;
    }
  } else if ((unsigned int)(exit_position - 6) < 6) {
    shape_right =
        ((HackingTile *)(unsigned char *)((int)this + end_column * 480 + exit_column * 80 + 1752))->GetShape();
    if (shape_right == 2 || shape_right == 3 || shape_right == 6) {
      return (HackingGame *)1;
    }
  } else if ((unsigned int)(exit_position - 12) < 6) {
    shape_down = ((HackingTile *)(unsigned char *)((int)this + end_column * 480 + exit_column * 80 + 1752))->GetShape();
    if (shape_down == 3 || shape_down == 4 || shape_down == 7) {
      return (HackingGame *)1;
    }
  } else {
    if ((unsigned int)(exit_position - 18) >= 6) {
      return this;
    }
    shape_left = ((HackingTile *)(unsigned char *)((int)this + end_column * 480 + exit_column * 80 + 1752))->GetShape();
    if (shape_left == 4 || shape_left == 5 || shape_left == 6) {
      return (HackingGame *)1;
    }
  }
  return NULL;
}

void HackingGame::MarkTileFilled() {
  int tile;
  int shape;

  switch (((HackingTile *)(unsigned char *)((int)this + start_column * 480 + start_row * 80 + 1752))->GetShape() - 2) {
  default:
    break;
  case 5:
    if (entry_side != 1 && entry_side != 3) {
      break;
    }
    tile = (int)this + start_column * 480 + start_row * 80 + 1752;
    shape = 6;
    ((HackingTile *)(unsigned char *)tile)->SetShape(shape);
    return;
  case 4:
    if (entry_side != 0 && entry_side != 2) {
      return;
    }
    tile = (int)this + start_column * 480 + start_row * 80 + 1752;
    shape = 7;
    ((HackingTile *)(unsigned char *)tile)->SetShape(shape);
    return;
  case 3:
    if (entry_side == 1) {
      ((HackingTile *)(unsigned char *)((int)this + start_column * 480 + start_row * 80 + 1752))->SetShape(6);
    }
    if (entry_side != 2) {
      return;
    }
    tile = (int)this + start_column * 480 + start_row * 80 + 1752;
    shape = 7;
    ((HackingTile *)(unsigned char *)tile)->SetShape(shape);
    return;
  case 2:
    if (entry_side == 1) {
      ((HackingTile *)(unsigned char *)((int)this + start_column * 480 + start_row * 80 + 1752))->SetShape(6);
    }
    if (entry_side != 0) {
      return;
    }
    tile = (int)this + start_column * 480 + start_row * 80 + 1752;
    shape = 7;
    ((HackingTile *)(unsigned char *)tile)->SetShape(shape);
    return;
  case 0:
    if (entry_side == 3) {
      ((HackingTile *)(unsigned char *)((int)this + start_column * 480 + start_row * 80 + 1752))->SetShape(6);
    }
    if (entry_side != 2) {
      return;
    }
    tile = (int)this + start_column * 480 + start_row * 80 + 1752;
    shape = 7;
    ((HackingTile *)(unsigned char *)tile)->SetShape(shape);
    return;
  case 1:
    if (entry_side == 3) {
      ((HackingTile *)(unsigned char *)((int)this + start_column * 480 + start_row * 80 + 1752))->SetShape(6);
    }
    if (entry_side != 0) {
      return;
    }
    tile = (int)this + start_column * 480 + start_row * 80 + 1752;
    shape = 7;
    ((HackingTile *)(unsigned char *)tile)->SetShape(shape);
    return;
  }
}

int HackingGame::PickRandom(int *values, unsigned int count) {
  unsigned int random_value;

  AEE_GETRAND(&random_value, 4);
  return values[(random_value % 10 + AEE_GETUPTIMEMS()) % count];
}

void HackingGame::PlaceEndpoints() {
  int edge_table[12];
  short entry;
  int entry_offset;
  CameraNode *arrow_x;
  Sprite *arrow;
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
  Sprite *exit_sprite;
  int exit_right_offset;
  int exit_y;
  int exit_bottom_offset;
  ExitLeftStep *exit_left_step;

  memcpy(edge_table, &border_positions, 48);
  entry = entry_position;
  if (entry < 6) {
    start_column = 0;
    entry_offset = entry % 6;
    start_row = entry_offset;
    StartFlow(entry_offset);
    entry_arrow->SetTextureRect(0xaf0000, 0x4b0000, 0xc80000, 0x640000);
    arrow_x = (CameraNode *)((27 * *(unsigned short *)&entry_position + *(unsigned short *)&entry_position) * 0x10000 +
                             0x250000);
    arrow = entry_arrow;
    arrow_y = 0x160000;
    Sprite_SetPosition(arrow, (int)arrow_x, arrow_y);
  } else if (entry < 12) {
    right_offset = entry % 6;
    start_column = right_offset;
    start_row = 5;
    StartFlow(right_offset);
    entry_arrow->SetTextureRect(0xc80000, 0x4b0000, 0xe10000, 0x640000);
    right_row = (RightRow *)(entry_position % 6);
    arrow_y = ((int)right_row * 23 + (int)right_row) * 0x10000 + 0x2a0000;
    arrow = entry_arrow;
    arrow_x = (CameraNode *)0xcc0000;
    Sprite_SetPosition(arrow, (int)arrow_x, arrow_y);
  } else if (entry < 18) {
    start_column = 5;
    bottom_offset = entry % 6;
    start_row = 5 - bottom_offset;
    StartFlow(bottom_offset);
    entry_arrow->SetTextureRect(0x960000, 0x4b0000, 0xaf0000, 0x640000);
    bottom_step = (BottomStep *)(5 - entry_position % 6);
    arrow_x = (CameraNode *)(((int)bottom_step * 27 + (int)bottom_step) * 0x10000 + 0x250000);
    arrow = entry_arrow;
    arrow_y = 0xbe0000;
    Sprite_SetPosition(arrow, (int)arrow_x, arrow_y);
  } else if (entry < 24) {
    left_offset = entry % 6;
    start_column = 5 - left_offset;
    start_row = 0;
    StartFlow(left_offset);
    entry_arrow->SetTextureRect(0xe10000, 0x4b0000, 0xfa0000, 0x640000);
    left_step = (LeftStep *)(5 - entry_position % 6);
    arrow_y = ((int)left_step * 23 + (int)left_step) * 0x10000 + 0x2a0000;
    arrow = entry_arrow;
    arrow_x = (CameraNode *)0x90000;
    Sprite_SetPosition(arrow, (int)arrow_x, arrow_y);
  }
  current_column = start_column;
  flow_row = current_column;
  current_row = start_row;
  flow_column = current_row;
  *(int *)((int)this + current_column * 480 + current_row * 80 + 1792) = 1;
  *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1796) = 1;
  *(int *)((int)this + flow_row * 480 + flow_column * 80 + 1768) = 1;
  exit = exit_position;
  if (exit < 6) {
    end_column = 0;
    exit_column = exit % 6;
    exit_arrow->SetTextureRect(0xaf0000, 0x640000, 0xc80000, 8192000);
    exit_x = (CameraNode *)((27 * *(unsigned short *)&exit_position + *(unsigned short *)&exit_position) * 0x10000 +
                            0x250000);
    exit_sprite = exit_arrow;
    exit_y = 0x130000;
    Sprite_SetPosition(exit_sprite, (int)exit_x, exit_y);
  } else if ((unsigned int)(exit - 6) < 6) {
    end_column = exit % 6;
    exit_column = 5;
    exit_arrow->SetTextureRect(8192000, 0x640000, 0x960000, 8192000);
    exit_right_offset = exit_position % 6;
    exit_y = (23 * exit_right_offset + exit_right_offset) * 0x10000 + 0x2a0000;
    exit_x = (CameraNode *)(exit_right_offset * 0x10000 + 0xca0000);
  place_exit_arrow:;
    exit_sprite = exit_arrow;
    Sprite_SetPosition(exit_sprite, (int)exit_x, exit_y);
  } else {
    if ((unsigned int)(exit - 12) < 6) {
      end_column = 5;
      exit_column = 5 - exit % 6;
      exit_arrow->SetTextureRect(0x960000, 0x640000, 0xaf0000, 8192000);
      exit_bottom_offset = 5 - exit_position % 6;
      exit_y = exit_bottom_offset * 0x10000 + 0xbb0000;
      exit_x = (CameraNode *)((27 * exit_bottom_offset + exit_bottom_offset) * 0x10000 + 0x250000);
      goto place_exit_arrow;
    }
    if ((unsigned int)(exit - 18) < 6) {
      end_column = 5 - exit % 6;
      exit_column = 0;
      exit_arrow->SetTextureRect(0x640000, 0x640000, 8192000, 8192000);
      exit_left_step = (ExitLeftStep *)(5 - exit_position % 6);
      exit_y = ((int)exit_left_step * 23 + (int)exit_left_step) * 0x10000 + 0x2a0000;
      exit_sprite = exit_arrow;
      exit_x = (CameraNode *)0x70000;
      Sprite_SetPosition(exit_sprite, (int)exit_x, exit_y);
    }
  }
  UpdateHelpText();
}

void HackingGame_Release(int *holder, int free_memory) {
  int result;

  result = *holder;
  if (result != 0) {
    HackingGame_DestroyParts(result, 1);
    *holder = 0;
    result = 0;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)holder);
    return;
  }
  return;
}

// Draws the hacking game: its help pages, start menu, pipe board and the win or lose message.
int HackingGame::Render(int unused) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char auto_hack_text[104];
    Buttons buttons;
    int wallet_corner[2];
    char *digit_text;
    Position corner;
    int digit_string;
    char text[12];
    char dollar_digits[28];
    Position tile_position;
    TileOffset tile_offset;
  } together;
  auto &auto_hack_text = together.auto_hack_text;
  auto &buttons = together.buttons;
  auto &wallet_corner = together.wallet_corner;
  auto &digit_text = together.digit_text;
  auto &corner = together.corner;
  auto &digit_string = together.digit_string;
  auto &text = together.text;
  auto &dollar_digits = together.dollar_digits;
  auto &tile_position = together.tile_position;
  auto &tile_offset = together.tile_offset;
#else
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
#endif
  App *app;
  unsigned int failure_page_height;
  char *page_y;
  App *app2;
  int screen_width;
  Sprite *page_sprite;
  App *app3;
  unsigned int second_page_height;
  App *app4;
  App *app5;
  unsigned int first_page_height;
  App *app6;
  App *app7;
  Sprite *shown_page;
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
  Sprite *speed_icon;
  Sprite *alarm_icon;
  Sprite *overload_icon;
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

  if (is_showing_tutorial != 0) {
    switch ((unsigned int)tutorial_page) {
    case 2:
      last_tutorial_sprite->SetTextureRect(0, 0, 0xdf0000, 0x800000);
      app = GetApp();
      failure_page_height = app->game->renderer->GetHeight();
      page_y = (char *)(((int)(failure_page_height + (failure_page_height >> 31)) >> 1) - 64 << 16);
      app2 = GetApp();
      screen_width = app2->game->renderer->GetWidth();
      page_sprite = last_tutorial_sprite;
      Sprite_SetPosition(page_sprite, (screen_width - (page_sprite->width >> 16)) * 0x10000 >> 1, (int)page_y);
      break;
    case 0:
      tutorial_sprite->SetTextureRect(0, 0, 0xdf0000, 0x800000);
      app5 = GetApp();
      first_page_height = app5->game->renderer->GetHeight();
      page_y = (char *)(((int)(first_page_height + (first_page_height >> 31)) >> 1) - 64 << 16);
      app6 = GetApp();
      screen_width = app6->game->renderer->GetWidth();
    place_first_page:;
      page_sprite = tutorial_sprite;
      Sprite_SetPosition(page_sprite, (screen_width - (page_sprite->width >> 16)) * 0x10000 >> 1, (int)page_y);
      break;
    case 1:
      tutorial_sprite->SetTextureRect(0, 0x800000, 0xdf0000, 0x1000000);
      app3 = GetApp();
      second_page_height = app3->game->renderer->GetHeight();
      page_y = (char *)(((int)(second_page_height + (second_page_height >> 31)) >> 1) - 64 << 16);
      app4 = GetApp();
      screen_width = app4->game->renderer->GetWidth();
      goto place_first_page;
    }
    app7 = GetApp();
    app7->game->renderer->SetDepthTest(0, 0, 0, 0);
    if (tutorial_page > 1) {
      shown_page = last_tutorial_sprite;
    } else {
      shown_page = tutorial_sprite;
    }
    shown_page->SpriteRender(0);
    app8 = GetApp();
    prompt_y = app8->game->renderer->GetHeight() - 15;
    app9 = GetApp();
    prompt_drawer = app9->game->text;
    prompt = "Press OK";
    prompt_x = 0;
    prompt_alignment = 1;
  draw_prompt:;
    prompt_drawer->DrawText(prompt, prompt_x, prompt_y, 10, prompt_alignment);
  } else {
    helpers = (BrewHelpers *)GET_HELPER();
    if (is_menu_open != 0) {
      app10 = helpers->GetAppInstance();
      app10->game->renderer->SetDepthTest(0, 0, 0, 0);
      menu_panel->SetTextureRect(0x10000, 0, 0xd20000, 0x9c0000);
      menu_panel->SetSize(0, 0, 0xf00000, 0x9c0000);
      Sprite_SetPosition(menu_panel, 0x10000, 0);
      menu_panel->SpriteRender(0);
      Sprite_SetPosition(speed_marker, (speed_bar_width + 50) << 16, 0x6f0000);
      speed_marker->SpriteRender(0);
      app11 = GetApp();
      Sprite_SetPosition(wallet_sprite,
                         0x780000 - ((int)(wallet_sprite->width + (*(unsigned int *)&wallet_sprite->width >> 31)) >> 1),
                         (app11->game->engine->renderer->GetWidth() - 15) << 16);
      wallet_sprite->SpriteRender(0);
      helpers2 = (BrewHelpers *)GET_HELPER();
      if (GetApp()->game->level->player->inventory.dollars < 10) {
        SPRINTF(dollar_digits, "000%d", helpers2->GetAppInstance()->game->level->player->inventory.dollars);
      } else {
        helpers3 = (BrewHelpers *)GET_HELPER();
        if (helpers2->GetAppInstance()->game->level->player->inventory.dollars < 100) {
          SPRINTF(dollar_digits, "00%d", helpers3->GetAppInstance()->game->level->player->inventory.dollars);
        } else {
          helpers4 = (BrewHelpers *)GET_HELPER();
          if (helpers3->GetAppInstance()->game->level->player->inventory.dollars < 1000) {
            SPRINTF(dollar_digits, "0%d", helpers4->GetAppInstance()->game->level->player->inventory.dollars);
          } else {
            SPRINTF(dollar_digits, "%d", helpers4->GetAppInstance()->game->level->player->inventory.dollars);
          }
        }
      }
      corner.z = dollar_digits;
      digit_string = 0;
      corner.x = (int)dollar_digits;
      corner.y = 0;
      digit_text = dollar_digits;
      ((String *)&digit_string)->AssignLimited((ImageSource *)&digit_text, 0);
      if (corner.y != 0) {
        operator delete[]((void *)corner.x);
      }
      if (digit_string != 0) {
        digit_chars = (char *)(digit_string + 8);
      } else {
        digit_chars = NULL;
      }
      STRCPY(text, digit_chars);
      digit = 0;
      do {
        Sprite_GetPosition((Position *)wallet_corner, wallet_sprite);
        wallet_y = wallet_corner[1];
        Sprite_GetPosition(&corner, wallet_sprite);
        digit_x = (corner.x >> 16) + digit * 12 + 7;
        GetApp()->game->text->DrawTextShadowed(text[digit], digit_x, (wallet_y >> 16) + 13, 17, NULL);
        digit = (digit + 1) & 255;
      } while (digit < 4);
      icon_count = 0;
      if (((Player *)GetApp()->game->level->shop->player)->inventory.has_speedy_hacker != 0) {
        speed_icon = GetApp()->game->level->GetIconSprite(40, 32);
        Sprite_GetPosition(&corner, menu_panel);
        Sprite_SetPosition(speed_icon, 0x3d0000, (corner.y >> 16) + 5 << 16);
        speed_icon->SpriteRender(0);
        icon_count = 1;
      }
      if (((Player *)GetApp()->game->level->shop->player)->inventory.has_alarm_expert != 0) {
        alarm_icon = GetApp()->game->level->GetIconSprite(49, 30);
        Sprite_GetPosition(&corner, menu_panel);
        Sprite_SetPosition(alarm_icon, (23 * icon_count * 2 + 61) << 16, (corner.y >> 16) + 5 << 16);
        alarm_icon->SpriteRender(0);
        icon_count = (icon_count + 1) & 255;
      }
      if (((Player *)GetApp()->game->level->shop->player)->inventory.has_focused_hacker != 0) {
        overload_icon = GetApp()->game->level->GetIconSprite(41, 32);
        Sprite_GetPosition(&corner, menu_panel);
        Sprite_SetPosition(overload_icon, (23 * icon_count * 2 + 61) << 16, (corner.y >> 16) + 5 << 16);
        overload_icon->SpriteRender(0);
      }
      button_sprite->SetTextureRect(0x6c0000, 0x9e0000, 0xdc0000, 0xb00000);
      button_sprite->SetSize(0, 0, 0x700000, 0x110000);
      button_highlight->SetSize(0, 0, 0x6c0000, 0x110000);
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
        menu_target_type = *(signed char *)&device->type;
        if (menu_target_type == 4) {
          AT(int, auto_hack_text, 100) = 2;
        }
      }
      for (i = 0; i < AT(int, auto_hack_text, 100); i = (short)(i + 1)) {
        button = &buttons.button[i];
        tile_offset.unknown_10 = i * 3;
        Sprite_SetPosition(button_sprite, (int)buttons.button[i].camera_node, (int)button->unknown_4);
        button_sprite->SpriteRender(0);
        if (menu_choice == i) {
          Sprite_SetPosition(button_highlight, *(int *)((int)&buttons + tile_offset.unknown_10 * 4),
                             (int)button->unknown_4);
          button_highlight->SpriteRender(0);
        }
      }
      GetApp()->game->text->DrawText("HACK", 45, 174, 10, 0);
      GetApp()->game->text->DrawText("CANCEL", 150, 174, 10, 0);
      SPRINTF(text, "BUY OUT (%d$)", buyout_cost);
      if (GetApp()->game->level_number == 2) {
        buyout_target_type = *(signed char *)&device->type;
        if (buyout_target_type == 4) {
          goto draw_auto_hack;
        }
      }
      helpers5 = (BrewHelpers *)GET_HELPER();
      if (can_buy_out != 0) {
        helpers5->GetAppInstance()->game->text->DrawText(text, 20, 204, 10, 0);
      } else {
        helpers5->GetAppInstance()->game->text->SetGreyedOut();
        GetApp()->game->text->DrawText(text, 20, 204, 10, 0);
        GetApp()->game->text->ClearGreyedOut();
      }
    draw_auto_hack:;
      SPRINTF(auto_hack_text, "AUTO HACK (%d)", GetApp()->game->level->player->inventory.bonus_item_count);
      helpers6 = (BrewHelpers *)GET_HELPER();
      if (((Player *)GetApp()->game->level->shop->player)->inventory.bonus_item_count > 0) {
        helpers6->GetAppInstance()->game->text->DrawText(auto_hack_text, 132, 204, 10, 0);
      } else {
        if (helpers6->GetAppInstance()->game->level_number == 2) {
          auto_target_type = *(signed char *)&device->type;
          if (auto_target_type == 4) {
            goto draw_target_hint;
          }
        }
        GetApp()->game->text->SetGreyedOut();
        GetApp()->game->text->DrawText(auto_hack_text, 132, 204, 10, 0);
        GetApp()->game->text->ClearGreyedOut();
      }
    draw_target_hint:;
      hint_target_type = *(signed char *)&device->type;
      if (hint_target_type != 6) {
        if (hint_target_type <= 6) {
          switch (hint_target_type) {
          case 5:
            hint_drawer = GetApp()->game->text;
            hint = "Hacked Cameras work for you, spotting enemies and sending a Security Bot after them.";
            hint_drawer->WrapText(hint, 190);
            break;
          case 4:
            hint_drawer = GetApp()->game->text;
            hint = "Hacked Security Bots are friendly and will attack your enemies.";
            hint_drawer->WrapText(hint, 190);
            break;
          }
        } else {
          switch (hint_target_type) {
          case 25:
            hint_drawer = GetApp()->game->text;
            hint = "RESULT OF SUCCESSFUL HACK: Safe becomes unlocked.";
            hint_drawer->WrapText(hint, 190);
            break;
          case 23:
            hint_drawer = GetApp()->game->text;
            hint = "RESULT OF SUCCESSFUL HACK: More items available, and all prices reduced.";
            hint_drawer->WrapText(hint, 190);
            break;
          }
        }
      } else {
        hint_drawer = GetApp()->game->text;
        hint = "Hacked Turrets are friendly and will attack your enemies.";
        hint_drawer->WrapText(hint, 190);
      }
      helpers7 = (BrewHelpers *)GET_HELPER();
      if (*(unsigned short *)&GetApp()->game->text->line_count == 2) {
        speed_drawer = helpers7->GetAppInstance()->game->text;
        hint_y = 60;
        speed_drawer->DrawAllLines(45, hint_y, 12, 1);
      } else if (*(unsigned short *)&helpers7->GetAppInstance()->game->text->line_count == 3) {
        speed_drawer = GetApp()->game->text;
        hint_y = 50;
        speed_drawer->DrawAllLines(45, hint_y, 12, 1);
      }
      app12 = GetApp();
      upper_screen_height = app12->game->renderer->GetHeight();
      GetApp()->game->text->DrawText("Use Arrow keys to navigate and", 56, upper_screen_height - 30, 10, 1);
      app13 = GetApp();
      lower_screen_height = app13->game->renderer->GetHeight();
      GetApp()->game->text->DrawText("Press OK to select an option.", 56, lower_screen_height - 15, 10, 1);
      finished_digits = digit_string;
      FREE(finished_digits);
    } else {
      if (result_stage != 0) {
        if (result_stage == 2) {
          result_panel->SetTextureRect(0, 0, 0x1000000, 0xb30000);
          result_animation->Render();
          result_panel->SpriteRender(0);
          GetApp()->game->text->DrawText("HACK FAILED", 80, 105, 14, 1);
          if (is_alarm_triggered != 0) {
            GetApp()->game->text->WrapText("Bot released due to security alaram being activated.", 168);
            GetApp()->game->text->DrawAllLines(70, 145, 12, 1);
          } else {
            helpers8 = (BrewHelpers *)GET_HELPER();
            if (is_overloaded != 0) {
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
            failure_drawer->DrawText(failure_reason, message_x, message_y, message_size, 1);
          }
        } else if (result_stage == 1) {
          success_target_type = *(signed char *)&device->type;
          if (success_target_type != 6) {
            if (success_target_type <= 6) {
              switch (success_target_type) {
              case 5:
                success_drawer = helpers->GetAppInstance()->game->text;
                success_hint = "Hacked Cameras work for you, spotting enemies and sending a Security Bot after them.";
                success_drawer->WrapText(success_hint, 168);
                break;
              case 4:
                success_drawer = helpers->GetAppInstance()->game->text;
                success_hint = "Hacked Security Bots are friendly and will attack your enemies.";
                success_drawer->WrapText(success_hint, 168);
                break;
              }
            } else {
              switch (success_target_type) {
              case 25:
                success_drawer = helpers->GetAppInstance()->game->text;
                success_hint = "RESULT OF SUCCESSFUL HACK: Safe becomes unlocked.";
                success_drawer->WrapText(success_hint, 168);
                break;
              case 23:
                success_drawer = helpers->GetAppInstance()->game->text;
                success_hint = "RESULT OF SUCCESSFUL HACK: More items available, and all prices reduced.";
                success_drawer->WrapText(success_hint, 168);
                break;
              }
            }
          } else {
            success_drawer = helpers->GetAppInstance()->game->text;
            success_hint = "Hacked Turrets  are friendly and will attack your enemies.";
            success_drawer->WrapText(success_hint, 168);
          }
          result_panel->SetTextureRect(0, 0, 0x1000000, 0xb30000);
          result_animation->Render();
          result_panel->SpriteRender(0);
          app14 = GetApp();
          half_height = app14->game->renderer->GetHeight();
          GetApp()->game->text->DrawAllLines((result_panel->position.x >> 16) + 35, half_height >> 1, 12, 1);
          message_size = 14;
          failure_drawer = GetApp()->game->text;
          failure_reason = "HACK SUCCESSFUL";
          message_x = 80;
          message_y = 105;
          failure_drawer->DrawText(failure_reason, message_x, message_y, message_size, 1);
        }
        app15 = GetApp();
        prompt_y = app15->game->renderer->GetHeight() - 20;
        app9 = GetApp();
        prompt_drawer = app9->game->text;
        prompt = "Press OK";
        prompt_x = 0;
        prompt_alignment = 1;
      } else {
        backdrop->SpriteRender(0);
        if (*(int *)((int)this + cursor_row * 480 + cursor_column * 80 + 1768) != 0) {
          for (j = 0; message_line_count > j; j = (signed char)(j + 1)) {
            helpers9 = (BrewHelpers *)GET_HELPER();
            if (has_moved == 0) {
              app16 = helpers9->GetAppInstance();
              line_y = app16->game->renderer->GetHeight() + (j * 16 - j) - 78;
              app17 = GetApp();
            } else {
              app18 = helpers9->GetAppInstance();
              line_y = app18->game->renderer->GetHeight() + (j * 16 - j) - 85;
              app17 = GetApp();
            }
            app17->game->text->DrawText((char *)((int)this + 25 * j * 8 + 4913), 70, line_y, 10, 0);
          }
        } else {
          app19 = GetApp();
          screen_height = app19->game->renderer->GetHeight();
          GetApp()->game->text->DrawText("Press (5) to reveal.", 70, screen_height - 78, 10, 0);
        }
        row = 0;
        do {
          tile_offset.column_tiles = &((ColumnTiles *)((int)this + 0))[row];
          column = 0;
          do {
            tile = (PipeTile *)((int)tile_offset.column_tiles + column * 80);
            piece = (int)tile + 1752;
            switch (((HackingTile *)(unsigned char *)piece)->GetShape() - 2) {
            default:
              break;
            case 5:
              if (((HackingTile *)piece)->GetVariant() == 1) {
                if (cursor_column == column) {
                  selected_row_a = cursor_row;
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
                selected_column_a = cursor_column;
                if (((HackingTile *)piece)->GetVariant() == 2) {
                  if (selected_column_a == column) {
                    selected_row_b = cursor_row;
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
                    selected_row_c = cursor_row;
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
              sprite_a->SetTextureRect(left_a, top_a, right_a, bottom_a);
              PipeTile_GetPosition(&tile_position, piece);
              ((Vec3 *)&tile_offset)->Copy2((Vec3 *)&tile_position);
              Sprite_SetPosition(tile->sprite_2, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              Sprite_SetPosition(tile->cover_sprite, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              if (((HackingTile *)piece)->GetVariant() == 1) {
                flow = tile->flow_sprite;
                flow_left = 0x960000;
                flow_right = 0xaf0000;
              } else {
                flow = tile->flow_sprite;
                if (((HackingTile *)piece)->GetVariant() == 2) {
                  flow_left = 0xe10000;
                  flow_right = 0xfa0000;
                } else {
                  flow_left = 0;
                  flow_right = 0x190000;
                }
              }
            draw_flow:;
              flow->SetTextureRect(flow_left, 0x190000, flow_right, 0x320000);
              flow_target = tile->flow_sprite;
              Sprite_SetPosition(flow_target, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              break;
            case 4:
              if (((HackingTile *)piece)->GetVariant() == 1) {
                if (cursor_column == column) {
                  selected_row_d = cursor_row;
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
                selected_column_b = cursor_column;
                if (((HackingTile *)piece)->GetVariant() == 2) {
                  if (selected_column_b == column) {
                    selected_row_e = cursor_row;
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
                    selected_row_f = cursor_row;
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
              sprite_b->SetTextureRect(left_b, top_b, right_b, bottom_b);
              PipeTile_GetPosition(&tile_position, piece);
              ((Vec3 *)&tile_offset)->Copy2((Vec3 *)&tile_position);
              Sprite_SetPosition(tile->sprite_2, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              Sprite_SetPosition(tile->cover_sprite, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              if (((HackingTile *)piece)->GetVariant() == 1) {
                flow = tile->flow_sprite;
                flow_left = 0xaf0000;
                flow_right = 0xc80000;
              } else {
                flow = tile->flow_sprite;
                if (((HackingTile *)piece)->GetVariant() == 2) {
                  flow_left = 0xc80000;
                  flow_right = 0xe10000;
                } else {
                  flow_left = 0x190000;
                  flow_right = 0x320000;
                }
              }
              goto draw_flow;
            case 3:
              if (cursor_column == column) {
                selected_row_g = cursor_row;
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
              sprite_c->SetTextureRect(0x320000, top_c, 0x4b0000, bottom_c);
              PipeTile_GetPosition(&tile_position, piece);
              ((Vec3 *)&tile_offset)->Copy2((Vec3 *)&tile_position);
              Sprite_SetPosition(tile->sprite_2, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              Sprite_SetPosition(tile->cover_sprite, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              flow = tile->flow_sprite;
              flow_left = 0x320000;
              flow_right = 0x4b0000;
              goto draw_flow;
            case 2:
              if (cursor_column == column) {
                selected_row_h = cursor_row;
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
              sprite_d->SetTextureRect(0x4b0000, top_d, 0x640000, bottom_d);
              PipeTile_GetPosition(&tile_position, piece);
              ((Vec3 *)&tile_offset)->Copy2((Vec3 *)&tile_position);
              Sprite_SetPosition(tile->sprite_2, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              Sprite_SetPosition(tile->cover_sprite, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              flow = tile->flow_sprite;
              flow_left = 0x4b0000;
              flow_right = 0x640000;
              goto draw_flow;
            case 0:
              if (cursor_column == column) {
                selected_row_j = cursor_row;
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
              sprite_f->SetTextureRect(0x640000, top_f, 8192000, bottom_f);
              PipeTile_GetPosition(&tile_position, piece);
              ((Vec3 *)&tile_offset)->Copy2((Vec3 *)&tile_position);
              Sprite_SetPosition(tile->sprite_2, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              Sprite_SetPosition(tile->cover_sprite, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              flow = tile->flow_sprite;
              flow_left = 0x640000;
              flow_right = 8192000;
              goto draw_flow;
            case 1:
              if (cursor_column == column) {
                selected_row_i = cursor_row;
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
              sprite_e->SetTextureRect(left_e, top_e, 0x960000, bottom_e);
              PipeTile_GetPosition(&tile_position, piece);
              ((Vec3 *)&tile_offset)->Copy2((Vec3 *)&tile_position);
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
              ((Vec3 *)&tile_offset)->Copy2((Vec3 *)&tile_position);
              end_sprite = tile->sprite_2;
              end_left = 0x320000;
              end_top = 0x640000;
              end_right = 0x4b0000;
              end_bottom = 8192000;
            draw_end_tile:;
              end_sprite->SetTextureRect(end_left, end_top, end_right, end_bottom);
              Sprite_SetPosition(tile->sprite_2, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              flow_target = tile->cover_sprite;
              Sprite_SetPosition(flow_target, (tile_offset.unknown_0 + column) * 0x10000 + 0x250000,
                                 (tile_offset.unknown_4 + row) * 0x10000 + 0x2a0000);
              break;
            case 11:
              PipeTile_GetPosition(&tile_position, piece);
              ((Vec3 *)&tile_offset)->Copy2((Vec3 *)&tile_position);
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
            ((HackingTile *)piece)->Render();
            column = (short)(column + 1);
          } while (column < 6);
          row = (short)(row + 1);
        } while (row < 6);
        if (is_leaking != 0) {
          flash_on = this->flash_on;
          if (flash_on != 0) {
            flash_sprite->SpriteRender(0);
          }
        }
        Sprite_SetPosition(this->tile.held_tile_sprite, 0x190000, 0xe10000);
        Sprite_SetPosition(this->tile.held_flow_sprite, 0x190000, 0xe10000);
        ((HackingTile *)((int)this + 4632))->Render();
        cursor_sprite->SpriteRender(0);
        entry_arrow->SpriteRender(0);
        exit_arrow->SpriteRender(0);
        app20 = GetApp();
        prompt_y = app20->game->renderer->GetHeight() - 23;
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

void HackingGame::SetFlowSpeed(int difficulty, int value) {
  int row;
  TileRow *tile_row;
  int column;

  board_number = value;
  row = 0;
  do {
    tile_row = &((TileRow *)((int)this + 0))[row];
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

void HackingGame::SetUpSprites() {
  int tiles_file_name;
  GameEngine *engine;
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
  Sprite *tiles_sprite;
  int finished_name;

  GetApp()->game->SetStateFlag(100);
  engine = GetApp()->engine;
  unknown_1319 = 0;
  menu_choice = 0;
  result_stage = 0;
  is_menu_open = 1;
  unknown_2769 = 0;
  option_count = 0;
  tutorial_page = 0;
  is_overloaded = 0;
  is_alarm_triggered = 0;
  has_moved = 0;
  last_move_time = 0;
  unknown_12c4 = 80;
  left_repeating = 0;
  right_repeating = 0;
  up_repeating = 0;
  down_repeating = 0;
  cursor_row = 0;
  start_row = 0;
  exit_column = 0;
  leak_ticks = 0;
  is_waiting_to_start = 1;
  leak_frame = 0;
  flow_column = 0;
  is_leaking = 0;
  has_reached_exit = 0;
  backdrop_height = engine->renderer->GetHeight();
  backdrop->SetSize(0, 0, engine->renderer->GetWidth() * 0x10000, backdrop_height * 0x10000);
  Sprite_SetPosition(backdrop, 0, 0);
  second_height = engine->renderer->GetHeight();
  quad->SetSize(0, 0, engine->renderer->GetWidth() * 0x10000, second_height * 0x10000);
  third_height = engine->renderer->GetHeight();
  quad_2->SetSize(0, 0, engine->renderer->GetWidth() * 0x10000, third_height * 0x10000);
  cursor_sprite->SetSize(0, 0, 0x1b0000, 0x170000);
  cursor_sprite->SetTextureRect(0x4b0000, 0x640000, 0x640000, 8192000);
  cursor_sprite->is_blended = 1;
  cursor_sprite->blend_mode = 1;
  entry_arrow->SetSize(0, 0, 0x190000, 0x190000);
  entry_arrow->SetTextureRect(0x4b0000, 0x960000, 0x640000, 0xaf0000);
  entry_arrow->is_blended = 1;
  entry_arrow->blend_mode = 1;
  exit_arrow->SetSize(0, 0, 0x190000, 0x190000);
  exit_arrow->is_blended = 1;
  exit_arrow->blend_mode = 1;
  flash_sprite->SetSize(0, 0, 0x1b0000, 0x170000);
  flash_sprite->SetTextureRect(0, 0x4b0000, 0x190000, 0x640000);
  flash_sprite->is_blended = 1;
  flash_sprite->blend_mode = 1;
  menu_panel->SetTextureRect(0x10000, 0, 0xd20000, 0x9c0000);
  menu_panel->SetSize(0, 0, 0xd10000, 0x9c0000);
  app = GetApp();
  Sprite_SetPosition(menu_panel, 0x10000,
                     ((app->game->renderer->GetHeight() - (menu_panel->height >> 16)) >> 1) * 0x10000);
  menu_panel->is_blended = 1;
  menu_panel->blend_mode = 1;
  button_highlight->SetTextureRect(0x30000, 0x9e0000, 0x680000, 0xb00000);
  button_highlight->SetSize(0, 0, 0x650000, 0x110000);
  Sprite_SetPosition(button_highlight, 0, 0);
  button_highlight->is_blended = 1;
  button_highlight->blend_mode = 1;
  button_sprite->SetTextureRect(0x6c0000, 0x9e0000, 0xd20000, 0xb00000);
  Sprite_SetPosition(button_sprite, 0, 0);
  button_sprite->is_blended = 1;
  button_sprite->blend_mode = 1;
  speed_marker->SetTextureRect(0xd40000, 0x40000, 0xd90000, 0xf0000);
  speed_marker->SetSize(0, 0, 0x50000, 0xb0000);
  Sprite_SetPosition(speed_marker, 0, 0);
  speed_marker->is_blended = 1;
  speed_marker->blend_mode = 1;
  wallet_sprite->SetSize(0, 0, 0x380000, 0x220000);
  wallet_sprite->SetTextureRect(0, 0, 0x380000, 0x220000);
  app2 = GetApp();
  screen_height = app2->game->renderer->GetHeight();
  panel_height = wallet_sprite->height;
  app3 = GetApp();
  Sprite_SetPosition(wallet_sprite, (app3->game->renderer->GetWidth() - 10 - (wallet_sprite->width >> 16)) * 0x10000,
                     ((screen_height >> 1) - (panel_height >> 16)) * 0x10000);
  wallet_sprite->is_blended = 1;
  wallet_sprite->blend_mode = 1;
  tutorial_sprite->SetTextureRect(0, 0, 0xde0000, 0x7f0000);
  tutorial_sprite->SetSize(0, 0, 0xde0000, 0x7f0000);
  Sprite_SetPosition(tutorial_sprite, 0, 0);
  tutorial_sprite->is_blended = 1;
  tutorial_sprite->blend_mode = 1;
  last_tutorial_sprite->SetTextureRect(0, 0, 0xde0000, 0x800000);
  last_tutorial_sprite->SetSize(0, 0, 0xde0000, 0x800000);
  Sprite_SetPosition(last_tutorial_sprite, 0, 0);
  last_tutorial_sprite->is_blended = 1;
  last_tutorial_sprite->blend_mode = 1;
  result_panel->SetTextureRect(0, 0, 0x1000000, 0x9d0000);
  result_panel->SetSize(0, 0, 0x1000000, 0x9d0000);
  app4 = GetApp();
  banner_screen_height = app4->game->renderer->GetHeight();
  banner_height = result_panel->height;
  app5 = GetApp();
  Sprite_SetPosition(result_panel, (app5->game->renderer->GetWidth() - (result_panel->width >> 16)) * 0x10000 >> 1,
                     (banner_screen_height - (banner_height >> 16)) * 0x10000 >> 1);
  result_panel->is_blended = 1;
  result_panel->blend_mode = 1;
  tile.held_tile_sprite->SetSize(0, 0, 0x1b0000, 0x170000);
  tile.held_tile_sprite->SetTextureRect(0, 0, 0x190000, 0x190000);
  Sprite_SetPosition(tile.held_tile_sprite, 0x340000, 0xa70000);
  tile.held_tile_sprite->is_blended = 1;
  tile.held_tile_sprite->blend_mode = 1;
  tiles_sprite = tile.held_flow_sprite;
  String_CreateFromTextC((String *)&tiles_file_name, "hack_tiles_25x25.png", NULL);
  VCALL(tiles_sprite, QUAD_LOAD_TEXTURE)(tiles_sprite, &tiles_file_name, 1);
  finished_name = tiles_file_name;
  FREE(finished_name);
  tile.held_flow_sprite->SetSize(0, 0, 0x1b0000, 0x170000);
  tile.held_flow_sprite->SetTextureRect(0, 0x190000, 0x190000, 0x320000);
  Sprite_SetPosition(tile.held_flow_sprite, 0x340000, 0xa70000);
  tile.held_flow_sprite->is_blended = 1;
  tile.held_flow_sprite->blend_mode = 1;
}

void HackingGame::Shuffle(int *values, int count) {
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
      value = PickRandom(values, last);
      if (filled == 0) {
        *(int *)((int)this + pass * count * 4 + 9936) = value;
        filled = 1;
      } else {
        slot = pass * count + filled;
        index = first_slot;
        while (slot > index) {
          next = index + 1;
          if (*(int *)((int)this + index * 4 + 9936) != value) {
            differences++;
          } else {
            differences--;
          }
          index = next;
        }
        if (differences == filled) {
          *(int *)((int)this + slot * 4 + 9936) = value;
          filled++;
        }
        differences = 0;
      }
    }
    pass++;
  } while (pass < 1);
}

// Reads a hacking board from a text file, shuffles the pipes and makes it easier if the player owns the right tonics.
void HackingGame::Start(int difficulty, int board_number, Entity *target, int buyout_cost) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int scratch;
    int random_value;
    int list_file[68];
    int shuffled_order[36];
    int movable_kinds[36];
    char label[28];
    int pieces[18];
    int layout[18];
    int board_file[76];
  } together;
  auto &scratch = together.scratch;
  auto &random_value = together.random_value;
  auto &list_file = together.list_file;
  auto &shuffled_order = together.shuffled_order;
  auto &movable_kinds = together.movable_kinds;
  auto &label = together.label;
  auto &pieces = together.pieces;
  auto &layout = together.layout;
  auto &board_file = together.board_file;
#else
  int board_file[76];
  int layout[18];
  int pieces[18];
  char label[28];
  int movable_kinds[36];
  int shuffled_order[36];
  int list_file[68];
  int random_value;
  int scratch;
#endif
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

  device = target;
  this->board_number = board_number;
  this->buyout_cost = buyout_cost;
  option_count = 2;
  if (difficulty == 1) {
    speed = 2;
    *(signed char *)&this->speed = speed;
  } else {
    switch (difficulty) {
    case 3:
      this->speed = 32;
      if (((Player *)GetApp()->game->level->shop->player)->inventory.has_speedy_hacker != 0) {
        this->speed = 16;
      }
      break;
    case 2:
      this->speed = 16;
      if (((Player *)GetApp()->game->level->shop->player)->inventory.has_speedy_hacker == 0) {
        break;
      }
      speed = 8;
      *(signed char *)&this->speed = speed;
      break;
    }
  }
  if (*(unsigned short *)&this->buyout_cost != 0) {
    dollars_left = GetApp()->game->level->player->inventory.dollars - this->buyout_cost;
    if (dollars_left != 0 && dollars_left >= 0) {
      can_buy_out = 1;
      options = *(signed char *)&option_count;
      option_count = (signed char)(options + 1);
    } else {
      can_buy_out = 0;
    }
  } else {
    can_buy_out = 0;
  }
  column = 0;
  if (((Player *)GetApp()->game->level->shop->player)->inventory.bonus_item_count > 0) {
    options_before_auto_hack = *(signed char *)&option_count;
    option_count = (signed char)(options_before_auto_hack + 1);
  }
  do {
    column_tiles = &((ColumnTiles *)((int)this + 0))[column];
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
          if (((Player *)GetApp()->game->level->shop->player)->inventory.has_speedy_hacker != 0) {
            speed_value = 39;
            speed_tile->speed_value = speed_value;
          }
          break;
        case 2:
          medium_tile = (PipeTile *)((int)column_tiles + row * 80);
          speed_tile = (SpeedTile *)&medium_tile->has_flow;
          medium_tile->unknown_718 = 38;
          if (((Player *)GetApp()->game->level->shop->player)->inventory.has_speedy_hacker == 0) {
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
  result = 0;
  cursor_row = 0;
  this->start_row = 0;
  exit_column = 0;
  leak_ticks = 0;
  is_waiting_to_start = 1;
  leak_frame = 0;
  is_leaking = 0;
  flow_column = 0;
  flash_on = 0;
  tile.is_blink_on = 0;
  layout_column = 0;
  layout_row = 0;
  ((HackingTile *)((int)this + 4632))->SetFilled(0);
  ((HackingTile *)(unsigned char *)((int)this + 4632))->SetShape(7);
  TextFile_Create((TextFile *)list_file);
  if (((TextFile *)list_file)->Open("minigamelevel.txt") != NULL) {
    board_count = ((TextFile *)list_file)->ReadInt();
    for (i = 1; i <= (short)(int)board_count; i++) {
      ((TextFile *)list_file)->ReadString(label, 5);
      ((TextFile *)list_file)->ReadLine((char *)((int)this + 25 * i * 2), 50);
    }
  }
  if (((TextFile *)board_file)->Open((char *)((int)this + 25 * this->board_number * 2)) != NULL) {
    ((TextFile *)board_file)->ReadInt();
    layout_index = 0;
    do {
      layout_value = (int)((TextFile *)board_file)->ReadInt();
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
    ((TextFile *)board_file)->ReadInt();
    piece_column = 0;
    piece_row = 0;
    piece_index = 0;
    do {
      piece = (int)((TextFile *)board_file)->ReadInt();
      switch ((unsigned int)piece) {
      case 1:
        start_column = piece_column;
        this->start_row = piece_row;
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
    entry_position = (int)((TextFile *)board_file)->ReadInt();
    exit_position = (int)((TextFile *)board_file)->ReadInt();
  }
  load_column = 0;
  movable_count = 0;
  do {
    board_file[75] = (int)layout + load_column * 12;
    board_file[74] = (int)pieces + load_column * 12;
    board_file[73] = (int)&((ColumnTiles *)((int)this + 0))[load_column];
    load_row = 0;
    do {
      AEE_GETRAND(&random_value, 1);
      AEE_GETRAND(&scratch, 1);
      piece_source = (short *)(board_file[74] + load_row * 2);
      board_file[72] = (int)piece_source;
      new_tile = (PipeTile *)(board_file[73] + load_row * 80);
      new_piece = (int)new_tile + 1752;
      ((HackingTile *)(unsigned char *)new_piece)->SetShape(*(unsigned short *)piece_source & 255);
      fixed_flag = *(short *)(board_file[75] + load_row * 2) % 14;
      if (fixed_flag != 0) {
        fixed_flag = 1;
      }
      new_tile->is_fixed = fixed_flag;
      new_tile->unknown_6fc = 0;
      new_tile->has_flow = 0;
      new_tile->unknown_704 = 0;
      new_tile->was_filled_down = 0;
      if (start_column == load_column) {
        start_row = this->start_row;
        if (start_row == load_row) {
        endpoint_tile:;
          new_tile->movable_flag = 0;
          goto piece_chosen;
        }
      }
      if (end_column == load_column) {
        end_row = exit_column;
        if (end_row == load_row) {
          goto endpoint_tile;
        }
      }
      new_tile->movable_flag = 1;
    piece_chosen:;
      if (((HackingTile *)(unsigned char *)new_piece)->GetShape() == 11) {
        ((HackingTile *)(unsigned char *)new_piece)->SetShape(7);
        ((HackingTile *)new_piece)->SetFilled(1);
      }
      if (((HackingTile *)(unsigned char *)new_piece)->GetShape() == 9) {
        ((HackingTile *)(unsigned char *)new_piece)->SetShape(7);
        ((HackingTile *)new_piece)->SetFilled(2);
      }
      if (((HackingTile *)(unsigned char *)new_piece)->GetShape() == 10) {
        ((HackingTile *)(unsigned char *)new_piece)->SetShape(6);
        ((HackingTile *)new_piece)->SetFilled(1);
      }
      if (((HackingTile *)(unsigned char *)new_piece)->GetShape() == 8) {
        ((HackingTile *)(unsigned char *)new_piece)->SetShape(6);
        ((HackingTile *)new_piece)->SetFilled(2);
      }
      if (((HackingTile *)(unsigned char *)new_piece)->GetShape() != 12 &&
          ((HackingTile *)(unsigned char *)new_piece)->GetShape() != 13) {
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
  if (((Player *)GetApp()->game->level->shop->player)->inventory.has_alarm_expert != 0 ||
      ((Player *)GetApp()->game->level->shop->player)->inventory.has_focused_hacker != 0) {
    *(unsigned char *)&scratch = (signed char)((*(unsigned char *)&scratch & 1) + 1);
  }
  if (((Player *)GetApp()->game->level->shop->player)->inventory.has_focused_hacker != 0) {
    overload_column = 0;
    overloads_replaced = 0;
    do {
      board_file[71] = (int)&((ColumnTiles *)((int)this + 0))[overload_column];
      overload_row = 0;
      do {
        if (overloads_replaced < *(unsigned char *)&scratch) {
          overload_piece = board_file[71] + overload_row * 80 + 1752;
          if (((HackingTile *)(unsigned char *)overload_piece)->GetShape() == 13) {
            ((HackingTile *)(unsigned char *)overload_piece)->SetShape(*(unsigned char *)&random_value % 7 + 2);
            overloads_replaced = (short)(overloads_replaced + 1);
          }
        }
        overload_row = (short)(overload_row + 1);
      } while (overload_row < 6);
      overload_column = (short)(overload_column + 1);
    } while (overload_column < 6);
  } else if (((Player *)GetApp()->game->level->shop->player)->inventory.has_alarm_expert != 0) {
    alarm_column = 0;
    alarms_replaced = 0;
    do {
      board_file[70] = (int)&((ColumnTiles *)((int)this + 0))[alarm_column];
      alarm_row = 0;
      do {
        if (alarms_replaced < *(unsigned char *)&scratch) {
          alarm_piece = board_file[70] + alarm_row * 80 + 1752;
          if (((HackingTile *)(unsigned char *)alarm_piece)->GetShape() == 12) {
            ((HackingTile *)(unsigned char *)alarm_piece)->SetShape(*(unsigned char *)&random_value % 7 + 2);
            alarms_replaced = (short)(alarms_replaced + 1);
          }
        }
        alarm_row = (short)(alarm_row + 1);
      } while (alarm_row < 6);
      alarm_column = (short)(alarm_column + 1);
    } while (alarm_column < 6);
  }
  next_shuffled = 0;
  Shuffle(shuffled_order, movable_count);
  fill_column = 0;
  do {
    board_file[69] = (int)&((ColumnTiles *)((int)this + 0))[fill_column];
    fill_row = 0;
    do {
      fill_tile = (PipeTile *)(board_file[69] + fill_row * 80);
      fill_piece = (int)fill_tile + 1752;
      if (fill_tile->is_fixed == 0 && ((HackingTile *)(unsigned char *)fill_piece)->GetShape() != 12 &&
          ((HackingTile *)(unsigned char *)fill_piece)->GetShape() != 13) {
        is_movable = fill_tile->movable_flag;
        if (is_movable != 0) {
          ((HackingTile *)(unsigned char *)fill_piece)
              ->SetShape(movable_kinds[*(int *)((int)this + next_shuffled * 4 + 9936)] & 255);
          next_shuffled = (short)(next_shuffled + 1);
          if (((HackingTile *)(unsigned char *)fill_piece)->GetShape() == 11) {
            ((HackingTile *)(unsigned char *)fill_piece)->SetShape(7);
            ((HackingTile *)fill_piece)->SetFilled(1);
            this->speed = (signed char)(this->speed + 1);
          }
          if (((HackingTile *)(unsigned char *)fill_piece)->GetShape() == 9) {
            ((HackingTile *)(unsigned char *)fill_piece)->SetShape(7);
            ((HackingTile *)fill_piece)->SetFilled(2);
            this->speed = (signed char)(this->speed - 1);
          }
          if (((HackingTile *)(unsigned char *)fill_piece)->GetShape() == 10) {
            ((HackingTile *)(unsigned char *)fill_piece)->SetShape(6);
            ((HackingTile *)fill_piece)->SetFilled(1);
            this->speed = (signed char)(this->speed + 1);
          }
          if (((HackingTile *)(unsigned char *)fill_piece)->GetShape() == 8) {
            ((HackingTile *)(unsigned char *)fill_piece)->SetShape(6);
            ((HackingTile *)fill_piece)->SetFilled(2);
            this->speed = (signed char)(this->speed - 1);
          }
        }
      }
      fill_row = (short)(fill_row + 1);
    } while (fill_row < 6);
    fill_column = (short)(fill_column + 1);
  } while (fill_column < 6);
  PlaceEndpoints();
  Sprite_SetPosition(cursor_sprite, 0x250000, 0x2a0000);
  cursor_column = 0;
  cursor_row = 0;
  scratch = 0x170000;
  tile.held_tile_sprite->SetSize(0, 0, 0x1b0000, scratch);
  scratch = 0x190000;
  tile.held_tile_sprite->SetTextureRect(0, 0, 0x190000, scratch);
  Sprite_SetPosition(tile.held_tile_sprite, 0x340000, 0xa70000);
  tile.held_tile_sprite->is_blended = 1;
  tile.held_tile_sprite->blend_mode = 1;
  scratch = 0x170000;
  tile.held_flow_sprite->SetSize(0, 0, 0x1b0000, scratch);
  scratch = 0x320000;
  tile.held_flow_sprite->SetTextureRect(0, 0x190000, 0x190000, scratch);
  Sprite_SetPosition(tile.held_flow_sprite, 0x340000, 0xa70000);
  tile.held_flow_sprite->is_blended = 1;
  tile.held_flow_sprite->blend_mode = 1;
  random_value = 0;
  do {
    tile_y = 23 * random_value;
    board_file[68] = (int)&((ColumnTiles *)((int)this + 0))[random_value];
    draw_row = 0;
    do {
      draw_tile = (PipeTile *)(board_file[68] + draw_row * 80);
      tile_flag = (int *)((int)draw_tile + 1828);
      *tile_flag = 0;
      draw_tile->unknown_710 = 60;
      draw_tile->unknown_720 = 2;
      draw_piece = (int)draw_tile + 1752;
      draw_tile->unknown_714 = 0;
      switch (((HackingTile *)(unsigned char *)draw_piece)->GetShape() - 2) {
      default:
        break;
      case 5:
        scratch = 0x170000;
        draw_tile->sprite_2->SetSize(0, 0, 0x1b0000, scratch);
        GridCell_SetPosition((Cell *)draw_piece, (short)(27 * draw_row), (short)tile_y);
        draw_tile->sprite_2->is_blended = 1;
        draw_tile->sprite_2->blend_mode = 1;
        scratch = 0x170000;
        draw_tile->flow_sprite->SetSize(0, 0, 0x1b0000, scratch);
        draw_tile->flow_sprite->is_blended = 1;
        draw_tile->flow_sprite->blend_mode = 1;
        scratch = 0x170000;
        draw_tile->cover_sprite->SetSize(0, 0, 0x1b0000, scratch);
        scratch = 8192000;
        draw_tile->cover_sprite->SetTextureRect(0, 0x640000, 0x190000, scratch);
        draw_tile->cover_sprite->is_blended = 1;
        draw_tile->cover_sprite->blend_mode = 1;
        scratch = 0x170000;
        draw_tile->tile_sprite->SetSize(0, 0, 0x1b0000, scratch);
        scratch = 0x9b0000;
        draw_tile->tile_sprite->SetTextureRect(0x190000, 0x960000, 0x320000, scratch);
        draw_tile->tile_sprite->is_blended = 1;
        draw_tile->tile_sprite->blend_mode = 1;
        tile.is_blink_on = 1;
        break;
      case 0:
      case 1:
      case 2:
      case 3:
      case 4:
        scratch = 0x170000;
        draw_tile->sprite_2->SetSize(0, 0, 0x1b0000, scratch);
        draw_tile->sprite_2->is_blended = 1;
        draw_tile->sprite_2->blend_mode = 1;
        GridCell_SetPosition((Cell *)draw_piece, (short)(27 * draw_row), (short)tile_y);
        scratch = 0x170000;
        draw_tile->flow_sprite->SetSize(0, 0, 0x1b0000, scratch);
        draw_tile->flow_sprite->is_blended = 1;
        draw_tile->flow_sprite->blend_mode = 1;
        scratch = 0x170000;
        draw_tile->cover_sprite->SetSize(0, 0, 0x1b0000, scratch);
        scratch = 8192000;
        draw_tile->cover_sprite->SetTextureRect(0, 0x640000, 0x190000, scratch);
        draw_tile->cover_sprite->is_blended = 1;
        draw_tile->cover_sprite->blend_mode = 1;
        scratch = 0x170000;
        draw_tile->tile_sprite->SetSize(0, 0, 0x1b0000, scratch);
        draw_tile->tile_sprite->is_blended = 1;
        draw_tile->tile_sprite->blend_mode = 1;
        tile.is_blink_on = 1;
        break;
      case 10:
        scratch = 0x170000;
        draw_tile->sprite_2->SetSize(0, 0, 0x1b0000, scratch);
        draw_tile->sprite_2->is_blended = 1;
        draw_tile->sprite_2->blend_mode = 1;
        scratch = 8192000;
        end_sprite = draw_tile->sprite_2;
        left = 0x320000;
        top = 0x640000;
        right = 0x4b0000;
      draw_end_tile:;
        end_sprite->SetTextureRect(left, top, right, scratch);
        GridCell_SetPosition((Cell *)draw_piece, (short)(27 * draw_row), (short)tile_y);
        scratch = 0x170000;
        draw_tile->cover_sprite->SetSize(0, 0, 0x1b0000, scratch);
        scratch = 8192000;
        draw_tile->cover_sprite->SetTextureRect(0, 0x640000, 0x190000, scratch);
        draw_tile->cover_sprite->is_blended = 1;
        draw_tile->cover_sprite->blend_mode = 1;
        draw_tile->unknown_704 = 1;
        this->speed = (signed char)(this->speed + 1);
        break;
      case 11:
        scratch = 0x170000;
        draw_tile->sprite_2->SetSize(0, 0, 0x1b0000, scratch);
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
  speed_bar_width = (signed char)((unsigned int)(124 * this->speed) / 40);
  ((TextFile *)list_file)->Destroy(0);
  ((TextFile *)board_file)->Destroy(0);
}

void HackingGame::StartFlow(int offset) {
  if (entry_position < 6) {
    entry_side = 0;
    switch (((HackingTile *)(unsigned char *)((int)this + start_column * 480 + start_row * 80 + 1752))->GetShape() -
            2) {
    default:
      break;
    case 0:
    case 3:
      AT(int, *(int *)((int)this + start_column * 480 + start_row * 80 + 1784), 224) = (int)quad_2->texture;
      flow_direction = 1;
    case 4:
      break;
    case 1:
      flow_direction = 2;
      break;
    case 2:
      flow_direction = 3;
      break;
    case 5:
      flow_direction = 1;
      break;
    }
  } else if (entry_position < 12) {
    entry_side = 1;
    switch (((HackingTile *)(unsigned char *)((int)this + start_column * 480 + start_row * 80 + 1752))->GetShape() -
            2) {
    default:;
    case 3:
    case 5:
      break;
    case 4:
      flow_direction = 2;
      break;
    case 0:
    case 2:
      flow_direction = 0;
      break;
    case 1:
      flow_direction = 1;
      break;
    }
  } else if (entry_position < 18) {
    entry_side = 2;
    switch (((HackingTile *)(unsigned char *)((int)this + start_column * 480 + start_row * 80 + 1752))->GetShape() -
            2) {
    default:;
    case 4:
      break;
    case 2:
      AT(int, *(int *)((int)this + start_column * 480 + start_row * 80 + 1784), 224) = (int)quad_2->texture;
      flow_direction = 0;
      break;
    case 0:
      flow_direction = 2;
      break;
    case 1:
    case 5:
      flow_direction = 0;
      break;
    case 3:
      flow_direction = 3;
      break;
    }
  } else {
    if (entry_position >= 24) {
      return;
    }
    entry_side = 3;
    switch (((HackingTile *)(unsigned char *)((int)this + start_column * 480 + start_row * 80 + 1752))->GetShape() -
            2) {
    default:
      break;
    case 1:
      flow_direction = 0;
      break;
    case 3:
    case 4:
      flow_direction = 3;
      break;
    case 0:
    case 2:
      flow_direction = 1;
      break;
    }
  }
}

Vec3 *HackingGame::SwapTile() {
  int next_shape;
  int next_variant;
  int cursor_shape;
  int cursor_variant;
  Sprite *sprite;
  Sprite *first_sprite;
  Sprite *second_sprite;
  int left;
  int top;
  int right;
  int bottom;

  next_shape = ((HackingTile *)(unsigned char *)&tile)->GetShape();
  next_variant = tile.GetVariant();
  cursor_shape =
      ((HackingTile *)(unsigned char *)((int)this + cursor_row * 480 + cursor_column * 80 + 1752))->GetShape();
  cursor_variant = ((HackingTile *)((int)this + cursor_row * 480 + cursor_column * 80 + 1752))->GetVariant();
  ((HackingTile *)(unsigned char *)((int)this + cursor_row * 480 + cursor_column * 80 + 1752))->SetShape(next_shape);
  ((HackingTile *)((int)this + cursor_row * 480 + cursor_column * 80 + 1752))->SetFilled(next_variant);
  tile.SetFilled(cursor_variant);
  ((HackingTile *)(unsigned char *)&tile)->SetShape(cursor_shape);
  switch (((HackingTile *)(unsigned char *)&tile)->GetShape() - 2) {
  default:
    break;
  case 5:
    if (tile.GetVariant() == 1) {
      tile.held_flow_sprite->SetTextureRect(0x960000, 0x190000, 0xaf0000, 0x320000);
      sprite = tile.held_tile_sprite;
      left = 0x960000;
      top = 0;
      right = 0xaf0000;
      bottom = 0x190000;
    } else {
      first_sprite = tile.held_tile_sprite;
      if (tile.GetVariant() == 2) {
        first_sprite->SetTextureRect(0xe10000, 0, 0xfa0000, 0x190000);
        sprite = tile.held_flow_sprite;
        left = 0xe10000;
        top = 0x190000;
        right = 0xfa0000;
      } else {
        first_sprite->SetTextureRect(0, 0, 0x190000, 0x190000);
        sprite = tile.held_flow_sprite;
        left = 0;
        top = 0x190000;
        right = 0x190000;
      }
      bottom = 0x320000;
    }
    sprite->SetTextureRect(left, top, right, bottom);
    break;
  case 4:
    if (tile.GetVariant() == 1) {
      tile.held_tile_sprite->SetTextureRect(0xaf0000, 0, 0xc80000, 0x190000);
      sprite = tile.held_flow_sprite;
      left = 0xaf0000;
      top = 0x190000;
      right = 0xc80000;
    } else {
      second_sprite = tile.held_tile_sprite;
      if (tile.GetVariant() == 2) {
        second_sprite->SetTextureRect(0xc80000, 0, 0xe10000, 0x190000);
        sprite = tile.held_flow_sprite;
        left = 0xc80000;
        top = 0x190000;
        right = 0xe10000;
      } else {
        second_sprite->SetTextureRect(0x190000, 0, 0x320000, 0x190000);
        sprite = tile.held_flow_sprite;
        left = 0x190000;
        top = 0x190000;
        right = 0x320000;
      }
    }
    bottom = 0x320000;
    sprite->SetTextureRect(left, top, right, bottom);
    break;
  case 3:
    tile.held_tile_sprite->SetTextureRect(0x320000, 0, 0x4b0000, 0x190000);
    sprite = tile.held_flow_sprite;
    left = 0x320000;
    top = 0x190000;
    right = 0x4b0000;
    bottom = 0x320000;
    sprite->SetTextureRect(left, top, right, bottom);
    break;
  case 2:
    tile.held_tile_sprite->SetTextureRect(0x4b0000, 0, 0x640000, 0x190000);
    sprite = tile.held_flow_sprite;
    left = 0x4b0000;
    top = 0x190000;
    right = 0x640000;
    bottom = 0x320000;
    sprite->SetTextureRect(left, top, right, bottom);
    break;
  case 0:
    tile.held_tile_sprite->SetTextureRect(0x640000, 0, 8192000, 0x190000);
    sprite = tile.held_flow_sprite;
    left = 0x640000;
    top = 0x190000;
    right = 8192000;
    bottom = 0x320000;
    sprite->SetTextureRect(left, top, right, bottom);
    break;
  case 1:
    tile.held_tile_sprite->SetTextureRect(8192000, 0, 0x960000, 0x190000);
    sprite = tile.held_flow_sprite;
    left = 8192000;
    top = 0x190000;
    right = 0x960000;
    bottom = 0x320000;
    sprite->SetTextureRect(left, top, right, bottom);
    break;
  }
  Sprite_SetPosition(tile.held_tile_sprite, 0x340000, 0xa70000);
  return Sprite_SetPosition(tile.held_flow_sprite, 0x340000, 0xa70000);
}

HackingGame *HackingGame::TickStartDelay(int unused) {
  unsigned short ticks;

  ticks = leak_ticks;
  leak_ticks = ticks + 1;
  if ((short)(ticks + 1) > 60) {
    leak_ticks = 0;
    is_waiting_to_start = 0;
    return (HackingGame *)((int)this + 4096);
  }
  return this;
}

// Runs the pipe puzzle for hacking: the opening menu, moving and swapping tiles, the flowing liquid and the win or lose
// result.
int HackingGame::Update(int unused) {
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
  Entity *cancelled_device;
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
  Entity *won_device;
  AnyData *text_y;
  TextDrawer *text;
  char *message;
  unsigned char reward_health;
  unsigned char reward_eve;
  Entity *lost_device;
  App *app14;
  App *app15;
  Entity *quit_device;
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
  Sprite *tile_sprite;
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

  helpers = (BrewHelpers *)GET_HELPER();
  if (is_showing_tutorial != 0) {
    app = helpers->GetAppInstance();
    if (app->game->input->IsKeyDown(KEY_SELECT) != 0) {
      GetApp()->game->QueueKeyRelease(KEY_SELECT);
      tutorial_page = (signed char)(tutorial_page + 1);
    }
    if (tutorial_page > 2) {
      GetApp()->game->level->unknown_1f4 = 0;
      is_showing_tutorial = 0;
    }
  check_quit:;
    app33 = GetApp();
    if (app33->game->input->IsKeyDown(KEY_CLEAR) != 0) {
      GetApp()->game->level->ChangeState(10, 10);
      app34 = GetApp();
      app34->game->input->ClearAllKeys();
    }
  } else {
    if (is_menu_open != 0) {
      app2 = helpers->GetAppInstance();
      if (app2->game->input->IsKeyDown(KEY_SELECT) != 0) {
        GetApp()->game->QueueKeyRelease(KEY_SELECT);
        switch ((unsigned int)menu_choice) {
        case 3:
          if (((Player *)GetApp()->game->level->shop->player)->inventory.bonus_item_count > 0) {
            app3 = GetApp();
            ((Player *)app3->game->level->shop->player)->inventory.bonus_item_count =
                *(unsigned short *)&((Player *)app3->game->level->shop->player)->inventory.bonus_item_count - 1;
            is_menu_open = 0;
            result = 1;
          }
          tool_volume = GetApp()->game->level->values->dialog_rumble;
          GetApp()->game->SetStateFlag(tool_volume);
          break;
        case 0:
          if (GetApp()->game->level_number == 2 && GetApp()->game->level->unknown_1f4 == 1 &&
              GetApp()->game->level->level_view == 0) {
            is_showing_tutorial = 1;
          }
          app6 = GetApp();
          app6->game->sound->Play(23);
          is_menu_open = 0;
          break;
        case 1:
          cancel_volume = GetApp()->game->level->values->dialog_rumble;
          GetApp()->game->SetStateFlag(cancel_volume);
          GetApp()->game->level->ChangeState(35, 1);
          cancel_volume_again = GetApp()->game->level->values->dialog_rumble;
          GetApp()->game->SetStateFlag(cancel_volume_again);
          cancelled_device = device;
          if (cancelled_device->type == 4 || cancelled_device->type == 5 || cancelled_device->type == 6) {
            AT(unsigned char, cancelled_device, 329) = 0;
          } else if (cancelled_device->type == 23) {
            AT(unsigned char, cancelled_device, 674) = 0;
          }
          break;
        case 2:
          helpers2 = (BrewHelpers *)GET_HELPER();
          if (can_buy_out != 0) {
            app4 = helpers2->GetAppInstance();
          buy_out:;
            Inventory_SpendDollars((Inventory *)&app4->game->level->player->inventory, buyout_cost);
            is_menu_open = 0;
            result = 1;
          } else if (((Player *)helpers2->GetAppInstance()->game->level->shop->player)->inventory.bonus_item_count >
                     0) {
            app5 = GetApp();
            ((Player *)app5->game->level->shop->player)->inventory.bonus_item_count =
                *(unsigned short *)&((Player *)app5->game->level->shop->player)->inventory.bonus_item_count - 1;
            is_menu_open = 0;
            result = 1;
          } else {
            if (can_buy_out != 0 && ((Player *)GetApp()->game->level->shop->player)->inventory.bonus_item_count > 0) {
              app4 = GetApp();
              goto buy_out;
            }
            refused_volume = GetApp()->game->level->values->dialog_rumble;
            GetApp()->game->SetStateFlag(refused_volume);
            GetApp()->game->level->ChangeState(35, 1);
          }
          break;
        }
      }
      app7 = GetApp();
      if (app7->game->input->IsKeyDown(KEY_LEFT) != 0) {
        if (menu_choice == 0) {
          menu_choice = 1;
        } else if (menu_choice == 1) {
          menu_choice = 0;
        } else if (menu_choice == 2) {
          if (option_count == 4) {
            menu_choice = 3;
          }
        } else if (menu_choice == 3 && can_buy_out != 0) {
          menu_choice = 2;
        }
        GetApp()->game->QueueKeyRelease(KEY_LEFT);
      }
      app8 = GetApp();
      if (app8->game->input->IsKeyDown(KEY_RIGHT) != 0) {
        if (menu_choice == 0) {
          menu_choice = 1;
        } else if (menu_choice == 1) {
          menu_choice = 0;
        } else if (menu_choice == 2 &&
                   ((Player *)GetApp()->game->level->shop->player)->inventory.bonus_item_count > 0) {
          menu_choice = 3;
        } else if (menu_choice == 3 && can_buy_out != 0) {
          menu_choice = 2;
        }
        GetApp()->game->QueueKeyRelease(KEY_RIGHT);
      }
      app9 = GetApp();
      if (app9->game->input->IsKeyDown(KEY_UP) != 0) {
        if (menu_choice == 0) {
          if (can_buy_out != 0) {
            menu_choice = 2;
          }
        } else if (menu_choice == 2) {
          menu_choice = 0;
        } else if (menu_choice == 1 &&
                   ((Player *)GetApp()->game->level->shop->player)->inventory.bonus_item_count > 0) {
          menu_choice = 3;
        } else if (menu_choice == 3) {
          menu_choice = 1;
        }
        GetApp()->game->QueueKeyRelease(KEY_UP);
      }
      app10 = GetApp();
      if (app10->game->input->IsKeyDown(KEY_DOWN) != 0) {
        if (menu_choice == 0) {
          if (can_buy_out != 0) {
            menu_choice = 2;
          }
        } else if (menu_choice == 2) {
          menu_choice = 0;
        } else if (menu_choice == 1 &&
                   ((Player *)GetApp()->game->level->shop->player)->inventory.bonus_item_count > 0) {
          menu_choice = 3;
        } else if (menu_choice == 3) {
          menu_choice = 1;
        }
        GetApp()->game->QueueKeyRelease(KEY_DOWN);
      }
      goto check_quit;
    }
    if (result_stage != 0) {
      app11 = helpers->GetAppInstance();
      if (app11->game->input->IsKeyDown(KEY_SELECT) != 0) {
        GetApp()->game->QueueKeyRelease(KEY_SELECT);
        if (result_stage == 1) {
          GetApp()->game->level->ChangeState(35, 1);
          success_volume = GetApp()->game->level->values->dialog_rumble;
          GetApp()->game->SetStateFlag(success_volume);
          switch (device->type) {
          case 25:
            AT(int, device, 656) = 1;
            STRCPY(((char *)((int)device + 804)), "Search (0)");
            break;
          case 23:
            vending_volume = GetApp()->game->level->values->dialog_rumble;
            GetApp()->game->SetStateFlag(vending_volume);
            GetApp()->game->level->ChangeState(7, 1);
            GetApp()->game->level->shop->Open(device);
            app12 = GetApp();
            app12->game->sound->Play(6);
            break;
          }
        } else if (result_stage == 2) {
          if (is_alarm_triggered != 0) {
            bot = GetApp()->game->FindEntityByName("MiniGame_Bot");
            if (bot != NULL) {
              ((SecurityBot *)bot)->ActivateOnce();
            }
          }
          GetApp()->game->level->ChangeState(35, 1);
          failure_volume = GetApp()->game->level->values->dialog_rumble;
          GetApp()->game->SetStateFlag(failure_volume);
          if (GetApp()->game->level->player->inventory.health < 10) {
            GetApp()->game->level->player->inventory.health = 10;
            GetApp()->game->level->player->is_dead = 0;
          }
          if (GetApp()->game->level->player->inventory.health <= 20 &&
              GetApp()->game->level->player->inventory.medkit_count <= 0) {
            GetApp()->game->level->tutorial->Show(60, 6);
          }
        }
      }
      goto check_quit;
    }
    if (result == 1) {
      app13 = helpers->GetAppInstance();
      app13->game->sound->Play(76);
      won_device = device;
      switch (won_device->type) {
      case 23:
        AT(unsigned char, won_device, 674) = 2;
        text_y = (AnyData *)((result_panel->width >> 16) - 100);
        text = GetApp()->game->text;
        message = "RESULT OF SUCCESSFUL HACK: More items available, and all prices reduced.";
        text->WrapText(message, (unsigned int)text_y);
        break;
      case 6:
        AT(unsigned char, won_device, 329) = 2;
        text_y = (AnyData *)((result_panel->width >> 16) - 70);
        text = GetApp()->game->text;
        message = "Hacked Turrets  are friendly and will attack your enemies.";
        text->WrapText(message, (unsigned int)text_y);
        break;
      case 4:
        AT(unsigned char, won_device, 329) = 2;
        text_y = (AnyData *)((result_panel->width >> 16) - 70);
        text = GetApp()->game->text;
        message = "Hacked Security Bots are friendly and will attack your enemies.";
        text->WrapText(message, (unsigned int)text_y);
        break;
      case 5:
        AT(unsigned char, won_device, 329) = 2;
        text_y = (AnyData *)((result_panel->width >> 16) - 70);
        text = GetApp()->game->text;
        message = "Hacked Cameras work for you, spotting enemies and sending a Security Bot after them.";
        text->WrapText(message, (unsigned int)text_y);
        break;
      }
      if (((Player *)GetApp()->game->level->shop->player)->inventory.has_hackers_delight != 0) {
        reward_health = GetApp()->game->level->values->unknown_da;
        (&GetApp()->game->level->player->inventory)->ChangeHealth(reward_health, 0);
        reward_eve = GetApp()->game->level->values->unknown_db;
        (&GetApp()->game->level->player->inventory)->AddEve(reward_eve);
      }
      result_stage = 1;
      goto check_quit;
    }
    if (result == 2) {
      lost_device = device;
      if (lost_device->type == 4 || lost_device->type == 5 || lost_device->type == 6) {
        AT(unsigned char, lost_device, 329) = 3;
      } else if (lost_device->type == 23) {
        AT(unsigned char, lost_device, 674) = 3;
      }
      if (GetApp()->game->level->player->inventory.health > 10) {
        (&GetApp()->game->level->player->inventory)->ChangeHealth(-30, 0);
        if (GetApp()->game->level->player->inventory.health < 10) {
          GetApp()->game->level->player->inventory.health = 10;
          GetApp()->game->level->player->is_dead = 0;
        }
        app14 = GetApp();
        app14->game->sound->Play(54);
      }
      result_stage = 2;
      goto check_quit;
    }
    if (result == 0) {
      if (is_waiting_to_start != 0) {
        TickStartDelay(result);
      }
      app15 = GetApp();
      if (app15->game->input->IsKeyDown(KEY_CLEAR) != 0) {
        result_stage = 2;
        GetApp()->game->QueueKeyRelease(KEY_CLEAR);
        quit_device = device;
        if (quit_device->type == 4 || quit_device->type == 5 || quit_device->type == 6) {
          AT(unsigned char, quit_device, 329) = 3;
        } else if (quit_device->type == 23) {
          AT(unsigned char, quit_device, 674) = 3;
        }
        if (GetApp()->game->level->player->inventory.health > 10) {
          (&GetApp()->game->level->player->inventory)->ChangeHealth(-30, 0);
          if (GetApp()->game->level->player->inventory.health < 10) {
            GetApp()->game->level->player->inventory.health = 10;
            GetApp()->game->level->player->is_dead = 0;
          }
          app16 = GetApp();
          app16->game->sound->Play(54);
        }
        result = 2;
        app17 = GetApp();
        app17->game->input->ClearAllKeys();
      }
      if (column_tiles[3].reserved_0[93] == 0) {
        AEE_GETTIMEMS();
        app18 = GetApp();
        app18->game->input->GetLastKey();
        app19 = GetApp();
        app19->game->input->IsKeyDown(KEY_6);
        app20 = GetApp();
        if (app20->game->input->IsAnyKeyDown(KEY_8) == 0) {
          app21 = GetApp();
          if (app21->game->input->IsAnyKeyDown(KEY_4) == 0) {
            app22 = GetApp();
            if (app22->game->input->IsAnyKeyDown(KEY_6) == 0) {
              app23 = GetApp();
              if (app23->game->input->IsAnyKeyDown(KEY_2) == 0) {
                goto read_keys;
              }
            }
          }
        }
        last_move_time = 0;
        left_repeating = 0;
        right_repeating = 0;
        up_repeating = 0;
        down_repeating = 0;
        can_repeat = 0;
      read_keys:;
        app24 = GetApp();
        if (app24->game->input->IsKeyDown(KEY_5) != 0) {
          has_moved = 1;
          left_repeating = 0;
          up_repeating = 0;
          down_repeating = 0;
          right_repeating = 0;
          can_repeat = 0;
          GetApp()->game->QueueKeyRelease(KEY_5);
          cursor_tile = (PipeTile *)((int)this + cursor_row * 480 + cursor_column * 80);
          if (cursor_tile->is_fixed == 0) {
            app25 = GetApp();
            app25->game->sound->Play(20);
            *(int *)((int)this + cursor_row * 480 + cursor_column * 80 + 1768) = 1;
            UpdateHelpText();
          } else if (cursor_tile->unknown_704 == 0) {
            app26 = GetApp();
            app26->game->sound->Play(21);
            SwapTile();
            UpdateHelpText();
          }
        }
        app27 = GetApp();
        if (app27->game->input->IsKeyDown(KEY_8) != 0) {
          has_moved = 1;
          left_repeating = 0;
          right_repeating = 0;
          up_repeating = 0;
          if ((unsigned int)(AEE_GETTIMEMS() - last_move_time) > 750 && can_repeat != 0) {
            can_repeat = 0;
            down_repeating = 1;
            last_move_time = AEE_GETTIMEMS();
          }
          if (down_repeating != 0) {
            AEE_GETTIMEMS();
          }
          last_move_time = AEE_GETTIMEMS();
          if (can_repeat == 0) {
            down_held = down_repeating;
            if (down_held == 0) {
              can_repeat = 1;
            }
          }
          if (cursor_row < 5) {
            cursor_row++;
            Sprite_GetPosition(&position, cursor_sprite);
            ((Vec3 *)&scratch)->Copy2((Vec3 *)&position);
            Sprite_SetPosition(cursor_sprite, (int)scratch.camera_node, (int)&scratch.unknown_4[1572864]);
            UpdateHelpText();
          }
          GetApp()->game->QueueKeyRelease(KEY_8);
        }
        app28 = GetApp();
        if (app28->game->input->IsKeyDown(KEY_4) != 0) {
          has_moved = 1;
          right_repeating = 0;
          up_repeating = 0;
          down_repeating = 0;
          if ((unsigned int)(AEE_GETTIMEMS() - last_move_time) > 750 && can_repeat != 0) {
            can_repeat = 0;
            left_repeating = 1;
            last_move_time = AEE_GETTIMEMS();
          }
          if (left_repeating != 0) {
            AEE_GETTIMEMS();
          }
          last_move_time = AEE_GETTIMEMS();
          if (can_repeat == 0) {
            left_held = left_repeating;
            if (left_held == 0) {
              can_repeat = 1;
            }
          }
          if (cursor_column > 0) {
            cursor_column--;
            Sprite_GetPosition(&position, cursor_sprite);
            ((Vec3 *)&scratch)->Copy2((Vec3 *)&position);
            Sprite_SetPosition(cursor_sprite, (int)scratch.camera_node - 0x1c0000, (int)scratch.unknown_4);
          }
          UpdateHelpText();
          GetApp()->game->QueueKeyRelease(KEY_4);
        }
        app29 = GetApp();
        if (app29->game->input->IsKeyDown(KEY_6) != 0) {
          has_moved = 1;
          left_repeating = 0;
          up_repeating = 0;
          down_repeating = 0;
          if ((unsigned int)(AEE_GETTIMEMS() - last_move_time) > 750 && can_repeat != 0) {
            can_repeat = 0;
            right_repeating = 1;
            last_move_time = AEE_GETTIMEMS();
          }
          if (right_repeating != 0) {
            AEE_GETTIMEMS();
          }
          last_move_time = AEE_GETTIMEMS();
          if (can_repeat == 0) {
            right_held = right_repeating;
            if (right_held == 0) {
              can_repeat = 1;
            }
          }
          if (cursor_column < 5) {
            cursor_column++;
            Sprite_GetPosition(&position, cursor_sprite);
            ((Vec3 *)&scratch)->Copy2((Vec3 *)&position);
            Sprite_SetPosition(cursor_sprite, (int)((char *)((int)scratch.camera_node + 1835008)),
                               (int)scratch.unknown_4);
          }
          UpdateHelpText();
          GetApp()->game->QueueKeyRelease(KEY_6);
        }
        app30 = GetApp();
        if (app30->game->input->IsKeyDown(KEY_2) != 0) {
          has_moved = 1;
          left_repeating = 0;
          right_repeating = 0;
          down_repeating = 0;
          if ((unsigned int)(AEE_GETTIMEMS() - last_move_time) > 750 && can_repeat != 0) {
            can_repeat = 0;
            up_repeating = 1;
            last_move_time = AEE_GETTIMEMS();
          }
          if (up_repeating != 0) {
            AEE_GETTIMEMS();
          }
          last_move_time = AEE_GETTIMEMS();
          if (can_repeat == 0) {
            up_held = up_repeating;
            if (up_held == 0) {
              can_repeat = 1;
            }
          }
          if (cursor_row > 0) {
            cursor_row--;
            Sprite_GetPosition(&position, cursor_sprite);
            ((Vec3 *)&scratch)->Copy2((Vec3 *)&position);
            Sprite_SetPosition(cursor_sprite, (int)scratch.camera_node, (int)scratch.unknown_4 - 0x180000);
          }
          UpdateHelpText();
          GetApp()->game->QueueKeyRelease(KEY_2);
        }
      }
      if (is_leaking != 0) {
        if (AnimateLeak() != 0) {
          result = 2;
        }
        PipeTile_GetPosition(&position, (int)this + flow_row * 480 + flow_column * 80 + 1752);
        ((Vec3 *)&scratch)->Copy2((Vec3 *)&position);
        Sprite_SetPosition(flash_sprite, (int)scratch.camera_node * 0x10000 + 0x250000,
                           (int)scratch.unknown_4 * 0x10000 + 0x2a0000);
      }
      row = 0;
      do {
        scratch.tiles = &((Tiles *)((int)this + 0))[row];
        column = 0;
        do {
          app31 = GetApp();
          if (app31->game->input->IsKeyDown(KEY_SELECT) != 0) {
            GetApp()->game->QueueKeyRelease(KEY_SELECT);
            app32 = GetApp();
            app32->game->sound->Play(22);
            this->tile.unknown_3c = 1;
            *(int *)((int)scratch.tiles + column * 80 + 1812) = 1;
            if (is_waiting_to_start != 0) {
              is_waiting_to_start = 0;
              leak_ticks = 0;
            }
          fill_tile:;
            tile = (PipeTile *)((int)scratch.tiles + column * 80);
            tile_pointer = (int)tile + 1752;
            switch (((HackingTile *)(unsigned char *)tile_pointer)->GetShape() - 2) {
            default:
              goto next_tile;
            case 5:
              if (tile->has_flow != 0 && is_leaking == 0) {
                PipeTile_GetPosition(&position, tile_pointer);
                ((Vec3 *)&scratch)->Copy2((Vec3 *)&position);
                tile->tile_sprite->texture = quad->texture;
                if (((Function)PipeTile_FillStraightDown)(tile_pointer, flow_direction) != 0 && tile->has_flow == 1) {
                  was_filled_down = tile->was_filled_down;
                  if (was_filled_down == 0) {
                    if (HasReachedExit() != 0) {
                      is_leaking = 0;
                      has_reached_exit = 1;
                      result = 1;
                      tile->was_filled_down = 1;
                    }
                    if (flow_direction == 1) {
                      next_direction = 2;
                      if (flow_row < 5) {
                        next_row = (short)(flow_row + 1);
                        flow_row = next_row;
                      } else {
                        is_leaking = 1;
                      }
                    } else {
                      next_direction = 0;
                      if (flow_row > 0) {
                        next_row = (short)(flow_row - 1);
                        flow_row = next_row;
                      } else {
                        is_leaking = 1;
                      }
                    }
                    if (EnterNextTile() == 0) {
                      is_leaking = 1;
                      ((HackingTile *)(unsigned char *)((int)this + flow_row * 480 + flow_column * 80 + 1752))
                          ->GetShape();
                    }
                    tile->was_filled_down = 1;
                  }
                }
                if (flow_direction == 0) {
                  sprite_y = (char *)((20 - tile->unknown_6fc + ((int)scratch.unknown_4 + row)) * 0x10000 + 0x2a0000);
                  tile_sprite = tile->tile_sprite;
                } else {
                place_sprite:;
                  tile_sprite = tile->tile_sprite;
                  sprite_y = (char *)((int)&scratch.unknown_4[row] * 0x10000 + 0x2a0000);
                }
                sprite_x = (CameraNode *)(((int)scratch.camera_node + column) * 0x10000 + 0x250000);
                Sprite_SetPosition(tile_sprite, (int)sprite_x, (int)sprite_y);
              }
              goto next_tile;
            case 4:
              if (tile->has_flow != 0 && is_leaking == 0) {
                PipeTile_GetPosition(&position, tile_pointer);
                ((Vec3 *)&scratch)->Copy2((Vec3 *)&position);
                tile->tile_sprite->texture = quad->texture;
                if (PipeTile_FillStraightAcross((PipeTile *)tile_pointer, flow_direction) != 0 && tile->has_flow == 1) {
                  was_filled_across = tile->was_filled_down;
                  if (was_filled_across == 0) {
                    if (HasReachedExit() != 0) {
                      is_leaking = 0;
                      has_reached_exit = 1;
                      result = 1;
                      tile->was_filled_down = 1;
                    }
                    if (flow_direction == 2) {
                      next_direction = 3;
                      if (flow_column > 0) {
                        next_column = (short)(flow_column - 1);
                        flow_column = next_column;
                      } else {
                        is_leaking = 1;
                      }
                    } else {
                      next_direction = 1;
                      if (flow_column < 5) {
                        next_column = (short)(flow_column + 1);
                        flow_column = next_column;
                      } else {
                        is_leaking = 1;
                      }
                    }
                    if (EnterNextTile() == 0) {
                      is_leaking = 1;
                      ((HackingTile *)(unsigned char *)((int)this + flow_row * 480 + flow_column * 80 + 1752))
                          ->GetShape();
                    }
                    tile->was_filled_down = 1;
                  }
                }
                if (flow_direction == 2) {
                  sprite_x = (CameraNode *)((20 - tile->unknown_6fc + ((int)scratch.camera_node + column)) * 0x10000 +
                                            0x250000);
                  tile_sprite = tile->tile_sprite;
                  sprite_y = (char *)((int)&scratch.unknown_4[row] * 0x10000 + 0x2a0000);
                  Sprite_SetPosition(tile_sprite, (int)sprite_x, (int)sprite_y);
                } else {
                  goto place_sprite;
                }
              }
              goto next_tile;
            case 3:
              if (tile->has_flow != 0 && is_leaking == 0) {
                PipeTile_GetPosition(&position, tile_pointer);
                ((Vec3 *)&scratch)->Copy2((Vec3 *)&position);
                if (((Function)PipeTile_FillBendC)(tile_pointer, flow_direction) != 0 && tile->has_flow == 1) {
                  was_filled_bend_c = tile->was_filled_down;
                  if (was_filled_bend_c == 0) {
                    if (HasReachedExit() != 0) {
                      is_leaking = 0;
                      has_reached_exit = 1;
                      result = 1;
                      tile->was_filled_down = 1;
                    }
                    if (flow_direction == 1) {
                      next_direction = 3;
                      if (flow_column > 0) {
                        flow_column--;
                      } else {
                        is_leaking = 1;
                      }
                    } else {
                      next_direction = 0;
                      if (flow_row > 0) {
                        flow_row--;
                      } else {
                        is_leaking = 1;
                      }
                    }
                    if (EnterNextTile() == 0) {
                      is_leaking = 1;
                      ((HackingTile *)(unsigned char *)((int)this + flow_row * 480 + flow_column * 80 + 1752))
                          ->GetShape();
                    }
                  mark_filled:;
                    tile->was_filled_down = 1;
                  }
                }
                goto place_sprite;
              }
              goto next_tile;
            case 2:
              if (tile->has_flow != 0 && is_leaking == 0) {
                PipeTile_GetPosition(&position, tile_pointer);
                ((Vec3 *)&scratch)->Copy2((Vec3 *)&position);
                if (((Function)PipeTile_FillBendA)(tile_pointer, flow_direction) != 0 && tile->has_flow == 1) {
                  was_filled_bend_a = tile->was_filled_down;
                  if (was_filled_bend_a == 0) {
                    if (HasReachedExit() != 0) {
                      is_leaking = 0;
                      has_reached_exit = 1;
                      result = 1;
                      tile->was_filled_down = 1;
                    }
                    if (flow_direction == 0) {
                      next_direction = 3;
                      if (flow_column > 0) {
                        flow_column--;
                      } else {
                        is_leaking = 1;
                      }
                    } else {
                      next_direction = 2;
                      if (flow_row < 5) {
                        flow_row++;
                      } else {
                        is_leaking = 1;
                      }
                    }
                    if (EnterNextTile() == 0) {
                      is_leaking = 1;
                      ((HackingTile *)(unsigned char *)((int)this + flow_row * 480 + flow_column * 80 + 1752))
                          ->GetShape();
                    }
                    goto mark_filled;
                  }
                }
                goto place_sprite;
              }
              goto next_tile;
            case 0:
              if (tile->has_flow != 0 && is_leaking == 0) {
                PipeTile_GetPosition(&position, tile_pointer);
                ((Vec3 *)&scratch)->Copy2((Vec3 *)&position);
                if (((Function)PipeTile_FillBendD)(tile_pointer, flow_direction) != 0 && tile->has_flow == 1) {
                  was_filled_bend_d = tile->was_filled_down;
                  if (was_filled_bend_d == 0) {
                    if (HasReachedExit() != 0) {
                      is_leaking = 0;
                      has_reached_exit = 1;
                      result = 1;
                      tile->was_filled_down = 1;
                    }
                    if (flow_direction == 0) {
                      next_direction = 0;
                      if (flow_row > 0) {
                        flow_row--;
                      } else {
                        is_leaking = 1;
                      }
                    } else {
                      next_direction = 1;
                      if (flow_column < 5) {
                        flow_column++;
                      } else {
                        is_leaking = 1;
                      }
                    }
                    if (EnterNextTile() == 0) {
                      is_leaking = 1;
                      ((HackingTile *)(unsigned char *)((int)this + flow_row * 480 + flow_column * 80 + 1752))
                          ->GetShape();
                    }
                    goto mark_filled;
                  }
                }
                goto place_sprite;
              }
              goto next_tile;
            case 1:
              if (tile->has_flow != 0 && is_leaking == 0) {
                PipeTile_GetPosition(&position, tile_pointer);
                ((Vec3 *)&scratch)->Copy2((Vec3 *)&position);
                if (((Function)PipeTile_FillBendB)(tile_pointer, flow_direction) != 0 && tile->has_flow == 1) {
                  was_filled_bend_b = tile->was_filled_down;
                  if (was_filled_bend_b == 0) {
                    if (HasReachedExit() != 0) {
                      is_leaking = 0;
                      has_reached_exit = 1;
                      result = 1;
                      *(int *)((int)this + row * 480 + column * 80 + 1804) = 1;
                      return 1;
                    }
                    if (flow_direction == 1) {
                      next_direction = 2;
                      if (flow_row < 5) {
                        flow_row++;
                      } else {
                        is_leaking = 1;
                      }
                    } else {
                      next_direction = 1;
                      if (flow_column < 5) {
                        flow_column++;
                      } else {
                        is_leaking = 1;
                      }
                    }
                    if (EnterNextTile() == 0) {
                      reached_exit = has_reached_exit;
                      if (reached_exit == 0) {
                        is_leaking = 1;
                        ((HackingTile *)(unsigned char *)((int)this + flow_row * 480 + flow_column * 80 + 1752))
                            ->GetShape();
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
          if (is_waiting_to_start == 0) {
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

void HackingGame::UpdateHelpText() {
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
  if (app->game->input->IsKeyDown(KEY_1) != 0) {
    next_shape =
        ((HackingTile *)(unsigned char *)((int)this + cursor_row * 480 + cursor_column * 80 + 1752))->GetShape() + 1;
    row_pointer = (RowPointer *)&((S3689 *)((int)this + 0))[cursor_row];
    if (next_shape < 14) {
      column = cursor_column;
      tile_pointer = (int)&row_pointer[column];
      current_column = next_shape;
      shape = current_column & 255;
    } else {
      row = cursor_column;
      current_column = row * 5;
      tile_pointer = (int)&row_pointer[row];
      shape = 0;
    }
    ((HackingTile *)(unsigned char *)(tile_pointer + 1752))->SetShape(shape);
  }
  GetApp()->game->text->SetFontStyle(10);
  if (has_moved == 0) {
    help_text = ((char *)((int)this + 8922));
  } else {
    shape_index =
        ((HackingTile *)(unsigned char *)((int)this + cursor_row * 480 + cursor_column * 80 + 1752))->GetShape() - 2;
    straight_text = (char *)((int)this + 7918);
    bend_text = (char *)((int)this + 7667);
    other_text = (char *)((int)this + 7416);
    help_text = (char *)((int)this + 7165);
    switch (shape_index) {
    default:
      break;
    case 5:
      if (((HackingTile *)((int)this + cursor_row * 480 + cursor_column * 80 + 1752))->GetVariant() == 1) {
      next_step:;
        help_text = straight_text;
      } else if (((HackingTile *)((int)this + cursor_row * 480 + cursor_column * 80 + 1752))->GetVariant() == 2) {
      next_step_2:;
        help_text = bend_text;
      } else {
      next_step_3:;
        help_text = other_text;
      }
      break;
    case 4:
      if (((HackingTile *)((int)this + cursor_row * 480 + cursor_column * 80 + 1752))->GetVariant() != 1) {
        if (((HackingTile *)((int)this + cursor_row * 480 + cursor_column * 80 + 1752))->GetVariant() == 2) {
          goto next_step_2;
        }
        goto next_step_3;
      }
      goto next_step;
    case 10:
      help_text = (char *)((int)this + 8169);
      break;
    case 11:
      help_text = (char *)((int)this + 8420);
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
  message_line_count = WrapHelpText(help_text);
}

int HackingGame::WrapHelpText(char *text) {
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
  *(short *)&info = ((short (*)(...))GET_HELPER()->strlen)(text);
  *line = 0;
  index = 0;
  do {
    *(unsigned char *)((int)this + 25 * index * 8 + 4913) = 0;
    index = (signed char)(index + 1);
  } while (index < 10);
  position = 0;
  is_forced_break = 0;
  for (; position <= info.text_length; position++) {
    word_width = 0;
    letter_index = 0;
    info.word_length = ReadWord(text, word, &info, &position);
    for (; letter_index < *(unsigned int *)&info.word_length && word[letter_index] != 0;
         letter_index = (letter_index + 1) & 255) {
      font = GetApp()->game->small_font;
      word_width = GetApp()->game->text->GetCharWidth(font, word[letter_index]) + word_width;
    }
    is_newline_pending = (is_newline_pending + 1) & -65537;
    if (text[position] == 92) {
      if (is_newline_pending != 0) {
        is_newline_pending = 0;
        is_forced_break = 1;
      } else {
        *(unsigned char *)((int)this + 25 * line_count * 8 + 4913) = 0;
        line_count = (line_count + 1) & -65537;
      }
      position++;
    }
    new_width = (int)line_width + word_width;
    if ((unsigned int)(new_width + is_newline_pending * 5) <= 160) {
      STRCAT(line, word);
      if (is_forced_break == 0) {
        helpers = (BrewHelpers *)GET_HELPER();
        append_index = helpers->strcat;
        append_index(line, space_text);
      }
      line_width = (LineWidth2 *)((unsigned int)((new_width + 1) << 16) >> 16);
      if (is_forced_break == 1) {
        first_slot = (FirstSlot *)((int)this + 25 * line_count * 8);
        first_slot->unknown_1331[0] = 0;
        STRCPY(first_slot->unknown_1331, line);
        line_count = (line_count + 1) & -65537;
        *line = 0;
        is_newline_pending = 0;
        line_width = NULL;
        is_forced_break = 0;
      }
    } else {
      second_slot = (FirstSlot *)((int)this + 25 * line_count * 8);
      second_slot->unknown_1331[0] = 0;
      STRCPY(second_slot->unknown_1331, line);
      *line = 0;
      STRCPY(line, word);
      STRCAT(line, space_text);
      line_width = (LineWidth2 *)((unsigned int)((word_width + 1) << 16) >> 16);
      if (is_forced_break == 1) {
        line_count = (line_count + 1) & -65537;
        third_slot = (FirstSlot *)((int)this + 25 * line_count * 8);
        third_slot->unknown_1331[0] = 0;
        STRCPY(third_slot->unknown_1331, line);
        *line = 0;
        is_forced_break = 0;
      }
      line_count = (line_count + 1) & -65537;
      is_newline_pending = 1;
    }
    if (position == info.text_length) {
      fourth_slot = (FirstSlot *)((int)this + 25 * line_count * 8);
      fourth_slot->unknown_1331[0] = 0;
      STRCPY(fourth_slot->unknown_1331, line);
      line_count = (line_count + 1) & -65537;
    }
  }
  return line_count & 255;
}

HackingGame::~HackingGame() {
  int column;
  int row;
  PipeTile *tile;
  Quad *sprite;
  Quad *flow_sprite;
  Quad *cover_sprite;
  Sprite *extra_sprite;
  Quad *result;
  Quad *old_sprite;
  Quad *old_flow_sprite;
  Quad *old_cover_sprite;
  Sprite *old_extra_sprite;

  if (backdrop != NULL) {
    delete backdrop;
    backdrop = NULL;
  }
  if (quad != NULL) {
    delete quad;
    quad = NULL;
  }
  if (quad_2 != NULL) {
    delete quad_2;
    quad_2 = NULL;
  }
  if (entry_arrow != NULL) {
    delete entry_arrow;
    entry_arrow = NULL;
  }
  if (exit_arrow != NULL) {
    delete exit_arrow;
    exit_arrow = NULL;
  }
  if (tutorial_sprite != NULL) {
    delete tutorial_sprite;
    tutorial_sprite = NULL;
  }
  if (last_tutorial_sprite != NULL) {
    delete last_tutorial_sprite;
    last_tutorial_sprite = NULL;
  }
  if (result_panel != NULL) {
    delete result_panel;
    result_panel = NULL;
  }
  if (result_animation != NULL) {
    delete result_animation;
    result_animation = NULL;
  }
  if (menu_panel != NULL) {
    delete menu_panel;
    menu_panel = NULL;
  }
  if (cursor_sprite != NULL) {
    delete cursor_sprite;
    cursor_sprite = NULL;
  }
  if (button_sprite != NULL) {
    delete button_sprite;
    button_sprite = NULL;
  }
  if (button_highlight != NULL) {
    delete button_highlight;
    button_highlight = NULL;
  }
  if (speed_marker != NULL) {
    delete speed_marker;
    speed_marker = NULL;
  }
  if (sister_picture != NULL) {
    delete sister_picture;
    sister_picture = NULL;
  }
  if (flash_sprite != NULL) {
    delete flash_sprite;
    flash_sprite = NULL;
  }
  if (wallet_sprite != NULL) {
    delete wallet_sprite;
    wallet_sprite = NULL;
  }
  column = 0;
  do {
    row = 0;
    do {
      tile = (PipeTile *)((int)this + column * 480 + row * 80);
      sprite = tile->sprite_2;
      if (sprite != NULL) {
        old_sprite = sprite;
        delete old_sprite;
        tile->sprite_2 = NULL;
      }
      flow_sprite = tile->flow_sprite;
      if (flow_sprite != NULL) {
        old_flow_sprite = flow_sprite;
        delete old_flow_sprite;
        tile->flow_sprite = NULL;
      }
      cover_sprite = tile->cover_sprite;
      if (cover_sprite != NULL) {
        old_cover_sprite = cover_sprite;
        delete old_cover_sprite;
        tile->cover_sprite = NULL;
      }
      extra_sprite = tile->tile_sprite;
      if (extra_sprite != NULL) {
        old_extra_sprite = extra_sprite;
        delete old_extra_sprite;
        tile->tile_sprite = NULL;
      }
      row = (short)(row + 1);
    } while (row < 6);
    column = (short)(column + 1);
  } while (column < 6);
  if (this->tile.held_tile_sprite != NULL) {
    delete this->tile.held_tile_sprite;
    this->tile.held_tile_sprite = NULL;
  }
  if (this->tile.held_flow_sprite != NULL) {
    delete this->tile.held_flow_sprite;
    this->tile.held_flow_sprite = NULL;
  }
  Countdown_ResetAndDestroy((HackingTile *)((int)this + 4632), 0);
  result = (Quad *)Array_Destruct((int)this + 4552, (int)this + 1672, -80, (int)Countdown_ResetAndDestroy);
}

void HackingGame_DestroyParts(int hacking, int free_memory) {
  Quad *result;

  Array_Destruct(hacking + 0x9d074, hacking + 3188, -16, (int)PipeLink_Destroy);
  result = (Quad *)Array_Destruct(hacking + 3188, hacking - 12, -16, (int)PipeNode_Destroy);
  if (free_memory != 0) {
    operator delete((void *)hacking);
    return;
  }
  return;
}

int Machine::StartHacking() {
  short difficulty_a;
  short difficulty_b;
  short difficulty_c;
  HackingGame *hacking_game;

  if (is_dead != 0) {
    is_stunned = 0;
    return 0;
  }
  difficulty_a = this->difficulty_a;
  difficulty_b = this->difficulty_b;
  difficulty_c = this->difficulty_c;
  GetApp()->game->level->ChangeState(6, 10);
  if (GetApp()->game->level->hacking == NULL) {
    hacking_game = new HackingGame();
    GetApp()->game->level->hacking = hacking_game;
  }
  GetApp()->game->level->hacking->SetUpSprites();
  GetApp()->game->level->hacking->Start(difficulty_a, difficulty_b, this, difficulty_c);
  is_stunned = 0;
  hack_status = 1;
  return 1;
}

int Machine::HackableUpdate() {
  int is_in_range;
  App *app;
  Machine *self_target;
  Machine *drawn_target;

  model->SetAnimationSpeed(1);
  if (type != 4) {
    if (is_stunned != 0) {
      is_in_range = is_in_reach;
      if (is_in_range != 0) {
        app = GetApp();
        if (app->game->input->IsKeyDown(KEY_0) != 0) {
          GetApp()->game->QueueKeyRelease(KEY_0);
          StartHacking();
        }
      }
    }
    UpdatePrompt();
  } else if (AT(int, this, 916) == 0) {
    UpdatePrompt();
  }
  self_target = this;
  self_target->UpdateLightColour();
  model->Update(0, 1);
  drawn_target = this;
  return drawn_target->UpdatePromptText();
}

void Machine::UpdatePrompt() {
  Vec3 offset;
  Vec3 position;
  Vec3 player_position;
  unsigned char status;
  int is_hacked;
  int still_hacked;
  Machine *self_target;

  status = *(signed char *)&hack_status;
  if (was_hit == 0) {
    is_hacked = (int)is_dead;
    if (is_hacked == 0 && status != 2) {
      was_hit = is_in_reach;
    }
  }
  if (status == 2) {
    was_hit = 0;
    AT(BigDaddy *, found_target, 1032) = NULL;
  }
  if ((int)AT(BigDaddy *, found_target, 1032) == (int)this) {
    self_target = this;
    GET_POSITION(self_target, &position);
    GET_POSITION(found_target, &player_position);
    offset.Subtract(&position, &player_position);
    offset.x >>= 8;
    offset.z >>= 8;
    Entity_GetFacing(&position, found_target);
    offset.y = 0;
    position.y = 0;
    offset.Normalize();
    position.Normalize();
    if ((int)ArcCos((int)offset.Dot(&position)) >> 16 <= 15) {
      still_hacked = (int)is_dead;
      if (still_hacked == 0) {
        return;
      }
    }
    AT(BigDaddy *, found_target, 1032) = NULL;
    return;
  }
}
