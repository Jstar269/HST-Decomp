/* HSTMATCH module=hstp_trans_main.prx start=0x0019cf54 end=0x0019cf60 symbol=FUN_0019cf54 lang=c99 */
/* Clone of src/eboot/FUN_00190744.c (hstclone.py tag x23) corrected by an AI agent (Codex, gpt-6.3-astra): read the Status field at 0xad; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Status {
    char pad00[0x8];
    int unk08;
    char pad0c[0xa1];
    u8 unkad;
} Status;

typedef struct StatusOwner {
    char pad00[0x3c];
    Status *object;
} StatusOwner;

u8 FUN_0019cf54(StatusOwner *self)
{
  return self->object->unkad;
}
