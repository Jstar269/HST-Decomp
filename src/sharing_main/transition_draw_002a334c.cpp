/* HSTMATCH module=hstp_trans_main.prx start=0x002a334c end=0x002a4444 symbol=FUN_002a334c lang=c++ bss=0x003f3b54 */
/* Reconstruction by an AI agent: port of transition_draw_00291d40.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern const int DAT_003a89e4[];                    /* largest radius of the mask for each kind */
extern float DAT_003a8a00, DAT_003a8a04;      /* limits of the progress, a pair for each clamp */
extern int DAT_003a8a08;                      /* how far the mask moves sideways */
extern float DAT_003a8a0c, DAT_003a8a10, DAT_003a8a14, DAT_003a8a18;
extern int DAT_003a8a1c, DAT_003a8a20;        /* start of the sweep */
extern int DAT_003a8a24, DAT_003a8a28;        /* and its way */
extern float DAT_003a8a2c, DAT_003a8a30;      /* size at the start and what it grows by */
extern float DAT_003a8a34, DAT_003a8a38;
extern float DAT_003a8a3c;                    /* frame of the sound */
extern float DAT_003a8a40, DAT_003a8a44;
extern float DAT_003a8a48[8];                 /* the two edges behind the mask: x0, y0, x1, y1 */
extern float DAT_003a8a68, DAT_003a8a6c;      /* what the size and the brightness change by */
extern float DAT_003a8a70;                    /* part of the duration */
extern float DAT_003a8a74, DAT_003a8a78, DAT_003a8a7c, DAT_003a8a80;
extern const char DAT_003a8a84[];                   /* "jet_transion" */
extern char DAT_003eaad8[];                         /* sounds */
extern char DAT_003ba4b0[];                         /* the captured screen */
float FUN_002a4444(SlotListObj *);
void FUN_001c0984(void *sounds, const char *name);
void FUN_00050cac(void *capture, float z);
Sheet *FUN_00050e10(void *capture);
void FUN_00051d38(Sheet *, float z);
void FUN_00051e30(Sheet *, int, int, int, int, int, int);
void FUN_00052354(Sheet *, float u0, float v0, float x0, float y0, float u1, float v1, float x1, float y1, float z,
                  unsigned int color);
void FUN_00052860(Sheet *, float u0, float v0, float x0, float y0, float z0, float u1, float v1, float x1, float y1,
                  float z1, float u2, float v2, float x2, float y2, float z2, unsigned int color0,
                  unsigned int color1, unsigned int color2);
void FUN_000522c0(Sheet *);
}

static inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}

/* The mask in two halves that mirror each other: left and right, or above and below. */
static inline void DrawMirrorX(SlotListObj *self, Color c, int x, int y, int r)
{
    FUN_00052354(self->mask, 0.0f, 0.0f, (float)(x - r), (float)(y - r), 127.0f, 255.0f, (float)x, (float)(y + r),
                 FRONT, c);
    FUN_00052354(self->mask, 127.0f, 0.0f, (float)x, (float)(y - r), 0.0f, 255.0f, (float)(x + r), (float)(y + r),
                 FRONT, c);
}

static inline void DrawMirrorY(SlotListObj *self, Color c, int x, int y, int r)
{
    FUN_00052354(self->mask, 0.0f, 0.0f, (float)(x - r), (float)(y - r), 255.0f, 127.0f, (float)(x + r), (float)y,
                 FRONT, c);
    FUN_00052354(self->mask, 0.0f, 127.0f, (float)(x - r), (float)y, 255.0f, 0.0f, (float)(x + r), (float)(y + r),
                 FRONT, c);
}

