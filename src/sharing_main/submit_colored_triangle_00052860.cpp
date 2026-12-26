/* HSTMATCH module=hstp_trans_main.prx start=0x00052860 end=0x00052c14 symbol=FUN_00052860 lang=c++ */
/* Clone of src/eboot/submit_colored_triangle_00051da0.cpp (hstclone.py tag c1222e0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct V { float x, y, z, w; };
struct Self { char pad00[40]; void *f40; };
extern "C" void *FUN_00037cec(void *, const V *, const V *, const V *, const V *, const V *, const V *, const V *, const V *, const V *);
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
extern "C" void FUN_00052860(Self *s, unsigned ca, unsigned cb, unsigned cc,
    float u0, float v0, float x0, float y0, float z0,
    float u1, float v1, float x1, float y1, float z1,
    float u2, float v2, float x2, float y2, float z2)
{
    V a, b, c, uv0, uv1, uv2, color0, color1, color2;
    a.x = x0; a.y = y0; a.z = z0; a.w = 0.0f;
    b.x = x1; b.y = y1; b.z = z1; b.w = 0.0f;
    c.x = x2; c.y = y2; c.z = z2; c.w = 0.0f;
    uv0.x = u0; uv0.y = v0; uv0.z = 1.0f; uv0.w = 0.0f;
    uv1.x = u1; uv1.y = v1; uv1.z = 1.0f; uv1.w = 0.0f;
    uv2.x = u2; uv2.y = v2; uv2.z = 1.0f; uv2.w = 0.0f;
    unpack(color0, ca);
    unpack(color1, cb);
    unpack(color2, cc);
    s->f40 = FUN_00037cec(s->f40, &a, &b, &c, &uv0, &uv1, &uv2, &color0, &color1, &color2);
}
