/* HSTMATCH module=hstp_trans_main.prx start=0x00290350 end=0x002904c0 symbol=FUN_00290350 lang=c++ */
/* Clone of src/eboot/vec_append_fast_0027eedc.cpp (hstclone.py tag r25e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): append() is the member of the shared vector template in hst/append_vector.h, which the other element types use too; this function is its overload with the empty tag; exact match verified; names and types await human review. */
/* Probably an instance of a container template of CodeWarrior's C++ library; nothing in the game names it. */
/* Appends count copies of a 40-byte polymorphic element to a vector. */
#pragma inline_depth(8)
#include "hst/append_vector.h"

struct Pair {
    char a, b;
};

struct C_0028fb18 {
    virtual ~C_0028fb18();
    short s0, s1, s2, s3, s4, s5, s6;
    Pair p[5];
    char c[9];
    unsigned char b;
    short end;
};

extern "C" {
unsigned FUN_00290c88(AppendVector<C_0028fb18> *self, unsigned missing);
void FUN_002908f4(AppendVector<C_0028fb18> *self, unsigned count, const C_0028fb18 &value);
}
inline void GrowVector(AppendVector<C_0028fb18> *self, unsigned missing) { FUN_00290c88(self, missing); }
inline void AppendSlow(AppendVector<C_0028fb18> *self, unsigned count, const C_0028fb18 &value) { FUN_002908f4(self, count, value); }

extern "C" void FUN_00290350(AppendVector<C_0028fb18> *self, unsigned count, const C_0028fb18 &value, CountTag)
{
    self->append(count, value);
}
