/* HSTMATCH module=hstp_trans_main.prx start=0x002c3d88 end=0x002c4028 symbol=FUN_002c3d88 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); MATCH-PENDING matching idiom: a local reference to `first` for the element swap.; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* std::partition for a 100-byte record sorted by the int at +0x50 (the bidirectional version of the library): the small
   iterator and predicate functions are inline here and called where the inlining gets too deep. */
struct Record {
    int unk00[20];
    int key;                  /* 0x50 */
    int unk54[4];
};

struct Iter {
    Record *p;
    Iter() {}
    explicit Iter(Record *q) : p(q) {}
    Record &operator*() const { return *p; }
    Iter &operator++() { ++p; return *this; }
    Iter &operator--() { --p; return *this; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.p == b.p; }
inline bool operator!=(const Iter &a, const Iter &b) { return !(a == b); }

inline bool Less(const Record &a, const Record &b) { return a.key < b.key; }

struct NotGreater {
    int unk00;
    const Record *pivot;
    bool operator()(const Record &r) const { return !(pivot->key < r.key); }
};

extern "C" {
Record *FUN_002c3498(const Iter *it);                        /* *it */
Iter *FUN_002c3d74(Iter *it);                                /* ++it */
Iter *FUN_002c3d4c(Iter *it);                                /* --it */
int FUN_002c3d38(const Iter *a, const Iter *b);              /* !(a < b) */
int FUN_002c4028(const NotGreater *pred, const Record *r);     /* pred(r) */
void FUN_002c3b10(Iter *result, const Iter *it);             /* Iter(it) */
void FUN_002c3b20(Record *a, Record *b);                     /* iter_swap */
void FUN_002c31f8(Record *a, Record *b);                     /* swap */
}

static inline void UnguardedPartition(Iter *result, Iter first, Iter last, const NotGreater *pred)
{
    for (;;) {
        while (FUN_002c4028(pred, FUN_002c3498(&first)))
            FUN_002c3d74(&first);
        while (!FUN_002c4028(pred, FUN_002c3498(FUN_002c3d4c(&last))))
            ;
        if (FUN_002c3d38(&first, &last))
            break;
        FUN_002c3b20(first.p, last.p);
        FUN_002c3d74(&first);
    }
    FUN_002c3b10(result, &first);
}

static inline void IterSwap(Iter a, Iter b)
{
    Record *x = FUN_002c3498(&a);
    FUN_002c31f8(x, FUN_002c3498(&b));
}

extern "C" void FUN_002c3d88(Iter *result, Iter first, Iter last, const NotGreater *pred)
{
    if (first == last) {
        *result = first;
        return;
    }
    bool lowOk = (*pred)(*first);
    --last;
    bool highOk = !(*pred)(*last);
    if (lowOk && highOk) {
        UnguardedPartition(result, ++first, last, pred);
        return;
    }
    if (highOk) {
        if (first == last) {
            *result = first;
            return;
        }
        do {
            --last;
        } while (first != last && !(*pred)(*last));
        if (first == last) {
            *result = first;
            return;
        }
    } else if (lowOk) {
        ++last;
        ++first;
        while (first.p != last.p && (*pred)(*first))
            ++first;
        if (first == last) {
            *result = first;
            return;
        }
        --last;
    }
    Iter &low = first;
    IterSwap(low, last);
    ++low;
    UnguardedPartition(result, first, last, pred);
}
