// Draws text with the game's fonts.

#include "bioshock.h"

TextDrawer *TextDrawer_Create(TextDrawer *text_drawer) {
  FileName *file_name;
  Engine *engine;
  TexturedQuad *sprite;
  NameBuffer *name_length;
  FileName *old_name;

  if (text_drawer == NULL) {
    text_drawer = (TextDrawer *)operator_new(30224);
    if (text_drawer == NULL) {
      text_drawer = NULL;
    } else {
      goto next_step;
    }
  } else {
  next_step:;
    engine = GetApp()->game->engine;
    sprite = (TexturedQuad *)operator_new(244);
    if (sprite != NULL) {
      TexturedQuad_Create(sprite, engine);
      sprite->methods = (int)Sprite_methods;
      sprite->unknown_a4 = 1;
    }
    text_drawer->scroll_arrows = (Quad *)sprite;
    file_name = NULL;
    name_length = String_TextLength((String *)&file_name, "radio_msg_map_menu.png");
    if (String_Allocate((String *)&file_name, (int)name_length) != NULL) {
      file_name->max_length = name_length;
      String_CopyChars((String *)&file_name, "radio_msg_map_menu.png");
    }
    if (!1) {
      operator_delete_array((int)"radio_msg_map_menu.png");
    }
    VCALL(sprite, QUAD_LOAD_TEXTURE)(sprite, &file_name, 0);
    old_name = file_name;
    FREE(old_name);
    Sprite_SetSize(text_drawer->scroll_arrows, 0, 0, 0xb0000, 0x70000);
    TextDrawer_LoadHudFont(text_drawer);
  }
  return text_drawer;
}

void TextDrawer_AutoScroll(TextDrawer *text_drawer) {
  int ticks;
  int line;
  int last_line;

  ticks = text_drawer->scroll_ticks + 1;
  text_drawer->scroll_ticks = ticks;
  line = ticks / 15;
  text_drawer->scroll_line = line;
  last_line = text_drawer->line_count - text_drawer->visible_line_count;
  if (last_line <= (short)line) {
    text_drawer->scroll_line = last_line;
    text_drawer->scroll_ticks = (short)last_line * 16 - (short)last_line;
  }
}

int TextDrawer_Clear(TextDrawer *text_drawer) {
  MEMSET((int)text_drawer + 30024, 0, 100);
  text_drawer->unknown_7546 = 0;
  MEMSET((int)text_drawer + 16616, 0, 13400);
  text_drawer->queued_count = 0;
  return 16612;
}

void TextDrawer_ClearGreyedOut(TextDrawer *text_drawer) { text_drawer->is_greyed_out = 0; }

int TextDrawer_DrawAllLines(TextDrawer *text_drawer, int x, int y, int style, int alignment) {
  int i;
  int line_data;

  for (i = 0; text_drawer->line_count > i; i++) {
    line_data = (int)text_drawer + 55 * i * 2;
    if (line_data != -20) {
      TextDrawer_DrawText(text_drawer, (char *)(line_data + 20), x, i * 16 - i + y, style, alignment);
    }
  }
  return 0;
}

int TextDrawer_DrawChar(TextDrawer *text_drawer, Font *font, int character, int x, int y, char *style) {
  int glyph;
  int glyphs_per_row;
  signed char *trims;
  unsigned char cell_width;
  signed char trim;

  glyph = TextDrawer_GlyphIndex((int)text_drawer, style, character);
  if (text_drawer->font_style == 0) {
    glyphs_per_row = 18;
  } else {
    glyphs_per_row = 27;
  }
  VCALL(text_drawer->font_image,
        20)(text_drawer->font_image, x, y, *(unsigned char *)&*font * (short)(glyph % glyphs_per_row),
            (short)(glyph / glyphs_per_row) * font->cell_height, *(unsigned char *)&*font, font->cell_height);
  if (character != 32) {
    trims = font->glyph_trims;
    cell_width = font->cell_width;
    trim = trims[glyph];
    return cell_width - trim + font->spacing;
  }
  return font->space_width;
}

