// Writes the player and the level to the saved game.

#include "bioshock.h"

Save *SaveGame_Create(Save *save) {
  if (save == NULL) {
    save = (Save *)operator_new(3956);
    if (save == NULL) {
      save = NULL;
      return save;
    }
  }
  Array_Construct((int)save + 3108, (int)&save->unknown_ce4, 48, (int)SaveSlot_Create);
  Array_Construct((int)&save->coder, (int)&save->coder.min_x, 12, (int)Vec3_Create);
  save->file_manager = GetApp()->game->engine->files;
  return save;
}

void SaveGame_CreateFile(SaveGame *save) {
  int file_name;
  char marker[96];
  int transfer_file_name;
  int zeros[224];
  int new_file_name;
  int *files;
  int old_name;
  int *new_files;
  int old_new_name;
  int remaining;
  int *transfer_files;
  int file;
  int old_transfer_name;
  int *password_files;
  int *password_files2;

  files = save->files;
  String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
  save->file = VCALL(files, FILE_OPEN)(files, &file_name, 2);
  old_name = file_name;
  FREE(old_name);
  if (save->file == 0) {
    remaining = 104000;
    MEMSET(zeros, 0, 1000);
    new_files = save->files;
    String_CreateLimited((String *)&new_file_name, "savedata.dat", NULL);
    save->file = VCALL(new_files, 4)(new_files, &new_file_name, 4);
    old_new_name = new_file_name;
    FREE(old_new_name);
    do {
      remaining -= 1000;
      VCALL(save->files, FILE_WRITE)(save->files, save->file, zeros, 1000);
    } while (remaining >= 0);
    SoundPlayer_SetVolume(GetApp()->game->sound, 40);
    STRCPY(GetApp()->game->password, blank_password);
    GetApp()->game->has_password = 0;
  }
  if (save->file != 0) {
    VCALL(save->files, FILE_SEEK)(save->files, save->file, 0, 50);
    save->volume = AT(short, GetApp()->game->sound, 36);
    VCALL(save->files, FILE_WRITE)(save->files, save->file, &save->volume, 2);
  }
  VCALL(save->files, FILE_CLOSE)(save->files, save->file);
  save->file = 0;
  transfer_files = save->files;
  String_CreateLimited((String *)&transfer_file_name, "savedata.dat", NULL);
  file = VCALL(transfer_files, 4)(transfer_files, &transfer_file_name, 2);
  old_transfer_name = transfer_file_name;
  FREE(old_transfer_name);
  if (file != 0) {
    VCALL(save->files, FILE_SEEK)(save->files, file, 0, 103000);
    STRCPY(marker, "\r\n***GAME_TRANSFER_DATA***\r\n");
    VCALL(save->files, FILE_WRITE)(save->files, file, marker, 100);
    VCALL(save->files, FILE_SEEK)(save->files, file, 0, 0x192be);
    password_files = save->files;
    VCALL(password_files, 16)(password_files, file, &GetApp()->game->has_password, 4);
    VCALL(save->files, FILE_SEEK)(save->files, file, 0, 0x192c6);
    password_files2 = save->files;
    VCALL(password_files2, 16)(password_files2, file, GetApp()->game->password, 100);
  }
  VCALL(save->files, FILE_CLOSE)(save->files, file);
}

void SaveGame_DecodePassword(Save *save) {
  Packed packed;
  char password[100];
  unsigned int i;

  STRCPY(password, GetApp()->game->password);
  for (i = 0; (unsigned int)STRLEN(password) > i; i++) {
    *(unsigned char *)((int)&packed + i) = (signed char)Password_DecodeChar(password[i]);
  }
  save->unknown_96e = 80 * (packed.unknown_0 & 63);
  save->unknown_970 = (unsigned int)(packed.unknown_0 * 0x200000) >> 29;
  save->unknown_984 = (unsigned int)(packed.unknown_0 * 0x40000) >> 29;
  save->unknown_972 = (unsigned int)(packed.unknown_c * 4) >> 26;
  save->unknown_978 = (unsigned int)(packed.unknown_0 * 128) >> 31;
  save->unknown_97c = AT(short, &packed, 4) & 1;
  save->unknown_9ba = (unsigned int)(packed.unknown_4 * 32768) >> 31;
  save->unknown_9bc = (unsigned int)(packed.unknown_4 * 128) >> 31;
  save->unknown_9c0 = (unsigned int)(packed.unknown_c * 0x80000) >> 31;
  save->unknown_9be = (unsigned int)(packed.unknown_c * 0x40000) >> 31;
  save->unknown_9c2 = (unsigned int)(packed.unknown_c * 32768) >> 31;
  save->unknown_9d0 = (unsigned int)(packed.unknown_c * 16384) >> 31;
  save->unknown_9d2 = (unsigned int)(packed.unknown_c * 8192) >> 31;
  save->unknown_9d4 = (unsigned int)(packed.unknown_c * 4096) >> 31;
  save->unknown_986 = (unsigned int)(packed.unknown_0 * 1024) >> 26;
  save->unknown_988 = (unsigned int)(packed.unknown_0 * 4) >> 27;
  save->unknown_98a = (unsigned int)(packed.unknown_4 * 0x4000000) >> 27;
  save->unknown_98c = (unsigned int)(packed.unknown_4 * 0x40000) >> 26;
  save->unknown_9a2 = (unsigned int)(packed.unknown_4 * 1024) >> 27;
  save->unknown_990 = (unsigned int)(packed.unknown_4 * 4) >> 27;
  save->unknown_992 = ((unsigned int)(packed.unknown_8 * 1024) >> 26) * 3;
  save->unknown_994 = ((unsigned int)(packed.unknown_8 * 4) >> 26) * 3;
  save->unknown_996 = (packed.unknown_c & 63) * 3;
  save->unknown_998 = (unsigned int)(packed.unknown_c * 0x100000) >> 28;
  save->unknown_ce4 = AT(signed char, &packed, 8) & 7;
  save->unknown_ce5 = (signed char)((unsigned int)(packed.unknown_8 * 0x4000000) >> 29);
  save->unknown_ce6 = (signed char)((unsigned int)(packed.unknown_8 * 0x200000) >> 29);
}

int SaveGame_HasFreeSpace(Game6 *game, unsigned int bytes_needed) {
  if ((unsigned int)VCALL(game->unknown_1cc->unknown_8, 52)(game->unknown_1cc->unknown_8) < bytes_needed) {
    return 0;
  }
  return 1;
}

int SaveGame_LoadSettings(SaveGame *save) {
  int file_name;
  int *files;
  int file;
  int old_name;
  short volume;
  short sound_volume;
  int second_file;
  int old_name2;
  int result;
  int *volume_files;
  int *volume_close_files;
  int *password_files;
  int *password_files2;
  int *password_files3;

  files = GetApp()->game->engine->files;
  String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
  file = VCALL(files, FILE_OPEN)(files, &file_name, 1);
  old_name = file_name;
  FREE(old_name);
  if (file != 0) {
    volume_files = files;
    VCALL(volume_files, 32)(volume_files, file, 0, 50);
    VCALL(files, FILE_READ)(files, file, &GetApp()->game->save->volume, 2);
    volume = GetApp()->game->save->volume;
    GetApp()->game->sound->volume = volume;
    sound_volume = GetApp()->game->save->volume;
    SoundPlayer_SetVolume(GetApp()->game->sound, sound_volume);
    volume_close_files = files;
    VCALL(volume_close_files, 8)(volume_close_files, file);
  }
  String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
  second_file = VCALL(files, FILE_OPEN)(files, &file_name, 1);
  old_name2 = file_name;
  result = FREE(old_name2);
  if (second_file != 0) {
    password_files = files;
    VCALL(password_files, 32)(password_files, second_file, 0, 0x192be);
    VCALL(files, FILE_READ)(files, second_file, &GetApp()->game->has_password, 4);
    password_files2 = files;
    VCALL(password_files2, 32)(password_files2, second_file, 0, 0x192c6);
    VCALL(files, FILE_READ)(files, second_file, GetApp()->game->password, 100);
    password_files3 = files;
    return VCALL(password_files3, 8)(password_files3, second_file);
  }
  return result;
}

