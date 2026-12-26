/* HSTMATCH module=hstp_trans_main.prx start=0x002164f0 end=0x0021a14c symbol=FUN_002164f0 lang=c++ helpers=FUN_002164c4__Fe@0x002164c4-0x002164f0 rodata=0x002d98ac */
/* Reconstruction by an AI agent: port of ai_rally_update_00207ae0.cpp from the other module, addresses taken from the disassembly; the empty debug print 0x2164c4 is a `static` helper of the same file, placed by helpers=; MATCH-PENDING matching idiom: the null test in GetPlace leaves no code, but without it the compiler drops the unused stores to the copied path point that retail keeps; exact match verified; names and types await human review. */
/* PlayerAI: one frame of a computer player during a rally. Keeps count of what the opponent does, chooses the place for
   the next hit, waits for the ball, picks the kind of the shot and its aim, and in doubles shares the court with the
   partner. The pad it fills in is handed to the same code that reads a human's. */
#define Vec4Add FUN_00022440
#define Vec4Sub FUN_0002245c
#define Vec4Mul FUN_00022478
#include "hst/player_ai.h"

#pragma inline_depth(8)

/* The print of the debug build, empty here. */
static void FUN_002164c4(...) {}

/* Asserts of the debug build. */
#define ASSERT(c, text, line)                                                  \
    if (!(c)) {                                                                \
        FUN_002164c4(DAT_003978bc, text, DAT_003978fc, line);                  \
        for (;;)                                                               \
            ;                                                                  \
    }
#define BULK_OF(a) (sizeof(a) / sizeof((a)[0]))

#define RULES DAT_003e1e84
#define GAME DAT_003e19f0
#define LEAD DAT_0037a6c4
#define ANGLE_MAX DAT_003ea5c4
#define ANGLE_MIN DAT_003ea5c8
#define SMASH_PLACE DAT_003e1aa0
#define Vec4Scale FUN_000224c0
#define Vec4Normalize FUN_00022540
#define BaseParam FUN_0022492c
#define OwnParam FUN_002248ac
#define PairOdds FUN_00224a48
#define DebugPrint FUN_002164c4
#define ServePlace FUN_0022452c
#define IsCross FUN_002245c0
#define InCourt FUN_000aae88
#define IsNewGame FUN_000dfb00
#define IsNewPoint FUN_000df95c
#define IsNewServe FUN_000df92c
#define ItemsBusy FUN_001259f4
#define MoveTo FUN_00223cd8
#define ThinkTime FUN_0021a2c0
#define WaitsLonger FUN_0021c5d4
#define PartnerChance FUN_0021a978
#define ChoosePlace FUN_0021aed0
#define LastHitter FUN_00089f84
#define PredictHit FUN_000aa268
#define ForehandFor FUN_000a9f70
#define SwingAngle FUN_000a9cb0
#define CanSwing FUN_000ae098
#define PlayVoice FUN_000b6da8
#define IsLost FUN_0021c3c8
#define StartsSwing FUN_0021cde8
#define ChooseTarget FUN_0021d0e4
#define IsMoving FUN_000a5784
#define NextPlace FUN_000a5680
#define HasButton FUN_000dfc74
#define CanSmash FUN_000ac7f4
#define GetRecord FUN_000b6e80
#define SwingReach FUN_00170a30
#define RunSpeed FUN_001703f0
#define InAngle FUN_000a9da8
#define CanReach FUN_000ad1f4
#define CanStretch FUN_000ac984
#define ChooseHabit FUN_00220f48
#define AimStick FUN_00222620
#define ShotError FUN_000aeb0c
#define AimDepth FUN_0021ed70
#define AimWidth FUN_0021fc9c
#define IsLowBall FUN_000ab60c
#define Subtract FUN_00054e34
#define Multiply FUN_0019f4a8
#define IsVolley FUN_000aba20
#define CheckShot FUN_002244bc
#define IsDiving FUN_000b66a8
#define IsStunned FUN_000b66e8
#define WaitPlace FUN_00222994
#define StaysBack FUN_00224714
#define PairPlace FUN_00223970
#define PlaceSpread FUN_00222dc4
#define IsHitting FUN_000b6770
#define HitOffset FUN_000aaba8
#define SteerPad FUN_00223f88
#define ApplyPad FUN_000a17dc
#define ModelPlace FUN_0009575c

/* Character record. */
struct CharaRecord;
struct ItemList;

