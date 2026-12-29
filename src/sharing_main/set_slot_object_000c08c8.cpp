/* HSTMATCH module=hstp_trans_main.prx start=0x000c08c8 end=0x000c09d0 symbol=FUN_000c08c8 lang=c++ data=0x0037bd8c */
/* Clone of src/eboot/set_slot_object_000bd378.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); exact match verified; names and types await human review. Data: its string literals (2 strings, 0x37bd8c-0x385495) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/member_host.h"

extern "C" {
extern void FUN_000bd6f0(...);
extern void *FUN_00000bcc(unsigned);
extern char DAT_003b06b0;
}

/* Creates the per-member record for the current member, storing the two values given. */
extern "C" int FUN_000c08c8(MemberHost *self, int param_2, int param_3)
{
    if (self->cur < 0) {
        FUN_000bd6f0("CreateCHMasterObj() failed.\n");
        return 0;
    }
    OwnedObj *p = self->slots[self->cur];
    if (p) {
        delete p;
        self->slots[self->cur] = 0;
    }
    MemberObjRec *r = (MemberObjRec *)FUN_00000bcc(0x14);
    if (r) {
        r->vptr = &DAT_003b06b0;
        r->unk8 = 0;
        r->unk4 = 0;
        r->unkc = 0;
        r->unk10 = 0;
    }
    self->slots[self->cur] = (OwnedObj *)r;
    ((MemberObjRec *)self->slots[self->cur])->unkc = param_3;
    ((MemberObjRec *)self->slots[self->cur])->unk4 = param_2;
    FUN_000bd6f0("CreateCHMasterObj() success\n");
    return 1;
}
