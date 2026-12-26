/* HSTMATCH module=hstp_trans_main.prx start=0x000f4c2c end=0x000f5040 symbol=FUN_000f4c2c lang=c++ rodata=0x002d0d88 */
/* Reconstruction by an AI agent: port of coin_toss_state_000ef564.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Enters a state of the coin toss: shows the items, draws the result, sets the speed of the spin or shows the winner. */
#include "hst/coin_pane.h"

struct ToolEmitter {
    char pad0[0xc];
    int count;              /* 0x0c */
    char pad10[0x52 - 0x10];
    unsigned char active;   /* 0x52 */
};

/* Generator with a seed of its own. */
struct Rand {
    unsigned seed;
    Rand(unsigned s) : seed(s) {}
    ~Rand() {}
    int Next()
    {
        seed = seed * 0x343fd + 0x269ec3;
        return (seed >> 16) & 0x7fff;
    }
};

extern "C" {
extern ToolEmitter *DAT_003daec4;
extern unsigned char DAT_003e19f8;      /* network match: the toss uses the shared seed */
extern unsigned DAT_003eaafc;
extern unsigned DAT_003ba2c8;           /* seed of the global generator */
extern float DAT_0037e034;
extern short DAT_0037dfac;
extern float DAT_0037df9c;
extern float DAT_0037dfa0;
extern float DAT_0037dfa4;
extern const float DAT_003e1ef8;
extern const float DAT_003e1efc;
extern char DAT_003eaad8;
void FUN_00105470(PaneItem *, bool);
void FUN_000646f4(ToolEmitter *, CoinVec *, CoinVec *, int, int, int, float, float);
void FUN_001bfc3c(void *, int);
void FUN_00059c1c(CoinModel *, int, float);
void FUN_00059d68(CoinModel *, int);
float FUN_0000bd44(float);
}

inline int GlobalRand()
{
    DAT_003ba2c8 = DAT_003ba2c8 * 0x343fd + 0x269ec3;
    return (DAT_003ba2c8 >> 16) & 0x7fff;
}

inline const float &Min(const float &a, const float &b)
{
    return a < b ? a : b;
}

extern "C" void FUN_000f4c2c(CoinPane *self, int state)
{

    self->state = state;
    self->ticks = 0;
    switch (self->state) {
    case 0: {
        FUN_00105470(self->item[9], 1);
        FUN_00105470(self->item[10], 1);
        FUN_00105470(self->item[COIN_ITEM_HEADS], 1);
        FUN_00105470(self->item[COIN_ITEM_TAILS], 1);
        FUN_000f4c2c(self, 1);
        CoinVec a;
        CoinVec b;
        b.w = DAT_0037e034;
        a.w = DAT_0037e034;
        b.x = 0.0f;
        b.y = 0.0f;
        b.z = 0.0f;
        a.x = 0.0f;
        a.y = 0.0f;
        a.z = 0.0f;
        FUN_000646f4(DAT_003daec4, &a, &b, -1, 0, 0, DAT_0037dfac, -1.0f);
        self->playing = 1;
        break;
    }
    case 1:
        if (DAT_003e19f8 != 0) {
            Rand rand(DAT_003eaafc);
            self->heads = self->call != rand.Next() % 2;
        } else
            self->heads = self->call != GlobalRand() % 2;
        self->angle = 0.0f;
        self->period = DAT_0037df9c;
        self->offset = 0.0f;
        self->speed = 0.0f;
        FUN_001bfc3c(&DAT_003eaad8, 27);
        self->model = self->models[!self->heads];
        FUN_00059c1c(self->model, -1, 0.0f);
        FUN_00059d68(self->model, -1);
        break;
    case 2: {
        float d = (self->heads ? 720.0f : 540.0f) - self->angle;
        float turns = 1.0f;
        float limit = 1.0f;
        if (d > 540.0f)
            d -= 360.0f;
        turns = d / self->period * 2.0f;
        limit = DAT_0037dfa0 + (DAT_0037dfa4 - DAT_0037dfa0) * ((unsigned)GlobalRand() * (1.0f / 32768.0f));
        float n = FUN_0000bd44(FUN_0000bd44(Min(turns, limit)) / 2.0f) * 2.0f;
        float k = 1.0f + n;
        self->offset = DAT_003e1ef8 + (d - k * self->period / 2.0f) / self->period;
        self->speed = self->period / (k + DAT_003e1efc);
        break;
    }
    case 3:
        FUN_001bfc3c(&DAT_003eaad8, 28);
        FUN_00105470(self->item[9], 0);
        FUN_00105470(self->item[10], 0);
        FUN_00105470(self->item[COIN_ITEM_HEADS], !self->heads);
        FUN_00105470(self->item[COIN_ITEM_TAILS], self->heads);
        break;
    case 4:
        FUN_00105470(self->item[9], 1);
        FUN_00105470(self->item[10], 1);
        break;
    case 5: {
        ToolEmitter *e = DAT_003daec4;
        e->count = 0;
        e->active = 0;
        self->playing = 0;
        break;
    }
    }
}
