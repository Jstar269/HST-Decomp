/* HSTMATCH module=hstp_trans_main.prx start=0x001c482c end=0x001c4a70 symbol=FUN_001c482c lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/FUN_001b6b6c.cpp, its twin: addresses substituted by try/twins-20261026/port.py); corrected by an AI agent (Claude Code, claude-opus-5-6): the text of the EBOOT half with the types of hst/state_obj.h; exact match verified; names and types await human review. */
#include "hst/state_obj.h"

struct Obj144_001c482c {
    char pad00[0x144];
    int f144;
};
extern "C" {
extern StateCtx *DAT_003e1e84;
extern void *DAT_003e19f0;
extern char DAT_003eaad8[];
int FUN_00089f84(void *);
int FUN_000dfc24(StateCtx *);
int FUN_000e23f4(StateCtx *, int);
int FUN_000e2424(StateCtx *, int);
int FUN_000e2454(StateCtx *, int);
int FUN_000e2484(StateCtx *, int);
void FUN_001c6834(StateObj *, int, int);
void FUN_001c66d8(float, StateObj *);
void FUN_001c657c(float, StateObj *);
void FUN_001bfc3c(int, int);
void FUN_001c5f20(StateObj *);
}
/* Per-frame state update: picks an event from the context flags, then checks the context's queries for
   the current side and the other side (side ^ 1), and finishes with the common tail. */
extern "C" void FUN_001c482c(StateObj *self)
{
    if (DAT_003e1e84->unk84 != 0) {
        if (self->unk7b == 0)
            FUN_001c6834(self, 0x91, 0);
        FUN_001c66d8(0.5f, self);
    }
    else if (DAT_003e1e84->unk5f != 0) {
        FUN_001c6834(self, 0x93, 0);
        FUN_001c66d8(0.5f, self);
    }
    else if (DAT_003e1e84->unk5e != 0) {
        FUN_001c6834(self, 0x92, 0);
    }
    else if (DAT_003e1e84->unk5d != 0) {
        FUN_001c6834(self, 0x94, 0);
    }
    else if (FUN_000dfc24(DAT_003e1e84) != 0) {
        FUN_001c6834(self, 0x95, 0);
        FUN_001c66d8(0.5f, self);
    }
    else {
        if (FUN_000e23f4(DAT_003e1e84, -1) != 0 || FUN_000e2424(DAT_003e1e84, -1) != 0 ||
            FUN_000e2484(DAT_003e1e84, -1) != 0)
            FUN_001c657c(0.5f, self);
    }
    unsigned int side = ((Obj144_001c482c *)FUN_00089f84(DAT_003e19f0))->f144;
    unsigned int other = side ^ 1;
    if (FUN_000e23f4(DAT_003e1e84, side) != 0 || FUN_000e2424(DAT_003e1e84, side) != 0 ||
        FUN_000e2454(DAT_003e1e84, side) != 0) {
        FUN_001bfc3c((int)DAT_003eaad8, 0x43);
    }
    else {
        if (FUN_000e23f4(DAT_003e1e84, other) != 0 || FUN_000e2424(DAT_003e1e84, other) != 0 ||
            FUN_000e2454(DAT_003e1e84, other) != 0) {
            if (self->unk90 != 0)
                FUN_001bfc3c((int)DAT_003eaad8, 0x4b);
        }
    }
    FUN_001c5f20(self);
}
