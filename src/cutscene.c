// Reads cutscene scripts and plays them.

#include "bioshock.h"

Cutscene *Cutscene_Create(Cutscene *cutscene) {
  if (cutscene == NULL) {
    cutscene = (Cutscene *)operator_new(1300);
    if (cutscene == NULL) {
      cutscene = NULL;
      return cutscene;
    }
  }
  cutscene->methods = (int)Cutscene_methods;
  cutscene->images_grow_by = 16;
  cutscene->images_capacity = 0;
  cutscene->images = MALLOC(0);
  cutscene->images_size = 0;
  TextFile_Create((TextFile *)((int)cutscene + 48));
  return cutscene;
}

// Reads a cutscene script: its pictures, then every scene, the people in it and what each one does over time.
void Cutscene_Load(Cutscene *cutscene, char *file_name) {
  int sprite_name;
  int name_text[3];
  char line[984];
  int actor_name;
  int name_buffer[4];
  int index;
  Entry4 *entry;
  int flag_index;
  Quad *new_background;
  int old_text;
  Background *new_background_2;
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
  Images *image;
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
    cutscene->cutscene_number = 1;
  } else {
    if (STRCMP(file_name, "cutscene2_8800.txt") == 0) {
      number = 2;
    } else if (STRCMP(file_name, "cutscene3_8800.txt") == 0) {
      number = 3;
    } else {
      number = 99;
    }
    *(signed char *)&cutscene->cutscene_number = number;
  }
  cutscene->scene_index = 0;
  first_counter = &cutscene->is_finished;
  *first_counter = 0;
  second_counter = &cutscene->shake_counter;
  *second_counter = 0;
  third_counter = &cutscene->is_scene_done;
  *third_counter = 0;
  cutscene->is_scrolling_down = 0;
  cutscene->is_scrolling_up = 0;
  index = 0;
  do {
    entry = (Entry4 *)((int)cutscene + index * 4);
    entry->unknown_1ac = 0;
    index++;
    entry->unknown_33c = 0;
  } while (index < 100);
  flag_index = 0;
  do {
    *(int *)((int)cutscene + flag_index * 4 + 344) = 1;
    flag_index++;
  } while (flag_index < 19);
  cutscene->brightness = 0x10000;
  cutscene->sprite_width = 0;
  cutscene->unknown_358 = 1;
  new_background = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
  cutscene->background = new_background;
  sprite_name = 0;
  name_text[1] = (int)"cutscene1_4_5.png";
  name_text[2] = 0;
  *name_text = (int)"cutscene1_4_5.png";
  String_AssignLimited((String *)&sprite_name, (ImageSource *)name_text, 0);
  if (name_text[2] != 0) {
    operator_delete_array(name_text[1]);
  }
  VCALL(new_background, QUAD_LOAD_TEXTURE)(new_background, &sprite_name, 0);
  old_text = sprite_name;
  FREE(old_text);
  cutscene->background->is_blended = 1;
  new_background_2 = (Background *)Sprite_Create(NULL, GetApp()->game->engine);
  cutscene->background_2 = new_background_2;
  name_text[1] = (int)"cutsene_bg2.png";
  name_text[2] = 0;
  *name_text = (int)"cutsene_bg2.png";
  String_AssignLimited((String *)&sprite_name, (ImageSource *)name_text, 0);
  if (name_text[2] != 0) {
    operator_delete_array(name_text[1]);
  }
  VCALL(new_background_2, 12)(new_background_2, &sprite_name, 0);
  old_text2 = sprite_name;
  FREE(old_text2);
  cutscene->background_2->unknown_b8 = 1;
  PathNode_Reset((Node2 *)((int)cutscene + 48));
  if (TextFile_Open((TextFile *)((int)cutscene + 48), file_name) != NULL) {
    TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
    image_index = 0;
    cutscene->image_count = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
    for (; cutscene->image_count > image_index; image_index = (image_index + 1) & 255) {
      TextFile_ReadLine((TextFile *)((int)cutscene + 48), line, 100);
      image = (Images *)Sprite_Create(NULL, GetApp()->game->engine);
      name_buffer[3] = (int)line;
      actor_name = 0;
      name_buffer[1] = (int)line;
      name_buffer[2] = 0;
      *name_buffer = (int)line;
      String_AssignLimited((String *)&actor_name, (ImageSource *)name_buffer, 0);
      if (name_buffer[2] != 0) {
        operator_delete_array(name_buffer[1]);
      }
      VCALL(image, QUAD_LOAD_TEXTURE)(image, &actor_name, 0);
      old_text3 = actor_name;
      FREE(old_text3);
      *name_buffer = 0x10000;
      Quad_SetColour((Quad *)image, 0x10000, 0x10000, 0x10000, *name_buffer);
      image->unknown_b8 = 1;
      needed_size = cutscene->images_size + 1;
      if (*(unsigned int *)&cutscene->images_capacity < needed_size) {
        new_capacity = cutscene->images_capacity + cutscene->images_grow_by;
        cutscene->images_capacity = new_capacity;
        if (new_capacity < needed_size) {
          cutscene->images_capacity = needed_size;
        }
        cutscene->images = REALLOC(cutscene->images, cutscene->images_capacity * 4);
      }
      old_size = cutscene->images_size;
      cutscene->images_size = old_size + 1;
      cutscene->images[old_size] = image;
    }
    TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
    scenes_in_file = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
    cutscene->scene_count = (signed char)scenes_in_file;
    scene_index = 0;
    cutscene->scenes = (Scenes2 *)operator_new_array((scenes_in_file & 255) * 8);
    for (; cutscene->scene_count > scene_index; scene_index = (scene_index + 1) & 255) {
      TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
      TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
      TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
      actor_total = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
      cutscene->scenes[scene_index].actor_count = (signed char)actor_total;
      *name_buffer = 0;
      actor_index = 0;
      cutscene->scenes[scene_index].actors =
          (CutsceneActor *)Array_New(actor_total & 255, 44, 1, (int)CutsceneActor_Create, *name_buffer);
      for (;;) {
        actor_name = actor_index;
        if (cutscene->scenes[scene_index].actor_count <= (unsigned int)actor_index) {
          break;
        }
        TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
        image_slot = (ImageSlot *)&cutscene->images[(int)TextFile_ReadInt((TextFile *)((int)cutscene + 48))];
        actor_offset = 11 * actor_name;
        *(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 16) = (int)image_slot->images;
        *(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 20) =
            (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
        *(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 24) =
            (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
        *(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 28) =
            (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
        *(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 32) =
            (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
        TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
        *(short *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 36) =
            (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
        TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
        *(short *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 38) =
            (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
        TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
        *(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4) =
            (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48)) * 0x10000;
        *(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 4) =
            (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48)) * 0x10000;
        actors = cutscene->scenes[scene_index].actors;
        AT(int, *(int *)((int)actors + actor_offset * 4 + 16), 116) = *(int *)((int)actors + actor_offset * 4);
        actor = (Actor *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4);
        actor->sprite->unknown_78 = actor->scale_y;
        TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
        action_total = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
        *(unsigned char *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 12) =
            (signed char)action_total;
        action_index = 0;
        *(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) =
            (int)operator_new_array(148 * (action_total & 255));
        for (;;) {
          name_buffer[3] = action_index;
          current_actor = (Actor *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4);
          if (current_actor->action_count <= (unsigned int)action_index) {
            break;
          }
          action_offset = 37 * name_buffer[3];
          *(int *)((int)current_actor->actions + action_offset * 4 + 20) = 1;
          TextFile_ReadLine((TextFile *)((int)cutscene + 48), line, 100);
          TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
          *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4) =
              (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
          TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
          *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                   4) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
          TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
          *(unsigned char *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) +
                             action_offset * 4 + 8) =
              (signed char)(int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
          TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
          is_looping = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
          actors_for_flag = cutscene->scenes[scene_index].actors;
          if (is_looping != 0) {
            is_looping = 1;
          }
          *(int *)(*(int *)((int)actors_for_flag + actor_offset * 4 + 40) + action_offset * 4 + 16) = is_looping;
          action_type = *(signed char *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) +
                                         action_offset * 4 + 8);
          if (action_type != 0) {
            if (action_type == 1 || action_type == 2) {
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       32) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       24) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       28) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
            } else if (action_type == 5 || action_type == 6) {
            read_fade_values:;
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       44) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       36) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       40) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
            } else if (action_type == 12) {
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              *(unsigned char *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) +
                                 action_offset * 4 + 96) =
                  (signed char)(int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              flag_a = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
              actors_a = cutscene->scenes[scene_index].actors;
              if (flag_a != 0) {
                flag_a = 1;
              }
              *(int *)(*(int *)((int)actors_a + actor_offset * 4 + 40) + action_offset * 4 + 104) = flag_a;
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              flag_b = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
              actors_b = cutscene->scenes[scene_index].actors;
              if (flag_b != 0) {
                flag_b = 1;
              }
              *(int *)(*(int *)((int)actors_b + actor_offset * 4 + 40) + action_offset * 4 + 100) = flag_b;
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       88) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48)) * 0x10000;
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       92) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
            } else if (action_type == 10) {
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              flag_c = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
              actors_c = cutscene->scenes[scene_index].actors;
              if (flag_c != 0) {
                flag_c = 1;
              }
              *(int *)(*(int *)((int)actors_c + actor_offset * 4 + 40) + action_offset * 4 + 144) = flag_c;
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              frame_total = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
              *(unsigned char *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) +
                                 action_offset * 4 + 136) = (signed char)frame_total;
              *name_buffer = 0;
              frame_index = 0;
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       140) = Array_New(frame_total & 255, 28, 1, (int)SmallRecord_Create, *name_buffer);
              for (; *(unsigned char *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) +
                                        action_offset * 4 + 136) > frame_index;
                   frame_index = (frame_index + 1) & 255) {
                TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
                frame_offset = frame_index * 8 - frame_index;
                *(int *)(*(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) +
                                  action_offset * 4 + 140) +
                         frame_offset * 4) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
                *(int *)(*(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) +
                                  action_offset * 4 + 140) +
                         frame_offset * 4 + 4) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
                TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
                *(short *)(*(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) +
                                    action_offset * 4 + 140) +
                           frame_offset * 4 + 16) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
                TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
                *(short *)(*(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) +
                                    action_offset * 4 + 140) +
                           frame_offset * 4 + 18) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
                TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
                flag_d = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
                actors_d = cutscene->scenes[scene_index].actors;
                if (flag_d != 0) {
                  flag_d = 1;
                }
                *(int *)(*(int *)(*(int *)((int)actors_d + actor_offset * 4 + 40) + action_offset * 4 + 140) +
                         frame_offset * 4 + 20) = flag_d;
                TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
                flag_e = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
                actors_e = cutscene->scenes[scene_index].actors;
                if (flag_e != 0) {
                  flag_e = 1;
                }
                *(int *)(*(int *)(*(int *)((int)actors_e + actor_offset * 4 + 40) + action_offset * 4 + 140) +
                         frame_offset * 4 + 24) = flag_e;
                TextFile_ReadLine((TextFile *)((int)cutscene + 48), line, 100);
                text = (String *)(*(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) +
                                           action_offset * 4 + 140) +
                                  frame_offset * 4 + 12);
                *name_buffer = (int)line;
                name_buffer[1] = 0;
                name_buffer[2] = (int)line;
                length = (int)String_TextLength(text, line);
                buffer = (Buffer *)text->data;
                if (buffer == NULL || (unsigned int)buffer->length_2 < (unsigned int)length) {
                  FREE(buffer);
                  if (String_Allocate(text, length) == NULL) {
                    goto string_done;
                  }
                }
                *(int *)text->data = length;
                String_CopyChars(text, (char *)name_buffer[2]);
              string_done:;
                if (name_buffer[1] != 0) {
                  operator_delete_array(*name_buffer);
                }
              }
            } else if (action_type == 8 || action_type == 7) {
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       80) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48)) * 0x10000;
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       84) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48)) * 0x10000;
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       72) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48)) * 0x10000;
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       76) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48)) * 0x10000;
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       64) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48)) * 0x10000;
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       68) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
            } else if (action_type == 13 || action_type == 14) {
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       120) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48)) * 0x10000;
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       128) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48)) * 0x10000;
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       116) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
              TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
              *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                       124) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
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
          TextFile_ReadString((TextFile *)((int)cutscene + 48), line, 100);
          *(int *)(*(int *)((int)cutscene->scenes[scene_index].actors + actor_offset * 4 + 40) + action_offset * 4 +
                   12) = (int)TextFile_ReadInt((TextFile *)((int)cutscene + 48));
        next_action:;
          action_index = (name_buffer[3] + 1) & 255;
        }
        actor_index = (actor_name + 1) & 255;
      }
    }
  }
  new_top_bar = Quad_Create(NULL, GetApp()->game->engine);
  cutscene->top_bar = new_top_bar;
  new_top_bar->is_blended = 0;
  *name_buffer = 0x10000;
  Quad_SetColour(cutscene->top_bar, 0, 0, 0, *name_buffer);
  new_bottom_bar = Quad_Create(NULL, GetApp()->game->engine);
  cutscene->bottom_bar = new_bottom_bar;
  new_bottom_bar->is_blended = 0;
  *name_buffer = 0x10000;
  Quad_SetColour(cutscene->bottom_bar, 0, 0, 0, *name_buffer);
  new_overlay = Quad_Create(NULL, GetApp()->game->engine);
  cutscene->overlay = new_overlay;
  new_overlay->is_blended = 0;
  *name_buffer = 0x10000;
  Quad_SetColour(cutscene->overlay, 0x10000, 0x10000, 0x10000, *name_buffer);
  text_box = (TextBox *)((int)cutscene + 1252);
  text_box->unknown_0 = 0xc40000;
  text_box->unknown_28 = 0;
}