int TextDrawer_DrawFontText(TextDrawer *text_drawer, Font *font, char *text, int x, int y, int style) {
  int length;
  int measure_index;
  int total_width;
  App *app;
  int draw_x;
  int i;
  unsigned char character;
  int glyph;
  signed char *trims;
  unsigned char cell_width;
  signed char trim;
  int column_index;
  unsigned char column_character;
  int column_x;
  unsigned short char_width;

  if (GetApp()->game->screens->current_screen != 9 &&
      (GetApp()->game->level->pause_menu == NULL || GetApp()->game->level->pause_menu->page != 5)) {
    return 0;
  }
  length = ((short (*)())GET_HELPER()->strlen)(text);
  text_drawer->font_style = (signed char)style;
  column_index = 0;
  column_x = 40;
  if (style != 0) {
    while (column_index < (short)length) {
      column_character = *(signed char *)&text[column_index];
      if (column_character == 44) {
        column_x = 180;
        column_index = (short)(column_index + 1);
        continue;
      }
      column_x =
          (short)(TextDrawer_DrawChar(text_drawer, font, column_character, column_x, y, (char *)style) + column_x);
      column_index = (short)(column_index + 1);
    }
    return 1;
  }
  measure_index = 0;
  total_width = 40;
  for (; measure_index < (short)length - 2; measure_index = (short)(measure_index + 1)) {
    glyph = TextDrawer_GlyphIndex((int)text_drawer, (char *)style, text[measure_index]);
    if (text[measure_index] != 32) {
      trims = font->glyph_trims;
      cell_width = font->cell_width;
      trim = trims[glyph];
      char_width = (short)(cell_width - trim + font->spacing);
    } else {
      char_width = font->space_width;
    }
    total_width = (short)(char_width + total_width);
  }
  app = GetApp();
  draw_x =
      (short)((VCALL(app->game->renderer, RENDERER_GET_WIDTH)(app->game->renderer) >> 1) - (total_width >> 1) + 20);
  for (i = 0; i < (short)length; i = (short)(i + 1)) {
    character = *(signed char *)&text[i];
    if (character == 44) {
      draw_x = 180;
    } else {
      draw_x = (short)(TextDrawer_DrawChar(text_drawer, font, character, draw_x, y, (char *)style) + draw_x);
    }
  }
  return 0;
}

void TextDrawer_DrawScrollArrows(TextDrawer *text_drawer) {
  App *app;
  int down_height;
  App *app2;
  App *app3;
  int up_height;
  App *app4;

  if (text_drawer->scroll_line >= 0) {
    if (text_drawer->line_count - text_drawer->visible_line_count >= text_drawer->scroll_line) {
      Sprite_SetTextureRect(text_drawer->scroll_arrows, 0x1c0000, 0x550000, 0x270000, 0x5c0000);
      app = GetApp();
      down_height = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
      app2 = GetApp();
      Sprite_SetPosition(
          text_drawer->scroll_arrows,
          (VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) >> 1) + 11 << 16,
          (down_height - 45) << 16);
      text_drawer->scroll_arrows->is_blended = 1;
      text_drawer->scroll_arrows->blend_mode = 1;
      Sprite_Render(text_drawer->scroll_arrows, 0);
    }
    if (text_drawer->scroll_line > 0 &&
        text_drawer->line_count - (text_drawer->visible_line_count - 1) >= text_drawer->scroll_line) {
      Sprite_SetTextureRect(text_drawer->scroll_arrows, 0x270000, 0x550000, 0x320000, 0x5c0000);
      app3 = GetApp();
      up_height = VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer);
      app4 = GetApp();
      Sprite_SetPosition(
          text_drawer->scroll_arrows,
          (VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer) >> 1) - 2 << 16,
          (up_height - 45) << 16);
      text_drawer->scroll_arrows->is_blended = 1;
      text_drawer->scroll_arrows->blend_mode = 1;
      Sprite_Render(text_drawer->scroll_arrows, 0);
    }
  }
}

