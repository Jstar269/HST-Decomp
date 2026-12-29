/* HSTMATCH module=hstp_trans_main.prx start=0x00003088 end=0x000030a8 symbol=FUN_00003088 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the string is a parameter again and is passed to the callee; exact match verified; names and types await human review. */

struct StringRep;

struct StringRef {
    char pad0[8];
    const char *text;       /* 0x08 */
};

extern const struct StringRef *FUN_000030a8(const struct StringRep *self);

const char *FUN_00003088(const struct StringRep *self)
{
  return FUN_000030a8(self)->text;
}
