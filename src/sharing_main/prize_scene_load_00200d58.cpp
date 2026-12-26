/* HSTMATCH module=hstp_trans_main.prx start=0x00200d58 end=0x0020139c symbol=FUN_00200d58 lang=c++ */
/* Reconstruction by an AI agent: port of prize_scene_load_001f2954.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
typedef unsigned char u8;

enum { PLAYER_COUNT = 4, MOTION_COUNT = 10, WORK_SIZE = 0x100000, eMT_RESULT_NUM = 6 };

struct Body;
struct SaveMenu;
struct ScreenSet;

struct Track {
    char pad000[0x171];
    u8 kind;               /* 0x171 */
};

struct Skeleton {
    char pad000[0x8c];
    int mode;              /* 0x08c */
    char pad090[0x1b4 - 0x90];
    int id;                /* 0x1b4 */
};

struct Model {
    char pad00[0x50];
    Skeleton *skeleton;    /* 0x50 */
    char pad54[4];
    Body *body;            /* 0x58 */
    Track *track;          /* 0x5c */
    Track *track2;         /* 0x60 */
    Body *body2;           /* 0x64 */
};

struct Player {
    char pad000[0x144];
    int side;              /* 0x144 */
    char pad148[0x5bc - 0x148];
    Model *model;          /* 0x5bc */
};

struct Game {
    char pad00[0x70];
    Player *player[PLAYER_COUNT]; /* 0x70 */
    char pad80[0xa8 - 0x80];
    void *sound;           /* 0xa8 */
};

struct Motion {
    void *anim;
    void *face;
    void *camera;
    void Clear() { anim = 0; face = 0; camera = 0; }
};

/* Clears the motions from `m` up to `end`; there is always at least one. */
static inline void ClearAll(Motion *m, Motion *end)
{
    do {
        m->Clear();
        m++;
    } while (m < end);
}

struct MotionSet;

struct Stage {
    char pad00[0xea];
    u8 unkea;              /* 0xea */
    char padeb[5];
    char from[16];         /* 0xf0 */
    char to[16];           /* 0x100 */
};

struct Prize {
    char pad0000[0x39c];
    void *m_binderBuffer;  /* 0x39c */
    Model *model[PLAYER_COUNT];      /* 0x3a0 */
    MotionSet *motion[PLAYER_COUNT]; /* 0x3b0 */
    char pad03c0[4];
    Model *own;            /* 0x3c4 */
    Model *other;          /* 0x3c8 */
    int player;            /* 0x3cc */
    int partner;           /* 0x3d0 */
    char pad03d4[0x510 - 0x3d4];
    ScreenSet *screens;    /* 0x510 */
    char pad0514[0x524 - 0x514];
    int result;            /* 0x524 */
    char pad0528[0x584 - 0x528];
    Stage *stage;          /* 0x584 */
    char pad0588[0x58d - 0x588];
    u8 unk58d;             /* 0x58d */
};

#define ASSERT(cond, text, line)                                    \
    if (!(cond)) {                                                  \
        FUN_001fbc18(DAT_003963d4, text, DAT_00396428, line);       \
        for (;;) {                                                  \
        }                                                           \
    }

extern "C" {
extern const char DAT_003963d4[];       /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00396428[];       /* "prize.cpp" */
extern const char DAT_0039682c[];       /* "m_binderBuffer" */
extern const char DAT_00396878[];       /* "pMyPlayer" */
extern const char DAT_00396884[];       /* "0 <= result && result < eMT_RESULT_NUM" */
void FUN_001fbc18(...);
extern Game *DAT_003e19f0;
extern char DAT_003b3e6c[], DAT_003b7ebc[];
extern const char DAT_0039683c[], DAT_0039685c[]; /* names of the scene's packages */
extern int DAT_003ea914;
extern void *DAT_003da704;
void *FUN_00000bcc(unsigned);
void *FUN_00010184(int, int);
void FUN_0001bb2c(void *, void *, int);
void FUN_0001c5f4(void *, const char *);
void FUN_0001c684(void *, int, const char *);
void FUN_0001c73c(void *);
void FUN_0001ef34(Prize *, void *);
void FUN_00058090(Body *, int, void *, int);
void FUN_0005d9a4(void *, int, void *, void *);
void FUN_0005fb08(Skeleton *, int, void *);
Player *FUN_00089f84(Game *);
void FUN_000938e0(Model *, int);
SaveMenu *FUN_0019c784(void *);
void FUN_001c33f4(void *);
ScreenSet *FUN_001eb67c(void *);
void FUN_001ee7f8(ScreenSet *);
void FUN_001ee96c(ScreenSet *);
void FUN_001eec00(ScreenSet *, int);
void FUN_001eecd4(ScreenSet *, int);
void FUN_001fb5ec(Stage *);
void FUN_001fc238(MotionSet *, int, int, int);
void FUN_0020139c(Prize *);
}

