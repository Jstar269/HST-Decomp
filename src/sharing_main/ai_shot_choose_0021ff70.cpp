/* HSTMATCH module=hstp_trans_main.prx start=0x0021ff70 end=0x00220e48 symbol=FUN_0021ff70 lang=c++ */
/* Reconstruction by an AI agent: port of ai_shot_choose_00211270.cpp from the other module, addresses taken from the disassembly; exact match verified; matching idiom: place has five entries for the stack frame, four are used; names and types await human review. */
#define FLT_MAX 3.40282347e+38f

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
} __attribute__((aligned(16)));

struct Player {
    char pad000[0x144];
    int side;                           /* 0x144 */
    int number;                         /* 0x148 */
    char pad14c[0x580 - 0x14c];
    Vec4 pos;                           /* 0x580 */
    char pad590[0x5a0 - 0x590];
    Vec4 dir;                           /* 0x5a0 sign of the player's half of the court */
    char pad5b0[0x8e0 - 0x5b0];
    int shot;                           /* 0x8e0 */
    char pad8e4[0x8f0 - 0x8e4];
    float shotX;                        /* 0x8f0 */
    float shotY;                        /* 0x8f4 */
    float shotZ;                        /* 0x8f8 */
    float unk8fc;                       /* 0x8fc */
};
struct Ball {
    char pad000[0x110];
    float unk110;                       /* 0x110 */
};
struct Game {
    char pad00[0x70];
    Player *player[4];                  /* 0x70 */
    char pad80[8];
    Ball *ball;                         /* 0x88 */
    Player *GetPlayer(unsigned n) { return player[n]; }
};
struct Rules {
    char pad00[0x45];
    unsigned char singles;              /* 0x45 */
};

/* Weights of the computer player's own choice of a shot. */
struct AIChoice {
    char pad00[0x20];
    float place;                        /* 0x20 */
    float own;                          /* 0x24 */
    char pad28[0x3c - 0x28];
    signed char shot[3];                /* 0x3c */
    signed char depth[3];               /* 0x3f */
    signed char side[3];                /* 0x42 */
};

/* Percentages of the computer player; the base row and the player's own row are added. */
struct AIParam {
    char pad000[0xa4];
    float overLine;                     /* 0xa4 */
    short marginFar;                    /* 0xa8 */
    short marginNear;                   /* 0xaa */
    char padac[0x1e8 - 0xac];
    AIChoice choice;                    /* 0x1e8 */
};

extern "C" {
extern const char DAT_002d9cd4[];       /* "AIParameter.h" */
extern const char DAT_002d9ce4[];
extern const char DAT_002d9d0c[];       /* "assertion ..." */
extern const char DAT_003978bc[];       /* "assertion ..." */
extern const char DAT_003978fc[];       /* "PlayerAI.cpp" */
extern const char DAT_00397d10[];       /* "0 <= aim && aim <= 3" */
void FUN_002164c4(const char *, const char *, const char *, int);
}

/* One row of the table of shots by the places of the players. */
struct ShotRow {
    int unk00;
    int near;                           /* 0x04 depth keys of the own and the other side */
    int far;                            /* 0x08 */
    int swapped;                        /* 0x0c */
    int place;                          /* 0x10 */
    int shot;                           /* 0x14 */
    int rate;                           /* 0x18 */
};
struct ShotTable {
    ShotRow *row;
    unsigned count;
    unsigned Count() const { return count; }
    ShotRow &operator[](int n)
    {
        if (!(0 <= n && n < count)) {
            FUN_002164c4(DAT_002d9d0c, DAT_002d9ce4, DAT_002d9cd4, 379);
            for (;;) {}
        }
        return row[n];
    }
};

/* Candidate: row of the shot table (or one of the two below) and its weight. */
enum { CHOICE_OWN = -1, CHOICE_DEEP = -2 };
struct Choice {
    int row;
    float weight;
};

struct Tag {};
struct ChoiceList;
inline void *operator new(unsigned, void *p) { return p; }

