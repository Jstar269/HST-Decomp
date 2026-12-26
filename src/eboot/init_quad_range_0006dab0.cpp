/* HSTMATCH module=EBOOT.BIN start=0x0006dab0 end=0x0006dc58 symbol=FUN_0006dab0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/menu_state.h"
struct Elem { char b[0x70]; };
struct Op { float s; Op(float v) : s(v) {} };
extern "C" {
    void FUN_0005a500(Elem *, unsigned, unsigned, unsigned, unsigned, unsigned);
    void FUN_0005a650(Elem *);
    Vec4 *FUN_0006de18(Vec4 *, float, float, float, float);
    void FUN_0006ddb4(Elem *, int, const Vec4 *);
    void FUN_0006dc58(Elem *, int, const Vec4 *);
    void FUN_0005a670(Elem *, int);
}
extern "C" Op FUN_0006dab0(Elem *first, Elem *last, Op op)
{
    for (; first != last; ++first) {
        FUN_0005a500(first, 0, 4, 1, 1, 0);
        FUN_0005a650(first);
        Vec4 color;
        Vec4 a, b, c, d;
        FUN_0006ddb4(first, 0, FUN_0006de18(&a, 0, 0, 1, 0));
        FUN_0006ddb4(first, 1, FUN_0006de18(&b, 1, 0, 1, 0));
        FUN_0006ddb4(first, 2, FUN_0006de18(&c, 0, 1, 1, 0));
        FUN_0006ddb4(first, 3, FUN_0006de18(&d, 1, 1, 1, 0));
        FUN_0006de18(&color, 128, 128, 128, op.s * 128.0f);
        FUN_0006dc58(first, 0, &color);
        FUN_0006dc58(first, 1, &color);
        FUN_0006dc58(first, 2, &color);
        FUN_0006dc58(first, 3, &color);
        FUN_0005a670(first, 4);
    }
    return op;
}