// Draws the visible part of a wrapped text, treating marked lines as headings.
int TextDrawer_DrawScrollingText(TextDrawer *text_drawer, int x, int y, int style, int alignment, int visible_lines) {
  int i;
  TextLine *line_data;
  unsigned char escape_letter;
  unsigned char radio_escape_letter;
  char *text;
  int offset_line;
  int line_y;
  unsigned char first_character;
  unsigned char help_escape_letter;
  unsigned char help_second_letter;
  int heading_offset;
  int body_offset;
  int line_style;
  int line_alignment;
  int plain_offset;

  text_drawer->visible_line_count = visible_lines;
  for (i = text_drawer->scroll_line; text_drawer->scroll_line + visible_lines - 1 > i; i++) {
    if (text_drawer->line_count <= i) {
      return 0;
    }
    line_data = (TextLine *)((int)text_drawer + 55 * i * 2);
    if ((int)line_data != -20 && i - text_drawer->scroll_line >= 0) {
      if (GetApp()->game->screens->current_screen == 9) {
        if (line_data->text[0] == 92) {
          escape_letter = line_data->escape_letter;
          if (escape_letter == 104) {
          heading_line:;
            text = line_data->text_2;
            offset_line = i - text_drawer->scroll_line;
            line_y = offset_line * 16 - offset_line + y;
            line_style = 20;
            line_alignment = 1;
          } else {
            goto plain_line;
          }
        } else {
        plain_line:;
          line_style = 19;
          line_alignment = 0;
          text = line_data->text;
          plain_offset = i - text_drawer->scroll_line;
          line_y = plain_offset * 16 - plain_offset + y;
        }
      } else {
        if (GetApp()->game->level->pause_menu != NULL && GetApp()->game->level->pause_menu->page == 5) {
          if (line_data->text[0] == 92) {
            radio_escape_letter = line_data->escape_letter;
            if (radio_escape_letter == 104) {
              goto heading_line;
            }
          }
          goto plain_line;
        }
        if (GetApp()->game->screens->current_screen == 12) {
          first_character = AT(signed char, line_data, 20);
          if (first_character == 92) {
            help_escape_letter = line_data->escape_letter;
            if (help_escape_letter == 104) {
            help_heading:;
              heading_offset = i - text_drawer->scroll_line;
              line_y = heading_offset * 16 - heading_offset + y - text_drawer->scroll_ticks % 15;
              text = line_data->text_2;
              line_style = 13;
            } else {
              help_second_letter = line_data->escape_letter;
              if (help_second_letter != 112) {
                body_offset = i - text_drawer->scroll_line;
                line_y = body_offset * 16 - body_offset + y - text_drawer->scroll_ticks % 15;
                text = line_data->text;
                line_style = 21;
              } else {
                goto help_heading;
              }
            }
          } else {
            body_offset = i - text_drawer->scroll_line;
            line_y = body_offset * 16 - body_offset + y - text_drawer->scroll_ticks % 15;
            text = line_data->text;
            line_style = 21;
          }
          line_alignment = 1;
        } else {
          line_style = style;
          line_alignment = alignment;
          text = line_data->text;
          plain_offset = i - text_drawer->scroll_line;
          line_y = plain_offset * 16 - plain_offset + y;
        }
      }
      TextDrawer_DrawText(text_drawer, text, x, line_y, line_style, line_alignment);
    }
  }
  if (GetApp()->game->screens->current_screen != 12) {
    TextDrawer_DrawScrollArrows(text_drawer);
  }
  return 0;
}

void TextDrawer_DrawString(TextDrawer *text_drawer, Font *font, char *text, int x, int y, int style, char *centred) {
  int length;
  int draw_x;
  int measure_index;
  int total_width;
  App *app;
  int centred_x;
  int i;
  int glyph;
  signed char *trims;
  unsigned char cell_width;
  signed char trim;
  int index;
  unsigned short char_width;

  length = ((short (*)())GET_HELPER()->strlen)(text);
  draw_x = (short)x;
  text_drawer->font_style = (signed char)style;
  index = 0;
  if (centred != NULL) {
    measure_index = 0;
    total_width = 0;
    for (; measure_index < (short)length - 1; measure_index = (short)(measure_index + 1)) {
      glyph = TextDrawer_GlyphIndex((int)text_drawer, (char *)style, text[measure_index]);
      if (text[measure_index] != 32) {
        trims = font->glyph_trims;
        cell_width = font->cell_width;
        trim = trims[glyph];
        char_width = (short)(cell_width - trim + font->spacing);
      } else {
        char_width = font->space_width;
      }
      total_width = (short)(char_width + total_width);
    }
    app = GetApp();
    centred_x =
        (short)((VCALL(app->game->renderer, RENDERER_GET_WIDTH)(app->game->renderer) >> 1) - (total_width >> 1));
    for (i = 0; i < (short)length; i = (short)(i + 1)) {
      centred_x = (short)(TextDrawer_DrawChar(text_drawer, font, text[i], centred_x, y, (char *)style) + centred_x);
    }
  } else {
    for (; index < (short)length; index = (short)(index + 1)) {
      draw_x = (short)(TextDrawer_DrawChar(text_drawer, font, text[index], draw_x, y, (char *)style) + draw_x);
    }
  }
}

