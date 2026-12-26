/* HSTMATCH module=EBOOT.BIN start=0x00046048 end=0x000462a0 symbol=FUN_00046048 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p6, Antigravity with Gemini 4 Neon, medium, from an earlier near miss); exact match verified; names and types await human review. */
/* Looks like a container or algorithm template; its origin is not proven. */
/* Library string of 16-bit characters: reserve storage for at least count characters, switching between inline and heap storage as needed. */
#pragma inline_depth(8)

typedef unsigned short Char;

struct Reent {
    char pad00[0xc];
    void *err;
};

extern "C" {
Reent *FUN_0000fe3c(void);
int FUN_0000f3e8(void *stream, const char *format, ...);
void FUN_0000d518(void);
void *FUN_00000bcc(unsigned int size);
void FUN_00000a00(void *memory);
void *FUN_000111c0(void *dst, const void *src, unsigned int size);
extern const char DAT_002d01fc[];
extern const char DAT_002bc1a4[];
}

static inline void Fail(const char *message)
{
    FUN_0000f3e8(FUN_0000fe3c()->err, message);
    FUN_0000d518();
}

static inline Char *Allocate(unsigned int count)
{
    Char *memory = (Char *)FUN_00000bcc(count * sizeof(Char));
    if (memory == 0)
        Fail(DAT_002bc1a4);
    return memory;
}

static inline Char *Copy(Char *first, Char *last, Char *out)
{
    unsigned int size = (last - first) * sizeof(Char);
    FUN_000111c0(out, first, size);
    return (Char *)((char *)out + size);
}

struct CharAllocator {
    typedef unsigned size_type;
};

template <class CharT, class Allocator> struct BasicString {
    typedef typename Allocator::size_type size_type;
    enum { kShortCapacity = 5 };
    struct LongText {
        size_type isLong : 1;
        size_type capacity : 31;
        size_type size;
        CharT *data;
    };
    struct ShortText {
        unsigned char isLong : 1;
        unsigned char size : 7;
        CharT data[kShortCapacity];
    };
    union Rep {
        LongText big;
        ShortText small;
        size_type words[3];
    };
    Rep rep;

    Rep &GetRep() { return rep; }
    bool IsLong() { return GetRep().big.isLong; }
    void IsLong(bool f) { GetRep().big.isLong = f; }
    static unsigned int Recommend(unsigned int n) { return n + 1 < 6 ? kShortCapacity : (n + 1 + 7) & ~7; }
};

typedef BasicString<Char, CharAllocator> WString;

extern "C" void FUN_00046048(WString *self, unsigned int count)
{
    if (count > 0x7ffffffe)
        Fail(DAT_002d01fc);
    const bool wasLong = self->IsLong();
    unsigned int capacity, size;
    if (!wasLong) {
        size = self->GetRep().small.size;
        capacity = WString::kShortCapacity;
    } else {
        size = self->GetRep().big.size;
        capacity = self->GetRep().big.capacity;
    }
    if (count < size)
        count = size;
    count = WString::Recommend(count);
    if (count == capacity)
        return;
    Char *data;
    Char *old;
    bool nowLong;
    if (count == WString::kShortCapacity) {
        old = self->GetRep().big.data;
        data = self->GetRep().small.data;
        nowLong = false;
    } else {
        if (count > capacity) {
            data = Allocate(count);
        } else {
            data = Allocate(count);
            if (data == 0)
                return;
        }
        nowLong = true;
        old = wasLong ? self->GetRep().big.data : self->GetRep().small.data;
    }
    *Copy(old, old + size, data) = 0;
    if (wasLong)
        FUN_00000a00(old);
    self->IsLong(nowLong);
    if (!nowLong) {
        self->GetRep().small.size = size;
    } else {
        self->GetRep().big.data = data;
        self->GetRep().big.size = size;
        self->GetRep().big.capacity = count;
    }
}
