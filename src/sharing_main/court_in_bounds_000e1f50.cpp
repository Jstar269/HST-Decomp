/* HSTMATCH module=hstp_trans_main.prx start=0x000e1f50 end=0x000e20fc symbol=FUN_000e1f50 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s2, Sonnet 5.6); exact match verified; names and types await human review. */
struct Body { char pad[0x110]; float height; };
struct Game { char pad[0x88]; Body *body; };
struct Vec3 { float x, y, z; };
struct Court { char pad[0x1420]; float netWidth; };
struct Shot { char pad0[0x45]; unsigned char doubles; char pad1[0x12]; int side; };
extern "C" {
extern float fabsf(float);
extern Game *DAT_003e19f0;
extern float DAT_00378884;
extern Court *DAT_003e95e0;
}
extern "C" int FUN_000e1f50(Shot *s, const Vec3 *p, unsigned char serve)
{
    float h = DAT_003e19f0->body->height;
    if (fabsf(p->y + h) > 0.005f)
        return 0;
    float r = DAT_00378884 * h;
    float w = (s->doubles || serve) ? 4.5f * 0.9144f : 6.0f * 0.9144f;
    w += r;
    if (serve) {
        if (s->side > 0) {
            if (p->x > r + 0.5f * DAT_003e95e0->netWidth)
                return 0;
            if (p->x < -w)
                return 0;
        } else {
            if (p->x < -(r + 0.5f * DAT_003e95e0->netWidth))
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
