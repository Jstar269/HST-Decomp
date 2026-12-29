/* HSTMATCH module=hstp_trans_main.prx start=0x001023b4 end=0x00102f44 symbol=FUN_001023b4 lang=c++ rodata=0x002d1078 data=0x0037f1c8 helpers=FUN_00102388@0x00102388-0x001023b4 */
/* Reconstruction by an AI agent: port of game_data_init_000fcc78.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the other writer of the volatile flag is the power callback 0x002a2a40; the attempts are a loop with continue, and only the question leaves its own loop with goto; exact match verified; names and types await human review. MATCH-PENDING matching idiom: `goto retry` leaves the loop of the question for the next attempt; leaving it with break, with return in the other exit, is 25 words off. */
/* GameData::Initialize: opens the installed game data, reads and decodes its index (see docs/BDL-INDEX-FORMAT) and works out
   the offset of every file. Errors show a message: fatal ones for ever, others with the choice to try again. */
#include "hst/game_data.h"
#include "hst/utility_params.h"

#define SECTOR 64
#define ERROR_NO_SUCH_DEVICE 0x80020321
#define ERROR_FILE_READ 0x80020328
#define ERROR_ACCESS 0x8001000d

extern "C" {
extern bool DAT_003e39a0;               /* done */
extern IndexFile *DAT_003e39a4;
extern IndexEntry *DAT_003e39a8;
extern int *DAT_003e39ac;               /* offset of every file */
extern int DAT_003e39b0;                /* mode */
extern volatile unsigned char DAT_003f3b3c;      /* 1 while the system is suspended; written by the power callback 0x002a2a40, which runs during the waits below */
extern const char *DAT_0037f18c;        /* message: no game data */
extern const char *DAT_0037f190;        /* message: try again? */
extern const char *DAT_0037f194;        /* message: broken */
extern const char *DAT_0037f198;        /* message: stopped */
extern char DAT_0037f09c[256];
extern struct GameFile DAT_0037f19c;    /* the open index file */
void FUN_0004652c();
void FUN_0004658c();
bool FUN_000465ec();
void FUN_00046618();
void FUN_00046690();
void FUN_00101f5c();
int FUN_00110294(MsgDialogParams *, const char *, int);
int FUN_00110370(MsgDialogParams *, int *, int);
bool FUN_00110434(MsgDialogParams *);
int FUN_002c7508(int, long long, int);                          /* sceIoLseekAsync */
int FUN_002c7528(int, void *, unsigned);                        /* sceIoReadAsync */
int FUN_002c7560(int);                                          /* sceIoCloseAsync */
int FUN_002c7520(const char *, int, int);                       /* sceIoOpenAsync */
int FUN_002c7588(int, long long *);                             /* sceIoWaitAsyncCB */
int FUN_002c76f8(unsigned);                                     /* sceKernelDelayThreadCB */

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

static inline int ReadIo(int fd, void *to, unsigned bytes)
{
    int error = FUN_002c7528(fd, to, bytes);
    if (error < 0)
        return error;
    return WaitIo(fd);
}

static inline int SeekIo(int fd, long long offset, int from)
{
    int error = FUN_002c7508(fd, offset, from);
    if (error < 0)
        return error;
    return WaitIo(fd);
}

static inline int CloseIo(int fd)
{
    int error = FUN_002c7560(fd);
    if (error < 0)
        return error;
    return WaitIo(fd);
}

static inline int OpenIo(const char *path)
{
    int fd = FUN_002c7520(path, 1, 0);
    if (fd < 0)
        return fd;
    long long result;
    int error = FUN_002c7588(fd, &result);
    if (error == 0)
        return (int)result;
    return error;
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
                FUN_00102388(format, error);
            fd = -1;
        }
    }
};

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

