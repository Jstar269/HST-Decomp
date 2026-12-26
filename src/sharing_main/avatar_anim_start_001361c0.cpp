/* HSTMATCH module=hstp_trans_main.prx start=0x001361c0 end=0x0013671c symbol=FUN_001361c0 lang=c++ data=0x00381a70 */
/* Reconstruction by an AI agent: port of avatar_anim_start_0012ad54.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Starts an avatar motion on the base layer (blended with the running one when both use the same clip set) or on the overlay layer, and works out the playing speed of the running and walking motions. */
#include "hst/avatar_obj.h"

#define BLEND_ACTION 12     /* unk190 value that keeps the overlay layer */

struct Clip {
    int unk0;
    int set;                    /* 0x4 only clips of one set are blended */
    float length;               /* 0x8 */
};

struct ClipRef { Clip *clip; };

struct Layer {
    int motion;                 /* 0x00 */
    ClipRef *ref;               /* 0x04 */
    unsigned char blending;     /* 0x08 */
    char pad09[0xb];
    float frame;                /* 0x14 */
    char pad18[8];
    int next_motion;            /* 0x20 */
    char pad24[0x10];
};

struct AvatarSkel {
    char pad00[0xf0];
    Layer layer[2];             /* 0xf0 base and overlay */

    float Length() const { return layer[0].ref ? layer[0].ref->clip->length : 0.0f; }
};

struct AvatarElem;

struct MotionInfo {
    signed char loop_frame;
    signed char overlay;        /* played on the overlay layer */
    signed char lead;           /* frames of blending when the caller gives none */
};

extern int DAT_003e47e8;
extern MotionInfo *DAT_003e47ec;
extern int DAT_003e4878, DAT_003e487c, DAT_003e4880, DAT_003e4884, DAT_003e4888, DAT_003e488c;
extern const float DAT_0038143c;

extern "C" {
Clip *FUN_000584d0(AvatarSkel *, int);
void FUN_00131f8c(const char *, ...);
void FUN_00058814(AvatarSkel *, int, int, float, float, float);
void FUN_000587ac(AvatarSkel *, int, int, float);
void FUN_0009569c(Avatar *, int, int);
void FUN_000956c4(float, Avatar *, int);
void FUN_00095674(float, Avatar *, int, int);
void FUN_00095b04(Avatar *, int);
void FUN_0005ff00(AvatarElem *, float);
}

static inline float MotionLength(const AvatarSkel *skel) { return skel ? skel->Length() : 0.0f; }
static inline float MotionFrame(const AvatarSkel *skel) { return skel ? skel->layer[0].frame : 0.0f; }
static inline float TimeLeft(const AvatarSkel *skel)
{
    float length = MotionLength(skel);
    return MotionFrame(skel) - length;
}

extern "C" void FUN_001361c0(Avatar *self, int motion, int loop, int unk32d, int blend, int stop_overlay, float lead)
{
    if (!DAT_003e47e8 || !DAT_003e47ec)
        return;

    float own_lead = (float)DAT_003e47ec[motion].lead;
    if (lead < 0.0f)
        lead = own_lead;

    AvatarSkel *skel = self->skel;
    float start = TimeLeft(skel);
    float end = start + lead;
    if (skel) {
        Clip *from = FUN_000584d0(skel, skel->layer[0].motion);
        Clip *to = FUN_000584d0(skel, motion);
        bool can_blend = false;
        bool wanted = blend && from && to;
        if (wanted && from->set == to->set)
            can_blend = true;
        if (from && to && from->set != to->set) {
            int running = skel->layer[0].motion;
            FUN_00131f8c("%s %d(%d) - %d(%d)\n", can_blend ? "OK! blend motion success" : "Error! cant blend motion",
                         running, from->set, motion, to->set);
        }

        if (DAT_003e47ec[motion].overlay) {
            FUN_00058814(skel, 1, -1, 0.0f, 0.0f, 0.0f);
            FUN_000587ac(skel, 1, motion, 0.0f);
            FUN_0009569c(self, loop, 1);
            FUN_000956c4(1.0f, self, 1);
        } else {
            if (stop_overlay && self->unk190 != BLEND_ACTION)
                FUN_00095674(0.0f, self, 1, -1);
            if (!can_blend) {
                FUN_00058814(skel, 0, -1, 0.0f, 0.0f, 0.0f);
                FUN_000587ac(skel, 0, motion, 0.0f);
            } else {
                int next = skel->layer[0].next_motion;
                int current = skel->layer[0].motion;
                if (next != motion && next >= 0) {
                    FUN_00058814(skel, 0, -1, 0.0f, 0.0f, 0.0f);
                    FUN_000587ac(skel, 0, next, 0.0f);
                    start = TimeLeft(self->skel);
                    current = next;
                    end = start + lead;
                }
                unsigned char blending = skel->layer[0].blending;
                if (current != motion || !blending)
                    FUN_00058814(skel, 0, motion, start, end, start);
            }
            FUN_0009569c(self, loop, -1);
            FUN_000956c4(1.0f, self, -1);
        }
    }
    FUN_00095b04(self, -1);

    int loop_frame = DAT_003e47ec[motion].loop_frame;
    if (self->elem) {
        FUN_0005ff00(self->elem, (float)loop_frame);
        self->unk198 = loop_frame;
    }
    self->unk32d = unk32d;
    self->unk330 = 0;

    float length = MotionLength(self->skel);
    if (skel && skel->layer[0].next_motion >= 0)
        length = FUN_000584d0(skel, skel->layer[0].next_motion)->length;

    if (motion == DAT_003e488c)
        self->unk324 = DAT_0038143c * (2.05f * self->unk328 / length);
    else if (motion == DAT_003e4884)
        self->unk324 = DAT_0038143c * (1.8f * self->unk328 / length);
    else if (motion == DAT_003e4888)
        self->unk324 = DAT_0038143c * (2.18f * self->unk328 / length);
    else if (motion == DAT_003e4878)
        self->unk320 = 1.1999999f * self->unk328 / length;
    else if (motion == DAT_003e487c)
        self->unk320 = 1.16f * self->unk328 / length;
    else if (motion == DAT_003e4880)
        self->unk320 = self->unk328 / length;
}
