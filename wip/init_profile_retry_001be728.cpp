/* HSTMATCH module=EBOOT.BIN start=0x001be728 end=0x001be968 symbol=FUN_001be728 lang=c++ */
#include "hst/item_table.h"
struct Profile {
    int score;
    char unk04[0x1020 - 4];
    int unk1020;
    char unk1024[0x1054 - 0x1024];
    int unk1054;
    ItemRecord record[40];
};
extern "C" {
extern int DAT_002e9d28, DAT_002e9d2c, DAT_002e9d30, DAT_002e9d34;
extern int DAT_002e9d40, DAT_002e9d44;
void FUN_001bbd30(ItemRecord *, int, int);
int FUN_002acd28(int);
}
static inline int Clamp(int v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}
static inline int level(const int &v, int lo, int hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}
extern "C" void FUN_001be728(Profile *self, int full)
{
    if (full != 0) {
        int initial = 16;
        self->unk1054 = level(initial, DAT_002e9d30, DAT_002e9d34);
        self->score = 9999999;
        self->score = Clamp(self->score, DAT_002e9d28, DAT_002e9d2c);
        for (int i = 0; i < 40; ++i)
            if (FUN_002acd28(i))
                FUN_001bbd30(&self->record[i], 4, 1);
        self->unk1020 = Clamp(99, DAT_002e9d40, DAT_002e9d44);
    } else {
        int initial = 0;
        self->unk1054 = level(initial, DAT_002e9d30, DAT_002e9d34);
        self->score = 0;
        self->score = Clamp(self->score, DAT_002e9d28, DAT_002e9d2c);
        for (int i = 0; i < 40; ++i)
            FUN_001bbd30(&self->record[i], 0, 0);
        self->unk1020 = Clamp(0, DAT_002e9d40, DAT_002e9d44);
    }
}
// NEAR 131/144 words; 139 emitted. The differing-word count is dominated by
// length shifts: retail compares 16/0 in a register rather than folding the
// immediate in the first clamp of each branch. This typed draft changes
// lookup scheduling as well. The earlier raw-pointer source is preserved in
// wip/init_profile_001be728.cpp; by-value/ref helper forms, a comparator
// functor and an initial value selected before the branch did not close it.
// Profile duplicates ItemTable layout and must be unified before installation.
// near miss from lane terraflex-20261205 (unreviewed)
