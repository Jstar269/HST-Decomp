/* HSTMATCH module=hstp_trans_main.prx start=0x000cc718 end=0x000ce044 symbol=FUN_000cc718 lang=c++ */
/* Reconstruction by an AI agent: port of effect_scene_update_000c8b78.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* One step of the effect scene: keeps the shot effects at the ball, runs the charge effect and the per-player effects,
   and sends the ground marks for the frames of a motion on which a foot or a hand touches the court. */
#define MARK_VEC_ADD FUN_00022440
#define MARK_VEC_SUB FUN_0002245c
#define MARK_VEC_SCALE FUN_000224c0
#define MARK_VEC_NORMAL FUN_00022540
#include "hst/bounce_mark.h"

enum { PLAYER_COUNT = 4, SHOT_EFFECT_COUNT = 10, NO_SLOT = -1, NO_PLAYER = -1, NO_MOTION = -1 };
enum { MOTION_CHARGE_A = 224, MOTION_CHARGE_B = 225, CHARGE_SOUND = 81 };
enum { SEX_MALE = 1 };
#define MARK_RANGE 3500.0f

/* One animation track of a character's motion (0x34 bytes). */
struct MotionTrack {
    int id;
    char pad04[0x10 - 4];
    float speed;                /* 0x10 */
    float frame;                /* 0x14 */
    char pad18[0x34 - 0x18];
};
struct Motion {
    char pad00[0xf0];
    MotionTrack track[2];       /* 0xf0 */
};
struct CharaModel {
    char pad00[0x58];
    Motion *motion;             /* 0x58 */
};
struct CharaRecord { short chara; char pad02[0x24 - 2]; unsigned char sex; };
struct Player {
    char pad000[0x154];
    CharaRecord *record;        /* 0x154 */
    char pad158[0x4d9 - 0x158];
    unsigned char sliding;      /* 0x4d9 */
    unsigned char unk4da;       /* 0x4da */
    char pad4db[0x4e4 - 0x4db];
    int swing;                  /* 0x4e4 */
    char pad4e8[0x580 - 0x4e8];
    MarkVec4 pos;               /* 0x580 */
    MarkVec4 last_pos;          /* 0x590 */
    MarkVec4 pos_scale;         /* 0x5a0 */
    char pad5b0[0x5bc - 0x5b0];
    CharaModel *model;          /* 0x5bc */
    MarkVec4 Speed() const;
};
struct Ball {
    int unk00;
    int kind;                   /* 0x004 */
    char pad008[0x10 - 8];
    MarkVec4 pos;               /* 0x010 */
    MarkVec4 speed;             /* 0x020 */
    char pad030[0x1d4 - 0x30];
    int bounces;                /* 0x1d4 */
    char pad1d8[0x284 - 0x1d8];
    unsigned char in_play;      /* 0x284 */
    MarkVec4 GetPos() const { return pos; }
    MarkVec4 GetSpeed() const { return speed; }
};
struct Camera { char pad00[0x44]; int id; };
struct Game {
    char pad00[0x70];
    Player *players[6];         /* 0x70 */
    Ball *ball;                 /* 0x88 */
    int unk8c;
    Camera *camera;             /* 0x90 */
    Player *GetPlayer(int i) const { return players[i]; }
    int CameraId() const { return camera->id; }
};
/* The bones of one player at which effects appear. */
struct EffectBones {
    int racket;                 /* 0x00 */
    int unk04;
    int left_foot;              /* 0x08 */
    int right_foot;             /* 0x0c */
    int body;                   /* 0x10 */
    int hand;                   /* 0x14 */
    int unk18[3];
};
struct OwnedEffect { virtual ~OwnedEffect(); };
struct EffectScene {
    char pad000[0x60];
    MarkVec4 ball_pos;          /* 0x060 */
    int unk70;
    OwnedEffect *unk74, *unk78;
    char pad07c[0xc4 - 0x7c];
    EffectBones bones[PLAYER_COUNT];        /* 0x0c4 */
    int slide_frames[PLAYER_COUNT];         /* 0x154 */
    char pad164[0x18c - 0x164];
    B_00056b98 *shot_effects[SHOT_EFFECT_COUNT];    /* 0x18c */
    char pad1b4[0x1c0 - 0x1b4];
    B_00056b98 *charge;         /* 0x1c0 */
    unsigned char charging;     /* 0x1c4 */
    int charge_player;          /* 0x1c8 */
    int charge_sound;           /* 0x1cc */
    B_00056b98 *player_effects; /* 0x1d0 one for each player */
    unsigned char *player_effect_on;        /* 0x1d4 */
    char pad1d8[0x2f0 - 0x1d8];
    float height;               /* 0x2f0 */
    unsigned char hidden;       /* 0x2f4 */
    B_00056b98 *PlayerEffect(unsigned player) const { return &player_effects[player]; }
};
struct SoundTable;

