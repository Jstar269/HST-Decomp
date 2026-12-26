/* HSTMATCH module=hstp_trans_main.prx start=0x001a6030 end=0x001a6248 symbol=FUN_001a6030 lang=c++ */
/* Reconstruction by an AI agent: port of panel_fade_draw_0019953c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the FADE_HIDDEN test below the size choice has no effect and leaves no code; it only keeps the constant alive, as retail's registers show. */
/* Origin unknown: the original must use the hidden state a second time in a way that leaves no code, such as a check that was compiled out. */

/* Color as four bytes, passed by value in one register. */
struct Color {
    unsigned char r, g, b, a;
};

/* State of the picture; a negative value shows nothing either. */
enum Fade { FADE_IN, FADE_SHOWN, FADE_OUT, FADE_HIDDEN };

/* Kinds 0 to 2 are drawn at the panel's own place; 3 to 5 are drawn in the middle of the screen. */
enum { KIND_CENTERED = 3, KIND_HALF = 4, KIND_SQUARE = 5, KIND_NONE = 6 };

enum { SCREEN_W = 480, SCREEN_H = 272, ALPHA_FULL = 128, FADE_FRAMES = 15 };

struct Panel {
    int images[6];              /* 0x00, one for each kind */
    Fade fade;                  /* 0x18 */
    int kind;                   /* 0x1c */
    int frames;                 /* 0x20, frames left of the fade */
};

extern "C" {
void FUN_001a62d0(Panel *self, int image, Color color, float scale);
void FUN_00051e30(int image, int x, int y, int w, int h, int u, int v);
void FUN_00052354(float u0, float v0, float x0, float y0, float u1, float v1, float x1, float y1, int image,
                  Color color, float scale);
void FUN_000522c0(int image);
}

/* Draws the panel's picture, with its alpha taken from the running fade. */
extern "C" void FUN_001a6030(Panel *self)
{
    Color color;
    int w, h;
    Fade state = self->fade;
    int fade = state;
    const Fade &hidden = FADE_HIDDEN;
    color.r = ALPHA_FULL;
    color.g = ALPHA_FULL;
    color.b = ALPHA_FULL;
    color.a = ALPHA_FULL;
    if (fade == hidden || self->kind == KIND_NONE || fade < 0)
        return;
    switch (self->kind) {
    default:
        w = 512;
        h = 64;
        break;
    case KIND_HALF:
        w = 256;
        h = 64;
        break;
    case KIND_SQUARE:
        w = 256;
        h = 256;
        break;
    }
    if (fade == hidden)
        fade = state;
    int x = (SCREEN_W - w) >> 1;
    int y = (SCREEN_H - h) >> 1;
    if (fade == FADE_IN)
        color.a = (signed char)(ALPHA_FULL - self->frames * ALPHA_FULL / FADE_FRAMES);
    else if (fade == FADE_OUT)
        color.a = (signed char)((self->frames - 1) * ALPHA_FULL / FADE_FRAMES);
    if (self->kind < KIND_CENTERED) {
        FUN_001a62d0(self, self->images[self->kind], color, 255.0f);
    } else {
        FUN_00051e30(self->images[self->kind], 0, 0, SCREEN_W, SCREEN_H, 0, 0);
        FUN_00052354(0.0f, 0.0f, (float)x, (float)y, (float)w, (float)h, (float)(x + w), (float)(y + h),
                     self->images[self->kind], color, 255.0f);
        FUN_000522c0(self->images[self->kind]);
    }
}
