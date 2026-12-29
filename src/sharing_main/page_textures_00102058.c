/* HSTMATCH module=hstp_trans_main.prx start=0x00102058 end=0x001022b8 symbol=FUN_00102058 lang=c99 */
/* Reconstruction by an AI agent (port of its twin src/eboot/page_textures_000fc91c.c, which began as Ghidra pseudocode); corrected by an AI agent (Claude Code, claude-opus-5-6): the bank as a TextBank and the names through its lookup TextGet; exact match verified; names and types await human review. */
#define HST_TEXT_BANK_SHARING
#include "hst/text_bank_lookup.h"

extern char DAT_003e3380;
extern TextBank DAT_003e3390;
extern char DAT_003e3384[];
extern char DAT_003e33a0[];
extern char DAT_003e3520[];
extern char DAT_003e36a0[];
extern char DAT_003e3820[];
extern void *DAT_0037f18c;
extern void *DAT_0037f190;
extern void *DAT_0037f194;
extern void *DAT_0037f198;
extern int DAT_003eaaac;
extern void FUN_00000f74(void *, void (*)(void), void *);
extern void FUN_00110adc(void *, int);
extern void *FUN_001a4bcc(int, const char *, int, void *);
extern void FUN_001022b8(void);

/* Takes the loaded text file `data` into the bank and sets four messages: the first four texts of group 0, each put into
   a buffer of its own by 0x1a4bcc. */
void FUN_00102058(int data)
{
    if (DAT_003e3380 == 0) {
        DAT_003e3390.ownsBuffer = 0;
        DAT_003e3390.loaded = 0;
        FUN_00000f74(&DAT_003e3390, FUN_001022b8, DAT_003e3384);
        DAT_003e3380 = 1;
    }
    FUN_00110adc(&DAT_003e3390, data);

    DAT_0037f18c = FUN_001a4bcc(DAT_003eaaac, TextGet(&DAT_003e3390, 0, 0), 0x180, DAT_003e33a0);
    DAT_0037f190 = FUN_001a4bcc(DAT_003eaaac, TextGet(&DAT_003e3390, 0, 1), 0x180, DAT_003e3520);
    DAT_0037f194 = FUN_001a4bcc(DAT_003eaaac, TextGet(&DAT_003e3390, 0, 2), 0x180, DAT_003e36a0);
    DAT_0037f198 = FUN_001a4bcc(DAT_003eaaac, TextGet(&DAT_003e3390, 0, 3), 0x180, DAT_003e3820);
}
