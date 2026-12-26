/* HSTMATCH module=EBOOT.BIN start=0x00123c94 end=0x001240f4 symbol=FUN_00123c94 lang=c++ data=0x002da1b8 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Continued the previous camera_cut_wait reconstruction. The local table swaps each pair of indices.
   The slot lookup retries a repeated selection up to the original 100 attempts. */
#include "hst/actor_state.h"
#include "hst/chara_player.h"
#include "hst/vec.h"

struct CutEnv {
    char pad00[0xf1];
    unsigned char f_f1;     /* 0xf1 */
    char padf2[0x128 - 0xf2];
    int turn;               /* 0x128 */
    int pick;               /* 0x12c */
    int saved;              /* 0x130 */
};

struct CutMatch {
    char pad00[0x45];
    unsigned char flag45;   /* 0x45 */
    char pad46[0x84 - 0x46];
    unsigned char f_84;     /* 0x84 */
    unsigned char f_85;     /* 0x85 */
    char pad86[0x9c - 0x86];
    int values[4];          /* 0x9c */
};

struct CutGame {
    char pad00[0x70];
    CharaPlayer *players[4];     /* 0x70 */
};

extern CutEnv *DAT_00340284;
extern CutMatch *DAT_00338b44;
extern CutGame *DAT_003386b0;
extern unsigned int DAT_00310fc8;
extern int DAT_002da1ac;
extern int DAT_002da1c8;

extern "C" {
void FUN_00216208(int);
int FUN_000defb4(CutMatch *);
int FUN_000dbc04(CutMatch *);
void FUN_00131198(Float4 *out, CutEnv *env, int a, int b);
int FUN_00131b54(CutEnv *env, int a, int b);
int FUN_000b35c4(CharaPlayer *p);
int FUN_001318dc(CutEnv *env, int a);
void FUN_00132124(int n, int *out);
int FUN_001252fc(ActorState *, int);
void FUN_001258bc(ActorState *, int);
void FUN_0001f1fc(ActorState *, int);
}

static inline bool IsSingles()
{
    return DAT_00338b44->flag45 != 0;
}

static inline int NextRandom()
{
    DAT_00310fc8 = DAT_00310fc8 * 0x343fd + 0x269ec3;
    return (DAT_00310fc8 >> 16) & 0x7fff;
}

static inline const int &Max(const int &a, const int &b)
{
    return a < b ? b : a;
}

extern "C" void FUN_00123c94(ActorState *self, int cut)
{
    Float4 sample5 __attribute__((aligned(16)));
    Float4 sample14 __attribute__((aligned(16)));
    int saved = DAT_00340284->saved;
    int mode = 0;  /* Fallback when neither 0 nor 1 occurs in the four values. */

    self->unk60 = 0.0f;
    self->unk64 = 0.0f;
    FUN_00216208(self->unk54);
    if (DAT_00338b44->values[0] == 0 || DAT_00338b44->values[1] == 0 ||
        DAT_00338b44->values[2] == 0 || DAT_00338b44->values[3] == 0) {
        self->unk98 = 0;
        mode = 0;
    } else if (DAT_00338b44->values[0] == 1 || DAT_00338b44->values[1] == 1 ||
               DAT_00338b44->values[2] == 1 || DAT_00338b44->values[3] == 1) {
        self->unk98 = 0;
        mode = 1;
    }
    if (FUN_000defb4(DAT_00338b44) != 0 || FUN_000dbc04(DAT_00338b44) != 0 || DAT_00340284->f_f1 != 0 ||
        DAT_00338b44->f_84 != 0 || DAT_00338b44->f_85 != 0) {
        if (DAT_00338b44->values[1] != 0 && DAT_00338b44->values[2] != 0 && DAT_00338b44->values[3] != 0 &&
            DAT_00338b44->values[1] != 1 && DAT_00338b44->values[2] != 1 && DAT_00338b44->values[3] != 1) {
            self->unk98 = !self->unk98;
            mode = saved;
        }
    } else {
        self->unk98 = 0;
        mode = saved;
    }
    if (cut != 0) {
        DAT_00340284->turn = 0;
        FUN_00131198(&sample5, DAT_00340284, 5, -1);
        FUN_00131198(&sample14, DAT_00340284, 14, -1);
        if (sample5.z * sample14.x < 0.0f) {
            mode = 1;
        } else {
            mode = 0;
        }
    }

    DAT_00340284->turn = mode;
    const float opposite[4] = {1.0f, 0.0f, 3.0f, 2.0f};
    bool useRand = !IsSingles();
    if (useRand && cut == 0) {
        int r = NextRandom();
        DAT_00340284->pick = (int)opposite[(mode % 2) + (r % 2) * 2];
    } else {
        DAT_00340284->pick = (int)opposite[mode];
    }
    self->unk9c = (NextRandom() % 100) < 50;

    int count = self->unk98 * 10 + 100;
    if (FUN_00131b54(DAT_00340284, 8, 0) == 0 || FUN_000b35c4(DAT_003386b0->players[mode]) != 0 ||
        FUN_001318dc(DAT_00340284, 5) != 0) {
        count = 200;
    }
    if (cut != 0) {
        count = 300;
    }

    int slot;
    FUN_00132124(count, &slot);
    int id;
    int tries = 0;
    do {
        id = FUN_001252fc(self, slot);
        tries++;
        if (DAT_002da1ac != id) {
            break;
        }
    } while (tries < 100);

    self->stateIdx = ACTOR_STATE_NONE;
    FUN_001258bc(self, id);
    DAT_002da1ac = id;
    self->unk90 = 1;
    if (cut != 0) {
        self->unk64 = 1.0f;
    } else {
        self->unk64 = (float)Max(self->unk90, DAT_002da1c8);
    }
    FUN_0001f1fc(self, 1);
    self->active = 1;
}
