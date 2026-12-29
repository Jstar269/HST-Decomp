/* HSTMATCH module=hstp_trans_main.prx start=0x001bc04c end=0x001bc3cc symbol=FUN_001bc04c lang=c++ */
/* Clone of src/eboot/ctor_lastconfirm_001ae974.cpp (hstclone.py tag c21sn35s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type four page layouts and their virtual widgets; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

extern "C" {
extern char DAT_003b7ebc[];
extern char DAT_00389a70[];
extern char DAT_00389948[];
extern char DAT_00389978[];
extern char DAT_00389a08[];
extern char DAT_00389a40[];
extern char *DAT_00389820[];
extern char *DAT_003898b4[];
extern char *DAT_00389924[];
extern char *DAT_00389944[];
extern char DAT_002d3490[], DAT_002d3aa0[], DAT_002d3b04[], DAT_002d3b28[];
extern char DAT_002d3b4c[], DAT_002d48b4[];
extern char DAT_002d4f28[], DAT_002d5cd4[], DAT_002d5e84[], DAT_002d5ea8[];
extern char DAT_002d5ecc[], DAT_002d5ef0[];
extern int DAT_003e1a08;
void FUN_0001c684(char *, int, char *);
void FUN_0001c73c(char *);
void FUN_00109a44(void *, char *, int);
void FUN_00108e6c(float, void *);
void FUN_001090f4(void *, int);
void FUN_00225e94(void *, void *, char **, int);
void FUN_00225f18(void *, void *, char *, int);
void FUN_00225fb4(void *, void *, char *, int);
void FUN_00226050(void *, void *, char *, int);
void FUN_0022618c(void *, void *, char *);
void *FUN_0008f170(int);

static inline unsigned Half(unsigned c)
{
  unsigned a = (c >> 24) & 0xff, r = (c >> 16) & 0xff, g = (c >> 8) & 0xff, b = c & 0xff;
  return (a << 24) | ((r >> 1) << 16) | ((g >> 1) << 8) | (b >> 1);
}

#define LASTCONFIRM_COLOR 0x80808080   /* colour word stored in the third page */

/* Set up the four pages (layouts, panes, widgets, colours) and the overlay object; returns 1. */
int FUN_001bc04c(LastConfirm *self)
{
  ConfirmPage1 *page1;
  ConfirmPage2 *page2;
  ConfirmPage3 *page3;
  ConfirmPage4 *page4;
  ConfirmWidget *widget;
  void *overlay;
  FUN_0001c684(DAT_003b7ebc, 1, DAT_00389a70);
  page1 = self->page1;
  FUN_00109a44(page1->layout, DAT_00389948, 0);
  FUN_00108e6c(4000.0f, page1->layout);
  FUN_001090f4(page1->layout, -256);
  FUN_00225e94(page1->groups, page1->layout, DAT_00389820, 7);
  FUN_00225f18(page1->panes, page1->groups, DAT_002d3490, 0x2f);
  FUN_00225fb4(page1->items, page1->groups, DAT_002d3aa0, 3);
  FUN_00226050(page1->unk3f0, page1->groups, DAT_002d3b04, 1);
  FUN_0022618c(&page1->widget, page1->groups, DAT_002d3b28);
  widget = page1->widget;
  widget->unkd8 = 0;
  widget->unk114 = 1;
  page1->widget->SetSize(4100.0f);
  page1->widget->SetState(-236);

  page2 = self->page2;
  FUN_00109a44(page2->layout, DAT_00389978, 0);
  FUN_00108e6c(4000.0f, page2->layout);
  FUN_001090f4(page2->layout, -256);
  FUN_00225e94(page2->groups, page2->layout, DAT_003898b4, 10);
  FUN_00225f18(page2->panes, page2->groups, DAT_002d3b4c, 0x68);
  FUN_00225fb4(page2->items, page2->groups, DAT_002d48b4, 0x32);

  page3 = self->page3;
  FUN_00109a44(page3->layout, DAT_00389a08, 0);
  FUN_00108e6c(4010.0f, page3->layout);
  FUN_001090f4(page3->layout, -246);
  FUN_00225e94(page3->groups, page3->layout, DAT_00389924, 8);
  FUN_00225f18(page3->panes, page3->groups, DAT_002d4f28, 0x6a);
  FUN_00225fb4(page3->items, page3->groups, DAT_002d5cd4, 0xd);
  FUN_00226050(page3->unk908, page3->groups, DAT_002d5e84, 1);
  FUN_0022618c(&page3->widget, page3->groups, DAT_002d5ea8);
  widget = page3->widget;
  widget->unkd8 = 0;
  widget->unk114 = 1;
  page3->widget->SetSize(4200.0f);
  page3->widget->SetState(-156);
  page3->color = LASTCONFIRM_COLOR;
  page3->dimColor = Half(page3->color);

  page4 = self->page4;
  FUN_00109a44(page4->layout, DAT_00389a40, 0);
  FUN_00108e6c(0.0f, page4->layout);
  FUN_001090f4(page4->layout, 0x10);
  FUN_00225e94(page4->groups, page4->layout, DAT_00389944, 1);
  FUN_00225f18(page4->panes, page4->groups, DAT_002d5ecc, 1);
  FUN_00226050(page4->unk1c, page4->groups, DAT_002d5ef0, 1);
  FUN_0001c73c(DAT_003b7ebc);
  overlay = FUN_0008f170(DAT_003e1a08);
  self->overlay = overlay;
  FUN_00108e6c(2300.0f, overlay);
  return 1;
}
}
