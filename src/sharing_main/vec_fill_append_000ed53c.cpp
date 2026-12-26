/* HSTMATCH module=hstp_trans_main.prx start=0x000ed53c end=0x000ed630 symbol=FUN_000ed53c lang=c++ */
/* Clone of src/eboot/vec_fill_append_000e8468.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly, by the recipe of 0x00091090; exact match verified; matching idiom: `goto done` after the in-place fill loop; names and types await human review. */
inline void *operator new(unsigned, void *p) { return p; }
struct Elem_000ed53c {
    float a, b, c, d, e, f, g, h;
    Elem_000ed53c(const Elem_000ed53c &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h) {}
};
struct Tag_000ed53c {};
struct Vec_000ed53c { Elem_000ed53c *data; unsigned size; unsigned capacity; };
extern "C" unsigned FUN_000edcb4(Vec_000ed53c *v, unsigned n);
extern "C" void FUN_000eda20(Vec_000ed53c *v, unsigned n, const Elem_000ed53c *x);
extern "C" void FUN_000ed53c(Vec_000ed53c *v, unsigned n, const Elem_000ed53c *x, Tag_000ed53c)
{
    unsigned cap = v->capacity;
    if (n > cap || cap - n < v->size) {
        FUN_000edcb4(v, v->size + n - cap);
    } else {
        Elem_000ed53c *p = v->data + v->size;
        for (; n != 0; --n) {
            new (p) Elem_000ed53c(*x);
            ++p;
            ++v->size;
        }
        goto done;
    }
    FUN_000eda20(v, n, x);
done:;
}
