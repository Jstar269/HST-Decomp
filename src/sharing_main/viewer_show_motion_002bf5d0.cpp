/* HSTMATCH module=hstp_trans_main.prx start=0x002bf5d0 end=0x002bf720 symbol=FUN_002bf5d0 lang=c++ */
/* Clone of src/eboot/viewer_show_motion_002afb80.cpp (hstclone.py tag r25b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8, Claude Opus 5.6); exact match verified; names and types await human review. */

#define FADE_MARGIN 20.0f
#define MOTION_NONE 0

struct Camera;
struct Owner;

/* Motion data that is shown by the viewer. */
struct MotionData {
    char pad00[0x2f];
    signed char kind;       /* 0x2f */
};

struct ObserverList;

struct Viewer {
    char pad000[0x3c];
    int observers;          /* 0x3c */
    char pad040[0x90 - 0x40];
    char paused;            /* 0x90 */
    char pad091[0x4b0 - 0x91];
};

struct Vec4 {
    float x, y, z, w;

    Vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
} __attribute__((aligned(16)));

extern "C" {
extern float DAT_003ac028;          /* end frame */
extern int DAT_003ac054;            /* frames of the blend */
extern Camera *DAT_003daec4;
extern Viewer *DAT_003f4918;
void *FUN_00000bcc(unsigned size);
void FUN_0006433c(Camera *self, float frame);
void FUN_000646f4(Camera *self, const Vec4 *from, const Vec4 *to, float blend, float rate, int a, int b, int c);
void FUN_00108f54(int *observers, int event);
Viewer *FUN_002bf7c0(void *memory, Owner *owner);
void FUN_002bfa2c(Viewer *self, MotionData *data);
}

static inline bool IsPlayable(const MotionData *data)
{
    switch (data->kind) {
    case MOTION_NONE:
        return false;
    default:
        return true;
    }
}

/* Shows a motion in the viewer, which is made on the first call. */
extern "C" int FUN_002bf5d0(Owner *self, MotionData *data)
{
    if (data != 0 && !IsPlayable(data)) {
        return 0;
    }
    if (DAT_003f4918 == 0) {
        void *memory = FUN_00000bcc(sizeof(Viewer));
        if (memory != 0) {
            memory = FUN_002bf7c0(memory, self);
        }
        DAT_003f4918 = (Viewer *)memory;
        FUN_002bfa2c(DAT_003f4918, data);
        FUN_00108f54(&DAT_003f4918->observers, 0);
        return 1;
    }
    FUN_002bfa2c(DAT_003f4918, data);
    FUN_00108f54(&DAT_003f4918->observers, 0);
    DAT_003f4918->paused = 0;
    FUN_0006433c(DAT_003daec4, DAT_003ac028 - FADE_MARGIN);
    FUN_000646f4(DAT_003daec4, &Vec4(0.0f, 0.0f, 0.0f, 0.5f), &Vec4(0.0f, 0.0f, 0.0f, 0.5f), (float)DAT_003ac054, -1.0f, -1, 0, 0);
    return 1;
}
