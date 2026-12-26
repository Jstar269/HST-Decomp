/* HSTMATCH module=EBOOT.BIN start=0x0021fd1c end=0x00220080 symbol=FUN_0021fd1c lang=c++ */
/* Reconstruction by an AI agent from the disassembly, revising the sn6 and prior lane drafts; exact match verified; names and types await human review. */
#include "hst/event_cam.h"
#include "hst/parts_pane.h"
#include "hst/slot_table.h"

enum {
    ExitFrame = 100,
    FadeFrames = 8,
    ColorsPerRow = 4,
    ColorCount = 2 * ColorsPerRow
};

struct AnimationPane {
    char pad00[0x54];
    unsigned char finished;
    unsigned char waiting;
    char pad56[0x60 - 0x56];
    int frame;
    PartsLayer *layer;
    unsigned *colors[ColorCount];
    char pad88[4];
    EvCamData *animation;
};

extern float DAT_002f0a5c;
extern int DAT_002f0a60;
extern int DAT_002f0a64;
extern int DAT_002eff94;
extern unsigned DAT_002f0af0[];
extern float DAT_0034a1e0;
extern float DAT_0034a1e4;
extern float DAT_0034a1f0;
extern SlotTable *DAT_0034179c;

extern "C" {
    void FUN_00059174(EvCamData *);
    void FUN_0005f0d8(EvCamData *);
    float FUN_000ede98(float, float, float, float);
    float FUN_0000bd2c(float);
    void FUN_00103480(AnimationPane *);
    int FUN_001b1c44(SlotTable **, int);
    void FUN_00103628(AnimationPane *, bool);
    void FUN_00103128(AnimationPane *);
}

static inline unsigned Rgba(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    return r | (g << 8 | ((unsigned)a << 24 | b << 16));
}

static inline float Level(const EvCamEntry &entry)
{
    return entry.ref ? entry.ref->target->value : 0.0f;
}

static inline bool Ready(EvCamData *animation)
{
    int i = animation->First();
    if (i <= animation->Last()) {
        do {
            float value = Level(animation->ents[i]);
            if (animation->ents[i].limit < value)
                return false;
            ++i;
        } while (i <= animation->Last());
    }
    return true;
}

extern "C" void FUN_0021fd1c(AnimationPane *self)
{
    if (self->waiting) {
        EvCamData *animation = self->animation;
        if (animation) {
            FUN_00059174(animation);
            FUN_0005f0d8(animation);
            if (Ready(self->animation))
                self->waiting = 0;
        }
    }

    if (!self->finished && self->frame >= 0) {
        PartsLayer *layer = self->layer;
        float nextX, nextY, nextScale;
        float x = layer->unk60;
        float y = layer->unk64;
        float scale = layer->unk78;
        if (self->frame < ExitFrame) {
            nextX = FUN_000ede98(x, 0.0f, DAT_002f0a5c, 0.01f);
            nextY = FUN_000ede98(y, 0.0f, DAT_002f0a5c, 0.01f);
            nextScale = FUN_000ede98(scale, 1.0f, DAT_002f0a5c, 0.01f);
        } else {
            nextX = FUN_000ede98(x, -DAT_0034a1e0, DAT_002f0a5c, 0.01f);
            nextY = FUN_000ede98(y, -DAT_0034a1e4, DAT_002f0a5c, 0.01f);
            nextScale = FUN_000ede98(scale, DAT_0034a1f0, DAT_002f0a5c, 0.01f);
        }
        self->layer->unk60 = FUN_0000bd2c(nextX);
        self->layer->unk64 = FUN_0000bd2c(nextY);
        self->layer->unk78 = nextScale;
        FUN_00103480(self);

        int cue = DAT_002f0a60 + DAT_002f0a64;
        int frame = self->frame;
        if (frame == cue) {
            FUN_001b1c44(&DAT_0034179c, 9);
        } else if (frame > cue) {
            unsigned elapsed = frame - cue;
            int i = 0;
            do {
                /* Each iteration updates the same column of both rows, right to left. */
                int slot = ColorsPerRow - 1 - i;
                if (elapsed < FadeFrames) {
                    unsigned char shade = DAT_002f0af0[elapsed];
                    *self->colors[slot] = Rgba(shade, shade, shade, DAT_002f0af0[elapsed] - 0x80);
                } else {
                    *self->colors[slot] = 0x00808080;
                }
                slot = ColorCount - 1 - i;
                *self->colors[slot] = 0x80808080;
                ++i;
            } while (i < ColorsPerRow);
        }

        ++self->frame;
        if (self->frame >= DAT_002eff94) {
            FUN_00103628(self, true);
            self->finished = 1;
            self->frame = -1;
        }
    }
    FUN_00103128(self);
}
