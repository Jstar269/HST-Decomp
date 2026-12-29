/* HSTMATCH module=hstp_trans_main.prx start=0x002aa2cc end=0x002aa3b8 symbol=FUN_002aa2cc lang=c++ rodata=0x002db4c4 */
/* Clone of src/eboot/state_dispatch_table_0029b05c.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/net_xfer.h"

extern "C" void *DAT_003ea8ec;

extern "C" void FUN_002aa06c(NetCtx *, int);
extern "C" void FUN_002ac900();
extern "C" void FUN_002ac4b4();
extern "C" void FUN_002ac08c();
extern "C" void FUN_002aba38();
extern "C" void FUN_002ab1ec();
extern "C" void FUN_002aafa4();
extern "C" void FUN_002a5ba8(void *);
extern "C" void FUN_002aa3b8();

#define BUNDLE_WAIT_FRAMES 10 /* frames to wait in the reset mode before the bundle is read */

/* Per-frame dispatch on the net context's mode. */
extern "C" void FUN_002aa2cc(NetTask *task) {
    NetCtx *ctx = task->ctx;
    switch (ctx->mode) {
    case NET_MODE_BUNDLE_RESET:
        if (ctx->count >= BUNDLE_WAIT_FRAMES) FUN_002aa06c(ctx, NET_MODE_BUNDLE_READ);
        break;
    case NET_MODE_BUNDLE_READ:
        FUN_002ac900();
        break;
    case 5:
        FUN_002ac4b4();
        break;
    case 6:
        FUN_002ac08c();
        break;
    case 7:
        FUN_002aba38();
        break;
    case NET_MODE_XFER_START:
        FUN_002ab1ec();
        break;
    case NET_MODE_XFER_STOP:
        FUN_002ab1ec();
        break;
    case 10:
        FUN_002aafa4();
        FUN_002a5ba8(DAT_003ea8ec);
        break;
    case NET_MODE_XFER_RUN:
        FUN_002aa3b8();
    }
}
