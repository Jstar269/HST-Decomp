/* HSTMATCH module=EBOOT.BIN start=0x002affdc end=0x002b0640 symbol=FUN_002affdc lang=c++ helpers=FUN_002b0640@0x002b0640-0x002b066c */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the layout is the second base of NpcList, passed by reference; exact match verified; names and types await human review. */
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
extern float DAT_00302e20;
extern int DAT_00302e24[];
extern void *DAT_003386c8;
extern Lobby *DAT_0034a114;
extern LobbyMenu *DAT_0034a664;
extern int DAT_0034a678;
extern char DAT_0034179c[];
extern const char DAT_00302e50[], DAT_00302e5c[], DAT_00302e64[], DAT_00302e6c[], DAT_00302e74[], DAT_00302e84[], DAT_00302e90[], DAT_00302e9c[], DAT_00302eac[], DAT_00302eb4[], DAT_00302ebc[], DAT_00302ec8[], DAT_00302ed4[];
int FUN_0022abdc(int, int, int *);
void FUN_002b2ec8(NpcList *, Spot *);
Layer *FUN_001039d8(LayoutScreen &, const char *, int);
Sprite *FUN_001026b8(Layer *, const char *);
int FUN_00014934(const char *, const char *);
int FUN_000143b0(char *, const char *, ...);
void FUN_002b0704(NpcList *, int);
void FUN_00217614(NpcListIcon *, Sprite *);
int FUN_00233378(LobbyMenu *);
NpcListLayout *FUN_0008d994(void *);
NpcListLayout *FUN_001cd804(Lobby *);
void FUN_00103540(NpcListLayout *, float);
void FUN_001037c8(NpcListLayout *, int);
float FUN_001b4130(char *);
static void FUN_002b0640(...) {}
}

/* Opens the list, on the card of `spot` when one is given, otherwise on the list of the place the player is in. */
extern "C" void FUN_002affdc(NpcList *self, Spot *spot)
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
            self->spotResult = FUN_0022abdc(self->spot->x, self->spot->y, 0);
    }
    FUN_002b2ec8(self, self->spot);
    self->unk400 = 0;
    self->unk404 = 0;
    NpcListText *key = FUN_001026b8(FUN_001039d8(*self, DAT_00302e50, 0), DAT_00302e5c)->text;
    self->keyText = key;
    key->unkd8 = 0;
    key->unk114 = 1;
    if (self->hasSpot != 0) {
        self->unk400 = 1;
        self->kind = DAT_00302e24[self->spot->lobby - 1];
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
                FUN_002b0704(self, i - self->scroll[self->kind] * 2);
                FUN_002b0640(DAT_00302e64, self->spot->id);
                FUN_002b0640(DAT_00302e6c, i);
                FUN_002b0640(DAT_00302e74, self->scroll[self->kind]);
                FUN_002b0640(DAT_00302e84, self->cursor[self->kind]);
                char card[8];
                char icon[64];
                FUN_000143b0(card, DAT_00302e90, self->cursor[self->kind] + 1);
                FUN_000143b0(icon, DAT_00302e9c, self->cursor[self->kind] + 1);
                FUN_00217614(&self->icon, FUN_001026b8(FUN_001039d8(*self, card, 0), icon));
                break;
            }
        }
    } else {
        if (DAT_0034a114 != 0)
            self->kind = DAT_00302e24[DAT_0034a114->place];
        else if (DAT_0034a664 != 0)
            self->kind = DAT_00302e24[FUN_00233378(DAT_0034a664)];
        FUN_002b0704(self, self->cursor[self->kind]);
    }
    self->state = NPC_LIST_OPEN;
    self->unk389 = 0;
    NpcListText *bar = FUN_001026b8(FUN_001039d8(*self, DAT_00302eac, 0), DAT_00302eb4)->text;
    bar->SetPages((int)(0.5f + (float)self->total[self->kind] / 2.0f), 3);
    int left = FUN_001026b8(FUN_001039d8(*self, DAT_00302ebc, 0), DAT_00302ec8)->left;
    int top = FUN_001026b8(FUN_001039d8(*self, DAT_00302ebc, 0), DAT_00302ec8)->top;
    int right = FUN_001026b8(FUN_001039d8(*self, DAT_00302ebc, 0), DAT_00302ec8)->right;
    int bottom = FUN_001026b8(FUN_001039d8(*self, DAT_00302ebc, 0), DAT_00302ec8)->bottom;
    for (int i = 1; i <= NPC_CARDS; i++) {
        char card[8];
        FUN_000143b0(card, DAT_00302e90, i);
        self->card[i - 1] = FUN_001039d8(*self, card, 0)->matrix;
        Layer *layer = FUN_001039d8(*self, card, 0);
        layer->SetScissor(0, left, top, right, bottom);
    }
    self->cardCount = 6;
    self->unk388 = 1;
    if (DAT_003386c8 != 0)
        self->parent = FUN_0008d994(DAT_003386c8);
    else if (DAT_0034a114 != 0)
        self->parent = FUN_001cd804(DAT_0034a114);
    if (self->parent != 0) {
        switch (DAT_0034a678) {
        case MODE_NPC:
        case MODE_LOBBY:
            FUN_00103540(self->parent, DAT_00302e20);
            FUN_001037c8(self->parent, -1);
            break;
        default:
            FUN_00103540(self->parent, 100000.0f);
            FUN_001037c8(self->parent, -1);
            break;
        }
    }
    self->volume = FUN_001b4130(DAT_0034179c);
    FUN_002b0640(DAT_00302ed4, self->volume);
}
