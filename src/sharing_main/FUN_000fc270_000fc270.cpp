/* HSTMATCH module=hstp_trans_main.prx start=0x000fc270 end=0x000fc33c symbol=FUN_000fc270 lang=c++ */
/* Clone of src/eboot/FUN_000f6b7c_000f6b7c.cpp (hstclone.py tag u3r1s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the types of the function that draws the slots, the shaking as a member function; exact match verified; names and types await human review. MATCH-PENDING matching idiom: Shake(), which only this function uses, tests the used flag a second time, as retail does; nothing between the two tests changes it. */
#include "hst/types.h"

#define SLOT_COUNT 32

extern "C" u32 FUN_0001342c();

/* The pictures that effect_slots_draw (0x000fc33c) draws. */
struct Kind {
    char pad00[0x8];
    float shake;        /* 0x08 how far the picture shakes */
};

struct Slot {
    unsigned char used; /* 0x00 */
    int kind;           /* 0x04 */
    char pad08[0x28];
    int time;           /* 0x30 counts down */
    char pad34[0x4];
    u32 seed;           /* 0x38 of the shake */
    char pad3c[0x4];
};

struct SlotSet {
    char pad00[0x30];
    Slot slot[SLOT_COUNT];  /* 0x30 */
    Kind **kinds;           /* 0x830 */

    /* Gives a picture that shakes a new place every other time. */
    void Shake(u32 i)
    {
        if (slot[i].used && kinds[slot[i].kind]->shake > 0.0f && slot[i].time % 2 == 0)
            slot[i].seed = FUN_0001342c();
    }
};

/* Counts the pictures down, shakes the ones that are still shown and frees the others. */
extern "C" void FUN_000fc270(SlotSet *self)
{
    for (u32 i = 0; i < SLOT_COUNT; i++) {
        if (self->slot[i].used) {
            if (self->slot[i].time > 0) {
                self->slot[i].time--;
                self->Shake(i);
            } else {
                self->slot[i].used = 0;
            }
        }
    }
}