// Packs the player's progress into a 20-letter password so it can be moved to another phone.
void SaveGame_MakePassword(SaveGame *save, PlayerData *player_data) {
  PasswordBits bits;
  char password[100];
  int char_text;
  char marker[100];
  int file_name;
  int byte_index;
  short dollars;
  int round_up;
  int has_dollars;
  int old_word;
  int slot;
  unsigned short first_owned;
  int first_word;
  int packed;
  unsigned short second_owned;
  int second_word;
  unsigned short third_owned;
  int third_word;
  BlankRecord *record;
  int byte_value;
  int i;
  int sum_index;
  int checksum;
  int char_index;
  int *files;
  int file;
  int old_text;
  int *flag_files;
  int *password_files;

  byte_index = 0;
  do {
    *(unsigned char *)((int)&bits + byte_index) = 0;
    byte_index++;
  } while (byte_index < 20);
  bits.unknown_0 = (bits.unknown_0 & -64) | (save->unknown_96e / 80) & 63;
  bits.unknown_0 = (*(unsigned short *)&save->unknown_970 & 7) << 8 | (bits.unknown_0 & -1793);
  bits.unknown_0 = (*(unsigned short *)&save->unknown_984 & 7) << 11 | (bits.unknown_0 & -14337);
  dollars = save->dollars;
  if (dollars % 80 > 40) {
    round_up = 1;
  } else {
    round_up = 0;
  }
  has_dollars = dollars / 80 + round_up;
  old_word = bits.old_word;
  if (has_dollars != 0) {
    has_dollars = 1;
  }
  bits.old_word = (has_dollars & 63) << 24 | (old_word & -1056964609);
  bits.unknown_0 = (save->unknown_978 & 1) << 24 | (bits.unknown_0 & -16777217);
  bits.unknown_4 = (bits.unknown_4 & -2) | (*(unsigned short *)&save->unknown_97c & 1);
  bits.unknown_4 = (*(unsigned short *)&save->unknown_9ba & 1) << 16 | (bits.unknown_4 & -65537);
  bits.unknown_4 = (save->unknown_9bc & 1) << 24 | (bits.unknown_4 & -16777217);
  bits.old_word = (save->unknown_9c0 & 1) << 12 | (bits.old_word & -4097);
  bits.old_word = (save->unknown_9be & 1) << 13 | (bits.old_word & -8193);
  bits.old_word = (save->unknown_9c2 & 1) << 16 | (bits.old_word & -65537);
  bits.old_word = (save->unknown_9d0 & 1) << 17 | (bits.old_word & -131073);
  bits.old_word = (save->unknown_9d2 & 1) << 18 | (bits.old_word & -262145);
  bits.old_word = (save->unknown_9d4 & 1) << 19 | (bits.old_word & -524289);
  bits.unknown_0 = ((save->unknown_986 + save->unknown_99a) & 63) << 16 | (bits.unknown_0 & -4128769);
  bits.unknown_0 = ((save->unknown_988 + save->unknown_99a) & 31) << 25 | (bits.unknown_0 & -1040187393);
  bits.unknown_4 = ((save->unknown_98a + save->unknown_99e) & 31) << 1 | (bits.unknown_4 & -63);
  bits.unknown_4 = ((*(unsigned short *)&save->unknown_98c + save->unknown_9a0) & 63) << 8 | (bits.unknown_4 & -16129);
  bits.unknown_4 = ((save->unknown_98e + save->unknown_9a2) & 31) << 17 | (bits.unknown_4 & -4063233);
  bits.unknown_4 = ((save->unknown_990 + save->unknown_9a4) & 31) << 25 | (bits.unknown_4 & -1040187393);
  bits.unknown_8 = ((save->unknown_992 + save->unknown_9a6) / 3 & 63) << 16 | (bits.unknown_8 & -4128769);
  bits.unknown_8 = ((save->unknown_994 + save->unknown_9a8) / 3 & 63) << 24 | (bits.unknown_8 & -1056964609);
  bits.old_word = (bits.old_word & -64) | (save->unknown_996 + save->unknown_9aa) / 3 & 63;
  bits.old_word = (save->unknown_998 & 15) << 8 | (bits.old_word & -3841);
  bits.unknown_8 = (bits.unknown_8 & -8) | (*(unsigned char *)&save->unknown_ce4 & 7);
  bits.unknown_8 = (*(unsigned char *)&save->unknown_ce5 & 7) << 3 | (bits.unknown_8 & -57);
  bits.unknown_8 = (*(unsigned char *)&save->unknown_ce6 & 7) << 8 | (bits.unknown_8 & -1793);
  slot = 0;
  do {
    if (slot == 0) {
      first_owned = save->first_owned;
      first_word = bits.packed;
      packed = (first_owned & 1) << 11 | (first_word & -2049);
      bits.packed = packed;
    } else if (slot == 1) {
      second_owned = save->second_owned;
      second_word = bits.packed;
      packed = (second_owned & 1) << 16 | (second_word & -65537);
      bits.packed = packed;
    } else if (slot == 2) {
      third_owned = save->third_owned;
      third_word = bits.packed;
      packed = (third_owned & 1) << 12 | (third_word & -4097);
      bits.packed = packed;
    } else if (slot == 3) {
      packed = (save->unknown_cb4 & 1) << 13 | (bits.packed & -8193);
      bits.packed = packed;
    }
    record = (BlankRecord *)((int)save + slot * 48);
    byte_value = (int)record + 3072;
    for (i = 0; record->unknown_c26 > i; i++) {
      switch (*(short *)((int)record + i * 2 + 3136) - 2) {
      default:
        break;
      case 0:
      case 1:
      case 2:
      case 3:
      case 4:
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
      case 10:
        bits.packed |= 1;
        break;
      }
    }
    slot = (short)(slot + 1);
  } while (slot < 4);
  sum_index = 0;
  checksum = 0;
  do {
    if (sum_index != 18) {
      byte_value = *(unsigned char *)((int)&bits + sum_index);
      checksum = byte_value + checksum;
    }
    sum_index++;
  } while (sum_index < 20);
  bits.packed = ((checksum - ((int)(checksum + ((unsigned int)(checksum >> 31) >> 28)) >> 4) * 16) & 31) << 17 |
                (bits.packed & -4063233);
  memcpy(password, empty_password, 100);
  char_text = *(const int *)&empty_char_text;
  char_index = 0;
  do {
    EncodePasswordChar(*(unsigned char *)((int)&bits + char_index), (char *)&char_text);
    STRCAT(password, &char_text);
    char_index++;
  } while (char_index < 20);
  GetApp()->game->has_password = 1;
  STRCPY(GetApp()->game->password, password);
  files = save->files;
  String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
  file = VCALL(files, FILE_OPEN)(files, &file_name, 2);
  old_text = file_name;
  FREE(old_text);
  if (file != 0) {
    VCALL(save->files, FILE_SEEK)(save->files, file, 0, 103000);
    STRCPY(marker, "\r\n***GAME_TRANSFER_DATA***\r\n");
    VCALL(save->files, FILE_WRITE)(save->files, file, marker, 100);
    VCALL(save->files, FILE_SEEK)(save->files, file, 0, 0x192be);
    flag_files = save->files;
    VCALL(flag_files, 16)(flag_files, file, &GetApp()->game->has_password, 4);
    VCALL(save->files, FILE_SEEK)(save->files, file, 0, 0x192c6);
    password_files = save->files;
    VCALL(password_files, 16)(password_files, file, GetApp()->game->password, 100);
  }
  VCALL(save->files, FILE_CLOSE)(save->files, file);
}

void SaveGame_PrepareFile(SaveGame *save) {
  int file_name;
  int *files;
  int file;
  int old_text;
  BrewHelpers *helpers;
  App *app;
  App *app2;

  files = save->files;
  String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
  file = VCALL(files, FILE_OPEN)(files, &file_name, 1);
  old_text = file_name;
  FREE(old_text);
  helpers = GET_HELPER();
  if (file == 0) {
    app = helpers->GetAppInstance();
    VCALL(app->game->engine->files, FILE_CLOSE)(app->game->engine->files, file);
    SaveGame_CreateFile(save);
  } else {
    app2 = helpers->GetAppInstance();
    VCALL(app2->game->engine->files, FILE_CLOSE)(app2->game->engine->files, file);
    SaveGame_LoadSettings(save);
  }
}

