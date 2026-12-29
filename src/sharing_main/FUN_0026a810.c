/* HSTMATCH module=hstp_trans_main.prx start=0x0026a810 end=0x0026a820 symbol=FUN_0026a810 lang=c99 */
/* Clone of src/eboot/FUN_0025a360.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the queue map comes from its shared header; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/block_deque.h"

/* True while the map holds no entry. */
bool FUN_0026a810(BlockMap *self)
{
  return self->count == 0;
}
