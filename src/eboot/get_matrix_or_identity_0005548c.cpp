/* HSTMATCH module=EBOOT.BIN start=0x0005548c end=0x000555b4 symbol=FUN_0005548c lang=c++ */
/* Reconstruction by an AI agent: port of get_matrix_or_identity_000958c8.cpp from the other module, addresses and asserts taken from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct Mat4_0005548c {
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    Mat4_0005548c() {}
    Mat4_0005548c(const Mat4_0005548c &o)
        : m00(o.m00), m01(o.m01), m02(o.m02), m03(o.m03), m10(o.m10), m11(o.m11), m12(o.m12), m13(o.m13),
          m20(o.m20), m21(o.m21), m22(o.m22), m23(o.m23), m30(o.m30), m31(o.m31), m32(o.m32), m33(o.m33) {}
};
struct Sub_0005548c {
    char pad[8];
    void *f8;
};
struct Obj_0005548c {
    char pad[0x8c];
    Sub_0005548c *sub;
};
extern "C" int FUN_0002fe80(void *a, int b);
extern "C" Mat4_0005548c FUN_00055240(Obj_0005548c *o, int idx);
extern "C" const Mat4_0005548c DAT_002bc410;
extern "C" Mat4_0005548c FUN_0005548c(Obj_0005548c *o, int key)
{
    if (o->sub) {
        int idx = o->sub->f8 ? FUN_0002fe80(o->sub->f8, key) : -1;
        if (idx >= 0)
            return FUN_00055240(o, idx);
    }
    return DAT_002bc410;
}
