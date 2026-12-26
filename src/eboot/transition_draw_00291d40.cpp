/* HSTMATCH module=EBOOT.BIN start=0x00291d40 end=0x00292e38 symbol=FUN_00291d40 lang=c++ bss=0x0034a824 */
/* Reconstruction by an AI agent from the disassembly (first draft by lane own2); exact match verified; names and types await human review. */
#include "hst/slot_list_obj.h"

/* The two halves of the transition: the mask closes, then opens again. */
#define FIRST_HALF 31.0f
#define MIDDLE 45.0f
#define LAST 61.0f
#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
#define STRIP 120.0f            /* the captured screen is drawn in four strips */
#define STRIPS 4
#define FRONT 65535.0f
#define BEHIND 65534.0f

enum Kind { KIND_SWEEP = 1, KIND_PASS = 4, KIND_ZOOM = 6 };
enum Direction { MASK_WHOLE, MASK_MIRROR_X, MASK_MIRROR_Y };

struct Color {
    union {
        struct {
            unsigned char r, g, b, a;
        } part;
        unsigned int rgba;
    } u;
    Color(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
    {
        u.part.r = r;
        u.part.g = g;
        u.part.b = b;
        u.part.a = a;
    }
    operator unsigned int() const { return u.rgba; }
};

struct Sheet {
    char pad00[0x18];
    float z;                    /* 0x18 */
};

extern "C" {
extern const int DAT_002ffad8[];                    /* largest radius of the mask for each kind */
extern float DAT_002ffaf4, DAT_002ffaf8;      /* limits of the progress, a pair for each clamp */
extern int DAT_002ffafc;                      /* how far the mask moves sideways */
extern float DAT_002ffb00, DAT_002ffb04, DAT_002ffb08, DAT_002ffb0c;
extern int DAT_002ffb10, DAT_002ffb14;        /* start of the sweep */
extern int DAT_002ffb18, DAT_002ffb1c;        /* and its way */
extern float DAT_002ffb20, DAT_002ffb24;      /* size at the start and what it grows by */
extern float DAT_002ffb28, DAT_002ffb2c;
extern float DAT_002ffb30;                    /* frame of the sound */
extern float DAT_002ffb34, DAT_002ffb38;
extern float DAT_002ffb3c[8];                 /* the two edges behind the mask: x0, y0, x1, y1 */
extern float DAT_002ffb5c, DAT_002ffb60;      /* what the size and the brightness change by */
extern float DAT_002ffb64;                    /* part of the duration */
extern float DAT_002ffb68, DAT_002ffb6c, DAT_002ffb70, DAT_002ffb74;
extern const char DAT_002ffb78[];                   /* "jet_transion" */
extern char DAT_0034179c[];                         /* sounds */
extern char DAT_00311170[];                         /* the captured screen */
float FUN_00292e38(SlotListObj *);
void FUN_001b28f0(void *sounds, const char *name);
void FUN_000503d0(void *capture, float z);
Sheet *FUN_00050534(void *capture);
void FUN_00051398(Sheet *, float z);
void FUN_00051490(Sheet *, int, int, int, int, int, int);
void FUN_00051894(Sheet *, float u0, float v0, float x0, float y0, float u1, float v1, float x1, float y1, float z,
                  unsigned int color);
void FUN_00051da0(Sheet *, float u0, float v0, float x0, float y0, float z0, float u1, float v1, float x1, float y1,
                  float z1, float u2, float v2, float x2, float y2, float z2, unsigned int color0,
                  unsigned int color1, unsigned int color2);
void FUN_0005185c(Sheet *);
}

static inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}

/* The mask in two halves that mirror each other: left and right, or above and below. */
static inline void DrawMirrorX(SlotListObj *self, Color c, int x, int y, int r)
{
    FUN_00051894(self->mask, 0.0f, 0.0f, (float)(x - r), (float)(y - r), 127.0f, 255.0f, (float)x, (float)(y + r),
                 FRONT, c);
    FUN_00051894(self->mask, 127.0f, 0.0f, (float)x, (float)(y - r), 0.0f, 255.0f, (float)(x + r), (float)(y + r),
                 FRONT, c);
}

static inline void DrawMirrorY(SlotListObj *self, Color c, int x, int y, int r)
{
    FUN_00051894(self->mask, 0.0f, 0.0f, (float)(x - r), (float)(y - r), 255.0f, 127.0f, (float)(x + r), (float)y,
                 FRONT, c);
    FUN_00051894(self->mask, 0.0f, 127.0f, (float)(x - r), (float)y, 255.0f, 0.0f, (float)(x + r), (float)(y + r),
                 FRONT, c);
}

