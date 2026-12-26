/* HSTMATCH module=hstp_trans_main.prx start=0x000a4108 end=0x000a539c symbol=FUN_000a4108 lang=c++ rodata=0x002cfea0 */
/* Reconstruction by an AI agent: port of player_move_000a1a78.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Moves a player for one step: reads the direction from the stick or the buttons, starts, keeps up or stops the run, turns
   the player to the ball and chooses the two motions the model blends. */
#pragma inline_depth(8)
#include "hst/step_input.h"

#define PI 3.1415927f
#define MOTION_NONE (-1)
#define MOTION_UNSET 32767          /* no motion chosen yet */
#define DIRECTION_COUNT 4
#define STICK_STEPS 10              /* steps without a direction before a start is given up */
#define START_STEPS 3
#define IDLE_CHANCE 0.0055555557f   /* once in 180 steps */
#define ASSERT(ok, text, line)                                    \
    if (!(ok)) {                                                  \
        FUN_00097e3c(DAT_0037a6cc, text, DAT_0037a704, line);     \
        for (;;) {}                                               \
    }

/* What the feet of a player do; what sets the last two apart from a run is not known. */
enum { MOVE_STAND, MOVE_START, MOVE_RUN, MOVE_3, MOVE_4 };

/* Motions by their number; the names of the others are not known. */
enum { MOTION_FALL_FIRST = 55, MOTION_FALL_LAST = 67 };

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
} __attribute__((aligned(16)));

struct Mat4 { Vec4 r0, r1, r2, r3; };

/* One of the two motions a model blends. */
struct TrackMotion {
    int motion;             /* 0x00 */
    char pad04[0x14 - 4];
    float last;             /* 0x14 frame one step before */
    float frame;            /* 0x18 */
    char pad1c[0x34 - 0x1c];
};

struct Track {
    char pad000[0xf0];
    TrackMotion motions[2]; /* 0x0f0 */
};

struct Model {
    char pad00[0x58];
    Track *track;           /* 0x58 */
    int Motion(int i) const { return track ? track->motions[i].motion : MOTION_NONE; }
    float Last(int i) const { return track ? track->motions[i].last : 0.0f; }
    float Frame(int i) const { return track ? track->motions[i].frame : 0.0f; }
};

struct Random {
    unsigned seed;
    unsigned Next() { seed = seed * 0x343fd + 0x269ec3; return seed >> 16 & 0x7fff; }
    float Unit() { return (1.0f / 32768.0f) * (float)Next(); }
};

struct Player {
    char pad000[0x144];
    int team;               /* 0x144 */
    char pad148[4];
    bool automatic;         /* 0x14c */
    char pad14d[3];
    int hand;               /* 0x150 */
    void *mod;              /* 0x154 */
    char pad158[0x168 - 0x158];
    Random random;          /* 0x168 */
    char pad16c[0x418 - 0x16c];
    bool unk418;            /* 0x418 */
    bool swinging;          /* 0x419 */
    char pad41a[0x424 - 0x41a];
    int framesLeft;         /* 0x424 */
    char pad428[0x440 - 0x428];
    int tired;              /* 0x440 */
    int move;               /* 0x444 one of MOVE_... */
    int moveSteps;          /* 0x448 */
    int tiredSteps;         /* 0x44c */
    float angle;            /* 0x450 */
    float turn;             /* 0x454 */
    int waitSteps;          /* 0x458 */
    char pad45c[0x462 - 0x45c];
    bool waving;            /* 0x462 */
    char pad463[0x4e8 - 0x463];
    int strokeStrength;     /* 0x4e8 */
    int unk4ec;             /* 0x4ec */
    int unk4f0;             /* 0x4f0 */
    char pad4f4[0x550 - 0x4f4];
    Mat4 place;             /* 0x550 the last row is the position */
    Vec4 last;              /* 0x590 position one step before */
    Vec4 side;              /* 0x5a0 */
    char pad5b0[0x5bc - 0x5b0];
    Model *model;           /* 0x5bc */
    char pad5c0[0x800 - 0x5c0];
    int fixedMotion;        /* 0x800 */
    void SetAxes(const Mat4 &m) { place.r0 = m.r0; place.r1 = m.r1; place.r2 = m.r2; }
};

