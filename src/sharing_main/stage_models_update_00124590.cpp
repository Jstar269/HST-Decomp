/* HSTMATCH module=hstp_trans_main.prx start=0x00124590 end=0x001248c4 symbol=FUN_00124590 lang=c++ */
/* Clone of src/eboot/stage_models_update_001193bc.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Place and animate the 27 models of the menu stage: a model whose animations have ended goes away when it was told
   to stop; the others get a scale and a height that depend on their slot. */
struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

struct AnimationData {
    char pad00[0x08];
    float length;             /* 0x08 */
};

struct Animation {
    AnimationData *data;
};

struct Track {                /* 52 bytes */
    Animation *animation;     /* 0x00 */
    char pad04[0x10 - 0x04];
    float time;               /* 0x10 */
    char pad14[0x34 - 0x14];
};

struct Model {
    char pad000[0x080];
    float time;               /* 0x080 */
    char pad084[0x0f4 - 0x084];
    Track tracks[1];          /* 0x0f4 */
    char pad128[0x158 - 0x128];
    int first;                /* 0x158 */
    int last;                 /* 0x15c */

    int Last() const { return last; }
    float Length(int i) const { return tracks[i].animation != 0 ? tracks[i].animation->data->length : 0.0f; }
    bool Finished() const
    {
        for (int i = first; i <= Last(); i++) {
            if (tracks[i].time < Length(i))
                return false;
        }
        return true;
    }
};

struct Stage {
    char pad000[0x048];
    Model *models[27];        /* 0x048 */
    bool active[27];          /* 0x0b4 */
    bool stopping[27];        /* 0x0cf */
    char pad0ea[0x0f2 - 0x0ea];
    bool enlarged;            /* 0x0f2 */
};

extern "C" {
extern void *DAT_003e1e84;
extern void *DAT_003e1f60;
extern Mat4 DAT_002cc260;       /* identity */
extern float DAT_00380c44, DAT_00380c48, DAT_00380c4c, DAT_00380c50, DAT_00380c54, DAT_00380c58, DAT_00380c5c;
void FUN_00100808(void *);
void FUN_00055b64(Model *, const Mat4 *);     /* set the matrix */
void FUN_00059e58(Model *);
void FUN_0005fec8(Model *);
}

static inline bool InRange(int i, int first, int end) { return (unsigned)(i - first) < (unsigned)(end - first); }
static inline void Scale(Mat4 &m, float s)
{
    m.r0.x *= s;
    m.r1.y *= s;
    m.r2.z *= s;
}

extern "C" void FUN_00124590(Stage *self)
{
    if (DAT_003e1e84 == 0)
        return;
    for (int i = 0; i < 27; i++) {
        if (!self->active[i])
            continue;
        if (self->models[i]->Finished() && self->stopping[i]) {
            self->active[i] = false;
            if (i == 26)
                FUN_00100808(DAT_003e1f60);
            continue;
        }
        Mat4 m = DAT_002cc260;
        Scale(m, 8.5f);
        if (i == 9) {
            m.r3.y = DAT_00380c44;
            Scale(m, DAT_00380c48);
        } else if (i == 13 && self->enlarged) {
            m.r3.y = DAT_00380c4c;
            Scale(m, DAT_00380c50);
        } else if (i == 8 || i == 7 || i == 6 || i == 18 || i == 19) {
            m.r3.y = DAT_00380c54;
        } else if (i == 21 || i == 22 || i == 23 || i == 24 || i == 25) {
            m.r3.y = DAT_00380c58;
            Scale(m, DAT_00380c5c);
        }
        FUN_00055b64(self->models[i], &m);
        self->models[i]->time = self->models[i]->tracks[0].time;
        Model *model = self->models[i];
        FUN_00059e58(model);
        FUN_0005fec8(model);
    }
}
