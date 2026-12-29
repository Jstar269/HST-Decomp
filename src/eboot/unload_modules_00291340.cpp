/* HSTMATCH module=EBOOT.BIN start=0x00291340 end=0x00291434 symbol=FUN_00291340 lang=c++ */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): a plain loop over the ids, bool result of the unload step; exact match verified; names and types await human review. */
/* Unloads every module whose id is in DAT_0034a7fc[] and clears the table; false when one of them failed. */
extern "C" {
extern unsigned char DAT_0034a7f8;   /* set while the modules are loaded */
extern int DAT_0034a7fc[];           /* their ids, 0 after the last one */
extern const char DAT_002ff4e4[];    /* "ERROR: sceKernelStopModule(): 0x%08x\n" */
extern const char DAT_002ff50c[];    /* "ERROR: sceKernelUnloadModule(): 0x%08x\n" */
void FUN_0028fb44(const char *, int);
int FUN_002b7800(int);
int FUN_002b7808(int, int, int, int, int);
}

/* Stops, then unloads one module. */
static inline bool StopUnload(int id)
{
    int result = FUN_002b7808(id, 0, 0, 0, 0);
    if (result < 0) {
        FUN_0028fb44(DAT_002ff4e4, result);
        return false;
    }
    result = FUN_002b7800(id);
    if (result < 0) {
        FUN_0028fb44(DAT_002ff50c, result);
        return false;
    }
    return true;
}

extern "C" int FUN_00291340(void)
{
    if (!DAT_0034a7f8)
        return true;
    bool ok = true;
    /* The game compares the index with the id itself: a module id is larger than any index, the 0 at the end is not. */
    for (int i = 0; i < DAT_0034a7fc[i]; i++) {
        ok = ok && StopUnload(DAT_0034a7fc[i]);
        DAT_0034a7fc[i] = 0;
    }
    DAT_0034a7f8 = 0;
    return ok;
}
