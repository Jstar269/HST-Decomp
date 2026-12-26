/* HSTMATCH module=hstp_trans_main.prx start=0x002bee50 end=0x002befc0 symbol=FUN_002bee50 lang=c99 */
/* Reconstruction by an AI agent: port of struct_array_shift_002af480.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern char DAT_003abef4[], DAT_003abfa4[], DAT_003abf44[];
extern void FUN_002be7c0(const char *, ...);

struct Pair { int a, b; };
struct Arr26 { struct Pair v[26]; };
#include "hst/menu_state.h"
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

void FUN_002bee50(struct Elem *param_1,int param_2)
{
  if (param_2 < 0 || param_2 >= 100) {
      FUN_002be7c0(DAT_003abef4, DAT_003abfa4, DAT_003abf44, 24);
      for (;;) {}
  }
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
