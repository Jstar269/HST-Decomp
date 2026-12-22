/* HSTMATCH module=EBOOT.BIN start=0x00052a44 end=0x00052ac8 symbol=FUN_00052a44 lang=c99 */
unsigned int *FUN_00052a44(unsigned int *dst, const unsigned int *src)
{
    unsigned int *d = dst + 1;
    const unsigned int *s = src;
    const unsigned int *end = src + 16;
    dst[0] = 0x3a000000u;
    do {
        d[0] = (s[0] >> 8) | 0x3b000000u;
        d[1] = (s[1] >> 8) | 0x3b000000u;
        d[2] = (s[2] >> 8) | 0x3b000000u;
        d += 3;
        s += 4;
    } while (s != end);
    return d;
}
// near miss from lane pilot-hst8-haiku (unreviewed)
