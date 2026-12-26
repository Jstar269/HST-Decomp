/* HSTMATCH module=hstp_trans_main.prx start=0x00135ed8 end=0x00136094 symbol=FUN_00135ed8 lang=c++ */
/* Clone of src/eboot/angle_step_0012aa6c.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly, revising the sw1 angle-step draft; exact match verified; names and types await human review. */
#include "hst/player_slot.h"

struct MotionTransform;

extern "C" {
    extern Mat4 DAT_002cc260;
    extern float DAT_00381434;
    float fabsf(float);
    Mat4 *mat4_rot_y_004d2cc(Mat4 *, const Mat4 *, float);
    Mat4 *mat4_copy_004d270(Mat4 *, const Mat4 *, const Float4 *);
    void FUN_00095358(MotionTransform *, const Mat4 *);
};

/* The position and orientation fields of the moving object. */
struct MotionTransform {
    /* The preceding virtual methods and their signatures remain unidentified. */
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80(const void *);

    char pad04[0x1b0 - 4];
    Float4 position;
    Float4 previous;
    char pad1d0[0x1e4 - 0x1d0];
    float yaw;
    float targetYaw;

    void ApplyTransform() {
        Mat4 matrix;
        mat4_rot_y_004d2cc(&matrix, &DAT_002cc260, yaw);
        mat4_copy_004d270(&matrix, &matrix, &position);
        FUN_00095358(this, &matrix);
    }
};

static inline void UpdateYaw(MotionTransform *self)
{
    const float pi = 3.1415927f;
    const float turn = 2.0f * pi;
    float current = self->yaw;
    float target = self->targetYaw;

    /* Bring the pair onto the same side of the wrap before clamping their separation. */
    if (target >= 0.0f && current < 0.0f && target - current > pi) {
        current += turn;
    } else if (target < 0.0f) {
        if (current >= 0.0f && current - target > pi)
            target += turn;
    }

    float delta = current - target;
    float limit = DAT_00381434;
    if (fabsf(delta) > limit) {
        float offset = delta < 0.0f ? -limit : limit;
        current = target + offset;
    }
    if (current > pi)
        current -= turn;
    self->yaw = current;
}

static inline void CopyPosition(Float4 &to, const Float4 &from)
{
    to.x = from.x;
    to.y = from.y;
    to.z = from.z;
    to.w = from.w;
}

extern "C" void FUN_00135ed8(MotionTransform *self, const Float4 *newPosition, const void *arg)
{
    CopyPosition(self->previous, self->position);
    CopyPosition(self->position, *newPosition);
    self->v80(arg);
    UpdateYaw(self);
    self->ApplyTransform();
}
