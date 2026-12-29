/* HSTMATCH module=hstp_trans_main.prx start=0x00207a48 end=0x00207a94 symbol=FUN_00207a48 lang=c99 */
/* Clone of src/eboot/copy_target_fields_001f9390.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag p128a) corrected by an AI agent: used an early null return and reloaded the owner pointer for the final helper call; readability pass; exact match verified; names and types await human review. */
#include "hst/target_holder.h"

extern void FUN_00228f68(void *, int);

/* Copies the four mirrored floats into the target record and runs the record's follow-up helper. */
void FUN_00207a48(TargetHolder *self)
{
    TargetRec *target = self->rec;
    if (target == 0) return;
    target->unk10 = self->unk570;
    target->unk14 = self->unk574;
    target->unk18 = self->unk578;
    target->unk1c = self->unk57c;
    FUN_00228f68(self->rec, 3);
}
