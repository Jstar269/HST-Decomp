/* HSTMATCH module=EBOOT.BIN start=0x0005f110 end=0x0005f1e8 symbol=FUN_0005f110 lang=c99 */
/* Clone of src/sharing_main/set_wrapped_float_0005ff00.c (hstclone.py tag s10170158a1r2e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the MotionModel of hst/model.h; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag gen-sh2/v10) corrected by an AI agent: float parameter and struct layout with wrap/clamp loops; exact match verified; names and types await human review. */
#include "hst/model.h"

/* Sets the time of the motion: it wraps when the motion loops and is held inside its length otherwise. */
void FUN_0005f110(MotionModel *self, float time)
{
    self->time = time;
    if (self->motion != 0) {
        float lim = self->motion->length;
        if (self->loop != 0 && lim != 0.0f) {
            if (self->time >= lim) {
                do {
                    self->time -= lim;
                } while (self->time >= lim);
            } else {
                while (self->time < 0.0f) {
                    self->time += lim;
                }
            }
        } else {
            if (self->time > lim) {
                self->time = lim;
            } else if (self->time < 0.0f) {
                self->time = 0.0f;
            }
        }
        self->frame = self->time;
    }
}
