// Gene tonics and what they improve.

#include "bioshock.h"

GeneMachine::GeneMachine(char *name, int context) : Prop(name, context) {
  unknown_18c = 0;
  player = (Player *)GetApp()->game->FindEntityByName("player");
  radius = 0xa0000;
  is_in_use = 0;
  is_collected = 0;
  unknown_1a0 = 0;
  unknown_198 = 0;
  is_active = 1;
  unknown_19c = 0;
  is_solid = 1;
}

int GeneMachine::HandleMessage(EntityMessage *message, int) {
  char *target_name;
  Entity *target;

  if (((Message4 *)message)->unknown_8 != 20 && ((Message4 *)message)->unknown_8 != 21 &&
      ((Message4 *)message)->unknown_8 == 38) {
    player->heading = NULL;
    player->camera->SetYaw(NULL);
    target_name = ((char *)((int)this + 420));
    target = GetApp()->game->FindEntityByName(target_name);
    SendEntityEvent((int)GetApp()->game->dispatcher, this, target, 0, 38, NULL);
  }
  return 1;
}

int GeneMachine::Render() {
  App *app;
  Vec3 *position;
  Vec3 *model_position;
  Model *preview_model;
  int rotation_y;
  int rotation_z;
  App *app2;

  if (is_active != 0) {
    app = GetApp();
    app->game->renderer->DrawModel(model, 1);
    if (model_2 != NULL) {
      position = this->position;
      model_position = (Vec3 *)&model_2->position;
      model_position->x = position->x;
      model_position->y = position->y;
      model_position->z = position->z;
      preview_model = model_2;
      rotation_y = model->scale_y;
      rotation_z = model->scale_z;
      preview_model->scale_x = model->scale_x;
      preview_model->scale_y = rotation_y;
      preview_model->scale_z = rotation_z;
      model_2->SetRotation((int)model->yaw, (int)model->pitch, (int)model->roll);
      model_2->Update(0, 1);
      app2 = GetApp();
      app2->game->renderer->DrawModel(model_2, 1);
    }
    if (is_in_reach.x != 0) {
      GetApp()->game->level->tutorial->DrawPage((Prop *)((char *)((int)this + 704)), (Prop *)"Power Up (0)", 2);
    }
  }
  return 0;
}

char *GeneMachine_SetTonic(GeneMachine *machine, AnyData *choice, int first_id) {
  int tonic_id;
  unsigned int tonic;

  if (machine->category == 1) {
    first_id = 0;
  } else if (machine->category == 2) {
    first_id = 4;
  } else if (machine->category == 3) {
    first_id = 9;
  } else if (machine->category == 4) {
    first_id = 12;
  }
  tonic_id = (int)choice + first_id;
  tonic = tonic_id & 255;
  machine->item = (signed char)tonic_id;
  switch (tonic) {
  default:
    return ((char *)((int)machine + 704));
  case 0:
    return ((char *)((int)machine + 704));
  case 1:
    return (char *)STRCPY(((char *)((int)machine + 704)), "Electro Bolt");
  case 2:
    return (char *)STRCPY(((char *)((int)machine + 704)), "Incinerate");
  case 3:
    return (char *)STRCPY(((char *)((int)machine + 704)), "Telekinesis");
  case 4:
    return ((char *)((int)machine + 704));
  case 5:
    return (char *)STRCPY(((char *)((int)machine + 704)), "HypnotizeBigDaddy");
  case 6:
    return (char *)STRCPY(((char *)((int)machine + 704)), "Eve Link");
  case 7:
    return (char *)STRCPY(((char *)((int)machine + 704)), "Extra Nutrition");
  case 8:
    return (char *)STRCPY(((char *)((int)machine + 704)), "Hacker Delight");
  case 9:
    return (char *)STRCPY(((char *)((int)machine + 704)), "Medical Expert");
  case 10:
    return (char *)STRCPY(((char *)((int)machine + 704)), "Armored Shell");
  case 11:
    return (char *)STRCPY(((char *)((int)machine + 704)), "Static Discharge");
  case 12:
    return (char *)STRCPY(((char *)((int)machine + 704)), "Wrench Jockey");
  case 13:
    return (char *)STRCPY(((char *)((int)machine + 704)), "Alarm Expert");
  case 14:
    return (char *)STRCPY(((char *)((int)machine + 704)), "Focused Hacker");
  case 15:
    return (char *)STRCPY(((char *)((int)machine + 704)), "Speedy Hacker");
  }
}

