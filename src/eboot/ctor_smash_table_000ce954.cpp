/* HSTMATCH module=EBOOT.BIN start=0x000ce954 end=0x000ceaa4 symbol=__ct__10C_000ce954Fv lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
// The constructor builds three slots. Only the first has a name in the resource table.
struct B_0001f06c {
    B_0001f06c();
    virtual void slot0();
    char pad4[0x38];
};

struct B_00056b98 {
    B_00056b98();
    virtual ~B_00056b98();
    virtual void SetModel(void *model);
    virtual void Open(const char *name, int, int, int, int, int);
    char pad4[0x88];
    void *rig;
    char pad90[0x30];
    unsigned char active;
    char padc1[0x1b0 - 0xc1];
};

struct C_000ce954 : B_0001f06c {
    unsigned char flag;
    B_00056b98 models[3];
    C_000ce954();
    virtual void slot0();
};

extern "C" {
int FUN_000143b0(char *buf, const char *fmt, ...);
void FUN_000573a0(B_00056b98 *, int, char *, int, int);
unsigned char FUN_00057b58(B_00056b98 *, float, int, int);
void FUN_00058ddc(B_00056b98 *, unsigned char, int);
void FUN_00053f30(void *, int);
extern char DAT_002d635c[];
extern char DAT_002d6368[];
extern char DAT_002c0480[];
extern const char *DAT_002d6358[1];
}

C_000ce954::C_000ce954() : flag(0)
{
    char path[256];
    unsigned i = 0;
    do {
        FUN_000143b0(path, DAT_002d635c, DAT_002c0480, DAT_002d6358[i]);
        models[i].Open(path, 0, 0, 0, 0, 0);
        FUN_000143b0(path, DAT_002d6368, DAT_002c0480, DAT_002d6358[i]);
        FUN_000573a0(&models[i], 0, path, 0, 0);
        FUN_00057b58(&models[i], 0.0f, 0, 0);
        FUN_00058ddc(&models[i], 1, -1);
        models[i].active = 1;
        FUN_00053f30(models[i].rig, 1);
    } while (++i < sizeof(DAT_002d6358) / sizeof(DAT_002d6358[0]));
}
