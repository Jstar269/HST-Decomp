/* HSTMATCH module=hstp_trans_main.prx start=0x00238c14 end=0x00238ce8 symbol=FUN_00238c14 lang=c++ */
/* Hand-written reconstruction (lane p6, Claude Sonnet 5.6) from the disassembly, starting from the near draft wip/voice_table_load_002296a0.cpp of lane big; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the reader is peeked and skipped separately, the sub-key is read inside the key expression and the key is held in a local until the value is stored (a Read() that advances, or a sub-key local of its own, gives 10 differing words). */
/* Loads the (id, sub-key) pairs of a text set from a file of packed records: id (u16), sub-key (u16), value (u32). */
#include "hst/types.h"
#include "hst/tree_map.h"

/* One record as the tree stores it. */
struct PairEntry {
    u32 key;                  /* PAIR_KEY(id, sub) */
    u32 value;
};

struct InsertResult {
    TreeNode *node;
    u8 inserted;
};

/* Read position in the loaded file. */
struct Reader {
    const u8 *pos;
    Reader(const u8 *start) : pos(start) {}
    template <class T> T Peek() const { return *(const T *)pos; }
    template <class T> void Skip() { pos += sizeof(T); }
};

extern "C" {
void FUN_00238ce8(TreePair *texts);
u8 *FUN_0004cd8c(const char *path, int *size, int align, int flags);
void FUN_00239064(InsertResult *result, TreeMap *tree, const PairEntry *entry);
void FUN_000104e0(void *buffer);
}

extern "C" int FUN_00238c14(TreePair *texts, const char *path)
{
    int size;
    FUN_00238ce8(texts);
    u8 *data = FUN_0004cd8c(path, &size, 16, 1);
    if (data == 0 || size <= 0)
        return 0;
    Reader reader(data);
    while (reader.pos < data + size) {
        InsertResult result;
        PairEntry entry;
        u16 id = reader.Peek<u16>();
        reader.Skip<u16>();
        u32 key = id << 16 | reader.Peek<u16>();
        reader.Skip<u16>();
        entry.value = reader.Peek<u32>();
        reader.Skip<u32>();
        entry.key = key;
        FUN_00239064(&result, &texts->pairs, &entry);
    }
    FUN_000104e0(data);
    return 1;
}