// Watches for the player using the machine and hands over what was chosen.
int GeneMachine::Update(BaseEngine *) {
  unsigned char category;
  unsigned char item;
  int shop_place;
  Shelf *shelf;
  int index;
  int was_open;
  int is_using;
  EntryTable *messages;
  char *target_name;
  Entity *target;
  App *app;
  char *item_name;
  int next;
  GeneMachine *gene_machine_object;

  if (is_solid == 0) {
    return 0;
  }
  category = *(signed char *)&this->category;
  item = *(signed char *)&this->item;
  shop_place = (int)GetApp()->game->level->shop->TranslateItemCode((item << 16) | category);
  index = 0;
  while ((shelf = (Shelf *)player->inventory.tonic_list[(short)shop_place])->unknown_2 > index) {
    if (shelf->unknown_8[index] == (unsigned short)(shop_place >> 16)) {
      is_solid = 0;
    }
    next = (short)(index + 1);
    if (*(unsigned short *)(AT(int, *(int *)(AT(int, GetApp()->game->level->slot_screen, 44) + (short)shop_place * 4),
                               8) +
                            index * 2) != (unsigned short)(shop_place >> 16)) {
      index = next;
      continue;
    }
    is_solid = 0;
    index = next;
  }
  if (is_active != 0) {
    is_in_reach.x = IsPlayerFacing();
  }
  was_open = is_in_reach.x;
  if (was_open != 0 || (int)player->use_target == (int)this) {
    is_in_reach.x = player->SetUseTarget(was_open, this);
  }
  if (is_active == 0) {
    is_in_use = 0;
  } else {
    is_using = CheckZeroKeyPress();
    is_in_use = is_using;
    if (is_using != 0) {
      switch (*&this->category) {
      case 4:
        switch (this->item) {
        case 15:
          SendEntityEvent((int)GetApp()->game->dispatcher, this, player, 0, 49, NULL);
          Collect(1);
          messages = GetApp()->game->level->messages;
          item_name = "Speedy Hacker";
          messages->Add(item_name, 1);
          break;
        case 13:
          SendEntityEvent((int)GetApp()->game->dispatcher, this, player, 0, 49, NULL);
          Collect(1);
          messages = GetApp()->game->level->messages;
          item_name = "Alarm Expert";
          messages->Add(item_name, 1);
          break;
        case 14:
          SendEntityEvent((int)GetApp()->game->dispatcher, this, player, 0, 49, NULL);
          Collect(1);
          messages = GetApp()->game->level->messages;
          item_name = "Focused Hacker";
          messages->Add(item_name, 1);
          break;
        }
        break;
      case 1:
        if (this->item != 1) {
          target_name = ((char *)((int)this + 420));
          switch (this->item) {
          case 4:
            SendEntityEvent((int)GetApp()->game->dispatcher, this, player, 0, 49, NULL);
            Collect(1);
            messages = GetApp()->game->level->messages;
            item_name = "Hypnotize Big Daddy";
            messages->Add(item_name, 1);
            break;
          case 2:
            SendEntityEvent((int)GetApp()->game->dispatcher, this, player, 0, 49, NULL);
            Collect(1);
            GetApp()->game->level->messages->Add("Incinerate", 1);
            if (STRCMP(target_name, "none") == 0 || STRCMP(target_name, "undefined") == 0) {
              break;
            }
            target = GetApp()->game->FindEntityByName(target_name);
            if (target == NULL) {
              break;
            }
            app = GetApp();
            SendEntityEvent((int)app->game->dispatcher, this, target, 0, 38, NULL);
            break;
          case 3:
            SendEntityEvent((int)GetApp()->game->dispatcher, this, player, 0, 49, NULL);
            Collect(1);
            GetApp()->game->level->messages->Add("Telekinesis", 1);
            if (STRCMP(target_name, "none") == 0 || STRCMP(target_name, "undefined") == 0) {
              break;
            }
            target = GetApp()->game->FindEntityByName(target_name);
            if (target == NULL) {
              break;
            }
            app = GetApp();
            SendEntityEvent((int)app->game->dispatcher, this, target, 0, 38, NULL);
            break;
          }
        } else {
          gene_machine_object = this;
          if (STRCMP(gene_machine_object->GetName(), "GeneticMod_1") == 0) {
            SendEntityEvent((int)GetApp()->game->dispatcher, this, player, 0, 32, NULL);
            Collect(1);
            messages = GetApp()->game->level->messages;
            item_name = "ElectroBolt";
            messages->Add(item_name, 1);
          }
        }
        break;
      case 2:
        switch (this->item - 5) {
        default:
          break;
        case 0:
          SendEntityEvent((int)GetApp()->game->dispatcher, this, player, 0, 49, NULL);
          Collect(1);
          messages = GetApp()->game->level->messages;
          item_name = "Blood Lust";
          messages->Add(item_name, 1);
          break;
        case 1:
          SendEntityEvent((int)GetApp()->game->dispatcher, this, player, 0, 49, NULL);
          Collect(1);
          messages = GetApp()->game->level->messages;
          item_name = "Eve Link";
          messages->Add(item_name, 1);
          break;
        case 2:
          SendEntityEvent((int)GetApp()->game->dispatcher, this, player, 0, 49, NULL);
          Collect(1);
          messages = GetApp()->game->level->messages;
          item_name = "Extra Nutrition";
          messages->Add(item_name, 1);
          break;
        case 3:
          SendEntityEvent((int)GetApp()->game->dispatcher, this, player, 0, 49, NULL);
          Collect(1);
          messages = GetApp()->game->level->messages;
          item_name = "Hacker's Delight";
          messages->Add(item_name, 1);
          break;
        case 4:
          SendEntityEvent((int)GetApp()->game->dispatcher, this, player, 0, 49, NULL);
          Collect(1);
          messages = GetApp()->game->level->messages;
          item_name = "Medical Expert";
          messages->Add(item_name, 1);
          break;
        }
        break;
      case 3:
        switch (this->item) {
        case 12:
          SendEntityEvent((int)GetApp()->game->dispatcher, this, player, 0, 49, NULL);
          Collect(1);
          messages = GetApp()->game->level->messages;
          item_name = "Wrench Jockey";
          messages->Add(item_name, 1);
          break;
        case 10:
          SendEntityEvent((int)GetApp()->game->dispatcher, this, player, 0, 49, NULL);
          Collect(1);
          messages = GetApp()->game->level->messages;
          item_name = "Armored Shell";
          messages->Add(item_name, 1);
          break;
        case 11:
          SendEntityEvent((int)GetApp()->game->dispatcher, this, player, 0, 49, NULL);
          Collect(1);
          messages = GetApp()->game->level->messages;
          item_name = "Static Discharge";
          messages->Add(item_name, 1);
          break;
        }
        break;
      }
    }
  }
  is_moving = 0;
  return 0;
}

GeneMachine::~GeneMachine() {
  if (model != NULL) {
    delete model;
    model = NULL;
  }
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
