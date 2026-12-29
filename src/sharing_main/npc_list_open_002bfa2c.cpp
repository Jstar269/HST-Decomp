/* HSTMATCH module=hstp_trans_main.prx start=0x002bfa2c end=0x002c0090 symbol=FUN_002bfa2c lang=c++ helpers=FUN_002c0090@0x002c0090-0x002c00bc */
/* Reconstruction by an AI agent: port of npc_list_open_002affdc.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the layout is the second base of NpcList, passed by reference; exact match verified; names and types await human review. */
#include "hst/npc_list.h"

struct NpcListText {
    char pad00[0xd8];
    int unkd8;            /* 0xd8 */
    int unkdc;            /* 0xdc */
    char pade0[0x114 - 0xe0];
    unsigned char unk114; /* 0x114 */
    void SetPages(int page, int count) { unkd8 = page; unkdc = count; }
};

struct Sprite {
    char pad00[4];
    short left;           /* 0x04 */
    short top;            /* 0x06 */
    short right;          /* 0x08 */
    short bottom;         /* 0x0a */
    char pad0c[0x20 - 0xc];
    NpcListText *text;    /* 0x20 */
};

struct Layer {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void SetScissor(int, short, short, short, short);
    char pad04[0x30 - 4];
    NpcListMatrix matrix; /* 0x30 */
};

struct Lobby {
    char pad00[0xcc];
    int place;            /* 0xcc */
};

struct LobbyMenu;

enum { MODE_NPC = 2, MODE_LOBBY = 32, NPC_LIST_OPEN = 2 };

extern "C" {
extern float DAT_003ac028;
extern int DAT_003ac02c[];
extern void *DAT_003e1a08;
extern Lobby *DAT_003f344c;
extern LobbyMenu *DAT_003f3994;
extern int DAT_003f39a8;
extern char DAT_003eaad8[];
extern const char DAT_003ac058[], DAT_003ac064[], DAT_003ac06c[], DAT_003ac074[], DAT_003ac07c[], DAT_003ac08c[], DAT_003ac098[], DAT_003ac0a4[], DAT_003ac0b4[], DAT_003ac0bc[], DAT_003ac0c4[], DAT_003ac0d0[], DAT_003ac0dc[];
int FUN_0023a3c0(int, int, int *);
void FUN_002c2988(NpcList *, Spot *);
Layer *FUN_00109304(LayoutScreen &, const char *, int);
Sprite *FUN_00108124(Layer *, const char *);
int FUN_00014934(const char *, const char *);
int FUN_000143b0(char *, const char *, ...);
void FUN_002c0154(NpcList *, int);
void FUN_002266bc(NpcListIcon *, Sprite *);
int FUN_00243478(LobbyMenu *);
NpcListLayout *FUN_0008f170(void *);
NpcListLayout *FUN_001dbee0(Lobby *);
void FUN_00108e6c(NpcListLayout *, float);
void FUN_001090f4(NpcListLayout *, int);
float FUN_001c2274(char *);
static void FUN_002c0090(...) {}
}

