/* HSTMATCH module=hstp_trans_main.prx start=0x0004f00c end=0x0004f17c symbol=FUN_0004f00c lang=c++ */
/* Reconstruction by an AI agent from src/eboot/tim2_create_0004e780.cpp and the disassembly (lane agy1224p5, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
/* Sets the texture registers of a TIM2 file's only picture for mip mapping. */

struct Tim2FileHeader {
    unsigned char id[4];
    unsigned char revision;
    unsigned char format;
    unsigned short Pictures;
    char reserved[8];
};

struct GsTex0 {
    unsigned int lo;
    unsigned int TFX_pad0 : 4;
    unsigned int TCC : 1;
    unsigned int TFX : 2;
    unsigned int hi_rest : 25;
};

struct GsTex1 {
    unsigned int LCM : 1;
    unsigned int pad01 : 1;
    unsigned int MXL : 3;
    unsigned int MMAG : 1;
    unsigned int MMIN : 3;
    unsigned int MTBA : 1;
    unsigned int pad10 : 9;
    unsigned int L : 2;
    unsigned int pad21 : 11;
    unsigned int K : 12;
    unsigned int pad44 : 20;
};

struct Tim2PictureHeader {
    char pad00[0x18];
    GsTex0 tex0;
    GsTex1 tex1;
    unsigned regs;
    unsigned texClut;
};

extern "C" {
extern const char DAT_0037638c[];
extern const char DAT_003763c8[];
extern const char DAT_00376440[];
extern const char DAT_0037644c[];
void FUN_0004efe0(const char *, ...);
int FUN_00060adc(Tim2FileHeader *src);
Tim2PictureHeader *FUN_00060bc0(Tim2FileHeader *src, int picture);
}

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_0004efe0(DAT_0037638c, text, DAT_003763c8, line); for (;;) {} } } while (0)


extern "C" Tim2FileHeader *FUN_0004f00c(Tim2FileHeader *src, int mxl)
{
    HST_ASSERT(mxl >= 0, DAT_00376440, 447);
    if (FUN_00060adc(src) == 1) {
        if (src->Pictures) {
            HST_ASSERT(src->Pictures == 1, DAT_0037644c, 453);
            Tim2PictureHeader *pic = FUN_00060bc0(src, 0);
            pic->tex0.TCC = 1;
            pic->tex0.TFX = 0;
            pic->tex1.MMAG = 1;
            pic->tex1.MMIN = 5;
            pic->tex1.L = 0;
            pic->tex1.K = 0xfc0;
            pic->tex1.LCM = 0;
            pic->tex1.MTBA = 0;
        }
    }
    return src;
}