// Writes the state of the whole level, every enemy, door and machine, to the save file.
void SaveGame_Write(SaveGame *save, int save_kind) {
  int header[29];
  Date date;
  int file_name;
  char marker[16];
  char old_marker[12];
  int slot_file_name;
  int position[2];
  int text;
  int zeros[238];
  int new_file_name;
  int copy_buffer[7];
  int seconds;
  int entity_count;
  int count_index;
  int *files;
  int old_file_name;
  App *app;
  int *read_files;
  int read_file;
  int old_read_name;
  int copied;
  int *second_read_files;
  int second_read_file;
  int old_second_name;
  int second_copied;
  int *slot_files;
  int old_slot_name;
  int *continue_files;
  int old_continue_name;
  int *new_files;
  int old_new_name;
  int remaining;
  int *data_files;
  int old_data_name;
  int old_data_name2;
  unsigned int cutscene_index;
  unsigned int message_index;
  int splicer_index;
  int i;
  int j;
  int k;
  int m;
  int n;
  int p;
  int q;
  int prop_index;
  int bot_index;
  int turret_index;
  int camera_index;
  int lock_index;
  int gene_machine_index;
  int machine_index;
  int byte_count;
  EntitySlot *machine_slot;
  EntitySlot *machine_slot2;
  EntitySlot *machine_slot3;
  EntitySlot *gene_machine_slot;
  EntitySlot *gene_machine_slot2;
  EntitySlot *gene_machine_slot3;
  GeneMachine *gene_machine;
  EntitySlot *lock_slot;
  EntitySlot *lock_slot2;
  EntitySlot *lock_slot3;
  Lock *lock;
  EntitySlot *lock_slot4;
  EntitySlot *camera_slot;
  EntitySlot *camera_slot2;
  EntitySlot *camera_slot3;
  Camera14 *camera;
  EntitySlot *turret_slot;
  EntitySlot *turret_slot2;
  EntitySlot *turret_slot3;
  Turret *turret;
  EntitySlot *bot_slot;
  EntitySlot *bot_slot2;
  EntitySlot *bot_slot3;
  SecurityBot *bot;
  EntitySlot *prop_slot;
  EntitySlot *prop_slot2;
  EntitySlot *prop_slot3;
  Prop3 *prop;
  EntitySlot *door_slot;
  EntitySlot *door_slot2;
  EntitySlot *door_slot3;
  Door *door;
  EntitySlot *trigger_slot;
  EntitySlot *trigger_slot2;
  EntitySlot *trigger_slot3;
  TriggerCopy *trigger;
  char *objective_text;
  int has_item;
  EntitySlot *nitro_slot;
  EntitySlot *nitro_slot2;
  EntitySlot *nitro_slot3;
  NitroSplicer2 *nitro_splicer;
  EntitySlot *leadhead_slot;
  EntitySlot *leadhead_slot2;
  EntitySlot *leadhead_slot3;
  LeadheadSplicer2 *leadhead_splicer;
  EntitySlot *steinman_slot;
  EntitySlot *steinman_slot2;
  EntitySlot *steinman_slot3;
  Steinman2 *steinman;
  EntitySlot *sister_slot;
  EntitySlot *sister_slot2;
  EntitySlot *sister_slot3;
  LittleSister *little_sister;
  unsigned char sister_state;
  EntitySlot *daddy_slot;
  EntitySlot *daddy_slot2;
  EntitySlot *daddy_slot3;
  BigDaddy7 *big_daddy;
  EntitySlot *splicer_slot;
  EntitySlot *splicer_slot2;
  EntitySlot *splicer_slot3;
  Splicer2 *splicer;
  EntitySlot *count_slot;
  EntitySlot *count_slot2;
  unsigned short splicers;
  EntitySlot *count_slot3;
  unsigned short big_daddies;
  EntitySlot *count_slot4;
  unsigned short little_sisters;
  EntitySlot *count_slot5;
  unsigned short steinmans;
  EntitySlot *count_slot6;
  unsigned short leadheads;
  EntitySlot *count_slot7;
  unsigned short nitros;
  EntitySlot *count_slot8;
  unsigned short triggers;
  EntitySlot *count_slot9;
  unsigned short doors;
  EntitySlot *count_slot10;
  unsigned short props;
  EntitySlot *count_slot11;
  unsigned short bots;
  EntitySlot *count_slot12;
  unsigned short turrets;
  EntitySlot *count_slot13;
  unsigned short cameras;
  EntitySlot *count_slot14;
  unsigned short locks;
  EntitySlot *count_slot15;
  unsigned short gene_machines;
  EntitySlot *count_slot16;
  unsigned short vending_machines;
  SecurityBot *bot_copy;
  TriggerCopy *trigger_copy;
  TriggerCopy *trigger_copy2;
  NitroSplicer2 *nitro_copy;
  LeadheadSplicer2 *leadhead_copy;
  Steinman2 *steinman_copy;
  LittleSister *sister_copy;
  BigDaddy7 *daddy_copy;
  Splicer2 *splicer_copy;

  if (Game_IsPauseBlocked(GetApp()->game) != 0) {
    SaveGame_CreateFile(save);
    date.unknown_10 = 0;
    AEE_GETJULIANDATE(date.unknown_10, &date);
    STRCPY(header, line_break_text);
    count_index = 0;
    entity_count = *(int *)&GetApp()->game->entity_count;
    save->splicer_count = 0;
    save->big_daddy_count = 0;
    save->little_sister_count = 0;
    save->steinman_count = 0;
    save->trigger_count = 0;
    save->door_count = 0;
    save->prop_count = 0;
    save->bot_count = 0;
    save->turret_count = 0;
    save->camera_count = 0;
    save->leadhead_count = 0;
    save->nitro_count = 0;
    save->lock_count = 0;
    save->gene_machine_count = 0;
    save->vending_machine_count = 0;
    for (; count_index < entity_count; count_index = (short)(count_index + 1)) {
      count_slot = (EntitySlot *)&GetApp()->game->entities[count_index];
      if (count_slot->entity != NULL) {
        count_slot2 = (EntitySlot *)&GetApp()->game->entities[count_index];
        if (count_slot2->entity->type == 14) {
          splicers = save->splicer_count;
          save->splicer_count = splicers + 1;
        }
        count_slot3 = (EntitySlot *)&GetApp()->game->entities[count_index];
        if (count_slot3->entity->type == 2) {
          big_daddies = save->big_daddy_count;
          save->big_daddy_count = big_daddies + 1;
        }
        count_slot4 = (EntitySlot *)&GetApp()->game->entities[count_index];
        if (count_slot4->entity->type == 8) {
          little_sisters = save->little_sister_count;
          save->little_sister_count = little_sisters + 1;
        }
        count_slot5 = (EntitySlot *)&GetApp()->game->entities[count_index];
        if (count_slot5->entity->type == 10) {
          steinmans = save->steinman_count;
          save->steinman_count = steinmans + 1;
        }
        count_slot6 = (EntitySlot *)&GetApp()->game->entities[count_index];
        if (count_slot6->entity->type == 16) {
          leadheads = save->leadhead_count;
          save->leadhead_count = leadheads + 1;
        }
        count_slot7 = (EntitySlot *)&GetApp()->game->entities[count_index];
        if (count_slot7->entity->type == 15) {
          nitros = save->nitro_count;
          save->nitro_count = nitros + 1;
        }
        count_slot8 = (EntitySlot *)&GetApp()->game->entities[count_index];
        if (count_slot8->entity->type == 24) {
          triggers = save->trigger_count;
          save->trigger_count = triggers + 1;
        }
        count_slot9 = (EntitySlot *)&GetApp()->game->entities[count_index];
        if (count_slot9->entity->type == 26) {
          doors = save->door_count;
          save->door_count = doors + 1;
        }
        count_slot10 = (EntitySlot *)&GetApp()->game->entities[count_index];
        if (count_slot10->entity->type == 25) {
          props = save->prop_count;
          save->prop_count = props + 1;
        }
        count_slot11 = (EntitySlot *)&GetApp()->game->entities[count_index];
        if (count_slot11->entity->type == 4) {
          bots = save->bot_count;
          save->bot_count = bots + 1;
        }
        count_slot12 = (EntitySlot *)&GetApp()->game->entities[count_index];
        if (count_slot12->entity->type == 6) {
          turrets = save->turret_count;
          save->turret_count = turrets + 1;
        }
        count_slot13 = (EntitySlot *)&GetApp()->game->entities[count_index];
        if (count_slot13->entity->type == 5) {
          cameras = save->camera_count;
          save->camera_count = cameras + 1;
        }
        count_slot14 = (EntitySlot *)&GetApp()->game->entities[count_index];
        if (count_slot14->entity->type == 30) {
          locks = save->lock_count;
          save->lock_count = locks + 1;
        }
        count_slot15 = (EntitySlot *)&GetApp()->game->entities[count_index];
        if (count_slot15->entity->type == 31) {
          gene_machines = save->gene_machine_count;
          save->gene_machine_count = gene_machines + 1;
        }
        count_slot16 = (EntitySlot *)&GetApp()->game->entities[count_index];
        if (count_slot16->entity->type == 23) {
          vending_machines = save->vending_machine_count;
          save->vending_machine_count = vending_machines + 1;
        }
      }
    }
    if (save_kind == 10) {
      files = save->files;
      String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
      save->file = VCALL(files, FILE_OPEN)(files, &file_name, 2);
      old_file_name = file_name;
      FREE(old_file_name);
      memcpy(marker, "SAVED", 20);
      VCALL(save->files, FILE_SEEK)(save->files, save->file, 0, 30);
      VCALL(save->files, FILE_WRITE)(save->files, save->file, marker, 10);
      STRCPY(marker, "SAVED_1");
      VCALL(save->files, FILE_WRITE)(save->files, save->file, marker, 10);
      VCALL(save->files, FILE_SEEK)(save->files, save->file, 0, 24000);
      STRCPY(header, "\r\n***LEVEL_DATA_SAVE_SLOT_SKIP***");
      app = GetApp();
      switch (app->game->level_number) {
      case 3:
      case 5:
        read_files = save->files;
        String_CreateLimited((String *)&seconds, "savedata.dat", NULL);
        read_file = VCALL(read_files, 4)(read_files, &seconds, 1);
        old_read_name = seconds;
        FREE(old_read_name);
        VCALL(save->files, FILE_SEEK)(save->files, read_file, 0, 10);
        VCALL(save->files, FILE_READ)(save->files, read_file, old_marker, 10);
        if (read_file == 0) {
          for (;;) {
          }
        }
        VCALL(save->files, FILE_SEEK)(save->files, read_file, 0, 43000);
        if (STRCMP(old_marker, "EXIST1") == 0) {
          VCALL(save->files, FILE_SEEK)(save->files, save->file, 0, 83000);
          copied = 0;
          do {
            VCALL(save->files, FILE_READ)(save->files, read_file, copy_buffer, 1000);
            VCALL(save->files, FILE_WRITE)(save->files, save->file, copy_buffer, 1000);
            copied += 1000;
          } while (copied < 20000);
        }
        VCALL(save->files, FILE_CLOSE)(save->files, read_file);
        break;
      case 2:
      case 4:
        second_read_files = save->files;
        String_CreateLimited((String *)&seconds, "savedata.dat", NULL);
        second_read_file = VCALL(second_read_files, 4)(second_read_files, &seconds, 1);
        old_second_name = seconds;
        FREE(old_second_name);
        VCALL(save->files, FILE_SEEK)(save->files, second_read_file, 0, 20);
        VCALL(save->files, FILE_READ)(save->files, second_read_file, old_marker, 10);
        if (second_read_file == 0) {
          for (;;) {
          }
        }
        VCALL(save->files, FILE_SEEK)(save->files, second_read_file, 0, 63000);
        if (STRCMP(old_marker, "EXIST2") == 0) {
          VCALL(save->files, FILE_SEEK)(save->files, save->file, 0, 83000);
          second_copied = 0;
          do {
            VCALL(save->files, FILE_READ)(save->files, second_read_file, copy_buffer, 1000);
            VCALL(save->files, FILE_WRITE)(save->files, save->file, copy_buffer, 1000);
            second_copied += 1000;
          } while (second_copied < 20000);
        }
        VCALL(save->files, FILE_CLOSE)(save->files, second_read_file);
        break;
      }
      if (save->file == 0) {
        slot_files = save->files;
        String_CreateLimited((String *)&slot_file_name, "saveslot.dat", NULL);
        save->file = VCALL(slot_files, 4)(slot_files, &slot_file_name, 4);
        old_slot_name = slot_file_name;
        FREE(old_slot_name);
      }
    seek_level_data:;
      if (save_kind == 10) {
        VCALL(save->files, FILE_SEEK)(save->files, save->file, 0, 24000);
      }
    } else {
      if (save_kind == 0) {
        continue_files = save->files;
        String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
        save->file = VCALL(continue_files, 4)(continue_files, &file_name, 2);
        old_continue_name = file_name;
        FREE(old_continue_name);
        if (save->file == 0) {
          remaining = 104000;
          MEMSET(zeros, 0, 1000);
          new_files = save->files;
          String_CreateLimited((String *)&new_file_name, "savedata.dat", NULL);
          save->file = VCALL(new_files, 4)(new_files, &new_file_name, 4);
          old_new_name = new_file_name;
          FREE(old_new_name);
          do {
            remaining -= 1000;
            VCALL(save->files, FILE_WRITE)(save->files, save->file, zeros, 1000);
          } while (remaining >= 0);
        }
        memcpy(marker, "CONTINUE", 20);
        VCALL(save->files, FILE_SEEK)(save->files, save->file, 0, 0);
        VCALL(save->files, FILE_WRITE)(save->files, save->file, marker, 10);
        VCALL(save->files, FILE_SEEK)(save->files, save->file, 0, 0);
        VCALL(save->files, FILE_SEEK)(save->files, save->file, 0, 100);
        MEMSET(header, 0, 100);
        STRCPY(header, "\r\n***CONTINUE DATA***");
        goto seek_level_data;
      }
      data_files = save->files;
      if (save_kind == 1) {
        String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
        save->file = VCALL(data_files, 4)(data_files, &file_name, 2);
        old_data_name = file_name;
        FREE(old_data_name);
        VCALL(save->files, FILE_SEEK)(save->files, save->file, 0, 43000);
        STRCPY(header, "\r\n***LEVEL_DATA_1_SKIP***");
      } else {
        String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
        save->file = VCALL(data_files, 4)(data_files, &file_name, 2);
        old_data_name2 = file_name;
        FREE(old_data_name2);
        VCALL(save->files, FILE_SEEK)(save->files, save->file, 0, 63000);
        STRCPY(header, "\r\n***LEVEL_DATA_2_SKIP***");
      }
    }
    AT(unsigned char, header, 97) = 104;
    AT(unsigned char, header, 98) = 13;
    AT(unsigned char, header, 99) = 10;
    VCALL(save->files, FILE_WRITE)(save->files, save->file, header, 100);
    AT(unsigned char, header, 97) = 32;
    cutscene_index = 0;
    save->unknown_c = AT(short, GetApp()->game, 540);
    for (;;) {
      GetApp();
      if (cutscene_index >= 3) {
        break;
      }
      *(signed char *)((int)save + cutscene_index + 2273) =
          *(signed char *)((int)GetApp()->game->level + cutscene_index + 652);
      cutscene_index = (cutscene_index + 1) & 255;
    }
    message_index = 0;
    for (;;) {
      GetApp();
      if (message_index >= 8) {
        break;
      }
      *(signed char *)((int)save + message_index + 2276) =
          *(signed char *)((int)GetApp()->game->level + message_index + 655);
      message_index = (message_index + 1) & 255;
    }
    save->unknown_8ec = *(signed char *)&GetApp()->game->level->flag;
    STRCPY(save->unknown_8ed, GetApp()->game->level->message_text);
    LevelLoader_CopyLevelName(GetApp()->game->level->loader, old_marker);
    STRCPY(save->unknown_91f, old_marker);
    save->unknown_c = AT(short, GetApp()->game, 540);
    VCALL(save->files, FILE_WRITE)(save->files, save->file, &save->unknown_c, 2376);
    splicer_index = 0;
    byte_count = 2376;
    for (; splicer_index < entity_count; splicer_index = (splicer_index + 1) & 255) {
      splicer_slot = (EntitySlot *)&GetApp()->game->entities[splicer_index];
      if (splicer_slot->entity != NULL) {
        splicer_slot2 = (EntitySlot *)&GetApp()->game->entities[splicer_index];
        if (splicer_slot2->entity->type == 14) {
          splicer_slot3 = (EntitySlot *)&GetApp()->game->entities[splicer_index];
          STRCPY(save->splicer_record, VCALL(splicer_slot3->entity, ENTITY_GET_NAME)(splicer_slot3->entity));
          splicer = (Splicer2 *)Game_FindEntityByName(GetApp()->game, save->splicer_record);
          save->unknown_9c = splicer->unknown_74;
          save->unknown_a4 = splicer->unknown_7c;
          save->unknown_a0 = splicer->unknown_78;
          splicer_copy = splicer;
          VCALL(splicer_copy, ENTITY_GET_POSITION)(position, splicer_copy);
          Vec3_Copy(&save->offset, (Vec3 *)position);
          save->unknown_a8 = splicer->unknown_258;
          save->unknown_ac = splicer->unknown_2e8;
          save->unknown_b0 = splicer->unknown_39c;
          save->unknown_b4 = splicer->unknown_408;
          VCALL(save->files, FILE_WRITE)(save->files, save->file, save->splicer_record, 140);
          byte_count += 140;
        }
      }
    }
    for (i = 0; i < entity_count; i = (i + 1) & 255) {
      daddy_slot = (EntitySlot *)&GetApp()->game->entities[i];
      if (daddy_slot->entity != NULL) {
        daddy_slot2 = (EntitySlot *)&GetApp()->game->entities[i];
        if (daddy_slot2->entity->type == 2) {
          daddy_slot3 = (EntitySlot *)&GetApp()->game->entities[i];
          STRCPY(save->big_daddy_record, VCALL(daddy_slot3->entity, ENTITY_GET_NAME)(daddy_slot3->entity));
          big_daddy = (BigDaddy7 *)Game_FindEntityByName(GetApp()->game, save->big_daddy_record);
          save->unknown_128 = big_daddy->unknown_74;
          save->unknown_130 = big_daddy->unknown_7c;
          save->unknown_12c = big_daddy->unknown_78;
          daddy_copy = big_daddy;
          VCALL(daddy_copy, ENTITY_GET_POSITION)(position, daddy_copy);
          Vec3_Copy(&save->offset_2, (Vec3 *)position);
          save->unknown_134 = big_daddy->unknown_258;
          save->unknown_138 = big_daddy->unknown_304;
          VCALL(save->files, FILE_WRITE)(save->files, save->file, save->big_daddy_record, 132);
          byte_count += 132;
        }
      }
    }
    for (j = 0; j < entity_count; j = (j + 1) & 255) {
      sister_slot = (EntitySlot *)&GetApp()->game->entities[j];
      if (sister_slot->entity != NULL) {
        sister_slot2 = (EntitySlot *)&GetApp()->game->entities[j];
        if (sister_slot2->entity->type == 8) {
          sister_slot3 = (EntitySlot *)&GetApp()->game->entities[j];
          STRCPY(save->sister_record, VCALL(sister_slot3->entity, ENTITY_GET_NAME)(sister_slot3->entity));
          little_sister = (LittleSister *)Game_FindEntityByName(GetApp()->game, save->sister_record);
          save->unknown_1ac = little_sister->is_solid;
          save->unknown_1b0 = little_sister->is_active_2;
          sister_copy = little_sister;
          VCALL(sister_copy, ENTITY_GET_POSITION)(position, sister_copy);
          Vec3_Copy(&save->offset_3, (Vec3 *)position);
          save->unknown_1b8 = *(signed char *)&little_sister->state;
          save->unknown_1b4 = little_sister->is_defeated;
          sister_state = *(signed char *)&little_sister->state;
          if (sister_state == 9 || sister_state == 10 || sister_state == 11) {
            little_sister->is_solid = 0;
          } else if ((sister_state == 5 || sister_state == 4) && little_sister->is_dead != 0) {
            little_sister->is_solid = 0;
            save->unknown_1ac = 0;
          }
          VCALL(save->files, FILE_WRITE)(save->files, save->file, save->sister_record, 128);
          byte_count += 128;
        }
      }
    }
    for (k = 0; k < entity_count; k = (k + 1) & 255) {
      steinman_slot = (EntitySlot *)&GetApp()->game->entities[k];
      if (steinman_slot->entity != NULL) {
        steinman_slot2 = (EntitySlot *)&GetApp()->game->entities[k];
        if (steinman_slot2->entity->type == 10) {
          steinman_slot3 = (EntitySlot *)&GetApp()->game->entities[k];
          STRCPY(save->steinman_record, VCALL(steinman_slot3->entity, ENTITY_GET_NAME)(steinman_slot3->entity));
          steinman = (Steinman2 *)Game_FindEntityByName(GetApp()->game, save->steinman_record);
          save->unknown_22c = steinman->unknown_74;
          save->unknown_234 = steinman->unknown_7c;
          save->unknown_230 = steinman->unknown_78;
          steinman_copy = steinman;
          VCALL(steinman_copy, ENTITY_GET_POSITION)(position, steinman_copy);
          Vec3_Copy(&save->offset_4, (Vec3 *)position);
          save->unknown_240 = steinman->unknown_21c;
          save->unknown_238 = steinman->unknown_164;
          save->unknown_23c = steinman->unknown_1e8;
          VCALL(save->files, FILE_WRITE)(save->files, save->file, save->steinman_record, 136);
          byte_count += 136;
        }
      }
    }
    for (m = 0; m < entity_count; m = (m + 1) & 255) {
      leadhead_slot = (EntitySlot *)&GetApp()->game->entities[m];
      if (leadhead_slot->entity != NULL) {
        leadhead_slot2 = (EntitySlot *)&GetApp()->game->entities[m];
        if (leadhead_slot2->entity->type == 16) {
          leadhead_slot3 = (EntitySlot *)&GetApp()->game->entities[m];
          STRCPY(save->leadhead_record, VCALL(leadhead_slot3->entity, ENTITY_GET_NAME)(leadhead_slot3->entity));
          leadhead_splicer = (LeadheadSplicer2 *)Game_FindEntityByName(GetApp()->game, save->leadhead_record);
          save->unknown_2b4 = leadhead_splicer->unknown_74;
          save->unknown_2bc = leadhead_splicer->unknown_7c;
          save->unknown_2b8 = leadhead_splicer->unknown_78;
          leadhead_copy = leadhead_splicer;
          VCALL(leadhead_copy, ENTITY_GET_POSITION)(position, leadhead_copy);
          Vec3_Copy(&save->offset_5, (Vec3 *)position);
          save->unknown_2c0 = leadhead_splicer->unknown_258;
          save->unknown_2c4 = leadhead_splicer->unknown_2c8;
          VCALL(save->files, FILE_WRITE)(save->files, save->file, save->leadhead_record, 132);
          byte_count += 132;
        }
      }
    }
    for (n = 0; n < entity_count; n = (n + 1) & 255) {
      nitro_slot = (EntitySlot *)&GetApp()->game->entities[n];
      if (nitro_slot->entity != NULL) {
        nitro_slot2 = (EntitySlot *)&GetApp()->game->entities[n];
        if (nitro_slot2->entity->type == 15) {
          nitro_slot3 = (EntitySlot *)&GetApp()->game->entities[n];
          STRCPY(save->nitro_record, VCALL(nitro_slot3->entity, ENTITY_GET_NAME)(nitro_slot3->entity));
          nitro_splicer = (NitroSplicer2 *)Game_FindEntityByName(GetApp()->game, save->nitro_record);
          save->unknown_338 = nitro_splicer->unknown_74;
          save->unknown_340 = nitro_splicer->unknown_7c;
          save->unknown_33c = nitro_splicer->unknown_78;
          nitro_copy = nitro_splicer;
          VCALL(nitro_copy, ENTITY_GET_POSITION)(position, nitro_copy);
          Vec3_Copy(&save->offset_6, (Vec3 *)position);
          save->unknown_344 = nitro_splicer->unknown_258;
          save->unknown_348 = nitro_splicer->unknown_2e0;
          VCALL(save->files, FILE_WRITE)(save->files, save->file, save->nitro_record, 132);
          byte_count += 132;
        }
      }
    }
    for (p = 0; p < entity_count; p = (p + 1) & 255) {
      trigger_slot = (EntitySlot *)&GetApp()->game->entities[p];
      if (trigger_slot->entity != NULL) {
        trigger_slot2 = (EntitySlot *)&GetApp()->game->entities[p];
        if (trigger_slot2->entity->type == 24) {
          trigger_slot3 = (EntitySlot *)&GetApp()->game->entities[p];
          STRCPY(save->trigger_record, VCALL(trigger_slot3->entity, ENTITY_GET_NAME)(trigger_slot3->entity));
          trigger = (TriggerCopy *)Game_FindEntityByName(GetApp()->game, save->trigger_record);
          save->unknown_3b0 = trigger->unknown_74;
          GetApp();
          trigger_copy = trigger;
          if (STRCMP(VCALL(trigger_copy, ENTITY_GET_NAME)(trigger_copy), "zTRIGGER_23") != 0) {
            objective_text = GetApp()->game->level->message_text;
            trigger_copy2 = trigger;
            if (STRCMP(VCALL(trigger_copy2, ENTITY_GET_NAME)(trigger_copy2), objective_text) == 0) {
              save->unknown_3b0 = 1;
            }
          }
          has_item = trigger->has_item;
          if (has_item != 0) {
            has_item = 1;
          }
          save->has_item = has_item;
          VCALL(save->files, FILE_WRITE)(save->files, save->file, save->trigger_record, 108);
          byte_count += 108;
        }
      }
    }
    for (q = 0; q < entity_count; q = (q + 1) & 255) {
      door_slot = (EntitySlot *)&GetApp()->game->entities[q];
      if (door_slot->entity != NULL) {
        door_slot2 = (EntitySlot *)&GetApp()->game->entities[q];
        if (door_slot2->entity->type == 26) {
          door_slot3 = (EntitySlot *)&GetApp()->game->entities[q];
          STRCPY(save->door_record, VCALL(door_slot3->entity, ENTITY_GET_NAME)(door_slot3->entity));
          door = (Door *)Game_FindEntityByName(GetApp()->game, save->door_record);
          save->unknown_41c = (int)door->is_locked;
          save->unknown_420 = door->is_solid;
          VCALL(save->files, FILE_WRITE)(save->files, save->file, save->door_record, 108);
          byte_count += 108;
        }
      }
    }
    for (prop_index = 0; prop_index < entity_count; prop_index = (prop_index + 1) & 255) {
      prop_slot = (EntitySlot *)&GetApp()->game->entities[prop_index];
      if (prop_slot->entity != NULL) {
        prop_slot2 = (EntitySlot *)&GetApp()->game->entities[prop_index];
        if (prop_slot2->entity->type == 25) {
          prop_slot3 = (EntitySlot *)&GetApp()->game->entities[prop_index];
          STRCPY(save->prop_record, VCALL(prop_slot3->entity, ENTITY_GET_NAME)(prop_slot3->entity));
          prop = (Prop3 *)Game_FindEntityByName(GetApp()->game, save->prop_record);
          save->unknown_488 = prop->unknown_74;
          save->unknown_490 = prop->unknown_20c;
          save->unknown_48c = prop->unknown_208;
          save->unknown_494 = prop->unknown_7c;
          save->unknown_498 = prop->unknown_290;
          save->unknown_49c = prop->unknown_164;
          VCALL(save->files, FILE_WRITE)(save->files, save->file, save->prop_record, 124);
          byte_count += 124;
        }
      }
    }
    header[28] = (int)save->unknown_504;
    header[27] = (int)&save->offset_7;
    for (bot_index = 0; bot_index < entity_count; bot_index = (bot_index + 1) & 255) {
      bot_slot = (EntitySlot *)&GetApp()->game->entities[bot_index];
      if (bot_slot->entity != NULL) {
        bot_slot2 = (EntitySlot *)&GetApp()->game->entities[bot_index];
        if (bot_slot2->entity->type == 4) {
          bot_slot3 = (EntitySlot *)&GetApp()->game->entities[bot_index];
          STRCPY(save->bot_record, VCALL(bot_slot3->entity, ENTITY_GET_NAME)(bot_slot3->entity));
          bot = (SecurityBot *)Game_FindEntityByName(GetApp()->game, save->bot_record);
          if (bot->target != NULL) {
            STRCPY(header[28], VCALL(bot->target, ENTITY_GET_NAME)(bot->target));
          }
          bot_copy = bot;
          VCALL(bot_copy, ENTITY_GET_POSITION)(position, bot_copy);
          Vec3_Copy((Vec3 *)header[27], (Vec3 *)position);
          save->unknown_574 = bot->is_solid;
          save->unknown_578 = bot->is_dead;
          save->unknown_580 = bot->is_waiting;
          save->unknown_57c = bot->is_active_2;
          save->unknown_594 = bot->is_stunned;
          save->unknown_590 = bot->unknown_2e8;
          save->unknown_5a0 = bot->is_active;
          save->unknown_5a4 = bot->is_awake;
          if (bot->hack_status != 1) {
            save->unknown_58a = bot->hack_status;
          } else {
            save->unknown_58a = 0;
          }
          save->unknown_58c = bot->health;
          save->unknown_598 = bot->unknown_154;
          save->unknown_5a8 = bot->unknown_24c;
          save->unknown_5ac = bot->alarm_countdown;
          VCALL(save->files, FILE_WRITE)(save->files, save->file, save->bot_record, 272);
          byte_count += 272;
        }
      }
    }
    header[26] = (int)save->unknown_614;
    for (turret_index = 0; turret_index < entity_count; turret_index = (turret_index + 1) & 255) {
      turret_slot = (EntitySlot *)&GetApp()->game->entities[turret_index];
      if (turret_slot->entity != NULL) {
        turret_slot2 = (EntitySlot *)&GetApp()->game->entities[turret_index];
        if (turret_slot2->entity->type == 6) {
          turret_slot3 = (EntitySlot *)&GetApp()->game->entities[turret_index];
          STRCPY(save->turret_record, VCALL(turret_slot3->entity, ENTITY_GET_NAME)(turret_slot3->entity));
          turret = (Turret *)Game_FindEntityByName(GetApp()->game, save->turret_record);
          if (turret->target != NULL) {
            STRCPY(header[26], VCALL(turret->target, ENTITY_GET_NAME)(turret->target));
          }
          save->unknown_678 = turret->is_solid;
          save->unknown_67c = turret->is_dead;
          save->unknown_680 = turret->is_active_2;
          save->unknown_690 = turret->is_stunned;
          save->unknown_68c = turret->unknown_2e8;
          save->unknown_686 = turret->hack_status;
          save->unknown_688 = turret->health;
          save->unknown_694 = turret->unknown_154;
          save->unknown_6a0 = turret->unknown_33c;
          if (PlayerStats_Get((int)&GetApp()->game->level->player->inventory, 5) > 0) {
            save->unknown_69c = turret->unknown_24c;
          } else {
            *(unsigned char *)&save->unknown_69c = 0;
          }
          VCALL(save->files, FILE_WRITE)(save->files, save->file, save->turret_record, 244);
          byte_count += 244;
        }
      }
    }
    header[25] = (int)save->unknown_708;
    for (camera_index = 0; camera_index < entity_count; camera_index = (camera_index + 1) & 255) {
      camera_slot = (EntitySlot *)&GetApp()->game->entities[camera_index];
      if (camera_slot->entity != NULL) {
        camera_slot2 = (EntitySlot *)&GetApp()->game->entities[camera_index];
        if (camera_slot2->entity->type == 5) {
          camera_slot3 = (EntitySlot *)&GetApp()->game->entities[camera_index];
          STRCPY(save->camera_record, VCALL(camera_slot3->entity, ENTITY_GET_NAME)(camera_slot3->entity));
          camera = (Camera14 *)Game_FindEntityByName(GetApp()->game, save->camera_record);
          if (camera->unknown_2d8 != NULL) {
            STRCPY(header[25], VCALL(camera->unknown_2d8, 24)(camera->unknown_2d8));
          }
          save->unknown_76c = camera->unknown_74;
          save->unknown_770 = camera->unknown_78;
          save->unknown_774 = camera->unknown_7c;
          save->unknown_784 = camera->unknown_84;
          save->unknown_780 = camera->unknown_2e8;
          save->unknown_77a = camera->unknown_149;
          save->unknown_77c = camera->unknown_150;
          save->unknown_788 = camera->unknown_154;
          save->unknown_798 = camera->unknown_24c;
          save->unknown_794 = camera->unknown_39c;
          save->unknown_790 = camera->unknown_398;
          save->unknown_79c = camera->unknown_3a0;
          VCALL(save->files, FILE_WRITE)(save->files, save->file, save->camera_record, 252);
          byte_count += 252;
        }
      }
    }
    for (lock_index = 0; lock_index < entity_count; lock_index = (lock_index + 1) & 255) {
      lock_slot = (EntitySlot *)&GetApp()->game->entities[lock_index];
      if (lock_slot->entity != NULL) {
        lock_slot2 = (EntitySlot *)&GetApp()->game->entities[lock_index];
        if (lock_slot2->entity->type == 30) {
          lock_slot3 = (EntitySlot *)&GetApp()->game->entities[lock_index];
          STRCPY(save->lock_record, VCALL(lock_slot3->entity, ENTITY_GET_NAME)(lock_slot3->entity));
          lock = (Lock *)Game_FindEntityByName(GetApp()->game, save->lock_record);
          lock_slot4 = (EntitySlot *)&GetApp()->game->entities[lock_index];
          STRCPY(save->lock_record, VCALL(lock_slot4->entity, ENTITY_GET_NAME)(lock_slot4->entity));
          save->unknown_804 = lock->is_solid;
          VCALL(save->files, FILE_WRITE)(save->files, save->file, save->lock_record, 104);
          byte_count += 104;
        }
      }
    }
    for (gene_machine_index = 0; gene_machine_index < entity_count;
         gene_machine_index = (gene_machine_index + 1) & 255) {
      gene_machine_slot = (EntitySlot *)&GetApp()->game->entities[gene_machine_index];
      if (gene_machine_slot->entity != NULL) {
        gene_machine_slot2 = (EntitySlot *)&GetApp()->game->entities[gene_machine_index];
        if (gene_machine_slot2->entity->type == 31) {
          gene_machine_slot3 = (EntitySlot *)&GetApp()->game->entities[gene_machine_index];
          STRCPY(save->gene_machine_record,
                 VCALL(gene_machine_slot3->entity, ENTITY_GET_NAME)(gene_machine_slot3->entity));
          gene_machine = (GeneMachine *)Game_FindEntityByName(GetApp()->game, save->gene_machine_record);
          save->unknown_86c = gene_machine->is_solid;
          save->unknown_874 = gene_machine->is_in_use;
          save->unknown_870 = gene_machine->unknown_208;
          save->unknown_878 = gene_machine->is_active_2;
          if ((int)GetApp()->game->level->event_sender == (int)gene_machine) {
            save->unknown_86c = 1;
            save->unknown_874 = 1;
            save->unknown_870 = 0;
            save->unknown_878 = 1;
          }
          VCALL(save->files, FILE_WRITE)(save->files, save->file, save->gene_machine_record, 116);
          byte_count += 116;
        }
      }
    }
    for (machine_index = 0; machine_index < entity_count; machine_index = (machine_index + 1) & 255) {
      machine_slot = (EntitySlot *)&GetApp()->game->entities[machine_index];
      if (machine_slot->entity != NULL) {
        machine_slot2 = (EntitySlot *)&GetApp()->game->entities[machine_index];
        if (machine_slot2->entity->type == 23) {
          machine_slot3 = (EntitySlot *)&GetApp()->game->entities[machine_index];
          STRCPY(save->vending_machine_record, VCALL(machine_slot3->entity, ENTITY_GET_NAME)(machine_slot3->entity));
          save->unknown_8e0 = AT(signed char, Game_FindEntityByName(GetApp()->game, save->vending_machine_record), 674);
          VCALL(save->files, FILE_WRITE)(save->files, save->file, save->vending_machine_record, 101);
          byte_count += 101;
        }
      }
    }
    SPRINTF(&text, "SIZE:%d", byte_count);
    STRCAT(header, &text);
    AEE_GETJULIANDATE(date.unknown_10, &date);
    seconds = date.seconds;
    SPRINTF(&text, "Time %d:%d:%d", date.unknown_6, date.unknown_8, seconds);
    STRCAT(header, &text);
    VCALL(save->files, FILE_WRITE)(save->files, save->file, header, 100);
    VCALL(save->files, FILE_CLOSE)(save->files, save->file);
    save->file = 0;
  }
}

