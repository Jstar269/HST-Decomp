/* HSTMATCH module=hstp_trans_main.prx start=0x0021c5d4 end=0x0021cde8 symbol=FUN_0021c5d4 lang=c++ helpers=FUN_001469e0@0x001469e0-0x00146eb4 */
/* Reconstruction by an AI agent: port of serve_stat_chance_0020da38.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the dimming step 0x001469e0 in front, placed by helpers=, leaves the registers a0 to a3 reserved as in the retail file. The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
/* Player of the computer: the spread of the opponent's three (or two) counters of one row gives a chance. When it comes
   true, the point for the next shot is moved sideways, by a strong or a weak step. */
#include "hst/ground_dim.h"

extern "C" void FUN_001469e0(DimGround *self)
{
    DimStep(self);
}

struct Vec4 {
  float x, y, z, w;
  Vec4() {}
} __attribute__((aligned(16)));

struct Elem {
  int id;
  unsigned char flag;
  int c;
  Vec4 v;
};
struct Grid;
struct Game {
  char pad[0x88];
  Grid *grid;
};
struct Cfg {
  char pad[0x45];
  unsigned char f45;
  char pad2[0x8c - 0x46];
  int f8c;
  int f90;
};
struct ServeSides {
  int v[3];
};
struct Obj {
  char pad[0x580];
  Vec4 v580;
  Vec4 v590;
  Vec4 v5a0;
  char pad2[0x82c - 0x5b0];
  ServeSides numServeSide[2];   /* name from the assert of the Sharing build */
  int numOther[2];
};
struct Thing {
  char pad[0x14];
  float f14;
  float f18;
  char pad2[0x1c0 - 0x1c];
  float f1c0;
  float f1c4;
};

extern "C" {
extern Game *DAT_003e19f0;
extern Cfg *DAT_003e1e84;
extern float DAT_00397bc0;
extern float DAT_00397bc4;
extern float DAT_00397bc8;
extern float DAT_00397bcc;
extern float DAT_00397bd0;
extern float DAT_00397bd4;
extern float DAT_00397bd8;
extern float DAT_00397bdc;
extern float DAT_00397be0;
extern float DAT_00397be4;
extern char DAT_00397be8[];
extern char DAT_00397bf8[];
extern float DAT_003ea5dc;
extern const char DAT_003978bc[]; /* assertion "%s" failed: file "%s", line %d */
extern const char DAT_003979c0[]; /* 0 <= numServe && numServe < BULK_OF(m_NumServeSide) */
extern const char DAT_003978fc[]; /* PlayerAI.cpp */
double pow(double, double);
Thing *FUN_0022492c(Obj *);
Thing *FUN_002248ac(Obj *);
unsigned FUN_0001342c();
int FUN_0022452c(Obj *);
int FUN_002245c0(Obj *);
int FUN_000aa8d4(Obj *, Elem *, float, Grid *, int);
void FUN_00022478(Vec4 *out, const Vec4 *a, const Vec4 *b);
float FUN_000aacac(float, Obj *);
void FUN_00223cd8(Obj *, Vec4 *, int);
void FUN_002164c4(...);
}

static inline Vec4 Op(const Vec4 &a, const Vec4 &b)
{
  Vec4 r;
  FUN_00022478(&r, &a, &b);
  return r;
}
static inline float Max(const float &a, const float &b) { return a > b ? a : b; }
static inline float Clamp(const float &v, const float &lo, const float &hi) { return v < lo ? lo : (!(v > hi) ? v : hi); }
static inline float Random() { return 4.656613e-10f * (float)(int)(FUN_0001342c() & 0xfffff800); }

extern "C" int FUN_0021c5d4(Obj *self)
{
  int result = 0;
  if (DAT_003e1e84->f45 != 0) {
    int hit = 0;
    int strong = 0;
    if (DAT_003e1e84->f90 == 1) {
      int numServe = DAT_003e1e84->f8c - 1;
      if (!(0 <= numServe && numServe < sizeof(self->numServeSide) / sizeof(self->numServeSide[0]))) {
        FUN_002164c4(DAT_003978bc, DAT_003979c0, DAT_003978fc, 2952);
        for (;;)
          ;
      }
      ServeSides *row = &self->numServeSide[numServe];
      float total = (float)(row->v[0] + row->v[1] + row->v[2]);
      if (total > 0.0f) {
        float n = 3.0f;
        float mean = total / n;
        float sd = (float)pow((pow((float)row->v[0] - mean, 2.0) + pow((float)row->v[1] - mean, 2.0) + pow((float)row->v[2] - mean, 2.0)) / n, 0.5);
        float p = Max(DAT_00397bc0, FUN_0022492c(self)->f1c0 + FUN_002248ac(self)->f1c0) +
                  sd * (10.0f * Max(DAT_00397bc4, FUN_0022492c(self)->f1c4 + FUN_002248ac(self)->f1c4));
        if (numServe == 1) p *= 1.5f;
        p *= 0.01f;
        p = Clamp(p, DAT_00397bc8, DAT_00397bcc);
        if (Random() < p) {
          hit = 1;
          float v = (float)row->v[FUN_0022452c(self)];
          float m = Max(DAT_00397bd0, FUN_0022492c(self)->f1c4 + FUN_002248ac(self)->f1c4);
          if (Random() < 1.0f - (total - mean) / (total + v * (3.0f * m))) strong = 1;
        }
      }
    } else if (DAT_003e1e84->f90 >= 2) {
      float total = (float)(self->numOther[0] + self->numOther[1]);
      if (total > 0.0f) {
        float n = 2.0f;
        float mean = total / n;
        float sd = (float)pow((pow((float)self->numOther[0] - mean, 2.0) + pow((float)self->numOther[1] - mean, 2.0)) / n, 0.5);
        float p = Max(DAT_00397bd4, FUN_0022492c(self)->f14 + FUN_002248ac(self)->f14) +
                  sd * Max(DAT_00397bd8, FUN_0022492c(self)->f18 + FUN_002248ac(self)->f18);
        p *= 0.01f;
        p = Clamp(p, DAT_00397bdc, DAT_00397be0);
        if (Random() < p) {
          hit = 1;
          float v = (float)(FUN_002245c0(self) ? self->numOther[0] : self->numOther[1]);
          float m = Max(DAT_00397be4, FUN_0022492c(self)->f18 + FUN_002248ac(self)->f18);
          if (Random() < 1.0f - (total - mean) / (total + v * (2.0f * m))) strong = 1;
        }
      }
    }
    if (hit) {
      Elem e;
      if (FUN_000aa8d4(self, &e, self->v580.z, DAT_003e19f0->grid, 0) != 0) {
        Vec4 t = Op(e.v, self->v5a0);
        if (strong) {
          FUN_002164c4(DAT_00397be8);
          float dx = t.x - self->v580.x;
          float k = 0.8f * FUN_000aacac(0.01f * DAT_003ea5dc, self);
          t.x -= k * (float)(dx < 0.0f ? -1 : 1);
        } else {
          FUN_002164c4(DAT_00397bf8);
          int s = self->v580.x - t.x < 0.0f ? -1 : 1;
          t.x = self->v580.x + 1.5f * (float)s;
          result = 1;
        }
        FUN_00223cd8(self, &t, 0);
      }
    }
  }
  return result;
}
