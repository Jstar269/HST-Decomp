/* HSTMATCH module=EBOOT.BIN start=0x0017970c end=0x00179718 symbol=FUN_0017970c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is a pointer, and the result is the address of a part of its object; exact match verified; names and types await human review. */

struct Part_0017970c {
    char pad00[0x10];
    int unk10[1];          /* 0x10 */
};

struct Unk_0017970c {
    char pad00[0x17c];
    struct Part_0017970c *unk17c; /* 0x17c */
};

int *FUN_0017970c(struct Unk_0017970c *self)
{
  return self->unk17c->unk10;
}
