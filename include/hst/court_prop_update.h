/* Court props that fall over when the ball hits them (cans, bins, boards ...), and what their update touches;
   hst/court_prop.h has the smaller view of their movement functions. C++ only. */
#ifndef HST_COURT_PROP_UPDATE_H
#define HST_COURT_PROP_UPDATE_H

/* Vector with an out-of-line copy constructor (0x4c644), used by the collision hit record. */
struct Vec4 {
  float x, y, z, w;
  Vec4() {}
  Vec4(const Vec4 &v);
} __attribute__((aligned(16)));

struct TriKey {
  Vec4 v[3];
  int type;
  int id;
  TriKey() {}
  TriKey(const TriKey &k);
};

struct Hit {
  Vec4 pos;
  Vec4 normal;
  Vec4 c;
  float m30;
  float m34;
  int m38;
  int m3c;
  void *model;
  TriKey key;
};

/* Plain row vector of the matrix. */
struct Row {
  float x, y, z, w;
} __attribute__((aligned(16)));

struct Mat4 {
  Row r0, r1, r2, r3;
  Mat4() {}
  Mat4(const Mat4 &o) { r0 = o.r0; r1 = o.r1; r2 = o.r2; r3 = o.r3; }
};

/* Vector with an inline memberwise copy constructor. */
struct V4 {
  float x, y, z, w;
  V4() {}
  V4(const V4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));

struct Clip {
  char pad0[8];
  float length;
};
struct Anim {
  Clip *clip;
};
struct Track {
  Anim *anim;   /* 0x00 */
  char pad04[0xc];
  float time;   /* 0x10 */
  char pad14[0x34 - 0x14];
};

struct Prop {
  char pad00[0x3c];
  int state;            /* 0x3c */
  V4 pos;               /* 0x40 */
  char pad50[0x10];
  char mat[0x30];       /* 0x60 */
  V4 unk90;             /* 0x90 */
  int unka0;            /* 0xa0 */
  char pada4[0xc];
  char unkb0[0x60];     /* 0xb0 */
  V4 center;            /* 0x110 */
  char pad120[0x10];
  float unk130;         /* 0x130 */
  char pad134[0x260 - 0x134];
  char anim[0xc0];      /* 0x260 */
  unsigned char loop; /* 0x320 */
  char pad321[3];
  float speed;         /* 0x324 */
  char pad328[8];
  float speedBefore;         /* 0x330 */
  char pad334[0x354 - 0x334];
  Track tracks[1];      /* 0x354 */
  char pad388[0x3b8 - 0x388];
  int first;            /* 0x3b8 */
  int last;             /* 0x3bc */
  char pad3c0[0x414 - 0x3c0];
  void *shape;         /* 0x414 */
  char pad418[0x428 - 0x418];
  int kind;             /* 0x428 */
  int serve;           /* 0x42c */
  int pad430;
  unsigned char active; /* 0x434 */
  unsigned char unk435; /* 0x435 */
  char pad436[0x440 - 0x436];
  V4 vel;               /* 0x440 */
  char pad450[0x10];
  int counter;          /* 0x460 */
  int Last() const { return last; }
};

struct Player {
  char pad[0x5bc];
  void *body;
};
struct Court {
  char pad0[0x20];
  V4 ballVel;      /* 0x20 */
  char pad30[0x140 - 0x30];
  Hit hit;     /* 0x140 */
  char pad1d0[0x2f0 - 0x1d0];
  V4 ballPos;     /* 0x2f0 */
};
struct Match {
  char pad[0x58];
  int serve;
};
struct Effects {
  char pad0[0x44];
  void *particles;
};
struct Ctx {
  char pad0[0x70];
  Player *players[4]; /* 0x70 */
  char pad80[8];
  Court *court;       /* 0x88 */
  char pad8c[4];
  Effects *effects;           /* 0x90 */
  char pad94[0x9c - 0x94];
  Match *match;         /* 0x9c */
};

#endif
