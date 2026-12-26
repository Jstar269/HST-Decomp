/* HSTMATCH module=hstp_trans_main.prx start=0x0023a198 end=0x0023a2b0 symbol=FUN_0023a198 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h3, Claude Sonnet 5.6); exact match verified; names and types await human review. */
extern "C" void FUN_00239f10(const char *, ...);
extern "C" const char DAT_0039af44[], DAT_0039afa8[];
#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00239f10(DAT_0039af44, txt, DAT_0039afa8, line); for (;;) {} } } while (0)
extern "C" const char DAT_0039aff4[], DAT_0039b02c[], DAT_0039b058[];
struct E_0023a198 { unsigned char b[20]; };
struct G_0023a198 { char pad[0x3d00]; E_0023a198 e[1025]; };
extern "C" G_0023a198 *DAT_003ea8e8;
extern "C" void FUN_0023a198(int i, int first, int second, int k, int which)
{
    HST_ASSERT(i >= 0 && i <= 1024, DAT_0039aff4, 134);
    HST_ASSERT(first >= 0 && first < 7, DAT_0039b02c, 135);
    HST_ASSERT(k >= 0 && k < 5, DAT_0039b058, 136);
    int x;
    int y;
    if (which == 1) {
        x = 10;
        y = 15;
    } else {
        x = 0;
        y = 5;
    }
    int m = x + k;
    int n = y + k;
    DAT_003ea8e8->e[i].b[m] = first;
    DAT_003ea8e8->e[i].b[n] = second;
}
