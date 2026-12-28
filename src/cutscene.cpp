// Reads cutscene scripts and plays them.

#include "bioshock.h"

Cutscene::Cutscene() {
  images_grow_by = 16;
  images_capacity = 0;
  images = (Sprite **)MALLOC(0);
  images_size = 0;
  TextFile_Create((TextFile *)((int)this + 48));
}

// Reads a cutscene script: its pictures, then every scene, the people in it and what each one does over time.
void Cutscene::Load(char *file_name) {
  int sprite_name;
  int name_text[3];
  char line[984];
  int actor_name;
  int name_buffer[4];
  int index;
  Entry4 *entry;
  int flag_index;
  Sprite *new_background;
  int old_text;
  Sprite *new_background_2;
  int old_text2;
  int image_index;
  int scenes_in_file;
  unsigned int scene_index;
  int actor_total;
  int actor_index;
  ImageSlot *image_slot;
  int actor_offset;
  CutsceneActor *actors;
  Actor *actor;
  int action_total;
  int action_index;
  Actor *current_actor;
  int action_offset;
  int is_looping;
  CutsceneActor *actors_for_flag;
  unsigned char action_type;
  int flag_a;
  CutsceneActor *actors_a;
  int flag_b;
  CutsceneActor *actors_b;
  int flag_c;
  CutsceneActor *actors_c;
  int frame_total;
  unsigned int frame_index;
  int frame_offset;
  int flag_d;
  CutsceneActor *actors_d;
  int flag_e;
  CutsceneActor *actors_e;
  String *text;
  int length;
  Buffer *buffer;
  Sprite *image;
  int old_text3;
  unsigned int needed_size;
  unsigned int new_capacity;
  int old_size;
  Quad *new_top_bar;
  Quad *new_bottom_bar;
  Quad *new_overlay;
  TextBox *text_box;
  signed char number;
  int *first_counter;
  int *second_counter;
  int *third_counter;

  if (STRCMP(file_name, "cutscene1_8800.txt") == 0) {
    phase = 1;
  } else {
    if (STRCMP(file_name, "cutscene2_8800.txt") == 0) {
      number = 2;
    } else if (STRCMP(file_name, "cutscene3_8800.txt") == 0) {
      number = 3;
    } else {
      number = 99;
    }
    *(signed char *)&phase = number;
  }
  scene_id = 0;
  first_counter = &is_finished;
  *first_counter = 0;
  second_counter = &shake_counter;
  *second_counter = 0;
  third_counter = &is_scene_done;
  *third_counter = 0;
  is_scrolling_down = 0;
  is_scrolling_up = 0;
  index = 0;
  do {
    entry = (Entry4 *)((int)this + index * 4);
    entry->unknown_1ac = 0;
    index++;
    entry->unknown_33c = 0;
  } while (index < 100);
  flag_index = 0;
  do {
    *(int *)((int)this + flag_index * 4 + 344) = 1;
    flag_index++;
  } while (flag_index < 19);
  brightness = 0x10000;
  sprite_width = 0;
  unknown_358 = 1;
  new_background = new Sprite(GetApp()->game->engine);
  border_sprite = new_background;
  sprite_name = 0;
  name_text[1] = (int)"cutscene1_4_5.png";
  name_text[2] = 0;
  *name_text = (int)"cutscene1_4_5.png";
  ((String *)&sprite_name)->AssignLimited((ImageSource *)name_text, 0);
  if (name_text[2] != 0) {
    operator delete[]((void *)name_text[1]);
  }
  VCALL(new_background, QUAD_LOAD_TEXTURE)(new_background, &sprite_name, 0);
  old_text = sprite_name;
  FREE(old_text);
  border_sprite->is_blended = 1;
  new_background_2 = new Sprite(GetApp()->game->engine);
  background_2 = new_background_2;
  name_text[1] = (int)"cutsene_bg2.png";
  name_text[2] = 0;
  *name_text = (int)"cutsene_bg2.png";
  ((String *)&sprite_name)->AssignLimited((ImageSource *)name_text, 0);
  if (name_text[2] != 0) {
    operator delete[]((void *)name_text[1]);
  }
  VCALL(new_background_2, 12)(new_background_2, &sprite_name, 0);
  old_text2 = sprite_name;
  FREE(old_text2);
  background_2->is_blended = 1;
  ((TextFile *)((int)this + 48))->Reset();
  if (((TextFile *)((int)this + 48))->Open(file_name) != NULL) {
    ((TextFile *)((int)this + 48))->ReadString(line, 100);
    image_index = 0;
    image_count = (int)((TextFile *)((int)this + 48))->ReadInt();
    for (; image_count > image_index; image_index = (image_index + 1) & 255) {
      ((TextFile *)((int)this + 48))->ReadLine(line, 100);
      image = new Sprite(GetApp()->game->engine);
      name_buffer[3] = (int)line;
      actor_name = 0;
      name_buffer[1] = (int)line;
      name_buffer[2] = 0;
      *name_buffer = (int)line;
      ((String *)&actor_name)->AssignLimited((ImageSource *)name_buffer, 0);
      if (name_buffer[2] != 0) {
        operator delete[]((void *)name_buffer[1]);
      }
      VCALL(image, QUAD_LOAD_TEXTURE)(image, &actor_name, 0);
      old_text3 = actor_name;
      FREE(old_text3);
      *name_buffer = 0x10000;
      image->SetColour(0x10000, 0x10000, 0x10000, *name_buffer);
      image->is_blended = 1;
      needed_size = images_size + 1;
      if (*(unsigned int *)&images_capacity < needed_size) {
        new_capacity = images_capacity + images_grow_by;
        images_capacity = new_capacity;
        if (new_capacity < needed_size) {
          images_capacity = needed_size;
        }
        images = (Sprite **)REALLOC(images, images_capacity * 4);
      }
      old_size = images_size;
      images_size = old_size + 1;
      images[old_size] = image;
    }
    ((TextFile *)((int)this + 48))->ReadString(line, 100);
    scenes_in_file = (int)((TextFile *)((int)this + 48))->ReadInt();
    scene_count = (signed char)scenes_in_file;
    scene_index = 0;
    scenes = (Scenes2 *)operator new[]((scenes_in_file & 255) * 8);
    for (; scene_count > scene_index; scene_index = (scene_index + 1) & 255) {
      ((TextFile *)((int)this + 48))->ReadString(line, 100);
      ((TextFile *)((int)this + 48))->ReadString(line, 100);
      ((TextFile *)((int)this + 48))->ReadString(line, 100);
      actor_total = (int)((TextFile *)((int)this + 48))->ReadInt();
      scenes[scene_index].actor_count = (signed char)actor_total;
      *name_buffer = 0;
      actor_index = 0;
      scenes[scene_index].actors =
          (CutsceneActor *)Array_New(actor_total & 255, 44, 1, (int)CutsceneActor_Create, *name_buffer);
      for (;;) {
        actor_name = actor_index;
        if (scenes[scene_index].actor_count <= (unsigned int)actor_index) {
          break;
        }
        ((TextFile *)((int)this + 48))->ReadString(line, 100);
        image_slot = (ImageSlot *)&images[(int)((TextFile *)((int)this + 48))->ReadInt()];
        actor_offset = 11 * actor_name;
        *(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 16) = (int)image_slot->images;
        *(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 20) =
            (int)((TextFile *)((int)this + 48))->ReadInt();
        *(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 24) =
            (int)((TextFile *)((int)this + 48))->ReadInt();
        *(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 28) =
            (int)((TextFile *)((int)this + 48))->ReadInt();
        *(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 32) =
            (int)((TextFile *)((int)this + 48))->ReadInt();
        ((TextFile *)((int)this + 48))->ReadString(line, 100);
        *(short *)((int)scenes[scene_index].actors + actor_offset * 4 + 36) =
            (int)((TextFile *)((int)this + 48))->ReadInt();
        ((TextFile *)((int)this + 48))->ReadString(line, 100);
        *(short *)((int)scenes[scene_index].actors + actor_offset * 4 + 38) =
            (int)((TextFile *)((int)this + 48))->ReadInt();
        ((TextFile *)((int)this + 48))->ReadString(line, 100);
        *(int *)((int)scenes[scene_index].actors + actor_offset * 4) =
            (int)((TextFile *)((int)this + 48))->ReadInt() * 0x10000;
        *(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 4) =
            (int)((TextFile *)((int)this + 48))->ReadInt() * 0x10000;
        actors = scenes[scene_index].actors;
        AT(int, *(int *)((int)actors + actor_offset * 4 + 16), 116) = *(int *)((int)actors + actor_offset * 4);
        actor = (Actor *)((int)scenes[scene_index].actors + actor_offset * 4);
        actor->sprite->position.y = actor->scale_y;
        ((TextFile *)((int)this + 48))->ReadString(line, 100);
        action_total = (int)((TextFile *)((int)this + 48))->ReadInt();
        *(unsigned char *)((int)scenes[scene_index].actors + actor_offset * 4 + 12) = (signed char)action_total;
        action_index = 0;
        *(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) =
            (int)operator new[](148 * (action_total & 255));
        for (;;) {
          name_buffer[3] = action_index;
          current_actor = (Actor *)((int)scenes[scene_index].actors + actor_offset * 4);
          if (current_actor->action_count <= (unsigned int)action_index) {
            break;
          }
          action_offset = 37 * name_buffer[3];
          *(int *)((int)current_actor->actions + action_offset * 4 + 20) = 1;
          ((TextFile *)((int)this + 48))->ReadLine(line, 100);
          ((TextFile *)((int)this + 48))->ReadString(line, 100);
          *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4) =
              (int)((TextFile *)((int)this + 48))->ReadInt();
          ((TextFile *)((int)this + 48))->ReadString(line, 100);
          *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 4) =
              (int)((TextFile *)((int)this + 48))->ReadInt();
          ((TextFile *)((int)this + 48))->ReadString(line, 100);
          *(unsigned char *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                             8) = (signed char)(int)((TextFile *)((int)this + 48))->ReadInt();
          ((TextFile *)((int)this + 48))->ReadString(line, 100);
          is_looping = (int)((TextFile *)((int)this + 48))->ReadInt();
          actors_for_flag = scenes[scene_index].actors;
          if (is_looping != 0) {
            is_looping = 1;
          }
          *(int *)(*(int *)((int)actors_for_flag + actor_offset * 4 + 40) + action_offset * 4 + 16) = is_looping;
          action_type = *(signed char *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) +
                                         action_offset * 4 + 8);
          if (action_type != 0) {
            if (action_type == 1 || action_type == 2) {
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 32) =
                  (int)((TextFile *)((int)this + 48))->ReadInt();
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 24) =
                  (int)((TextFile *)((int)this + 48))->ReadInt();
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 28) =
                  (int)((TextFile *)((int)this + 48))->ReadInt();
            } else if (action_type == 5 || action_type == 6) {
            read_fade_values:;
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 44) =
                  (int)((TextFile *)((int)this + 48))->ReadInt();
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 36) =
                  (int)((TextFile *)((int)this + 48))->ReadInt();
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 40) =
                  (int)((TextFile *)((int)this + 48))->ReadInt();
            } else if (action_type == 12) {
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              *(unsigned char *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                                 96) = (signed char)(int)((TextFile *)((int)this + 48))->ReadInt();
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              flag_a = (int)((TextFile *)((int)this + 48))->ReadInt();
              actors_a = scenes[scene_index].actors;
              if (flag_a != 0) {
                flag_a = 1;
              }
              *(int *)(*(int *)((int)actors_a + actor_offset * 4 + 40) + action_offset * 4 + 104) = flag_a;
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              flag_b = (int)((TextFile *)((int)this + 48))->ReadInt();
              actors_b = scenes[scene_index].actors;
              if (flag_b != 0) {
                flag_b = 1;
              }
              *(int *)(*(int *)((int)actors_b + actor_offset * 4 + 40) + action_offset * 4 + 100) = flag_b;
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 88) =
                  (int)((TextFile *)((int)this + 48))->ReadInt() * 0x10000;
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 92) =
                  (int)((TextFile *)((int)this + 48))->ReadInt();
            } else if (action_type == 10) {
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              flag_c = (int)((TextFile *)((int)this + 48))->ReadInt();
              actors_c = scenes[scene_index].actors;
              if (flag_c != 0) {
                flag_c = 1;
              }
              *(int *)(*(int *)((int)actors_c + actor_offset * 4 + 40) + action_offset * 4 + 144) = flag_c;
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              frame_total = (int)((TextFile *)((int)this + 48))->ReadInt();
              *(unsigned char *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                                 136) = (signed char)frame_total;
              *name_buffer = 0;
              frame_index = 0;
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 140) =
                  Array_New(frame_total & 255, 28, 1, (int)SmallRecord_Create, *name_buffer);
              for (; *(unsigned char *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) +
                                        action_offset * 4 + 136) > frame_index;
                   frame_index = (frame_index + 1) & 255) {
                ((TextFile *)((int)this + 48))->ReadString(line, 100);
                frame_offset = frame_index * 8 - frame_index;
                *(int *)(*(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) +
                                  action_offset * 4 + 140) +
                         frame_offset * 4) = (int)((TextFile *)((int)this + 48))->ReadInt();
                *(int *)(*(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) +
                                  action_offset * 4 + 140) +
                         frame_offset * 4 + 4) = (int)((TextFile *)((int)this + 48))->ReadInt();
                ((TextFile *)((int)this + 48))->ReadString(line, 100);
                *(short *)(*(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) +
                                    action_offset * 4 + 140) +
                           frame_offset * 4 + 16) = (int)((TextFile *)((int)this + 48))->ReadInt();
                ((TextFile *)((int)this + 48))->ReadString(line, 100);
                *(short *)(*(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) +
                                    action_offset * 4 + 140) +
                           frame_offset * 4 + 18) = (int)((TextFile *)((int)this + 48))->ReadInt();
                ((TextFile *)((int)this + 48))->ReadString(line, 100);
                flag_d = (int)((TextFile *)((int)this + 48))->ReadInt();
                actors_d = scenes[scene_index].actors;
                if (flag_d != 0) {
                  flag_d = 1;
                }
                *(int *)(*(int *)(*(int *)((int)actors_d + actor_offset * 4 + 40) + action_offset * 4 + 140) +
                         frame_offset * 4 + 20) = flag_d;
                ((TextFile *)((int)this + 48))->ReadString(line, 100);
                flag_e = (int)((TextFile *)((int)this + 48))->ReadInt();
                actors_e = scenes[scene_index].actors;
                if (flag_e != 0) {
                  flag_e = 1;
                }
                *(int *)(*(int *)(*(int *)((int)actors_e + actor_offset * 4 + 40) + action_offset * 4 + 140) +
                         frame_offset * 4 + 24) = flag_e;
                ((TextFile *)((int)this + 48))->ReadLine(line, 100);
                text = (String *)(*(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) +
                                           action_offset * 4 + 140) +
                                  frame_offset * 4 + 12);
                *name_buffer = (int)line;
                name_buffer[1] = 0;
                name_buffer[2] = (int)line;
                length = (int)text->TextLength(line);
                buffer = (Buffer *)text->data;
                if (buffer == NULL || (unsigned int)buffer->length_2 < (unsigned int)length) {
                  FREE(buffer);
                  if (text->Allocate(length) == NULL) {
                    goto string_done;
                  }
                }
                *(int *)text->data = length;
                text->CopyChars((char *)name_buffer[2]);
              string_done:;
                if (name_buffer[1] != 0) {
                  operator delete[]((void *)*name_buffer);
                }
              }
            } else if (action_type == 8 || action_type == 7) {
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 80) =
                  (int)((TextFile *)((int)this + 48))->ReadInt() * 0x10000;
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 84) =
                  (int)((TextFile *)((int)this + 48))->ReadInt() * 0x10000;
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 72) =
                  (int)((TextFile *)((int)this + 48))->ReadInt() * 0x10000;
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 76) =
                  (int)((TextFile *)((int)this + 48))->ReadInt() * 0x10000;
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 64) =
                  (int)((TextFile *)((int)this + 48))->ReadInt() * 0x10000;
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 68) =
                  (int)((TextFile *)((int)this + 48))->ReadInt();
            } else if (action_type == 13 || action_type == 14) {
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 120) =
                  (int)((TextFile *)((int)this + 48))->ReadInt() * 0x10000;
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 128) =
                  (int)((TextFile *)((int)this + 48))->ReadInt() * 0x10000;
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 116) =
                  (int)((TextFile *)((int)this + 48))->ReadInt();
              ((TextFile *)((int)this + 48))->ReadString(line, 100);
              *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 124) =
                  (int)((TextFile *)((int)this + 48))->ReadInt();
            } else {
              switch (action_type) {
              case 15:
              case 16:
              case 17:
              case 18:
                goto read_fade_values;
              }
              goto next_action;
            }
          }
          ((TextFile *)((int)this + 48))->ReadString(line, 100);
          *(int *)(*(int *)((int)scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 + 12) =
              (int)((TextFile *)((int)this + 48))->ReadInt();
        next_action:;
          action_index = (name_buffer[3] + 1) & 255;
        }
        actor_index = (actor_name + 1) & 255;
      }
    }
  }
  new_top_bar = new Quad(GetApp()->game->engine);
  top_bar = new_top_bar;
  new_top_bar->is_blended = 0;
  *name_buffer = 0x10000;
  top_bar->SetColour(0, 0, 0, *name_buffer);
  new_bottom_bar = new Quad(GetApp()->game->engine);
  bar_quad = new_bottom_bar;
  new_bottom_bar->is_blended = 0;
  *name_buffer = 0x10000;
  bar_quad->SetColour(0, 0, 0, *name_buffer);
  new_overlay = new Quad(GetApp()->game->engine);
  box_quad = new_overlay;
  new_overlay->is_blended = 0;
  *name_buffer = 0x10000;
  box_quad->SetColour(0x10000, 0x10000, 0x10000, *name_buffer);
  text_box = (TextBox *)((int)this + 1252);
  text_box->unknown_0 = 0xc40000;
  text_box->unknown_28 = 0;
}

