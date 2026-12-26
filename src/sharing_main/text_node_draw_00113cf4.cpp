/* HSTMATCH module=hstp_trans_main.prx start=0x00113cf4 end=0x00113ee4 symbol=FUN_00113cf4 lang=c++ */
/* Clone of src/eboot/text_node_draw_0010d74c.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lanes ag3 and terraflex); exact match verified; names and types await human review. */
/* Draws a text node: works out its position and size from the parent's scale, then hands colour, position, shadow
   and clip rectangle to the text drawer. */
struct Vec2 {
    float x, y;
};
struct Colour {
    float r, g, b, a;
    Colour() {}
    Colour(const Colour &o) { r = o.r; g = o.g; b = o.b; a = o.a; }
};
struct Clip {
    short x0, y0, x1, y1;
};
struct Font {
    char pad00[0x5e];
    Clip clip;              /* 0x5e */
    void SetClip(short x0, short y0, short x1, short y1)
    {
        clip.x0 = x0;
        clip.y0 = y0;
        clip.x1 = x1;
        clip.y1 = y1;
    }
};
struct TextState {
    char pad00[0x40];
    Vec2 position;          /* 0x40 */
    char pad48[0x50 - 0x48];
    unsigned short align;   /* 0x50 */
    char pad52[0x70 - 0x52];
    Vec2 shadow;            /* 0x70 */
    void SetPosition(float x, float y, unsigned short a)
    {
        position.x = x;
        position.y = y;
        align = a;
    }
    void SetShadow(float x, float y)
    {
        shadow.x = x;
        shadow.y = y;
    }
};
struct TextNode {
    char pad00[0x7c];
    float alpha;            /* 0x07c */
    float scale_x;          /* 0x080 */
    char pad84[0x94 - 0x84];
    float scale_y;          /* 0x094 */
    char pad98[0xb0 - 0x98];
    float origin_x;         /* 0x0b0 */
    float origin_y;         /* 0x0b4 */
    char padb8[0xd0 - 0xb8];
    Vec2 position;          /* 0x0d0 */
    unsigned short align;   /* 0x0d8 */
    float width;            /* 0x0dc */
    float height;           /* 0x0e0 */
    Vec2 shadow;            /* 0x0e4 */
    char padec[0xf8 - 0xec];
    int text;               /* 0x0f8 */
    short x;                /* 0x0fc */
    short y;                /* 0x0fe */
    char pad100[4];
    short text_align;       /* 0x104 */
    float font_x;           /* 0x108 */
    float font_y;           /* 0x10c */
    float aspect;           /* 0x110 */
    float size;             /* 0x114 */
    char pad118[0x120 - 0x118];
    Colour colour;          /* 0x120 */
    Clip clip;              /* 0x130 */
    int style;              /* 0x138 */
    Vec2 text_shadow;       /* 0x13c */
    unsigned char hidden;   /* 0x144 */
    unsigned char kind;     /* 0x145 */
    float line_space;       /* 0x148 */
    char pad14c;
    unsigned char outlined; /* 0x14d */
};
extern "C" {
extern Font *DAT_003ba2c4;
extern TextState *DAT_003eaaac;
void FUN_000430d8(Font *font, float space);
void FUN_00107efc(TextNode *node);
void FUN_001a3da8(TextState *state, float width, float height);
void FUN_001a3db4(TextState *state, const Colour *colour);
void FUN_001a4b7c(TextState *state, int text, unsigned char outlined);
}

extern "C" void FUN_00113cf4(TextNode *self)
{
    FUN_00107efc(self);
    if (self->hidden || self->kind != 0)
        return;
    FUN_000430d8(DAT_003ba2c4, self->line_space);
    float width = self->scale_x * self->font_x;
    float height = self->scale_y * self->font_y;
    float final_width = self->aspect * (self->size * width);
    float final_height = self->size * height;
    int x = self->x;
    int y = self->y;
    unsigned char lift = self->size < 1.0f ? 1 : 0;
    self->position.x = self->origin_x + (float)x * self->scale_x;
    float row = (float)(short)(y + lift);
    self->position.y = self->origin_y + row * self->scale_y;
    self->align = self->text_align;
    self->width = final_width;
    self->height = final_height;
    self->shadow = self->text_shadow;

    if (self->text != 0) {
        Colour colour = self->colour;
        colour.a *= self->alpha;
        FUN_001a3db4(DAT_003eaaac, &colour);
        DAT_003eaaac->SetPosition(self->position.x, self->position.y, self->align);
        FUN_001a3da8(DAT_003eaaac, self->width, self->height);
        DAT_003eaaac->SetShadow(self->shadow.x, self->shadow.y);
        DAT_003ba2c4->SetClip(self->clip.x0, self->clip.y0, self->clip.x1, self->clip.y1);
        int outlined = self->outlined != 0;
        if (!outlined)
            outlined = self->style == 1;
        FUN_001a4b7c(DAT_003eaaac, self->text, outlined);
    }
}
