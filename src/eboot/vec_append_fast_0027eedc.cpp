/* HSTMATCH module=EBOOT.BIN start=0x0027eedc end=0x0027f04c symbol=FUN_0027eedc lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8), corrected by an AI agent (Claude Code, claude-opus-5-6): append() is the member of the shared vector template in hst/append_vector.h, which the other element types use too; this function is its overload with the empty tag; exact match verified; names and types await human review. */
/* Probably an instance of a container template of CodeWarrior's C++ library; nothing in the game names it. */
/* Appends count copies of a 40-byte polymorphic element to a vector. */
#pragma inline_depth(8)
#include "hst/append_vector.h"

struct Pair {
    char a, b;
};

struct C_0027e6d4 {
    virtual ~C_0027e6d4();
    short s0, s1, s2, s3, s4, s5, s6;
    Pair p[5];
    char c[9];
    unsigned char b;
    short end;
};

extern "C" {
unsigned FUN_0027f814(AppendVector<C_0027e6d4> *self, unsigned missing);
void FUN_0027f480(AppendVector<C_0027e6d4> *self, unsigned count, const C_0027e6d4 &value);
}
inline void GrowVector(AppendVector<C_0027e6d4> *self, unsigned missing) { FUN_0027f814(self, missing); }
inline void AppendSlow(AppendVector<C_0027e6d4> *self, unsigned count, const C_0027e6d4 &value) { FUN_0027f480(self, count, value); }

extern "C" void FUN_0027eedc(AppendVector<C_0027e6d4> *self, unsigned count, const C_0027e6d4 &value, CountTag)
{
    self->append(count, value);
}
