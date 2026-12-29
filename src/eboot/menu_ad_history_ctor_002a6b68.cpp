/* HSTMATCH module=EBOOT.BIN start=0x002a6b68 end=0x002a6dd8 symbol=__ct__10C_002a6b68Fv lang=c++ data=0x00301c68 */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): the pages, items and lists are indexed. Data: its string literal (0x00301c68-0x00301c8f) is defined in place and placed with data= (tools/hstdatapool.py); exact match verified; names and types await human review. */
#include "hst/inp_panes.h"   /* PANE_LIST */

#define PAGE_COUNT 3     /* page objects found by name */
#define ITEM_COUNT 140   /* items looked up in the page tables */
#define LIST_A_COUNT 38  /* entries taken from the first index table */
#define LIST_B_COUNT 12  /* entries taken from the second index table */

struct Obj {
    virtual void v0();
    virtual void Show(int on);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void SetFlags(int f);
    char pad[0xd4];
    int fd8;
    int fdc;
    int fe0;
    char padE4[0x30];
    unsigned char f114;
};
struct Item {
    char pad[4];
    short h;
    char pad06[0x1a];
    Obj *obj;
    int f24;
};
struct Lookup {
    int page;
    char *name;
    int out;
};

struct B_00102e38 {
    B_00102e38();
    virtual void v0();
    char pad4[0x50];
};

struct C_002a6b68 : B_00102e38 {
    PANE_LIST(Obj *, pages, PAGE_COUNT);
    PANE_LIST(Item *, items, ITEM_COUNT);
    PANE_LIST(Obj *, a, LIST_A_COUNT);
    PANE_LIST(Obj *, b, LIST_B_COUNT);
    Obj *cursor;
    Obj *frame;
    unsigned char f360;
    char pad361[0x1303];
    int f1664;
    int f1668;
    int f166c;
    int f1670;
    int f1674;
    int f1678;
    int f167c;
    int f1680;
    int f1684;
    int f1688;
    int f168c;
    int f1690;
    C_002a6b68();
    virtual void v1();
};

extern char *PTR_003010a8[];
extern Lookup DAT_00301510[];
extern int DAT_00301ba0[];
extern int DAT_00301c38[];

extern "C" {
void FUN_00104118(C_002a6b68 *m, char *path, int f);
void FUN_00103540(float t, C_002a6b68 *m);
Obj *FUN_001039d8(C_002a6b68 *m, char *name, int f);
Item *FUN_001026b8(Obj *page, char *name);
void FUN_000ffb3c(Item *it, int on);
}

/* Constructor: load the ad-history layout, look up its pages and items by name, and fetch the two object lists from the index tables. */
C_002a6b68::C_002a6b68()
{
    FUN_00104118(this, "data/menu/ad_history/ad_history_02.lay", 0);
    FUN_00103540(1000.0f, this);
    for (int i = 0; i < PAGE_COUNT; i++) {
        Obj *page = FUN_001039d8(this, PTR_003010a8[i], 0);
        pages[i] = page;
        pages[i]->SetFlags(-2048);
    }
    for (int i = 0; i < ITEM_COUNT; i++) {
        int page = DAT_00301510[i].page;
        Item *item = FUN_001026b8(pages[page], DAT_00301510[i].name);
        items[i] = item;
        if (item != 0)
            DAT_00301510[i].out = item->f24;
    }
    for (int i = 0; i < LIST_A_COUNT; i++) {
        int index = DAT_00301ba0[i];
        a[i] = items[index]->obj;
        a[i]->SetFlags(-1808);
    }
    for (int i = 0; i < LIST_B_COUNT; i++) {
        int index = DAT_00301c38[i];
        b[i] = items[index]->obj;
        b[i]->SetFlags(-1808);
    }
    FUN_000ffb3c(this->items[0x83], 1);
    FUN_000ffb3c(this->items[0x85], 1);
    Obj *c = this->items[0]->obj;
    this->cursor = c;
    c->fd8 = 0;
    c->f114 = 1;
    this->cursor->SetFlags(-16);
    this->cursor->Show(1);
    this->f360 = 0;
    Obj *f = this->items[0x55]->obj;
    this->frame = f;
    f->fd8 = 12;
    f->fdc = 12;
    this->frame->fe0 = 0;
    this->f1674 = 18;
    this->f1678 = 0;
    this->f167c = 0;
    this->f1680 = 0;
    this->f1684 = 0;
    this->f1664 = 0;
    this->f1668 = 0;
    this->f166c = 0;
    this->f1670 = 12;
    this->f168c = this->items[0x5c]->h;
    this->f1690 = this->items[0x5d]->h;
    this->f1688 = 0;

}
