/* HSTMATCH module=EBOOT.BIN start=0x001c7e8c end=0x001c816c symbol=FUN_001c7e8c lang=c++ */
/* Clone of src/sharing_main/map_reset_001d6320.cpp (hstclone.py tag r25d): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Leave a map: free its objects, characters and script buffers, and put every table back to its empty size. */
#pragma inline_depth(8)
struct Tag {};
struct Alloc {};

template <class T> struct It {
    T *p;
    It(T *q) : p(q) {}
    T &operator*() const { return *p; }
    It &operator++() { ++p; return *this; }
    It &operator--() { --p; return *this; }
};
template <class T> inline bool operator==(const It<T> &a, const It<T> &b) { return a.p == b.p; }
template <class T> inline bool operator!=(const It<T> &a, const It<T> &b) { return !(a == b); }

template <class T> struct RevIt {
    int unk0;
    It<T> current;
    explicit RevIt(It<T> i) : current(i) {}
    T &operator*() const { return current.p[-1]; }
    RevIt &operator++() { --current; return *this; }
};
template <class T> inline bool operator==(const RevIt<T> &a, const RevIt<T> &b) { return a.current == b.current; }
template <class T> inline bool operator!=(const RevIt<T> &a, const RevIt<T> &b) { return !(a == b); }

template <class I, class F> inline F ForEach(I first, I last, F f)
{
    for (; first != last; ++first)
        f(*first);
    return f;
}

template <class T> inline bool Equal(T *a, T *b) { return a == b; }
template <class T> inline bool Differ(T *a, T *b) { return !Equal(a, b); }

struct Item {
    virtual ~Item();
};

extern "C" {
void FUN_000009e4(void *);
void FUN_001ce598(void *, unsigned, int *const &, Tag);
void FUN_001ce7b0(void *, unsigned, int *const &, Tag);
}

struct FreeArray {
    void operator()(int *p) const { FUN_000009e4(p); }
};

template <class T, int K> struct Vector {
    T *data;
    unsigned size;
    unsigned capacity;
    It<T> begin() { return It<T>(data); }
    It<T> end() { return It<T>(data + size); }
    RevIt<T> rbegin() { return RevIt<T>(end()); }
    RevIt<T> rend() { return RevIt<T>(begin()); }
    void shrink(unsigned n, Alloc) { size -= n; }
    void clear() { Erase(0, size); }
    void Trim(unsigned n) { shrink(n, Alloc()); }
    void Erase(unsigned at, unsigned n) { Trim(n); }
    void Fill(unsigned n, const T &x)
    {
        if (K)
            FUN_001ce7b0(this, n, x, Tag());
        else
            FUN_001ce598(this, n, x, Tag());
    }
    void append(unsigned n, const T &x)
    {
        Fill(n, x);
    }
    void TrimTo(unsigned n) { shrink(n, Alloc()); }
    void TrimTo2(unsigned n) { TrimTo(n); }
    void resize(unsigned n, const T &x)
    {
        if (n > size)
            append(n - size, x);
        else if (n < size)
            TrimTo2(size - n);
    }
};

struct Camera {
    char pad00[0x5c];
    int unk5c;                /* 0x5c */
};

struct Map {
    char pad000[0x40];
    Vector<Item *, 0> characters;     /* 0x040 */
    Vector<int *, 0> unk04c;          /* 0x04c */
    int unk058[3];
    Vector<int *, 1> buffers;         /* 0x064 */
    Vector<int *, 0> unk070;          /* 0x070 */
    Vector<int *, 0> unk07c;          /* 0x07c */
    Vector<int *, 0> unk088;          /* 0x088 */
    char pad094[0x15c - 0x94];
    Camera *camera;           /* 0x15c */
    void *unk160;             /* 0x160 */
    void *objects;            /* 0x164 */
    char pad168[0x180 - 0x168];
    int unk180;               /* 0x180 */
};

extern "C" {
extern void *DAT_0034a118;
void FUN_000678a0(void *);
void FUN_001b9014(void *);
void FUN_001b8fa0(void *);
void FUN_002afd2c(void);
void FUN_001fd110(void);
void FUN_00127788(void);
void FUN_00289e84(int *);
}

extern "C" void FUN_001c7e8c(Map *self, bool all)
{
    if (self->objects)
        FUN_000678a0(self->objects);
    FUN_001b9014(self->unk160);
    FUN_002afd2c();
    FUN_001fd110();
    self->camera->unk5c = 0;
    self->unk070.clear();
    self->unk088.clear();
    ForEach(self->buffers.rbegin(), self->buffers.rend(), FreeArray());
    self->buffers.clear();
    self->buffers.resize(40, 0);
    self->unk04c.clear();
    self->unk04c.resize(40, 0);
    self->unk07c.clear();
    self->unk07c.resize(64, 0);
    for (RevIt<Item *> it = self->characters.rbegin(); Differ(it.current.p, self->characters.rend().current.p); ++it)
        delete *it;
    self->characters.clear();
    DAT_0034a118 = 0;
    FUN_00127788();
    if (all) {
        FUN_00289e84(&self->unk180);
        FUN_001b8fa0(self->unk160);
    }
}
