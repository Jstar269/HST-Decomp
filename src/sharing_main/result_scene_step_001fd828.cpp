/* HSTMATCH module=hstp_trans_main.prx start=0x001fd828 end=0x001fdc28 symbol=FUN_001fd828 lang=c++ */
/* Reconstruction by an AI agent: port of result_scene_step_001ef424.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
enum {
    MODE_5 = 5,
    NO_SOUND = -1,
    NO_MOTION = -1,
    SOUND_TOUCH = 70,
    SOUND_FANFARE = 71,
    FADE_DELAY = 30,
    LEAVE_DELAY = 37,
    STATE_4 = 4,
    STATE_14 = 14,
    STATE_15,
    STATE_16
};

struct Vec4 {
    float x, y, z, w;
};

struct Motion {
    char pad00[8];
    float length;             /* 0x08 */
};

struct MotionRef {
    Motion *motion;
};

/* One layer of an animation. */
struct Layer {
    int id;                   /* 0x00 */
    MotionRef *motion;        /* 0x04 */
    char pad08[0x14 - 8];
    float time;               /* 0x14 */
    char pad18[0x34 - 0x18];

    float Length() const { return motion ? motion->motion->length : 0.0f; }
};

struct Animator {
    char pad00[0xf0];
    Layer layers[2];          /* 0x0f0 */
    int first;                /* 0x158 */
    int last;                 /* 0x15c */

    bool IsFinished() const
    {
        for (int i = first; i <= last; i++)
            if (layers[i].time < (layers[i].motion ? layers[i].motion->motion->length : 0.0f))
                return false;
        return true;
    }
};

struct Model {
    char pad00[0x58];
    Animator *animator;       /* 0x58 */

    int MotionId() const { return animator ? animator->layers[0].id : NO_MOTION; }
    float MotionTime() const { return animator ? animator->layers[0].time : 0.0f; }
};

struct ModelRef {
    Animator *animator;
};

struct Csv;
struct Menu;
struct Panel;
struct Viewport;
struct Fader;
struct Sound;
struct Voice;

struct Player {
    char pad00[0x90];
    Csv *params;              /* 0x90 */
    char pad94[0x98 - 0x94];
    unsigned char leaving;    /* 0x98 */
    char pad99[0xf0 - 0x99];
    Vec4 plane;               /* 0xf0 */
};

struct StateSwitch {
    char pad00[8];
    int frame;                /* 0x08 */
};

struct Scene {
    char pad000[0x3c];
    StateSwitch state;        /* 0x03c */
    char pad048[0x3c0 - 0x48];
    ModelRef *prize;          /* 0x3c0 */
    Model *model;             /* 0x3c4 */
    char pad3c8[0x510 - 0x3c8];
    Menu *menu;               /* 0x510 */
    char pad514[0x521 - 0x514];
    unsigned char won;        /* 0x521 */
    char pad522[0x524 - 0x522];
    int mode;                 /* 0x524 */
    char pad528[0x558 - 0x528];
    int endFrame;             /* 0x558 */
    char pad55c[0x560 - 0x55c];
    Panel *panel;             /* 0x560 */
    char pad564[0x584 - 0x564];
    Player *player;           /* 0x584 */
    char pad588[0x596 - 0x588];
    unsigned char next16;     /* 0x596 */
    char pad597[0x5a3 - 0x597];
    unsigned char next14;     /* 0x5a3 */
    unsigned char next15;     /* 0x5a4 */
    char pad5a5[0x5b4 - 0x5a5];
    int fanfare;              /* 0x5b4 */
};

struct Game {
    char pad00[0xa8];
    Voice *voice;             /* 0xa8 */
};

