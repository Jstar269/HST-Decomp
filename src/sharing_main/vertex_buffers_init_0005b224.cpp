/* HSTMATCH module=hstp_trans_main.prx start=0x0005b224 end=0x0005b398 symbol=FUN_0005b224 lang=c++ */
/* Clone of src/eboot/vertex_buffers_init_0005a500.cpp: addresses substituted, the assertion of this module added by an AI agent; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Makes one or two vertex buffers and, unless told to keep them as they are, fills them with grey or white. */
#pragma inline_depth(8)
#pragma exceptions off
union Colour {
    unsigned char c[4];
    unsigned word;
    Colour() {}
    Colour(const Colour &other) { word = other.word; }
    Colour &operator=(const Colour &other) { word = other.word; return *this; }
    Colour(int red, int green, int blue, int alpha) { c[0] = red; c[1] = green; c[2] = blue; c[3] = alpha; }
};
struct C_0005b398 {
    unsigned colour;
    float rest[6];
    C_0005b398(); /* empty */
};
extern "C" {
void FUN_0005aff8(const char *, ...);
extern const char DAT_00376c9c[], DAT_00376cd8[]; /* the message and the file of an assertion */
extern const char DAT_00376cc8[];
}
#define ASSERT(condition, text, line) \
    if (!(condition)) { FUN_0005aff8(DAT_00376c9c, text, DAT_00376cd8, line); for (;;) {} }

struct VertexBuffers {
    char pad00[0x50];
    int buffers;             /* 0x50 one or two */
    int current;             /* 0x54 */
    int count;               /* 0x58 vertices in a buffer */
    int unk5c;
    int format;              /* 0x60 */
    C_0005b398 *vertex[2];   /* 0x64 */
    void Clear(int buffer, Colour colour)
    {
        for (int i = 0; i < count; i++)
            vertex[buffer][i].colour = colour.word;
    }
};

extern "C" void FUN_0005b224(VertexBuffers *self, int two, int count, int grey, int keep)
{
    ASSERT(self->buffers == 0, DAT_00376cc8, 293);
    self->buffers = two ? 2 : 1;
    self->current = 0;
    self->count = count;
    self->unk5c = 0;
    self->format = 0x1fc;
    for (int i = 0; i < self->buffers; i++) {
        self->vertex[i] = new C_0005b398[self->count];
        if (!keep)
            self->Clear(i, grey ? Colour(128, 128, 128, 255) : Colour(255, 255, 255, 255));
    }
}
