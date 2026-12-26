/* HSTMATCH module=EBOOT.BIN start=0x001553c8 end=0x001554d0 symbol=FUN_001553c8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s25, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
struct RandCmd {
    char pad00[8];
    int id;
    int lo;
    int hi;
};

extern "C" {
int FUN_0001342c(RandCmd *self, int *param);
void FUN_0014d044(int *param);
void FUN_0014fd94(char *fmt, int value, int lo, int hi, int id);
int *FUN_0014c384(int key, int id);
extern unsigned char DAT_003402f0;
extern char DAT_002dcad8[];
}

static inline float Scale(float a, float b)
{
    return a * b;
}

extern "C" int FUN_001553c8(RandCmd *self, int *param)
{
    int key = *param;
    int seed = FUN_0001342c(self, param);
    float lo = (float)self->lo;
    float rnd = (float)((((unsigned)(seed * 0x343fd) + 0x269ec3) >> 16) & 0x7fff) * 3.0517578e-05f;
    int value = (int)(lo + Scale((float)(self->hi + 1) - lo, rnd));
    if (DAT_003402f0 != 0) {
        FUN_0014d044(param);
        FUN_0014fd94(DAT_002dcad8, value, self->lo, self->hi, self->id);
    }
    *FUN_0014c384(key, self->id) = value;
    return 0;
}
