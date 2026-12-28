/* HSTMATCH module=hstp_trans_main.prx start=0x000b986c end=0x000b9b84 symbol=FUN_000b986c lang=c++ */
/* Reconstruction by an AI agent: port of merge_to_buffer_000b657c.cpp from the other module, addresses taken from the disassembly; exact match verified; MATCH-PENDING matching idiom: the casts of the second iterator (only form that copies it through its home slot; names and types await human review. */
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
void FUN_000b95d4(Rec *, const Rec *);                  /* assignment */
void *FUN_00002f60(unsigned, void *);                   /* placement new */
void FUN_000b76d8(void *, const Rec *);                 /* copy constructor */
Rec *FUN_000b759c(It *);                                /* operator* */
bool FUN_000b9068(It *, It *);                          /* operator!= */
BufferIt FUN_000b91c4(const BufferIt &);                /* operator* */
void FUN_000b90a8(const BufferIt &, const Rec *);       /* operator= */
void FUN_000b9094(It *);                                /* operator++ */
void FUN_000b9080(BufferIt *);                          /* operator++ */
BufferIt FUN_000b9050(const BufferIt &);                /* copy constructor */
}

/* Assigns to a record that lives, constructs one behind them. */
struct Slot {
    Rec *p;
    TempBuffer *buffer;
    Slot(Rec *q, TempBuffer *b) : p(q), buffer(b) {}
    void operator=(const Rec &value)
    {
        if (p - buffer->data < buffer->size) {
            FUN_000b95d4(p, &value);
        } else {
            void *memory = FUN_00002f60(sizeof(Rec), p);
            if (memory != 0)
                FUN_000b76d8(memory, &value);
            buffer->size++;
        }
    }
    void Set(const It &from)
    {
        if (p - buffer->data < buffer->size) {
            FUN_000b95d4(p, &*from);
        } else {
            void *memory = FUN_00002f60(sizeof(Rec), p);
            if (memory != 0)
                FUN_000b76d8(memory, &*from);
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
    for (; FUN_000b9068(&first, &last); FUN_000b9094(&first), FUN_000b9080(&out)) {
        FUN_000b90a8(FUN_000b91c4(out), FUN_000b759c(&first));
    }
    return FUN_000b9050(out);
}
static inline BufferIt Copy2(const It &first, const It &last, const BufferIt &out) { return Copy3(first, last, out); }
static inline BufferIt Copy(const It &first, const It &last, const BufferIt &out) { return Copy2(first, last, out); }

extern "C" BufferIt FUN_000b986c(It first1, It last1, It first2, It last2, BufferIt out, Comp comp)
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