Cutscene *Cutscene::PlaySounds(AnyData *unused_value) {
  int file_name;
  int name_text[3];
  BrewHelpers *helpers;
  App *app;
  SoundPlayer *sound_player;
  int old_text;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  App *app6;
  App *app7;
  App *app8;
  App *app9;
  App *app10;
  App *app11;
  App *app12;
  App *app13;
  App *app14;

  helpers = (BrewHelpers *)GET_HELPER();
  switch (phase) {
  case 3:
    break;
  case 1:
    switch (scene_id) {
    default:
      return this;
    case 1:
      app14 = helpers->GetAppInstance();
      return (Cutscene *)app14->game->sound->Play(83);
    case 2:
      if ((int)scene_frame <= 5) {
        app12 = helpers->GetAppInstance();
        return (Cutscene *)app12->game->sound->Play(83);
      }
      if ((int)scene_frame > 40) {
        app13 = helpers->GetAppInstance();
        return (Cutscene *)app13->game->sound->Play(85);
      }
      return scene_frame;
    case 5:
      app11 = helpers->GetAppInstance();
      return (Cutscene *)app11->game->sound->Play(86);
    case 6:
      if ((int)scene_frame == 2) {
        app10 = helpers->GetAppInstance();
        return (Cutscene *)app10->game->sound->Play(84);
      }
      return scene_frame;
    case 8:
      if ((int)scene_frame < 10) {
        app9 = helpers->GetAppInstance();
        return (Cutscene *)app9->game->sound->Play(87);
      }
      return scene_frame;
    case 9:
    case 10:
      app8 = helpers->GetAppInstance();
      return (Cutscene *)app8->game->sound->Play(91);
    case 11:
      app7 = helpers->GetAppInstance();
      return (Cutscene *)app7->game->sound->Play(90);
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
      app6 = helpers->GetAppInstance();
      return (Cutscene *)app6->game->sound->Play(89);
    case 21:
    case 22:
      if ((int)scene_frame > 25) {
        app5 = helpers->GetAppInstance();
        return (Cutscene *)app5->game->sound->Play(88);
      }
      return scene_frame;
    case 0:
    case 3:
    case 4:
    case 7:
      return this;
    }
  case 2:
    switch ((unsigned int)scene_id) {
    case 3:
      if ((int)scene_frame == 1 || (int)scene_frame == 15 || (int)scene_frame == 30) {
        app2 = helpers->GetAppInstance();
        return (Cutscene *)app2->game->sound->Play(94);
      }
      return scene_frame;
    case 1:
      if ((int)scene_frame < 5) {
        app4 = helpers->GetAppInstance();
        return (Cutscene *)app4->game->sound->Play(92);
      }
      return scene_frame;
    case 2:
      if ((int)scene_frame < 5) {
        app3 = helpers->GetAppInstance();
        return (Cutscene *)app3->game->sound->Play(93);
      }
      return scene_frame;
    case 0:
      return this;
    default:
      return this;
    }
  default:
    return this;
  }
  switch ((unsigned int)scene_id) {
  case 2:
    app = helpers->GetAppInstance();
    return (Cutscene *)app->game->sound->Stop();
  case 1:
    break;
  case 0:
    return this;
  default:
    return this;
  }
  if ((int)scene_frame <= 5) {
    return scene_frame;
  }
  if ((int)scene_frame >= 8) {
    return scene_frame;
  }
  sound_player = helpers->GetAppInstance()->game->sound;
  file_name = 0;
  name_text[1] = (int)"grenade_explosion.qcp";
  name_text[2] = 0;
  *name_text = (int)"grenade_explosion.qcp";
  ((String *)&file_name)->AssignLimited((ImageSource *)name_text, 0);
  if (name_text[2] != 0) {
    operator delete[]((void *)name_text[1]);
  }
  sound_player->PlayFile((String *)&file_name);
  old_text = file_name;
  return (Cutscene *)FREE(old_text);
}

