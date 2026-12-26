/* HSTMATCH module=hstp_trans_main.prx start=0x0009ca18 end=0x0009ddbc symbol=FUN_0009ca18 lang=c++ rodata=0x002cfd50 bss=0x003e1ac0 */
/* Reconstruction by an AI agent: port of player_update_0009a78c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* One step of a player: runs the step of the current state, wears the player out, takes over what another console sent for a
   remote player and sends the rest, then places the shadow and the model. */
#pragma inline_depth(8)
#include "hst/step_input.h"

#define CENTI 0.01f
#define FRAME_RATE 30.0f
#define PLAYER_COUNT 4
#define LEVEL_COUNT 3
#define MOTION_UNSET 32767
#define ITEM_NONE 208
#define DEBUG_PLAYERS 0x200
#define PING_STEPS 30
#define SHADOW_HEIGHT (-0.035f)
#define ASSERT(ok, text, line)                                    \
    if (!(ok)) {                                                  \
        FUN_00097e3c(DAT_0037a6cc, text, DAT_0037a704, line);     \
        for (;;) {}                                               \
    }

/* What a player does in a step */
enum PlayerState {
    PLAYER_NONE,
    PLAYER_WAIT,
    PLAYER_STATE_2,
    PLAYER_SERVE,
    PLAYER_PLAY,
    PLAYER_STATE_5,
    PLAYER_STATE_6,
    PLAYER_SCENE,
    PLAYER_TITLE
};

/* What the feet of a player do; what sets the last two apart from a run is not known. */
enum { MOVE_STAND, MOVE_START, MOVE_RUN, MOVE_3, MOVE_4 };

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vec4 operator+(const Vec4 &o) const;
    Vec4 operator-(const Vec4 &o) const;
    Vec4 operator*(float s) const;
} __attribute__((aligned(16)));

struct Mat4 { Vec4 r0, r1, r2, r3; };

/* Where a player stands, as it is sent. */
struct Pose {
    Vec4 turn;              /* 0x00 quaternion */
    Vec4 pos;               /* 0x10 */
    union Bits {
        int all;
        Bits &operator=(const Bits &o) { all = o.all; return *this; }
        struct {
            short unk20;            /* 0x20 */
            char unk22a : 3;        /* 0x22 */
            char unk22b : 5;
            char unk23a : 2;        /* 0x23 */
            char unk23b : 1;
            char unk23c : 1;
            char unk23d : 1;
            char unk23e : 3;
        } part;
    } bits;                 /* 0x20 */
    float unk24;            /* 0x24 */
    int people;             /* 0x28 */
    int tick;               /* 0x2c */
    void Set(const Vec4 &aTurn, const Vec4 &aPos)
    {
        turn = aTurn;
        pos = aPos;
        bits.part.unk20 = 0;
        bits.part.unk22a = 0;
        bits.part.unk22b = 0;
        bits.part.unk23a = 0;
        bits.part.unk23b = 0;
        bits.part.unk23c = 0;
        bits.part.unk23d = 0;
        bits.part.unk23e = -1;
        unk24 = 0.0f;
        people = 0;
    }
};

struct SentMotion {
    short motion;           /* 0x00 */
    unsigned char turned;   /* 0x02 */
    float speed;            /* 0x04 */
    int tick;               /* 0x08 */
};

struct SentItem {
    int item;               /* 0x00 */
    bool unk04;             /* 0x04 */
    int tick;               /* 0x08 */
};

/* What a player sends to the other consoles, each part with the step it was sent in. */
struct SentSlot {
    bool used;              /* 0x00 */
    bool free;              /* 0x01 nobody has a menu open */
    short ping;             /* 0x02 counted up by the first player, sent back by the second */
    char pad04[0x14 - 4];
    float walked;           /* 0x14 */
    short unk18;            /* 0x18 */
    short unk1a;            /* 0x1a */
    int unk1c;              /* 0x1c */
    Pose pose;              /* 0x20 */
    SentMotion motions[2];  /* 0x50 */
    SentItem item;          /* 0x68 */
};

/* One of the two motions a model blends. */
struct TrackMotion {
    int motion;             /* 0x00 */
    char pad04[0x1c - 4];
    float weight;           /* 0x1c */
    char pad20[0x34 - 0x20];
};

struct Skeleton {
    char pad00[8];
    void *names;            /* 0x08 */
};

