/* HSTMATCH module=hstp_trans_main.prx start=0x00052f68 end=0x00053150 symbol=FUN_00052f68 lang=c++ */
/* Clone of src/eboot/sprite_emit_000524a8.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lanes hst-camera-near and fm11); exact match verified; names and types await human review. */
/* Writes the GE commands of one textured rectangle: two vertices inside the list, jumped over by the list itself;
   the alpha of the colour is doubled and capped. */
#pragma inline_depth(8)
union Colour {
    unsigned abgr;
    struct {
        unsigned char r, g, b, a;
    } part;
};
struct SpriteVertex {
    unsigned short u, v;
    unsigned colour;
    float x, y, z;
    void Set(float new_u, float new_v, const unsigned &new_colour, float new_x, float new_y, float new_z)
    {
        u = (unsigned short)new_u;
        v = (unsigned short)new_v;
        colour = new_colour;
        x = new_x;
        y = new_y;
        z = new_z;
    }
};
struct DrawList {
    char pad00[0x28];
    unsigned *cursor; /* 0x28 */
};
extern "C" {
extern int DAT_00376a50; /* highest alpha */
}
static inline int Min(const int &a, const int &b) { return a < b ? a : b; }
static inline unsigned Base(const void *address) { return (((unsigned)address >> 24) & 0xf) << 16 | 0x10000000; }
static inline unsigned Address(unsigned command, const void *address) { return ((unsigned)address & 0xffffff) | command; }

extern "C" void FUN_00052f68(DrawList *list, Colour colour, float u0, float v0, float x0, float y0, float u1, float v1, float x1,
                             float y1, float z)
{
    unsigned *cursor = list->cursor;
    colour.part.a = Min(DAT_00376a50, colour.part.a * 2);
    int depth = (int)z & 0xffff;
    cursor[0] = Base(cursor + 11);
    cursor[1] = Address(0x8000000, cursor + 11);
    cursor += 2;
    SpriteVertex *vertex = (SpriteVertex *)cursor;
    cursor += 10;
    vertex[0].Set(u0, v0, colour.abgr, x0, y0, (float)depth);
    vertex[1].Set(u1, v1, colour.abgr, x1, y1, (float)depth);
    cursor[0] = 0x1e000001;
    cursor[1] = 0x1280019e;
    cursor += 2;
    cursor[0] = Base(vertex);
    cursor[1] = Address(0x1000000, vertex);
    cursor += 2;
    *cursor++ = 0x4060002;
    list->cursor = cursor;
}
