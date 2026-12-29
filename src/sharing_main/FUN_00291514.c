/* HSTMATCH module=hstp_trans_main.prx start=0x00291514 end=0x00291520 symbol=FUN_00291514 lang=c99 */
/* Clone of src/eboot/FUN_002800a0.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the text is returned, as the caller uses it, and the option values are an array indexed by their kind; exact match verified; names and types await human review. */

extern const char *FUN_00263df4(int kind, int value);

/* Text of the value of option 5. */
const char *FUN_00291514(const int *options)
{
  return FUN_00263df4(5, options[5]);
}
