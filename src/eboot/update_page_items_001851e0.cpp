/* HSTMATCH module=EBOOT.BIN start=0x001851e0 end=0x001857b0 symbol=FUN_001851e0 lang=c++ */
/* Clone of src/sharing_main/update_page_items_0019192c.cpp (hstclone.py tag c042120): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): used page lists, flag tables and typed item arrays; exact match verified; names and types await human review. */
#include "hst/table_page.h"
#include "hst/item_table.h"
#include "hst/character_menu.h"

/* Update up to twenty slots, highlighting the selection and marking newly seen items. */
#pragma opt_strength_reduction off
struct Widget { char pad[0x24]; int f24; int f28; };
struct Item { Widget *w; int v; int p8; int pc; int p10; };
struct Lst {
    virtual void s0();
    virtual void s1(int);
    char pad[0x100];
    int f104;
};
struct Ctx {
    char pad0[0x1e4];
    EntryList listA;
    char pad1f0[0xc];
    EntryList listB;
    EntryList listC;
    char pad214[0x5b8 - 0x214];
    int tab;
    char pad5bc[0x5cc - 0x5bc];
    MenuPage pages[5];
};
struct ColCtx { char pad[0x60]; int f60; int f64; int f68; };
struct Obj {
    char pad0[0x2878];
    Lst *f2878;
    Item *f287c;
    Lst *f2880;
    Item *f2884;
    Lst *f2888;
    char pad288c[4];
    Item *f2890;
    Lst *f2894;
    char pad2898[4];
    Item *f289c;
    Lst *f28a0;
    Item *f28a4;
    Lst *f28a8;
};
extern TablePage *DAT_00341518;
extern "C" {
extern void FUN_000ffb3c(Widget *, int);
extern void FUN_000ffc70(Widget *, unsigned);
extern ItemTable *FUN_0016bb88(void);
extern Ctx *FUN_0016bc70(void);
extern ColCtx *FUN_0016bc8c(void);
extern void FUN_00184fac(Obj *, int, int);
extern void FUN_001857b0(Obj *, int, int);
extern void FUN_001872a0(Obj *);
extern int FUN_00216de8(int);
extern void FUN_001851e0(Obj *self, int mode, int a2, int a3, int page, int p6, int p7, unsigned color, int p9);
}

void FUN_001851e0(Obj *self, int mode, int a2, int a3, int page, int p6, int p7, unsigned color, int p9)
{
    int page0 = page - 1;
    Lst *sel = 0;
    Item *selItems = 0;
    unsigned char *flagsA = 0;
    unsigned char *flagsB = 0;
    EntryList *tab = 0;
    if (page0 < 0)
        page0 = 0;
    int rem9 = p9 % 4;
    int quo9 = p9 / 4;
    self->f2878->s1(1);
    self->f2880->s1(1);
    switch (mode) {
    case 0:
        self->f2888->s1(1);
        self->f2894->s1(1);
        self->f28a0->s1(1);
        sel = self->f2888;
        selItems = self->f2890;
        flagsA = DAT_00341518->tables[0];
        flagsB = FUN_0016bb88()->flag_a;
        tab = &FUN_0016bc70()->listA;
        break;
    case 1:
        self->f28a8->s1(1);
        self->f2888->s1(1);
        self->f2894->s1(1);
        self->f28a0->s1(1);
        sel = self->f2894;
        selItems = self->f289c;
        flagsA = DAT_00341518->tables[1];
        flagsB = FUN_0016bb88()->flag_b;
        tab = &FUN_0016bc70()->listB;
        break;
    case 2:
    case 3:
        self->f28a8->s1(1);
        self->f2888->s1(1);
        self->f2894->s1(1);
        self->f28a0->s1(1);
        sel = self->f28a0;
        selItems = self->f28a4;
        flagsA = DAT_00341518->tables[2];
        flagsB = FUN_0016bb88()->flag_c;
        tab = &FUN_0016bc70()->listC;
        break;
    case 4:
        break;
    }
    FUN_001872a0(self);
    int i = 0;
    int idx = page0 << 2;
    do {
        Item *pB = &self->f2884[idx];
        if (self->f2878->f104 <= idx)
            break;
        Item *p = &self->f287c[idx];
        int r4 = i % 4;
        int q4 = page0 + i / 4;
        bool b1 = false;
        FUN_000ffb3c(p->w, 0);
        switch (mode) {
        case 0:
        case 1:
            if (page0 == 0 && i == 0) {
                int v = p->v;
                b1 = true;
                Widget *w = p->w;
                w->f24 = v + 1;
                w->f28 = v + 1;
            } else {
                int v = p->v;
                Widget *w = p->w;
                w->f24 = v;
                w->f28 = v;
            }
            break;
        case 2:
        case 3:
            if (page0 == 0 && i == 0) {
                int v = p->v;
                b1 = true;
                Widget *w = p->w;
                w->f24 = v + 2;
                w->f28 = v + 2;
            } else {
                int v = p->v;
                Widget *w = p->w;
                w->f24 = v;
                w->f28 = v;
            }
            break;
        }
        if (r4 == rem9 && q4 == quo9) {
            ColCtx *c = FUN_0016bc8c();
            unsigned short a = FUN_00216de8(c->f60);
            unsigned short b = FUN_00216de8(c->f64);
            int d = FUN_00216de8(c->f68);
            FUN_000ffc70(p->w, (a & 0xff) | ((((d & 0xff) << 16) | 0x80000000) | ((b & 0xff) << 8)));
        } else {
            FUN_000ffc70(p->w, color);
        }
        if (sel != 0) {
            if (idx < sel->f104 && selItems[idx].w != 0) {
                if (page0 == 0 && i == 0)
                    FUN_000ffb3c(selItems[idx].w, 1);
                else
                    FUN_000ffb3c(selItems[idx].w, 0);
            }
            Ctx *cx = FUN_0016bc70();
            if ((unsigned)idx < (unsigned)cx->pages[cx->tab].count && page <= q4 && q4 < page + 3) {
                int k = *tab->items[idx];
                unsigned char *pc = flagsA + k;
                if (*pc == 4)
                    *pc = 5;
                if (flagsB[k] == 4 && !b1 && pB->w != 0)
                    FUN_000ffb3c(pB->w, 0);
            }
        }
        i++;
        idx++;
    } while (i < 20);
    FUN_001857b0(self, mode, page);
    FUN_00184fac(self, mode, p6);
}
