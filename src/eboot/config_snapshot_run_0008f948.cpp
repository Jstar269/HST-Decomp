/* HSTMATCH module=EBOOT.BIN start=0x0008f948 end=0x0008fbc8 symbol=FUN_0008f948 lang=c++ helpers=__ct__4Vec4FRC4Vec4@0x0004c644-0x0004c66c */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the copy of the flight is the copy constructor the compiler generates for the class of hst/ball_flight.h; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the parameters have a second vector type without a copy constructor (PlainVec4), and inline_bottom_up is set only for this copy of the flight. */
/* Starts the ball at a position with a velocity over a number of frames (30 a second), then steps a copy of its flight ahead and
   records each position on the first list until the first bounce. Names provisional. */
#include "hst/scene.h"
#include "hst/ball_flight.h"

#define FRAME_RATE 30.0f

extern "C" {
extern Scene *DAT_003386b0;
void FUN_000c24f0(GameBall *, PlainVec4 *, PlainVec4 *, float, float, float, int *, float);
void FUN_000550c8(void *sound, Vec4 position);
void FUN_00091080(PathList *list, int size, PathTag);
void FUN_0008dba8(PathList *list, int index, char inside, int state, Vec4 position);
void FUN_0008e984(GameBall *self, int state);
void FUN_000c2aa0(float gravity, float wind, BallFlight *flight, int flag);
}

extern "C" void FUN_0008f948(GameBall *self, PlainVec4 position, PlainVec4 velocity, int frames)
{
    int kind = self->flight.kind.value;
    FUN_000c24f0(self, &position, &velocity, 0.0f, 0.0f, 0.0f, &kind, (float)frames / FRAME_RATE);

    self->unk284 = 0;
    self->unk288 = 0;
    self->unk268 = 0;
    FUN_000550c8(&self->sound, self->flight.position);
    FUN_00091080(&self->positions, self->positions.size, PathTag());
    FUN_00091080(&self->bounces, self->bounces.size, PathTag());

    BallFlight flight(self->flight);
    int i = 0;
    while (true) {
        FUN_0008dba8(&self->positions, i, 1, flight.state, flight.position);
        if (flight.bounces > 0)
            break;
        i++;
        FUN_000c2aa0(1.0f, 0.0f, &flight, 0);
    }

    FUN_0008e984(self, 2);
    if (DAT_003386b0->state == 7)
        self->unk264 = 1;
}
