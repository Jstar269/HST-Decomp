/* HSTMATCH module=hstp_trans_main.prx start=0x0019d04c end=0x0019d058 symbol=FUN_0019d04c lang=c99 */
/* Clone of src/eboot/FUN_0019083c.c (hstclone.py tag x23): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is a pointer, and the result is the address of a part of its object; exact match verified; names and types await human review. */

struct Part_0019d04c {
    char pad00[0x284];
    int unk284[1];         /* 0x284 */
};

struct Unk_0019d04c {
    char pad00[0x3c];
    struct Part_0019d04c *unk3c; /* 0x3c */
};

int *FUN_0019d04c(struct Unk_0019d04c *self)
{
  return self->unk3c->unk284;
}
