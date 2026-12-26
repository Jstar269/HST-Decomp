/* HSTMATCH module=hstp_trans_main.prx start=0x0008f594 end=0x0008f7c8 symbol=FUN_0008f594 lang=c++ */
/* Reconstruction by an AI agent: port of ball_ctor_0008dd24.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/ball_ctor_0008dd24.cpp. */
#include "hst/ball.h"

extern "C" {
extern void FUN_000c5928(void);
extern void FUN_0001ec44(void *);
extern void FUN_000577ec(void *);
extern void FUN_0006f680(void *);
extern void FUN_000518d4(void *);
extern void FUN_000007f4(void *, void (*)(void), void (*)(void), int, int);
extern void FUN_0005b6bc(void);
extern void FUN_0005bbd8(void);
extern void FUN_0001c5f4(void *, const char *);
extern void FUN_00051ad8(void *, const char *, int);
extern void FUN_0001c73c(void *);
extern void FUN_0005625c(void *, void *);
extern void FUN_0008f8c0(void *);
extern void FUN_0006f75c(float, float, float, void *, int);
extern void FUN_00092e14(void *, int);
extern void FUN_0008f568(const char *, ...);
extern int DAT_003b04f8;
extern int DAT_003b0504;
extern int DAT_003b7ebc;
extern void *DAT_003e1a0c;
extern const char DAT_00378890[];
extern const char DAT_003788ec[];
extern const char DAT_003788e0[];
extern const char DAT_003788f8[];
extern const char DAT_00378910[];
extern const char DAT_00378934[];
}
struct Snd { virtual void s0(); virtual void s1(); virtual void s2(const char *, int, int, int, int, int); };
struct Buf { unsigned char b[16] __attribute__((aligned(16))); float f; };
static inline float Field110(const Ball *ball) { return ball->unk110; }

/* Capacities reserved for the two vectors at the end of construction. */
enum { BALL_VEC_A_RESERVE = 600, BALL_VEC_B_RESERVE = 2 };
/* Bit pattern stored to unk440 (float 1/30). */
enum { BALL_UNK440_INIT = 0x3d066e44 };

extern "C" Ball *FUN_0008f594(Ball *ball)
{
    Buf buf;

    FUN_000c5928();
    FUN_0001ec44(&ball->vtable1e0);
    ball->vtable = &DAT_003b04f8;
    ball->vtable1e0 = &DAT_003b0504;
    ball->unk22c = 5;
    ball->unk230 = -1;
    ball->unk234 = -1;
    ball->unk238 = 3;
    ball->unk23c = 13;
    ball->unk240 = 0;
    ball->unk244 = 1.0f;
    ball->unk248 = 0;
    ball->unk250 = 0;
    ball->unk254 = 0;
    ball->unk258 = 0;
    ball->unk25c = 0;
    ball->unk260 = -1;
    ball->unk264 = 0;
    ball->unk268 = 0;
    ball->vecA.data = 0;
    ball->vecA.size = 0;
    ball->vecA.capacity = 0;
    ball->vecB.data = 0;
    ball->vecB.size = 0;
    ball->vecB.capacity = 0;
    ball->unk284 = 0;
    ball->unk288 = 0;
    FUN_000577ec(ball->sound);
    FUN_0006f680(ball->obj448);
    FUN_000518d4(ball->obj450);
    FUN_000007f4(ball->slots, FUN_0005b6bc, FUN_0005bbd8, sizeof(BallSlot), BALL_SLOT_COUNT);
    if (!DAT_003e1a0c) {
        FUN_0008f568(DAT_00378890, DAT_003788ec, DAT_003788e0, 121);
        for (;;) {}
    }
    FUN_0001c5f4(&DAT_003b7ebc, DAT_003788f8);
    ((Snd *)ball->sound)->s2(DAT_00378910, 0, 0, 0, 0, 0);
    FUN_00051ad8(ball->obj450, DAT_00378934, 0);
    FUN_0001c73c(&DAT_003b7ebc);
    FUN_0005625c(ball->sound, &buf);
    ball->unk440 = buf.f;
    *(int *)&ball->unk440 = BALL_UNK440_INIT;
    FUN_0008f8c0(ball);
    ball->unk444 = 1;
    ball->unk21c = 3.0f;
    ball->unk220 = 1.5f;
    ball->unk224 = 0.98f;
    ball->unk228 = 0.65f;
    {
        float scaled = Field110(ball) * ball->unk21c;
        FUN_0006f75c(scaled, scaled, ball->unk224, ball->obj448, 0);
    }
    if (ball->vecA.capacity < BALL_VEC_A_RESERVE)
        FUN_00092e14(&ball->vecA, BALL_VEC_A_RESERVE);
    if (ball->vecB.capacity < BALL_VEC_B_RESERVE)
        FUN_00092e14(&ball->vecB, BALL_VEC_B_RESERVE);
    return ball;
}
