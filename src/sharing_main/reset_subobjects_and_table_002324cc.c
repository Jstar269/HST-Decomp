/* HSTMATCH module=hstp_trans_main.prx start=0x002324cc end=0x002325d0 symbol=FUN_002324cc lang=c99 */
/* Clone of src/eboot/reset_subobjects_and_table_00222f58.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s512a) corrected by an AI agent: typed subobject access in loop, block-scoped counter/pointer in clear loops; readability pass; exact match verified; names and types await human review. */

#include "hst/types.h"
#include "hst/prize_display.h"

#define PRIZE_STATE_ACTIVE 100

extern PrizeRow *DAT_003f3598;
extern PrizeRow *DAT_003f359c;
extern void FUN_00108dac(void);
extern void FUN_002325d0(void);

/* Switch to the active state: reset the pane positions and scale, then hide every row of both row tables. */
void FUN_002324cc(PrizeDisplay *self)
{
  int i;
  
  self->active = 0;
  if (self->alt_layout == 0) {
    FUN_002325d0();
  }
  else {
    self->state = PRIZE_STATE_ACTIVE;
    for (i = 0; i < PRIZE_PANE_COUNT; i++) {
      if (self->panes[i] != 0) {
        if (i == 0) {
          self->panes[i]->x = self->base_x;
          self->panes[i]->y = self->base_y;
        }
        self->panes[i]->scale = 1.0f;
      }
    }

    FUN_00108dac();
    
    {
      int j = 0;
      PrizeRow *row = DAT_003f3598;
      do {
        row[0].shown = 0;
        row[1].shown = 0;
        row[2].shown = 0;
        row[3].shown = 0;
        row[4].shown = 0;
        row[5].shown = 0;
        row[6].shown = 0;
        j = j + 8;
        row[7].shown = 0;
        row = row + 8;
      } while (j < PRIZE_ROW_COUNT);
    }

    {
      int j = 0;
      PrizeRow *row = DAT_003f359c;
      do {
        row[0].shown = 0;
        row[1].shown = 0;
        row[2].shown = 0;
        row[3].shown = 0;
        row[4].shown = 0;
        row[5].shown = 0;
        row[6].shown = 0;
        j = j + 8;
        row[7].shown = 0;
        row = row + 8;
      } while (j < PRIZE_ROW_COUNT);
    }
  }
}
