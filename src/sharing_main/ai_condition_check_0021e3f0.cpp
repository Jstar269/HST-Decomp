/* HSTMATCH module=hstp_trans_main.prx start=0x0021e3f0 end=0x0021e7a4 symbol=FUN_0021e3f0 lang=c++ */
/* Reconstruction by an AI agent: port of ai_condition_check_0020f83c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define HST_SHARING_MAIN
#include "hst/vec4_math.h"

enum {
    IF_OPPONENT_BACK = 106,
    IF_OPPONENT_FRONT,
    IF_OPPONENT_APPROACHES,
    IF_OPPONENT_RETREATS,
    IF_STYLE_3,
    IF_STYLE_2,
    IF_PLACE_2 = 130,
    IF_PLACE_0,
    IF_BACK_AND_PLACE_2,
    IF_SHOT_18,
    IF_FLAG_8A3,
    IF_FLAG_8A2,
    IF_BACK_AND_PLACE_1,
    IF_AT_NET_1 = 145,
    IF_AT_NET_2,
    IF_AT_NET_3,
    IF_NOT_AT_NET_1,
    IF_NOT_AT_NET_2,
    IF_NOT_AT_NET_3,
    IF_SERVE_11 = 152
};

struct Record {
    char pad00[0x14];
    signed char style;        /* 0x14 */
    char pad15[0x22c - 0x15];
};

struct Model;

struct Player {
    char pad000[0x144];
    unsigned side;            /* 0x144 */
    char pad148[0x158 - 0x148];
    int group;                /* 0x158 */
    int row;                  /* 0x15c */
    char pad160[0x4e8 - 0x160];
    int shot;                 /* 0x4e8 */
    char pad4ec[0x580 - 0x4ec];
    Vec4 pos;                 /* 0x580 */
    Vec4 last_pos;            /* 0x590 */
    Vec4 axis;                /* 0x5a0 */
    char pad5b0[0x5bc - 0x5b0];
    Model *model;             /* 0x5bc */
    char pad5c0[0x8a2 - 0x5c0];
    unsigned char flag8a2;    /* 0x8a2 */
    unsigned char flag8a3;    /* 0x8a3 */
    char pad8a4[0x8a8 - 0x8a4];
    int kind;                 /* 0x8a8 */
    char pad8ac[0x8e0 - 0x8ac];
    int place;                /* 0x8e0 */
};

struct Game {
    char pad00[0x70];
    Player *players[2];       /* 0x70 */
};

extern "C" {
extern Game *DAT_003e19f0;
const Vec4 *FUN_0009575c(Model *);
unsigned char FUN_000aae88(Player *, const Vec4 *);
Record *FUN_000b6e80(Player *);
}

extern "C" void FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);

static inline Vec4 Turned(const Vec4 &v, const Vec4 &q)
{
    Vec4 r;
    FUN_00022478(&r, &v, &q);
    return r;
}

/* Tells whether condition `kind` of the opponent's behaviour table holds. */
static inline unsigned char Check(Player *self, int kind)
{
    Player *other = DAT_003e19f0->players[self->side ^ 1];
    float side = self->axis.z;
    float depth = FUN_0009575c(other->model)->z;
    depth *= side;
    int style = FUN_000b6e80(other)->style;
    switch (kind) {
    case IF_OPPONENT_BACK:
        return depth > 6.5f * 0.9144f;
    case IF_OPPONENT_FRONT:
        return depth < 6.5f * 0.9144f;
    case IF_OPPONENT_APPROACHES: {
        float side = self->axis.z;
        Vec4 step = other->pos - other->last_pos;
        float along = Turned(step, other->axis).z;
        return along * side > 0.0f;
    }
    case IF_OPPONENT_RETREATS: {
        float side = self->axis.z;
        Vec4 step = other->pos - other->last_pos;
        float along = Turned(step, other->axis).z;
        return along * side < 0.0f;
    }
    case IF_STYLE_3:
        return style == 3;
    case IF_STYLE_2:
        return style == 2;
    case IF_PLACE_2:
        return self->place == 2;
    case IF_PLACE_0:
        return self->place == 0;
    case IF_BACK_AND_PLACE_2:
        return depth > 6.5f * 0.9144f && self->place == 2;
    case IF_SHOT_18:
        return self->kind == 18;
    case IF_FLAG_8A3:
        return self->flag8a3;
    case IF_FLAG_8A2:
        return self->flag8a2;
    case IF_BACK_AND_PLACE_1:
        return depth > 6.5f * 0.9144f && self->place == 1;
    case IF_AT_NET_1:
        return FUN_000aae88(self, &self->pos);
    case IF_AT_NET_2:
        return FUN_000aae88(self, &self->pos);
    case IF_AT_NET_3:
        return FUN_000aae88(self, &self->pos);
    case IF_NOT_AT_NET_1:
        return !FUN_000aae88(self, &self->pos);
    case IF_NOT_AT_NET_2:
        return !FUN_000aae88(self, &self->pos);
    case IF_NOT_AT_NET_3:
        return !FUN_000aae88(self, &self->pos);
    case IF_SERVE_11:
        return other->shot == 11;
    }
    return 1;
}

/* The same check for callers outside this file. */
extern "C" unsigned char FUN_0021e3f0(Player *self, int kind)
{
    return Check(self, kind);
}
