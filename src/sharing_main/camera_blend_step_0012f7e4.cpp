/* HSTMATCH module=hstp_trans_main.prx start=0x0012f7e4 end=0x0012fd6c symbol=FUN_0012f7e4 lang=c++ */
/* Reconstruction by an AI agent: port of camera_blend_step_00124610.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): name the state rows as one array; exact match verified; names and types await human review. */
/* One step of the change from one cut camera to the next: before the end of the blend time the view between both cameras
   (after the blend kind of the state row) goes to the game camera, afterwards the new camera itself. */
#include "hst/actor_state.h"
#pragma inline_depth(8)

#define ENV_FREE_CAMERA 3
#define ROW_ALWAYS_BLENDS 60
#define BLEND_EASE_OUT 1
#define BLEND_CUBIC 2
#define BLEND_ROWS 3        /* blends the table rows instead of the views */

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));

struct Camera {
    char pad000[0x1d0];
    Vec4 eye;               /* 0x1d0 */
    Vec4 forward;           /* 0x1e0 */
};

struct CameraView {
    virtual ~CameraView();
    virtual void Apply(Camera *);
    char pad04[0x40 - 4];
    Vec4 eye;               /* 0x40 */
    char pad50[0x10];
    Vec4 target;            /* 0x60 */
    char pad70[0x20];
    StateRow **slot;        /* 0x90 in the cut cameras, not part of a plain view */
};

/* Storage of a plain view, constructed and destroyed by hand. */
struct ViewStorage {
    char bytes[0x90];
} __attribute__((aligned(16)));

struct CutEnv {
    char pad00[0x8c];
    int mode;               /* 0x8c */
};

extern Camera *DAT_003da704;
extern CutEnv *DAT_003e95c4;
extern StateRow DAT_003e48c4[];
extern const float DAT_003811c4;  /* 0 */
extern const float DAT_003811c8;  /* 1 */

extern "C" {
void FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_000224c0(Vec4 *, const Vec4 *, float);
float FUN_00022500(const Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
void *FUN_00000bcc(unsigned);
float FUN_0000ce54(float, float);       /* powf */
void *FUN_00061cb0(void *);
void FUN_00061d00(void *, short);
void FUN_00062160(CameraView *, Camera *);
void FUN_0012fdcc(ActorState *, int, StateRow *);
CameraView *FUN_001303f4(ActorState *);
CameraView *FUN_001303fc(ActorState *);
void FUN_00130984(ActorState *, CameraView *);
void FUN_00131004(CameraView *, int);
void FUN_00131270(CameraView *, StateRow *);
void FUN_0017682c(CameraView *, int);
void FUN_00176e1c(StateRow *, StateRow *, StateRow *, float);
void FUN_00176fbc(CameraView *, CameraView *, CameraView *, float);
void FUN_002252e0(int, CameraView *);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022440(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_000224c0(&r, &a, s); return r; }

extern "C" void FUN_0012f7e4(ActorState *self)
{
    if (self->unk84 >= self->unk88 && DAT_003e48c4[self->stateIdx].unk4e != BLEND_ROWS &&
        (self->unk94 || DAT_003e48c4[self->stateIdx].unk46 != ROW_ALWAYS_BLENDS)) {
        FUN_00131004(FUN_001303fc(self), 1);
        FUN_00130984(self, FUN_001303fc(self));
        FUN_002252e0(self->unk54, FUN_001303fc(self));
        FUN_0017682c(FUN_001303fc(self), self->slots[1]->unk54 > 0);
        FUN_001303fc(self)->Apply(DAT_003da704);
        return;
    }
    ViewStorage storage;
    FUN_00061cb0(&storage);
    CameraView *view = (CameraView *)&storage;
    CameraView *from;
    CameraView *to;
    if (DAT_003e95c4->mode == ENV_FREE_CAMERA) {
        from = FUN_001303f4(self);
        void *mem = FUN_00000bcc(sizeof(ViewStorage));
        if (mem)
            mem = FUN_00061cb0(mem);
        to = (CameraView *)mem;
        FUN_00062160(to, DAT_003da704);
        Vec4 eye = DAT_003da704->eye;
        float distance = FUN_00022e6c(FUN_00022500(&eye, &eye));
        Vec4 ahead = DAT_003da704->forward * distance;
        ahead.w = 0.0f;
        to->target = eye + ahead;
        DAT_003e48c4[self->stateIdx].unk4e = BLEND_EASE_OUT;
    } else {
        from = FUN_001303f4(self);
        to = FUN_001303fc(self);
    }
    float t;
    switch (DAT_003e48c4[self->stateIdx].unk4e) {
    case BLEND_EASE_OUT:
    case BLEND_ROWS:
        if (self->unk84 >= self->unk88)
            t = 1.0f;
        else
            t = 1.0f - FUN_0000ce54(self->unk88 - self->unk84, 2.0f) / FUN_0000ce54(self->unk88, 2.0f);
        break;
    case BLEND_CUBIC:
        t = FUN_0000ce54(self->unk84, 3.0f) / FUN_0000ce54(self->unk88, 3.0f);
        break;
    case 4:
    case 5:
    default:
        t = 0.0f;
        break;
    }
    float blend = t < DAT_003811c4 ? DAT_003811c4 : t > DAT_003811c8 ? DAT_003811c8 : t;
    if (DAT_003e95c4->mode == ENV_FREE_CAMERA) {
        FUN_00176fbc(to, from, to, blend);
        to->Apply(DAT_003da704);
        if (to)
            delete to;
        FUN_00061d00(&storage, -1);
        return;
    }
    bool follow = false;
    if (DAT_003e48c4[self->stateIdx].unk4e == BLEND_ROWS) {
        StateRow row;
        FUN_00176e1c(&row, *FUN_001303f4(self)->slot, *FUN_001303fc(self)->slot, blend);
        FUN_0012fdcc(self, 0, &row);
        self->slots[0] = 0;
        view = (CameraView *)self->children[0];
    } else {
        follow = true;
        if (blend <= 1.0f)
            FUN_00131004(FUN_001303f4(self), 0);
        if (blend >= 0.0f)
            FUN_00131004(FUN_001303fc(self), 0);
        FUN_00176fbc(view, from, to, blend);
    }
    FUN_00130984(self, view);
    FUN_002252e0(self->unk54, view);
    FUN_0017682c(view, self->slots[1]->unk54 > 0);
    if (follow)
        FUN_00131270(view, *FUN_001303f4(self)->slot);
    view->Apply(DAT_003da704);
    FUN_00061d00(&storage, -1);
}
