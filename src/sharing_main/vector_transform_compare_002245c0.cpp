/* HSTMATCH module=hstp_trans_main.prx start=0x002245c0 end=0x00224714 symbol=FUN_002245c0 lang=c++ */
/* Clone of src/eboot/vector_transform_compare_00215734.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/rig_obj.h"

struct Vec4 {
    float x, y, z, w;
};

struct Basis {
    char pad00[0x88];
    const Vec4 *axes;   /* 0x88 array of basis vectors */
};

extern Basis *DAT_003e19f0;
extern "C" void FUN_00022478(Vec4 *dst, const float *src, const void *mtx);
extern "C" void FUN_0002245c(Vec4 *dst, const float *src, const void *mtx);
extern "C" void FUN_00022520(Vec4 *dst, const Vec4 *a, const Vec4 *b);

/* Scales two basis vectors, flattens both onto the horizontal plane and compares the sign of the result's y with the sign of the object's last row x. */
extern "C" int FUN_002245c0(RigObj *self) {
    const Vec4 *axes = DAT_003e19f0->axes;
    Vec4 c2, c1, r1, i3, i2, i1, o3, o2, o1;
    i3 = axes[2];
    FUN_00022478(&o3, &i3.x, &self->scale);
    c2.x = o3.x;
    c2.y = 0;
    c2.z = o3.z;
    c2.w = o3.w;
    i1 = axes[1];
    FUN_00022478(&o1, &i1.x, &self->scale);
    i2 = o1;
    FUN_0002245c(&o2, &self->rows[3].x, &i2.x);
    c1.x = o2.x;
    c1.y = 0;
    c1.z = o2.z;
    c1.w = o2.w;
    FUN_00022520(&r1, &c1, &c2);
    return (r1.y > 0.0f) == (self->rows[3].x > 0.0f);
}
