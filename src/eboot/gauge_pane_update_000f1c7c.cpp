/* HSTMATCH module=EBOOT.BIN start=0x000f1c7c end=0x000f1ffc symbol=FUN_000f1c7c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (starting from an earlier near-miss draft, lane terraflex-20261205); exact match verified; names and types await human review. */
#include "hst/gauge_pane.h"

extern "C" {
extern float DAT_002d7834;
extern int DAT_002d7838;
void FUN_0010e5b8(GaugeWidget *, int, int, int, int, int, int, int);
void FUN_00103480(GaugePane *);
void FUN_00103128(GaugePane *);
float fabsf(float);
}

static inline void ApplyTime(GaugePane *self, float time)
{
    float limit;
    if (time > 2.0f) {
        self->widget->SetMode(0);
        FUN_0010e5b8(self->widget, 0, 0, (int)time, 7, 0, 0, 3);
        limit = self->limitHigh;
    } else {
        self->widget->SetMode(1);
        limit = self->limitHigh;
    }
    if (time >= limit)
        self->widget->SetColor(0x80673376);
    else if (time >= self->limitLow)
        self->widget->SetColor(0x8000427f);
    else
        self->widget->SetColor(0x801a1c75);
}

static inline float clamp(float value, const int &low, const float &high)
{
    return value < (float)low ? (float)low : (value > high ? high : value);
}
static inline float clamp(float value, const float &low, const float &high)
{
    return value < low ? low : (value > high ? high : value);
}

static inline float approach(float current, float target, float scale, float limit)
{
    float difference = target - current;
    if (fabsf(difference) >= limit)
        current = current + scale * difference;
    else
        current = target;
    return current;
}

extern "C" void FUN_000f1c7c(GaugePane *self)
{
    if (!self->unk78 && self->value > 0.0f) {
        if (self->current < self->target) {
            float value = clamp(self->current + DAT_002d7834,
                                DAT_002d7838, self->target);
            self->current = value;
            ApplyTime(self, value);
        } else if (self->current > self->target) {
            float value = clamp(self->current - DAT_002d7834,
                                self->target, self->current);
            self->current = value;
            ApplyTime(self, value);
        }
    }
    float oldValue = self->value;
    float target;
    target = self->unk79 ? 1.0f : 0.0f;
    if (oldValue < target) {
        self->value = approach(self->value, target, 0.3f, 0.01f);
    } else {
        self->value = target;
    }
    if (oldValue != self->value) {
        self->child->alpha = self->value;
        FUN_00103480(self);
    }
    FUN_00103128(self);
    ++self->counter;
}
