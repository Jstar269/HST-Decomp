/* Slots of the prize wheel: the widget rectangle, the wheel's state and the centring helpers. Field names are a guess
   from the sources that use them. */
#ifndef HST_WHEEL_SLOTS_H
#define HST_WHEEL_SLOTS_H

struct Vec4 {
  float x, y, z, w;
} __attribute__((aligned(16)));

struct Mat4 {
  Vec4 r0, r1, r2, r3;
};

struct Curve {
  Mat4 m;
  Mat4 *basis;
};

struct Rect {
  unsigned color;
  short x0;
  short y0;
  short x1;
  short y1;
  char pad0c[0x24 - 0x0c];
  int index0;
  int index1;
  void SetIndex(int n) { index0 = n; index1 = n; }
  void CopyBox(const Rect *o)
  {
    x0 = o->x0;
    y0 = o->y0;
    x1 = o->x1;
    y1 = o->y1;
  }
};

struct Size16 { short w, h; };

struct Sub { int x; };

struct Wheel {
  char pad00[0x54];
  unsigned state;
  char pad58[0x60 - 0x58];
  int frame;
  char pad64[0x6c - 0x64];
  Rect *rects[6];
  Rect *next;
  Rect *front;
  char pad8c[0xcc - 0x8c];
  int first;
  int base;
  int cur;
  char padd8[0x17c - 0xd8];
  Rect *w1;
  Sub sub;
  Rect *w2;
  char pad188[0x190 - 0x188];
  Curve curve;
  Vec4 keys[9];
  float offset;
  char pad274[0x27c - 0x274];
  Size16 near;
  Size16 far;
  char pad284[0x510 - 0x284];
  float frames;
  char pad514[0x51c - 0x514];
  int count;
};

static inline short Width(const Rect *r) { return r->x1 - r->x0; }
static inline short Height(const Rect *r) { return r->y1 - r->y0; }
static inline short MidX(const Rect *r) { return (r->x0 + r->x1) / 2; }
static inline short MidY(const Rect *r) { return (r->y0 + r->y1) / 2; }

static inline void CenterX(Rect *r, short c)
{
  int w = Width(r);
  short nx = c - w / 2;
  short ox = r->x0;
  r->x0 = nx;
  r->x1 += nx - ox;
}

static inline void CenterY(Rect *r, short c)
{
  int h = Height(r);
  short ny = c - h / 2;
  short oy = r->y0;
  r->y0 = ny;
  r->y1 += ny - oy;
}

static inline void CenterAt(Rect *r, short cx, short cy)
{
  CenterX(r, cx);
  CenterY(r, cy);
}

#endif
