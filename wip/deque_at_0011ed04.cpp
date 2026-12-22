/* HSTMATCH module=EBOOT.BIN start=0x0011ed04 end=0x0011ede8 symbol=FUN_0011ed04 lang=c++ */
#include "hst/tick_obj.h"

#pragma inline_depth(8)

struct TickMapIterator0011ed04 {
    TickEntry **slot;
    TickEntry **begin;
    TickEntry **head;
    TickEntry **end;

    TickMapIterator0011ed04(TickEntry **p, TickEntry **b, TickEntry **e, TickEntry **h)
        : slot(p), begin(b), head(h), end(e) {}

    TickMapIterator0011ed04(const TickMapIterator0011ed04 &other)
        : slot(other.slot), begin(other.begin), head(other.head), end(other.end) {}

    TickMapIterator0011ed04 &operator+=(int distance)
    {
        int capacity = end - begin;
        distance += slot - begin;
        if (distance < 0) {
            distance += capacity;
        } else if (distance >= capacity) {
            distance -= capacity;
        }
        slot = begin + distance;
        return *this;
    }

    TickMapIterator0011ed04 operator+(int distance) const
    {
        TickMapIterator0011ed04 copy(*this);
        return copy += distance;
    }
};

static inline TickMapIterator0011ed04 MapBegin(const TickQueue &queue)
{
    return TickMapIterator0011ed04(queue.blocks + queue.head, queue.blocks,
                                  queue.blocks + queue.capacity, queue.blocks + queue.head);
}

struct TickDequeIterator0011ed04 {
    TickMapIterator0011ed04 map;
    TickEntry *current;
    TickEntry *blockEnd;

    TickDequeIterator0011ed04(const TickMapIterator0011ed04 &it, TickEntry *block, unsigned offset)
        : map(it), current(block + offset), blockEnd(block + TICK_BLOCK_ELEMS) {}
};

extern "C" TickDequeIterator0011ed04 FUN_0011ed04(TickQueue *queue, unsigned position)
{
    TickMapIterator0011ed04 it = MapBegin(*queue) + (position += queue->first) / TICK_BLOCK_ELEMS;
    TickEntry *block = queue->count == 0 ? 0 : *it.slot;
    return TickDequeIterator0011ed04(it, block, position % TICK_BLOCK_ELEMS);
}

// Matches deque wrap, slot selection and the remainder computation.
// The multiply-high quotient is hoisted relative to the map head and capacity loads.
// Ruled out: separate position update, in-place map iterator addition, and cached map head.
// near miss from lane sol62-med-20261208 (unreviewed)
