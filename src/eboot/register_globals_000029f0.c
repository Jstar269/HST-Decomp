/* HSTMATCH module=EBOOT.BIN start=0x000029f0 end=0x00002a14 symbol=FUN_000029f0 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): named the two linker symbols apart in place of a compiler switch; exact match verified; names and types await human review. */
/* Runs the static constructors and registers the exception data. The last two arguments have the same value in
   this module; that they are two symbols of the linker is inferred from the disassembly, and both names are ours. */
typedef void (*InitFunc)(void);

extern InitFunc DAT_00306e24[];      /* first static constructor */
extern InitFunc DAT_00306ed8[];      /* end of the static constructors */
extern char ExceptionInfo[];         /* DAT_0030a010 */
extern char ExceptionBase[];         /* the same address */
extern void FUN_00000f98(InitFunc *first, InitFunc *last, void *info, void *base);

void FUN_000029f0(void)
{
    FUN_00000f98(DAT_00306e24, DAT_00306ed8, ExceptionInfo, ExceptionBase);
}
