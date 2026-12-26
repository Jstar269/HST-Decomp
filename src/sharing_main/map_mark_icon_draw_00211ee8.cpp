/* HSTMATCH module=hstp_trans_main.prx start=0x00211ee8 end=0x00212154 symbol=FUN_00211ee8 lang=c++ */
/* Reconstruction by an AI agent: port of map_mark_icon_draw_00203680.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Draws the icon of one mark of the map, tinted, when all of it is on the drawing area. */
#define ICON_SIZE 42

union Color {
    struct { unsigned char r, g, b, a; } c;
    unsigned value;
    Color() {}
    Color(int r, int g, int b, int a) { c.a = a; c.r = r; c.g = g; c.b = b; }
};

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Texture;
struct Camera;

struct Mark {
    float distance;             /* 0x1c */
    int kind;                   /* 0x20 */
    float scale;                /* 0x24 */
    unsigned char red;          /* 0x28 */
    unsigned char green;        /* 0x29 */
    unsigned char blue;         /* 0x2a */
};

struct Map {
    char pad000[0x1c];
    Mark marks[13];             /* 0x01c */
    char pad0ec[0xf0 - 0xec];
    unsigned char red;          /* 0x0f0 */
    unsigned char green;        /* 0x0f1 */
    unsigned char blue;         /* 0x0f2 */
    char pad0f3[0x520 - 0xf3];
    Texture *icons;             /* 0x520 */
};

extern "C" {
extern float DAT_00397258;      /* 1 */
extern Camera *DAT_003da704;
void FUN_0005c878(Camera *, float *, float *, float *, float *, float *, float *);
void FUN_00052354(Texture *, unsigned color, float u0, float v0, float x0, float y0, float u1, float v1, float x1, float y1, float z);
}

static inline void Quad(Texture *t, const Color &color, float u0, float v0, float x0, float y0, float u1, float v1, float x1, float y1, float z)
{
    FUN_00052354(t, color.value, u0, v0, x0, y0, u1, v1, x1, y1, z);
}

extern "C" void FUN_00211ee8(Map *self, int index, float scale, int alpha, const Vec4 &at)
{
    Vec4 pos = at;
    if (DAT_00397258 == 0.0f)
        return;
    float a, b, width, height, e, f;
    FUN_0005c878(DAT_003da704, &a, &b, &width, &height, &e, &f);
    float s = scale / 2.0f;
    float dx = s * (width / 480.0f);
    float x0 = pos.x - dx;
    float dy = s * (height / 272.0f);
    float y0 = pos.y - dy;
    float x1 = pos.x + dx;
    float y1 = pos.y + dy;
    if (10.0f < x0 && x1 < 4086.0f && 10.0f < y0 && y1 < 4086.0f) {
        Color color(self->red * self->marks[index].red / 255, self->green * self->marks[index].green / 255, self->blue * self->marks[index].blue / 255, (int)(alpha * DAT_00397258));
        int kind = self->marks[index].kind;
        x0 += -1808.0f;
        y0 += -1912.0f;
        x1 += -1808.0f;
        y1 += -1912.0f;
        Quad(self->icons, color, kind * ICON_SIZE, 0.0f, x0, y0, (kind + 1) * ICON_SIZE, ICON_SIZE, x1, y1, 65280.0f);
    }
}
