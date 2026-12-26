/* HSTMATCH module=hstp_trans_main.prx start=0x002aafa4 end=0x002ab1ec symbol=FUN_002aafa4 lang=c99 */
/* Reconstruction by an AI agent: port of bundle_read_002aa06c.c from the same module, addresses and asserts taken from the disassembly (lane agy1224h3, Claude Sonnet 5.6); exact match verified; names and types await human review. */
extern const char DAT_002db65c[];
extern const char DAT_002db644[];
extern const char DAT_002db62c[];
extern void FUN_002a9808(const char *, ...);
#include "hst/net_adhoc.h"

extern void FUN_00061070(int, int);
extern void FUN_0001b584(void);

extern void FUN_002c76f8(int);
extern int FUN_002c7568(char *, int, int);
extern long long FUN_002c7578(int, long long, int);
extern int FUN_002c7500(int, void *, int);
extern int FUN_002c7518(int);

extern int DAT_003ba300;

extern char DAT_002db688[];
extern char DAT_002db6b0[];
extern char DAT_002db6d8[];

#define DRIVE_READY_BIT 0x20 /* drive-status bit polled until set */
#define POLL_USEC 1000000

/* Bundle-read modes (NetCtx.mode) */
enum { BUNDLE_IDLE = 0, BUNDLE_RESET = 3, BUNDLE_READ = 4 };

/* Sets the bundle-read mode; in BUNDLE_READ it opens the bundle file, sizes it and reads it into ctx->bundle. */
static inline void SetMode_002aafa4(NetCtx *ctx, int mode)
{
    int fd;
    int n;

    ctx->mode = mode;
    switch (ctx->mode) {
    case BUNDLE_IDLE:
        break;
    case BUNDLE_RESET:
        ctx->count = 0;
        break;
    case BUNDLE_READ:
        FUN_00061070(DAT_003ba300, 1);
        FUN_0001b584();
        FUN_002a9808(DAT_002db6d8, DAT_002db6b0);
        while ((fd = FUN_002c7568(DAT_002db688, 1, 0)) < 0) {
            FUN_0001b584();
        }
        ctx->bundleSize = (int)FUN_002c7578(fd, 0LL, 2);
        while (ctx->bundleSize < 0) {
            FUN_0001b584();
            ctx->bundleSize = (int)FUN_002c7578(fd, 0LL, 2);
        }
        while (FUN_002c7578(fd, 0LL, 0) < 0) {
            FUN_0001b584();
        }
        for (;;) {
            n = ctx->bundleSize;
            if (FUN_002c7500(fd, ctx->bundle, n) == n)
                break;
            FUN_002c76f8(POLL_USEC);
        }
        n = FUN_002c7518(fd);
        while (n < 0) {
            FUN_002c76f8(POLL_USEC);
            n = FUN_002c7518(fd);
        }
        if (!(ctx->bundleSize > 0)) { FUN_002a9808(DAT_002db65c, DAT_002db644, DAT_002db62c, 950); for (;;) {} }
        FUN_00061070(DAT_003ba300, 0);
        break;
    }
}

extern int FUN_00110370(void *, int *, int);

int FUN_002aafa4(NetCtx *ctx)
{
    int status = 0;
    int r = FUN_00110370(ctx->buf10, &status, 2);
    if (status != 0 || r < 0)
        SetMode_002aafa4(ctx, 9);
    return 0;
}
