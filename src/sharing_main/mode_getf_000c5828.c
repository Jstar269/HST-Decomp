/* HSTMATCH module=hstp_trans_main.prx start=0x000c5828 end=0x000c58a8 symbol=FUN_000c5828 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Codex, gpt-6.3-astra): documented how the current mode selects one of three float values; exact match verified; names and types await human review. */
extern void FUN_000c56fc();
extern const char DAT_0037c3e0[], DAT_0037c40c[], DAT_0037c414[];
#define HST_ASSERT(cond, line) do { if (!(cond)) { FUN_000c56fc(DAT_0037c3e0, DAT_0037c40c, DAT_0037c414, line); for (;;) {} } } while (0)
extern int DAT_0037c3dc;
extern float DAT_003ea628, DAT_003ea630, DAT_003ea638;
float FUN_000c5828(void)
{
    switch (DAT_0037c3dc) {
    case 1: return DAT_003ea628;
    case 0: return DAT_003ea630;
    case 2: return DAT_003ea638;
    default: HST_ASSERT(0, 100);
    }
}