// Stores the player's health, weapons, powers and position in the save file.
void SaveGame_WritePlayer(SaveGame *save, int save_kind) {
  int header[27];
  int position[3];
  char level_name[20];
  int file_name;
  char size_text[8];
  App *app;
  Arrow *arrow;
  int weapon_slot;
  int upgrade_slot;
  UpgradeRecord *upgrade_record;
  signed char weapon_kind;
  unsigned int ammo_index;
  int spot_box;
  RevivePoint *spot;
  int weapon_index;
  PauseMenu *menu;
  short first_goal_count;
  int i;
  short second_goal_count;
  int j;
  int category;
  BlankRecord *record;
  unsigned short slot_count;
  short owned_tonic_count;
  unsigned short extra_slots;
  int blank_index;
  BlankRecord *blank_record;
  int equipped_index;
  int k;
  int zero;
  int plasmid_index;
  PlayerData *player_data;
  int *files;
  int old_file_name;
  int old_file_name2;
  int next_slot;
  BlankRecord *owned_record;
  BlankRecord *equipped_record;
  short second_goal;
  short first_goal;

  if (Game_IsPauseBlocked(GetApp()->game) == 0) {
    return;
  }
  STRCPY(header, line_break_text);
  if (GetApp()->game->level->player == NULL || GetApp()->game->level->player->hand_model == NULL) {
    return;
  }
  save->level_number = AT(short, GetApp()->game, 540);
  save->unknown_c22 = *(short *)&GetApp()->game->current_level;
  app = GetApp();
  VCALL(app->game->level->player, ENTITY_GET_POSITION)(position, app->game->level->player);
  header[26] = (int)&save->offset_8;
  Vec3_Copy(&save->offset_8, (Vec3 *)position);
  arrow = (Arrow *)GetApp()->game->level->player->guide_arrow;
  header[25] = (int)save + 3584;
  if (arrow != NULL) {
    AT(short, header[25], 232) = GetApp()->game->level->player->guide_arrow->route;
  }
  save->route_id = *(signed char *)&GetApp()->game->level->hud->shown_number;
  save->unknown_960 = -Camera_GetYaw(GetApp()->game->level->player->camera);
  save->unknown_964 = (int)GetApp()->game->level->player->hand_model->pitch;
  save->unknown_968 = (int)GetApp()->game->level->player->hand_model->roll;
  save->unknown_96e = GetApp()->game->level->player->adam;
  save->unknown_974 = GetApp()->game->level->player->health;
  save->unknown_978 = GetApp()->game->level->has_health_upgrade;
  save->unknown_97c = GetApp()->game->level->player->eve;
  save->unknown_980 = GetApp()->game->level->has_eve_upgrade;
  save->dollars = GetApp()->game->level->player->dollars;
  save->unknown_970 = GetApp()->game->level->player->eve_hypo_count;
  save->unknown_984 = GetApp()->game->level->player->medkit_count;
  AT(short, header[25], 224) = GetApp()->game->level->player->bonus_item_count;
  weapon_slot = 1;
  save->unknown_ee4 = GetApp()->game->level->is_bonus_tip_shown;
  do {
    upgrade_slot = 0;
    do {
      if (*(int *)((int)GetApp()->game->level->player + weapon_slot * 4 + 504) != 0) {
        upgrade_record = (UpgradeRecord *)((int)save + weapon_slot * 48 + upgrade_slot * 16);
        upgrade_record->unknown_dcc =
            *(short *)(*(int *)((int)GetApp()->game->level->player + weapon_slot * 4 + 504) + upgrade_slot * 16 + 104);
        upgrade_record->unknown_dca =
            *(short *)(*(int *)((int)GetApp()->game->level->player + weapon_slot * 4 + 504) + upgrade_slot * 16 + 102);
        upgrade_record->unknown_dd4 =
            *(int *)(*(int *)((int)GetApp()->game->level->player + weapon_slot * 4 + 504) + upgrade_slot * 16 + 112);
      }
      upgrade_slot = (short)(upgrade_slot + 1);
    } while (upgrade_slot < 3);
    weapon_slot = (short)(weapon_slot + 1);
  } while (weapon_slot < 5);
  *(signed char *)&save->unknown_9ad = AT(signed char, GetApp()->game->level->player, 544);
  *(signed char *)&save->unknown_9ac = AT(signed char, GetApp()->game->level->player, 540);
  if (GetApp()->game->level->player->pistol != NULL) {
    save->unknown_9ae = GetApp()->game->level->player->pistol->pistol_ammo_type;
  }
  if (GetApp()->game->level->player->machine_gun != NULL) {
    save->unknown_9af = GetApp()->game->level->player->machine_gun->pistol_ammo_type;
  }
  if (GetApp()->game->level->player->shotgun != NULL) {
    save->unknown_9b0 = GetApp()->game->level->player->shotgun->pistol_ammo_type;
  }
  GetApp();
  if (GetApp()->game->level->flag == 4 || GetApp()->game->level->flag == 1 || GetApp()->game->level->flag == 5) {
    weapon_kind = *(signed char *)&GetApp()->game->level->player->pending_hand;
  } else {
    weapon_kind = *(signed char *)&GetApp()->game->level->player->active_hand;
  }
  save->weapon_kind = weapon_kind;
  save->unknown_ce9 = *(signed char *)&GetApp()->game->level->little_sister_count;
  save->unknown_ce8 = *(signed char *)&GetApp()->game->level->total_harvested;
  save->unknown_ce7 = GetApp()->game->level->total_rescued;
  save->unknown_ce4 = GetApp()->game->level->unknown_278;
  save->unknown_ce6 = *(signed char *)&GetApp()->game->level->sisters_harvested;
  save->unknown_ce5 = *(signed char *)&GetApp()->game->level->sisters_rescued;
  save->unknown_cec = GetApp()->game->level->unknown_1ec;
  save->level_view = (LevelView *)GetApp()->game->level->unknown_74;
  save->unknown_d28 = GetApp()->game->level->is_door_tip_ready;
  LevelLoader_CopyLevelName(GetApp()->game->level->loader, level_name);
  STRCPY(save->unknown_cf0, level_name);
  ammo_index = 0;
  save->unknown_d31 = *(signed char *)&GetApp()->game->level->player->weapon_cycle_step;
  for (; *(unsigned char *)&save->unknown_d31 > ammo_index; ammo_index = (ammo_index + 1) & 255) {
    *(signed char *)((int)save + ammo_index + 3372) =
        *(signed char *)((int)GetApp()->game->level->player + ammo_index + 604);
  }
  Vec3_Copy(&save->offset_10, (Vec3 *)&GetApp()->game->level->revive_point->angle_x);
  Vec3_Copy(&save->offset_9, (Vec3 *)GetApp()->game->level->revive_point);
  spot_box = (int)save + 3404;
  spot = GetApp()->game->level->revive_point;
  save->unknown_dac = spot->bounds.min_x;
  save->unknown_db0 = spot->bounds.min_y;
  save->unknown_db4 = spot->bounds.min_z;
  save->unknown_db8 = spot->bounds.max_x;
  save->unknown_dbc = spot->bounds.max_y;
  save->unknown_dc0 = spot->bounds.max_z;
  BoundingBox_BuildCorners((BoundingBox *)spot_box);
  weapon_index = 0;
  save->unknown_dc4 = AT(int, GetApp()->game->level->revive_point, 144);
  do {
    if (*(int *)((int)GetApp()->game->level->player + weapon_index * 4 + 504) != 0 &&
        AT(unsigned char, *(int *)((int)GetApp()->game->level->player + weapon_index * 4 + 504), 91) != 0) {
      *(short *)((int)save + weapon_index * 2 + 2490) = 1;
    } else {
      *(short *)((int)save + weapon_index * 2 + 2490) = 0;
    }
    weapon_index = (short)(weapon_index + 1);
  } while (weapon_index < 5);
  save->unknown_9b4 = GetApp()->game->level->unknown_154;
  save->unknown_9b8 = *(signed char *)&GetApp()->game->level->difficulty_step;
  AT(short, save, 3104) = GetApp()->game->level->tonics_collected;
  save->unknown_ecc = 0;
  save->unknown_ed0 = GetApp()->game->level->is_pistol_ammo_tip_shown;
  save->unknown_ed4 = GetApp()->game->level->is_machine_gun_ammo_tip_shown;
  save->unknown_ed8 = GetApp()->game->level->is_shotgun_ammo_tip_shown;
  if (GetApp()->game->level->shop != NULL) {
    save->unknown_ebc = GetApp()->game->level->shop->unknown_d6a4;
    save->unknown_ec0 = GetApp()->game->level->shop->unknown_d6a8;
    save->unknown_ec4 = GetApp()->game->level->shop->unknown_d6ac;
    save->unknown_ec8 = GetApp()->game->level->shop->unknown_d6b0;
  }
  menu = GetApp()->game->level->pause_menu;
  STRCPY(GetApp()->game->save->unknown_9d8, menu->unknown_171e6);
  first_goal_count = GetApp()->game->radio_message_count;
  GetApp()->game->save->first_goal_count = first_goal_count;
  for (i = 1; GetApp()->game->save->first_goal_count >= i; i = (short)(i + 1)) {
    first_goal = *(short *)((int)GetApp()->game->level->pause_menu + i * 2 + 33756);
    *(short *)((int)GetApp()->game->save + i * 2 + 3022) = first_goal;
  }
  second_goal_count = GetApp()->game->audio_diary_count;
  GetApp()->game->save->second_goal_count = second_goal_count;
  for (j = 1; GetApp()->game->save->second_goal_count >= j; j = (short)(j + 1)) {
    second_goal = *(short *)((int)GetApp()->game->level->pause_menu + j * 2 + 0x105c8);
    *(short *)((int)GetApp()->game->save + j * 2 + 3084) = second_goal;
  }
  category = 0;
  do {
    if (GetApp()->game->level->player == NULL) {
      return;
    }
    record = (BlankRecord *)((int)save + category * 48);
    record->unknown_c24 = GetApp()->game->level->player->tonic_list[category]->level_value;
    slot_count = AT(short, *(int *)(AT(int, GetApp()->game->level->slot_screen, 44) + category * 4), 4);
    record->unknown_c26 =
        slot_count + *(unsigned short *)&GetApp()->game->level->player->tonic_list[category]->max_value;
    record->extra_slots = AT(short, *(int *)(AT(int, GetApp()->game->level->slot_screen, 44) + category * 4), 4);
    owned_tonic_count = GetApp()->game->level->player->tonic_list[category]->max_value;
    record->owned_tonic_count = owned_tonic_count;
    record->unknown_c26 = *(unsigned short *)&record->unknown_c26 + 1;
    extra_slots = record->extra_slots;
    blank_index = 0;
    do {
      blank_record = (BlankRecord *)((int)record + blank_index * 2);
      blank_record->unknown_c2c = 3;
      blank_index = (short)(blank_index + 1);
      *(unsigned short *)&blank_record->unknown_c40 = 65535;
    } while (blank_index < 10);
    equipped_index = 0;
    next_slot = 0;
    for (; equipped_index < owned_tonic_count; equipped_index = (short)(equipped_index + 1)) {
      equipped_record = (BlankRecord *)((int)record + next_slot * 2);
      equipped_record->unknown_c2c = 1;
      equipped_record->unknown_c40 = GetApp()->game->level->player->tonic_list[category]->tonic_id[equipped_index];
      next_slot = (short)(next_slot + 1);
    }
    for (k = 0; k < (short)(extra_slots + 1); k = (short)(k + 1)) {
      owned_record = (BlankRecord *)((int)record + next_slot * 2);
      owned_record->unknown_c2c = 2;
      owned_record->unknown_c40 =
          *(short *)(AT(int, *(int *)(AT(int, GetApp()->game->level->slot_screen, 44) + category * 4), 8) + k * 2);
      next_slot = (short)(next_slot + 1);
    }
    category = (short)(category + 1);
  } while (category < 4);
  zero = 0;
  plasmid_index = 0;
  do {
    if (*(int *)((int)GetApp()->game->level->player + plasmid_index * 4 + 524) != 0 &&
        AT(unsigned char, *(int *)((int)GetApp()->game->level->player + plasmid_index * 4 + 524), 86) != 0) {
      *(short *)((int)save + plasmid_index * 2 + 2510) = 1;
    } else {
      *(short *)((int)save + plasmid_index * 2 + 2510) = 0;
    }
    plasmid_index = (short)(plasmid_index + 1);
  } while (plasmid_index < 3);
  player_data = (PlayerData *)header[25];
  player_data->unknown_b8 = GetApp()->game->level->player->item_type;
  if (save_kind == 100) {
    SaveGame_MakePassword(save, player_data);
  } else {
    MEMSET(header, 0, 100);
    files = save->files;
    if (save_kind == 10) {
      String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
      save->file = VCALL(files, FILE_OPEN)(files, &file_name, 2);
      old_file_name = file_name;
      FREE(old_file_name);
      VCALL(save->files, FILE_SEEK)(save->files, save->file, 0, 22000);
      STRCPY(header, "\r\n***PLAYER_DATA_SAVE_SLOT_SKIP***");
    } else {
      String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
      save->file = VCALL(files, FILE_OPEN)(files, &file_name, 2);
      old_file_name2 = file_name;
      FREE(old_file_name2);
      VCALL(save->files, FILE_SEEK)(save->files, save->file, 0, 20000);
      STRCPY(header, "\r\n***PLAYER_DATA_SKIP***");
    }
    AT(unsigned char, header, 97) = 104;
    AT(unsigned char, header, 98) = 13;
    AT(unsigned char, header, 99) = 10;
    VCALL(save->files, FILE_WRITE)(save->files, save->file, header, 100);
    VCALL(save->files, FILE_WRITE)(save->files, save->file, header[26], 1432);
    SPRINTF(size_text, "SIZE:%d", 1432);
    STRCAT(header, size_text);
    AT(unsigned char, header, 97) = 32;
    VCALL(save->files, FILE_WRITE)(save->files, save->file, header, 100);
    VCALL(save->files, FILE_CLOSE)(save->files, save->file);
    save->file = zero;
  }
}

