/* HSTMATCH module=hstp_trans_main.prx start=0x001e9990 end=0x001e9da4 symbol=FUN_001e9990 lang=c++ */
/* Reconstruction by an AI agent: port of umpire_react_001db7f0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));

/* One of the model's two motion channels. */
struct Channel {
    char pad00[0x1c];
    float weight;                       /* 0x1c, 0: not running */
    char pad20[0x34 - 0x20];
};

struct Obj {
    char pad000[0x60];
    Vec4 pos;                           /* 0x60 */
    char pad070[0xc0 - 0x70];
    char loop;                          /* 0xc0 */
    float speed;                        /* 0xc4 */
    char padc8[8];
    float rate;                         /* 0xd0 */
    char padd4[0xf0 - 0xd4];
    Channel channel[2];                 /* 0xf0 */
    int first;                          /* 0x158 */
    int last;                           /* 0x15c */

    int Last() const { return last; }
    int AnyActive()
    {
        for (int i = first; i <= Last(); i++) {
            if (channel[i].weight != 0.0f)
                return 1;
        }
        return 0;
    }
};

struct Umpire {
    char pad00[0x3c];
    Obj *model;                         /* 0x3c */
};

struct Rally {
    char pad000[0x144];
    int turn;                           /* 0x144 */
    char pad148[0x5bc - 0x148];
    void *ball;                         /* 0x5bc */
};

struct Game {
    char pad00[0x9c];
    int server;                         /* 0x9c */
};

extern "C" {
extern void *DAT_003e19f0;
extern Game *DAT_003e1e84;
Rally *FUN_00089f84(void *);
const Vec4 *FUN_0009575c(void *);
void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_000587ac(Obj *, int, int, float);
void FUN_00059ba8(Obj *, int, float);
void FUN_0005ff00(Obj *, float);
void FUN_00059ac0(Obj *, int, int);
void FUN_00059d68(Obj *, int);
void FUN_00059e58(Obj *);
void FUN_0005fec8(Obj *);
}

inline Vec4 subtract(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_0002245c(&r, &a, &b);
    return r;
}

/* Start motion `id` from its first frame, once, at normal speed. */
inline void play(Umpire *self, int id)
{
    FUN_000587ac(self->model, 0, id, 0.0f);
    Obj *o = self->model;
    FUN_00059ba8(o, -1, 1.0f);
    o->speed = 1.0f;
    o = self->model;
    FUN_0005ff00(o, 0.0f);
    o->rate = 0.0f;
    o = self->model;
    FUN_00059ac0(o, 0, -1);
    o->loop = 0;
    o = self->model;
    FUN_00059d68(o, -1);
    o->rate = o->speed;
}

/* While no motion runs, turn the umpire toward the ball's side; then step the model's motions. */
extern "C" void FUN_001e9990(Umpire *self)
{
    int turn = FUN_00089f84(DAT_003e19f0)->turn;
    unsigned char busy = self->model->AnyActive();
    if (!busy) {
        if (DAT_003e1e84->server == turn) {
            Vec4 d = *FUN_0009575c(FUN_00089f84(DAT_003e19f0)->ball);
            d = subtract(d, self->model->pos);
            d.z *= d.x;
            if (d.z > 0.0f)
                play(self, 1);
            else
                play(self, 2);
        } else {
            Vec4 d = *FUN_0009575c(FUN_00089f84(DAT_003e19f0)->ball);
            d = subtract(d, self->model->pos);
            d.z *= d.x;
            if (d.z > 0.0f)
                play(self, 2);
            else
                play(self, 1);
        }
    }
    Obj *model = self->model;
    if (model->AnyActive()) {
        FUN_00059e58(model);
        FUN_0005fec8(model);
    }
}