void Cutscene::Update(unsigned int scene_total) {
  unsigned char scene;
  Cutscene *frame_first;
  App *app;
  Cutscene *frame_second;
  App *app2;
  Cutscene *frame_third;
  App *app3;
  unsigned char number;
  Cutscene *frame_fourth;
  App *app4;
  int i;
  CutsceneActor *actor;
  int j;

  if (is_scene_done != 0) {
    scene_frame = NULL;
    is_scene_done = 0;
    scene = *(signed char *)&scene_id;
    scene_id = (signed char)(scene + 1);
    scene_total = scene_count;
    if ((unsigned int)((scene + 1) & 255) >= scene_total) {
      is_finished = 1;
      scene_id = 0;
    }
  }
  PlaySounds((AnyData *)scene_total);
  if (scene_id == 4) {
    if (phase == 1) {
      frame_first = scene_frame;
      if ((int)frame_first == 2) {
        is_scene_done = 0;
        app = GetApp();
        if (app->game->input->IsKeyDown(KEY_SELECT) != 0) {
        advance_scene:;
          is_scene_done = 1;
          scene_frame = (Cutscene *)((int)scene_frame + 1);
        }
      } else {
        scene_frame = (Cutscene *)((int)scene_frame + 1);
      }
    } else {
      scene_frame = (Cutscene *)((int)scene_frame + 1);
    }
  } else if (scene_id == 5) {
    if (phase == 1) {
      frame_second = scene_frame;
      if ((int)frame_second == 21) {
        is_scene_done = 0;
        app2 = GetApp();
        if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
          goto advance_scene;
        }
      } else {
        scene_frame = (Cutscene *)((int)scene_frame + 1);
      }
    } else {
      scene_frame = (Cutscene *)((int)scene_frame + 1);
    }
  } else if (scene_id == 6) {
    if (phase == 1) {
      frame_third = scene_frame;
      if ((int)frame_third == 21) {
        is_scene_done = 0;
        app3 = GetApp();
        if (app3->game->input->IsKeyDown(KEY_SELECT) != 0) {
          goto advance_scene;
        }
      } else {
        scene_frame = (Cutscene *)((int)scene_frame + 1);
      }
    } else {
      scene_frame = (Cutscene *)((int)scene_frame + 1);
    }
  } else if (scene_id == 10) {
    number = *(signed char *)&phase;
    if (number == 1) {
      frame_fourth = scene_frame;
      if ((int)frame_fourth == 21) {
        is_scene_done = 0;
        app4 = GetApp();
        if (app4->game->input->IsKeyDown(KEY_SELECT) != 0) {
          goto advance_scene;
        }
      } else {
        scene_frame = (Cutscene *)((int)scene_frame + 1);
      }
    } else {
      scene_frame = (Cutscene *)((int)scene_frame + 1);
    }
  } else {
    scene_frame = (Cutscene *)((int)scene_frame + 1);
  }
  for (i = 0; scenes[scene_id].actor_count > i; i++) {
    for (j = 0; (actor = (CutsceneActor *)((int)scenes[scene_id].actors + 11 * i * 4))->action_count > j; j++) {
      UpdateAction(actor, (CutsceneAction *)((int)actor->actions + 37 * j * 4));
    }
  }
}