Quad *SaveGame_Destroy(int save, int free_memory) {
  Quad *result;

  result = (Quad *)Array_Destruct(save + 3488, save + 3392, -12, (int)PointSlot_Destroy);
  if (free_memory != 0) {
    return (Quad *)operator_delete(save);
  }
  return result;
}

int Options_Load(Owner3 *owner) {
  int path;
  int *files;
  int path_text;

  files = owner->files;
  String_CreateFromText((String *)&path, "Savedata2", NULL);
  owner->unknown_8 = VCALL(files, FILE_OPEN)(files, &path, 1);
  path_text = path;
  FREE(path_text);
  VCALL(owner->files, FILE_READ)(owner->files, owner->unknown_8, (int)owner + 24, 12);
  return VCALL(owner->files, FILE_CLOSE)(owner->files, owner->unknown_8);
}

int Options_Save(Owner5 *owner) {
  int path;
  int *files;
  int path_text;

  files = owner->files;
  String_CreateFromText((String *)&path, "Savedata2", NULL);
  owner->unknown_8 = VCALL(files, FILE_OPEN)(files, &path, 2);
  path_text = path;
  FREE(path_text);
  VCALL(owner->files, FILE_WRITE)(owner->files, owner->unknown_8, (int)owner + 12, 12);
  return VCALL(owner->files, FILE_CLOSE)(owner->files, owner->unknown_8);
}

