/* HSTMATCH module=hstp_trans_main.prx start=0x0023697c end=0x00237b74 symbol=FUN_0023697c lang=c++ rodata=0x002d9ff0 */
/* Reconstruction by an AI agent: port of prop_update_00227408.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* One frame of a court prop: waits for the ball (or the end of the serve), then flies off or plays its motion with a
   burst of particles, and comes back at the next serve. */
#include "hst/court_prop_update.h"

extern "C" {
extern Ctx *DAT_003e19f0;
extern float DAT_0039ae10[];
extern float DAT_0039ada8[];
extern const Mat4 DAT_002cc260;
void FUN_00055b64(void *, void *);
void FUN_000224c0(float, V4 *, const V4 *);
V4 *FUN_0002245c(V4 *, const V4 *, const V4 *);
float FUN_00022500(const V4 *, const V4 *);
float FUN_00022e6c(float);
V4 *FUN_0009575c(void *);
double FUN_0000b184(double);
void FUN_00237b74(Prop *, int);
void FUN_00237f18(Prop *);
void FUN_000d2350(void *, Mat4 *, int, float, float, int, float);
void FUN_000587ac(float, void *, int, int);
void FUN_00059ba8(float, void *, int);
void FUN_00059ac0(void *, unsigned char, int);
void FUN_00059d68(void *, int);
void FUN_00059c1c(float, void *, int);
void FUN_0005ff00(float, void *);
void FUN_00059ca4(void *, int);
void FUN_00059e58(void *);
void FUN_0005fec8(void *);
}

static inline V4 Scale(float s, V4 v)
{
  V4 r;
  FUN_000224c0(s, &r, &v);
  return r;
}

static inline V4 Sub(const V4 &a, const V4 &b)
{
  V4 r;
  FUN_0002245c(&r, &a, &b);
  return r;
}

static inline float Len(const V4 &v)
{
  return FUN_00022e6c(FUN_00022500(&v, &v));
}

static inline void SetState(Prop *self, int s)
{
  if (self->state != s) {
    self->state = s;
    self->active = 1;
  }
}

static inline bool TracksDone(Prop *self)
{
  for (int i = self->first; i <= self->Last(); i++) {
    float len = self->tracks[i].anim ? self->tracks[i].anim->clip->length : 0.0f;
    if (self->tracks[i].time < len)
      return false;
  }
  return true;
}

/* The particle system of the match. */
static inline void *Particles() { return DAT_003e19f0->effects->particles; }