void TextDrawer_DrawText(TextDrawer *text_drawer, char *text, int x, int y, int style, int alignment) {
  signed char font_style;

  font_style = (signed char)style;
  switch (style - 10) {
  default:
    break;
  case 9:
    if (text_drawer->is_greyed_out == 0) {
      font_style = 2;
    } else {
      font_style = 1;
    }
    break;
  case 3:
    if (text_drawer->is_greyed_out == 0) {
      font_style = 4;
    } else {
      font_style = 3;
    }
    break;
  case 5:
    font_style = 5;
    break;
  case 0:
  case 2:
  case 6:
  case 8:
    if (text_drawer->is_greyed_out != 0) {
      font_style = 9;
    } else {
      font_style = 7;
    }
    break;
  case 7:
    font_style = 8;
    break;
  case 10:
  case 11:
    font_style = 0;
    break;
  case 1:
    font_style = 1;
    break;
  case 4:
    font_style = 3;
    break;
  }
  *(signed char *)&*text_drawer = font_style;
  if (text_drawer->queued_count < 50 && STRLEN(text) + 1 < 250) {
    STRCPY((int)text_drawer + 67 * text_drawer->queued_count * 4 + 16620, text);
    *(short *)((int)text_drawer + 67 * text_drawer->queued_count * 4 + 16870) = x;
    *(short *)((int)text_drawer + 67 * text_drawer->queued_count * 4 + 16872) = y;
    *(int *)((int)text_drawer + 67 * text_drawer->queued_count * 4 + 16876) = alignment;
    *(signed char *)((int)text_drawer + 67 * text_drawer->queued_count * 4 + 16880) = font_style;
    *(unsigned char *)((int)text_drawer + 67 * text_drawer->queued_count * 4 + 16881) = (signed char)style;
    text_drawer->queued_count = *(unsigned short *)&text_drawer->queued_count + 1;
  }
}

void TextDrawer_DrawTextShadowed(TextDrawer *text_drawer, int character, int x, int y, int style, char *alignment) {
  char single_text[4];

  *(int *)single_text = 0;
  *single_text = (signed char)character;
  TextDrawer_DrawText(text_drawer, single_text, x, y, style, (int)alignment);
}

int TextDrawer_Flush(TextDrawer *text_drawer, int switch_render_mode) {
  App *app;
  int i;
  int result;
  App *app2;
  QueuedText *entry;
  Font *font;
  App *app3;
  unsigned char text_style;
  unsigned char font_style;
  int alignment;
  signed char is_fixed_position;
  short y;
  short x;
  short slot;
  int slot_stride;

  if (switch_render_mode != 0) {
    app = GetApp();
    VCALL(app->game->renderer, RENDERER_END_2D)(app->game->renderer);
  }
  for (i = 0; text_drawer->queued_count > i; i = (short)(i + 1)) {
    entry = (QueuedText *)((int)text_drawer + 67 * i * 4);
    switch (entry->font_style) {
    default:
      app3 = GetApp();
      font = app3->game->small_font;
      break;
    case 0:
      font = GetApp()->game->large_font;
      break;
    case 6:
    case 7:
    case 8:
    case 9:
      font = GetApp()->game->medium_font;
      break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
      app3 = GetApp();
      font = app3->game->small_font;
      break;
    }
    *(int *)((int)text_drawer + 67 * text_drawer->queued_count * 4 + 16616) = (int)font;
    text_style = entry->text_style;
    font_style = entry->font_style;
    alignment = entry->alignment;
    is_fixed_position = text_style == 19;
    if (text_style != 19) {
      is_fixed_position = text_style == 20;
      slot_stride = 67;
    }
    y = entry->y;
    x = entry->x;
    slot = text_drawer->queued_count;
    if (is_fixed_position) {
      TextDrawer_DrawFontText(text_drawer, (Font *)*(int *)((int)text_drawer + 67 * slot * 4 + 16616),
                              entry->unknown_40ec, x, y, font_style);
    } else {
      TextDrawer_DrawString(text_drawer, (Font *)*(int *)((int)text_drawer + slot * slot_stride * 4 + 16616),
                            entry->unknown_40ec, x, y, font_style, (char *)alignment);
    }
  }
  result = TextDrawer_Clear(text_drawer);
  if (switch_render_mode != 0) {
    app2 = GetApp();
    return VCALL(app2->game->renderer, RENDERER_BEGIN_2D)(app2->game->renderer);
  }
  return result;
}

int TextDrawer_GetCharWidth(TextDrawer *text_drawer, Font *font, int character) {
  int glyph;
  Font *current_font;
  App *app;
  signed char *trims;
  unsigned char cell_width;
  signed char trim;
  signed char spacing;

  glyph = TextDrawer_GlyphIndex((int)text_drawer, (char *)text_drawer->font_style, character);
  switch (text_drawer->font_style) {
  default:
    app = GetApp();
    current_font = app->game->small_font;
    break;
  case 0:
    current_font = GetApp()->game->large_font;
    break;
  case 6:
  case 7:
  case 8:
  case 9:
    current_font = GetApp()->game->medium_font;
    break;
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
    app = GetApp();
    current_font = app->game->small_font;
    break;
  }
  if (character != 32 && character != 94) {
    trims = current_font->glyph_trims;
    cell_width = current_font->cell_width;
    trim = trims[glyph];
    spacing = current_font->spacing;
    return cell_width - trim + spacing;
  }
  return current_font->space_width;
}

