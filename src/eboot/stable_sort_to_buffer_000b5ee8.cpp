/* HSTMATCH module=EBOOT.BIN start=0x000b5ee8 end=0x000b62d0 symbol=FUN_000b5ee8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the casts of the first iterator (only form that copies it through its home slot; the same as in inplace_merge_000b5900.cpp). */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Stable sort of draw records into the uninitialised buffer: one and two records directly, up to twenty by an
   insertion sort in place, more by two sorted halves in the buffer half of which is merged. */
#pragma inline_depth(8)

struct Record {               /* 80 bytes */
    float matrix[16];         /* 0x00, ordered by the depth in [14] */
    int tag;                  /* 0x40 */
} __attribute__((aligned(16)));

struct It {
    Record *p;

    It() {}
    It(Record *q) : p(q) {}
    Record &operator*() const { return *p; }
    Record &operator[](int n) const { return p[n]; }
    It &operator++() { ++p; return *this; }
    It &operator--() { --p; return *this; }
    It &operator+=(int n) { p += n; return *this; }
    It operator+(int n) const { It r = *this; r.p += n; return r; }
    It operator-(int n) const { It r = *this; r.p -= n; return r; }
    int operator-(const It &o) const { return p - o.p; }
};
inline bool operator==(const It &a, const It &b) { return a.p == b.p; }
inline bool operator!=(const It &a, const It &b) { return !(a == b); }

struct SortBuffer {
    int unk00;
    int size;                 /* 0x04, records constructed so far */
    Record *data;             /* 0x08 */
};

struct RawIt;
struct RawProxy;

extern "C" {
void FUN_000b62e4(Record *, const Record *);                  /* Record::operator= */
void *FUN_00002f60(unsigned int, void *);                     /* placement new */
void FUN_000b43e8(void *, const Record *);                    /* Record copy constructor */
bool FUN_000b5d78(const It *, const It *);                    /* operator!= */
void FUN_000b5ed4(RawProxy *, const RawIt *);                 /* RawIt::operator* */
void FUN_000b5db8(RawProxy *, const Record *);                /* RawProxy::operator= */
Record *FUN_000b42ac(const It *);                             /* It::operator* */
It *FUN_000b62d0(It *);                                       /* It::operator-- */
void FUN_000b5da4(It *);                                      /* It::operator++ */
void FUN_000b5d90(RawIt *);                                   /* RawIt::operator++ */
RawIt FUN_000b5d60(const RawIt *);                            /* RawIt copy constructor */
}

struct RawProxy {
    Record *p;
    SortBuffer *buffer;

    RawProxy() {}
    RawProxy(Record *q, SortBuffer *b) : p(q), buffer(b) {}
    /* Assigns to a record that lives, constructs one behind them. */
    void Set(const It &from)
    {
        if (p - buffer->data < buffer->size) {
            FUN_000b62e4(p, &*from);
        } else {
            void *memory = FUN_00002f60(sizeof(Record), p);
            if (memory != 0)
                FUN_000b43e8(memory, &*from);
            buffer->size++;
        }
    }
};

struct RawIt {
    Record *p;
    SortBuffer *buffer;
    RawIt() {}

    RawProxy operator*() const { return RawProxy(p, buffer); }
    RawIt &operator++() { ++p; return *this; }
};

static inline RawIt operator+(const RawIt &it, int n) { RawIt r = it; r.p += n; return r; }
static inline RawIt CopyTo(It first, It last, RawIt out)
{
    while (FUN_000b5d78(&first, &last)) {
        RawProxy slot;
        FUN_000b5ed4(&slot, &out);
        FUN_000b5db8(&slot, FUN_000b42ac(&first));
        FUN_000b5da4(&first);
        FUN_000b5d90(&out);
    }
    return FUN_000b5d60(&out);
}

static inline RawIt CopyReversed(It first, It last, RawIt out)
{
    while (FUN_000b5d78(&first, &last)) {
        RawProxy slot;
        FUN_000b5ed4(&slot, &out);
        FUN_000b5db8(&slot, FUN_000b42ac(FUN_000b62d0(&last)));
        FUN_000b5d90(&out);
    }
    return FUN_000b5d60(&out);
}

static inline RawIt UninitCopy(const It &first, const It &last, const RawIt &out) { return CopyTo(first, last, out); }
static inline RawIt UninitReversed(const It &first, const It &last, const RawIt &out) { return CopyReversed(first, last, out); }
static inline bool IsLess(Record a, Record b) { return a.matrix[14] < b.matrix[14]; }
struct Less {
    bool operator()(const Record &a, const Record &b) const { return IsLess(a, b); }
};

extern "C" {
void FUN_000b4578(It first, It last, Less less);              /* insertion sort */
void FUN_000b4710(It first, It last, RawIt buffer, RawIt bufferEnd, Less less);        /* sort in place with a buffer */
RawIt FUN_000b657c(It first1, It last1, It first2, It last2, RawIt out, Less less);    /* merge */
}

extern "C" void FUN_000b5ee8(It first, It last, RawIt out, Less less)
{
    const int count = last - first;
    if (count <= 0)
        return;
    if (count == 1) {
        (*out).Set(*(It *)&first.p);
        return;
    }
    if (count == 2) {
        if (less(*(last - 1), *first))
            UninitReversed(*(const It *)&first, last, out);
        else
            UninitCopy(*(const It *)&first, last, out);
        return;
    }
    if (count < 21) {
        FUN_000b4578(first, last, less);
        UninitCopy(*(const It *)&first, last, out);
        return;
    }
    const int half = count - count / 2;
    const It middle = first + half;
    FUN_000b4710(first, middle, out, out + half, less);
    FUN_000b4710(middle, last, out + half, out + count, less);
    FUN_000b657c(first, first + half, first + half, first + count, out, less);
}
