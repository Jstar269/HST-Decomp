/* HSTMATCH module=hstp_trans_main.prx start=0x00262568 end=0x00262930 symbol=FUN_00262568 lang=c++ rodata=0x002dac30 data=0x003a56dc */
/* Reconstruction by an AI agent (lane p6, Claude Sonnet 5.6) from the disassembly, starting from the draft of lane big5-20261225; exact match verified; names and types await human review. */
#include "hst/exhibition_menu.h"

#define DEG_TO_RAD 0.017453292f
/* Middle of a button. */
#define BUTTON_X 92.0f
#define BUTTON_Y 19.0f

extern "C" {
extern int DAT_003a4908;                /* level */
extern bool DAT_003a490c;               /* one picture stands for both players */
float fabsf(float);
extern Place DAT_003a537c[][LAYER_COUNT];
float FUN_0000bf4c(float);              /* sine */
float FUN_000f3560(float from, float to, float rate, float near);
void FUN_00108558(Layer *);
}

static inline int PageOf(int state)
{
    int page = 0;
    switch (state) {
    case EXHIBITION_LEFT:
    case EXHIBITION_KIND:
        page = 1;
        break;
    case EXHIBITION_LEVEL:
        page = 2;
        break;
    case EXHIBITION_PICK:
    case EXHIBITION_PICK_RIVAL:
    case EXHIBITION_START:
    case EXHIBITION_START_RIVAL:
        break;
    }
    return page;
}

static inline void SetSize(Layer *layer, float x, float y, float z)
{
    layer->mat[0][0] = x;
    layer->mat[1][1] = y;
    layer->mat[2][2] = z;
}

/* Moves every layer towards its place on the page of the state (at once if `now`); buttons that are not chosen are smaller. The four statics are
   read by this function alone. */
extern "C" void FUN_00262568(ExhibitionMenu *self, int now)
{
    for (int i = 0; i < LAYER_COUNT; i++) {
        float rate = now ? 1.0f : 0.3f;
        Layer *layer = self->layer[i];
        if (!layer)
            continue;
        int page = PageOf(self->state);
        float x = DAT_003a537c[page][i].x;
        float y = DAT_003a537c[page][i].y;
        float alpha = DAT_003a537c[page][i].alpha;
        if (i == 6) {
            alpha = self->unk30c && page == 2 ? 1.0f : 0.0f;
        }
        bool small = false;
        if (self->state < EXHIBITION_LEVEL) {
            if (i >= 4 && i < 6) {
                small = i != !DAT_003a490c + 4;
                rate = 1.0f;
            }
        } else if (self->state == EXHIBITION_LEVEL) {
            if (i >= 6 && i < 10) {
                small = i != 9 - DAT_003a4908;
                rate = 1.0f;
                if (self->unk30c == 0)
                    y -= 39.0f;
            }
        }
        if (small) {
            static float smallSize = 0.9f;   /* of a button that is not chosen */
            static float smallShift = 0.1f;  /* the part of the button it loses: its corner moves in by that */
            SetSize(layer, smallSize, smallSize, smallSize);
            x += BUTTON_X * smallShift + self->place[i].x * smallShift;
            y += BUTTON_Y * smallShift + self->place[i].y * smallShift;
            rate = 1.0f;
        } else {
            SetSize(layer, 1.0f, 1.0f, 1.0f);
            if (self->state == EXHIBITION_LEVEL && i == 6 && self->unk310) {
                static float swell = 0.05f;     /* how much the new button swells */
                static int swellStep = 8;       /* degrees for each frame */
                float size = 1.0f + swell * fabsf(FUN_0000bf4c(DEG_TO_RAD * self->unk314));
                SetSize(layer, size, size, 1.0f);
                float rest = 1.0f - size;
                x += BUTTON_X * rest + self->place[i].x * rest;
                y += BUTTON_Y * rest + self->place[i].y * rest;
                rate = 1.0f;
                if ((float)self->unk314 < 540.0f)
                    self->unk314 += swellStep;
            }
        }
        layer->mat[3][0] = FUN_000f3560(layer->mat[3][0], x, rate, 2.0f);
        layer->mat[3][1] = FUN_000f3560(layer->mat[3][1], y, rate, 2.0f);
        layer->alpha = FUN_000f3560(layer->alpha, alpha, 1.0f, 0.01f);
        FUN_00108558(layer);
    }
}
