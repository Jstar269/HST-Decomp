/* HSTMATCH module=EBOOT.BIN start=0x002908cc end=0x00290b0c symbol=FUN_002908cc lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8, Claude Opus 5.6); exact match verified; names and types await human review. */

#define PSMF_STATUS_NONE 0
#define PSMF_STATUS_INIT 1
#define PSMF_STATUS_STANDBY 2
#define PSMF_STATUS_PLAYING 4
#define PSMF_STATUS_FINISHED 0x200
#define POLL_MICROSECONDS 1000
#define NO_THREAD (-1)

struct MoviePlayer {
    int player;             /* 0x00 */
    char pad04[0x28 - 0x04];
    bool initialized;       /* 0x28 */
    bool playing;           /* 0x29 */
    char pad2a[0x64 - 0x2a];
    int videoThread;        /* 0x64 */
    char pad68[0x80 - 0x68];
    int audioThread;        /* 0x80 */
};

extern "C" {
extern const char DAT_002cabbc[];   /* "ERROR: sceKernelDeleteThread(): 0x%08x\n" */
extern const char DAT_002cabe4[];   /* "ERROR: sceKernelWaitThreadEndCB(): 0x%08x\n" */
extern const char DAT_002ff3bc[];   /* "ERROR: scePsmfPlayerStop(): 0x%08x\n" */
extern const char DAT_002ff3e0[];   /* "ERROR: scePsmfPlayerBreak(): 0x%08x\n" */
extern const char DAT_002ff408[];   /* "ERROR: scePsmfPlayerReleasePsmf(): 0x%08x\n" */
extern const char DAT_002ff434[];   /* "SUCCESS: scePsmfPlayerBreak()\n" */
extern const char DAT_002ff534[];   /* "ERROR: not initialized.\n" */
extern const char DAT_002ff6c8[];   /* "ERROR: scePsmfPlayerGetCurrentStatus()[0]: 0x%08x\n" */
extern const char DAT_002ff6fc[];   /* "Movie Stop (0x%08x)\n" */
extern const char DAT_002ff714[];   /* "Movie Stop\n" */
void FUN_0028fb44(const char *format, ...);
void FUN_002b7958(int microseconds);
int FUN_002b7980(int thread, unsigned *timeout);
int FUN_002b79a8(int thread);
int FUN_002b7e78(MoviePlayer *self);
int FUN_002b7e90(MoviePlayer *self);
int FUN_002b7ed8(MoviePlayer *self);
int FUN_002b7ee0(MoviePlayer *self);
}

static inline void WaitThread(const int &thread)
{
    if (thread >= 0) {
        int error = FUN_002b7980(thread, 0);
        if (error != 0) {
            FUN_0028fb44(DAT_002cabe4, error);
        }
    }
}

static inline void DeleteThread(int &thread)
{
    if (thread >= 0) {
        int error = FUN_002b79a8(thread);
        if (error != 0) {
            FUN_0028fb44(DAT_002cabbc, error);
        }
        thread = NO_THREAD;
    }
}

/* Stops the movie and its two threads. */
extern "C" int FUN_002908cc(MoviePlayer *self)
{
    if (!self->initialized) {
        FUN_0028fb44(DAT_002ff534);
        return 0;
    }
    int ok = 1;
    int status = FUN_002b7ee0(self);
    if (status < 0) {
        FUN_0028fb44(DAT_002ff6c8, status);
        ok = 0;
    }
    if (status != PSMF_STATUS_PLAYING && status != PSMF_STATUS_FINISHED) {
        self->playing = false;
        FUN_0028fb44(DAT_002ff6fc, status);
        return 1;
    }
    int error = FUN_002b7e78(self);
    if (error != 0) {
        FUN_0028fb44(DAT_002ff3bc, error);
        ok = 0;
    }
    for (;;) {
        int now = FUN_002b7ee0(self);
        if (now < 0 || now == PSMF_STATUS_STANDBY) {
            break;
        }
        FUN_002b7958(POLL_MICROSECONDS);
    }
    WaitThread(self->audioThread);
    DeleteThread(self->audioThread);
    WaitThread(self->videoThread);
    DeleteThread(self->videoThread);
    error = FUN_002b7ed8(self);
    if (error != 0) {
        FUN_0028fb44(DAT_002ff408, error);
        ok = 0;
    }
    if (status != PSMF_STATUS_INIT && status != PSMF_STATUS_NONE) {
        error = FUN_002b7e90(self);
        if (error != 0) {
            FUN_0028fb44(DAT_002ff3e0, error);
            ok = 0;
        }
        FUN_0028fb44(DAT_002ff434);
    }
    self->playing = false;
    FUN_0028fb44(DAT_002ff714);
    return ok != 0;
}