extern "C" {
extern const int DAT_002d9c70[3];
extern float DAT_00397cdc, DAT_00397ce0, DAT_00397ce4, DAT_00397ce8, DAT_00397cec, DAT_00397cf0, DAT_00397cf4;
extern float DAT_00397cf8, DAT_00397cfc, DAT_00397d00, DAT_00397d04, DAT_00397d08, DAT_00397d0c;
extern float DAT_003ea4b4, DAT_003ea4bc;
extern Rules *DAT_003e1e84;
extern Game *DAT_003e19f0;
extern ShotTable *DAT_003f39e8;
unsigned FUN_0001342c();
void FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
int FUN_000aae88(Player *, const Vec4 *);
int FUN_00220e48(float, Player *, const Vec4 *, const Vec4 *);
int FUN_002244bc(Player *, int);
AIParam *FUN_002248ac(Player *);
AIParam *FUN_0022492c(Player *);
AIChoice *FUN_00224a48(Player *);
void FUN_00224af4(ChoiceList *, const Choice *, Tag);
void FUN_00224b38(ChoiceList *, unsigned);
void FUN_00224c24(ChoiceList *, int);
}

struct ChoiceList {
    Choice *data;
    unsigned count;
    unsigned capacity;
    ChoiceList() : data(0), count(0), capacity(0) {}
    ~ChoiceList() { FUN_00224c24(this, 0); }
    Choice &operator[](unsigned n) { return data[n]; }
    void Reserve(unsigned n)
    {
        if (capacity < n)
            FUN_00224b38(this, n);
    }
    void Add(const Choice &x)
    {
        if (count < capacity) {
            new (&data[count]) Choice(x);
            ++count;
        } else {
            FUN_00224af4(this, &x, Tag());
        }
    }
};

static inline Vec4 operator*(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_00022478(&r, &a, &b);
    return r;
}
template <class T> static inline void Swap(T &a, T &b)
{
    T t = a;
    a = b;
    b = t;
}
static inline float Rand01() { return 4.656613e-10f * (float)(int)(FUN_0001342c() & 0xfffff800); }
static inline float RandRange(float lo, float hi)
{
    return lo + 4.656613e-10f * (hi - lo) * (float)(int)(FUN_0001342c() & 0xfffff800);
}
static inline float MaxV(const float &a, float b) { return a > b ? a : b; }
static inline float MaxI(const float &a, int b) { return a > b ? a : b; }

/* Margin to the side line the computer player keeps. */
static inline float Margin(Player *self, const float &near, const float &far)
{
    if (FUN_000aae88(self, &self->pos))
        return MaxI(near, FUN_0022492c(self)->marginNear + FUN_002248ac(self)->marginNear);
    else
        return MaxI(far, FUN_0022492c(self)->marginFar + FUN_002248ac(self)->marginFar);
}

