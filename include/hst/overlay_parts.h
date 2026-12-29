/* The parts of the overlay object (hst/overlay_obj.h) for C++ sources: the main panel, the second panel and the marker
   row its link points to. */
#ifndef HST_OVERLAY_PARTS_H
#define HST_OVERLAY_PARTS_H

#include "hst/overlay_obj.h"

enum { OVERLAY_MARKS = 8 };

struct OverlayPartA {
    virtual void s0();
    virtual void Show();                /* slot 1 */
    char pad04[0x134 - 4];
    int count;                          /* 0x134 */
};

struct OverlayPartB {
    virtual void s0();
    virtual void Show();                /* slot 1 */
};

struct OverlayMark {
    char pad00[0x60];
    float x;                            /* 0x60 */
    float y;                            /* 0x64 */
};

/* Row of eight markers placed at one position. */
struct OverlayMarks {
    virtual void s0();
    virtual void Show();                /* slot 1 */
    char pad04[0x54 - 4];
    int x;                              /* 0x54 */
    int y;                              /* 0x58 */
    OverlayMark *mark[OVERLAY_MARKS];   /* 0x5c */
};

struct OverlayMarksRef {
    OverlayMarks *p;
};

struct MatchRules {
    char pad00[0x45];
    unsigned char doubles;              /* 0x45 */
    bool IsDoubles() const { return doubles != 0; }
    bool IsSingles() const { return !IsDoubles(); }
};

#endif
