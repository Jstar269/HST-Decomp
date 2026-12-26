/* HSTMATCH module=hstp_trans_main.prx start=0x002aad30 end=0x002aaf94 symbol=FUN_002aad30 lang=c99 helpers=FUN_002a9808@0x002a9808-0x002a9834 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. The local logger is placed by helpers=. */
#include "hst/net_xfer.h"

extern const char DAT_002db9d4[];
extern const char DAT_002db95c[];
extern const char DAT_002db930[];
extern const char DAT_002db924[];
extern const char DAT_002db90c[];
extern const char DAT_002db9a8[];
extern const char DAT_002db99c[];
extern const char DAT_002db984[];
extern int FUN_002c7580(int, int *);
extern int FUN_002c7528(int, char *, int);
extern int FUN_00104e48(RefObj *, char *, int);
extern void FUN_00011090(char *, char *, int);
extern void FUN_002c76f8(int);
static void FUN_002a9808(...) {}

#define RETRY_DELAY_USEC 100
#define HST_ASSERT_287(cond) do { if (!(cond)) { FUN_002a9808(DAT_002db930, DAT_002db924, DAT_002db90c, 287); for (;;) {} } } while (0)
#define HST_ASSERT_316(cond) do { if (!(cond)) { FUN_002a9808(DAT_002db9a8, DAT_002db99c, DAT_002db984, 316); for (;;) {} } } while (0)

void FUN_002aad30(XferState *x)
{
    int res[2];
    int r;
    int e;
    int n;

    if (x->spillLeft > 0) {
        r = FUN_00104e48(x->ring, x->spillPtr, x->spillLeft);
        x->spillLeft = x->spillLeft - r;
        x->spillPtr = x->spillPtr + r;
        if (x->spillLeft == 0) {
            e = FUN_002c7528(x->fd, x->recvBuf, XFER_RECV_SIZE);
            if (e != 0)
                FUN_002a9808(DAT_002db95c, e);
            HST_ASSERT_287(e >= 0);
        }
        return;
    }
    {
        r = FUN_002c7580(x->fd, res);
        if (r == 0) {
            n = res[0];
            if (n < 0) {
                FUN_002a9808(DAT_002db9d4, n);
                FUN_002c76f8(RETRY_DELAY_USEC);
                e = FUN_002c7528(x->fd, x->recvBuf, XFER_RECV_SIZE);
                if (e != 0)
                    FUN_002a9808(DAT_002db95c, e);
                HST_ASSERT_287(e >= 0);
            } else {
                HST_ASSERT_316(n >= 0);
                x->recvLen = n;
                r = FUN_00104e48(x->ring, x->recvBuf, n);
                if (r < x->recvLen) {
                    x->spillLeft = x->recvLen - r;
                    x->spillPtr = x->spillBuf;
                    FUN_00011090(x->spillBuf, x->recvBuf + r,
                                 x->spillLeft);
                } else {
                    e = FUN_002c7528(x->fd, x->recvBuf, XFER_RECV_SIZE);
                    if (e != 0)
                        FUN_002a9808(DAT_002db95c, e);
                    HST_ASSERT_287(e >= 0);
                }
            }
        }
    }
}
