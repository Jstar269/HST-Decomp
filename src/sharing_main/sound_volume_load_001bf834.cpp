/* HSTMATCH module=hstp_trans_main.prx start=0x001bf834 end=0x001bfb44 symbol=FUN_001bf834 lang=c++ */
/* Reconstruction by an AI agent: port of sound_volume_load_001b1810.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

#define SOUND_COUNT 474
#define MOVIE_COUNT 4

extern "C" {
extern char DAT_003b0388[];
extern char DAT_00391324[];
extern char DAT_0039133c[];
extern char DAT_00391354[];
extern char DAT_00391358[];
extern char DAT_00391364[];
extern char DAT_0039136c[];
extern char DAT_0039137c[];
extern char DAT_003913a0[];
extern char DAT_003913d4[];
extern char DAT_003913ec[];
extern char DAT_00391418[];
extern const char *DAT_002d5f44[SOUND_COUNT];
extern float DAT_0038ca8c[SOUND_COUNT];
extern float DAT_0038d1f4[MOVIE_COUNT];
void FUN_00065884(void *);
void FUN_000658cc(void *, int);
void FUN_0008d97c(void *);
void FUN_0006778c(void *, int);
int FUN_00066260(void *, const char *, int, int, char *);
int FUN_00065fa4(void *);
void FUN_00066384(void *);
float FUN_0006682c(void *, int, const char *);
const char *FUN_00066958(void *, int, const char *);
int FUN_00014934(const char *, const char *);
void FUN_001bd5cc(const char *fmt, ...);
}

struct Str {
    int w[4];
    Str() { FUN_0008d97c(this); }
    ~Str() { FUN_0006778c(this, 0); }
};

struct Base16 {
    char *vtable;
    int w[3];
    Base16()
    {
        FUN_00065884(this);
        vtable = DAT_003b0388;
    }
    ~Base16() { FUN_000658cc(this, 0); }
};

struct CsvTable : Base16 {
    Str a;
    Str b;
    ~CsvTable() { vtable = DAT_003b0388; }
};

extern "C" void FUN_001bf834(void)
{
    FUN_001bd5cc(DAT_00391324);
    {
        unsigned i = 0;
        float *p = DAT_0038ca8c;
        do {
            i++;
            *p = 1.0f;
            p++;
        } while (i < SOUND_COUNT);
    }
    CsvTable csv;
    if (FUN_00066260(&csv, DAT_0039133c, 0, 1, DAT_00391354)) {
        for (int row = 1; row < FUN_00065fa4(&csv); row++) {
            int found = 0;
            const char *name = FUN_00066958(&csv, row, DAT_00391358);
            if (name != 0) {
                for (unsigned i = 0; i < SOUND_COUNT; i++) {
                    if (name != 0 && FUN_00014934(name, DAT_002d5f44[i]) == 0) {
                        float v = FUN_0006682c(&csv, row, DAT_00391364);
                        DAT_0038ca8c[i] = v;
                        FUN_001bd5cc(DAT_0039136c, name, v);
                        found = 1;
                    }
                }
            }
            if (!found)
                FUN_001bd5cc(DAT_0039137c, name);
        }
    } else
        FUN_001bd5cc(DAT_003913a0);
    {
        unsigned i = 0;
        float *p = DAT_0038d1f4;
        do {
            i++;
            *p = 1.0f;
            p++;
        } while (i < MOVIE_COUNT);
    }
    FUN_00066384(&csv);
    if (FUN_00066260(&csv, DAT_003913d4, 0, 1, DAT_00391354)) {
        for (int row = 1; row < FUN_00065fa4(&csv); row++) {
            unsigned idx = row - 1;
            const char *name = FUN_00066958(&csv, row, DAT_00391358);
            if (idx >= MOVIE_COUNT) {
                FUN_001bd5cc(DAT_003913ec, name ? name : DAT_00391418, MOVIE_COUNT);
                break;
            }
            float &dst = DAT_0038d1f4[idx];
            dst = FUN_0006682c(&csv, row, DAT_00391364);
            FUN_001bd5cc(DAT_0039136c, name, dst);
        }
    }
}
