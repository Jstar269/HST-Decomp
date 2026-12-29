/* HSTMATCH module=hstp_trans_main.prx start=0x001cf7dc end=0x001cf8c4 symbol=FUN_001cf7dc lang=c99 */
/* Clone of src/eboot/reset_state_001c15c8.c (hstclone.py tag u6fr1s) corrected by an AI agent (Codex, gpt-6.3-astra): reset the RecordTable and cleared both byte pairs with an indexed loop, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/record_table.h"

extern char DAT_003f39a8;
extern void FUN_001cf558(void);
extern void FUN_001e818c(void);
extern void FUN_0023ce78(void);
extern void FUN_002441f4(void *);

/* Return the object to its initial state. */
void FUN_001cf7dc(RecordTable *self)
{
    self->unk8438 = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    self->unk28 = 0;
    self->unk2c = 0;
    self->unk30 = 1;
    self->unk34 = 2;
    self->unk38 = 0;
    self->unk3c = 0;
    self->unk40 = 0;
    self->unk43 = 0;
    self->unkb0 = 0;
    self->unkb1 = -1;
    self->unkb2 = -1;
    self->unkb3 = 0;
    self->unkb4 = 0;
    self->unkc4 = 0;
    self->unkc5 = 0;
    self->unkc6 = 0;
    self->unkc7 = 0;
    self->unk410 = 0;
    FUN_001cf558();

    /* walk the two byte pairs, two bytes per pass */
    int i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            self->pair[i][j] = 0;
        }
    }

    self->unkbc = 1;
    self->unkbd = 0;
    self->unkc0 = -1;
    self->unk8430 = 0;

    FUN_002441f4(&DAT_003f39a8);
    FUN_001e818c();
    FUN_0023ce78();
}
