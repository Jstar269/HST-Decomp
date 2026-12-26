/* HSTMATCH module=EBOOT.BIN start=0x0001c104 end=0x0001c1fc symbol=FUN_0001c104 lang=c++ helpers=FUN_0001b918@0x0001b918-0x0001b944 */
/* Reconstruction by an AI agent from the disassembly, with the same-file empty debug print placed by helpers=; exact match verified; names and types await human review. */
enum { FILE_MODE_NONE = 4 };

struct Archive {
    void *data;                     /* 0x0000 */
    int unk04;
    int unk08;
    int fd;                         /* 0x000c -1 when closed */
    int unk10;
    int unk14;
    void *buffer;                   /* 0x0018 memory that is not allocated here */
    char pad001c[0x4024 - 0x1c];
    unsigned char borrowed;         /* 0x4024 */
    char pad4025[0x402c - 0x4025];
    void (*onClose)();              /* 0x402c */

    void Clear()
    {
        data = 0;
        unk04 = 0;
        unk08 = 0;
        fd = -1;
        unk10 = 0;
        unk14 = 0;
        borrowed = 0;
    }
};

extern "C" {
extern int DAT_002cfae4;                /* file mode */
extern int DAT_0030ebd4;                /* reads under way */
extern unsigned char DAT_0030ebd8;      /* asks them to stop */
extern const char DAT_002cfc24[];       /* "closeBinder()\n" */
void FUN_000104e0(void *);              /* free */
void FUN_002b78f0(void);
void FUN_002b7958(int microseconds);    /* sceKernelDelayThread */
}

/* Debug print, empty in this build. */
extern "C" {
static void FUN_0001b918(...)
{
}
}

/* Closes an open archive. */
extern "C" void FUN_0001c104(Archive *self)
{
    if (DAT_002cfae4 != FILE_MODE_NONE) {
        if (self->data != 0 && !self->borrowed) {
            DAT_0030ebd8 = 1;
            while (DAT_0030ebd4 > 0) {
                FUN_002b78f0();
                FUN_002b7958(100);
            }
            if (self->data != self->buffer)
                FUN_000104e0(self->data);
            if (self->onClose != 0)
                self->onClose();
            FUN_0001b918(DAT_002cfc24);
        }
    } else if (self->data != 0) {
        FUN_000104e0(self->data);
    }
    self->Clear();
}