// Finds which picture in the font sheet stands for a character.
int TextDrawer_GlyphIndex(int font_type, char *unused, int character) {
  unsigned char font;
  unsigned int letter;
  unsigned int letter_index;
  int glyph;
  unsigned short symbol_glyph;
  short result;

  if (character == 95) {
    character = 32;
  }
  font = *(signed char *)font_type;
  if (character == 34) {
    font_type = 60;
  }
  if (font == 0) {
    letter = character - 65;
    result = (short)letter;
    if (letter > 12) {
      if ((unsigned int)(character - 78) <= 12) {
        return character - 60;
      }
      if ((unsigned int)(character - 97) <= 12) {
        return character - 61;
      }
      if ((unsigned int)(character - 110) <= 12) {
        return character - 56;
      }
      if ((unsigned int)(character - 48) <= 9) {
        return character + 24;
      }
      if (character == 44) {
        return 86;
      }
      if (character == 46) {
        return 87;
      }
      if (character == 60) {
        return 13;
      }
      if (character == 62) {
        return 14;
      }
      if (character == 63) {
        return 17;
      }
      if (character == 47) {
        return 31;
      }
      if (character == 58) {
        return 88;
      }
      if (character == 59) {
        return 89;
      }
      if (character == 33 || character == 64) {
        return 49;
      }
      if (character == 35) {
        return 50;
      }
      if (character == 36) {
        return 51;
      }
      if (character == 37) {
        return 52;
      }
      if (character == 45) {
        return 71;
      }
      if (character == 43) {
        return 32;
      }
      if (character == 61) {
        return 33;
      }
      if (character == 39) {
        return 35;
      }
      if (character == 32) {
        return 67;
      }
      if (character == 91) {
        return 15;
      }
      if (character == 93) {
        return 16;
      }
      if (character == 40) {
        return 72;
      }
      if (character == 41) {
        return 73;
      }
      if (character != -109 && character != -108 && character != -110) {
        if (character == 42) {
          return 75;
        }
        if (character == 9) {
          return 77;
        }
        if (character != 34) {
          return 84;
        }
      }
      return 34;
    }
  } else {
    switch (font) {
    default:
      return font_type;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
      break;
    }
    letter_index = character - 65;
    if (letter_index <= 25) {
      glyph = (short)letter_index;
    } else if ((unsigned int)(character - 97) <= 25) {
      glyph = character - 70;
    } else if ((unsigned int)(character - 49) <= 8) {
      glyph = character + 32;
    } else if (character == 32) {
      glyph = 91;
    } else {
      if (character == 48) {
        symbol_glyph = 88;
      } else if (character == 44) {
        symbol_glyph = 52;
      } else if (character == 46) {
        symbol_glyph = 53;
      } else if (character == 60) {
        symbol_glyph = 54;
      } else if (character == 62) {
        symbol_glyph = 55;
      } else if (character == 63) {
        symbol_glyph = 56;
      } else if (character == 47) {
        symbol_glyph = 57;
      } else if (character == 58) {
        symbol_glyph = 58;
      } else if (character == 59) {
        symbol_glyph = 59;
      } else if (character == 33) {
        symbol_glyph = 61;
      } else if (character == 64) {
        symbol_glyph = 62;
      } else if (character == 35) {
        symbol_glyph = 63;
      } else if (character == 36) {
        symbol_glyph = 64;
      } else if (character == 37) {
        symbol_glyph = 65;
      } else if (character == 45) {
        symbol_glyph = 67;
      } else if (character == 43) {
        symbol_glyph = 68;
      } else if (character == 61) {
        symbol_glyph = 69;
      } else if (character == 39) {
        symbol_glyph = 74;
      } else if (character == 91) {
        symbol_glyph = 70;
      } else if (character == 93) {
        symbol_glyph = 71;
      } else if (character == 40) {
        symbol_glyph = 72;
      } else if (character == 41) {
        symbol_glyph = 73;
      } else if (character != -109 && character != -108 && character != -110) {
        if (character == 42) {
          symbol_glyph = 75;
        } else if (character == 9) {
          symbol_glyph = 77;
        } else if (character == 34) {
          symbol_glyph = 60;
        } else if (character == 38) {
          symbol_glyph = 76;
        } else {
          symbol_glyph = 78;
        }
      } else {
        symbol_glyph = 60;
      }
      glyph = (short)(symbol_glyph + 2);
    }
    switch (font) {
    default:
      return glyph;
    case 0:
      return glyph;
    case 1:
      result = (short)(glyph + 189);
      break;
    case 2:
      result = (short)(glyph + 297);
      break;
    case 3:
      if (letter_index > 25) {
        result = (short)(glyph + 378);
      } else {
        result = (short)(glyph + 405);
      }
      break;
    case 4:
      if (letter_index > 25) {
        result = (short)(glyph + 459);
      } else {
        result = (short)(glyph + 486);
      }
      break;
    case 5:
      if (letter_index <= 25) {
        result = (short)(glyph + 567);
      } else {
        result = (short)(glyph + 540);
      }
      break;
    case 6:
      result = (short)(glyph + 540);
      break;
    case 7:
      result = (short)(glyph + 675);
      break;
    case 8:
      result = (short)(glyph + 567);
      break;
    case 9:
      result = (short)(glyph + 783);
      break;
    }
  }
  return result;
}

