/* HSTMATCH module=EBOOT.BIN start=0x000b8118 end=0x000b8250 symbol=FUN_000b8118 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): compare scene players and index 24-byte angle records; exact match verified; names and types await human review. */
#include "hst/net_slots.h"
#include "hst/match_cfg.h"
#include "hst/chara_player.h"
typedef unsigned char u8;

struct M4 { float m[16]; };
struct Big {
  char pad0[512];
  float f200;
  char pad1[16];
  float f214;
  char pad2[704 - 536];
};

struct Self {
  char pad0[60];
  u8 b3c;
  u8 b3d;
  char pad1[2];
  int f40;
  char pad2[12];
  int f50;
  int f54;
  int f58;
  float f5c;
  int f60;
  int f64;
  char pad3[8];
  int f70;
  float f74;
  float f78;
  char pad7c[12];
  struct AngleRecord { float angle; char pad04[20]; } records[];
};

extern "C" {
extern CharaScene *DAT_003386b0;
extern u8 DAT_003386b8;
extern SlotSelector *DAT_00338ac4;
extern MatchCfg *DAT_00338b44;
extern void *DAT_003313c4;
extern void FUN_000b8250(struct M4 *m, struct Self *self);
extern void FUN_0005b9d0(struct Big *b, void *p);
extern float FUN_0000c000(float f);
extern float FUN_0005c318(struct Big *b);
extern void FUN_0005ba00(struct Big *b, int n);

}

extern "C" void FUN_000b8118(struct Self *self)
{
  self->b3c = 0;
  self->b3d = 0;
  self->f40 = 0;
  self->f50 = 0;
  self->f54 = 0;
  self->f58 = 0;
  self->f5c = 1.0f;
  self->f60 = 0;
  self->f70 = 0;
  self->f74 = 0.0f;
  CharaScene *g = DAT_003386b0;
  if (g != 0) {
    int idx = (DAT_003386b8 != 0 && DAT_00338ac4 != 0)
                  ? DAT_00338ac4->cur : 0;
    CharaPlayer **arr = g->players;
    int j = DAT_00338b44->unk50;
    int a = arr[idx]->unk144;
    int b = arr[j]->unk144;
    self->f74 = (a != b) ? 1.0f : 0.0f;
  }
  struct Big big;
  struct M4 m;
  FUN_000b8250(&m, self);
  FUN_0005b9d0(&big, DAT_003313c4);
  int k = self->f64;
  float f1 = self->records[k].angle;
  big.f200 = f1;
  big.f214 = FUN_0000c000(0.008726646f * f1);
  self->f78 = 0.008726646f * FUN_0005c318(&big);
  FUN_0005ba00(&big, -1);
}
