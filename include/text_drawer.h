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

class TextDrawer {
public:
  TextDrawer();

  void DestroyTwoParts(int should_free);
  void AutoScroll();
  int Clear();
  void ClearGreyedOut();
  int DrawAllLines(int x, int y, int style, int alignment);
  int DrawChar(Font *font, int character, int x, int y, char *style);
  int DrawFontText(Font *font, char *text, int x, int y, int style);
  void DrawScrollArrows();
  int DrawScrollingText(int x, int y, int style, int alignment, int visible_lines);
  void DrawString(Font *font, char *text, int x, int y, int style, char *centred);
  void DrawText(char *text, int x, int y, int style, int alignment);
  void DrawTextShadowed(int character, int x, int y, int style, char *alignment);
  int Flush(int switch_render_mode);
  int GetCharWidth(Font *font, int character);
  int LoadHudFont();
  int ReadWord(Vec3 *text, char *word, TextSpan *span, unsigned short *position);
  void ResetScroll();
  void ScrollDown();
  void ScrollUp();
  void SetColour(int red, int green, int blue, int alpha);
  void SetFontStyle(int style);
  void SetGreyedOut();
  BrewHelpers *WrapText(char *text, unsigned int max_width);

  unsigned char font_style;
  char reserved_1[1];
  short scroll_line;
  short visible_line_count;
  char reserved_6[2];
  Sprite *scroll_arrows;
  short line_count;
  char reserved_e[2];
  int scroll_ticks;
  int reserved_14[4125];
  Image *font_image;
  int reserved_408c[22];
  short queued_count;
  char reserved_40e6[2];
  int reserved_40e8[3350];
  int is_greyed_out;
  char reserved_7544[2];
  unsigned char unknown_7546;
  char reserved_7547[1];
  int reserved_7548[50];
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

class Font {
public:
  Font();

  void Destroy(int should_free);
  int Load(char *file_name, int is_binary);

  signed char cell_width;
  unsigned char cell_height;
  signed char spacing;
  signed char space_width;
  Block35 *glyph_trims;
  Font *angle_x;
  AnyData *angle_x_2;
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

int TextDrawer_GlyphIndex(int, char *, int);

#endif
