/* HSTMATCH module=hstp_trans_main.prx start=0x0022a868 end=0x0022a89c symbol=FUN_0022a868 lang=c99 */
/* Clone of src/eboot/FUN_0021b2f4.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is passed on to the draw function; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0022a868 {
    char pad00[0x5c];
    u8 unk5c;                 /* 0x5c */
    char pad5d[0x8c - 0x5d];
    int unk8c;                /* 0x8c tick count */
};

extern void FUN_00108aec(struct Unk_0022a868 *self);

/* Draws the object while the tick count is positive and the flag at 0x5c is clear. */
void FUN_0022a868(struct Unk_0022a868 *self)
{
  if (self->unk8c > 0 && !self->unk5c) {
    FUN_00108aec(self);
  }
}
