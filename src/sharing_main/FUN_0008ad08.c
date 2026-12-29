/* HSTMATCH module=hstp_trans_main.prx start=0x0008ad08 end=0x0008ade4 symbol=FUN_0008ad08 lang=c99 rodata=0x002ce790 */
/* Clone of src/eboot/FUN_00089648.c (hstclone.py tag ds1011s2): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): describe the event cases using the session count and typed event flags; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/member_session.h"

typedef struct EventTarget {
  char pad00[0x59];
  u8 unk59;       /* 0x59 cleared by events 8, 13 and 14 */
  char pad5a[0xe];
  u8 unk68;       /* 0x68 cleared by event 13 when the global flag is set */
  char pad69[0x98 - 0x69];
  u32 unk98;      /* 0x98 passed to a function on event 18 */
  char pad9c[4];
  u32 unka0;      /* 0xa0 passed to a function on event 18 */
} EventTarget;

extern u8 DAT_003e19f8;
extern MemberSession * DAT_003e1e04;
extern void FUN_00125188();
extern void FUN_00206ee4();
extern void FUN_002c7700();

/* Event handler: reacts to the event ids 4, 8, 13, 14 and 18, ignores the rest of 0..24; always returns 0. */
u32 FUN_0008ad08(EventTarget *self,unsigned int event)
{
  switch(event) {
  case 4:
    if (DAT_003e19f8 != 0) {
      if ((DAT_003e1e04 != 0) && (2 >= DAT_003e1e04->prev_count)) {
        FUN_002c7700(0,0x28);
      }
      else {
        FUN_002c7700(0,0x26);
      }
    }
    break;
  case 8:
    self->unk59 = 0;
    break;
  case 13:
    self->unk59 = 0;
    if (DAT_003e19f8 != 0) {
      self->unk68 = 0;
    }
    break;
  case 14:
    self->unk59 = 0;
    break;
  case 18:
    FUN_00125188(self->unk98);
    FUN_00206ee4(self->unka0);
    break;
  case 0: case 1: case 2: case 3:
  case 5: case 6: case 7:
  case 9: case 10: case 11: case 12:
  case 15: case 16: case 17:
  case 19: case 20: case 21: case 22: case 23: case 24:
    break;
  }
  return 0;
}
