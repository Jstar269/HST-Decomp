/* HSTMATCH module=hstp_trans_main.prx start=0x001fdc28 end=0x001fe0dc symbol=FUN_001fdc28 lang=c++ rodata=0x002d940c */
/* Reconstruction by an AI agent: port of page_slide_step_001ef824.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/result_flow.h"

extern "C" {
extern Pad *DAT_003751d4;
extern char DAT_003967c4[];
extern Fader *DAT_003daec4;
extern GameState *DAT_003e95e0;
extern char DAT_003eaad8[];

float FUN_0000bf4c(float);
void FUN_000647e0(Fader *, int, float);
void FUN_000649e4(Fader *, int, float);
void FUN_00064ad8(Fader *, int, float);
int FUN_00066a84(void *, const char *, int);
int FUN_001bfc3c(void *, int);
void FUN_001eec00(void *, int);
void FUN_001f09f4(void *);
void FUN_001f0aa4(void *);
void FUN_001f0ed8(void *);
void FUN_001f2088(void *, int);
void FUN_001f2d64(void *, float);
int FUN_002015d8(ResultFlow *, int, int);
void FUN_00201c30(ResultFlow *);
void FUN_002025e0(ResultFlow *);
void FUN_00202778(ResultFlow *);
void FUN_00202d34(ResultFlow *);
void FUN_002031c4(ResultFlow *);
void FUN_002033f0(ResultFlow *);
void FUN_00207b70(ResultFlow *);
}

static inline bool DecidePressed(ResultFlow *self)
{
    if (self->inputOff != 0)
        return false;
    return DAT_003751d4->decide == 0;
}

static inline bool TogglePressed(ResultFlow *self)
{
    if (self->inputOff != 0)
        return false;
    return DAT_003751d4->toggle == 0;
}

static inline bool FadeDone()
{
    return DAT_003daec4->remaining == 0.0f;
}

/* Runs the reset action if that is what follows; true when it did. */
static inline bool TryReset(ResultFlow *self)
{
    bool done = false;
    if (FUN_002015d8(self, self->action, 0) == ACTION_RESET) {
        FUN_00207b70(self);
        done = true;
    }
    return done;
}

/* One frame of the two-page result screen: fade in, page input, the sideways slide between the pages, fade out. */
extern "C" void FUN_001fdc28(ResultFlow *self)
{
    if (self->entered == 0) {
        FUN_00064ad8(DAT_003daec4, 5, FADE_WHITE);
        FUN_002025e0(self);
        if (self->screen != 0)
            FUN_001f0ed8(self->screen);
        FUN_002033f0(self);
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
            FUN_001bfc3c(DAT_003eaad8, SE_DECIDE);
            self->step = STEP_SLIDE_NEXT;
            self->timer = 0;
        } else if (DAT_003751d4->next == 0) {
            FUN_001bfc3c(DAT_003eaad8, SE_MOVE);
            self->step = STEP_SLIDE_NEXT;
            self->timer = 0;
        }
        break;
    case STEP_PAGE_TWO:
        if (DecidePressed(self)) {
            FUN_001bfc3c(DAT_003eaad8, SE_DECIDE);
            if (!TryReset(self)) {
                if (self->slowFade != 0)
                    FUN_000647e0(DAT_003daec4, 15, FADE_WHITE);
                else
                    FUN_000649e4(DAT_003daec4, 15, FADE_WHITE);
                self->step = STEP_FADE_OUT;
            }
        } else if (TogglePressed(self)) {
            FUN_001bfc3c(DAT_003eaad8, SE_TOGGLE);
            if (self->view == 1)
                self->view = 2;
            else
                self->view = 1;
            FUN_001f2088(self->screen, self->view);
        } else if (DAT_003751d4->prev == 0) {
            FUN_001bfc3c(DAT_003eaad8, SE_MOVE);
            self->step = STEP_SLIDE_PREV;
            self->timer = 0;
        }
        break;
    case STEP_SLIDE_NEXT: {
        self->timer++;
        int frames = FUN_00066a84(self->owner->table, DAT_003967c4, 1);
        if (self->timer >= frames) {
            self->timer = frames;
            self->step = STEP_PAGE_TWO;
            FUN_001f09f4(self->screen);
        }
        float ease = FUN_0000bf4c(DEG_TO_RAD * (90.0f * (float)self->timer / (float)frames));
        ease *= -SLIDE_WIDTH;
        self->shift = ease;
        FUN_001f2d64(self->screen, self->shift);
        break;
    }
    case STEP_SLIDE_PREV: {
        self->timer++;
        int frames = FUN_00066a84(self->owner->table, DAT_003967c4, 1);
        if (self->timer >= frames) {
            self->timer = frames;
            self->step = STEP_PAGE_ONE;
            FUN_001f0aa4(self->screen);
        }
        float start = -SLIDE_WIDTH;
        float ease = FUN_0000bf4c(DEG_TO_RAD * (90.0f * (float)self->timer / (float)frames));
        self->shift = start + SLIDE_WIDTH * ease;
        FUN_001f2d64(self->screen, self->shift);
        break;
    }
    case STEP_FADE_OUT:
        if (FadeDone()) {
            FUN_00201c30(self);
            FUN_00064ad8(DAT_003daec4, 5, FADE_WHITE);
            FUN_00202778(self);
            FUN_001eec00(self->screen, 2);
            if (DAT_003e95e0 != 0) {
                DAT_003e95e0->flagA = 0;
                DAT_003e95e0->flagB = 0;
            }
        }
        break;
    }
    FUN_002031c4(self);
    FUN_00202d34(self);
}
