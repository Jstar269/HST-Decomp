/* HSTMATCH module=hstp_trans_main.prx start=0x00138ca8 end=0x00138d08 symbol=FUN_00138ca8 lang=c99 data=0x00381ec8 */
/* Clone of src/eboot/FUN_0012d7a8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* LobbyStage_GetSeCsvPath: data/lobby/<name>/setting/lNN_rNN_se.csv; see docs/DATA-TABLES.md Data: its string literals (1 strings, 0x381ec8-0x002dad7d) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
/* Ghidra pseudocode (hstgen.py tag s128b) corrected by an AI agent: readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/lobby_stage.h"

extern void FUN_000143b0();
extern char * FUN_000661a8();

/* Write the path of the stage's SE csv into dest. */
void FUN_00138ca8(LobbyStage *self,char *dest)
{
  char *folder;
  
  folder = FUN_000661a8(self->names,self->lobby,0);
  FUN_000143b0(dest,"data/lobby/%s/setting/l%02d_r%02d_se.csv",folder,
               self->lobby + 1,self->room + 1);
}
