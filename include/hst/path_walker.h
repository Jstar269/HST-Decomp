/* A figure that walks along a list of points, and the model that it poses. C++ only. */
#ifndef HST_PATH_WALKER_H
#define HST_PATH_WALKER_H

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 x, y, z, pos;
    Mat4() {}
};

struct PointList {
    Vec4 **data;
    unsigned size;
    Vec4 *&operator[](unsigned i) { return data[i]; }
};

struct Pose {
    char pad000[0x160];
    Mat4 *mats;            /* 0x160 */
    char pad164[0x1f0 - 0x164];
    void SetMat(int i, const Mat4 &m) { mats[i] = m; }
};

struct Walker {
    char pad000[0x48];
    unsigned char aim;     /* 0x048 */
    char pad049[0x50 - 0x49];
    int count;             /* 0x050 */
    char pad054[0x60 - 0x54];
    Pose pose;             /* 0x060 */
    char pad250[0x260 - 0x250];
    int kind;              /* 0x260 */
    char pad264[0x280 - 0x264];
    Vec4 pos;              /* 0x280 */
    char pad290[0x2a0 - 0x290];
    PointList points;      /* 0x2a0 */
    char pad2a8[4];
    int mode;              /* 0x2ac */
    char pad2b0[4];
    int frames;            /* 0x2b4 of one part of the way */
    float speed;           /* 0x2b8 */
    float drop;            /* 0x2bc */
    char pad2c0[0x2c8 - 0x2c0];
    int frame;             /* 0x2c8 in the part of the way */
    int part;              /* 0x2cc */
    int savedFrame;        /* 0x2d0 */
    int savedPart;         /* 0x2d4 */
    char pad2d8[0x2f0 - 0x2d8];
    Vec4 dir;              /* 0x2f0 */
    char pad300[4];
    int bodyMat;           /* 0x304 */
    int markMat;           /* 0x308 */
};

#endif
