/* HSTMATCH module=hstp_trans_main.prx start=0x002aeb5c end=0x002aec70 symbol=FUN_002aeb5c lang=c99 */
/* Clone of src/eboot/stream_buffer_advance_0029f818.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
typedef unsigned char u8;

enum { STREAM_BLOCK_SIZE = 0x10000 };

typedef struct StreamBuf {
    char pad00[4];
    void *source;                       /* 0x4 */
    char pad08[0x1b4 - 0x8];
    int sink;                           /* 0x1b4 */
    char block[STREAM_BLOCK_SIZE];      /* 0x1b8 */
    int block_len;                      /* 0x101b8 */
    char leftover[STREAM_BLOCK_SIZE];   /* 0x101bc */
    char *pending;                      /* 0x201bc: unconsumed bytes of the last block */
    int pending_len;                    /* 0x201c0 */
} StreamBuf;

extern void *FUN_00011090(void *dest, const void *src, int n);
extern void FUN_000c3d1c(void *, void *, void *);
extern int FUN_00104e48(int, const void *, int);

/* Feeds the sink with the leftover bytes, or with a freshly read block; keeps whatever the sink did not take. */
void FUN_002aeb5c(StreamBuf *self)
{
    int consumed;

    if (self->pending_len > 0) {
        consumed = FUN_00104e48(self->sink, self->pending, self->pending_len);
        self->pending_len -= consumed;
        self->pending += consumed;
    } else {
        self->block_len = STREAM_BLOCK_SIZE;
        FUN_000c3d1c(self->source, self->block, &self->block_len);
        consumed = FUN_00104e48(self->sink, self->block, self->block_len);
        if (consumed < self->block_len) {
            self->pending_len = self->block_len - consumed;
            self->pending = self->leftover;
            FUN_00011090(self->leftover, self->block + consumed, self->pending_len);
        }
    }
}
