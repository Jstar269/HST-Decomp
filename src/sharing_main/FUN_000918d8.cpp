/* HSTMATCH module=hstp_trans_main.prx start=0x000918d8 end=0x00091b48 symbol=FUN_000918d8 lang=c++ helpers=__ct__4Vec4FRC4Vec4@0x0004c898-0x0004c8c0 */
/* Reconstruction by an AI agent (port of src/eboot/FUN_0008fcd8.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the copy of the flight is the copy constructor the compiler generates for the class of hst/ball_flight.h; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the parameters have a second vector type without a copy constructor (PlainVec4), and inline_bottom_up is set only for this copy of the flight. */
/* Starts the ball at a position with a velocity and no time, then steps a copy of its flight ahead and
   records each position on the first list until the first bounce. Names provisional. */
#include "hst/scene.h"
#include "hst/ball_flight.h"

extern "C" {
extern Scene *DAT_003e19f0;
void FUN_000c5cc0(GameBall *, PlainVec4 *, PlainVec4 *, float, float, float, int *, float);
void FUN_00055be8(void *sound, Vec4 position);
void FUN_00092d18(PathList *list, int size, PathTag);
void FUN_0008f3b8(PathList *list, int index, char inside, int state, Vec4 position);
void FUN_000903c8(GameBall *self, int state);
void FUN_000c6270(float gravity, float wind, BallFlight *flight, int flag);
}

extern "C" void FUN_000918d8(GameBall *self, PlainVec4 position, PlainVec4 velocity)
{
    int kind = self->flight.kind.value;
    FUN_000c5cc0(self, &position, &velocity, 0.0f, 0.0f, 0.0f, &kind, 0.0f);

    self->unk284 = 0;
    self->unk288 = 0;
    self->unk268 = 0;
    FUN_00055be8(&self->sound, self->flight.position);
    FUN_00092d18(&self->positions, self->positions.size, PathTag());
    FUN_00092d18(&self->bounces, self->bounces.size, PathTag());

    BallFlight flight(self->flight);
    int i = 0;
    while (true) {
        FUN_0008f3b8(&self->positions, i, 1, flight.state, flight.position);
        if (flight.bounces > 0)
            break;
        i++;
        FUN_000c6270(1.0f, 0.0f, &flight, 0);
    }

    FUN_000903c8(self, 3);
    if (DAT_003e19f0->state == 7)
        self->unk264 = 1;
}
