/* HSTMATCH module=EBOOT.BIN start=0x00205558 end=0x002059ec symbol=FUN_00205558 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (wip/t205558.c gave the control flow); exact match verified; names and types await human review. */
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
extern unsigned DAT_00310fc8;           /* random seed */
extern const char DAT_002ef6a4[];
void FUN_002059ec(const char *, int, int);
void FUN_00205b4c(MenuChara *, int);
void FUN_00092078(float blend, Model *, int motion, int loop, int channel);
bool FUN_00093b00(Model *, int);
void FUN_00057b58(float, Motion *, int, int);
void FUN_00058ddc(Motion *, int, int);
void FUN_00058ec4(float, Motion *, int);
void FUN_00058f38(Motion *, float, int);
void FUN_0005f110(float, Motion *);
void FUN_00059084(Motion *, int);
}

static inline float Random()
{
    DAT_00310fc8 = DAT_00310fc8 * 0x343fd + 0x269ec3;
    return (float)((DAT_00310fc8 >> 16) & 0x7fff) * (1.0f / 32768.0f);
}

/* Same body as FUN_002054b0. */
static inline void Play(Motion *m, int motion, int loop, float time)
{
    if (m) {
        FUN_00057b58(0.0f, m, 0, motion);
        FUN_00058ddc(m, loop, -1);
        FUN_00058ec4(1.0f, m, -1);
        m->rate = 1.0f;
        FUN_00058f38(m, time, -1);
        FUN_0005f110(time, m);
        FUN_00059084(m, -1);
        m->shownRate = m->rate;
    }
}


/* Applies a pending motion state: the looping motion starts at a random time, the others from the beginning; when the
   last one has ended the loop follows. */
extern "C" void FUN_00205558(MenuChara *self)
{
    int motion;
    if (self->next != 0) {
        FUN_002059ec(DAT_002ef6a4, self->state, self->next);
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
                FUN_00092078(5.0f * Random(), self->model, motion, 1, 0);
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
                    FUN_00092078(-1.0f, self->model, 0, 0, 0);
                    Play(self->model->motion, 0, 0, -1.0f);
                }
                FUN_00092078(-1.0f, self->model, motion, 0, 0);
                Play(self->model->motion, motion, 0, -1.0f);
                self->model->update();
            }
            break;
        }
        }
    }
    switch (self->state) {
    case MENU_MOTION_NEXT:
        if (FUN_00093b00(self->model, -1))
            FUN_00205b4c(self, MENU_MOTION_LOOP);
        break;
    }
}
