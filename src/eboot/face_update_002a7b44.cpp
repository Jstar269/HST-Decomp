/* HSTMATCH module=EBOOT.BIN start=0x002a7b44 end=0x002a7fa8 symbol=FUN_002a7b44 lang=c++ bss=0x0034b458 */
/* Reconstruction by an AI agent from the disassembly (from the near miss of lane big-20261224); exact match verified; names and types await human review. */
#include "hst/face_view.h"

#define DEG_TO_RAD 0.017453292f

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));

#pragma pack(1)
struct Row {
    float x, y, z, w;
    Row() {}
};
#pragma pack()

struct Mat4 {
    Vec4 r0, r1, r2;
    Row pos;
    Mat4() {}
};

extern "C" {
extern const Mat4 DAT_002bc410;
extern float DAT_0034b4c0, DAT_0034b4c4;
extern float DAT_00301c94, DAT_00301c98, DAT_00301c9c, DAT_00301ca0;
int FUN_00049094(int);
void FUN_0004d278(Mat4 *, const Mat4 *, float);
void FUN_0004d2cc(Mat4 *, const Mat4 *, float);
void FUN_0004d320(Mat4 *, const Mat4 *, float);
void FUN_00093484(ModelSet *, float);
void FUN_00093434(ModelSet *, const Mat4 *);
void FUN_00093750(ModelSet *, float, int, int);
void FUN_00093778(ModelSet *, int, int);
void FUN_000937a0(ModelSet *, float, int);
void FUN_00093be0(ModelSet *, int);
void FUN_00057b58(Motion *, float, int, int);
void FUN_00058ddc(Motion *, int, int);
void FUN_00058ec4(Motion *, float, int);
void FUN_00058f38(Motion *, int, float);
void FUN_0005f110(Motion *, float);
void FUN_00059084(Motion *, int);
}

static float x[3][2];                    /* by size and side; the third row is not used here */
/* Once the model is loaded, places it for its side and size and starts its motion; then draws it. */
extern "C" void FUN_002a7b44(FaceView *self)
{
    if (self->loading != 0 && FUN_00049094(0)) {
        Mat4 m;
        m.r0.x = DAT_002bc410.r0.x;
        m.r0.y = DAT_002bc410.r0.y;
        m.r0.z = DAT_002bc410.r0.z;
        m.r0.w = DAT_002bc410.r0.w;
        m.r1.x = DAT_002bc410.r1.x;
        m.r1.y = DAT_002bc410.r1.y;
        m.r1.z = DAT_002bc410.r1.z;
        m.r1.w = DAT_002bc410.r1.w;
        m.r2.x = DAT_002bc410.r2.x;
        m.r2.y = DAT_002bc410.r2.y;
        m.r2.z = DAT_002bc410.r2.z;
        m.r2.w = DAT_002bc410.r2.w;
        static Vec4 pos(0.0f, 0.4f, 1.0f, 1.0f);
        static Vec4 place[2] = {Vec4(0.0f, 0.4f, 2.2f, 1.0f), Vec4(0.0f, 0.7f, 2.2f, 1.0f)};
        m.pos = DAT_002bc410.pos;
        if (self->zoomed == 0) {
            DAT_00301c9c = DAT_00301c94;
            pos = place[0];
            pos.x = x[0][self->side];
        } else {
            DAT_00301c9c = DAT_00301c98;
            pos = place[1];
            pos.x = x[1][self->side];
        }
        FUN_0004d278(&m, &m, DEG_TO_RAD * DAT_0034b4c0);
        FUN_0004d2cc(&m, &m, DEG_TO_RAD * DAT_00301ca0);
        FUN_0004d320(&m, &m, DEG_TO_RAD * DAT_0034b4c4);
        m.pos.x = pos.x;
        m.pos.y = pos.y;
        m.pos.z = pos.z;
        m.pos.w = pos.w;
        FUN_00093484(self->model, DAT_00301c9c);
        FUN_00093434(self->model, &m);
        FUN_00093750(self->model, 0.0f, 0, self->start);
        FUN_00093778(self->model, 1, -1);
        FUN_000937a0(self->model, 1.0f, -1);
        FUN_00093be0(self->model, -1);
        Motion *motion = self->model->motion;
        if (motion != 0) {
            FUN_00057b58(motion, 0.0f, 0, self->start);
            FUN_00058ddc(motion, 1, -1);
            FUN_00058ec4(motion, 1.0f, -1);
            motion->speed = 1.0f;
            FUN_00058f38(motion, -1, -1.0f);
            FUN_0005f110(motion, -1.0f);
            FUN_00059084(motion, -1);
            motion->baseSpeed = motion->speed;
        }
        self->loading = 0;
        self->shown = 1;
    }
    if (self->loading == 0 && self->shown != 0)
        self->model->Show();
}
