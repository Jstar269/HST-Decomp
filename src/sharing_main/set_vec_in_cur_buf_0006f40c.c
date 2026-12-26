/* HSTMATCH module=hstp_trans_main.prx start=0x0006f40c end=0x0006f4b4 symbol=FUN_0006f40c lang=c99 */
/* Reconstruction by an AI agent: port of set_vec_in_cur_buf_0006ddb4.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_002cc5d8[];
extern const char DAT_002cc5c8[];
extern const char DAT_002cc5bc[];
extern void FUN_0006f3e0(const char *, ...);

struct Vec3 { float x, y, z; };
struct Entry { char pad[4]; struct Vec3 v; char pad2[12]; };
struct Obj { char pad[0x54]; int cur; int maxVertex; int pad2[2]; struct Entry *bufs[2]; };

void FUN_0006f40c(struct Obj *p, int n, struct Vec3 *v)
{
    if (!(n < p->maxVertex)) { FUN_0006f3e0(DAT_002cc5d8, DAT_002cc5c8, DAT_002cc5bc, 146); for (;;) {} }
  p->bufs[p->cur][n].v.x = v->x;
  p->bufs[p->cur][n].v.y = v->y;
  p->bufs[p->cur][n].v.z = v->z;
}
