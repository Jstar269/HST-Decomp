/* Camera of the 3D library (constructor FUN_0005b670, 0x2c0 bytes): pose, field of view, matrices and two owned tables. */
#ifndef HST_VIEW_CAMERA_H
#define HST_VIEW_CAMERA_H

#include "hst/vec.h"

typedef struct ViewCamera {
    char pad000[0x14];
    void *block;                    /* 0x014 points at unk090 */
    int countA;                     /* 0x018 entries of 8 floats */
    float *tableA;                  /* 0x01c owned */
    int countB;                     /* 0x020 entries of 16 floats */
    float *tableB;                  /* 0x024 owned */
    char pad028[0x90 - 0x28];
    char unk090[0xd0 - 0x90];       /* 0x090 */
    Float4x4 matrixA;               /* 0x0d0 */
    Float4x4 matrixB;               /* 0x110 */
    char pad150[0x1d0 - 0x150];
    Float4 position;                /* 0x1d0 */
    Float4 direction;               /* 0x1e0 */
    Float4 up;                      /* 0x1f0 */
    float fovDeg;                   /* 0x200 field of view in degrees */
    float unk204;
    float unk208;
    int unk20c;
    int unk210;
    float unk214;                   /* 0x214 tangent of half the field of view */
    char pad218[0x220 - 0x218];
    float unk220;                   /* 0x220 */
    float unk224;                   /* 0x224 */
    char pad228[0x2c0 - 0x228];
} ViewCamera;

#endif
