/* HSTMATCH module=hstp_trans_main.prx start=0x00202e90 end=0x00203128 symbol=FUN_00202e90 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */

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
extern const char DAT_003963d4[];
extern const char DAT_00396884[];
extern const char DAT_00396428[];
void FUN_001fbc18(const char *, ...);
extern const int DAT_002d92c4[];    /* waiting motion for each pose */
extern const MotionSetup DAT_002d92dc[];
void FUN_00059c1c(Animation *self, float start, int part);
void FUN_0005ff00(Animation *self, float start);
void FUN_00095714(Model *self, float start, int part);
bool FUN_00095a24(Model *self, int part);
void FUN_00201ca4(Scene *self, Model *model, FaceSetup *face, int player, int motion, int randomStart);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_001fbc18(DAT_003963d4, txt, DAT_00396428, line); for (;;) {} } } while (0)

static inline int WaitMotion(int result)
{
    HST_ASSERT(0 <= result && result < 6, DAT_00396884, 728);
    return DAT_002d92c4[result];
}

static inline MotionState *StateOf(const Model *model)
{
    return model != 0 ? model->state : 0;
}

static inline void Rewind(Model *model, const float &start)
{
    Animation *animation = model->animation;
    Animation *body = model->body;
    FUN_00095714(model, start, -1);
    if (body != 0) {
        FUN_0005ff00(body, start);
    }
    if (animation != 0) {
        FUN_00059c1c(animation, start, -1);
    }
    model->Update();
}

extern "C" void FUN_00202e90(Scene *self)
{
    for (int i = 0; i < MAX_PLAYERS; i++) {
        Model *model = self->models[i];
        if (model != 0) {
            int motion = model->Motion();
            if (motion >= 0 && motion < MOTION_COUNT) {
                const MotionSetup *setup = &DAT_002d92dc[motion];
                if (motion == MOTION_ENTER_A || motion == MOTION_ENTER_B) {
                    if (FUN_00095a24(model, -1)) {
                        FUN_00201ca4(self, model, self->faces[i], i, WaitMotion(self->pose), 0);
                    }
                } else if (motion == MOTION_WIN_A || motion == MOTION_WIN_B || motion == MOTION_WIN_C) {
                    if (FUN_00095a24(model, -1)) {
                        FUN_00201ca4(self, model, self->faces[i], i, MOTION_CHEER, 0);
                    }
                }
                if (setup->loops == LOOP_PART) {
                    if (!self->moved[i]) {
                        if (model->Time() >= setup->loopEnd) {
                            Rewind(model, setup->loopStart);
                        }
                    } else if (FUN_00095a24(model, -1)) {
                        for (int k = 0; k < MAX_PLAYERS; k++) {
                            if (model == 0 || model == self->models[k]) {
                                if (StateOf(self->models[k]) != 0) {
                                    FUN_00201ca4(self, self->models[k], self->faces[k], k, MOTION_CHEER, 0);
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