// Does one step of one thing an actor is doing in a cutscene: scroll, fade, shake, stretch and so on.
void Cutscene::UpdateAction(CutsceneActor *actor, CutsceneAction *action) {
  Cutscene *frame;
  int alpha_up;
  int alpha_up_now;
  int alpha_down_now;
  int alpha_down;
  int alpha_in;
  int alpha_out;
  int *swing_x;
  int swing_step_x;
  CameraNode *draw_position;
  int *back_x;
  CameraNode *draw_position_back;
  int draw_step_back;
  int *forward_y;
  int forward_step;
  char *draw_y_forward;
  int *back_y;
  int back_step;
  char *draw_y_back;
  int shake_decay;
  int shake_count;
  int *shake_x;
  int shaken_x;
  int shake_count_y;
  int *shake_y;
  int shaken_y;
  int shake_count_both;
  int *shake_both_y;
  char *draw_y_down;
  int shake_phase;
  int *shake_up_y;
  int *shake_right_x;
  CameraNode *new_draw_x;
  int *shake_left_x;
  unsigned int index;
  Frames *entry;
  int x;
  PositionY *position_y;
  int y;
  int grown_width;
  int shrunk_width;
  int grow_x;
  int grow_y;
  Quad *fade_in_sprite;
  int fade_in_red;
  int *fade_in_red_value;
  int *fade_in_green_value;
  int *fade_in_blue_value;
  int *fade_in_alpha_value;
  int fade_in_alpha;
  int fade_in_green;
  int fade_in_blue;
  int fade_x;
  int fade_y;
  Quad *fade_out_sprite;
  int fade_out_red;
  int *fade_out_red_value;
  int *fade_out_green_value;
  int *fade_out_blue_value;
  int *fade_out_alpha_value;
  int fade_out_alpha;
  int fade_out_green;
  int fade_out_blue;
  int resets_down;
  PositionDown **position_down;
  Quad *scrolled_sprite;
  int resets_up;
  int *position_up;
  ScaleData *scale;
  int i;
  CutsceneActor *current_actor;
  int action_index;
  CutsceneAction *actions;

  frame = scene_frame;
  if ((int)frame < action->start_frame) {
    return;
  }
  switch (action->type) {
  default:
  check_finish:;
    if (action->finish_frame == 0) {
      break;
    }
  finish_scene:;
    if ((int)scene_frame < action->finish_frame) {
      break;
    }
    shake_counter = 0;
    is_scene_done = 1;
    for (i = 0; scenes[scene_id].actor_count > i; i++) {
      action_index = 0;
      for (;;) {
        current_actor = (CutsceneActor *)((int)scenes[scene_id].actors + 11 * i * 4);
        if (current_actor->action_count <= action_index) {
          break;
        }
        actions = current_actor->actions;
        *(int *)((int)actions + 37 * action_index * 4 + 20) = 1;
        action_index++;
      }
    }
    unknown_4f4 = 1;
    break;
  case 0:
    if (action->is_new != 0) {
      action->is_new = 0;
      unknown_158 = 0;
      actor->sprite->SetColour(0x10000, 0x10000, 0x10000, 0x10000);
      actor->sprite->position.x = actor->x;
      scale = (ScaleData *)&actor->y;
      scale->unknown_c->unknown_78 = scale->unknown_0;
    }
    if (action->finish_frame == 0) {
      break;
    }
    goto finish_scene;
  case 1:
    is_scrolling_up = 1;
    if (action->is_new != 0) {
      action->is_new = 0;
      resets_up = action->resets_position;
      if (resets_up != 0) {
        actor->sprite->position.x = actor->x;
        actor->sprite->position.y = actor->y;
      }
    }
    position_up = &actor->sprite->position.y;
    *position_up -= action->scroll_speed * 0x10000;
    scrolled_sprite = actor->sprite;
    if (scrolled_sprite->position.y < -(action->scroll_limit * 0x10000)) {
      scrolled_sprite->position.y = actor->y;
    }
    goto check_finish;
  case 2:
    is_scrolling_down = 1;
    if (action->is_new != 0) {
      action->is_new = 0;
      resets_down = action->resets_position;
      if (resets_down != 0) {
        actor->sprite->position.x = actor->x;
        actor->sprite->position.y = actor->y;
      }
    }
    position_down = (PositionDown **)&actor->sprite->position.y;
    *position_down = &(*position_down)[action->scroll_speed];
    scrolled_sprite = actor->sprite;
    if (scrolled_sprite->position.y >= 0x1000000 && scrolled_sprite->position.y - 0x1000000 > 0x3f0000) {
      scrolled_sprite->position.y = actor->y;
    }
    goto check_finish;
  case 5:
    if (action->is_new != 0) {
      action->is_new = 0;
      actor->sprite->blue = action->start_alpha * 0x10000;
      actor->sprite->unknown_50 = action->start_alpha * 0x10000;
      actor->sprite->unknown_60 = action->start_alpha * 0x10000;
      actor->sprite->unknown_70 = action->start_alpha * 0x10000;
      if (action->resets_position != 0) {
        fade_x = actor->x;
        actor->sprite->position.x = fade_x;
        fade_y = actor->y;
        actor->sprite->position.y = fade_y;
      }
    }
    if ((int)scene_frame <= action->end_frame) {
      fade_out_sprite = actor->sprite;
      if (fade_out_sprite->blue <= action->target_alpha * 0x10000) {
        fade_out_red = action->target_alpha * 0x10000;
        fade_out_green = fade_out_red;
        fade_out_blue = fade_out_red;
        fade_out_alpha = fade_out_red;
      } else {
        fade_out_red_value = &fade_out_sprite->blue;
        *fade_out_red_value -= action->fade_step;
        fade_out_green_value = &actor->sprite->unknown_50;
        *fade_out_green_value -= action->fade_step;
        fade_out_blue_value = &actor->sprite->unknown_60;
        *fade_out_blue_value -= action->fade_step;
        fade_out_alpha_value = &actor->sprite->unknown_70;
        *fade_out_alpha_value -= action->fade_step;
        fade_out_sprite = actor->sprite;
        fade_out_alpha = fade_out_sprite->blue;
        fade_out_red = 0x10000;
        fade_out_green = 0x10000;
        fade_out_blue = 0x10000;
      }
      fade_out_sprite->SetColour(fade_out_red, fade_out_green, fade_out_blue, fade_out_alpha);
      brightness = actor->sprite->blue;
      if (action->finish_frame != 0) {
        goto finish_scene;
      }
    } else {
      goto check_finish;
    }
    break;
  case 6:
    if ((int)frame <= action->end_frame) {
      if (action->is_new != 0) {
        action->is_new = 0;
        actor->sprite->blue = action->start_alpha * 0x10000;
        actor->sprite->unknown_50 = action->start_alpha * 0x10000;
        actor->sprite->unknown_60 = action->start_alpha * 0x10000;
        actor->sprite->unknown_70 = action->start_alpha * 0x10000;
        if (action->resets_position != 0) {
          grow_x = actor->x;
          actor->sprite->position.x = grow_x;
          grow_y = actor->y;
          actor->sprite->position.y = grow_y;
        }
      }
      fade_in_sprite = actor->sprite;
      if (fade_in_sprite->blue >= action->target_alpha * 0x10000) {
        fade_in_red = action->target_alpha * 0x10000;
        fade_in_green = fade_in_red;
        fade_in_blue = fade_in_red;
        fade_in_alpha = fade_in_red;
      } else {
        fade_in_red_value = &fade_in_sprite->blue;
        *fade_in_red_value += action->fade_step;
        fade_in_green_value = &actor->sprite->unknown_50;
        *fade_in_green_value += action->fade_step;
        fade_in_blue_value = &actor->sprite->unknown_60;
        *fade_in_blue_value += action->fade_step;
        fade_in_alpha_value = &actor->sprite->unknown_70;
        *fade_in_alpha_value += action->fade_step;
        fade_in_sprite = actor->sprite;
        fade_in_alpha = fade_in_sprite->blue;
        fade_in_red = 0x10000;
        fade_in_green = 0x10000;
        fade_in_blue = 0x10000;
      }
      fade_in_sprite->SetColour(fade_in_red, fade_in_green, fade_in_blue, fade_in_alpha);
      brightness = actor->sprite->blue;
      if (action->finish_frame != 0) {
        goto finish_scene;
      }
    } else {
      goto check_finish;
    }
    break;
  case 7:
    if (action->is_new != 0) {
      action->is_new = 0;
      actor->sprite->SetSize((int)action->origin_x, (int)action->origin_y, action->width, (int)action->height);
      sprite_width = action->width;
      draw_x = action->origin_x;
      draw_y = action->origin_y;
    }
    shrunk_width = sprite_width - action->size_step;
    sprite_width = shrunk_width;
    if (shrunk_width < action->size_limit) {
      sprite_width = action->size_limit;
    }
    is_resizing = 1;
    if (action->finish_frame == 0) {
      break;
    }
    goto finish_scene;
  case 8:
    if (action->is_new != 0) {
      action->is_new = 0;
      actor->sprite->SetSize((int)action->origin_x, (int)action->origin_y, action->width, (int)action->height);
      sprite_width = action->width;
      draw_x = action->origin_x;
      draw_y = action->origin_y;
    }
    grown_width = sprite_width + action->size_step;
    sprite_width = grown_width;
    if (grown_width > action->size_limit) {
      sprite_width = action->size_limit;
    }
    is_resizing = 1;
    if (action->finish_frame == 0) {
      break;
    }
    goto finish_scene;
  case 10:
    if (action->is_new != 0) {
      action->is_new = 0;
      if (action->unknown_90 != 0) {
        actor->sprite->SetAlpha(0);
      }
      unknown_150 = 0;
      index = 0;
      while (action->frame_count > index) {
        entry = &action->frames[index];
        index = (index + 1) & 255;
        if (entry->unknown_18 != 0) {
          entry->unknown_8 = NULL;
        } else {
          entry->unknown_8 = (int *)65500;
        }
      }
    }
    if ((int)scene_frame <= action->end_frame) {
      if (actor->action_count == 1) {
        x = actor->x;
        actor->sprite->position.x = x;
        position_y = (PositionY *)&actor->y;
        y = position_y->y;
        position_y->unknown_c->y = y;
      }
      if (action->finish_frame != 0) {
        goto finish_scene;
      }
    } else {
      goto check_finish;
    }
    break;
  case 12:
    if (action->is_new != 0) {
      action->is_new = 0;
      shake_strength = action->shake_strength / 3;
    }
    if ((int)scene_frame <= action->end_frame) {
      if (shake_strength > 0) {
        if (action->is_steady_shake == 0) {
          shake_decay = action->shake_decay;
          shake_strength -= shake_decay;
        }
        if (action->shake_mode == 0) {
          shake_count = shake_counter + 1;
          shake_counter = shake_count;
          shake_x = (int *)&actor->sprite->position;
          if ((shake_count & 1) == 0) {
            shaken_x = *shake_x + shake_strength;
          } else {
            shaken_x = *shake_x - shake_strength;
          }
          *shake_x = shaken_x;
        }
        if (action->shake_mode == 1) {
          shake_count_y = shake_counter + 1;
          shake_counter = shake_count_y;
          shake_y = &actor->sprite->position.y;
          if ((shake_count_y & 1) == 0) {
            shaken_y = *shake_y + shake_strength;
          } else {
            shaken_y = *shake_y - shake_strength;
          }
          *shake_y = shaken_y;
        }
        if (action->shake_mode == 2) {
          shake_count_both = shake_counter + 1;
          shake_counter = shake_count_both;
          if ((shake_count_both & 7) == 0) {
            shake_both_y = &actor->sprite->position.y;
            *shake_both_y += shake_strength;
            draw_y_down = &draw_y[shake_strength];
            draw_y = draw_y_down;
          } else {
            shake_phase = shake_count_both & -2147483641;
            if (shake_phase == 1) {
            shake_left:;
              shake_left_x = (int *)&actor->sprite->position;
              *shake_left_x -= shake_strength;
              new_draw_x = (CameraNode *)((int)draw_x - shake_strength);
              draw_x = new_draw_x;
            } else if (shake_phase == 2) {
            shake_right:;
              shake_right_x = (int *)&actor->sprite->position;
              *shake_right_x += shake_strength;
              new_draw_x = (CameraNode *)((int)draw_x + shake_strength);
              draw_x = new_draw_x;
            } else if (shake_phase != 3) {
              if (shake_phase != 4) {
                if (shake_phase == 5) {
                  shake_up_y = &actor->sprite->position.y;
                  *shake_up_y -= shake_strength;
                  draw_y_down = (char *)((int)draw_y - shake_strength);
                  draw_y = draw_y_down;
                } else {
                  switch (shake_phase) {
                  case 6:
                    goto shake_left;
                  case 7:
                    goto shake_right;
                  }
                }
              } else {
                goto shake_right;
              }
            } else {
              goto shake_left;
            }
          }
        }
      } else if (action->repeats_shake != 0) {
        shake_strength = action->shake_strength;
      }
      if (action->finish_frame != 0) {
        goto finish_scene;
      }
    } else {
      goto check_finish;
    }
    break;
  case 13:
    if (action->is_new != 0) {
      action->is_new = 0;
      actor->sprite->position.x = actor->x;
      actor->sprite->position.y = actor->y;
      action->moved_distance = 0;
      action->is_moving_forward = 1;
      action->is_moving_back = 0;
    }
    if (action->is_moving_forward != 0) {
      if (action->moved_distance > action->forward_distance) {
        action->moved_distance = 0;
        action->is_moving_forward = 0;
        action->is_moving_back = 1;
      }
      forward_y = &actor->sprite->position.y;
      *forward_y += action->forward_speed;
      forward_step = action->forward_speed;
      action->moved_distance += forward_step;
      if (is_resizing != 0) {
        draw_y_forward = draw_y;
        draw_y = &draw_y_forward[forward_step];
      }
    }
    if (action->is_moving_back != 0) {
      if (action->moved_distance < -action->back_distance) {
        action->moved_distance = 0;
        action->is_moving_back = 0;
        action->is_moving_forward = 1;
      }
      back_y = &actor->sprite->position.y;
      *back_y -= action->back_speed;
      back_step = action->back_speed;
      action->moved_distance -= back_step;
      if (is_resizing != 0) {
        draw_y_back = draw_y;
        draw_y = &draw_y_back[back_step];
      }
    }
    goto check_finish;
  case 14:
    if (action->is_new != 0) {
      action->is_new = 0;
      actor->sprite->position.x = actor->x;
      actor->sprite->position.y = actor->y;
      action->is_moving_back = 0;
      action->is_moving_forward = 1;
      action->moved_distance = 0;
    }
    if ((int)scene_frame <= action->end_frame) {
      if (action->is_moving_forward != 0) {
        if (action->moved_distance > action->forward_distance) {
          action->moved_distance = 0;
          action->is_moving_forward = 0;
          action->is_moving_back = 1;
        }
        swing_x = (int *)&actor->sprite->position;
        *swing_x += action->forward_speed;
        swing_step_x = action->forward_speed;
        action->moved_distance += swing_step_x;
        if (is_resizing != 0) {
          draw_position = draw_x;
          draw_x = (CameraNode *)((int)draw_position + swing_step_x);
        }
      }
      if (action->is_moving_back != 0) {
        if (action->moved_distance < -action->back_distance) {
          action->moved_distance = 0;
          action->is_moving_back = 0;
          action->is_moving_forward = 1;
        }
        back_x = (int *)&actor->sprite->position;
        *back_x -= action->back_speed;
        action->moved_distance -= action->back_speed;
        if (is_resizing != 0) {
          draw_position_back = draw_x;
          draw_step_back = action->forward_speed;
          draw_x = (CameraNode *)((int)draw_position_back - draw_step_back);
        }
      }
    }
    goto check_finish;
  case 15:
    if (action->is_new != 0) {
      action->is_new = 0;
      fade_alpha = action->start_alpha * 0x10000;
      actor->sprite->position.x = actor->x;
      actor->sprite->position.y = actor->y;
      actor->sprite->SetColour(0x10000, 0x10000, 0x10000, 0x10000);
    }
    if ((int)scene_frame <= action->end_frame) {
      if (fade_alpha > action->target_alpha * 0x10000) {
        alpha_out = fade_alpha - action->fade_step;
        fade_alpha = alpha_out;
      } else {
        alpha_out = 0;
      }
      top_bar->SetColour(0x10000, 0x10000, 0x10000, alpha_out);
      is_overlay_visible = 1;
      if (action->finish_frame != 0) {
        goto finish_scene;
      }
    } else {
    hide_overlay:;
      is_overlay_visible = 0;
      goto check_finish;
    }
    break;
  case 16:
    if ((int)frame > action->end_frame) {
      goto hide_overlay;
    }
    if (action->is_new != 0) {
      action->is_new = 0;
      fade_alpha = action->start_alpha * 0x10000;
      top_bar->position.x = actor->x;
      top_bar->position.y = actor->y;
      actor->sprite->position.x = actor->x;
      actor->sprite->position.y = actor->y;
      actor->sprite->SetColour(0x10000, 0x10000, 0x10000, 0x10000);
    }
    if (fade_alpha < action->target_alpha * 0x10000) {
      alpha_in = fade_alpha + action->fade_step;
      fade_alpha = alpha_in;
    } else {
      alpha_in = 0x10000;
    }
    top_bar->SetColour(0x10000, 0x10000, 0x10000, alpha_in);
    is_overlay_visible = 1;
    if (action->finish_frame == 0) {
      break;
    }
    goto finish_scene;
  case 17:
    if ((int)frame <= action->end_frame) {
      if (action->is_new != 0) {
        action->is_new = 0;
        fade_alpha = action->start_alpha * 0x10000;
        actor->sprite->position.x = actor->x;
        actor->sprite->position.y = actor->y;
        actor->sprite->SetColour(0x10000, 0x10000, 0x10000, 0x10000);
      }
      if (fade_alpha <= action->target_alpha * 0x10000) {
        alpha_down_now = action->target_alpha * 0x10000;
      } else {
        alpha_down = fade_alpha - action->fade_step;
        if (alpha_down > action->target_alpha * 0x10000) {
          fade_alpha = alpha_down;
        } else {
          fade_alpha = action->target_alpha * 0x10000;
        }
        alpha_down_now = fade_alpha;
      }
      top_bar->SetColour(0, 0, 0, alpha_down_now);
      is_overlay_visible = 1;
      if (action->finish_frame != 0) {
        goto finish_scene;
      }
    } else {
      goto check_finish;
    }
    break;
  case 18:
    if ((int)frame <= action->end_frame) {
      if (action->is_new != 0) {
        action->is_new = 0;
        fade_alpha = action->start_alpha * 0x10000;
        actor->sprite->position.x = actor->x;
        actor->sprite->position.y = actor->y;
        actor->sprite->SetColour(0x10000, 0x10000, 0x10000, 0x10000);
      }
      if (fade_alpha < action->target_alpha * 0x10000) {
        alpha_up = fade_alpha + action->fade_step;
        if (alpha_up < 0x10000) {
          fade_alpha = alpha_up;
        } else {
          fade_alpha = action->target_alpha * 0x10000;
        }
        alpha_up_now = fade_alpha;
        top_bar->SetColour(0, 0, 0, alpha_up_now);
      } else if (is_overlay_visible != 0) {
        alpha_up_now = action->target_alpha * 0x10000;
        top_bar->SetColour(0, 0, 0, alpha_up_now);
      }
      is_overlay_visible = 1;
      if (action->finish_frame != 0) {
        goto finish_scene;
      }
    } else {
      goto check_finish;
    }
    break;
  case 3:
  case 4:
  case 9:
  case 11:
    goto check_finish;
  }
}

