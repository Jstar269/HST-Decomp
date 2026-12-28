/* HSTMATCH module=EBOOT.BIN start=0x000b657c end=0x000b6894 symbol=FUN_000b657c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the casts of the second iterator (only form that copies it through its home slot; the same as in inplace_merge_000b5900.cpp). */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: merges two sorted ranges of 80-byte records into the uninitialised buffer; returns the end of the output. */
#include "hst/draw_sort.h"

#pragma inline_depth(8)

struct TempBuffer {
    int unk00;
    int size;                 /* 0x04 records constructed so far */
    Rec *data;                /* 0x08 */
};

extern "C" {
void FUN_000b62e4(Rec *, const Rec *);                  /* assignment */
void *FUN_00002f60(unsigned, void *);                   /* placement new */
void FUN_000b43e8(void *, const Rec *);                 /* copy constructor */
Rec *FUN_000b42ac(It *);                                /* operator* */
bool FUN_000b5d78(It *, It *);                          /* operator!= */
BufferIt FUN_000b5ed4(const BufferIt &);                /* operator* */
void FUN_000b5db8(const BufferIt &, const Rec *);       /* operator= */
void FUN_000b5da4(It *);                                /* operator++ */
void FUN_000b5d90(BufferIt *);                          /* operator++ */
BufferIt FUN_000b5d60(const BufferIt &);                /* copy constructor */
}

/* Assigns to a record that lives, constructs one behind them. */
struct Slot {
    Rec *p;
    TempBuffer *buffer;
    Slot(Rec *q, TempBuffer *b) : p(q), buffer(b) {}
    void operator=(const Rec &value)
    {
        if (p - buffer->data < buffer->size) {
            FUN_000b62e4(p, &value);
        } else {
            void *memory = FUN_00002f60(sizeof(Rec), p);
            if (memory != 0)
                FUN_000b43e8(memory, &value);
            buffer->size++;
        }
    }
    void Set(const It &from)
    {
        if (p - buffer->data < buffer->size) {
            FUN_000b62e4(p, &*from);
        } else {
            void *memory = FUN_00002f60(sizeof(Rec), p);
            if (memory != 0)
                FUN_000b43e8(memory, &*from);
            buffer->size++;
        }
    }
};
static inline Slot At(const BufferIt &it) { return Slot(it.p, it.buffer); }

static inline BufferIt Copy3(It first, It last, const BufferIt &start)
{
    BufferIt out;
    out.p = start.p;
    out.buffer = start.buffer;
    for (; FUN_000b5d78(&first, &last); FUN_000b5da4(&first), FUN_000b5d90(&out)) {
        FUN_000b5db8(FUN_000b5ed4(out), FUN_000b42ac(&first));
    }
    return FUN_000b5d60(out);
}
static inline BufferIt Copy2(const It &first, const It &last, const BufferIt &out) { return Copy3(first, last, out); }
static inline BufferIt Copy(const It &first, const It &last, const BufferIt &out) { return Copy2(first, last, out); }

extern "C" BufferIt FUN_000b657c(It first1, It last1, It first2, It last2, BufferIt out, Comp comp)
{
    for (; first1 != last1 && first2 != last2; ++out) {
        if (comp(**(It *)&first2.p, *first1)) {
            At(out).Set(*(It *)&first2.p);
            ++first2.p;
        } else {
            At(out) = *first1;
            ++first1.p;
        }
    }
    if (first1 == last1)
        return Copy(*(It *)&first2.p, last2, out);
    return Copy(first1, last1, out);
}
