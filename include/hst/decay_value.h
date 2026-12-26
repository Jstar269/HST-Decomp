/* The fading value of 0x000dff70 (twin 0x000e415c). Some sources define its step in front of their own function
   (helpers=): MWCC schedules later functions differently after one with double arithmetic. C++ only. */
#ifndef HST_DECAY_VALUE_H
#define HST_DECAY_VALUE_H

struct DecayValue {
    char pad00[0x6c];
    float value;            /* 0x6c 128 down to 0 */
    char pad70[8];
    int ticks;              /* 0x78 */
    int mode;               /* 0x7c */
};

inline void DecayStep(DecayValue *self)
{
    if (self->mode == 0) {
        double d = (double)self->value;
        d -= 13.0 / 3.0;
        self->value = (float)d;
    } else if (self->mode == 1) {
        double d = (double)self->value;
        d -= 20.0 / 3.0;
        self->value = (float)d;
    } else if (self->mode == 2) {
        double d = (double)self->value;
        d -= 5.0;
        self->value = (float)d;
    } else if (self->mode == 3) {
        self->value = 128.0f - (self->ticks * 128.0f) / 7.0f;
    }
    if (self->value < 0.0f)
        self->value = 0.0f;
    self->ticks++;
}

#endif
