/* HSTMATCH module=hstp_trans_main.prx start=0x00103ce0 end=0x00104c64 symbol=FUN_00103ce0 lang=c++ data=0x0037f5f4 helpers=FUN_00102388@0x00102388-0x001023b4 */
/* Reconstruction by an AI agent: port of bundle_read_file_000fe448.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern int DAT_0037f5f0;                /* 1: errors show a message, otherwise the read is tried until it works */
extern const char *DAT_0037f190;        /* message: try again? */
extern const char *DAT_0037f194;        /* message: broken */
extern const char *DAT_0037f198;        /* message: stopped */
extern const unsigned char DAT_002d1058[32];    /* key of the coded files */
extern const unsigned DAT_003e2f80[256];        /* checksum table */
extern const char DAT_0037f4f4[];   /* "ERROR: different CRC value [0x%08x != 0x%08x].\n" */
void *FUN_00010184(int align, int bytes);
void FUN_000104e0(void *);
int FUN_00016938(int);                                          /* tolower */
void FUN_0001b584();                                            /* waits for the Memory Stick */
void FUN_0004652c();
void FUN_0004658c();
void FUN_00101f5c();
int FUN_00110294(MsgDialogParams *, const char *, int);
int FUN_00110370(MsgDialogParams *, int *, int);
bool FUN_00110434(MsgDialogParams *);
int FUN_002c7508(int, long long, int);                          /* sceIoLseekAsync */
int FUN_002c7520(const char *, int, int);                       /* sceIoOpenAsync */
int FUN_002c7528(int, void *, unsigned);                        /* sceIoReadAsync */
int FUN_002c7560(int);                                          /* sceIoCloseAsync */
int FUN_002c7588(int, long long *);                             /* sceIoWaitAsyncCB */
int FUN_002c76f8(unsigned);                                     /* sceKernelDelayThreadCB */
const IndexEntry *FUN_00104cac(const IndexEntry *first, const IndexEntry *last, const SearchKey *key, SearchTag);

static void FUN_00102388(...)
{
}
}

struct Dialog {
    int button;
    MsgDialogParams params;

    void Open(const char *text, int style)
    {
        FUN_00110294(&params, text, style);
        button = 0;
    }
    int Poll() { return FUN_00110370(&params, &button, 1); }
};

static inline int WaitIo(int fd)
{
    long long result;
    int error = FUN_002c7588(fd, &result);
    if (error == 0)
        error = (int)result;
    return error;
}

static inline int OpenIo(const char *path)
{
    int fd = FUN_002c7520(path, 1, 0);
    if (fd < 0)
        return fd;
    return WaitIo(fd);
}

static inline int ReadIo(int fd, void *to, unsigned bytes)
{
    int error = FUN_002c7528(fd, to, bytes);
    if (error < 0)
        return error;
    return WaitIo(fd);
}

static inline long long WaitIoLong(int fd)
{
    long long result;
    int error = FUN_002c7588(fd, &result);
    if (error == 0)
        return result;
    return error;
}

static inline long long SeekIo(int fd, long long offset, int from)
{
    int error = FUN_002c7508(fd, offset, from);
    if (error < 0)
        return error;
    return WaitIoLong(fd);
}

static inline int CloseIo(int fd)
{
    int error = FUN_002c7560(fd);
    if (error < 0)
        return error;
    return WaitIo(fd);
}

static inline void ShowBroken()
{
    Dialog dialog;
    FUN_00110294(&dialog.params, DAT_0037f194, DIALOG_OK);
    FUN_0004658c();
    FUN_00101f5c();
    dialog.button = 0;
    for (;;) {
        dialog.Poll();
        if (dialog.button != 0) {
            dialog.button = 0;
            FUN_00110294(&dialog.params, DAT_0037f194, DIALOG_OK);
        }
        FUN_00101f5c();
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
        unsigned char c = (DAT_002d1058[key] ^ from[i]) - last;
        *to++ = c;
        last = c;
        key = (key + 1) & 31;
    }
}

static inline unsigned Checksum(const unsigned char *from, int bytes)
{
    unsigned crc = 0xffffffff;
    while (bytes--)
        crc = (crc >> 8) ^ DAT_003e2f80[(crc & 0xff) ^ *from++];
    return ~crc;
}

static inline void Free(void *block)
{
    if (block)
        FUN_000104e0(block);
}

