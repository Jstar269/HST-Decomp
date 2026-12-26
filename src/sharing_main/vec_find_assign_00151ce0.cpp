/* HSTMATCH module=hstp_trans_main.prx start=0x00151ce0 end=0x00151d74 symbol=FUN_00151ce0 lang=c++ */
/* Clone of src/eboot/vec_find_assign_001463f8.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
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
extern "C" void FUN_00151e94(Vec *, Obj **, Obj **, False);

static inline void CopyVec(Vec *dst, const Vec *src)
{
    if (dst != src) {
        FUN_00151e94(dst, src->data, src->data + src->size, False());
    }
}

extern "C" int FUN_00151ce0(Holder *h, int id, Vec *dst)
{
    for (unsigned i = 0; i < h->Items().Size(); i++) {
        if (id == h->Items()[i].data[0]->id) {
            CopyVec(dst, &h->Items()[i]);
            return 1;
        }
    }
    return 0;
}
