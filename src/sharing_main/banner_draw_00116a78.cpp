/* HSTMATCH module=hstp_trans_main.prx start=0x00116a78 end=0x00116cfc symbol=FUN_00116a78 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s2, Sonnet 5.6); exact match verified; names and types await human review. */
extern "C" {
void FUN_00110f4c(const char *fmt, const char *expr, const char *file, int line);
extern const char DAT_002d1384[], DAT_002d1350[], DAT_002d1344[];
}
#define HST_ASSERT(cond, line) do { if (!(cond)) { FUN_00110f4c(DAT_002d1384, DAT_002d1350, DAT_002d1344, line); for (;;) {} } } while (0)
struct Sprite { int m0; char pad[10]; unsigned short flags; };
struct SpriteRef { Sprite *sprite; };
struct Color { unsigned char r, g, b, a; };
struct Vec4 { float x, y, z, w; } __attribute__((aligned(16)));
struct Pos2 { float x, y; };
struct Gfx;
struct Draw {
    char pad0[0x40]; Pos2 pos; char pad1[0x50 - 0x48]; unsigned short angle; char pad2[0x70 - 0x52]; Pos2 origin;
    void Place(float x, float y, unsigned short a) { pos.x = x; pos.y = y; angle = a; }
    void SetOrigin(float x, float y) { origin.x = x; origin.y = y; }
};
struct Banner {
    char pad0[16]; SpriteRef *sprites; int count; char pad1[0x7c - 0x18];
    float alpha; float width; char pad2[0x94 - 0x84]; float height; char pad3[0xb0 - 0x98];
    float baseX; float baseY; char pad4[0xd0 - 0xb8];
    Pos2 draw; unsigned short angle; char pad5[2]; float drawW; float drawH; Pos2 origin;
    char pad6[0xf8 - 0xec]; void *tex; char pad7[0x8fc - 0xfc];
    short lift; char pad8[2]; float pivotX; float pivotY; short spin; unsigned char scaled;
    Sprite *Get(int i) { HST_ASSERT(i >= 0 && i < count, 1014); return sprites[i].sprite; }
};
extern "C" {
void FUN_00107efc(Banner *b, int a);
void FUN_000430d8(Gfx *g, float z);
void FUN_00043234(Gfx *g, const Color *c);
void FUN_00043664(Gfx *g, void *tex, const float *pos, int a);
void FUN_001a3db4(Draw *d, const Vec4 *v);
void FUN_001a3da8(Draw *d, float w, float h);
void FUN_001a4b7c(Draw *d, void *tex, int a);
extern int DAT_003eaae0;
extern Gfx *DAT_003ba2c4;
extern Draw *DAT_003eaaac;
}
extern "C" void FUN_00116a78(Banner *b)
{
    if (b->Get(0)->flags & 3)
        return;
    FUN_00107efc(b, 1);
    float scale = DAT_003eaae0 < 9 ? 1.15f : 0.85f;
    b->drawW = b->width * scale;
    b->drawH = b->height * scale;
    if (b->scaled) {
        b->draw.x = b->baseX - 0.5f * (b->drawW * b->pivotX);
        b->draw.y = b->baseY - 0.5f * (b->drawH * b->pivotY);
    } else {
        b->draw.x = b->baseX;
        b->draw.y = b->baseY;
    }
    b->angle = b->spin;
    b->draw.y -= (float)(b->lift / 2);
    if (DAT_003eaae0 < 9)
        b->origin.x = 0.0f;
    else
        b->origin.x = 0.0f;
    b->origin.y = 0.0f;
    Color c;
    c.a = (unsigned char)(unsigned int)(128.0f * b->alpha);
    c.r = 0;
    c.g = 0;
    c.b = 0;
    Vec4 v;
    v.w = b->alpha;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    FUN_000430d8(DAT_003ba2c4, 100000.5f);
    if (b->scaled) {
        FUN_001a3db4(DAT_003eaaac, &v);
        DAT_003eaaac->Place(b->draw.x, b->draw.y, b->angle);
        FUN_001a3da8(DAT_003eaaac, b->drawW, b->drawH);
        DAT_003eaaac->SetOrigin(b->origin.x, b->origin.y);
        FUN_001a4b7c(DAT_003eaaac, b->tex, 1);
    } else {
        FUN_00043234(DAT_003ba2c4, &c);
        FUN_00043664(DAT_003ba2c4, b->tex, &b->draw.x, 1);
    }
}
