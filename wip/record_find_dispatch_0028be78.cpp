/* HSTMATCH module=EBOOT.BIN start=0x0028be78 end=0x0028c0cc symbol=FUN_0028be78 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/model_holder.h"

struct Vec4 {
    float x, y, z, w;
};
struct Mat4Rows {
    Vec4 r0, r1, r2, r3;
};
struct Rec {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    char pad14[0x2e - 0x14];
    char name[0x60 - 0x2e];
};
struct Range {
    Rec *beg;
    int count;
};
struct Mgr {
    char pad[0xcc];
    int fcc;
    int fd0;
    char padd4[0x17c - 0xd4];
    int f17c;
};
struct Obj {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8(int, int);
    char pad4[0x30 - 4];
    int f30;
    int f34;
    char pad38[0x5b - 0x38];
    bool f5b;
    char pad5c[0x70 - 0x5c];
    ModelHolder *holder;
    char pad74[0x1fc - 0x74];
    int effect;
};
struct Tag {};
static inline bool AtEnd(Rec *p, Rec *end, Tag)
{
    return !(p == end);
}
extern "C" {
extern Mgr *DAT_0034a114;
extern char DAT_0034179c[];
extern char DAT_002fee78[];
int FUN_00014a40(char *);
void FUN_001b28f0(void *, char *);
int FUN_0022cb40(int, int, int, int);
void FUN_00055240(Mat4Rows *, ModelHolder *, int);
void FUN_0028c204(int, Rec *, Vec4 *, float);
void FUN_0022cb04(int, int, int, int, int);
void FUN_001c6bec(Mgr *, int, int, int, int, int);
void FUN_0028c0cc(char *);
void FUN_001c7e80(Mgr *, Obj *, int);
}
extern "C" int FUN_0028be78(Range *range, Obj *obj)
{
    Tag tag;
    Mgr *g = DAT_0034a114;
    int c0 = g->fcc + 1;
    int c1 = g->fd0 + 1;
    Rec *p = range->beg;
    Rec *end = range->beg + range->count;
    int ret = 0;
    while (AtEnd(p, end, tag)) {
        if (p->f0 == c0 && p->f4 == c1 && p->fc == obj->f30 && p->f8 == obj->f34) {
            obj->m8(0, 0);
            if (FUN_00014a40(p->name) != 0)
                FUN_001b28f0(DAT_0034179c, p->name);
            float f;
            if (obj != 0) {
                ModelNode *n = obj->holder->node;
                if (n != 0)
                    f = n->item->value;
                else
                    f = 0.0f;
            } else
                f = 0.0f;
            bool ok = FUN_0022cb40(DAT_0034a114->fcc, DAT_0034a114->fd0, p->fc % 100, p->f8) != 1;
            if (!ok) {
                if (p->f10 == 1)
                    ok = !obj->f5b;
            }
            if (ok) {
                Vec4 v;
                Mat4Rows buf;
                FUN_00055240(&buf, obj->holder, obj->effect);
                v = buf.r3;
                FUN_0028c204(DAT_0034a114->f17c, p, &v, f);
                FUN_0022cb04(DAT_0034a114->fcc, DAT_0034a114->fd0, p->fc % 100, p->f8, 1);
                obj->f5b = 1;
            } else {
                FUN_001c6bec(DAT_0034a114, -1, -1, -1, (int)(6.0f + f), 0);
                FUN_0028c0cc(DAT_002fee78);
            }
            FUN_001c7e80(DAT_0034a114, obj, 1);
            ret = 1;
            break;
        }
        p++;
    }
    return ret;
}
// near miss: 18 words of 149 (lane hst-pkg-near-a, 20 compiles; was 125 differing). Everything after the head matches except the frame: this file has 112 bytes where retail has 128.
// Solved: the object is `Obj { vtable (slot 8 = m8(int,int)); +0x30/+0x34 key words; +0x5b bool; +0x70 ModelHolder *holder; +0x1fc effect }` and the float is `holder->node->item->value` (hst/model_holder.h);
// FUN_00055240 fills a Mat4Rows, whose r3 (the translation row) is copied to a Vec4 and passed to FUN_0028c204; the flags as `bool ok = FUN_0022cb40(..) != 1; if (!ok) { if (f10 == 1) ok = !obj->f5b; }`
// (retail's `xori; sltu` / `sltu; xori; andi 0xff`); the float as `if (obj != 0) { n = holder->node; if (n) f = n->item->value; else f = 0; } else f = 0;` (both likely-branch slots take `mtc1 zero`);
// `int ret = 0; while (AtEnd(..)) {..; ret = 1; break;} return ret` (retail's `move v0,zero` in the first beqz slot and shared epilogue); the string symbol is 0x002fee78.
// Open: (1) the head: retail keeps the manager in v1, reads fcc into a2, count into a0, c0 in a3 and c1 in a2; ours holds the manager in v0 and reads the range count first (16 words, all one allocation).
// (2) the frame: with `Tag()` as a temp (hst/0028c0f8 trick) the empty-struct slot lands LOWEST (sp+32), moving buf/v up by 16 (buf at 48, v at 112); retail has buf at 32, v at 96 and the spare 16 bytes at the TOP
// (sp+112). With a named `Tag tag;` the slot disappears (112-byte frame, as here). Declaration orders of buf/v (top vs block, either order) only swap which is higher.
// improved by lane hst-pkg-near-a (unreviewed): 125 -> 18 differing words
