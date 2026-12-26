/* HSTMATCH module=hstp_trans_main.prx start=0x0012ee68 end=0x0012f2c8 symbol=FUN_0012ee68 lang=c++ data=0x00381198 */
/* Clone of src/eboot/camera_cut_wait_00123c94.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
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

extern CutEnv *DAT_003e95c4;
extern CutMatch *DAT_003e1e84;
extern CutGame *DAT_003e19f0;
extern unsigned int DAT_003ba2c8;
extern int DAT_0038118c;
extern int DAT_003811a8;

extern "C" {
void FUN_0022520c(int);
int FUN_000e31a0(CutMatch *);
int FUN_000dfc24(CutMatch *);
void FUN_0013c750(Float4 *out, CutEnv *env, int a, int b);
int FUN_0013d10c(CutEnv *env, int a, int b);
int FUN_000b67dc(CharaPlayer *p);
int FUN_0013ce94(CutEnv *env, int a);
void FUN_0013d6dc(int n, int *out);
int FUN_001304d0(ActorState *, int);
void FUN_00130af0(ActorState *, int);
void FUN_0001ef14(ActorState *, int);
}

static inline bool IsSingles()
{
    return DAT_003e1e84->flag45 != 0;
}

static inline int NextRandom()
{
    DAT_003ba2c8 = DAT_003ba2c8 * 0x343fd + 0x269ec3;
    return (DAT_003ba2c8 >> 16) & 0x7fff;
}

static inline const int &Max(const int &a, const int &b)
{
    return a < b ? b : a;
}

extern "C" void FUN_0012ee68(ActorState *self, int cut)
{
    Float4 sample5 __attribute__((aligned(16)));
    Float4 sample14 __attribute__((aligned(16)));
    int saved = DAT_003e95c4->saved;
    int mode = 0;  /* Fallback when neither 0 nor 1 occurs in the four values. */

    self->unk60 = 0.0f;
    self->unk64 = 0.0f;
    FUN_0022520c(self->unk54);
    if (DAT_003e1e84->values[0] == 0 || DAT_003e1e84->values[1] == 0 ||
        DAT_003e1e84->values[2] == 0 || DAT_003e1e84->values[3] == 0) {
        self->unk98 = 0;
        mode = 0;
    } else if (DAT_003e1e84->values[0] == 1 || DAT_003e1e84->values[1] == 1 ||
               DAT_003e1e84->values[2] == 1 || DAT_003e1e84->values[3] == 1) {
        self->unk98 = 0;
        mode = 1;
    }
    if (FUN_000e31a0(DAT_003e1e84) != 0 || FUN_000dfc24(DAT_003e1e84) != 0 || DAT_003e95c4->f_f1 != 0 ||
        DAT_003e1e84->f_84 != 0 || DAT_003e1e84->f_85 != 0) {
        if (DAT_003e1e84->values[1] != 0 && DAT_003e1e84->values[2] != 0 && DAT_003e1e84->values[3] != 0 &&
            DAT_003e1e84->values[1] != 1 && DAT_003e1e84->values[2] != 1 && DAT_003e1e84->values[3] != 1) {
            self->unk98 = !self->unk98;
            mode = saved;
        }
    } else {
        self->unk98 = 0;
        mode = saved;
    }
    if (cut != 0) {
        DAT_003e95c4->turn = 0;
        FUN_0013c750(&sample5, DAT_003e95c4, 5, -1);
        FUN_0013c750(&sample14, DAT_003e95c4, 14, -1);
        if (sample5.z * sample14.x < 0.0f) {
            mode = 1;
        } else {
            mode = 0;
        }
    }

    DAT_003e95c4->turn = mode;
    const float opposite[4] = {1.0f, 0.0f, 3.0f, 2.0f};
    bool useRand = !IsSingles();
    if (useRand && cut == 0) {
        int r = NextRandom();
        DAT_003e95c4->pick = (int)opposite[(mode % 2) + (r % 2) * 2];
    } else {
        DAT_003e95c4->pick = (int)opposite[mode];
    }
    self->unk9c = (NextRandom() % 100) < 50;

    int count = self->unk98 * 10 + 100;
    if (FUN_0013d10c(DAT_003e95c4, 8, 0) == 0 || FUN_000b67dc(DAT_003e19f0->players[mode]) != 0 ||
        FUN_0013ce94(DAT_003e95c4, 5) != 0) {
        count = 200;
    }
    if (cut != 0) {
        count = 300;
    }

    int slot;
    FUN_0013d6dc(count, &slot);
    int id;
    int tries = 0;
    do {
        id = FUN_001304d0(self, slot);
        tries++;
        if (DAT_0038118c != id) {
            break;
        }
    } while (tries < 100);

    self->stateIdx = ACTOR_STATE_NONE;
    FUN_00130af0(self, id);
    DAT_0038118c = id;
    self->unk90 = 1;
    if (cut != 0) {
        self->unk64 = 1.0f;
    } else {
        self->unk64 = (float)Max(self->unk90, DAT_003811a8);
    }
    FUN_0001ef14(self, 1);
    self->active = 1;
}
