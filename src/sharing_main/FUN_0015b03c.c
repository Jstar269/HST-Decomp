/* HSTMATCH module=hstp_trans_main.prx start=0x0015b03c end=0x0015b050 symbol=FUN_0015b03c lang=c99 */
/* Clone of src/eboot/FUN_0014f03c.c (hstclone.py tag x23): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the cursor moves by the size of the value read; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/stream_cursor.h"

/* Read one 32-bit word from the stream and advance the cursor. */
u32 FUN_0015b03c(StreamCursor *stream)
{
  u32 value;

  value = *(const u32 *)stream->pos;
  stream->pos += sizeof(value);
  return value;
}
