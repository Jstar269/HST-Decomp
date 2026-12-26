/* HSTMATCH module=EBOOT.BIN start=0x001c25b0 end=0x001c2714 symbol=FUN_001c25b0 lang=c++ */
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
extern int DAT_002ea2f0;
extern int DAT_002ea300;
extern int DAT_002ea304;
extern LobbyAudioContext *DAT_0033b574;
int FUN_001c39f8(int);
void FUN_001cd88c(void *, int, int);
void FUN_001c2498(MenuState *);
void FUN_002879e0(BgmVolumeControl *, int, float, int, int, int);
}

static inline const int &Max(const int &a, const int &b)
{
    return a < b ? b : a;
}

extern "C" void FUN_001c25b0(MenuState *self, int effectId, int effectArg, int requestedTime, const Vec4 *position)
{
    if (self->state != TIMED_EFFECT_STATE) {
        self->nextState = self->state;
    }
    self->effectId = effectId;
    self->unkbc = effectArg;
    if (FUN_001c39f8(self->effectId) != 0) {
        self->triggerTime = Max(requestedTime, DAT_002ea300 + DAT_002ea2f0);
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
    FUN_001cd88c(self, TIMED_EFFECT_STATE, 1);
    FUN_001c2498(self);
    if (FUN_001c39f8(self->effectId) != 0) {
        const int fade = DAT_002ea2f0;
        const int budget = requestedTime - fade;
        FUN_002879e0(&DAT_0033b574->bgm, 0, 0.0f, fade,
                     Max(budget - DAT_002ea300, DAT_002ea304), 0);
    }
}
