/* HSTMATCH module=hstp_trans_main.prx start=0x0006f098 end=0x0006f240 symbol=FUN_0006f098 lang=c++ */
/* Clone of src/eboot/init_quad_range_0006dab0.cpp (hstclone.py tag c1222e0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/menu_state.h"
struct Elem { char b[0x70]; };
struct Op { float s; Op(float v) : s(v) {} };
extern "C" {
    void FUN_0005b224(Elem *, unsigned, unsigned, unsigned, unsigned, unsigned);
    void FUN_0005b3a0(Elem *);
    Vec4 *FUN_0006f4b4(Vec4 *, float, float, float, float);
    void FUN_0006f40c(Elem *, int, const Vec4 *);
    void FUN_0006f240(Elem *, int, const Vec4 *);
    void FUN_0005b3fc(Elem *, int);
}
extern "C" Op FUN_0006f098(Elem *first, Elem *last, Op op)
{
    for (; first != last; ++first) {
        FUN_0005b224(first, 0, 4, 1, 1, 0);
        FUN_0005b3a0(first);
        Vec4 color;
        Vec4 a, b, c, d;
        FUN_0006f40c(first, 0, FUN_0006f4b4(&a, 0, 0, 1, 0));
        FUN_0006f40c(first, 1, FUN_0006f4b4(&b, 1, 0, 1, 0));
        FUN_0006f40c(first, 2, FUN_0006f4b4(&c, 0, 1, 1, 0));
        FUN_0006f40c(first, 3, FUN_0006f4b4(&d, 1, 1, 1, 0));
        FUN_0006f4b4(&color, 128, 128, 128, op.s * 128.0f);
        FUN_0006f240(first, 0, &color);
        FUN_0006f240(first, 1, &color);
        FUN_0006f240(first, 2, &color);
        FUN_0006f240(first, 3, &color);
        FUN_0005b3fc(first, 4);
    }
    return op;
}
