/* Fields used when adjusting the positions of two layout rectangles. */
#ifndef HST_LAYOUT_OFFSETS_H
#define HST_LAYOUT_OFFSETS_H

#include "hst/view_rect.h"

typedef struct OffsetLayout {
    char pad00[0x58];
    PaneRect *first;    /* 0x58 */
    PaneRect *second;   /* 0x5c */
    char pad60[0x0c];
    int unk6c;          /* 0x6c */
    float unk70;        /* 0x70 */
    char pad74[0x0c];
    float unk80;        /* 0x80 */
} OffsetLayout;

#ifdef __cplusplus
#include "hst/vec4_math.h"

/* First base class of a sprite layout (constructor 0xfc0a0). */
struct LayoutHead {
    const void *vtable;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    unsigned char unk1c;
    char pad1d[3];
    float limit;        /* 0x20 */
    unsigned char unk24;
    char pad25[0x30 - 0x25];
};

/* Sprite layout: its second base class, at 0x30, is its matrix. */
struct MatrixLayout : LayoutHead, Mat4 {
    int unk70;
    int unk74;
    float unk78;
    float unk7c;
    Mat4 unk80;
    unsigned int unkc0;
};
#endif

#endif
