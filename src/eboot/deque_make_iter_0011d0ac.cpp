/* HSTMATCH module=EBOOT.BIN start=0x0011d0ac end=0x0011d190 symbol=FUN_0011d0ac lang=c++ */
/* Reconstruction by an AI agent from the disassembly (tool not recorded), after src/eboot/deque_make_iter_0011ed04.cpp; corrected by an AI agent (Claude Code, claude-opus-5-6): the map iterator starts at the first used slot and is moved on by the block number; exact match verified; names and types await human review. */
/* Probably an instance of a container template of CodeWarrior's C++ library; nothing in the game names it. */
#pragma inline_depth(8)
#include "hst/entry_deque.h"

/* Returns the iterator for the element at position pos. */
extern "C" DequeIterator FUN_0011d0ac(BlockDeque *self, unsigned int pos)
{
    pos += self->first;
    MapIterator block = Begin(&self->map);
    block += pos / EntriesPerBlock;
    Entry *entries = self->map.count == 0 ? 0 : *block;

    return DequeIterator(block, entries, pos % EntriesPerBlock);
}
