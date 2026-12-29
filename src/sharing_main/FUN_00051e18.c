/* HSTMATCH module=hstp_trans_main.prx start=0x00051e18 end=0x00051e30 symbol=FUN_00051e18 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent (Codex, gpt-6.3-astra): store and advance the word cursor; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Writer {
    char pad00[0x28];
    u32 *cursor;
} Writer;

void FUN_00051e18(Writer *self, u32 value)
{
  *self->cursor = value;
  self->cursor++;
}
