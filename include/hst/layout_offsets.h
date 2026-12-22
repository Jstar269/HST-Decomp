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

#endif
