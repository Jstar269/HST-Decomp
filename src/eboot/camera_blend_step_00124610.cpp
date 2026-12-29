/* HSTMATCH module=EBOOT.BIN start=0x00124610 end=0x00124b98 symbol=FUN_00124610 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): name the state rows as one array; exact match verified; names and types await human review. */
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

extern Camera *DAT_003313c4;
extern CutEnv *DAT_00340284;
extern StateRow DAT_0033b584[];
extern const float DAT_002da1e4;  /* 0 */
extern const float DAT_002da1e8;  /* 1 */

extern "C" {
void FUN_00022418(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022498(Vec4 *, const Vec4 *, float);
float FUN_000224d8(const Vec4 *, const Vec4 *);
float FUN_00022e44(float);
void *FUN_00000bcc(unsigned);
float FUN_0000ce3c(float, float);       /* powf */
void *FUN_00060e2c(void *);
void FUN_00060e7c(void *, short);
void FUN_000612dc(CameraView *, Camera *);
void FUN_00124bf8(ActorState *, int, StateRow *);
CameraView *FUN_00125220(ActorState *);
CameraView *FUN_00125228(ActorState *);
void FUN_00125750(ActorState *, CameraView *);
void FUN_00125dd0(CameraView *, int);
void FUN_0012603c(CameraView *, StateRow *);
void FUN_0016a668(CameraView *, int);
void FUN_0016ac58(StateRow *, StateRow *, StateRow *, float);
void FUN_0016adf8(CameraView *, CameraView *, CameraView *, float);
void FUN_002162dc(int, CameraView *);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022418(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_00022498(&r, &a, s); return r; }

extern "C" void FUN_00124610(ActorState *self)
{
    if (self->unk84 >= self->unk88 && DAT_0033b584[self->stateIdx].unk4e != BLEND_ROWS &&
        (self->unk94 || DAT_0033b584[self->stateIdx].unk46 != ROW_ALWAYS_BLENDS)) {
        FUN_00125dd0(FUN_00125228(self), 1);
        FUN_00125750(self, FUN_00125228(self));
        FUN_002162dc(self->unk54, FUN_00125228(self));
        FUN_0016a668(FUN_00125228(self), self->slots[1]->unk54 > 0);
        FUN_00125228(self)->Apply(DAT_003313c4);
        return;
    }
    ViewStorage storage;
    FUN_00060e2c(&storage);
    CameraView *view = (CameraView *)&storage;
    CameraView *from;
    CameraView *to;
    if (DAT_00340284->mode == ENV_FREE_CAMERA) {
        from = FUN_00125220(self);
        void *mem = FUN_00000bcc(sizeof(ViewStorage));
        if (mem)
            mem = FUN_00060e2c(mem);
        to = (CameraView *)mem;
        FUN_000612dc(to, DAT_003313c4);
        Vec4 eye = DAT_003313c4->eye;
        float distance = FUN_00022e44(FUN_000224d8(&eye, &eye));
        Vec4 ahead = DAT_003313c4->forward * distance;
        ahead.w = 0.0f;
        to->target = eye + ahead;
        DAT_0033b584[self->stateIdx].unk4e = BLEND_EASE_OUT;
    } else {
        from = FUN_00125220(self);
        to = FUN_00125228(self);
    }
    float t;
    switch (DAT_0033b584[self->stateIdx].unk4e) {
    case BLEND_EASE_OUT:
    case BLEND_ROWS:
        if (self->unk84 >= self->unk88)
            t = 1.0f;
        else
            t = 1.0f - FUN_0000ce3c(self->unk88 - self->unk84, 2.0f) / FUN_0000ce3c(self->unk88, 2.0f);
        break;
    case BLEND_CUBIC:
        t = FUN_0000ce3c(self->unk84, 3.0f) / FUN_0000ce3c(self->unk88, 3.0f);
        break;
    case 4:
    case 5:
    default:
        t = 0.0f;
        break;
    }
    float blend = t < DAT_002da1e4 ? DAT_002da1e4 : t > DAT_002da1e8 ? DAT_002da1e8 : t;
    if (DAT_00340284->mode == ENV_FREE_CAMERA) {
        FUN_0016adf8(to, from, to, blend);
        to->Apply(DAT_003313c4);
        if (to)
            delete to;
        FUN_00060e7c(&storage, -1);
        return;
    }
    bool follow = false;
    if (DAT_0033b584[self->stateIdx].unk4e == BLEND_ROWS) {
        StateRow row;
        FUN_0016ac58(&row, *FUN_00125220(self)->slot, *FUN_00125228(self)->slot, blend);
        FUN_00124bf8(self, 0, &row);
        self->slots[0] = 0;
        view = (CameraView *)self->children[0];
    } else {
        follow = true;
        if (blend <= 1.0f)
            FUN_00125dd0(FUN_00125220(self), 0);
        if (blend >= 0.0f)
            FUN_00125dd0(FUN_00125228(self), 0);
        FUN_0016adf8(view, from, to, blend);
    }
    FUN_00125750(self, view);
    FUN_002162dc(self->unk54, view);
    FUN_0016a668(view, self->slots[1]->unk54 > 0);
    if (follow)
        FUN_0012603c(view, *FUN_00125220(self)->slot);
    view->Apply(DAT_003313c4);
    FUN_00060e7c(&storage, -1);
}