extern "C" {
extern Game *DAT_003e19f0;
extern SoundTable DAT_003eaad8;
extern float DAT_00378884;
extern MarkMat4 DAT_002cc260;
void FUN_00022478(MarkVec4 *, const MarkVec4 *, const MarkVec4 *);
MarkMat4 FUN_0001d5e4(const MarkVec4 &dir);
void FUN_00055b64(B_00056b98 *, const MarkMat4 *);
unsigned char FUN_000587ac(B_00056b98 *, int, int, float);
void FUN_00059ac0(B_00056b98 *, unsigned char, int);
void FUN_00059ba8(B_00056b98 *, int, float);
void FUN_00059c1c(B_00056b98 *, int, float);
void FUN_00059ca4(B_00056b98 *, int);
void FUN_00059d68(B_00056b98 *, int);
void FUN_00059e58(B_00056b98 *);
void FUN_0005fec8(B_00056b98 *);
void FUN_0005ff00(B_00056b98 *, float);
void FUN_00055be8(B_00056b98 *, const MarkVec4 *);
MarkMat4 FUN_00055d60(Motion *, int bone);
int FUN_001bfd3c(SoundTable *, int sound, const MarkVec4 *, int);
int FUN_001c00d4(float, SoundTable *, int *);
void FUN_000cc50c(EffectScene *, int player);
void FUN_000cf1d8(EffectScene *, Player *, int player);
int FUN_000b66a8(Player *);
int FUN_000b66e8(Player *);
int FUN_000ce044();
void FUN_000d2350(int camera, const MarkMat4 *, int texture, float range, float, int, float);
}

inline MarkVec4 Mul(const MarkVec4 &a, const MarkVec4 &b) { MarkVec4 r; FUN_00022478(&r, &a, &b); return r; }
inline MarkVec4 operator*(float s, const MarkVec4 &v) { return v * s; }
inline MarkVec4 Player::Speed() const { return Mul(pos - last_pos, pos_scale); }

static inline int MotionId(const Motion *motion) { return motion ? motion->track[0].id : NO_MOTION; }
static inline int NextMotionId(const Motion *motion) { return motion ? motion->track[1].id : NO_MOTION; }

/* The textures of a mark come in three versions, one for each court surface group. */
static inline int Texture(int hard, int clay, int grass)
{
    if (FUN_000ce044() == 2)
        return grass;
    if (FUN_000ce044() == 0)
        return hard;
    return clay;
}
static inline void SendMark(int camera, const MarkMat4 &at, int texture) { FUN_000d2350(camera, &at, texture, MARK_RANGE, 1.0f, 1, 0.0f); }
static inline void SetGroundPos(MarkMat4 &m, const MarkVec4 &p)
{
    m.r3.x = p.x;
    m.r3.y = 0.0f;
    m.r3.z = p.z;
    m.r3.w = p.w;
}

