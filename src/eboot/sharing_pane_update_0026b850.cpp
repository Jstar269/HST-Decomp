/* HSTMATCH module=EBOOT.BIN start=0x0026b850 end=0x0026bc68 symbol=FUN_0026b850 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
struct PageList { char pad00[0x10]; Page **pages; };
struct ScreenMgr { char pad00[0x54]; PageList *pageList; };

extern PadState *DAT_002cfc8c;
extern char DAT_0034179c;
extern int DAT_0034a120;
extern Task *DAT_0034b328;
extern ScreenMgr *DAT_003415ac;
extern int DAT_003386c8;
extern "C" {
void *FUN_00000bcc(unsigned);
void FUN_0001f21c(int, void *);
void FUN_0010b6d4(SharingWidget *, int, int);
void FUN_0010b8cc(SharingWidget *, int, int);
void FUN_001b3ea4(float, void *);
void FUN_001b3ce8(void *, int);
void FUN_001b1c44(void *, int);
void *FUN_0029a8bc(void *);
void FUN_0029dfdc(Task *);
bool FUN_0029e0e0(Task *);
int FUN_0029e0fc(Task *);
void FUN_00103128(SharingPane *);
int FUN_001155c0(ScreenMgr *);
void FUN_00103628(ScreenMgr *, int);
Speaker *FUN_0008d994(int);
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
    FUN_0010b6d4(pane->key, 0, 1);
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
        FUN_001b3ea4(0.5f, &DAT_0034179c);
        pane->unk6c = 0;
        break;
    case 2:
        p = FUN_00000bcc(0x40);
        if (p) {
            p = FUN_0029a8bc(p);
        }
        FUN_0001f21c(DAT_0034a120, p);
        FUN_0029dfdc(DAT_0034b328);
        break;
    }
}

/* One frame of the game-sharing pane: menu keys, then the sharing task until it ends. */
extern "C" void FUN_0026b850(SharingPane *pane)
{
    if (!((SharingVirt *)pane)->isActive())
        return;
    if (pane->state == 0) {
        if (!isShown(*DAT_003415ac->pageList->pages) && FUN_001155c0(DAT_003415ac))
            FUN_00103628(DAT_003415ac, 1);
        FUN_00103128(pane);
        int selected = pane->key->selected;
        if (pane->key->moved)
            FUN_001b1c44(&DAT_0034179c, 1);
        if (pane->key->decided) {
            if (selected == 0) {
                FUN_001b1c44(&DAT_0034179c, 3);
                setState(pane, 1);
            } else if (pane->unk68 == 0) {
                FUN_001b1c44(&DAT_0034179c, 3);
                pane->page1->show(1);
                pane->page2->show(0);
                pane->key->show(1);
                pane->unk68 = 1;
            } else {
                FUN_001b1c44(&DAT_0034179c, 4);
                pane->unk54 = 0;
            }
            pane->key->decided = 0;
        } else if (!pane->key->moved) {
            if (isUp(DAT_002cfc8c->byte8b)) {
                FUN_001b1c44(&DAT_0034179c, 4);
                if (pane->unk68 == 0) {
                    pane->unk54 = 0;
                } else if (pane->unk68 == 1) {
                    showFirstPage(pane);
                    FUN_0010b8cc(pane->key, 1, 0);
                }
            }
        }
    } else if (pane->state == 1) {
        if (pane->unk6c >= 40)
            setState(pane, 2);
    } else if (pane->state == 2) {
        if (DAT_0034b328 && !FUN_0029e0e0(DAT_0034b328)) {
            if (FUN_0029e0fc(DAT_0034b328) == 1)
                pane->unk55 = 1;
            else
                setState(pane, 0);
            if (DAT_0034b328) {
                delete DAT_0034b328;
                DAT_0034b328 = 0;
            }
            FUN_001b3ce8(&DAT_0034179c, 1);
        }
    }
    FUN_0008d994(DAT_003386c8)->update();
    pane->unk6c++;
}