void Cutscene::Destroy(int should_free) {
  Sprite **empty;
  Sprite **images;

  Free();
  empty = NULL;
  ((TextFile *)((int)this + 48))->Destroy(0);
  AT(int, this, 0) = (int)Cutscene_methods;
  images = this->images;
  if (images != NULL) {
    images = (Sprite **)FREE(images);
    this->images = empty;
  }
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

Cutscene::~Cutscene() {
  Sprite **images;

  images = this->images;
  if (images != NULL) {
    FREE(images);
    this->images = NULL;
    images = NULL;
  }
}

Tenenbaum::Tenenbaum(char *name) : Entity(name) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int vector[2];
    int animation_name;
  } together;
  auto &vector = together.vector;
  auto &animation_name = together.animation_name;
#else
  int animation_name;
  int vector[2];
#endif
  char *path;
  AnimatedModel *scene_model;
  AnimatedModel *model_again;
  AnimatedModel *model_third;
  AnimatedModel *model_fourth;
  AnimatedModel *hand_model;
  int hand_name_data;
  int body_name_data;

  SetType(18);
  scene_model = new AnimatedModel(GetApp()->game->engine);
  this->scene_model = scene_model;
  *vector = 0x10000;
  vector[1] = 0;
  animation_name = 0;
  scene_model->right.Copy2((Vec3 *)vector);
  model_again = this->scene_model;
  *vector = 0;
  vector[1] = 0;
  animation_name = 0x10000;
  model_again->forward.Copy2((Vec3 *)vector);
  model_third = this->scene_model;
  *vector = 0;
  vector[1] = 0x10000;
  animation_name = 0;
  model_third->up.Copy2((Vec3 *)vector);
  model_fourth = this->scene_model;
  position = (Vec3 *)(int)&model_fourth->position;
  right = (Vec3 *)(int)&model_fourth->right;
  facing = (Vec3 *)(int)&model_fourth->forward;
  is_playing = 0;
  model_fourth->Load("tennenbaum_cut_scene_tennenbaum.m3d");
  hand_model = new AnimatedModel(GetApp()->game->engine);
  animated_model = hand_model;
  hand_model->Load("hand_alert.m3d");
  *vector = (int)"tennenbaum_cut_scene_hand.a3d";
  vector[1] = 0;
  path = "tennenbaum_cut_scene_hand.a3d";
  ((String *)&animation_name)->AssignLimited((ImageSource *)&path, 0);
  if (vector[1] != 0) {
    operator delete[]((void *)*vector);
  }
  animated_model->AddAnimationName((String *)&animation_name);
  hand_name_data = animation_name;
  FREE(hand_name_data);
  is_active = 0;
  is_visible = 0;
  *vector = (int)"tennenbaum_cut_scene_tennenbaum.a3d";
  vector[1] = 0;
  path = "tennenbaum_cut_scene_tennenbaum.a3d";
  ((String *)&animation_name)->AssignLimited((ImageSource *)&path, 0);
  if (vector[1] != 0) {
    operator delete[]((void *)*vector);
  }
  this->scene_model->AddAnimationName((String *)&animation_name);
  body_name_data = animation_name;
  FREE(body_name_data);
}

