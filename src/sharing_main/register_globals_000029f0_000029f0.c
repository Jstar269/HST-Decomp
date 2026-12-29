/* HSTMATCH module=hstp_trans_main.prx start=0x000029f0 end=0x00002a14 symbol=FUN_000029f0 lang=c99 */
/* Clone of src/eboot/register_globals_000029f0.c (hstclone.py tag c064507): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): named the two linker symbols apart in place of a compiler switch; exact match verified; names and types await human review. */
/* Runs the static constructors and registers the exception data. The last two arguments have the same value in
   this module; that they are two symbols of the linker is inferred from the disassembly, and both names are ours. */
typedef void (*InitFunc)(void);

extern InitFunc DAT_003b00f0[];      /* first static constructor */
extern InitFunc DAT_003b01a4[];      /* end of the static constructors */
extern char ExceptionInfo[];         /* DAT_003b32e0 */
extern char ExceptionBase[];         /* the same address */
extern void FUN_00000f98(InitFunc *first, InitFunc *last, void *info, void *base);

void FUN_000029f0(void)
{
    FUN_00000f98(DAT_003b00f0, DAT_003b01a4, ExceptionInfo, ExceptionBase);
}
