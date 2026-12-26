/* The spectators in the stands of a court (0x266fd4 to 0x2692cc): flat figures that face the eye, clap and sway. */
#ifndef HST_GALLERY_H
#define HST_GALLERY_H

struct BillboardVector {
    float x, y, z, w;
    BillboardVector() {}
    BillboardVector(float x0, float y0, float z0, float w0) : x(x0), y(y0), z(z0), w(w0) {}
    BillboardVector(const BillboardVector &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
} __attribute__((aligned(16)));

struct Model;
struct Rig;
struct Textures;

/* Pictures of a spectator, the slots of its texture animation. */
enum { GALLERY_FRONT, GALLERY_BACK, GALLERY_DOWN, GALLERY_CLAP };

struct GalleryBody {
    virtual void m0();
    virtual void SetModel(Model *);
    char pad004[0x8c - 4];
    Rig *rig;              /* 0x8c */
    char pad090[0xc0 - 0x90];
    unsigned char loops;   /* 0xc0 */
    char pad0c1[3];
    float speed;           /* 0xc4 */
    char pad0c8[0xd0 - 0xc8];
    float step;            /* 0xd0 0.0f while the animation stands still */
    char pad0d4[0x1b0 - 0xd4];
};

struct Spectator {
    BillboardVector origin; /* 0x00 */
    BillboardVector pos;   /* 0x10 */
    int tick;              /* 0x20 of the shake */
    GalleryBody *anim;     /* 0x24 */
    Textures *textures;    /* 0x28 */
};

template <class T> struct PtrVec {
    T **data;
    unsigned size;
    unsigned cap;
    T *&operator[](unsigned i) { return data[i]; }
};

struct Gallery {
    char pad00[0x3c];
    int state;             /* 0x3c */
    char pad40[0x48 - 0x40];
    int down;              /* 0x48 spectators that went down since the state began */
    unsigned char on;      /* 0x4c */
    char pad4d[3];
    PtrVec<Spectator> items; /* 0x50 */
    float lo, hi;          /* 0x5c */
    unsigned char hidden;  /* 0x64 */
    unsigned char still;   /* 0x65 */
};

#endif
