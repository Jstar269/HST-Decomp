/* HSTMATCH module=hstp_trans_main.prx start=0x001d474c end=0x001d49f8 symbol=FUN_001d474c lang=c++ */
/* Reconstruction by an AI agent: port of scene_panel_update_001c6354.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/scene_panel_update_001c6354.cpp. */
#include "hst/scene_panel.h"

extern int DAT_003f3b4c;
extern char DAT_003ba4b0;
extern "C" {
int FUN_00050e10(char *);
void FUN_00051d38(float, int);
void FUN_00051e30(int, int, int, int, int, int, int);
void FUN_00052354(float, float, float, float, float, float, float, float, int, unsigned int, float);
void FUN_000522c0(int);
void FUN_00050cac(float, char *);
void FUN_002a2db8(int);
}

static inline void UpdateShown(ScenePanel *n)
{
  if (n->shown) {
    if (n->pending) {
      FUN_00050cac(3999.9f, &DAT_003ba4b0);
      n->pending = 0;
    } else {
      int h = FUN_00050e10(&DAT_003ba4b0);
      if (h != 0) {
        float f;
        int j;
        unsigned int col;
        ScenePanelColor c;
        FUN_00051d38(0.0f, h);
        c.c[0] = 0x80;
        c.c[1] = 0x80;
        c.c[2] = 0x80;
        c.c[3] = 0x80;
        f = 0.0f;
        FUN_00051e30(h, 0, 0, 480, 272, 0, 0);
        col = c.rgba;
        for (j = 0; j < 4; j++) {
          FUN_00052354(f, 0.0f, f, 0.0f, f + 120.0f, 272.0f, f + 120.0f, 272.0f, h, col, 0.0f);
          f += 120.0f;
        }
        FUN_000522c0(h);
      }
    }
  }
}

extern "C" void FUN_001d474c(ScenePanelScene *self)
{
  ScenePanel *n;
  ScenePanel *pp = self->panel;
  bool b = pp->shown && !pp->pending;
  if (!b) {
    for (ScenePanelIter it = self->items.begin(); it != self->items.end(); ++it.mIt) {
      ScenePanelItem *q = *it.mIt;
      if (q->active != 0) {
        bool ok = q->v34() == 2;
        if (!ok)
          ok = q->v34() == 3;
        if ((!ok && q->v34() != 6) || self->notify != 0)
          q->v14();
      }
    }
  }
  n = self->panel;
  if (n->shown)
    UpdateShown(n);
  switch (n->state) {
  case 2:
    if (n->ready)
      n->owner->v14();
    break;
  case 12:
    if (DAT_003f3b4c != 0 && n->tick >= n->limit)
      FUN_002a2db8(DAT_003f3b4c);
    break;
  }
}
