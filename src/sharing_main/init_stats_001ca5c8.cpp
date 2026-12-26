/* HSTMATCH module=hstp_trans_main.prx start=0x001ca5c8 end=0x001ca7f4 symbol=FUN_001ca5c8 lang=c++ */
/* Clone of src/eboot/init_stats_001bc7e0.cpp (hstclone.py tag c1222e0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/stat_record.h"
struct Stats {
    unsigned char a, b;
    int total, values[5];
    float rate;
    StatRecord record;
    char padc0[0x2004 - 0xc0];
    int scores[32];
    int unk2084, unk2088, unk208c;
    char pad2090[0x3c];
};
extern "C" {
    extern unsigned DAT_003ba2c8;
    void *FUN_000114c0(void *, int, unsigned);
    void FUN_001ca530(void *, int);
}
inline int randomScore()
{
    DAT_003ba2c8 = DAT_003ba2c8 * 214013 + 2531011;
    int value = (DAT_003ba2c8 >> 16) & 32767;
    return value % 20000 + 2000;
}
extern "C" void FUN_001ca5c8(Stats *s, int init)
{
    if (init) {
        s->a = 1;
        s->b = 1;
        s->total = 99999;
        for (int j = 0; j < 5; ++j)
            s->values[j] = 9999;
        s->rate = 20.0f;
        s->unk2084 = 100;
        s->unk208c = 99999;
        for (int i = 0; i < 19; ++i)
            s->scores[i] = randomScore();
        FUN_001ca530(&s->record, init);
    } else {
        FUN_000114c0(s, 0, sizeof(*s));
        s->rate = 5.0f;
    }
}