/* Opens the list, on the card of `spot` when one is given, otherwise on the list of the place the player is in. */
extern "C" void FUN_002bfa2c(NpcList *self, Spot *spot)
{
    self->kind = 0;
    self->unk168 = 0;
    self->closing = 0;
    self->unk169 = 0;
    self->unk38a = 0;
    self->unk400 = 0;
    self->unk408 = 0;
    self->unk390[0] = 0;
    self->unk390[1] = 0;
    self->unk390[4] = 0;
    self->unk390[5] = 0;
    self->unk390[2] = 0;
    self->unk390[3] = 0;
    self->level = -1;
    self->spot = spot;
    self->spotResult = 0;
    self->hasSpot = 0;
    self->unk418 = 0;
    if (self->spot != 0) {
        self->hasSpot = 1;
        if (self->spot->x != -1)
            self->spotResult = FUN_0023a3c0(self->spot->x, self->spot->y, 0);
    }
    FUN_002c2988(self, self->spot);
    self->unk400 = 0;
    self->unk404 = 0;
    NpcListText *key = FUN_00108124(FUN_00109304(*self, DAT_003ac058, 0), DAT_003ac064)->text;
    self->keyText = key;
    key->unkd8 = 0;
    key->unk114 = 1;
    if (self->hasSpot != 0) {
        self->unk400 = 1;
        self->kind = DAT_003ac02c[self->spot->lobby - 1];
        unsigned size = self->rows[self->kind].Size();
        int lines = size / 2;
        if (size & 1)
            lines++;
        for (int i = 0; i < self->rows[self->kind].Size(); i++) {
            if (FUN_00014934(self->rows[self->kind][i].id.c, self->spot->id) == 0) {
                int top = i / 2 - 1;
                if (top < 0) {
                    top = 0;
                } else if (top + 2 >= lines) {
                    top--;
                    if (top < 0)
                        top = 0;
                }
                self->scroll[self->kind] = top;
                FUN_002c0154(self, i - self->scroll[self->kind] * 2);
                FUN_002c0090(DAT_003ac06c, self->spot->id);
                FUN_002c0090(DAT_003ac074, i);
                FUN_002c0090(DAT_003ac07c, self->scroll[self->kind]);
                FUN_002c0090(DAT_003ac08c, self->cursor[self->kind]);
                char card[8];
                char icon[64];
                FUN_000143b0(card, DAT_003ac098, self->cursor[self->kind] + 1);
                FUN_000143b0(icon, DAT_003ac0a4, self->cursor[self->kind] + 1);
                FUN_002266bc(&self->icon, FUN_00108124(FUN_00109304(*self, card, 0), icon));
                break;
            }
        }
    } else {
        if (DAT_003f344c != 0)
            self->kind = DAT_003ac02c[DAT_003f344c->place];
        else if (DAT_003f3994 != 0)
            self->kind = DAT_003ac02c[FUN_00243478(DAT_003f3994)];
        FUN_002c0154(self, self->cursor[self->kind]);
    }
    self->state = NPC_LIST_OPEN;
    self->unk389 = 0;
    NpcListText *bar = FUN_00108124(FUN_00109304(*self, DAT_003ac0b4, 0), DAT_003ac0bc)->text;
    bar->SetPages((int)(0.5f + (float)self->total[self->kind] / 2.0f), 3);
    int left = FUN_00108124(FUN_00109304(*self, DAT_003ac0c4, 0), DAT_003ac0d0)->left;
    int top = FUN_00108124(FUN_00109304(*self, DAT_003ac0c4, 0), DAT_003ac0d0)->top;
    int right = FUN_00108124(FUN_00109304(*self, DAT_003ac0c4, 0), DAT_003ac0d0)->right;
    int bottom = FUN_00108124(FUN_00109304(*self, DAT_003ac0c4, 0), DAT_003ac0d0)->bottom;
    for (int i = 1; i <= NPC_CARDS; i++) {
        char card[8];
        FUN_000143b0(card, DAT_003ac098, i);
        self->card[i - 1] = FUN_00109304(*self, card, 0)->matrix;
        Layer *layer = FUN_00109304(*self, card, 0);
        layer->SetScissor(0, left, top, right, bottom);
    }
    self->cardCount = 6;
    self->unk388 = 1;
    if (DAT_003e1a08 != 0)
        self->parent = FUN_0008f170(DAT_003e1a08);
    else if (DAT_003f344c != 0)
        self->parent = FUN_001dbee0(DAT_003f344c);
    if (self->parent != 0) {
        switch (DAT_003f39a8) {
        case MODE_NPC:
        case MODE_LOBBY:
            FUN_00108e6c(self->parent, DAT_003ac028);
            FUN_001090f4(self->parent, -1);
            break;
        default:
            FUN_00108e6c(self->parent, 100000.0f);
            FUN_001090f4(self->parent, -1);
            break;
        }
    }
    self->volume = FUN_001c2274(DAT_003eaad8);
    FUN_002c0090(DAT_003ac0dc, self->volume);
}