int Tenenbaum::HandleMessage(EntityMessage *message, int) {
  if (*(unsigned char *)&message->kind == 48) {
    animated_model->PlayAnimationSlot(0, 0);
    is_visible = 1;
  }
  return 1;
}

int Tenenbaum::Render() {
  App *app;
  App *app2;

  if (GetApp()->game->level->player->is_controls_locked != 0) {
    app = GetApp();
    app->game->renderer->DrawScaledModel(scene_model, 1);
  }
  if (is_visible != 0) {
    app2 = GetApp();
    app2->game->renderer->DrawScaledModel(animated_model, 1);
  }
  return 1;
}

int Tenenbaum::Reset() { return 0; }

int Tenenbaum::Update(BaseEngine *) {
  if (is_playing != 0) {
    scene_model->Update(0, 1);
    is_active = 1;
    if (scene_model->IsAnimationFinished(1, 0) != 0) {
      is_active = 0;
      is_solid = 0;
    }
    if (is_visible != 0) {
      if (animated_model->IsAnimationFinished(1, 0) != 0) {
        is_visible = 0;
      }
      animated_model->Update(0, 1);
    }
  }
  return 1;
}

int Tenenbaum::UpdateFloorHeight() {}

Tenenbaum::~Tenenbaum() {
  if (scene_model != NULL) {
    delete scene_model;
    scene_model = NULL;
  }
  if (animated_model != NULL) {
    delete animated_model;
    animated_model = NULL;
  }
}

// Draws each line of text during its time span, fading it in and out.
void Cutscene::DrawSubtitles(SubtitleBlock *lines, int frame) {
  char text[256];
  unsigned int i;
  int offset;
  Line2 *line;
  int is_shown;
  signed char is_started;
  int *alpha;
  int old_alpha;
  Line2 *fade_out_line;
  short end_frame;
  int current_alpha;
  int *fade_alpha;
  int old_fade_alpha;
  Line2 *draw_line;
  char *source;
  unsigned char scene_id;
  unsigned char style;
  App *app;
  unsigned int screen_width;
  int text_x;
  App *app2;
  App *app3;
  unsigned int other_width;
  TextDrawer *drawer;
  int text_y;
  int align;

  for (i = 0; lines->unknown_88 > i; i = (i + 1) & 255) {
    offset = i * 8 - i;
    line = (Line2 *)((int)lines->unknown_8c + offset * 4);
    is_shown = line->is_shown_2;
    is_started = is_shown >= 0;
    if (is_shown != 0) {
      is_shown = line->is_shown;
      frame = (int)scene_frame;
      is_started = is_shown >= frame;
    }
    if (!is_started && is_shown + 5 >= frame && line->alpha < 65500) {
      alpha = &line->alpha;
      old_alpha = *alpha;
      *alpha = old_alpha + 13100;
    }
    fade_out_line = (Line2 *)((int)lines->unknown_8c + offset * 4);
    if (fade_out_line->unknown_14 != 0) {
      end_frame = fade_out_line->end_frame;
      if (end_frame - 5 <= (int)scene_frame && end_frame > (int)scene_frame) {
        current_alpha = fade_out_line->alpha;
        if (current_alpha > 0) {
          fade_alpha = &fade_out_line->alpha;
          old_fade_alpha = *fade_alpha;
          *fade_alpha = old_fade_alpha - 13100;
        }
      }
    }
    draw_line = (Line2 *)((int)lines->unknown_8c + offset * 4);
    frame = draw_line->is_shown;
    if (frame < (int)scene_frame) {
      frame = draw_line->end_frame;
      if (frame > (int)scene_frame) {
        source = draw_line->source;
        if (source != NULL) {
          source = &source[8];
        }
        SPRINTF(text, source);
        scene_id = *(signed char *)&this->scene_id;
        if (scene_id <= 21) {
          style = *(signed char *)&phase;
          if (style == 1) {
            app = GetApp();
            screen_width = app->game->engine->renderer->GetWidth();
            text_x = (int)(screen_width + (screen_width >> 31)) >> 1;
            app2 = GetApp();
            drawer = app2->game->text;
            text_y = *(int *)((int)lines->unknown_8c + offset * 4 + 4) + 20;
            align = 1;
          } else {
            goto check_centered;
          }
        } else {
        check_centered:;
          if (scene_id > 1 && phase == 2) {
            app3 = GetApp();
            other_width = app3->game->engine->renderer->GetWidth();
            text_x = (int)(other_width + (other_width >> 31)) >> 1;
            app2 = GetApp();
            drawer = app2->game->text;
            text_y = *(int *)((int)lines->unknown_8c + offset * 4 + 4) + 20;
            align = 1;
          } else {
            align = 0;
            drawer = GetApp()->game->text;
            text_y = *(int *)((int)lines->unknown_8c + offset * 4 + 4) + 20;
            text_x = *(int *)((int)lines->unknown_8c + offset * 4);
          }
        }
        drawer->DrawText(text, text_x, text_y, 21, align);
      }
    }
  }
}

