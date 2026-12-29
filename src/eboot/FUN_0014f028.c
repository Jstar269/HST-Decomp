/* HSTMATCH module=EBOOT.BIN start=0x0014f028 end=0x0014f03c symbol=FUN_0014f028 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent (Claude Code, claude-opus-5-6): the cursor moves by the size of the value read; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/stream_cursor.h"

/* Read one 32-bit word from the stream and advance the cursor. */
u32 FUN_0014f028(StreamCursor *stream)
{
  u32 value;

  value = *(const u32 *)stream->pos;
  stream->pos += sizeof(value);
  return value;
}
