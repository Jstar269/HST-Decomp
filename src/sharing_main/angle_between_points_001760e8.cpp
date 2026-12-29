/* HSTMATCH module=hstp_trans_main.prx start=0x001760e8 end=0x001761c4 symbol=FUN_001760e8 lang=c++ */
/* Clone of src/eboot/angle_between_points_00169f24.cpp (hstclone.py tag c21sn4s): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified (MATCH-PENDING matching idiom: dy is first loaded from p1->y and then overwritten by p2->y - dy, which fixes the load order and the f2/f3 numbering; 80 other forms, among them differences of vectors, inline functions for the difference and for the angle, and compound assignments, load p2->y first); names and types await human review. */
struct Vec4 { float x, y, z, w; Vec4() {} Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {} };
extern "C" void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
extern "C" float FUN_00022500(Vec4 *, Vec4 *);
extern "C" float FUN_00022e6c(float);
extern "C" float FUN_0000c6f4(float, float);
static inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_0002245c(&r, &a, &b); return r; }
extern "C" float FUN_001760e8(Vec4 *p1, Vec4 *p2) {
    Vec4 d;
    Vec4 b;
    Vec4 a;
    a = Vec4(p1->x, 0.0f, p1->z, 0.0f);
    b = Vec4(p2->x, 0.0f, p2->z, 1.0f);
    d = b - a;
    float len = FUN_00022e6c(FUN_00022500(&d, &d));
    float dy = p1->y;
    dy = p2->y - dy;
    if (dy == 0.0f)
        return 1.5707964f;
    return FUN_0000c6f4(len, dy);
}
