// Gene tonics and what they improve.

#include "bioshock.h"

GeneMachine *GeneMachine_Create(GeneMachine *gene_machine, char *name, int context) {
  if (gene_machine == NULL) {
    gene_machine = (GeneMachine *)operator_new(908);
    if (gene_machine == NULL) {
      gene_machine = NULL;
      return gene_machine;
    }
  }
  Prop_Create((Prop *)gene_machine, name, context);
  gene_machine->methods = (int)GeneMachine_methods;
  gene_machine->unknown_18c = 0;
  gene_machine->player = (Player *)Game_FindEntityByName(GetApp()->game, "player");
  gene_machine->radius = 0xa0000;
  gene_machine->is_in_use = 0;
  gene_machine->unknown_208 = 0;
  gene_machine->unknown_1a0 = 0;
  gene_machine->unknown_198 = 0;
  gene_machine->is_active = 1;
  gene_machine->unknown_19c = 0;
  gene_machine->is_solid = 1;
  return gene_machine;
}

int GeneMachine_HandleMessage(GeneMachine *gene_machine, Message4 *message) {
  char *target_name;
  Entity *target;

  if (message->unknown_8 != 20 && message->unknown_8 != 21 && message->unknown_8 == 38) {
    gene_machine->player->heading = NULL;
    VCALL(gene_machine->player->camera, CAMERA_SET_YAW)(gene_machine->player->camera, 0);
    target_name = gene_machine->target_name;
    target = Game_FindEntityByName(GetApp()->game, target_name);
    SendEntityEvent(GetApp()->game->dispatcher, (Entity *)gene_machine, target, 0, 38, NULL);
  }
  return 1;
}

int GeneMachine_Render(GeneMachine *gene_machine) {
  App *app;
  Vec3 *position;
  Vec3 *model_position;
  Model *preview_model;
  int rotation_y;
  int rotation_z;
  App *app2;

  if (gene_machine->is_active != 0) {
    app = GetApp();
    VCALL(app->game->renderer, RENDERER_DRAW_MODEL)(app->game->renderer, gene_machine->model, 1);
    if (gene_machine->model_2 != NULL) {
      position = gene_machine->position;
      model_position = (Vec3 *)&gene_machine->model_2->position;
      model_position->x = position->x;
      model_position->y = position->y;
      model_position->z = position->z;
      preview_model = gene_machine->model_2;
      rotation_y = gene_machine->model->scale_y;
      rotation_z = gene_machine->model->scale_z;
      preview_model->scale_x = gene_machine->model->scale_x;
      preview_model->scale_y = rotation_y;
      preview_model->scale_z = rotation_z;
      VCALL(gene_machine->model_2, MODEL_SET_ROTATION)(gene_machine->model_2, gene_machine->model->angle_x,
                                                       gene_machine->model->angle_y, gene_machine->model->angle_z);
      VCALL(gene_machine->model_2, MODEL_UPDATE)(gene_machine->model_2, 0, 1);
      app2 = GetApp();
      VCALL(app2->game->renderer, RENDERER_DRAW_MODEL)(app2->game->renderer, gene_machine->model_2, 1);
    }
    if (gene_machine->is_open != 0) {
      TutorialBox_DrawPage(GetApp()->game->level->tutorial, gene_machine->unknown_2c0, "Power Up (0)", 2);
    }
  }
  return 0;
}

char *GeneMachine_SetTonic(Machine3 *machine, AnyData *choice, int first_id) {
  int tonic_id;
  unsigned int tonic;

  if (machine->unknown_388 == 1) {
    first_id = 0;
  } else if (machine->unknown_388 == 2) {
    first_id = 4;
  } else if (machine->unknown_388 == 3) {
    first_id = 9;
  } else if (machine->unknown_388 == 4) {
    first_id = 12;
  }
  tonic_id = (int)choice + first_id;
  tonic = tonic_id & 255;
  machine->tonic_id = (signed char)tonic_id;
  switch (tonic) {
  default:
    return machine->unknown_2c0;
  case 0:
    return machine->unknown_2c0;
  case 1:
    return (char *)STRCPY(machine->unknown_2c0, "Electro Bolt");
  case 2:
    return (char *)STRCPY(machine->unknown_2c0, "Incinerate");
  case 3:
    return (char *)STRCPY(machine->unknown_2c0, "Telekinesis");
  case 4:
    return machine->unknown_2c0;
  case 5:
    return (char *)STRCPY(machine->unknown_2c0, "HypnotizeBigDaddy");
  case 6:
    return (char *)STRCPY(machine->unknown_2c0, "Eve Link");
  case 7:
    return (char *)STRCPY(machine->unknown_2c0, "Extra Nutrition");
  case 8:
    return (char *)STRCPY(machine->unknown_2c0, "Hacker Delight");
  case 9:
    return (char *)STRCPY(machine->unknown_2c0, "Medical Expert");
  case 10:
    return (char *)STRCPY(machine->unknown_2c0, "Armored Shell");
  case 11:
    return (char *)STRCPY(machine->unknown_2c0, "Static Discharge");
  case 12:
    return (char *)STRCPY(machine->unknown_2c0, "Wrench Jockey");
  case 13:
    return (char *)STRCPY(machine->unknown_2c0, "Alarm Expert");
  case 14:
    return (char *)STRCPY(machine->unknown_2c0, "Focused Hacker");
  case 15:
    return (char *)STRCPY(machine->unknown_2c0, "Speedy Hacker");
  }
}

