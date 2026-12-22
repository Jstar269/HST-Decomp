/* HSTMATCH module=EBOOT.BIN start=0x00052ac8 end=0x00052b4c symbol=FUN_00052ac8 lang=c99 */
unsigned int *FUN_00052ac8(unsigned int *dst, const unsigned int *src)
{
    int i = 1;
    const unsigned int *end = src + 12;
    dst[0] = 0x40000000u;
    do {
        dst[i] = (src[0] >> 8) | 0x41000000u;
        dst[i + 1] = (src[1] >> 8) | 0x41000000u;
        dst[i + 2] = (src[2] >> 8) | 0x41000000u;
        i += 3;
        src += 4;
    } while (src != end);
    return dst + i;
}
// near miss from lane pilot-hst8-haiku (unreviewed)
