/* HSTMATCH module=hstp_trans_main.prx start=0x0001d5e4 end=0x0001d84c symbol=FUN_0001d5e4 lang=c++ */
/* Clone of src/eboot/matrix_from_direction_0001d998.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane fm11); exact match verified; names and types await human review. */
/* Rotation matrix whose z axis is the given direction; near the vertical it turns about the x axis instead. */
#pragma inline_depth(8)
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));
struct Mat4 {
    Vec4 row[4];
    Mat4() {}
    Mat4(const Vec4 &a, const Vec4 &b, const Vec4 &c, const Vec4 &d) { row[0] = a; row[1] = b; row[2] = c; row[3] = d; }
};
struct Mat44 {
    float m[4][4];
};
extern "C" {
extern Vec4 DAT_002cc260; /* x axis */
Vec4 FUN_00022520(const Vec4 &a, const Vec4 &b); /* cross product */
Vec4 FUN_00022540(const Vec4 &v);                /* unit vector */
void FUN_0004d5f0(Mat4 *out, float angle, const Vec4 &axis); /* rotation about an axis */
}
static inline Vec4 Direction(const Vec4 &v)
{
    Vec4 unit = FUN_00022540(v);
    unit.w = 0.0f;
    return unit;
}
static inline Vec4 Cross(const Vec4 &a, const Vec4 &b)
{
    Vec4 product = FUN_00022520(a, b);
    return product;
}
static inline float Abs(const float &a)
{
    float v = a;
    if (v < 0.0f)
        v = -v;
    return v;
}

extern "C" Mat4 FUN_0001d5e4(const Vec4 &direction)
{
    Mat4 result;
    Vec4 y;
    Vec4 x;
    Vec4 z;
    z = Direction(direction);
    if (Abs(z.y) < 0.999999f) {
        Vec4 up(0.0f, 1.0f, 0.0f, 0.0f);
        x = Cross(up, z);
        y = Cross(z, x);
        x = Direction(x);
        y = Direction(y);
        result.row[0] = x;
        result.row[1] = y;
        result.row[2] = z;
        result.row[3] = Vec4(0.0f, 0.0f, 0.0f, 1.0f);
    } else {
        FUN_0004d5f0(&result, z.y < 0.0f ? 1.5707964f : -1.5707964f, DAT_002cc260);
    }
    return result;
}
