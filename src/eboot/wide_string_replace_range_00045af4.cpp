/* HSTMATCH module=EBOOT.BIN start=0x00045af4 end=0x00045ffc symbol=FUN_00045af4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Looks like a container or algorithm template; its origin is not proven. */
/* Library string of 16-bit characters: put the characters [first, last) in place of n characters at pos. The new text
   goes into a larger block when it does not fit; a source range inside the part that moves is copied away first. */
typedef unsigned short Char;

struct Reent {
    char pad00[0x0c];
    void *err;                   /* 0x0c */
};

extern "C" {
extern const char DAT_002bc1a4[]; /* "Memory allocation failure" */
extern const char DAT_002d01c4[]; /* "basic_string: out_of_range" */
extern const char DAT_002d01e0[]; /* "basic_string: length_error" */
extern const Char DAT_002d01bc;   /* the terminator of a new block */
extern const Char DAT_002d01be;   /* the terminator of a text changed in place */
Reent *FUN_0000fe3c();
int FUN_0000f3e8(void *stream, const char *format, ...);
void FUN_0000d518();
void *FUN_00000bcc(unsigned);
void FUN_00000a00(void *);
void *FUN_000111c0(void *, const void *, unsigned);
Char *FUN_00046300(Char *, const Char *, unsigned); /* copy between ranges that may overlap */
}

static inline void Fail(const char *message)
{
    FUN_0000f3e8(FUN_0000fe3c()->err, message);
    FUN_0000d518();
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

static inline Char *CopyRange(const Char *first, const Char *last, Char *to)
{
    int n = last - first;
    FUN_000111c0(to, first, n * sizeof(Char));
    return to + n;
}

/* Allocated sizes are multiples of eight characters. */
static inline unsigned RoundUp(unsigned n) { return (n + 7) & ~7u; }

static inline Char *Allocate(unsigned n)
{
    Char *p = (Char *)FUN_00000bcc(n * sizeof(Char));
    if (p == 0)
        Fail(DAT_002bc1a4);
    return p;
}

struct Tag {};

/* The sizes come from the allocator, as in the library: a bit field of a type that depends on a template argument is
   read and written as a whole word. */
struct CharAllocator {
    typedef unsigned size_type;
};

template <class CharT, class Allocator> struct BasicString;
typedef BasicString<Char, CharAllocator> String;
extern "C" void FUN_000463e4(String *, const Char *, const Char *, int);

#define MAX_LENGTH 0x7ffffffeu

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
    CharT *ShortData() { return GetRep().s.data; }
    CharT *&LongData() { return GetRep().l.data; }
    size_type &LongLength() { return GetRep().l.length; }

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
    BasicString &Assign(const CharT *first, const CharT *last)
    {
        FUN_000463e4(this, first, last, 0);
        return *this;
    }
};

extern "C" String *FUN_00045af4(String *self, unsigned pos, unsigned n, Char *first, Char *last, Tag)
{
    unsigned size;
    unsigned capacity;
    Char *data;
    bool isLong = self->IsLong();
    if (!isLong) {
        data = self->ShortData();
        size = self->GetRep().s.length;
        capacity = String::SHORT_CAPACITY;
    } else {
        data = self->LongData();
        size = self->LongLength();
        capacity = self->GetRep().l.capacity;
    }
    if (pos > size)
        Fail(DAT_002d01c4);
    unsigned removed = Min(n, size - pos);
    unsigned added = last - first;
    if (added > MAX_LENGTH || size - removed > MAX_LENGTH - added)
        Fail(DAT_002d01e0);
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
        String copy;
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
