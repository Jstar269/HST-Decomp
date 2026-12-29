/* HSTMATCH module=hstp_trans_main.prx start=0x00044e2c end=0x00044ee4 symbol=FUN_00044e2c lang=c99 */
/* Reconstruction by an AI agent (external matching lane), corrected by an AI agent (Claude Code, claude-opus-5-6): a plain loop over the sixteen words of a table row; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the address of each word goes through a local of its own; words[i] and *words++ are 33 words off. */
#include "hst/types.h"

enum { ROW_WORDS = 16 };

/* The text surface; only the members that this function uses. */
typedef struct TextSurface {
    char pad00000[0x19074];
    void *unk19074;
    char pad19078[0x190b0 - 0x19078];
    int row;                            /* 0x190b0 */
} TextSurface;

extern u32 DAT_002cbdc8[][ROW_WORDS];
extern u32 *FUN_00051e04(void *);       /* the words to fill */

/* Copies row `row` of the table to the memory behind unk19074 and keeps the number. */
void FUN_00044e2c(TextSurface *self, int row)
{
    u32 *words = FUN_00051e04(self->unk19074);
    int i;

    for (i = 0; i < ROW_WORDS; i++) {
        u32 *word = words++;
        *word = DAT_002cbdc8[row][i];
    }
    self->row = row;
}
