/* HSTMATCH module=hstp_trans_main.prx start=0x0019d9a4 end=0x0019de04 symbol=FUN_0019d9a4 lang=c++ */
/* Reconstruction by an AI agent: port of src/eboot/deque_grow_back_0025ab40.cpp from the other module (addresses by hstclone.py, abort declared by an AI agent); exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Reworked from the 128-element grow-back draft and the related 42-element reconstruction. The map holds a trailing sentinel after the data blocks.
   Like cdeque push-back and reserve, this container unit inlines nested iterator operations. */
#pragma inline_depth(8)
#include "hst/block_deque.h"
#include "hst/vec_reserve.h"

extern "C" {
void FUN_0000d530(void); /* abort */
int FUN_0000f3e8(void *stream, const char *format, ...);
extern char DAT_002d2ca4[]; /* "Memory allocation failure" */
}

namespace {
typedef void *Block;
enum { ElementsPerBlock = 128, BlockBytes = 512 };
// The insert caller passes an empty range tag after the three iterator copies.
template <class Value>
struct CircularIterator {
    struct Category {};
    Value *ptr;
    Value *beg;
    Value *first;
    Value *end;
    CircularIterator() {}  // The out-of-line copy constructor fills all four members.
    CircularIterator(BlockMap *map, unsigned i)
        : ptr(map->blocks + i), beg(map->blocks), first(map->blocks + map->head), end(map->blocks + map->capacity) {}
    CircularIterator(const CircularIterator &o) : ptr(o.ptr), beg(o.beg), first(o.first), end(o.end) {}
    CircularIterator &operator+=(int n)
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
    CircularIterator &operator-=(int n) { return *this += -n; }
    CircularIterator operator-(int n) const { return CircularIterator(*this) -= n; }
};

typedef CircularIterator<Block> MapIterator;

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

template <class T> inline const T &max(const T &a, const T &b) { return a < b ? b : a; }
struct WordBlockAllocator {
    Block allocate()
    {
        Block p = FUN_00000bcc(BlockBytes);
        if (p == 0) {
            FUN_0000f3e8(FUN_0000fe3c()->err, DAT_002d2ca4);
            FUN_0000d530();
        }
        return p;
    }
};

extern "C" {
void FUN_0019ee00(BlockMap *self, const Block &x); /* push_back */
void FUN_0019f044(BlockMap *self, unsigned n); /* reserve */
void FUN_0019d760(BlockMap *self); /* clear */
void FUN_0019edb0(BlockMap *left, BlockMap *right); /* swap */
BlockDeque *FUN_0019d3b0(BlockDeque *self, short flag); /* ~BlockDeque */
WordBlockAllocator *FUN_0019e048(WordBlockAllocator *ret, BlockDeque *self); /* get_allocator */
BlockMap *FUN_0019e030(BlockMap *self, WordBlockAllocator *a); /* BlockMap(alloc) */
BlockMap *FUN_0019deb4(BlockMap *self, BlockDeque *owner, BlockMap *x); /* BlockMap(x) */
BlockMap *FUN_0019cc10(BlockMap *self, short flag); /* ~BlockMap */
MapIterator *FUN_0019de8c(MapIterator *dst, const MapIterator *src); /* MapIterator(const MapIterator &) */
void FUN_0019de04(BlockMap *self, MapIterator *pos, MapIterator *first, MapIterator *last, MapIterator::Category); /* insert(pos, first, last) */
}

inline void ConstructMap(BlockDeque *tmp, BlockDeque *self)
{
    WordBlockAllocator allocator;
    BlockMap emptyMap;
    FUN_0019e030(&emptyMap, FUN_0019e048(&allocator, self));
    FUN_0019deb4(&tmp->map, self, &emptyMap);
    FUN_0019cc10(&emptyMap, -1);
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
    FUN_0019de04(t, FUN_0019de8c(&position, &tbeg), FUN_0019de8c(&first, &sbeg),
                 FUN_0019de8c(&last, &send), Category());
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

} // namespace

extern "C" void FUN_0019d9a4(BlockDeque *self, unsigned n)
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
        FUN_0019ee00(&self->map, Block());
        self->first -= ElementsPerBlock;
    }

    WordBlockAllocator allocator;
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
            FUN_0019ee00(&self->map, Block());
        } while (--blocks != 0);
        return;
    }

    BlockMap *t = InitReplacementMap(&tmp, self);
    FUN_0019f044(t, max(Capacity(self->map) << 1, blocks + self->map.count + 1u));
    FUN_0019ee00(t, Block());
    if (blocks != 0) {
        do {
            Block *p = &Back(*t);
            *p = allocator.allocate();
            FUN_0019ee00(t, Block());
        } while (--blocks != 0);
    }
    CopyBlocks(t, &self->map);
    FUN_0019edb0(&self->map, t);
    FUN_0019d760(t);
    FUN_0019d3b0(&tmp, -1);
}
