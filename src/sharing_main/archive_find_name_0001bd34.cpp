/* HSTMATCH module=hstp_trans_main.prx start=0x0001bd34 end=0x0001c090 symbol=FUN_0001bd34 lang=c++ helpers=FUN_0001b6b4@0x0001b6b4-0x0001b6e0 */
/* Reconstruction by an AI agent: port of archive_find_name_0001c204.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): kept volatile only where another thread writes, and named the writer; the archive and its entries are the shared type; MATCH-PENDING matching idiom: the length is cut to a byte again in the last comparison; exact match verified; names and types await human review. */
#include "hst/archive.h"

/* Index of a named entry of an archive, or -1. The first call waits until the packed table of names has been read and
   unpacks it. The search first tries the entry after the one that was found last. */
enum { FILE_MODE_STREAM_A = 2, FILE_MODE_STREAM_B = 3 };

extern "C" {
extern int DAT_00374f74;                /* file mode */
extern volatile int DAT_003b7e9c;       /* bytes read so far; volatile: the read thread FUN_0001b5a8 adds to it */
extern const char DAT_003750f8[];       /* "EXB == %d\n" */
void FUN_002c7690(void);
void FUN_002c76f8(int microseconds);    /* sceKernelDelayThread */
void FUN_0001cb60(void *to, const void *from, void (*unpack)());
void FUN_0001ca74();                    /* LZ decompressor */
int FUN_0001100c(const void *a, const void *b, int size);      /* memcmp */
}

/* Debug print, empty in this build. */
extern "C" {
static void FUN_0001b6b4(...)
{
}
}

static inline void WaitLoaded(int size)
{
    if (DAT_00374f74 == FILE_MODE_STREAM_B || DAT_00374f74 == FILE_MODE_STREAM_A) {
        while (DAT_003b7e9c < size) {
            FUN_002c7690();
            FUN_002c76f8(100);
        }
    } else {
        FUN_0001b6b4(DAT_003750f8, DAT_00374f74);
        for (;;) {
        }
    }
}

static inline int Key(const unsigned char *record)
{
    return (record[1] << 8) + record[0];
}

static inline int Hash(const char *s, int *length)
{
    int len = 0;
    int h = 0;
    while (*s) {
        h = ((h << 1) & 0xfe) | ((h >> 7) & 1);
        h ^= *s;
        s++;
        len++;
    }
    *length = (unsigned char)len;
    return ((h & 0xff) << 8) + (unsigned char)len;
}

extern "C" int FUN_0001bd34(Archive *self, const char *name)
{
    if (self->index < 0) {
        WaitLoaded(8);
        self->count = self->data->count;
        self->index = self->count - 1;
        int offset = (self->count * 2 + 2) * 4;
        WaitLoaded(offset + 8);
        const ArchiveEntry *table = &self->data->entries[self->count];
        int size = table->packedSize;
        if (size == 0)
            size = table->size;
        WaitLoaded(offset + size);
        FUN_0001cb60(self->names, &self->data->entries[self->count], FUN_0001ca74);
    }
    if (self->index < 0)
        return -1;
    if (++self->index < self->count) {
        self->name += self->name[0] + 3;
    } else {
        self->index = 0;
        self->name = self->names;
    }
    int len;
    int key = Hash(name, &len);
    if (key == Key(self->name) && !FUN_0001100c(self->name + 2, name, len))
        return self->index;
    unsigned char *p = self->names;
    for (int i = 0; i < self->count; i++) {
        if (key == Key(p) && !FUN_0001100c(p + 2, name, (unsigned char)len)) {
            self->index = i;
            self->name = p;
            return i;
        }
        p += p[0] + 3;
    }
    return -1;
}
