/* HSTMATCH module=EBOOT.BIN start=0x001c6354 end=0x001c6600 symbol=FUN_001c6354 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (starting from wip/state_update_001c6354.c, lane dsn8); exact match verified; MATCH-PENDING matching idiom: the helper UpdateShown repeats the caller's `shown` test (retail tests it twice); names and types await human review. */
#include "hst/scene_panel.h"

extern int DAT_0034a81c;
extern char DAT_00311170;
extern "C" {
int FUN_00050534(char *);
void FUN_00051398(float, int);
void FUN_00051490(int, int, int, int, int, int, int);
void FUN_00051894(float, float, float, float, float, float, float, float, int, unsigned int, float);
void FUN_0005185c(int);
void FUN_000503d0(float, char *);
void FUN_002917ac(int);
}

static inline void UpdateShown(ScenePanel *n)
{
  if (n->shown) {
    if (n->pending) {
      FUN_000503d0(3999.9f, &DAT_00311170);
      n->pending = 0;
    } else {
      int h = FUN_00050534(&DAT_00311170);
      if (h != 0) {
        float f;
        int j;
        unsigned int col;
        ScenePanelColor c;
        FUN_00051398(0.0f, h);
        c.c[0] = 0x80;
        c.c[1] = 0x80;
        c.c[2] = 0x80;
        c.c[3] = 0x80;
        f = 0.0f;
        FUN_00051490(h, 0, 0, 480, 272, 0, 0);
        col = c.rgba;
        for (j = 0; j < 4; j++) {
          FUN_00051894(f, 0.0f, f, 0.0f, f + 120.0f, 272.0f, f + 120.0f, 272.0f, h, col, 0.0f);
          f += 120.0f;
        }
        FUN_0005185c(h);
      }
    }
  }
}

extern "C" void FUN_001c6354(ScenePanelScene *self)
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
    if (DAT_0034a81c != 0 && n->tick >= n->limit)
      FUN_002917ac(DAT_0034a81c);
    break;
  }
}
