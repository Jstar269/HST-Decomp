/* HSTMATCH module=EBOOT.BIN start=0x0006e9bc end=0x0006ea5c symbol=FUN_0006e9bc lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/ball.h"

enum { ARRAY_HEADER_SIZE = 16 };

typedef struct SlotTable_0006e9bc {
    unsigned count;
    BallSlot *items;
    unsigned char *flags;
} SlotTable_0006e9bc;

extern void *FUN_00000a90(unsigned bytes);
extern BallSlot *FUN_0005a8ec(BallSlot *slot);
extern BallSlot *FUN_0005aeac(BallSlot *slot, int release);
extern void *FUN_000008d8(void *memory, BallSlot *(*ctor)(BallSlot *),
                          BallSlot *(*dtor)(BallSlot *, int), unsigned size, unsigned count);

/* The array helper owns the header preceding the constructed slots. */
static inline BallSlot *AllocateSlots(unsigned count)
{
    void *memory = FUN_00000a90(count * sizeof(BallSlot) + ARRAY_HEADER_SIZE);
    return FUN_000008d8(memory, FUN_0005a8ec, FUN_0005aeac, sizeof(BallSlot), count);
}

void FUN_0006e9bc(void *sub, unsigned n)
{
    SlotTable_0006e9bc *table = sub;
    table->count = n;
    table->items = AllocateSlots(table->count);
    table->flags = FUN_00000a90(table->count);
    for (unsigned i = 0; i < table->count; i++) {
        table->flags[i] = 0;
    }
}
