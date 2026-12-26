/* HSTMATCH module=hstp_trans_main.prx start=0x000c7284 end=0x000c7774 symbol=FUN_000c7284 lang=c++ */
/* Reconstruction by an AI agent: port of court_wall_hit_000c3a1c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Tests a hit against the two extra triangles of the court (another pair when the court's flag is clear), each from both sides, and marks a contact with attribute 26. */

#define ATTRIBUTE_EXTRA 26
#define NO_CONTACT 3.40282347e+38f

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vec4 &operator=(const Vec4 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
} __attribute__((aligned(16)));

struct TriangleInfo { int word[18]; };

struct Triangle {
    Vec4 corner[3];                     /* 0x00 */
    TriangleInfo info;                  /* 0x30 */
    signed char unk78, unk79;                /* 0x78 */
    int unk7c, unk80, unk84;            /* 0x7c */
};

struct TrianglePair { Triangle triangle[2]; };

struct Hit {
    Vec4 pos;                           /* 0x00 */
    Vec4 normal;                        /* 0x10 */
    Vec4 unk20;                         /* 0x20 */
    float distance;                     /* 0x30 */
    float unk34;
    int attribute;                      /* 0x38 */
    bool IsContact() const { return NO_CONTACT != distance; }
};

struct Court {
    char pad00[0x45];
    unsigned char unk45;                /* 0x45 */
};

extern Court *DAT_003e1e84;
extern const TrianglePair DAT_002d03f0, DAT_002d0510;

extern "C" int FUN_0004db54(Vec4 *triangle, Hit *hit, int arg);

extern "C" int FUN_000c7284(int unused, Hit *hit, int arg)
{
    TrianglePair pair;

    if (DAT_003e1e84->unk45)
        pair = DAT_002d03f0;
    else
        pair = DAT_002d0510;
    for (int side = 0; side < 2; side++) {
        for (unsigned i = 0; i < 2; i++) {
            Triangle &t = pair.triangle[i];
            FUN_0004db54(t.corner, hit, arg);
            Vec4 corner = t.corner[1];
            t.corner[1] = t.corner[2];
            t.corner[2] = corner;
        }
    }
    if (hit->IsContact()) {
        hit->attribute = ATTRIBUTE_EXTRA;
        return 1;
    }
    return 0;
}
