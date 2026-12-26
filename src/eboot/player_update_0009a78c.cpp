/* HSTMATCH module=EBOOT.BIN start=0x0009a78c end=0x0009b96c symbol=FUN_0009a78c lang=c++ rodata=0x002bfd64 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
#define SHADOW_HEIGHT (-0.035f)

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
    char pad02[0x14 - 2];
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

struct NetPages {
    char pad00[0x10];
    NetPage **pages;        /* 0x10 */
};

struct NetGame {
    char pad00[0x54];
    NetPages *list;         /* 0x54 */
    bool IsBusy() const { return ((*list->pages)->flags & 3) != 0; }
};

extern "C" {
extern unsigned DAT_002d5ab0;           /* debug switches */
extern NetGame *DAT_003415ac;
extern void *DAT_00338c20;
extern bool DAT_003386b8;
extern char *DAT_00338af0;
extern Game *DAT_003386b0;
extern Settings *DAT_003402a0;
extern void *DAT_0034a7ec;
extern Tuning DAT_00341120;
extern int DAT_002d4360;
extern const int DAT_002d4580;
extern const int DAT_002d4584;
extern float DAT_002d4588;
extern const float DAT_002d458c;
extern int DAT_002d4590;
extern const float DAT_002d4594;
extern const char DAT_002d4598[];       /* "Dummy00" */
extern float DAT_003411e0;
extern float DAT_003411e4;
extern float DAT_00341320;
extern float DAT_00341348;
bool FUN_000fb7b8(void *);
SentSlot *FUN_000c4ba0(char *, int);
void FUN_0009cdf0(Player *);
void FUN_0009d114(Player *);
void FUN_0009d11c(Player *);
void FUN_0009da90(Player *, StepInput *);
void FUN_0009f230(Player *, StepInput *);
void FUN_00206994(Player *);
void FUN_00207ae0(Player *);
void FUN_000a0578(Player *);
void FUN_000a14e0(Player *);
bool FUN_000a3018(int, int);
bool FUN_0009c0e4(Player *);
float FUN_000a31b4(Player *);
CharaInfo *FUN_0027edbc(void *, int);
void FUN_001b55a0(void *, int, int, unsigned char);
int FUN_0002fe80(void *, const char *);
void FUN_00059174(Track *);
Mat4 FUN_000555b4(Track *);
void FUN_00022548(Vec4 *, const Mat4 &, const Vec4 *);
Vec4 FUN_000a3460(Player *, Vec4, Vec4);
void FUN_00096214(Player *);
Vec4 FUN_0001d3ac(const Mat4 *);
Vec4 FUN_0001d594(const Vec4 *, const Vec4 *, float);
Mat4 FUN_0001d164(const Vec4 *);
void FUN_000ae68c(Player *, Pose *);
void FUN_000b270c(Player *, int, unsigned char, float, int, unsigned char, float, bool, int, int, float);
Player *FUN_0008882c(Game *);
void FUN_0009b96c(Player *);
void FUN_0009ba58(Player *);
Mat4 FUN_00055240(Track *, int);
void FUN_00091d90(Model *, const Vec4 *);
void FUN_000cdc60(void *, int, unsigned char);
bool FUN_000b2144(Player *);
void FUN_0005f0d8(void *);
void FUN_00022418(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022434(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022498(Vec4 *, const Vec4 *, float);
float sqrtf(float);
}

inline Vec4 Vec4::operator+(const Vec4 &o) const { Vec4 r; FUN_00022418(&r, this, &o); return r; }
inline Vec4 Vec4::operator-(const Vec4 &o) const { Vec4 r; FUN_00022434(&r, this, &o); return r; }
inline Vec4 Vec4::operator*(float s) const { Vec4 r; FUN_00022498(&r, this, s); return r; }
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

static inline bool IsRemote(Player *self) { return DAT_003386b8 && self->remote; }

/* The same question asked with another function. */
static inline bool IsAway(Player *self)
{
    bool away = false;
    if (DAT_003386b8 && self->remote)
        away = true;
    return away;
}

/* Takes over where the player stands when another console sent something new. */
static inline bool TakePose(Player *self)
{
    if (IsRemote(self) && DAT_00338af0) {
        SentSlot *sent = FUN_000c4ba0(DAT_00338af0, self->slot);
        if (sent->used && self->sent.pose.tick != sent->pose.tick) {
            self->sent.pose = sent->pose;
            return true;
        }
    }
    return false;
}

static inline bool TakeMotion(Player *self, unsigned i)
{
    if (IsRemote(self) && DAT_00338af0) {
        SentSlot *sent = FUN_000c4ba0(DAT_00338af0, self->slot);
        if (sent->used && self->sent.motions[i].tick != sent->motions[i].tick) {
            self->sent.motions[i] = sent->motions[i];
            return true;
        }
    }
    return false;
}

/* Where a bone of the model is. */
static inline Vec4 BonePosition(Model *model, int bone) { return FUN_00055240(model->track, bone).r3; }

extern "C" void FUN_0009a78c(Player *self)
{
    if (!(DAT_002d5ab0 & DEBUG_PLAYERS))
        return;
    if (DAT_003386b0->state == 1)
        return;
    self->random.Next();
    for (int i = 0; i < sizeof(self->unk5b0) / sizeof(self->unk5b0[0]); i++)
        self->unk5b0[i] = 0;
    if (self->slot == 0) {
        for (int i = 0; i < PLAYER_COUNT; i++) {
            Player *player = DAT_003386b0->players[i];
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
    DAT_002d4360 = Clamp(DAT_002d4360, DAT_002d4580, DAT_002d4584);
    if (self->unk4ec > 0)
        self->unk4ec--;

    switch (self->state) {
    case PLAYER_WAIT:
        FUN_0009cdf0(self);
        break;
    case PLAYER_STATE_2:
        FUN_0009d114(self);
        break;
    case PLAYER_TITLE:
        FUN_0009d11c(self);
        break;
    case PLAYER_SERVE:
        if (self->automatic && !self->remote)
            FUN_00206994(self);
        else
            FUN_0009da90(self, self->input);
        break;
    case PLAYER_PLAY:
    case PLAYER_STATE_5:
        if (self->automatic && !self->remote)
            FUN_00207ae0(self);
        else
            FUN_0009f230(self, self->input);
        if (!IsRemote(self))
            self->walking = (self->swinging || self->unk418) && FUN_000a3018(self->strokeStrength, self->move);
        if (!IsRemote(self) && FUN_0009c0e4(self)) {
            float drop = FUN_000a31b4(self);
            bool ran = false;
            float rate = 0.0f;
            switch (FUN_0027edbc(DAT_0034a7ec, DAT_003402a0->chara)->stamina) {
            case 0:
                rate = 0.4f;
                break;
            case 1:
                rate = 0.6f;
                break;
            case 2:
                rate = 0.2f;
                break;
            }
            switch (self->move) {
            case MOVE_3:
                ran = true;
                self->effort += rate;
                break;
            case MOVE_4:
                ran = true;
                self->effort += rate * Percent(DAT_00341348);
                break;
            }
            if (!ran)
                self->effort -= FRAME_RATE * Lerp(DAT_003411e4, DAT_003411e0, drop) / FRAME_RATE;
        }
        if (!IsRemote(self))
            DAT_003386b0->record->players[self->slot].walked += FlatLength(self->place.r3 - self->last);
        break;
    case PLAYER_STATE_6:
        FUN_000a0578(self);
        break;
    case PLAYER_SCENE:
        FUN_000a14e0(self);
        break;
    }

    if (!IsRemote(self) && DAT_003386b0->state != PLAYER_SCENE) {
        float drop = FUN_000a31b4(self);
        self->m_TiredLevel = 0;
        self->effortMax = 0.0f;
        for (int i = 0; i < LEVEL_COUNT; i++) {
            int level = LEVEL_COUNT - 1 - i;
            self->levels[level] = DAT_00341120.levels[i];
            self->levels[level] *= Lerp(DAT_002d4588, Percent(DAT_00341320), drop);
            self->effortMax += self->levels[level];
            if (self->effort >= self->effortMax)
                self->m_TiredLevel++;
        }
        self->effort = Clamp(self->effort, DAT_002d458c, self->effortMax);
        self->m_TiredLevel = AtMost(self->m_TiredLevel, DAT_002d4590);
        self->effortShown = self->effort;
    }
    if (self->framesLeft > 0)
        self->framesLeft--;
    if (IsRemote(self) && DAT_00338af0) {
        SentSlot *sent = FUN_000c4ba0(DAT_00338af0, self->slot);
        if (sent->used && self->sent.item.tick != sent->item.tick) {
            self->sent.item = sent->item;
            int item = self->sent.item.item;
            if (item != ITEM_NONE) {
                bool flag = self->sent.item.unk04;
                FUN_001b55a0(DAT_003386b0->items, self->slot, item, flag);
                if (self->state != PLAYER_SCENE) {
                    self->item = item;
                    self->itemFlag = flag;
                }
            }
        }
    }
    if (self->track.IsMoving()) {
        int bone = self->track.skeleton->names ? FUN_0002fe80(self->track.skeleton->names, DAT_002d4598) : -1;
        if (bone >= 0) {
            self->last = self->place.r3;
            FUN_00059174(&self->track);
            Vec4 point = self->track.bones[bone].r3;
            if (self->hand == 1)
                point.x *= -1.0f;
            float height = self->place.r3.y;
            FUN_00022548(&self->place.r3, FUN_000555b4(&self->track), &point);
            self->place.r3.y = height;
            self->place.r3 = FUN_000a3460(self, self->place.r3, self->last);
        }
    }

    switch (self->state) {
    case PLAYER_SERVE:
    case PLAYER_PLAY:
    case PLAYER_STATE_5:
        if (DAT_003386b8) {
            FUN_00096214(self);
            if (IsAway(self)) {
                self->last = self->place.r3;
                if (TakePose(self)) {
                    if (IsZero(self->to.pos)) {
                        self->from.Set(FUN_0001d3ac(&self->place), self->place.r3);
                        self->from.tick = self->sent.pose.tick;
                    } else {
                        self->from = self->to;
                    }
                    self->to = self->sent.pose;
                    self->tick = self->from.tick;
                }
                self->tick++;
                if (self->from.people == DAT_003386b0->people) {
                    if (IsSet(self->to.pos)) {
                        float t = 1.0f;
                        if (self->from.tick != self->to.tick) {
                            t = (float)(self->tick - self->from.tick) / (float)(self->to.tick - self->from.tick);
                            t = Min(t, DAT_002d4594);
                        }
                        Vec4 turn = FUN_0001d594(&self->from.turn, &self->to.turn, t);
                        self->place = FUN_0001d164(&turn);
                        self->place.r3 = Lerp(self->from.pos, self->to.pos, t);
                        FUN_000ae68c(self, &self->to);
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
                        FUN_000b270c(self, motions[0], self->sent.motions[0].turned, self->sent.motions[0].speed, motions[1],
                                     self->sent.motions[1].turned, self->sent.motions[1].speed, true, 0, 0, 0.0f);
                }
            }
        }
        break;
    }
    if (DAT_00338af0) {
        SentSlot *sent = FUN_000c4ba0(DAT_00338af0, self->slot);
        PlayerRecord *record = &DAT_003386b0->record->players[self->slot];
        if (IsRemote(self)) {
            record->walked = sent->walked;
            record->unk30 = sent->unk18;
            record->unk34 = sent->unk1a;
        } else {
            sent->walked = record->walked;
            sent->unk18 = record->unk30;
            sent->unk1a = record->unk34;
            sent->unk1c = DAT_003386b0->record->unk1e0;
        }
    }
    if (DAT_00338af0 && DAT_003386b8 && FUN_0008882c(DAT_003386b0) == self) {
        SentSlot *sent = FUN_000c4ba0(DAT_00338af0, self->slot);
        sent->free = !(DAT_003415ac->IsBusy() && !FUN_000fb7b8(DAT_00338c20));
    }
    FUN_0009b96c(self);
    FUN_0009ba58(self);
    self->model->Update();
    Vec4 shadow = (BonePosition(self->model, self->model->leftFoot) + BonePosition(self->model, self->model->rightFoot)) * 0.5f;
    shadow.y = SHADOW_HEIGHT;
    FUN_00091d90(self->model, &shadow);
    if (self->callVoice) {
        FUN_000cdc60(DAT_003386b0->voices, self->slot, self->voice);
        self->callVoice = 0;
        self->voice = 0;
    }
    if (FUN_000b2144(self))
        FUN_0005f0d8(self->wheel);
}
