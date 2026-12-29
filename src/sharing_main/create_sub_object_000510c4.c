/* HSTMATCH module=hstp_trans_main.prx start=0x000510c4 end=0x00051138 symbol=FUN_000510c4 lang=c99 */
/* Clone of src/eboot/create_sub_object_000507b0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane dsn2, DeepSeek V4.1 Flash (Freebuff)); names and types await human review. */

extern char DAT_003769ac[];

extern void *FUN_0003a0b0(void *self);
extern unsigned int *FUN_0003cb18(void *block);
extern void FUN_0003cb28(void *slot, void *p);
extern void FUN_0004efe0(char *msg);
extern int FUN_0005121c(void *self);

typedef struct Owner {
  char pad00[0x1a00c];
  void *block;      /* 0x1a00c block created by FUN_0003a0b0 */
} Owner;

/* Creates the owner's block (reports an error and hangs when that fails), writes 0xcb000000 into the item FUN_0003cb18 returns and registers the following address. */
int FUN_000510c4(Owner *self)
{
  void *block;
  unsigned int *command;

  block = FUN_0003a0b0(self);
  self->block = block;
  if (!block) {
    FUN_0004efe0(DAT_003769ac);
    for (;;) {
    }
  }
  command = FUN_0003cb18(block);
  *command = 0xcb000000;
  FUN_0003cb28(self->block, command + 1);
  return FUN_0005121c(self);
}