struct Track {
    char pad000[0x8c];
    Skeleton *skeleton;     /* 0x08c */
    char pad090[0xf0 - 0x90];
    TrackMotion motions[2]; /* 0x0f0 */
    int first;              /* 0x158 */
    int last;               /* 0x15c */
    char pad160[4];
    Mat4 *bones;            /* 0x164 */
    /* True when one of the motions in use has a weight. */
    bool IsMoving() const
    {
        for (int i = first; i <= last; i++) {
            if (motions[i].weight != 0.0f)
                return true;
        }
        return false;
    }
};

struct Model {
    virtual void Reset();
    virtual void Update();
    char pad04[0x14 - 4];
    int leftFoot;           /* 0x14 */
    int rightFoot;          /* 0x18 */
    char pad1c[0x58 - 0x1c];
    Track *track;           /* 0x58 */
};

struct Random {
    unsigned seed;
    unsigned Next() { seed = seed * 0x343fd + 0x269ec3; return seed >> 16 & 0x7fff; }
};

struct Player {
    char pad000[0x3c];
    unsigned state;         /* 0x03c one of PlayerState */
    char pad040[0x140 - 0x40];
    StepInput *input;       /* 0x140 */
    char pad144[4];
    int slot;               /* 0x148 */
    bool automatic;         /* 0x14c */
    char pad14d[3];
    int hand;               /* 0x150 */
    char pad154[0x168 - 0x154];
    Random random;          /* 0x168 */
    char pad16c[0x1b4 - 0x16c];
    unsigned char remote;   /* 0x1b4 */
    char pad1b5[0x1c0 - 0x1b5];
    SentSlot sent;          /* 0x1c0 what was taken over last */
    char pad234[0x390 - 0x240];
    int tick;               /* 0x390 */
    char pad394[0x3a0 - 0x394];
    Pose from;              /* 0x3a0 */
    Pose to;                /* 0x3d0 */
    char pad400[0x418 - 0x400];
    bool unk418;            /* 0x418 */
    bool swinging;          /* 0x419 */
    char pad41a[0x424 - 0x41a];
    int framesLeft;         /* 0x424 */
    float effortMax;        /* 0x428 */
    float levels[LEVEL_COUNT];  /* 0x42c */
    float effort;           /* 0x438 */
    float effortShown;      /* 0x43c */
    int m_TiredLevel;       /* 0x440 */
    int move;               /* 0x444 one of MOVE_... */
    char pad448[0x480 - 0x448];
    unsigned char unk480;   /* 0x480 */
    char pad481[0x490 - 0x481];
    int unk490;             /* 0x490 */
    char pad494[0x4d9 - 0x494];
    bool walking;           /* 0x4d9 */
    unsigned char unk4da;   /* 0x4da */
    int unk4dc;             /* 0x4dc */
    char pad4e0[0x4e8 - 0x4e0];
    int strokeStrength;     /* 0x4e8 */
    int unk4ec;             /* 0x4ec */
    char pad4f0[0x4fd - 0x4f0];
    unsigned char callVoice;    /* 0x4fd */
    unsigned char voice;    /* 0x4fe */
    char pad4ff[0x550 - 0x4ff];
    Mat4 place;             /* 0x550 the last row is the position */
    Vec4 last;              /* 0x590 position one step before */
    char pad5a0[0x5b0 - 0x5a0];
    unsigned char unk5b0[2];    /* 0x5b0 */
    char pad5b2[2];
    int item;               /* 0x5b4 */
    unsigned char itemFlag; /* 0x5b8 */
    signed char unk5b9;     /* 0x5b9 */
    char pad5ba[2];
    Model *model;           /* 0x5bc */
    char pad5c0[0x10];
    Track track;            /* 0x5d0 */
    char pad738[0x780 - 0x738];
    void *wheel;            /* 0x780 */
};

/* What is counted for a player in a match. */
struct PlayerRecord {
    char pad00[0x30];
    int unk30;              /* 0x30 */
    int unk34;              /* 0x34 */
    char pad38[0x44 - 0x38];
    float walked;           /* 0x44 */
    char pad48[0x5c - 0x48];
};

struct MatchRecord {
    char pad000[0x6c];
    PlayerRecord players[PLAYER_COUNT]; /* 0x06c */
    char pad1dc[4];
    int unk1e0;             /* 0x1e0 */
};

