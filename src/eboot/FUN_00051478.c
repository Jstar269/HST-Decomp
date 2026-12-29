/* HSTMATCH module=EBOOT.BIN start=0x00051478 end=0x00051490 symbol=FUN_00051478 lang=c99 */
/* Clone of src/sharing_main/FUN_00051e18.c (hstclone.py tag c20r) corrected by an AI agent (Codex, gpt-6.3-astra): store and advance the word cursor; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Writer {
    char pad00[0x28];
    u32 *cursor;
} Writer;

void FUN_00051478(Writer *self, u32 value)
{
  *self->cursor = value;
  self->cursor++;
}
