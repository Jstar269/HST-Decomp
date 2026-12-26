/* HSTMATCH module=EBOOT.BIN start=0x00049244 end=0x000492b8 symbol=FUN_00049244 lang=c99 */
/* Reconstruction by an AI agent from the disassembly (Claude Code, Opus 5.5); exact match verified; names and types await human review. */
extern int DAT_002d0734, DAT_002d072c;
extern void FUN_002b78e8(int h);
extern void FUN_00000a00(void *p);

#define HANDLE_NONE (-1) /* value stored once a handle is released */

/* Deleting destructor: release the two global handles and reset them, free the object when n > 0. */
void *FUN_00049244(void *p, short n)
{
  if (p) {
    FUN_002b78e8(DAT_002d0734);
    DAT_002d0734 = HANDLE_NONE;
    FUN_002b78e8(DAT_002d072c);
    DAT_002d072c = HANDLE_NONE;
    if (n > 0)
      FUN_00000a00(p);
  }
  return p;
}
