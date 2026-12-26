/* HSTMATCH module=EBOOT.BIN start=0x001f4900 end=0x001f4b60 symbol=FUN_001f4900 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define MAX_PLAYERS 4
#define MOTION_NONE (-1)
#define MOTION_ENTER_A 0
#define MOTION_ENTER_B 1
#define MOTION_CHEER 5
#define MOTION_WIN_A 7
#define MOTION_WIN_B 8
#define MOTION_WIN_C 9
#define MOTION_COUNT 10
#define LOOP_PART 2

/* How one of the scene's motions is played. */
struct MotionSetup {
    int loops;              /* 0x00: LOOP_PART when only a part is repeated */
    float start;            /* 0x04 */
    float loopStart;        /* 0x08 */
    float loopEnd;          /* 0x0c */
    unsigned char hasFace;  /* 0x10 */
    char pad11[3];
};

struct FaceSetup;
struct Animation;

struct MotionState {
    char pad00[0xf0];
    int motion;             /* 0xf0 */
    char padf4[0x104 - 0xf4];
    float time;             /* 0x104 */
};

struct Model {
    virtual void v0();
    virtual void Update();
    char pad04[0x50 - 0x04];
    Animation *body;        /* 0x50 */
    char pad54[4];
    MotionState *state;     /* 0x58 */
    char pad5c[0x64 - 0x5c];
    Animation *animation;   /* 0x64 */

    int Motion() const { return state != 0 ? state->motion : MOTION_NONE; }
    float Time() const { return state != 0 ? state->time : 0.0f; }
};

struct Scene {
    char pad000[0x3a0];
    Model *models[MAX_PLAYERS];     /* 0x3a0 */
    FaceSetup *faces[MAX_PLAYERS];  /* 0x3b0 */
    char pad3c0[0x3e4 - 0x3c0];
    bool moved[MAX_PLAYERS];        /* 0x3e4 */
    char pad3e8[0x524 - 0x3e8];
    int pose;                       /* 0x524 */
};

extern "C" {
extern const int DAT_002c8e2c[];    /* waiting motion for each pose */
extern const MotionSetup DAT_002c8e44[];
void FUN_00058f38(Animation *self, float start, int part);
void FUN_0005f110(Animation *self, float start);
void FUN_000937f0(Model *self, float start, int part);
bool FUN_00093b00(Model *self, int part);
void FUN_001f37e4(Scene *self, Model *model, FaceSetup *face, int player, int motion, int randomStart);
}

static inline MotionState *StateOf(const Model *model)
{
    return model != 0 ? model->state : 0;
}

static inline void Rewind(Model *model, const float &start)
{
    Animation *animation = model->animation;
    Animation *body = model->body;
    FUN_000937f0(model, start, -1);
    if (body != 0) {
        FUN_0005f110(body, start);
    }
    if (animation != 0) {
        FUN_00058f38(animation, start, -1);
    }
    model->Update();
}

/* Moves the players' motions on: back to waiting when one ends, round again for the looped ones. */
extern "C" void FUN_001f4900(Scene *self)
{
    for (int i = 0; i < MAX_PLAYERS; i++) {
        Model *model = self->models[i];
        if (model != 0) {
            int motion = model->Motion();
            if (motion >= 0 && motion < MOTION_COUNT) {
                const MotionSetup *setup = &DAT_002c8e44[motion];
                if (motion == MOTION_ENTER_A || motion == MOTION_ENTER_B) {
                    if (FUN_00093b00(model, -1)) {
                        FUN_001f37e4(self, model, self->faces[i], i, DAT_002c8e2c[self->pose], 0);
                    }
                } else if (motion == MOTION_WIN_A || motion == MOTION_WIN_B || motion == MOTION_WIN_C) {
                    if (FUN_00093b00(model, -1)) {
                        FUN_001f37e4(self, model, self->faces[i], i, MOTION_CHEER, 0);
                    }
                }
                if (setup->loops == LOOP_PART) {
                    if (!self->moved[i]) {
                        if (model->Time() >= setup->loopEnd) {
                            Rewind(model, setup->loopStart);
                        }
                    } else if (FUN_00093b00(model, -1)) {
                        for (int k = 0; k < MAX_PLAYERS; k++) {
                            if (model == 0 || model == self->models[k]) {
                                if (StateOf(self->models[k]) != 0) {
                                    FUN_001f37e4(self, self->models[k], self->faces[k], k, MOTION_CHEER, 0);
                                }
                            }
                        }
                    }
                }
            }
            model->Update();
        }
    }
}
