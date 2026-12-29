/* The 3D system object (i3d.cpp; DAT_00311170, DAT_003ba4b0 in the Sharing module). Names provisional. */
#ifndef HST_MODEL_SYSTEM_H
#define HST_MODEL_SYSTEM_H

#include "hst/types.h"
#include "hst/vec.h"

struct RenderStage;
struct ViewCamera;
struct CameraMatrices;

typedef struct ModelSystem {
    char pad00000[0x1a00c];
    struct RenderStage *stage;          /* 0x1a00c m_pRenderStage per the assert string */
    struct ViewCamera *camera;          /* 0x1a010 camera in use */
    struct CameraMatrices *matrices;    /* 0x1a014 */
    void *unk1a018;                     /* 0x1a018 */
    void *unk1a01c;                     /* 0x1a01c */
    Float4x4 view;                      /* 0x1a020 */
    Float4x4 projection;                /* 0x1a060 */
    char pad1a0a0[4];
    u32 unk1a0a4;                       /* 0x1a0a4 */
} ModelSystem;

#endif