extern "C" int FUN_00103ce0(const char *path, const char *name, void *to, int size)
{
    FUN_00102388("FileBundle::ReadFile(): start.\n");
    int fd;
    if (DAT_0037f5f0 == 1) {
        fd = OpenIo(path);
        if (fd < 0) {
            FUN_00102388("ERROR: FileBundle::ReadFile(): sceIoOpenCB(): failed. 0x%08x\n", fd);
            return 0;
        }
    } else {
        while ((fd = OpenIo(path)) < 0)
            FUN_0001b584();
    }
retry:
    {
        IndexHeader *header = (IndexHeader *)FUN_00010184(64, sizeof(IndexHeader));
        if (DAT_0037f5f0 == 1) {
            int error = ReadIo(fd, header, sizeof(IndexHeader));
            if (error < 0) {
                FUN_00102388("ERROR: FileBundle::ReadFile(): sceIoReadCB(): failed. 0x%08x\n", error);
                Free(header);
                goto failed;
            }
        } else {
            while (ReadIo(fd, header, sizeof(IndexHeader)) < 0)
                FUN_0001b584();
        }
        if (!IsIndex(header))
            FUN_00102388("ERROR: FileBundle::ReadFile(): file is broken.\n");
        int count = (header->count ^ INDEX_KEY_COUNT) + INDEX_ADD_COUNT;
        int nameBytes = header->nameBytes ^ INDEX_KEY_NAMES;
        bool coded = (unsigned char)(header->coded ^ INDEX_KEY_CODED) != 0;
        bool checked = (unsigned char)(header->checked ^ INDEX_KEY_CHECKED) != 0;
        Free(header);
        int indexBytes = (count + 1) * sizeof(IndexEntry);
        indexBytes += nameBytes;
        char *index = (char *)FUN_00010184(64, indexBytes);
        if (DAT_0037f5f0 == 1) {
            long long at = SeekIo(fd, 0, 0);
            if (at < 0) {
                FUN_00102388("ERROR: FileBundle::ReadFile(): sceIoLseekCB(): failed. 0x%08x\n", at);
                Free(index);
                goto failed;
            }
            int error = ReadIo(fd, index, indexBytes);
            if (error < 0) {
                FUN_00102388("ERROR: FileBundle::ReadFile(): sceIoReadCB(): failed. 0x%08x\n", error);
                Free(index);
                goto failed;
            }
        } else {
            long long at = SeekIo(fd, 0, 0);
            if (at < 0)
                FUN_00102388("ERROR: FileBundle::ReadFile(): sceIoLseekCB(): failed. 0x%08x\n", at);
            while (ReadIo(fd, index, indexBytes) < 0)
                FUN_0001b584();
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
        const IndexEntry *entry = FUN_00104cac(entries, last, &search, SearchTag());
        if (entry == last) {
            FUN_00102388("ERROR: MemoryStick::Open(): %s: file not found.\n", key);
            if (DAT_0037f5f0 == 1)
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
        if (DAT_0037f5f0 == 1) {
            long long at = SeekIo(fd, from, 0);
            if (at < 0) {
                FUN_00102388("ERROR: FileBundle::ReadFile(): sceIoLseekCB(): failed. 0x%08x\n", at);
                Free(offsets);
                Free(index);
                goto failed;
            }
            int error = ReadIo(fd, to, size);
            if (error < 0) {
                FUN_00102388("ERROR: FileBundle::ReadFile(): sceIoReadCB(): failed. 0x%08x\n", error);
                Free(offsets);
                Free(index);
                goto failed;
            }
        } else {
            long long at = SeekIo(fd, from, 0);
            if (at < 0)
                FUN_00102388("ERROR: FileBundle::ReadFile(): sceIoLseekCB(): failed. 0x%08x\n", at);
            while (ReadIo(fd, to, size) < 0)
                FUN_0001b584();
        }
        if (coded)
            Decode((unsigned char *)to, (const unsigned char *)to, bytes);
        if (checked) {
            unsigned crc = Checksum((const unsigned char *)to, bytes);
            if (crc != entries[slot].crc) {
                FUN_00102388(DAT_0037f4f4, crc, entries[slot].crc);
                if (DAT_0037f5f0 == 1)
                    ShowBroken();
            }
        }
        while (CloseIo(fd) < 0)
            FUN_002c76f8(1000000);
        Free(offsets);
        Free(index);
        FUN_00102388("FileBundle::ReadFile(): done.\n");
        return result;
    }
failed:
    Dialog dialog;
    FUN_00110294(&dialog.params, DAT_0037f190, DIALOG_YESNO);
    FUN_0004658c();
    FUN_00101f5c();
    dialog.button = 0;
    for (;;) {
        if (dialog.Poll() < 0)
            break;
        if (dialog.button) {
            FUN_0004652c();
            if (FUN_00110434(&dialog.params))
                goto retry;
            FUN_00110294(&dialog.params, DAT_0037f198, DIALOG_OK);
            dialog.button = 0;
        }
        FUN_00101f5c();
    }
    FUN_0004652c();
    return -1;
}
