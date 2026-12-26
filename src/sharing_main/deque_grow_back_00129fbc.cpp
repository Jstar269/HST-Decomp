/* HSTMATCH module=hstp_trans_main.prx start=0x00129fbc end=0x0012a480 symbol=FUN_00129fbc lang=c++ */
/* Reconstruction by an AI agent: port of src/eboot/deque_grow_back_0011ede8.cpp from the other module (addresses by hstclone.py, abort declared by an AI agent); exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Reworked from the grow-back draft. The map holds a trailing sentinel after the data blocks.
   Like cdeque push-back and reserve, this container unit inlines nested iterator operations. */
#pragma inline_depth(8)
#include "hst/block_deque.h"
#include "hst/vec_reserve.h"

extern "C" {
void FUN_0000d530(void); /* abort */
int FUN_0000f3e8(void *stream, const char *format, ...);
extern char DAT_002d1718[]; /* "Memory allocation failure" */
}

namespace {
typedef void *Block;
enum { ElementsPerBlock = 42, BlockBytes = 504 };
// The insert caller passes an empty range tag after the three iterator copies.
struct RangeTag {};
struct MapIterator {
    typedef RangeTag Category;
    Block *ptr;
    Block *beg;
    Block *first;
    Block *end;
    MapIterator() {}  // The out-of-line copy constructor fills all four members.
    MapIterator(BlockMap *c, unsigned i);
    MapIterator(const MapIterator &o) : ptr(o.ptr), beg(o.beg), first(o.first), end(o.end) {}
    MapIterator &operator+=(int n)
    {
        int cap = end - beg;
        n += ptr - beg;
        if (n < 0)
            n += cap;
        else if (n >= cap)
            n -= cap;
        ptr = beg + n;
        return *this;
    }
    MapIterator &operator-=(int n) { return *this += -n; }
    MapIterator operator-(int n) const { return MapIterator(*this) -= n; }
};

static inline unsigned Capacity(const BlockMap &map)
{
    return map.capacity == 0 ? 0 : map.capacity - 1;
}

static inline MapIterator Begin(BlockMap *map) { return MapIterator(map, map->head); }

static inline MapIterator End(BlockMap *map)
{
    unsigned capacity = map->capacity;
    unsigned index = capacity ? (static_cast<unsigned>(map->head) + map->count) % capacity : 0;
    return MapIterator(map, index);
}

static inline Block &Back(BlockMap &map)
{
    return map.blocks[(static_cast<unsigned>(map.head) + map.count - 1) % map.capacity];
}

inline MapIterator::MapIterator(BlockMap *c, unsigned i)
    : ptr(c->blocks + i), beg(c->blocks), first(c->blocks + c->head), end(c->blocks + c->capacity) {}
template <class T> inline const T &max(const T &a, const T &b) { return a < b ? b : a; }
struct BlockAllocator {
    Block allocate()
    {
        Block p = FUN_00000bcc(BlockBytes);
        if (p == 0) {
            FUN_0000f3e8(FUN_0000fe3c()->err, DAT_002d1718);
            FUN_0000d530();
        }
        return p;
    }
};

extern "C" {
void FUN_00129140(BlockMap *self, const Block &x); /* push_back */
void FUN_00129384(BlockMap *self, unsigned n); /* reserve */
void FUN_00129090(BlockMap *self); /* clear */
BlockDeque *FUN_001285cc(BlockDeque *self, short flag); /* ~BlockDeque */
BlockAllocator *FUN_00123eb4(BlockAllocator *ret, BlockDeque *self); /* get_allocator */
BlockMap *FUN_00123e9c(BlockMap *self, BlockAllocator *a); /* BlockMap(alloc) */
BlockMap *FUN_00123d20(BlockMap *self, BlockDeque *owner, BlockMap *x); /* BlockMap(x) */
BlockMap *FUN_001235a0(BlockMap *self, short flag); /* ~BlockMap */
MapIterator *FUN_0012a508(MapIterator *dst, const MapIterator *src); /* MapIterator(const MapIterator &) */
void FUN_0012a480(BlockMap *self, MapIterator *pos, MapIterator *first, MapIterator *last, RangeTag); /* insert(pos, first, last) */
}

inline void ConstructMap(BlockDeque *tmp, BlockDeque *self)
{
    BlockAllocator allocator;
    BlockMap emptyMap;
    FUN_00123e9c(&emptyMap, FUN_00123eb4(&allocator, self));
    FUN_00123d20(&tmp->map, self, &emptyMap);
    FUN_001235a0(&emptyMap, -1);
}

static inline void InitDeque(BlockDeque *tmp, BlockDeque *self)
{
    ConstructMap(tmp, self);
    tmp->first = 0;
    tmp->length = 0;
}

static inline BlockMap *InitReplacementMap(BlockDeque *tmp, BlockDeque *self)
{
    InitDeque(tmp, self);
    return &tmp->map;
}

template <class Category>
static inline void CallInsert(BlockMap *t, const MapIterator &tbeg, const MapIterator &sbeg, const MapIterator &send)
{
    MapIterator position, first, last;
    FUN_0012a480(t, FUN_0012a508(&position, &tbeg), FUN_0012a508(&first, &sbeg),
                 FUN_0012a508(&last, &send), Category());
}

static inline unsigned MapSize(const BlockMap &map)
{
    return map.count;
}

template <class Cursor>
static inline void InsertBlocks(BlockMap *dst, const MapIterator &pos, const Cursor &first, const Cursor &last)
{
    CallInsert<typename Cursor::Category>(dst, pos, first, last);
}

inline void CopyBlocks(BlockMap *t, BlockMap *src)
{
    if (MapSize(*src) != 0) {
        MapIterator tbeg = Begin(t);
        MapIterator sbeg = Begin(src);
        MapIterator send = End(src) - 1;  // Exclude the trailing sentinel.
        InsertBlocks(t, tbeg, sbeg, send);
    }
}

static inline void SwapMaps(BlockMap &left, BlockMap &right)
{
    if (&left != &right) {
        int capacity = left.capacity;
        left.capacity = right.capacity;
        right.capacity = capacity;
        int count = left.count;
        left.count = right.count;
        right.count = count;
        int head = left.head;
        left.head = right.head;
        right.head = head;
        Block *blocks = left.blocks;
        left.blocks = right.blocks;
        right.blocks = blocks;
    }
}

} // namespace

