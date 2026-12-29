/* HSTMATCH module=EBOOT.BIN start=0x001d9cc4 end=0x001d9cd0 symbol=FUN_001d9cc4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is a pointer, and the result is the address of a part of its object; exact match verified; names and types await human review. */

struct Part_001d9cc4 {
    char pad00[0x290];
    int unk290[1];         /* 0x290 */
};

struct Unk_001d9cc4 {
    char pad00[0x3c];
    struct Part_001d9cc4 *unk3c; /* 0x3c */
};

int *FUN_001d9cc4(struct Unk_001d9cc4 *self)
{
  return self->unk3c->unk290;
}