struct Game {
    char pad00[0x3c];
    int state;              /* 0x3c */
    char pad40[0x64 - 0x40];
    int people;             /* 0x64 */
    char pad68[0x70 - 0x68];
    Player *players[PLAYER_COUNT];  /* 0x70 */
    char pad80[0x90 - 0x80];
    void *voices;           /* 0x90 */
    char pad94[0xa0 - 0x94];
    MatchRecord *record;    /* 0xa0 */
    char pada4[4];
    void *items;            /* 0xa8 */
};

struct CharaInfo {
    char pad00[0xa];
    short stamina;          /* 0x0a */
};

struct Settings {
    char pad0000[0x1364];
    int chara;              /* 0x1364 */
};

struct Tuning {
    char pad00[0xc8];
    float levels[LEVEL_COUNT];  /* 0xc8 */
};

struct NetPage {
    char pad00[0xe];
    unsigned short flags;   /* 0x0e */
};

struct Console;

struct NetPages {
    char pad00[0x10];
    NetPage **pages;        /* 0x10 */
    int count;              /* 0x14 */
    NetPage *GetSprite(int sprite_index) const;
};

struct NetGame {
    char pad00[0x54];
    NetPages *list;         /* 0x54 */
    bool IsBusy() const { return (list->GetSprite(0)->flags & 3) != 0; }
};

extern "C" {
extern const char DAT_0037a6cc[];       /* format of the assertion message */
extern const char DAT_0037a704[];       /* "Player.cpp" */
extern const char DAT_0037a8b8[];       /* "false" */
extern const char DAT_0037a9e4[];       /* "pParam != 0" */
extern const char DAT_0037a9f0[];       /* "0 <= m_TiredLevel" */
extern const char DAT_002d005c[];       /* "sprite_index >= 0 && sprite_index < GetSpriteNum()" */
extern const char DAT_002d0090[];       /* the format above, in sprite.h */
extern const char DAT_002d0050[];       /* "sprite.h" */
extern const char DAT_0037aa0c[];       /* "%d" */
extern Console DAT_003b8f08;            /* the debug console */
void FUN_000481dc(Console *, const char *, ...);
void FUN_00097e3c(const char *, ...);
extern unsigned DAT_0037c440;           /* debug switches */
extern NetGame *DAT_003ea8ec;
extern void *DAT_003e1f60;
extern bool DAT_003e19f8;
extern char *DAT_003e1e30;
extern Game *DAT_003e19f0;
extern Settings *DAT_003e95e0;
extern void *DAT_003f3b1c;
extern Tuning DAT_003ea460;
extern int DAT_0037a6c4;
extern const int DAT_0037a9cc;
extern const int DAT_0037a9d0;
extern float DAT_0037a9d4;
extern const float DAT_0037a9d8;
extern int DAT_0037a9dc;
extern const float DAT_0037a9e0;
extern const char DAT_0037aa04[];       /* "Dummy00" */
extern float DAT_003ea520;
extern float DAT_003ea524;
extern float DAT_003ea660;
extern float DAT_003ea688;
bool FUN_00100ef4(void *);
SentSlot *FUN_000c8538(char *, int);
void FUN_0009f31c(Player *);
void FUN_0009f640(Player *);
void FUN_0009f648(Player *);
void FUN_0009ffbc(Player *, StepInput *);
void FUN_000a17dc(Player *, StepInput *);
void FUN_002151fc(Player *);
void FUN_002164f0(Player *);
void FUN_000a2b84(Player *);
void FUN_000a3b70(Player *);
bool FUN_000a5784(int, int);
bool FUN_0009e534(Player *);
float FUN_000a5920(Player *);
CharaInfo *FUN_00290230(void *, int);
void FUN_001c31b4(void *, int, int, unsigned char);
int FUN_0002fea8(void *, const char *);
void FUN_00059e58(Track *);
Mat4 FUN_00056160(Track *);
void FUN_00022570(Vec4 *, const Mat4 &, const Vec4 *);
Vec4 FUN_000a5bcc(Player *, Vec4, Vec4);
void FUN_0009834c(Player *);
Vec4 FUN_0001cff8(const Mat4 *);
Vec4 FUN_0001d1e0(const Vec4 *, const Vec4 *, float);
Mat4 FUN_0001cdb0(const Vec4 *);
void FUN_000b1470(Player *, Pose *);
void FUN_000b5760(Player *, int, unsigned char, float, int, unsigned char, float, bool, int, int, float);
Player *FUN_00089f84(Game *);
void FUN_0009ddbc(Player *);
void FUN_0009dea8(Player *);
Mat4 FUN_00055d60(Track *, int);
void FUN_00093a28(Model *, const Vec4 *);
void FUN_000d185c(void *, int, unsigned char);
bool FUN_000b515c(Player *);
void FUN_0005fec8(void *);
void FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_000224c0(Vec4 *, const Vec4 *, float);
float sqrtf(float);
}

