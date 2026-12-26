/* HSTMATCH module=EBOOT.BIN start=0x0013c80c end=0x0013c8c4 symbol=FUN_0013c80c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/bitvec.h"

extern "C" unsigned FUN_0005f7d0(BitVec *v, unsigned n);
extern "C" void FUN_0005f230(BitVec *v, unsigned n);
extern "C" void FUN_0013c80c(BitVec *v, bool x)
{
    if (v->size == v->cap * 32) {
        FUN_0005f230(v, FUN_0005f7d0(v, 1));
    }
    ++v->size;
    v->at(v->size - 1) = x;
}
