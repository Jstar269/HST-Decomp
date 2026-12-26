/* HSTMATCH module=EBOOT.BIN start=0x00152a58 end=0x00152b88 symbol=FUN_00152a58 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/cmd_actor.h"
#include "hst/stream_record.h"
struct State {
    char pad[0xf4];
    int **slot;
    int *current() const { return slot ? *slot : 0; }
};
struct Actor : CmdActor { State *state; };
struct Action {
    const void *vtable;
    unsigned first, second, value;
    Action(unsigned, unsigned, unsigned);
};
extern "C" {
extern unsigned char DAT_003402f0, DAT_003083cc, DAT_00308b98;
extern char DAT_002dc6ac[];
extern void *DAT_0034a114;
void FUN_0014d044(void *);
void FUN_0014fd94(const char *, ...);
Actor *FUN_001c6f70(void *, unsigned, unsigned);
void FUN_00288208(CmdActor *, int, int, unsigned char, unsigned);
}

inline Action::Action(unsigned a, unsigned b, unsigned c)
{
    vtable = &DAT_003083cc;
    vtable = &DAT_00308b98;
    first = a;
    second = b;
    value = c;
}

extern "C" Action *FUN_00152a58(StreamRecord *s, void *ctx)
{
    if (DAT_003402f0) {
        FUN_0014d044(ctx);
        FUN_0014fd94(DAT_002dc6ac, s->unk08, s->unk0c, s->unk10);
    }
    Actor *actor = FUN_001c6f70(DAT_0034a114, s->unk08, s->unk0c);
    unsigned char done = s->unk1d;
    if (actor) {
        FUN_00288208(actor, s->unk10, s->unk14, s->unk1c, s->unk18);
        if (!actor->state->current() || !*actor->state->current())
            done = 1;
    }
    if (!done)
        return new Action(s->unk08, s->unk0c, s->unk18);
    return 0;
}
