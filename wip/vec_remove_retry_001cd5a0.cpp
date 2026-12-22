/* HSTMATCH module=EBOOT.BIN start=0x001cd5a0 end=0x001cd6e8 symbol=FUN_001cd5a0 lang=c++ */

struct Item {
    virtual ~Item();
};

struct It {
    Item **p;
    It() {}
    It(Item **x) : p(x) {}
    It& operator++() { ++p; return *this; }
    Item*& operator*() const { return *p; }
};

static inline bool operator!=(const It &a, const It &b) {
    return !(a.p == b.p);
}

static inline bool operator==(const It &a, const It &b) {
    return a.p == b.p;
}

struct Tag {};

struct Self_001cd5a0 {
    char pad0[64];
    Item **v1_data;   // 64 (0x40)
    int v1_size;      // 68 (0x44)
    int v1_cap;       // 72 (0x48)
    Item **v2_data;   // 76 (0x4c)
    int v2_size;      // 80 (0x50)
    int v2_cap;       // 84 (0x54)

    It v1_begin() { return It(v1_data); }
    It v1_end() { return It(v1_data + v1_size); }
    It v2_begin() { return It(v2_data); }
    It v2_end() { return It(v2_data + v2_size); }
};

extern void *DAT_0034a2e0;

extern "C" {
It FUN_001cd970(It first, It last, It dest, Item *const &val);
void FUN_001cd8dc(void *vec, Item **first, Item **last, Tag tag);
void FUN_00225b6c(void *p, int zero);
}

static inline It Find(It first, It last, Item *const &item) {
    for (;;) {
        if (first.p == last.p)
            break;
        if (*first == item)
            break;
        ++first;
    }
    return first;
}
static inline It Remove(It first, It last, Item *const &item) {
    first = Find(first, last, item);
    if (first == last)
        return first;
    It next = first;
    ++next;
    return FUN_001cd970(next, last, first, item);
}

extern "C" void FUN_001cd5a0(Self_001cd5a0 *self, Item *item) {
    if (item != 0) {
        It end = self->v1_end();
        It it = self->v1_begin();
        It newEnd = Remove(it, end, item);
        FUN_001cd8dc(&self->v1_data, newEnd.p, end.p, Tag());

        It end2 = self->v2_end();
        It it2 = self->v2_begin();
        It end2_copy = end2;
        It it2_copy = Find(it2, end2_copy, item);

        if (it2_copy != end2) {
            *it2_copy = 0;
        }

        if (item != 0) {
            delete item;
            item = 0;
        }

        FUN_00225b6c(DAT_0034a2e0, 0);
    }
}
// Near miss: 79/82 words, 81 differ.
// Differs: Iterator/Range copy ABI through $f0/$f1 (sw end; lwc1; swc1 to sp+60) and stack slot allocation for it/end.
// Ruled out: modeling it/end as plain pointers drops the float copy completely; modeling as 4-byte It objects spills differently in caller-saved registers.
// near miss from lane dsn6 (unreviewed)
// 2026-12-05: 79/82 differ with 69 words emitted. Corrected the slot-0
// deleting destructor, the erase helper's empty tag, and remove-copy ABI
// from their existing matched sources. A natural inline Find/Remove pair
// has the 80-byte frame but still loses iterator copies and changes CFG.
// near miss from lane terraflex-20261205 (unreviewed)
