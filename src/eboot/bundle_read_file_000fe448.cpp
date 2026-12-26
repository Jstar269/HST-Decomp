/* HSTMATCH module=EBOOT.BIN start=0x000fe448 end=0x000ff3cc symbol=FUN_000fe448 lang=c++ data=0x002d88c0 helpers=FUN_000fcc4c@0x000fcc4c-0x000fcc78 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* FileBundle::ReadFile: reads one file out of a bundle on the Memory Stick (index, decoding and checksum as for the game data).
   Returns its size, -1 when it does not fit or the user gave up, 0 when it is missing. */
#include "hst/game_data.h"
#include "hst/utility_params.h"

#define SECTOR 64

#pragma inline_depth(8)

struct SearchTag {};

/* What the search in the index compares: an entry without the rest. */
struct SearchKey {
    unsigned hash;
    const char *name;
    int unused[3];
};

extern "C" {
extern int DAT_002d88bc;                /* 1: errors show a message, otherwise the read is tried until it works */
extern const char *DAT_002d8370;        /* message: try again? */
extern const char *DAT_002d8374;        /* message: broken */
extern const char *DAT_002d8378;        /* message: stopped */
extern const unsigned char DAT_002c0d94[32];    /* key of the coded files */
extern const unsigned DAT_00339c40[256];        /* checksum table */
extern const char DAT_002d8810[];   /* "ERROR: different CRC value [0x%08x != 0x%08x].\n" */
void *FUN_00010184(int align, int bytes);
void FUN_000104e0(void *);
int FUN_00016938(int);                                          /* tolower */
void FUN_0001b880();                                            /* waits for the Memory Stick */
void FUN_0004642c();
void FUN_0004648c();
void FUN_000fc820();
int FUN_0010a4d4(MsgDialogParams *, const char *, int);
int FUN_0010a5b0(MsgDialogParams *, int *, int);
bool FUN_0010a674(MsgDialogParams *);
int FUN_002b7728(int, long long, int);                          /* sceIoLseekAsync */
int FUN_002b7740(const char *, int, int);                       /* sceIoOpenAsync */
int FUN_002b7748(int, void *, unsigned);                        /* sceIoReadAsync */
int FUN_002b7788(int);                                          /* sceIoCloseAsync */
int FUN_002b77b0(int, long long *);                             /* sceIoWaitAsyncCB */
int FUN_002b7958(unsigned);                                     /* sceKernelDelayThreadCB */
const IndexEntry *FUN_000ff414(const IndexEntry *first, const IndexEntry *last, const SearchKey *key, SearchTag);

static void FUN_000fcc4c(...)
{
}
}

struct Dialog {
    int button;
    MsgDialogParams params;

    void Open(const char *text, int style)
    {
        FUN_0010a4d4(&params, text, style);
        button = 0;
    }
    int Poll() { return FUN_0010a5b0(&params, &button, 1); }
};

static inline int WaitIo(int fd)
{
    long long result;
    int error = FUN_002b77b0(fd, &result);
    if (error == 0)
        error = (int)result;
    return error;
}

static inline int OpenIo(const char *path)
{
    int fd = FUN_002b7740(path, 1, 0);
    if (fd < 0)
        return fd;
    return WaitIo(fd);
}

static inline int ReadIo(int fd, void *to, unsigned bytes)
{
    int error = FUN_002b7748(fd, to, bytes);
    if (error < 0)
        return error;
    return WaitIo(fd);
}

static inline long long WaitIoLong(int fd)
{
    long long result;
    int error = FUN_002b77b0(fd, &result);
    if (error == 0)
        return result;
    return error;
}

static inline long long SeekIo(int fd, long long offset, int from)
{
    int error = FUN_002b7728(fd, offset, from);
    if (error < 0)
        return error;
    return WaitIoLong(fd);
}

static inline int CloseIo(int fd)
{
    int error = FUN_002b7788(fd);
    if (error < 0)
        return error;
    return WaitIo(fd);
}

