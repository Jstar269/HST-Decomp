/* HSTMATCH module=EBOOT.BIN start=0x0022bfcc end=0x0022c02c symbol=FUN_0022bfcc lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): use the embedded setup table as the default buffer; exact match verified; names and types await human review. */
#include "hst/slot_block.h"

extern SetupData *DAT_003415a8;
extern int FUN_001bfbe8(void *buf, int v);
extern int FUN_001c02e0(void *buf, int idx, int v);

int FUN_0022bfcc(int idx, int v, SetupTable *buf)
{
    int val = v;

    if (buf == 0)
        buf = &DAT_003415a8->table;
    if (idx == 16)
        return FUN_001bfbe8(buf, val);
    return (unsigned)(((unsigned char)FUN_001c02e0(buf, idx, val)) - 4) < 2;
}
