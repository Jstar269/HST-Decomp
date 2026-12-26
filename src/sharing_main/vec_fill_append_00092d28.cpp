/* HSTMATCH module=hstp_trans_main.prx start=0x00092d28 end=0x00092e14 symbol=FUN_00092d28 lang=c++ */
/* Clone of src/eboot/vec_fill_append_00091090.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (wip near miss as hint); exact match verified; matching idiom: `goto done` after the in-place fill loop (a plain return gives 40 words off); the unused trailing empty Tag parameter gives retail's 32-byte frame; names and types await human review. */
inline void *operator new(unsigned, void *p) { return p; }
struct V4 { float x, y, z, w; V4(const V4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {} } __attribute__((aligned(16)));
struct Elem_00092d28 { int a; unsigned char b; int c; V4 v; };
struct Tag_00092d28 {};
struct Vec_00092d28 { Elem_00092d28 *data; unsigned size; unsigned capacity; };
extern "C" unsigned FUN_00093204(Vec_00092d28 *v, unsigned n);
extern "C" void FUN_00092f80(Vec_00092d28 *v, unsigned n, const Elem_00092d28 *x);
extern "C" void FUN_00092d28(Vec_00092d28 *v, unsigned n, const Elem_00092d28 *x, Tag_00092d28)
{
    unsigned cap = v->capacity;
    if (n > cap || cap - n < v->size) {
        FUN_00093204(v, v->size + n - cap);
    } else {
        Elem_00092d28 *p = v->data + v->size;
        for (; n != 0; --n) {
            new (p) Elem_00092d28(*x);
            ++p;
            ++v->size;
        }
        goto done;
    }
    FUN_00092f80(v, n, x);
done:;
}
