/* HSTMATCH module=EBOOT.BIN start=0x001463f8 end=0x0014648c symbol=FUN_001463f8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s25, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#pragma opt_strength_reduction off
struct False {};
struct Obj { int pad[4]; int id; };
struct Vec { Obj **data; unsigned size; unsigned cap; };
struct VecVec { Vec *data; unsigned size; unsigned cap; unsigned Size() const { return size; } Vec &operator[](unsigned i) { return data[i]; } };
struct Holder {
    char pad[0x7bc];
    VecVec items;
    VecVec &Items() { return items; }
};
extern "C" void FUN_001465ac(Vec *, Obj **, Obj **, False);

static inline void CopyVec(Vec *dst, const Vec *src)
{
    if (dst != src) {
        FUN_001465ac(dst, src->data, src->data + src->size, False());
    }
}

extern "C" int FUN_001463f8(Holder *h, int id, Vec *dst)
{
    for (unsigned i = 0; i < h->Items().Size(); i++) {
        if (id == h->Items()[i].data[0]->id) {
            CopyVec(dst, &h->Items()[i]);
            return 1;
        }
    }
    return 0;
}
