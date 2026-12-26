/* Parts shared by the constructors of the living things beside the court and of the spectators: the posed body, the lists of
   loaded models and motions, and the small helpers around them. */
#ifndef HST_GIMMICK_PARTS_H
#define HST_GIMMICK_PARTS_H

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
};

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Mat4() {}
    Mat4(const Mat4 &m) : r0(m.r0), r1(m.r1), r2(m.r2), r3(m.r3) {}
};

struct Model {
    char *name;
    char pad04[0x2c];
};

struct Clip {
    char pad00[0x10];
};

struct Rig {
    char pad00[8];
    void *skel;             /* 0x08 */
};

/* A body that shows one model and blends the motions of its slots. */
struct B_00056b98 {
    B_00056b98();
    virtual void v0();
    virtual void SetModel(Model *m);
    virtual void Load(const char *file, const char *folder, int a, int b, int c, int d);
    char pad004[0x88];
    Rig *rig;               /* 0x08c */
    char pad090[0x1b0 - 0x90];
};

/* Base class of everything that is drawn. */
struct B_0001f06c {
    B_0001f06c();
    virtual void v0();
    char pad04[0x38];
};

/* Text of a few characters in place, or a pointer to it. */
struct Name {
    union {
        unsigned flags;     /* bit 0: `text` is used */
        char small[8];
    };
    char *text;             /* 0x08 */
    const char *c_str() const { return flags & 1 ? text : &small[1]; }
};

template <class T> struct Vec {
    T *data;
    unsigned size;
    unsigned cap;
    T &operator[](unsigned i) { return data[i]; }
};

struct False {};

/* Picks the overload that adds one element at the end of a list. */
struct AtEnd {};

#endif
