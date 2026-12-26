/* HSTMATCH module=EBOOT.BIN start=0x000ddd64 end=0x000ddf10 symbol=FUN_000ddd64 lang=c++ */
/* Reconstruction by an AI agent: port of court_in_bounds_000e1f50.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
struct Body { char pad[0x110]; float height; };
struct Game { char pad[0x88]; Body *body; };
struct Vec3 { float x, y, z; };
struct Court { char pad[0x1420]; float netWidth; };
struct Shot { char pad0[0x45]; unsigned char doubles; char pad1[0x12]; int side; };
extern "C" {
extern float fabsf(float);
extern Game *DAT_003386b0;
extern float DAT_002d279c;
extern Court *DAT_003402a0;
}
extern "C" int FUN_000ddd64(Shot *s, const Vec3 *p, unsigned char serve)
{
    float h = DAT_003386b0->body->height;
    if (fabsf(p->y + h) > 0.005f)
        return 0;
    float r = DAT_002d279c * h;
    float w = (s->doubles || serve) ? 4.5f * 0.9144f : 6.0f * 0.9144f;
    w += r;
    if (serve) {
        if (s->side > 0) {
            if (p->x > r + 0.5f * DAT_003402a0->netWidth)
                return 0;
            if (p->x < -w)
                return 0;
        } else {
            if (p->x < -(r + 0.5f * DAT_003402a0->netWidth))
                return 0;
            if (p->x > w)
                return 0;
        }
    } else {
        if (fabsf(p->x) > w)
            return 0;
    }
    if (p->z <= 0.0f)
        return 0;
    float d = serve ? 7.0f * 0.9144f : 13.0f * 0.9144f;
    d += r;
    if (p->z > d)
        return 0;
    return 1;
}
