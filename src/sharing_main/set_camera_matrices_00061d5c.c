/* HSTMATCH module=hstp_trans_main.prx start=0x00061d5c end=0x00061e34 symbol=FUN_00061d5c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: typed fields as float to emit lwc1/swc1 and typed fallback pointer to DAT_003da704; corrected by an AI agent (Claude Code, claude-opus-5-6): typed camera and parameters; the view is set by an inline function that picks the current camera itself; exact match verified; names and types await human review. */
#include "hst/shop_scene.h"
#include "hst/vec.h"

typedef struct CameraParams {
    char pad00[0x20];
    Float4 up;
    Float4 at;
    Float4 eye;
    char pad50[0x30];
    float fov, near_z, far_z;
} CameraParams;

extern ShopCamera *DAT_003da704;
extern float FUN_0000c018(float angle);

/* Sets the three vectors of the view. */
static inline void SetView(ShopCamera *camera, const Float4 *at, const Float4 *up, const Float4 *eye)
{
    if (camera == 0) {
        camera = DAT_003da704;
    }
    camera->vec1e0[0] = at->x;
    camera->vec1e0[1] = at->y;
    camera->vec1e0[2] = at->z;
    camera->vec1e0[3] = at->w;

    camera->up[0] = up->x;
    camera->up[1] = up->y;
    camera->up[2] = up->z;
    camera->up[3] = up->w;

    camera->vec1d0[0] = eye->x;
    camera->vec1d0[1] = eye->y;
    camera->vec1d0[2] = eye->z;
    camera->vec1d0[3] = eye->w;
}

void FUN_00061d5c(const CameraParams *params, ShopCamera *camera)
{
    if (camera == 0) {
        camera = DAT_003da704;
    }

    SetView(camera, &params->at, &params->up, &params->eye);

    float f = params->fov;
    camera->fov = f;
    camera->tan_half_fov = FUN_0000c018(f * 0.008726646f);
    camera->near_z = params->near_z;
    camera->far_z = params->far_z;
}
