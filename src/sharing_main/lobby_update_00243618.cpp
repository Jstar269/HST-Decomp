/* HSTMATCH module=hstp_trans_main.prx start=0x00243618 end=0x00243d48 symbol=FUN_00243618 lang=c++ rodata=0x002da264 */
/* Reconstruction by an AI agent: port of lobby_update_00233518.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/challenge_lobby.h"
#include "hst/pad_state.h"

/* The challenge menu, seen through the fields and virtual calls used here. */
struct LobbyMenu {
    virtual void s0();
    virtual void Open();                /* slot 1 */
    virtual void Update();              /* slot 2 */
    char pad04[0x1dc - 4];
    int mode;                           /* 0x1dc */
    int selected;                       /* 0x1e0 */
    int level;                          /* 0x1e4 */
    unsigned char locked;               /* 0x1e8 */
};

struct LobbyTrack {
    char pad00[0x78];
    float alpha;                        /* 0x78 */
};

struct LobbyHelper8 {
    virtual void s0();
    virtual void s1();
    virtual void Update();              /* slot 2 */
    char pad04[0x60 - 4];
    int current;                        /* 0x60 */
    LobbyTrack *track;                  /* 0x64 */
    bool Done() const { return current < 0 || track->alpha <= 0.0f; }
};

/* Help line at the bottom of the screen. */
struct HelpLine {
    virtual void s0();
    virtual void s1();
    virtual void Update();              /* slot 2 */
};

extern "C" void FUN_00108e6c(void *, float);

/* Hole picker over the menu. */
struct HolePicker {
    char pad000[0x3c];
    char layout[0x168 - 0x3c];          /* 0x3c */
    void SetDepth(float depth) { FUN_00108e6c(layout, depth); }
    unsigned char cancelled;            /* 0x168 */
    unsigned char chosen;               /* 0x169 */
    unsigned char hole;                 /* 0x16a one-based */
    unsigned char level;                /* 0x16b one-based */
};

struct Shared {
    char pad000[0x138];
    int page;                           /* 0x138 */
    unsigned char hasPages;             /* 0x13c */
};

struct SystemBlock {
    char pad00[0x80];
    char slots[1];                      /* 0x80 */
};

struct Peer;

extern "C" {
extern int DAT_0039bf2c;
extern char DAT_0039c7a0[];
extern float DAT_0039c79c;
extern PadState *DAT_003751d4;
extern int DAT_003e1a08;
extern SystemBlock *DAT_003ea8e8;
extern int DAT_003ea8ec;
extern char DAT_003eaad8[];
extern int DAT_003f3458;
extern HolePicker *DAT_003f4918;
HelpLine *FUN_0008f170(int);
void FUN_00108f54(int, int);
void FUN_0011988c(HelpLine *, const char *text, int force);
int FUN_001204dc(int);
void FUN_001bfc3c(void *, int);
Peer *FUN_001e7d7c(int);
const char *FUN_0020d1e0(int bank, int group, int index);
void FUN_0022f7ac(LobbyHelper4 *, unsigned char);
void FUN_0023c434(int index, int enable);
int FUN_0023c4c8(int index);
Shared *FUN_0023ce60(void);
void FUN_0024312c(ChallengeLobby *, int state);
void FUN_00242184(LobbyMenu *, int show_all);
void FUN_002422f0(LobbyMenu *, int mode);
void FUN_00242658(LobbyMenu *, int selected);
unsigned char FUN_00280524(void *);
int FUN_002b0bec(Peer *);
void FUN_002b1770(Peer *);
void FUN_002bf5d0(int, int);
void FUN_002bf730(int keep);
}

static inline void SelectHole(LobbyMenu *menu, int hole)
{
    menu->selected = hole;
    switch (menu->mode) {
    case 0:
        break;
    case 1:
        FUN_00242658(menu, menu->selected);
        break;
    }
}

/* The two states of the menu. As constant objects they are not merged into one range test, as in retail. */
static const int LOBBY_MENU_A = 4;
static const int LOBBY_MENU_B = 5;

