/* HSTMATCH module=hstp_trans_main.prx start=0x00102f44 end=0x00103b24 symbol=FUN_00102f44 lang=c++ rodata=0x002d1094 data=0x0037f3c4 helpers=FUN_00102388@0x00102388-0x001023b4 */
/* Reconstruction by an AI agent: port of game_data_open_000fd850.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* GameData::Open: finds a file in the index, reads it into the buffer, decodes it and tests its checksum. After an error the
   game data is closed and opened again; when that does not help a message is shown. */
#include "hst/game_data.h"
#include "hst/utility_params.h"

#pragma inline_depth(8)

struct SearchTag {};

/* What the search in the index compares: an entry without the rest. */
struct SearchKey {
    unsigned hash;
    const char *name;
    int unused[3];
};

extern "C" {
extern bool DAT_003e39a0;               /* done */
extern IndexFile *DAT_003e39a4;
extern IndexEntry *DAT_003e39a8;
extern int *DAT_003e39ac;               /* offset of every file */
extern int DAT_003e39b0;                /* mode */
extern const unsigned char DAT_002d1058[32];    /* key of the coded files */
extern const unsigned DAT_003e2f80[256];        /* checksum table */
extern const char DAT_0037f364[];   /* "ERROR: GameData::Finalize(): sceIoCloseCB(): failed. 0x%08x\n" */
extern const char DAT_0037f3a4[];   /* "GameData::Finalize(): done.\n" */
extern const char *DAT_0037f18c;        /* message: no game data */
extern const char *DAT_0037f190;        /* message: try again? */
extern const char *DAT_0037f194;        /* message: broken */
extern const char *DAT_0037f198;        /* message: stopped */
extern struct GameFile DAT_0037f19c;    /* the open index file */
void FUN_0004652c();
void FUN_0004658c();
bool FUN_000465ec();
void FUN_00046618();
void FUN_00046690();
void FUN_00101f5c();
int FUN_00016938(int);                                          /* tolower */
bool FUN_001023b4(const char *path, int mode);
int FUN_00110294(MsgDialogParams *, const char *, int);
int FUN_00110370(MsgDialogParams *, int *, int);
bool FUN_00110434(MsgDialogParams *);
int FUN_002c7500(int, void *, unsigned);                        /* sceIoRead */
int FUN_002c7578(int, long long, int);                          /* sceIoLseek */
int FUN_002c7518(int);                                          /* sceIoClose */
int FUN_002c7560(int);                                          /* sceIoCloseAsync */
int FUN_002c7588(int, long long *);                             /* sceIoWaitAsyncCB */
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

static inline int CloseIo(int fd)
{
    int error = FUN_002c7560(fd);
    if (error < 0)
        return error;
    return WaitIo(fd);
}

/* The open index file. */
struct GameFile {
    int fd;                 /* negative for none */
    void Close(const char *format)
    {
        if (fd >= 0) {
            int error = CloseIo(fd);
            if (error < 0)
                FUN_00102388(format, error);
            fd = -1;
        }
    }
};

static inline void Finalize()
{
    if (DAT_003e39a0) {
        DAT_0037f19c.Close(DAT_0037f364);
        DAT_003e39a0 = false;
        FUN_00102388(DAT_0037f3a4);
    }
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

static inline unsigned Hash(const char *text)
{
    unsigned hash = 0;
    for (; *text; text++) {
        hash = hash * 31;
        hash += (unsigned char)*text;
    }
    return hash;
}

static inline const IndexEntry &Entry(int slot) { return DAT_003e39a8[slot]; }
static inline int IndexCount() { return (DAT_003e39a4->header.count ^ INDEX_KEY_COUNT) + INDEX_ADD_COUNT; }

static inline void Decode(unsigned char *to, const unsigned char *from, unsigned bytes)
{
    int key = 0;
    unsigned char last = 0;
    for (unsigned i = 0; i < bytes; i++) {
        last = (DAT_002d1058[key] ^ from[i]) - last;
        *to++ = last;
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

extern "C" bool FUN_00102f44(const char *name, void *to, unsigned size, int *missing)
{
    char key[256];
    if (missing)
        *missing = 0;
    char *end = key;
    for (unsigned i = 0; i < sizeof(key) - 1 && name[i]; i++)
        *end++ = FUN_00016938(name[i]);
    *end = 0;
    FUN_00102388("GameData::Open(%s): start.\n", key);
    unsigned hash = Hash(key);
    SearchKey search;
    search.name = key;
    search.hash = hash;
    const IndexEntry *entry = FUN_00104cac(DAT_003e39a8, DAT_003e39a8 + IndexCount(), &search, SearchTag());
    if (entry == DAT_003e39a8 + IndexCount() || hash != entry->hash) {
        FUN_00102388("ERROR: GameData::Open(): %s: file not found.\n", key);
        if (DAT_003e39b0 == MODE_OPTIONAL) {
            if (missing)
                *missing = 1;
            return true;
        }
        ShowBroken();
    }
    int slot = entry->slot ^ INDEX_KEY_SLOT;
    int bytes = Entry(slot).size ^ INDEX_KEY_SIZE;
    int offset = DAT_003e39ac[slot];
    int tries;
    if (size < (unsigned)bytes) {
        FUN_00102388("ERROR: GameData::Open(): %s: file size is too big. (%d > %u)\n", key, bytes, size);
        if (DAT_003e39b0 != MODE_OPTIONAL)
            ShowBroken();
        goto failed;
    }
    tries = 1;
retry:
    {
        int error = FUN_002c7578(DAT_0037f19c.fd, offset, 0);
        if (error < 0) {
            FUN_00102388("ERROR: GameData::Open(): sceIoLseek(): failed. 0x%08x\n", error);
            if (DAT_003e39b0 == MODE_OPTIONAL) {
                switch (error) {
                case 0x80510201:
                case 0x80510202:
                case 0x80510203:
                case 0x80510204:
                case 0x80510205:
                case 0x80510206:
                case 0x80510207:
                    goto failed;
                }
                Finalize();
                if (!FUN_001023b4("ms0:/PSP/SAVEDATA/UCUS98701GAMEDATA/GAMEDATA.BDL", DAT_003e39b0))
                    return false;
                goto retry;
            }
            goto failed;
        }
        error = FUN_002c7500(DAT_0037f19c.fd, to, bytes);
        if (error < 0) {
            FUN_00102388("ERROR: GameData::Open(): sceIoRead(): failed. 0x%08x\n", error);
            if (DAT_003e39b0 == MODE_OPTIONAL) {
                switch (error) {
                case 0x80510201:
                case 0x80510202:
                case 0x80510203:
                case 0x80510204:
                case 0x80510205:
                case 0x80510206:
                case 0x80510207:
                    goto failed;
                }
                Finalize();
                if (!FUN_001023b4("ms0:/PSP/SAVEDATA/UCUS98701GAMEDATA/GAMEDATA.BDL", DAT_003e39b0))
                    return false;
                goto retry;
            }
            goto failed;
        }
        if ((unsigned char)(DAT_003e39a4->header.coded ^ INDEX_KEY_CODED))
            Decode((unsigned char *)to, (const unsigned char *)to, bytes);
        if ((unsigned char)(DAT_003e39a4->header.checked ^ INDEX_KEY_CHECKED)) {
            unsigned crc = Checksum((const unsigned char *)to, bytes);
            if (crc != Entry(slot).crc) {
                FUN_00102388("ERROR: different CRC value [0x%08x != 0x%08x].\n", crc, Entry(slot).size ^ INDEX_KEY_SIZE);
                if (DAT_003e39b0 != MODE_OPTIONAL)
                    ShowBroken();
                goto failed;
            }
        }
        FUN_00102388("GameData::Open(%s): done.\n", key);
        if (DAT_003e39b0 == MODE_REQUIRED) {
            if (!FUN_000465ec())
                FUN_00046690();
        }
        return true;
    }
failed:
    if (DAT_003e39b0 == MODE_OPTIONAL) {
        if (DAT_0037f19c.fd >= 0) {
            int error = FUN_002c7518(DAT_0037f19c.fd);
            if (error < 0)
                FUN_00102388("ERROR: GameData::ReadFile(): sceIoClose(): failed. 0x%08x\n", error);
            DAT_0037f19c.fd = -1;
            DAT_003e39a0 = false;
        }
        Dialog dialog;
        FUN_00110294(&dialog.params, DAT_0037f18c, DIALOG_PLAIN);
        FUN_0004658c();
        FUN_00101f5c();
        dialog.button = 0;
        for (;;) {
            if (dialog.Poll() < 0)
                break;
            if (dialog.button) {
                FUN_0004652c();
                Finalize();
                if (FUN_001023b4("ms0:/PSP/SAVEDATA/UCUS98701GAMEDATA/GAMEDATA.BDL", DAT_003e39b0))
                    goto retry;
                break;
            }
            FUN_00101f5c();
        }
        FUN_0004652c();
        return false;
    }
    if (tries-- > 0) {
        Finalize();
        FUN_001023b4("ms0:/PSP/GAME/NPUG70099/FILE.BDL", DAT_003e39b0);
        goto retry;
    }
    if (!FUN_000465ec())
        FUN_00046618();
    {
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
                if (FUN_00110434(&dialog.params)) {
                    Finalize();
                    FUN_001023b4("ms0:/PSP/GAME/NPUG70099/FILE.BDL", DAT_003e39b0);
                    goto retry;
                }
                FUN_00110294(&dialog.params, DAT_0037f198, DIALOG_OK);
                dialog.button = 0;
            }
            FUN_00101f5c();
        }
        FUN_0004652c();
    }
    return false;
}
