/* HSTMATCH module=hstp_trans_main.prx start=0x00093a70 end=0x00093d10 symbol=FUN_00093a70 lang=c++ */
/* Reconstruction by an AI agent: port of char_states_apply_00091dd8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/char_model.h"

enum { STATE_KEEP = 0x7fff, CHANNELS = 2 };

extern "C" {
extern float DAT_00378b10;  /* lower bounds of the blend times */
extern float DAT_00378b14;
extern float DAT_00378b18;
unsigned char FUN_00058588(ModelItem *, int state0, float blend0, int state1, float blend1);
void FUN_00059ac0(ModelItem *, int flag, int channel);
void FUN_00059c1c(ModelItem *, float, int channel);
void FUN_0005fe20(ModelItem *, int state, float blend);
void FUN_0005ff00(ModelItem *, float);
void FUN_00095b04(CharModel *, int channel);
void FUN_00095b2c(CharModel *, int channel);
}

inline const float &Max(const float &a, const float &b) { return a < b ? b : a; }

/* Applies a state to each of the two channels of a character; STATE_KEEP leaves a channel alone, a negative state
   clears it, and a time that is not negative also places the channel at that time. */
extern "C" void FUN_00093a70(CharModel *self, float time0, float time1, int state0, int flag0, int state1, int flag1)
{
    int changed = 0;
    ModelItem *body = self->item[2];
    if (body != 0) {
        if (state0 != STATE_KEEP)
            FUN_00059ac0(body, flag0, 0);
        if (state1 != STATE_KEEP)
            FUN_00059ac0(body, flag1, 1);
        changed = FUN_00058588(body, state0, Max(DAT_00378b10, time0), state1, Max(DAT_00378b14, time1));
    }
    if (state0 != STATE_KEEP) {
        ModelItem *item = self->item[0];
        if (item != 0 && state0 != item->unka0) {
            FUN_0005fe20(item, state0, Max(DAT_00378b18, time0));
            self->item[0]->unkc0 = flag0;
            self->item[0]->unkd0 = self->item[0]->unkc4;
        }
    }
    int states[CHANNELS] = { state0, state1 };
    float times[CHANNELS] = { time0, time1 };
    for (int i = 0; i < CHANNELS; i++) {
        if (states[i] != STATE_KEEP) {
            if (states[i] >= 0) {
                float time = times[i];
                if (time >= 0.0f) {
                    ModelItem *item = self->item[2];
                    if (item != 0 && !changed) {
                        FUN_00059c1c(item, time, i);
                        FUN_0005ff00(item, time);
                    }
                    if (i == 0 && self->item[0] != 0)
                        FUN_0005ff00(self->item[0], times[i]);
                }
            }
            if (states[i] >= 0)
                FUN_00095b04(self, i);
            else
                FUN_00095b2c(self, i);
        }
    }
}
