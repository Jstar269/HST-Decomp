/* HSTMATCH module=hstp_trans_main.prx start=0x0027c7cc end=0x0027cc14 symbol=FUN_0027c7cc lang=c++ */
/* Reconstruction by an AI agent: port of sharing_pane_update_0026b850.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/pad_state.h"
#include "hst/sharing_screen.h"

/* Layout widget, seen through the virtual calls used by the sharing pane. */
struct SharingWidget {
    virtual void v0();
    virtual void show(int);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void setDepth(float);
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    char pad04[0xdc - 4];
    int selected;                       /* 0xdc */
    char pade0[0xe8 - 0xe0];
    u8 decided;                         /* 0xe8 */
    u8 unke9;
    u8 moved;                           /* 0xea */
};

/* The pane's own virtual methods. */
struct SharingVirt {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual int isActive();
};

struct Task { virtual ~Task(); };

struct Speaker {
    virtual void v0();
    virtual void v1();
    virtual void update();
};

struct Page { char pad00[0xe]; unsigned short flags; };
struct PageList {
    char pad00[0x10];
    Page **pages;                       /* 0x10 */
    int count;                          /* 0x14 */
};
struct ScreenMgr { char pad00[0x54]; PageList *pageList; };

extern PadState *DAT_003751d4;
extern char DAT_003eaad8;
extern int DAT_003f3458;
extern Task *DAT_003f4668;
extern ScreenMgr *DAT_003ea8ec;
extern int DAT_003e1a08;
extern const char DAT_002d0090[];
extern const char DAT_002d005c[];
extern const char DAT_002d0050[];
extern "C" {
void FUN_0027cc14(const char *, const char *, const char *, int);
void *FUN_00000bcc(unsigned);
void FUN_0001ef34(int, void *);
void FUN_001118ac(SharingWidget *, int, int);
void FUN_00111aa4(SharingWidget *, int, int);
void FUN_001c2130(float, void *);
void FUN_001c1f44(void *, int);
void FUN_001bfc3c(void *, int);
void *FUN_002a9b40(void *);
void FUN_002ad158(Task *);
bool FUN_002ad25c(Task *);
int FUN_002ad278(Task *);
void FUN_00108a2c(SharingPane *);
int FUN_001204dc(ScreenMgr *);
void FUN_00108f54(ScreenMgr *, int);
Speaker *FUN_0008f170(int);
}

/* First sprite of the list; checked in the debug build. */
inline const Page *firstPage(const PageList *list)
{
    if (!(list->count > 0)) {
        FUN_0027cc14(DAT_002d0090, DAT_002d005c, DAT_002d0050, 1019);
        for (;;) {
        }
    }
    return list->pages[0];
}
inline bool isShown(const Page *page) { return (page->flags & 3) != 0; }
inline bool isUp(const PadBits &b) { return (b.st2 != 0) ^ 1; }

/* Back to the first page. */
inline void showFirstPage(SharingPane *pane)
{
    pane->page1->show(0);
    pane->page2->show(1);
    pane->key->show(0);
    pane->key->v10();
    FUN_001118ac(pane->key, 0, 1);
    pane->key->setDepth(3001.0f);
    pane->unk68 = 0;
}

/* The state switch at 0x26b724, inlined by the compiler. */
inline void setState(SharingPane *pane, int state)
{
    void *p;
    pane->state = state;
    switch (state) {
    case 0:
        pane->unk55 = 0;
        showFirstPage(pane);
        break;
    case 1:
        pane->key->show(1);
        FUN_001c2130(0.5f, &DAT_003eaad8);
        pane->unk6c = 0;
        break;
    case 2:
        p = FUN_00000bcc(0x40);
        if (p) {
            p = FUN_002a9b40(p);
        }
        FUN_0001ef34(DAT_003f3458, p);
        FUN_002ad158(DAT_003f4668);
        break;
    }
}

/* One frame of the game-sharing pane: menu keys, then the sharing task until it ends. */
extern "C" void FUN_0027c7cc(SharingPane *pane)
{
    if (!((SharingVirt *)pane)->isActive())
        return;
    if (pane->state == 0) {
        if (!isShown(firstPage(DAT_003ea8ec->pageList)) && FUN_001204dc(DAT_003ea8ec))
            FUN_00108f54(DAT_003ea8ec, 1);
        FUN_00108a2c(pane);
        int selected = pane->key->selected;
        if (pane->key->moved)
            FUN_001bfc3c(&DAT_003eaad8, 1);
        if (pane->key->decided) {
            if (selected == 0) {
                FUN_001bfc3c(&DAT_003eaad8, 3);
                setState(pane, 1);
            } else if (pane->unk68 == 0) {
                FUN_001bfc3c(&DAT_003eaad8, 3);
                pane->page1->show(1);
                pane->page2->show(0);
                pane->key->show(1);
                pane->unk68 = 1;
            } else {
                FUN_001bfc3c(&DAT_003eaad8, 4);
                pane->unk54 = 0;
            }
            pane->key->decided = 0;
        } else if (!pane->key->moved) {
            if (isUp(DAT_003751d4->byte8b)) {
                FUN_001bfc3c(&DAT_003eaad8, 4);
                if (pane->unk68 == 0) {
                    pane->unk54 = 0;
                } else if (pane->unk68 == 1) {
                    showFirstPage(pane);
                    FUN_00111aa4(pane->key, 1, 0);
                }
            }
        }
    } else if (pane->state == 1) {
        if (pane->unk6c >= 40)
            setState(pane, 2);
    } else if (pane->state == 2) {
        if (DAT_003f4668 && !FUN_002ad25c(DAT_003f4668)) {
            if (FUN_002ad278(DAT_003f4668) == 1)
                pane->unk55 = 1;
            else
                setState(pane, 0);
            if (DAT_003f4668) {
                delete DAT_003f4668;
                DAT_003f4668 = 0;
            }
            FUN_001c1f44(&DAT_003eaad8, 1);
        }
    }
    FUN_0008f170(DAT_003e1a08)->update();
    pane->unk6c++;
}
