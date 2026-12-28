// Music and sound effects.

#include "bioshock.h"

SoundPlayer::SoundPlayer(GameEngine *engine) {
  Shell *shell;

  audio_device_ok = 0;
  is_playing = 0;
  requested_sound = 65535;
  shell = GetApp()->shell;
  GetApp()->shell->unknown_0->callback(shell, 0x1002000, &media);
  music_buffer = new SoundBuffer(GetApp()->game->engine);
  playing_buffer = NULL;
  current_sound = 104;
  CheckAudioDevice();
}

int SoundPlayer::CheckAudioDevice() {
  int device_value;
  int value_size;
  Shell *shell;
  int result;

  if (audio_device_ok != 0) {
    result = 0;
  } else {
    result = -1;
    device_value = 2;
    value_size = 4;
    shell = GetApp()->shell;
    if (GetApp()->shell->unknown_0->callback_4(shell, 24, &device_value, &value_size) == 0) {
      if (device_value == 1 || device_value == 2) {
        audio_device_ok = 1;
        result = 0;
      } else {
        result = 1;
      }
    }
  }
  return result;
}

int SoundPlayer::Load(String *name, int unused_value, int volume) {
  int file_name;
  MediaData media_data;
  NameBuffer *name_chars;
  char *file_data;
  int old_text;
  int new_data;
  int is_playing;
  int old_name;
  int result;

  String_CopyConstruct((String *)&file_name, name);
  music_buffer->volume = volume;
  if (file_name != 0) {
    name_chars = (NameBuffer *)(file_name + 8);
  } else {
    name_chars = NULL;
  }
  file_data = GetApp()->game->engine->resources->Load(name_chars, (SizeOut *)&music_buffer->size);
  if (file_data == NULL) {
    old_text = file_name;
    result = -1;
    FREE(old_text);
  } else {
    if (music_buffer->data != 0) {
      operator delete((void *)music_buffer->data);
    }
    new_data = (int)operator new[](music_buffer->size + 1);
    music_buffer->data = new_data;
    MEMMOVE(new_data, file_data, music_buffer->size);
    GetApp()->game->engine->resources->Unload((char *)name_chars);
    playing_buffer = music_buffer;
    if (audio_device_ok == 0) {
      is_playing = this->is_playing;
      if (is_playing == 0) {
        media_data.unknown_4 = (char *)playing_buffer->data;
        media_data.angle_x = (AnyData *)playing_buffer->size;
        media_data.unknown_0 = 2;
        ((Function)AT(int, media->unknown_0, 68))(media, &media_data);
        ((Function)AT(int, media->unknown_0, 52))(media);
        this->is_playing = 1;
      }
    }
    old_name = file_name;
    result = 0;
    FREE(old_name);
  }
  return result;
}

int SoundPlayer::LoadSoundFromPath(AnyData *file_name, int unused_value, int volume) {
  MediaData media_data;
  SoundBuffer *buffer;
  char *file_data;
  int new_data;
  int is_playing;

  buffer = new SoundBuffer(GetApp()->game->engine);
  buffer->volume = volume;
  file_data = GetApp()->game->engine->resources->LoadById(file_name, (SizeOut *)&buffer->size);
  new_data = (int)operator new[](buffer->size + 1);
  buffer->data = new_data;
  MEMMOVE(new_data, file_data, buffer->size);
  GetApp()->game->engine->resources->UnloadById(file_name);
  playing_buffer = buffer;
  if (audio_device_ok == 0) {
    is_playing = this->is_playing;
    if (is_playing == 0) {
      media_data.unknown_4 = (char *)playing_buffer->data;
      media_data.angle_x = (AnyData *)playing_buffer->size;
      media_data.unknown_0 = 2;
      ((Function)AT(int, media->unknown_0, 68))(media, &media_data);
      ((Function)AT(int, media->unknown_0, 52))(media);
      this->is_playing = 1;
    }
  }
  return (int)file_name;
}

void SoundPlayer_OnMediaEvent(SoundPlayer *player, int command, int status, unsigned short *data) {
  int enabled;
  int disabled;
  BrewHelpers *helpers;
  SoundBuffer *current;
  SoundPlayer *done_player;
  SoundPlayer *abort_player;

  if (player == NULL) {
    return;
  }
  enabled = 1;
  disabled = 0;
  switch (command) {
  case 4:
    if (data == NULL) {
      return;
    }
    helpers = (BrewHelpers *)GET_HELPER();
    if (*data > 1) {
      helpers->GetAppInstance()->game->disabled = disabled;
    } else {
      helpers->GetAppInstance()->game->disabled = enabled;
    }
    break;
  case 1:
    if (status != 12) {
      if (status <= 12 || status != 14 || player->requested_sound - 65280 == 255) {
        return;
      }
      player->current_sound = 104;
      current = player->playing_buffer;
      if (current->volume == 1) {
        done_player = player;
        done_player->Play(*(short *)&player->requested_sound);
        player->playing_buffer->unknown_4 = 1;
      } else {
        current->unknown_4 = 0;
      }
    } else {
      if (player->requested_sound - 65280 == 255) {
        return;
      }
      player->current_sound = 104;
      current = player->playing_buffer;
      if (current->volume == 1) {
        abort_player = player;
        abort_player->Play(*(short *)&player->requested_sound);
        player->playing_buffer->unknown_4 = 1;
      } else {
        current->unknown_4 = 0;
      }
    }
    break;
  }
}

