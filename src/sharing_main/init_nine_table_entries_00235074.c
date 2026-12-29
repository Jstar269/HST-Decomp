/* HSTMATCH module=hstp_trans_main.prx start=0x00235074 end=0x002350e0 symbol=FUN_00235074 lang=c99 */
/* Clone of src/eboot/init_nine_table_entries_00225b00.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (external matching lane); exact match verified; names and types await human review. */
/* Derived from a generated candidate (tag: a1) */
#include "hst/mode_parts.h"

extern int DAT_003995dc[];
extern void FUN_000fbfa8(void *, int);
extern void FUN_002350ec(ModeObj *, int);

/* Apply table entry `index` to the +0x30 part and, when `notify` is set, show its text. */
void FUN_00235074(ModeObj *self, int index, int unused2, int unused3, int notify)
{
    FUN_000fbfa8(self->parts->part30, DAT_003995dc[index]);
    if (notify != 0) {
        FUN_002350ec(self, index);
    }
}
