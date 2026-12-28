/* HSTMATCH module=hstp_trans_main.prx start=0x0010ef94 end=0x0010f378 symbol=FUN_0010ef94 lang=c++ */
/* Reconstruction by an AI agent (lane p6, Claude Sonnet 5.6) from the disassembly, starting from the draft of lane p3 (Claude Sonnet 5.6); exact match verified; names and types await human review. Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. MATCH-PENDING matching idiom: the middle iterator is built from first.p while the merge repeats first + half, and the buffer iterator steps through Advance() with an empty tag. */
/* The copying half of a sort that keeps equal elements in order: the objects of [first, last) by the float at +0x20, larger keys first, written
   into the temporary buffer at out. One and two objects directly, up to twenty by an insertion sort in place, more
   by sorting both halves in place with the buffer as scratch space and merging them into it. */
#pragma inline_depth(8)

struct Obj {
    char pad[0x20];
    float key;
};

struct Greater {
    bool operator()(Obj *a, Obj *b) const { return a->key > b->key; }
};

struct It {
    Obj **p;

    It() {}
    It(Obj **q) : p(q) {}
    Obj *&operator*() const { return *p; }
    Obj *&operator[](int n) const { return p[n]; }
    It &operator++() { ++p; return *this; }
    It &operator--() { --p; return *this; }
    It operator+(int n) const { return It(p + n); }
};
inline int operator-(const It &a, const It &b) { return a.p - b.p; }
inline bool operator==(const It &a, const It &b) { return a.p == b.p; }
inline bool operator!=(const It &a, const It &b) { return !(a == b); }

struct StepTag {};

template <class Iterator, class Distance>
inline void Advance(Iterator &i, Distance n, StepTag) { i += n; }

template <class Iterator, class Distance>
inline void Advance(Iterator &i, Distance n) { Advance(i, n, StepTag()); }

inline void Construct(Obj **p, Obj *const &x) { if (p != 0) *p = x; }

struct TempBuf {
    int len;
    int used;
    Obj **ptr;
};

/* Output iterator into the temporary buffer: assigns to an element that exists, constructs one behind them. */
struct BufIt {
    Obj **p;
    TempBuf *owner;

    BufIt() {}
    BufIt &operator=(Obj *const &x)
    {
        if (p - owner->ptr < owner->used) {
            *p = x;
        } else {
            Construct(p, x);
            ++owner->used;
        }
        return *this;
    }
    BufIt operator*() { return *this; }
    BufIt &operator++() { Advance(p, 1); return *this; }
};
static inline BufIt operator+(const BufIt &it, int n) { BufIt r = it; r.p += n; return r; }

extern "C" {
void FUN_0010d488(It first, It last, Greater comp);                                       /* insertion sort */
void FUN_0010d510(It first, It last, BufIt buffer, BufIt buffer_end, Greater comp);       /* sort in place */
BufIt FUN_0010f7e0(It first1, It last1, It first2, It last2, BufIt out, Greater comp);    /* merge */
}

static inline BufIt CopyTo(It first, It last, BufIt out)
{
    for (; first != last; ++first, ++out)
        *out = *first;
    return out;
}
static inline BufIt CopyReversed(It first, It last, BufIt out)
{
    for (; first != last; ++out)
        *out = *--last;
    return out;
}

extern "C" void FUN_0010ef94(It first, It last, BufIt out, Greater comp)
{
    const int count = last - first;
    if (count <= 0)
        return;
    if (count == 1) {
        *out = *first;
        return;
    }
    if (count == 2) {
        if (comp(last[-1], *first))
            CopyReversed(first, last, out);
        else
            CopyTo(first, last, out);
        return;
    }
    if (count <= 20) {
        FUN_0010d488(first, last, comp);
        CopyTo(first, last, out);
        return;
    }
    const int half = count - count / 2;
    const It middle = first.p + half;
    FUN_0010d510(first, middle, out, out + half, comp);
    FUN_0010d510(middle, last, out + half, out + count, comp);
    FUN_0010f7e0(first, first + half, first + half, first + count, out, comp);
}
