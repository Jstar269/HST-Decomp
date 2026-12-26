/* HSTMATCH module=hstp_trans_main.prx start=0x000d9638 end=0x000d9774 symbol=FUN_000d9638 lang=c++ */
/* Clone of src/eboot/string_copy_ctor_000d5948.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (wip near miss FUN_000d9638 as hint); exact match verified; matching idiom: Vec3 as `float v[3]` so the struct copy is retail's batched lwc1 x3 / swc1 x3, a named `False tag;` for the first callee (`lb t1,44(sp)`), and the vector-copy recipe of 0x001a673c; names and types await human review. */
struct False {};
struct IntVec { int *data; int size; int cap; };
struct Vec3 { float v[3]; };
struct Buf {
    Vec3 p;
    IntVec v;
};
extern "C" void FUN_00003ed4(Buf *, int);
extern "C" void FUN_00003370(Buf *, int, int, int, int, False);
extern "C" void FUN_000c7cb8(IntVec *, int, False);
extern "C" void FUN_000111c0(int *, int *, int);

extern "C" Buf *FUN_000d9638(Buf *self, Buf *src)
{
    False tag;
    if ((*(int *)&src->p.v[0] & 1) == 0) {
        self->p = src->p;
    } else {
        self->p.v[0] = 0.0f;
        self->p.v[1] = 0.0f;
        self->p.v[2] = 0.0f;
        FUN_00003ed4(self, *(int *)&src->p.v[1]);
        FUN_00003370(self, 0, 0, *(int *)&src->p.v[2], *(int *)&src->p.v[2] + *(int *)&src->p.v[1], tag);
    }
    IntVec *dst = &self->v;
    dst->data = 0;
    dst->size = 0;
    dst->cap = 0;
    int *first = src->v.data;
    int *last = first + src->v.size;
    int bytes = (char *)last - (char *)first;
    int n = bytes / 4;
    if (n != 0) {
        FUN_000c7cb8(dst, n, False());
        FUN_000111c0(dst->data + dst->size, first, (last - first) * 4);
        dst->size += (long)bytes / (long)4;
    }
    return self;
}
