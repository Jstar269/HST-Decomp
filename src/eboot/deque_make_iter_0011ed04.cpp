/* HSTMATCH module=EBOOT.BIN start=0x0011ed04 end=0x0011ede8 symbol=FUN_0011ed04 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane p1, Claude Sonnet 5.6; after the MSL-style deque in src/eboot/deque_make_iter_00191840.cpp); exact match verified; names and types await human review. */
/* Probably an instance of a container template of CodeWarrior's C++ library; nothing in the game names it. */
#pragma inline_depth(8)
#include "hst/entry_deque.h"

/* Returns the iterator for the element at position pos. */
extern "C" DequeIterator FUN_0011ed04(BlockDeque *self, unsigned int pos)
{
    pos += self->first;
    MapIterator block = Begin(&self->map) + pos / EntriesPerBlock;
    Entry *entries = self->map.count == 0 ? 0 : *block;

    return DequeIterator(block, entries, pos % EntriesPerBlock);
}
