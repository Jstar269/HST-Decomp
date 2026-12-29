/* HSTMATCH module=EBOOT.BIN start=0x00280094 end=0x002800a0 symbol=FUN_00280094 */
/* Reconstruction by an AI agent (tool not recorded; early session work from before provenance notes were recorded; it may have started from Ghidra pseudocode); corrected by an AI agent (Claude Code, claude-opus-5-6): the text is returned, as the caller uses it, and the option values are an array indexed by their kind; exact match verified; names and types await human review. */

extern const char *FUN_00253974(int kind, int value);

/* Text of the value of option 4. */
const char *FUN_00280094(const int *options)
{
  return FUN_00253974(4, options[4]);
}
