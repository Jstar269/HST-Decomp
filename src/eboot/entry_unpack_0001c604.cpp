/* HSTMATCH module=EBOOT.BIN start=0x0001c604 end=0x0001c810 symbol=FUN_0001c604 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): kept volatile only where another thread writes, and named the writer; exact match verified; names and types await human review. */
/* Waits until the streamed entry has arrived in the buffer, then copies or unpacks its data to the given address. */
enum { BUFFER_A = 2, BUFFER_B = 3, BUFFER_FIXED = 4 };
enum { PACK_BOTH = 0, PACK_HUFFMAN = 1, PACK_LZ = 2, PACK_NONE = 3 };
#define FIXED_BUFFER ((void *)0x70000000)
struct Header {
    int size;
    int packed;
};
struct Entry {
    int *begin;             /* 0x00 */
    int unk04;
    int *data;              /* 0x08 */
    char pad0c[0x14 - 0x0c];
    int size;               /* 0x14 */
    char pad18[0x20 - 0x18];
    int packing;            /* 0x20 */
};
typedef int Unpacker();
extern "C" {
extern int DAT_002cfae4;
extern const char DAT_002cfc04[];
extern volatile int DAT_0030ebd0; /* bytes read so far; volatile: the read thread FUN_0001b944 adds to it */
void FUN_000009e4(void *mem);
void FUN_00011090(void *to, const void *from, unsigned size);
void FUN_0001b918(const char *format, int value);
int FUN_0001cd38();
int FUN_0001ce28();
void *FUN_0001cf14(void *to, const void *from, Unpacker *unpack);
void FUN_002b78f0();
void FUN_002b7958(int usec);
}
static inline void WaitForData(int offset, int size)
{
    if (DAT_002cfae4 == BUFFER_B || DAT_002cfae4 == BUFFER_A) {
        while (DAT_0030ebd0 < offset + size) {
            FUN_002b78f0();
            FUN_002b7958(100);
        }
    } else {
        FUN_0001b918(DAT_002cfc04, DAT_002cfae4);
        for (;;)
            ;
    }
}
static inline void Free(void *mem)
{
    if (DAT_002cfae4 == BUFFER_FIXED || mem != FIXED_BUFFER)
        FUN_000009e4(mem);
}

extern "C" void FUN_0001c604(Entry *self, void *to)
{
    if (self->data == 0)
        return;
    int offset = (self->data - self->begin) * 4;
    WaitForData(offset, 8);
    WaitForData(offset, self->size + 8);
    switch (self->packing) {
    default:
    case PACK_BOTH: {
        void *mem = FUN_0001cf14(0, self->data, FUN_0001cd38);
        FUN_0001cf14(to, mem, FUN_0001ce28);
        Free(mem);
        break;
    }
    case PACK_HUFFMAN:
        FUN_0001cf14(to, self->data, FUN_0001cd38);
        break;
    case PACK_LZ:
        FUN_0001cf14(to, self->data, FUN_0001ce28);
        break;
    case PACK_NONE:
        FUN_00011090(to, self->data, self->size);
        break;
    }
}