Cutscene *Cutscene_PlaySounds(Cutscene *cutscene, AnyData *unused_value) {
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

  helpers = GET_HELPER();
  switch (cutscene->cutscene_number) {
  case 3:
    break;
  case 1:
    switch (cutscene->scene_index) {
    default:
      return cutscene;
    case 1:
      app14 = helpers->GetAppInstance();
      return (Cutscene *)VCALL(app14->game->sound, SOUND_PLAY)(app14->game->sound, 83);
    case 2:
      if ((int)cutscene->scene_frame <= 5) {
        app12 = helpers->GetAppInstance();
        return (Cutscene *)VCALL(app12->game->sound, SOUND_PLAY)(app12->game->sound, 83);
      }
      if ((int)cutscene->scene_frame > 40) {
        app13 = helpers->GetAppInstance();
        return (Cutscene *)VCALL(app13->game->sound, SOUND_PLAY)(app13->game->sound, 85);
      }
      return cutscene->scene_frame;
    case 5:
      app11 = helpers->GetAppInstance();
      return (Cutscene *)VCALL(app11->game->sound, SOUND_PLAY)(app11->game->sound, 86);
    case 6:
      if ((int)cutscene->scene_frame == 2) {
        app10 = helpers->GetAppInstance();
        return (Cutscene *)VCALL(app10->game->sound, SOUND_PLAY)(app10->game->sound, 84);
      }
      return cutscene->scene_frame;
    case 8:
      if ((int)cutscene->scene_frame < 10) {
        app9 = helpers->GetAppInstance();
        return (Cutscene *)VCALL(app9->game->sound, SOUND_PLAY)(app9->game->sound, 87);
      }
      return cutscene->scene_frame;
    case 9:
    case 10:
      app8 = helpers->GetAppInstance();
      return (Cutscene *)VCALL(app8->game->sound, SOUND_PLAY)(app8->game->sound, 91);
    case 11:
      app7 = helpers->GetAppInstance();
      return (Cutscene *)VCALL(app7->game->sound, SOUND_PLAY)(app7->game->sound, 90);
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
      return (Cutscene *)VCALL(app6->game->sound, SOUND_PLAY)(app6->game->sound, 89);
    case 21:
    case 22:
      if ((int)cutscene->scene_frame > 25) {
        app5 = helpers->GetAppInstance();
        return (Cutscene *)VCALL(app5->game->sound, SOUND_PLAY)(app5->game->sound, 88);
      }
      return cutscene->scene_frame;
    case 0:
    case 3:
    case 4:
    case 7:
      return cutscene;
    }
  case 2:
    switch ((unsigned int)cutscene->scene_index) {
    case 3:
      if ((int)cutscene->scene_frame == 1 || (int)cutscene->scene_frame == 15 || (int)cutscene->scene_frame == 30) {
        app2 = helpers->GetAppInstance();
        return (Cutscene *)VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 94);
      }
      return cutscene->scene_frame;
    case 1:
      if ((int)cutscene->scene_frame < 5) {
        app4 = helpers->GetAppInstance();
        return (Cutscene *)VCALL(app4->game->sound, SOUND_PLAY)(app4->game->sound, 92);
      }
      return cutscene->scene_frame;
    case 2:
      if ((int)cutscene->scene_frame < 5) {
        app3 = helpers->GetAppInstance();
        return (Cutscene *)VCALL(app3->game->sound, SOUND_PLAY)(app3->game->sound, 93);
      }
      return cutscene->scene_frame;
    case 0:
      return cutscene;
    default:
      return cutscene;
    }
  default:
    return cutscene;
  }
  switch ((unsigned int)cutscene->scene_index) {
  case 2:
    app = helpers->GetAppInstance();
    return (Cutscene *)VCALL(app->game->sound, SOUND_STOP)(app->game->sound);
  case 1:
    break;
  case 0:
    return cutscene;
  default:
    return cutscene;
  }
  if ((int)cutscene->scene_frame <= 5) {
    return cutscene->scene_frame;
  }
  if ((int)cutscene->scene_frame >= 8) {
    return cutscene->scene_frame;
  }
  sound_player = helpers->GetAppInstance()->game->sound;
  file_name = 0;
  name_text[1] = (int)"grenade_explosion.qcp";
  name_text[2] = 0;
  *name_text = (int)"grenade_explosion.qcp";
  String_AssignLimited((String *)&file_name, (ImageSource *)name_text, 0);
  if (name_text[2] != 0) {
    operator_delete_array(name_text[1]);
  }
  SoundPlayer_PlayFile(sound_player, (String *)&file_name);
  old_text = file_name;
  return (Cutscene *)FREE(old_text);
}

