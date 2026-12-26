/* HSTMATCH module=EBOOT.BIN start=0x0006ab24 end=0x0006abcc symbol=FUN_0006ab24 lang=c99 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
typedef struct Item_0006ab24 {
    unsigned char unk0[432];
} Item_0006ab24;

enum { ARRAY_HEADER_SIZE = 16 };

typedef struct SlotTable_0006ab24 {
    unsigned count;
    Item_0006ab24 *items;
    unsigned char *flags;
} SlotTable_0006ab24;

extern void *FUN_00000a90(unsigned bytes);
extern Item_0006ab24 *FUN_00056b98(Item_0006ab24 *item);
extern Item_0006ab24 *FUN_00056cb0(Item_0006ab24 *item, int release);
extern void *FUN_000008d8(void *memory, Item_0006ab24 *(*ctor)(Item_0006ab24 *),
                          Item_0006ab24 *(*dtor)(Item_0006ab24 *, int), unsigned size, unsigned count);

static inline Item_0006ab24 *AllocateItems(unsigned count)
{
    void *memory = FUN_00000a90(count * sizeof(Item_0006ab24) + ARRAY_HEADER_SIZE);
    return FUN_000008d8(memory, FUN_00056b98, FUN_00056cb0, sizeof(Item_0006ab24), count);
}

void FUN_0006ab24(SlotTable_0006ab24 *table, unsigned n)
{
    table->count = n;
    table->items = AllocateItems(table->count);
    table->flags = FUN_00000a90(table->count);
    for (unsigned i = 0; i < table->count; i++) {
        table->flags[i] = 0;
    }
}
