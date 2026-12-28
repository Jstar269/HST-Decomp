/* HSTMATCH module=hstp_trans_main.prx start=0x000b7314 end=0x000b74a8 symbol=FUN_000b7314 lang=c++ */
/* Clone of src/eboot/stable_sort_records_000b4024.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane wf20261026); exact match verified; names and types await human review. */
/* std::stable_sort of 80-byte records by the float at +0x38, smaller keys first: two records are swapped in place,
   up to 20 go to the insertion sort, longer ranges get a temporary buffer and the buffered merge sort. Same shape
   as stable_sort_by_key_00106edc.cpp. The iterator needs its own operator= and IterSwap its two levels: they give
   retail's home copy of first and the stack order. */
struct Record {
    float f[14];
    float key;              /* 0x38 */
    float g[5];
} __attribute__((aligned(16)));
struct It {
    Record *p;
    It() {}
    It(Record *q) : p(q) {}
    It &operator=(const It &o) { p = o.p; return *this; }
    Record &operator*() const { return *p; }
    It &operator--() { --p; return *this; }
};
inline int operator-(const It &a, const It &b) { return a.p - b.p; }
struct Less {
    bool operator()(Record a, Record b) const { return a.key < b.key; }
};
struct Pair {
    Record *ptr;
    int count;
};
struct TempBuf;
struct BufIt {
    Record *p;
    TempBuf *owner;
    BufIt(Record *q, TempBuf *b) : p(q), owner(b) {}
    BufIt(const BufIt &o) : p(o.p), owner(o.owner) {}
};
extern "C" {
Record &FUN_000b759c(const It *it);
void FUN_000b74a8(Record &a, Record &b);
void FUN_000b77d4(Pair *result, int requested);
void FUN_000b7868(It first, It last, Less comp);
void FUN_000b7a00(It first, It last, BufIt buf_begin, BufIt buf_end, Less comp);
void FUN_000009e4(void *p);
}
struct TempBuf {
    int len;
    int used;
    Record *ptr;
    TempBuf(int n)
    {
        Pair pr;
        FUN_000b77d4(&pr, n);
        ptr = pr.ptr;
        len = pr.count;
        used = 0;
    }
    ~TempBuf() { FUN_000009e4(ptr); }
    BufIt begin() { return BufIt(ptr, this); }
    BufIt end() { return BufIt(ptr + len, this); }
};
inline void SwapPair(It a, Record *q)
{
    It b(q);
    Record &x = FUN_000b759c(&a);
    Record &y = FUN_000b759c(&b);
    FUN_000b74a8(x, y);
}
inline void IterSwap(const It &a, const It &b) { SwapPair(a, b.p); }

extern "C" void FUN_000b7314(It first, It last, Less comp)
{
    int n = last - first;
    if (n <= 1)
        return;
    if (n == 2) {
        --last;
        if (comp(*last, *first))
            IterSwap(first, last);
        return;
    }
    if (n <= 20) {
        FUN_000b7868(first, last, comp);
        return;
    }
    TempBuf buf(n);
    FUN_000b7a00(first, last, buf.begin(), buf.end(), comp);
}
