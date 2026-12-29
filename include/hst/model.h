/* Model objects of the 3D library: the resource that holds a loaded file, the model that draws it and the model with a
   motion. Names provisional. */
#ifndef HST_MODEL_H
#define HST_MODEL_H

#include "hst/block_reader.h"
#include "hst/types.h"
#include "hst/vec.h"

/* A loaded model file. */
typedef struct ModelData {
    char pad00[0x10];
    BlockReader reader;         /* 0x10 slot 4 holds the bounds: centre and corner */
} ModelData;

/* Resource around a model file (constructor FUN_000535d8, 0x30 bytes). */
typedef struct ModelResource {
    char *name;                 /* 0x00 heap copy of the file name */
    int count;                  /* 0x04 */
    ModelData *data;            /* 0x08 */
    void *buf;                  /* 0x0c */
    void *obj;                  /* 0x10 */
    u8 unk14;
    char pad15[3];
    int unk18[6];               /* 0x18 */
} ModelResource;

/* A model that is drawn (constructor FUN_00054ed4, 0xa0 bytes). */
struct Model {
#ifdef __cplusplus
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void *m6();
#else
    const void *vtable;         /* 0x00 */
#endif
    char pad04[0x10 - 0x04];
    float status[4];            /* 0x10 set by FUN_00055034; used while the first is not negative */
    float unk20;                /* 0x20 */
    float unk24;
    float unk28;
    float unk2c;
    Float4x4 matrix;            /* 0x30 r3 is the position */
    char pad70[0x80 - 0x70];
    float rate;                 /* 0x80 */
    float percent;              /* 0x84 */
    float scale;                /* 0x88 percent / 100 */
    ModelResource *resource;    /* 0x8c */
    u8 unk90;                   /* 0x90 */
    char pad91[3];
    float unk94;                /* 0x94 */
    char pad98[0xa0 - 0x98];
};
#ifndef __cplusplus
typedef struct Model Model;
#endif

/* A motion (constructor FUN_0005d638, 0x14 bytes): the tracks of its file and its length in frames. */
typedef struct Motion {
    void *file;                 /* 0x00 */
    void **tracks;              /* 0x04 growable table */
    unsigned count;             /* 0x08 tracks in use */
    unsigned capacity;          /* 0x0c */
    float length;               /* 0x10 */
} Motion;

/* Model with a motion (constructor FUN_0005eaa8). */
typedef struct MotionModel {
#ifdef __cplusplus
    Model model;
#else
    struct Model model;         /* 0x00 base */
#endif
    int unka0;                  /* 0xa0 -1 at first */
    Motion *motion;             /* 0xa4 */
    int *values;                /* 0xa8 growable table: element storage */
    unsigned count;             /* 0xac elements in use */
    unsigned capacity;          /* 0xb0 elements allocated */
    unsigned *bits;             /* 0xb4 one bit for each element */
    unsigned bitCount;          /* 0xb8 */
    unsigned bitWords;          /* 0xbc words allocated for the bits */
    u8 loop;                    /* 0xc0 the time wraps at the end of the motion */
    char padc1[3];
    float unkc4;                /* 0xc4 1 at first */
    float frame;                /* 0xc8 */
    float time;                 /* 0xcc */
    float unkd0;                /* 0xd0 */
} MotionModel;

struct NameTable;

/* Model with bones: the table of their names and the scale of each. */
typedef struct SkinModel {
#ifdef __cplusplus
    Model model;
#else
    struct Model model;         /* 0x00 base; its resource holds the bones */
#endif
    char pada0[0x168 - 0xa0];
    struct NameTable *names;    /* 0x168 */
    Float4 *scales;             /* 0x16c */
} SkinModel;

#endif
