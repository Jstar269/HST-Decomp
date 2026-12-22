/* HSTMATCH module=EBOOT.BIN start=0x000f1c7c end=0x000f1ffc symbol=FUN_000f1c7c lang=c++ */
/* MATCH-PENDING matching idiom: shared object and widget declarations still need one canonical home. */
struct Widget {
    virtual void unk0();
    virtual void setMode(int);
    virtual void unk2();
    virtual void unk3();
    virtual void setColor(unsigned);
};
struct Child {
    char unk00[0x78];
    float value;
};
struct State {
    char unk00[0x54];
    Child *child;
    char unk58[0x10];
    Widget *widget;
    char unk6c[8];
    int counter;
    unsigned char unk78;
    unsigned char unk79;
    char unk7a[2];
    float value;
    char unk80[4];
    float low;
    float high;
    char unk8c[4];
    float target;
    float current;
};
extern "C" {
extern float DAT_002d7834;
extern int DAT_002d7838;
void FUN_0010e5b8(Widget *, int, int, int, int, int, int, int);
void FUN_00103480(State *);
void FUN_00103128(State *);
float fabsf(float);
}

static inline void setState(State *self, float time)
{
    float limit;
    if (time > 2.0f) {
        self->widget->setMode(0);
        FUN_0010e5b8(self->widget, 0, 0, (int)time, 7, 0, 0, 3);
        limit = self->high;
    } else {
        self->widget->setMode(1);
        limit = self->high;
    }
    if (time >= limit)
        self->widget->setColor(0x80673376);
    else if (time >= self->low)
        self->widget->setColor(0x8000427f);
    else
        self->widget->setColor(0x801a1c75);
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

extern "C" void FUN_000f1c7c(State *self)
{
    if (!self->unk78 && self->value > 0.0f) {
        if (self->current < self->target) {
            float value = clamp(self->current + DAT_002d7834,
                                DAT_002d7838, self->target);
            self->current = value;
            setState(self, value);
        } else if (self->current > self->target) {
            float value = clamp(self->current - DAT_002d7834,
                                self->target, self->current);
            self->current = value;
            setState(self, value);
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
        self->child->value = self->value;
        FUN_00103480(self);
    }
    FUN_00103128(self);
    ++self->counter;
}
// Byte-exact, but State and Widget describe the same objects as the existing
// 0x000f1b6c / 0x000f1b38 sources. Their existing declarations cannot be
// changed in this lane; reconcile the shared declarations before installation.
// The 0x000ede98 approach helper and 0x000f1b6c state setter explain the
// inlined operations. Calling approach with self->value rather than the
// cached oldValue produces the retail FP allocation without artificial code.
// near miss from lane terraflex-20261205 (unreviewed)
