/* HSTMATCH module=hstp_trans_main.prx start=0x00103b24 end=0x00103cc8 symbol=FUN_00103b24 lang=c++ helpers=FUN_00102388@0x00102388-0x001023b4 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p5, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
/* Looks a file name up in the index, without regard to case; -1 when it is not there. */
#include "hst/game_data.h"

struct SearchTag {};

struct SearchKey {
    unsigned hash;
    const char *name;
    int unused[3];
};

extern "C" {
extern unsigned char DAT_003e39a0;
extern IndexHeader *DAT_003e39a4;
extern const IndexEntry *DAT_003e39a8;
extern int *DAT_003e39ac;
extern const char DAT_0037f5a0[];
extern const char DAT_0037f3e0[];
extern const char DAT_0037f5c8[];
int FUN_00016938(int);
const IndexEntry *FUN_00104cac(const IndexEntry *first, const IndexEntry *last, const SearchKey *key, SearchTag);

static void FUN_00102388(...)
{
}
}

static inline unsigned Hash(const char *text)
{
    unsigned hash = 0;
    for (; *text; text++) {
        hash = hash * 31;
        hash += (unsigned char)*text;
    }
    return hash;
}

static inline int EntryCount(void)
{
    return (DAT_003e39a4->count ^ INDEX_KEY_COUNT) + INDEX_ADD_COUNT;
}

extern "C" int FUN_00103b24(const char *name)
{
    if (!DAT_003e39a0)
        return -1;
    char key[256];
    char *end = key;
    for (unsigned i = 0; i < sizeof(key) - 1 && name[i]; i++)
        *end++ = FUN_00016938(name[i]);
    *end = 0;
    FUN_00102388(DAT_0037f5a0, key);
    SearchKey search;
    search.hash = Hash(key);
    search.name = key;
    const IndexEntry *entry = FUN_00104cac(DAT_003e39a8, DAT_003e39a8 + EntryCount(), &search, SearchTag());
    if (entry == DAT_003e39a8 + EntryCount()) {
        FUN_00102388(DAT_0037f3e0, key);
        return -1;
    }
    int slot = entry->slot ^ INDEX_KEY_SLOT;
    int result = DAT_003e39ac[slot];
    FUN_00102388(DAT_0037f5c8, key);
    return result;
}
