/* HSTMATCH module=EBOOT.BIN start=0x000fd850 end=0x000fe430 symbol=FUN_000fd850 lang=c++ rodata=0x002c0de0 data=0x002d86e0 helpers=FUN_000fcc4c@0x000fcc4c-0x000fcc78 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern bool DAT_0033a660;               /* done */
extern IndexFile *DAT_0033a664;
extern IndexEntry *DAT_0033a668;
extern int *DAT_0033a66c;               /* offset of every file */
extern int DAT_0033a670;                /* mode */
extern const unsigned char DAT_002c0d94[32];    /* key of the coded files */
extern const unsigned DAT_00339c40[256];        /* checksum table */
extern const char DAT_002d8680[];   /* "ERROR: GameData::Finalize(): sceIoCloseCB(): failed. 0x%08x\n" */
extern const char DAT_002d86c0[];   /* "GameData::Finalize(): done.\n" */
extern const char *DAT_002d836c;        /* message: no game data */
extern const char *DAT_002d8370;        /* message: try again? */
extern const char *DAT_002d8374;        /* message: broken */
extern const char *DAT_002d8378;        /* message: stopped */
extern struct GameFile DAT_002d847c;    /* the open index file */
void FUN_0004642c();
void FUN_0004648c();
bool FUN_000464ec();
void FUN_00046518();
void FUN_00046590();
void FUN_000fc820();
int FUN_00016938(int);                                          /* tolower */
bool FUN_000fcc78(const char *path, int mode);
int FUN_0010a4d4(MsgDialogParams *, const char *, int);
int FUN_0010a5b0(MsgDialogParams *, int *, int);
bool FUN_0010a674(MsgDialogParams *);
int FUN_002b7720(int, void *, unsigned);                        /* sceIoRead */
int FUN_002b77a0(int, long long, int);                          /* sceIoLseek */
int FUN_002b7738(int);                                          /* sceIoClose */
int FUN_002b7788(int);                                          /* sceIoCloseAsync */
int FUN_002b77b0(int, long long *);                             /* sceIoWaitAsyncCB */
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

static inline int CloseIo(int fd)
{
    int error = FUN_002b7788(fd);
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
                FUN_000fcc4c(format, error);
            fd = -1;
        }
    }
};

