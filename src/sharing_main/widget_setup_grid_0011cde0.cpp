/* HSTMATCH module=hstp_trans_main.prx start=0x0011cde0 end=0x0011cee0 symbol=FUN_0011cde0 lang=c++ helpers=FUN_00110f4c@0x00110f4c-0x00110f78 */
/* Reconstruction by an AI agent from the disassembly (helpers= places static FUN_00110f4c); exact match verified; names and types await human review. */

struct WidgetItem {
  char pad0[0x24];
  int unk24;
};

struct WidgetList {
  char pad0[0x10];
  WidgetItem **items;
  int item_count;
};

struct WidgetGrid {
  WidgetList *list;
  int base;
  int stride;
  int count;
  int vals[15];
  char pad4c[0x5b - 0x4c];
  unsigned char flag5b[15];
  unsigned char flag6a[15];
};

extern "C" {
extern char DAT_00380138[];
extern char DAT_00380170[];
extern char DAT_002d1384[];
extern char DAT_002d1350[];
extern char DAT_002d1344[];
}

extern "C" static void FUN_00110f4c(...) { }

extern "C" void FUN_0011cde0(WidgetGrid *self, int base, int stride, int count)
{
  self->base = base;
  self->stride = stride;
  self->count = count;
  if (self->list->item_count <= 0) {
    FUN_00110f4c(DAT_00380138);
    return;
  }
  if (self->stride > 15) {
    FUN_00110f4c(DAT_00380170);
    return;
  }
  for (int i = 0; i < count; i++) {
    int idx = self->base + i * self->stride;
    if (self->vals[i] == -999) {
      WidgetList *list = self->list;
      if (idx < 0 || idx >= list->item_count) {
        FUN_00110f4c(DAT_002d1384, DAT_002d1350, DAT_002d1344, 1014);
        for (;;) {
        }
      }
      self->vals[i] = list->items[idx]->unk24;
    }
    self->flag5b[i] = 0;
    self->flag6a[i] = 0;
  }
}
