/* HSTMATCH module=hstp_trans_main.prx start=0x001a5b34 end=0x001a5c44 symbol=FUN_001a5b34 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
struct OskObj {
    char pad00[0x7c];
    int state;
};

extern "C" {
extern unsigned char DAT_003eaab0;
extern const char DAT_0038904c[];
extern const char DAT_00389078[];
extern const char DAT_00389080[];
extern const char DAT_0038908c[];
extern const char DAT_003890ac[];
int FUN_002c7a70(void);
int FUN_002c79d0(void);
void FUN_001a5b08(const char *, ...);
void FUN_001a5c44(OskObj *, int);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_001a5b08(DAT_0038904c, txt, DAT_00389080, line); for (;;) {} } } while (0)

extern "C" void FUN_001a5b34(OskObj *self)
{
    DAT_003eaab0 = 0;
    switch (self->state) {
    case 0:
        break;
    case 1: {
        int st = FUN_002c7a70();
        if (st != 0) {
            switch (st) {
            case 1:
                break;
            case 2:
                DAT_003eaab0 = 1;
                break;
            case 3:
                HST_ASSERT(FUN_002c79d0() == 0, DAT_00389078, 215);
                break;
            case 4:
                break;
            default:
                FUN_001a5b08(DAT_0038908c, st);
                HST_ASSERT(false, DAT_003890ac, 225);
                break;
            }
        } else {
            FUN_001a5c44(self, 0);
        }
        break;
    }
    }
}
