/* HSTMATCH module=hstp_trans_main.prx start=0x0001bc34 end=0x0001bd2c symbol=FUN_0001bc34 lang=c++ helpers=FUN_0001b6b4@0x0001b6b4-0x0001b6e0 */
/* Reconstruction by an AI agent: port of archive_close_0001c104.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern int DAT_00374f74;                /* file mode */
extern int DAT_003b7ea0;                /* reads under way */
extern unsigned char DAT_003b7ea4;      /* asks them to stop */
extern const char DAT_00375118[];       /* "closeBinder()\n" */
void FUN_000104e0(void *);              /* free */
void FUN_002c7690(void);
void FUN_002c76f8(int microseconds);    /* sceKernelDelayThread */
}

/* Debug print, empty in this build. */
extern "C" {
static void FUN_0001b6b4(...)
{
}
}

/* Closes an open archive. */
extern "C" void FUN_0001bc34(Archive *self)
{
    if (DAT_00374f74 != FILE_MODE_NONE) {
        if (self->data != 0 && !self->borrowed) {
            DAT_003b7ea4 = 1;
            while (DAT_003b7ea0 > 0) {
                FUN_002c7690();
                FUN_002c76f8(100);
            }
            if (self->data != self->buffer)
                FUN_000104e0(self->data);
            if (self->onClose != 0)
                self->onClose();
            FUN_0001b6b4(DAT_00375118);
        }
    } else if (self->data != 0) {
        FUN_000104e0(self->data);
    }
    self->Clear();
}