void EncodePasswordChar(unsigned int value, char *text) {
  BrewHelpers *helpers;
  FormatFunction *format_digit;
  FormatFunction *format_lower;
  FormatFunction *format_upper;

  helpers = GET_HELPER();
  if (value <= 9) {
    format_digit = (FormatFunction *)helpers->sprintf;
    ((Function)format_digit)(text, "%c", value + 48);
    return;
  }
  if (value - 10 <= 25) {
    format_lower = (FormatFunction *)helpers->sprintf;
    ((Function)format_lower)(text, "%c", value + 87);
    return;
  }
  if (value - 36 <= 25) {
    format_upper = (FormatFunction *)helpers->sprintf;
    ((Function)format_upper)(text, "%c", value + 29);
    return;
  }
  if (value == 62) {
    helpers->sprintf(text, first_password_symbol);
    return;
  }
  if (value == 63) {
    helpers->sprintf(text, second_password_symbol);
    return;
  }
}

// Reads the saved game and hands the player back their health, weapons, powers and position.
void LoadSavedPlayer(LevelView2 *level) {
  int header[25];
  int file_name;
  char level_name[24];
  int *files;
  int file;
  int old_name;
  int old_name2;
  short chapter;
  int *camera;
  int category;
  short level_value;
  short slot_value;
  short max_value;
  int item_index;
  short saved_chapter;
  Player *health_player;
  Player *eve_player;
  Player *money_player;
  Player *adam_player;
  unsigned char route_id;
  signed char pistol_ammo_type;
  signed char machine_gun_ammo_type;
  signed char shotgun_ammo_type;
  unsigned int ammo_index;
  Spot *spot;
  BoundingBox *spot_bounds;
  SaveGame *save;
  int zero;
  int yaw;
  int weapon_index;
  Weapon *weapon;
  Player *player_entity;
  Weapon *current_weapon;
  Player *selected_player;
  int *plasmid;
  char *objective_text;
  short first_goal_count;
  int i;
  short second_goal_count;
  int j;
  int weapon_slot;
  int upgrade_slot;
  short upgrade_value;
  Weapon *upgraded_weapon;
  short upgrade_cost;
  Weapon *priced_weapon;
  Player *launcher_player;
  Launcher *launcher;
  Player *shotgun_player;
  Shotgun *shotgun;
  Player *shotgun_player2;
  Shotgun *shotgun2;
  Player *shotgun_player3;
  Shotgun *shotgun3;
  Player *machine_gun_player;
  MachineGun *machine_gun;
  Player *machine_gun_player2;
  MachineGun *machine_gun2;
  Player *machine_gun_player3;
  MachineGun *machine_gun3;
  Player *pistol_player;
  Pistol *pistol;
  Player *pistol_player2;
  Pistol *pistol2;
  Player *pistol_player3;
  Pistol *pistol3;
  Weapon *rebuilt_weapon;
  short ammo_type;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  App *app6;
  App *app7;
  App *app8;
  App *app9;
  short second_goal;
  short first_goal;
  short plasmid_id;
  int plasmid_count;
  short tonic_id;
  int tonic_count;
  signed char selection;
  int *files_copy;
  int *files_copy2;
  int *files_copy3;
  int *files_copy4;
  int *files_copy5;
  int *files_copy6;
  Weapon *weapon_copy;
  int *files_copy7;
  Weapon *weapon_copy2;
  int *files_copy8;

  files = GetApp()->game->engine->files;
  if (GetApp()->game->unknown_230 == 2) {
    String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
    file = VCALL(files, FILE_OPEN)(files, &file_name, 1);
    old_name = file_name;
    FREE(old_name);
    files_copy = files;
    VCALL(files_copy, 32)(files_copy, file, 0, 22000);
  } else {
    String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
    file = VCALL(files, FILE_OPEN)(files, &file_name, 1);
    old_name2 = file_name;
    FREE(old_name2);
    files_copy2 = files;
    VCALL(files_copy2, 32)(files_copy2, file, 0, 20000);
  }
  files_copy3 = files;
  VCALL(files_copy3, 24)(files_copy3, file, header, 100);
  VCALL(files, FILE_READ)(files, file, &GetApp()->game->save->offset_8, 1432);
  files_copy4 = files;
  VCALL(files_copy4, 24)(files_copy4, file, header, 100);
  level->player = (Player *)Game_FindEntityByName(GetApp()->game, "player");
  LevelLoader_CopyLevelName(level->loader, level_name);
  if (STRCMP(GetApp()->game->save->unknown_cf0, level_name) != 0 && GetApp()->game->unknown_230 == 1) {
    files_copy5 = files;
    VCALL(files_copy5, 8)(files_copy5, file);
  } else if (STRCMP(GetApp()->game->save->unknown_cf0, level_name) != 0 && GetApp()->game->unknown_230 == 2) {
    files_copy6 = files;
    VCALL(files_copy6, 8)(files_copy6, file);
  } else {
    chapter = GetApp()->game->save->unknown_c22;
    *(short *)&GetApp()->game->current_level = chapter;
    if (GetApp()->game->unknown_230 == 1 || GetApp()->game->unknown_230 == 2) {
      Entity_SetPosition((EntityPosition *)level->player, &GetApp()->game->save->offset_8);
      camera = (int *)level->player->camera;
      VCALL(camera, CAMERA_SET_YAW)(camera, GetApp()->game->save->unknown_960);
      level->player->heading = (AnyData *)GetApp()->game->save->unknown_960;
    }
    category = 0;
    do {
      level_value = *(short *)((int)GetApp()->game->save + category * 48 + 3108);
      GetApp()->game->level->player->tonic_list[category]->level_value = level_value;
      slot_value = *(short *)((int)GetApp()->game->save + category * 48 + 3114);
      AT(short, *(int *)(AT(int, GetApp()->game->level->slot_screen, 44) + category * 4), 4) = slot_value;
      max_value = *(short *)((int)GetApp()->game->save + category * 48 + 3112);
      GetApp()->game->level->player->tonic_list[category]->max_value = max_value;
      GetApp();
      GetApp();
      item_index = 0;
      plasmid_count = 0;
      tonic_count = 0;
      for (; *(unsigned short *)((int)GetApp()->game->save + category * 48 + item_index * 2 + 3116) != 3;
           item_index = (short)(item_index + 1)) {
        switch (*(short *)((int)GetApp()->game->save + category * 48 + item_index * 2 + 3116)) {
        case 2:
          plasmid_id = *(short *)((int)GetApp()->game->save + category * 48 + item_index * 2 + 3136);
          *(short *)(AT(int, *(int *)(AT(int, GetApp()->game->level->slot_screen, 44) + category * 4), 8) +
                     plasmid_count * 2) = plasmid_id;
          Level_RemoveTonic(
              level, *(short *)(AT(int, *(int *)(AT(int, GetApp()->game->level->slot_screen, 44) + category * 4), 8) +
                                plasmid_count * 2));
          plasmid_count = (short)(plasmid_count + 1);
          break;
        case 1:
          tonic_id = *(short *)((int)GetApp()->game->save + category * 48 + item_index * 2 + 3136);
          GetApp()->game->level->player->tonic_list[category]->tonic_id[tonic_count] = tonic_id;
          Level_ApplyTonic(level, GetApp()->game->level->player->tonic_list[category]->tonic_id[tonic_count]);
          tonic_count = (short)(tonic_count + 1);
          break;
        }
      }
      category = (short)(category + 1);
    } while (category < 4);
    saved_chapter = GetApp()->game->save->unknown_c22;
    *(short *)&GetApp()->game->current_level = saved_chapter;
    if (*(unsigned short *)&GetApp()->game->save->dollars != 0) {
      Inventory_AddDollars((Inventory *)&level->player->inventory, GetApp()->game->save->dollars);
    }
    health_player = level->player;
    health_player->eve_hypo_count = GetApp()->game->save->unknown_970;
    eve_player = level->player;
    eve_player->medkit_count = GetApp()->game->save->unknown_984;
    money_player = level->player;
    money_player->eve = GetApp()->game->save->unknown_97c;
    adam_player = level->player;
    adam_player->health = GetApp()->game->save->unknown_974;
    level->unknown_14c = GetApp()->game->save->unknown_978;
    level->unknown_150 = GetApp()->game->save->unknown_980;
    level->player->bonus_item_count = GetApp()->game->save->unknown_ee0;
    level->unknown_218 = GetApp()->game->save->unknown_ee4;
    if (level->player->guide_arrow != NULL) {
      level->player->guide_arrow->route = GetApp()->game->save->route_index;
    }
    route_id = GetApp()->game->save->route_id;
    level->hud->shown_number = route_id;
    PauseMenu_LoadGoalText(level->pause_menu, route_id);
    level->player->plasmid_index = GetApp()->game->save->unknown_9ad;
    level->player->weapon_index = GetApp()->game->save->unknown_9ac;
    Inventory_AddAdam((Inventory *)&level->player->inventory, GetApp()->game->save->unknown_96e);
    level->unknown_174 = GetApp()->game->save->unknown_ed0;
    level->unknown_178 = GetApp()->game->save->unknown_ed4;
    level->unknown_17c = GetApp()->game->save->unknown_ed8;
    if (GetApp()->game->level->player->pistol != NULL) {
      pistol_ammo_type = GetApp()->game->save->unknown_9ae;
      GetApp()->game->level->player->pistol->pistol_ammo_type = pistol_ammo_type;
    }
    if (GetApp()->game->level->player->machine_gun != NULL) {
      machine_gun_ammo_type = GetApp()->game->save->unknown_9af;
      GetApp()->game->level->player->machine_gun->pistol_ammo_type = machine_gun_ammo_type;
    }
    if (GetApp()->game->level->player->shotgun != NULL) {
      shotgun_ammo_type = GetApp()->game->save->unknown_9b0;
      GetApp()->game->level->player->shotgun->pistol_ammo_type = shotgun_ammo_type;
    }
    if (GetApp()->game->level->shop != NULL) {
      level->shop->unknown_d6a4 = GetApp()->game->save->unknown_ebc;
      level->shop->unknown_d6a8 = GetApp()->game->save->unknown_ec0;
      level->shop->unknown_d6ac = GetApp()->game->save->unknown_ec4;
      level->shop->unknown_d6b0 = GetApp()->game->save->unknown_ec8;
    }
    level->player->shotgun_ammo = GetApp()->game->save->unknown_98c;
    *(signed char *)&level->player->active_hand = GetApp()->game->save->weapon_kind;
    *(signed char *)&level->unknown_27d = GetApp()->game->save->unknown_ce9;
    *(signed char *)&level->unknown_27c = GetApp()->game->save->unknown_ce8;
    *(signed char *)&level->unknown_27b = GetApp()->game->save->unknown_ce7;
    *(signed char *)&level->unknown_278 = GetApp()->game->save->unknown_ce4;
    level->unknown_27a = GetApp()->game->save->unknown_ce6;
    level->unknown_279 = GetApp()->game->save->unknown_ce5;
    level->unknown_1ec = GetApp()->game->save->unknown_cec;
    level->level_view = GetApp()->game->save->level_view;
    level->unknown_7c = GetApp()->game->save->unknown_d28;
    Player_AddEve((PlayerView5 *)&level->player->inventory, 0);
    ammo_index = 0;
    *(signed char *)&level->player->weapon_cycle_step = GetApp()->game->save->unknown_d31;
    for (; level->player->weapon_cycle_step > ammo_index; ammo_index = (ammo_index + 1) & 255) {
      *(signed char *)((int)level->player + ammo_index + 604) =
          *(signed char *)((int)GetApp()->game->save + ammo_index + 3372);
    }
    spot = level->spot;
    spot_bounds = &spot->coder;
    save = GetApp()->game->save;
    spot->coder.min_x = (AnyData *)save->unknown_dac;
    spot->coder.min_y = (AnyData *)save->unknown_db0;
    spot->coder.min_z = (AnyData *)save->unknown_db4;
    spot->coder.max_x = (AnyData *)save->unknown_db8;
    spot->coder.max_y = (AnyData *)save->unknown_dbc;
    spot->coder.max_z = (AnyData *)save->unknown_dc0;
    BoundingBox_BuildCorners(spot_bounds);
    Vec3_Copy(&level->spot->offset, &GetApp()->game->save->offset_10);
    Vec3_Copy((Vec3 *)level->spot, &GetApp()->game->save->offset_9);
    zero = 0;
    if (PlayerStats_Get((int)&level->player->inventory, 5) <= 0) {
      Entity_SetPosition((EntityPosition *)level->player, &GetApp()->game->save->offset_9);
      yaw = GetApp()->game->save->offset_10.x;
      level->player->heading = (AnyData *)yaw;
      VCALL(level->player->camera, CAMERA_SET_YAW)(level->player->camera, yaw);
      level->player->is_dead = zero;
      level->player->invulnerable_timer = 50;
    }
    weapon_index = 0;
    do {
      weapon = (Weapon *)*(int *)((int)level->player + weapon_index * 4 + 504);
      if (*(unsigned short *)((int)GetApp()->game->save + weapon_index * 2 + 2490) != 0) {
        if (weapon != NULL) {
          weapon->is_owned = 1;
        }
      } else if (weapon != NULL) {
        weapon->is_owned = 0;
      }
      weapon_index = (short)(weapon_index + 1);
    } while (weapon_index < 5);
    player_entity = level->player;
    if (GetApp()->game->level->player->active_hand == 1) {
      current_weapon = (Weapon *)*(int *)((int)player_entity + player_entity->weapon_index * 4 + 504);
      if (current_weapon != NULL) {
        if (player_entity->weapon_index != 3) {
          weapon_copy = current_weapon;
          VCALL(weapon_copy, WEAPON_LOAD)(weapon_copy);
        } else {
          VCALL(player_entity->shotgun, WEAPON_LOAD)(player_entity->shotgun);
        }
        Weapon_AttachToHand((Weapon *)*(int *)((int)level->player + level->player->weapon_index * 4 + 504),
                            (PlayerView21 *)level->player);
        level->player->pending_hand = 1;
        selected_player = level->player;
        selection = AT(signed char, selected_player, 540);
        *(signed char *)&selected_player->pending_index = selection;
        StateMachine_ChangeStateById(level->player->hands, 7);
      }
    } else if (player_entity->active_hand == 2) {
      plasmid = (int *)*(int *)((int)player_entity + player_entity->plasmid_index * 4 + 524);
      if (plasmid != NULL) {
        files_copy7 = plasmid;
        VCALL(files_copy7, 4)(files_copy7);
        level->player->pending_hand = 2;
        selected_player = level->player;
        selection = AT(signed char, selected_player, 544);
        *(signed char *)&selected_player->pending_index = selection;
        StateMachine_ChangeStateById(level->player->hands, 7);
      }
    }
    level->unknown_16a = GetApp()->game->save->unknown_9b8;
    level->unknown_154 = GetApp()->game->save->unknown_9b4;
    *(signed char *)&level->unknown_16c = GetApp()->game->save->unknown_c20;
    objective_text = GetApp()->game->save->unknown_9d8;
    STRCPY(GetApp()->game->level->pause_menu->unknown_171e6, objective_text);
    first_goal_count = GetApp()->game->save->first_goal_count;
    GetApp()->game->radio_message_count = first_goal_count;
    for (i = 1; GetApp()->game->save->first_goal_count >= i; i = (short)(i + 1)) {
      first_goal = *(short *)((int)GetApp()->game->save + i * 2 + 3022);
      *(short *)((int)GetApp()->game->level->pause_menu + i * 2 + 33756) = first_goal;
    }
    second_goal_count = GetApp()->game->save->second_goal_count;
    GetApp()->game->audio_diary_count = second_goal_count;
    for (j = 1; GetApp()->game->save->second_goal_count >= j; j = (short)(j + 1)) {
      second_goal = *(short *)((int)GetApp()->game->save + j * 2 + 3084);
      *(short *)((int)GetApp()->game->level->pause_menu + j * 2 + 0x105c8) = second_goal;
    }
    weapon_slot = 1;
    do {
      upgrade_slot = 0;
      do {
        if (*(int *)((int)level->player + weapon_slot * 4 + 504) != 0) {
          upgrade_value = *(short *)((int)GetApp()->game->save + weapon_slot * 48 + upgrade_slot * 16 + 3532);
          *(short *)(*(int *)((int)level->player + weapon_slot * 4 + 504) + upgrade_slot * 16 + 104) = upgrade_value;
          upgraded_weapon = (Weapon *)*(int *)((int)level->player + weapon_slot * 4 + 504);
          if (upgrade_value > 0) {
            *(int *)((int)upgraded_weapon + (upgrade_slot & 255) * 16 + 108) = 1;
          }
          upgrade_cost = *(short *)((int)GetApp()->game->save + weapon_slot * 48 + upgrade_slot * 16 + 3530);
          *(short *)(*(int *)((int)level->player + weapon_slot * 4 + 504) + upgrade_slot * 16 + 102) = upgrade_cost;
          priced_weapon = (Weapon *)*(int *)((int)level->player + weapon_slot * 4 + 504);
          if (upgrade_cost > 0) {
            *(int *)((int)priced_weapon + (upgrade_slot & 255) * 16 + 108) = 1;
          }
          switch (weapon_slot) {
          case 4:
            if (upgrade_slot == 0) {
              launcher_player = level->player;
              launcher = (Launcher *)launcher_player->grenade_launcher;
              launcher_player->grenade_ammo = launcher->unknown_66;
            }
          default:
            break;
          case 1:
            if (upgrade_slot == 0) {
              pistol_player = level->player;
              pistol = (Pistol *)pistol_player->pistol;
              pistol_player->pistol_ammo = pistol->unknown_66;
            } else if (upgrade_slot == 1) {
              pistol_player2 = level->player;
              pistol2 = (Pistol *)pistol_player2->pistol;
              pistol_player2->pistol_special_ammo = pistol2->unknown_76;
            } else if (upgrade_slot == 2) {
              pistol_player3 = level->player;
              pistol3 = (Pistol *)pistol_player3->pistol;
              pistol_player3->pistol_piercing_ammo = pistol3->unknown_86;
            }
            break;
          case 2:
            if (upgrade_slot == 0) {
              machine_gun_player = level->player;
              machine_gun = (MachineGun *)machine_gun_player->machine_gun;
              machine_gun_player->machine_gun_ammo = machine_gun->unknown_66;
            } else if (upgrade_slot == 1) {
              machine_gun_player2 = level->player;
              machine_gun2 = (MachineGun *)machine_gun_player2->machine_gun;
              machine_gun_player2->machine_gun_antipersonnel_rounds = machine_gun2->unknown_76;
            } else if (upgrade_slot == 2) {
              machine_gun_player3 = level->player;
              machine_gun3 = (MachineGun *)machine_gun_player3->machine_gun;
              machine_gun_player3->machine_gun_piercing_rounds = machine_gun3->unknown_86;
            }
            break;
          case 3:
            if (upgrade_slot == 0) {
              shotgun_player = level->player;
              shotgun = (Shotgun *)shotgun_player->shotgun;
              shotgun_player->shotgun_ammo = shotgun->unknown_66;
            } else if (upgrade_slot == 1) {
              shotgun_player2 = level->player;
              shotgun2 = (Shotgun *)shotgun_player2->shotgun;
              shotgun_player2->shotgun_second_ammo = shotgun2->unknown_76;
            } else if (upgrade_slot == 2) {
              shotgun_player3 = level->player;
              shotgun3 = (Shotgun *)shotgun_player3->shotgun;
              shotgun_player3->shotgun_third_ammo = shotgun3->unknown_86;
            }
            break;
          }
          *(int *)(*(int *)((int)level->player + weapon_slot * 4 + 504) + upgrade_slot * 16 + 112) =
              *(int *)((int)GetApp()->game->save + weapon_slot * 48 + upgrade_slot * 16 + 3540);
          rebuilt_weapon = (Weapon *)*(int *)((int)level->player + weapon_slot * 4 + 504);
          weapon_copy2 = rebuilt_weapon;
          VCALL(weapon_copy2, WEAPON_RELOAD)(weapon_copy2);
        }
        upgrade_slot = (short)(upgrade_slot + 1);
      } while (upgrade_slot < 3);
      weapon_slot = (short)(weapon_slot + 1);
    } while (weapon_slot < 5);
    ammo_type = GetApp()->game->save->unknown_eb8;
    GetApp()->game->level->player->item_type = ammo_type;
    if (GetApp()->game->level->player->item_type > -1) {
      GetApp();
      app = GetApp();
      switch (app->game->level->player->item_type) {
      default:
        break;
      case 0:
        app9 = GetApp();
        VCALL(app9->game->level->player->shotgun, WEAPON_APPLY_UPGRADE)(app9->game->level->player->shotgun, 0);
        break;
      case 1:
        app8 = GetApp();
        VCALL(app8->game->level->player->shotgun, WEAPON_APPLY_UPGRADE)(app8->game->level->player->shotgun, 1);
        break;
      case 2:
        app7 = GetApp();
        VCALL(app7->game->level->player->pistol, WEAPON_APPLY_UPGRADE)(app7->game->level->player->pistol, 2);
        break;
      case 7:
        app2 = GetApp();
        VCALL(app2->game->level->player->pistol, WEAPON_APPLY_UPGRADE)(app2->game->level->player->pistol, 7);
        break;
      case 3:
        app6 = GetApp();
        VCALL(app6->game->level->player->machine_gun, WEAPON_APPLY_UPGRADE)(app6->game->level->player->machine_gun, 3);
        break;
      case 4:
        app5 = GetApp();
        VCALL(app5->game->level->player->machine_gun, WEAPON_APPLY_UPGRADE)(app5->game->level->player->machine_gun, 4);
        break;
      case 5:
        app4 = GetApp();
        VCALL(app4->game->level->player->grenade_launcher,
              WEAPON_APPLY_UPGRADE)(app4->game->level->player->grenade_launcher, 5);
        break;
      case 6:
        app3 = GetApp();
        VCALL(app3->game->level->player->grenade_launcher,
              WEAPON_APPLY_UPGRADE)(app3->game->level->player->grenade_launcher, 6);
        break;
      }
    }
    files_copy8 = files;
    VCALL(files_copy8, 8)(files_copy8, file);
  }
}

