/* HSTMATCH module=hstp_trans_main.prx start=0x00045070 end=0x00045260 symbol=FUN_00045070 lang=c++ */
/* Reconstruction by an AI agent: port of module_owner_dtor_00044f4c.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct VD {
    virtual ~VD();
};

struct Reent {
    char pad[0xc];
    void *err;
};

struct Self {
    void *vt;
    char pad4[0x3c - 4];
    int module;
    char pad40[0x19074 - 0x40];
    VD *main;
    VD *sub[3];
    int pad19084;
    int heap;
    int h0;
    int h1;
    int h2;
};

extern "C" {
extern const char DAT_00375800[];
extern const char DAT_00375824[];
Reent *FUN_0000fe3c();
void FUN_00042c40(void *, const char *, ...);
void FUN_002c7848(int);
void FUN_002c7850(int);
int FUN_002c74a8(int, int, int, int *, int);
void FUN_002ad3b4(void);
int FUN_000e37ac(int);
void FUN_0001ed28(Self *, int);
void FUN_00000a00(void *);
}

extern char DAT_003b0248;
extern int DAT_003b927c;

extern "C" Self *FUN_00045070(Self *self, short flag)
{
    if (self != 0) {
        self->vt = &DAT_003b0248;
        for (int i = 0; i < 3; i++) {
            if (self->sub[i] != 0) {
                delete self->sub[i];
                self->sub[i] = 0;
            }
        }
        if (self->main != 0) {
            delete self->main;
            self->main = 0;
        }
        FUN_002c7848(self->h0);
        if (self->h1 != 0) {
            FUN_002c7848(self->h1);
            self->h1 = 0;
        }
        if (self->h2 != 0) {
            FUN_002c7848(self->h2);
            self->h2 = 0;
        }
        FUN_002c7850(self->heap);
        int status;
        if (FUN_002c74a8(self->module, 0, 0, &status, 0) < 0) {
            FUN_00042c40(FUN_0000fe3c()->err, DAT_00375800);
        } else {
            FUN_002ad3b4();
            if (FUN_000e37ac(DAT_003b927c) == (int)0x80000100) {
                DAT_003b927c = 0;
                FUN_00042c40(FUN_0000fe3c()->err, DAT_00375824);
            }
        }
        DAT_003b927c = 0;
        FUN_0001ed28(self, 0);
        if (0 < flag)
            FUN_00000a00(self);
    }
    return self;
}
