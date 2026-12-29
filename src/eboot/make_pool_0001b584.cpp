/* HSTMATCH module=EBOOT.BIN start=0x0001b584 end=0x0001b6b0 symbol=FUN_0001b584 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): checked: strength reduction is off in this file, a permitted project setting; wrote the search as a for loop; exact match verified; names and types await human review. */
struct PoolSlot0001b584 {
    unsigned char unknown_00[8];
};

struct Pool0001b584 {
    PoolSlot0001b584 *slots;
    int capacity;
};

struct PoolInputEntry0001b584 {
    unsigned char unknown_00[16];
};

struct PoolInput0001b584 {
    PoolInputEntry0001b584 *entries;
    int count;

    PoolInputEntry0001b584 &operator[](int index) const
    {
        return entries[index];
    }
};

extern "C" {
extern int DAT_002cfae8[];
void *FUN_00000a90(unsigned size);
void FUN_0001b6b0(PoolSlot0001b584 *slot);
PoolSlot0001b584 *FUN_000008d8(void *storage, void (*construct)(PoolSlot0001b584 *), void (*destroy)(PoolSlot0001b584 *), unsigned stride, unsigned count);
void FUN_0001b6c4(Pool0001b584 *pool, PoolInputEntry0001b584 *entry);
}

#pragma opt_strength_reduction off

static inline int NextCapacity(int threshold)
{
    int index = 0;
    const int *current = DAT_002cfae8;
    for (; index < 8; ++index) {
        if (threshold < *current) {
            return DAT_002cfae8[index];
        }
        ++current;
    }
    return 0xc005;
}

extern "C" Pool0001b584 *FUN_0001b584(Pool0001b584 *pool, PoolInput0001b584 *input)
{
    int count = input->count;
    int capacity = NextCapacity(NextCapacity(count + 200));
    pool->capacity = capacity;
    void *storage = FUN_00000a90(capacity * sizeof(PoolSlot0001b584) + 16);
    pool->slots = FUN_000008d8(storage, FUN_0001b6b0, 0, sizeof(PoolSlot0001b584), capacity);
    for (int index = 0; index < count; ++index) {
        FUN_0001b6c4(pool, &(*input)[index]);
    }
    return pool;
}