extern "C" {
extern Rules *RULES;
extern Game *GAME;
extern ItemList *DAT_003e47a0;
extern Vec4 SMASH_PLACE;                /* place of the smash; w is above zero when it is set */
extern int LEAD;                        /* frames the ball is looked at in advance */
extern int ANGLE_MAX, ANGLE_MIN;        /* limits of the swing */
extern const int DAT_002cfcb4;          /* frames of a swing before the partner is free */
extern const float DAT_002cfcb8;        /* where the player waits near the net */
extern float DAT_0039793c, DAT_00397940, DAT_00397944, DAT_00397948, DAT_0039794c, DAT_00397950, DAT_00397954,
    DAT_00397958, DAT_0039795c, DAT_00397960, DAT_00397964, DAT_00397968, DAT_0039796c, DAT_00397970, DAT_00397974,
    DAT_00397978, DAT_0039797c, DAT_00397980, DAT_00397984, DAT_00397988, DAT_0039798c, DAT_00397990, DAT_00397994,
    DAT_00397998, DAT_0039799c, DAT_003979a0, DAT_003979a4, DAT_003979a8, DAT_003979ac, DAT_003979b0, DAT_003979b4,
    DAT_003979b8, DAT_003979bc;
extern const char DAT_003978bc[];       /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003978fc[];       /* "PlayerAI.cpp" */
extern const char DAT_0039790c[];       /* "g_pRule->IsDoubles()" */
extern const char DAT_003979c0[];       /* "0 <= numServe && numServe < BULK_OF(m_NumServeSideAI)" */
extern const char DAT_003979f8[];       /* "m_SeqAI < AI_NUM" */
extern const char DAT_00397a2c[];       /* "m_JudgeMoveWaitAI > 0" */
extern const char DAT_00397a44[];       /* "false" */
extern const char DAT_00397a0c[];       /* "give up\n" */
extern const char DAT_00397a18[];       /* "change ratio %d %f\n" */
void *FUN_000114c0(void *, int, unsigned);
unsigned FUN_0001342c(void);
void Vec4Scale(Vec4 *out, const Vec4 *a, float f);
void Vec4Normalize(Vec4 *out, const Vec4 *a);
AIParam *BaseParam(PlayerAI *);
AIParam *OwnParam(PlayerAI *);
PairParam *PairOdds(PlayerAI *);

int ServePlace(PlayerAI *);
int IsCross(PlayerAI *);
int InCourt(PlayerAI *, const Vec4 *);
int IsNewGame(Rules *);
int IsNewPoint(Rules *);
int IsNewServe(Rules *);
int ItemsBusy(ItemList *);
void MoveTo(PlayerAI *, const Vec4 *, int);
int ThinkTime(PlayerAI *, int, int, float, float);
int WaitsLonger(PlayerAI *);
float PartnerChance(PlayerAI *);
bool ChoosePlace(PlayerAI *, Vec4 *);
int FUN_000b65e8(PlayerAI *);
int FUN_000982b0(PlayerAI *);
PlayerAI *LastHitter(Game *);
int PredictHit(PlayerAI *, PathPoint *, Ball *, const Vec4 &, int, int);
bool ForehandFor(PlayerAI *, Ball *);
float SwingAngle(PlayerAI *, const Vec4 *, const Vec4 *, int);
int CanSwing(PlayerAI *, const Vec4 *, const Vec4 *, int, int, int, int);
void PlayVoice(PlayerAI *, int, int);
int IsLost(PlayerAI *);
int StartsSwing(PlayerAI *);
void ChooseTarget(PlayerAI *);
int IsMoving(int, int);
Vec4 NextPlace(const Vec4 &, const Vec4 &);
int HasButton(Rules *, int);
int CanSmash(PlayerAI *, const Vec4 *, const Vec4 *, int, int);
CharaRecord *GetRecord(PlayerAI *);
float SwingReach(CharaRecord *, int, Racket *);
float RunSpeed(CharaRecord *, Racket *);
int InAngle(PlayerAI *, const Vec4 *, const Vec4 *, int);
int CanReach(PlayerAI *, const Vec4 *, const Vec4 *, int, int, int);
int CanStretch(PlayerAI *, const Vec4 *, const Vec4 *, int, int, int);
void ChooseHabit(PlayerAI *);
Vec4 AimStick(PlayerAI *, AiPad *, const Vec4 *, const Vec4 *, float *, float *);
Vec4 ShotError(PlayerAI *, const Vec4 &, const Vec4 &, float, float, int, int, int, int, int, int, int, int, int);
float AimDepth(PlayerAI *, float);
float AimWidth(PlayerAI *, float);
int IsLowBall(PlayerAI *, const Vec4 *);
Vec4 Subtract(const Vec4 &, const Vec4 &);
Vec4 Multiply(const Vec4 &, const Vec4 &);
int IsVolley(PlayerAI *, const Vec4 *, const Vec4 *, int);
int CheckShot(PlayerAI *, int);
int IsDiving(PlayerAI *);
int IsStunned(PlayerAI *);
Vec4 WaitPlace(PlayerAI *);
int StaysBack(PlayerAI *);
Vec4 PairPlace(PlayerAI *);
float PlaceSpread(PlayerAI *);
int IsHitting(PlayerAI *);
Vec4 HitOffset(PlayerAI *, const Vec4 *, const Vec4 *, int);
void SteerPad(PlayerAI *, AiPad *);
void ApplyPad(PlayerAI *, AiPad *);
const Vec4 *ModelPlace(Model *);
float fabsf(float);
}

enum {
    AI_START,
    AI_RECEIVE,             /* the opponent has the ball */
    AI_THINK_PAIR,
    AI_THINK,
    AI_RUN,
    AI_SWING,
    AI_AFTER,
    AI_AFTER_WAIT,
    AI_POSITION,
    AI_PAIR_SERVE,
    AI_GIVE_UP,
    AI_NUM
};

/* Kinds of shot, and three for none chosen. */
enum { SHOT_TOP, SHOT_SLICE, SHOT_LOB, SHOT_NONE };
enum { SHOT_KINDS = 3 };

enum { VOICE_NONE = -1, VOICE_GIVE_UP = 17, VOICE_MISS = 19, VOICE_MISS2 = 20, SOUND_CALL = 120 };
enum { BALL_SERVE = 3 };

/* Court sizes in metres. */
#define SERVICE_LINE 6.4007998f
#define BASE_LINE 11.8871994f
#define FRONT_LINE -5.9435997f      /* a player nearer to the net than this stands in front */
#define NET_PLACE -3.8404801f
#define MIDDLE_PLACE -5.1206398f
#define BACK_LINE -9.1439991f
#define SIDE_PLACE 2.7431998f
#define DOUBLES_HALF_WIDTH 5.4863997f

#define PERCENT 0.01f
#define CENTIMETRE 0.01f

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    Vec4Add(&r, &a, &b);
    return r;
}

static inline Vec4 operator*(const Vec4 &a, float f)
{
    Vec4 r;
    Vec4Scale(&r, &a, f);
    return r;
}

static inline float Max(const float &a, float b) { return a > b ? a : b; }
/* The same for the sum of two rows of whole numbers. */
static inline float MaxOdds(const float &a, int sum) { return a > sum ? a : sum; }
static inline const float &MaxRef(const float &a, const float &b) { return a < b ? b : a; }
static inline const int &MinRef(const int &a, const int &b) { return b < a ? b : a; }
static inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}