// Draws the story slides between levels: pictures, subtitles, sliding boxes and the button prompts.
void Cutscene::Render(AnyData *font) {
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_d;
  unsigned char box_phase;
  int lower_y;
  int upper_y;
  unsigned char scene;
  int panel_index;
  signed char is_box_due;
  unsigned char late_phase;
  unsigned char end_phase;
  App *app;
  App *app2;
  int next_blink;
  int flash_alpha;
  unsigned char flash_phase;
  int end_flash_alpha;
  App *app3;
  int sphere_height;
  App *app4;
  int sphere_width;
  TextDrawer *sphere_text;
  App *app5;
  int swim_height;
  App *app6;
  int swim_width;
  TextDrawer *swim_text;
  App *app7;
  int ok_height;
  App *app8;
  int ok_width;
  TextDrawer *ok_text;
  unsigned char lighthouse_phase;
  App *app9;
  int lighthouse_height;
  App *app10;
  int lighthouse_width;
  TextDrawer *lighthouse_text;
  App *app11;
  int skip_height;
  App *app12;
  int skip_width;
  TextDrawer *skip_text;
  int panel_offset;
  Camera *panel;
  Quad *sprite;
  Camera *source_panel;
  int right;
  int left;
  int bottom;
  int top;
  int blink_count;
  int unused_time;
  Camera *scroll_panel;
  int up_y;
  int up_y_again;
  int down_y;
  int down_y_again;
  Camera *intro_panel;
  unsigned int i;
  unsigned char scene_kind;
  signed char has_border;
  App *app13;
  App *app14;
  App *app15;
  int screen_width;
  App *app16;
  int shimmer;
  Camera *text_panel;
  unsigned int j;
  int unused_frame;

#ifdef PC
  SceneView scene_view;
#endif
  if (scene_id >= 12 && scene_id <= 20) {
    box_phase = *(signed char *)&phase;
    if (box_phase == 1) {
      corner_a.y = box_y - 0xa0000;
      corner_a.x = 0x140000;
      corner_a.z = 0;
      lower_y = box_y;
      corner_b.x = 0x140000;
      corner_b.y = lower_y + 0x870000;
      corner_b.z = 0;
      corner_c.y = box_y - 0xa0000;
      corner_c.x = 0xdc0000;
      corner_c.z = 0;
      upper_y = box_y;
      corner_d.x = 0xdc0000;
      corner_d.y = upper_y + 0x870000;
      corner_d.z = 0;
      box_quad->SetScale(0x10000, 0x10000, 0x10000);
      box_quad->SetColour(33280, 19456, 13312, 0x10000);
      box_quad->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
      box_quad->is_blended = 0;
      box_quad->Render();
    }
  }
  panel_index = 0;
  for (;;) {
    scene = *(signed char *)&scene_id;
    if (((Scenes *)scenes)[scene].unknown_4 <= panel_index) {
      break;
    }
    panel_offset = 11 * panel_index;
    panel = (Camera *)((int)((Scenes *)scenes)[scene].unknown_0 + panel_offset * 4);
    if (*(short *)&panel->unknown_4.last_row < (int)scene_frame && AT(short, panel, 38) > (int)scene_frame) {
      sprite = (Quad *)panel->unknown_4.w;
      sprite->SetTextureRect(panel->unknown_4.m_3 * 0x10000, panel->unknown_4.scale_y * 0x10000,
                             panel->unknown_4.sin_x * 0x10000, panel->unknown_4.unknown_1c * 0x10000);
      if (scene_id == 18) {
        sprite->SetColour(0x10000, 0x10000, 0x10000, 0x10000);
      }
      source_panel = (Camera *)((int)((Scenes *)scenes)[scene_id].unknown_0 + panel_offset * 4);
      right = source_panel->unknown_4.sin_x;
      left = source_panel->unknown_4.m_3;
      bottom = source_panel->unknown_4.unknown_1c;
      top = source_panel->unknown_4.scale_y;
      if (is_resizing != 0) {
        sprite->SetRect((int)draw_x, (int)draw_y, (unsigned int)sprite_width, (int)sprite_width - 0x730000);
      } else {
        sprite->SetSize(sprite->position.x, sprite->position.y, right * 0x10000 - left * 0x10000,
                        bottom * 0x10000 - top * 0x10000);
      }
      if (unknown_50c != 0 && ((scene_id != 22 && scene_id != 3 && scene_id != 4) || phase != 1)) {
        blink_count = this->blink_count;
        this->blink_count = blink_count + 1;
        if (blink_count == 4) {
          unknown_50c = 0;
        }
      } else {
        sprite->SpriteRender(0);
      }
      if (is_scrolling_down != 0) {
        scroll_panel = (Camera *)((int)((Scenes *)scenes)[scene_id].unknown_0 + panel_offset * 4);
        sprite->SetTextureRect(scroll_panel->unknown_4.m_3 * 0x10000, scroll_panel->unknown_4.scale_y * 0x10000,
                               scroll_panel->unknown_4.sin_x * 0x10000,
                               scroll_panel->unknown_4.unknown_1c * 0x10000 - 0x10000);
        up_y = sprite->position.y - 0x7c0000;
        sprite->position.y = up_y;
        sprite->SetSize(sprite->position.x, up_y, 0xf00000, 8192000);
        sprite->SpriteRender(0);
        up_y_again = sprite->position.y - 0x7c0000;
        sprite->position.y = up_y_again;
        sprite->SetSize(sprite->position.x, up_y_again, 0xf00000, 8192000);
        sprite->SpriteRender(0);
        sprite->position.y += 0xf80000;
      }
      if (is_scrolling_up != 0) {
        down_y = sprite->position.y + 0x7c0000;
        sprite->position.y = down_y;
        sprite->SetSize(sprite->position.x, down_y, 0xf00000, 8192000);
        sprite->SpriteRender(0);
        down_y_again = sprite->position.y + 0x7c0000;
        sprite->position.y = down_y_again;
        sprite->SetSize(sprite->position.x, down_y_again, 0xf00000, 8192000);
        sprite->SpriteRender(0);
        sprite->position.y -= 0xf80000;
      }
      if (scene_id == 0) {
        if (phase == 1) {
          for (i = 0; *(unsigned char *)&(
                           intro_panel = (Camera *)((int)((Scenes *)scenes)[scene_id].unknown_0 + panel_offset * 4))
                           ->unknown_4.m_2 > i;
               i = (i + 1) & 255) {
            DrawSubtitles((SubtitleBlock *)((int)intro_panel->unknown_4.m_4 + 37 * i * 4), unused_time);
          }
        } else {
          goto draw_fade;
        }
      }
      scene_kind = *(signed char *)&scene_id;
      has_border = scene_kind >= 11;
      if (scene_kind != 11) {
        has_border = scene_kind >= 21;
      }
      if (has_border && phase == 1 && (scene_kind != 23 || (int)scene_frame <= 125)) {
        border_sprite->SetTextureRect(0, 0, 0xce0000, 0x870000);
        border_sprite->SetSize(0, 0x470000, 0xf00000, 8192000);
        border_sprite->SpriteRender(0);
      }
    draw_fade:;
      if (is_overlay_visible != 0) {
        corner_a.x = 0;
        corner_a.y = 0;
        corner_a.z = 0;
        app13 = GetApp();
        corner_b.y = app13->game->renderer->GetHeight() * 0x10000;
        corner_b.x = 0;
        corner_b.z = 0;
        app14 = GetApp();
        corner_c.x = app14->game->renderer->GetWidth() * 0x10000;
        corner_c.y = 0;
        corner_c.z = 0;
        app15 = GetApp();
        screen_width = app15->game->renderer->GetWidth();
        app16 = GetApp();
        corner_d.y = app16->game->renderer->GetHeight() * 0x10000;
        corner_d.z = 0;
        corner_d.x = screen_width * 0x10000;
        top_bar->SetScale(0x10000, 0x10000, 0x10000);
        top_bar->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
        top_bar->blend_mode = 1;
        if (phase == 2) {
          if (scene_id != 0) {
            GetApp()->game->text->Flush(1);
            top_bar->Render();
          }
        } else {
          GetApp()->game->text->Flush(1);
          top_bar->Render();
        }
      }
    }
    shimmer = this->shimmer + 500;
    this->shimmer = shimmer;
    if (shimmer > 0x10000) {
      this->shimmer = 0;
    }
    GetApp()->game->text->Flush(1);
    if (scene_id != 0) {
      for (j = 0;
           *(unsigned char *)&(text_panel = (Camera *)((int)((Scenes *)scenes)[scene_id].unknown_0 + panel_offset * 4))
                ->unknown_4.m_2 > j;
           j = (j + 1) & 255) {
        DrawSubtitles((SubtitleBlock *)((int)text_panel->unknown_4.m_4 + 37 * j * 4), unused_frame);
      }
    }
    panel_index++;
  }
  if (unknown_4f4 != 0) {
    brightness = 0x10000;
    unknown_4f4 = 0;
    is_overlay_visible = 0;
    is_resizing = 0;
    is_scrolling_down = 0;
    is_scrolling_up = 0;
    draw_y = NULL;
    draw_x = NULL;
    unknown_50c = 1;
    this->blink_count = 0;
  }
  if (scene == 11) {
    is_box_due = (int)scene_frame == 60;
    if ((int)scene_frame >= 60) {
      is_box_due = phase == 1;
    }
    if (is_box_due) {
      if (box_y > 0x470000) {
        box_y -= 0x50000;
      }
      if (box_y < 0x470000) {
        box_y = 0x470000;
      }
      corner_a.y = box_y;
      corner_a.z = 0;
      corner_a.x = 0x140000;
      corner_b.y = box_y + 8192000;
      corner_b.z = 0;
      corner_b.x = 0x140000;
      corner_c.y = box_y;
      corner_c.z = 0;
      corner_c.x = 0xdc0000;
      corner_d.y = box_y + 8192000;
      corner_d.z = 0;
      corner_d.x = 0xdc0000;
      box_quad->SetScale(0x10000, 0x10000, 0x10000);
      box_quad->SetColour(33280, 19456, 13312, 0);
      box_quad->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
      box_quad->blend_mode = 1;
      box_quad->is_blended = 0;
      box_quad->Render();
    } else {
    draw_bottom_bar:;
      corner_a.y = 0xc30000;
      corner_a.x = 0;
      corner_a.z = 0;
      app = GetApp();
      corner_b.y = (app->game->renderer->GetHeight() + 50) << 16;
      corner_b.x = 0;
      corner_c.x = 0xf00000;
      corner_c.y = 0xc30000;
      corner_b.z = 0;
      corner_c.z = 0;
      app2 = GetApp();
      corner_d.y = (app2->game->renderer->GetHeight() + 50) << 16;
      corner_d.z = 0;
      corner_d.x = 0xf00000;
      bar_quad->SetScale(0x10000, 0x10000, 0x10000);
      bar_quad->SetColour(0, 0, 0, 0x10000);
      bar_quad->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
      bar_quad->blend_mode = 1;
      bar_quad->Render();
      if (scene_id != 6 && scene_id != 7 && phase == 1) {
      draw_top_bar:;
        corner_a.x = 0;
        corner_a.y = 0;
        corner_a.z = 0;
        corner_b.z = 0;
        corner_d.x = 0xf00000;
        corner_c.x = 0xf00000;
        corner_d.z = 0;
        corner_d.y = 0x480000;
        corner_b.y = 0x480000;
        corner_b.x = 0;
        corner_c.y = 0;
        corner_c.z = 0;
        bar_quad->SetScale(0x10000, 0x10000, 0x10000);
        bar_quad->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
        bar_quad->blend_mode = 1;
        GetApp()->game->text->Flush(1);
        bar_quad->Render();
      }
      goto draw_flash;
    }
  }
  if (scene_id == 21) {
    if ((int)scene_frame <= 25) {
      late_phase = *(signed char *)&phase;
      if (late_phase == 1) {
        if (box_y < 0xc40000) {
          box_y += 0x50000;
        }
        if (box_y > 0xc40000) {
          box_y = 0xc40000;
        }
        corner_a.y = box_y;
        corner_a.z = 0;
        corner_a.x = 0x140000;
        corner_b.y = box_y + 8192000;
        corner_b.z = 0;
        corner_b.x = 0x140000;
        corner_c.y = box_y;
        corner_c.z = 0;
        corner_c.x = 0xdc0000;
        corner_d.y = box_y + 8192000;
        corner_d.z = 0;
        corner_d.x = 0xdc0000;
        box_quad->SetScale(0x10000, 0x10000, 0x10000);
        box_quad->SetColour(33280, 19456, 13312, 0);
        box_quad->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
        box_quad->blend_mode = 1;
        box_quad->is_blended = 0;
        box_quad->Render();
      } else {
        goto draw_bottom_bar;
      }
    } else {
      goto draw_bottom_bar;
    }
  }
  if (scene_id == 22) {
    end_phase = *(signed char *)&phase;
    if (end_phase == 1) {
      goto draw_top_bar;
    }
  }
  goto draw_bottom_bar;
draw_flash:;
  next_blink = blink_counter + 1;
  blink_counter = next_blink;
  if (next_blink > 100) {
    blink_counter = 0;
  }
  switch (scene_id) {
  case 12:
  case 14:
  case 16:
  case 18:
    if (phase != 1 || blink_counter % 3 < 1 || (AEE_GETTIMEMS() & 1) != 0) {
      break;
    }
    corner_c.y = 0x510000;
    corner_a.z = 0;
    corner_c.x = 0xc80000;
    corner_a.y = 0x510000;
    corner_a.x = 0x330000;
    corner_b.y = 0xba0000;
    corner_b.z = 0;
    corner_b.x = 0x330000;
    corner_d.x = 0xc80000;
    corner_d.y = 0xba0000;
    corner_c.z = 0;
    corner_d.z = 0;
    flash_alpha = 8192;
    bar_quad->SetScale(0x10000, 0x10000, 0x10000);
    bar_quad->SetColour(0, 0, 0, flash_alpha);
    bar_quad->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
    bar_quad->blend_mode = 1;
    bar_quad->is_blended = 1;
    bar_quad->Render();
    bar_quad->is_blended = 0;
    bar_quad->SetColour(0, 0, 0, 16384);
    break;
  }
  if (scene_id == 20) {
    if ((int)scene_frame <= 70) {
      flash_phase = *(signed char *)&phase;
      if (flash_phase == 1 && blink_counter % 3 >= 1) {
        if ((AEE_GETTIMEMS() & 1) == 0) {
          corner_c.y = 0x510000;
          corner_a.z = 0;
          corner_c.x = 0xc80000;
          corner_a.y = 0x510000;
          corner_a.x = 0x330000;
          corner_b.y = 0xba0000;
          corner_b.z = 0;
          corner_b.x = 0x330000;
          corner_d.x = 0xc80000;
          corner_d.y = 0xba0000;
          corner_c.z = 0;
          corner_d.z = 0;
          end_flash_alpha = 8192;
          bar_quad->SetScale(0x10000, 0x10000, 0x10000);
          bar_quad->SetColour(0, 0, 0, end_flash_alpha);
          bar_quad->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
          bar_quad->blend_mode = 1;
          bar_quad->is_blended = 1;
          bar_quad->Render();
          bar_quad->is_blended = 0;
          bar_quad->SetColour(0, 0, 0, 16384);
        }
      } else {
        goto draw_skip_hint;
      }
    } else {
      goto draw_skip_hint;
    }
  }
  if (scene_id == 10) {
    if (phase == 1 && (int)scene_frame >= 20) {
      app3 = GetApp();
      sphere_height = app3->game->engine->renderer->GetHeight();
      app4 = GetApp();
      sphere_width = app4->game->engine->renderer->GetWidth();
      sphere_text = GetApp()->game->text;
      corner_d.x = 1;
      sphere_text->DrawText("PRESS OK TO ENTER BATHYSPHERE", sphere_width - 45, sphere_height - 54, 21, corner_d.x);
    } else {
      goto draw_skip_hint;
    }
  }
  if (scene_id == 5) {
    if (phase == 1 && (int)scene_frame >= 20) {
      app5 = GetApp();
      swim_height = app5->game->engine->renderer->GetHeight();
      app6 = GetApp();
      swim_width = app6->game->engine->renderer->GetWidth();
      swim_text = GetApp()->game->text;
      corner_d.x = 1;
      swim_text->DrawText("PRESS UP TO SWIM UP", swim_width - 45, swim_height - 54, 21, corner_d.x);
    } else {
      goto draw_skip_hint;
    }
  }
  if (scene_id == 4) {
    if (phase == 1 && (int)scene_frame >= 1) {
      app7 = GetApp();
      ok_height = app7->game->engine->renderer->GetHeight();
      app8 = GetApp();
      ok_width = app8->game->engine->renderer->GetWidth();
      ok_text = GetApp()->game->text;
      corner_d.x = 1;
      ok_text->DrawText("PRESS OK", ok_width - 45, ok_height - 54, 21, corner_d.x);
    } else {
      goto draw_skip_hint;
    }
  }
  if (scene_id == 6) {
    lighthouse_phase = *(signed char *)&phase;
    if (lighthouse_phase == 1 && (int)scene_frame >= 20) {
      app9 = GetApp();
      lighthouse_height = app9->game->engine->renderer->GetHeight();
      app10 = GetApp();
      lighthouse_width = app10->game->engine->renderer->GetWidth();
      lighthouse_text = GetApp()->game->text;
      corner_d.x = 1;
      lighthouse_text->DrawText("PRESS OK TO SWIM TO LIGHTHOUSE", lighthouse_width - 45, lighthouse_height - 54, 21,
                                corner_d.x);
    }
  }
draw_skip_hint:;
  app11 = GetApp();
  skip_height = app11->game->engine->renderer->GetHeight();
  app12 = GetApp();
  skip_width = app12->game->engine->renderer->GetWidth();
  skip_text = GetApp()->game->text;
  corner_d.x = 0;
#ifdef PC
  HudAnchor anchor(HUD_END, HUD_END);
#endif
  skip_text->DrawText("SKIP [RSK]", skip_width - 62, skip_height - 20, 21, corner_d.x);
}

