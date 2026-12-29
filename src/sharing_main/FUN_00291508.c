/* HSTMATCH module=hstp_trans_main.prx start=0x00291508 end=0x00291514 symbol=FUN_00291508 */
/* Clone of src/eboot/FUN_00280094.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the text is returned, as the caller uses it, and the option values are an array indexed by their kind; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (tool not recorded; early session work from before provenance notes were recorded; it may have started from Ghidra pseudocode); exact match verified; names and types await human review. */

extern const char *FUN_00263df4(int kind, int value);

/* Text of the value of option 4. */
const char *FUN_00291508(const int *options)
{
  return FUN_00263df4(4, options[4]);
}
