/* HSTMATCH module=EBOOT.BIN start=0x00130b48 end=0x00130cf8 symbol=FUN_00130b48 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the camera slot table, one IsExpired and a real delete in place of byte offsets and an invented third argument; exact match verified; names and types await human review. */
#include "hst/scan_slot.h"
#include "hst/timed_obj.h"

enum { GAME_MODE_ACTIVE = 7 };

struct Game {
    char pad00[0x3c];
    int mode;                   /* 0x3c */
};

extern "C" {
extern Game *DAT_003386b0;
extern TimedObj *DAT_00340284;
extern ScanSlot DAT_0033b584[];
void *FUN_00000bcc(int);
TimedEffect *FUN_00063dc8(TimedEffect *, float);
void FUN_00063eb4(TimedEffect *, float);
}

static inline TimedEffect *NewEffect()
{
    TimedEffect *effect = (TimedEffect *)FUN_00000bcc(sizeof(TimedEffect));
    if (effect != 0)
        effect = FUN_00063dc8(effect, -1.0f);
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
extern "C" void FUN_00130b48(TimedObj *self)
{
    if (self->unk120 >= 0)
        self->unk120++;
    if (self->mode == 1 && self->sub != 0) {
        int slot = self->sub->unk58;
        if (DAT_0033b584[slot].condition[0] == 1 || DAT_0033b584[slot].condition[1] == 1 ||
            DAT_0033b584[slot].condition[0] == 2 || DAT_0033b584[slot].condition[1] == 2)
            self->unk134 = 1;
    }
    if (DAT_003386b0->mode == GAME_MODE_ACTIVE && self->effect == 0 && !self->IsExpired()) {
        TimedEffect *effect = NewEffect();
        self->effect = effect;
        FUN_00063eb4(effect, 3000.0f);
        self->effect->unk4 = 3000.0f;
        self->unk4c = 1;
    }
    if (self->limit >= 0)
        self->elapsed++;
    if (self->effect != 0 && DAT_00340284->IsExpired())
        DeleteEffect(self);
}
