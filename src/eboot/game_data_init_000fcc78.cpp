/* HSTMATCH module=EBOOT.BIN start=0x000fcc78 end=0x000fd850 symbol=FUN_000fcc78 lang=c++ rodata=0x002c0dc4 data=0x002d84a8 helpers=FUN_000fcc4c@0x000fcc4c-0x000fcc78 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the other writer of the volatile flag is the power callback 0x00291434; the attempts are a loop with continue, and only the question leaves its own loop with goto; exact match verified; names and types await human review. MATCH-PENDING matching idiom: `goto retry` leaves the loop of the question for the next attempt; leaving it with break, with return in the other exit, is 25 words off. */
/* GameData::Initialize: opens the installed game data, reads and decodes its index (see docs/BDL-INDEX-FORMAT) and works out
   the offset of every file. Errors show a message: fatal ones for ever, others with the choice to try again. */
#include "hst/game_data.h"
#include "hst/utility_params.h"

#define SECTOR 64
#define ERROR_NO_SUCH_DEVICE 0x80020321
#define ERROR_FILE_READ 0x80020328
#define ERROR_ACCESS 0x8001000d

extern "C" {
extern bool DAT_0033a660;               /* done */
extern IndexFile *DAT_0033a664;
extern IndexEntry *DAT_0033a668;
extern int *DAT_0033a66c;               /* offset of every file */
extern int DAT_0033a670;                /* mode */
extern volatile unsigned char DAT_0034a80c;      /* 1 while the system is suspended; written by the power callback 0x00291434, which runs during the waits below */
extern const unsigned char DAT_002c0db4[16];
extern const char *DAT_002d836c;        /* message: no game data */
extern const char *DAT_002d8370;        /* message: try again? */
extern const char *DAT_002d8374;        /* message: broken */
extern const char *DAT_002d8378;        /* message: stopped */
extern char DAT_002d837c[256];
extern struct GameFile DAT_002d847c;    /* the open index file */
int FUN_000143b0(char *, const char *, ...);
void FUN_0004642c();
void FUN_0004648c();
bool FUN_000464ec();
void FUN_00046518();
void FUN_00046590();
void FUN_000fc820();
int FUN_0010a4d4(MsgDialogParams *, const char *, int);
int FUN_0010a5b0(MsgDialogParams *, int *, int);
bool FUN_0010a674(MsgDialogParams *);
int FUN_002b7718(int, int, const void *, int, void *, int);     /* sceIoIoctl */
int FUN_002b7728(int, long long, int);                          /* sceIoLseekAsync */
int FUN_002b7738(int);                                          /* sceIoClose */
int FUN_002b7748(int, void *, unsigned);                        /* sceIoReadAsync */
int FUN_002b7788(int);                                          /* sceIoCloseAsync */
int FUN_002b7790(const char *, int, int);                       /* sceIoOpen */
int FUN_002b77b0(int, long long *);                             /* sceIoWaitAsyncCB */
int FUN_002b7958(unsigned);                                     /* sceKernelDelayThreadCB */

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

static inline int ReadIo(int fd, void *to, unsigned bytes)
{
    int error = FUN_002b7748(fd, to, bytes);
    if (error < 0)
        return error;
    return WaitIo(fd);
}

static inline int SeekIo(int fd, long long offset, int from)
{
    int error = FUN_002b7728(fd, offset, from);
    if (error < 0)
        return error;
    return WaitIo(fd);
}

static inline int CloseIo(int fd)
{
    int error = FUN_002b7788(fd);
    if (error < 0)
        return error;
    return WaitIo(fd);
}

static inline int OpenIo(const char *path)
{
    int fd = FUN_002b7790(path, 0x40000001, 0);
    if (fd < 0)
        return fd;
    int error = FUN_002b7718(fd, 0x04100001, DAT_002c0db4, 16, 0, 0);
    if (error < 0) {
        FUN_002b7738(fd);
        fd = error;
    }
    return fd;
}

/* The open index file. */
struct GameFile {
    int fd;                 /* negative for none */
    int Read(void *to, unsigned bytes) { return ReadIo(fd, to, bytes); }
    int Seek(long long offset, int from) { return SeekIo(fd, offset, from); }
    void Close(const char *format = "ERROR: GameData::Initialize(): sceIoCloseCB(): failed. 0x%08x\n")
    {
        if (fd >= 0) {
            int error = CloseIo(fd);
            if (error < 0)
                FUN_000fcc4c(format, error);
            fd = -1;
        }
    }
};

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

extern "C" bool FUN_000fcc78(const char *path, int mode)
{
    if (DAT_0033a660)
        return true;
    FUN_000fcc4c("GameData::Initialize(): start.\n");
    DAT_0033a670 = mode;
retry:
    for (;;) {
        FUN_000fcc4c("GameData::Initialize(): Game Data is [%s]\n", path);
        DAT_002d847c.fd = OpenIo(path);
        if (DAT_002d847c.fd < 0) {
            FUN_000fcc4c("ERROR: GameData::Initialize(): sceIoOpenCB(): failed. 0x%08x\n", DAT_002d847c.fd);
            if (DAT_0033a670 == MODE_OPTIONAL) {
                switch (DAT_002d847c.fd) {
                case 0x80510201:
                case 0x80510202:
                case 0x80510203:
                case 0x80510204:
                case 0x80510205:
                case 0x80510206:
                case 0x80510207:
                    break;
                default:
                    return false;
                }
            } else if ((DAT_002d847c.fd == ERROR_NO_SUCH_DEVICE || DAT_002d847c.fd == ERROR_FILE_READ || DAT_002d847c.fd == ERROR_ACCESS) && DAT_0034a80c) {
                while (DAT_0034a80c)
                    FUN_002b7958(1000000);
                continue;
            }
        } else {
            IndexHeader *header = &DAT_0033a664->header;
            int error = DAT_002d847c.Read(header, sizeof(IndexHeader));
            if (error < 0) {
                FUN_000fcc4c("ERROR: GameData::Initialize(): sceIoReadCB(): failed. 0x%08x\n", error);
                if (DAT_0033a670 != MODE_OPTIONAL) {
                    switch (error) {
                    case 0x80220087:
                    case 0x80220088:
                    case 0x80220089:
                    case 0x8022008b:
                    case 0x8022008c:
                    case ERROR_FILE_READ:
                        DAT_002d847c.Close();
                        continue;
                    }
                }
            } else {
                if (!IsIndex(header)) {
                    FUN_000fcc4c("ERROR: GameData::Initialize(): file is broken.\n");
                    ShowBroken();
                }
                int count = (header->count ^ INDEX_KEY_COUNT) + INDEX_ADD_COUNT;
                int nameBytes = header->nameBytes ^ INDEX_KEY_NAMES;
                int bytes = (count + 1) * sizeof(IndexEntry);
                bytes += nameBytes;
                error = DAT_002d847c.Seek(0, 0);
                if (error < 0) {
                    FUN_000fcc4c("ERROR: GameData::Initialize(): sceIoLseekCB(): failed. 0x%08x\n", error);
                    ShowBroken();
                }
                error = DAT_002d847c.Read(DAT_0033a664, bytes);
                if (error < 0) {
                    FUN_000fcc4c("ERROR: GameData::Initialize(): sceIoReadCB(): failed. 0x%08x\n", error);
                    ShowBroken();
                }
                char *names = DAT_0033a664->names;
                DAT_0033a668 = (IndexEntry *)&DAT_0033a664->names[nameBytes];
                for (int i = 0; i < count; i++)
                    DAT_0033a668[i].name = (int)(names + (DAT_0033a668[i].name ^ INDEX_KEY_NAME));
                int offset = RoundUp(bytes);
                for (int i = 0; i < count; i++) {
                    DAT_0033a66c[i] = offset;
                    offset += RoundUp(DAT_0033a668[i].size ^ INDEX_KEY_SIZE);
                }
                FUN_000143b0(DAT_002d837c, "ms0:/PSP/SAVEDATA/UCUS98701GAMEDATA/GAMEDATA.BDL@dnas,%x", (unsigned)DAT_002c0db4);
                DAT_0033a660 = true;
                FUN_000fcc4c("GameData::Initialize(): done.\n");
                if (DAT_0033a670 == MODE_REQUIRED) {
                    if (!FUN_000464ec())
                        FUN_00046590();
                }
                return true;
            }
        }
        if (DAT_0033a670 == MODE_OPTIONAL) {
            DAT_002d847c.Close();
            Dialog dialog;
            FUN_0010a4d4(&dialog.params, DAT_002d836c, DIALOG_PLAIN);
            FUN_0004648c();
            FUN_000fc820();
            dialog.button = 0;
            for (;;) {
                if (dialog.Poll() < 0 || dialog.button != 0)
                    break;
                FUN_000fc820();
            }
            FUN_0004642c();
            return false;
        }
        if (!FUN_000464ec())
            FUN_00046518();
        Dialog dialog;
        FUN_0010a4d4(&dialog.params, DAT_002d8370, DIALOG_YESNO);
        FUN_0004648c();
        FUN_000fc820();
        dialog.button = 0;
        for (;;) {
            if (dialog.Poll() < 0)
                break;
            if (dialog.button) {
                if (FUN_0010a674(&dialog.params)) {
                    FUN_0004642c();
                    goto retry;
                }
                FUN_0010a4d4(&dialog.params, DAT_002d8378, DIALOG_OK);
                dialog.button = 0;
            }
            FUN_000fc820();
        }
        FUN_0004642c();
        return false;
    }
}