static inline void ShowBroken()
{
    Dialog dialog;
    FUN_0010a4d4(&dialog.params, DAT_002d8374, DIALOG_OK);
    FUN_0004648c();
    FUN_000fc820();
    dialog.button = 0;
    for (;;) {
        dialog.Poll();
        if (dialog.button != 0) {
            dialog.button = 0;
            FUN_0010a4d4(&dialog.params, DAT_002d8374, DIALOG_OK);
        }
        FUN_000fc820();
    }
}

static inline bool IsIndex(const IndexHeader *h) { return h->magic[0] == 'F' && h->magic[1] == 'B'; }
static inline int RoundUp(int bytes) { return (bytes + SECTOR - 1) / SECTOR * SECTOR; }

static inline unsigned Hash(const char *text)
{
    unsigned hash = 0;
    for (; *text; text++) {
        hash = hash * 31;
        hash += (unsigned char)*text;
    }
    return hash;
}

static inline void Decode(unsigned char *to, const unsigned char *from, unsigned bytes)
{
    int key = 0;
    unsigned char last = 0;
    for (unsigned i = 0; i < bytes; i++) {
        unsigned char c = (DAT_002c0d94[key] ^ from[i]) - last;
        *to++ = c;
        last = c;
        key = (key + 1) & 31;
    }
}

static inline unsigned Checksum(const unsigned char *from, int bytes)
{
    unsigned crc = 0xffffffff;
    while (bytes--)
        crc = (crc >> 8) ^ DAT_00339c40[(crc & 0xff) ^ *from++];
    return ~crc;
}

static inline void Free(void *block)
{
    if (block)
        FUN_000104e0(block);
}

