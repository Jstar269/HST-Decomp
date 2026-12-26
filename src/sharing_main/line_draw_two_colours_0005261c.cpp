/* HSTMATCH module=hstp_trans_main.prx start=0x0005261c end=0x00052860 symbol=FUN_0005261c lang=c++ */
/* Clone of src/eboot/line_draw_two_colours_00051b5c.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of agy1224s5); exact match verified; names and types await human review. */
/* Draws a line that runs from one colour to another; the packed colours are split into four floats (alpha 128 is
   opaque). */
struct Vec4 {
    float x, y, z, w;
};
struct DrawList {
    char pad00[0x28];
    unsigned *cursor; /* 0x28 */
};
extern "C" unsigned *FUN_00037de8(unsigned *list, const Vec4 *from, const Vec4 *to, const Vec4 *from_colour, const Vec4 *to_colour);

extern "C" void FUN_0005261c(DrawList *list, unsigned packed0, unsigned packed1, float x0, float y0, float z0, float x1, float y1, float z1)
{
    Vec4 from, to;
    from.x = x0;
    from.y = y0;
    from.z = z0;
    from.w = 0.0f;
    to.x = x1;
    to.y = y1;
    to.z = z1;
    to.w = 0.0f;
    unsigned char *bytes0 = (unsigned char *)&packed0;
    float colour0_r, colour0_g, colour0_b, colour0_a;
    colour0_a = (float)bytes0[3] / 128.0f;
    colour0_b = (float)bytes0[2] / 255.0f;
    colour0_g = (float)bytes0[1] / 255.0f;
    colour0_r = (float)bytes0[0] / 255.0f;
    Vec4 colour0;
    colour0.x = colour0_r;
    colour0.y = colour0_g;
    colour0.z = colour0_b;
    colour0.w = colour0_a;
    unsigned char *bytes1 = (unsigned char *)&packed1;
    float colour1_r, colour1_g, colour1_b, colour1_a;
    colour1_a = (float)bytes1[3] / 128.0f;
    colour1_b = (float)bytes1[2] / 255.0f;
    colour1_g = (float)bytes1[1] / 255.0f;
    colour1_r = (float)bytes1[0] / 255.0f;
    Vec4 colour1;
    colour1.x = colour1_r;
    colour1.y = colour1_g;
    colour1.z = colour1_b;
    colour1.w = colour1_a;
    list->cursor = FUN_00037de8(list->cursor, &from, &to, &colour0, &colour1);
}