int TextDrawer_LoadHudFont(TextDrawer *text_drawer) {
  Image *texture;

  texture = Image_Create(NULL, GetApp()->game->engine);
  text_drawer->font_image = (int *)texture;
  return VCALL(texture, QUAD_INITIALISE)(texture, "hud_font_14x14_10x10_10x12.png", 0);
}

// Copies the next word of the text, stopping at a space or a line break.
int TextDrawer_ReadWord(TextDrawer *text_drawer, char *text, char *word, TextSpan *span, unsigned short *position) {
  unsigned int index;
  unsigned char character;
  char *escape;
  int length;
  int next_index;

  index = *position;
  length = 0;
  while (span->text_length > index) {
    character = *(signed char *)&text[index];
    switch (character) {
    case 92:
      if (span->text_length - 1 != index) {
        escape = &text[index];
        switch (*(signed char *)&escape[1]) {
        case 104:
          word[length] = character;
        default:
          if (escape[1] == 112) {
            *(signed char *)&word[length] = *(signed char *)&text[index];
          }
          next_index = (index + 1) & -65537;
          *(signed char *)&word[length] = *(signed char *)&text[index];
          length = (length + 1) & 255;
          index = next_index;
          continue;
        case 110:
          break;
        }
        break;
      }
      next_index = (index + 1) & -65537;
      *(signed char *)&word[length] = *(signed char *)&text[index];
      length = (length + 1) & 255;
      index = next_index;
      continue;
    default:
      if (text[index + 1] != 10) {
        next_index = (index + 1) & -65537;
        *(signed char *)&word[length] = *(signed char *)&text[index];
        length = (length + 1) & 255;
        index = next_index;
        continue;
      }
    case 32:
      break;
    }
    break;
  }
  *(short *)&*position = index;
  word[length] = 0;
  return length;
}

void TextDrawer_ResetScroll(TextDrawer *text_drawer) { text_drawer->scroll_line = 0; }

void TextDrawer_ScrollDown(TextDrawer *text_drawer) {
  short visible_lines;
  unsigned short line;
  int last_line;

  if (*(unsigned short *)&text_drawer->visible_line_count == 20) {
    return;
  }
  if (text_drawer->line_count < 8) {
    return;
  }
  visible_lines = text_drawer->visible_line_count;
  if (text_drawer->line_count < visible_lines) {
    return;
  }
  line = text_drawer->scroll_line;
  last_line = text_drawer->line_count - visible_lines;
  text_drawer->scroll_line = line + 1;
  if (last_line + 1 <= (short)(line + 1)) {
    text_drawer->scroll_line = last_line + 1;
  }
}

void TextDrawer_ScrollUp(TextDrawer *text_drawer) {
  short visible_lines;
  int line;

  if (*(unsigned short *)&text_drawer->visible_line_count == 20) {
    return;
  }
  if (text_drawer->line_count < 8) {
    return;
  }
  visible_lines = text_drawer->visible_line_count;
  if (text_drawer->line_count < visible_lines) {
    return;
  }
  line = *(unsigned short *)&text_drawer->scroll_line - 1;
  text_drawer->scroll_line = line;
  if ((short)line < 0) {
    text_drawer->scroll_line = 0;
  }
}

void TextDrawer_SetColour(TextDrawer *text_drawer, int red, int green, int blue, int alpha) {}

