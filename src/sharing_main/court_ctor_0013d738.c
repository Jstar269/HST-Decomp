/* HSTMATCH module=hstp_trans_main.prx start=0x0013d738 end=0x0013d980 symbol=FUN_0013d738 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Codex, gpt-6.3-astra): initialized the five sentinel values in a loop and used the shared Court layout; exact match verified; names and types await human review. */
/* Court.cpp (file name and the g_pCourt name from the assert strings): constructor of the court object (two polymorphic
   bases: FUN_0001ec44 at +0, FUN_0014b1a4 at +0x40, vtables DAT_003b14d8 / DAT_003b14f4), registers itself as g_pCourt,
   reserves 16 entries in both lists. Debug build of the EBOOT twin src/eboot/court_ctor_00132180.c (same source, the
   assertion is kept here). */
extern void FUN_0013d9d8(const char *, ...);
extern const char DAT_003824e4[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00382510[];   /* "g_pCourt == 0" */
extern const char DAT_00382520[];   /* "Court.cpp" */
#define HST_ASSERT(cond, text, file, line) do { if (!(cond)) { FUN_0013d9d8(DAT_003824e4, text, file, line); for (;;) {} } } while (0)

#define LIST_RESERVE 16 /* entries reserved in both lists */

#include "hst/court.h"

extern char DAT_003b14d8[];
extern char DAT_003b14f4[];
extern unsigned char DAT_003e19f8;
extern Court *DAT_003e95e0;     /* g_pCourt */
extern int DAT_003eaafc;
extern unsigned char DAT_003eab04;
extern void FUN_0001ec44(Court *);
extern void FUN_0014b1a4(void *);
extern void FUN_000c78a8(RawVec *, unsigned int);
extern void FUN_00137eb8(RawVec *, unsigned int);
extern int FUN_002c7698(void);
extern void FUN_000133f4(int);
extern int FUN_0001342c(void);
extern void FUN_0013df58(Court *, int);

/* Court constructor: build both bases, clear the state, register as the global court, reserve the lists and pick the mode. */
Court *FUN_0013d738(Court *c)
{
    unsigned int m;
    RawVec *l1;
    RawVec *l2;

    FUN_0001ec44(c);
    FUN_0014b1a4(&c->vptr1);
    c->vptr = DAT_003b14d8;
    c->vptr1 = DAT_003b14f4;
    c->unk1360 = 1;
    c->mode = 1;
    c->unk1368 = 0;
    c->unk136c = 0;
    for (int i = 0; i < 5; ++i)
        c->unk1370[i] = -1;
    c->unk1384[0] = 0;
    c->unk1384[1] = 0;
    c->vec138c.data = 0;
    c->vec138c.size = 0;
    c->vec138c.capacity = 0;
    c->vec1398.data = 0;
    c->vec1398.size = 0;
    c->vec1398.capacity = 0;
    c->vec13a4.data = 0;
    c->vec13a4.size = 0;
    c->vec13a4.capacity = 0;
    c->vec13b0.data = 0;
    c->vec13b0.size = 0;
    c->vec13b0.capacity = 0;
    c->vec13bc.data = 0;
    c->vec13bc.size = 0;
    c->vec13bc.capacity = 0;
    c->vec13cc.data = 0;
    c->vec13cc.size = 0;
    c->vec13cc.capacity = 0;
    c->vec13d8.data = 0;
    c->vec13d8.size = 0;
    c->vec13d8.capacity = 0;
    c->vec13e4.data = 0;
    c->vec13e4.size = 0;
    c->vec13e4.capacity = 0;
    c->vec13f0.data = 0;
    c->vec13f0.size = 0;
    c->vec13f0.capacity = 0;
    l1 = &c->list13fc;
    l1->data = 0;
    l1->size = 0;
    l1->capacity = 0;
    c->vec1408.data = 0;
    c->vec1408.size = 0;
    c->vec1408.capacity = 0;
    c->unk1414 = 1;
    c->unk1415 = 1;
    c->unk1418 = 0;
    c->unk141c = 0;
    c->unk141d = 1;
    c->unk141e = 0;
    c->unk141f = 1;
    c->unk142c = 0;
    l2 = &c->list1430;
    l2->data = 0;
    l2->size = 0;
    l2->capacity = 0;
    c->unk143c = 0;
    c->unk1440 = 1;
    c->unk1444 = 0;
    c->unk1448 = -1;
    c->unk144c = -1;
    c->vec1450.data = 0;
    c->vec1450.size = 0;
    c->vec1450.capacity = 0;
    c->unk145c = -1;
    c->unk14b0 = 0;
    c->unk14b1 = 0;
    c->unk14b2 = 0;
    c->unk14b4 = 0;
    HST_ASSERT(DAT_003e95e0 == 0, DAT_00382510, DAT_00382520, 157);
    DAT_003e95e0 = c;
    if (c->list13fc.capacity < LIST_RESERVE) {
        FUN_000c78a8(&c->list13fc, LIST_RESERVE);
    }
    if (c->list1430.capacity < LIST_RESERVE) {
        FUN_00137eb8(&c->list1430, LIST_RESERVE);
    }
    if (DAT_003e19f8 != 0) {
        c->unk1360 = DAT_003eaafc;
    } else {
        FUN_000133f4(FUN_002c7698());
        c->unk1360 = FUN_0001342c();
    }
    m = DAT_003eab04;
    c->mode = m;
    if (m == 0 || m - 10 < 3) {
        c->mode = 1;
    }
    FUN_0013df58(c, c->mode);
    c->unk13c8 = 0;
    return c;
}