void Cutscene_Update(Cutscene *cutscene, unsigned int scene_total) {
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

  if (cutscene->is_scene_done != 0) {
    cutscene->scene_frame = NULL;
    cutscene->is_scene_done = 0;
    scene = *(signed char *)&cutscene->scene_index;
    cutscene->scene_index = (signed char)(scene + 1);
    scene_total = cutscene->scene_count;
    if ((unsigned int)((scene + 1) & 255) >= scene_total) {
      cutscene->is_finished = 1;
      cutscene->scene_index = 0;
    }
  }
  Cutscene_PlaySounds(cutscene, (AnyData *)scene_total);
  if (cutscene->scene_index == 4) {
    if (cutscene->cutscene_number == 1) {
      frame_first = cutscene->scene_frame;
      if ((int)frame_first == 2) {
        cutscene->is_scene_done = 0;
        app = GetApp();
        if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_SELECT) != 0) {
        advance_scene:;
          cutscene->is_scene_done = 1;
          cutscene->scene_frame = (Cutscene *)((int)cutscene->scene_frame + 1);
        }
      } else {
        cutscene->scene_frame = (Cutscene *)((int)cutscene->scene_frame + 1);
      }
    } else {
      cutscene->scene_frame = (Cutscene *)((int)cutscene->scene_frame + 1);
    }
  } else if (cutscene->scene_index == 5) {
    if (cutscene->cutscene_number == 1) {
      frame_second = cutscene->scene_frame;
      if ((int)frame_second == 21) {
        cutscene->is_scene_done = 0;
        app2 = GetApp();
        if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
          goto advance_scene;
        }
      } else {
        cutscene->scene_frame = (Cutscene *)((int)cutscene->scene_frame + 1);
      }
    } else {
      cutscene->scene_frame = (Cutscene *)((int)cutscene->scene_frame + 1);
    }
  } else if (cutscene->scene_index == 6) {
    if (cutscene->cutscene_number == 1) {
      frame_third = cutscene->scene_frame;
      if ((int)frame_third == 21) {
        cutscene->is_scene_done = 0;
        app3 = GetApp();
        if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_SELECT) != 0) {
          goto advance_scene;
        }
      } else {
        cutscene->scene_frame = (Cutscene *)((int)cutscene->scene_frame + 1);
      }
    } else {
      cutscene->scene_frame = (Cutscene *)((int)cutscene->scene_frame + 1);
    }
  } else if (cutscene->scene_index == 10) {
    number = *(signed char *)&cutscene->cutscene_number;
    if (number == 1) {
      frame_fourth = cutscene->scene_frame;
      if ((int)frame_fourth == 21) {
        cutscene->is_scene_done = 0;
        app4 = GetApp();
        if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SELECT) != 0) {
          goto advance_scene;
        }
      } else {
        cutscene->scene_frame = (Cutscene *)((int)cutscene->scene_frame + 1);
      }
    } else {
      cutscene->scene_frame = (Cutscene *)((int)cutscene->scene_frame + 1);
    }
  } else {
    cutscene->scene_frame = (Cutscene *)((int)cutscene->scene_frame + 1);
  }
  for (i = 0; cutscene->scenes[cutscene->scene_index].actor_count > i; i++) {
    for (j = 0;
         (actor = (CutsceneActor *)((int)cutscene->scenes[cutscene->scene_index].actors + 11 * i * 4))->action_count >
         j;
         j++) {
      Cutscene_UpdateAction(cutscene, actor, (CutsceneAction *)((int)actor->actions + 37 * j * 4));
    }
  }
}