extern "C" bool FUN_001023b4(const char *path, int mode)
{
    if (DAT_003e39a0)
        return true;
    FUN_00102388("GameData::Initialize(): start.\n");
    DAT_003e39b0 = mode;
retry:
    for (;;) {
        FUN_00102388("GameData::Initialize(): Game Data is [%s]\n", path);
        DAT_0037f19c.fd = OpenIo(path);
        if (DAT_0037f19c.fd < 0) {
            FUN_00102388("ERROR: GameData::Initialize(): sceIoOpenCB(): failed. 0x%08x\n", DAT_0037f19c.fd);
            if (DAT_003e39b0 == MODE_OPTIONAL) {
                switch (DAT_0037f19c.fd) {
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
            } else if ((DAT_0037f19c.fd == ERROR_NO_SUCH_DEVICE || DAT_0037f19c.fd == ERROR_FILE_READ || DAT_0037f19c.fd == ERROR_ACCESS) && DAT_003f3b3c) {
                while (DAT_003f3b3c)
                    FUN_002c76f8(1000000);
                continue;
            }
        } else {
            IndexHeader *header = &DAT_003e39a4->header;
            int error = DAT_0037f19c.Read(header, sizeof(IndexHeader));
            if (error < 0) {
                FUN_00102388("ERROR: GameData::Initialize(): sceIoReadCB(): failed. 0x%08x\n", error);
                if (DAT_003e39b0 != MODE_OPTIONAL) {
                    switch (error) {
                    case 0x80220087:
                    case 0x80220088:
                    case 0x80220089:
                    case 0x8022008b:
                    case 0x8022008c:
                    case ERROR_FILE_READ:
                        DAT_0037f19c.Close();
                        continue;
                    }
                }
            } else {
                if (!IsIndex(header)) {
                    FUN_00102388("ERROR: GameData::Initialize(): file is broken.\n");
                    ShowBroken();
                }
                int count = (header->count ^ INDEX_KEY_COUNT) + INDEX_ADD_COUNT;
                int nameBytes = header->nameBytes ^ INDEX_KEY_NAMES;
                int bytes = (count + 1) * sizeof(IndexEntry);
                bytes += nameBytes;
                error = DAT_0037f19c.Seek(0, 0);
                if (error < 0) {
                    FUN_00102388("ERROR: GameData::Initialize(): sceIoLseekCB(): failed. 0x%08x\n", error);
                    ShowBroken();
                }
                error = DAT_0037f19c.Read(DAT_003e39a4, bytes);
                if (error < 0) {
                    FUN_00102388("ERROR: GameData::Initialize(): sceIoReadCB(): failed. 0x%08x\n", error);
                    ShowBroken();
                }
                char *names = DAT_003e39a4->names;
                DAT_003e39a8 = (IndexEntry *)&DAT_003e39a4->names[nameBytes];
                for (int i = 0; i < count; i++)
                    DAT_003e39a8[i].name = (int)(names + (DAT_003e39a8[i].name ^ INDEX_KEY_NAME));
                int offset = RoundUp(bytes);
                for (int i = 0; i < count; i++) {
                    DAT_003e39ac[i] = offset;
                    offset += RoundUp(DAT_003e39a8[i].size ^ INDEX_KEY_SIZE);
                }
                DAT_003e39a0 = true;
                FUN_00102388("GameData::Initialize(): done.\n");
                if (DAT_003e39b0 == MODE_REQUIRED) {
                    if (!FUN_000465ec())
                        FUN_00046690();
                }
                return true;
            }
        }
        if (DAT_003e39b0 == MODE_OPTIONAL) {
            DAT_0037f19c.Close();
            Dialog dialog;
            FUN_00110294(&dialog.params, DAT_0037f18c, DIALOG_PLAIN);
            FUN_0004658c();
            FUN_00101f5c();
            dialog.button = 0;
            for (;;) {
                if (dialog.Poll() < 0 || dialog.button != 0)
                    break;
                FUN_00101f5c();
            }
            FUN_0004652c();
            return false;
        }
        if (!FUN_000465ec())
            FUN_00046618();
        Dialog dialog;
        FUN_00110294(&dialog.params, DAT_0037f190, DIALOG_YESNO);
        FUN_0004658c();
        FUN_00101f5c();
        dialog.button = 0;
        for (;;) {
            if (dialog.Poll() < 0)
                break;
            if (dialog.button) {
                if (FUN_00110434(&dialog.params)) {
                    FUN_0004652c();
                    goto retry;
                }
                FUN_00110294(&dialog.params, DAT_0037f198, DIALOG_OK);
                dialog.button = 0;
            }
            FUN_00101f5c();
        }
        FUN_0004652c();
        return false;
    }
}
