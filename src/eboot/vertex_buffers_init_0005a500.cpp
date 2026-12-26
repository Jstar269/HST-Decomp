/* HSTMATCH module=EBOOT.BIN start=0x0005a500 end=0x0005a648 symbol=FUN_0005a500 lang=c++ */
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
struct C_0005a648 {
    unsigned colour;
    float rest[6];
    C_0005a648(); /* empty */
};
struct VertexBuffers {
    char pad00[0x50];
    int buffers;             /* 0x50 one or two */
    int current;             /* 0x54 */
    int count;               /* 0x58 vertices in a buffer */
    int unk5c;
    int format;              /* 0x60 */
    C_0005a648 *vertex[2];   /* 0x64 */
    void Clear(int buffer, Colour colour)
    {
        for (int i = 0; i < count; i++)
            vertex[buffer][i].colour = colour.word;
    }
};

extern "C" void FUN_0005a500(VertexBuffers *self, int two, int count, int grey, int keep)
{
    self->buffers = two ? 2 : 1;
    self->current = 0;
    self->count = count;
    self->unk5c = 0;
    self->format = 0x1fc;
    for (int i = 0; i < self->buffers; i++) {
        self->vertex[i] = new C_0005a648[self->count];
        if (!keep)
            self->Clear(i, grey ? Colour(128, 128, 128, 255) : Colour(255, 255, 255, 255));
    }
}
