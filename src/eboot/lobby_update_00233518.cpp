/* HSTMATCH module=EBOOT.BIN start=0x00233518 end=0x00233c48 symbol=FUN_00233518 lang=c++ rodata=0x002c9ca4 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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

extern "C" void FUN_00103540(void *, float);

/* Hole picker over the menu. */
struct HolePicker {
    char pad000[0x3c];
    char layout[0x168 - 0x3c];          /* 0x3c */
    void SetDepth(float depth) { FUN_00103540(layout, depth); }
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
extern int DAT_002f3668;
extern char DAT_002f3edc[];
extern float DAT_002f3ed8;
extern PadState *DAT_002cfc8c;
extern int DAT_003386c8;
extern SystemBlock *DAT_003415a8;
extern int DAT_003415ac;
extern char DAT_0034179c[];
extern int DAT_0034a120;
extern HolePicker *DAT_0034b5d8;
HelpLine *FUN_0008d994(int);
void FUN_00103628(int, int);
void FUN_00110a78(HelpLine *, const char *text, int force);
int FUN_001155c0(int);
void FUN_001b1c44(void *, int);
Peer *FUN_001d9cc4(int);
const char *FUN_001fea10(int bank, int group, int index);
void FUN_00220238(LobbyHelper4 *, unsigned char);
void FUN_0022c8d8(int index, int enable);
int FUN_0022c928(int index);
Shared *FUN_0022cd60(void);
void FUN_0023302c(ChallengeLobby *, int state);
void FUN_00232084(LobbyMenu *, int show_all);
void FUN_002321f0(LobbyMenu *, int mode);
void FUN_00232558(LobbyMenu *, int selected);
unsigned char FUN_0026f4e4(void *);
int FUN_002a17e0(Peer *);
void FUN_002a23d8(Peer *);
void FUN_002afb80(int, int);
void FUN_002afce0(int keep);
}

static inline void SelectHole(LobbyMenu *menu, int hole)
{
    menu->selected = hole;
    switch (menu->mode) {
    case 0:
        break;
    case 1:
        FUN_00232558(menu, menu->selected);
        break;
    }
}

/* The two states of the menu. As constant objects they are not merged into one range test, as in retail. */
static const int LOBBY_MENU_A = 4;
static const int LOBBY_MENU_B = 5;

