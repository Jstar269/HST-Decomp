/* HSTMATCH module=EBOOT.BIN start=0x001cb464 end=0x001cb5ec symbol=FUN_001cb464 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane p1, Claude Sonnet 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): the copy loop calls the function object it is given; exact match verified; names and types await human review. */

/* Empty objects the container library passes by value: allocator and category tags. */
struct Alloc {};
struct Tag {};
struct in_tag {};
struct fwd_tag : in_tag {};
struct bid_tag : fwd_tag {};
struct rnd_tag : bid_tag {};

/* A position, 16 bytes. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
} __attribute__((aligned(16)));

/* One entry of the game's list; its position comes first. */
struct Item {
    Vec4 position;
};

struct PointArrayBase;
struct ItemArrayBase;
struct Game;

extern "C" {
void FUN_000e8810(PointArrayBase *self, unsigned int count, const Vec4 *value, Tag);  /* append copies of value */
void FUN_000e8800(PointArrayBase *self, unsigned int count, Tag);                     /* drop from the end */
void FUN_0013c754(PointArrayBase *self, const Vec4 *first, const Vec4 *last, rnd_tag); /* append a range */
int FUN_001463f8(Game *game, int id, ItemArrayBase *found); /* collects the items listed under id */
}

extern Game *DAT_0033b574;

/* Pointer-like position in an array. */
template <class T> struct Iter {
    T *ptr;
    Iter(T *p) : ptr(p) {}
    T &operator*() const { return *ptr; }
    Iter &operator++() { ++ptr; return *this; }
};
template <class T> inline bool operator==(const Iter<T> &a, const Iter<T> &b) { return a.ptr == b.ptr; }
template <class T> inline bool operator!=(const Iter<T> &a, const Iter<T> &b) { return !(a == b); }

/* Storage of a growable array of positions; the destructor is the instance at 0x000e88e4. */
struct PointArrayBase {
    Vec4 *data;
    unsigned int size;
    unsigned int capacity;
    PointArrayBase() : data(0), size(0), capacity(0) {}
    PointArrayBase(Alloc) : data(0), size(0), capacity(0) {}
    ~PointArrayBase();
};

struct PointArray : PointArrayBase {
    PointArray() {}
    PointArray(const PointArray &other) : PointArrayBase(Alloc())
    {
        FUN_0013c754(this, other.data, other.data + other.size, rnd_tag());
    }
    Iter<Vec4> begin() { return Iter<Vec4>(data); }
    void append(unsigned int count, const Vec4 &value) { FUN_000e8810(this, count, &value, Tag()); }
    void erase_at_end(unsigned int count) { FUN_000e8800(this, count, Tag()); }
    void resize(unsigned int count)
    {
        if (size < count) {
            append(count - size, Vec4());
        } else if (count < size) {
            erase_at_end(size - count);
        }
    }
};

/* Storage of a growable array of item pointers; the destructor is the instance at 0x0013c970. */
struct ItemArrayBase {
    Item **data;
    unsigned int size;
    unsigned int capacity;
    ItemArrayBase() : data(0), size(0), capacity(0) {}
    ~ItemArrayBase();
};

struct ItemArray : ItemArrayBase {
    Iter<Item *> begin() { return Iter<Item *>(data); }
    Iter<Item *> end() { return Iter<Item *>(data + size); }
};

/* Gets the position of an item. */
struct ItemPosition {
    Vec4 operator()(Item * item) const { return item->position; }
};

/* Writes the position of each item of [first, last) to out. */
static inline void CopyPositions(Iter<Item *> first, Iter<Item *> last, Iter<Vec4> out, ItemPosition op)
{
    for (; first != last; ++first, ++out)
    {
        Vec4 position = op(*first);
        *out = position;
    }
}

/* Returns the positions of all items the game lists under the given id (empty if there are none). */
extern "C" PointArray FUN_001cb464(void *self, int id)
{
    PointArray positions;
    ItemArray found;

    if (FUN_001463f8(DAT_0033b574, id, &found)) {
        positions.resize(found.size);
        CopyPositions(found.begin(), found.end(), positions.begin(), ItemPosition());
    }
    return positions;
}
