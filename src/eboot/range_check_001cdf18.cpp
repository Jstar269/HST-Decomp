/* HSTMATCH module=EBOOT.BIN start=0x001cdf18 end=0x001ce020 symbol=FUN_001cdf18 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (ds11 near-miss restructured: derived-to-base pointer compare, 16-aligned Vec4 buffers, && chain returning !ok); corrected by an AI agent (Claude Code, claude-opus-5-6): the vectors and the calls that return them by value are typed, and the pieces of the text are written as one expression; exact match verified; names and types await human review. */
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
extern Player *DAT_0034a118;
extern const float DAT_002ea2dc;
extern const float DAT_002ea2e0;
int FUN_001cde28(Target *);
int FUN_001ce028(View *, Target *);
int FUN_001ce020(Target *);
Vec4 FUN_000542e8(const Vec4 &a, const Vec4 &b);                          /* a - b */
Vec4 FUN_000c3f38(const Vec4 &v);                                        /* unit vector */
float FUN_001cdda8(const Vec4 &a, const Vec4 &b);                        /* dot product */
float FUN_001cdd68(const float &v, const float &low, const float &high); /* clamp */
float FUN_0000c5bc(float v);
}

static inline bool Sees(View *self, Target *target)
{
  if (FUN_001cde28(target) && FUN_001ce028(self, target) && target != DAT_0034a118 && FUN_001ce020(target) < 1000) {
    Vec4 dir = FUN_000c3f38(FUN_000542e8(target->GetPos(), self->eye));
    return FUN_0000c5bc(FUN_001cdd68(FUN_001cdda8(self->dir, dir), DAT_002ea2dc, DAT_002ea2e0)) < self->angle;
  }
  return false;
}

/* Whether the target is out of the view: not a candidate, or outside its angle. */
extern "C" bool FUN_001cdf18(View *self, Target **ref)
{
  return !Sees(self, *ref);
}
