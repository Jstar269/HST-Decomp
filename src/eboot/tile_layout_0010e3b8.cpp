/* HSTMATCH module=EBOOT.BIN start=0x0010e3b8 end=0x0010e5b8 symbol=FUN_0010e3b8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane fm7); exact match verified; names and types await human review. */
/* Builds one quad per level of the tile's texture, submits them as sprites and lays the sprites out over the
   tile's rectangle, as a nine-part frame when sliced is set. */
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
struct Batch {
    int unk00;
    Texture **textures;     /* 0x04 */
    char pad08[0x10 - 0x08];
    Sprite **sprites;       /* 0x10 */
    char pad14[0x60 - 0x14];
    float x;                /* 0x60 */
    float y;                /* 0x64 */
    Sprite *GetSprite(unsigned i) const { return sprites[i]; }
};
extern "C" {
extern const char DAT_002d9210[];
void FUN_000ffca4(Sprite *sprite);
void FUN_00101630(Batch *batch, Quad *quads, int count);
void FUN_0010e5b8(Batch *batch, int x, int y, short width, short height, int arg5, int arg6, int count);
void FUN_0010ea04(Batch *batch, int x, int y, short width, short height, int arg5, int arg6, int count);
}

extern "C" void FUN_0010e3b8(Batch *batch, const Tile *tile, int count, bool sliced)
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
        quad.unk20 = DAT_002d9210;
    }
    FUN_00101630(batch, quads, count);
    for (int i = 0; i < count; i++)
        FUN_000ffca4(batch->GetSprite(i));
    if (sliced)
        FUN_0010ea04(batch, 0, 0, w, h, 0, 0, count);
    else
        FUN_0010e5b8(batch, 0, 0, w, h, 0, 0, count);
}
