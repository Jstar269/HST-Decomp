/* HSTMATCH module=EBOOT.BIN start=0x002946b0 end=0x00294840 symbol=FUN_002946b0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8, Claude Opus 5.6); exact match verified; names and types await human review. */
#pragma inline_depth(8)
/* Deleting destructor of the install scene: ends the worker thread, waits for the open file and closes it. */
extern "C" {
void FUN_000104e0(void *p);
void FUN_00294684(const char *format, ...);
int FUN_002b7738(int file);
int FUN_002b7768(int file, long long *result);
int FUN_002b79a8(int thread);
extern char DAT_002cac94[]; /* "Install End.\n" */
extern char DAT_002caca4[]; /* "ERROR: sceIoClose(): return 0x%08x\n" */
extern char DAT_002cacc8[]; /* "ERROR: sceIoWaitAsync(): return 0x%08x\n" */
extern char DAT_002cae44[]; /* "Delete Thread [0x%08x]\n" */
extern char DAT_002cae5c[]; /* "ERROR: sceKernelDeleteThread(): return 0x%08x\n" */
extern void *DAT_00309e48[];
extern int DAT_0034a850;
}
void operator delete(void *p);

struct Archive {
    virtual ~Archive();
};

struct Installer {
    int state;
    void *buffer;         /* 0x04 */
    char pad08[0x24 - 0x08];
    int thread;           /* 0x24 */
    char pad28[0x32c - 0x28];
    int file;             /* 0x32c */
    unsigned char busy;   /* 0x330 */
    Archive *archive;     /* 0x334 */

    void EndThread()
    {
        if (thread >= 0) {
            int error = FUN_002b79a8(thread);
            if (error != 0)
                FUN_00294684(DAT_002cae5c, error);
            else
                FUN_00294684(DAT_002cae44, thread);
            thread = -1;
        }
    }
    void CloseFile()
    {
        if (file >= 0) {
            if (busy != 0) {
                long long result;
                int error = FUN_002b7768(file, &result);
                if (error < 0)
                    FUN_00294684(DAT_002cacc8, error);
                busy = 0;
            }
            int error = FUN_002b7738(file);
            if (error != 0)
                FUN_00294684(DAT_002caca4, error);
            file = -1;
        }
    }
    ~Installer()
    {
        EndThread();
        CloseFile();
        FUN_00294684(DAT_002cac94);
        if (buffer != 0) {
            FUN_000104e0(buffer);
            buffer = 0;
        }
        if (archive != 0) {
            delete archive;
            archive = 0;
        }
    }
};

template <class T> inline void Release(T *&p)
{
    if (p != 0) {
        delete p;
        p = 0;
    }
}

struct InstallScene {
    void **vtable;
    char pad04[0x3c - 0x04];
    Installer *installer; /* 0x3c */
};
extern "C" void FUN_0001f0f0(InstallScene *self, int flag);

extern "C" InstallScene *FUN_002946b0(InstallScene *self, short flag)
{
    if (self != 0) {
        self->vtable = DAT_00309e48;
        Release(self->installer);
        DAT_0034a850 = 0;
        FUN_0001f0f0(self, 0);
        if (flag > 0)
            operator delete(self);
    }
    return self;
}
