/* HSTMATCH module=hstp_trans_main.prx start=0x000ed710 end=0x000ed818 symbol=FUN_000ed710 lang=c++ */
/* Clone of src/eboot/vec_append_fast_000e863c.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (starting from a near-miss draft of lane dsn4), restructured by an AI agent; exact match verified; matching idiom: the out-of-line fill call is sunk below the else block and the else path skips it through a goto, and the greater<> functor temporary gives the 48-byte frame (as in vec_fill16_000d565c.cpp / vec_append_fast_000d8c98.cpp); names and types await human review. */
inline void *operator new(unsigned, void *p) { return p; }
extern "C" void FUN_0005c658(void *dst, void *src);
struct Elem {
    int id;
    char gap0[12];
    float v[5];
    char gap1[12];
    char tail[704];
    Elem(const Elem &o) : id(o.id)
    {
        v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; v[3] = o.v[3]; v[4] = o.v[4];
        FUN_0005c658(tail, (void *)(o.tail));
    }
};
struct Vec { Elem *data; unsigned size; unsigned capacity; };
struct Greater { bool operator()(const unsigned &a, const unsigned &b) const { return a > b; } };

extern "C" {
void FUN_000ee064(void *v, unsigned need);
void FUN_000edd98(Vec *v, unsigned n, const Elem &x);
}

extern "C" void FUN_000ed710(Vec *v, unsigned n, const Elem &x)
{
    unsigned cap = v->capacity;
    if (Greater()(n, cap) || cap - n < v->size) {
        FUN_000ee064(v, v->size + n - cap);
    } else {
        Elem *p = v->data + v->size;
        for (; n != 0; --n) {
            new (p) Elem(x);
            ++p;
            ++v->size;
        }
        goto done;
    }
    FUN_000edd98(v, n, x);
done:;
}
