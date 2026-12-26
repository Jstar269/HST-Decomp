/* HSTMATCH module=hstp_trans_main.prx start=0x00161898 end=0x001619a0 symbol=FUN_00161898 lang=c++ */
/* Clone of src/eboot/rand_range_001553c8.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s25, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
struct RandCmd {
    char pad00[8];
    int id;
    int lo;
    int hi;
};

extern "C" {
int FUN_0001342c(RandCmd *self, int *param);
void FUN_00158b2c(int *param);
void FUN_0015bb68(char *fmt, int value, int lo, int hi, int id);
int *FUN_00157e10(int key, int id);
extern unsigned char DAT_003e9630;
extern char DAT_00383fc0[];
}

static inline float Scale(float a, float b)
{
    return a * b;
}

extern "C" int FUN_00161898(RandCmd *self, int *param)
{
    int key = *param;
    int seed = FUN_0001342c(self, param);
    float lo = (float)self->lo;
    float rnd = (float)((((unsigned)(seed * 0x343fd) + 0x269ec3) >> 16) & 0x7fff) * 3.0517578e-05f;
    int value = (int)(lo + Scale((float)(self->hi + 1) - lo, rnd));
    if (DAT_003e9630 != 0) {
        FUN_00158b2c(param);
        FUN_0015bb68(DAT_00383fc0, value, self->lo, self->hi, self->id);
    }
    *FUN_00157e10(key, self->id) = value;
    return 0;
}
