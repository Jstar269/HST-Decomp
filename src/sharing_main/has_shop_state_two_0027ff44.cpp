/* HSTMATCH module=hstp_trans_main.prx start=0x0027ff44 end=0x00280524 symbol=FUN_0027ff44 lang=c++ */
/* Clone of src/eboot/has_shop_state_two_0026ef04.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/shop_items.h"
struct Pair {
    unsigned char state, other;
};
struct Inventory {
    char pad0[0x34c];
    Pair pairs[640];
    unsigned char first[640];
    unsigned char second[640];
    unsigned char third[640];
    char padfcc[0x58];
    unsigned char tickets;
};

extern "C" {
extern Inventory *DAT_003eb004;
extern void *DAT_003e1e48, *DAT_003f3b1c;
int FUN_000dca08(void *, int);
void *FUN_000dca74(void *, int, int);
void FUN_002a5040(ShopItemSet *);
void FUN_002a5278(ShopItemSet *);
int FUN_002a5188(ShopItemSet *, int);
int FUN_001ce4f4(Inventory *, int, int);
void FUN_002a50ec(ShopItemSet *, int);
int FUN_00290228(void *);
void *FUN_00290230(void *, int);
}
inline unsigned char *Get0(Inventory *p, int i)
{
    if (i >= 0 && i < 640)
        return &p->pairs[i].state;
    return 0;
}
inline unsigned char *Get1(Inventory *p, int i)
{
    if (i >= 0 && i < 640)
        return &p->first[i];
    return 0;
}
inline unsigned char *Get2(Inventory *p, int i)
{
    if (i >= 0 && i < 640)
        return &p->second[i];
    return 0;
}
inline unsigned char *Get3(Inventory *p, int i)
{
    if (i >= 0 && i < 640)
        return &p->third[i];
    return 0;
}
extern "C" bool FUN_0027ff44()
{
    for (int i = 0; i < FUN_000dca08(DAT_003e1e48, 5); ++i)
        if (FUN_000dca74(DAT_003e1e48, 5, i) && *Get0(DAT_003eb004, i) == 2)
            return true;
    for (int i = 0; i < FUN_000dca08(DAT_003e1e48, 1); ++i)
        if (FUN_000dca74(DAT_003e1e48, 1, i) && *Get1(DAT_003eb004, i) == 2)
            return true;
    for (int i = 0; i < FUN_000dca08(DAT_003e1e48, 2); ++i)
        if (FUN_000dca74(DAT_003e1e48, 2, i) && *Get2(DAT_003eb004, i) == 2)
            return true;
    for (int i = 0; i < FUN_000dca08(DAT_003e1e48, 3); ++i)
        if (FUN_000dca74(DAT_003e1e48, 3, i) && *Get3(DAT_003eb004, i) == 2)
            return true;
    ShopItemSet items;
    FUN_002a5040(&items);
    FUN_002a5278(&items);
    for (int i = 0; i < FUN_002a5188(&items, 0); ++i)
        if (FUN_001ce4f4(DAT_003eb004, 7, i) == 2) {
            FUN_002a50ec(&items, -1);
            return true;
        }
    for (int i = 0; i < FUN_002a5188(&items, 1); ++i)
        if (FUN_001ce4f4(DAT_003eb004, 8, i) == 2) {
            FUN_002a50ec(&items, -1);
            return true;
        }
    for (int i = 0; i < FUN_002a5188(&items, 2); ++i)
        if (FUN_001ce4f4(DAT_003eb004, 9, i) == 2) {
            FUN_002a50ec(&items, -1);
            return true;
        }
    for (int i = 0; i < FUN_002a5188(&items, 3); ++i)
        if (FUN_001ce4f4(DAT_003eb004, 10, i) == 2) {
            FUN_002a50ec(&items, -1);
            return true;
        }
    for (int i = 0; i < FUN_002a5188(&items, 4); ++i)
        if (FUN_001ce4f4(DAT_003eb004, 11, i) == 2) {
            FUN_002a50ec(&items, -1);
            return true;
        }
    for (int i = 0; i < FUN_002a5188(&items, 5); ++i)
        if (DAT_003eb004->tickets == 2) {
            FUN_002a50ec(&items, -1);
            return true;
        }
    for (int i = 0; i < FUN_002a5188(&items, 6); ++i)
        if (FUN_001ce4f4(DAT_003eb004, 6, i) == 2) {
            FUN_002a50ec(&items, -1);
            return true;
        }
    for (int i = 0; i < FUN_00290228(DAT_003f3b1c); ++i)
        if (FUN_00290230(DAT_003f3b1c, i) && FUN_001ce4f4(DAT_003eb004, 5, i) == 2) {
            FUN_002a50ec(&items, -1);
            return true;
        }
    FUN_002a50ec(&items, -1);
    return false;
}