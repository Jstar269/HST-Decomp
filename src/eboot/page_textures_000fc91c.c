/* HSTMATCH module=EBOOT.BIN start=0x000fc91c end=0x000fcb7c symbol=FUN_000fc91c lang=c99 */
/* Reconstruction by an AI agent, from Ghidra pseudocode; corrected by an AI agent (Claude Code, claude-opus-5-6): the bank as a TextBank and the names through its lookup TextGet; exact match verified; names and types await human review. */
#include "hst/text_bank_lookup.h"

extern char DAT_0033a040;
extern TextBank DAT_0033a050;
extern char DAT_0033a044[];
extern char DAT_0033a060[];
extern char DAT_0033a1e0[];
extern char DAT_0033a360[];
extern char DAT_0033a4e0[];
extern void *DAT_002d836c;
extern void *DAT_002d8370;
extern void *DAT_002d8374;
extern void *DAT_002d8378;
extern int DAT_0034176c;
extern void FUN_00000f74(void *, void (*)(void), void *);
extern void FUN_0010ad1c(void *, int);
extern void *FUN_00198278(int, const char *, int, void *);
extern void FUN_000fcb7c(void);

/* Takes the loaded text file `data` into the bank and sets four messages: the first four texts of group 0, each put into
   a buffer of its own by 0x198278. */
void FUN_000fc91c(int data)
{
    if (DAT_0033a040 == 0) {
        DAT_0033a050.ownsBuffer = 0;
        DAT_0033a050.loaded = 0;
        FUN_00000f74(&DAT_0033a050, FUN_000fcb7c, DAT_0033a044);
        DAT_0033a040 = 1;
    }
    FUN_0010ad1c(&DAT_0033a050, data);

    DAT_002d836c = FUN_00198278(DAT_0034176c, TextGet(&DAT_0033a050, 0, 0), 0x180, DAT_0033a060);
    DAT_002d8370 = FUN_00198278(DAT_0034176c, TextGet(&DAT_0033a050, 0, 1), 0x180, DAT_0033a1e0);
    DAT_002d8374 = FUN_00198278(DAT_0034176c, TextGet(&DAT_0033a050, 0, 2), 0x180, DAT_0033a360);
    DAT_002d8378 = FUN_00198278(DAT_0034176c, TextGet(&DAT_0033a050, 0, 3), 0x180, DAT_0033a4e0);
}
