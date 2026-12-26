/* HSTMATCH module=EBOOT.BIN start=0x00049094 end=0x00049194 symbol=FUN_00049094 lang=c++ */
/* Reconstruction by an AI agent: port of bgtask_end_00048e38.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

extern "C" {
void FUN_00050d8c(void *, int);
int FUN_002b7910(int sema, int signal);
int FUN_002b7928(int sema, int signal, void *timeout);
int FUN_002b7940(int sema, int signal);
int FUN_002b79a8(int thid);
extern unsigned char DAT_002d0730; /* finished */
extern unsigned char DAT_00311140; /* running */
extern int DAT_002d072c;
extern int DAT_002d0734;
extern int DAT_002d0738;
extern char DAT_00311170[];
}

extern "C" int FUN_00049094(int wait)
{
  if (DAT_002d0730) {
    return 1;
  }
  if (DAT_00311140) {
    if (wait) {
      FUN_00050d8c(DAT_00311170, 0);
      FUN_002b7910(DAT_002d072c, 1);

      FUN_002b7928(DAT_002d0734, 1, 0);

      FUN_002b7928(DAT_002d072c, 1, 0);
    } else {
      int sema = DAT_002d0734;
      sema = FUN_002b7940(sema, 1) == 0 ? sema : -1;
      if (DAT_002d0734 != sema) {
        return 0;
      }
    }
    DAT_00311140 = 0;
  }
  if (FUN_002b79a8(DAT_002d0738) != 0) {
    return 0;
  }
  DAT_002d0738 = -1;
  DAT_002d0730 = 1;
  return 1;
}
