/* HSTMATCH module=EBOOT.BIN start=0x001d9eb0 end=0x001da0a8 symbol=FUN_001d9eb0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define MAX_NPCS 20
#define COLLECT_MATCHING 1
#define DEFAULT_NPC 1

struct File;

struct Reent {
    int error;
    File *in;
    File *out;
    File *err;              /* 0x0c */
};

/* Set of up to 32 flags, checked like the library's bitset. */
struct BitSet {
    unsigned bits;

    BitSet(const BitSet &other) : bits(other.bits) {}
    unsigned char Test(unsigned index) const;
    void Set(unsigned index);
    bool Any() const { return bits != 0; }
    bool None() const { return !Any(); }
};

struct Save {
    char pad00000[0x86d20];
    BitSet seen;            /* 0x86d20 */
};

/* Random source of the shuffle. */
struct Rand {
    char unused;
    Rand() : unused(0) {}
};

extern "C" {
extern Save *DAT_003415a8;
extern const char DAT_002c6a54[];   /* "index out of range of bitset::set" */
extern const char DAT_002c6a78[];   /* "index out of range of bitset::test" */
void FUN_0000d518(void);
int FUN_0000f3e8(File *file, const char *format, ...);
Reent *FUN_0000fe3c(void);
unsigned FUN_0019d368(Rand *rand, unsigned count);
int FUN_001d9cfc(int *out, int mode);
unsigned FUN_001da1c8(const BitSet *set);
}

inline unsigned char BitSet::Test(unsigned index) const
{
    if (index >= 32) {
        FUN_0000f3e8(FUN_0000fe3c()->err, DAT_002c6a78);
        FUN_0000d518();
    }
    return (bits & (1u << index)) != 0;
}

inline void BitSet::Set(unsigned index)
{
    if (index >= 32) {
        FUN_0000f3e8(FUN_0000fe3c()->err, DAT_002c6a54);
        FUN_0000d518();
    }
    bits |= 1u << index;
}

static inline void Swap(int &a, int &b)
{
    int old = a;
    a = b;
    b = old;
}

static inline void Shuffle(int *first, int *last)
{
    int count = last - first;
    if (count > 1) {
        for (--last; first < last; ++first, --count) {
            Rand rand;
            Swap(*first, first[FUN_0019d368(&rand, count)]);
        }
    }
}

/* Picks the next NPC: one not seen yet, or a random one when all are seen. */
extern "C" int FUN_001d9eb0(int mark)
{
    int ids[MAX_NPCS];
    int count = FUN_001d9cfc(ids, COLLECT_MATCHING);
    BitSet seen = DAT_003415a8->seen;
    int id = -1;
    if (seen.None()) {
        id = DEFAULT_NPC;
    } else {
        for (int i = 0; i < count; i++) {
            if (!seen.Test(ids[i])) {
                id = ids[i];
                break;
            }
        }
        if (id < 0) {
            Shuffle(ids, ids + count);
            id = ids[0];
        }
    }
    if (id < 0) {
        id = DEFAULT_NPC;
    }
    if (mark) {
        seen.Set(id);
        DAT_003415a8->seen.bits = FUN_001da1c8(&seen);
    }
    return id;
}
