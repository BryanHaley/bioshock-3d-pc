#ifndef TEXT_DRAWER_H
#define TEXT_DRAWER_H

#include "common.h"

struct QueuedText {
  int reserved_0[4155];
  char unknown_40ec[250];
  short x;
  short y;
  char reserved_41ea[2];
  int alignment;
  signed char font_style;
  signed char text_style;
  char reserved_41f2[2];
};

struct TextDrawer {
  unsigned char font_style;
  char reserved_1[1];
  short scroll_line;
  short visible_line_count;
  char reserved_6[2];
  Quad *scroll_arrows;
  short line_count;
  char reserved_e[2];
  int scroll_ticks;
  int reserved_14[4125];
  int *font_image;
  int reserved_408c[22];
  short queued_count;
  char reserved_40e6[13402];
  int is_greyed_out;
  char reserved_7544[2];
  unsigned char unknown_7546;
  char reserved_7547[1];
};

struct FileName {
  NameBuffer *max_length;
};

struct Text {
  AnyData *angle_x;
  int unknown_4;
  int *last_part;
  int reserved_c[4127];
  int *unknown_4088;
};

struct Block35 {
  char reserved_0[1];
};

struct LineWidth {
  char reserved_0[5];
};

struct Font {
  signed char cell_width;
  unsigned char cell_height;
  signed char spacing;
  signed char space_width;
  signed char *glyph_trims;
};

struct TextSpan {
  unsigned short text_length;
  char pad_2[2];
  int word_length;
};

struct TextLine {
  int reserved_0[5];
  char text[1];
  signed char escape_letter;
  char text_2[1];
};

TextDrawer *TextDrawer_Create(TextDrawer *);
void TextDrawer_AutoScroll(TextDrawer *);
int TextDrawer_Clear(TextDrawer *);
void TextDrawer_ClearGreyedOut(TextDrawer *);
int TextDrawer_DrawAllLines(TextDrawer *, int, int, int, int);
int TextDrawer_DrawChar(TextDrawer *, Font *, int, int, int, char *);
int TextDrawer_DrawFontText(TextDrawer *, Font *, char *, int, int, int);
void TextDrawer_DrawScrollArrows(TextDrawer *);
int TextDrawer_DrawScrollingText(TextDrawer *, int, int, int, int, int);
void TextDrawer_DrawString(TextDrawer *, Font *, char *, int, int, int, char *);
void TextDrawer_DrawText(TextDrawer *, char *, int, int, int, int);
void TextDrawer_DrawTextShadowed(TextDrawer *, int, int, int, int, char *);
int TextDrawer_Flush(TextDrawer *, int);
int TextDrawer_GetCharWidth(TextDrawer *, Font *, int);
int TextDrawer_GlyphIndex(int, char *, int);
int TextDrawer_LoadHudFont(TextDrawer *);
int TextDrawer_ReadWord(TextDrawer *, char *, char *, TextSpan *, unsigned short *);
void TextDrawer_ResetScroll(TextDrawer *);
void TextDrawer_ScrollDown(TextDrawer *);
void TextDrawer_ScrollUp(TextDrawer *);
void TextDrawer_SetColour(TextDrawer *, int, int, int, int);
void TextDrawer_SetFontStyle(TextDrawer *, int);
void TextDrawer_SetGreyedOut(TextDrawer *);
BrewHelpers *TextDrawer_WrapText(TextDrawer *, char *, unsigned int);
AnyData *Font_Create(AnyData *);
int Font_Load(AnyData *, char *, int);
int Text_ReadWord(Hacking *, char *, char *, WordInfo *, unsigned short *);

#endif