void SoundPlayer_OnMediaEvent2(SoundPlayer *sound_player, int command, int status, unsigned short *data) {
  SoundBuffer *clip;
  SoundPlayer *self;
  SoundPlayer *self_done;

  if (sound_player == NULL) {
    return;
  }
  switch (command) {
  case 4:
    if (data == NULL) {
      break;
    }
    if (*data > 1) {
      sound_player->audio_device_ok = 0;
    } else {
      sound_player->audio_device_ok = 1;
    }
    break;
  case 1:
    if (status != 12) {
      if (status <= 12 || status != 14 || sound_player->requested_sound - 65280 == 255) {
        return;
      }
      sound_player->current_sound = 104;
      clip = sound_player->playing_buffer;
      if (clip->volume == 1) {
        self = sound_player;
        self->Play(*(short *)&sound_player->requested_sound);
        sound_player->playing_buffer->unknown_4 = 1;
      } else {
        clip->unknown_4 = 0;
      }
    } else {
      if (sound_player->requested_sound - 65280 == 255) {
        return;
      }
      sound_player->current_sound = 104;
      clip = sound_player->playing_buffer;
      if (clip->volume == 1) {
        self_done = sound_player;
        self_done->Play(*(short *)&sound_player->requested_sound);
        sound_player->playing_buffer->unknown_4 = 1;
      } else {
        clip->unknown_4 = 0;
      }
    }
    break;
  }
}

// Plays a sound unless something more important is already playing; lower numbers matter more.
int SoundPlayer::Play(int sound_id) {
  App *app;
  App *app2;
  short current_sound;

  app = GetApp();
  if (app->game->is_sound_on == 0) {
    return app->game->is_sound_on;
  }
  app2 = GetApp();
  if (app2->game->disabled == 1) {
    return app2->game->disabled;
  }
  current_sound = this->current_sound;
  if (current_sound <= sound_id) {
    return current_sound;
  }
  *(short *)&requested_sound = sound_id;
  if (*(unsigned short *)&this->current_sound != 104) {
    StopAll(0);
  }
  return PlayById(*(short *)&requested_sound);
}

