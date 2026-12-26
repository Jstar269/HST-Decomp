/* HSTMATCH module=EBOOT.BIN start=0x00227408 end=0x00228600 symbol=FUN_00227408 lang=c++ rodata=0x002c9a30 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* One frame of a court prop: waits for the ball (or the end of the serve), then flies off or plays its motion with a
   burst of particles, and comes back at the next serve. */
#include "hst/court_prop_update.h"

extern "C" {
extern Ctx *DAT_003386b0;
extern float DAT_002f2a44[];
extern float DAT_002f29dc[];
extern const Mat4 DAT_002bc410;
void FUN_00055044(void *, void *);
void FUN_00022498(float, V4 *, const V4 *);
V4 *FUN_00022434(V4 *, const V4 *, const V4 *);
float FUN_000224d8(const V4 *, const V4 *);
float FUN_00022e44(float);
V4 *FUN_00093838(void *);
double FUN_0000b16c(double);
void FUN_00228600(Prop *, int);
void FUN_002289a4(Prop *);
void FUN_000ce754(void *, Mat4 *, int, float, float, int, float);
void FUN_00057b58(float, void *, int, int);
void FUN_00058ec4(float, void *, int);
void FUN_00058ddc(void *, unsigned char, int);
void FUN_00059084(void *, int);
void FUN_00058f38(float, void *, int);
void FUN_0005f110(float, void *);
void FUN_00058fc0(void *, int);
void FUN_00059174(void *);
void FUN_0005f0d8(void *);
}

static inline V4 Scale(float s, V4 v)
{
  V4 r;
  FUN_00022498(s, &r, &v);
  return r;
}

static inline V4 Sub(const V4 &a, const V4 &b)
{
  V4 r;
  FUN_00022434(&r, &a, &b);
  return r;
}

