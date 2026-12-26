/* HSTMATCH module=EBOOT.BIN start=0x000ef564 end=0x000ef978 symbol=FUN_000ef564 lang=c++ rodata=0x002c0b18 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern ToolEmitter *DAT_00331b84;
extern unsigned char DAT_003386b8;      /* network match: the toss uses the shared seed */
extern unsigned DAT_003417c4;
extern unsigned DAT_00310fc8;           /* seed of the global generator */
extern float DAT_002d725c;
extern short DAT_002d71d4;
extern float DAT_002d71c4;
extern float DAT_002d71c8;
extern float DAT_002d71cc;
extern const float DAT_00338bb8;
extern const float DAT_00338bbc;
extern char DAT_0034179c;
void FUN_000ffb3c(PaneItem *, bool);
void FUN_00063830(ToolEmitter *, CoinVec *, CoinVec *, int, int, int, float, float);
void FUN_001b1c44(void *, int);
void FUN_00058f38(CoinModel *, int, float);
void FUN_00059084(CoinModel *, int);
float FUN_0000bd2c(float);
}

inline int GlobalRand()
{
    DAT_00310fc8 = DAT_00310fc8 * 0x343fd + 0x269ec3;
    return (DAT_00310fc8 >> 16) & 0x7fff;
}

inline const float &Min(const float &a, const float &b)
{
    return a < b ? a : b;
}

extern "C" void FUN_000ef564(CoinPane *self, int state)
{

    self->state = state;
    self->ticks = 0;
    switch (self->state) {
    case 0: {
        FUN_000ffb3c(self->item[9], 1);
        FUN_000ffb3c(self->item[10], 1);
        FUN_000ffb3c(self->item[COIN_ITEM_HEADS], 1);
        FUN_000ffb3c(self->item[COIN_ITEM_TAILS], 1);
        FUN_000ef564(self, 1);
        CoinVec a;
        CoinVec b;
        b.w = DAT_002d725c;
        a.w = DAT_002d725c;
        b.x = 0.0f;
        b.y = 0.0f;
        b.z = 0.0f;
        a.x = 0.0f;
        a.y = 0.0f;
        a.z = 0.0f;
        FUN_00063830(DAT_00331b84, &a, &b, -1, 0, 0, DAT_002d71d4, -1.0f);
        self->playing = 1;
        break;
    }
    case 1:
        if (DAT_003386b8 != 0) {
            Rand rand(DAT_003417c4);
            self->heads = self->call != rand.Next() % 2;
        } else
            self->heads = self->call != GlobalRand() % 2;
        self->angle = 0.0f;
        self->period = DAT_002d71c4;
        self->offset = 0.0f;
        self->speed = 0.0f;
        FUN_001b1c44(&DAT_0034179c, 27);
        self->model = self->models[!self->heads];
        FUN_00058f38(self->model, -1, 0.0f);
        FUN_00059084(self->model, -1);
        break;
    case 2: {
        float d = (self->heads ? 720.0f : 540.0f) - self->angle;
        float turns = 1.0f;
        float limit = 1.0f;
        if (d > 540.0f)
            d -= 360.0f;
        turns = d / self->period * 2.0f;
        limit = DAT_002d71c8 + (DAT_002d71cc - DAT_002d71c8) * ((unsigned)GlobalRand() * (1.0f / 32768.0f));
        float n = FUN_0000bd2c(FUN_0000bd2c(Min(turns, limit)) / 2.0f) * 2.0f;
        float k = 1.0f + n;
        self->offset = DAT_00338bb8 + (d - k * self->period / 2.0f) / self->period;
        self->speed = self->period / (k + DAT_00338bbc);
        break;
    }
    case 3:
        FUN_001b1c44(&DAT_0034179c, 28);
        FUN_000ffb3c(self->item[9], 0);
        FUN_000ffb3c(self->item[10], 0);
        FUN_000ffb3c(self->item[COIN_ITEM_HEADS], !self->heads);
        FUN_000ffb3c(self->item[COIN_ITEM_TAILS], self->heads);
        break;
    case 4:
        FUN_000ffb3c(self->item[9], 1);
        FUN_000ffb3c(self->item[10], 1);
        break;
    case 5: {
        ToolEmitter *e = DAT_00331b84;
        e->count = 0;
        e->active = 0;
        self->playing = 0;
        break;
    }
    }
}