extern "C" int FUN_000fe448(const char *path, const char *name, void *to, int size)
{
    FUN_000fcc4c("FileBundle::ReadFile(): start.\n");
    int fd;
    if (DAT_002d88bc == 1) {
        fd = OpenIo(path);
        if (fd < 0) {
            FUN_000fcc4c("ERROR: FileBundle::ReadFile(): sceIoOpenCB(): failed. 0x%08x\n", fd);
            return 0;
        }
    } else {
        while ((fd = OpenIo(path)) < 0)
            FUN_0001b880();
    }
retry:
    {
        IndexHeader *header = (IndexHeader *)FUN_00010184(64, sizeof(IndexHeader));
        if (DAT_002d88bc == 1) {
            int error = ReadIo(fd, header, sizeof(IndexHeader));
            if (error < 0) {
                FUN_000fcc4c("ERROR: FileBundle::ReadFile(): sceIoReadCB(): failed. 0x%08x\n", error);
                Free(header);
                goto failed;
            }
        } else {
            while (ReadIo(fd, header, sizeof(IndexHeader)) < 0)
                FUN_0001b880();
        }
        if (!IsIndex(header))
            FUN_000fcc4c("ERROR: FileBundle::ReadFile(): file is broken.\n");
        int count = (header->count ^ INDEX_KEY_COUNT) + INDEX_ADD_COUNT;
        int nameBytes = header->nameBytes ^ INDEX_KEY_NAMES;
        bool coded = (unsigned char)(header->coded ^ INDEX_KEY_CODED) != 0;
        bool checked = (unsigned char)(header->checked ^ INDEX_KEY_CHECKED) != 0;
        Free(header);
        int indexBytes = (count + 1) * sizeof(IndexEntry);
        indexBytes += nameBytes;
        char *index = (char *)FUN_00010184(64, indexBytes);
        if (DAT_002d88bc == 1) {
            long long at = SeekIo(fd, 0, 0);
            if (at < 0) {
                FUN_000fcc4c("ERROR: FileBundle::ReadFile(): sceIoLseekCB(): failed. 0x%08x\n", at);
                Free(index);
                goto failed;
            }
            int error = ReadIo(fd, index, indexBytes);
            if (error < 0) {
                FUN_000fcc4c("ERROR: FileBundle::ReadFile(): sceIoReadCB(): failed. 0x%08x\n", error);
                Free(index);
                goto failed;
            }
        } else {
            long long at = SeekIo(fd, 0, 0);
            if (at < 0)
                FUN_000fcc4c("ERROR: FileBundle::ReadFile(): sceIoLseekCB(): failed. 0x%08x\n", at);
            while (ReadIo(fd, index, indexBytes) < 0)
                FUN_0001b880();
        }
        char *names = index + sizeof(IndexHeader);
        IndexEntry *entries = (IndexEntry *)(index + nameBytes + sizeof(IndexHeader));
        for (int i = 0; i < count; i++)
            entries[i].name = (int)(names + (entries[i].name ^ INDEX_KEY_NAME));
        int *offsets = (int *)FUN_00010184(64, count * sizeof(int));
        int offset = RoundUp(RoundUp(indexBytes));
        for (int i = 0; i < count; i++) {
            offsets[i] = offset;
            offset += RoundUp(entries[i].size ^ INDEX_KEY_SIZE);
        }

        char key[256];
        char *end = key;
        for (unsigned i = 0; i < sizeof(key) - 1 && name[i]; i++)
            *end++ = FUN_00016938(name[i]);
        *end = 0;
        SearchKey search;
        search.hash = Hash(key);
        search.name = key;
        const IndexEntry *last = entries + count;
        const IndexEntry *entry = FUN_000ff414(entries, last, &search, SearchTag());
        if (entry == last) {
            FUN_000fcc4c("ERROR: MemoryStick::Open(): %s: file not found.\n", key);
            if (DAT_002d88bc == 1)
                ShowBroken();
            Free(offsets);
            Free(index);
            return 0;
        }
        int slot = entry->slot ^ INDEX_KEY_SLOT;
        int bytes = entries[slot].size ^ INDEX_KEY_SIZE;
        int from = offsets[slot];
        int result = bytes;
        if (size < bytes)
            result = -1;
        if (DAT_002d88bc == 1) {
            long long at = SeekIo(fd, from, 0);
            if (at < 0) {
                FUN_000fcc4c("ERROR: FileBundle::ReadFile(): sceIoLseekCB(): failed. 0x%08x\n", at);
                Free(offsets);
                Free(index);
                goto failed;
            }
            int error = ReadIo(fd, to, size);
            if (error < 0) {
                FUN_000fcc4c("ERROR: FileBundle::ReadFile(): sceIoReadCB(): failed. 0x%08x\n", error);
                Free(offsets);
                Free(index);
                goto failed;
            }
        } else {
            long long at = SeekIo(fd, from, 0);
            if (at < 0)
                FUN_000fcc4c("ERROR: FileBundle::ReadFile(): sceIoLseekCB(): failed. 0x%08x\n", at);
            while (ReadIo(fd, to, size) < 0)
                FUN_0001b880();
        }
        if (coded)
            Decode((unsigned char *)to, (const unsigned char *)to, bytes);
        if (checked) {
            unsigned crc = Checksum((const unsigned char *)to, bytes);
            if (crc != entries[slot].crc) {
                FUN_000fcc4c(DAT_002d8810, crc, entries[slot].crc);
                if (DAT_002d88bc == 1)
                    ShowBroken();
            }
        }
        while (CloseIo(fd) < 0)
            FUN_002b7958(1000000);
        Free(offsets);
        Free(index);
        FUN_000fcc4c("FileBundle::ReadFile(): done.\n");
        return result;
    }
failed:
    Dialog dialog;
    FUN_0010a4d4(&dialog.params, DAT_002d8370, DIALOG_YESNO);
    FUN_0004648c();
    FUN_000fc820();
    dialog.button = 0;
    for (;;) {
        if (dialog.Poll() < 0)
            break;
        if (dialog.button) {
            FUN_0004642c();
            if (FUN_0010a674(&dialog.params))
                goto retry;
            FUN_0010a4d4(&dialog.params, DAT_002d8378, DIALOG_OK);
            dialog.button = 0;
        }
        FUN_000fc820();
    }
    FUN_0004642c();
    return -1;
}
