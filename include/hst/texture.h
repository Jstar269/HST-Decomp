/* Texture object of the 3D library (constructor FUN_00050fc0): the id it has in the 3D system's table and its size. */
#ifndef HST_TEXTURE_H
#define HST_TEXTURE_H

#include "hst/types.h"

typedef struct Texture {
    const void *vtable;   /* 0x00 */
    int id;               /* 0x04 -1 while nothing is loaded */
    int width;            /* 0x08 */
    int height;           /* 0x0c */
    float invWidth;       /* 0x10 1 / width */
    float invHeight;      /* 0x14 1 / height */
    float unk18;          /* 0x18 2000 at first; the owners pass depth values */
    int unk1c;            /* 0x1c drawing mode, 0x10 to 0x12 */
    u8 unk20;             /* 0x20 */
    u8 unk21;             /* 0x21 */
    u8 unk22;             /* 0x22 */
    char pad23[1];
    int unk24[6];         /* 0x24 */
    int unk3c;            /* 0x3c */
    int unk40;            /* 0x40 */
    int unk44;            /* 0x44 */
} Texture;

#endif
