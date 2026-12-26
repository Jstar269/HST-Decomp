/* HSTMATCH module=hstp_trans_main.prx start=0x00110370 end=0x00110434 symbol=FUN_00110370 lang=c++ helpers=FUN_00110268@0x00110268-0x00110294 */
/* Clone of src/eboot/msg_dialog_poll_0010a5b0.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly with the same-file log stub placed by helpers=; exact match verified; names and types await human review. */
#include "hst/utility_params.h"

enum {
    UTILITY_STATUS_NONE = 0,
    UTILITY_STATUS_QUIT = 3
};

extern "C" {
extern const char DAT_0037fbdc[];
extern const char DAT_0037fc18[];
extern const char DAT_0037fc58[];
int FUN_00110444(int, int);
int FUN_002c7a38(void);
int FUN_002c7a00(void);

static void FUN_00110268(...)
{
}

int FUN_00110370(MsgDialogParams *params, int *out, int animSpeed)
{
    FUN_00110444(reinterpret_cast<int>(params), animSpeed);
    int status = FUN_002c7a38();
    if (status < 0) {
        FUN_00110268(DAT_0037fbdc, status);
        return status;
    }

    switch (status) {
    case UTILITY_STATUS_QUIT:
        status = FUN_002c7a00();
        if (status < 0) {
            FUN_00110268(DAT_0037fc18, status);
        }
        break;
    case UTILITY_STATUS_NONE:
    {
        int result = params->base.result;
        if (result == 0) {
            *out = 1;
        } else {
            FUN_00110268(DAT_0037fc58, result);
            *out = -1;
        }
        break;
    }
    }
    return status;
}
}
