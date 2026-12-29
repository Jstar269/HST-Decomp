/* HSTMATCH module=hstp_trans_main.prx start=0x000ae42c end=0x000ae658 symbol=FUN_000ae42c lang=c++ */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): typed the scene, rule flags, vectors and record inputs; corrected by an AI agent (Claude Code, claude-opus-5-6): C++, with a random number generator in the record whose constructor sets the seed to 1, as in player_court_play and player_hit; exact match verified; names and types await human review. */
#include "hst/scene.h"
#include "hst/rule_obj.h"
#include "hst/vec.h"

typedef struct {
  char pad00[0x144];
  short unk144;
  char pad146[2];
  short unk148;
  char pad14a[0x168 - 0x14a];
  int unk168;
} Unk_000aba38;

extern "C" {
extern Scene *DAT_003e19f0;
extern RuleObj *DAT_003e1e84;
}

/* A random number generator: one word, 1 to begin with. */
struct Random {
  unsigned seed;
  Random() : seed(1) {}
};

struct Rec {
  Float4 a;
  Float4 b;
  int z0;
  int z1;
  int z2;
  Random random;           /* 0x2c */
  char b0 : 1;
  char b1 : 2;
  char b2 : 3;
  short b3 : 3;
  char e : 5;
  char f : 2;
  char h : 1;
  char i : 1;
  char j : 1;
  short g : 8;
  short s52;
  unsigned char c54;
  unsigned char c55;
  char pad[8];
};

extern "C" {
void FUN_000918d8(Ball *, Float4 *, Float4 *);
void FUN_000114c0(void *, int, int);
void FUN_00054e7c(void *, Float4 *);
void FUN_000a2a0c(void *, void *);
void FUN_001228c0(Obj *, Rec *, bool, int);
}

extern "C" void FUN_000ae42c(Unk_000aba38 *self, const Float4 *pos, const Float4 *vel)
{
  Float4 va = *pos;
  Float4 vb = *vel;
  FUN_000918d8(DAT_003e19f0->ball, &va, &vb);
  if (DAT_003e19f0->state == 7) return;
  Rec w;
  FUN_000114c0(&w, 0, sizeof(Rec));
  int s1 = self->unk148;
  int s0 = self->unk144;
  w.b0 = 0;
  FUN_00054e7c(&w, &va);
  FUN_00054e7c(&w.b, &vb);
  w.b1 = s0;
  w.b2 = s1;
  w.b3 = 0;
  w.e = 0;
  w.g = 0;
  w.f = 1;
  w.h = 0;
  w.i = 0;
  w.j = 0;
  w.z0 = 0;
  w.z1 = 0;
  w.z2 = 0;
  w.s52 = 0;
  FUN_000a2a0c(&w.random, &self->unk168);
  w.c54 = 0;
  w.c55 = 0;
  FUN_001228c0(DAT_003e19f0->unk9c, &w, !DAT_003e1e84->unk5c[0], 1);
}
