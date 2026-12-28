/* HSTMATCH module=hstp_trans_main.prx start=0x0010eb80 end=0x0010ef94 symbol=FUN_0010eb80 lang=c++ */
/* Reconstruction by an AI agent: port of inplace_merge_00108dc0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: merges two sorted neighbouring ranges of object pointers (largest key first) in place, with a buffer when it is large enough. */
#pragma inline_depth(8)

struct Obj {
    char pad00[0x20];
    float key;                          /* 0x20 */
};

struct Greater {
    bool operator()(Obj *a, Obj *b) const { return a->key > b->key; }
};

struct CIt {
    Obj **p;
};

struct It {
    Obj **p;
    It() {}
    It(Obj **q) : p(q) {}
    Obj *&operator*() const { return *p; }
    It &operator++() { ++p; return *this; }
    It &operator+=(int n) { p += n; return *this; }
    bool operator==(const It &o) const { return p == o.p; }
    bool operator!=(const It &o) const { return !(*this == o); }
    operator CIt() const
    {
        CIt c;
        c.p = p;
        return c;
    }
};

struct TempBuffer {
    int capacity;                       /* 0x00 */
    int live;                           /* 0x04 */
    Obj **data;                         /* 0x08 */
};

inline void *operator new(unsigned, void *p) { return p; }

/* Writes to raw memory of a temporary buffer: assigns to the elements that live, constructs the others. */
struct BufferIt {
    Obj **p;
    TempBuffer *buffer;
    int operator-(const BufferIt &o) const { return p - o.p; }
    BufferIt operator*() const { return *this; }
    BufferIt &operator++() { ++p; return *this; }
    void operator=(Obj *const &value)
    {
        if (p - buffer->data < buffer->live) {
            *p = value;
        } else {
            new (p) Obj *(value);
            ++buffer->live;
        }
    }
};

extern "C" {
It FUN_0010fe18(BufferIt first1, BufferIt last1, It first2, It last2, It out, Greater comp);
It FUN_0010ff44(It first1, It last1, BufferIt first2, BufferIt last2, It out, Greater comp);
It FUN_0010fa68(It first, It last, Obj *const *value, Greater comp);
It FUN_0010faf0(It first, It last, Obj *const *value, Greater comp);
It FUN_0010fb78(It first, It middle, It last, int len1, int len2, BufferIt buffer, BufferIt end);
void FUN_0010eb80(It first, It middle, It last, Greater comp, int len1, int len2, BufferIt buffer, BufferIt end);
}

static inline bool Less(Greater comp, It a, It b)
{
    Obj *x = *a;
    return comp(x, *b);
}
static inline int DistanceOf(CIt first, const It &last) { return last.p - first.p; }
static inline int Distance(const It &first, const It &last) { return DistanceOf(first, last); }
static inline void Advance(It &it, int n) { it += n; }
static inline void IterSwap(It a, It b)
{
    Obj *t = *a;
    *a = *b;
    *b = t;
}

static inline BufferIt Copy(It first, It last, BufferIt out)
{
    for (; first != last; ++first, ++out) {
        *out = *first;
    }
    return out;
}

extern "C" void FUN_0010eb80(It first, It middle, It last, Greater comp, int len1, int len2, BufferIt buffer, BufferIt end)
{
    if (first == middle || middle == last)
        return;
    if (len1 + len2 == 2) {
        if (Less(comp, middle, first))
            IterSwap(first, middle);
        return;
    }
    int size = end - buffer;
    if (len1 <= len2 && len1 <= size) {
        FUN_0010fe18(buffer, Copy(first, middle, buffer), middle, last, first, comp);
    } else if (len2 <= size) {
        FUN_0010ff44(first, middle, buffer, Copy(middle, last, buffer), last, comp);
    } else {
        It cut1, cut2;
        int len11, len22;
        if (len1 <= len2) {
            len22 = len2 / 2;
            cut2 = middle;
            Advance(cut2, len22);
            cut1 = FUN_0010fa68(first, middle, &*cut2, comp);
            len11 = Distance(first, cut1);
        } else {
            len11 = len1 / 2;
            cut1 = first;
            Advance(cut1, len11);
            cut2 = FUN_0010faf0(middle, last, &*cut1, comp);
            len22 = Distance(middle, cut2);
        }
        middle = FUN_0010fb78(cut1, middle, cut2, len1 - len11, len22, buffer, end);
        FUN_0010eb80(first, cut1, middle, comp, len11, len22, buffer, end);
        FUN_0010eb80(middle, cut2, last, comp, len1 - len11, len2 - len22, buffer, end);
    }
}
