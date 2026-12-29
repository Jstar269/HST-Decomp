/* HSTMATCH module=EBOOT.BIN start=0x001a49f4 end=0x001a4a0c symbol=FUN_001a49f4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is an array of pointers to numbers; exact match verified; names and types await human review. */

struct Unk_001a49f4 {
    char pad000[0x384];
    int **courts;             /* 0x384 */
};

int FUN_001a49f4(struct Unk_001a49f4 *self, int index)
{
  return *self->courts[index];
}
