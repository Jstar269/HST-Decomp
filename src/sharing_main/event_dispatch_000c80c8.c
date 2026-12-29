/* HSTMATCH module=hstp_trans_main.prx start=0x000c80c8 end=0x000c8170 symbol=FUN_000c80c8 lang=c99 */
/* Clone of src/eboot/event_dispatch_000c482c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/online_game.h"

extern u32 DAT_003e1e04;
extern u32 DAT_003e1e84;
extern u32 FUN_000bdad0(u32);
extern int FUN_000e3144();

#define EVENT_STOP_MANAGER 0x13 /* same call the cleanup makes before deleting the manager */
#define EVENT_PEER_A 0x14
#define EVENT_PEER_B 0x19

/* Handles the three events this object reacts to; always returns 0. */
u32 FUN_000c80c8(OnlineGame *self,int event)
{
  int ready;

  switch (event) {
  case EVENT_STOP_MANAGER:
    if (DAT_003e1e04 != 0) {
      FUN_000bdad0(DAT_003e1e04);
    }
    break;
  case EVENT_PEER_A:
    ready = FUN_000e3144(DAT_003e1e84);
    if (ready != 0) {
      self->link->flag = 1;
    }
    break;
  case EVENT_PEER_B:
    ready = FUN_000e3144(DAT_003e1e84);
    if (ready != 0) {
      self->link->flag = 1;
    }
    break;
  }
  return 0;
}