static inline void Stop(B_00056b98 *e)
{
    FUN_00059ca4(e, -1);
    FUN_0005ff00(e, 0.0f);
    e->step = 0.0f;
}
static inline void Advance(B_00056b98 *e)
{
    FUN_00059e58(e);
    FUN_0005fec8(e);
}
static inline void SetSpeed(B_00056b98 *e, float speed)
{
    FUN_00059ba8(e, -1, speed);
    e->speed = speed;
}
static inline void SetLoop(B_00056b98 *e, unsigned char on)
{
    FUN_00059ac0(e, on, -1);
    e->unkc0 = on;
}
static inline void Start(B_00056b98 *e)
{
    FUN_00059d68(e, -1);
    e->step = e->speed;
}

static inline void ReleaseSound(EffectScene *self)
{
    if (self->charge_sound != NO_SLOT) {
        FUN_001c00d4(0.2f, &DAT_003eaad8, &self->charge_sound);
        self->charge_sound = NO_SLOT;
    }
}
static inline void StartCharge(EffectScene *self, unsigned player)
{
    self->charging = 1;
    self->charge_player = player;
    if (self->charge_sound == NO_SLOT) {
        MarkVec4 pos = FUN_00055d60(DAT_003e19f0->players[player]->model->motion, self->bones[player].hand).r3;
        self->charge_sound = FUN_001bfd3c(&DAT_003eaad8, CHARGE_SOUND, &pos, 0);
    }
}
static inline void StopCharge(EffectScene *self)
{
    self->charging = 0;
    self->charge_player = NO_PLAYER;
    if (self->charge)
        Stop(self->charge);
    ReleaseSound(self);
}