extern "C" void FUN_0023697c(Prop *self)
{
  void *fx = Particles();
  Mat4 mat = DAT_002cc260;
  switch (self->state) {
  case 0: {
    SetState(self, 1);
    FUN_00055b64(self->shape, self->mat);
    FUN_00055b64(self->unkb0, self->mat);
    int m = self->kind;
    if (m == 1 || m == 23 || m == 24 || m == 25 || m == 11 || m == 15)
      FUN_00055b64(self->anim, self->mat);
    break;
  }
  case 1: {
    self->active = 0;
    Hit hit = DAT_003e19f0->court->hit;
    int k;
    if ((self->unka0 == 0 && hit.model == self->shape) ||
        (((k = self->kind) == 15 || k == 11 || k == 9 || k == 1 || k == 23 || k == 24 || k == 25) &&
         self->serve == DAT_003e19f0->match->serve)) {
      int m = self->kind;
      if (m == 1 || m == 23 || m == 24 || m == 25 || m == 11 || m == 15) {
        SetState(self, 3);
        self->serve = DAT_003e19f0->match->serve;
      } else {
        SetState(self, 2);
        self->serve = DAT_003e19f0->match->serve;
        self->vel = Scale(DAT_0039ae10[self->kind], DAT_003e19f0->court->ballVel);
        float a = (float)FUN_0000b184((double)DAT_0039ada8[self->kind]);
        float b = (float)FUN_0000b184((double)self->vel.y);
        if (a > b)
          self->vel.y = DAT_0039ada8[self->kind];
        else
          self->vel.y = -self->vel.y;
      }
    } else if (hit.model == self->shape) {
      FUN_00237b74(self, 0);
      if (self->kind == 13) {
        mat = DAT_002cc260;
        mat.r3.x = self->pos.x;
        mat.r3.y = self->pos.y;
        mat.r3.z = self->pos.z;
        mat.r3.w = self->pos.w;
        FUN_000d2350(fx, &mat, 60, 3500.0f, 1.0f, 1, 0.0f);
      } else if (self->kind == 18) {
        mat = DAT_002cc260;
        mat.r3.x = self->pos.x;
        mat.r3.y = self->pos.y;
        mat.r3.z = self->pos.z;
        mat.r3.w = self->pos.w;
        FUN_000d2350(fx, &mat, 61, 3500.0f, 1.0f, 1, 0.0f);
      }
    }
    if (self->kind == 13) {
      self->counter++;
      self->unk130 = (float)self->counter;
      if (self->counter >= 600) {
        self->counter = 0;
        self->unk130 = 0.0f;
      }
    }
    break;
  }
  case 2:
    if (self->active) {
      mat = DAT_002cc260;
      mat.r3.y = 10.0f;
      FUN_00055b64(self->shape, &mat);
      V4 pos = self->center;
      int variant = 1;
      V4 ball = DAT_003e19f0->court->ballPos;
      if (Len(Sub(pos, ball)) < 1.5f)
        variant = 1;
      for (int i = 0; i < 4; i++) {
        Player *p = DAT_003e19f0->players[i];
        if (p) {
          V4 other = *FUN_0009575c(p->body);
          if (Len(Sub(pos, other)) < 1.5f)
            variant = 2;
        }
      }
      if (variant == 1) {
        mat = DAT_002cc260;
        mat.r3.x = self->center.x;
        mat.r3.y = self->center.y;
        mat.r3.z = self->center.z;
        mat.r3.w = self->center.w;
        FUN_000d2350(fx, &mat, 0x203, 3500.0f, 1.0f, 1, 0.0f);
        FUN_000d2350(fx, &mat, 0x227, 3500.0f, 1.0f, 1, 0.0f);
      } else if (variant == 2) {
        mat = DAT_002cc260;
        mat.r3.x = self->center.x;
        mat.r3.y = self->center.y;
        mat.r3.z = self->center.z;
        mat.r3.w = self->center.w;
        FUN_000d2350(fx, &mat, 0x22c, 3500.0f, 1.0f, 1, 0.0f);
        FUN_000d2350(fx, &mat, 0x227, 3500.0f, 1.0f, 1, 0.0f);
      }
    }
    FUN_00237b74(self, 0);
    self->active = 0;
    FUN_00237f18(self);
    break;
  case 3:
    if (self->active) {
      FUN_000587ac(0.0f, self->anim, 0, 0);
      FUN_00059ba8(1.0f, self->anim, -1);
      self->speed = 1.0f;
      FUN_00059ac0(self->anim, 0, -1);
      self->loop = 0;
      FUN_00059d68(self->anim, -1);
      self->speedBefore = self->speed;
      mat = DAT_002cc260;
      mat.r3.y = 10.0f;
      FUN_00055b64(self->shape, &mat);
      V4 pos = self->center;
      int variant = 1;
      V4 ball = DAT_003e19f0->court->ballPos;
      if (Len(Sub(pos, ball)) < 1.5f)
        variant = 1;
      for (int i = 0; i < 4; i++) {
        Player *p = DAT_003e19f0->players[i];
        if (p) {
          V4 other = *FUN_0009575c(p->body);
          if (Len(Sub(pos, other)) < 1.5f)
            variant = 2;
        }
      }
      if (variant == 1) {
        mat = DAT_002cc260;
        mat.r3.x = self->center.x;
        mat.r3.y = self->center.y;
        mat.r3.z = self->center.z;
        mat.r3.w = self->center.w;
        FUN_000d2350(fx, &mat, 0x203, 3500.0f, 1.0f, 1, 0.0f);
        FUN_000d2350(fx, &mat, 0x227, 3500.0f, 1.0f, 1, 0.0f);
      } else if (variant == 2) {
        mat = DAT_002cc260;
        mat.r3.x = self->center.x;
        mat.r3.y = self->center.y;
        mat.r3.z = self->center.z;
        mat.r3.w = self->center.w;
        FUN_000d2350(fx, &mat, 0x22c, 3500.0f, 1.0f, 1, 0.0f);
        FUN_000d2350(fx, &mat, 0x227, 3500.0f, 1.0f, 1, 0.0f);
      }
    }
    FUN_00237b74(self, 0);
    self->active = 0;
    if (TracksDone(self)) {
      FUN_00059c1c(0.0f, self->anim, -1);
      FUN_0005ff00(0.0f, self->anim);
      FUN_00059ca4(self->anim, -1);
      FUN_0005ff00(0.0f, self->anim);
      self->speedBefore = 0.0f;
      SetState(self, 5);
    }
    FUN_00059e58(self->anim);
    FUN_0005fec8(self->anim);
    break;
  case 4:
    if (self->active) {
      self->pos.y = 10.0f;
      self->unk90 = self->pos;
      FUN_00055b64(self->unkb0, self->mat);
      FUN_00055b64(self->shape, self->mat);
      self->unk435 = 0;
    }
    self->active = 0;
    break;
  case 5:
    if (self->active) {
      self->pos.y = 10.0f;
      self->unk90 = self->pos;
      FUN_00055b64(self->unkb0, self->mat);
      FUN_00055b64(self->shape, self->mat);
      self->unk435 = 0;
    }
    self->active = 0;
    break;
  }
}