// Watches for the player using the machine and hands over what was chosen.
int GeneMachine_Update(GeneMachine *gene_machine) {
  unsigned char category;
  unsigned char item;
  int shop_place;
  Shelf *shelf;
  int index;
  int was_open;
  int is_using;
  PickupMessages *messages;
  char *target_name;
  Entity *target;
  App *app;
  char *item_name;
  int next;
  GeneMachine *gene_machine_object;

  if (gene_machine->is_solid == 0) {
    return 0;
  }
  category = gene_machine->category;
  item = *(signed char *)&gene_machine->item;
  shop_place = (int)Shop_TranslateItemCode(GetApp()->game->level->shop, (item << 16) | category);
  index = 0;
  while ((shelf = (Shelf *)gene_machine->player->tonic_list[(short)shop_place])->unknown_2 > index) {
    if (shelf->unknown_8[index] == (unsigned short)(shop_place >> 16)) {
      gene_machine->is_solid = 0;
    }
    next = (short)(index + 1);
    if (*(unsigned short *)(AT(int, *(int *)(AT(int, GetApp()->game->level->slot_screen, 44) + (short)shop_place * 4),
                               8) +
                            index * 2) != (unsigned short)(shop_place >> 16)) {
      index = next;
      continue;
    }
    gene_machine->is_solid = 0;
    index = next;
  }
  if (gene_machine->is_active != 0) {
    gene_machine->is_open = Entity_IsPlayerFacing((EntityObject *)gene_machine);
  }
  was_open = gene_machine->is_open;
  if (was_open != 0 || gene_machine->player->unknown_238 == (int)gene_machine) {
    gene_machine->is_open =
        Player_SetUseTarget((PlayerView20 *)gene_machine->player, was_open, (UseTarget *)gene_machine);
  }
  if (gene_machine->is_active == 0) {
    gene_machine->is_in_use = 0;
  } else {
    is_using = CheckZeroKeyPress((Owner2 *)gene_machine);
    gene_machine->is_in_use = is_using;
    if (is_using != 0) {
      switch (*(unsigned char *)&gene_machine->category) {
      case 4:
        switch (gene_machine->item) {
        case 15:
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)gene_machine, (Entity *)gene_machine->player, 0, 49,
                          NULL);
          Loot_Collect((Loot *)gene_machine, 1);
          messages = GetApp()->game->level->messages;
          item_name = "Speedy Hacker";
          PickupMessages_Add(messages, item_name, 1);
          break;
        case 13:
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)gene_machine, (Entity *)gene_machine->player, 0, 49,
                          NULL);
          Loot_Collect((Loot *)gene_machine, 1);
          messages = GetApp()->game->level->messages;
          item_name = "Alarm Expert";
          PickupMessages_Add(messages, item_name, 1);
          break;
        case 14:
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)gene_machine, (Entity *)gene_machine->player, 0, 49,
                          NULL);
          Loot_Collect((Loot *)gene_machine, 1);
          messages = GetApp()->game->level->messages;
          item_name = "Focused Hacker";
          PickupMessages_Add(messages, item_name, 1);
          break;
        }
        break;
      case 1:
        if (gene_machine->item != 1) {
          target_name = gene_machine->target_name;
          switch (gene_machine->item) {
          case 4:
            SendEntityEvent(GetApp()->game->dispatcher, (Entity *)gene_machine, (Entity *)gene_machine->player, 0, 49,
                            NULL);
            Loot_Collect((Loot *)gene_machine, 1);
            messages = GetApp()->game->level->messages;
            item_name = "Hypnotize Big Daddy";
            PickupMessages_Add(messages, item_name, 1);
            break;
          case 2:
            SendEntityEvent(GetApp()->game->dispatcher, (Entity *)gene_machine, (Entity *)gene_machine->player, 0, 49,
                            NULL);
            Loot_Collect((Loot *)gene_machine, 1);
            PickupMessages_Add(GetApp()->game->level->messages, "Incinerate", 1);
            if (STRCMP(target_name, "none") == 0 || STRCMP(target_name, "undefined") == 0) {
              break;
            }
            target = Game_FindEntityByName(GetApp()->game, target_name);
            if (target == NULL) {
              break;
            }
            app = GetApp();
            SendEntityEvent(app->game->dispatcher, (Entity *)gene_machine, target, 0, 38, NULL);
            break;
          case 3:
            SendEntityEvent(GetApp()->game->dispatcher, (Entity *)gene_machine, (Entity *)gene_machine->player, 0, 49,
                            NULL);
            Loot_Collect((Loot *)gene_machine, 1);
            PickupMessages_Add(GetApp()->game->level->messages, "Telekinesis", 1);
            if (STRCMP(target_name, "none") == 0 || STRCMP(target_name, "undefined") == 0) {
              break;
            }
            target = Game_FindEntityByName(GetApp()->game, target_name);
            if (target == NULL) {
              break;
            }
            app = GetApp();
            SendEntityEvent(app->game->dispatcher, (Entity *)gene_machine, target, 0, 38, NULL);
            break;
          }
        } else {
          gene_machine_object = gene_machine;
          if (STRCMP(VCALL(gene_machine_object, 24)(gene_machine_object), "GeneticMod_1") == 0) {
            SendEntityEvent(GetApp()->game->dispatcher, (Entity *)gene_machine, (Entity *)gene_machine->player, 0, 32,
                            NULL);
            Loot_Collect((Loot *)gene_machine, 1);
            messages = GetApp()->game->level->messages;
            item_name = "ElectroBolt";
            PickupMessages_Add(messages, item_name, 1);
          }
        }
        break;
      case 2:
        switch (gene_machine->item - 5) {
        default:
          break;
        case 0:
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)gene_machine, (Entity *)gene_machine->player, 0, 49,
                          NULL);
          Loot_Collect((Loot *)gene_machine, 1);
          messages = GetApp()->game->level->messages;
          item_name = "Blood Lust";
          PickupMessages_Add(messages, item_name, 1);
          break;
        case 1:
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)gene_machine, (Entity *)gene_machine->player, 0, 49,
                          NULL);
          Loot_Collect((Loot *)gene_machine, 1);
          messages = GetApp()->game->level->messages;
          item_name = "Eve Link";
          PickupMessages_Add(messages, item_name, 1);
          break;
        case 2:
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)gene_machine, (Entity *)gene_machine->player, 0, 49,
                          NULL);
          Loot_Collect((Loot *)gene_machine, 1);
          messages = GetApp()->game->level->messages;
          item_name = "Extra Nutrition";
          PickupMessages_Add(messages, item_name, 1);
          break;
        case 3:
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)gene_machine, (Entity *)gene_machine->player, 0, 49,
                          NULL);
          Loot_Collect((Loot *)gene_machine, 1);
          messages = GetApp()->game->level->messages;
          item_name = "Hacker's Delight";
          PickupMessages_Add(messages, item_name, 1);
          break;
        case 4:
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)gene_machine, (Entity *)gene_machine->player, 0, 49,
                          NULL);
          Loot_Collect((Loot *)gene_machine, 1);
          messages = GetApp()->game->level->messages;
          item_name = "Medical Expert";
          PickupMessages_Add(messages, item_name, 1);
          break;
        }
        break;
      case 3:
        switch (gene_machine->item) {
        case 12:
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)gene_machine, (Entity *)gene_machine->player, 0, 49,
                          NULL);
          Loot_Collect((Loot *)gene_machine, 1);
          messages = GetApp()->game->level->messages;
          item_name = "Wrench Jockey";
          PickupMessages_Add(messages, item_name, 1);
          break;
        case 10:
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)gene_machine, (Entity *)gene_machine->player, 0, 49,
                          NULL);
          Loot_Collect((Loot *)gene_machine, 1);
          messages = GetApp()->game->level->messages;
          item_name = "Armored Shell";
          PickupMessages_Add(messages, item_name, 1);
          break;
        case 11:
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)gene_machine, (Entity *)gene_machine->player, 0, 49,
                          NULL);
          Loot_Collect((Loot *)gene_machine, 1);
          messages = GetApp()->game->level->messages;
          item_name = "Static Discharge";
          PickupMessages_Add(messages, item_name, 1);
          break;
        }
        break;
      }
    }
  }
  gene_machine->is_moving = 0;
  return 0;
}

