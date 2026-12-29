/* HSTMATCH module=EBOOT.BIN start=0x001b5640 end=0x001b5740 symbol=FUN_001b5640 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (started from the lane-fm6 wip draft); corrected by an AI agent (Codex, gpt-6.3-astra): index sound counters from id 190 and reset them in a loop; corrected by an AI agent (Claude Code, claude-opus-5-6): the counters are set back by a loop template with a function object, in place of an unused empty parameter; exact match verified; names and types await human review. */
#include "hst/chara_player.h"

struct Counter {
    short cur;
    short max;
    short zero;
};
enum { FIRST_SOUND = 190, SOUND_COUNTERS = 18 };
struct SoundCounters {
    char pad00[0xa0];
    Counter *counters[SOUND_COUNTERS];
    char pade8[4];
    int current;
};

extern "C" {
extern CharaScene *DAT_003386b0;
extern char DAT_0034179c[];
extern void FUN_001b2bb8(void *, int);
}

/* Sets a sound's counter back to zero. */
struct ResetCounter {
    void operator()(Counter *c) const { c->cur = 0; }
};

/* Calls f with each of the n elements. */
template <class T, class F>
static inline void ForEach(T *p, int n, F f)
{
    for (int i = 0; i < n; ++i)
        f(p[i]);
}

/* Counts one use of a sound; the counter that is full starts the sound 0xc9 and sets all of them back. */
extern "C" void FUN_001b5640(SoundCounters *self, int idx)
{
    Counter *c;

    if (DAT_003386b0->mode == 7) {
        if (idx == self->current)
            FUN_001b2bb8(DAT_0034179c, self->current);
        return;
    }
    c = self->counters[idx - FIRST_SOUND];
    c->cur = c->cur + 1;
    c->zero = 0;
    if (idx == 0xc9 && c->cur >= c->max) {
        self->current = 0xc9;
        FUN_001b2bb8(DAT_0034179c, 0xc9);
        c->max = c->max + 1;
        ForEach(self->counters, SOUND_COUNTERS, ResetCounter());
    }
}
