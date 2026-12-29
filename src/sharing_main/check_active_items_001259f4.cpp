/* HSTMATCH module=hstp_trans_main.prx start=0x001259f4 end=0x00125b30 symbol=FUN_001259f4 lang=c++ */
/* Clone of src/eboot/check_active_items_0011a820.cpp (hstclone.py tag s10170158a3r1s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): use TrackController and its AllReady, and test the job in an inline function; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#pragma inline_depth(8)
#define TRACK_ITEM_COUNT 27

/* The tracks of an item set. */
struct TrackList {
  TrackController *item[TRACK_ITEM_COUNT];
  TrackController *&operator[](unsigned index) { return item[index]; }
};

typedef struct TrackItems {
  char pad00[0x44];
  u8 waiting;              /* 0x44 set while an active item is not ready */
  char pad45[3];
  TrackList items; /* 0x48 */
  u8 active[TRACK_ITEM_COUNT];             /* 0xb4 */

  bool AllReady() {
    for (int i = 0; i < TRACK_ITEM_COUNT; i++) {
      if (active[i] != 0 && !items[i]->AllReady()) return false;
    }
    return true;
  }
} TrackItems;

extern "C" int DAT_003e1f60;
extern "C" int FUN_00100ccc(int);

/* Whether the job `handle` is still running. */
static inline bool IsBusy(int handle) { return !FUN_00100ccc(handle); }

/* Whether the item set waits for one of its active tracks or for the job; the waiting mark is cleared once all tracks are ready. */
extern "C" bool FUN_001259f4(TrackItems *self)
{
  bool waiting = false;
  if (self->waiting != 0) {
    waiting = !self->AllReady();
    if (!waiting) self->waiting = 0;
  }
  bool busy = false;
  if (DAT_003e1f60 != 0 && IsBusy(DAT_003e1f60)) busy = true;
  return waiting | busy;
}
