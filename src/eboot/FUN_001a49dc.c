/* HSTMATCH module=EBOOT.BIN start=0x001a49dc end=0x001a49f4 symbol=FUN_001a49dc lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is an array of pointers to numbers; exact match verified; names and types await human review. */

struct Unk_001a49dc {
    char pad000[0x378];
    int **prizes;             /* 0x378 */
};

int FUN_001a49dc(struct Unk_001a49dc *self, int index)
{
  return *self->prizes[index];
}
