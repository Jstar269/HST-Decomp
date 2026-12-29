/* HSTMATCH module=hstp_trans_main.prx start=0x002914fc end=0x00291508 symbol=FUN_002914fc lang=c99 */
/* Clone of src/eboot/FUN_00280088.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the text is returned, as the caller uses it, and the option values are an array indexed by their kind; exact match verified; names and types await human review. */

extern const char *FUN_00263df4(int kind, int value);

/* Text of the value of option 3. */
const char *FUN_002914fc(const int *options)
{
  return FUN_00263df4(3, options[3]);
}
