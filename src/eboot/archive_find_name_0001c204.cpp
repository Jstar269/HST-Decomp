/* HSTMATCH module=EBOOT.BIN start=0x0001c204 end=0x0001c560 symbol=FUN_0001c204 lang=c++ helpers=FUN_0001b918@0x0001b918-0x0001b944 */
/* Reconstruction by an AI agent from the disassembly (lane lib, Claude Opus 5.6), with the same-file empty debug print placed by helpers=; corrected by an AI agent (Claude Code, claude-opus-5-6): kept volatile only where another thread writes, and named the writer; the archive and its entries are the shared type; MATCH-PENDING matching idiom: the length is cut to a byte again in the last comparison; exact match verified; names and types await human review. */
#include "hst/archive.h"

/* Index of a named entry of an archive, or -1. The first call waits until the packed table of names has been read and
   unpacks it. The search first tries the entry after the one that was found last. */
enum { FILE_MODE_STREAM_A = 2, FILE_MODE_STREAM_B = 3 };

extern "C" {
extern int DAT_002cfae4;                /* file mode */
extern volatile int DAT_0030ebd0;       /* bytes read so far; volatile: the read thread FUN_0001b944 adds to it */
extern const char DAT_002cfc04[];       /* "EXB == %d\n" */
void FUN_002b78f0(void);
void FUN_002b7958(int microseconds);    /* sceKernelDelayThread */
void FUN_0001cf14(void *to, const void *from, void (*unpack)());
void FUN_0001ce28();                    /* LZ decompressor */
int FUN_0001100c(const void *a, const void *b, int size);      /* memcmp */
}

/* Debug print, empty in this build. */
extern "C" {
static void FUN_0001b918(...)
{
}
}

static inline void WaitLoaded(int size)
{
    if (DAT_002cfae4 == FILE_MODE_STREAM_B || DAT_002cfae4 == FILE_MODE_STREAM_A) {
        while (DAT_0030ebd0 < size) {
            FUN_002b78f0();
            FUN_002b7958(100);
        }
    } else {
        FUN_0001b918(DAT_002cfc04, DAT_002cfae4);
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

extern "C" int FUN_0001c204(Archive *self, const char *name)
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
        FUN_0001cf14(self->names, &self->data->entries[self->count], FUN_0001ce28);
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