static inline float Rand01(void) { return 4.656613e-10f * (float)(int)(FUN_0001342c() & 0xfffff800); }
static inline float RandRange(float lo, float hi)
{
    return lo + 4.656613e-10f * (hi - lo) * (float)(int)(FUN_0001342c() & 0xfffff800);
}
static inline float Lerp(float a, float b, float t) { return a + t * (b - a); }
static inline bool Chance(float rate) { return Rand01() < PERCENT * rate; }
static inline int Abs(int x) { return x < 0 ? -x : x; }
static inline int Sign(float x) { return x < 0.0f ? -1 : 1; }

/* The place set for the smash, if there is one. */
static inline const Vec4 *SmashPlace(void) { return SMASH_PLACE.w > 0.0f ? &SMASH_PLACE : 0; }

static inline PlayerAI *Partner(PlayerAI *self) { return GAME->player[(self->number + 2) % 4]; }
static inline bool IsFront(PlayerAI *player) { return player->pos.z > FRONT_LINE; }
static inline float SideOf(PlayerAI *player, float x) { return Sign(ModelPlace(player->model)->x - x); }

/* The step of the player in the last frame, seen from the own side of the court. */
static inline Vec4 Step(const Vec4 &pos, const Vec4 &old, const Vec4 &dir) { return Multiply(Subtract(pos, old), dir); }
static inline Vec4 StepOf(PlayerAI *self) { return Step(self->pos, self->oldPos, self->dir); }
static inline Vec4 WayOf(PlayerAI *self) { return StepOf(self); }

/* Goes to the wait after the own side has hit the ball. */
static inline void StopRun(PlayerAI *self)
{
    self->walking = 0;
    self->state = AI_AFTER;
    self->swingWait = 0;
}

/* Looks for a new place at once. */
static inline void ThinkAgain(PlayerAI *self)
{
    self->walking = 0;
    self->timer = 1;
    self->state = RULES->IsSingles() ? AI_THINK : AI_THINK_PAIR;
}

/* Where the ball is at a point of its path. */
static inline void GetPlace(const PathPoint *point, Vec4 *place)
{
    if (point)
        *place = point->pos;
}

static inline void Press(AiPad &pad, int shot)
{
    switch (shot) {
    case SHOT_TOP:
        pad.pad.byte8b.st1 = 0;
        break;
    case SHOT_SLICE:
        pad.pad.byte8b.st2 = 0;
        break;
    case SHOT_LOB:
        pad.pad.byte8b.st0 = 0;
        break;
    }
}

/* Counts where the opponent has placed the serves. */
static inline void CountServe(PlayerAI *self, unsigned numServe, int place)
{
    self->numServe[numServe][place]++;
}