/* The captured screen around its middle, `scale` times its size. */
static inline void DrawScaled(Sheet *sheet, Color c, float scale)
{
    float u = 0.0f;
    float x = 240.0f * (1.0f - scale);
    float y = 136.0f * (1.0f - scale);
    FUN_00051e30(sheet, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
    for (int i = 0; i < STRIPS; i++) {
        FUN_00052354(sheet, u, 0.0f, x, y, u + STRIP, 272.0f, x + STRIP * scale, y + 272.0f * scale, BEHIND, c);
        u += STRIP;
        x += STRIP * scale;
    }
    FUN_000522c0(sheet);
}

/* Draws the transition: the mask that closes over the old screen and opens on the new one, or the old screen that
   zooms and fades. */
extern "C" void FUN_002a334c(SlotListObj *self)
{
    int kind = self->kind;
    bool pass = kind == KIND_PASS;
    bool sweep = kind == KIND_SWEEP;
    bool zoom = kind == KIND_ZOOM;
    if (self->mask != 0 && self->duration > 0.0f && FUN_002a4444(self) <= 60.0f) {
        float size = 1.0f;
        Color col(128, 128, 128, 128);
        if (self->unk40 && !pass && !sweep) {
            static Color dim(128, 128, 128, 1);
            col = dim;
        }
        int largest = DAT_003a89e4[self->kind];
        int r = 0;
        int x = 240;
        int y = 136;
        float t = FUN_002a4444(self);
        if (t <= FIRST_HALF) {
            float c = Clamp((FIRST_HALF - t) / self->duration, DAT_003a8a00, DAT_003a8a04);
        } else if (pass) {
            float c;
            if (t <= MIDDLE) {
                c = Clamp((t - FIRST_HALF) / (self->duration / 2.0f), DAT_003a8a0c, DAT_003a8a10);
                x = (int)(240.0f - (float)DAT_003a8a08 * (1.0f - c * c));
            } else {
                c = Clamp((LAST - t) / (self->duration / 2.0f), DAT_003a8a14, DAT_003a8a18);
                x = (int)(240.0f + (float)DAT_003a8a08 * (1.0f - c * c));
            }
            r = (int)((float)largest * (c * c));
        } else if (sweep) {
            float c = Clamp((t - FIRST_HALF) / self->duration, DAT_003a8a34, DAT_003a8a38);
            x = (int)((float)DAT_003a8a1c + (float)DAT_003a8a24 * c);
            y = (int)((float)DAT_003a8a20 + (float)DAT_003a8a28 * c);
            size = DAT_003a8a2c + DAT_003a8a30 * c;
            r = (int)(128.0f * size);
            if (t < DAT_003a8a3c && t + self->step >= DAT_003a8a3c)
                FUN_001c0984(DAT_003eaad8, DAT_003a8a84);
        } else {
            float c = Clamp((t - FIRST_HALF) / self->duration, DAT_003a8a40, DAT_003a8a44);
            r = (int)((float)largest * (c * c));
        }
        if (r != largest || self->unk40) {
            FUN_00051e30(self->mask, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
            if (pass) {
                if (r > 0)
                    FUN_00052354(self->mask, 0.0f, 0.0f, (float)(x - r), (float)(y - r), 127.0f, 127.0f,
                                 (float)(x + r), (float)(y + r), FRONT, col);
            } else if (sweep) {
                if (r > 0)
                    FUN_00052354(self->mask, 0.0f, 0.0f, (float)(x - r), (float)(y - r), 255.0f, 255.0f,
                                 (float)(x + r), (float)(y + r), FRONT, col);
            } else {
                if (r > 0) {
                    switch (self->direction) {
                    case MASK_WHOLE:
                        FUN_00052354(self->mask, 0.0f, 0.0f, (float)(x - r), (float)(y - r), 255.0f, 255.0f,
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
                    FUN_00052354(self->mask, 0.0f, 0.0f, 0.0f, 0.0f, 16.0f, 16.0f, 480.0f, (float)e, FRONT, col);
                e = y + r - 1;
                if (e < SCREEN_HEIGHT)
                    FUN_00052354(self->mask, 0.0f, 0.0f, 0.0f, (float)e, 16.0f, 16.0f, 480.0f, 272.0f, FRONT, col);
                e = x - r + 1;
                if (e > 0)
                    FUN_00052354(self->mask, 0.0f, 0.0f, 0.0f, 0.0f, 16.0f, 16.0f, (float)e, 272.0f, FRONT, col);
                e = x + r - 1;
                if (e < SCREEN_WIDTH)
                    FUN_00052354(self->mask, 0.0f, 0.0f, (float)e, 0.0f, 16.0f, 16.0f, 480.0f, 272.0f, FRONT, col);
            }
            FUN_000522c0(self->mask);
        }
        if (self->unk40 && !(pass && t > MIDDLE)) {
            if (!self->grabbed) {
                int by = pass || sweep ? -1010 : 0;
                FUN_00050cac(DAT_003ba4b0, by + self->mask->z);
                self->grabbed = 1;
            }
            Color white(128, 128, 128, 128);
            Sheet *old = FUN_00050e10(DAT_003ba4b0);
            int by = pass || sweep ? -1000 : 1000;
            FUN_00051d38(old, by + self->mask->z);
            if (old) {
                float u = 0.0f;
                FUN_00051e30(old, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
                for (int i = 0; i < STRIPS; i++) {
                    FUN_00052354(old, u, 0.0f, u, 0.0f, u + STRIP, 272.0f, u + STRIP, 272.0f, BEHIND, white);
                    u += STRIP;
                }
                FUN_000522c0(old);
            }
        }
        if (sweep) {
            Color faint(128, 128, 128, 1);
            Sheet *jet = (Sheet *)self->slots[3];
            FUN_00051d38(jet, self->mask->z - 10000.0f);
            static float upper[4];
            static float lower[4];
            float slopeUpper = -(DAT_003a8a48[3] - DAT_003a8a48[1]) / (DAT_003a8a48[2] - DAT_003a8a48[0]);
            float slopeLower = (DAT_003a8a48[6] - DAT_003a8a48[4]) / (DAT_003a8a48[7] - DAT_003a8a48[5]);
            for (int i = 0; i < 4; i++) {
                upper[i] = 128.0f + size * (DAT_003a8a48[i] - 128.0f);
                lower[i] = 128.0f + size * (DAT_003a8a48[i + 4] - 128.0f);
            }
            FUN_00051e30(jet, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
            FUN_00052860(jet, 32.0f, 32.0f, (float)(x - 128) + upper[2], (float)(y - 128) + upper[3], FRONT, 0.0f,
                         32.0f, -1.0f, (float)(y - 128) + upper[3], FRONT, 0.0f, 0.0f, -1.0f,
                         (float)(y - 128) + upper[3] + slopeUpper * ((float)(x - 128) + upper[2]), FRONT, faint,
                         faint, faint);
            FUN_00052860(jet, 0.0f, 0.0f, (float)(x - 128) + upper[2], (float)(y - 128) + upper[3], FRONT, 0.0f,
                         32.0f, (float)(x - 128) + upper[2], 273.0f, FRONT, 32.0f, 32.0f,
                         (float)(x - 128) + upper[2] + slopeLower * (272.0f - ((float)(y - 128) + upper[3])),
                         273.0f, FRONT, faint, faint, faint);
            FUN_00052354(jet, 0.0f, 0.0f, -8.0f, (float)(y - 128) + upper[3] - 2.0f, 32.0f, 32.0f,
                         (float)(x - 128) + upper[2] + 2.0f, 280.0f, FRONT, faint);
            FUN_000522c0(jet);
        }
    } else if (zoom) {
        float t = FUN_002a4444(self);
        float c;
        if (t <= FIRST_HALF)
            c = Clamp((FIRST_HALF - t) / (self->duration * DAT_003a8a70), DAT_003a8a74, DAT_003a8a78);
        else
            c = Clamp((t - FIRST_HALF) / (self->duration * DAT_003a8a70), DAT_003a8a7c, DAT_003a8a80);
        float scale = 1.0f + DAT_003a8a68 * c;
        float bright = 1.0f + DAT_003a8a6c * c;
        if (!self->grabbed) {
            FUN_00050cac(DAT_003ba4b0, 203010.0f);
            self->grabbed = 1;
        }
        Color col(128, 128, 128, 128.0f * bright);
        Sheet *old = FUN_00050e10(DAT_003ba4b0);
        FUN_00051d38(old, 204010.0f);
        if (old)
            DrawScaled(old, col, scale);
    }
}
