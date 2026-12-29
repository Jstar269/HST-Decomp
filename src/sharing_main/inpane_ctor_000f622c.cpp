/* HSTMATCH module=hstp_trans_main.prx start=0x000f622c end=0x000f644c symbol=FUN_000f622c lang=c++ data=0x0037e22c */
/* Clone of src/eboot/inpane_ctor_000f0b64.cpp (hstclone.py tag nxc): addresses substituted Data: its string-pointer tables (1 tables, 3 strings, 0x0037e22c-0x0037e258) are defined in place and placed with data= (tools/hstdatapool.py tables); before, the source named them through address externs; corrected by an AI agent (Claude Code, claude-opus-5-6): PaneList members and plain loops over the tables, like the constructor of the ace pane; the scaling is a function of its own that takes the array of items; exact match verified; names and types await human review. */
#include "hst/ingame_panes.h"

extern "C" {
extern void FUN_0010873c(PointPane *);
extern void FUN_00109a44(PointPane *, char *, int);
extern void FUN_00108e6c(PointPane *, float);
extern void FUN_001090f4(PointPane *, int);
extern FadeNode *FUN_00109304(PointPane *, char *, int);
extern PaneQuad *FUN_00108124(FadeNode *, char *);
extern void FUN_000f6758(PointPane *);
extern void FUN_000f644c(PointPane *);

extern int DAT_003b0b60;
extern float DAT_0037da74;
extern const float DAT_0037e354;
extern const float DAT_0037e358;
extern char DAT_0037e35c[];
}

char *DAT_0037e24c[] = {
    "minipoint",
    "point",
    "regulation",
};
extern "C" PaneItemDef DAT_0037e2d0[];

static inline int Width(PaneQuad *r) { return r->x1 - r->x0; }
static inline int Height(PaneQuad *r) { return r->y1 - r->y0; }

/* Scales the items about the origin of the screen and moves them to the right. */
static inline void ScaleItems(PaneQuad **item)
{
  for (int i = 0; i < POINT_ITEM_COUNT; i++) {
    int w = Width(item[i]);
    int h = Height(item[i]);
    item[i]->x0 *= DAT_0037e354;
    item[i]->x0 += DAT_0037e358;
    item[i]->x1 = item[i]->x0 + w * DAT_0037e354;
    item[i]->y0 *= DAT_0037e354;
    item[i]->y1 = item[i]->y0 + h * DAT_0037e354;
  }
}

/* Point pane constructor: loads its three layers and eleven named quad items, then rescales the items. */
extern "C" PointPane *FUN_000f622c(PointPane *self)
{
  FUN_0010873c(self);
  self->base.vtbl = &DAT_003b0b60;
  FUN_00109a44(self, DAT_0037e35c, 0);
  FUN_00108e6c(self, DAT_0037da74);
  FUN_001090f4(self, 0xffffff05);
  for (int i = 0; i < POINT_LAYER_COUNT; i++)
    self->layer[i] = FUN_00109304(self, DAT_0037e24c[i], 0);
  for (int j = 0; j < POINT_ITEM_COUNT; j++) {
    PaneItemDef *def = &DAT_0037e2d0[j];
    int layer = def->layer;
    PaneQuad *item = FUN_00108124(self->layer[layer], def->name);
    self->item[j] = item;
    def->value = item->value;
  }
  ScaleItems(self->item.item);
  FUN_000f6758(self);
  FUN_000f644c(self);
  self->scale = 1.0f;
  self->unk94 = 0;
  self->unk98 = 0;
  self->unk9c = 0;
  self->unka0 = 0;
  return self;
}
