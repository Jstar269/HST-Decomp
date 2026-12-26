/* HSTMATCH module=hstp_trans_main.prx start=0x0001bd34 end=0x0001c090 symbol=FUN_0001bd34 lang=c++ helpers=FUN_0001b6b4@0x0001b6b4-0x0001b6e0 */
/* Reconstruction by an AI agent: port of archive_find_name_0001c204.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: volatile on the count that another thread changes. */
/* Index of a named entry of an archive, or -1. The first call waits until the packed table of names has been read and
   unpacks it. The search first tries the entry after the one that was found last. */
enum { FILE_MODE_STREAM_A = 2, FILE_MODE_STREAM_B = 3 };

struct Entry {
    int size;
    int packedSize;                 /* 0 when the entry is not packed */
};

struct ArchiveData {
    int unk00;
    int count;
    Entry entries[1];               /* one for each entry, then one for the table of names */
};

struct Archive {
    ArchiveData *data;              /* 0x00 */
    int count;                      /* 0x04 */
    int unk08;
    int index;                      /* 0x0c entry that was found last, -1 before the first search */
    unsigned char *name;            /* 0x10 its name record */
    char pad14[0x24 - 0x14];
    unsigned char names[1];         /* 0x24 records: length, hash, characters */
};

extern "C" {
extern int DAT_00374f74;                /* file mode */
extern volatile int DAT_003b7e9c;       /* bytes read so far */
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
        const Entry *table = &self->data->entries[self->count];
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
