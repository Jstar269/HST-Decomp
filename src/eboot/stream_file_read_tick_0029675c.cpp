/* HSTMATCH module=EBOOT.BIN start=0x0029675c end=0x00296918 symbol=FUN_0029675c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
enum { READ_SIZE = 0x7400, RETRY_DELAY = 100 };

struct Ring;

extern "C" {
extern const char DAT_002cacf4[];   /* "ERROR: sceIoReadAsync(): return 0x%08x\n" */
extern const char DAT_002cad1c[];   /* "ERROR: sceIoPollAsync(): iores is 0x%08x\n" */
int FUN_000ff5b0(Ring *ring, const char *src, int size);
int FUN_002b7748(int fd, void *buffer, unsigned size);   /* sceIoReadAsync */
int FUN_002b77a8(int fd, int *result);                   /* sceIoPollAsync */
void FUN_002b7958(int usec);                             /* sceKernelDelayThread */
void FUN_00294684(const char *format, ...);
void *FUN_00011090(void *dst, const void *src, unsigned size);   /* memcpy */
}

/* Reads a file in blocks and feeds a ring buffer; what the ring does not take waits in `rest`. */
struct StreamFile {
    char pad000[0x32c];
    int fd;
    unsigned char reading;
    Ring *ring;
    char block[READ_SIZE];
    int blockSize;
    char rest[READ_SIZE];
    char *restPos;
    int restSize;

    void StartRead()
    {
        int error = FUN_002b7748(fd, block, READ_SIZE);
        if (error != 0)
            FUN_00294684(DAT_002cacf4, error);
        reading = true;
    }
};

extern "C" void FUN_0029675c(StreamFile *self)
{
    if (self->restSize > 0) {
        int done = FUN_000ff5b0(self->ring, self->restPos, self->restSize);
        self->restSize -= done;
        self->restPos += done;
        if (self->restSize == 0)
            self->StartRead();
    } else {
        int result[2];   /* 64-bit result, the low word is the byte count */
        if (FUN_002b77a8(self->fd, result) == 0) {
            self->reading = false;
            int size = result[0];
            if (size < 0) {
                FUN_00294684(DAT_002cad1c, size);
                FUN_002b7958(RETRY_DELAY);
                self->StartRead();
            } else {
                self->blockSize = size;
                int done = FUN_000ff5b0(self->ring, self->block, size);
                if (done < self->blockSize) {
                    self->restSize = self->blockSize - done;
                    self->restPos = self->rest;
                    FUN_00011090(self->rest, self->block + done, self->restSize);
                } else {
                    self->StartRead();
                }
            }
        }
    }
}
