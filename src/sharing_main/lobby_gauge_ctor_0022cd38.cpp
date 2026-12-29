/* HSTMATCH module=hstp_trans_main.prx start=0x0022cd38 end=0x0022cfb0 symbol=__ct__10C_0022cd38Fv lang=c++ data=0x00398be0 */
/* Clone of src/eboot/lobby_gauge_ctor_0021d7c4.cpp (hstclone.py tag ol23c): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. Data: its string literals (2 strings, 0x00398be0-0x00398c38) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

#include "hst/inp_panes.h"
#include "hst/parts_pane.h"

/* Sub-layout page with a virtual Show(int) in slot 1. */
struct Obj {
    virtual void v0();
    virtual void Show(int on);
};
/* Layout item: colour word, four halfwords at 4..0xb, a value at 0x24. */
struct Item {
    int color;
    short s4;
    short s6;
    short s8;
    short sA;
    char padc[0x18];
    int unk24;
};
typedef PaneItemDef Lookup;

struct B_0010873c {
    B_0010873c();
    virtual void v0();
    virtual void v1();
    char pad4[0x50];
};

/* Lobby gauge: two layouts (gaugelay.lay and its highlight variant), their pages and items, and the owned
   parts pane. The layout is mirrored by LobbyGauge in hst/lobby_gauge.h. */
struct C_0022cd38 : B_0010873c {
    PANE_LIST(Obj *, pages, 3);
    PANE_LIST(Item *, items, 19);
    PANE_LIST(Obj *, pages2, 3);
    PANE_LIST(Item *, items2, 9);
    PANE_LIST(int, saved4, 9);          /* copies of item halfword 4 of items2 */
    PANE_LIST(int, saved8, 9);          /* halfword 8 */
    PANE_LIST(int, saved6, 9);          /* halfword 6 */
    PANE_LIST(int, savedA, 9);          /* halfword 0xa */
    PartsPane *gauge;
    int unk170;
    B_0010873c pane;
    int pad1c8[3];
    float unk1d4;
    char pad1d8[0xd];
    unsigned char unk1e5;
    char pad1e6[0x22];
    unsigned char unk208;
    char pad209[3];
    int handle;

    C_0022cd38();
    virtual void v2();
};

extern float DAT_00398354;
extern char *PTR_00398a10[];
extern Lookup DAT_00398a60[];
extern char *PTR_00398b44[];
extern Lookup DAT_00398b74[];

extern "C" {
void *FUN_00000bcc(unsigned int n);
PartsPane *FUN_0022c5a0(void *p);
void FUN_00109a44(B_0010873c *m, char *path, int f);
void FUN_00108e6c(float t, B_0010873c *m);
Obj *FUN_00109304(B_0010873c *m, char *name, int f);
Item *FUN_00108124(Obj *page, char *name);
void FUN_0022d848(C_0022cd38 *self, int n);
}

/* Builds the gauge: loads both layouts, their pages and items (remembering each item's halfwords and setting its colour), creates the parts pane. */
C_0022cd38::C_0022cd38() : gauge(0), unk170(0), handle(-1)
{
    PartsPane *g = (PartsPane *)FUN_00000bcc(0xa4); /* sizeof(PartsPane) */
    if (g != 0)
        g = FUN_0022c5a0(g);
    gauge = g;
    FUN_00109a44(this, "data/menu/lobby/lobbyinpane/gaugelay.lay", 0);
    FUN_00108e6c(DAT_00398354 + 10.0f, this);
    FUN_00109a44(&pane, "data/menu/lobby/lobbyinpane/gaugelay_HL.lay", 0);
    FUN_00108e6c(DAT_00398354 + 10.0f, &pane);
    for (int i = 0; i < 3; i++) {
        Obj *o = FUN_00109304(this, PTR_00398a10[i], 0);
        this->pages[i] = o;
    }
    for (int i = 0; i < 19; i++) {
        Lookup *l = &DAT_00398a60[i];
        int layer = l->layer;
        Item *it = FUN_00108124(this->pages[layer], l->name);
        this->items[i] = it;
        if (it != 0)
            l->value = it->unk24;
    }
    for (int i = 0; i < 3; i++) {
        Obj *o = FUN_00109304(&pane, PTR_00398b44[i], 0);
        this->pages2[i] = o;
        this->pages2[i]->Show(1);
    }
    for (int i = 0; i < 9; i++) {
        Lookup *l = &DAT_00398b74[i];
        int layer = l->layer;
        Item *it = FUN_00108124(this->pages2[layer], l->name);
        this->items2[i] = it;
        l->value = it->unk24;
        this->saved4[i] = this->items2[i]->s4;
        this->saved8[i] = this->items2[i]->s8;
        this->saved6[i] = this->items2[i]->s6;
        this->savedA[i] = this->items2[i]->sA;
        this->items2[i]->color = 0x80ffffff;
    }
    unk1d4 = 95.0f;
    unk1e5 = 0;
    unk208 = 1;
    FUN_0022d848(this, 2);
    v1();
}
