/* HSTMATCH module=hstp_trans_main.prx start=0x00201ca4 end=0x00201ef0 symbol=FUN_00201ca4 lang=c++ helpers=FUN_001fbc18@0x001fbc18-0x001fbc44 */
/* Clone of src/eboot/motion_start_001f37e4.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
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
extern const MotionSetup DAT_002d92dc[];
extern const char DAT_003968b8[];   /* "Motion%d\n" */
extern unsigned DAT_003ba2c8;       /* random seed */
void FUN_000587ac(Animation *self, int part, int motion, float start);
void FUN_00058b84(Animation *self, int face);
void FUN_00059ac0(Animation *self, bool loops, int part);
void FUN_00059ba8(Animation *self, int part, float weight);
void FUN_00059c1c(Animation *self, float start, int part);
void FUN_00059d68(Animation *self, int part);
void FUN_0005ff00(Animation *self, float start);
void FUN_00093d10(Model *self, int motion, bool loops, float start, int part);
void FUN_00095080(Model *self, int on, const unsigned char *parts, unsigned char special);
}

/* Debug log, empty in the retail game. */
extern "C" {
static void FUN_001fbc18(...)
{
}
}

static inline float Random()
{
    DAT_003ba2c8 = DAT_003ba2c8 * 0x343fd + 0x269ec3;
    return ((DAT_003ba2c8 >> 16) & 0x7fff) * (1.0f / 32768.0f);
}

/* Starts a motion of the player's model, at a random frame when asked. */
extern "C" void FUN_00201ca4(Scene *self, Model *model, FaceSetup *face, int player, int motion, int randomStart)
{
    if (model != 0) {
        bool loops = false;
        Animation *animation = model->animation;
        const MotionSetup *setup = &DAT_002d92dc[motion];
        int hasFace = setup->hasFace;
        if (model->info->kind == KIND_FIXED) {
            hasFace = 0;
        }
        if (model->Motion() != MOTION_IDLE || motion != MOTION_IDLE) {
            if (hasFace) {
                FUN_00095080(model, 1, face->parts, face->special);
            } else {
                FUN_00058b84(animation, 0);
            }
            if (setup->loops == 1) {
                loops = true;
            }
            float start = setup->start;
            if (randomStart) {
                start += MAX_RANDOM_START * Random();
            }
            FUN_00093d10(model, motion, loops, start, 0);
            if (animation != 0) {
                FUN_000587ac(animation, 0, motion, 0.0f);
                FUN_00059ac0(animation, loops, -1);
                FUN_00059ba8(animation, -1, 1.0f);
                animation->speed = 1.0f;
                FUN_00059c1c(animation, start, -1);
                FUN_0005ff00(animation, start);
                FUN_00059d68(animation, -1);
                animation->lastSpeed = animation->speed;
            }
            model->Update();
        }
        self->moved[player] = 0;
        FUN_001fbc18(DAT_003968b8, motion);
    }
}
