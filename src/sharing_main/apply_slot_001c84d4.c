/* HSTMATCH module=hstp_trans_main.prx start=0x001c84d4 end=0x001c85f0 symbol=FUN_001c84d4 lang=c99 */
/* Clone of src/eboot/apply_slot_001ba78c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/item_owner.h"

extern int FUN_001773a0(int id);
extern SlotCfg *FUN_0017759c(int id, int prev);
extern int FUN_00177360(int id);
extern unsigned char FUN_001c8cc8(int index);
extern int FUN_00212dd8(int id);
extern void FUN_0021465c(OwnedItem *item, unsigned char mode, int *rect, int a, int b, int c, int d);

/* Apply item slot 1 from its slot record: build the rectangle (id, four values, FUN_00177360 result) and hand it to the item. */
void FUN_001c84d4(ItemOwner *self, ItemSlotRec **slots)
{
    ItemSlotRec *rec = *slots + 1;
    if (rec->used == 0)
        return;
    int id = rec->src->id;
    SlotCfg *cfg = FUN_0017759c(id, FUN_001773a0(id));
    int rect[6] = {0};
    rect[0] = id;
    SlotSrc *src = (*slots)[1].src;
    rect[1] = src->v[0];
    rect[2] = src->v[1];
    rect[3] = src->v[2];
    rect[4] = src->v[3];
    rect[5] = FUN_00177360(id);
    unsigned char mode = FUN_001c8cc8(self->items[1]->table_index);
    OwnedItem **slot = &self->items[1];
    int v = FUN_00212dd8(rect[0]);
    FUN_0021465c(*slot, mode, rect, cfg->unk08 != 0,
                 cfg->unk09 != 0, cfg->unk0a != 0, v);
    self->unk10[1] = 1;
    self->unk14[1] = 1;
}
