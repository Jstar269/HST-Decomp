/* HSTMATCH module=EBOOT.BIN start=0x00217940 end=0x002180a8 symbol=FUN_00217940 lang=c++ data=0x002efb28 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/animator.h"

#define HALF_PI 1.5707964f
#define PI 3.1415927f
#define FULL 255

struct PaneNodes {
    ModeNode **node;       /* 0x00 */
};

struct Pane {
    void *vtable;
    ModeNode **nodes;      /* 0x04 */
};

extern "C" {
extern int DAT_002efb20, DAT_002efb24;  /* 0 and 255 */
float FUN_0000bf34(float);              /* sinf */
int FUN_0000d62c(const char *);         /* atoi */
int FUN_000143b0(char *, const char *, ...); /* sprintf */
void FUN_000ffc70(AnimQuad *, u32);
void FUN_00102c54(ModeNode *);
void FUN_00103480(Pane *);
}

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

static inline int Round(float v)
{
    char text[32];
    FUN_000143b0(text, "%5.0f", v);
    return FUN_0000d62c(text);
}

/* Part of the way, slower towards the end. */
static inline float Ease(int counter, int duration)
{
    if (duration == 0)
        duration = 1;
    return FUN_0000bf34(HALF_PI * (float)counter / (float)duration);
}

static inline int Part(int counter, int duration)
{
    return Clamp(Round(255.0f * Ease(counter, duration)), DAT_002efb20, DAT_002efb24);
}

static inline short Mix(short from, short to, int part)
{
    return from + part * (to - from) / FULL;
}

static inline void SetAlpha(AnimQuad *quad, u8 alpha)
{
    u32 color = quad->color;
    color = (color & 0xffffff) | alpha << 24;
    FUN_000ffc70(quad, color);
}

static inline void CheckEnd(AnimHead *head)
{
    if (head->counter >= head->duration) {
        head->active = 0;
        head->done = 1;
        head->counter = head->duration;
    }
}

/* Runs the four timed blocks of a frame: place, scale, colour and alpha. */
extern "C" void FUN_00217940(Animator *self)
{
    if (self->pos.head.active) {
        CheckEnd(&self->pos.head);
        int part = Part(self->pos.head.counter, self->pos.head.duration);
        self->pos.cur[0] = Mix(self->pos.to[0], self->pos.to[2], part);
        self->pos.cur[1] = Mix(self->pos.to[1], self->pos.to[3], part);
        if (self->node) {
            self->node->x = (float)self->pos.cur[0];
            self->node->y = (float)self->pos.cur[1];
            FUN_00102c54(self->node);
        } else if (self->quad) {
            int x = self->pos.cur[0], y = self->pos.cur[1];
            self->quad->x0 = x + self->corner[0];
            self->quad->y0 = y + self->corner[1];
            self->quad->x1 = x + self->corner[2];
            self->quad->y1 = y + self->corner[3];
        } else if (self->src) {
            float x = (float)self->pos.cur[0];
            ModeNode *node = ((Pane *)self->src)->nodes[0];
            node->x = x;
            node->y = (float)self->pos.cur[1];
            FUN_00103480((Pane *)self->src);
        }
        self->pos.head.counter++;
    }
    if (self->scale.head.active) {
        CheckEnd(&self->scale.head);
        float x, y;
        if (self->scale.head.bounce) {
            float part = FUN_0000bf34(PI * (float)self->scale.head.counter / (float)self->scale.head.duration);
            x = self->scale.from + part * (self->scale.to - self->scale.from);
            y = 1.0f;
            self->scale.cur = x;
        } else {
            float part = Ease(self->scale.head.counter, self->scale.head.duration);
            x = self->scale.from + part * (self->scale.to - self->scale.from);
            self->scale.cur = x;
            y = x;
        }
        if (!self->node) {
            if (self->quad) {
                self->quad->x0 = self->cx + (int)((float)self->corner[0] * x);
                self->quad->y0 = self->cy + (int)((float)self->corner[1] * y);
                self->quad->x1 = self->cx + (int)((float)self->corner[2] * x);
                self->quad->y1 = self->cy + (int)((float)self->corner[3] * y);
            }
        }
        self->scale.head.counter++;
    }
    if (self->color.head.active) {
        CheckEnd(&self->color.head);
        int part = Part(self->color.head.counter, self->color.head.duration);
        self->color.cur[0] = Mix(self->color.from[0], self->color.to[0], part);
        self->color.cur[1] = Mix(self->color.from[1], self->color.to[1], part);
        self->color.cur[2] = Mix(self->color.from[2], self->color.to[2], part);
        self->color.cur[3] = Mix(self->color.from[3], self->color.to[3], part);
        if (!self->node) {
            if (self->quad)
                FUN_000ffc70(self->quad, (u8)self->color.cur[3] << 24 | (u8)self->color.cur[2] << 16 |
                                             (u8)self->color.cur[1] << 8 | (u8)self->color.cur[0]);
        }
        self->color.head.counter++;
    }
    if (self->pair.head.active) {
        CheckEnd(&self->pair.head);
        int part = Part(self->pair.head.counter, self->pair.head.duration);
        self->pair.cur = Mix(self->pair.to[0], self->pair.to[1], part);
        if (self->node) {
            self->node->alpha = (float)self->pair.cur / 128.0f;
            FUN_00102c54(self->node);
        } else if (self->quad) {
            SetAlpha(self->quad, (u8)self->pair.cur);
        }
        self->pair.head.counter++;
    }
}