inline Vec4 Vec4::operator+(const Vec4 &o) const { Vec4 r; FUN_00022440(&r, this, &o); return r; }
inline Vec4 Vec4::operator-(const Vec4 &o) const { Vec4 r; FUN_0002245c(&r, this, &o); return r; }
inline Vec4 Vec4::operator*(float s) const { Vec4 r; FUN_000224c0(&r, this, s); return r; }
inline bool Equal(float a, float b) { return a == b; }
inline bool IsZero(const Vec4 &v) { return Equal(v.x, 0.0f) && Equal(v.y, 0.0f) && Equal(v.z, 0.0f) && Equal(v.w, 0.0f); }
inline bool Differ(float a, float b) { return a != b; }
inline bool IsSet(const Vec4 &v) { return Differ(v.x, 0.0f) || Differ(v.y, 0.0f) || Differ(v.z, 0.0f) || Differ(v.w, 0.0f); }

inline float Percent(const float &v) { return CENTI * v; }
inline float FlatLength(const Vec4 &v) { return sqrtf(v.x * v.x + v.z * v.z); }
inline float Lerp(const float &a, const float &b, float t) { return a + t * (b - a); }
inline Vec4 Lerp(const Vec4 &a, const Vec4 &b, float t) { return a + (b - a) * t; }
inline const float &Min(const float &a, const float &b) { return a < b ? a : b; }
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : (v > hi ? hi : v); }
inline float Clamp(float v, const float &lo, const float &hi) { return v < lo ? lo : (v > hi ? hi : v); }
inline int AtMost(const int &v, const int &hi) { return v > hi ? hi : v; }

inline NetPage *NetPages::GetSprite(int sprite_index) const
{
    if (!(sprite_index >= 0 && sprite_index < count)) {
        FUN_00097e3c(DAT_002d0090, DAT_002d005c, DAT_002d0050, 1019);
        for (;;) {}
    }
    return pages[sprite_index];
}

/* True for a player of this console while another one is connected. */
static inline bool IsLocalInNet(Player *self) { return DAT_003e19f8 && !self->remote; }

static inline bool IsRemote(Player *self) { return DAT_003e19f8 && self->remote; }

/* The same question asked with another function. */
static inline bool IsAway(Player *self)
{
    bool away = false;
    if (DAT_003e19f8 && self->remote)
        away = true;
    return away;
}

/* Takes over where the player stands when another console sent something new. */
static inline bool TakePose(Player *self)
{
    if (IsRemote(self) && DAT_003e1e30) {
        SentSlot *sent = FUN_000c8538(DAT_003e1e30, self->slot);
        if (sent->used && self->sent.pose.tick != sent->pose.tick) {
            self->sent.pose = sent->pose;
            return true;
        }
    }
    return false;
}

static inline bool TakeMotion(Player *self, unsigned i)
{
    if (IsRemote(self) && DAT_003e1e30) {
        SentSlot *sent = FUN_000c8538(DAT_003e1e30, self->slot);
        if (sent->used && self->sent.motions[i].tick != sent->motions[i].tick) {
            self->sent.motions[i] = sent->motions[i];
            return true;
        }
    }
    return false;
}

/* Where a bone of the model is. */
static inline Vec4 BonePosition(Model *model, int bone) { return FUN_00055d60(model->track, bone).r3; }