// Does one step of one thing an actor is doing in a cutscene: scroll, fade, shake, stretch and so on.
void Cutscene_UpdateAction(Cutscene *cutscene, CutsceneActor *actor, CutsceneAction *action) {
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
  Scale *scale;
  int i;
  CutsceneActor *current_actor;
  int action_index;
  CutsceneAction *actions;

  frame = cutscene->scene_frame;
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
    if ((int)cutscene->scene_frame < action->finish_frame) {
      break;
    }
    cutscene->shake_counter = 0;
    cutscene->is_scene_done = 1;
    for (i = 0; cutscene->scenes[cutscene->scene_index].actor_count > i; i++) {
      action_index = 0;
      for (;;) {
        current_actor = (CutsceneActor *)((int)cutscene->scenes[cutscene->scene_index].actors + 11 * i * 4);
        if (current_actor->action_count <= action_index) {
          break;
        }
        actions = current_actor->actions;
        *(int *)((int)actions + 37 * action_index * 4 + 20) = 1;
        action_index++;
      }
    }
    cutscene->unknown_4f4 = 1;
    break;
  case 0:
    if (action->is_new != 0) {
      action->is_new = 0;
      cutscene->unknown_158 = 0;
      Quad_SetColour(actor->sprite, 0x10000, 0x10000, 0x10000, 0x10000);
      actor->sprite->position.x = actor->x;
      scale = (Scale *)&actor->y;
      scale->unknown_c->unknown_78 = scale->unknown_0;
    }
    if (action->finish_frame == 0) {
      break;
    }
    goto finish_scene;
  case 1:
    cutscene->is_scrolling_up = 1;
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
    cutscene->is_scrolling_down = 1;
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
    if ((int)cutscene->scene_frame <= action->end_frame) {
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
      Quad_SetColour(fade_out_sprite, fade_out_red, fade_out_green, fade_out_blue, fade_out_alpha);
      cutscene->brightness = actor->sprite->blue;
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
      Quad_SetColour(fade_in_sprite, fade_in_red, fade_in_green, fade_in_blue, fade_in_alpha);
      cutscene->brightness = actor->sprite->blue;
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
      Sprite_SetSize(actor->sprite, (int)action->origin_x, (int)action->origin_y, action->width, (int)action->height);
      cutscene->sprite_width = action->width;
      cutscene->draw_x = action->origin_x;
      cutscene->draw_y = action->origin_y;
    }
    shrunk_width = cutscene->sprite_width - action->size_step;
    cutscene->sprite_width = shrunk_width;
    if (shrunk_width < action->size_limit) {
      cutscene->sprite_width = action->size_limit;
    }
    cutscene->is_resizing = 1;
    if (action->finish_frame == 0) {
      break;
    }
    goto finish_scene;
  case 8:
    if (action->is_new != 0) {
      action->is_new = 0;
      Sprite_SetSize(actor->sprite, (int)action->origin_x, (int)action->origin_y, action->width, (int)action->height);
      cutscene->sprite_width = action->width;
      cutscene->draw_x = action->origin_x;
      cutscene->draw_y = action->origin_y;
    }
    grown_width = cutscene->sprite_width + action->size_step;
    cutscene->sprite_width = grown_width;
    if (grown_width > action->size_limit) {
      cutscene->sprite_width = action->size_limit;
    }
    cutscene->is_resizing = 1;
    if (action->finish_frame == 0) {
      break;
    }
    goto finish_scene;
  case 10:
    if (action->is_new != 0) {
      action->is_new = 0;
      if (action->unknown_90 != 0) {
        Quad_SetAlpha(actor->sprite, 0);
      }
      cutscene->unknown_150 = 0;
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
    if ((int)cutscene->scene_frame <= action->end_frame) {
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
      cutscene->shake_strength = action->shake_strength / 3;
    }
    if ((int)cutscene->scene_frame <= action->end_frame) {
      if (cutscene->shake_strength > 0) {
        if (action->is_steady_shake == 0) {
          shake_decay = action->shake_decay;
          cutscene->shake_strength -= shake_decay;
        }
        if (action->shake_mode == 0) {
          shake_count = cutscene->shake_counter + 1;
          cutscene->shake_counter = shake_count;
          shake_x = (int *)&actor->sprite->position;
          if ((shake_count & 1) == 0) {
            shaken_x = *shake_x + cutscene->shake_strength;
          } else {
            shaken_x = *shake_x - cutscene->shake_strength;
          }
          *shake_x = shaken_x;
        }
        if (action->shake_mode == 1) {
          shake_count_y = cutscene->shake_counter + 1;
          cutscene->shake_counter = shake_count_y;
          shake_y = &actor->sprite->position.y;
          if ((shake_count_y & 1) == 0) {
            shaken_y = *shake_y + cutscene->shake_strength;
          } else {
            shaken_y = *shake_y - cutscene->shake_strength;
          }
          *shake_y = shaken_y;
        }
        if (action->shake_mode == 2) {
          shake_count_both = cutscene->shake_counter + 1;
          cutscene->shake_counter = shake_count_both;
          if ((shake_count_both & 7) == 0) {
            shake_both_y = &actor->sprite->position.y;
            *shake_both_y += cutscene->shake_strength;
            draw_y_down = &cutscene->draw_y[cutscene->shake_strength];
            cutscene->draw_y = draw_y_down;
          } else {
            shake_phase = shake_count_both & -2147483641;
            if (shake_phase == 1) {
            shake_left:;
              shake_left_x = (int *)&actor->sprite->position;
              *shake_left_x -= cutscene->shake_strength;
              new_draw_x = (CameraNode *)((int)cutscene->draw_x - cutscene->shake_strength);
              cutscene->draw_x = new_draw_x;
            } else if (shake_phase == 2) {
            shake_right:;
              shake_right_x = (int *)&actor->sprite->position;
              *shake_right_x += cutscene->shake_strength;
              new_draw_x = (CameraNode *)((int)cutscene->draw_x + cutscene->shake_strength);
              cutscene->draw_x = new_draw_x;
            } else if (shake_phase != 3) {
              if (shake_phase != 4) {
                if (shake_phase == 5) {
                  shake_up_y = &actor->sprite->position.y;
                  *shake_up_y -= cutscene->shake_strength;
                  draw_y_down = (char *)((int)cutscene->draw_y - cutscene->shake_strength);
                  cutscene->draw_y = draw_y_down;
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
        cutscene->shake_strength = action->shake_strength;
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
      if (cutscene->is_resizing != 0) {
        draw_y_forward = cutscene->draw_y;
        cutscene->draw_y = &draw_y_forward[forward_step];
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
      if (cutscene->is_resizing != 0) {
        draw_y_back = cutscene->draw_y;
        cutscene->draw_y = &draw_y_back[back_step];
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
    if ((int)cutscene->scene_frame <= action->end_frame) {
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
        if (cutscene->is_resizing != 0) {
          draw_position = cutscene->draw_x;
          cutscene->draw_x = (CameraNode *)((int)draw_position + swing_step_x);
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
        if (cutscene->is_resizing != 0) {
          draw_position_back = cutscene->draw_x;
          draw_step_back = action->forward_speed;
          cutscene->draw_x = (CameraNode *)((int)draw_position_back - draw_step_back);
        }
      }
    }
    goto check_finish;
  case 15:
    if (action->is_new != 0) {
      action->is_new = 0;
      cutscene->fade_alpha = action->start_alpha * 0x10000;
      actor->sprite->position.x = actor->x;
      actor->sprite->position.y = actor->y;
      Quad_SetColour(actor->sprite, 0x10000, 0x10000, 0x10000, 0x10000);
    }
    if ((int)cutscene->scene_frame <= action->end_frame) {
      if (cutscene->fade_alpha > action->target_alpha * 0x10000) {
        alpha_out = cutscene->fade_alpha - action->fade_step;
        cutscene->fade_alpha = alpha_out;
      } else {
        alpha_out = 0;
      }
      Quad_SetColour(cutscene->top_bar, 0x10000, 0x10000, 0x10000, alpha_out);
      cutscene->is_overlay_visible = 1;
      if (action->finish_frame != 0) {
        goto finish_scene;
      }
    } else {
    hide_overlay:;
      cutscene->is_overlay_visible = 0;
      goto check_finish;
    }
    break;
  case 16:
    if ((int)frame > action->end_frame) {
      goto hide_overlay;
    }
    if (action->is_new != 0) {
      action->is_new = 0;
      cutscene->fade_alpha = action->start_alpha * 0x10000;
      cutscene->top_bar->position.x = actor->x;
      cutscene->top_bar->position.y = actor->y;
      actor->sprite->position.x = actor->x;
      actor->sprite->position.y = actor->y;
      Quad_SetColour(actor->sprite, 0x10000, 0x10000, 0x10000, 0x10000);
    }
    if (cutscene->fade_alpha < action->target_alpha * 0x10000) {
      alpha_in = cutscene->fade_alpha + action->fade_step;
      cutscene->fade_alpha = alpha_in;
    } else {
      alpha_in = 0x10000;
    }
    Quad_SetColour(cutscene->top_bar, 0x10000, 0x10000, 0x10000, alpha_in);
    cutscene->is_overlay_visible = 1;
    if (action->finish_frame == 0) {
      break;
    }
    goto finish_scene;
  case 17:
    if ((int)frame <= action->end_frame) {
      if (action->is_new != 0) {
        action->is_new = 0;
        cutscene->fade_alpha = action->start_alpha * 0x10000;
        actor->sprite->position.x = actor->x;
        actor->sprite->position.y = actor->y;
        Quad_SetColour(actor->sprite, 0x10000, 0x10000, 0x10000, 0x10000);
      }
      if (cutscene->fade_alpha <= action->target_alpha * 0x10000) {
        alpha_down_now = action->target_alpha * 0x10000;
      } else {
        alpha_down = cutscene->fade_alpha - action->fade_step;
        if (alpha_down > action->target_alpha * 0x10000) {
          cutscene->fade_alpha = alpha_down;
        } else {
          cutscene->fade_alpha = action->target_alpha * 0x10000;
        }
        alpha_down_now = cutscene->fade_alpha;
      }
      Quad_SetColour(cutscene->top_bar, 0, 0, 0, alpha_down_now);
      cutscene->is_overlay_visible = 1;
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
        cutscene->fade_alpha = action->start_alpha * 0x10000;
        actor->sprite->position.x = actor->x;
        actor->sprite->position.y = actor->y;
        Quad_SetColour(actor->sprite, 0x10000, 0x10000, 0x10000, 0x10000);
      }
      if (cutscene->fade_alpha < action->target_alpha * 0x10000) {
        alpha_up = cutscene->fade_alpha + action->fade_step;
        if (alpha_up < 0x10000) {
          cutscene->fade_alpha = alpha_up;
        } else {
          cutscene->fade_alpha = action->target_alpha * 0x10000;
        }
        alpha_up_now = cutscene->fade_alpha;
        Quad_SetColour(cutscene->top_bar, 0, 0, 0, alpha_up_now);
      } else if (cutscene->is_overlay_visible != 0) {
        alpha_up_now = action->target_alpha * 0x10000;
        Quad_SetColour(cutscene->top_bar, 0, 0, 0, alpha_up_now);
      }
      cutscene->is_overlay_visible = 1;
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

Images **Cutscene_Destroy(Cutscene *cutscene, int should_free) {
  Images **empty;
  Images **images;

  CutsceneData_Free((CutsceneData *)cutscene);
  empty = NULL;
  TextFile_Destroy((TextFile *)((int)cutscene + 48), 0);
  cutscene->methods = (int)Cutscene_methods;
  images = cutscene->images;
  if (images != NULL) {
    images = (Images **)FREE(images);
    cutscene->images = empty;
  }
  if (should_free != 0) {
    return (Images **)operator_delete((int)cutscene);
  }
  return images;
}

Images **Cutscene_DestroyImageList(Cutscene *cutscene, int should_free) {
  Images **images;

  cutscene->methods = (int)Cutscene_methods;
  images = cutscene->images;
  if (images != NULL) {
    FREE(images);
    cutscene->images = NULL;
    images = NULL;
  }
  if (should_free != 0) {
    return (Images **)operator_delete((int)cutscene);
  }
  return images;
}

Tenenbaum *Tenenbaum_Create(Tenenbaum *tenenbaum, char *name) {
  int animation_name;
  int vector[2];
  char *path;
  AnimatedModel *scene_model;
  AnimatedModel *model_again;
  AnimatedModel *model_third;
  AnimatedModel *model_fourth;
  AnimatedModel *hand_model;
  int hand_name_data;
  int body_name_data;

  if (tenenbaum == NULL) {
    tenenbaum = (Tenenbaum *)operator_new(336);
    if (tenenbaum == NULL) {
      tenenbaum = NULL;
      return tenenbaum;
    }
  }
  EntityBase_Create((EntityBase *)tenenbaum, name);
  tenenbaum->methods = (int)Tenenbaum_methods;
  Entity_SetType((EntityView5 *)tenenbaum, 18);
  scene_model = AnimatedModel_Create(NULL, GetApp()->game->engine);
  tenenbaum->scene_model = scene_model;
  *vector = 0x10000;
  vector[1] = 0;
  animation_name = 0;
  Vec3_Copy(&scene_model->right, (Vec3 *)vector);
  model_again = tenenbaum->scene_model;
  *vector = 0;
  vector[1] = 0;
  animation_name = 0x10000;
  Vec3_Copy(&model_again->forward, (Vec3 *)vector);
  model_third = tenenbaum->scene_model;
  *vector = 0;
  vector[1] = 0x10000;
  animation_name = 0;
  Vec3_Copy(&model_third->up, (Vec3 *)vector);
  model_fourth = tenenbaum->scene_model;
  tenenbaum->position = (int)&model_fourth->position;
  tenenbaum->right = (int)&model_fourth->right;
  tenenbaum->facing = (int)&model_fourth->forward;
  tenenbaum->is_playing = 0;
  AnimatedModel_Load(model_fourth, "tennenbaum_cut_scene_tennenbaum.m3d");
  hand_model = AnimatedModel_Create(NULL, GetApp()->game->engine);
  tenenbaum->animated_model = hand_model;
  AnimatedModel_Load(hand_model, "hand_alert.m3d");
  *vector = (int)"tennenbaum_cut_scene_hand.a3d";
  vector[1] = 0;
  path = "tennenbaum_cut_scene_hand.a3d";
  String_AssignLimited((String *)&animation_name, (ImageSource *)&path, 0);
  if (vector[1] != 0) {
    operator_delete_array(*vector);
  }
  AnimatedModel_AddAnimationName(tenenbaum->animated_model, (String *)&animation_name);
  hand_name_data = animation_name;
  FREE(hand_name_data);
  tenenbaum->is_active = 0;
  tenenbaum->is_visible = 0;
  *vector = (int)"tennenbaum_cut_scene_tennenbaum.a3d";
  vector[1] = 0;
  path = "tennenbaum_cut_scene_tennenbaum.a3d";
  String_AssignLimited((String *)&animation_name, (ImageSource *)&path, 0);
  if (vector[1] != 0) {
    operator_delete_array(*vector);
  }
  AnimatedModel_AddAnimationName(tenenbaum->scene_model, (String *)&animation_name);
  body_name_data = animation_name;
  FREE(body_name_data);
  return tenenbaum;
}

int Tenenbaum_HandleMessage(Tenenbaum *tenenbaum, EntityMessage *message) {
  if (*(unsigned char *)&message->kind == 48) {
    AnimatedModel_PlayAnimationSlot(tenenbaum->animated_model, 0, 0);
    tenenbaum->is_visible = 1;
  }
  return 1;
}

int Tenenbaum_Render(Tenenbaum *tenenbaum) {
  App *app;
  App *app2;

  if (GetApp()->game->level->player->is_controls_locked != 0) {
    app = GetApp();
    VCALL(app->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app->game->renderer, tenenbaum->scene_model, 1);
  }
  if (tenenbaum->is_visible != 0) {
    app2 = GetApp();
    VCALL(app2->game->renderer, RENDERER_DRAW_SCALED_MODEL)(app2->game->renderer, tenenbaum->animated_model, 1);
  }
  return 1;
}

int Tenenbaum_Reset(void) { return 0; }

int Tenenbaum_Update(Tenenbaum *tenenbaum) {
  if (tenenbaum->is_playing != 0) {
    VCALL(tenenbaum->scene_model, MODEL_UPDATE)(tenenbaum->scene_model, 0, 1);
    tenenbaum->is_active = 1;
    if (AnimatedModel_IsAnimationFinished(tenenbaum->scene_model, 1, 0) != 0) {
      tenenbaum->is_active = 0;
      tenenbaum->is_solid = 0;
    }
    if (tenenbaum->is_visible != 0) {
      if (AnimatedModel_IsAnimationFinished(tenenbaum->animated_model, 1, 0) != 0) {
        tenenbaum->is_visible = 0;
      }
      VCALL(tenenbaum->animated_model, MODEL_UPDATE)(tenenbaum->animated_model, 0, 1);
    }
  }
  return 1;
}

void Tenenbaum_UpdateFloorHeight(void) {}

Quad *Tenenbaum_Destroy(Tenenbaum *tenenbaum, int free_memory) {
  Quad *result;

  tenenbaum->methods = (int)Tenenbaum_methods;
  if (tenenbaum->scene_model != NULL) {
    VCALL(tenenbaum->scene_model, MODEL_DESTROY)(tenenbaum->scene_model, 1);
    tenenbaum->scene_model = NULL;
  }
  if (tenenbaum->animated_model != NULL) {
    VCALL(tenenbaum->animated_model, MODEL_DESTROY)(tenenbaum->animated_model, 1);
    tenenbaum->animated_model = NULL;
  }
  result = EntityBase_Destroy((EntityBase *)tenenbaum, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)tenenbaum);
  }
  return result;
}

// Draws each line of text during its time span, fading it in and out.
void Cinematic_DrawSubtitles(Cinematic *cinematic, SubtitleBlock *lines, int frame) {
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
      frame = cinematic->frame;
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
      if (end_frame - 5 <= cinematic->frame && end_frame > cinematic->frame) {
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
    if (frame < cinematic->frame) {
      frame = draw_line->end_frame;
      if (frame > cinematic->frame) {
        source = draw_line->source;
        if (source != NULL) {
          source = &source[8];
        }
        SPRINTF(text, source);
        scene_id = *(signed char *)&cinematic->scene_id;
        if (scene_id <= 21) {
          style = *(signed char *)&cinematic->phase;
          if (style == 1) {
            app = GetApp();
            screen_width = VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer);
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
          if (scene_id > 1 && cinematic->phase == 2) {
            app3 = GetApp();
            other_width = VCALL(app3->game->engine->renderer, RENDERER_GET_WIDTH)(app3->game->engine->renderer);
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
        TextDrawer_DrawText(drawer, text, text_x, text_y, 21, align);
      }
    }
  }
}

// Draws the story slides between levels: pictures, subtitles, sliding boxes and the button prompts.
void Cinematic_Render(Cinematic *cinematic, AnyData *font) {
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

  if (cinematic->scene_id >= 12 && cinematic->scene_id <= 20) {
    box_phase = *(signed char *)&cinematic->phase;
    if (box_phase == 1) {
      corner_a.y = cinematic->box_y - 0xa0000;
      corner_a.x = 0x140000;
      corner_a.z = 0;
      lower_y = cinematic->box_y;
      corner_b.x = 0x140000;
      corner_b.y = lower_y + 0x870000;
      corner_b.z = 0;
      corner_c.y = cinematic->box_y - 0xa0000;
      corner_c.x = 0xdc0000;
      corner_c.z = 0;
      upper_y = cinematic->box_y;
      corner_d.x = 0xdc0000;
      corner_d.y = upper_y + 0x870000;
      corner_d.z = 0;
      Quad_SetScale(cinematic->box_quad, 0x10000, 0x10000, 0x10000);
      Quad_SetColour(cinematic->box_quad, 33280, 19456, 13312, 0x10000);
      Quad_SetCorners(cinematic->box_quad, &corner_a, &corner_b, &corner_c, &corner_d);
      cinematic->box_quad->is_blended = 0;
      VCALL(cinematic->box_quad, QUAD_RENDER)(cinematic->box_quad);
    }
  }
  panel_index = 0;
  for (;;) {
    scene = *(signed char *)&cinematic->scene_id;
    if (cinematic->scenes[scene].unknown_4 <= panel_index) {
      break;
    }
    panel_offset = 11 * panel_index;
    panel = (Camera *)((int)cinematic->scenes[scene].unknown_0 + panel_offset * 4);
    if (panel->unknown_24 < cinematic->frame && panel->unknown_26 > cinematic->frame) {
      sprite = panel->quad;
      Sprite_SetTextureRect(sprite, panel->left * 0x10000, panel->top * 0x10000, panel->right * 0x10000,
                            panel->bottom * 0x10000);
      if (cinematic->scene_id == 18) {
        Quad_SetColour(sprite, 0x10000, 0x10000, 0x10000, 0x10000);
      }
      source_panel = (Camera *)((int)cinematic->scenes[cinematic->scene_id].unknown_0 + panel_offset * 4);
      right = source_panel->right;
      left = source_panel->left;
      bottom = source_panel->bottom;
      top = source_panel->top;
      if (cinematic->unknown_4f0 != 0) {
        Quad_SetRect(sprite, (int)cinematic->camera_node, (int)cinematic->unknown_500,
                     (unsigned int)cinematic->unknown_14c, (int)cinematic->unknown_14c - 0x730000);
      } else {
        Sprite_SetSize(sprite, sprite->position.x, sprite->position.y, right * 0x10000 - left * 0x10000,
                       bottom * 0x10000 - top * 0x10000);
      }
      if (cinematic->unknown_50c != 0 &&
          ((cinematic->scene_id != 22 && cinematic->scene_id != 3 && cinematic->scene_id != 4) ||
           cinematic->phase != 1)) {
        blink_count = cinematic->blink_count;
        cinematic->blink_count = blink_count + 1;
        if (blink_count == 4) {
          cinematic->unknown_50c = 0;
        }
      } else {
        Sprite_Render(sprite, 0);
      }
      if (cinematic->scroll_up != 0) {
        scroll_panel = (Camera *)((int)cinematic->scenes[cinematic->scene_id].unknown_0 + panel_offset * 4);
        Sprite_SetTextureRect(sprite, scroll_panel->left * 0x10000, scroll_panel->top * 0x10000,
                              scroll_panel->right * 0x10000, scroll_panel->bottom * 0x10000 - 0x10000);
        up_y = sprite->position.y - 0x7c0000;
        sprite->position.y = up_y;
        Sprite_SetSize(sprite, sprite->position.x, up_y, 0xf00000, 8192000);
        Sprite_Render(sprite, 0);
        up_y_again = sprite->position.y - 0x7c0000;
        sprite->position.y = up_y_again;
        Sprite_SetSize(sprite, sprite->position.x, up_y_again, 0xf00000, 8192000);
        Sprite_Render(sprite, 0);
        sprite->position.y += 0xf80000;
      }
      if (cinematic->scroll_down != 0) {
        down_y = sprite->position.y + 0x7c0000;
        sprite->position.y = down_y;
        Sprite_SetSize(sprite, sprite->position.x, down_y, 0xf00000, 8192000);
        Sprite_Render(sprite, 0);
        down_y_again = sprite->position.y + 0x7c0000;
        sprite->position.y = down_y_again;
        Sprite_SetSize(sprite, sprite->position.x, down_y_again, 0xf00000, 8192000);
        Sprite_Render(sprite, 0);
        sprite->position.y -= 0xf80000;
      }
      if (cinematic->scene_id == 0) {
        if (cinematic->phase == 1) {
          for (i = 0;
               (intro_panel = (Camera *)((int)cinematic->scenes[cinematic->scene_id].unknown_0 + panel_offset * 4))
                   ->unknown_c > i;
               i = (i + 1) & 255) {
            Cinematic_DrawSubtitles(cinematic, (SubtitleBlock *)((int)intro_panel->subtitle_block + 37 * i * 4),
                                    unused_time);
          }
        } else {
          goto draw_fade;
        }
      }
      scene_kind = *(signed char *)&cinematic->scene_id;
      has_border = scene_kind >= 11;
      if (scene_kind != 11) {
        has_border = scene_kind >= 21;
      }
      if (has_border && cinematic->phase == 1 && (scene_kind != 23 || cinematic->frame <= 125)) {
        Sprite_SetTextureRect(cinematic->border_sprite, 0, 0, 0xce0000, 0x870000);
        Sprite_SetSize(cinematic->border_sprite, 0, 0x470000, 0xf00000, 8192000);
        Sprite_Render(cinematic->border_sprite, 0);
      }
    draw_fade:;
      if (cinematic->unknown_4ec != 0) {
        corner_a.x = 0;
        corner_a.y = 0;
        corner_a.z = 0;
        app13 = GetApp();
        corner_b.y = VCALL(app13->game->renderer, RENDERER_GET_HEIGHT)(app13->game->renderer) * 0x10000;
        corner_b.x = 0;
        corner_b.z = 0;
        app14 = GetApp();
        corner_c.x = VCALL(app14->game->renderer, RENDERER_GET_WIDTH)(app14->game->renderer) * 0x10000;
        corner_c.y = 0;
        corner_c.z = 0;
        app15 = GetApp();
        screen_width = VCALL(app15->game->renderer, RENDERER_GET_WIDTH)(app15->game->renderer);
        app16 = GetApp();
        corner_d.y = VCALL(app16->game->renderer, RENDERER_GET_HEIGHT)(app16->game->renderer) * 0x10000;
        corner_d.z = 0;
        corner_d.x = screen_width * 0x10000;
        Quad_SetScale(cinematic->fade_quad, 0x10000, 0x10000, 0x10000);
        Quad_SetCorners(cinematic->fade_quad, &corner_a, &corner_b, &corner_c, &corner_d);
        cinematic->fade_quad->blend_mode = 1;
        if (cinematic->phase == 2) {
          if (cinematic->scene_id != 0) {
            TextDrawer_Flush(GetApp()->game->text, 1);
            VCALL(cinematic->fade_quad, QUAD_RENDER)(cinematic->fade_quad);
          }
        } else {
          TextDrawer_Flush(GetApp()->game->text, 1);
          VCALL(cinematic->fade_quad, QUAD_RENDER)(cinematic->fade_quad);
        }
      }
    }
    shimmer = cinematic->shimmer + 500;
    cinematic->shimmer = shimmer;
    if (shimmer > 0x10000) {
      cinematic->shimmer = 0;
    }
    TextDrawer_Flush(GetApp()->game->text, 1);
    if (cinematic->scene_id != 0) {
      for (j = 0; (text_panel = (Camera *)((int)cinematic->scenes[cinematic->scene_id].unknown_0 + panel_offset * 4))
                      ->unknown_c > j;
           j = (j + 1) & 255) {
        Cinematic_DrawSubtitles(cinematic, (SubtitleBlock *)((int)text_panel->subtitle_block + 37 * j * 4),
                                unused_frame);
      }
    }
    panel_index++;
  }
  if (cinematic->unknown_4f4 != 0) {
    cinematic->unknown_4f8 = 0x10000;
    cinematic->unknown_4f4 = 0;
    cinematic->unknown_4ec = 0;
    cinematic->unknown_4f0 = 0;
    cinematic->scroll_up = 0;
    cinematic->scroll_down = 0;
    cinematic->unknown_500 = NULL;
    cinematic->camera_node = NULL;
    cinematic->unknown_50c = 1;
    cinematic->blink_count = 0;
  }
  if (scene == 11) {
    is_box_due = cinematic->frame == 60;
    if (cinematic->frame >= 60) {
      is_box_due = cinematic->phase == 1;
    }
    if (is_box_due) {
      if (cinematic->box_y > 0x470000) {
        cinematic->box_y -= 0x50000;
      }
      if (cinematic->box_y < 0x470000) {
        cinematic->box_y = 0x470000;
      }
      corner_a.y = cinematic->box_y;
      corner_a.z = 0;
      corner_a.x = 0x140000;
      corner_b.y = cinematic->box_y + 8192000;
      corner_b.z = 0;
      corner_b.x = 0x140000;
      corner_c.y = cinematic->box_y;
      corner_c.z = 0;
      corner_c.x = 0xdc0000;
      corner_d.y = cinematic->box_y + 8192000;
      corner_d.z = 0;
      corner_d.x = 0xdc0000;
      Quad_SetScale(cinematic->box_quad, 0x10000, 0x10000, 0x10000);
      Quad_SetColour(cinematic->box_quad, 33280, 19456, 13312, 0);
      Quad_SetCorners(cinematic->box_quad, &corner_a, &corner_b, &corner_c, &corner_d);
      cinematic->box_quad->blend_mode = 1;
      cinematic->box_quad->is_blended = 0;
      VCALL(cinematic->box_quad, QUAD_RENDER)(cinematic->box_quad);
    } else {
    draw_bottom_bar:;
      corner_a.y = 0xc30000;
      corner_a.x = 0;
      corner_a.z = 0;
      app = GetApp();
      corner_b.y = (VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer) + 50) << 16;
      corner_b.x = 0;
      corner_c.x = 0xf00000;
      corner_c.y = 0xc30000;
      corner_b.z = 0;
      corner_c.z = 0;
      app2 = GetApp();
      corner_d.y = (VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer) + 50) << 16;
      corner_d.z = 0;
      corner_d.x = 0xf00000;
      Quad_SetScale(cinematic->bar_quad, 0x10000, 0x10000, 0x10000);
      Quad_SetColour(cinematic->bar_quad, 0, 0, 0, 0x10000);
      Quad_SetCorners(cinematic->bar_quad, &corner_a, &corner_b, &corner_c, &corner_d);
      cinematic->bar_quad->blend_mode = 1;
      VCALL(cinematic->bar_quad, QUAD_RENDER)(cinematic->bar_quad);
      if (cinematic->scene_id != 6 && cinematic->scene_id != 7 && cinematic->phase == 1) {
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
        Quad_SetScale(cinematic->bar_quad, 0x10000, 0x10000, 0x10000);
        Quad_SetCorners(cinematic->bar_quad, &corner_a, &corner_b, &corner_c, &corner_d);
        cinematic->bar_quad->blend_mode = 1;
        TextDrawer_Flush(GetApp()->game->text, 1);
        VCALL(cinematic->bar_quad, QUAD_RENDER)(cinematic->bar_quad);
      }
      goto draw_flash;
    }
  }
  if (cinematic->scene_id == 21) {
    if (cinematic->frame <= 25) {
      late_phase = *(signed char *)&cinematic->phase;
      if (late_phase == 1) {
        if (cinematic->box_y < 0xc40000) {
          cinematic->box_y += 0x50000;
        }
        if (cinematic->box_y > 0xc40000) {
          cinematic->box_y = 0xc40000;
        }
        corner_a.y = cinematic->box_y;
        corner_a.z = 0;
        corner_a.x = 0x140000;
        corner_b.y = cinematic->box_y + 8192000;
        corner_b.z = 0;
        corner_b.x = 0x140000;
        corner_c.y = cinematic->box_y;
        corner_c.z = 0;
        corner_c.x = 0xdc0000;
        corner_d.y = cinematic->box_y + 8192000;
        corner_d.z = 0;
        corner_d.x = 0xdc0000;
        Quad_SetScale(cinematic->box_quad, 0x10000, 0x10000, 0x10000);
        Quad_SetColour(cinematic->box_quad, 33280, 19456, 13312, 0);
        Quad_SetCorners(cinematic->box_quad, &corner_a, &corner_b, &corner_c, &corner_d);
        cinematic->box_quad->blend_mode = 1;
        cinematic->box_quad->is_blended = 0;
        VCALL(cinematic->box_quad, QUAD_RENDER)(cinematic->box_quad);
      } else {
        goto draw_bottom_bar;
      }
    } else {
      goto draw_bottom_bar;
    }
  }
  if (cinematic->scene_id == 22) {
    end_phase = *(signed char *)&cinematic->phase;
    if (end_phase == 1) {
      goto draw_top_bar;
    }
  }
  goto draw_bottom_bar;
draw_flash:;
  next_blink = cinematic->blink_counter + 1;
  cinematic->blink_counter = next_blink;
  if (next_blink > 100) {
    cinematic->blink_counter = 0;
  }
  switch (cinematic->scene_id) {
  case 12:
  case 14:
  case 16:
  case 18:
    if (cinematic->phase != 1 || cinematic->blink_counter % 3 < 1 || (AEE_GETTIMEMS() & 1) != 0) {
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
    Quad_SetScale(cinematic->bar_quad, 0x10000, 0x10000, 0x10000);
    Quad_SetColour(cinematic->bar_quad, 0, 0, 0, flash_alpha);
    Quad_SetCorners(cinematic->bar_quad, &corner_a, &corner_b, &corner_c, &corner_d);
    cinematic->bar_quad->blend_mode = 1;
    cinematic->bar_quad->is_blended = 1;
    VCALL(cinematic->bar_quad, QUAD_RENDER)(cinematic->bar_quad);
    cinematic->bar_quad->is_blended = 0;
    Quad_SetColour(cinematic->bar_quad, 0, 0, 0, 16384);
    break;
  }
  if (cinematic->scene_id == 20) {
    if (cinematic->frame <= 70) {
      flash_phase = *(signed char *)&cinematic->phase;
      if (flash_phase == 1 && cinematic->blink_counter % 3 >= 1) {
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
          Quad_SetScale(cinematic->bar_quad, 0x10000, 0x10000, 0x10000);
          Quad_SetColour(cinematic->bar_quad, 0, 0, 0, end_flash_alpha);
          Quad_SetCorners(cinematic->bar_quad, &corner_a, &corner_b, &corner_c, &corner_d);
          cinematic->bar_quad->blend_mode = 1;
          cinematic->bar_quad->is_blended = 1;
          VCALL(cinematic->bar_quad, QUAD_RENDER)(cinematic->bar_quad);
          cinematic->bar_quad->is_blended = 0;
          Quad_SetColour(cinematic->bar_quad, 0, 0, 0, 16384);
        }
      } else {
        goto draw_skip_hint;
      }
    } else {
      goto draw_skip_hint;
    }
  }
  if (cinematic->scene_id == 10) {
    if (cinematic->phase == 1 && cinematic->frame >= 20) {
      app3 = GetApp();
      sphere_height = VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer);
      app4 = GetApp();
      sphere_width = VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer);
      sphere_text = GetApp()->game->text;
      corner_d.x = 1;
      TextDrawer_DrawText(sphere_text, "PRESS OK TO ENTER BATHYSPHERE", sphere_width - 45, sphere_height - 54, 21,
                          corner_d.x);
    } else {
      goto draw_skip_hint;
    }
  }
  if (cinematic->scene_id == 5) {
    if (cinematic->phase == 1 && cinematic->frame >= 20) {
      app5 = GetApp();
      swim_height = VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer);
      app6 = GetApp();
      swim_width = VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer);
      swim_text = GetApp()->game->text;
      corner_d.x = 1;
      TextDrawer_DrawText(swim_text, "PRESS UP TO SWIM UP", swim_width - 45, swim_height - 54, 21, corner_d.x);
    } else {
      goto draw_skip_hint;
    }
  }
  if (cinematic->scene_id == 4) {
    if (cinematic->phase == 1 && cinematic->frame >= 1) {
      app7 = GetApp();
      ok_height = VCALL(app7->game->engine->renderer, RENDERER_GET_HEIGHT)(app7->game->engine->renderer);
      app8 = GetApp();
      ok_width = VCALL(app8->game->engine->renderer, RENDERER_GET_WIDTH)(app8->game->engine->renderer);
      ok_text = GetApp()->game->text;
      corner_d.x = 1;
      TextDrawer_DrawText(ok_text, "PRESS OK", ok_width - 45, ok_height - 54, 21, corner_d.x);
    } else {
      goto draw_skip_hint;
    }
  }
  if (cinematic->scene_id == 6) {
    lighthouse_phase = *(signed char *)&cinematic->phase;
    if (lighthouse_phase == 1 && cinematic->frame >= 20) {
      app9 = GetApp();
      lighthouse_height = VCALL(app9->game->engine->renderer, RENDERER_GET_HEIGHT)(app9->game->engine->renderer);
      app10 = GetApp();
      lighthouse_width = VCALL(app10->game->engine->renderer, RENDERER_GET_WIDTH)(app10->game->engine->renderer);
      lighthouse_text = GetApp()->game->text;
      corner_d.x = 1;
      TextDrawer_DrawText(lighthouse_text, "PRESS OK TO SWIM TO LIGHTHOUSE", lighthouse_width - 45,
                          lighthouse_height - 54, 21, corner_d.x);
    }
  }
draw_skip_hint:;
  app11 = GetApp();
  skip_height = VCALL(app11->game->engine->renderer, RENDERER_GET_HEIGHT)(app11->game->engine->renderer);
  app12 = GetApp();
  skip_width = VCALL(app12->game->engine->renderer, RENDERER_GET_WIDTH)(app12->game->engine->renderer);
  skip_text = GetApp()->game->text;
  corner_d.x = 0;
  TextDrawer_DrawText(skip_text, "SKIP [RSK]", skip_width - 62, skip_height - 20, 21, corner_d.x);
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
    track_data->offset = REALLOC(track_data->offset, 12 * track_data->capacity);
  }
  count = track_data->count;
  track_data->count = count + 1;
  Vec3_Copy(&track_data->offset[count], (Vec3 *)&copy);
  track_data->unknown_9c = AT(short, track_data, 140);
  return Vec3_Copy(&path->offset, path->offset_2);
}

void CutscenePath_SetTrackTarget(Path *path, char *name, int track, int mode) {
  TrackData *track_data;

  track_data = (TrackData *)((int)path + track * 28);
  track_data->unknown_98 = Game_FindEntityByName(GetApp()->game, name);
  track_data->mode = mode;
}

Quad *CutsceneCue_Destroy(int cue, int should_free) {
  Quad *quads;

  quads = (Quad *)Array_Destruct(cue + 192, cue + 144, -16, (int)CutsceneQuad_Destroy);
  if (should_free != 0) {
    return (Quad *)operator_delete(cue);
  }
  return quads;
}

void CutsceneData_Free(CutsceneData *cutscene) {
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

  if (cutscene->unknown_4d4 != NULL) {
    VCALL(cutscene->unknown_4d4, OBJECT_DESTROY)(cutscene->unknown_4d4, 1);
    cutscene->unknown_4d4 = NULL;
  }
  if (cutscene->unknown_4e8 != NULL) {
    VCALL(cutscene->unknown_4e8, OBJECT_DESTROY)(cutscene->unknown_4e8, 1);
    cutscene->unknown_4e8 = NULL;
  }
  for (i = 0; cutscene->unknown_18 > i; i = (i + 1) & 255) {
    image_slot = (ImageSlot *)&cutscene->images[i];
    if (image_slot->images != NULL) {
      VCALL(image_slot->images, OBJECT_DESTROY)(image_slot->images, 1);
      image_slot_again = (ImageSlot *)&cutscene->images[i];
      image_slot_again->images = NULL;
    }
  }
  cutscene->unknown_8 = 0;
  for (j = 0; cutscene->unknown_140 > j; j = (j + 1) & 255) {
    for (k = 0; cutscene->unknown_20[j].unknown_4 > k; k = (k + 1) & 255) {
      layer_offset = 11 * k;
      for (m = 0; (layer = (Layer *)((int)cutscene->unknown_20[j].entries + layer_offset * 4))->unknown_c > m;
           m = (m + 1) & 255) {
        command_offset = 37 * m;
        command = (Command *)((int)layer->commands + command_offset * 4);
        if (command->unknown_8 == 10) {
          command_data = command->entries;
          if (command_data != NULL) {
            Array_Delete((int)command_data, 28, (int)CutsceneText_Destroy, 0);
            *(int *)(*(int *)((int)cutscene->unknown_20[j].entries + layer_offset * 4 + 40) + command_offset * 4 +
                     140) = 0;
          }
        }
      }
      commands = (Commands *)*(int *)((int)cutscene->unknown_20[j].entries + layer_offset * 4 + 40);
      if (commands != NULL) {
        operator_delete_array((int)commands);
        *(int *)((int)cutscene->unknown_20[j].entries + layer_offset * 4 + 40) = 0;
      }
    }
    layers = cutscene->unknown_20[j].entries;
    if (layers != NULL) {
      Array_Delete((int)layers, 44, (int)CutsceneLayer_Destroy, 0);
      cutscene->unknown_20[j].entries = NULL;
    }
  }
  if (cutscene->unknown_20 != NULL) {
    operator_delete_array((int)cutscene->unknown_20);
    cutscene->unknown_20 = NULL;
  }
  if (cutscene->unknown_4d8 != NULL) {
    VCALL(cutscene->unknown_4d8, OBJECT_DESTROY)(cutscene->unknown_4d8, 1);
    cutscene->unknown_4d8 = NULL;
  }
  if (cutscene->unknown_4d0 != NULL) {
    VCALL(cutscene->unknown_4d0, OBJECT_DESTROY)(cutscene->unknown_4d0, 1);
    cutscene->unknown_4d0 = NULL;
  }
  if (cutscene->unknown_4cc != NULL) {
    VCALL(cutscene->unknown_4cc, OBJECT_DESTROY)(cutscene->unknown_4cc, 1);
    cutscene->unknown_4cc = NULL;
  }
  if (cutscene->unknown_4dc != NULL) {
    VCALL(cutscene->unknown_4dc, OBJECT_DESTROY)(cutscene->unknown_4dc, 1);
    cutscene->unknown_4dc = NULL;
  }
  cutscene->unknown_14 = 0;
  cutscene->unknown_18 = 0;
  cutscene->unknown_1c = 0;
  cutscene->unknown_20 = NULL;
  cutscene->unknown_24 = 0;
  cutscene->unknown_28 = 0;
  cutscene->unknown_2c = 0;
  cutscene->unknown_140 = 0;
}

BoundingBox *CutsceneStep_Create(BoundingBox *step) {
  if (step == NULL) {
    step = operator_new(208);
    if (step == NULL) {
      step = NULL;
      return step;
    }
  }
  Array_Construct((int)step + 160, (int)step + 208, 16, (int)CutsceneQuad_Create);
  return step;
}

int CutsceneText_Destroy(int text, int free_self) {
  int result;

  result = String_Destroy((String *)(text + 12), 0);
  if (free_self != 0) {
    return operator_delete(text);
  }
  return result;
}

int Video_Pause(Video *video) {
  video->unknown_4->unknown_0->callback(video->unknown_4);
  video->unknown_1c->unknown_4 = 2;
  return 2;
}