/* Per-frame step of the challenge lobby: runs the help line, the hole picker and the current state's input. */
extern "C" void FUN_00243618(ChallengeLobby *lobby)
{
    if (DAT_003f3458 != 0 && FUN_001e7d7c(DAT_003f3458) != 0 && FUN_002b0bec(FUN_001e7d7c(DAT_003f3458)) != 0) {
        FUN_00242184(lobby->menu, 1);
        if (DAT_003e1a08 != 0 && FUN_0008f170(DAT_003e1a08) != 0)
            FUN_0011988c(FUN_0008f170(DAT_003e1a08), DAT_0039c7a0, 0);
        return;
    }
    if (DAT_0039bf2c >= 0 && DAT_0039bf2c != 9) {
        FUN_0024312c(lobby, 2);
        return;
    }
    if (lobby->unk12 != 0) {
        if (DAT_003e1a08 != 0)
            FUN_0008f170(DAT_003e1a08);
        if (DAT_003f4918->cancelled) {
            FUN_001bfc3c(DAT_003eaad8, 4);
            FUN_002bf730(0);
            lobby->unk12 = 0;
        } else if (DAT_003f4918->chosen) {
            unsigned char hole = DAT_003f4918->hole;
            unsigned char level = DAT_003f4918->level;
            FUN_002bf730(0);
            lobby->unk12 = 0;
            int l = level - 1;
            LobbyMenu *menu = lobby->menu;
            SelectHole(menu, hole - 1);
            menu->level = l;
            FUN_0024312c(lobby, 6);
        }
        return;
    }
    if (DAT_003e1a08 != 0 && FUN_0008f170(DAT_003e1a08) != 0) {
        int state = lobby->state;
        if (state == LOBBY_MENU_A || state == LOBBY_MENU_B)
            FUN_0011988c(FUN_0008f170(DAT_003e1a08), FUN_0020d1e0(18, 4, state - 4), 0);
        FUN_0008f170(DAT_003e1a08)->Update();
    }
    switch (lobby->state) {
    case 6:
    case 7:
        return;
    case 0:
        if (FUN_001204dc(DAT_003ea8ec) != 0) {
            FUN_00108f54(DAT_003ea8ec, 1);
            lobby->state = 7;
        }
        return;
    case 1:
        FUN_0024312c(lobby, 2);
        return;
    case 2:
        if (DAT_003e1a08 != 0 && FUN_0008f170(DAT_003e1a08) != 0)
            FUN_0011988c(FUN_0008f170(DAT_003e1a08), DAT_0039c7a0, 0);
        lobby->unk8->Update();
        if (lobby->unk8->Done()) {
            if (FUN_0023c4c8(7) != 0)
                FUN_0023c434(7, 0);
            FUN_0024312c(lobby, 4);
            lobby->menu->Open();
            FUN_0022f7ac(lobby->unk4, lobby->unk10);
        }
        return;
    case 3:
        if (DAT_003e1a08 != 0 && FUN_0008f170(DAT_003e1a08) != 0)
            FUN_0011988c(FUN_0008f170(DAT_003e1a08), DAT_0039c7a0, 0);
        lobby->unk8->Update();
        if (lobby->unk8->Done()) {
            FUN_002b1770(FUN_001e7d7c(DAT_003f3458));
            FUN_0024312c(lobby, 4);
            lobby->menu->Open();
        }
        return;
    case 4:
    case 5:
        if (DAT_003751d4->byte8b.st2 == 0) {
            switch (lobby->state) {
            case 4:
                FUN_001bfc3c(DAT_003eaad8, 4);
                FUN_0024312c(lobby, 9);
                break;
            case 5:
                FUN_001bfc3c(DAT_003eaad8, 4);
                FUN_0024312c(lobby, 4);
                break;
            }
        } else if (DAT_003751d4->byte8b.st1 == 0) {
            switch (lobby->state) {
            case 4:
                FUN_001bfc3c(DAT_003eaad8, 3);
                FUN_0024312c(lobby, 5);
                break;
            case 5:
                FUN_001bfc3c(DAT_003eaad8, 3);
                FUN_0024312c(lobby, 6);
                break;
            }
        } else if (DAT_003751d4->byte8b.st0 == 0) {
            if (FUN_00280524(DAT_003ea8e8->slots) == 0) {
                FUN_001bfc3c(DAT_003eaad8, 3);
                FUN_0024312c(lobby, 8);
            }
        } else if (DAT_003751d4->byte8b.st3 == 0) {
            if (lobby->state == 4 && lobby->unk11 != 0 && ((lobby->menu->locked != 0) ^ 1) && lobby->unk12 == 0) {
                lobby->unk12 = 1;
                FUN_002bf5d0(DAT_003f3458, 0);
                DAT_003f4918->SetDepth(10.0f + (3000.0f + DAT_0039c79c));
                FUN_001bfc3c(DAT_003eaad8, 2);
            }
        } else if (DAT_003751d4->byte88.st0 == 0) {
            Shared *shared = FUN_0023ce60();
            if (shared->hasPages != 0) {
                switch (shared->page) {
                case 0:
                    shared->page = 1;
                    break;
                case 1:
                    shared->page = 0;
                    break;
                }
                FUN_002422f0(lobby->menu, lobby->menu->mode);
                FUN_001bfc3c(DAT_003eaad8, 2);
            }
        }
        break;
    }
    lobby->menu->Update();
    if (!(lobby->state == LOBBY_MENU_A || lobby->state == LOBBY_MENU_B))
        FUN_00242184(lobby->menu, 1);
    else
        FUN_00242184(lobby->menu, 0);
}
