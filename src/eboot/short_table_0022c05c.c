/* HSTMATCH module=EBOOT.BIN start=0x0022c05c end=0x0022c07c symbol=FUN_0022c05c lang=c99 */
/* Reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): index the global short table; exact match verified; names and types await human review. */
typedef struct Setup {
    char pad00[0xd4e6];
    short values[];
} Setup;

extern Setup *DAT_003415a8;

short FUN_0022c05c(int idx)
{
    return DAT_003415a8->values[idx];
}
