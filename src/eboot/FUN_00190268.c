/* HSTMATCH module=EBOOT.BIN start=0x00190268 end=0x00190288 symbol=FUN_00190268 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is a pointer to 0x34-byte entries, and the result is the address of one; exact match verified; names and types await human review. */

struct Entry {
    char unk00[0x34];
};

struct Unk_00190268 {
    char pad00[0x34];
    struct Entry *entries;    /* 0x34 */
};

struct Entry *FUN_00190268(struct Unk_00190268 *self, int index)
{
  return &self->entries[index];
}
