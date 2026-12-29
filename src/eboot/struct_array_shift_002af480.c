/* HSTMATCH module=EBOOT.BIN start=0x002af480 end=0x002af5b0 symbol=FUN_002af480 lang=c99 */
/* Reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): use the end of the 100-element array; exact match verified; names and types await human review. */
struct Pair { int a, b; };
struct Arr26 { struct Pair v[26]; };
struct Vec4 { float x, y, z, w; };
struct Vec2 { float x, y; };

struct Elem {
  int f00;
  int f04;
  struct Arr26 arr;
  unsigned char b;
  char pad[3];
  int fdc;
  int fe0;
  struct Vec4 q;
  struct Vec4 r;
  struct Vec2 s;
  int f10c;
  struct Vec2 t0;
  struct Vec2 t1;
  int u0;
  int u1;
  int u2;
  int u3;
  int u4;
};

void FUN_002af480(struct Elem *param_1,int param_2)
{
  struct Elem *src;
  struct Elem *dst = param_1 + 100;

  src = dst - param_2;

  while (param_1 < src) {
    src--;
    dst--;
    dst->f00 = src->f00;
    dst->f04 = src->f04;
    dst->arr = src->arr;
    dst->b = src->b;
    dst->fdc = src->fdc;
    dst->fe0 = src->fe0;
    dst->q = src->q;
    dst->r = src->r;
    dst->s = src->s;
    dst->f10c = src->f10c;
    dst->t0 = src->t0;
    dst->t1 = src->t1;
    dst->u0 = src->u0;
    dst->u1 = src->u1;
    dst->u2 = src->u2;
    dst->u3 = src->u3;
    dst->u4 = src->u4;
  }
}
