/* HSTMATCH module=hstp_trans_main.prx start=0x0001c984 end=0x0001ca74 symbol=FUN_0001c984 lang=c99 */
/* Clone of src/eboot/huffman_decode_0001cd38.c: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224m1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
/* Decodes `size` bytes of Huffman-coded data: a table looked up with 10 bits, and codes that carry the byte itself. Written new from the
   disassembly, without a look at the earlier source. */
typedef struct {
    unsigned char bits;
    unsigned char sym;
} HuffEntry;

typedef struct {
    unsigned int buf;
    int count;
} BitBuf;

static inline unsigned short Peek16(BitBuf *bb, const unsigned short **in)
{
    if (bb->count < 16) {
        bb->buf |= (unsigned int)(*(*in)++) << bb->count;
        bb->count += 16;
    }
    return (unsigned short)bb->buf;
}

static inline void SkipBits(BitBuf *bb, int n)
{
    bb->buf >>= n;
    bb->count -= n;
}

extern const unsigned short *FUN_0001c8ac(const unsigned short *src, HuffEntry *table);

void FUN_0001c984(unsigned char *dst, const unsigned short *src, unsigned int size)
{
    HuffEntry table[1024];
    unsigned char *end;
    BitBuf bb;

    src = FUN_0001c8ac(src, table);
    end = dst + size;
    bb.buf = 0;
    bb.count = 0;

    while (dst < end) {
        HuffEntry *e = &table[Peek16(&bb, &src) & 0x3ff];
        if (e->bits <= 10) {
            *dst++ = e->sym;
            SkipBits(&bb, e->bits);
        } else {
            SkipBits(&bb, 10);
            *dst++ = (unsigned char)Peek16(&bb, &src);
            SkipBits(&bb, 8);
        }
    }
}
