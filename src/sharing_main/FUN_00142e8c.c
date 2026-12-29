/* HSTMATCH module=hstp_trans_main.prx start=0x00142e8c end=0x00142ed8 symbol=FUN_00142e8c lang=c99 data=0x00382bf0 */
/* Clone of src/eboot/FUN_00137840.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* CourtMgr_LoadAreaClip: data/court/<name>/setting/cNN_areaclip.csv; see docs/DATA-TABLES.md Data: its string literals (1 strings, 0x382bf0-0x002db9b9) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
/* Ghidra pseudocode (hstgen.py tag s128a) corrected by an AI agent: readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/court.h"

extern u32 DAT_003e95e4;
extern void FUN_000143b0();
extern void FUN_0014cc34();

void FUN_00142e8c(Court *court)
{
  u8 path[256];
  
  FUN_000143b0(path,"data/court/%s/setting/c%02d_areaclip.csv",DAT_003e95e4,
               court->mode);
  FUN_0014cc34(&court->vptr1,0,path);
}
