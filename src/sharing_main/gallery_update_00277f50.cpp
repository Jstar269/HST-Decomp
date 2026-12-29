/* HSTMATCH module=hstp_trans_main.prx start=0x00277f50 end=0x00278b54 symbol=FUN_00277f50 lang=c++ helpers=FUN_001469e0@0x001469e0-0x00146eb4 */
/* Reconstruction by an AI agent: port of gallery_update_00266fd4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the dimming step 0x001469e0 in front, placed by helpers=, leaves the registers a0 to a3 reserved, as 0x002793d0 of the same retail file does there. The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
#include "hst/gallery.h"
#include "hst/ground_dim.h"
#include "hst/mode_screen.h"

/* 0x001469e0; it is in front only for the registers that it leaves reserved. */
extern "C" void FUN_001469e0(DimGround *self)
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
extern int DAT_003a6b98;                /* handle of the applause */
extern Scene *DAT_003da704;
extern ModeScreen *DAT_003e1f60;
extern Globals *DAT_003e95e0;
extern SoundPlayer DAT_003eaad8;
double FUN_0000b184(double);            /* fabs */
void FUN_0005fe20(float at, GalleryBody *, int motion);
void FUN_0005fec8(GalleryBody *);
void FUN_0005ff00(GalleryBody *, float at);
void FUN_00100c0c(ModeScreen *, int kind, BillboardVector *);
int FUN_001c0010(SoundPlayer *, int handle);
int FUN_001c0018(SoundPlayer *, int *handle);
int FUN_001c0ce8(SoundPlayer *, int sound);
void FUN_00278ea0(Gallery *);
void FUN_00279c1c(Gallery *, int state);
}

static inline int Random(int n)
{
    int seed = DAT_003e95e0->seed * 0x343fd + 0x269ec3;
    DAT_003e95e0->seed = seed;
    return ((seed >> 16) & 0x7fff) % n;
}

static inline float Abs(float x)
{
    return (float)FUN_0000b184((double)x);
}

static inline void Run(Gallery *self, int i)
{
    self->items[i]->anim->speed = 1.0f;
    self->items[i]->anim->loops = 1;
    self->items[i]->anim->step = self->items[i]->anim->speed;
}

static inline void Stop(GalleryBody *anim)
{
    FUN_0005ff00(anim, 0.0f);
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
    ((Nearer(pos, DAT_003da704->eye) && (pos).z < DAT_003da704->eye.z && (pos).z > 0.0f)             \
     || (Nearer(pos, DAT_003da704->eye) && (pos).z > DAT_003da704->eye.z && (pos).z < 0.0f))

/* One frame of the stands: spectators drawn by lot clap (state 2) or go down (state 3), and those between the court and the eye are
   seen from behind. */
extern "C" void FUN_00277f50(Gallery *self)
{
    switch (self->state) {
    case 0:
        FUN_00279c1c(self, 1);
        break;
    case 1:
        if (FUN_001c0010(&DAT_003eaad8, DAT_003a6b98))
            FUN_001c0018(&DAT_003eaad8, &DAT_003a6b98);
        for (int i = 0; i < self->items.size; i++) {
            if (self->items[i]->anim->step == 0.0f) {
                FUN_0005fe20(0.0f, self->items[i]->anim, GALLERY_FRONT);
                Run(self, i);
            }
            if (IN_FRONT_OF_EYE(self->items[i]->pos)) {
                if (self->still)
                    FUN_0005fe20(0.0f, self->items[i]->anim, GALLERY_FRONT);
                else
                    FUN_0005fe20(0.0f, self->items[i]->anim, GALLERY_BACK);
                Run(self, i);
                Stop(self->items[i]->anim);
            }
            FUN_0005fec8(self->items[i]->anim);
        }
        FUN_00278ea0(self);
        break;
    case 2:
        if (!FUN_001c0010(&DAT_003eaad8, DAT_003a6b98)) {
            if (self->on)
                DAT_003a6b98 = FUN_001c0ce8(&DAT_003eaad8, SOUND_APPLAUSE);
        }
        if (!self->on)
            FUN_001c0018(&DAT_003eaad8, &DAT_003a6b98);
        for (int i = 0; i < self->items.size; i++) {
            if (self->items[i]->anim->step == 0.0f && Random(100) < 5) {
                FUN_0005fe20(0.0f, self->items[i]->anim, GALLERY_CLAP);
                Run(self, i);
                BillboardVector point = self->items[i]->pos;
                point.y -= 1.2f;
                if (self->on && !self->hidden)
                    FUN_00100c0c(DAT_003e1f60, 0, &point);
            } else if (self->items[i]->anim->step == 0.0f) {
                FUN_0005fe20(0.0f, self->items[i]->anim, GALLERY_FRONT);
                Run(self, i);
                Stop(self->items[i]->anim);
            }
            if (IN_FRONT_OF_EYE(self->items[i]->pos)) {
                if (self->still)
                    FUN_0005fe20(0.0f, self->items[i]->anim, GALLERY_CLAP);
                else
                    FUN_0005fe20(0.0f, self->items[i]->anim, GALLERY_BACK);
                Run(self, i);
                Stop(self->items[i]->anim);
            }
            FUN_0005fec8(self->items[i]->anim);
        }
        FUN_00278ea0(self);
        break;
    case 3:
        if (FUN_001c0010(&DAT_003eaad8, DAT_003a6b98))
            FUN_001c0018(&DAT_003eaad8, &DAT_003a6b98);
        for (int i = 0; i < self->items.size; i++) {
            if (self->items[i]->anim->step == 0.0f && Random(100) < 5 && self->down < self->items.size / 2) {
                FUN_0005fe20(0.0f, self->items[i]->anim, GALLERY_DOWN);
                Run(self, i);
                BillboardVector point = self->items[i]->pos;
                point.y -= 1.2f;
                if (self->on && !self->hidden)
                    FUN_00100c0c(DAT_003e1f60, 3, &point);
                self->down++;
            } else if (self->items[i]->anim->step == 0.0f) {
                FUN_0005fe20(0.0f, self->items[i]->anim, GALLERY_FRONT);
                Run(self, i);
                Stop(self->items[i]->anim);
            }
            if (IN_FRONT_OF_EYE(self->items[i]->pos)) {
                FUN_0005fe20(0.0f, self->items[i]->anim, GALLERY_BACK);
                Run(self, i);
                Stop(self->items[i]->anim);
            }
        }
        FUN_00278ea0(self);
        break;
    }
}
