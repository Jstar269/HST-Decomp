/* HSTMATCH module=hstp_trans_main.prx start=0x001d8a18 end=0x001d8be0 symbol=FUN_001d8a18 lang=c++ data=0x00392818 */
/* Reconstruction by an AI agent: port of FUN_001ca4a8.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_002d20e8[];
extern const char DAT_002d20d0[];
extern const char DAT_002d20b8[];
extern "C" void FUN_001d0468(const char *, ...);
extern const char DAT_00391f58[];
extern const char DAT_0039280c[];
extern const char DAT_00391fac[];
#include "hst/event_owner.h"

extern "C" {
extern int *DAT_003f3450;
extern char DAT_003eaad8[];
extern void FUN_001c04c4(char *);
extern void FUN_00299f90(int, int, int);
extern void FUN_0002245c(float *, float *, float *);
extern void FUN_00048bfc(float *, float *);
extern void FUN_000224c0(float *, float *, float);
extern void FUN_00022440(float *, float *, float *);
extern void FUN_001daf04(int, char *);
}

struct ObjEvent {
    virtual void o0();
    virtual void o1();
    virtual void o2();
    virtual void o3();
    virtual void o4();
    virtual void setVec(float *);
    virtual void o6();
    virtual void setMat(int);
    virtual void o8();
    virtual void o9();
    virtual void o10();
    virtual void o11();
    virtual void o12();
    virtual void o13();
    virtual void o14();
    virtual void o15();
    virtual void o16();
    virtual void o17();
    virtual void o18();
    virtual void o19();
    virtual void end();
};

struct Singleton {
    virtual void q0();
    virtual void q1();
    virtual void q2();
    virtual void q3();
    virtual void q4();
    virtual void q5();
    virtual void q6();
    virtual void q7();
    virtual void q8();
    virtual void q9();
    virtual void q10();
    virtual void q11();
    virtual void q12();
    virtual void q13();
    virtual void q14();
    virtual void q15();
    virtual void q16();
    virtual void q17();
    virtual void q18();
    virtual void q19();
    virtual void q20();
    virtual void q21();
    virtual void q22();
    virtual void q23();
    virtual void q24();
    virtual void q25();
    virtual void q26();
    virtual void q27();
    virtual void q28();
    virtual void q29();
    virtual void q30();
    virtual void q31();
    virtual void q32();
    virtual void q33();
    virtual void q34();
    virtual void q35();
    virtual void q36();
    virtual float *get();
};

/* Look up the event object for the last slot, hand it a vector and the transform data, then end it. */
extern "C" void FUN_001d8a18(EventOwner *self)
{
    int slot = self->unk50 - 1;
    float v[4];
    float w[4];
    float u[4];
    float y[4];
    float t[4];
    float z[4];
    float *p;

    if (!(slot == 39)) { FUN_001d0468(DAT_00391f58, DAT_0039280c, DAT_00391fac, 4872); for (;;) {} }
    FUN_001c04c4(DAT_003eaad8);
    FUN_00299f90(slot, self->unkc0, 1001);
    if (!((unsigned)slot < (unsigned)self->unk50)) { FUN_001d0468(DAT_002d20e8, DAT_002d20d0, DAT_002d20b8, 94); for (;;) {} }
    self->current = self->table[slot];
    p = ((Singleton *)DAT_003f3450)->get();
    v[0] = p[0];
    v[1] = p[1];
    v[2] = p[2];
    v[3] = p[3];
    FUN_0002245c(t, self->unka0, v);
    u[0] = t[0];
    u[1] = t[1];
    u[2] = t[2];
    u[3] = t[3];
    FUN_00048bfc(w, u);
    FUN_000224c0(z, w, 0.5f);
    y[0] = z[0];
    y[1] = z[1];
    y[2] = z[2];
    y[3] = z[3];
    FUN_00022440(v, v, y);
    ((ObjEvent *)self->current)->setVec(v);
    ((ObjEvent *)self->current)->setMat((int)self->unka0);
    ((ObjEvent *)self->current)->end();
    FUN_001daf04((int)self, "event98");
}
