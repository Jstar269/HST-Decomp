#ifndef HST_SCROLL_BAR_H
#define HST_SCROLL_BAR_H
/* Vertical scroll bar made of eight sprites: two arrows, the rail and the knob (each with end caps). */
#include "hst/progress_frame.h"

struct SpriteRec {
    int a;
    int b;
    int c;
    int d;
    short x0;
    short y0;
    short x1;
    short y1;
    short s4;
    int e;
    int f;
    SpriteRec() {}
};

struct ScrollBar {
    virtual void m0();
    virtual void SetPos(int);
    char pad04[0xc];
    FramePart **parts;      /* 0x10 */
    char pad14[0x4c];
    float originX;          /* 0x60 */
    float originY;          /* 0x64 */
    char pad68[0x68];
    int railTop;            /* 0xd0 */
    int railLength;         /* 0xd4 */
    int unkd8;
    int unkdc;
    int unke0;
    FramePart *&At(unsigned i) { return parts[i]; }
};

#endif
