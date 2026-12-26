/* HSTMATCH module=hstp_trans_main.prx start=0x00110c70 end=0x00110e2c symbol=FUN_00110c70 lang=c++ */
/* Clone of src/eboot/tile_quads_0010aeb0.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane wf20261026); exact match verified; names and types await human review. */
/* Fills the tile's rectangle with copies of its texture and submits them as one batch of quads. */
enum { MAX_QUADS = 128 };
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
struct Batch {
    int unk00;
    Texture **textures;     /* 0x04 */
    char pad08[0x60 - 0x08];
    float x;                /* 0x60 */
    float y;                /* 0x64 */
};
extern "C" {
extern const char DAT_0037ffe4[];
void FUN_00107008(Batch *batch, Quad *quads, int count);
}
extern "C" void FUN_00110c70(Batch *batch, const Tile *tile)
{
    Quad quads[MAX_QUADS];
    int unk00 = tile->unk00;
    int texture = tile->texture;
    int level = tile->level;
    int unk1c = tile->unk1c;
    short x0 = tile->x0;
    short y0 = tile->y0;
    short x1 = tile->x1;
    short y1 = tile->y1;
    short unk18 = tile->unk18;
    /* From here on x1 and y1 hold the width and height of the rectangle. */
    x1 -= x0;
    y1 -= y0;
    batch->x = x0;
    batch->y = y0;
    short width = batch->textures[texture]->Width(level);
    short height = batch->textures[texture]->Height(level);
    int columns = (x1 + width - 1) / width;
    int rows = (y1 + height - 1) / height;
    int count = 0;
    for (int row = 0; row < rows; row++) {
        for (int column = 0; column < columns; column++) {
            Quad &quad = quads[count];
            quad.unk00 = unk00;
            quad.unk04 = 0;
            quad.texture = texture;
            quad.level = level;
            quad.x0 = column * width;
            quad.y0 = row * height;
            quad.x1 = width + quad.x0;
            quad.y1 = height + quad.y0;
            quad.unk18 = unk18;
            quad.unk1c = unk1c;
            quad.unk20 = DAT_0037ffe4;
            count++;
        }
    }
    FUN_00107008(batch, quads, count);
}