Vec3 *CutscenePath_AddPoint(Path *path, Point2 *point, int track) {
  Copy2 copy;
  AnyData *y;
  int z;
  TrackData *track_data;
  unsigned int capacity;
  unsigned int needed;
  unsigned int new_capacity;
  int count;

  y = point->angle_x_2;
  z = point->z;
  track_data = (TrackData *)((int)path + track * 28);
  copy.angle_x = point->angle_x;
  copy.angle_x_2 = y;
  copy.z = z;
  capacity = track_data->capacity;
  needed = track_data->count + 1;
  if (capacity < needed) {
    new_capacity = capacity + track_data->unknown_94;
    track_data->capacity = new_capacity;
    if (new_capacity < needed) {
      track_data->capacity = needed;
    }
    track_data->offset = (Vec3 *)REALLOC(track_data->offset, 12 * track_data->capacity);
  }
  count = track_data->count;
  track_data->count = count + 1;
  track_data->offset[count].Copy2((Vec3 *)&copy);
  track_data->unknown_9c = AT(short, track_data, 140);
  return path->offset.Copy2(path->offset_2);
}

void CutscenePath_SetTrackTarget(Path *path, char *name, int track, int mode) {
  TrackData *track_data;

  track_data = (TrackData *)((int)path + track * 28);
  track_data->unknown_98 = GetApp()->game->FindEntityByName(name);
  track_data->mode = mode;
}

void CutsceneCue_Destroy(int cue, int should_free) {
  Quad *quads;

  quads = (Quad *)Array_Destruct(cue + 192, cue + 144, -16, (int)CutsceneQuad_Destroy);
  if (should_free != 0) {
    operator delete((void *)cue);
    return;
  }
  return;
}

void Cutscene::Free() {
  int i;
  unsigned int j;
  unsigned int k;
  TrackEntries *layers;
  int layer_offset;
  Layer *layer;
  unsigned int m;
  Commands *commands;
  int command_offset;
  Command *command;
  TrackEntries *command_data;
  ImageSlot *image_slot;
  ImageSlot *image_slot_again;

  if (box_quad != NULL) {
    delete box_quad;
    box_quad = NULL;
  }
  if (unknown_4e8 != NULL) {
    VCALL(unknown_4e8, OBJECT_DESTROY)(unknown_4e8, 1);
    unknown_4e8 = NULL;
  }
  for (i = 0; image_count > i; i = (i + 1) & 255) {
    image_slot = (ImageSlot *)&images[i];
    if (image_slot->images != NULL) {
      delete image_slot->images;
      image_slot_again = (ImageSlot *)&images[i];
      image_slot_again->images = NULL;
    }
  }
  images_size = 0;
  for (j = 0; scene_count > j; j = (j + 1) & 255) {
    for (k = 0; ((Block181 *)scenes)[j].unknown_4 > k; k = (k + 1) & 255) {
      layer_offset = 11 * k;
      for (m = 0; (layer = (Layer *)((int)((Block181 *)scenes)[j].entries + layer_offset * 4))->unknown_c > m;
           m = (m + 1) & 255) {
        command_offset = 37 * m;
        command = (Command *)((int)layer->commands + command_offset * 4);
        if (command->unknown_8 == 10) {
          command_data = command->entries;
          if (command_data != NULL) {
            Array_Delete((int)command_data, 28, (int)CutsceneText_Destroy, 0);
            *(int *)(*(int *)((int)((Block181 *)scenes)[j].entries + layer_offset * 4 + 40) + command_offset * 4 +
                     140) = 0;
          }
        }
      }
      commands = (Commands *)*(int *)((int)((Block181 *)scenes)[j].entries + layer_offset * 4 + 40);
      if (commands != NULL) {
        operator delete[]((void *)(int)commands);
        *(int *)((int)((Block181 *)scenes)[j].entries + layer_offset * 4 + 40) = 0;
      }
    }
    layers = ((Block181 *)scenes)[j].entries;
    if (layers != NULL) {
      Array_Delete((int)layers, 44, (int)CutsceneLayer_Destroy, 0);
      ((Block181 *)scenes)[j].entries = NULL;
    }
  }
  if (scenes != NULL) {
    operator delete[]((void *)(int)scenes);
    scenes = NULL;
  }
  if (border_sprite != NULL) {
    delete border_sprite;
    border_sprite = NULL;
  }
  if (bar_quad != NULL) {
    delete bar_quad;
    bar_quad = NULL;
  }
  if (top_bar != NULL) {
    delete top_bar;
    top_bar = NULL;
  }
  if (background_2 != NULL) {
    delete background_2;
    background_2 = NULL;
  }
  unknown_14 = 0;
  image_count = 0;
  scene_id = 0;
  scenes = NULL;
  is_finished = 0;
  scene_frame = NULL;
  is_scene_done = 0;
  scene_count = 0;
}

CutsceneStep *CutsceneStep_Create(CutsceneStep *step) {
  if (step == NULL) {
    step = (CutsceneStep *)operator new(208);
    if (step == NULL) {
      step = NULL;
      return step;
    }
  }
  Array_Construct((int)step + 160, (int)step + 208, 16, (int)CutsceneQuad_Create);
  return step;
}

void CutsceneText_Destroy(int text, int free_self) {
  int result;

  String_Destroy((String *)(text + 12), 0);
  if (free_self != 0) {
    operator delete((void *)text);
    return;
  }
  return;
}

int SoundPlayer::StopSlot(int) {
  ((Block115 *)media)->unknown_0->callback(media);
  playing_buffer->unknown_4 = 2;
  return 2;
}
