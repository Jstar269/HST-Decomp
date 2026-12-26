/* HSTMATCH module=hstp_trans_main.prx start=0x00213dc0 end=0x00214254 symbol=FUN_00213dc0 lang=c++ */
/* Reconstruction by an AI agent: port of menu_motion_update_00205558.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#pragma inline_depth(8)
struct Motion {
    char pad00[0xc4];
    float rate;                         /* 0xc4 */
    char padc8[8];
    float shownRate;                    /* 0xd0 */
};
struct Model {
    virtual void v0();
    virtual void update();
    char pad04[0x64 - 4];
    Motion *motion;                     /* 0x64 */
};
struct MotionFile { int loaded; };

enum { MENU_MOTION_NONE, MENU_MOTION_LOOP, MENU_MOTION_START, MENU_MOTION_NEXT };

/* A character of the menus with the motions loaded for it (at most six). */
struct MenuChara {
    Model *model;                       /* 0x00 */
    char pad04[8];
    MotionFile **files;                 /* 0x0c */
    unsigned count;                     /* 0x10 */
    char pad14[0x44 - 0x14];
    int state;                          /* 0x44 */
    int next;                           /* 0x48 */
    char pad4c[0x6c - 0x4c];
    unsigned char pair;                 /* 0x6c */
    int second;                         /* 0x70 */
    bool IsLoaded(int i) const { bool r; if (i >= 0 && i < count) r = files[i]->loaded != 0; else r = false; return r; }
};

extern "C" {
extern unsigned DAT_003ba2c8;           /* random seed */
extern const char DAT_00397798[];
void FUN_00214254(const char *, int, int);
void FUN_002143b4(MenuChara *, int);
void FUN_00093d10(float blend, Model *, int motion, int loop, int channel);
bool FUN_00095a24(Model *, int);
void FUN_000587ac(float, Motion *, int, int);
void FUN_00059ac0(Motion *, int, int);
void FUN_00059ba8(float, Motion *, int);
void FUN_00059c1c(Motion *, float, int);
void FUN_0005ff00(float, Motion *);
void FUN_00059d68(Motion *, int);
}

static inline float Random()
{
    DAT_003ba2c8 = DAT_003ba2c8 * 0x343fd + 0x269ec3;
    return (float)((DAT_003ba2c8 >> 16) & 0x7fff) * (1.0f / 32768.0f);
}

/* Same body as FUN_002054b0. */
static inline void Play(Motion *m, int motion, int loop, float time)
{
    if (m) {
        FUN_000587ac(0.0f, m, 0, motion);
        FUN_00059ac0(m, loop, -1);
        FUN_00059ba8(1.0f, m, -1);
        m->rate = 1.0f;
        FUN_00059c1c(m, time, -1);
        FUN_0005ff00(time, m);
        FUN_00059d68(m, -1);
        m->shownRate = m->rate;
    }
}


/* Applies a pending motion state: the looping motion starts at a random time, the others from the beginning; when the
   last one has ended the loop follows. */
extern "C" void FUN_00213dc0(MenuChara *self)
{
    int motion;
    if (self->next != 0) {
        FUN_00214254(DAT_00397798, self->state, self->next);
        self->state = self->next;
        self->next = 0;
        switch (self->state) {
        case MENU_MOTION_LOOP: {
            if (self->pair) {
                if (self->second == 0)
                    motion = 4;
                else
                    motion = 2;
            } else {
                motion = 0;
            }
            if (self->IsLoaded(motion)) {
                FUN_00093d10(5.0f * Random(), self->model, motion, 1, 0);
                Play(self->model->motion, motion, 1, 5.0f * Random());
                self->model->update();
            }
            break;
        }
        case MENU_MOTION_START:
        case MENU_MOTION_NEXT: {
            if (self->pair) {
                if (self->second == 0)
                    motion = 5;
                else
                    motion = 3;
            } else {
                motion = 1;
            }
            if (self->IsLoaded(motion)) {
                if (self->state == MENU_MOTION_START) {
                    FUN_00093d10(-1.0f, self->model, 0, 0, 0);
                    Play(self->model->motion, 0, 0, -1.0f);
                }
                FUN_00093d10(-1.0f, self->model, motion, 0, 0);
                Play(self->model->motion, motion, 0, -1.0f);
                self->model->update();
            }
            break;
        }
        }
    }
    switch (self->state) {
    case MENU_MOTION_NEXT:
        if (FUN_00095a24(self->model, -1))
            FUN_002143b4(self, MENU_MOTION_LOOP);
        break;
    }
}