/* Motions, faces and cameras of one character. */
struct MotionSet {
    Motion own[MOTION_COUNT];     /* 0x00 */
    Motion partner[MOTION_COUNT]; /* 0x78 */
    u8 kind;               /* 0xf0 */
    u8 kind2;
    u8 unkf2;

    void Init(int slot, int id, int mode)
    {
        ClearAll(own, &own[MOTION_COUNT]);
        ClearAll(partner, &partner[MOTION_COUNT]);
        FUN_001fc238(this, slot, id, mode);
    }
};

/* Loads what the result scene shows: the save menu, the screens, and the motions of the characters of the own side. */
extern "C" void FUN_00200d58(Prize *self)
{
    FUN_0020139c(self);
    if (!self->m_binderBuffer) {
        self->m_binderBuffer = FUN_00010184(64, WORK_SIZE);
        ASSERT(self->m_binderBuffer, DAT_0039682c, 3834)
        FUN_0001bb2c(DAT_003b3e6c, self->m_binderBuffer, WORK_SIZE);
    }
    void *sound = DAT_003e19f0->sound;
    FUN_0001c5f4(DAT_003b7ebc, DAT_0039683c);
    if (!DAT_003ea914) {
        void *p = FUN_00000bcc(64);
        if (p)
            p = FUN_0019c784(p);
        FUN_0001ef34(self, p);
    }
    FUN_0001c73c(DAT_003b7ebc);
    FUN_0001c684(DAT_003b7ebc, 1, DAT_0039685c);
    if (sound)
        FUN_001c33f4(sound);
    FUN_001fb5ec(self->stage);
    void *mem = FUN_00000bcc(0x28bc);
    if (mem)
        mem = FUN_001eb67c(mem);
    self->screens = (ScreenSet *)mem;
    FUN_001ee7f8(self->screens);
    FUN_0001c73c(DAT_003b7ebc);
    Player *pMyPlayer = FUN_00089f84(DAT_003e19f0);
    ASSERT(pMyPlayer, DAT_00396878, 3895)
    self->own = pMyPlayer->model;
    int team = pMyPlayer->side;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        Player *player = DAT_003e19f0->player[i];
        int side = -1;
        if (self->unk58d && i == 2) {
            side = team;
            if (!player)
                player = DAT_003e19f0->player[1];
        } else if (player) {
            side = player->side;
        }
        if (player && side == team) {
            self->model[i] = player->model;
            FUN_000938e0(self->model[i], 1);
            if (self->model[i] == self->own) {
                self->player = i;
            } else if (self->model[i] != self->own) {
                self->other = self->model[i];
                self->partner = i;
            }
            Skeleton *skeleton = self->model[i]->skeleton;
            int id = skeleton->id;
            MotionSet *motion;
            if ((motion = (MotionSet *)FUN_00000bcc(sizeof(MotionSet))) != 0)
                motion->Init(i, id, skeleton->mode);
            self->motion[i] = motion;
            Model *model = self->model[i];
            motion->kind = 0;
            motion->kind2 = 0;
            motion->unkf2 = 0;
            if (model->track)
                motion->kind = model->track->kind;
            if (model->track2)
                motion->kind2 = model->track2->kind;
            Body *body = self->model[i]->body;
            Body *body2 = self->model[i]->body2;
            MotionSet *set = self->motion[i];
            ASSERT(0 <= self->result && self->result < eMT_RESULT_NUM, DAT_00396884, 728)
            for (int j = 0; j < MOTION_COUNT; j++) {
                FUN_00058090(body, j, set->own[j].anim, 0);
                FUN_00058090(body2, j, set->own[j].anim, 0);
                FUN_0005fb08(skeleton, j, set->own[j].face);
            }
        }
    }
    Stage *stage = self->stage;
    if (stage->unkea) {
        FUN_0005d9a4(DAT_003da704, 0, stage->from, stage->to);
        stage->unkea = 1;
    }
    FUN_001ee96c(self->screens);
    FUN_001eec00(self->screens, 0);
    FUN_001eecd4(self->screens, self->result);
    FUN_0001ef34(self, self->screens);
}