/* Chooses the shot of the computer player and the place it aims at, by the places of all players. */
extern "C" void FUN_0021ff70(Player *self)
{
    Vec4 place[5];                      /* four are used; the size is that of the local in the stack frame */
    Player *list[4];
    Player **players = DAT_003e19f0->player;
    list[0] = self;
    list[1] = players[(self->number + 2) % 4];
    if (list[0]->number > list[1]->number)
        Swap(list[0], list[1]);
    int other = self->side ^ 1;
    list[2] = players[other];
    list[3] = players[(unsigned)(other + 2)];
    for (int i = 0; i < 4; i++) {
        Player *p = list[i];
        Vec4 pos;
        Vec4 dir;
        dir.x = p->dir.x;
        dir.y = p->dir.y;
        dir.z = p->dir.z;
        dir.w = p->dir.w;
        pos = p->pos * dir;
        Vec4 mine = pos * self->dir;
        place[i] = mine;
    }
    for (int i = 0; i < 2; i++) {
        int a = i * 2;
        int b = i * 2 + 1;
        if (place[a].x < place[b].x) {
            Swap(place[a], place[b]);
            Swap(list[a], list[b]);
        }
    }
    int near = FUN_00220e48(-6.4007998f, self, &place[0], &place[1]);
    int far = FUN_00220e48(6.4007998f, self, &place[2], &place[3]);

    Choice c;
    ChoiceList choices;
    choices.Reserve(DAT_003f39e8->count);
    c.row = CHOICE_OWN;
    c.weight = MaxV(DAT_00397ce8, FUN_00224a48(self)->own + FUN_002248ac(self)->choice.own);
    choices.Add(c);
    if (far == -1) {
        c.row = CHOICE_DEEP;
        c.weight = 10.0f;
        choices.Add(c);
    } else {
        int swapped = list[0] != self;
        float rate = MaxV(DAT_00397cec, FUN_00224a48(self)->place + FUN_002248ac(self)->choice.place);
        for (unsigned i = 0; i < DAT_003f39e8->Count(); i++) {
            const ShotRow &row = (*DAT_003f39e8)[i];
            if (row.near == near && row.far == far && row.swapped == swapped) {
                c.row = i;
                c.weight = (float)row.rate * rate;
                choices.Add(c);
            }
        }
    }

    float sum = 0.0f;
    for (int i = 0; i < choices.count; i++)
        sum += choices[i].weight;
    float left = sum * Rand01();
    int n;
    for (n = 0; n < choices.count - 1; n++) {
        left -= choices[n].weight;
        if (left < 0.0f)
            break;
    }
    float width = 5.4863997f - 0.01f * Margin(self, DAT_00397cf0, DAT_00397cf4);
    int choice = choices[n].row;
    if (choice == CHOICE_OWN) {
        int total = 0;
        for (int i = 0; i < 3; i++)
            total += MaxI(DAT_00397cf8, FUN_00224a48(self)->shot[i] + FUN_002248ac(self)->choice.shot[i]);
        int shotLeft = (float)total * Rand01();
        int shot;
        for (shot = 0; shot < 2; shot++) {
            shotLeft -= MaxI(DAT_00397cfc, FUN_00224a48(self)->shot[shot] + FUN_002248ac(self)->choice.shot[shot]);
            if (shotLeft < 0)
                break;
        }
        self->shot = DAT_002d9c70[shot];

        total = 0;
        for (int i = 0; i < 3; i++)
            total += MaxI(DAT_00397d00, FUN_00224a48(self)->depth[i] + FUN_002248ac(self)->choice.depth[i]);
        total = (float)total * Rand01();
        int depth;
        for (depth = 0; depth < 2; depth++) {
            total -= MaxI(DAT_00397d04, FUN_00224a48(self)->depth[depth] + FUN_002248ac(self)->choice.depth[depth]);
            if (total < 0)
                break;
        }
        self->shotZ = 0.01f * DAT_003ea4b4 + 0.01f * DAT_003ea4bc * (float)(depth - 1);

        total = 0;
        for (int i = 0; i < 3; i++)
            total += MaxI(DAT_00397d08, FUN_00224a48(self)->side[i] + FUN_002248ac(self)->choice.side[i]);
        int sideLeft = (float)total * Rand01();
        int side;
        for (side = 0; side < 2; side++) {
            sideLeft -= MaxI(DAT_00397d0c, FUN_00224a48(self)->side[side] + FUN_002248ac(self)->choice.side[side]);
            if (sideLeft < 0)
                break;
        }

        float x = DAT_003e1e84->singles ? 4.1148f : 5.4863997f;
        if ((float)(side - 1) != 0.0f &&
            Rand01() < 0.01f * MaxV(DAT_00397cdc, FUN_0022492c(self)->overLine + FUN_002248ac(self)->overLine)) {
            x *= (float)(side - 1);
        } else {
            x -= 0.01f * Margin(self, DAT_00397ce0, DAT_00397ce4);
            x *= 0.6666667f;
            x = (float)(side - 1) * x + RandRange(0.5f * -x, 0.5f * x);
        }
        self->shotX = x;
    } else if (choice == CHOICE_DEEP) {
        self->shot = 0;
        int sign = place[2].x < 0.0f ? -1 : 1;
        float across = width * Rand01();
        self->shotX = across * -(float)sign;
        self->shotZ = 11.8871994f * Rand01();
    } else {
        const ShotRow &row = (*DAT_003f39e8)[choice];
        self->shot = DAT_002d9c70[row.shot];
        int where = row.place - 5;
        if (!(0 <= where && where <= 3)) {
            FUN_002164c4(DAT_003978bc, DAT_00397d10, DAT_003978fc, 4734);
            for (;;) {}
        }
        float sign = (where & 1) ? -1.0f : 1.0f;
        self->shotX = RandRange(0.0f, width * sign);
        if (where & 2)
            self->shotZ = RandRange(7.5f, 11.8871994f);
        else
            self->shotZ = RandRange(7.5f, 0.0f);
    }
    self->shot = FUN_002244bc(self, self->shot);
    self->shotY = -DAT_003e19f0->ball->unk110;
    self->unk8fc = FLT_MAX;
}
