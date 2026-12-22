/* A counted set of slots, each holding two vec4 quads (the first stored negated by the setters). */
#ifndef HST_QUAD_SET_H
#define HST_QUAD_SET_H

#include "hst/vec.h"

typedef struct QuadSlot {
  Float4 negated; /* 0x00 stored as the negation of the quad passed in, returned re-negated */
  Float4 second;  /* 0x10 */
} QuadSlot;

typedef struct QuadSet {
  char pad00[0x10];
  unsigned int count; /* 0x10 highest slot index set so far plus one */
  char pad14[0x7c];
  QuadSlot slots[1];  /* 0x90 stride 0x20 */
} QuadSet;

#endif
