/* HSTMATCH module=hstp_trans_main.prx start=0x00114f88 end=0x001151c4 symbol=FUN_00114f88 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
enum { MAX_QUADS = 9 };
struct Texture {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int Width(int level);
    virtual int Height(int level);
};
struct Tile {
    int unk00;
    int unk04;
    int texture;            /* 0x08 */
    int level;              /* 0x0c */
    short x0, y0, x1, y1;   /* 0x10 */
    short unk18;
    int unk1c;
};
struct Quad : Tile {
    const char *unk20;
};
struct Sprite;
extern "C" {
extern const char DAT_002d1384[];
extern const char DAT_002d1350[];
extern const char DAT_002d1344[];
void FUN_00110f4c(const char *, ...);
extern const char DAT_0037ffe4[];
void FUN_001055d8(Sprite *sprite);
void FUN_00107008(struct Batch *batch, Quad *quads, int count);
void FUN_001151c4(struct Batch *batch, int x, int y, short width, short height, int arg5, int arg6, int count);
void FUN_00115ca8(struct Batch *batch, int x, int y, short width, short height, int arg5, int arg6, int count);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00110f4c(DAT_002d1384, txt, DAT_002d1344, line); for (;;) {} } } while (0)

struct SpriteVec {
    Sprite **data;
    int size;
    Sprite *operator[](unsigned i) const { return data[i]; }
};

struct Batch {
    int unk00;
    Texture **textures;     /* 0x04 */
    char pad08[0x10 - 0x08];
    SpriteVec sprites;      /* 0x10 */
    char pad18[0x60 - 0x18];
    float x;                /* 0x60 */
    float y;                /* 0x64 */
    int GetSpriteNum() const { return sprites.size; }
    Sprite *GetSprite(int i) const {
        HST_ASSERT(i >= 0 && i < GetSpriteNum(), DAT_002d1350, 1014);
        return sprites[i];
    }
};

extern "C" void FUN_00114f88(Batch *batch, const Tile *tile, int count, bool sliced)
{
    Quad quads[MAX_QUADS];
    short x0 = tile->x0;
    short y0 = tile->y0;
    short x1 = tile->x1;
    short y1 = tile->y1;
    short unk18 = tile->unk18;
    short w = x1 - x0;
    short h = y1 - y0;
    batch->x = x0;
    batch->y = y0;
    for (int i = 0; i < count; i++) {
        Quad &quad = quads[i];
        int texture = tile->texture;
        int level = tile->level + i;
        short width = batch->textures[texture]->Width(level);
        short height = batch->textures[texture]->Height(level);
        quad.unk00 = tile->unk00;
        quad.unk04 = 0;
        quad.texture = texture;
        quad.level = level;
        quad.x0 = 0;
        quad.y0 = 0;
        quad.x1 = width + quad.x0;
        quad.y1 = height + quad.y0;
        quad.unk18 = unk18;
        quad.unk1c = tile->unk1c;
        quad.unk20 = DAT_0037ffe4;
    }
    FUN_00107008(batch, quads, count);
    for (int i = 0; i < count; i++)
        FUN_001055d8(batch->GetSprite(i));
    if (sliced)
        FUN_00115ca8(batch, 0, 0, w, h, 0, 0, count);
    else
        FUN_001151c4(batch, 0, 0, w, h, 0, 0, count);
}
