/* HSTMATCH module=hstp_trans_main.prx start=0x0001e7ac end=0x0001eb84 symbol=FUN_0001e7ac lang=c++ */
/* Reconstruction by an AI agent: port of pad_use_idle_0001ebd4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Makes the game read a pad that nobody touches: selects the idle pad and clears it with the constant empty one.
   FUN_0001eb84 selects the real pad again, pad_update_0001deb4.cpp fills it. */
#include "hst/vec4_math.h"

/* State of one button since the last update. */
enum ButtonState {
    BUTTON_UP = -2,
    BUTTON_RELEASED = -1,
    BUTTON_PRESSED = 0,
    BUTTON_HELD = 1
};

struct ButtonStates {
    ButtonState select : 2;             /* 0x00 bit 0 of the buttons, and so on */
    ButtonState bit1 : 2;
    ButtonState bit2 : 2;
    ButtonState start : 2;
    ButtonState up : 2;
    ButtonState right : 2;
    ButtonState down : 2;
    ButtonState left : 2;
    ButtonState triggerL : 2;
    ButtonState triggerR : 2;
    ButtonState bit10 : 2;
    ButtonState bit11 : 2;
    ButtonState triangle : 2;
    ButtonState circle : 2;
    ButtonState cross : 2;
    ButtonState square : 2;
    ButtonState stickUp : 2;            /* 0x04 */
    ButtonState stickRight : 2;
    ButtonState stickDown : 2;
    ButtonState stickLeft : 2;
    ButtonState stick2Up : 2;
    ButtonState stick2Right : 2;
    ButtonState stick2Down : 2;
    ButtonState stick2Left : 2;
};

struct Pad {
    bool enabled;                       /* 0x00 */
    int delay;                          /* 0x04 updates without a new stick position */
    unsigned char unk08;
    int unk0c;
    int unk40[16] __attribute__((aligned(64)));     /* 0x40 */
    unsigned held;                      /* 0x80 */
    unsigned ignored;                   /* 0x84 buttons that do not count until they are released */
    ButtonStates states;                /* 0x88 */
    float stickX;                       /* 0x90 */
    float stickY;                       /* 0x94 */
    float stick2X;                      /* 0x98 */
    float stick2Y;                      /* 0x9c */
    Vec4 direction;                     /* 0xa0 */
    Vec4 direction2;                    /* 0xb0 */
};

extern "C" {
extern Pad *DAT_003751d4;               /* pad that the game reads */
extern Pad DAT_003b9040;                /* the idle pad */
extern const Pad DAT_002cb240;          /* an empty pad */
}

extern "C" void FUN_0001e7ac()
{
    DAT_003751d4 = &DAT_003b9040;
    DAT_003b9040 = DAT_002cb240;
}