void TextDrawer_SetFontStyle(TextDrawer *text_drawer, int style) {
  unsigned int style_index;
  signed char font_style;

  font_style = (signed char)style;
  style_index = style - 10;
  text_drawer->font_style = (signed char)style;
  switch (style_index) {
  default:
    break;
  case 9:
    if (text_drawer->is_greyed_out == 0) {
      font_style = 2;
    } else {
      font_style = 1;
    }
    break;
  case 3:
    if (text_drawer->is_greyed_out == 0) {
      font_style = 4;
    } else {
      font_style = 3;
    }
    break;
  case 5:
    font_style = 5;
    break;
  case 0:
  case 2:
  case 6:
  case 8:
  case 10:
    if (text_drawer->is_greyed_out != 0) {
      font_style = 9;
    } else {
      font_style = 7;
    }
    break;
  case 7:
    font_style = 8;
    break;
  case 11:
    font_style = 0;
    break;
  case 1:
    font_style = 1;
    break;
  case 4:
    font_style = 3;
    break;
  }
  *(signed char *)&*text_drawer = font_style;
}

void TextDrawer_SetGreyedOut(TextDrawer *text_drawer) { text_drawer->is_greyed_out = 1; }

// Breaks a long text into lines that fit the given width, ready for scrolling.
BrewHelpers *TextDrawer_WrapText(TextDrawer *text_drawer, char *text, unsigned int max_width) {
  unsigned short position;
  TextSpan span;
  char space_text[4];
  char line_text[1600];
  char word_text[252];
  LineWidth *line_width;
  int break_count;
  int line_index;
  int slot;
  unsigned int letter;
  unsigned char style;
  Font *font;
  App *app;
  App *(*get_app)();
  int word_width;
  unsigned char next_character;
  int new_width;
  int force_break;
  BrewHelpers *helpers;
  Function append;
  char *broken_line;
  char *full_line;
  char *extra_line;
  char *last_line;

  text_drawer->scroll_line = 0;
  space_text[1] = 0;
  *space_text = 32;
  line_width = NULL;
  break_count = 0;
  line_index = 0;
  MEMSET(line_text, 0, 1600);
  MEMSET(word_text, 0, 250);
  *(short *)&span = ((short (*)())GET_HELPER()->strlen)(text);
  *line_text = 0;
  slot = 0;
  do {
    *(unsigned char *)((int)text_drawer + 55 * slot * 2 + 20) = 0;
    slot = (signed char)(slot + 1);
  } while (slot < 40);
  position = 0;
  force_break = 0;
  for (; position <= span.text_length; position++) {
    word_width = 0;
    letter = 0;
    span.word_length = TextDrawer_ReadWord(text_drawer, text, word_text, &span, &position);
    for (; letter < *(unsigned int *)&span.word_length && word_text[letter] != 0; letter = (letter + 1) & 255) {
      style = *(signed char *)&*text_drawer;
      if (style == 21) {
        font = GetApp()->game->large_font;
      } else if (style == 16) {
        app = GetApp();
        font = app->game->medium_font;
      } else {
        get_app = GET_HELPER()->GetAppInstance;
        if (style == 7 || style == 9) {
          app = get_app();
          font = app->game->medium_font;
        } else {
          font = get_app()->game->small_font;
        }
      }
      word_width = TextDrawer_GetCharWidth(text_drawer, font, word_text[letter]) + word_width;
    }
    break_count = (break_count + 1) & -65537;
    next_character = *(signed char *)&text[position];
    if (next_character == 13 || next_character == 92 || next_character == 13) {
      if (break_count != 0) {
        break_count = 0;
        force_break = 1;
      } else {
        *(unsigned char *)((int)text_drawer + 55 * line_index * 2 + 20) = 0;
        line_index = (line_index + 1) & -65537;
      }
      position++;
    }
    new_width = (int)line_width + word_width;
    if ((unsigned int)(new_width + break_count * 5) <= max_width) {
      STRCAT(line_text, word_text);
      if (force_break == 0) {
        helpers = GET_HELPER();
        append = helpers->strcat;
        append(line_text, space_text);
      }
      line_width = (LineWidth *)((unsigned int)((new_width + 1) << 16) >> 16);
      if (force_break == 1) {
        broken_line = (char *)((int)text_drawer + 55 * line_index * 2 + 20);
        *broken_line = 0;
        STRCPY(broken_line, line_text);
        line_index = (line_index + 1) & -65537;
        *line_text = 0;
        break_count = 0;
        line_width = NULL;
        force_break = 0;
      }
    } else {
      full_line = (char *)((int)text_drawer + 55 * line_index * 2 + 20);
      *full_line = 0;
      STRCPY(full_line, line_text);
      *line_text = 0;
      STRCPY(line_text, word_text);
      STRCAT(line_text, space_text);
      line_width = (LineWidth *)((unsigned int)((word_width + 1) << 16) >> 16);
      if (force_break == 1) {
        line_index = (line_index + 1) & -65537;
        extra_line = (char *)((int)text_drawer + 55 * line_index * 2 + 20);
        *extra_line = 0;
        STRCPY(extra_line, line_text);
        *line_text = 0;
        force_break = 0;
      }
      line_index = (line_index + 1) & -65537;
      break_count = 1;
    }
    if (position == span.text_length) {
      last_line = (char *)((int)text_drawer + 55 * line_index * 2 + 20);
      *last_line = 0;
      STRCPY(last_line, line_text);
      line_index = (line_index + 1) & -65537;
    }
  }
  text_drawer->line_count = line_index;
  return (BrewHelpers *)(line_index & 255);
}

