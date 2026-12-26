/* HSTMATCH module=hstp_trans_main.prx start=0x0006c10c end=0x0006c1b4 symbol=FUN_0006c10c lang=c99 */
/* Clone of src/eboot/init_item_table_0006ab24.c (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
typedef struct Item_0006c10c {
    unsigned char unk0[432];
} Item_0006c10c;

enum { ARRAY_HEADER_SIZE = 16 };

typedef struct SlotTable_0006c10c {
    unsigned count;
    Item_0006c10c *items;
    unsigned char *flags;
} SlotTable_0006c10c;

extern void *FUN_00000a90(unsigned bytes);
extern Item_0006c10c *FUN_000577ec(Item_0006c10c *item);
extern Item_0006c10c *FUN_00057904(Item_0006c10c *item, int release);
extern void *FUN_000008d8(void *memory, Item_0006c10c *(*ctor)(Item_0006c10c *),
                          Item_0006c10c *(*dtor)(Item_0006c10c *, int), unsigned size, unsigned count);

static inline Item_0006c10c *AllocateItems(unsigned count)
{
    void *memory = FUN_00000a90(count * sizeof(Item_0006c10c) + ARRAY_HEADER_SIZE);
    return FUN_000008d8(memory, FUN_000577ec, FUN_00057904, sizeof(Item_0006c10c), count);
}

void FUN_0006c10c(SlotTable_0006c10c *table, unsigned n)
{
    table->count = n;
    table->items = AllocateItems(table->count);
    table->flags = FUN_00000a90(table->count);
    for (unsigned i = 0; i < table->count; i++) {
        table->flags[i] = 0;
    }
}
