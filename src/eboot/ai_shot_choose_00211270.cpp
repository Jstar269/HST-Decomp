/* HSTMATCH module=EBOOT.BIN start=0x00211270 end=0x00212098 symbol=FUN_00211270 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (types of ai_poach_decide_00214044.cpp, depth key of depth_key_00212098.c); exact match verified; matching idiom: place has five entries for the stack frame, four are used; names and types await human review. */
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
    ShotRow &operator[](unsigned n) { return row[n]; }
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
extern const int DAT_002c97d8[3];
extern float DAT_002efa88, DAT_002efa8c, DAT_002efa90, DAT_002efa94, DAT_002efa98, DAT_002efa9c, DAT_002efaa0;
extern float DAT_002efaa4, DAT_002efaa8, DAT_002efaac, DAT_002efab0, DAT_002efab4, DAT_002efab8;
extern float DAT_00341174, DAT_0034117c;
extern Rules *DAT_00338b44;
extern Game *DAT_003386b0;
extern ShotTable *DAT_0034a6b8;
unsigned FUN_0001342c();
void FUN_00022450(Vec4 *, const Vec4 *, const Vec4 *);
int FUN_000a8494(Player *, const Vec4 *);
int FUN_00212098(float, Player *, const Vec4 *, const Vec4 *);
int FUN_00215630(Player *, int);
AIParam *FUN_00215a20(Player *);
AIParam *FUN_00215a58(Player *);
AIChoice *FUN_00215ab8(Player *);
void FUN_00215af0(ChoiceList *, const Choice *, Tag);
void FUN_00215b34(ChoiceList *, unsigned);
void FUN_00215c20(ChoiceList *, int);
}

struct ChoiceList {
    Choice *data;
    unsigned count;
    unsigned capacity;
    ChoiceList() : data(0), count(0), capacity(0) {}
    ~ChoiceList() { FUN_00215c20(this, 0); }
    Choice &operator[](unsigned n) { return data[n]; }
    void Reserve(unsigned n)
    {
        if (capacity < n)
            FUN_00215b34(this, n);
    }
    void Add(const Choice &x)
    {
        if (count < capacity) {
            new (&data[count]) Choice(x);
            ++count;
        } else {
            FUN_00215af0(this, &x, Tag());
        }
    }
};

static inline Vec4 operator*(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_00022450(&r, &a, &b);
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
    if (FUN_000a8494(self, &self->pos))
        return MaxI(near, FUN_00215a58(self)->marginNear + FUN_00215a20(self)->marginNear);
    else
        return MaxI(far, FUN_00215a58(self)->marginFar + FUN_00215a20(self)->marginFar);
}

/* Chooses the shot of the computer player and the place it aims at, by the places of all players. */
extern "C" void FUN_00211270(Player *self)
{
    Vec4 place[5];                      /* four are used; the size is that of the local in the stack frame */
    Player *list[4];
    Player **players = DAT_003386b0->player;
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
    int near = FUN_00212098(-6.4007998f, self, &place[0], &place[1]);
    int far = FUN_00212098(6.4007998f, self, &place[2], &place[3]);

    Choice c;
    ChoiceList choices;
    choices.Reserve(DAT_0034a6b8->count);
    c.row = CHOICE_OWN;
    c.weight = MaxV(DAT_002efa94, FUN_00215ab8(self)->own + FUN_00215a20(self)->choice.own);
    choices.Add(c);
    if (far == -1) {
        c.row = CHOICE_DEEP;
        c.weight = 10.0f;
        choices.Add(c);
    } else {
        int swapped = list[0] != self;
        float rate = MaxV(DAT_002efa98, FUN_00215ab8(self)->place + FUN_00215a20(self)->choice.place);
        for (int i = 0; i < DAT_0034a6b8->count; i++) {
            const ShotRow &row = (*DAT_0034a6b8)[i];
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
    float width = 5.4863997f - 0.01f * Margin(self, DAT_002efa9c, DAT_002efaa0);
    int choice = choices[n].row;
    if (choice == CHOICE_OWN) {
        int total = 0;
        for (int i = 0; i < 3; i++)
            total += MaxI(DAT_002efaa4, FUN_00215ab8(self)->shot[i] + FUN_00215a20(self)->choice.shot[i]);
        int shotLeft = (float)total * Rand01();
        int shot;
        for (shot = 0; shot < 2; shot++) {
            shotLeft -= MaxI(DAT_002efaa8, FUN_00215ab8(self)->shot[shot] + FUN_00215a20(self)->choice.shot[shot]);
            if (shotLeft < 0)
                break;
        }
        self->shot = DAT_002c97d8[shot];

        total = 0;
        for (int i = 0; i < 3; i++)
            total += MaxI(DAT_002efaac, FUN_00215ab8(self)->depth[i] + FUN_00215a20(self)->choice.depth[i]);
        total = (float)total * Rand01();
        int depth;
        for (depth = 0; depth < 2; depth++) {
            total -= MaxI(DAT_002efab0, FUN_00215ab8(self)->depth[depth] + FUN_00215a20(self)->choice.depth[depth]);
            if (total < 0)
                break;
        }
        self->shotZ = 0.01f * DAT_00341174 + 0.01f * DAT_0034117c * (float)(depth - 1);

        total = 0;
        for (int i = 0; i < 3; i++)
            total += MaxI(DAT_002efab4, FUN_00215ab8(self)->side[i] + FUN_00215a20(self)->choice.side[i]);
        int sideLeft = (float)total * Rand01();
        int side;
        for (side = 0; side < 2; side++) {
            sideLeft -= MaxI(DAT_002efab8, FUN_00215ab8(self)->side[side] + FUN_00215a20(self)->choice.side[side]);
            if (sideLeft < 0)
                break;
        }

        float x = DAT_00338b44->singles ? 4.1148f : 5.4863997f;
        if ((float)(side - 1) != 0.0f &&
            Rand01() < 0.01f * MaxV(DAT_002efa88, FUN_00215a58(self)->overLine + FUN_00215a20(self)->overLine)) {
            x *= (float)(side - 1);
        } else {
            x -= 0.01f * Margin(self, DAT_002efa8c, DAT_002efa90);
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
        const ShotRow &row = (*DAT_0034a6b8)[choice];
        self->shot = DAT_002c97d8[row.shot];
        int where = row.place - 5;
        float sign = (where & 1) ? -1.0f : 1.0f;
        self->shotX = RandRange(0.0f, width * sign);
        if (where & 2)
            self->shotZ = RandRange(7.5f, 11.8871994f);
        else
            self->shotZ = RandRange(7.5f, 0.0f);
    }
    self->shot = FUN_00215630(self, self->shot);
    self->shotY = -DAT_003386b0->ball->unk110;
    self->unk8fc = FLT_MAX;
}
