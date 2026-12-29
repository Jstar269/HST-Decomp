/* Small vector types shared by the sources. */
#ifndef HST_VEC_H
#define HST_VEC_H

typedef struct Float4 {
  float x, y, z, w;
} Float4;

/* 4x4 matrix as four rows. */
typedef struct Float4x4 {
  Float4 r0, r1, r2, r3;
} Float4x4;

#endif
