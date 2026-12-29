/* HSTMATCH module=EBOOT.BIN start=0x001ae974 end=0x001aecf4 symbol=FUN_001ae974 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (Ghidra pseudocode ram-0x001ae974.c as a guide): typed widget virtuals (slots 5/6), float arguments, the dimmed colour as an inline per-byte Half(); corrected by an AI agent (Codex, gpt-6.3-astra): type four page layouts and their virtual widgets; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

extern "C" {
extern char DAT_0030ebf4[];
extern char DAT_002e2140[];
extern char DAT_002e2078[];
extern char DAT_002e20a8[];
extern char DAT_002e20d8[];
extern char DAT_002e2110[];
extern char *DAT_002e1f50[];
extern char *DAT_002e1fe4[];
extern char *DAT_002e2054[];
extern char *DAT_002e2074[];
extern char DAT_002c2f80[], DAT_002c3590[], DAT_002c35f4[], DAT_002c3618[];
extern char DAT_002c363c[], DAT_002c43a4[];
extern char DAT_002c4a18[], DAT_002c57c4[], DAT_002c5974[], DAT_002c5998[];
extern char DAT_002c59bc[], DAT_002c59e0[];
extern int DAT_003386c8;
void FUN_0001cad0(char *, int, char *);
void FUN_0001cb88(char *);
void FUN_00104118(void *, char *, int);
void FUN_00103540(float, void *);
void FUN_001037c8(void *, int);
void FUN_00216e90(void *, void *, char **, int);
void FUN_00216f14(void *, void *, char *, int);
void FUN_00216fb0(void *, void *, char *, int);
void FUN_0021704c(void *, void *, char *, int);
void FUN_00217188(void *, void *, char *);
void *FUN_0008d994(int);

static inline unsigned Half(unsigned c)
{
  unsigned a = (c >> 24) & 0xff, r = (c >> 16) & 0xff, g = (c >> 8) & 0xff, b = c & 0xff;
  return (a << 24) | ((r >> 1) << 16) | ((g >> 1) << 8) | (b >> 1);
}

#define LASTCONFIRM_COLOR 0x80808080   /* colour word stored in the third page */

/* Set up the four pages (layouts, panes, widgets, colours) and the overlay object; returns 1. */
int FUN_001ae974(LastConfirm *self)
{
  ConfirmPage1 *page1;
  ConfirmPage2 *page2;
  ConfirmPage3 *page3;
  ConfirmPage4 *page4;
  ConfirmWidget *widget;
  void *overlay;
  FUN_0001cad0(DAT_0030ebf4, 1, DAT_002e2140);
  page1 = self->page1;
  FUN_00104118(page1->layout, DAT_002e2078, 0);
  FUN_00103540(4000.0f, page1->layout);
  FUN_001037c8(page1->layout, -256);
  FUN_00216e90(page1->groups, page1->layout, DAT_002e1f50, 7);
  FUN_00216f14(page1->panes, page1->groups, DAT_002c2f80, 0x2f);
  FUN_00216fb0(page1->items, page1->groups, DAT_002c3590, 3);
  FUN_0021704c(page1->unk3f0, page1->groups, DAT_002c35f4, 1);
  FUN_00217188(&page1->widget, page1->groups, DAT_002c3618);
  widget = page1->widget;
  widget->unkd8 = 0;
  widget->unk114 = 1;
  page1->widget->SetSize(4100.0f);
  page1->widget->SetState(-236);

  page2 = self->page2;
  FUN_00104118(page2->layout, DAT_002e20a8, 0);
  FUN_00103540(4000.0f, page2->layout);
  FUN_001037c8(page2->layout, -256);
  FUN_00216e90(page2->groups, page2->layout, DAT_002e1fe4, 10);
  FUN_00216f14(page2->panes, page2->groups, DAT_002c363c, 0x68);
  FUN_00216fb0(page2->items, page2->groups, DAT_002c43a4, 0x32);

  page3 = self->page3;
  FUN_00104118(page3->layout, DAT_002e20d8, 0);
  FUN_00103540(4010.0f, page3->layout);
  FUN_001037c8(page3->layout, -246);
  FUN_00216e90(page3->groups, page3->layout, DAT_002e2054, 8);
  FUN_00216f14(page3->panes, page3->groups, DAT_002c4a18, 0x6a);
  FUN_00216fb0(page3->items, page3->groups, DAT_002c57c4, 0xd);
  FUN_0021704c(page3->unk908, page3->groups, DAT_002c5974, 1);
  FUN_00217188(&page3->widget, page3->groups, DAT_002c5998);
  widget = page3->widget;
  widget->unkd8 = 0;
  widget->unk114 = 1;
  page3->widget->SetSize(4200.0f);
  page3->widget->SetState(-156);
  page3->color = LASTCONFIRM_COLOR;
  page3->dimColor = Half(page3->color);

  page4 = self->page4;
  FUN_00104118(page4->layout, DAT_002e2110, 0);
  FUN_00103540(0.0f, page4->layout);
  FUN_001037c8(page4->layout, 0x10);
  FUN_00216e90(page4->groups, page4->layout, DAT_002e2074, 1);
  FUN_00216f14(page4->panes, page4->groups, DAT_002c59bc, 1);
  FUN_0021704c(page4->unk1c, page4->groups, DAT_002c59e0, 1);
  FUN_0001cb88(DAT_0030ebf4);
  overlay = FUN_0008d994(DAT_003386c8);
  self->overlay = overlay;
  FUN_00103540(2300.0f, overlay);
  return 1;
}
}
