/* HSTMATCH module=EBOOT.BIN start=0x00222bb8 end=0x00222f58 symbol=FUN_00222bb8 lang=c++ data=0x002f0fb4 */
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
extern int DAT_002eff90;
extern float DAT_002eff88;
extern char DAT_002f0190[];
extern char DAT_0030ebf4[];
extern float DAT_0034a270;
extern float DAT_0034a274;
extern float DAT_0034a280;
extern float DAT_002f0fac;
extern float DAT_002f0fb0;
extern PrizeRow *DAT_0034a268;
extern PrizeRow *DAT_0034a26c;
extern char DAT_0034179c[];
void FUN_00223094(PrizeDisplay *);
int FUN_000143b0(char *, const char *, ...);
void FUN_00218ae4(int *, int *, int);
void FUN_000ffb3c(void *, int);
int FUN_00014934(const char *, const char *);
void FUN_0001cad0(void *, int, char *);
void FUN_0001cb88(void *);
void *FUN_00050fc0(void *);
void FUN_000511c4(void *, char *, int);
void FUN_00051398(float, void *);
const char *FUN_001fea10(int, int, int);
void FUN_0010d4a8(void *);
void FUN_00103480(PrizeDisplay *);
int FUN_001b2af0(void *, int);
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
extern "C" void FUN_00222bb8(PrizeDisplay *self, int value54, int alt_layout)
{
  char buf[256];
  self->state = DAT_002eff90;
  self->unk54 = value54;
  self->alt_layout = alt_layout;
  self->active = 1;
  self->selected = 0;
  self->scroll = 0;
  FUN_00223094(self);
  FUN_000143b0(buf, DAT_002f0190);
  if (self->info_widget != 0) {
    SAFE_DELETE(self->info_widget)
  }
  FUN_00218ae4(&self->selected, &self->scroll, self->unk54);
  if (self->has_choice != 0) {
    self->choice->m1(1);
    int sel_index = self->selected;
    Choice *list = self->choice;
    int i;
    for (i = 0; i < list->items.count; i++)
      FUN_000ffb3c(list->items[i], i != sel_index);
    Item *item = self->choice->items[self->selected];
    item->f24 = item->f28 + self->scroll;
  }
  FUN_000143b0(buf, "data/menu/menu_common/info_kunsyou%03d", self->selected + 1);
  if (self->has_choice == 0) {
    if (FUN_00014934(buf, DAT_002f0190) != 0) {
      FUN_0001cad0(DAT_0030ebf4, 1, "game/700_prize/040_prize_display.xb");
      void *widget = ::operator new(0x48);
      if (widget != 0)
        widget = FUN_00050fc0(widget);
      self->info_widget = (Widget *)widget;
      FUN_000511c4(widget, buf, 0);
      FUN_00051398(10.0f + DAT_002eff88, self->info_widget);
      FUN_0001cb88(DAT_0030ebf4);
    }
  }
  const char *text = FUN_001fea10(9, 4, self->unk54);
  EntryText *board = static_cast<EntryText *>(self->board);
  board->str = text;
  board->visible = 1;
  FUN_0010d4a8(board);
  for (int i = 0; i < PRIZE_PANE_COUNT; i++) {
    if (self->panes[i] != 0) {
      if (i == 0) {
        float dx = alt_layout != 0 ? DAT_0034a270 : 0.0f;
        self->panes[i]->x = self->base_x + dx;
        float dy = alt_layout != 0 ? DAT_0034a274 : 0.0f;
        self->panes[i]->y = self->base_y + dy;
      }
      float scale = alt_layout != 0 ? DAT_0034a280 : 1.0f;
      self->panes[i]->scale = Clamp(scale, DAT_002f0fac, DAT_002f0fb0);
    }
  }
  FUN_00103480(self);
  FUN_000ffb3c(self->flash, 1);
  self->flash->color = 0xffffff;
  PrizeRow *first = DAT_0034a268;
  for (int i = 0; i < PRIZE_ROW_COUNT; i++) {
    first[i].shown = 0;
  }
  PrizeRow *second = DAT_0034a26c;
  for (int i = 0; i < PRIZE_ROW_COUNT; i++) {
    second[i].shown = 0;
  }
  self->unk64 = FUN_001b2af0(DAT_0034179c, 12);
}
