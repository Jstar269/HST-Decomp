/* HSTMATCH module=EBOOT.BIN start=0x001e5a9c end=0x001e5ac4 symbol=FUN_001e5a9c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
extern int FUN_00222b48(int);
struct Unk_001e5a9c {
    char pad0[0x1954];
    int unk1954;
};
int FUN_001e5a9c(struct Unk_001e5a9c *self)
{
  int p = self->unk1954;
  if (!p) return 0;
  return FUN_00222b48(p);
}
