/* HSTMATCH module=EBOOT.BIN start=0x0022fcdc end=0x0022ff60 data=0x002f34ac rodata=0x002c9bfc symbol=FUN_0022fcdc lang=c++ */
/* Reconstruction by an AI agent (external matching lane); corrected by an AI agent (Codex, gpt-6.3-astra): type gameplay state, switch widget and index table; corrected by an AI agent (Claude Code, claude-opus-5-6): the four ids are a local array with its initialiser; the third argument of the target call is a parameter that the callee tests; exact match verified; names and types await human review. */
#include "hst/play_flow.h"

struct PlaySwitch {
    virtual void v0();
    virtual void v1(int);
};

/* Set up the requested gameplay state before recording the transition. */
extern "C" {
extern char DAT_0034179c[];
extern unsigned int DAT_0034a818;
extern unsigned int DAT_0034a81c;
extern unsigned int DAT_003415d4;
extern unsigned int DAT_003415ac;
extern void FUN_0022ff60(void);
extern void FUN_0022ffe4(void);
extern void FUN_0022d848(PlayStateEntry *self, int a);
extern unsigned int FUN_0015de34(PlayTarget *a, unsigned int b, int c);
extern void FUN_00103628(int a, int b);
extern void FUN_0022dd04(PlayStateEntry *self);
extern void FUN_0022d67c(PlayStateEntry *self);
extern void FUN_001b3e2c(char *a);
extern void FUN_001b2430(char *a);
extern void *FUN_00000bcc(unsigned int bytes);
extern void FUN_002914c0(void *mem, int a);
extern unsigned int FUN_0008d9ac(unsigned int a);
extern void FUN_00291158(unsigned int a, unsigned int b, unsigned int c);
extern void FUN_0022e64c(PlayStateEntry *self);
extern void FUN_001905b8(unsigned int a, int b);
extern unsigned int FUN_001fea10(int a, int b, int c);
extern void FUN_00114168(unsigned int a, int b, unsigned int c, int d, int e);

}

extern "C" void FUN_0022fcdc(PlayStateEntry *self, int state)
{
    void *mem;
    int index;
    unsigned int uVar2;

    if (state == self->state) {
        FUN_0022ff60();
    }
    else {
        FUN_0022ffe4();
        switch (state) {
        case 0:
            break;
        case 1:
            FUN_0022d848(self, 1);
            break;
        case 2:
            self->target->unk04 = 1;
            uVar2 = FUN_0015de34(self->target, self->unk254, 1);
            self->unk254 = uVar2;
            if (self->unk214 != 0) {
                FUN_00103628(self->unk214, 1);
            }
            break;
        case 3:
            FUN_0022dd04(self);
            break;
        case 4:
            FUN_0022d67c(self);
            break;
        case 5: {
            int sounds[4] = { 2, 3, 0, 1 };
            FUN_001b3e2c(DAT_0034179c);
            FUN_001b2430(DAT_0034179c);
            mem = FUN_00000bcc(0x48);
            if (mem != 0) {
                FUN_002914c0(mem, 1);
            }
            index = self->unk260;
            uVar2 = FUN_0008d9ac(sounds[self->indices[index]]);
            FUN_00291158(DAT_0034a818, uVar2, DAT_0034a81c);
            if (self->unk214 != 0) {
                FUN_00103628(self->unk214, 1);
            }
            break;
        }
        case 6:
            FUN_0022e64c(self);
            self->widget->v1(1);
            if (self->unk214 != 0) {
                FUN_00103628(self->unk214, 1);
            }
            FUN_001905b8(DAT_003415d4, 6);
            break;
        case 7:
            self->widget->v1(1);
            if (self->unk214 != 0) {
                FUN_00103628(self->unk214, 1);
            }
            FUN_001905b8(DAT_003415d4, 8);
            break;
        case 8:
            self->unkb8 = 1;
            uVar2 = FUN_001fea10(0x11, 0x14, 5);
            FUN_00114168(DAT_003415ac, 2, uVar2, 0, 0);
            self->widget->v1(1);
            if (self->unk214 != 0) {
                FUN_00103628(self->unk214, 1);
            }
            break;
        }
        self->state = state;
    }
}
