/* HSTMATCH module=hstp_trans_main.prx start=0x0021ff70 end=0x00220e48 symbol=FUN_0021ff70 lang=c++ */
/* Reconstruction by an AI agent: port of ai_shot_choose_00211270.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): types of hst/player_ai.h and the list as in the other half, four places in place of five; exact match verified; names and types await human review. */
#define Vec4Add FUN_00022440
#define Vec4Sub FUN_0002245c
#define Vec4Mul FUN_00022478
#include "hst/player_ai.h"

#define FLT_MAX 3.40282347e+38f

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
int FUN_000aae88(PlayerAI *, const Vec4 *);
int FUN_00220e48(float, PlayerAI *, const Vec4 *, const Vec4 *);
int FUN_002244bc(PlayerAI *, int);
AIParam *FUN_002248ac(PlayerAI *);
AIParam *FUN_0022492c(PlayerAI *);
PairParam *FUN_00224a48(PlayerAI *);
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
    void reserve(unsigned n)
    {
        if (capacity < n)
            FUN_00224b38(this, n);
    }
    void push_back(const Choice &x) { Append(x, Tag()); }
    void Append(const Choice &x, Tag)
    {
        if (count < capacity) {
            new (&data[count]) Choice(x);
            ++count;
        } else {
            FUN_00224af4(this, &x, Tag());
        }
    }
};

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
static inline float Margin(PlayerAI *self, const float &near, const float &far)
{
    if (FUN_000aae88(self, &self->pos))
        return MaxI(near, FUN_0022492c(self)->marginNear + FUN_002248ac(self)->marginNear);
    else
        return MaxI(far, FUN_0022492c(self)->marginFar + FUN_002248ac(self)->marginFar);
}

/* Chooses the shot of the computer player and the place it aims at, by the places of all players. */
extern "C" void FUN_0021ff70(PlayerAI *self)
{
    Vec4 place[4];
    PlayerAI *list[4];
    const PlayerList &players = DAT_003e19f0->player;
    list[0] = self;
    list[1] = players[(self->number + 2) % 4];
    if (list[0]->number > list[1]->number)
        Swap(list[0], list[1]);
    int other = self->side ^ 1;
    list[2] = players[other];
    list[3] = players[other + 2];
    for (int i = 0; i < 4; i++) {
        PlayerAI *p = list[i];
        Vec4 pos;
        Vec4 dir = p->dir;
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
    choices.reserve(DAT_003f39e8->count);
    c.row = CHOICE_OWN;
    c.weight = MaxV(DAT_00397ce8, FUN_00224a48(self)->own + FUN_002248ac(self)->pair.own);
    choices.push_back(c);
    if (far == -1) {
        c.row = CHOICE_DEEP;
        c.weight = 10.0f;
        choices.push_back(c);
    } else {
        int swapped = list[0] != self;
        float rate = MaxV(DAT_00397cec, FUN_00224a48(self)->place + FUN_002248ac(self)->pair.place);
        for (unsigned i = 0; i < DAT_003f39e8->Count(); i++) {
            const ShotRow &row = (*DAT_003f39e8)[i];
            if (row.near == near && row.far == far && row.swapped == swapped) {
                c.row = i;
                c.weight = (float)row.rate * rate;
                choices.push_back(c);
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
            total += MaxI(DAT_00397cf8, FUN_00224a48(self)->shot[i] + FUN_002248ac(self)->pair.shot[i]);
        int shotLeft = (float)total * Rand01();
        int shot;
        for (shot = 0; shot < 2; shot++) {
            shotLeft -= MaxI(DAT_00397cfc, FUN_00224a48(self)->shot[shot] + FUN_002248ac(self)->pair.shot[shot]);
            if (shotLeft < 0)
                break;
        }
        self->shot = DAT_002d9c70[shot];

        total = 0;
        for (int i = 0; i < 3; i++)
            total += MaxI(DAT_00397d00, FUN_00224a48(self)->depth[i] + FUN_002248ac(self)->pair.depth[i]);
        total = (float)total * Rand01();
        int depth;
        for (depth = 0; depth < 2; depth++) {
            total -= MaxI(DAT_00397d04, FUN_00224a48(self)->depth[depth] + FUN_002248ac(self)->pair.depth[depth]);
            if (total < 0)
                break;
        }
        self->aim.z = 0.01f * DAT_003ea4b4 + 0.01f * DAT_003ea4bc * (float)(depth - 1);

        total = 0;
        for (int i = 0; i < 3; i++)
            total += MaxI(DAT_00397d08, FUN_00224a48(self)->side[i] + FUN_002248ac(self)->pair.side[i]);
        int sideLeft = (float)total * Rand01();
        int side;
        for (side = 0; side < 2; side++) {
            sideLeft -= MaxI(DAT_00397d0c, FUN_00224a48(self)->side[side] + FUN_002248ac(self)->pair.side[side]);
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
        self->aim.x = x;
    } else if (choice == CHOICE_DEEP) {
        self->shot = 0;
        int sign = place[2].x < 0.0f ? -1 : 1;
        float across = width * Rand01();
        self->aim.x = across * -(float)sign;
        self->aim.z = 11.8871994f * Rand01();
    } else {
        const ShotRow &row = (*DAT_003f39e8)[choice];
        self->shot = DAT_002d9c70[row.shot];
        int where = row.place - 5;
        if (!(0 <= where && where <= 3)) {
            FUN_002164c4(DAT_003978bc, DAT_00397d10, DAT_003978fc, 4734);
            for (;;) {}
        }
        float sign = (where & 1) ? -1.0f : 1.0f;
        self->aim.x = RandRange(0.0f, width * sign);
        if (where & 2)
            self->aim.z = RandRange(7.5f, 11.8871994f);
        else
            self->aim.z = RandRange(7.5f, 0.0f);
    }
    self->shot = FUN_002244bc(self, self->shot);
    self->aim.y = -DAT_003e19f0->ball->unk110;
    self->aim.w = FLT_MAX;
}
