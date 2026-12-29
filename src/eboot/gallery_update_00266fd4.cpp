/* HSTMATCH module=EBOOT.BIN start=0x00266fd4 end=0x00267bd8 symbol=FUN_00266fd4 lang=c++ helpers=FUN_0013b394@0x0013b394-0x0013b868 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the dimming step 0x0013b394 in front, placed by helpers=, leaves the registers a0 to a3 reserved, as 0x00268454 of the same retail file does there. The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
#include "hst/gallery.h"
#include "hst/ground_dim.h"
#include "hst/mode_screen.h"

/* 0x0013b394; it is in front only for the registers that it leaves reserved. */
extern "C" void FUN_0013b394(DimGround *self)
{
    DimStep(self);
}

struct SoundPlayer;

enum { SOUND_APPLAUSE = 189 };

struct Scene {
    char pad000[0x1d0];
    BillboardVector eye;   /* 0x1d0 */
};

struct Globals {
    char pad0000[0x1360];
    int seed;              /* 0x1360 */
};

extern "C" {
extern int DAT_002fdefc;                /* handle of the applause */
extern Scene *DAT_003313c4;
extern ModeScreen *DAT_00338c20;
extern Globals *DAT_003402a0;
extern SoundPlayer DAT_0034179c;
double FUN_0000b16c(double);            /* fabs */
void FUN_0005f030(float at, GalleryBody *, int motion);
void FUN_0005f0d8(GalleryBody *);
void FUN_0005f110(GalleryBody *, float at);
void FUN_000fb4d0(ModeScreen *, int kind, BillboardVector *);
int FUN_001b1f7c(SoundPlayer *, int handle);
int FUN_001b1f84(SoundPlayer *, int *handle);
int FUN_001b2bb8(SoundPlayer *, int sound);
void FUN_00267f24(Gallery *);
void FUN_00268ca0(Gallery *, int state);
}

static inline int Random(int n)
{
    int seed = DAT_003402a0->seed * 0x343fd + 0x269ec3;
    DAT_003402a0->seed = seed;
    return ((seed >> 16) & 0x7fff) % n;
}

static inline float Abs(float x)
{
    return (float)FUN_0000b16c((double)x);
}

static inline void Run(Gallery *self, int i)
{
    self->items[i]->anim->speed = 1.0f;
    self->items[i]->anim->loops = 1;
    self->items[i]->anim->step = self->items[i]->anim->speed;
}

static inline void Stop(GalleryBody *anim)
{
    FUN_0005f110(anim, 0.0f);
    anim->step = 0.0f;
}

/* a is nearer to the middle of the court than b. */
static inline bool Nearer(const BillboardVector &a, const BillboardVector &b)
{
    float x = Abs(a.z);
    return x < Abs(b.z);
}

/* The spectator stands between the middle of the court and the eye. */
#define IN_FRONT_OF_EYE(pos)                                                                         \
    ((Nearer(pos, DAT_003313c4->eye) && (pos).z < DAT_003313c4->eye.z && (pos).z > 0.0f)             \
     || (Nearer(pos, DAT_003313c4->eye) && (pos).z > DAT_003313c4->eye.z && (pos).z < 0.0f))

/* One frame of the stands: spectators drawn by lot clap (state 2) or go down (state 3), and those between the court and the eye are
   seen from behind. */
extern "C" void FUN_00266fd4(Gallery *self)
{
    switch (self->state) {
    case 0:
        FUN_00268ca0(self, 1);
        break;
    case 1:
        if (FUN_001b1f7c(&DAT_0034179c, DAT_002fdefc))
            FUN_001b1f84(&DAT_0034179c, &DAT_002fdefc);
        for (int i = 0; i < self->items.size; i++) {
            if (self->items[i]->anim->step == 0.0f) {
                FUN_0005f030(0.0f, self->items[i]->anim, GALLERY_FRONT);
                Run(self, i);
            }
            if (IN_FRONT_OF_EYE(self->items[i]->pos)) {
                if (self->still)
                    FUN_0005f030(0.0f, self->items[i]->anim, GALLERY_FRONT);
                else
                    FUN_0005f030(0.0f, self->items[i]->anim, GALLERY_BACK);
                Run(self, i);
                Stop(self->items[i]->anim);
            }
            FUN_0005f0d8(self->items[i]->anim);
        }
        FUN_00267f24(self);
        break;
    case 2:
        if (!FUN_001b1f7c(&DAT_0034179c, DAT_002fdefc)) {
            if (self->on)
                DAT_002fdefc = FUN_001b2bb8(&DAT_0034179c, SOUND_APPLAUSE);
        }
        if (!self->on)
            FUN_001b1f84(&DAT_0034179c, &DAT_002fdefc);
        for (int i = 0; i < self->items.size; i++) {
            if (self->items[i]->anim->step == 0.0f && Random(100) < 5) {
                FUN_0005f030(0.0f, self->items[i]->anim, GALLERY_CLAP);
                Run(self, i);
                BillboardVector point = self->items[i]->pos;
                point.y -= 1.2f;
                if (self->on && !self->hidden)
                    FUN_000fb4d0(DAT_00338c20, 0, &point);
            } else if (self->items[i]->anim->step == 0.0f) {
                FUN_0005f030(0.0f, self->items[i]->anim, GALLERY_FRONT);
                Run(self, i);
                Stop(self->items[i]->anim);
            }
            if (IN_FRONT_OF_EYE(self->items[i]->pos)) {
                if (self->still)
                    FUN_0005f030(0.0f, self->items[i]->anim, GALLERY_CLAP);
                else
                    FUN_0005f030(0.0f, self->items[i]->anim, GALLERY_BACK);
                Run(self, i);
                Stop(self->items[i]->anim);
            }
            FUN_0005f0d8(self->items[i]->anim);
        }
        FUN_00267f24(self);
        break;
    case 3:
        if (FUN_001b1f7c(&DAT_0034179c, DAT_002fdefc))
            FUN_001b1f84(&DAT_0034179c, &DAT_002fdefc);
        for (int i = 0; i < self->items.size; i++) {
            if (self->items[i]->anim->step == 0.0f && Random(100) < 5 && self->down < self->items.size / 2) {
                FUN_0005f030(0.0f, self->items[i]->anim, GALLERY_DOWN);
                Run(self, i);
                BillboardVector point = self->items[i]->pos;
                point.y -= 1.2f;
                if (self->on && !self->hidden)
                    FUN_000fb4d0(DAT_00338c20, 3, &point);
                self->down++;
            } else if (self->items[i]->anim->step == 0.0f) {
                FUN_0005f030(0.0f, self->items[i]->anim, GALLERY_FRONT);
                Run(self, i);
                Stop(self->items[i]->anim);
            }
            if (IN_FRONT_OF_EYE(self->items[i]->pos)) {
                FUN_0005f030(0.0f, self->items[i]->anim, GALLERY_BACK);
                Run(self, i);
                Stop(self->items[i]->anim);
            }
        }
        FUN_00267f24(self);
        break;
    }
}
