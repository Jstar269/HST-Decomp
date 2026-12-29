/* HSTMATCH module=hstp_trans_main.prx start=0x002b62f8 end=0x002b6568 symbol=__ct__10C_002b62f8Fv lang=c++ data=0x003aad04 */
/* Clone of src/eboot/menu_ad_history_ctor_002a6b68.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): the pages, items and lists are indexed. Data: its string literal (0x003aad04-0x003aad2b) is defined in place and placed with data= (tools/hstdatapool.py); exact match verified; names and types await human review. */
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

struct B_0010873c {
    B_0010873c();
    virtual void v0();
    char pad4[0x50];
};

struct C_002b62f8 : B_0010873c {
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
    C_002b62f8();
    virtual void v1();
};

extern char *PTR_003aa144[];
extern Lookup DAT_003aa5ac[];
extern int DAT_003aac3c[];
extern int DAT_003aacd4[];

extern "C" {
void FUN_00109a44(C_002b62f8 *m, char *path, int f);
void FUN_00108e6c(float t, C_002b62f8 *m);
Obj *FUN_00109304(C_002b62f8 *m, char *name, int f);
Item *FUN_00108124(Obj *page, char *name);
void FUN_00105470(Item *it, int on);
}

/* Constructor: load the ad-history layout, look up its pages and items by name, and fetch the two object lists from the index tables. */
C_002b62f8::C_002b62f8()
{
    FUN_00109a44(this, "data/menu/ad_history/ad_history_02.lay", 0);
    FUN_00108e6c(1000.0f, this);
    for (int i = 0; i < PAGE_COUNT; i++) {
        Obj *page = FUN_00109304(this, PTR_003aa144[i], 0);
        pages[i] = page;
        pages[i]->SetFlags(-2048);
    }
    for (int i = 0; i < ITEM_COUNT; i++) {
        int page = DAT_003aa5ac[i].page;
        Item *item = FUN_00108124(pages[page], DAT_003aa5ac[i].name);
        items[i] = item;
        if (item != 0)
            DAT_003aa5ac[i].out = item->f24;
    }
    for (int i = 0; i < LIST_A_COUNT; i++) {
        int index = DAT_003aac3c[i];
        a[i] = items[index]->obj;
        a[i]->SetFlags(-1808);
    }
    for (int i = 0; i < LIST_B_COUNT; i++) {
        int index = DAT_003aacd4[i];
        b[i] = items[index]->obj;
        b[i]->SetFlags(-1808);
    }
    FUN_00105470(this->items[0x83], 1);
    FUN_00105470(this->items[0x85], 1);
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
