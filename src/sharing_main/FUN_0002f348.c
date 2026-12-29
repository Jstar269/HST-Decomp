/* HSTMATCH module=hstp_trans_main.prx start=0x0002f348 end=0x0002f354 symbol=FUN_0002f348 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1gs) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the reader and the slots of its block are types of hst/block_reader.h, and the slot's address is returned as such; exact match verified; names and types await human review. */
#include "hst/block_reader.h"

BlockSlot *FUN_0002f348(BlockReader *self)
{
  return &self->block->slot[14];
}
