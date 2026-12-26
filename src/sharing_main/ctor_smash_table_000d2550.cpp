/* HSTMATCH module=hstp_trans_main.prx start=0x000d2550 end=0x000d26a0 symbol=__ct__10C_000d2550Fv lang=c++ */
/* Clone of src/eboot/ctor_smash_table_000ce954.cpp (hstclone.py tag a1224c): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
// The constructor builds three slots. Only the first has a name in the resource table.
struct B_0001ec44 {
    B_0001ec44();
    virtual void slot0();
    char pad4[0x38];
};

struct B_000577ec {
    B_000577ec();
    virtual ~B_000577ec();
    virtual void SetModel(void *model);
    virtual void Open(const char *name, int, int, int, int, int);
    char pad4[0x88];
    void *rig;
    char pad90[0x30];
    unsigned char active;
    char padc1[0x1b0 - 0xc1];
};

struct C_000d2550 : B_0001ec44 {
    unsigned char flag;
    B_000577ec models[3];
    C_000d2550();
    virtual void slot0();
};

extern "C" {
int FUN_000143b0(char *buf, const char *fmt, ...);
void FUN_00057ff4(B_000577ec *, int, char *, int, int);
unsigned char FUN_000587ac(B_000577ec *, float, int, int);
void FUN_00059ac0(B_000577ec *, unsigned char, int);
void FUN_00054a7c(void *, int);
extern char DAT_0037ce2c[];
extern char DAT_0037ce38[];
extern char DAT_002d06b0[];
extern const char *DAT_0037ce28[1];
}

C_000d2550::C_000d2550() : flag(0)
{
    char path[256];
    unsigned i = 0;
    do {
        FUN_000143b0(path, DAT_0037ce2c, DAT_002d06b0, DAT_0037ce28[i]);
        models[i].Open(path, 0, 0, 0, 0, 0);
        FUN_000143b0(path, DAT_0037ce38, DAT_002d06b0, DAT_0037ce28[i]);
        FUN_00057ff4(&models[i], 0, path, 0, 0);
        FUN_000587ac(&models[i], 0.0f, 0, 0);
        FUN_00059ac0(&models[i], 1, -1);
        models[i].active = 1;
        FUN_00054a7c(models[i].rig, 1);
    } while (++i < sizeof(DAT_0037ce28) / sizeof(DAT_0037ce28[0]));
}
