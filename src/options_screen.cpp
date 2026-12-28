// The sound options screen.

#include "bioshock.h"

OptionsScreen::OptionsScreen() {
  int file_name;
  int name_parts[3];
  App *app;
  BrewHelpers *helpers;
  GameEngine *engine;
  Sprite *slider;
  int old_name;

  app = GetApp();
  if (app->game->input->GetLastKey() - 57344 == 53) {
    selected_item = 0;
    cursor = 0;
  } else {
    selected_item = 1;
    cursor = 1;
  }
  helpers = (BrewHelpers *)GET_HELPER();
  if (GetApp()->game->screens->is_first_options != 0) {
    volume = helpers->GetAppInstance()->game->sound->volume / 20;
    GetApp()->game->screens->is_first_options = 0;
  } else {
    volume = helpers->GetAppInstance()->game->sound->volume / 20;
  }
  if (GetApp()->game->is_sound_on == 0) {
    volume = 0;
  }
  engine = GetApp()->game->engine;
  slider = new Sprite(engine);
  this->slider = slider;
  file_name = 0;
  name_parts[1] = (int)"radio_msg_map_menu.png";
  name_parts[2] = 0;
  *name_parts = (int)"radio_msg_map_menu.png";
  ((String *)&file_name)->AssignLimited((ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator delete[]((void *)name_parts[1]);
  }
  slider->LoadTexture((String *)&file_name, 1);
  old_name = file_name;
  FREE(old_name);
  this->slider->is_blended = 1;
  this->slider->blend_mode = 1;
}

int OptionsScreen::Render() {
  App *app;
  App *app2;
  int screen_height;
  App *app3;
  int title_x;
  App *app4;
  unsigned int volume_height;
  App *app5;
  unsigned int volume_width;
  App *app6;
  unsigned int controls_height;
  int controls_y;
  App *app7;
  unsigned int controls_width;
  App *app8;
  unsigned int password_height;
  int password_y;
  App *app9;
  unsigned int password_width;
  App *app10;
  unsigned int selected_height;
  int selected_y;
  App *app11;
  unsigned int selected_width;
  App *app12;
  unsigned int view_height;
  int label_y;
  App *app13;
  unsigned int view_width;
  int label_x;
  TextDrawer *drawer;
  App *app14;
  unsigned int slider_height;
  App *app15;
  unsigned int slider_width;
  char *label;
  App *app16;
  unsigned int bar_height;
  App *app17;
  unsigned int bar_width;
  App *app18;
  unsigned int knob_height;
  App *app19;
  unsigned int knob_width;

  app = GetApp();
  VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 81);
  GetApp()->game->screens->pause_background->SpriteRender(0);
  app2 = GetApp();
  screen_height = VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer);
  app3 = GetApp();
  title_x = (VCALL(app3->game->engine->renderer, RENDERER_GET_WIDTH)(app3->game->engine->renderer) >> 1) + 125;
  GetApp()->game->text->DrawText("OPTIONS", title_x, screen_height - 250, 14, 1);
  app4 = GetApp();
  volume_height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  app5 = GetApp();
  volume_width = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
  GetApp()->game->text->DrawText("VOLUME", ((int)(volume_width + (volume_width >> 31)) >> 1) - 70,
                                 (int)(volume_height + (volume_height >> 31)) >> 1, 14, 0);
  app6 = GetApp();
  controls_height = VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer);
  controls_y = ((int)(controls_height + (controls_height >> 31)) >> 1) + 25;
  app7 = GetApp();
  controls_width = VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer);
  GetApp()->game->text->DrawText("VIEW CONTROLS", ((int)(controls_width + (controls_width >> 31)) >> 1) - 70,
                                 controls_y, 14, 0);
  if (GetApp()->game->has_password != 0) {
    app8 = GetApp();
    password_height = VCALL(app8->game->engine->renderer, RENDERER_GET_HEIGHT)(app8->game->engine->renderer);
    password_y = ((int)(password_height + (password_height >> 31)) >> 1) + 45;
    app9 = GetApp();
    password_width = VCALL(app9->game->engine->renderer, RENDERER_GET_WIDTH)(app9->game->engine->renderer);
    GetApp()->game->text->DrawText("Part II Password", ((int)(password_width + (password_width >> 31)) >> 1) - 70,
                                   password_y, 14, 0);
  }
  switch ((unsigned int)selected_item) {
  case 2:
    app10 = GetApp();
    selected_height = VCALL(app10->game->engine->renderer, RENDERER_GET_HEIGHT)(app10->game->engine->renderer);
    selected_y = ((int)(selected_height + (selected_height >> 31)) >> 1) + 45;
    app11 = GetApp();
    selected_width = VCALL(app11->game->engine->renderer, RENDERER_GET_WIDTH)(app11->game->engine->renderer);
    GetApp()->game->text->DrawText("Part II Password", ((int)(selected_width + (selected_width >> 31)) >> 1) - 70,
                                   selected_y, 13, 0);
    GetApp()->game->DrawPassword();
    break;
  case 0:
    app14 = GetApp();
    slider_height = VCALL(app14->game->engine->renderer, RENDERER_GET_HEIGHT)(app14->game->engine->renderer);
    label_y = (int)(slider_height + (slider_height >> 31)) >> 1;
    app15 = GetApp();
    slider_width = VCALL(app15->game->engine->renderer, RENDERER_GET_WIDTH)(app15->game->engine->renderer);
    label_x = ((int)(slider_width + (slider_width >> 31)) >> 1) - 70;
    drawer = GetApp()->game->text;
    label = "VOLUME";
    drawer->DrawText(label, label_x, label_y, 13, 0);
    break;
  case 1:
    app12 = GetApp();
    view_height = VCALL(app12->game->engine->renderer, RENDERER_GET_HEIGHT)(app12->game->engine->renderer);
    label_y = ((int)(view_height + (view_height >> 31)) >> 1) + 25;
    app13 = GetApp();
    view_width = VCALL(app13->game->engine->renderer, RENDERER_GET_WIDTH)(app13->game->engine->renderer);
    label_x = ((int)(view_width + (view_width >> 31)) >> 1) - 70;
    drawer = GetApp()->game->text;
    label = "VIEW CONTROLS";
    drawer->DrawText(label, label_x, label_y, 13, 0);
    break;
  }
  slider->SetSize(0, 0, 0x710000, 0x30000);
  slider->SetTextureRect(0x350000, 0xd60000, 0xa60000, 0xd90000);
  app16 = GetApp();
  bar_height = VCALL(app16->game->engine->renderer, RENDERER_GET_HEIGHT)(app16->game->engine->renderer);
  app17 = GetApp();
  bar_width = VCALL(app17->game->engine->renderer, RENDERER_GET_WIDTH)(app17->game->engine->renderer);
  Sprite_SetPosition(slider, ((int)(bar_width + (bar_width >> 31)) >> 1) - 10 << 16,
                     ((int)(bar_height + (bar_height >> 31)) >> 1) + 3 << 16);
  slider->SpriteRender(0);
  slider->SetSize(0, 0, 0xe0000, 0xe0000);
  slider->SetTextureRect(0x240000, 0x680000, 0x320000, 0x760000);
  app18 = GetApp();
  knob_height = VCALL(app18->game->engine->renderer, RENDERER_GET_HEIGHT)(app18->game->engine->renderer);
  app19 = GetApp();
  knob_width = VCALL(app19->game->engine->renderer, RENDERER_GET_WIDTH)(app19->game->engine->renderer);
  Sprite_SetPosition(slider,
                     (*(unsigned short *)&volume * 20 + ((int)(knob_width + (knob_width >> 31)) >> 1) - 10) << 16,
                     ((int)(knob_height + (knob_height >> 31)) >> 1) * 0x10000);
  slider->SpriteRender(0);
  return 1;
}

