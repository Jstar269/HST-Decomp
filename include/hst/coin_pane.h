#ifndef HST_COIN_PANE_H
#define HST_COIN_PANE_H
/* Coin-toss pane (layout inp_coin.lay): eleven layout items, a coin model for each side and the camera that shows it. */
#include "hst/inp_panes.h"

struct CoinVec {
    float x, y, z, w;
    CoinVec() {}
    CoinVec(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    CoinVec(const CoinVec &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));

struct CoinMat {
    CoinVec r0, r1, r2, r3;
    CoinMat() {}
    CoinMat(const CoinMat &o) : r0(o.r0), r1(o.r1), r2(o.r2), r3(o.r3) {}
};

struct CoinModel {
    virtual void m0();
    virtual void m1();
    virtual void Load(const char *file, const char *dir, int, int, int, int);
    char pad04[0x1b0 - 4];
};

struct CoinCamera {
    char pad000[0x1d0];
    CoinVec eye;            /* 0x1d0 */
    CoinVec at;             /* 0x1e0 */
    CoinVec up;             /* 0x1f0 */
    float fovDeg;           /* 0x200 */
    float nearZ;            /* 0x204 */
    float farZ;             /* 0x208 */
    int depthMin;           /* 0x20c */
    int depthMax;           /* 0x210 */
    float tanHalf;          /* 0x214 */
    char pad218[0x2c0 - 0x218];
};

enum { COIN_ITEM_COUNT = 11, COIN_ITEM_HEADS = 7, COIN_ITEM_TAILS = 8 };

/* Base class of the layout panes, with an out-of-line constructor (PaneBase of inp_panes.h as a C++ class). */
struct B_00102e38 {
    B_00102e38();
    virtual ~B_00102e38();
    char pad04[0x50];
    unsigned char hidden;   /* 0x54 */
    unsigned char playing;  /* 0x55 */
    char pad56[2];
};

#ifndef COIN_PANE_CLASS
#define COIN_PANE_CLASS C_000eef78
#endif
struct COIN_PANE_CLASS : B_00102e38 {
    COIN_PANE_CLASS();
    virtual ~COIN_PANE_CLASS();

    PaneLayer *layer[1];    /* 0x58 */
    PaneItem *item[COIN_ITEM_COUNT]; /* 0x5c */
    void *headsTexture;      /* 0x88 */
    void *tailsTexture;      /* 0x8c */
    CoinModel *model;       /* 0x90 the side that is shown */
    CoinModel *models[2]; /* 0x94 */
    CoinCamera *camera;     /* 0x9c */
    float angle;            /* 0xa0 */
    float period;           /* 0xa4 */
    float speed;            /* 0xa8 */
    float offset;           /* 0xac */
    bool heads;             /* 0xb0 result of the toss */
    int cursor;             /* 0xb4 */
    int state;              /* 0xb8 */
    int ticks;              /* 0xbc */
    int unkc0;
    unsigned char unkc4;
    unsigned char call;     /* 0xc5 the side that was called */
};
typedef COIN_PANE_CLASS CoinPane;

#endif
