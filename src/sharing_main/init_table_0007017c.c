/* HSTMATCH module=hstp_trans_main.prx start=0x0007017c end=0x0007021c symbol=FUN_0007017c lang=c99 */
/* Clone of src/eboot/init_table_0006e9bc.c (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/ball.h"

enum { ARRAY_HEADER_SIZE = 16 };

typedef struct SlotTable_0007017c {
    unsigned count;
    BallSlot *items;
    unsigned char *flags;
} SlotTable_0007017c;

extern void *FUN_00000a90(unsigned bytes);
extern BallSlot *FUN_0005b6bc(BallSlot *slot);
extern BallSlot *FUN_0005bbd8(BallSlot *slot, int release);
extern void *FUN_000008d8(void *memory, BallSlot *(*ctor)(BallSlot *),
                          BallSlot *(*dtor)(BallSlot *, int), unsigned size, unsigned count);

/* The array helper owns the header preceding the constructed slots. */
static inline BallSlot *AllocateSlots(unsigned count)
{
    void *memory = FUN_00000a90(count * sizeof(BallSlot) + ARRAY_HEADER_SIZE);
    return FUN_000008d8(memory, FUN_0005b6bc, FUN_0005bbd8, sizeof(BallSlot), count);
}

void FUN_0007017c(void *sub, unsigned n)
{
    SlotTable_0007017c *table = sub;
    table->count = n;
    table->items = AllocateSlots(table->count);
    table->flags = FUN_00000a90(table->count);
    for (unsigned i = 0; i < table->count; i++) {
        table->flags[i] = 0;
    }
}
