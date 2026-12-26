/* HSTMATCH module=hstp_trans_main.prx start=0x0001deb4 end=0x0001e6b0 symbol=FUN_0001deb4 lang=c++ */
/* Reconstruction by an AI agent: port of pad_update_0001e268.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Read the controller: stick position, stick direction as a vector, the buttons with eight more bits for the stick
   directions, and for every button whether it went down, went up, or stayed as it was. */
#define HST_SHARING_MAIN
#include "hst/types.h"
#include "hst/vec4_math.h"

/* Game bits next to the buttons of the PSP: the two that the system keeps for itself move up to bits 27 and 28. */
enum {
    CTRL_BIT_13 = 0x2000,
    CTRL_BIT_14 = 0x4000,
    STICK_UP = 0x10000,
    STICK_RIGHT = 0x20000,
    STICK_DOWN = 0x40000,
    STICK_LEFT = 0x80000,
    STICK2_UP = 0x100000,
    STICK2_RIGHT = 0x200000,
    STICK2_DOWN = 0x400000,
    STICK2_LEFT = 0x800000
};

struct ControllerData {
    u16 buttons;
    u8 stickX;
    u8 stickY;
};

struct Pad {
    bool enabled;               /* 0x00 */
    int delay;                  /* 0x04 updates without a new stick position */
    char pad08[0x78];
    unsigned held;              /* 0x80 */
    unsigned ignored;           /* 0x84 buttons that do not count until they are released */
    unsigned states;            /* 0x88 two bits for each button */
    unsigned stickStates;       /* 0x8c */
    float stickX;               /* 0x90 */
    float stickY;               /* 0x94 */
    float stick2X;              /* 0x98 */
    float stick2Y;              /* 0x9c */
    Vec4 direction;             /* 0xa0 */
    Vec4 direction2;            /* 0xb0 */
};

extern "C" {
extern ControllerData DAT_003b9110;
void FUN_00048bfc(Vec4 *out, const Vec4 *v);    /* normalize in the xz plane */
}

static inline int CenterAxis(u8 value)
{
    return value - (value > 128) - 127;
}

static inline float ScaleAxis(int value)
{
    if ((value < 0 ? -value : value) < 64)
        return 0.0f;
    return (value - (value < 0 ? -1 : 1) * 64) / 63.0f;
}

/* -2 up, -1 released now, 0 pressed now, 1 held */
static inline int ButtonState(unsigned now, unsigned before)
{
    return (s8)((now & 1) << 1 | (before & 1)) - 2;
}

static inline float Abs(float v)
{
    return v < 0.0f ? -v : v;
}

extern "C" void FUN_0001deb4(Pad *self)
{
    if (!self->enabled)
        return;

    if (self->delay != 0) {
        self->delay--;
    } else {
        int x = CenterAxis(DAT_003b9110.stickX);
        int y = CenterAxis(DAT_003b9110.stickY);
        self->stickX = ScaleAxis(x);
        self->stickY = ScaleAxis(y);
        self->stick2X = 0.0f;
        self->stick2Y = 0.0f;

        float right = x / 127.0f;
        float forward = -y / 127.0f;
        Vec4 direction;
        if (right || forward) {
            Vec4 unit;
            Vec4 v;
            v.x = right;
            v.y = 0.0f;
            v.z = forward;
            v.w = 0.0f;
            FUN_00048bfc(&unit, &v);
            direction = unit;
        } else {
            direction.x = 0.0f;
            direction.y = 0.0f;
            direction.z = 1.0f;
            direction.w = 0.0f;
        }
        forward = Abs(forward);
        right = Abs(right);
        float length = right > forward ? right : forward;
        length = length <= 64.0f / 127.0f ? 0.0f : (length - 64.0f / 127.0f) / (63.0f / 127.0f);
        self->direction = direction * length;
        self->direction2.x = 0.0f;
        self->direction2.y = 0.0f;
        self->direction2.z = 0.0f;
        self->direction2.w = 0.0f;
    }

    unsigned buttons = DAT_003b9110.buttons;
    unsigned before = self->held;
    unsigned now = (buttons & ~(CTRL_BIT_13 | CTRL_BIT_14)) | ((buttons & CTRL_BIT_13) != 0) << 14;
    now |= ((buttons & CTRL_BIT_14) != 0) << 13;
    now |= (self->stickY < 0.0f) << 16 | (self->stickX > 0.0f) << 17 | (self->stickY > 0.0f) << 18
           | (self->stickX < 0.0f) << 19 | (self->stick2Y < 0.0f) << 20 | (self->stick2X > 0.0f) << 21
           | (self->stick2Y > 0.0f) << 22 | (self->stick2X < 0.0f) << 23;

    if (self->ignored) {
        self->ignored &= now;
        now &= ~self->ignored;
        if (self->ignored & (STICK_UP | STICK_RIGHT | STICK_DOWN | STICK_LEFT)) {
            if ((self->stickY < 0.0f && (self->ignored & STICK_UP))
                || (self->stickY > 0.0f && (self->ignored & STICK_DOWN)))
                self->stickY = 0.0f;
            if ((self->stickX < 0.0f && (self->ignored & STICK_LEFT))
                || (self->stickX > 0.0f && (self->ignored & STICK_RIGHT)))
                self->stickX = 0.0f;
        }
        if (self->ignored & (STICK2_UP | STICK2_RIGHT | STICK2_DOWN | STICK2_LEFT)) {
            if ((self->stick2Y < 0.0f && (self->ignored & STICK2_UP))
                || (self->stick2Y > 0.0f && (self->ignored & STICK2_DOWN)))
                self->stick2Y = 0.0f;
            if ((self->stick2X < 0.0f && (self->ignored & STICK2_LEFT))
                || (self->stick2X > 0.0f && (self->ignored & STICK2_RIGHT)))
                self->stick2X = 0.0f;
        }
    }
    self->held = now;

    unsigned states = 0;
    unsigned previous = before;
    for (int i = 0, shift = 0; i < 16; i++, shift += 2) {
        states |= (ButtonState(now, previous) & 3) << shift;
        now >>= 1;
        previous >>= 1;
    }
    self->states = states;

    states = 0;
    now = self->held >> 16;
    previous = before >> 16;
    for (int i = 0, shift = 0; i < 8; i++, shift += 2) {
        states |= (ButtonState(now, previous) & 3) << shift;
        now >>= 1;
        previous >>= 1;
    }
    self->stickStates = states;
}
