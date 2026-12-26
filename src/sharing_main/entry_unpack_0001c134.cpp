/* HSTMATCH module=hstp_trans_main.prx start=0x0001c134 end=0x0001c340 symbol=FUN_0001c134 lang=c++ */
/* Clone of src/eboot/entry_unpack_0001c604.cpp: addresses substituted; exact match verified; MATCH-PENDING matching idiom: volatile on the fields that another thread changes.; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane ol2); exact match verified; names and types await human review. MATCH-PENDING matching idiom: volatile on the fields that another thread changes. */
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
extern int DAT_00374f74;
extern const char DAT_003750f8[];
extern volatile int DAT_003b7e9c;
void FUN_000009e4(void *mem);
void FUN_00011090(void *to, const void *from, unsigned size);
void FUN_0001b6b4(const char *format, int value);
int FUN_0001c984();
int FUN_0001ca74();
void *FUN_0001cb60(void *to, const void *from, Unpacker *unpack);
void FUN_002c7690();
void FUN_002c76f8(int usec);
}
static inline void WaitForData(int offset, int size)
{
    if (DAT_00374f74 == BUFFER_B || DAT_00374f74 == BUFFER_A) {
        while (DAT_003b7e9c < offset + size) {
            FUN_002c7690();
            FUN_002c76f8(100);
        }
    } else {
        FUN_0001b6b4(DAT_003750f8, DAT_00374f74);
        for (;;)
            ;
    }
}
static inline void Free(void *mem)
{
    if (DAT_00374f74 == BUFFER_FIXED || mem != FIXED_BUFFER)
        FUN_000009e4(mem);
}

extern "C" void FUN_0001c134(Entry *self, void *to)
{
    if (self->data == 0)
        return;
    int offset = (self->data - self->begin) * 4;
    WaitForData(offset, 8);
    WaitForData(offset, self->size + 8);
    switch (self->packing) {
    default:
    case PACK_BOTH: {
        void *mem = FUN_0001cb60(0, self->data, FUN_0001c984);
        FUN_0001cb60(to, mem, FUN_0001ca74);
        Free(mem);
        break;
    }
    case PACK_HUFFMAN:
        FUN_0001cb60(to, self->data, FUN_0001c984);
        break;
    case PACK_LZ:
        FUN_0001cb60(to, self->data, FUN_0001ca74);
        break;
    case PACK_NONE:
        FUN_00011090(to, self->data, self->size);
        break;
    }
}
