/* Library string of 16-bit characters. C++ only; names provisional. */
#ifndef HST_WIDE_STRING_H
#define HST_WIDE_STRING_H

#include "hst/lib_fail.h"

#ifdef HST_SHARING_MAIN
#define STRING_NO_MEMORY DAT_002cbf24
#else
#define STRING_NO_MEMORY DAT_002bc1a4
#endif

typedef unsigned short Char;

extern "C" {
extern const char STRING_NO_MEMORY[];                    /* "Memory allocation failure" */
void *FUN_000111c0(void *to, const void *from, unsigned size); /* memmove */
}

#define MAX_LENGTH 0x7ffffffeu

static inline Char *Allocate(unsigned n)
{
    Char *p = (Char *)FUN_00000bcc(n * sizeof(Char));
    if (p == 0)
        LibFail(STRING_NO_MEMORY);
    return p;
}

static inline Char *CopyRange(const Char *first, const Char *last, Char *to)
{
    int n = last - first;
    FUN_000111c0(to, first, n * sizeof(Char));
    return to + n;
}

/* The sizes come from the allocator, as in the library: a bit field of a type that depends on a template argument is
   read and written as a whole word. */
struct CharAllocator {
    typedef unsigned size_type;
};

template <class CharT, class Allocator> struct BasicString {
    typedef typename Allocator::size_type size_type;

    enum { SHORT_CAPACITY = 5 };

    struct LongText {             /* the text is in a block of its own */
        size_type isLong : 1;
        size_type capacity : 31;
        size_type length;
        CharT *data;
    };
    struct ShortText {            /* the text is in the string object */
        unsigned char isLong : 1;
        unsigned char length : 7;
        CharT data[SHORT_CAPACITY];
    };
    union Rep {
        LongText l;
        ShortText s;
        size_type words[3];
    };
    Rep rep;

    Rep &GetRep() { return rep; }
    bool IsLong() { return GetRep().l.isLong; }
    void SetLong(bool isLong) { GetRep().l.isLong = isLong; }
    CharT *ShortData() { return GetRep().s.data; }
    CharT *&LongData() { return GetRep().l.data; }
    size_type &LongLength() { return GetRep().l.length; }
    /* The capacity for n characters: the text inside the object, or a block rounded up to 8 characters. */
    static unsigned Recommend(unsigned n) { return n + 1 < SHORT_CAPACITY + 1 ? SHORT_CAPACITY : (n + 1 + 7) & ~7; }

    void Clear()
    {
        size_type *w = GetRep().words;
        for (int i = 0; i < 3; ++i)
            w[i] = 0;
    }
    BasicString() { Clear(); }
    ~BasicString()
    {
        if (IsLong())
            FUN_00000a00(LongData());
    }
    /* The start and the length of the text. */
    void GetText(CharT *&text, size_type &length)
    {
        if (!IsLong()) {
            text = ShortData();
            length = GetRep().s.length;
        } else {
            text = LongData();
            length = LongLength();
        }
    }
    BasicString &Assign(const CharT *first, const CharT *last);
};

typedef BasicString<Char, CharAllocator> WideString;

#endif
