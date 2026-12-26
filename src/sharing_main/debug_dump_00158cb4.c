/* HSTMATCH module=hstp_trans_main.prx start=0x00158cb4 end=0x00158d44 symbol=FUN_00158cb4 lang=c99 helpers=FUN_00157280@0x00157280-0x001572ac */
/* Clone of src/eboot/debug_dump_0014d1cc.c (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (wip near miss FUN_00158cb4_near as hint); exact match verified; the empty variadic log stub FUN_00157280 is a same-file static placed by helpers=; matching idiom: the debug flag is tested twice (nested), as retail's two beqz do; names and types await human review. */
extern unsigned char DAT_003e9630;
extern char DAT_003836b8[];
extern char DAT_003836c4[];
extern char DAT_003836c8[];
extern char DAT_003836cc[];

static void FUN_00157280(...) { }

int FUN_00158cb4(int param_1, int *param_2)
{
  int i;
  if (DAT_003e9630 != 0) {
    if (DAT_003e9630 != 0) {
      FUN_00157280(DAT_003836b8);
      for (i = 0; i < param_2[6] + 1; i++) {
        FUN_00157280(DAT_003836c4);
      }
    }
    FUN_00157280(DAT_003836c8);
  }
  FUN_00157280(*(int *)(param_1 + 8));
  FUN_00157280(DAT_003836cc);
  return 0;
}
