/* HSTMATCH module=hstp_trans_main.prx start=0x0015ebe0 end=0x0015ed10 symbol=FUN_0015ebe0 lang=c++ */
/* Clone of src/eboot/dispatch_action_object_00152a58.cpp (hstclone.py tag a1224h): addresses substituted; exact match verified; names and types await human review. */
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
extern unsigned char DAT_003e9630, DAT_003b1698, DAT_003b1e64;
extern char DAT_00383b94[];
extern void *DAT_003f344c;
void FUN_00158b2c(void *);
void FUN_0015bb68(const char *, ...);
Actor *FUN_001d5398(void *, unsigned, unsigned);
void FUN_0029993c(CmdActor *, int, int, unsigned char, unsigned);
}

inline Action::Action(unsigned a, unsigned b, unsigned c)
{
    vtable = &DAT_003b1698;
    vtable = &DAT_003b1e64;
    first = a;
    second = b;
    value = c;
}

extern "C" Action *FUN_0015ebe0(StreamRecord *s, void *ctx)
{
    if (DAT_003e9630) {
        FUN_00158b2c(ctx);
        FUN_0015bb68(DAT_00383b94, s->unk08, s->unk0c, s->unk10);
    }
    Actor *actor = FUN_001d5398(DAT_003f344c, s->unk08, s->unk0c);
    unsigned char done = s->unk1d;
    if (actor) {
        FUN_0029993c(actor, s->unk10, s->unk14, s->unk1c, s->unk18);
        if (!actor->state->current() || !*actor->state->current())
            done = 1;
    }
    if (!done)
        return new Action(s->unk08, s->unk0c, s->unk18);
    return 0;
}