static inline void Finalize()
{
    if (DAT_0033a660) {
        DAT_002d847c.Close(DAT_002d8680);
        DAT_0033a660 = false;
        FUN_000fcc4c(DAT_002d86c0);
    }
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

static inline unsigned Hash(const char *text)
{
    unsigned hash = 0;
    for (; *text; text++) {
        hash = hash * 31;
        hash += (unsigned char)*text;
    }
    return hash;
}

static inline const IndexEntry &Entry(int slot) { return DAT_0033a668[slot]; }
static inline int IndexCount() { return (DAT_0033a664->header.count ^ INDEX_KEY_COUNT) + INDEX_ADD_COUNT; }

static inline void Decode(unsigned char *to, const unsigned char *from, unsigned bytes)
{
    int key = 0;
    unsigned char last = 0;
    for (unsigned i = 0; i < bytes; i++) {
        last = (DAT_002c0d94[key] ^ from[i]) - last;
        *to++ = last;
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

extern "C" bool FUN_000fd850(const char *name, void *to, unsigned size, int *missing)
{
    char key[256];
    if (missing)
        *missing = 0;
    char *end = key;
    for (unsigned i = 0; i < sizeof(key) - 1 && name[i]; i++)
        *end++ = FUN_00016938(name[i]);
    *end = 0;
    FUN_000fcc4c("GameData::Open(%s): start.\n", key);
    unsigned hash = Hash(key);
    SearchKey search;
    search.name = key;
    search.hash = hash;
    const IndexEntry *entry = FUN_000ff414(DAT_0033a668, DAT_0033a668 + IndexCount(), &search, SearchTag());
    if (entry == DAT_0033a668 + IndexCount() || hash != entry->hash) {
        FUN_000fcc4c("ERROR: GameData::Open(): %s: file not found.\n", key);
        if (DAT_0033a670 == MODE_OPTIONAL) {
            if (missing)
                *missing = 1;
            return true;
        }
        ShowBroken();
    }
    int slot = entry->slot ^ INDEX_KEY_SLOT;
    int bytes = Entry(slot).size ^ INDEX_KEY_SIZE;
    int offset = DAT_0033a66c[slot];
    int tries;
    if (size < (unsigned)bytes) {
        FUN_000fcc4c("ERROR: GameData::Open(): %s: file size is too big. (%d > %u)\n", key, bytes, size);
        if (DAT_0033a670 != MODE_OPTIONAL)
            ShowBroken();
        goto failed;
    }
    tries = 1;
retry:
    {
        int error = FUN_002b77a0(DAT_002d847c.fd, offset, 0);
        if (error < 0) {
            FUN_000fcc4c("ERROR: GameData::Open(): sceIoLseek(): failed. 0x%08x\n", error);
            if (DAT_0033a670 == MODE_OPTIONAL) {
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
                if (!FUN_000fcc78("ms0:/PSP/SAVEDATA/UCUS98701GAMEDATA/GAMEDATA.BDL", DAT_0033a670))
                    return false;
                goto retry;
            }
            goto failed;
        }
        error = FUN_002b7720(DAT_002d847c.fd, to, bytes);
        if (error < 0) {
            FUN_000fcc4c("ERROR: GameData::Open(): sceIoRead(): failed. 0x%08x\n", error);
            if (DAT_0033a670 == MODE_OPTIONAL) {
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
                if (!FUN_000fcc78("ms0:/PSP/SAVEDATA/UCUS98701GAMEDATA/GAMEDATA.BDL", DAT_0033a670))
                    return false;
                goto retry;
            }
            goto failed;
        }
        if ((unsigned char)(DAT_0033a664->header.coded ^ INDEX_KEY_CODED))
            Decode((unsigned char *)to, (const unsigned char *)to, bytes);
        if ((unsigned char)(DAT_0033a664->header.checked ^ INDEX_KEY_CHECKED)) {
            unsigned crc = Checksum((const unsigned char *)to, bytes);
            if (crc != Entry(slot).crc) {
                FUN_000fcc4c("ERROR: different CRC value [0x%08x != 0x%08x].\n", crc, Entry(slot).size ^ INDEX_KEY_SIZE);
                if (DAT_0033a670 != MODE_OPTIONAL)
                    ShowBroken();
                goto failed;
            }
        }
        FUN_000fcc4c("GameData::Open(%s): done.\n", key);
        if (DAT_0033a670 == MODE_REQUIRED) {
            if (!FUN_000464ec())
                FUN_00046590();
        }
        return true;
    }
failed:
    if (DAT_0033a670 == MODE_OPTIONAL) {
        if (DAT_002d847c.fd >= 0) {
            int error = FUN_002b7738(DAT_002d847c.fd);
            if (error < 0)
                FUN_000fcc4c("ERROR: GameData::ReadFile(): sceIoClose(): failed. 0x%08x\n", error);
            DAT_002d847c.fd = -1;
            DAT_0033a660 = false;
        }
        Dialog dialog;
        FUN_0010a4d4(&dialog.params, DAT_002d836c, DIALOG_PLAIN);
        FUN_0004648c();
        FUN_000fc820();
        dialog.button = 0;
        for (;;) {
            if (dialog.Poll() < 0)
                break;
            if (dialog.button) {
                FUN_0004642c();
                Finalize();
                if (FUN_000fcc78("ms0:/PSP/SAVEDATA/UCUS98701GAMEDATA/GAMEDATA.BDL", DAT_0033a670))
                    goto retry;
                break;
            }
            FUN_000fc820();
        }
        FUN_0004642c();
        return false;
    }
    if (tries-- > 0) {
        Finalize();
        FUN_000fcc78("ms0:/PSP/GAME/NPUG70099/FILE.BDL", DAT_0033a670);
        goto retry;
    }
    if (!FUN_000464ec())
        FUN_00046518();
    {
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
                if (FUN_0010a674(&dialog.params)) {
                    Finalize();
                    FUN_000fcc78("ms0:/PSP/GAME/NPUG70099/FILE.BDL", DAT_0033a670);
                    goto retry;
                }
                FUN_0010a4d4(&dialog.params, DAT_002d8378, DIALOG_OK);
                dialog.button = 0;
            }
            FUN_000fc820();
        }
        FUN_0004642c();
    }
    return false;
}
