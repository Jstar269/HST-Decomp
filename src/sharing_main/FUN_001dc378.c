/* HSTMATCH module=hstp_trans_main.prx start=0x001dc378 end=0x001dc384 symbol=FUN_001dc378 lang=c99 */
/* Clone of src/eboot/FUN_001cdc9c.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is a pointer, and the result is the address of a matrix in its object; exact match verified; names and types await human review. */
#include "hst/vec.h"

struct Part_001dc378 {
    char pad00[0x30];
    Float4x4 matrix;          /* 0x30 */
};

struct Unk_001dc378 {
    char pad00[0x70];
    struct Part_001dc378 *unk70; /* 0x70 */
};

Float4x4 *FUN_001dc378(struct Unk_001dc378 *self)
{
  return &self->unk70->matrix;
}
