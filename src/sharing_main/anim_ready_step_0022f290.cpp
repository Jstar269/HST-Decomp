/* HSTMATCH module=hstp_trans_main.prx start=0x0022f290 end=0x0022f5f4 symbol=FUN_0022f290 lang=c++ */
/* Clone of src/eboot/anim_ready_step_0021fd1c.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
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

extern float DAT_00398e28;
extern int DAT_00398e2c;
extern int DAT_00398e30;
extern int DAT_00398360;
extern unsigned DAT_00398ebc[];
extern float DAT_003f3510;
extern float DAT_003f3514;
extern float DAT_003f3520;
extern SlotTable *DAT_003eaad8;

extern "C" {
    void FUN_00059e58(EvCamData *);
    void FUN_0005fec8(EvCamData *);
    float FUN_000f3560(float, float, float, float);
    float FUN_0000bd44(float);
    void FUN_00108dac(AnimationPane *);
    int FUN_001bfc3c(SlotTable **, int);
    void FUN_00108f54(AnimationPane *, bool);
    void FUN_00108a2c(AnimationPane *);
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

extern "C" void FUN_0022f290(AnimationPane *self)
{
    if (self->waiting) {
        EvCamData *animation = self->animation;
        if (animation) {
            FUN_00059e58(animation);
            FUN_0005fec8(animation);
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
            nextX = FUN_000f3560(x, 0.0f, DAT_00398e28, 0.01f);
            nextY = FUN_000f3560(y, 0.0f, DAT_00398e28, 0.01f);
            nextScale = FUN_000f3560(scale, 1.0f, DAT_00398e28, 0.01f);
        } else {
            nextX = FUN_000f3560(x, -DAT_003f3510, DAT_00398e28, 0.01f);
            nextY = FUN_000f3560(y, -DAT_003f3514, DAT_00398e28, 0.01f);
            nextScale = FUN_000f3560(scale, DAT_003f3520, DAT_00398e28, 0.01f);
        }
        self->layer->unk60 = FUN_0000bd44(nextX);
        self->layer->unk64 = FUN_0000bd44(nextY);
        self->layer->unk78 = nextScale;
        FUN_00108dac(self);

        int cue = DAT_00398e2c + DAT_00398e30;
        int frame = self->frame;
        if (frame == cue) {
            FUN_001bfc3c(&DAT_003eaad8, 9);
        } else if (frame > cue) {
            unsigned elapsed = frame - cue;
            int i = 0;
            do {
                /* Each iteration updates the same column of both rows, right to left. */
                int slot = ColorsPerRow - 1 - i;
                if (elapsed < FadeFrames) {
                    unsigned char shade = DAT_00398ebc[elapsed];
                    *self->colors[slot] = Rgba(shade, shade, shade, DAT_00398ebc[elapsed] - 0x80);
                } else {
                    *self->colors[slot] = 0x00808080;
                }
                slot = ColorCount - 1 - i;
                *self->colors[slot] = 0x80808080;
                ++i;
            } while (i < ColorsPerRow);
        }

        ++self->frame;
        if (self->frame >= DAT_00398360) {
            FUN_00108f54(self, true);
            self->finished = 1;
            self->frame = -1;
        }
    }
    FUN_00108a2c(self);
}
