#ifndef HELP_TEXT_H
#define HELP_TEXT_H

#include "common.h"
#include "menu_screens.h"

class HelpText {
public:
  HelpText();

  void LoadMessages(unsigned int level_number);
  int ReadWord(char *text, char *word, Lengths *lengths, unsigned short *position);
  void ShowHint(int hint_id);
  void ShowTip(int tip_id);
  int WrapText(char *text, int entry, unsigned int max_width);
  void Clear();
  void DrawOverlay();
  void DrawPage(Prop *title, Prop *text, int layout);
  int GetPageNumber();
  int QueueTip(int message);
  int Show(int duration, int message);
  int Update();
  void Destroy(int should_free);

  int reserved_0[6263];
  int message_count;
  int show_timer;
  int page_index;
  int total_count;
  short queue_timer;
  char reserved_61ee[2];
  int reserved_61f0[2];
  short queue_index;
  short queued_count;
  int reserved_61fc[7];
  char reserved_6218[2];
  short text_page;
};

struct PickupMessage {
  int reserved_0[2];
  char text[500];
  short count;
  char reserved_1fe[2];
  int timer;
};

struct Line {
  int reserved_0;
  char text[300];
  int time_left;
  short x;
  short y;
  unsigned char font;
  char reserved_139[3];
  int flags;
};

struct Message {
  Entity *unknown_0;
  char *unknown_4;
  int reserved_8;
  int unknown_c;
};

#ifdef PC
struct alignas(4) QueueScreenHeight {
#else
struct QueueScreenHeight {
#endif
  char reserved_0[11];
};

#ifdef PC
struct alignas(4) LineWidth4 {
#else
struct LineWidth4 {
#endif
  char reserved_0[5];
};

struct Queue {
  int reserved_0;
  Entries3 *entries;
  unsigned int unknown_8;
};

struct Entries3 {
  int reserved_0;
};

struct Tip {
  int reserved_0;
};

#ifdef PC
struct alignas(4) ScreenHeight {
#else
struct ScreenHeight {
#endif
  char reserved_0[11];
};

class HintText {
public:
  HintText();
  ~HintText();

  int Draw();
  int Show(Prop *text, int x, int y, int duration, int font, int flags);
  int Update();

  short unknown_0;
  char reserved_2[2];
  int reserved_4[1185];
  int unknown_1288;
};

struct Hint {
  int reserved_0[125];
  unsigned char unknown_1f4;
};

struct Lengths {
  unsigned short unknown_0;
  char pad_2[2];
  int unknown_4;
};

#ifdef PC
struct alignas(4) EntryLines {
#else
struct EntryLines {
#endif
  char reserved_0[501];
};

class ControlsScreen : public Screen {
public:
  ControlsScreen();
  virtual ~ControlsScreen() {}
  virtual int Update(int argument1);
  virtual int Render();

  int reserved_4[588];
};

class EntryTable {
public:
  EntryTable();

  void Add(char *text, int count);
  int Draw();
  int Update();
  void Destroy(int free_memory);
  int FindValue(String *name);

  unsigned short x;
  unsigned short y;
  short unknown_4;
  char reserved_6[2];
  Block23 **unknown_8;
  int count;
  int reserved_10[633];
  int unknown_9f4;
};

#ifndef PC
extern const char HelpText_methods[];
#endif

int MessageQueue_Deliver(Queue *, int *, Message *);
void MessageQueue_Update(Queue *);
void Countdown_ResetAndDestroy(HackingTile *, int);

#endif
