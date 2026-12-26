/* HSTMATCH module=hstp_trans_main.prx start=0x000524d0 end=0x0005261c symbol=FUN_000524d0 lang=c++ */
/* Clone of src/eboot/line_draw_00051a10.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of agy1224s5); exact match verified; names and types await human review. */
/* Draws a line of one colour; the packed colour is split into four floats (alpha 128 is opaque). */
struct Vec4 {
    float x, y, z, w;
};
struct DrawList {
    char pad00[0x28];
    unsigned *cursor; /* 0x28 */
};
extern "C" unsigned *FUN_00037f94(unsigned *list, const Vec4 *from, const Vec4 *to, const Vec4 *colour);

extern "C" void FUN_000524d0(DrawList *list, unsigned packed, float x0, float y0, float x1, float y1, float z)
{
    Vec4 from, to;
    from.x = x0;
    from.y = y0;
    from.z = z;
    from.w = 0.0f;
    to.x = x1;
    to.y = y1;
    to.z = z;
    to.w = 0.0f;
    unsigned char *bytes = (unsigned char *)&packed;
    float colour_r, colour_g, colour_b, colour_a;
    colour_a = (float)bytes[3] / 128.0f;
    colour_b = (float)bytes[2] / 255.0f;
    colour_g = (float)bytes[1] / 255.0f;
    colour_r = (float)bytes[0] / 255.0f;
    Vec4 colour;
    colour.x = colour_r;
    colour.y = colour_g;
    colour.z = colour_b;
    colour.w = colour_a;
    list->cursor = FUN_00037f94(list->cursor, &from, &to, &colour);
}
