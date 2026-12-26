/* Input of one step of a player: the camera axes the stick is read against, the buttons and the stick. Written from the
   accesses; names provisional. PadState in pad_state.h is the view of the same record the plain C sources use for its buttons. */
#ifndef HST_STEP_INPUT_H
#define HST_STEP_INPUT_H

#include "hst/pad_state.h"

/* Buttons as eight bytes that are copied as two floats; the bits of a button are negative while it is up. */
union InputButtons {
    float v[2];
    PadBits bytes[4];
};
struct InputQuad { float v[4]; };

struct StepInput {
    unsigned char unk00;        /* 0x00 */
    int unk04;                  /* 0x04 */
    unsigned char unk08;        /* 0x08 */
    int unk0c;                  /* 0x0c */
    struct Values {
        int unk00[16] __attribute__((aligned(64)));     /* 0x40 */
        int unk40;              /* 0x80 */
        int unk44;              /* 0x84 */
        InputButtons buttons;   /* 0x88 */
        InputQuad unk50;          /* 0x90 */
        InputQuad unk60;          /* 0xa0 */
        InputQuad unk70;          /* 0xb0 */
    } values;
    StepInput();
    ~StepInput();
    StepInput &operator=(const StepInput &o)
    {
        unk00 = o.unk00;
        unk04 = o.unk04;
        unk08 = o.unk08;
        unk0c = o.unk0c;
        values = o.values;
        return *this;
    }
};

#endif
