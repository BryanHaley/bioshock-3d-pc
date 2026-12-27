#ifndef HELP_TEXT_H
#define HELP_TEXT_H

#include "common.h"

struct HelpText {
  int methods;
};

struct PickupMessages {
  unsigned short x;
  unsigned short y;
  int reserved_4[636];
  int unknown_9f4;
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

struct Help {
  int reserved_0[4];
  int unknown_10;
};

struct Message {
  Entity *unknown_0;
  char *unknown_4;
  int reserved_8;
  int unknown_c;
};

struct Table {
  short unknown_0;
  short unknown_2;
  short unknown_4;
  char reserved_6[2];
  Block23 **unknown_8;
  int count;
};

struct Countdown {
  int reserved_0[14];
  short unknown_38;
  char reserved_3a[2];
  int unknown_3c;
  int reserved_40[3];
  int unknown_4c;
};

struct QueueScreenHeight {
  char reserved_0[11];
};

struct TutorialBox {
  int reserved_0[6264];
  int show_timer;
  int page_index;
  int reserved_61e8;
  short queue_timer;
  char reserved_61ee[10];
  short queue_index;
  short queued_count;
  char reserved_61fc[30];
  short text_page;
};

struct LineWidth4 {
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

struct ScreenHeight {
  char reserved_0[11];
};

struct HintText {
  short unknown_0;
  char reserved_2[4742];
  int unknown_1288;
};

struct HelpText4 {
  int reserved_0[6264];
  int unknown_61e0;
};

struct Hint {
  int reserved_0[125];
  unsigned char unknown_1f4;
};

struct HelpText2 {
  int reserved_0[6263];
  int message_count;
  int unknown_61e0;
  int unknown_61e4;
  int total_count;
  short unknown_61ec;
  char reserved_61ee[44];
  short first_level_message;
};

struct Lengths {
  unsigned short unknown_0;
  char pad_2[2];
  int unknown_4;
};

struct EntryLines {
  char reserved_0[501];
};

extern const char HelpText_methods[];

HelpText *HelpText_Create(HelpText *);
HelpText2 *HelpText_Create2(HelpText2 *);
void HelpText_LoadMessages(HelpText2 *, unsigned int);
int HelpText_ReadWord(HelpText2 *, char *, char *, Lengths *, unsigned short *);
void HelpText_Show(Help *);
void HelpText_ShowHint(HelpText4 *, int);
void HelpText_ShowTip(HelpText3 *, int);
int HelpText_WrapText(HelpText2 *, char *, int, unsigned int);
void TutorialBox_Clear(TutorialBox *);
void TutorialBox_DrawOverlay(TutorialBox *);
void TutorialBox_DrawPage(TutorialBox *, char *, char *, int);
int TutorialBox_GetPageNumber(TutorialBox *);
int TutorialBox_QueueTip(TutorialBox *, int);
int TutorialBox_Show(TutorialBox *, int, int);
int TutorialBox_Update(TutorialBox *);
TutorialBox *TutorialBox_Destroy(TutorialBox *, int);
HintText *HintText_Create(HintText *);
int HintText_Draw(HintText *);
int HintText_Show(HintText *, char *, int, int, int, int, int);
int HintText_Update(HintText *);
HintText *HintText_Destroy(HintText *, int);
void PickupMessages_Add(PickupMessages *, char *, int);
int PickupMessages_Draw(PickupMessages *);
int PickupMessages_Update(PickupMessages *);
PickupMessages *PickupMessages_Destroy(PickupMessages *, int);
int MessageQueue_Deliver(Queue *, int *, Message *);
void MessageQueue_Update(Queue *);
Countdown *Countdown_ResetAndDestroy(Countdown *, int);
Table *EntryTable_Create(Table *);
char *GetDiaryTitle(char *, unsigned int, unsigned int);
int HelpScreen_Update(void);

#endif