int SoundPlayer::PlayById(unsigned int sound_id) {
  int file_name;
  int name_text[3];
  int old_text;
  int old_text2;
  int old_text3;
  int old_text4;
  int old_text5;
  int old_text6;
  int old_text7;
  int old_text8;
  int old_text9;
  int old_text10;
  int old_text11;
  int old_text12;
  int old_text13;
  int old_text14;
  int old_text15;
  int old_text16;
  int old_text17;
  int old_text18;
  int old_text19;
  int old_text20;
  int old_text21;
  int old_text22;
  int old_text23;
  int old_text24;
  int old_text25;
  int old_text26;
  int old_text27;
  int old_text28;
  int old_text29;
  int old_text30;
  int old_text31;
  int old_text32;
  int old_text33;
  int old_text34;
  int old_text35;
  int old_text36;
  int old_text37;
  int old_text38;
  int old_text39;
  int old_text40;
  int old_text41;
  int old_text42;
  int old_text43;
  int old_text44;
  int old_text45;
  int old_text46;
  int old_text47;
  int old_text48;
  int old_text49;
  int old_text50;
  int old_text51;
  int old_text52;
  int old_text53;
  int old_text54;
  int old_text55;
  int old_text56;
  int old_text57;
  int old_text58;
  int old_text59;
  int old_text60;
  int old_text61;
  int old_text62;
  int old_text63;
  int old_text64;
  int old_text65;
  int old_text66;
  int old_text67;
  int old_text68;
  int old_text69;
  int old_text70;
  int old_text71;
  int old_text72;
  int old_text73;
  int old_text74;
  int old_text75;
  int old_text76;
  int old_text77;
  int old_text78;
  int old_text79;
  int old_text80;
  int old_text81;
  int old_text82;
  int old_text83;
  int old_text84;
  int old_text85;
  int old_text86;
  int old_text87;
  int old_text88;
  int old_text89;
  int old_text90;
  int old_text91;
  int old_text92;
  int old_text93;
  int old_text94;
  int old_text95;
  int old_text96;
  int old_text97;
  int old_text98;
  int old_text99;
  int old_text100;
  int old_text101;
  int old_text102;

  switch (sound_id) {
  default:
    break;
  case 65:
    String_CreateWithLength((String *)&file_name, "security_bot_hacked_whir.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text37 = file_name;
    FREE(old_text37);
    break;
  case 66:
    String_CreateFromTextF((String *)&file_name, "security_bot_whir.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text36 = file_name;
    FREE(old_text36);
    break;
  case 64:
    String_CreateLimited3((String *)&file_name, "player_bodyslam_02.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text38 = file_name;
    FREE(old_text38);
    break;
  case 50:
    String_CreateWithFlags((String *)&file_name, "female_splicer_hurt.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text52 = file_name;
    FREE(old_text52);
    break;
  case 5:
    String_CreateLimited2_2((String *)&file_name, "player_die.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text97 = file_name;
    FREE(old_text97);
    break;
  case 41:
    String_CreateWithFlags((String *)&file_name, "bouncer_drill_flesh.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text61 = file_name;
    FREE(old_text61);
    break;
  case 45:
    String_CreateWithMode((String *)&file_name, "little_sister_scream.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text57 = file_name;
    FREE(old_text57);
    break;
  case 67:
    String_CreateWithText((String *)&file_name, "big_daddy_walk.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text35 = file_name;
    FREE(old_text35);
    break;
  case 42:
    String_Create((String *)&file_name, "bouncer_drill.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text60 = file_name;
    FREE(old_text60);
    break;
  case 43:
    file_name = 0;
    name_text[1] = (int)"big_daddy_bang_on_vent.qcp";
    name_text[2] = 0;
    *name_text = (int)"big_daddy_bang_on_vent.qcp";
    ((String *)&file_name)->AssignLimited((ImageSource *)name_text, 0);
    if (name_text[2] != 0) {
      operator delete[]((void *)name_text[1]);
    }
    PlayFile((String *)&file_name);
    old_text59 = file_name;
    FREE(old_text59);
    break;
  case 44:
    String_CreateLimited3((String *)&file_name, "big_daddy_hand_hit.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text58 = file_name;
    FREE(old_text58);
    break;
  case 48:
    String_CreateFromText2((String *)&file_name, "wrench_body_hit.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text54 = file_name;
    FREE(old_text54);
    break;
  case 54:
    String_CreateFromTextAlternate((String *)&file_name, "johnny_hurt.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text48 = file_name;
    FREE(old_text48);
    break;
  case 9:
    String_CreateFromTextF((String *)&file_name, "grenade_explosion.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text93 = file_name;
    FREE(old_text93);
    break;
  case 11:
    String_CreateLimited3((String *)&file_name, "enemy_electrocuted.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text91 = file_name;
    FREE(old_text91);
    break;
  case 53:
    String_CreateFromTextC((String *)&file_name, "machine_gun_fire.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text49 = file_name;
    FREE(old_text49);
    break;
  case 68:
    String_CreateFromText3((String *)&file_name, "little_sister_insert_needle.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text34 = file_name;
    FREE(old_text34);
    break;
  case 69:
    file_name = 0;
    name_text[1] = (int)"little_sister_extract_adam.qcp";
    name_text[2] = 0;
    *name_text = (int)"little_sister_extract_adam.qcp";
    ((String *)&file_name)->AssignLimited((ImageSource *)name_text, 0);
    if (name_text[2] != 0) {
      operator delete[]((void *)name_text[1]);
    }
    PlayFile((String *)&file_name);
    old_text33 = file_name;
    FREE(old_text33);
    break;
  case 57:
    String_CreateFromTextF((String *)&file_name, "little_sister_cry.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text45 = file_name;
    FREE(old_text45);
    break;
  case 58:
    String_CreateFromTextE((String *)&file_name, "little_sister_harvest.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text44 = file_name;
    FREE(old_text44);
    break;
  case 59:
    String_CreateWithMode((String *)&file_name, "little_sister_thanks.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text43 = file_name;
    FREE(old_text43);
    break;
  case 60:
    String_CreateWithMode((String *)&file_name, "little_sister_rescue.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text42 = file_name;
    FREE(old_text42);
    break;
  case 70:
    String_CreateFromTextAlternate((String *)&file_name, "telekinesis.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text32 = file_name;
    FREE(old_text32);
    break;
  case 71:
    String_CreateFromTextF((String *)&file_name, "player_low_health.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text31 = file_name;
    FREE(old_text31);
    break;
  case 2:
    String_CreateFromTextB((String *)&file_name, "pick_up.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text100 = file_name;
    FREE(old_text100);
    break;
  case 77:
    String_Create((String *)&file_name, "refill_health.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text25 = file_name;
    FREE(old_text25);
    break;
  case 61:
    String_CreateCopy((String *)&file_name, "equip_weapon.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text41 = file_name;
    FREE(old_text41);
    break;
  case 56:
    String_CreateCopy((String *)&file_name, "wrench_swish.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text46 = file_name;
    FREE(old_text46);
    break;
  case 14:
    String_CreateFromTextAlternate((String *)&file_name, "pistol_fire.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text88 = file_name;
    FREE(old_text88);
    break;
  case 13:
    String_CreateCopy((String *)&file_name, "shotgun_fire.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text89 = file_name;
    FREE(old_text89);
    break;
  case 15:
    String_CreateFromTextE((String *)&file_name, "grenade_launcher_fire.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text87 = file_name;
    FREE(old_text87);
    break;
  case 10:
    String_CreateFromTextAlternate((String *)&file_name, "electrobolt.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text92 = file_name;
    FREE(old_text92);
    break;
  case 12:
    String_CreateLimited2_2((String *)&file_name, "incinerate.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text90 = file_name;
    FREE(old_text90);
    break;
  case 72:
    String_CreateCopy((String *)&file_name, "camera_alarm.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text30 = file_name;
    FREE(old_text30);
    break;
  case 73:
    String_CreateFromTextE((String *)&file_name, "camera_friendly_alarm.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text29 = file_name;
    FREE(old_text29);
    break;
  case 49:
    String_CreateFromText2((String *)&file_name, "wrench_wall_hit.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text53 = file_name;
    FREE(old_text53);
    break;
  case 6:
    String_CreateFromTextC((String *)&file_name, "circus_of_values.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text96 = file_name;
    FREE(old_text96);
    break;
  case 1:
    String_CreateLimited2_2((String *)&file_name, "door_sound.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text101 = file_name;
    FREE(old_text101);
    break;
  case 25:
    String_CreateFromTextAlternate((String *)&file_name, "pipe_scrape.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text77 = file_name;
    FREE(old_text77);
    break;
  case 34:
    String_CreateWithText((String *)&file_name, "machine_damage.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text68 = file_name;
    FREE(old_text68);
    break;
  case 35:
    String_CreateFromTextE((String *)&file_name, "security_bot_activate.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text67 = file_name;
    FREE(old_text67);
    break;
  case 36:
    String_CreateFromChars((String *)&file_name, "security_bot_deactivate.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text66 = file_name;
    FREE(old_text66);
    break;
  case 30:
    String_CreateLimited3((String *)&file_name, "ladysmith_attack_1.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text72 = file_name;
    FREE(old_text72);
    break;
  case 31:
    String_CreateLimited3((String *)&file_name, "ladysmith_attack_2.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text71 = file_name;
    FREE(old_text71);
    break;
  case 32:
    String_CreateFromTextC((String *)&file_name, "grosman_attack_1.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text70 = file_name;
    FREE(old_text70);
    break;
  case 33:
    String_CreateFromTextC((String *)&file_name, "grosman_attack_2.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text69 = file_name;
    FREE(old_text69);
    break;
  case 26:
    String_CreateFromTextF((String *)&file_name, "babyjane_attack_1.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text76 = file_name;
    FREE(old_text76);
    break;
  case 27:
    String_CreateFromTextF((String *)&file_name, "babyjane_attack_2.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text75 = file_name;
    FREE(old_text75);
    break;
  case 28:
    String_CreateWithText((String *)&file_name, "bread_attack_1.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text74 = file_name;
    FREE(old_text74);
    break;
  case 29:
    String_CreateWithText((String *)&file_name, "bread_attack_2.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text73 = file_name;
    FREE(old_text73);
    break;
  case 4:
    String_CreateFromTextB((String *)&file_name, "lullaby.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text98 = file_name;
    FREE(old_text98);
    break;
  case 62:
    String_CreateCopy((String *)&file_name, "female_alert.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text40 = file_name;
    FREE(old_text40);
    break;
  case 63:
    String_CreateLimited2_2((String *)&file_name, "male_alert.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text39 = file_name;
    FREE(old_text39);
    break;
  case 78:
    String_CreateFromText2((String *)&file_name, "player_footstep.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text24 = file_name;
    FREE(old_text24);
    break;
  case 76:
    String_CreateLimited2_2((String *)&file_name, "Goal_alert.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text26 = file_name;
    FREE(old_text26);
    break;
  case 46:
    String_CreateFromTextAlternate((String *)&file_name, "turret_fire.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text56 = file_name;
    FREE(old_text56);
    break;
  case 47:
    String_CreateLimited((String *)&file_name, "bot_fire.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text55 = file_name;
    FREE(old_text55);
    break;
  case 74:
    String_CreateFromTextAlternate((String *)&file_name, "audio_diary.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text28 = file_name;
    FREE(old_text28);
    break;
  case 75:
    String_CreateFromTextAlternate((String *)&file_name, "radio_diary.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text27 = file_name;
    FREE(old_text27);
    break;
  case 37:
    String_CreateCopy((String *)&file_name, "hurt_female1.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text65 = file_name;
    FREE(old_text65);
    break;
  case 38:
    String_CreateCopy((String *)&file_name, "hurt_female2.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text64 = file_name;
    FREE(old_text64);
    break;
  case 39:
    String_CreateLimited2_2((String *)&file_name, "hurt_male1.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text63 = file_name;
    FREE(old_text63);
    break;
  case 40:
    String_CreateLimited2_2((String *)&file_name, "hurt_male2.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text62 = file_name;
    FREE(old_text62);
    break;
  case 20:
    String_CreateLimited2_2((String *)&file_name, "Brick_open.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text82 = file_name;
    FREE(old_text82);
    break;
  case 22:
    String_CreateFromTextC((String *)&file_name, "hack_liquid_flow.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text80 = file_name;
    FREE(old_text80);
    break;
  case 23:
    String_CreateLimited2_2((String *)&file_name, "hack_start.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text79 = file_name;
    FREE(old_text79);
    break;
  case 19:
    String_CreateFromTextE((String *)&file_name, "bathysphere_door_open.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text83 = file_name;
    FREE(old_text83);
    break;
  case 24:
    String_Create((String *)&file_name, "turret_lockon.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text78 = file_name;
    FREE(old_text78);
    break;
  case 18:
    String_CreateFromTextC((String *)&file_name, "interact_machine.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text84 = file_name;
    FREE(old_text84);
    break;
  case 17:
    String_CreateCopy((String *)&file_name, "sliding_door.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text85 = file_name;
    FREE(old_text85);
    break;
  case 8:
    String_Create((String *)&file_name, "camera_lockon.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text94 = file_name;
    FREE(old_text94);
    break;
  case 3:
    String_CreateFromTextC((String *)&file_name, "little_sister_no.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text99 = file_name;
    FREE(old_text99);
    break;
  case 82:
    String_CreateFromTextAlternate((String *)&file_name, "suspense_bg.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text20 = file_name;
    FREE(old_text20);
    break;
  case 52:
    String_CreateFromChars((String *)&file_name, "splicer_wrench_body_hit.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text50 = file_name;
    FREE(old_text50);
    break;
  case 55:
    String_CreateWithLength((String *)&file_name, "splicer_machine_gun_fire.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text47 = file_name;
    FREE(old_text47);
    break;
  case 51:
    String_CreateWithFlags((String *)&file_name, "splicer_pistol_fire.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text51 = file_name;
    FREE(old_text51);
    break;
  case 0:
    String_CreateLimited3((String *)&file_name, "player_resurrected.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text102 = file_name;
    FREE(old_text102);
    break;
  case 21:
    String_CreateLimited2((String *)&file_name, "hack_swap.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text81 = file_name;
    FREE(old_text81);
    break;
  case 7:
    file_name = 0;
    name_text[1] = (int)"machines_camera_warningIdle_beep.qcp";
    name_text[2] = 0;
    *name_text = (int)"machines_camera_warningIdle_beep.qcp";
    ((String *)&file_name)->AssignLimited((ImageSource *)name_text, 0);
    if (name_text[2] != 0) {
      operator delete[]((void *)name_text[1]);
    }
    PlayFile((String *)&file_name);
    old_text95 = file_name;
    FREE(old_text95);
    break;
  case 16:
    String_CreateWithFlags((String *)&file_name, "nitro_grenade_throw.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text86 = file_name;
    FREE(old_text86);
    break;
  case 79:
    String_CreateFromText3((String *)&file_name, "bathysphere_towards_the_end.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text23 = file_name;
    FREE(old_text23);
    break;
  case 80:
    String_CreateWithText((String *)&file_name, "menu_selection.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text22 = file_name;
    FREE(old_text22);
    break;
  case 81:
    String_CreateFromTextAlternate((String *)&file_name, "title_music.mid", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text21 = file_name;
    FREE(old_text21);
    break;
  case 83:
    String_CreateLimited((String *)&file_name, "airplane.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text19 = file_name;
    FREE(old_text19);
    break;
  case 85:
    String_CreateFromTextAlternate((String *)&file_name, "plane_crash.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text17 = file_name;
    FREE(old_text17);
    break;
  case 86:
    String_CreateFromTextCopy((String *)&file_name, "swim.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text16 = file_name;
    FREE(old_text16);
    break;
  case 84:
    String_CreateFromTextF((String *)&file_name, "swim_out_of_water.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text18 = file_name;
    FREE(old_text18);
    break;
  case 87:
    String_CreateFromTextCopy((String *)&file_name, "door.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text15 = file_name;
    FREE(old_text15);
    break;
  case 91:
    String_CreateFromTextAlternate((String *)&file_name, "sixtys_tune.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text11 = file_name;
    FREE(old_text11);
    break;
  case 90:
    String_CreateWithText((String *)&file_name, "water dripping.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text12 = file_name;
    FREE(old_text12);
    break;
  case 89:
    String_CreateLimited2((String *)&file_name, "projecter.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text13 = file_name;
    FREE(old_text13);
    break;
  case 88:
    String_CreateFromText3((String *)&file_name, "bathysphere_towards_the_end.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text14 = file_name;
    FREE(old_text14);
    break;
  case 92:
    String_CreateLimited2_2((String *)&file_name, "refill_eve.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text10 = file_name;
    FREE(old_text10);
    break;
  case 93:
    String_Create((String *)&file_name, "door close bg.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text9 = file_name;
    FREE(old_text9);
    break;
  case 94:
    String_CreateWithText((String *)&file_name, "big_daddy_walk.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text8 = file_name;
    FREE(old_text8);
    break;
  case 95:
    String_CreateFromTextAlternate((String *)&file_name, "debris_fall.qcp", NULL, sound_id);
    PlayFile((String *)&file_name);
    old_text7 = file_name;
    FREE(old_text7);
    break;
  case 96:
    String_CreateFromTextC((String *)&file_name, "jhonycutscene_bg.mid", NULL);
    PlayFile((String *)&file_name);
    old_text6 = file_name;
    FREE(old_text6);
    break;
  case 98:
    String_CreateWithText((String *)&file_name, "big_daddy_roar.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text5 = file_name;
    FREE(old_text5);
    break;
  case 99:
    String_CreateWithText((String *)&file_name, "big_daddy_jump.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text4 = file_name;
    FREE(old_text4);
    break;
  case 100:
    String_Create((String *)&file_name, "big_daddy_run.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text3 = file_name;
    FREE(old_text3);
    break;
  case 101:
    String_CreateWithText((String *)&file_name, "big_daddy_walk.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text2 = file_name;
    FREE(old_text2);
    break;
  case 102:
    String_CreateLimited2((String *)&file_name, "body_slam.qcp", NULL);
    PlayFile((String *)&file_name);
    old_text = file_name;
    FREE(old_text);
  case 97:
    break;
  }
  return 1;
}

void SoundPlayer::PlayFile(String *name) {
  int file_name;
  MediaData media_data;
  int old_text;
  Shell *shell;
  int old_name;
  int old_string;
  int skipped_name;
  SoundPlayer *player_object;

  String_CopyConstruct((String *)&file_name, name);
  if (GetApp()->game->is_sound_on == 0 || GetApp()->game->disabled == 1) {
    skipped_name = file_name;
    FREE(skipped_name);
  } else {
    player_object = this;
    if (player_object->Load((String *)&file_name, 0, 0) == -1) {
      old_text = file_name;
      FREE(old_text);
    } else {
      media_data.unknown_4 = (char *)playing_buffer->data;
      media_data.angle_x = (AnyData *)playing_buffer->size;
      media_data.unknown_0 = 2;
      if ((short)((short (*)(...))AT(int, media->unknown_0, 68))(media, &media_data) != 0) {
        if (requested_sound != *(unsigned short *)&current_sound) {
          media->unknown_0->callback(media);
          shell = GetApp()->shell;
          GetApp()->shell->unknown_0->callback(shell, 0x1002000, &media);
          ((Function)AT(int, media->unknown_0, 8))(media, (int)SoundPlayer_OnMediaEvent2, this);
          SetVolume2(volume);
          CheckAudioDevice();
          SetUpMedia();
          if ((short)((short (*)(...))AT(int, media->unknown_0, 68))(media, &media_data) == 0) {
            goto start_playing;
          }
        }
        old_name = file_name;
        FREE(old_name);
      } else {
      start_playing:;
        current_sound = *(short *)&requested_sound;
        ((Function)AT(int, media->unknown_0, 48))(media, (unsigned int)(volume * 0x10000) >> 16);
        media->unknown_0->callback_2(media);
        old_string = file_name;
        FREE(old_string);
      }
    }
  }
}

void SoundPlayer::SetUpMedia() {
  MediaData media_data;
  int file_name;
  int info_size;
  ResourceManager *resources;
  int old_text;
  Shell *shell;

  media_data.unknown_0 = 2;
  media_data.unknown_4 = GetApp()->game->resources->Load((NameBuffer *)"camera_lockon.qcp", NULL);
  resources = GetApp()->game->resources;
  String_Create((String *)&file_name, "camera_lockon.qcp", NULL);
  media_data.angle_x = resources->GetLengthByName((String *)&file_name);
  old_text = file_name;
  FREE(old_text);
  ((Function)AT(int, media->unknown_0, 68))(media, &media_data);
  ((Function)AT(int, media->unknown_0, 8))(media, (int)SoundPlayer_OnMediaEvent, this);
  ((Function)AT(int, media->unknown_0, 52))(media);
  if (GetApp()->game->disabled == 0) {
    GetApp();
    file_name = 0;
    info_size = 4;
    shell = GetApp()->shell;
    if (GetApp()->shell->unknown_0->callback_4(shell, 24, &file_name, &info_size) == 0 &&
        (file_name == 1 || file_name == 2)) {
      GetApp()->game->disabled = 1;
    }
  }
}

int SoundPlayer::SetVolume2(int volume) {
  this->volume = volume;
  if (volume > 100) {
    this->volume = 100;
  }
  return ((Function)AT(int, media->unknown_0, 48))(media, (unsigned int)(this->volume * 0x10000) >> 16);
}

int SoundPlayer::Stop() {
  SoundBuffer *track;

  ((Function)AT(int, AT(int, (Player *)media, 0), 20))(media);
  track = playing_buffer;
  if (track != NULL) {
    current_sound = 104;
    track->unknown_4 = 0;
  }
}

void SoundPlayer::Stop2() {
  SoundBuffer *buffer;

  ((Function)AT(int, media->unknown_0, 20))(media);
  buffer = playing_buffer;
  if (buffer != NULL) {
    current_sound = 104;
    buffer->unknown_4 = 0;
  }
}

int SoundManager::StopSlot(int slot) {
  Entry *entry;
  Media *media;

  entry = (Entry *)((int)this + slot * 4);
  media = entry->media;
  ((Function)AT(int, media->unknown_4->unknown_0, 40))(media->unknown_4);
  entry->media->unknown_c = 2;
  return 2;
}

int SoundManager::Play(int slot) {
  SlotEntry *slot_entry;
  Media *media;

  slot_entry = (SlotEntry *)((int)this + slot * 4);
  media = slot_entry->media;
  media->unknown_4->unknown_0->callback(media->unknown_4);
  slot_entry->media->unknown_c = 1;
  return 1;
}

int SoundPlayer::StopAll(int unused_sound) {
  SoundBuffer *buffer;

  ((Function)AT(int, media->unknown_0, 20))(media);
  buffer = playing_buffer;
  if (buffer != NULL) {
    current_sound = 104;
    buffer->unknown_4 = 0;
  }
}

SoundPlayer::~SoundPlayer() {
  MethodOffsets *methods;

  if (playing_buffer != NULL) {
    SoundPlayer::StopAll(0);
    playing_buffer = NULL;
  }
  if (music_buffer != NULL) {
    delete music_buffer;
    music_buffer = NULL;
  }
  if (media != NULL) {
    methods = (MethodOffsets *)media->unknown_0;
    methods->effect_offset(media);
  }
#ifdef PC
  AT(MethodOffsets2 *, this, 0) = (MethodOffsets2 *)SoundSystem_methods;
#else
  AT(MethodOffsets2 *, this, 0) = (MethodOffsets2 *)table;
#endif
}

int SoundManager::Load(String *path, int share_channel, int is_looping) {
  Name *name;
  MediaData3 media_data;
  NameBuffer *length;
  int path_data;
  int slot;
  Sound *current;
  signed char keep_looking;
  Name *full_chars;
  Sound *sound;
  int name_text;
  int name_size;
  SoundName *sound_name;
  Name *error_chars;
  Name *share_error_chars;
  Name *done_chars;

  name = NULL;
  length = (NameBuffer *)((String *)&name)->GetTextLength(path);
  if (((String *)&name)->Allocate((int)length) != NULL) {
    name->length = (Buffer *)length;
    path_data = (int)path->data;
    ((String *)&name)->CopyChars((char *)(path_data + 8));
  }
  slot = 0;
  do {
    current = (Sound *)*(int *)((int)this + slot * 4 + 12);
    keep_looking = (int)current < 0;
    if (current == NULL) {
      continue;
    }
    slot++;
    keep_looking = slot < 4;
  } while (keep_looking);
  if (slot == 4) {
    full_chars = name;
    FREE(full_chars);
  } else {
    sound = new Sound((int)engine);
    sound->is_looping = is_looping;
    media_data.unknown_0 = 1;
    if (name != NULL) {
      name_text = (int)&name[1];
    } else {
      name_text = 0;
    }
    media_data.unknown_4 = resources->Load((NameBuffer *)name_text, NULL);
    media_data.angle_x = resources->GetLengthByName((String *)&name);
    if ((int)sound != (int)&name) {
      name_size = ((String *)sound)->GetTextLength((String *)&name);
      sound_name = sound->sound_name;
      if (sound_name == NULL || (unsigned int)sound_name->unknown_4 < (unsigned int)name_size) {
        FREE(sound_name);
        if (((String *)sound)->Allocate(name_size) == NULL) {
          goto name_copied;
        }
      }
      sound->sound_name->name_size = name_size;
      ((String *)sound)->CopyChars((char *)&name[1]);
    }
  name_copied:;
    sound->data = media_data.unknown_4;
    if (media_factory->unknown_0->callback_2(media_factory, &media_data, &sound->media) != 0) {
      delete sound;
      error_chars = name;
      FREE(error_chars);
    } else {
      if (share_channel == 0 || Media_SetChannelShare(sound->media, 1) == 0) {
        ((Function)AT(int, sound->media->unknown_0, 12))(sound->media, (int)Sound_OnMediaNotify, sound);
        *(int *)((int)this + slot * 4 + 12) = (int)sound;
        done_chars = name;
        FREE(done_chars);
        return slot;
      }
      share_error_chars = name;
      FREE(share_error_chars);
    }
  }
  return -1;
}

int SoundManager::LoadSoundFromPath(AnyData *path, int share_channel, int is_looping) {
  MediaData4 media_data;
  Sound *sound;
  char *data;
  int slot;
  Sound *current;
  signed char keep_looking;

  sound = new Sound((int)engine);
  sound->is_looping = is_looping;
  media_data.unknown_0 = 1;
  media_data.data = resources->LoadById(path, NULL);
  data = media_data.data;
  media_data.angle_x = resources->GetLengthById(path);
  sound->data = data;
  if (media_factory->unknown_0->callback_2(media_factory, &media_data, &sound->media) != 0) {
    delete sound;
  } else if (share_channel == 0 || Media_SetChannelShare(sound->media, 1) == 0) {
    ((Function)AT(int, sound->media->unknown_0, 12))(sound->media, (int)Sound_OnMediaNotify, sound);
    slot = 0;
    do {
      current = (Sound *)*(int *)((int)this + slot * 4 + 12);
      keep_looking = (int)current < 0;
      if (current == NULL) {
        continue;
      }
      slot++;
      keep_looking = slot < 4;
    } while (keep_looking);
    if (slot != 4) {
      *(int *)((int)this + slot * 4 + 12) = (int)sound;
      return slot;
    }
  }
  return -1;
}

int SoundManager::StopAll(int slot) {
  SoundManager *entry;
  Sound *sound;

  entry = (SoundManager *)((int)this + slot * 4);
  sound = entry->sound;
  ((Function)AT(int, sound->media->unknown_0, 32))(sound->media);
  entry->sound->is_playing = 0;
  return 0;
}

int SoundManager::UnloadSound(int slot) {
  SoundManager *entry;
  Sound *sound;
  Sound *released;
  Sound *destroyed;

  entry = (SoundManager *)((int)this + slot * 4);
  sound = entry->sound;
  ((Function)AT(int, sound->media->unknown_0, 32))(sound->media);
  released = entry->sound;
  released->media->unknown_0->callback(released->media);
  entry->sound->media = NULL;
  destroyed = entry->sound;
  delete destroyed;
  entry->sound = NULL;
}

SoundManager::~SoundManager() {
  unsigned int slot;
  SoundManager *entry;
  Sound *sound;

  slot = 0;
  do {
    entry = (SoundManager *)((int)this + slot * 4);
    if (entry->sound != NULL) {
      SoundManager::StopAll(slot);
      SoundManager::UnloadSound(slot);
      sound = entry->sound;
      delete sound;
      entry->sound = NULL;
    }
    slot++;
  } while (slot < 4);
  if (media_factory != NULL) {
    media_factory->unknown_0->callback(media_factory);
    media_factory = NULL;
  }
#ifdef PC
  AT(MethodOffsets2 *, this, 0) = (MethodOffsets2 *)SoundSystem_methods;
#else
  AT(MethodOffsets2 *, this, 0) = (MethodOffsets2 *)table;
#endif
}

int Media_FindClass(Shell *shell, MediaData2 *media_data, int *class_out) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int status;
    int peeked_size;
    ImageSource *source;
    int detected_type;
    char mime_type[32];
    int needed_size;
  } together;
  auto &status = together.status;
  auto &peeked_size = together.peeked_size;
  auto &source = together.source;
  auto &detected_type = together.detected_type;
  auto &mime_type = together.mime_type;
  auto &needed_size = together.needed_size;
#else
  int needed_size;
  char mime_type[32];
  int detected_type;
  ImageSource *source;
  int peeked_size;
  int status;
#endif
  int dot;
  char *extension;
  unsigned char first_character;
  int found_class;
  File *file;
  ImageSource *failed_manager;
  char *buffer;
  int bytes_read;
  int peeked_data;
  int peek_status;
  ImageSource *failed_stream;
  int detect_result;
  int detected_class;
  char *source_data;
  BrewHelpers *helpers;
  Function free_memory;

  needed_size = 0;
  *class_out = 0;
  status = 0;
  if (((Function)AT(int, shell->unknown_0, 172))(shell, 0, &needed_size, 0) != 35 || needed_size == 0) {
    return 1;
  }
  if (media_data->unknown_0 == 0) {
    dot = STRRCHR(media_data->source_data, 46);
    if (dot != 0) {
      extension = (char *)(dot + 1);
      if (extension != NULL) {
        first_character = *(signed char *)extension;
        if (first_character != 0) {
          STRCPY(mime_type, "audio/");
          STRCAT(mime_type, extension);
          found_class = ((Function)AT(int, shell->unknown_0, 128))(shell, 0x1005500, mime_type);
          if (found_class != 0) {
            *class_out = found_class;
            return 0;
          }
          STRCPY(mime_type, "video/");
          STRCAT(mime_type, extension);
          found_class = ((Function)AT(int, shell->unknown_0, 128))(shell, 0x1005500, mime_type);
          if (found_class != 0) {
            *class_out = found_class;
            return 0;
          }
        }
      }
    }
    if (shell->unknown_0->callback(shell, 0x1001003, &source) == 0) {
      file = (File *)((Function)AT(int, source->chars, 8))(source, media_data->source_data, 1);
      if (file == NULL) {
        failed_manager = source;
        if (failed_manager != NULL) {
        release_and_fail:;
          Interface_Release(failed_manager);
          source = NULL;
        }
      } else {
        buffer = (char *)MALLOC(needed_size);
        if (buffer != NULL) {
          bytes_read = ((Function)AT(int, file->methods, 12))(file, buffer, needed_size);
          file->methods->callback(file);
          if (source != NULL) {
            Interface_Release(source);
            source = NULL;
          }
          if (bytes_read < needed_size) {
            FREE(buffer);
            return 2309;
          }
        detect_type:;
          status = (int)&detected_type;
          detect_result = ((Function)AT(int, shell->unknown_0, 172))(shell, buffer, &needed_size, 0);
          if (detect_result == 0) {
            detected_class = ((Function)AT(int, shell->unknown_0, 128))(shell, 0x1005500, detected_type);
            if (detected_class != 0) {
              *class_out = detected_class;
            }
          }
          if (buffer != NULL) {
            source_data = media_data->source_data;
            if (source_data != buffer) {
              helpers = (BrewHelpers *)GET_HELPER();
              free_memory = helpers->free;
              free_memory(buffer);
            }
          }
          return detect_result;
        }
        failed_manager = source;
        if (failed_manager != NULL) {
          goto release_and_fail;
        }
      }
    }
  } else {
    if (media_data->unknown_0 == 1) {
      if (media_data->unknown_8 >= (unsigned int)needed_size) {
        buffer = media_data->source_data;
        goto detect_type;
      }
      return 2309;
    }
    buffer = NULL;
    if (*(unsigned int *)media_data < 0x1001012) {
      goto detect_type;
    }
    if (((Function)AT(int, *(int *)media_data->source_data, 8))(media_data->source_data, 0x100101c, &source) != 0 ||
        source == NULL) {
      return 2305;
    }
    peeked_data = ((Function)AT(int, source->chars, 20))(source, 0, &peeked_size, &status);
    peek_status = status;
    if (peek_status == 0 || (peek_status == -1 || peek_status == -3)) {
      failed_stream = source;
      if (failed_stream != NULL) {
      release_stream:;
        Interface_Release(failed_stream);
        source = NULL;
      }
      return 2308;
    }
    do {
      if (peeked_size >= needed_size) {
        if (peeked_data == 0) {
          failed_stream = source;
          if (failed_stream == NULL) {
            return 2308;
          }
          goto release_stream;
        }
        buffer = (char *)MALLOC(needed_size);
        if (buffer == NULL) {
          failed_manager = source;
          if (failed_manager == NULL) {
            return 2;
          }
          goto release_and_fail;
        }
        MEMMOVE(buffer, peeked_data, needed_size);
        if (source != NULL) {
          Interface_Release(source);
          source = NULL;
        }
        goto detect_type;
      }
      peeked_data = Stream_Peek(source, needed_size - peeked_size, (int)&peeked_size, (int)&status);
      if (status != 0 && status != -1 && status != -3) {
        continue;
      }
      failed_stream = source;
      if (failed_stream == NULL) {
        return 2308;
      }
      goto release_stream;
    } while (status != -2);
    if (source != NULL) {
      Interface_Release(source);
      source = NULL;
    }
    return 35;
  }
  return 2;
}

int Media_GetData(Media *media, Vec3 *data) { return ((Function)AT(int, media->unknown_0, 20))(media, 1, data, 0); }

int Media_SetChannelShare(Media *media, int enabled) { return media->unknown_0->callback_2(media, 16, enabled, 0); }

int Media_SetData(Media *media, Vec3 *data) { return media->unknown_0->callback_2(media, 1, data, 0); }

Sound::Sound(int manager) {
  sound_name = NULL;
  media = NULL;
  this->manager = (GameEngine *)(AnimationManager *)manager;
}

void Sound_OnMediaNotify(Sound *sound, MediaNotification *notification) {
  char message[256];
  int status;
  BrewHelpers *helpers;
  MethodOffsets *methods;
  signed char playing;

  memcpy(message, (void *)empty_message_buffer, 256);
  if (notification->command != 4) {
    return;
  }
  status = notification->status;
  helpers = (BrewHelpers *)GET_HELPER();
  if (status != 4) {
    if (status <= 4) {
      switch (status) {
      case 3:
        helpers->sprintf(message, "MM_STATUS_ABORT  %d \n", sound->id);
        sound->manager->log->Print(message, 0);
        break;
      case 2:
        methods = (MethodOffsets *)sound->media->unknown_0;
        if (!(sound->is_looping == 0 || sound->is_playing == 0)) {
          SPRINTF(message, "IMEDIA_Play  %d  %d \n", sound->id, methods->method_offset(sound->media));
          sound->manager->log->Print(message, 0);
          playing = 1;
        } else {
          methods->callback(sound->media);
          SPRINTF(message, "IMEDIA_Stop  %d \n", sound->id);
          sound->manager->log->Print(message, 0);
          playing = 0;
        }
        *(signed char *)&sound->is_playing = playing;
        break;
      case 1:
        helpers->sprintf(message, "MM_STATUS_START  %d \n", sound->id);
        sound->manager->log->Print(message, 0);
        sound->is_playing = 255;
        break;
      }
    } else {
      switch (status) {
      case 15:
        helpers->sprintf(message, "MM_STATUS_SPACE_ERROR %d \n", sound->id);
        sound->manager->log->Print(message, 0);
        break;
      case 13:
        helpers->sprintf(message, "MM_STATUS_REPEAT  %d \n", sound->id);
        sound->manager->log->Print(message, 0);
        sound->is_playing = 255;
        break;
      }
    }
  } else {
    helpers->sprintf(message, "MM_STATUS_MEDIA_SPEC %d \n", sound->id);
    sound->manager->log->Print(message, 0);
  }
}

Sound::~Sound() {
  SoundName *name;
  int result;

  name = sound_name;
  result = FREE(name);
}

int SoundManager::SetSlotData(int slot, int offset, int size) {
  Vec3 data;
  Entry *entry;

  entry = (Entry *)((int)this + slot * 4);
  Media_GetData((Media *)entry->media->unknown_4, &data);
  data.x = 1;
  data.y = AT(int, entry->media, 28) + offset;
  data.z = size;
  Media_SetData((Media *)entry->media->unknown_4, &data);
  return 1;
}

int SoundManager::SkipSlotBytes(int slot, int byte_count) {
  Vec3 data;
  Entry *entry;

  entry = (Entry *)((int)this + slot * 4);
  Media_GetData((Media *)entry->media->unknown_4, &data);
  data.x = 1;
  data.y = AT(int, entry->media, 28) + byte_count;
  data.z -= byte_count;
  Media_SetData((Media *)entry->media->unknown_4, &data);
  return 1;
}

SoundBuffer::SoundBuffer(GameEngine *engine) {
  this->engine = engine;
  unknown_4 = 0;
  size = 0;
  unknown_c = 0;
  data = 0;
}

SoundBuffer::~SoundBuffer() {
  if (data != 0) {
    operator delete[]((void *)data);
  }
  data = 0;
}

int AEEMediaUtil_CreateMedia(Shell *shell, MediaData2 *media_data, MediaOut *media_out) {
  int class_id;
  Media *media;
  char *data;
  int result;
  Media *created_media;
  Media *failed_media;

  if (shell == NULL || media_data == NULL) {
    return 14;
  }
  data = media_data->source_data;
  if (data == NULL || media_out == NULL) {
    return 14;
  }
  media_out->media = NULL;
  result = Media_FindClass(shell, media_data, &class_id);
  if (result == 0) {
    if (shell->unknown_0->callback(shell, class_id, &media) != 0 || media == NULL) {
      result = 2306;
    } else {
      result = media->unknown_0->callback_2(media, 1, media_data, 0);
      created_media = media;
      if (result == 0) {
        media_out->media = created_media;
        result = 0;
      } else {
        failed_media = created_media;
        failed_media->unknown_0->callback(failed_media);
      }
    }
  }
  return result;
}

Entity *Entity::PlayAlertSound() {
  Entity *variant;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  App *app6;
  App *app7;
  App *app8;

  variant = (Entity *)(AEE_GETUPTIMEMS() & 1);
  switch ((int)this) {
  case 4:
    switch ((int)variant) {
    case 1:
      app = GetApp();
      return (Entity *)app->game->sound->Play(33);
    case 0:
      app2 = GetApp();
      return (Entity *)app2->game->sound->Play(32);
    }
    break;
  case 1:
    switch ((int)variant) {
    case 1:
      app7 = GetApp();
      return (Entity *)app7->game->sound->Play(27);
    case 0:
      app8 = GetApp();
      return (Entity *)app8->game->sound->Play(26);
    }
    break;
  case 2:
    switch ((int)variant) {
    case 1:
      app5 = GetApp();
      return (Entity *)app5->game->sound->Play(29);
    case 0:
      app6 = GetApp();
      return (Entity *)app6->game->sound->Play(28);
    }
    break;
  case 3:
    switch ((int)variant) {
    case 1:
      app3 = GetApp();
      return (Entity *)app3->game->sound->Play(31);
    case 0:
      app4 = GetApp();
      return (Entity *)app4->game->sound->Play(30);
    }
    break;
  }
  return variant;
}
