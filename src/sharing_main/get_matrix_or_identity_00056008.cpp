/* HSTMATCH module=hstp_trans_main.prx start=0x00056008 end=0x00056160 symbol=FUN_00056008 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
struct Mat4_00056008 {
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    Mat4_00056008() {}
    Mat4_00056008(const Mat4_00056008 &o)
        : m00(o.m00), m01(o.m01), m02(o.m02), m03(o.m03), m10(o.m10), m11(o.m11), m12(o.m12), m13(o.m13),
          m20(o.m20), m21(o.m21), m22(o.m22), m23(o.m23), m30(o.m30), m31(o.m31), m32(o.m32), m33(o.m33) {}
};
struct Sub_00056008 {
    char pad[8];
    void *f8;
};
struct Obj_00056008 {
    char pad[0x8c];
    Sub_00056008 *sub;
};
extern "C" {
extern const char DAT_00376ae0[];
extern const char DAT_00376b0c[];
extern const char DAT_00376b18[];
void FUN_00055fdc(const char *, ...);
int FUN_0002fea8(void *a, int b);
Mat4_00056008 FUN_00055d60(Obj_00056008 *o, int idx);
extern const Mat4_00056008 DAT_002cc260;
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00055fdc(DAT_00376ae0, txt, DAT_00376b18, line); for (;;) {} } } while (0)

extern "C" Mat4_00056008 FUN_00056008(Obj_00056008 *o, int key)
{
    HST_ASSERT(o->sub != 0, DAT_00376b0c, 216);
    if (o->sub) {
        int idx = o->sub->f8 ? FUN_0002fea8(o->sub->f8, key) : -1;
        if (idx >= 0)
            return FUN_00055d60(o, idx);
    }
    return DAT_002cc260;
}
