/* HSTMATCH module=hstp_trans_main.prx start=0x00052c14 end=0x00052f68 symbol=FUN_00052c14 lang=c++ */
/* Clone of src/eboot/submit_colored_triangle_00052154.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Submit a triangle with one colour per corner and no texture coordinates; see submit_colored_triangle_00051da0.cpp. */
struct V { float x, y, z, w; };
struct Self { char pad00[40]; void *f40; };
extern "C" void *FUN_00037c1c(void *, const V *, const V *, const V *, const V *, const V *, const V *);
inline void unpack(V &col, const unsigned &color)
{
    const unsigned char *p = reinterpret_cast<const unsigned char *>(&color);
    float r, g, b, a;
    a = float(p[3]) / 128.0f;
    b = float(p[2]) / 255.0f;
    g = float(p[1]) / 255.0f;
    r = float(p[0]) / 255.0f;
    col.x = r;
    col.y = g;
    col.z = b;
    col.w = a;
}
extern "C" void FUN_00052c14(Self *s, unsigned ca, unsigned cb, unsigned cc,
    float x0, float y0, float z0,
    float x1, float y1, float z1,
    float x2, float y2, float z2)
{
    V a, b, c, color0, color1, color2;
    a.x = x0; a.y = y0; a.z = z0; a.w = 0.0f;
    b.x = x1; b.y = y1; b.z = z1; b.w = 0.0f;
    c.x = x2; c.y = y2; c.z = z2; c.w = 0.0f;
    unpack(color0, ca);
    unpack(color1, cb);
    unpack(color2, cc);
    s->f40 = FUN_00037c1c(s->f40, &a, &b, &c, &color0, &color1, &color2);
}
