/* HSTMATCH module=hstp_trans_main.prx start=0x00113800 end=0x0011398c symbol=FUN_00113800 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
#pragma opt_strength_reduction off
struct SpriteItem {
    int unk00;
    char pad04[0x20];
    int unk24;
    int unk28;
};

struct SpriteList {
    char pad00[0x10];
    SpriteItem **items;
    int count;
    char pad18[0xd0 - 0x18];
    int unkd0;
    int unkd4;
    int Count() const { return count; }
};

extern "C" {
extern const char DAT_002d1384[];
extern const char DAT_002d1350[];
extern const char DAT_002d1344[];
void FUN_00110f4c(const char *, ...);
void FUN_00105470(SpriteItem *, int);
void FUN_001055d8(SpriteItem *);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00110f4c(DAT_002d1384, txt, DAT_002d1344, line); for (;;) {} } } while (0)

static inline SpriteItem *ItemAt(SpriteList *self, int idx)
{
    HST_ASSERT(idx >= 0 && idx < self->count, DAT_002d1350, 1014);
    return self->items[idx];
}

extern "C" void FUN_00113800(SpriteList *self)
{
    for (int i = 0; i < self->Count(); i++) {
        FUN_00105470(ItemAt(self, i), 0);
        int v = self->unkd0;
        SpriteItem *it = ItemAt(self, i);
        it->unk24 = v;
        it->unk28 = v;
        FUN_001055d8(ItemAt(self, i));
        ItemAt(self, i)->unk00 = self->unkd4;
    }
}
