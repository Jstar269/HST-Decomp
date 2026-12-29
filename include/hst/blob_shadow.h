/* Blob shadow under a bone or the ball (the 0x6e000 sources). */
#ifndef HST_BLOB_SHADOW_H
#define HST_BLOB_SHADOW_H

typedef struct BlobShadow {
  int quad;                        /* 0x00 */
  void *inner;                     /* 0x04 */
} BlobShadow;

#endif
