/* HSTMATCH module=EBOOT.BIN start=0x0019083c end=0x00190848 symbol=FUN_0019083c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is a pointer, and the result is the address of a part of its object; exact match verified; names and types await human review. */

struct Part_0019083c {
    char pad00[0x284];
    int unk284[1];         /* 0x284 */
};

struct Unk_0019083c {
    char pad00[0x3c];
    struct Part_0019083c *unk3c; /* 0x3c */
};

int *FUN_0019083c(struct Unk_0019083c *self)
{
  return self->unk3c->unk284;
}