int Password_DecodeChar(unsigned int character) {
  unsigned int digit;
  int value;

  digit = character - 48;
  if (digit <= 9) {
    return digit & 255;
  }
  if (character - 97 <= 25) {
    value = character - 87;
  } else {
    if (character - 65 > 25) {
      if (character >= 35) {
        return 62;
      }
      return character;
    }
    value = character - 29;
  }
  return value & 255;
}

void SaveData_Load(Save *save) {
  int path;
  int *file_manager;
  int path_text;

  file_manager = save->file_manager;
  String_CreateLimited((String *)&path, "savedata.dat", NULL);
  save->unknown_4 = VCALL(file_manager, FILE_OPEN)(file_manager, &path, 1);
  path_text = path;
  FREE(path_text);
  VCALL(save->file_manager, FILE_READ)(save->file_manager, save->unknown_4, (int)save + 12, 2376);
  VCALL(save->file_manager, FILE_CLOSE)(save->file_manager, save->unknown_4);
  save->unknown_4 = 0;
}

void SaveSlot_Create(Slot2 *slot) {
  int index;

  if (slot == NULL) {
    slot = (Slot2 *)operator_new(48);
    if (slot == NULL) {
      return;
    }
  }
  index = 0;
  do {
    *(short *)((int)slot + index * 2 + 8) = 3;
    index = (index + 1) & 255;
  } while (index < 10);
}