extern "C" {
extern int DAT_003967b0;
extern const char DAT_003967b4[];   /* "HighTouchFrame" */
extern Viewport *DAT_003da704;
extern Fader *DAT_003daec4;
extern Game *DAT_003e19f0;
extern Sound DAT_003eaad8;
extern unsigned char DAT_003eaaf0;
void FUN_0005c85c(Viewport *, float, float, float, float, float, float);
void FUN_0005d42c(Viewport *, unsigned, const Vec4 *);
void FUN_000649e4(Fader *, float depth, int frames);
int FUN_00066a84(Csv *, const char *name, int);
int FUN_001bfc3c(Sound *, int);
void FUN_001c4f58(Voice *, int mode);
void FUN_001ee980(Menu *);
void FUN_001eec00(Menu *, int);
void FUN_00201ef0(Scene *);
void FUN_00202dcc(Scene *);
void FUN_00203184(Scene *);
void FUN_002031c4(Scene *);
void FUN_0020321c(Scene *);
void FUN_0020330c(Scene *);
void FUN_0020a040(StateSwitch *, int state, int);
void FUN_0020de38(void);
void FUN_00225d64(Panel *, int);
void FUN_00225de4(Panel *);
}

/* Result scene: sets the camera up in its first frame, plays the high touch and leaves some frames after the
   prize has finished its motion. */
extern "C" void FUN_001fd828(Scene *self)
{
    if (self->state.frame == 0) {
        self->player->leaving = 0;
        Player *player = self->player;
        FUN_0005c85c(DAT_003da704, 0.0f, 0.0f, 480.0f, 272.0f, 240.0f, 136.0f);
        FUN_0005d42c(DAT_003da704, 0, &player->plane);
        FUN_00201ef0(self);
        if (self->menu)
            FUN_001eec00(self->menu, 0);
        self->endFrame = 0;
        FUN_00225de4(self->panel);
        if (self->mode == MODE_5)
            FUN_00225d64(self->panel, 1);
        else if (!self->won)
            FUN_00225d64(self->panel, 0);
        if (DAT_003eaaf0 == 1 && self->won && self->fanfare == NO_SOUND)
            self->fanfare = FUN_001bfc3c(&DAT_003eaad8, SOUND_FANFARE);
    }
    if (self->state.frame == 1) {
        if (DAT_003eaaf0 != 1 || !self->won) {
            if (DAT_003e19f0->voice)
                FUN_001c4f58(DAT_003e19f0->voice, self->mode);
        }
        FUN_0020321c(self);
    }
    if (DAT_003967b0 == self->state.frame)
        FUN_0020330c(self);
    if (self->model) {
        if ((unsigned)self->model->MotionId() < 2) {
            float time = self->model->MotionTime();
            int touch = FUN_00066a84(self->player->params, DAT_003967b4, 1);
            if ((int)time == touch) {
                FUN_00203184(self);
                FUN_001bfc3c(&DAT_003eaad8, SOUND_TOUCH);
                if (DAT_003e19f0->voice)
                    FUN_001c4f58(DAT_003e19f0->voice, self->mode);
            }
        }
    }
    FUN_002031c4(self);
    FUN_00202dcc(self);
    if (self->endFrame == 0) {
        if (self->prize && self->prize->animator->IsFinished())
            self->endFrame = self->state.frame;
    }
    int leave = self->endFrame + LEAVE_DELAY;
    if (self->endFrame > 0) {
        if (self->next14) {
            if (leave == self->state.frame) {
                FUN_00203184(self);
                FUN_0020a040(&self->state, STATE_14, 1);
            }
        } else if (self->next16) {
            if (leave == self->state.frame) {
                FUN_00203184(self);
                FUN_0020a040(&self->state, STATE_16, 1);
            }
        } else if (self->next15) {
            if (leave == self->state.frame) {
                FUN_00203184(self);
                FUN_0020a040(&self->state, STATE_15, 1);
            }
        } else {
            int frame = self->state.frame;
            if (frame == self->endFrame + FADE_DELAY)
                FUN_000649e4(DAT_003daec4, 65535.0f, 5);
            if (frame == leave) {
                FUN_00203184(self);
                FUN_001ee980(self->menu);
                self->player->leaving = 1;
                FUN_0020a040(&self->state, STATE_4, 1);
                FUN_00225de4(self->panel);
                FUN_0020de38();
            }
        }
    }
}
