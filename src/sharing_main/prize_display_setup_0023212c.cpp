/* HSTMATCH module=hstp_trans_main.prx start=0x0023212c end=0x002324cc symbol=FUN_0023212c lang=c++ data=0x00399380 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the choice list is a vector with an index operator, the panes and rows are arrays, the old info widget is deleted with the macro that other sources use inside a test of their own too (0x00057648, 0x002a8de4); exact match verified; names and types await human review. MATCH-PENDING matching idiom: info_widget is tested for null twice, in front of SAFE_DELETE and in it. */
#include "hst/prize_display.h"
#include "hst/entry_panel.h"

struct Widget {
  virtual ~Widget();
};
struct Item {
  char pad[0x24];
  int f24;
  int f28;
};
/* The items of a choice list. */
struct ItemVector {
  Item **data;
  int count;
  Item *&operator[](unsigned index) { return data[index]; }
};
struct Choice {
  virtual void m0();
  virtual void m1(int on);
  char pad04[0xc];
  ItemVector items;
};
extern "C" {
extern int DAT_0039835c;
extern float DAT_00398354;
extern char DAT_0039855c[];
extern char DAT_003b7ebc[];
extern float DAT_003f35a0;
extern float DAT_003f35a4;
extern float DAT_003f35b0;
extern float DAT_00399378;
extern float DAT_0039937c;
extern PrizeRow *DAT_003f3598;
extern PrizeRow *DAT_003f359c;
extern char DAT_003eaad8[];
void FUN_00232608(PrizeDisplay *);
int FUN_000143b0(char *, const char *, ...);
void FUN_00227ffc(int *, int *, int);
void FUN_00105470(void *, int);
int FUN_00014934(const char *, const char *);
void FUN_0001c684(void *, int, char *);
void FUN_0001c73c(void *);
void *FUN_000518d4(void *);
void FUN_00051ad8(void *, char *, int);
void FUN_00051d38(float, void *);
const char *FUN_0020d1e0(int, int, int);
void FUN_00113a50(void *);
void FUN_00108dac(PrizeDisplay *);
int FUN_001c0bb0(void *, int);
}

/* Deletes an object and forgets it. */
#define SAFE_DELETE(p) \
  if ((p) != 0) {      \
    delete (p);        \
    (p) = 0;           \
  }

static inline float Clamp(const float &value, const float &lo, const float &hi)
{
  return value < lo ? lo : (!(value > hi) ? value : hi);
}

/* Reset the prize display: load the selected prize's info page (or the choice list), position the panes and clear the two row tables. */
extern "C" void FUN_0023212c(PrizeDisplay *self, int value54, int alt_layout)
{
  char buf[256];
  self->state = DAT_0039835c;
  self->unk54 = value54;
  self->alt_layout = alt_layout;
  self->active = 1;
  self->selected = 0;
  self->scroll = 0;
  FUN_00232608(self);
  FUN_000143b0(buf, DAT_0039855c);
  if (self->info_widget != 0) {
    SAFE_DELETE(self->info_widget)
  }
  FUN_00227ffc(&self->selected, &self->scroll, self->unk54);
  if (self->has_choice != 0) {
    self->choice->m1(1);
    int sel_index = self->selected;
    Choice *list = self->choice;
    int i;
    for (i = 0; i < list->items.count; i++)
      FUN_00105470(list->items[i], i != sel_index);
    Item *item = self->choice->items[self->selected];
    item->f24 = item->f28 + self->scroll;
  }
  FUN_000143b0(buf, "data/menu/menu_common/info_kunsyou%03d", self->selected + 1);
  if (self->has_choice == 0) {
    if (FUN_00014934(buf, DAT_0039855c) != 0) {
      FUN_0001c684(DAT_003b7ebc, 1, "game/700_prize/040_prize_display.xb");
      void *widget = ::operator new(0x48);
      if (widget != 0)
        widget = FUN_000518d4(widget);
      self->info_widget = (Widget *)widget;
      FUN_00051ad8(widget, buf, 0);
      FUN_00051d38(10.0f + DAT_00398354, self->info_widget);
      FUN_0001c73c(DAT_003b7ebc);
    }
  }
  const char *text = FUN_0020d1e0(9, 4, self->unk54);
  EntryText *board = static_cast<EntryText *>(self->board);
  board->str = text;
  board->visible = 1;
  FUN_00113a50(board);
  for (int i = 0; i < PRIZE_PANE_COUNT; i++) {
    if (self->panes[i] != 0) {
      if (i == 0) {
        float dx = alt_layout != 0 ? DAT_003f35a0 : 0.0f;
        self->panes[i]->x = self->base_x + dx;
        float dy = alt_layout != 0 ? DAT_003f35a4 : 0.0f;
        self->panes[i]->y = self->base_y + dy;
      }
      float scale = alt_layout != 0 ? DAT_003f35b0 : 1.0f;
      self->panes[i]->scale = Clamp(scale, DAT_00399378, DAT_0039937c);
    }
  }
  FUN_00108dac(self);
  FUN_00105470(self->flash, 1);
  self->flash->color = 0xffffff;
  PrizeRow *first = DAT_003f3598;
  for (int i = 0; i < PRIZE_ROW_COUNT; i++) {
    first[i].shown = 0;
  }
  PrizeRow *second = DAT_003f359c;
  for (int i = 0; i < PRIZE_ROW_COUNT; i++) {
    second[i].shown = 0;
  }
  self->unk64 = FUN_001c0bb0(DAT_003eaad8, 12);
}
