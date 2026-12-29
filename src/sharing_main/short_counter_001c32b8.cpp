/* HSTMATCH module=hstp_trans_main.prx start=0x001c32b8 end=0x001c33f4 symbol=FUN_001c32b8 lang=c++ */
/* Reconstruction by an AI agent: port of short_counter_001b5640.cpp from the other module, addresses and asserts taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the counters are set back by a loop template with a function object, in place of an unused empty parameter; exact match verified; names and types await human review. */
extern const char DAT_00391484[];
extern const char DAT_003914ec[];
extern const char DAT_003914d4[];
extern "C" void FUN_001c328c(const char *, ...);
struct Counter {
    short cur;
    short max;
    short zero;
};
struct Game { char pad[60]; int mode; };
struct Voices { char pad[160]; Counter *counters[18]; char gap[4]; int current; };
extern "C" {
extern Game *DAT_003e19f0;
extern char DAT_003eaad8[];
extern void FUN_001c0ce8(void *, int);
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
extern "C" void FUN_001c32b8(Voices *self, int idx)
{
    Counter *c;
if (!(idx >= 190 && idx <= 207)) { FUN_001c328c(DAT_00391484, DAT_003914ec, DAT_003914d4, 437); for (;;) {} }
    if (DAT_003e19f0->mode == 7) {
        if (idx == self->current)
            FUN_001c0ce8(DAT_003eaad8, self->current);
        return;
    }
    c = self->counters[idx - 190];
    c->cur = c->cur + 1;
    c->zero = 0;
    if (idx == 0xc9 && c->cur >= c->max) {
        self->current = 0xc9;
        FUN_001c0ce8(DAT_003eaad8, 0xc9);
        c->max = c->max + 1;
        ForEach(self->counters, 18, ResetCounter());
    }
}
