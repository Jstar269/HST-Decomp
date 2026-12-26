/* HSTMATCH module=hstp_trans_main.prx start=0x0023cb4c end=0x0023cc80 symbol=FUN_0023cb4c lang=c99 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h3, Claude Sonnet 5.6); exact match verified; names and types await human review. */
extern void FUN_00239f10(const char *, ...);
extern const char DAT_0039af44[], DAT_0039afa8[];
#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00239f10(DAT_0039af44, txt, DAT_0039afa8, line); for (;;) {} } } while (0)
extern const char DAT_0039b3a8[], DAT_0039b3e4[], DAT_0039b420[], DAT_0039b45c[];
struct G_0023cb4c { char pad[13568]; unsigned char t[1]; };
extern struct G_0023cb4c *DAT_003ea8e8;
unsigned char FUN_0023cb4c(int a, int b, int c, int d)
{
    HST_ASSERT(a >= 0 && (unsigned)a < 10, DAT_0039b3a8, 840);
    HST_ASSERT(b >= 0 && (unsigned)b < 6, DAT_0039b3e4, 841);
    HST_ASSERT(c >= 0 && (unsigned)c < 8, DAT_0039b420, 842);
    HST_ASSERT(d >= 0 && (unsigned)d < 8, DAT_0039b45c, 843);
    int j = d + 37072;
    return DAT_003ea8e8->t[b * 64 + c * 8 + a * 384 + j];
}
