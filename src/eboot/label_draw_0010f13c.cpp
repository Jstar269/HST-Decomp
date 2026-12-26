/* HSTMATCH module=EBOOT.BIN start=0x0010f13c end=0x0010f38c symbol=FUN_0010f13c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lanes fm8 and fm10); exact match verified; names and types await human review. */
/* Draws a text label: scales it by language, centres it on its origin when asked and draws it in black with the
   label's alpha through either of the two text drawers. */
enum { LANGUAGE_WIDE_FIRST = 9 };
struct Vec2 {
    float x, y;
};
struct Colour {
    float r, g, b, a;
    Colour() {}
    Colour(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
} __attribute__((aligned(16)));
struct Colour4b {
    unsigned char r, g, b, a;
    Colour4b() {}
    Colour4b(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) : r(r_), g(g_), b(b_), a(a_) {}
};
struct Font;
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
struct TextPlacement {
    Vec2 position;          /* 0x00 */
    unsigned short align;   /* 0x08 */
    float width;            /* 0x0c */
    float height;           /* 0x10 */
    Vec2 shadow;            /* 0x14 */
};
struct Item {
    char pad00[0xe];
    unsigned short flags;   /* 0x0e */
};
struct Label {
    char pad00[0x10];
    Item **items;           /* 0x010 */
    char pad14[0x7c - 0x14];
    float alpha;            /* 0x07c */
    float scale_x;          /* 0x080 */
    char pad84[0x94 - 0x84];
    float scale_y;          /* 0x094 */
    char pad98[0xb0 - 0x98];
    Vec2 origin;            /* 0x0b0 */
    char padb8[0xd0 - 0xb8];
    TextPlacement place;    /* 0x0d0 */
    char padec[0xf8 - 0xec];
    int text;               /* 0x0f8 */
    char padfc[0x8fc - 0xfc];
    short line_height;      /* 0x8fc */
    char pad8fe[0x900 - 0x8fe];
    Vec2 extent;            /* 0x900 */
    short align;            /* 0x908 */
    unsigned char centred;  /* 0x90a */
};
extern "C" {
extern Font *DAT_00310fc4;
extern TextState *DAT_0034176c;
extern int DAT_003417a4;
void FUN_00042ff4(Font *font, float space);
void FUN_00043150(Font *font, const Colour4b *colour);
void FUN_00043580(Font *font, int text, const TextPlacement *place, int outlined);
void FUN_00102490(Label *label, int arg);
void FUN_00197458(TextState *state, float width, float height);
void FUN_00197464(TextState *state, const Colour *colour);
void FUN_00198228(TextState *state, int text, int outlined);
}

extern "C" void FUN_0010f13c(Label *self)
{
    if ((self->items[0]->flags & 3) != 0)
        return;
    FUN_00102490(self, 1);
    float scale = DAT_003417a4 < LANGUAGE_WIDE_FIRST ? 1.15f : 0.85f;
    self->place.width = self->scale_x * scale;
    self->place.height = self->scale_y * scale;
    if (self->centred) {
        self->place.position.x = self->origin.x - 0.5f * (self->place.width * self->extent.x);
        self->place.position.y = self->origin.y - 0.5f * (self->place.height * self->extent.y);
    } else {
        self->place.position.x = self->origin.x;
        self->place.position.y = self->origin.y;
    }
    self->place.align = self->align;
    self->place.position.y -= (float)(self->line_height / 2);
    if (DAT_003417a4 < LANGUAGE_WIDE_FIRST)
        self->place.shadow.x = 0.0f;
    else
        self->place.shadow.x = 0.0f;
    self->place.shadow.y = 0.0f;
    Colour4b bytes(0, 0, 0, (unsigned int)(128.0f * self->alpha));
    Colour colour(0.0f, 0.0f, 0.0f, self->alpha);
    FUN_00042ff4(DAT_00310fc4, 100000.5f);
    if (self->centred) {
        FUN_00197464(DAT_0034176c, &colour);
        DAT_0034176c->SetPosition(self->place.position.x, self->place.position.y, self->place.align);
        FUN_00197458(DAT_0034176c, self->place.width, self->place.height);
        DAT_0034176c->SetShadow(self->place.shadow.x, self->place.shadow.y);
        FUN_00198228(DAT_0034176c, self->text, 1);
    } else {
        FUN_00043150(DAT_00310fc4, &bytes);
        FUN_00043580(DAT_00310fc4, self->text, &self->place, 1);
    }
}
