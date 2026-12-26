/* HSTMATCH module=EBOOT.BIN start=0x0026ef04 end=0x0026f4e4 symbol=FUN_0026ef04 lang=c++ */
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
extern Inventory *DAT_00341ccc;
extern void *DAT_00338b08, *DAT_0034a7ec;
int FUN_000d8bfc(void *, int);
void *FUN_000d8c24(void *, int, int);
void FUN_00293a34(ShopItemSet *);
void FUN_00293c6c(ShopItemSet *);
int FUN_00293b7c(ShopItemSet *, int);
int FUN_001c02e0(Inventory *, int, int);
void FUN_00293ae0(ShopItemSet *, int);
int FUN_0027edb4(void *);
void *FUN_0027edbc(void *, int);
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
extern "C" bool FUN_0026ef04()
{
    for (int i = 0; i < FUN_000d8bfc(DAT_00338b08, 5); ++i)
        if (FUN_000d8c24(DAT_00338b08, 5, i) && *Get0(DAT_00341ccc, i) == 2)
            return true;
    for (int i = 0; i < FUN_000d8bfc(DAT_00338b08, 1); ++i)
        if (FUN_000d8c24(DAT_00338b08, 1, i) && *Get1(DAT_00341ccc, i) == 2)
            return true;
    for (int i = 0; i < FUN_000d8bfc(DAT_00338b08, 2); ++i)
        if (FUN_000d8c24(DAT_00338b08, 2, i) && *Get2(DAT_00341ccc, i) == 2)
            return true;
    for (int i = 0; i < FUN_000d8bfc(DAT_00338b08, 3); ++i)
        if (FUN_000d8c24(DAT_00338b08, 3, i) && *Get3(DAT_00341ccc, i) == 2)
            return true;
    ShopItemSet items;
    FUN_00293a34(&items);
    FUN_00293c6c(&items);
    for (int i = 0; i < FUN_00293b7c(&items, 0); ++i)
        if (FUN_001c02e0(DAT_00341ccc, 7, i) == 2) {
            FUN_00293ae0(&items, -1);
            return true;
        }
    for (int i = 0; i < FUN_00293b7c(&items, 1); ++i)
        if (FUN_001c02e0(DAT_00341ccc, 8, i) == 2) {
            FUN_00293ae0(&items, -1);
            return true;
        }
    for (int i = 0; i < FUN_00293b7c(&items, 2); ++i)
        if (FUN_001c02e0(DAT_00341ccc, 9, i) == 2) {
            FUN_00293ae0(&items, -1);
            return true;
        }
    for (int i = 0; i < FUN_00293b7c(&items, 3); ++i)
        if (FUN_001c02e0(DAT_00341ccc, 10, i) == 2) {
            FUN_00293ae0(&items, -1);
            return true;
        }
    for (int i = 0; i < FUN_00293b7c(&items, 4); ++i)
        if (FUN_001c02e0(DAT_00341ccc, 11, i) == 2) {
            FUN_00293ae0(&items, -1);
            return true;
        }
    for (int i = 0; i < FUN_00293b7c(&items, 5); ++i)
        if (DAT_00341ccc->tickets == 2) {
            FUN_00293ae0(&items, -1);
            return true;
        }
    for (int i = 0; i < FUN_00293b7c(&items, 6); ++i)
        if (FUN_001c02e0(DAT_00341ccc, 6, i) == 2) {
            FUN_00293ae0(&items, -1);
            return true;
        }
    for (int i = 0; i < FUN_0027edb4(DAT_0034a7ec); ++i)
        if (FUN_0027edbc(DAT_0034a7ec, i) && FUN_001c02e0(DAT_00341ccc, 5, i) == 2) {
            FUN_00293ae0(&items, -1);
            return true;
        }
    FUN_00293ae0(&items, -1);
    return false;
}