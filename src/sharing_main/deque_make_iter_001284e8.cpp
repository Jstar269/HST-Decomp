/* HSTMATCH module=hstp_trans_main.prx start=0x001284e8 end=0x001285cc symbol=FUN_001284e8 lang=c++ */
/* Clone of src/eboot/deque_make_iter_0011d314.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly, after src/eboot/deque_make_iter_0011ed04.cpp; corrected by an AI agent (Claude Code, claude-opus-5-6): the map iterator starts at the first used slot and is moved on by the block number; exact match verified; names and types await human review. */
/* Probably an instance of a container template of CodeWarrior's C++ library; nothing in the game names it. */
#pragma inline_depth(8)
#include "hst/entry_deque.h"

/* Returns the iterator for the element at position pos. */
extern "C" DequeIterator FUN_001284e8(BlockDeque *self, unsigned int pos)
{
    pos += self->first;
    MapIterator block = Begin(&self->map);
    block += pos / EntriesPerBlock;
    Entry *entries = self->map.count == 0 ? 0 : *block;

    return DequeIterator(block, entries, pos % EntriesPerBlock);
}
