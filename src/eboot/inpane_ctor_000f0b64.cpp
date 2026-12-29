/* HSTMATCH module=EBOOT.BIN start=0x000f0b64 end=0x000f0d84 symbol=FUN_000f0b64 lang=c++ data=0x002d7454 */
/* Reconstruction by an AI agent from the disassembly. Data: its string-pointer tables (1 tables, 3 strings, 0x002d7454-0x002d7480) are defined in place and placed with data= (tools/hstdatapool.py tables); before, the source named them through address externs; corrected by an AI agent (Claude Code, claude-opus-5-6): PaneList members and plain loops over the tables, like the constructor of the ace pane; the scaling is a function of its own that takes the array of items; exact match verified; names and types await human review. */
#include "hst/ingame_panes.h"

extern "C" {
extern void FUN_00102e38(PointPane *);
extern void FUN_00104118(PointPane *, char *, int);
extern void FUN_00103540(PointPane *, float);
extern void FUN_001037c8(PointPane *, int);
extern FadeNode *FUN_001039d8(PointPane *, char *, int);
extern PaneQuad *FUN_001026b8(FadeNode *, char *);
extern void FUN_000f1090(PointPane *);
extern void FUN_000f0d84(PointPane *);

extern int DAT_00307894;
extern float DAT_002d6c9c;
extern const float DAT_002d757c;
extern const float DAT_002d7580;
extern char DAT_002d7584[];
}

char *DAT_002d7474[] = {
    "minipoint",
    "point",
    "regulation",
};
extern "C" PaneItemDef DAT_002d74f8[];

static inline int Width(PaneQuad *r) { return r->x1 - r->x0; }
static inline int Height(PaneQuad *r) { return r->y1 - r->y0; }

/* Scales the items about the origin of the screen and moves them to the right. */
static inline void ScaleItems(PaneQuad **item)
{
  for (int i = 0; i < POINT_ITEM_COUNT; i++) {
    int w = Width(item[i]);
    int h = Height(item[i]);
    item[i]->x0 *= DAT_002d757c;
    item[i]->x0 += DAT_002d7580;
    item[i]->x1 = item[i]->x0 + w * DAT_002d757c;
    item[i]->y0 *= DAT_002d757c;
    item[i]->y1 = item[i]->y0 + h * DAT_002d757c;
  }
}

/* Point pane constructor: loads its three layers and eleven named quad items, then rescales the items. */
extern "C" PointPane *FUN_000f0b64(PointPane *self)
{
  FUN_00102e38(self);
  self->base.vtbl = &DAT_00307894;
  FUN_00104118(self, DAT_002d7584, 0);
  FUN_00103540(self, DAT_002d6c9c);
  FUN_001037c8(self, 0xffffff05);
  for (int i = 0; i < POINT_LAYER_COUNT; i++)
    self->layer[i] = FUN_001039d8(self, DAT_002d7474[i], 0);
  for (int j = 0; j < POINT_ITEM_COUNT; j++) {
    PaneItemDef *def = &DAT_002d74f8[j];
    int layer = def->layer;
    PaneQuad *item = FUN_001026b8(self->layer[layer], def->name);
    self->item[j] = item;
    def->value = item->value;
  }
  ScaleItems(self->item.item);
  FUN_000f1090(self);
  FUN_000f0d84(self);
  self->scale = 1.0f;
  self->unk94 = 0;
  self->unk98 = 0;
  self->unk9c = 0;
  self->unka0 = 0;
  return self;
}