Quad *GeneMachine_Destroy(GeneMachine *gene_machine, int free_memory) {
  Quad *result;

  gene_machine->methods = (int)GeneMachine_methods;
  if (gene_machine->model != NULL) {
    VCALL(gene_machine->model, MODEL_DESTROY)(gene_machine->model, 1);
    gene_machine->model = NULL;
  }
  result = Prop_Destroy((Prop *)gene_machine, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)gene_machine);
  }
  return result;
}

char *TonicType_GetName(int unused_value, int tonic_type) {
  switch (tonic_type) {
  default:
    break;
  case -1:
    return "Empty Slot";
  case 2:
    return "Eve Link";
  case 21:
    return "Bloodlust";
  case 3:
    return "Wrench Jockey";
  case 4:
    return "Focused Hacker";
  case 22:
    return "Alarm Expert";
  case 5:
    return "Static Damage";
  case 6:
    return "Armored Shell";
  case 7:
    return "Medical Expert";
  case 8:
    return "Extra Nutrition";
  case 9:
    return "Hackers Delight";
  case 10:
    return "Speedy Hacker";
  case 11:
    return "Wrench Lurker";
  case 12:
    return "Machine Buster";
  case 17:
    return "Electrobolt";
  case 18:
    return "Incinerate";
  case 19:
    return "Telekinesis";
  case 0:
  case 1:
  case 13:
  case 14:
  case 15:
  case 16:
  case 20:
    break;
  }
  return (char *)text_onics_improve_your_ability;
}
