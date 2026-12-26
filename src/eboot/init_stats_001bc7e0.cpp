/* HSTMATCH module=EBOOT.BIN start=0x001bc7e0 end=0x001bca0c symbol=FUN_001bc7e0 lang=c++ */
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
    extern unsigned DAT_00310fc8;
    void *FUN_000114c0(void *, int, unsigned);
    void FUN_001bc748(void *, int);
}
inline int randomScore()
{
    DAT_00310fc8 = DAT_00310fc8 * 214013 + 2531011;
    int value = (DAT_00310fc8 >> 16) & 32767;
    return value % 20000 + 2000;
}
extern "C" void FUN_001bc7e0(Stats *s, int init)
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
        FUN_001bc748(&s->record, init);
    } else {
        FUN_000114c0(s, 0, sizeof(*s));
        s->rate = 5.0f;
    }
}