/* Per-frame step of the challenge lobby: runs the help line, the hole picker and the current state's input. */
extern "C" void FUN_00233518(ChallengeLobby *lobby)
{
    if (DAT_0034a120 != 0 && FUN_001d9cc4(DAT_0034a120) != 0 && FUN_002a17e0(FUN_001d9cc4(DAT_0034a120)) != 0) {
        FUN_00232084(lobby->menu, 1);
        if (DAT_003386c8 != 0 && FUN_0008d994(DAT_003386c8) != 0)
            FUN_00110a78(FUN_0008d994(DAT_003386c8), DAT_002f3edc, 0);
        return;
    }
    if (DAT_002f3668 >= 0 && DAT_002f3668 != 9) {
        FUN_0023302c(lobby, 2);
        return;
    }
    if (lobby->unk12 != 0) {
        if (DAT_003386c8 != 0)
            FUN_0008d994(DAT_003386c8);
        if (DAT_0034b5d8->cancelled) {
            FUN_001b1c44(DAT_0034179c, 4);
            FUN_002afce0(0);
            lobby->unk12 = 0;
        } else if (DAT_0034b5d8->chosen) {
            unsigned char hole = DAT_0034b5d8->hole;
            unsigned char level = DAT_0034b5d8->level;
            FUN_002afce0(0);
            lobby->unk12 = 0;
            int l = level - 1;
            LobbyMenu *menu = lobby->menu;
            SelectHole(menu, hole - 1);
            menu->level = l;
            FUN_0023302c(lobby, 6);
        }
        return;
    }
    if (DAT_003386c8 != 0 && FUN_0008d994(DAT_003386c8) != 0) {
        int state = lobby->state;
        if (state == LOBBY_MENU_A || state == LOBBY_MENU_B)
            FUN_00110a78(FUN_0008d994(DAT_003386c8), FUN_001fea10(18, 4, state - 4), 0);
        FUN_0008d994(DAT_003386c8)->Update();
    }
    switch (lobby->state) {
    case 6:
    case 7:
        return;
    case 0:
        if (FUN_001155c0(DAT_003415ac) != 0) {
            FUN_00103628(DAT_003415ac, 1);
            lobby->state = 7;
        }
        return;
    case 1:
        FUN_0023302c(lobby, 2);
        return;
    case 2:
        if (DAT_003386c8 != 0 && FUN_0008d994(DAT_003386c8) != 0)
            FUN_00110a78(FUN_0008d994(DAT_003386c8), DAT_002f3edc, 0);
        lobby->unk8->Update();
        if (lobby->unk8->Done()) {
            if (FUN_0022c928(7) != 0)
                FUN_0022c8d8(7, 0);
            FUN_0023302c(lobby, 4);
            lobby->menu->Open();
            FUN_00220238(lobby->unk4, lobby->unk10);
        }
        return;
    case 3:
        if (DAT_003386c8 != 0 && FUN_0008d994(DAT_003386c8) != 0)
            FUN_00110a78(FUN_0008d994(DAT_003386c8), DAT_002f3edc, 0);
        lobby->unk8->Update();
        if (lobby->unk8->Done()) {
            FUN_002a23d8(FUN_001d9cc4(DAT_0034a120));
            FUN_0023302c(lobby, 4);
            lobby->menu->Open();
        }
        return;
    case 4:
    case 5:
        if (DAT_002cfc8c->byte8b.st2 == 0) {
            switch (lobby->state) {
            case 4:
                FUN_001b1c44(DAT_0034179c, 4);
                FUN_0023302c(lobby, 9);
                break;
            case 5:
                FUN_001b1c44(DAT_0034179c, 4);
                FUN_0023302c(lobby, 4);
                break;
            }
        } else if (DAT_002cfc8c->byte8b.st1 == 0) {
            switch (lobby->state) {
            case 4:
                FUN_001b1c44(DAT_0034179c, 3);
                FUN_0023302c(lobby, 5);
                break;
            case 5:
                FUN_001b1c44(DAT_0034179c, 3);
                FUN_0023302c(lobby, 6);
                break;
            }
        } else if (DAT_002cfc8c->byte8b.st0 == 0) {
            if (FUN_0026f4e4(DAT_003415a8->slots) == 0) {
                FUN_001b1c44(DAT_0034179c, 3);
                FUN_0023302c(lobby, 8);
            }
        } else if (DAT_002cfc8c->byte8b.st3 == 0) {
            if (lobby->state == 4 && lobby->unk11 != 0 && ((lobby->menu->locked != 0) ^ 1) && lobby->unk12 == 0) {
                lobby->unk12 = 1;
                FUN_002afb80(DAT_0034a120, 0);
                DAT_0034b5d8->SetDepth(10.0f + (3000.0f + DAT_002f3ed8));
                FUN_001b1c44(DAT_0034179c, 2);
            }
        } else if (DAT_002cfc8c->byte88.st0 == 0) {
            Shared *shared = FUN_0022cd60();
            if (shared->hasPages != 0) {
                switch (shared->page) {
                case 0:
                    shared->page = 1;
                    break;
                case 1:
                    shared->page = 0;
                    break;
                }
                FUN_002321f0(lobby->menu, lobby->menu->mode);
                FUN_001b1c44(DAT_0034179c, 2);
            }
        }
        break;
    }
    lobby->menu->Update();
    if (!(lobby->state == LOBBY_MENU_A || lobby->state == LOBBY_MENU_B))
        FUN_00232084(lobby->menu, 1);
    else
        FUN_00232084(lobby->menu, 0);
}
