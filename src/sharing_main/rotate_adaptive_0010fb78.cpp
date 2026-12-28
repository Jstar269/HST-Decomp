/* HSTMATCH module=hstp_trans_main.prx start=0x0010fb78 end=0x0010fe18 symbol=FUN_0010fb78 lang=c++ */
/* Reconstruction by an AI agent: port of rotate_adaptive_00109db8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: swaps two neighbouring ranges of item pointers, through a buffer when the shorter one fits into it; returns the new middle. */
#pragma inline_depth(8)

struct Elem {
    char pad[0x20];
    float key;                /* 0x20 */
};

struct Buf {
    int cap;
    int size;                 /* 0x04 pointers constructed so far */
    Elem **data;              /* 0x08 */
};

/* Writes to the temporary buffer: assigns to the pointers that live, constructs the others. */
struct Out {
    Elem **pos;
    Buf *buf;
    Out &operator=(Elem *const &x)
    {
        if (pos - buf->data < buf->size) {
            *pos = x;
        } else {
            if (pos != 0)
                *pos = x;
            ++buf->size;
        }
        return *this;
    }
    Out operator*() { return *this; }
    Out &operator++() { ++pos; return *this; }
};
inline bool operator!=(const Out &a, const Out &b) { return a.pos != b.pos; }

struct It {
    Elem **p;
    It() {}
    It(Elem **q) : p(q) {}
    Elem **base() const { return p; }
    Elem *const &operator*() const { return *p; }
    Elem *&operator*() { return *p; }
    It &operator--() { --p; return *this; }
    It &operator++() { ++p; return *this; }
};
inline bool operator==(const It &a, const It &b) { return a.p == b.p; }
inline bool operator!=(const It &a, const It &b) { return !(a == b); }

struct Tag {};

extern "C" {
void *FUN_000111c0(void *, const void *, unsigned int);      /* memmove */
void FUN_00110120(It first, It middle, It last, Tag);        /* rotate */
}

inline Out Copy2(It first, It last, Out result)
{
    for (; first != last; ++first, ++result)
        *result = *first;
    return result;
}
inline Out Copy(const It &first, const It &last, const Out &result) { return Copy2(first, last, result); }

inline Elem **Move(Elem **first, Elem **last, Elem **result)
{
    int n = last - first;
    FUN_000111c0(result, first, n * sizeof(Elem *));
    return result + n;
}

inline Elem **MoveBack(Elem **first, Elem **last, Elem **result)
{
    int n = last - first;
    FUN_000111c0(result - n, first, n * sizeof(Elem *));
    return result - n;
}

inline It RestoreBack(Out first, Out last, It result)
{
    while (last != first) {
        --last.pos;
        --result;
        *result = *last.pos;
    }
    return result;
}

inline void Restore(Out first, const Out &last, It &result)
{
    for (; first != last; ++first, ++result)
        *result = *first.pos;
}

extern "C" It FUN_0010fb78(It first, It middle, It last, int len1, int len2, Out buffer, Out bufferEnd)
{
    int room = bufferEnd.pos - buffer.pos;
    if (len1 <= len2 && len1 <= room) {
        Out end = Copy(first, middle, buffer);
        Move(middle.base(), last.base(), first.base());
        return RestoreBack(buffer, end, last);
    }
    if (len2 <= room) {
        Out end = Copy(middle, last, buffer);
        MoveBack(first.base(), middle.base(), last.base());
        Restore(buffer, end, first);
        return first;
    }
    Tag tag;
    FUN_00110120(first, middle, last, tag);
    It result = first;
    result.p += len2;
    return result;
}
