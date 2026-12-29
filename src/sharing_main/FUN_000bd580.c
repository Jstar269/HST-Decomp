/* HSTMATCH module=hstp_trans_main.prx start=0x000bd580 end=0x000bd5ec symbol=FUN_000bd580 lang=c99 */
/* Clone of src/eboot/FUN_000ba23c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v0) corrected by an AI agent: modeled the 64-byte matrix temporary and copied its fourth row field by field; readability pass; exact match verified; names and types await human review. */
#include "hst/player_slot.h"

extern PlayerTable *DAT_003e19f0;
extern void FUN_00056008(Mat4 *, int, void *);

/* Copies the translation row of the matrix built for the slot's player into *out. */
void FUN_000bd580(Float4 *out, SlotRef *ref)
{
    Mat4 matrix;
    PlayerExt *ext = DAT_003e19f0->players[ref->slot]->unk5bc;
    FUN_00056008(&matrix, ext->unk58, ref->unk1c);
    out->x = matrix.row[3].x;
    out->y = matrix.row[3].y;
    out->z = matrix.row[3].z;
    out->w = matrix.row[3].w;
}
