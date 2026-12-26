/* HSTMATCH module=hstp_trans_main.prx start=0x00196e34 end=0x0019709c symbol=FUN_00196e34 lang=c++ data=0x00388188 bss=0x003ea868 */
/* Reconstruction by an AI agent: port of lobby_message_window_init_0018a6e8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Sets up the message window of the lobby: finds the name and the two lines of its layout, colours them and gives them
   the shadow and the font size. */
#define TEXT_COUNT 3                /* the name and two lines */
#define LINE_COUNT 2
#define COLOR_NAME 0x80808080
#define COLOR_LINE 0x80151515

struct Vec2 {
    float x, y;
};

struct Vec4 {
    float x, y, z, w;
};

struct TextNode {
    char pad00[0x64];
    float offsetY;                  /* 0x64 */
    char pad68[0x108 - 0x68];
    Vec2 fontScale;                 /* 0x108 */
    char pad110[0x118 - 0x110];
    unsigned color;                 /* 0x118 */
    char pad11c[4];
    Vec4 colorScaled;               /* 0x120 */
    char pad130[0x13c - 0x130];
    Vec2 shadow;                    /* 0x13c */
    char pad144[0x14c - 0x144];
    unsigned char fixedLayout;      /* 0x14c */
};

struct LayoutNode {
    char pad00[0x20];
    TextNode *text;                 /* 0x20 */
};

struct MessageWindow {
    char pad00[0x74];
    LayoutNode *frame;              /* 0x74 */
    TextNode *text[TEXT_COUNT];     /* 0x78 */
    char pad84[4];
    float textY[TEXT_COUNT];        /* 0x88 */
};

extern "C" {
extern float DAT_00388168;          /* 4020, depth of the window */
extern int DAT_003eaae0;            /* language */
extern const char DAT_00388194[];   /* path of the layout file */
extern const char DAT_003881c4[];   /* "lobby_messe" */
extern const char DAT_003881d0[];   /* "lob_m_rr0" */
extern const char DAT_003881dc[];   /* "lob_m_name0" */
extern const char DAT_003881e8[];   /* "lob_m_mes14%d" */

void FUN_00109a44(MessageWindow *, const char *path, int flag);
void FUN_00108e6c(MessageWindow *, float depth);
void *FUN_00109304(MessageWindow *, const char *name, int flag);
LayoutNode *FUN_00108124(void *parent, const char *name);
void FUN_000143b0(char *buf, const char *format, ...);              /* sprintf */
void FUN_000224c0(float scale, Vec4 *out, const Vec4 *in);
void FUN_00113a50(TextNode *);      /* lays the text out again */
}

static inline Vec4 Scale(float s, const Vec4 *v)
{
    Vec4 r;
    FUN_000224c0(s, &r, v);
    return r;
}

static inline void SetFixedLayout(TextNode *text, unsigned char fixed)
{
    text->fixedLayout = fixed;
    if (text->fixedLayout == 0)
        FUN_00113a50(text);
}

extern "C" void FUN_00196e34(MessageWindow *self)
{
    static float shadowX = 0.5f;
    static float shadowY = 0.0f;
    static Vec2 fontScale = { 1.0f, 1.0f };
    char name[64];
    Vec4 nameColor;
    Vec4 lineColor;

    FUN_00109a44(self, DAT_00388194, 1);
    FUN_00108e6c(self, DAT_00388168);
    self->frame = FUN_00108124(FUN_00109304(self, DAT_003881c4, 0), DAT_003881d0);

    TextNode *text = FUN_00108124(FUN_00109304(self, DAT_003881c4, 0), DAT_003881dc)->text;
    text->color = COLOR_NAME;
    nameColor.x = 128.0f;
    nameColor.y = 128.0f;
    nameColor.z = 128.0f;
    nameColor.w = 128.0f;
    text->colorScaled = Scale(0.008f, &nameColor);
    self->text[0] = text;
    self->textY[0] = text->offsetY;

    for (int i = 0; i < LINE_COUNT; i++) {
        FUN_000143b0(name, DAT_003881e8, i);
        text = FUN_00108124(FUN_00109304(self, DAT_003881c4, 0), name)->text;
        text->color = COLOR_LINE;
        lineColor.x = 21.0f;
        lineColor.y = 21.0f;
        lineColor.z = 21.0f;
        lineColor.w = 128.0f;
        text->colorScaled = Scale(0.008f, &lineColor);
        self->text[i + 1] = text;
        self->textY[i + 1] = text->offsetY;
    }

    for (int i = 0; i < TEXT_COUNT; i++) {
        text = self->text[i];
        text->shadow.x = shadowX;
        text->shadow.y = shadowY;
        text = self->text[i];
        text->fontScale = fontScale;
        FUN_00113a50(text);
        if (DAT_003eaae0 < 9)
            SetFixedLayout(self->text[i], 1);
        else
            SetFixedLayout(self->text[i], 0);
    }
}
