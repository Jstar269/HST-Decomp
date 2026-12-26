/* HSTMATCH module=hstp_trans_main.prx start=0x001bd5f8 end=0x001bd730 symbol=FUN_001bd5f8 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_table.h"

extern u32 DAT_003eaac8;
extern u8 DAT_003b7ebc;
extern char DAT_00390f48[];
extern char DAT_00390f64[];
extern char DAT_00390f80[];
extern char DAT_00390e3c[];
extern char DAT_00390f9c[];
extern char DAT_00390e78[];
extern int DAT_0038d214[];
extern int DAT_0038d21c[];
extern int DAT_0038d224[];
extern int DAT_0038d238[];
extern u32 FUN_0001342c(void);
extern void FUN_0001c5f4(void *, const char *);
extern void FUN_0001c73c(void *);
extern void FUN_001be0d0(SlotTable *, const int *, int, int);
extern void FUN_001be964(SlotTable *, int, int, int, int);
extern void FUN_001bd5cc(const char *, const char *, const char *, int);

void FUN_001bd5f8(SlotTable *table, unsigned int mode)
{
  DAT_003eaac8 = FUN_0001342c();
  FUN_0001c5f4(&DAT_003b7ebc, DAT_00390f48);
  FUN_001be0d0(table, DAT_0038d214, 2, 0);
  FUN_0001c73c(&DAT_003b7ebc);
  FUN_0001c5f4(&DAT_003b7ebc, DAT_00390f64);
  FUN_001be0d0(table, DAT_0038d21c, 2, 0);
  FUN_0001c73c(&DAT_003b7ebc);
  FUN_0001c5f4(&DAT_003b7ebc, DAT_00390f80);
  FUN_001be0d0(table, DAT_0038d224, 5, 0);
  if (mode >= 4) {
    FUN_001bd5cc(DAT_00390e3c, DAT_00390f9c, DAT_00390e78, 2356);
    for (;;) {
    }
  }
  FUN_001be964(table, DAT_0038d238[mode], 0, 0, 0);
  FUN_0001c73c(&DAT_003b7ebc);
}
