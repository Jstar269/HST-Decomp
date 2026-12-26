/* HSTMATCH module=EBOOT.BIN start=0x002afb80 end=0x002afcd0 symbol=FUN_002afb80 lang=c++ */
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
extern float DAT_00302e20;          /* end frame */
extern int DAT_00302e4c;            /* frames of the blend */
extern Camera *DAT_00331b84;
extern Viewer *DAT_0034b5d8;
void *FUN_00000bcc(unsigned size);
void FUN_00063478(Camera *self, float frame);
void FUN_00063830(Camera *self, const Vec4 *from, const Vec4 *to, float blend, float rate, int a, int b, int c);
void FUN_00103628(int *observers, int event);
Viewer *FUN_002afd70(void *memory, Owner *owner);
void FUN_002affdc(Viewer *self, MotionData *data);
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
extern "C" int FUN_002afb80(Owner *self, MotionData *data)
{
    if (data != 0 && !IsPlayable(data)) {
        return 0;
    }
    if (DAT_0034b5d8 == 0) {
        void *memory = FUN_00000bcc(sizeof(Viewer));
        if (memory != 0) {
            memory = FUN_002afd70(memory, self);
        }
        DAT_0034b5d8 = (Viewer *)memory;
        FUN_002affdc(DAT_0034b5d8, data);
        FUN_00103628(&DAT_0034b5d8->observers, 0);
        return 1;
    }
    FUN_002affdc(DAT_0034b5d8, data);
    FUN_00103628(&DAT_0034b5d8->observers, 0);
    DAT_0034b5d8->paused = 0;
    FUN_00063478(DAT_00331b84, DAT_00302e20 - FADE_MARGIN);
    FUN_00063830(DAT_00331b84, &Vec4(0.0f, 0.0f, 0.0f, 0.5f), &Vec4(0.0f, 0.0f, 0.0f, 0.5f), (float)DAT_00302e4c, -1.0f, -1, 0, 0);
    return 1;
}
