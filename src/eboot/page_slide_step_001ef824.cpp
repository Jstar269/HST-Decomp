/* HSTMATCH module=EBOOT.BIN start=0x001ef824 end=0x001efcd8 symbol=FUN_001ef824 lang=c++ rodata=0x002c8f74 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/result_flow.h"

extern "C" {
extern Pad *DAT_002cfc8c;
extern char DAT_002ee81c[];
extern Fader *DAT_00331b84;
extern GameState *DAT_003402a0;
extern char DAT_0034179c[];

float FUN_0000bf34(float);
void FUN_0006391c(Fader *, int, float);
void FUN_00063b20(Fader *, int, float);
void FUN_00063c14(Fader *, int, float);
int FUN_00065740(void *, const char *, int);
int FUN_001b1c44(void *, int);
void FUN_001e09dc(void *, int);
void FUN_001e27a0(void *);
void FUN_001e2850(void *);
void FUN_001e2c84(void *);
void FUN_001e3e34(void *, int);
void FUN_001e4b4c(void *, float);
int FUN_001f3144(ResultFlow *, int, int);
void FUN_001f3770(ResultFlow *);
void FUN_001f4050(ResultFlow *);
void FUN_001f41e8(ResultFlow *);
void FUN_001f47a4(ResultFlow *);
void FUN_001f4bfc(ResultFlow *);
void FUN_001f4df0(ResultFlow *);
void FUN_001f94b8(ResultFlow *);
}

static inline bool DecidePressed(ResultFlow *self)
{
    if (self->inputOff != 0)
        return false;
    return DAT_002cfc8c->decide == 0;
}

static inline bool TogglePressed(ResultFlow *self)
{
    if (self->inputOff != 0)
        return false;
    return DAT_002cfc8c->toggle == 0;
}

static inline bool FadeDone()
{
    return DAT_00331b84->remaining == 0.0f;
}

/* Runs the reset action if that is what follows; true when it did. */
static inline bool TryReset(ResultFlow *self)
{
    bool done = false;
    if (FUN_001f3144(self, self->action, 0) == ACTION_RESET) {
        FUN_001f94b8(self);
        done = true;
    }
    return done;
}

/* One frame of the two-page result screen: fade in, page input, the sideways slide between the pages, fade out. */
extern "C" void FUN_001ef824(ResultFlow *self)
{
    if (self->entered == 0) {
        FUN_00063c14(DAT_00331b84, 5, FADE_WHITE);
        FUN_001f4050(self);
        if (self->screen != 0)
            FUN_001e2c84(self->screen);
        FUN_001f4df0(self);
        self->step = STEP_FADE_IN;
        self->view = 1;
    }
    switch (self->step) {
    case STEP_FADE_IN:
        if (FadeDone())
            self->step = STEP_PAGE_ONE;
        break;
    case STEP_PAGE_ONE:
        if (DecidePressed(self)) {
            FUN_001b1c44(DAT_0034179c, SE_DECIDE);
            self->step = STEP_SLIDE_NEXT;
            self->timer = 0;
        } else if (DAT_002cfc8c->next == 0) {
            FUN_001b1c44(DAT_0034179c, SE_MOVE);
            self->step = STEP_SLIDE_NEXT;
            self->timer = 0;
        }
        break;
    case STEP_PAGE_TWO:
        if (DecidePressed(self)) {
            FUN_001b1c44(DAT_0034179c, SE_DECIDE);
            if (!TryReset(self)) {
                if (self->slowFade != 0)
                    FUN_0006391c(DAT_00331b84, 15, FADE_WHITE);
                else
                    FUN_00063b20(DAT_00331b84, 15, FADE_WHITE);
                self->step = STEP_FADE_OUT;
            }
        } else if (TogglePressed(self)) {
            FUN_001b1c44(DAT_0034179c, SE_TOGGLE);
            if (self->view == 1)
                self->view = 2;
            else
                self->view = 1;
            FUN_001e3e34(self->screen, self->view);
        } else if (DAT_002cfc8c->prev == 0) {
            FUN_001b1c44(DAT_0034179c, SE_MOVE);
            self->step = STEP_SLIDE_PREV;
            self->timer = 0;
        }
        break;
    case STEP_SLIDE_NEXT: {
        self->timer++;
        int frames = FUN_00065740(self->owner->table, DAT_002ee81c, 1);
        if (self->timer >= frames) {
            self->timer = frames;
            self->step = STEP_PAGE_TWO;
            FUN_001e27a0(self->screen);
        }
        float ease = FUN_0000bf34(DEG_TO_RAD * (90.0f * (float)self->timer / (float)frames));
        ease *= -SLIDE_WIDTH;
        self->shift = ease;
        FUN_001e4b4c(self->screen, self->shift);
        break;
    }
    case STEP_SLIDE_PREV: {
        self->timer++;
        int frames = FUN_00065740(self->owner->table, DAT_002ee81c, 1);
        if (self->timer >= frames) {
            self->timer = frames;
            self->step = STEP_PAGE_ONE;
            FUN_001e2850(self->screen);
        }
        float start = -SLIDE_WIDTH;
        float ease = FUN_0000bf34(DEG_TO_RAD * (90.0f * (float)self->timer / (float)frames));
        self->shift = start + SLIDE_WIDTH * ease;
        FUN_001e4b4c(self->screen, self->shift);
        break;
    }
    case STEP_FADE_OUT:
        if (FadeDone()) {
            FUN_001f3770(self);
            FUN_00063c14(DAT_00331b84, 5, FADE_WHITE);
            FUN_001f41e8(self);
            FUN_001e09dc(self->screen, 2);
            if (DAT_003402a0 != 0) {
                DAT_003402a0->flagA = 0;
                DAT_003402a0->flagB = 0;
            }
        }
        break;
    }
    FUN_001f4bfc(self);
    FUN_001f47a4(self);
}