extern "C" void FUN_000cc718(EffectScene *self)
{
    self->ball_pos = DAT_003e19f0->ball->GetPos();
    self->ball_pos.y -= self->height * (DAT_00378884 - 1.0f);
    Ball *ball = DAT_003e19f0->ball;
    int camera = DAT_003e19f0->CameraId();
    bool in_play = ball->kind == 1 || ball->in_play;
    for (int i = 0; i < SHOT_EFFECT_COUNT; i++) {
        if (!self->shot_effects[i])
            continue;
        if (i == 7 || i == 3)
            continue;
        if (self->shot_effects[i]->IsPlaying()) {
            MarkMat4 m = FUN_0001d5e4(ball->GetSpeed());
            m.r3 = self->ball_pos;
            FUN_00055b64(self->shot_effects[i], &m);
        }
        if (self->shot_effects[i]->IsFinished() && in_play) {
            FUN_00059ca4(self->shot_effects[i], -1);
            FUN_00059c1c(self->shot_effects[i], -1, 0.0f);
        }
    }
    for (int i = 0; i < PLAYER_COUNT; i++) {
        Player *player = DAT_003e19f0->GetPlayer(i);
        if (!player)
            continue;
        if (!self->charging) {
            Motion *motion = player->model->motion;
            if (MotionId(motion) == MOTION_CHARGE_A || MotionId(motion) == MOTION_CHARGE_B) {
                ReleaseSound(self);
                StartCharge(self, i);
            }
        }
    }
    if (self->charging && self->charge_player != NO_PLAYER) {
        B_00056b98 *charge = self->charge;
        if (!charge->IsPlaying()) {
            SetSpeed(charge, 1.0f);
            FUN_000587ac(self->charge, 0, 0, 0.0f);
            SetLoop(self->charge, 0);
            Start(self->charge);
        }
        MarkVec4 pos = FUN_00055d60(DAT_003e19f0->players[self->charge_player]->model->motion, self->bones[self->charge_player].body).r3;
        pos.y += -0.5f;
        FUN_00055be8(self->charge, &pos);
        if (self->charge->IsAtEnd())
            StopCharge(self);
        Advance(self->charge);
    }
    if (self->unk74 && ball->bounces == 1) {
        if (self->unk74) {
            delete self->unk74;
            self->unk74 = 0;
        }
    }
    if (self->unk78 && ball->bounces == 1) {
        if (self->unk78) {
            delete self->unk78;
            self->unk78 = 0;
        }
    }
    for (int i = 0; i < PLAYER_COUNT; i++) {
        Player *player = DAT_003e19f0->GetPlayer(i);
        if (!player)
            continue;
        if (!player->unk4da) {
            FUN_000cc50c(self, i);
            if (self->player_effects && self->player_effect_on) {
                if (self->PlayerEffect(i)->IsAtEnd()) {
                    Stop(self->PlayerEffect(i));
                    self->player_effect_on[i] = 0;
                }
            }
            if (self->player_effects && self->player_effect_on && self->player_effect_on[i])
                Advance(self->PlayerEffect(i));
        } else if (self->player_effects && self->player_effect_on) {
            Stop(self->PlayerEffect(i));
            self->player_effect_on[i] = 0;
        }
    }
    for (int i = 0; i < PLAYER_COUNT; i++) {
        Player *player = DAT_003e19f0->GetPlayer(i);
        if (!player)
            continue;
        if (!self->hidden) {
            if (FUN_000b66a8(player)) {
                bool hit = false;
                self->slide_frames[i] = 0;
                MarkMat4 at = FUN_0001d5e4(-1.0f * player->Speed());
                if (!player->model)
                    continue;
                Motion *motion = player->model->motion;
                if (!motion)
                    continue;
                switch (MotionId(motion)) {
                case 122:
                case 118:
                case 120: {
                    int frame = (int)motion->track[0].frame;
                    if ((player->swing == 0 && frame == 17) || (player->swing == 2 && frame == 16) || (player->swing == 1 && frame == 12)) {
                        SetGroundPos(at, FUN_00055d60(motion, self->bones[i].unk04).r3);
                        hit = true;
                    }
                    break;
                }
                case 124: {
                    int frame = (int)motion->track[0].frame;
                    if ((player->swing == 0 && frame == 22) || (player->swing == 2 && frame == 21) || (player->swing == 1 && frame == 12)) {
                        SetGroundPos(at, FUN_00055d60(motion, self->bones[i].unk04).r3);
                        hit = true;
                    }
                    break;
                }
                }
                if (hit)
                    SendMark(camera, at, Texture(42, 43, 44));
            } else if (player->sliding) {
                MarkMat4 left = FUN_0001d5e4(-1.0f * player->Speed());
                MarkMat4 right = FUN_0001d5e4(-1.0f * player->Speed());
                if (!player->model)
                    continue;
                Motion *motion = player->model->motion;
                if (!motion)
                    continue;
                left.r3 = FUN_00055d60(motion, self->bones[i].left_foot).r3;
                right.r3 = FUN_00055d60(motion, self->bones[i].right_foot).r3;
                if (self->slide_frames[i] % 2 == 0) {
                    int texture = Texture(39, 40, 41);
                    SendMark(camera, left, texture);
                    SendMark(camera, right, texture);
                }
                self->slide_frames[i]++;
            } else if (FUN_000b66e8(player)) {
                self->slide_frames[i] = 0;
                bool foot = false;
                bool racket = false;
                MarkMat4 at = FUN_0001d5e4(-1.0f * player->Speed());
                if (!player->model)
                    continue;
                Motion *motion = player->model->motion;
                if (!motion)
                    continue;
                if (MotionId(motion) == 278) {
                    int frame = (int)motion->track[0].frame;
                    if (frame == 4) {
                        at.r3 = FUN_00055d60(motion, self->bones[i].right_foot).r3;
                        foot = true;
                    }
                    if (frame == 14) {
                        at.r3 = FUN_00055d60(motion, self->bones[i].racket).r3;
                        racket = true;
                    }
                } else if (MotionId(motion) == 279) {
                    int frame = (int)motion->track[0].frame;
                    if (frame == 4 || frame == 13) {
                        at.r3 = FUN_00055d60(motion, self->bones[i].left_foot).r3;
                        foot = true;
                    }
                    if (frame == 7 || frame == 10) {
                        at.r3 = FUN_00055d60(motion, self->bones[i].right_foot).r3;
                        foot = true;
                    }
                    if (frame == 23) {
                        at.r3 = FUN_00055d60(motion, self->bones[i].racket).r3;
                        racket = true;
                    }
                }
                if (foot)
                    SendMark(camera, at, Texture(39, 40, 41));
                if (racket)
                    SendMark(camera, at, Texture(42, 43, 44));
            } else if (player->model && MotionId(player->model->motion) == 130) {
                self->slide_frames[i] = 0;
                bool feet = false;
                bool racket = false;
                MarkMat4 at = DAT_002cc260;
                if (!player->model)
                    continue;
                Motion *motion = player->model->motion;
                if (!motion)
                    continue;
                int frame = (int)motion->track[0].frame;
                if (frame == 1)
                    feet = true;
                if (frame >= 17 && frame < 21) {
                    at.r3 = FUN_00055d60(motion, self->bones[i].racket).r3;
                    racket = true;
                }
                if (feet) {
                    at.r3 = FUN_00055d60(motion, self->bones[i].left_foot).r3;
                    SendMark(camera, at, Texture(39, 40, 41));
                    at.r3 = FUN_00055d60(motion, self->bones[i].right_foot).r3;
                    SendMark(camera, at, Texture(39, 40, 41));
                }
                if (racket)
                    SendMark(camera, at, Texture(39, 40, 41));
            } else if (player->model && MotionId(player->model->motion) == 132) {
                self->slide_frames[i] = 0;
                bool foot = false;
                MarkMat4 at = DAT_002cc260;
                if (!player->model)
                    continue;
                Motion *motion = player->model->motion;
                if (!motion)
                    continue;
                int frame = (int)motion->track[0].frame;
                if (frame == 10) {
                    foot = true;
                    at.r3 = FUN_00055d60(motion, self->bones[i].left_foot).r3;
                } else if (frame == 8 || frame == 15) {
                    foot = true;
                    at.r3 = FUN_00055d60(motion, self->bones[i].right_foot).r3;
                }
                if (foot)
                    SendMark(camera, at, Texture(39, 40, 41));
            } else if (player->model) {
                if (!player->model)
                    continue;
                Motion *motion = player->model->motion;
                if (!motion)
                    continue;
                enum { WIN_MALE = 2, WIN_FEMALE = 4, LOSE_MALE = 8, LOSE_FEMALE = 16, SEND = 32 };
                int flags = 0;
                MarkMat4 at = DAT_002cc260;
                Motion *now = player->model->motion;
                if (MotionId(now) == 60 || NextMotionId(now) == 60) {
                    if (player->record->sex == SEX_MALE)
                        flags |= WIN_MALE;
                    else
                        flags |= WIN_FEMALE;
                }
                if (MotionId(now) == 61 || NextMotionId(now) == 61) {
                    if (player->record->sex == SEX_MALE)
                        flags |= LOSE_MALE;
                    else
                        flags |= LOSE_FEMALE;
                }
                float frame = motion->track[0].frame;
                float speed = motion->track[0].speed;
                if (flags & WIN_MALE) {
                    if (frame < 13.0f && frame + speed >= 13.0f) {
                        self->slide_frames[i] = 0;
                        at.r3 = FUN_00055d60(motion, self->bones[i].racket).r3;
                        flags |= SEND;
                    }
                }
                if (flags & WIN_FEMALE) {
                    if (frame < 14.0f && frame + speed >= 14.0f) {
                        self->slide_frames[i] = 0;
                        at.r3 = FUN_00055d60(motion, self->bones[i].racket).r3;
                        flags |= SEND;
                    }
                }
                if (flags & LOSE_MALE) {
                    if (frame < 14.0f && frame + speed >= 14.0f) {
                        self->slide_frames[i] = 0;
                        at.r3 = FUN_00055d60(motion, self->bones[i].hand).r3;
                        flags |= SEND;
                    }
                }
                if (flags & LOSE_FEMALE) {
                    if (frame < 16.0f && frame + speed >= 16.0f) {
                        self->slide_frames[i] = 0;
                        at.r3 = FUN_00055d60(motion, self->bones[i].racket).r3;
                        flags |= SEND;
                    }
                }
                if (flags & SEND)
                    SendMark(camera, at, Texture(20, 21, 22));
            } else {
                self->slide_frames[i] = 0;
            }
        }
        if (player->model)
            FUN_000cf1d8(self, player, i);
    }
}
