/* HSTMATCH module=hstp_trans_main.prx start=0x0023fddc end=0x00240060 data=0x0039bd70 rodata=0x002da1bc symbol=FUN_0023fddc lang=c++ */
/* Clone of src/eboot/switch_state_0022fcdc.cpp (hstclone.py tag dsn8b): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type gameplay state, switch widget and index table; corrected by an AI agent (Claude Code, claude-opus-5-6): the four ids are a local array with its initialiser; the third argument of the target call is a parameter that the callee tests; exact match verified; names and types await human review. */
#include "hst/play_flow.h"

struct PlaySwitch {
    virtual void v0();
    virtual void v1(int);
};

/* Set up the requested gameplay state before recording the transition. */
extern "C" {
extern char DAT_003eaad8[];
extern unsigned int DAT_003f3b48;
extern unsigned int DAT_003f3b4c;
extern unsigned int DAT_003ea914;
extern unsigned int DAT_003ea8ec;
extern void FUN_00240060(void);
extern void FUN_002400e4(void);
extern void FUN_0023d948(PlayStateEntry *self, int a);
extern unsigned int FUN_0016a3c0(PlayTarget *a, unsigned int b, int c);
extern void FUN_00108f54(int a, int b);
extern void FUN_0023de04(PlayStateEntry *self);
extern void FUN_0023d77c(PlayStateEntry *self);
extern void FUN_001c20b8(char *a);
extern void FUN_001c04c4(char *a);
extern void *FUN_00000bcc(unsigned int bytes);
extern void FUN_002a2acc(void *mem, int a);
extern unsigned int FUN_0008f188(unsigned int a);
extern void FUN_002a2860(unsigned int a, unsigned int b, unsigned int c);
extern void FUN_0023e74c(PlayStateEntry *self);
extern void FUN_0019cdc8(unsigned int a, int b);
extern unsigned int FUN_0020d1e0(int a, int b, int c);
extern void FUN_0011e940(unsigned int a, int b, unsigned int c, int d, int e);

}

extern "C" void FUN_0023fddc(PlayStateEntry *self, int state)
{
    void *mem;
    int index;
    unsigned int uVar2;

    if (state == self->state) {
        FUN_00240060();
    }
    else {
        FUN_002400e4();
        switch (state) {
        case 0:
            break;
        case 1:
            FUN_0023d948(self, 1);
            break;
        case 2:
            self->target->unk04 = 1;
            uVar2 = FUN_0016a3c0(self->target, self->unk254, 1);
            self->unk254 = uVar2;
            if (self->unk214 != 0) {
                FUN_00108f54(self->unk214, 1);
            }
            break;
        case 3:
            FUN_0023de04(self);
            break;
        case 4:
            FUN_0023d77c(self);
            break;
        case 5: {
            int sounds[4] = { 2, 3, 0, 1 };
            FUN_001c20b8(DAT_003eaad8);
            FUN_001c04c4(DAT_003eaad8);
            mem = FUN_00000bcc(0x48);
            if (mem != 0) {
                FUN_002a2acc(mem, 1);
            }
            index = self->unk260;
            uVar2 = FUN_0008f188(sounds[self->indices[index]]);
            FUN_002a2860(DAT_003f3b48, uVar2, DAT_003f3b4c);
            if (self->unk214 != 0) {
                FUN_00108f54(self->unk214, 1);
            }
            break;
        }
        case 6:
            FUN_0023e74c(self);
            self->widget->v1(1);
            if (self->unk214 != 0) {
                FUN_00108f54(self->unk214, 1);
            }
            FUN_0019cdc8(DAT_003ea914, 6);
            break;
        case 7:
            self->widget->v1(1);
            if (self->unk214 != 0) {
                FUN_00108f54(self->unk214, 1);
            }
            FUN_0019cdc8(DAT_003ea914, 8);
            break;
        case 8:
            self->unkb8 = 1;
            uVar2 = FUN_0020d1e0(0x11, 0x14, 5);
            FUN_0011e940(DAT_003ea8ec, 2, uVar2, 0, 0);
            self->widget->v1(1);
            if (self->unk214 != 0) {
                FUN_00108f54(self->unk214, 1);
            }
            break;
        }
        self->state = state;
    }
}
