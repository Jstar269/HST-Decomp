/* HSTMATCH module=hstp_trans_main.prx start=0x001b3d08 end=0x001b3dd8 symbol=FUN_001b3d08 lang=c++ */
/* Clone of src/eboot/vector_copy_ctor_001a673c.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (wip near miss vec_assign_001b3d08 as hint); exact match verified; matching idiom: `int n = bytes / 4;` for the count but `(long)bytes / (long)4` for the size update and `(last - first) * 4` for the copy length (MWCC CSEs all three otherwise); the empty by-value `False` tag is the grow call's 3rd argument; names and types await human review. */
struct False {};
struct IntVec {
    int *data;
    int count;
    int cap;
};
extern "C" void FUN_001b5c18(IntVec *dst, int n, False);
extern "C" void FUN_000111c0(void *dst, const void *src, int bytes);

extern "C" IntVec *FUN_001b3d08(IntVec *dst, IntVec *src)
{
    dst->data = 0;
    dst->count = 0;
    dst->cap = 0;
    int *first = src->data;
    int *last = first + src->count;
    int bytes = (char *)last - (char *)first;
    int n = bytes / 4;
    if (n != 0) {
        FUN_001b5c18(dst, n, False());
        FUN_000111c0(dst->data + dst->count, first, (last - first) * 4);
        dst->count += (long)bytes / (long)4;
    }
    return dst;
}
