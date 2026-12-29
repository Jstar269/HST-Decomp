/* HSTMATCH module=hstp_trans_main.prx start=0x001dc5f4 end=0x001dc6fc symbol=FUN_001dc5f4 lang=c++ */
/* Clone of src/eboot/range_check_001cdf18.cpp (hstclone.py tag c064507): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the vectors and the calls that return them by value are typed, and the pieces of the text are written as one expression; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (ds11 near-miss restructured: derived-to-base pointer compare, 16-aligned Vec4 buffers, && chain returning !ok); exact match verified; names and types await human review. */
#include "hst/vec4_math.h"

struct Target {
  virtual int V0();
  virtual int V1();
  virtual int V2();
  virtual int V3();
  virtual int V4();
  virtual int V5();
  virtual const Vec4 &GetPos();
};

struct PlayerHead { char pad[0xe0]; };
struct Player : PlayerHead, Target {};

struct View {
  char pad00[0x20];
  Vec4 dir;                   /* 0x20 */
  Vec4 eye;                   /* 0x30 */
  float angle;                /* 0x40 half angle of the view */
};

extern "C" {
extern Player *DAT_003f3450;
extern const float DAT_00391f34;
extern const float DAT_00391f38;
int FUN_001dc504(Target *);
int FUN_001dc704(View *, Target *);
int FUN_001dc6fc(Target *);
Vec4 FUN_00054e34(const Vec4 &a, const Vec4 &b);                          /* a - b */
Vec4 FUN_000c77a0(const Vec4 &v);                                        /* unit vector */
float FUN_001dc484(const Vec4 &a, const Vec4 &b);                        /* dot product */
float FUN_001dc444(const float &v, const float &low, const float &high); /* clamp */
float FUN_0000c5d4(float v);
}

static inline bool Sees(View *self, Target *target)
{
  if (FUN_001dc504(target) && FUN_001dc704(self, target) && target != DAT_003f3450 && FUN_001dc6fc(target) < 1000) {
    Vec4 dir = FUN_000c77a0(FUN_00054e34(target->GetPos(), self->eye));
    return FUN_0000c5d4(FUN_001dc444(FUN_001dc484(self->dir, dir), DAT_00391f34, DAT_00391f38)) < self->angle;
  }
  return false;
}

/* Whether the target is out of the view: not a candidate, or outside its angle. */
extern "C" bool FUN_001dc5f4(View *self, Target **ref)
{
  return !Sees(self, *ref);
}
