/* HSTMATCH module=EBOOT.BIN start=0x001f37e4 end=0x001f3a30 symbol=FUN_001f37e4 lang=c++ helpers=FUN_001ef3f8@0x001ef3f8-0x001ef424 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define KIND_FIXED 6
#define MOTION_NONE (-1)
#define MOTION_IDLE 6
#define MAX_RANDOM_START 5.0f

/* How one of the scene's motions is played. */
struct MotionSetup {
    int loops;              /* 0x00: 1 when it is repeated */
    float start;            /* 0x04 */
    int unk08[2];
    unsigned char hasFace;  /* 0x10 */
    char pad11[3];
};

struct FaceSetup {
    char pad00[0xf0];
    unsigned char parts[2]; /* 0xf0 */
    unsigned char special;  /* 0xf2 */
};

struct ModelInfo {
    char pad000[0x1b4];
    int kind;               /* 0x1b4 */
};

struct MotionState {
    char pad00[0xf0];
    int motion;             /* 0xf0 */
};

struct Animation {
    char pad00[0xc4];
    float speed;            /* 0xc4 */
    char padc8[0xd0 - 0xc8];
    float lastSpeed;        /* 0xd0 */
};

struct Model {
    virtual void v0();
    virtual void Update();
    char pad04[0x50 - 0x04];
    ModelInfo *info;        /* 0x50 */
    char pad54[4];
    MotionState *state;     /* 0x58 */
    char pad5c[0x64 - 0x5c];
    Animation *animation;   /* 0x64 */

    int Motion() const { return state != 0 ? state->motion : MOTION_NONE; }
};

struct Scene {
    char pad000[0x3e4];
    unsigned char moved[4]; /* 0x3e4 */
};

extern "C" {
extern const MotionSetup DAT_002c8e44[];
extern const char DAT_002ee8c0[];   /* "Motion%d\n" */
extern unsigned DAT_00310fc8;       /* random seed */
void FUN_00057b58(Animation *self, int part, int motion, float start);
void FUN_00057f30(Animation *self, int face);
void FUN_00058ddc(Animation *self, bool loops, int part);
void FUN_00058ec4(Animation *self, int part, float weight);
void FUN_00058f38(Animation *self, float start, int part);
void FUN_00059084(Animation *self, int part);
void FUN_0005f110(Animation *self, float start);
void FUN_00092078(Model *self, int motion, bool loops, float start, int part);
void FUN_000931ec(Model *self, int on, const unsigned char *parts, unsigned char special);
}

/* Debug log, empty in the retail game. */
extern "C" {
static void FUN_001ef3f8(...)
{
}
}

static inline float Random()
{
    DAT_00310fc8 = DAT_00310fc8 * 0x343fd + 0x269ec3;
    return ((DAT_00310fc8 >> 16) & 0x7fff) * (1.0f / 32768.0f);
}

/* Starts a motion of the player's model, at a random frame when asked. */
extern "C" void FUN_001f37e4(Scene *self, Model *model, FaceSetup *face, int player, int motion, int randomStart)
{
    if (model != 0) {
        bool loops = false;
        Animation *animation = model->animation;
        const MotionSetup *setup = &DAT_002c8e44[motion];
        int hasFace = setup->hasFace;
        if (model->info->kind == KIND_FIXED) {
            hasFace = 0;
        }
        if (model->Motion() != MOTION_IDLE || motion != MOTION_IDLE) {
            if (hasFace) {
                FUN_000931ec(model, 1, face->parts, face->special);
            } else {
                FUN_00057f30(animation, 0);
            }
            if (setup->loops == 1) {
                loops = true;
            }
            float start = setup->start;
            if (randomStart) {
                start += MAX_RANDOM_START * Random();
            }
            FUN_00092078(model, motion, loops, start, 0);
            if (animation != 0) {
                FUN_00057b58(animation, 0, motion, 0.0f);
                FUN_00058ddc(animation, loops, -1);
                FUN_00058ec4(animation, -1, 1.0f);
                animation->speed = 1.0f;
                FUN_00058f38(animation, start, -1);
                FUN_0005f110(animation, start);
                FUN_00059084(animation, -1);
                animation->lastSpeed = animation->speed;
            }
            model->Update();
        }
        self->moved[player] = 0;
        FUN_001ef3f8(DAT_002ee8c0, motion);
    }
}