/* The captured screen around its middle, `scale` times its size. */
static inline void DrawScaled(Sheet *sheet, Color c, float scale)
{
    float u = 0.0f;
    float x = 240.0f * (1.0f - scale);
    float y = 136.0f * (1.0f - scale);
    FUN_00051490(sheet, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
    for (int i = 0; i < STRIPS; i++) {
        FUN_00051894(sheet, u, 0.0f, x, y, u + STRIP, 272.0f, x + STRIP * scale, y + 272.0f * scale, BEHIND, c);
        u += STRIP;
        x += STRIP * scale;
    }
    FUN_0005185c(sheet);
}

/* Draws the transition: the mask that closes over the old screen and opens on the new one, or the old screen that
   zooms and fades. */
extern "C" void FUN_00291d40(SlotListObj *self)
{
    int kind = self->kind;
    bool pass = kind == KIND_PASS;
    bool sweep = kind == KIND_SWEEP;
    bool zoom = kind == KIND_ZOOM;
    if (self->mask != 0 && self->duration > 0.0f && FUN_00292e38(self) <= 60.0f) {
        float size = 1.0f;
        Color col(128, 128, 128, 128);
        if (self->unk40 && !pass && !sweep) {
            static Color dim(128, 128, 128, 1);
            col = dim;
        }
        int largest = DAT_002ffad8[self->kind];
        int r = 0;
        int x = 240;
        int y = 136;
        float t = FUN_00292e38(self);
        if (t <= FIRST_HALF) {
            float c = Clamp((FIRST_HALF - t) / self->duration, DAT_002ffaf4, DAT_002ffaf8);
        } else if (pass) {
            float c;
            if (t <= MIDDLE) {
                c = Clamp((t - FIRST_HALF) / (self->duration / 2.0f), DAT_002ffb00, DAT_002ffb04);
                x = (int)(240.0f - (float)DAT_002ffafc * (1.0f - c * c));
            } else {
                c = Clamp((LAST - t) / (self->duration / 2.0f), DAT_002ffb08, DAT_002ffb0c);
                x = (int)(240.0f + (float)DAT_002ffafc * (1.0f - c * c));
            }
            r = (int)((float)largest * (c * c));
        } else if (sweep) {
            float c = Clamp((t - FIRST_HALF) / self->duration, DAT_002ffb28, DAT_002ffb2c);
            x = (int)((float)DAT_002ffb10 + (float)DAT_002ffb18 * c);
            y = (int)((float)DAT_002ffb14 + (float)DAT_002ffb1c * c);
            size = DAT_002ffb20 + DAT_002ffb24 * c;
            r = (int)(128.0f * size);
            if (t < DAT_002ffb30 && t + self->step >= DAT_002ffb30)
                FUN_001b28f0(DAT_0034179c, DAT_002ffb78);
        } else {
            float c = Clamp((t - FIRST_HALF) / self->duration, DAT_002ffb34, DAT_002ffb38);
            r = (int)((float)largest * (c * c));
        }
        if (r != largest || self->unk40) {
            FUN_00051490(self->mask, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
            if (pass) {
                if (r > 0)
                    FUN_00051894(self->mask, 0.0f, 0.0f, (float)(x - r), (float)(y - r), 127.0f, 127.0f,
                                 (float)(x + r), (float)(y + r), FRONT, col);
            } else if (sweep) {
                if (r > 0)
                    FUN_00051894(self->mask, 0.0f, 0.0f, (float)(x - r), (float)(y - r), 255.0f, 255.0f,
                                 (float)(x + r), (float)(y + r), FRONT, col);
            } else {
                if (r > 0) {
                    switch (self->direction) {
                    case MASK_WHOLE:
                        FUN_00051894(self->mask, 0.0f, 0.0f, (float)(x - r), (float)(y - r), 255.0f, 255.0f,
                                     (float)(x + r), (float)(y + r), FRONT, col);
                        break;
                    case MASK_MIRROR_X:
                        DrawMirrorX(self, col, x, y, r);
                        break;
                    case MASK_MIRROR_Y:
                        DrawMirrorY(self, col, x, y, r);
                        break;
                    }
                }
                int e = y - r + 1;
                if (e > 0)
                    FUN_00051894(self->mask, 0.0f, 0.0f, 0.0f, 0.0f, 16.0f, 16.0f, 480.0f, (float)e, FRONT, col);
                e = y + r - 1;
                if (e < SCREEN_HEIGHT)
                    FUN_00051894(self->mask, 0.0f, 0.0f, 0.0f, (float)e, 16.0f, 16.0f, 480.0f, 272.0f, FRONT, col);
                e = x - r + 1;
                if (e > 0)
                    FUN_00051894(self->mask, 0.0f, 0.0f, 0.0f, 0.0f, 16.0f, 16.0f, (float)e, 272.0f, FRONT, col);
                e = x + r - 1;
                if (e < SCREEN_WIDTH)
                    FUN_00051894(self->mask, 0.0f, 0.0f, (float)e, 0.0f, 16.0f, 16.0f, 480.0f, 272.0f, FRONT, col);
            }
            FUN_0005185c(self->mask);
        }
        if (self->unk40 && !(pass && t > MIDDLE)) {
            if (!self->grabbed) {
                int by = pass || sweep ? -1010 : 0;
                FUN_000503d0(DAT_00311170, by + self->mask->z);
                self->grabbed = 1;
            }
            Color white(128, 128, 128, 128);
            Sheet *old = FUN_00050534(DAT_00311170);
            int by = pass || sweep ? -1000 : 1000;
            FUN_00051398(old, by + self->mask->z);
            if (old) {
                float u = 0.0f;
                FUN_00051490(old, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
                for (int i = 0; i < STRIPS; i++) {
                    FUN_00051894(old, u, 0.0f, u, 0.0f, u + STRIP, 272.0f, u + STRIP, 272.0f, BEHIND, white);
                    u += STRIP;
                }
                FUN_0005185c(old);
            }
        }
        if (sweep) {
            Color faint(128, 128, 128, 1);
            Sheet *jet = (Sheet *)self->slots[3];
            FUN_00051398(jet, self->mask->z - 10000.0f);
            static float upper[4];
            static float lower[4];
            float slopeUpper = -(DAT_002ffb3c[3] - DAT_002ffb3c[1]) / (DAT_002ffb3c[2] - DAT_002ffb3c[0]);
            float slopeLower = (DAT_002ffb3c[6] - DAT_002ffb3c[4]) / (DAT_002ffb3c[7] - DAT_002ffb3c[5]);
            for (int i = 0; i < 4; i++) {
                upper[i] = 128.0f + size * (DAT_002ffb3c[i] - 128.0f);
                lower[i] = 128.0f + size * (DAT_002ffb3c[i + 4] - 128.0f);
            }
            FUN_00051490(jet, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
            FUN_00051da0(jet, 32.0f, 32.0f, (float)(x - 128) + upper[2], (float)(y - 128) + upper[3], FRONT, 0.0f,
                         32.0f, -1.0f, (float)(y - 128) + upper[3], FRONT, 0.0f, 0.0f, -1.0f,
                         (float)(y - 128) + upper[3] + slopeUpper * ((float)(x - 128) + upper[2]), FRONT, faint,
                         faint, faint);
            FUN_00051da0(jet, 0.0f, 0.0f, (float)(x - 128) + upper[2], (float)(y - 128) + upper[3], FRONT, 0.0f,
                         32.0f, (float)(x - 128) + upper[2], 273.0f, FRONT, 32.0f, 32.0f,
                         (float)(x - 128) + upper[2] + slopeLower * (272.0f - ((float)(y - 128) + upper[3])),
                         273.0f, FRONT, faint, faint, faint);
            FUN_00051894(jet, 0.0f, 0.0f, -8.0f, (float)(y - 128) + upper[3] - 2.0f, 32.0f, 32.0f,
                         (float)(x - 128) + upper[2] + 2.0f, 280.0f, FRONT, faint);
            FUN_0005185c(jet);
        }
    } else if (zoom) {
        float t = FUN_00292e38(self);
        float c;
        if (t <= FIRST_HALF)
            c = Clamp((FIRST_HALF - t) / (self->duration * DAT_002ffb64), DAT_002ffb68, DAT_002ffb6c);
        else
            c = Clamp((t - FIRST_HALF) / (self->duration * DAT_002ffb64), DAT_002ffb70, DAT_002ffb74);
        float scale = 1.0f + DAT_002ffb5c * c;
        float bright = 1.0f + DAT_002ffb60 * c;
        if (!self->grabbed) {
            FUN_000503d0(DAT_00311170, 203010.0f);
            self->grabbed = 1;
        }
        Color col(128, 128, 128, 128.0f * bright);
        Sheet *old = FUN_00050534(DAT_00311170);
        FUN_00051398(old, 204010.0f);
        if (old)
            DrawScaled(old, col, scale);
    }
}
