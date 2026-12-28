/* HSTMATCH module=EBOOT.BIN start=0x0027abac end=0x0027ae4c symbol=FUN_0027abac lang=c++ */
/* Clone of src/sharing_main/partition_not_greater_0028be90.cpp (hstclone.py tag r25a): addresses substituted; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); MATCH-PENDING matching idiom: a local reference to `first` for the element swap.; exact match verified; names and types await human review. */
/* std::partition for a 48-byte record sorted by the int at +0x10 (the bidirectional version of the library): the small
   iterator and predicate functions are inline here and called where the inlining gets too deep. */
struct Record {
    int unk00[4];
    int key;                  /* 0x10 */
    int unk14[7];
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
Record *FUN_0027a2ec(const Iter *it);                        /* *it */
Iter *FUN_0027ab98(Iter *it);                                /* ++it */
Iter *FUN_0027ab70(Iter *it);                                /* --it */
int FUN_0027ab5c(const Iter *a, const Iter *b);              /* !(a < b) */
int FUN_0027ae4c(const NotGreater *pred, const Record *r);     /* pred(r) */
void FUN_0027aa3c(Iter *result, const Iter *it);             /* Iter(it) */
void FUN_0027aa4c(Record *a, Record *b);                     /* iter_swap */
void FUN_0027a190(Record *a, Record *b);                     /* swap */
}

static inline void UnguardedPartition(Iter *result, Iter first, Iter last, const NotGreater *pred)
{
    for (;;) {
        while (FUN_0027ae4c(pred, FUN_0027a2ec(&first)))
            FUN_0027ab98(&first);
        while (!FUN_0027ae4c(pred, FUN_0027a2ec(FUN_0027ab70(&last))))
            ;
        if (FUN_0027ab5c(&first, &last))
            break;
        FUN_0027aa4c(first.p, last.p);
        FUN_0027ab98(&first);
    }
    FUN_0027aa3c(result, &first);
}

static inline void IterSwap(Iter a, Iter b)
{
    Record *x = FUN_0027a2ec(&a);
    FUN_0027a190(x, FUN_0027a2ec(&b));
}

extern "C" void FUN_0027abac(Iter *result, Iter first, Iter last, const NotGreater *pred)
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
