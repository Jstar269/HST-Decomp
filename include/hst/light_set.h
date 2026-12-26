/* The set of up to two directional lights that the drawing code fills in. C++ only.
   The name dirLightParam and the check on the index come from the debug build (scene.cpp); the other names are ours. */
#ifndef HST_LIGHT_SET_H
#define HST_LIGHT_SET_H

#include "hst/vec4_math.h"

#define BULK_OF(a) (sizeof(a) / sizeof((a)[0]))

struct DirectionalLight {
    Vec4 direction; /* 0x00 points to the light */
    Vec4 color;     /* 0x10 */
};

struct LightSet {
    char pad00[0x10];
    unsigned count;                     /* 0x10 lights in use */
    char pad14[0x7c];
    DirectionalLight dirLightParam[2]; /* 0x90 */

    DirectionalLight (&DirLights())[2] { return dirLightParam; }
    /* Makes the set large enough for size lights. */
    void Grow(unsigned size) { count = size < count ? count : size; }
};

inline Vec4 operator-(const Vec4 &v)
{
    Vec4 r;
    r.w = -v.w;
    r.z = -v.z;
    r.y = -v.y;
    r.x = -v.x;
    return r;
}

/* Copies the four components one after the other. */
inline void CopyVec4(float *to, const float *from)
{
    *to++ = *from++;
    *to++ = *from++;
    *to++ = *from++;
    *to = *from;
}

#endif
