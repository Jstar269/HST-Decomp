/* HSTMATCH module=hstp_trans_main.prx start=0x0024312c end=0x00243478 symbol=FUN_0024312c lang=c++ rodata=0x002da240 */
/* Clone of src/eboot/menu_state_0023302c.cpp (hstclone.py tag c23fbop): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the slot flag is set through the typed record, and state 5 leaves the switch like the others; exact match verified; names and types await human review. */
#include "hst/challenge_lobby.h"
#include "hst/game_record.h"

/* The challenge menu, seen through the fields and virtual calls used here. */
struct LobbyMenu {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    char pad[0x1da - 4];
    unsigned char unk1da;
    char pad1db;
    int mode;
    int selected;
    int unk1e4;
};

extern "C" {
extern int DAT_0039bf2c;
extern int DAT_0039bf28;
extern int DAT_0039c798;
extern GameRecord *DAT_003ea8e8;
extern void *DAT_003ea8ec;
extern int DAT_003f3458;
extern char DAT_003f39a8[];
extern char DAT_003eaad8[];
char *FUN_0020d1e0(int a, int b, int c);
void FUN_000143b0(char *buf, char *a, char *b, char *c);
void FUN_0011e940(void *a, int b, char *s, int c, int d);
int FUN_0023c5e0(int n);
int FUN_0023c648(void);
void FUN_00243484(ChallengeLobby *s, int a, int b);
void FUN_00230590(LobbyHelper8 *a, int b);
void FUN_001bfc3c(void *p, int n);
void FUN_00242658(LobbyMenu *m, int n);
void FUN_002424e0(LobbyMenu *m);
void FUN_002422f0(LobbyMenu *m, int n);
void FUN_0022f7ac(LobbyHelper4 *a, unsigned char b);
void FUN_002306d0(LobbyHelper8 *a);
void FUN_0023bf2c(int a, int b);
int FUN_00243478(void);
void FUN_00244258(void *p, int n);
void FUN_001e7d30(int n);
void FUN_00242184(LobbyMenu *m, int n);
void FUN_0024312c(ChallengeLobby *s, int n);
}

/* Enters lobby state n and runs that state's entry action. */
extern "C" void FUN_0024312c(ChallengeLobby *lobby, int n)
{
    lobby->state = n;
    switch (n) {
    case 4:
        FUN_002422f0(lobby->menu, 0);
        if (FUN_0023c648())
            lobby->unk11 = 1;
        else
            lobby->unk11 = 0;
        {
            LobbyMenu *m = lobby->menu;
            m->unk1da = lobby->unk11;
            FUN_002422f0(m, m->mode);
        }
        lobby->unk12 = 0;
        break;
    case 5:
        FUN_002422f0(lobby->menu, 1);
        break;
    case 6:
    case 7: {
        unsigned slot = lobby->menu->selected;
        DAT_003ea8e8->slots.slot_flags[slot] |= SLOT_FLAG_BIT7;
        FUN_0023bf2c(lobby->menu->selected, lobby->menu->unk1e4);
        break;
    }
    case 0: {
        int idx = lobby->menu->selected;
        char *text_a = FUN_0020d1e0(0x11, 0x11, 0);
        char *text_b = FUN_0020d1e0(6, 0, idx + 1);
        char *text_c = FUN_0020d1e0(6, idx + 1, DAT_003ea8e8->slots.unkab24 + 1);
        char buf[512];
        FUN_000143b0(buf, text_a, text_b, text_c);
        FUN_0011e940(DAT_003ea8ec, 2, buf, 0, 0);
        bool ok = FUN_0023c5e0(7) != 0 && !FUN_0023c5e0(8);
        if (ok)
            FUN_00243484(lobby, 0xf0, 0x88);
        else
            FUN_00243484(lobby, DAT_0039c798, 0x88);
        break;
    }
    case 2: {
        int requested = DAT_0039bf2c;
        if (requested >= 0) {
            FUN_00230590(lobby->unk8, requested);
            LobbyMenu *m = lobby->menu;
            if (m->selected != requested - 1)
                FUN_001bfc3c(DAT_003eaad8, 1);
            m->selected = requested - 1;
            switch (m->mode) {
            case 0:
                break;
            case 1:
                FUN_00242658(m, m->selected);
                break;
            }
            DAT_0039bf28 = requested - 1;
            DAT_0039bf2c = -1;
            FUN_002424e0(lobby->menu);
            FUN_002422f0(lobby->menu, 0);
            lobby->menu->m1();
            lobby->menu->m2();
            DAT_0039bf28 = requested - 1;
        } else {
            FUN_0024312c(lobby, 4);
            lobby->menu->m1();
            FUN_0022f7ac(lobby->unk4, lobby->unk10);
        }
        break;
    }
    case 3:
        FUN_002306d0(lobby->unk8);
        break;
    case 8:
        DAT_0039bf28 = FUN_00243478();
        if (DAT_003f3458 != 0)
            FUN_001e7d30(DAT_003f3458);
        else
            FUN_00244258(DAT_003f39a8, 0x47);
        break;
    }
    if (lobby->state != 4 && lobby->state != 5)
        FUN_00242184(lobby->menu, 1);
}
