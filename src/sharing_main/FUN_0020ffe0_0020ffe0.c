/* HSTMATCH module=hstp_trans_main.prx start=0x0020ffe0 end=0x00210050 symbol=FUN_0020ffe0 lang=c99 */
/* Clone of src/eboot/FUN_00201810_00201810.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: typed the helper parameters and passed the first field by address; readability pass; exact match verified; names and types await human review. */
#include "hst/menu_rec.h"

extern void FUN_0022687c(void *rec, int x0, int y0, int x1, int y1, int steps);
extern void FUN_002268dc(void *rec, u32 colorNoAlpha, u32 color, int steps);

/* The menu object's record array starts at 0x718. */
typedef struct MenuRecs {
  char pad00[0x718];
  Rec8c recs[MENU_REC_COUNT];
} MenuRecs;

/* Starts the entrance moves of records 0 and 2 and the color fade of record 8. */
void FUN_0020ffe0(MenuRecs *obj)
{
  FUN_0022687c(&obj->recs[0], obj->recs[0].x - 0xf0, obj->recs[0].y,
               obj->recs[0].x, obj->recs[0].y, 6);
  FUN_0022687c(&obj->recs[2], obj->recs[2].x, obj->recs[2].y + 0x88,
               obj->recs[2].x, obj->recs[2].y, 6);
  FUN_002268dc(&obj->recs[8], obj->recs[8].color & 0xffffff, obj->recs[8].color, 6);
}