static inline float Len(const V4 &v)
{
  return FUN_00022e44(FUN_000224d8(&v, &v));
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
static inline void *Particles() { return DAT_003386b0->effects->particles; }

extern "C" void FUN_00227408(Prop *self)
{
  void *fx = Particles();
  Mat4 mat = DAT_002bc410;
  switch (self->state) {
  case 0: {
    SetState(self, 1);
    FUN_00055044(self->shape, self->mat);
    FUN_00055044(self->unkb0, self->mat);
    int m = self->kind;
    if (m == 1 || m == 23 || m == 24 || m == 25 || m == 11 || m == 15)
      FUN_00055044(self->anim, self->mat);
    break;
  }
  case 1: {
    self->active = 0;
    Hit hit = DAT_003386b0->court->hit;
    int k;
    if ((self->unka0 == 0 && hit.model == self->shape) ||
        (((k = self->kind) == 15 || k == 11 || k == 9 || k == 1 || k == 23 || k == 24 || k == 25) &&
         self->serve == DAT_003386b0->match->serve)) {
      int m = self->kind;
      if (m == 1 || m == 23 || m == 24 || m == 25 || m == 11 || m == 15) {
        SetState(self, 3);
        self->serve = DAT_003386b0->match->serve;
      } else {
        SetState(self, 2);
        self->serve = DAT_003386b0->match->serve;
        self->vel = Scale(DAT_002f2a44[self->kind], DAT_003386b0->court->ballVel);
        float a = (float)FUN_0000b16c((double)DAT_002f29dc[self->kind]);
        float b = (float)FUN_0000b16c((double)self->vel.y);
        if (a > b)
          self->vel.y = DAT_002f29dc[self->kind];
        else
          self->vel.y = -self->vel.y;
      }
    } else if (hit.model == self->shape) {
      FUN_00228600(self, 0);
      if (self->kind == 13) {
        mat = DAT_002bc410;
        mat.r3.x = self->pos.x;
        mat.r3.y = self->pos.y;
        mat.r3.z = self->pos.z;
        mat.r3.w = self->pos.w;
        FUN_000ce754(fx, &mat, 60, 3500.0f, 1.0f, 1, 0.0f);
      } else if (self->kind == 18) {
        mat = DAT_002bc410;
        mat.r3.x = self->pos.x;
        mat.r3.y = self->pos.y;
        mat.r3.z = self->pos.z;
        mat.r3.w = self->pos.w;
        FUN_000ce754(fx, &mat, 61, 3500.0f, 1.0f, 1, 0.0f);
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
      mat = DAT_002bc410;
      mat.r3.y = 10.0f;
      FUN_00055044(self->shape, &mat);
      V4 pos = self->center;
      int variant = 1;
      V4 ball = DAT_003386b0->court->ballPos;
      if (Len(Sub(pos, ball)) < 1.5f)
        variant = 1;
      for (int i = 0; i < 4; i++) {
        Player *p = DAT_003386b0->players[i];
        if (p) {
          V4 other = *FUN_00093838(p->body);
          if (Len(Sub(pos, other)) < 1.5f)
            variant = 2;
        }
      }
      if (variant == 1) {
        mat = DAT_002bc410;
        mat.r3.x = self->center.x;
        mat.r3.y = self->center.y;
        mat.r3.z = self->center.z;
        mat.r3.w = self->center.w;
        FUN_000ce754(fx, &mat, 0x203, 3500.0f, 1.0f, 1, 0.0f);
        FUN_000ce754(fx, &mat, 0x227, 3500.0f, 1.0f, 1, 0.0f);
      } else if (variant == 2) {
        mat = DAT_002bc410;
        mat.r3.x = self->center.x;
        mat.r3.y = self->center.y;
        mat.r3.z = self->center.z;
        mat.r3.w = self->center.w;
        FUN_000ce754(fx, &mat, 0x22c, 3500.0f, 1.0f, 1, 0.0f);
        FUN_000ce754(fx, &mat, 0x227, 3500.0f, 1.0f, 1, 0.0f);
      }
    }
    FUN_00228600(self, 0);
    self->active = 0;
    FUN_002289a4(self);
    break;
  case 3:
    if (self->active) {
      FUN_00057b58(0.0f, self->anim, 0, 0);
      FUN_00058ec4(1.0f, self->anim, -1);
      self->speed = 1.0f;
      FUN_00058ddc(self->anim, 0, -1);
      self->loop = 0;
      FUN_00059084(self->anim, -1);
      self->speedBefore = self->speed;
      mat = DAT_002bc410;
      mat.r3.y = 10.0f;
      FUN_00055044(self->shape, &mat);
      V4 pos = self->center;
      int variant = 1;
      V4 ball = DAT_003386b0->court->ballPos;
      if (Len(Sub(pos, ball)) < 1.5f)
        variant = 1;
      for (int i = 0; i < 4; i++) {
        Player *p = DAT_003386b0->players[i];
        if (p) {
          V4 other = *FUN_00093838(p->body);
          if (Len(Sub(pos, other)) < 1.5f)
            variant = 2;
        }
      }
      if (variant == 1) {
        mat = DAT_002bc410;
        mat.r3.x = self->center.x;
        mat.r3.y = self->center.y;
        mat.r3.z = self->center.z;
        mat.r3.w = self->center.w;
        FUN_000ce754(fx, &mat, 0x203, 3500.0f, 1.0f, 1, 0.0f);
        FUN_000ce754(fx, &mat, 0x227, 3500.0f, 1.0f, 1, 0.0f);
      } else if (variant == 2) {
        mat = DAT_002bc410;
        mat.r3.x = self->center.x;
        mat.r3.y = self->center.y;
        mat.r3.z = self->center.z;
        mat.r3.w = self->center.w;
        FUN_000ce754(fx, &mat, 0x22c, 3500.0f, 1.0f, 1, 0.0f);
        FUN_000ce754(fx, &mat, 0x227, 3500.0f, 1.0f, 1, 0.0f);
      }
    }
    FUN_00228600(self, 0);
    self->active = 0;
    if (TracksDone(self)) {
      FUN_00058f38(0.0f, self->anim, -1);
      FUN_0005f110(0.0f, self->anim);
      FUN_00058fc0(self->anim, -1);
      FUN_0005f110(0.0f, self->anim);
      self->speedBefore = 0.0f;
      SetState(self, 5);
    }
    FUN_00059174(self->anim);
    FUN_0005f0d8(self->anim);
    break;
  case 4:
    if (self->active) {
      self->pos.y = 10.0f;
      self->unk90 = self->pos;
      FUN_00055044(self->unkb0, self->mat);
      FUN_00055044(self->shape, self->mat);
      self->unk435 = 0;
    }
    self->active = 0;
    break;
  case 5:
    if (self->active) {
      self->pos.y = 10.0f;
      self->unk90 = self->pos;
      FUN_00055044(self->unkb0, self->mat);
      FUN_00055044(self->shape, self->mat);
      self->unk435 = 0;
    }
    self->active = 0;
    break;
  }
}