AnyData *Font_Create(AnyData *font) {
  if (font == NULL) {
    font = (AnyData *)operator_new(16);
    if (font == NULL) {
      return font;
    }
  }
  font->unknown_4 = NULL;
  return font;
}

int Font_Load(AnyData *font, char *file_name, int is_binary) {
  int text_file[68];
  int width_count;
  int index;
  int text_width_count;
  int text_index;
  int result;

  TextFile_Create((TextFile *)text_file);
  if (is_binary != 0) {
    if (TextFile_OpenFromDisk((TextFile *)text_file, file_name) != 0) {
      font->angle_x = TextFile_ReadInt((TextFile *)text_file);
      font->unknown_0 = (signed char)(int)TextFile_ReadInt((TextFile *)text_file);
      font->unknown_1 = (signed char)(int)TextFile_ReadInt((TextFile *)text_file);
      font->unknown_2 = (signed char)(int)TextFile_ReadInt((TextFile *)text_file);
      font->unknown_3 = (signed char)(int)TextFile_ReadInt((TextFile *)text_file);
      width_count = (int)TextFile_ReadInt((TextFile *)text_file);
      if (font->unknown_4 != NULL) {
        operator_delete_array((int)font->unknown_4);
        font->unknown_4 = NULL;
      }
      index = 0;
      font->unknown_4 = (Block35 *)operator_new_array((unsigned int)width_count);
      for (; (unsigned int)index < (unsigned int)width_count; index = (unsigned int)index + 1) {
        *(unsigned char *)((int)font->unknown_4 + (unsigned int)index) =
            (signed char)(int)TextFile_ReadInt((TextFile *)text_file);
      }
    read_line_height:;
      font->angle_x_2 = TextFile_ReadInt((TextFile *)text_file);
      result = 1;
    } else {
    open_failed:;
      result = 0;
    }
  } else {
    if (TextFile_Open((TextFile *)text_file, file_name) != NULL) {
      TextFile_NextLine((TextFile *)text_file);
      font->angle_x = font;
      STRCMP("hud_font_10x10.fnt", file_name);
      font->unknown_0 = (signed char)(int)TextFile_ReadInt((TextFile *)text_file);
      font->unknown_1 = (signed char)(int)TextFile_ReadInt((TextFile *)text_file);
      font->unknown_2 = (signed char)(int)TextFile_ReadInt((TextFile *)text_file);
      font->unknown_3 = (signed char)(int)TextFile_ReadInt((TextFile *)text_file);
      text_width_count = (int)TextFile_ReadInt((TextFile *)text_file);
      if (font->unknown_4 != NULL) {
        operator_delete_array((int)font->unknown_4);
        font->unknown_4 = NULL;
      }
      text_index = 0;
      font->unknown_4 = (Block35 *)operator_new_array((unsigned int)text_width_count);
      for (; (unsigned int)text_index < (unsigned int)text_width_count; text_index = (unsigned int)text_index + 1) {
        *(unsigned char *)((int)font->unknown_4 + (unsigned int)text_index) =
            (signed char)(int)TextFile_ReadInt((TextFile *)text_file);
      }
      goto read_line_height;
    }
    goto open_failed;
  }
  TextFile_Destroy((TextFile *)text_file, 0);
  return result;
}

int Text_ReadWord(Hacking *unused, char *text, char *word, WordInfo *length_info, unsigned short *position) {
  unsigned int index;
  unsigned char letter;
  int word_length;

  index = *position;
  word_length = 0;
  while (length_info->text_length > index) {
    letter = *(signed char *)&text[index];
    switch (letter) {
    case 92:
      if (length_info->text_length - 1 != index && text[index + 1] == 110) {
        break;
      }
    default:
      word[word_length] = letter;
      index = (index + 1) & -65537;
      word_length = (word_length + 1) & 255;
      continue;
    case 32:
      break;
    }
    break;
  }
  *(short *)&*position = index;
  word[word_length] = 0;
  return word_length;
}
