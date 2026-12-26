/* HSTMATCH module=hstp_trans_main.prx start=0x002b72d4 end=0x002b7738 symbol=FUN_002b72d4 lang=c++ bss=0x003f47a4 */
/* Reconstruction by an AI agent: port of face_update_002a7b44.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern const Mat4 DAT_002cc260;
extern float DAT_003f4800, DAT_003f4804;
extern float DAT_003aad30, DAT_003aad34, DAT_003aad38, DAT_003aad3c;
int FUN_00048e38(int);
void FUN_0004d5f0(Mat4 *, const Mat4 *, float);
void FUN_0004d644(Mat4 *, const Mat4 *, float);
void FUN_0004d698(Mat4 *, const Mat4 *, float);
void FUN_000953a8(ModelSet *, float);
void FUN_00095358(ModelSet *, const Mat4 *);
void FUN_00095674(ModelSet *, float, int, int);
void FUN_0009569c(ModelSet *, int, int);
void FUN_000956c4(ModelSet *, float, int);
void FUN_00095b04(ModelSet *, int);
void FUN_000587ac(Motion *, float, int, int);
void FUN_00059ac0(Motion *, int, int);
void FUN_00059ba8(Motion *, float, int);
void FUN_00059c1c(Motion *, int, float);
void FUN_0005ff00(Motion *, float);
void FUN_00059d68(Motion *, int);
}

static float x[3][2];                    /* by size and side; the third row is not used here */
/* Once the model is loaded, places it for its side and size and starts its motion; then draws it. */
extern "C" void FUN_002b72d4(FaceView *self)
{
    if (self->loading != 0 && FUN_00048e38(0)) {
        Mat4 m;
        m.r0.x = DAT_002cc260.r0.x;
        m.r0.y = DAT_002cc260.r0.y;
        m.r0.z = DAT_002cc260.r0.z;
        m.r0.w = DAT_002cc260.r0.w;
        m.r1.x = DAT_002cc260.r1.x;
        m.r1.y = DAT_002cc260.r1.y;
        m.r1.z = DAT_002cc260.r1.z;
        m.r1.w = DAT_002cc260.r1.w;
        m.r2.x = DAT_002cc260.r2.x;
        m.r2.y = DAT_002cc260.r2.y;
        m.r2.z = DAT_002cc260.r2.z;
        m.r2.w = DAT_002cc260.r2.w;
        static Vec4 pos(0.0f, 0.4f, 1.0f, 1.0f);
        static Vec4 place[2] = {Vec4(0.0f, 0.4f, 2.2f, 1.0f), Vec4(0.0f, 0.7f, 2.2f, 1.0f)};
        m.pos = DAT_002cc260.pos;
        if (self->zoomed == 0) {
            DAT_003aad38 = DAT_003aad30;
            pos = place[0];
            pos.x = x[0][self->side];
        } else {
            DAT_003aad38 = DAT_003aad34;
            pos = place[1];
            pos.x = x[1][self->side];
        }
        FUN_0004d5f0(&m, &m, DEG_TO_RAD * DAT_003f4800);
        FUN_0004d644(&m, &m, DEG_TO_RAD * DAT_003aad3c);
        FUN_0004d698(&m, &m, DEG_TO_RAD * DAT_003f4804);
        m.pos.x = pos.x;
        m.pos.y = pos.y;
        m.pos.z = pos.z;
        m.pos.w = pos.w;
        FUN_000953a8(self->model, DAT_003aad38);
        FUN_00095358(self->model, &m);
        FUN_00095674(self->model, 0.0f, 0, self->start);
        FUN_0009569c(self->model, 1, -1);
        FUN_000956c4(self->model, 1.0f, -1);
        FUN_00095b04(self->model, -1);
        Motion *motion = self->model->motion;
        if (motion != 0) {
            FUN_000587ac(motion, 0.0f, 0, self->start);
            FUN_00059ac0(motion, 1, -1);
            FUN_00059ba8(motion, 1.0f, -1);
            motion->speed = 1.0f;
            FUN_00059c1c(motion, -1, -1.0f);
            FUN_0005ff00(motion, -1.0f);
            FUN_00059d68(motion, -1);
            motion->baseSpeed = motion->speed;
        }
        self->loading = 0;
        self->shown = 1;
    }
    if (self->loading == 0 && self->shown != 0)
        self->model->Show();
}
