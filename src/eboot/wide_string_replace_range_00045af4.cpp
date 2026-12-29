/* HSTMATCH module=EBOOT.BIN start=0x00045af4 end=0x00045ffc symbol=FUN_00045af4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); corrected by an AI agent (Claude Code, claude-opus-5-6): the string class and its helpers are in one shared header; exact match verified; names and types await human review. */
/* Probably an instance of a container template of CodeWarrior's C++ library; nothing in the game names it. */
#include "hst/wide_string.h"

extern "C" {
extern const char DAT_002d01c4[]; /* "basic_string: out_of_range" */
extern const char DAT_002d01e0[]; /* "basic_string: length_error" */
extern const Char DAT_002d01bc;   /* the terminator of a new block */
extern const Char DAT_002d01be;   /* the terminator of a text changed in place */
Char *FUN_00046300(Char *, const Char *, unsigned); /* copy between ranges that may overlap */
void FUN_000463e4(WideString *, const Char *, const Char *, int);
}

inline const unsigned &Min(const unsigned &a, const unsigned &b) { return b < a ? b : a; }

static inline void Assign(Char &to, const Char &from) { to = from; }

static inline Char *CopyChars(Char *to, const Char *from, unsigned n)
{
    Char *r = to;
    for (unsigned i = 0; i < n; ++i)
        Assign(*to++, *from++);
    return r;
}

static inline unsigned RoundUp(unsigned n) { return (n + 7) & ~7u; }

struct Tag {};

template <class CharT, class Allocator>
inline BasicString<CharT, Allocator> &BasicString<CharT, Allocator>::Assign(const CharT *first, const CharT *last)
{
    FUN_000463e4(this, first, last, 0);
    return *this;
}

/* Puts the characters [first, last) in place of n characters at pos. The new text goes into a larger block when it does not
   fit; a source range inside the part that moves is copied away first. */
extern "C" WideString *FUN_00045af4(WideString *self, unsigned pos, unsigned n, Char *first, Char *last, Tag)
{
    unsigned size;
    unsigned capacity;
    Char *data;
    bool isLong = self->IsLong();
    if (!isLong) {
        data = self->ShortData();
        size = self->GetRep().s.length;
        capacity = WideString::SHORT_CAPACITY;
    } else {
        data = self->LongData();
        size = self->LongLength();
        capacity = self->GetRep().l.capacity;
    }
    if (pos > size)
        LibFail(DAT_002d01c4);
    unsigned removed = Min(n, size - pos);
    unsigned added = last - first;
    if (added > MAX_LENGTH || size - removed > MAX_LENGTH - added)
        LibFail(DAT_002d01e0);
    unsigned newSize = size - removed + added;
    unsigned tail = size - (pos + removed);
    if (newSize >= capacity) {
        unsigned newCapacity = RoundUp(capacity);
        while (newCapacity < newSize + 1)
            newCapacity = RoundUp(newCapacity * 2);
        Char *block = Allocate(newCapacity);
        if (pos != 0)
            CopyChars(block, data, pos);
        CopyRange(first, last, block + pos);
        if (tail != 0)
            CopyChars(block + pos + added, data + pos + removed, tail);
        Assign(block[newSize], DAT_002d01bc);
        if (isLong)
            FUN_00000a00(data);
        else
            self->GetRep().l.isLong = true;
        self->LongData() = block;
        self->LongLength() = newSize;
        self->GetRep().l.capacity = newCapacity;
    } else {
        WideString copy;
        if (tail != 0 && data + pos + added < last && last <= data + size) {
            unsigned length;
            copy.Assign(first, last).GetText(first, length);
        }
        if (tail != 0)
            FUN_00046300(data + pos + added, data + pos + removed, tail);
        FUN_00046300(data + pos, first, added);
        Assign(data[newSize], DAT_002d01be);
        if (!isLong)
            self->GetRep().s.length = newSize;
        else
            self->LongLength() = newSize;
    }
    return self;
}
