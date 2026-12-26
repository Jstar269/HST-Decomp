/* HSTMATCH module=hstp_trans_main.prx start=0x001112e4 end=0x00111414 symbol=FUN_001112e4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h3, Claude Sonnet 5.6); exact match verified; names and types await human review. */
extern "C" void FUN_00110f4c(const char *, ...);
extern "C" const char DAT_002d0090[], DAT_002d005c[], DAT_002d0050[];
struct Items_001112e4 {
    char pad_00[0x10];
    void **data;
    int count;
};
struct Menu_001112e4 { Items_001112e4 items; char pad_18[0xd4 - 0x18]; int cursor; char pad_d8[0x118 - 0xd8]; int state; };
static inline void *At_001112e4(Menu_001112e4 *m, int i)
{
    if (!(i >= 0 && i < m->items.count)) {
        FUN_00110f4c(DAT_002d0090, DAT_002d005c, DAT_002d0050, 1019);
        for (;;) {}
    }
    return m->items.data[i];
}
extern "C" void *FUN_001112e4(Menu_001112e4 *self)
{
    int i = self->cursor;
    switch (self->state) {
    case 1:
        return At_001112e4(self, i);
    case 2:
        { int j = i + 2; return At_001112e4(self, j); }
    case 0:
    default:
        { int j = i + 1; return At_001112e4(self, j); }
    }
}
