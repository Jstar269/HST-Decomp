/* HSTMATCH module=EBOOT.BIN start=0x001c5044 end=0x001c5084 symbol=FUN_001c5044 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is passed on without a cast; exact match verified; names and types await human review. MATCH-PENDING matching idiom: a switch with one case where an if would do. */

typedef struct Obj {
    char pad00[0xc4];
    int phase;                /* 0xc4 */
    char padc8[0x16c - 0xc8];
    int unk16c;               /* 0x16c */
} Obj;

extern void FUN_001c5ed0(Obj *self);

/* In phase 2, and while unk16c is 0, destroys the three sub-items. */
void FUN_001c5044(Obj *self)
{
  if (self->unk16c == 0) {
    switch (self->phase) {
    case 2:
      FUN_001c5ed0(self);
      break;
    }
  }
}
