/* HSTMATCH module=hstp_trans_main.prx start=0x001d33dc end=0x001d341c symbol=FUN_001d33dc lang=c99 */
/* Clone of src/eboot/guarded_dispatch_001c5044.c (hstclone.py tag u5cr3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is passed on without a cast; exact match verified; names and types await human review. MATCH-PENDING matching idiom: a switch with one case where an if would do. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

typedef struct Obj {
    char pad00[0xc4];
    int phase;                /* 0xc4 */
    char padc8[0x16c - 0xc8];
    int unk16c;               /* 0x16c */
} Obj;

extern void FUN_001d429c(Obj *self);

/* In phase 2, and while unk16c is 0, destroys the three sub-items. */
void FUN_001d33dc(Obj *self)
{
  if (self->unk16c == 0) {
    switch (self->phase) {
    case 2:
      FUN_001d429c(self);
      break;
    }
  }
}