extern "C" void FUN_00129fbc(BlockDeque *self, unsigned n)
{
    BlockDeque tmp;
    int blocks = n / ElementsPerBlock + (n % ElementsPerBlock != 0);
    // Reuse front blocks until the request is met or less than one block remains.
    for (; !(!blocks || static_cast<unsigned>(self->first) < ElementsPerBlock); --blocks) {
        Block b = self->map.blocks[self->map.head];
        --self->map.count;
        if (++self->map.head == self->map.capacity)
            self->map.head = 0;
        Back(self->map) = b;
        FUN_00129140(&self->map, Block());
        self->first -= ElementsPerBlock;
    }

    BlockAllocator allocator;
    const unsigned used = MapSize(self->map);
    const unsigned slots = self->map.capacity;
    const unsigned required = blocks + used;
    const unsigned available = slots == 0 ? 0 : slots - 1;
    if (required <= available) {
        if (blocks == 0)
            return;
        do {
            Block *p = &Back(self->map);
            *p = allocator.allocate();
            FUN_00129140(&self->map, Block());
        } while (--blocks != 0);
        return;
    }

    BlockMap *t = InitReplacementMap(&tmp, self);
    FUN_00129384(t, max(Capacity(self->map) << 1, blocks + self->map.count + 1u));
    FUN_00129140(t, Block());
    if (blocks != 0) {
        do {
            Block *p = &Back(*t);
            *p = allocator.allocate();
            FUN_00129140(t, Block());
        } while (--blocks != 0);
    }
    CopyBlocks(t, &self->map);
    SwapMaps(self->map, *t);
    FUN_00129090(t);
    FUN_001285cc(&tmp, -1);
}
