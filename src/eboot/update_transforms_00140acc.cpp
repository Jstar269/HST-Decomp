/* HSTMATCH module=EBOOT.BIN start=0x00140acc end=0x00140d58 symbol=FUN_00140acc lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the entries are a list with a size function, which is read again on each pass, and the tables are uploaded in plain loops; exact match verified; names and types await human review. */

#include "hst/types.h"

#include "hst/xform_host.h"

extern "C" {
extern void *DAT_003313c4;
extern void *DAT_003386cc;
extern void *DAT_00338714;

void FUN_0005c780(void *, void *);
void FUN_0005c854(void *, int, void *, void *);
void FUN_0005c900(void *, u32);
void FUN_0005c954(void *, u32, void *);
void FUN_0005c998(void *, u32, void *);
void FUN_0005ce18(void *, float, float, float, float);
void FUN_0005ce2c(void *, float, float, float);
}

#pragma opt_strength_reduction off

/* Pulls transform data from the three global sources into the owner, then uploads its entry table. */
extern "C" void FUN_00140acc(XformHost *self)
{
    FUN_0005c780(DAT_003313c4, self->unkdf0);
    FUN_0005c854(DAT_003313c4, 0, self->unke00, self->unke10);
    FUN_0005c854(DAT_003313c4, 1, self->unke20, self->unke30);

    self->unke50[0] = self->unke00[0];
    self->unke50[1] = self->unke00[1];
    self->unke50[2] = self->unke00[2];
    self->unke50[3] = self->unke00[3];
    self->unke70[0] = self->unke20[0];
    self->unke70[1] = self->unke20[1];
    self->unke70[2] = self->unke20[2];
    self->unke70[3] = self->unke20[3];
    self->unkea0[0] = self->unke00[0];
    self->unkea0[1] = self->unke00[1];
    self->unkea0[2] = self->unke00[2];
    self->unkea0[3] = self->unke00[3];
    self->unkec0[0] = self->unke20[0];
    self->unkec0[1] = self->unke20[1];
    self->unkec0[2] = self->unke20[2];
    self->unkec0[3] = self->unke20[3];

    if (DAT_003386cc != 0) {
        FUN_0005c780(DAT_003386cc, self->unke40);
        FUN_0005c854(DAT_003386cc, 0, self->unke50, self->unke60);
        FUN_0005c854(DAT_003386cc, 1, self->unke70, self->unke80);
    }

    if (DAT_00338714 != 0) {
        FUN_0005c780(DAT_00338714, self->unke90);
        FUN_0005c854(DAT_00338714, 0, self->unkea0, self->unkeb0);
        FUN_0005c854(DAT_00338714, 1, self->unkec0, self->unked0);
    }

    FUN_0005c900(DAT_003313c4, self->entries.size());
    for (u32 i = 0; i < self->entries.size(); i++) {
        FUN_0005c954(DAT_003313c4, i, self->entries[i].unk00);
        FUN_0005c998(DAT_003313c4, i, self->entries[i].unk10);
    }

    if (DAT_00338714 != 0) {
        FUN_0005c900(DAT_00338714, self->entries.size());
        for (u32 i = 0; i < self->entries.size(); i++) {
            FUN_0005c954(DAT_00338714, i, self->entries[i].unk00);
            FUN_0005c998(DAT_00338714, i, self->entries[i].unk10);
        }
    }

    FUN_0005ce18(DAT_003313c4, self->unk12e0[0], self->unk12e0[1], self->unk12e0[2], self->unk12e0[3]);
    FUN_0005ce2c(DAT_003313c4, self->unk12f0[0], self->unk12f0[1], self->unk12f0[2]);
}
