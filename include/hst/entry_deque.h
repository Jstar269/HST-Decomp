/* A deque of 12-byte elements over the block map of block_deque.h, and the iterators its functions return. C++ only. */
#ifndef HST_ENTRY_DEQUE_H
#define HST_ENTRY_DEQUE_H

#include "hst/block_deque.h"

/* A deque of 12-byte elements keeps them in 512-byte blocks of 42; the block pointers form a circular map.
   What the elements hold is not known. */
struct Entry {
    int unk00;
    int unk04;
    int unk08;
};

enum { EntriesPerBlock = 42 };

/* Position in the circular block map (the first four words of a BlockDequePos). */
struct MapIterator {
    void **ptr;              /* 0x00 current map slot */
    void **base;             /* 0x04 start of the map's storage */
    void **first;            /* 0x08 the map's first used slot */
    void **limit;            /* 0x0c end of the map's storage */
    MapIterator(void **position, BlockMap *map)
        : ptr(position), base(map->blocks), first(base + map->head), limit(base + map->capacity) {}
    MapIterator(const MapIterator &other)
        : ptr(other.ptr), base(other.base), first(other.first), limit(other.limit) {}

    /* Moves n slots, wrapping round the end of the storage. */
    MapIterator &operator+=(int n)
    {
        int capacity = limit - base;

        n += ptr - base;
        if (n < 0) {
            n += capacity;
        } else if (n >= capacity) {
            n -= capacity;
        }
        ptr = base + n;
        return *this;
    }
    MapIterator operator+(int n) const
    {
        MapIterator result(*this);
        return result += n;
    }
    Entry *operator*() const { return static_cast<Entry *>(*ptr); }
};

/* Position of the map's first used slot. */
inline MapIterator Begin(BlockMap *map) { return MapIterator(map->blocks + map->head, map); }

/* Position of one element: the block's place in the map and the element's place in the block. */
struct DequeIterator {
    MapIterator block;       /* 0x00 */
    Entry *current;          /* 0x10 */
    Entry *block_end;        /* 0x14 */
    DequeIterator(const MapIterator &it, Entry *entries, unsigned int offset)
        : block(it), current(entries + offset), block_end(entries + EntriesPerBlock) {}
};

#endif