struct Ball {
    char pad000[0x10];
    Vec4 pos;               /* 0x010 */
    char pad020[0x22c - 0x20];
    int state;              /* 0x22c */
    int team;               /* 0x230 */
    Vec4 Pos() const { return pos; }
};

struct Game {
    char pad00[0x88];
    Ball *ball;             /* 0x88 */
};

struct CharaInfo {
    char pad00[0x1c];
    unsigned char kind;     /* 0x1c */
};

struct Settings {
    char pad0000[0x1364];
    int chara;              /* 0x1364 */
};

struct Net;

extern "C" {
extern const char DAT_0037a6cc[];       /* format of the assertion message */
extern const char DAT_0037a704[];       /* "Player.cpp" */
extern const char DAT_0037a8b8[];       /* "false" */
extern const char DAT_0037a9e4[];       /* "pParam != 0" */
void FUN_00097e3c(const char *, ...);
extern Game *DAT_003e19f0;
extern Settings *DAT_003e95e0;
extern void *DAT_003f3b1c;
extern const Mat4 DAT_002cc260;         /* the axes of the world */
extern const int DAT_0037ab5c;
extern const int DAT_0037ab60;
extern const int DAT_0037ab64[2];       /* motions of a player who waits */
extern const float DAT_0037ab6c;
extern const float DAT_0037ab70;
extern const float DAT_0037ab74;
extern float DAT_003e1aa0[];            /* the net, its height at +0x0c */
extern float DAT_003e1aac;
extern float DAT_003ea4e4;
extern int DAT_003ea5c4;
extern int DAT_003ea5c8;
extern const char DAT_0037aa74[];       /* "pc_locator" */
bool FUN_000b65a8(Player *);
bool FUN_000b65e8(Player *);
bool FUN_00095a24(Model *, int);
void FUN_00095448(Model *, float);
void FUN_000954d4(Model *, float);
void FUN_00095578(Model *);
void FUN_000956c4(Model *, int, float);
void FUN_00095b04(Model *, int);
void FUN_000b52a4(Player *, int, bool, float);
void FUN_000b53d0(Player *, int, bool, float, int, bool, float, bool, int, int, float);
void FUN_000b5230(Player *);
bool FUN_000a539c(Player *, float, float, float *);
float FUN_000a53f8(Player *);
void FUN_000a54fc(Player *, float, float);
bool FUN_000a5784(int, int);
Vec4 FUN_000a5680(Vec4, Vec4);
Mat4 FUN_000a57c0(Player *, bool, float);
Vec4 FUN_000a5bcc(Player *, Vec4, Vec4);
bool FUN_000a6868(Player *, bool);
float FUN_000a9cb0(Player *, const Vec4 *, const Vec4 *, int);
bool FUN_000a9f70(Player *, Ball *);
bool FUN_000ac7f4(Player *, const Vec4 *, const Vec4 *, bool, int);
void *FUN_000b6e80(Player *);
int FUN_00170ab4(void *, void *);
CharaInfo *FUN_00290230(void *, int);
Mat4 FUN_0004d64c(const Mat4 &, float);
Mat4 FUN_00056008(Track *, const char *);
float FUN_0000c9dc(float, float);
void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
float FUN_00022500(const Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
float sqrtf(float);
}

inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_0002245c(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022478(&r, &a, &b); return r; }
inline float Length(const Vec4 &v) { return FUN_00022e6c(FUN_00022500(&v, &v)); }
inline float FlatLength(const Vec4 &v) { return sqrtf(v.x * v.x + v.z * v.z); }
inline int Clamp(int v, const int &lo, const int &hi) { return v < lo ? lo : (v > hi ? hi : v); }
inline float Clamp(float v, const float &lo, const float &hi) { return v < lo ? lo : (v > hi ? hi : v); }

/* True for a tired player who still runs. */
static inline bool IsTired(const Player *self) { return self->tired >= 1 && self->move != MOVE_3; }

extern "C" void FUN_000a4108(Player *self, const StepInput *input)
{
    Vec4 before = self->last;
    self->last = self->place.r3;
    if (FUN_000b65a8(self)) {
        bool lying = true;
        int motion = self->model->Motion(0);
        float frame = self->model->Last(0);
        bool over = FUN_00095a24(self->model, 0);
        switch (motion) {
        case 62:
        case 63:
        case 64:
        case 65:
        case 66:
        case 67:
            if (over)
                lying = false;
            break;
        case 55:
            if (over) {
                FUN_000b52a4(self, 56, false, 0.0f);
                FUN_00095448(self->model, 2.0f);
                FUN_00095578(self->model);
            }
            break;
        case 56:
            if (over)
                lying = false;
            break;
        case 57:
            if (frame <= 18.0f) {
                self->move = MOVE_3;
                FUN_000a54fc(self, self->angle, FUN_000a53f8(self));
            }
            if (over)
                lying = false;
            break;
        }
        if (lying)
            return;
        FUN_000b5230(self);
    }
    if (self->swinging || self->unk418) {
        if (FUN_000a5784(self->strokeStrength, self->move)) {
            self->place.r3 = FUN_000a5680(self->place.r3, before);
            self->place.r3 = FUN_000a5bcc(self, self->place.r3, self->last);
        }
        return;
    }

    float angle = 0.0f;
    int motion = MOTION_UNSET;
    int next = MOTION_UNSET;
    bool keep = false;
    bool keepNext = false;
    bool moving = false;
    if (self->waitSteps > 0)
        self->waitSteps--;
    if (FUN_000a6868(self, true) && self->waitSteps <= 0) {
        moving = FUN_000a539c(self, input->values.unk60.v[0], input->values.unk60.v[2], &angle);
        if (!moving) {
            float x = 0.0f;
            if (input->values.buttons.bytes[1].st3 >= 0)
                x = -1.0f;
            if (input->values.buttons.bytes[1].st1 >= 0)
                x = 1.0f;
            float z = 0.0f;
            if (input->values.buttons.bytes[1].st0 >= 0)
                z = 1.0f;
            if (input->values.buttons.bytes[1].st2 >= 0)
                z = -1.0f;
            moving = FUN_000a539c(self, x, z, &angle);
        }
    }
    self->moveSteps++;
    if (!moving) {
        angle = self->angle;
        self->turn = 0.0f;
        if (self->move != MOVE_START || self->moveSteps >= STICK_STEPS) {
            self->move = MOVE_STAND;
            self->moveSteps = 0;
        }
    } else {
        if (self->move == MOVE_STAND)
            self->turn = 0.0f;
        else
            self->turn = angle - self->angle;
        self->angle = angle;
        switch (self->move) {
        case MOVE_STAND:
            self->move = MOVE_START;
            self->moveSteps = 0;
        case MOVE_START:
            if (self->moveSteps >= START_STEPS)
                self->move = MOVE_RUN;
            break;
        case MOVE_RUN:
            if (self->moveSteps >= FUN_00170ab4(FUN_000b6e80(self), self->mod)) {
                self->move = MOVE_3;
                self->moveSteps = 0;
            }
            break;
        case MOVE_3:
            if ((float)self->moveSteps >= DAT_003ea4e4) {
                self->move = MOVE_4;
                self->moveSteps = 0;
            }
            break;
        case MOVE_4:
            break;
        default:
            ASSERT(false, DAT_0037a8b8, 6061)
        }
    }
    if (self->framesLeft <= 0)
        self->SetAxes(DAT_002cc260);
    switch (self->move) {
    case MOVE_STAND:
    case MOVE_START:
    case MOVE_RUN:
        self->tiredSteps = 0;
        break;
    case MOVE_3:
    case MOVE_4:
        self->tiredSteps++;
        break;
    default:
        ASSERT(false, DAT_0037a8b8, 6085)
    }
    if (self->move != MOVE_STAND) {
        switch (self->move) {
        case MOVE_START:
            next = 44;
            keepNext = false;
            break;
        case MOVE_RUN:
            next = 48;
            keepNext = true;
            break;
        case MOVE_3:
            keep = true;
            motion = 52;
            next = 53;
            keepNext = keep;
            break;
        case MOVE_4:
            keep = true;
            motion = 54;
            next = 53;
            keepNext = keep;
            break;
        default:
            ASSERT(false, DAT_0037a8b8, 6158)
        }
        if (self->move == MOVE_START || self->move == MOVE_RUN) {
            static const int directions[DIRECTION_COUNT] = {3, 2, 0, 1};
            int way = Clamp((int)(FUN_0000c9dc(PI / 4.0f + (PI + angle), 2.0f * PI) / (PI / 2.0f)), DAT_0037ab5c, DAT_0037ab60);
            if (self->hand == 1) {
                if (way == 1)
                    way = 3;
                else if (way == 3)
                    way = 1;
            }
            next += directions[way];
        }
        FUN_000a54fc(self, angle, FUN_000a53f8(self));
        if (FUN_000b65a8(self))
            return;
    }
    if (self->framesLeft <= 0 || self->move != MOVE_STAND) {
        self->framesLeft = 0;
        int now = self->model->Motion(0);
        Ball *ball = DAT_003e19f0->ball;
        bool front = FUN_000a9f70(self, ball);
        bool tired = false;
        if (IsTired(self) && self->move == MOVE_4)
            tired = true;
        if (self->automatic && self->fixedMotion >= 0) {
            if (self->fixedMotion == 17 && tired)
                self->fixedMotion = 18;
            if (!(self->fixedMotion != 19 && self->fixedMotion != 20)) {
                Mat4 turned = FUN_0004d64c(DAT_002cc260, self->angle);
                self->SetAxes(turned);
            }
            motion = self->fixedMotion;
            next = MOTION_NONE;
            keep = false;
            keepNext = false;
        } else if (!FUN_000a6868(self, false)) {
            if (self->unk4f0 > 0)
                self->unk4f0--;
            if (self->unk4f0 <= 0) {
                bool mine = (self->team ^ 1) == ball->team;
                if (tired) {
                    if (mine) {
                        if (front) {
                            motion = 13;
                            next = 14;
                        } else {
                            motion = 15;
                            next = 16;
                        }
                    } else {
                        motion = 18;
                        next = MOTION_NONE;
                    }
                } else if (mine) {
                    if (front) {
                        motion = 9;
                        next = 10;
                    } else {
                        motion = 11;
                        next = 12;
                    }
                } else {
                    motion = 17;
                    next = MOTION_NONE;
                }
                keep = false;
                keepNext = false;
            }
        }

        int idle, idleNext;
        if (tired) {
            idle = 2;
            idleNext = 3;
        } else {
            idle = 0;
            idleNext = 1;
        }
        bool idleKeep = true;
        bool idleKeepNext = true;
        if (self->waving) {
            idle = 4;
            idleKeep = false;
        } else if (self->move == MOVE_STAND && self->unk4ec <= 0 && ball->state != 3 && ball->state != 4) {
            if (FUN_000b65e8(self)) {
                idle = now;
                idleNext = self->model->Motion(1);
                idleKeep = false;
                idleKeepNext = true;
            } else if (self->random.Unit() < IDLE_CHANCE) {
                CharaInfo *pParam = FUN_00290230(DAT_003f3b1c, DAT_003e95e0->chara);
                ASSERT(pParam != 0, DAT_0037a9e4, 6327)
                if (pParam->kind == 1 && self->random.Unit() < 0.7f)
                    idle = 7;
                else
                    idle = DAT_0037ab64[(int)(2.0f * self->random.Unit())];
                idleNext = 8;
                idleKeep = false;
                idleKeepNext = true;
            }
        }
        if ((self->team ^ 1) == ball->team && FUN_000a6868(self, true)) {
            Vec4 to = ball->Pos() * self->side;
            float off = FUN_000a9cb0(self, &to, &self->place.r3, 0);
            if (self->move == MOVE_STAND)
                self->place = FUN_000a57c0(self, front, off);
            bool reached = false;
            int steps = (int)off;
            if (DAT_003ea5c4 >= steps && steps >= DAT_003ea5c8) {
                const float *net = DAT_003e1aac > 0.0f ? DAT_003e1aa0 : 0;
                if (net && FUN_000ac7f4(self, &to, &self->place.r3, front, 0))
                    reached = true;
            }
            if (reached) {
                if ((now == 27 && FUN_00095a24(self->model, 0)) || now == 40) {
                    idle = 40;
                    idleNext = 41;
                    idleKeep = true;
                    idleKeepNext = true;
                } else {
                    idleNext = 41;
                    idle = 27;
                    idleKeep = false;
                    idleKeepNext = true;
                }
            } else if (self->move == MOVE_START) {
                motion = MOTION_UNSET;
                if (front) {
                    idle = tired ? 38 : 36;
                    idleKeep = true;
                } else {
                    idle = tired ? 39 : 37;
                    idleKeep = true;
                }
            } else {
                motion = MOTION_UNSET;
                if (front) {
                    if ((now == 21 && FUN_00095a24(self->model, 0)) || (now == 23 && FUN_00095a24(self->model, 0)) ||
                        now == 28 || now == 32 || now == 36 || now == 38) {
                        if (tired) {
                            idle = 32;
                            idleNext = 34;
                        } else {
                            idle = 28;
                            idleNext = 30;
                        }
                        idleKeep = true;
                        idleKeepNext = true;
                    } else {
                        idle = tired ? 23 : 21;
                        idleNext = 25;
                        idleKeep = false;
                        idleKeepNext = false;
                    }
                } else {
                    if ((now == 22 && FUN_00095a24(self->model, 0)) || (now == 24 && FUN_00095a24(self->model, 0)) ||
                        now == 29 || now == 33 || now == 37 || now == 39) {
                        if (tired) {
                            idle = 33;
                            idleNext = 35;
                        } else {
                            idle = 29;
                            idleNext = 31;
                        }
                        idleKeep = true;
                        idleKeepNext = true;
                    } else {
                        idle = tired ? 24 : 22;
                        idleNext = 26;
                        idleKeep = false;
                        idleKeepNext = false;
                    }
                }
            }
            if (self->waving) {
                idle = front ? 42 : 43;
                idleKeep = false;
            }
        }
        if (motion == MOTION_UNSET) {
            motion = idle;
            keep = idleKeep;
        }
        if (next == MOTION_UNSET) {
            next = idleNext;
            keepNext = idleKeepNext;
        }
    }

    if (motion != self->fixedMotion || motion != self->model->Motion(0))
        FUN_000b53d0(self, motion, keep, -1.0f, next, keepNext, -1.0f, true, 0, 0, 0.0f);
    if (self->waving && FUN_00095a24(self->model, 0))
        self->waving = false;
    bool stride = false;
    if (next == 53) {
        if (next == 53)
            stride = true;
        if (motion == 52 || motion == 54)
            FUN_000954d4(self->model, self->model->Frame(1));
    }
    if (stride) {
        float way = FlatLength(self->place.r3 - self->last);
        float size = 100.0f * Length(FUN_00056008(self->model->track, DAT_0037aa74).r0);
        float rate = way / size;
        rate *= DAT_0037ab6c;
        FUN_000956c4(self->model, 1, Clamp(rate, DAT_0037ab70, DAT_0037ab74));
        FUN_00095b04(self->model, 1);
    }
}
