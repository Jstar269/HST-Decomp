/* HSTMATCH module=hstp_trans_main.prx start=0x0014c118 end=0x0014c3a4 symbol=FUN_0014c118 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the entries are a list with a size function, which is read again on each pass, and the tables are uploaded in plain loops; exact match verified; names and types await human review. */

#include "hst/types.h"

#include "hst/xform_host.h"

extern "C" {
extern void *DAT_003da704;
extern void *DAT_003e1a0c;
extern void *DAT_003e1a54;

void FUN_0005d408(void *, void *);
void FUN_0005d580(void *, int, void *, void *);
void FUN_0005d68c(void *, u32);
void FUN_0005d6e0(void *, u32, void *);
void FUN_0005d724(void *, u32, void *);
void FUN_0005dbe0(void *, float, float, float, float);
void FUN_0005dbf4(void *, float, float, float);
}

#pragma opt_strength_reduction off

/* Pulls transform data from the three global sources into the owner, then uploads its entry table. */
extern "C" void FUN_0014c118(XformHost *self)
{
    FUN_0005d408(DAT_003da704, self->unkdf0);
    FUN_0005d580(DAT_003da704, 0, self->unke00, self->unke10);
    FUN_0005d580(DAT_003da704, 1, self->unke20, self->unke30);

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

    if (DAT_003e1a0c != 0) {
        FUN_0005d408(DAT_003e1a0c, self->unke40);
        FUN_0005d580(DAT_003e1a0c, 0, self->unke50, self->unke60);
        FUN_0005d580(DAT_003e1a0c, 1, self->unke70, self->unke80);
    }

    if (DAT_003e1a54 != 0) {
        FUN_0005d408(DAT_003e1a54, self->unke90);
        FUN_0005d580(DAT_003e1a54, 0, self->unkea0, self->unkeb0);
        FUN_0005d580(DAT_003e1a54, 1, self->unkec0, self->unked0);
    }

    FUN_0005d68c(DAT_003da704, self->entries.size());
    for (u32 i = 0; i < self->entries.size(); i++) {
        FUN_0005d6e0(DAT_003da704, i, self->entries[i].unk00);
        FUN_0005d724(DAT_003da704, i, self->entries[i].unk10);
    }

    if (DAT_003e1a54 != 0) {
        FUN_0005d68c(DAT_003e1a54, self->entries.size());
        for (u32 i = 0; i < self->entries.size(); i++) {
            FUN_0005d6e0(DAT_003e1a54, i, self->entries[i].unk00);
            FUN_0005d724(DAT_003e1a54, i, self->entries[i].unk10);
        }
    }

    FUN_0005dbe0(DAT_003da704, self->unk12e0[0], self->unk12e0[1], self->unk12e0[2], self->unk12e0[3]);
    FUN_0005dbf4(DAT_003da704, self->unk12f0[0], self->unk12f0[1], self->unk12f0[2]);
}
