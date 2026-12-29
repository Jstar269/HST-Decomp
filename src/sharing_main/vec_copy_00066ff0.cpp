/* HSTMATCH module=hstp_trans_main.prx start=0x00066ff0 end=0x000670b4 symbol=FUN_00066ff0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, adapted from the twin src/eboot/vec_copy_00065b9c.cpp in the other module: addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): wrote the copy as an append of a range with a typed distance; exact match verified; names and types await human review. */
struct ForwardTag {};
struct PtrVector {
    void **data;
    int size;
    unsigned capacity;
};
template <class T> inline int Distance(const T *first, const T *last) { return last - first; }

extern "C" {
void *FUN_000111c0(void *dst, const void *src, unsigned n);
void FUN_00068098(PtrVector *v, unsigned n, ForwardTag);
}

inline void Append(PtrVector *v, void ** first, void ** last)
{
    int n = Distance(first, last);
    if (n != 0) {
        FUN_00068098(v, n, ForwardTag());
        FUN_000111c0(v->data + v->size, first, (last - first) * sizeof(void *));
        v->size += n;
    }
}

extern "C" PtrVector *FUN_00066ff0(PtrVector *v, const PtrVector *o)
{
    v->data = 0;
    v->size = 0;
    v->capacity = 0;
    Append(v, o->data, o->data + o->size);
    return v;
}
