/* HSTMATCH module=hstp_trans_main.prx start=0x001d08d8 end=0x001d0a3c symbol=FUN_001d08d8 lang=c++ */
/* Clone of src/eboot/setup_timed_effect_001c25b0.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (lane near-miss source revised by Codex using the matched callee signature and retail disassembly); exact match verified; names and types await human review. */
#include "hst/lobby_stage.h"
#include "hst/menu_state.h"

enum { TIMED_EFFECT_STATE = 6 };

struct BgmVolumeControl {
    char storage[0x6c];
};

struct LobbyAudioContext {
    char pad00[LOBBY_STAGE_PRIMARY_OFFSET];
    BgmVolumeControl bgm;
};

extern "C" {
extern int DAT_00391f48;
extern int DAT_00391fe8;
extern int DAT_00391fec;
extern LobbyAudioContext *DAT_003e48b4;
int FUN_001d1d84(int);
void FUN_001dbf68(void *, int, int);
void FUN_001d06dc(MenuState *);
void FUN_00299114(BgmVolumeControl *, int, float, int, int, int);
}

static inline const int &Max(const int &a, const int &b)
{
    return a < b ? b : a;
}

extern "C" void FUN_001d08d8(MenuState *self, int effectId, int effectArg, int requestedTime, const Vec4 *position)
{
    if (self->state != TIMED_EFFECT_STATE) {
        self->nextState = self->state;
    }
    self->effectId = effectId;
    self->unkbc = effectArg;
    if (FUN_001d1d84(self->effectId) != 0) {
        self->triggerTime = Max(requestedTime, DAT_00391fe8 + DAT_00391f48);
    } else {
        self->triggerTime = requestedTime;
    }

    Vec4 zero __attribute__((aligned(16)));
    const Vec4 *source;
    if (position != 0) {
        source = position;
    } else {
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        zero.w = 0.0f;
        source = &zero;
    }
    self->effectPos.x = source->x;
    self->effectPos.y = source->y;
    self->effectPos.z = source->z;
    self->effectPos.w = source->w;
    self->triggered = 0;
    FUN_001dbf68(self, TIMED_EFFECT_STATE, 1);
    FUN_001d06dc(self);
    if (FUN_001d1d84(self->effectId) != 0) {
        const int fade = DAT_00391f48;
        const int budget = requestedTime - fade;
        FUN_00299114(&DAT_003e48b4->bgm, 0, 0.0f, fade,
                     Max(budget - DAT_00391fe8, DAT_00391fec), 0);
    }
}
