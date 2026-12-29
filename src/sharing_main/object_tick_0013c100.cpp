/* HSTMATCH module=hstp_trans_main.prx start=0x0013c100 end=0x0013c2b0 symbol=FUN_0013c100 lang=c++ */
/* Reconstruction by an AI agent: port of object_tick_00130b48.cpp from the other module, corrected by an AI agent (Claude Code, claude-opus-5-6): the camera slot table, one IsExpired and a real delete in place of byte offsets and an invented third argument; exact match verified; names and types await human review. */
#include "hst/scan_slot.h"
#include "hst/timed_obj.h"

enum { GAME_MODE_ACTIVE = 7 };

struct Game {
    char pad00[0x3c];
    int mode;                   /* 0x3c */
};

extern "C" {
extern Game *DAT_003e19f0;
extern TimedObj *DAT_003e95c4;
extern ScanSlot DAT_003e48c4[];
void *FUN_00000bcc(int);
TimedEffect *FUN_00064c8c(TimedEffect *, float);
void FUN_00064d78(TimedEffect *, float);
}

static inline TimedEffect *NewEffect()
{
    TimedEffect *effect = (TimedEffect *)FUN_00000bcc(sizeof(TimedEffect));
    if (effect != 0)
        effect = FUN_00064c8c(effect, -1.0f);
    return effect;
}

static inline void DeleteEffect(TimedObj *self)
{
    if (self->effect != 0) {
        delete self->effect;
        self->effect = 0;
    }
}

/* Per-frame update: advances the counters, flags the object when one of the conditions of its camera slot is 1 or 2,
   creates the effect while its own limit still runs in game mode 7, and deletes it when the global timed object
   has expired. */
extern "C" void FUN_0013c100(TimedObj *self)
{
    if (self->unk120 >= 0)
        self->unk120++;
    if (self->mode == 1 && self->sub != 0) {
        int slot = self->sub->unk58;
        if (DAT_003e48c4[slot].condition[0] == 1 || DAT_003e48c4[slot].condition[1] == 1 ||
            DAT_003e48c4[slot].condition[0] == 2 || DAT_003e48c4[slot].condition[1] == 2)
            self->unk134 = 1;
    }
    if (DAT_003e19f0->mode == GAME_MODE_ACTIVE && self->effect == 0 && !self->IsExpired()) {
        TimedEffect *effect = NewEffect();
        self->effect = effect;
        FUN_00064d78(effect, 3000.0f);
        self->effect->unk4 = 3000.0f;
        self->unk4c = 1;
    }
    if (self->limit >= 0)
        self->elapsed++;
    if (self->effect != 0 && DAT_003e95c4->IsExpired())
        DeleteEffect(self);
}