int OptionsScreen::Update(int) {
  int one;
  int zero;
  BrewHelpers *helpers;
  App *app;
  unsigned short item;
  App *app2;
  App *app3;
  unsigned short other_item;
  App *app4;
  int previous_item;
  App *app5;
  App *app6;
  unsigned short volume;
  App *app7;
  int lower_volume;
  App *app8;
  BrewHelpers *helpers2;
  App *app9;
  signed char selection;

  one = 1;
  zero = 0;
  helpers = (BrewHelpers *)GET_HELPER();
  if (GetApp()->game->has_password != 0) {
    app = helpers->GetAppInstance();
    if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
      if (selected_item != 2) {
        item = cursor;
        cursor = item + 1;
        selected_item = (signed char)(item + 1);
      } else {
        cursor = 0;
        selected_item = 0;
      }
    }
    app2 = GetApp();
    if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
      if (selected_item == 0) {
        cursor = 1;
        selection = 2;
      } else {
      move_up:;
        previous_item = *(unsigned short *)&cursor - 1;
        selection = (signed char)previous_item;
        cursor = previous_item;
      }
      *(signed char *)&selected_item = selection;
    }
  } else {
    app3 = helpers->GetAppInstance();
    if (app3->game->input->IsKeyDown(KEY_DOWN) != 0) {
      if (selected_item != 1) {
        other_item = cursor;
        cursor = other_item + 1;
        selected_item = (signed char)(other_item + 1);
      } else {
        cursor = 0;
        selected_item = 0;
      }
    }
    app4 = GetApp();
    if (app4->game->input->IsKeyDown(KEY_UP) != 0) {
      if (selected_item == 0) {
        cursor = 1;
        selected_item = 1;
      } else {
        goto move_up;
      }
    }
  }
  app5 = GetApp();
  if (app5->game->input->IsKeyDown(KEY_SELECT) != 0 && selected_item == 1) {
    GetApp()->game->screens->ChangeScreen(9);
  }
  app6 = GetApp();
  if (app6->game->input->IsKeyDown(KEY_RIGHT) != 0 && selected_item == 0) {
    volume = this->volume;
    this->volume = volume + 1;
    if ((short)(volume + 1) % 6 == 0) {
      this->volume = 5;
    }
    GetApp()->game->sound->SetVolume2(20 * this->volume);
  }
  app7 = GetApp();
  if (app7->game->input->IsKeyDown(KEY_LEFT) != 0 && selected_item == 0) {
    lower_volume = *(unsigned short *)&this->volume - 1;
    this->volume = lower_volume;
    if ((short)lower_volume < 0) {
      this->volume = 0;
    }
    GetApp()->game->sound->SetVolume2(20 * this->volume);
  }
  app8 = GetApp();
  if (app8->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    GetApp()->game->screens->ChangeScreen(4);
  }
  helpers2 = (BrewHelpers *)GET_HELPER();
  if (this->volume <= 0) {
    helpers2->GetAppInstance()->game->is_sound_on = zero;
  } else {
    helpers2->GetAppInstance()->game->is_sound_on = one;
  }
  app9 = GetApp();
  app9->game->input->ClearAllKeys();
  return 1;
}

OptionsScreen::~OptionsScreen() {
  if (slider != NULL) {
    delete slider;
    slider = NULL;
  }
}
