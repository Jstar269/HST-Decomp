/* HSTMATCH module=EBOOT.BIN start=0x0010a5b0 end=0x0010a674 symbol=FUN_0010a5b0 lang=c++ helpers=FUN_0010a4a8@0x0010a4a8-0x0010a4d4 */
/* Reconstruction by an AI agent from the disassembly with the same-file log stub placed by helpers=; exact match verified; names and types await human review. */
#include "hst/utility_params.h"

enum {
    UTILITY_STATUS_NONE = 0,
    UTILITY_STATUS_QUIT = 3
};

extern "C" {
extern const char DAT_002d8e08[];
extern const char DAT_002d8e44[];
extern const char DAT_002d8e84[];
int FUN_0010a684(int, int);
int FUN_002b7c98(void);
int FUN_002b7c60(void);

static void FUN_0010a4a8(...)
{
}

int FUN_0010a5b0(MsgDialogParams *params, int *out, int animSpeed)
{
    FUN_0010a684(reinterpret_cast<int>(params), animSpeed);
    int status = FUN_002b7c98();
    if (status < 0) {
        FUN_0010a4a8(DAT_002d8e08, status);
        return status;
    }

    switch (status) {
    case UTILITY_STATUS_QUIT:
        status = FUN_002b7c60();
        if (status < 0) {
            FUN_0010a4a8(DAT_002d8e44, status);
        }
        break;
    case UTILITY_STATUS_NONE:
    {
        int result = params->base.result;
        if (result == 0) {
            *out = 1;
        } else {
            FUN_0010a4a8(DAT_002d8e84, result);
            *out = -1;
        }
        break;
    }
    }
    return status;
}
}
