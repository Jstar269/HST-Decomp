/* HSTMATCH module=hstp_trans_main.prx start=0x001196d8 end=0x0011988c symbol=FUN_001196d8 lang=c99 data=0x00380090 */
/* Reconstruction by an AI agent: port of FUN_001108fc.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: `flag` is volatile in the header, so each use reads it again. */
extern const char DAT_00380024[];
extern const char DAT_003800dc[];
extern const char DAT_00380060[];
extern void FUN_00110f4c(const char *, ...);
#include "hst/types.h"
#include "hst/messe_layout.h"

/* Result of a by-name child lookup. */
typedef struct MesseRef {
  char pad00[0x20];
  MessePane *pane;      /* 0x20 */
} MesseRef;

extern u8 DAT_0037ffe4;
extern u8 DAT_003b10a0;
extern MesseRef *FUN_00108124();
extern MesseLayout * FUN_0010873c();
extern void FUN_00108dac();
extern MessePane *FUN_00109304();
extern void FUN_00109a44();
extern void FUN_00113a50(MessePane *);

/* Construct the info message layout: load it and set up its two text panes (text1 copies text0's position). */
MesseLayout * FUN_001196d8(MesseLayout *self)
{
  MessePane *pane;

  FUN_0010873c(self);
  self->vtable = (u32 *)&DAT_003b10a0;
  self->unk54 = &DAT_0037ffe4;
  self->state = MESSE_WAIT;
  self->unk64 = 0;
  self->timer = 0;
  self->gap = 0.0f;
  self->width = 0.0f;
  FUN_00109a44(self,"data/menu/menu_common/info_messe_layout.lay",0);
  pane = FUN_00109304(self,"messe",0);
  pane = FUN_00108124(pane,"messe_text0")->pane;
  self->text0 = pane;
  pane = FUN_00109304(self,"messe",0);
  pane = FUN_00108124(pane,"messe_text1")->pane;
  self->text1 = pane;
  if (!(self->text0 && self->text1)) { FUN_00110f4c(DAT_00380024, DAT_003800dc, DAT_00380060, 2075); for (;;) {} }
  self->text1->x = self->text0->x;
  self->text1->y = self->text0->y;
  FUN_00108dac(self);
  pane = self->text0;
  pane->flag = 1;
  if (pane->flag == 0) {
    FUN_00113a50(pane);
    pane = self->text1;
  }
  else {
    pane = self->text1;
  }
  pane->flag = 1;
  if (pane->flag == 0) {
    FUN_00113a50(pane);
  }
  pane = self->text0;
  pane->unk13c = 0x3f800000;
  pane->unk140 = 0;
  pane = self->text1;
  pane->unk13c = 0x3f800000;
  pane->unk140 = 0;
  pane = self->text0;
  pane->unkf8 = &DAT_0037ffe4;
  pane->unk138 = 0;
  FUN_00113a50(pane);
  pane = self->text1;
  pane->unkf8 = &DAT_0037ffe4;
  pane->unk138 = 0;
  FUN_00113a50(pane);
  self->pos0 = 480.0f;
  self->pos1 = 480.0f;
  return self;
}
