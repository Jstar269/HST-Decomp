/* The view that the scene is drawn from, and the object that swings it around the point it looks at. */
#ifndef HST_VIEW_ORBIT_H
#define HST_VIEW_ORBIT_H

#include "hst/prize_camera.h"

/* The view that the scene is drawn from. */
typedef struct SceneView {
    char pad00[0x1d0];
    PrizeVec4 pos;     /* 0x1d0 */
    PrizeVec4 forward; /* 0x1e0 */
    PrizeVec4 up;      /* 0x1f0 */
} SceneView;

/* Swings the scene view around the point that it looks at while frames are left. */
typedef struct ViewOrbit {
    const void *vtable;
    char pad04[0x3c - 4];
    float power;  /* 0x3c */
    float angle;  /* 0x40 */
    int total;    /* 0x44 frames of the whole swing */
    int left;     /* 0x48 frames left */
} ViewOrbit;

#endif
