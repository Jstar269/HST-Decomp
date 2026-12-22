/* HSTMATCH module=EBOOT.BIN start=0x001f7584 end=0x001f76e4 symbol=FUN_001f7584 lang=c++ helpers=FUN_001ef3f8@0x001ef3f8-0x001ef424 rodata=0x002c9118 */
extern "C" {
extern char DAT_002eeb48[];
extern char DAT_002eeb54[];
extern char DAT_002eeb60[];
extern char DAT_002eeb74[];
}
extern "C" {
static void FUN_001ef3f8(...)
{
}
}

extern "C" int FUN_001f7584(int total, int span, unsigned int mode)
{
    float denominator;
    float step;
    float rate;
    float factor;
    int span_plus_nine = span + 9;

    denominator = (float)span_plus_nine;
    step = 24.0f / denominator;
    rate = 75.0f / (float)total;
    factor = 1.0f;
    switch (mode) {
    case 0: factor = 0.1f; break;
    case 1: factor = 0.2f; break;
    case 2: factor = 0.3f; break;
    case 3: factor = 0.8f; break;
    case 4: factor = 1.0f; break;
    case 5: factor = 1.5f; break;
    default: break;
    }

    FUN_001ef3f8(DAT_002eeb48, span);
    FUN_001ef3f8(DAT_002eeb54, (double)factor);
    FUN_001ef3f8(DAT_002eeb60, (double)step);
    FUN_001ef3f8(DAT_002eeb74, (double)rate);

    return (int)(10000.0f * (factor * (1.0f / (step + rate))));
}
// NEAR 4: span + 9 uses a3 instead of t0, and the jump-table base fixup and index shift swap order.
// 2026-12-05: forwarding span to the same-file logger reduces 17 to 8 differences; evaluating rate
// before assigning factor reduces 8 to 4. Twelve valid permutations of the four calculations tested;
// a signed mode leaves the 4-word residual unchanged. Earlier ruled out: outer mode guard, Step helper.
// improved by lane terraflex-20261205 (unreviewed): 17 -> 4 differing words
