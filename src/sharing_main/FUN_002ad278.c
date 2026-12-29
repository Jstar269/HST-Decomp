/* HSTMATCH module=hstp_trans_main.prx start=0x002ad278 end=0x002ad284 symbol=FUN_002ad278 lang=c99 */
/* Clone of src/eboot/FUN_0022599c.c (hstclone.py tag u4r3s) corrected by an AI agent (Codex, gpt-6.3-astra): read the Detail field at 0x28; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Detail {
    char pad00[0x24];
    u8 unk24;
    char pad25[0x3];
    u32 unk28;
} Detail;

typedef struct DetailOwner {
    char pad00[0x3c];
    Detail *object;
} DetailOwner;

u32 FUN_002ad278(DetailOwner *self)
{
  return self->object->unk28;
}
