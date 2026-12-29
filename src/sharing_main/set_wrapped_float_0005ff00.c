/* HSTMATCH module=hstp_trans_main.prx start=0x0005ff00 end=0x0005ffd8 symbol=FUN_0005ff00 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag gen-sh2/v10) corrected by an AI agent: float parameter and struct layout with wrap/clamp loops; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the MotionModel of hst/model.h; exact match verified; names and types await human review. */
#include "hst/model.h"

/* Sets the time of the motion: it wraps when the motion loops and is held inside its length otherwise. */
void FUN_0005ff00(MotionModel *self, float time)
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
