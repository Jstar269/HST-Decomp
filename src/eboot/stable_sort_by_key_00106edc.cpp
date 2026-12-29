/* HSTMATCH module=EBOOT.BIN start=0x00106edc end=0x00106ff0 symbol=FUN_00106edc lang=c++ */
/* Reconstruction by an AI agent from the disassembly (EBOOT twin of src/sharing_main/stable_sort_by_key_0010cc9c.cpp, identical masked code: addresses substituted); corrected by an AI agent (Claude Code, claude-opus-5-6): the types of the sort are in one shared header; exact match verified; names and types await human review. */
#define KEYED_SORT_OWNS_BUFFER
#include "hst/keyed_sort.h"

struct BufferSpan {
    KeyedObj **ptr;
    int count;
};
extern "C" {
void FUN_0010763c(BufferSpan *result, int requested);
void FUN_001076c8(It first, It last, Greater comp);
void FUN_00107750(It first, It last, BufferIt buf_begin, BufferIt buf_end, Greater comp);
void FUN_000009e4(void *p);
}

inline TempBuffer::TempBuffer(int count)
{
    BufferSpan span;
    FUN_0010763c(&span, count);
    capacity = span.count;
    live = 0;
    data = span.ptr;
}

inline TempBuffer::~TempBuffer() { FUN_000009e4(data); }

extern "C" void FUN_00106edc(It first, It last, Greater comp)
{
    int n = last - first;
    if (n <= 1) {
        return;
    }
    if (n == 2) {
        KeyedObj *b = *--last;
        KeyedObj *a = *first;
        if (comp(b, a)) {
            *first = b;
            *last = a;
        }
        return;
    }
    if (n <= 20) {
        FUN_001076c8(first, last, comp);
        return;
    }
    TempBuffer buffer(n);
    FUN_00107750(first, last, BufferIt(buffer.data, &buffer), BufferIt(buffer.data + buffer.capacity, &buffer), comp);
}
