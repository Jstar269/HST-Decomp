/* HSTMATCH module=hstp_trans_main.prx start=0x000ec00c end=0x000ec120 symbol=FUN_000ec00c lang=c99 */
/* Clone of src/eboot/vec4_append_000e7010.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/seg_ring.h"

/* If an entry is pending, appends (a, b) to the ring and advances head (wrapping) and the total; then re-arms pending from unk24. */
void FUN_000ec00c(SegRingA *self, Float4 a, Float4 b)
{
    if (self->pending != 0) {
        Float4Seg p;
        p.a = a;
        p.b = b;
        int i = self->head;
        self->head = i + 1;
        Float4Seg *dst = &self->entries[i];
        *dst = p;
        self->head = self->head % self->capacity;
        self->total = self->total + 1;
    }
    self->pending = self->unk24;
}
