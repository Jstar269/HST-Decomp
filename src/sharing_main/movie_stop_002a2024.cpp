/* HSTMATCH module=hstp_trans_main.prx start=0x002a2024 end=0x002a2214 symbol=FUN_002a2024 lang=c++ helpers=FUN_002a130c@0x002a130c-0x002a1338 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. The local logger is placed by helpers=. */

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
extern const char DAT_002db1f0[];   /* "ERROR: sceKernelDeleteThread(): 0x%08x\n" */
extern const char DAT_002db218[];   /* "ERROR: sceKernelWaitThreadEndCB(): 0x%08x\n" */
extern const char DAT_003a8310[];   /* "ERROR: scePsmfPlayerStop(): 0x%08x\n" */
extern const char DAT_003a8334[];   /* "ERROR: scePsmfPlayerReleasePsmf(): 0x%08x\n" */
extern const char DAT_003a8440[];   /* "ERROR: not initialized.\n" */
extern const char DAT_003a85d4[];   /* "ERROR: scePsmfPlayerGetCurrentStatus()[0]: 0x%08x\n" */
extern const char DAT_003a8608[];   /* "Movie Stop (0x%08x)\n" */
extern const char DAT_003a8620[];   /* "Movie Stop\n" */
static void FUN_002a130c(...) {}
void FUN_002c76f8(int microseconds);
int FUN_002c7720(int thread, unsigned *timeout);
int FUN_002c7748(int thread);
int FUN_002c7c00(MoviePlayer *self);
int FUN_002c7c58(MoviePlayer *self);
int FUN_002c7c60(MoviePlayer *self);
}

static inline void WaitThread(const int &thread)
{
    if (thread >= 0) {
        int error = FUN_002c7720(thread, 0);
        if (error != 0) {
            FUN_002a130c(DAT_002db218, error);
        }
    }
}

static inline void DeleteThread(int &thread)
{
    if (thread >= 0) {
        int error = FUN_002c7748(thread);
        if (error != 0) {
            FUN_002a130c(DAT_002db1f0, error);
        }
        thread = NO_THREAD;
    }
}

extern "C" int FUN_002a2024(MoviePlayer *self)
{
    if (!self->initialized) {
        FUN_002a130c(DAT_003a8440);
        return 0;
    }
    int ok = 1;
    int status = FUN_002c7c60(self);
    if (status < 0) {
        FUN_002a130c(DAT_003a85d4, status);
        ok = 0;
    }
    if (status != PSMF_STATUS_PLAYING && status != PSMF_STATUS_FINISHED) {
        self->playing = false;
        FUN_002a130c(DAT_003a8608, status);
        return 1;
    }
    int error = FUN_002c7c00(self);
    if (error != 0) {
        FUN_002a130c(DAT_003a8310, error);
        ok = 0;
    }
    for (;;) {
        int now = FUN_002c7c60(self);
        if (now < 0 || now == PSMF_STATUS_STANDBY) {
            break;
        }
        FUN_002c76f8(POLL_MICROSECONDS);
    }
    WaitThread(self->audioThread);
    DeleteThread(self->audioThread);
    WaitThread(self->videoThread);
    DeleteThread(self->videoThread);
    error = FUN_002c7c58(self);
    if (error != 0) {
        FUN_002a130c(DAT_003a8334, error);
        ok = 0;
    }
    self->playing = false;
    FUN_002a130c(DAT_003a8620);
    return ok != 0;
}
