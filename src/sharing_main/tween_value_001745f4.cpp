/* HSTMATCH module=hstp_trans_main.prx start=0x001745f4 end=0x00175fd4 symbol=FUN_001745f4 lang=c++ rodata=0x002d22c0 */
/* Reconstruction by an AI agent: port of tween_value_00168430.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Value of a tween between two numbers at its present time. The kind says how the way from the first to the last value is
   covered: straight, slower or faster at one end, there and back, or running down. */
#define TweenValue FUN_001745f4
#define pow FUN_0000c094
#define log10f FUN_0000ccd8
#define powf FUN_0000ce54
#define RATE_MIN DAT_00387a00
#define RATE_MAX DAT_00387a04

enum {
    TWEEN_LINEAR, TWEEN_LINEAR_THEN_FASTER, TWEEN_LINEAR_THEN_SLOWER, TWEEN_IN_2, TWEEN_OUT_2, TWEEN_IN_3, TWEEN_OUT_3,
    TWEEN_THERE_AND_BACK_2, TWEEN_THERE_AND_BACK, TWEEN_IN_OUT_HALF_2, TWEEN_BACK_THEN_ON_2, TWEEN_OVER_AND_BACK_2,
    TWEEN_BACK_THEN_ON, TWEEN_BACK_THEN_ON_THIRD, TWEEN_OVER_BY_POWER_2, TWEEN_IN_OUT_2, TWEEN_IN_OUT_EARLY_2,
    TWEEN_IN_OUT_LATE_2, TWEEN_IN_OUT_SPLIT, TWEEN_IN_OUT_3, TWEEN_IN_OUT_EARLY_3, TWEEN_IN_OUT_LATE_3,
    TWEEN_IN_OUT_SPLIT_3, TWEEN_RUN_DOWN
};

struct Tween {
    float time;             /* 0x00 */
    float length;           /* 0x04 */
    int kind;               /* 0x08 */
    float split;            /* 0x0c part of the way at which the movement changes */
    float power;            /* 0x10 how far TWEEN_OVER_BY_POWER_2 goes over the last value */
};

extern "C" {
double pow(double, double);
float log10f(float);
float powf(float, float);
float fabsf(float);
extern const float RATE_MIN;     /* 0 */
extern const float RATE_MAX;     /* 1 */
}

static inline float Clamp(const float &value, const float &low, const float &high)
{
    return value < low ? low : value > high ? high : value;
}

