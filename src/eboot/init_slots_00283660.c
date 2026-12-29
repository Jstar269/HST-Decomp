/* HSTMATCH module=EBOOT.BIN start=0x00283660 end=0x00283874 symbol=FUN_00283660 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: recovered loop order and slot initialization branches; readability pass; corrected by an AI agent (Claude Code, claude-opus-5-6): plain loops over the slots and the players of AdhocNet, the reset as an inline function; exact match verified; names and types await human review. */

#include "hst/types.h"
#include "hst/adhoc_net.h"

#define SLOT_COUNT 4
#define SLOT_ID_COUNT 4

/* The id words of a slot are set in a loop that is not unrolled. */
#pragma opt_unroll_loops off

/* 0x458-byte slot state; the objects named unkNN are reset by helper calls (their extents run up to the next field). */
typedef struct SlotState {
  int ids[SLOT_ID_COUNT];   /* 0x000 reset to -1 */
  int unk10;                /* 0x010 reset to -1 */
  u8 unk14;                 /* 0x014 */
  char pad15[3];
  char unk18[0x28];         /* 0x018 */
  char unk40[0xcc];         /* 0x040 */
  u8 unk10c;                /* 0x10c */
  char pad10d[0x12d - 0x10d];
  u8 inUse;                 /* 0x12d zero: the slot may be set up; set to 1 afterwards */
  char pad12e[0x144 - 0x12e];
  u32 unk144;               /* 0x144 */
  char unk148[0x10];        /* 0x148 */
  char unk158[8];           /* 0x158 */
  char unk160[0xcc];        /* 0x160 */
  u8 unk22c;                /* 0x22c */
  char pad22d[0x280 - 0x22d];
  char unk280[0xcc];        /* 0x280 */
  u8 unk34c;                /* 0x34c */
  char pad34d[0x458 - 0x34d];
} SlotState;                /* size 0x458 */

typedef struct SlotOwner {
  char pad000[0x615];
  u8 unk615;                /* 0x615 */
  char pad616[0x62c - 0x616];
  u32 unk62c;               /* 0x62c */
  char pad630[0x940 - 0x630];
  SlotState slot[SLOT_COUNT]; /* 0x940 */
} SlotOwner;

extern AdhocNet * DAT_00338ac4;
extern char * DAT_003415a8;
extern void FUN_000133f4(u32);
extern u32 FUN_0001342c(void);
extern void * FUN_0008d0cc(void *, void *);
extern void * FUN_0008d0e4(void *, void *);
extern void FUN_0008d114(void *);
extern void FUN_0008d2ec(void *);
extern int FUN_000bd378(void *, void *, int);
extern int FUN_000bd480(void *, int, void *, int);
extern u32 FUN_002b78f8(void);

/* Resets a slot to its start-up state and seeds its random word. */
static inline void ResetSlot(SlotState *s)
{
    u32 k;
    for (k = 0; k < SLOT_ID_COUNT; k++)
        s->ids[k] = -1;
    s->unk10 = -1;
    s->unk14 = 0;
    FUN_0008d114(s->unk18);
    FUN_0008d2ec(s->unk40);
    s->unk10c = 0;
    FUN_0008d2ec(s->unk160);
    FUN_0008d2ec(s->unk280);
    s->unk22c = 0;
    s->unk34c = 0;
    FUN_0008d0e4(s->unk148, DAT_003415a8 + 4);
    FUN_0008d0cc(s->unk158, DAT_003415a8 + 0x18);
    s->inUse = 1;
    FUN_000133f4(FUN_002b78f8());
    s->unk144 = FUN_0001342c();
}

/* For each of the four slots that the adhoc table marks present and that is not in use yet, loads it (own slot
   or remote slot) and, on success, resets it. */
void FUN_00283660(SlotOwner *self)
{
    int i;
    for (i = 0; i < SLOT_COUNT; i++) {
        if (DAT_00338ac4->peer[i].on && !self->slot[i].inUse) {
            if (i == DAT_00338ac4->unk198) {
                if ((u8)FUN_000bd378(DAT_00338ac4, &self->slot[i], sizeof(SlotState))) {
                    ResetSlot(&self->slot[i]);
                    self->unk615 = 1;
                    FUN_000133f4(FUN_002b78f8());
                    self->unk62c = FUN_0001342c();
                }
            } else {
                if ((u8)FUN_000bd480(DAT_00338ac4, i, &self->slot[i], sizeof(SlotState)))
                    ResetSlot(&self->slot[i]);
            }
        }
    }
}
