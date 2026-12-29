/* HSTMATCH module=EBOOT.BIN start=0x000e8810 end=0x000e88e4 symbol=FUN_000e8810 lang=c++ */
/* Reconstruction by an AI agent (external matching lane); corrected by an AI agent (Claude Code, claude-opus-5-6): append() is an inline member of the vector whose fast path returns; exact match verified; names and types await human review. */
inline void *operator new(unsigned, void *p) { return p; }

struct Vec4 {
    float x, y, z, w;
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct Vec4Vector;
/* Selects the version for elements that are copied one by one. */
struct FalseType {};
extern "C" {
void FUN_000e92c8(Vec4Vector *, unsigned need);                         /* makes room for `need` more */
void FUN_000e9074(Vec4Vector *, unsigned n, const Vec4 &x);            /* adds n copies at the end */
}

struct Vec4Vector {
    Vec4 *data;
    unsigned size;
    unsigned capacity;

    void append(unsigned n, const Vec4 &x, FalseType)
    {
        if (n > capacity || size > capacity - n) {
            FUN_000e92c8(this, size + n - capacity);
        } else {
            for (Vec4 *p = data + size; n != 0; --n) {
                new (p) Vec4(x);
                ++p;
                ++size;
            }
            return;
        }
        FUN_000e9074(this, n, x);
    }
};

/* Appends n copies of x: in place when there is room, else after growing. */
extern "C" void FUN_000e8810(Vec4Vector *v, unsigned n, const Vec4 &x, FalseType)
{
    v->append(n, x, FalseType());
}
