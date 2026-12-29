/* HSTMATCH module=EBOOT.BIN start=0x00159ee0 end=0x00159ef4 symbol=FUN_00159ee0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent (Claude Code, claude-opus-5-6): the cursor moves by the size of the value read; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/stream_cursor.h"

/* Read one signed 16-bit value and advance the cursor past it. */
int FUN_00159ee0(StreamCursor *cursor)
{
  short value;

  value = *(const short *)cursor->pos;
  cursor->pos += sizeof(value);
  return (int)value;
}