extern "C" void FUN_0009ca18(Player *self)
{
    if (!(DAT_0037c440 & DEBUG_PLAYERS))
        return;
    if (DAT_003e19f0->state == 1)
        return;
    self->random.Next();
    for (int i = 0; i < sizeof(self->unk5b0) / sizeof(self->unk5b0[0]); i++)
        self->unk5b0[i] = 0;
    if (self->slot == 0) {
        for (int i = 0; i < PLAYER_COUNT; i++) {
            Player *player = DAT_003e19f0->players[i];
            if (player)
                player->item = ITEM_NONE;
        }
    }
    self->unk480 = 0;
    self->unk5b9 = -1;
    self->unk4da = 0;
    self->unk4dc = -1;
    if (self->unk490 > 0)
        self->unk490--;
    else if (self->unk490 < 0)
        self->unk490++;
    DAT_0037a6c4 = Clamp(DAT_0037a6c4, DAT_0037a9cc, DAT_0037a9d0);
    if (self->unk4ec > 0)
        self->unk4ec--;

    switch (self->state) {
    case PLAYER_WAIT:
        FUN_0009f31c(self);
        break;
    case PLAYER_STATE_2:
        FUN_0009f640(self);
        break;
    case PLAYER_TITLE:
        FUN_0009f648(self);
        break;
    case PLAYER_SERVE:
        if (self->automatic && !self->remote)
            FUN_002151fc(self);
        else
            FUN_0009ffbc(self, self->input);
        break;
    case PLAYER_PLAY:
    case PLAYER_STATE_5:
        if (self->automatic && !self->remote)
            FUN_002164f0(self);
        else
            FUN_000a17dc(self, self->input);
        if (!IsRemote(self))
            self->walking = (self->swinging || self->unk418) && FUN_000a5784(self->strokeStrength, self->move);
        if (!IsRemote(self) && FUN_0009e534(self)) {
            float drop = FUN_000a5920(self);
            bool ran = false;
            float rate = 0.0f;
            const CharaInfo *pParam = FUN_00290230(DAT_003f3b1c, DAT_003e95e0->chara);
            ASSERT(pParam != 0, DAT_0037a9e4, 3251)
            switch (pParam->stamina) {
            case 0:
                rate = 0.4f;
                break;
            case 1:
                rate = 0.6f;
                break;
            case 2:
                rate = 0.2f;
                break;
            default:
                ASSERT(false, DAT_0037a8b8, 3264)
            }
            switch (self->move) {
            case MOVE_3:
                ran = true;
                self->effort += rate;
                break;
            case MOVE_4:
                ran = true;
                self->effort += rate * Percent(DAT_003ea688);
                break;
            }
            if (!ran)
                self->effort -= FRAME_RATE * Lerp(DAT_003ea524, DAT_003ea520, drop) / FRAME_RATE;
        }
        if (!IsRemote(self))
            DAT_003e19f0->record->players[self->slot].walked += FlatLength(self->place.r3 - self->last);
        break;
    case PLAYER_STATE_6:
        FUN_000a2b84(self);
        break;
    case PLAYER_SCENE:
        FUN_000a3b70(self);
        break;
    }

    if (!IsRemote(self) && DAT_003e19f0->state != PLAYER_SCENE) {
        float drop = FUN_000a5920(self);
        self->m_TiredLevel = 0;
        self->effortMax = 0.0f;
        for (int i = 0; i < LEVEL_COUNT; i++) {
            int level = LEVEL_COUNT - 1 - i;
            self->levels[level] = DAT_003ea460.levels[i];
            self->levels[level] *= Lerp(DAT_0037a9d4, Percent(DAT_003ea660), drop);
            self->effortMax += self->levels[level];
            if (self->effort >= self->effortMax)
                self->m_TiredLevel++;
        }
        self->effort = Clamp(self->effort, DAT_0037a9d8, self->effortMax);
        self->m_TiredLevel = AtMost(self->m_TiredLevel, DAT_0037a9dc);
        self->effortShown = self->effort;
        ASSERT(0 <= self->m_TiredLevel, DAT_0037a9f0, 3336)
    }
    if (self->framesLeft > 0)
        self->framesLeft--;
    if (IsRemote(self) && DAT_003e1e30) {
        SentSlot *sent = FUN_000c8538(DAT_003e1e30, self->slot);
        if (sent->used && self->sent.item.tick != sent->item.tick) {
            self->sent.item = sent->item;
            int item = self->sent.item.item;
            if (item != ITEM_NONE) {
                bool flag = self->sent.item.unk04;
                FUN_001c31b4(DAT_003e19f0->items, self->slot, item, flag);
                if (self->state != PLAYER_SCENE) {
                    self->item = item;
                    self->itemFlag = flag;
                }
            }
        }
    }
    if (self->track.IsMoving()) {
        int bone = self->track.skeleton->names ? FUN_0002fea8(self->track.skeleton->names, DAT_0037aa04) : -1;
        if (bone >= 0) {
            self->last = self->place.r3;
            FUN_00059e58(&self->track);
            Vec4 point = self->track.bones[bone].r3;
            if (self->hand == 1)
                point.x *= -1.0f;
            float height = self->place.r3.y;
            FUN_00022570(&self->place.r3, FUN_00056160(&self->track), &point);
            self->place.r3.y = height;
            self->place.r3 = FUN_000a5bcc(self, self->place.r3, self->last);
        }
    }

    switch (self->state) {
    case PLAYER_SERVE:
    case PLAYER_PLAY:
    case PLAYER_STATE_5:
        if (DAT_003e19f8) {
            FUN_0009834c(self);
            if (IsAway(self)) {
                self->last = self->place.r3;
                if (TakePose(self)) {
                    if (IsZero(self->to.pos)) {
                        self->from.Set(FUN_0001cff8(&self->place), self->place.r3);
                        self->from.tick = self->sent.pose.tick;
                    } else {
                        self->from = self->to;
                    }
                    self->to = self->sent.pose;
                    self->tick = self->from.tick;
                }
                self->tick++;
                if (self->from.people == DAT_003e19f0->people) {
                    if (IsSet(self->to.pos)) {
                        float t = 1.0f;
                        if (self->from.tick != self->to.tick) {
                            t = (float)(self->tick - self->from.tick) / (float)(self->to.tick - self->from.tick);
                            t = Min(t, DAT_0037a9e0);
                        }
                        Vec4 turn = FUN_0001d1e0(&self->from.turn, &self->to.turn, t);
                        self->place = FUN_0001cdb0(&turn);
                        self->place.r3 = Lerp(self->from.pos, self->to.pos, t);
                        FUN_000b1470(self, &self->to);
                    }
                    bool changed = false;
                    int motions[2];
                    for (unsigned i = 0; i < 2; i++) {
                        if (TakeMotion(self, i)) {
                            motions[i] = self->sent.motions[i].motion;
                            changed = true;
                        } else {
                            motions[i] = MOTION_UNSET;
                        }
                    }
                    if (changed)
                        FUN_000b5760(self, motions[0], self->sent.motions[0].turned, self->sent.motions[0].speed, motions[1],
                                     self->sent.motions[1].turned, self->sent.motions[1].speed, true, 0, 0, 0.0f);
                }
            }
        }
        break;
    }
    if (DAT_003e1e30 && IsLocalInNet(self)) {
        SentSlot *first = FUN_000c8538(DAT_003e1e30, 0);
        SentSlot *second = FUN_000c8538(DAT_003e1e30, 1);
        if (self->slot == 0) {
            static int pingWait;                /* steps to the next round trip measurement */
            static int pingSteps;               /* steps of the running round trip, negative once it is over */
            if (--pingWait <= 0) {
                pingWait = PING_STEPS;
                short ping = first->ping;
                pingSteps = 0;
                first->ping = ping + 1;
            }
            if (pingSteps >= 0 && first->ping == second->ping)
                pingSteps = -pingSteps;
            if (pingSteps >= 0)
                pingSteps++;
            if (pingSteps < 0)
                FUN_000481dc(&DAT_003b8f08, DAT_0037aa0c, -pingSteps);
        } else if (self->slot == 1) {
            second->ping = first->ping;
        }
    }
    if (DAT_003e1e30) {
        SentSlot *sent = FUN_000c8538(DAT_003e1e30, self->slot);
        PlayerRecord *record = &DAT_003e19f0->record->players[self->slot];
        if (IsRemote(self)) {
            record->walked = sent->walked;
            record->unk30 = sent->unk18;
            record->unk34 = sent->unk1a;
        } else {
            sent->walked = record->walked;
            sent->unk18 = record->unk30;
            sent->unk1a = record->unk34;
            sent->unk1c = DAT_003e19f0->record->unk1e0;
        }
    }
    if (DAT_003e1e30 && DAT_003e19f8 && FUN_00089f84(DAT_003e19f0) == self) {
        SentSlot *sent = FUN_000c8538(DAT_003e1e30, self->slot);
        sent->free = !(DAT_003ea8ec->IsBusy() && !FUN_00100ef4(DAT_003e1f60));
    }
    FUN_0009ddbc(self);
    FUN_0009dea8(self);
    self->model->Update();
    Vec4 shadow = (BonePosition(self->model, self->model->leftFoot) + BonePosition(self->model, self->model->rightFoot)) * 0.5f;
    shadow.y = SHADOW_HEIGHT;
    FUN_00093a28(self->model, &shadow);
    if (self->callVoice) {
        FUN_000d185c(DAT_003e19f0->voices, self->slot, self->voice);
        self->callVoice = 0;
        self->voice = 0;
    }
    if (FUN_000b515c(self))
        FUN_0005fec8(self->wheel);
}
