/* HSTMATCH module=EBOOT.BIN start=0x0001dd58 end=0x0001dfa0 symbol=FUN_0001dd58 lang=c99 */
/* Clone of src/sharing_main/init_channels_0001d9a4.c (hstclone.py tag ag56e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): typed the pad block and its button states; made the cleared part a member; exact match verified; names and types await human review. */
#include "hst/pad_state.h"

/* The whole pad block; its start is a PadState (include/hst/pad_state.h). */
typedef struct {
    char head[12];
    struct {
        char unk0c[0x84 - 12];
        unsigned mask;           /* 0x84 */
        PadBits bits[6];         /* 0x88 */
        char tail[0xc0 - 0x8e];
    } body;                      /* 0x0c */
} PadBlock;

/* Clears the block behind its head, sets every button state to 2 (-2 as a signed field) and the mask to all 16 bits. */
void FUN_0001dd58(PadBlock *self)
{
    char *p = (char *)&self->body;
    int size = sizeof(*self) - (p - (char *)self);
    for (int i = 0; i < size; i++)
        *p++ = 0;

    PadBits *bits = self->body.bits;
    bits[0].st0 = 2; bits[0].st1 = 2; bits[0].st2 = 2; bits[0].st3 = 2;
    bits[1].st0 = 2; bits[1].st1 = 2; bits[1].st2 = 2; bits[1].st3 = 2;
    bits[2].st2 = 2; bits[2].st3 = 2; bits[2].st0 = 2; bits[2].st1 = 2;
    bits[3].st0 = 2; bits[3].st1 = 2; bits[3].st2 = 2; bits[3].st3 = 2;
    bits[4].st0 = 2; bits[4].st1 = 2; bits[4].st2 = 2; bits[4].st3 = 2;
    bits[5].st0 = 2; bits[5].st1 = 2; bits[5].st2 = 2; bits[5].st3 = 2;


    self->body.mask = 0xffff;
}
