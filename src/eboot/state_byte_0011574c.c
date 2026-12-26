/* HSTMATCH module=EBOOT.BIN start=0x0011574c end=0x00115788 symbol=FUN_0011574c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Sub { char pad[0x6d]; unsigned char v; };
struct Obj { char pad[0x58]; struct Sub *sub; char pad1[0x68 - 0x5c]; int st; char pad2[0x7d - 0x6c]; unsigned char v; };
int FUN_0011574c(struct Obj *self) { switch (self->st) { case 3: case 4: return self->v; } return self->sub->v; }
