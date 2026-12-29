/* HSTMATCH module=EBOOT.BIN start=0x0028007c end=0x00280088 symbol=FUN_0028007c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the text is returned, as the caller uses it, and the option values are an array indexed by their kind; exact match verified; names and types await human review. */

extern const char *FUN_00253974(int kind, int value);

/* Text of the value of option 2. */
const char *FUN_0028007c(const int *options)
{
  return FUN_00253974(2, options[2]);
}
