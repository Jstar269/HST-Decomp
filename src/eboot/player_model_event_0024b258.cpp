/* HSTMATCH module=EBOOT.BIN start=0x0024b258 end=0x0024b5a0 symbol=FUN_0024b258 lang=c++ */
/* Clone of src/sharing_main/player_model_event_0025b460.cpp (hstclone.py tag r25a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6, from the draft wip/event_retry_0024b258.c); exact match verified; names and types await human review. */
/* Event handler of a player model: event 8 ends the queued motion, events 14 and 22 pick the next state from the
   queued motion and its level, event 24 resets the object. */
struct Vec4 {
    float x, y, z, w;
};

struct Mat4 {
    Vec4 x, y, z, w;
};

struct Motion {
    char pad00[0xd0];
    int unkd0;                /* 0xd0 */
    char padd4[0x1b0 - 0xd4];
};

struct Info {
    char pad00[0x58];
    int limit;                /* 0x58 */
};

struct Match {
    char pad00[0x9c];
    Info *info;               /* 0x9c */
};

struct Self {
    char pad000[0x40];
    Vec4 position;            /* 0x040 */
    char pad050[0xa0 - 0x50];
    Mat4 matrix;              /* 0x0a0 */
    Motion body;              /* 0x0e0 */
    Motion face;              /* 0x290 */
    char pad440[4];
    Mat4 *shadow;             /* 0x444 */
    char pad448[0x454 - 0x448];
    int kind;                 /* 0x454 */
    int unk458;
    int motion;               /* 0x45c */
    char pad460[5];
    bool unk465;              /* 0x465 */
    char unk466;
    bool hidden;              /* 0x467 */
    char pad468[0x484 - 0x468];
    bool unk484;              /* 0x484 */
    char pad485[0x4b0 - 0x485];
    bool unk4b0;              /* 0x4b0 */
    char pad4b1[7];
    int level;                /* 0x4b8 */
    bool unk4bc;              /* 0x4bc */
    bool unk4bd;              /* 0x4bd */
    char pad4be[0x4e0 - 0x4be];
    int mode;                 /* 0x4e0 */
    char pad4e4[5];
    bool unk4e9;              /* 0x4e9 */
    char pad4ea[6];
    int unk4f0;               /* 0x4f0 */
};

extern "C" {
extern Match *DAT_003386b0;
void FUN_00055044(void *, const Mat4 *);
void FUN_00058fc0(Motion *, int);
void FUN_0005f110(Motion *, float);
void FUN_0024747c(Self *);
}

static inline int Max(int a, int b) { return a < b ? b : a; }

static inline void Hide(Self *self)
{
    self->position.y = 10.0f;
    self->matrix.w = self->position;
    FUN_00055044(&self->body, &self->matrix);
    FUN_00055044(self->shadow, &self->matrix);
    self->unk465 = false;
}

static inline void Rewind(Motion *m)
{
    FUN_00058fc0(m, -1);
    FUN_0005f110(m, 0.0f);
    m->unkd0 = 0;
}

extern "C" int FUN_0024b258(Self *self, int event)
{
    switch (event) {
    case 4:
    case 19:
        break;
    case 8:
        self->unk4e9 = false;
        self->unk4f0 = 0;
        if (self->motion >= 0 && (self->mode != 1 || self->level == 2)) {
            if (self->mode == 0) {
                self->motion = -1;
                self->mode = 1;
            } else if (self->kind != 'f' && self->kind != 'n' && self->kind != 'w') {
                Hide(self);
                self->hidden = true;
            } else if (self->kind == 'n') {
                self->motion = -1;
                self->mode = 0;
            } else {
                self->motion = -1;
            }
        } else if (self->mode == 1) {
            self->motion = -1;
        }
        self->unk4bd = false;
        self->unk4b0 = false;
        self->unk484 = true;
        break;
    case 22:
    case 14:
        if (!self->hidden) {
            if (self->motion >= 0) {
                if (self->motion > DAT_003386b0->info->limit) {
                    self->level = Max(self->level, self->mode);
                    FUN_0024747c(self);
                    if (self->level == 2) {
                        self->mode = 1;
                        self->unk4bc = true;
                    }
                } else if (self->mode == 1 && self->level != 2
                           && (self->kind == 'r' || self->kind == 'q' || self->kind == 'f')) {
                } else if (!self->hidden) {
                    if (self->level == 1 && (self->kind == 'r' || self->kind == 'q' || self->kind == 'f')) {
                        FUN_0024747c(self);
                        self->mode = 1;
                    } else {
                        Hide(self);
                    }
                }
                if (self->kind == 's') {
                    self->mode = 0;
                    Rewind(&self->body);
                }
                Rewind(&self->face);
            }
        }
        self->unk4b0 = false;
        self->unk484 = true;
        break;
    case 24:
        FUN_0024747c(self);
        self->hidden = false;
        self->motion = -1;
        self->level = 0;
        break;
    }
    return 0;
}
