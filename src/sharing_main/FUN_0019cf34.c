/* HSTMATCH module=hstp_trans_main.prx start=0x0019cf34 end=0x0019cf48 symbol=FUN_0019cf34 lang=c99 */
/* Clone of src/eboot/FUN_00190724.c (hstclone.py tag x23) corrected by an AI agent (Codex, gpt-6.3-astra): read the Status field at 0x8; exact match verified; names and types await human review. */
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

bool FUN_0019cf34(StatusOwner *self)
{
  return self->object->unk08 == 0;
}
