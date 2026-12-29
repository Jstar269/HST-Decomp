/* HSTMATCH module=hstp_trans_main.prx start=0x0020a63c end=0x0020a6c0 symbol=FUN_0020a63c lang=c99 */
/* Clone of src/eboot/prepare_float_callback_001fbf24.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2) corrected by an AI agent: typed the callback argument order across the integer and floating register banks and corrected the byte and short accesses; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"

/* Descriptor record: only the halfword of flag bits is read. */
typedef struct DescRec {
    char pad00[0xe];
    unsigned short flags;   /* 0x0e */
} DescRec;

typedef struct Callback {
    char pad00[0x70];
    DescRec *desc;          /* 0x70 */
    int handle;             /* 0x74 */
    void *target;           /* 0x78 */
    unsigned char disabled; /* 0x7c */
} Callback;

extern void FUN_00105470(int, int);
extern void FUN_000f3588(float, float, float, void *, DescRec *, int, int,
                         float, float);
extern void FUN_00108aec(void *);

/* Updates the handle from the disabled flag, then (with a target and no low flag bits set) calls
   FUN_000f3588 with unit scales; finishes with FUN_00108aec. */
void FUN_0020a63c(Callback *self)
{
    FUN_00105470(self->handle,
                 ((self->disabled != 0) ^ 1));
    if (self->target != 0 &&
        ((self->desc->flags & 3) == 0)) {
        FUN_000f3588(0.0f, 0.0f, 1.0f,
                     self->target, self->desc, 0, 0,
                     1.0f, 1.0f);
    }
    FUN_00108aec(self);
}