/* A kind of -1 takes the one stored in the tween. */
extern "C" float TweenValue(Tween *self, const float *from, const float *to, const int *kindArg)
{
    float rate;

    if (*from == *to)
        return *from;
    if (self->time < 0.0f)
        self->time = 0.0f;
    else if (self->time > self->length)
        self->time = self->length;
    int kind = *kindArg == -1 ? self->kind : *kindArg;
    switch (kind) {
    case TWEEN_LINEAR:
        rate = self->time / self->length;
        break;
    case TWEEN_LINEAR_THEN_FASTER: {
        const float split = 0.8f;
        const float speed = 0.6f;
        if (self->time < split * self->length) {
            rate = speed * (self->time / self->length);
        } else {
            rate = speed * (self->time / self->length);
            rate += (float)((1.0f - speed) * (pow(self->time - split * self->length, 2.0) / pow((1.0f - split) * self->length, 2.0)));
        }
        break;
    }
    case TWEEN_LINEAR_THEN_SLOWER: {
        const float split = 0.6f;
        const float speed = 1.2f;
        if (self->time < split * self->length) {
            rate = speed * (self->time / self->length);
        } else {
            rate = speed * (self->time / self->length);
            rate -= (float)((speed - 1.0f) * (pow(self->time - split * self->length, 2.0) / pow((1.0f - split) * self->length, 2.0)));
        }
        break;
    }
    case TWEEN_IN_2:
        rate = pow(self->time, 2.0) / pow(self->length, 2.0);
        break;
    case TWEEN_OUT_2:
        rate = 1.0 - pow(self->length - self->time, 2.0) / pow(self->length, 2.0);
        break;
    case TWEEN_IN_3:
        rate = pow(self->time, 3.0) / pow(self->length, 3.0);
        break;
    case TWEEN_OUT_3:
        rate = 1.0 - pow(self->length - self->time, 3.0) / pow(self->length, 3.0);
        break;
    case TWEEN_THERE_AND_BACK_2: {
        float half = self->length / 2.0f;
        if (self->time <= half)
            rate = 1.0 - pow(half - self->time, 2.0) / pow(half, 2.0);
        else
            rate = 1.0 - pow(self->time - half, 2.0) / pow(half, 2.0);
        break;
    }
    case TWEEN_THERE_AND_BACK:
        if (self->time <= self->length / 2.0f)
            rate = self->time / (self->length / 2.0f);
        else
            rate = 1.0f - (self->time - self->length / 2.0f) / (self->length / 2.0f);
        break;
    case TWEEN_IN_OUT_HALF_2: {
        float half = self->length / 2.0f;
        if (self->time <= half) {
            rate = pow(self->time, 2.0) / pow(half, 2.0);
        } else {
            /* The original computes these two and does not use them. */
            double whole = pow(self->length, 2.0);
            double left = pow(self->length - self->time, 2.0);
            rate = 1.0 - pow(self->time - self->length / 2.0f, 2.0) / pow(self->length / 2.0f, 2.0);
        }
        break;
    }
    case TWEEN_BACK_THEN_ON_2: {
        float half = self->length / 2.0f;
        if (self->time <= half)
            rate = -(1.0 - pow(half - self->time, 2.0) / pow(half, 2.0));
        else
            rate = -1.0 + 2.0 * (pow(self->time - half, 2.0) / pow(half, 2.0));
        return *from + rate * (*to - *from);
    }
    case TWEEN_OVER_AND_BACK_2: {
        float half = self->length / 2.0f;
        if (self->time <= half)
            rate = 2.0 * (1.0 - pow(half - self->time, 2.0) / pow(half, 2.0));
        else
            rate = 2.0 - pow(self->time - half, 2.0) / pow(half, 2.0);
        return *from + rate * (*to - *from);
    }
    case TWEEN_BACK_THEN_ON: {
        float half = self->length / 2.0f;
        if (self->time <= half)
            rate = -(self->time / half);
        else
            rate = -1.0f + 2.0f * ((self->time - half) / half);
        return *from + rate * (*to - *from);
    }
    case TWEEN_BACK_THEN_ON_THIRD: {
        float third = self->length / 3.0f;
        if (self->time <= third)
            rate = -(self->time / third);
        else
            rate = -1.0f + 2.0f * ((self->time - third) / (2.0f * self->length / 3.0f));
        return *from + rate * (*to - *from);
    }
    case TWEEN_OVER_BY_POWER_2: {
        float half = self->length / 2.0f;
        if (self->time <= half)
            rate = self->power * (1.0 - pow(half - self->time, 2.0) / pow(half, 2.0));
        else
            rate = self->power - (self->power - 1.0f) * (pow(self->time - half, 2.0) / pow(half, 2.0));
        return *from + rate * (*to - *from);
    }
    case TWEEN_IN_OUT_2: {
        float half = self->length / 2.0f;
        if (self->time <= half)
            rate = 0.5 * (pow(self->time, 2.0) / pow(half, 2.0));
        else
            rate = 0.5 + 0.5 * (1.0 - pow(self->length - self->time, 2.0) / pow(half, 2.0));
        break;
    }
    case TWEEN_IN_OUT_EARLY_2:
        if (self->time <= 0.1f * self->length)
            rate = 0.1f * (pow(self->time, 2.0) / pow(0.1f * self->length, 2.0));
        else
            rate = 0.1f + 0.9f * (1.0 - pow(self->length - self->time, 2.0) / pow(0.9f * self->length, 2.0));
        break;
    case TWEEN_IN_OUT_LATE_2:
        if (self->time <= 0.9f * self->length)
            rate = 0.9f * (pow(self->time, 2.0) / pow(0.9f * self->length, 2.0));
        else
            rate = 0.9f + 0.1f * (1.0 - pow(self->length - self->time, 2.0) / pow(0.1f * self->length, 2.0));
        break;
    case TWEEN_IN_OUT_SPLIT:
        if (self->time <= self->length * self->split)
            rate = self->split * (pow(self->time, 3.0) / pow(self->length * self->split, 3.0));
        else
            rate = self->split
                + (1.0f - self->split) * (1.0 - pow(self->length - self->time, 3.0) / pow(self->length * (1.0f - self->split), 3.0));
        break;
    case TWEEN_IN_OUT_3: {
        float half = self->length / 2.0f;
        if (self->time <= half)
            rate = 0.5 * (pow(self->time, 3.0) / pow(half, 3.0));
        else
            rate = 0.5 + 0.5 * (1.0 - pow(self->length - self->time, 3.0) / pow(half, 3.0));
        break;
    }
    case TWEEN_IN_OUT_EARLY_3:
        if (self->time <= 0.1f * self->length)
            rate = 0.1f * (pow(self->time, 3.0) / pow(0.1f * self->length, 3.0));
        else
            rate = 0.1f + 0.9f * (1.0 - pow(self->length - self->time, 3.0) / pow(0.9f * self->length, 3.0));
        break;
    case TWEEN_IN_OUT_LATE_3:
        if (self->time <= 0.9f * self->length)
            rate = 0.9f * (pow(self->time, 3.0) / pow(0.9f * self->length, 3.0));
        else
            rate = 0.9f + 0.1f * (1.0 - pow(self->length - self->time, 3.0) / pow(0.1f * self->length, 3.0));
        break;
    case TWEEN_IN_OUT_SPLIT_3:
        if (self->time <= self->length * self->split)
            rate = self->split * (pow(self->time, 3.0) / pow(self->length * self->split, 3.0));
        else
            rate = self->split
                + (1.0f - self->split) * (1.0 - pow(self->length - self->time, 3.0) / pow(self->length * (1.0f - self->split), 3.0));
        break;
    case TWEEN_RUN_DOWN: {
        int steps = (int)(0.2f * self->length);
        float ratio = pow(10.0, (-log10f(fabsf(*to - *from) / self->length) - 4.0f) / (float)(steps - 1));
        float total = (self->length - (float)steps) * fabsf(*to - *from) / self->length
            + fabsf(*to - *from) / self->length * (1.0 - pow(ratio, steps)) / (1.0f - ratio);
        if (self->time <= self->length - (float)steps)
            rate = self->time / self->length * (fabsf(*to - *from) / total);
        else
            rate = ((self->length - (float)steps) * fabsf(*to - *from) / self->length
                + fabsf(*to - *from) / self->length * (1.0f - powf(0.85f, self->time - (self->length - (float)steps))) / 0.15f) / total;
        break;
    }
    default:
        return 0.0f;
    }
    rate = Clamp(rate, RATE_MIN, RATE_MAX);
    return *from + rate * (*to - *from);
}
