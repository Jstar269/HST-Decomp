/* HSTMATCH module=hstp_trans_main.prx start=0x001e7d7c end=0x001e7d88 symbol=FUN_001e7d7c lang=c99 */
/* Clone of src/eboot/FUN_001d9cc4.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is a pointer, and the result is the address of a part of its object; exact match verified; names and types await human review. */

struct Part_001e7d7c {
    char pad00[0x290];
    int unk290[1];         /* 0x290 */
};

struct Unk_001e7d7c {
    char pad00[0x3c];
    struct Part_001e7d7c *unk3c; /* 0x3c */
};

int *FUN_001e7d7c(struct Unk_001e7d7c *self)
{
  return self->unk3c->unk290;
}
