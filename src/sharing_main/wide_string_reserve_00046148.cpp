/* HSTMATCH module=hstp_trans_main.prx start=0x00046148 end=0x000463a0 symbol=FUN_00046148 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p6, Gemini 4 Neon, medium, from an earlier near miss); corrected by an AI agent (Claude Code, claude-opus-5-6): the string class and its helpers are in one shared header; exact match verified; names and types await human review. */
/* Probably an instance of a container template of CodeWarrior's C++ library; nothing in the game names it. */
#define HST_SHARING_MAIN
#include "hst/wide_string.h"

#pragma inline_depth(8)

extern "C" const char DAT_00375944[];

template <class T> static inline T *MoveRange(T *first, T *last, T *to)
{
    unsigned n = last - first;
    FUN_000111c0(to, first, n * sizeof(T));
    return to + n;
}

/* Reserves storage for at least count characters, and moves the text between the object and a block of its own as needed. */
extern "C" void FUN_00046148(WideString *self, unsigned int count)
{
    if (count > MAX_LENGTH)
        LibFail(DAT_00375944);
    const bool wasLong = self->IsLong();
    unsigned int capacity, size;
    if (!wasLong) {
        size = self->GetRep().s.length;
        capacity = WideString::SHORT_CAPACITY;
    } else {
        size = self->GetRep().l.length;
        capacity = self->GetRep().l.capacity;
    }
    if (count < size)
        count = size;
    count = WideString::Recommend(count);
    if (count == capacity)
        return;
    Char *data;
    Char *old;
    bool nowLong;
    if (count == WideString::SHORT_CAPACITY) {
        old = self->GetRep().l.data;
        data = self->GetRep().s.data;
        nowLong = false;
    } else {
        if (count > capacity) {
            data = Allocate(count);
        } else {
            data = Allocate(count);
            if (data == 0)
                return;
        }
        nowLong = true;
        old = wasLong ? self->GetRep().l.data : self->GetRep().s.data;
    }
    *MoveRange(old, old + size, data) = 0;
    if (wasLong)
        FUN_00000a00(old);
    self->SetLong(nowLong);
    if (!nowLong) {
        self->GetRep().s.length = size;
    } else {
        self->GetRep().l.data = data;
        self->GetRep().l.length = size;
        self->GetRep().l.capacity = count;
    }
}
