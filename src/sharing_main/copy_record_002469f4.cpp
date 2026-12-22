/* HSTMATCH module=hstp_trans_main.prx start=0x002469f4 end=0x00246e48 symbol=FUN_002469f4 lang=c++ */
/* Clone of src/eboot/copy_record_00236890.cpp (hstclone.py tag c1222e0): addresses substituted; exact match verified; names and types await human review. */
/* Hand-written reconstruction from the disassembly (started from wip/copy_record_pending_002469f4.cpp); exact match verified; names and types await human review. */
typedef unsigned char uchar;
#include "hst/vec.h"
struct Pre {
  int m000;
  struct Pair { char a, b; } m04[8];
  float m014;
  float m018;
  Float4 v01c;
  Float4 v02c;
  Float4 v03c;
  short m04c;
  short m04e;
  float m050;
  int m054;
  float m058;
  float m05c;
  short m60[9];
  float m074;
  float m078;
  float m07c;
  float m080;
  float m084;
  int m088;
  float m08c;
  float m090;
  int m094;
  float m098;
  float m09c;
  float m0a0;
  float m0a4;
  short m0a8;
  short m0aa;
  short m0ac;
  short m0ae;
  float m0b0;
  float m0b4;
  float m0b8;
  char m0bc;
  char m0bd;
  char m0be;
  char m0bf;
  char m0c0;
  char m0c1;
  char m0c2;
  char m0c3;
};

struct ByteTriple { uchar a, b, c; };
struct Post {
  char m10c[15];
  float m11c;
  float m120;
  float m124;
  float m128;
  Float4 v12c;
  float m13c;
  float m140;
  float m144;
  float m148;
  float m14c;
  float m150;
  float m154;
  char m158;
  char m159;
  float m15c;
  struct WordPair { int a, b; } m160[12];
  float m1c0;
  float m1c4;
  float m1c8;
  float m1cc;
  float m1d0;
  float m1d4;
  float m1d8;
  float m1dc;
  float m1e0;
  float m1e4;
  char m1e8;
  float m1ec;
  float m1f0;
  float m1f4;
  float m1f8;
  float m1fc;
  float m200;
  float m204;
  float m208;
  float m20c;
  float m210;
  float m214;
  float m218;
  float m21c;
  float m220;
  ByteTriple m224;
  ByteTriple m227;
  ByteTriple m22a;
};

struct ShortVector { short *data; int size; unsigned capacity; };
struct Big {
  Pre pre;
  ShortVector sub[6];
  Post post;
};

extern "C" ShortVector *FUN_00246e48(ShortVector *dst, const ShortVector *src);

extern "C" Big *FUN_002469f4(Big *self, const Big *o)
{
  self->pre = o->pre;
  ShortVector *d = self->sub;
  FUN_00246e48(&d[0], &o->sub[0]);
  FUN_00246e48(&d[1], &o->sub[1]);
  d = &self->sub[2];
  FUN_00246e48(&d[0], &o->sub[2]);
  FUN_00246e48(&d[1], &o->sub[3]);
  d = &self->sub[4];
  FUN_00246e48(&d[0], &o->sub[4]);
  FUN_00246e48(&d[1], &o->sub[5]);
  self->post = o->post;
  return self;
}
