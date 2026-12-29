/* HSTMATCH module=hstp_trans_main.prx start=0x000fae98 end=0x000fb29c symbol=FUN_000fae98 lang=c++ */
/* Reconstruction by an AI agent: port of hud_shade_draw_000f57a4.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is passed on to the draw function; exact match verified; names and types await human review. */
/* Draws the players' name plates of the match display: the user's side first and, in a doubles match, the partners' plates. */
#pragma inline_depth(8)

struct Color { unsigned char r, g, b, a; };

struct Rect {
    unsigned color;
    short x0, y0, x1, y1, z;
};

struct NamePlate {
    char pad00[8];
    int width;                          /* 0x08 */
    int height;                         /* 0x0c */
};

struct HudPlayer {
    char pad000[0x788];
    NamePlate plate;                    /* 0x788 */
};

struct Game {
    char pad00[0x70];
    HudPlayer *player[4];               /* 0x70 */
};

struct Pane {
    char pad00[0x60];
    float x, y;                         /* 0x60 */
    char pad68[0x10];
    float alpha;                        /* 0x78 */
};

struct PlateHud {
    char pad00[0x54];
    unsigned char hidden;               /* 0x54 */
    char pad55[3];
    Pane *pane[2];                      /* 0x58 */
    char pad60[0x80];
    Rect *rect[4];                      /* 0xe0 */
};

struct MatchState {
    char pad00[0x45];
    unsigned char singles;              /* 0x45 */

    bool IsDoubles() const { return !(singles != 0); }
};

extern Game *DAT_003e19f0;
extern MatchState *DAT_003e1e84;

extern "C" {
void FUN_00108aec(PlateHud *self);
void FUN_00051e30(void *tex, int a, int b, int w, int h, int c, int d);
void FUN_00052354(void *tex, Color col, float u0, float v0, float x0, float y0, float u1, float v1, float x1, float y1, float z);
void FUN_000522c0(void *tex);
}

static inline void DrawRect(float px, float py, int width, float ax, float ay, void *tex, Rect *r, int u, int v)
{
    unsigned c = r->color;
    Color col;
    col.r = c;
    col.g = c >> 8;
    col.b = c >> 16;
    col.a = c >> 24;
    int w = r->x1 - r->x0;
    int h = r->y1 - r->y0;
    int ix = (int)(px + (float)r->x0 + ((1.0f - ax) * (float)w) / 2.0f);
    int iy = (int)(py + (float)r->y0 + ((1.0f - ay) * (float)h) / 2.0f);
    FUN_00051e30(tex, 0, 0, 480, 272, 0, 0);
    float scale = 32.0f / (float)width;
    FUN_00052354(tex, col, (float)u, (float)v, (float)ix, (float)iy, (float)(u + w), (float)(v + h),
                 (float)ix + ax * ((float)w * scale), (float)iy + ay * ((float)h * scale), (float)r->z);
    FUN_000522c0(tex);
}

static inline void DrawPlate(const Pane *pane, NamePlate *plate, Rect *rect, int width)
{
    rect->color = ((unsigned)(unsigned char)(int)(128.0f * pane->alpha) << 24) | 0x808080;
    DrawRect(pane->x, pane->y, width, 1.0f, 1.0f, plate, rect, 0, 0);
}

extern "C" void FUN_000fae98(PlateHud *self)
{
    if (self->hidden)
        return;
    FUN_00108aec(self);
    for (int i = 0; i < 2; i++) {
        NamePlate *plate = &DAT_003e19f0->player[i]->plate;
        Rect *rect = self->rect[i];
        int width = plate->width;
        int height = plate->height;
        rect->x1 = rect->x0 + width;
        rect->y1 = rect->y0 + height;
        const Pane *pane = self->pane[i];
        DrawPlate(pane, plate, rect, width);
        if (DAT_003e1e84->IsDoubles()) {
            NamePlate *plate = &DAT_003e19f0->player[i + 2]->plate;
            Rect *rect = self->rect[i + 2];
            int width = plate->width;
            int height = plate->height;
            rect->x1 = rect->x0 + width;
            rect->y1 = rect->y0 + height;
            DrawPlate(pane, plate, rect, width);
        }
    }
}
