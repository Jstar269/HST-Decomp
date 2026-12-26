/* HSTMATCH module=EBOOT.BIN start=0x0011d0ac end=0x0011d190 symbol=FUN_0011d0ac lang=c++ */
/* Reconstruction by an AI agent from the disassembly, after src/eboot/deque_make_iter_0011ed04.cpp; MATCH-PENDING matching idiom: the position is read through a reference, which only changes a register; exact match verified; names and types await human review. */
/* Looks like a container or algorithm template; its origin is not proven. */
#pragma inline_depth(8)
#include "hst/entry_deque.h"

/* Returns the iterator for the element at position pos. */
extern "C" DequeIterator FUN_0011d0ac(BlockDeque *self, unsigned int pos)
{
    const unsigned int &at = pos += self->first;
    MapIterator block = Begin(&self->map) + at / EntriesPerBlock;
    Entry *entries = self->map.count == 0 ? 0 : *block;

    return DequeIterator(block, entries, at % EntriesPerBlock);
}