extern "C" void FUN_002164f0(PlayerAI *self)
{
    AiPad pad;
    const BallTrack &track = GAME->ball->track;
    Ball *ball = GAME->ball;

    int ballSide;
    if (RULES->IsSingles() && (ballSide = ball->side) >= 0 && self->lastSide != ballSide) {
        self->lastSide = ballSide;
        if (ballSide == (self->side ^ 1)) {
            if (RULES->rally == 1) {
                int numServe = RULES->serveNo - 1;
                ASSERT(0 <= numServe && numServe < BULK_OF(self->numServe), DAT_003979c0, 584);
                CountServe(self, numServe, ServePlace(self));
            } else if (RULES->rally >= 2) {
                if (IsCross(self))
                    self->crossShots++;
                else
                    self->straightShots++;
                if (ball->unk23c == 6)
                    self->unk84c = 0;
                else
                    self->unk84c++;
                if (ball->unk23c == 0 && ball->unk238 == 2)
                    self->unk850 = 0;
                else if (InCourt(self, &self->pos))
                    self->unk850++;
                if (ball->unk238 == 1)
                    self->unk854++;
                else
                    self->unk854 = 0;
                if (ball->unk238 == 0)
                    self->unk858++;
                else
                    self->unk858 = 0;
                if (track.bounces.Size() > 0) {
                    float side = Sign(self->dir.x * track.bounces.At(0).pos.x);
                    self->habit += side * (PERCENT * MaxOdds(DAT_0039793c, BaseParam(self)->learn + OwnParam(self)->learn));
                    self->habit = Clamp(self->habit, DAT_00397940, DAT_00397944);
                }
            }
        }
    }

    ASSERT(self->state < AI_NUM, DAT_003979f8, 677);
    switch (self->state) {
    case AI_START:
        self->pairSide = 0;
        self->timer = 0;
        self->unk7fc = 0;
        self->voice = VOICE_NONE;
        self->unk804 = 0;
        self->judgeRally = 0;
        self->judgeRate = 0.0f;
        self->judgeWait = 0;
        self->unk868 = 0;
        self->walking = 0;
        self->unk86a = 0;
        self->unk86b = 0;
        self->unk86c = 0;
        for (int i = 0; (unsigned)i < SHOT_KINDS; i++) {
            self->unk8a8[i] = 0;
            self->unk8b4[i] = 0;
        }
        self->aim.w = -1.0f;
        self->unk8c0 = 0;
        self->plan = 0;
        self->unk8c8 = 0;
        self->unk8cc = 0;
        self->unk8d0 = 0;
        self->swingWait = 0;
        self->forehand = 1;
        self->nextShot = SHOT_NONE;
        self->shot = SHOT_TOP;
        if (IsNewGame(RULES)) {
            FUN_000114c0(self->numServe, 0, sizeof(self->numServe));
            self->crossShots = 0;
            self->straightShots = 0;
            self->unk84c = 0;
            self->unk850 = 0;
        }
        if (IsNewPoint(RULES)) {
            self->unk820 = 0;
            self->unk824 = 0;
            self->habit = 0.0f;
        }
        if (IsNewServe(RULES)) {
            self->lastSide = -1;
            self->unk84c = self->unk84c / 2;
            self->unk854 = 0;
            self->unk858 = 0;
        }
        if (!ItemsBusy(DAT_003e47a0)) {
            Rules *rules = RULES;
            if (self->side == GAME->player[rules->server]->side) {
                if (rules->IsSingles()) {
                    self->state = AI_AFTER;
                    self->swingWait = 0;
                } else {
                    self->pairSide = 0;
                    self->state = AI_PAIR_SERVE;
                }
            } else if (self->active) {
                Vec4 target = self->pos;
                float spread = CENTIMETRE * Max(DAT_00397948, BaseParam(self)->receiveX + OwnParam(self)->receiveX);
                target.x += RandRange(-spread, spread);
                float depth;
                if (RULES->serveNo == 0)
                    depth = Max(DAT_0039794c, BaseParam(self)->receiveZ1 + OwnParam(self)->receiveZ1);
                else
                    depth = Max(DAT_00397950, BaseParam(self)->receiveZ2 + OwnParam(self)->receiveZ2);
                target.z += CENTIMETRE * depth;
                float step;
                if (RULES->serveNo == 0)
                    step = Max(DAT_00397954, BaseParam(self)->receiveStep1 + OwnParam(self)->receiveStep1);
                else
                    step = Max(DAT_00397958, BaseParam(self)->receiveStep2 + OwnParam(self)->receiveStep2);
                target.z += CENTIMETRE * step * self->unk820;
                MoveTo(self, &target, 0);
                self->state = AI_RECEIVE;
            } else {
                self->pairSide = 0;
                self->state = AI_POSITION;
            }
        }
        break;

    case AI_RECEIVE:
        self->unk868 = 0;
        if ((self->side ^ 1) != ball->side) {
            if (!FUN_000b65e8(self) && RULES->rally == 0 && GAME->ball->state != BALL_SERVE && Rand01() < 1.0f / 150.0f)
                pad.pad.byte8b.st1 = 0;
            if (RULES->IsSingles() && self->active && ball->state == BALL_SERVE && ball->frame == 0
                && Chance(MaxOdds(DAT_0039795c, BaseParam(self)->serveDash + OwnParam(self)->serveDash))) {
                Vec4 way = *ModelPlace(GAME->player[RULES->server]->model) * self->dir - self->pos;
                Vec4Normalize(&way, &way);
                way.w = 0.0f;
                if (way.z > 0.0f) {
                    Vec4 target = self->pos + way * (MaxRef(DAT_00397960, -7.4007998f - self->pos.z) / way.z);
                    target.w = 1.0f;
                    MoveTo(self, &target, 0);
                }
            }
        } else {
            self->unk86a = 0;
            self->unk86b = 0;
            self->unk86c = 0;
            if (ball->frame < 2)
                break;
            if (RULES->rally < 2 && !self->active)
                break;
            if (ball->frame == 1) {
                if (Chance(Max(DAT_00397964, BaseParam(self)->walk + OwnParam(self)->walk))) {
                    self->walking = 0;
                    self->unk868 = 1;
                }
            }
            self->timer = ThinkTime(self, ball->unk238, ball->unk23c, self->pos.z, 0.0f);
            self->state = RULES->IsSingles() ? AI_THINK : AI_THINK_PAIR;
            if (RULES->IsSingles() && WaitsLonger(self))
                self->timer = ThinkTime(self, ball->unk238, ball->unk23c, self->pos.z, 1.0f);
        }
        break;

    case AI_THINK_PAIR:
        ASSERT(RULES->IsDoubles(), DAT_0039790c, 869);
        if (self->side == ball->side) {
            StopRun(self);
            break;
        }
        if (--self->timer > 0)
            break;
        if (RULES->rally >= 2) {
            float rate = PartnerChance(self);
            self->judgeRate = rate;
            if (rate > 0.0f) {
                bool sure = rate >= 1.0f;
                self->judgeWait = !sure;
                self->state = AI_THINK;
            } else {
                self->pairSide = 0;
                self->state = AI_POSITION;
            }
        } else {
            self->judgeRate = 1.0f;
            self->judgeWait = 0;
            self->state = AI_THINK;
        }
        break;

    case AI_THINK: {
        if (self->side == ball->side) {
            StopRun(self);
            break;
        }
        if (--self->timer > 0)
            break;
        Vec4 place(0.0f, 0.0f, 0.0f, 0.0f);
        if (ChoosePlace(self, &place)) {
            MoveTo(self, &place, 1);
            self->state = AI_RUN;
        } else if (RULES->IsDoubles()) {
            self->pairSide = 0;
            self->state = AI_POSITION;
        } else {
            self->walking = 0;
            self->state = AI_GIVE_UP;
            self->voice = VOICE_GIVE_UP;
            DebugPrint(DAT_00397a0c);
        }
        break;
    }

    case AI_RUN:
        if (self->side == ball->side) {
            StopRun(self);
            break;
        }
        if ((self->side ^ 1) == ball->side && ball->dead) {
            ThinkAgain(self);
            break;
        }
        if (RULES->IsDoubles() && self->walking && self->judgeWait > 0 && --self->judgeWait == 0) {
            float old = self->judgeRate;
            float rate = PartnerChance(self);
            self->judgeRate = rate;
            if (old != rate)
                DebugPrint(DAT_00397a18, self->number, rate);
            if (Rand01() < self->judgeRate) {
                self->judgeWait = 1;
                ASSERT(self->judgeWait > 0, DAT_00397a2c, 989);
            } else {
                self->walking = 0;
                self->pairSide = 0;
                self->state = AI_POSITION;
                if (self->judgeRally != RULES->rally && !FUN_000982b0(self)) {
                    PlayerAI *hitter = LastHitter(GAME);
                    if ((self->number + 2) % 4 == hitter->number) {
                        bool call = true;
                        float ballX = ball->pos.x;
                        float ownSide = SideOf(self, ballX);
                        ballX = ball->pos.x;
                        float side = SideOf(hitter, ballX);
                        if (side == ownSide)
                            call = false;
                        PathPoint hit;
                        if (!PredictHit(hitter, &hit, ball, *ModelPlace(hitter->model), 1, 0))
                            call = false;
                        Vec4 from = ball->Pos() * hitter->Dir();
                        Vec4 to = hitter->pos;
                        int forehand = ForehandFor(hitter, ball);
                        int angle = SwingAngle(hitter, &from, &to, 0);
                        if (angle < ANGLE_MIN)
                            call = false;
                        if (CanSwing(hitter, &from, &to, forehand, ball->unk1d4, 0, 10) && !(ANGLE_MAX < angle))
                            call = false;
                        if (from.z >= 0.0f)
                            call = false;
                        if (call) {
                            PlayVoice(self, SOUND_CALL, 1);
                            self->judgeRally = RULES->rally;
                        }
                    }
                }
                break;
            }
        }
        if (IsLost(self)) {
            if (MaxOdds(DAT_00397968, BaseParam(self)->giveUp + OwnParam(self)->giveUp) == 1.0f)
                self->walking = 0;
            self->state = AI_GIVE_UP;
        } else if (StartsSwing(self)) {
            ChooseTarget(self);
            if (RULES->IsSingles())
                self->unk8c0 = 1;
            self->state = AI_SWING;
        }
        break;

    case AI_SWING: {
        if (self->side == ball->side) {
            StopRun(self);
            break;
        }
        if ((self->side ^ 1) == ball->side && ball->dead) {
            ThinkAgain(self);
            break;
        }
        if (IsLost(self)) {
            if (MaxOdds(DAT_0039796c, BaseParam(self)->giveUp + OwnParam(self)->giveUp) == 1.0f)
                self->walking = 0;
            self->state = AI_GIVE_UP;
            break;
        }
        if ((self->side ^ 1) != ball->side)
            break;
        if (RULES->rally == 1 && GAME->ball->unk1d4 <= 0)
            break;
        int forehand = self->forehand;
        Vec4 at = self->pos;
        Vec4 next = at;
        bool hit = false;
        if (IsMoving(0, self->swingKind)) {
            /* where the player stands when the swing meets the ball */
            Vec4 last = self->oldPos;
            for (int i = 0; i < LEAD; i++) {
                Vec4 now = at;
                at = NextPlace(at, last);
                last = now;
            }
            next = at + (self->pos - self->oldPos);
        }
        bool smash = false;
        if (!(unsigned char)HasButton(RULES, 4)) {
            if (SmashPlace()) {
                Vec4 place = *SmashPlace() * self->dir;
                place.y -= 10.0f;
                int angle = SwingAngle(self, &place, &at, self->shot);
                if (!(ANGLE_MAX < angle) && !(angle < ANGLE_MIN) && CanSmash(self, &place, &at, forehand, 0))
                    smash = true;
            }
        }
        if (self->unk8d0 || !smash)
            self->unk8cc = 0;
        int frame = ball->frame + LEAD;
        if (RULES->rally >= 2)
            frame += self->unk8cc;
        frame = MinRef(track.path.Size() - 1, frame);
        PathPoint point = track.path.At(frame);
        Vec4 pos;
        GetPlace(&point, &pos);
        Vec4 from = pos * self->dir;
        if (self->dir.z * ball->pos.z >= 0.0f)
            break;
        if (RULES->lostSide == (self->side ^ 1))
            break;
        float reach = 2.0f * (CENTIMETRE * SwingReach(GetRecord(self), 0, self->racket));
        if (fabsf(from.x - at.x) > reach)
            break;
        int angle = SwingAngle(self, &from, &at, self->shot);
        Vec4 nextPos = track.path.At(MinRef(track.path.Size() - 1, frame + 1)).pos;
        Vec4 nextFrom = nextPos * self->dir;
        int nextAngle = SwingAngle(self, &nextFrom, &next, self->shot);
        if (self->unk8d0) {
            if ((self->unk8d0 > 0 && !(ANGLE_MAX < nextAngle)) || (self->unk8d0 < 0 && angle < ANGLE_MIN))
                hit = true;
            else
                break;
        } else if (self->nextShot != SHOT_NONE) {
            if (InAngle(self, &from, &at, self->nextShot)) {
                if (angle > ANGLE_MAX || angle < ANGLE_MIN)
                    hit = true;
            }
        } else if (smash) {
            if (!(ANGLE_MAX < angle) && !(angle < ANGLE_MIN) && CanSmash(self, &from, &at, forehand, 1))
                hit = true;
        } else if (nextAngle < ANGLE_MIN && self->pos.z - self->oldPos.z >= 0.0f) {
            hit = true;
        } else if (!(ANGLE_MAX < angle) && !(angle < ANGLE_MIN)) {
            if (CanReach(self, &nextFrom, &next, forehand, 0, 1)) {
                float side = Sign(self->dir.x * ball->speed.x);
                float nextSide = Sign(nextFrom.x);
                if (nextSide == side)
                    hit = true;
            } else if (CanSwing(self, &nextFrom, &next, forehand, ball->unk1d4, 0, 10)
                       || CanStretch(self, &nextFrom, &next, forehand, 1, 1)) {
                if (self->unk8c0) {
                    self->unk8c0 = 0;
                    ChooseHabit(self);
                }
                AiPad trial;
                float turn = 0.0f;
                float power = 0.0f;
                Vec4 aim = AimStick(self, &trial, &nextPos, &self->aim, &turn, &power);
                Vec4 error = ShotError(self, nextPos, aim, turn, power, self->shot, 0, nextAngle, forehand, 0,
                                       self->swingKind, 0, 0, 0);
                aim.x += error.x;
                float distance = fabsf(self->aim.x - aim.x * self->dir.x);
                if (self->aim.w <= distance) {
                    bool waits = false;
                    if (self->unk868)
                        waits = true;
                    if (self->swingKind == 0)
                        waits = true;
                    if (!waits || Abs(frame - track.bounces.At(0).frame) > 1)
                        hit = true;
                } else {
                    self->aim.w = distance;
                }
            }
        }
        if (!hit)
            break;

        if (RULES->IsDoubles() && self->smash)
            self->shot = SHOT_TOP;
        if (RULES->IsSingles()) {
            PlayerAI *enemy = GAME->player[self->number ^ 1];
            float enemyX = self->dir.x * ModelPlace(enemy->model)->x;
            if (self->smash) {
                self->shot = SHOT_TOP;
            } else {
                do {
                    if (enemy->pos.z >= -SERVICE_LINE) {
                        float rate = Clamp((enemy->pos.z - -SERVICE_LINE) / (DAT_002cfcb8 - -SERVICE_LINE), DAT_00397970,
                                           DAT_00397974);
                        rate = Lerp(DAT_0039797c, PERCENT * MaxOdds(DAT_00397978, BaseParam(self)->lob + OwnParam(self)->lob),
                                    rate);
                        if (Rand01() < rate) {
                            self->shot = SHOT_LOB;
                            self->aim.z = AimDepth(self, 1.0f);
                            break;
                        }
                    }
                    if (self->shot == SHOT_LOB
                        && Chance(MaxOdds(DAT_00397980, BaseParam(self)->lobAgain + OwnParam(self)->lobAgain))) {
                        self->aim.z = AimDepth(self, 1.0f);
                        break;
                    }
                    if (CanReach(self, &from, &self->pos, forehand, 1, 1)
                        && Chance(MaxOdds(DAT_00397984, BaseParam(self)->slice + OwnParam(self)->slice))) {
                        self->shot = SHOT_SLICE;
                        break;
                    }
                    if (fabsf(enemyX) > 3.1148f
                        && Chance(MaxOdds(DAT_00397988, BaseParam(self)->wide + OwnParam(self)->wide))) {
                        self->aim.x = AimWidth(self, -(float)Sign(enemyX));
                        break;
                    }
                    if (IsLowBall(self, &Vec4(from.y, from.y, from.y, from.y))
                        && Chance(MaxOdds(DAT_0039798c, BaseParam(self)->lowBall + OwnParam(self)->lowBall))) {
                        self->aim.z = AimDepth(self, 1.0f);
                        break;
                    }
                    if (!InCourt(self, &self->pos) && RULES->unkac == 0 && self->shot == SHOT_TOP
                        && Chance(MaxOdds(DAT_00397990, BaseParam(self)->farBall + OwnParam(self)->farBall))) {
                        self->aim.z = AimDepth(self, 0.0f);
                        break;
                    }
                    if (IsMoving(0, self->swingKind) && fabsf(self->aim.x) > 3.6148f
                        && Chance(MaxOdds(DAT_00397994, BaseParam(self)->curve + OwnParam(self)->curve))) {
                        self->shot = SHOT_SLICE;
                        break;
                    }
                    Vec4 way = WayOf(enemy);
                    if (fabsf(enemyX) < 2.1148f && !(way.x == 0.0f && way.y == 0.0f && way.z == 0.0f)
                        && Chance(MaxOdds(DAT_00397998, BaseParam(self)->behind + OwnParam(self)->behind))) {
                        self->aim.x = AimWidth(self, -(float)Sign(way.x * self->dir.x));
                        self->aim.z = AimDepth(self, -(float)Sign(way.z * self->dir.z));
                    }
                } while (0);
            }
        }
        switch (self->plan) {
        case 1:
            switch (self->unk8c8) {
            case 2:
                if (IsVolley(self, &from, &at, forehand))
                    self->shot = SHOT_SLICE;
                else
                    self->shot = SHOT_TOP;
                break;
            case 1:
                self->shot = SHOT_TOP;
                break;
            default:
                ASSERT(false, DAT_00397a44, 1474);
                break;
            }
            break;
        case 2:
            switch (self->unk8c8) {
            case 2:
                self->shot = SHOT_SLICE;
                break;
            case 1:
                self->shot = SHOT_TOP;
                break;
            default:
                ASSERT(false, DAT_00397a44, 1490);
                break;
            }
            break;
        case 3:
            switch (self->unk8c8) {
            case 2:
                self->shot = SHOT_SLICE;
                break;
            case 1:
                self->shot = SHOT_LOB;
                break;
            default:
                ASSERT(false, DAT_00397a44, 1506);
                break;
            }
            break;
        case 4:
            if (Rand01() < 0.5f)
                self->shot = SHOT_TOP;
            else
                self->shot = SHOT_SLICE;
            break;
        case 5:
            if (self->unk8c8 >= 2 || Rand01() < 0.5f)
                self->shot = SHOT_SLICE;
            else
                self->shot = SHOT_TOP;
            break;
        case 6:
            if (self->unk8c8 == 2)
                self->shot = SHOT_SLICE;
            else
                self->shot = SHOT_TOP;
            break;
        case 0:
        default:
            self->plan = 0;
            break;
        }
        self->shot = CheckShot(self, self->shot);

        if (RULES->IsSingles() && self->unk804 && IsMoving(0, self->swingKind) && !IsDiving(self) && !IsStunned(self)
            && (self->model->MotionId() < 130 || self->model->MotionId() >= 136) && self->walking
            && (WayOf(self).x != 0.0f || WayOf(self).z != 0.0f)
            && Rand01() < 0.5f) {
            self->unk804 = 0;
            Vec4 there = self->pos;
            if (IsMoving(0, self->swingKind)) {
                /* where the player stands when the swing meets the ball */
                Vec4 last = self->oldPos;
                for (int i = 0; i < LEAD; i++) {
                    Vec4 now = there;
                    there = NextPlace(there, last);
                    last = now;
                }
            }
            PathPoint point = track.path.At(ball->frame + LEAD);
            Vec4 pos;
            GetPlace(&point, &pos);
            Vec4 from = pos * self->dir;
            int angle = SwingAngle(self, &from, &there, self->shot);
            int side = ForehandFor(self, ball);
            if (angle > ANGLE_MAX || angle < ANGLE_MIN
                || !CanSwing(self, &from, &there, side, ball->unk1d4, self->shot, 10)) {
                self->walking = 0;
                self->state = AI_GIVE_UP;
                self->voice = Rand01() < 0.5f ? VOICE_MISS : VOICE_MISS2;
                break;
            }
        }
        Press(pad, self->shot);
        self->state = AI_AFTER;
        self->swingWait = LEAD;
        if (self->shot == SHOT_SLICE) {
            int frame = ball->frame + LEAD;
            frame += self->unk8cc;
            frame = MinRef(track.path.Size() - 1, frame);
            PathPoint point = track.path.At(frame);
            Vec4 place;
            GetPlace(&point, &place);
            float turn = 0.0f;
            float power = 0.0f;
            AimStick(self, &pad, &place, &self->aim, &turn, &power);
        }
        break;
    }

    case AI_AFTER:
        if (self->swinging && self->swingWait > 0 && --self->swingWait == 0) {
            self->walking = 0;
            int frame = ball->frame;
            frame += self->unk8cc;
            frame = MinRef(track.path.Size() - 1, frame);
            PathPoint point = track.path.At(frame);
            Vec4 place;
            GetPlace(&point, &place);
            float turn = 0.0f;
            float power = 0.0f;
            AimStick(self, &pad, &place, &self->aim, &turn, &power);
            if (self->plan > 0 && self->unk8c8 > 0 && --self->unk8c8 == 0)
                self->plan = 0;
        }
        Rules *rules = RULES;
        if (rules->rally <= 0)
            break;
        if (!self->swinging || (self->swinging && (int)self->model->MotionFrame() > DAT_002cfcb4)) {
            if ((self->side ^ 1) == ball->side) {
                ThinkAgain(self);
                break;
            }
            if (rules->IsSingles()) {
                if (InCourt(self, &self->pos))
                    self->timer = (int)Max(DAT_0039799c, BaseParam(self)->inWait + OwnParam(self)->inWait);
                else
                    self->timer = (int)Max(DAT_003979a0, BaseParam(self)->outWait + OwnParam(self)->outWait);
            } else {
                if (InCourt(self, &self->pos))
                    self->timer = (int)Max(DAT_003979a4, PairOdds(self)->inWait + OwnParam(self)->pairInWait);
                else
                    self->timer = (int)Max(DAT_003979a8, PairOdds(self)->outWait + OwnParam(self)->pairOutWait);
            }
            self->state = AI_AFTER_WAIT;
        }
        break;

    case AI_AFTER_WAIT:
        if ((self->side ^ 1) == ball->side) {
            self->state = AI_RECEIVE;
            break;
        }
        if (self->swinging)
            break;
        if (100.0f * Rand01() >= self->timer)
            break;
        if (RULES->IsSingles()) {
            Vec4 target;
            target = WaitPlace(self);
            if (StaysBack(self)) {
                target.z = -BASE_LINE + Rand01();
                self->unk7fc = 0;
            }
            MoveTo(self, &target, 0);
            if (self->unk7fc) {
                float time = fabsf(DAT_002cfcb8 - self->pos.z);
                time /= CENTIMETRE * RunSpeed(GetRecord(self), self->racket);
                self->approach = Vec4(0.0f, 0.0f, self->pos.z - DAT_002cfcb8, 0.0f);
                Vec4Scale(&self->approach, &self->approach, 1.0f / time);
                self->approach.w = time;
            }
            self->state = AI_RECEIVE;
        } else {
            self->pairSide = 0;
            self->state = AI_POSITION;
        }
        break;

    case AI_POSITION: {
        PlayerAI *partner = Partner(self);
        if (RULES->rally >= 2) {
            Vec4 target = PairPlace(self);
            bool move = false;
            switch (self->pairSide) {
            case 0:
                move = true;
                self->pairSide++;
                break;
            case 1:
                if (fabsf(partner->pos.x) > DOUBLES_HALF_WIDTH) {
                    move = true;
                    self->pairSide++;
                }
                break;
            case 2:
                if (fabsf(partner->pos.x) < DOUBLES_HALF_WIDTH) {
                    move = true;
                    self->pairSide--;
                }
                break;
            }
            if (self->target.x * target.x < 0.0f || (self->target.z - FRONT_LINE) * (target.z - FRONT_LINE) < 0.0f)
                move = true;
            if (move) {
                if (fabsf(partner->pos.x) > DOUBLES_HALF_WIDTH) {
                    target.x = Lerp(target.x, DAT_003979ac, DAT_003979b0);
                    target.z = self->pos.z > partner->pos.z ? FRONT_LINE : -BASE_LINE;
                    target.z += RandRange(-1.0f, 1.0f) * PlaceSpread(self);
                }
                MoveTo(self, &target, 0);
            }
        }
        if ((self->side ^ 1) == ball->side) {
            if (ball->dead && RULES->rally >= 2) {
                ThinkAgain(self);
                break;
            }
            if (IsHitting(partner) && (int)partner->model->MotionFrame() > DAT_002cfcb4 && RULES->rally >= 2) {
                ThinkAgain(self);
                break;
            }
            if (RULES->rally < 2 && (!self->active || RULES->unk5c))
                break;
            bool hit = false;
            bool slice = false;
            int shot = SHOT_NONE;
            int frame = ball->frame + LEAD;
            frame = MinRef(track.path.Size() - 1, frame);
            PathPoint point;
            point = track.path.At(frame);
            Vec4 from = point.pos * self->dir;
            int forehand = ForehandFor(self, ball);
            if (partner->pos.z < self->pos.z && InCourt(self, &self->pos)) {
                if (Chance(Max(DAT_003979b4, PairOdds(self)->slice + OwnParam(self)->pairSlice))
                    && InAngle(self, &from, &self->pos, 0)) {
                    float side = Sign(self->pos.x - partner->pos.x);
                    float ballSide = Sign(from.x - self->pos.x);
                    if (ballSide == side && CanReach(self, &from, &self->pos, forehand, 0, 1)) {
                        Vec4 offset = HitOffset(self, &from, &self->pos, forehand);
                        if (offset.x <= 0.5f + CENTIMETRE * SwingReach(GetRecord(self), self->swingLevel, self->racket))
                            slice = hit = true;
                    }
                }
                if (Chance(Max(DAT_003979b8, BaseParam(self)->pairHelp + OwnParam(self)->pairHelp))) {
                    PathPoint own;
                    if (!PredictHit(partner, &own, ball, partner->pos * partner->Dir(), 1, 0)) {
                        static const int shots[SHOT_KINDS] = { SHOT_SLICE, SHOT_LOB, SHOT_TOP };
                        int kind = shots[(int)(3.0f * Rand01())];
                        if (InAngle(self, &from, &self->pos, kind)
                            && CanSwing(self, &from, &self->pos, forehand, ball->unk1d4, kind, 10)) {
                            shot = kind;
                            hit = true;
                            slice = false;
                        }
                    }
                }
            }
            if (!hit && InAngle(self, &from, &self->pos, 0)
                && CanSwing(self, &from, &self->pos, forehand, ball->unk1d4, 0, 10)
                && !CanReach(self, &from, &self->pos, forehand, 1, 1)) {
                hit = true;
                slice = false;
            }
            if (hit) {
                ChooseTarget(self);
                if (shot != SHOT_NONE) {
                    self->nextShot = shot;
                    self->shot = shot;
                } else if (slice) {
                    self->shot = SHOT_SLICE;
                }
                self->state = AI_SWING;
            }
        } else if (self->side == ball->side) {
            PlayerAI *enemy2;
            PlayerAI *enemy1;
            enemy1 = GAME->player[self->side ^ 1];
            enemy2 = GAME->player[(self->side ^ 1) + 2];
            Vec4 target = self->pos;
            bool ownFront = IsFront(self);
            if (ownFront != IsFront(partner)) {
                if (ownFront) {
                    target = self->pos;
                    target.z = NET_PLACE;
                    self->unk86c = 1;
                    self->state = AI_PAIR_SERVE;
                } else {
                    bool front = IsFront(enemy2);
                    if (IsFront(enemy1) && front) {
                        target = self->pos;
                        target.z = MIDDLE_PLACE;
                        self->unk86b = 1;
                    } else {
                        target = PairPlace(self);
                    }
                    target.x = SIDE_PLACE * (partner->pos.x > 0.0f ? -1.0f : 1.0f);
                    self->state = AI_RECEIVE;
                }
            } else {
                target = PairPlace(self);
                self->state = AI_RECEIVE;
            }
            if (self->pos.z > BACK_LINE) {
                PlayerAI *facing = enemy1;
                if (partner->pos.x < self->pos.x) {
                    if (enemy1->pos.x > enemy2->pos.x) {
                        facing = enemy2;
                        enemy2 = enemy1;
                    }
                } else {
                    if (enemy2->pos.x > enemy1->pos.x) {
                        facing = enemy2;
                        enemy2 = enemy1;
                    }
                }
                if (facing->pos.z < enemy2->pos.z)
                    target.z = NET_PLACE;
                else
                    target.z = MIDDLE_PLACE;
            }
            if (StaysBack(self))
                target.z = -BASE_LINE + Rand01();
            MoveTo(self, &target, 0);
        }
        break;
    }

    case AI_PAIR_SERVE: {
        if ((self->side ^ 1) == ball->side) {
            self->state = AI_RECEIVE;
            break;
        }
        self->unk86b = 0;
        self->unk86c = 0;
        PlayerAI *facing;
        PlayerAI *other;
        PlayerAI *enemy1 = GAME->player[self->side ^ 1];
        PlayerAI *enemy2 = GAME->player[(self->side ^ 1) + 2];
        facing = enemy1;
        other = enemy2;
        PlayerAI *front = enemy1->pos.z > enemy2->pos.z ? enemy1 : enemy2;
        float line = MaxRef(DAT_003979bc, front->pos.z - 2.0f);
        if (front->dir.z * ball->pos.z < line) {
            if (self->dir.z * ball->pos.z > SERVICE_LINE) {
                self->unk86b = 1;
                self->state = AI_RECEIVE;
                if (StaysBack(self)) {
                    self->target.z = -BASE_LINE + Rand01();
                    MoveTo(self, &self->target, 0);
                }
            } else {
                PlayerAI *partner = Partner(self);
                const Vec4 *partnerPlace = ModelPlace(partner->model);
                const Vec4 *ownPlace = ModelPlace(self->model);
                const Vec4 *place2 = ModelPlace(enemy2->model);
                const Vec4 *place1 = ModelPlace(enemy1->model);
                if ((place1->x - place2->x) * (ownPlace->x - partnerPlace->x) < 0.0f) {
                    facing = enemy2;
                    other = enemy1;
                }
                bool otherFront = IsFront(other);
                if (IsFront(facing) || !otherFront)
                    self->unk86b = 1;
                else
                    self->unk86c = 1;
            }
        }
        break;
    }

    case AI_GIVE_UP:
        if (self->side == ball->side)
            StopRun(self);
        break;
    }
    SteerPad(self, &pad);
    ApplyPad(self, &pad);
}
