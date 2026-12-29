/* HSTMATCH module=EBOOT.BIN start=0x000e8468 end=0x000e855c symbol=FUN_000e8468 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, by the recipe of 0x00091090; corrected by an AI agent (Claude Code, claude-opus-5-6): append() is an inline member of the vector whose fast path returns; exact match verified; names and types await human review. */
inline void *operator new(unsigned, void *p) { return p; }

struct VertexPair {
    float a, b, c, d, e, f, g, h;
    VertexPair(const VertexPair &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h) {}
};

struct VertexPairVector;

/* Selects the version for elements that are copied one by one. */
struct FalseType {};
extern "C" {
void FUN_000e8be0(VertexPairVector *, unsigned need);                         /* makes room for `need` more */
void FUN_000e894c(VertexPairVector *, unsigned n, const VertexPair &x);            /* adds n copies at the end */
}

struct VertexPairVector {
    VertexPair *data;
    unsigned size;
    unsigned capacity;

    void append(unsigned n, const VertexPair &x, FalseType)
    {
        if (n > capacity || size > capacity - n) {
            FUN_000e8be0(this, size + n - capacity);
        } else {
            for (VertexPair *p = data + size; n != 0; --n) {
                new (p) VertexPair(x);
                ++p;
                ++size;
            }
            return;
        }
        FUN_000e894c(this, n, x);
    }
};

/* Appends n copies of x: in place when there is room, else after growing. */
extern "C" void FUN_000e8468(VertexPairVector *v, unsigned n, const VertexPair &x, FalseType)
{
    v->append(n, x, FalseType());
}
