/* HSTMATCH module=EBOOT.BIN start=0x0029ef70 end=0x0029f70c symbol=FUN_0029ef70 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#include "hst/net_receive.h"
#include "hst/text_bank_lookup.h"

extern "C" {
extern char DAT_0034179c[];
extern void *DAT_0034176c;
int FUN_001b1c44(void *, int);
char *FUN_000149a8(char *, const char *);
int FUN_000143b0(char *, const char *, ...);
char *FUN_00198278(void *, const char *, int, char *);
TextBank *FUN_0018c9f4(int);
}

#define SE_ERROR 5
#define SIZE_LIMIT_KB 9999 /* from here on the needed size is given in MB */

static inline char *Text(Recv *recv, int index)
{
    return FUN_00198278(DAT_0034176c, TextGet(FUN_0018c9f4(TEXT_BANK_MESSAGES), TEXT_GROUP_ADHOC, index), sizeof(recv->text), recv->text);
}

static inline int NeedKB(Recv *recv)
{
    return ((recv->total + (BLOCK_SIZE - 1)) / BLOCK_SIZE + (recv->extra + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE / 1024 + RESERVE_KB;
}

/* Writes the closing message of the receive job for a result code (0 = received). */
extern "C" void FUN_0029ef70(Recv *recv, int code)
{
    if (code == 0) {
        recv->failed = 0;
        FUN_000149a8(recv->message, Text(recv, 7));
        return;
    }
    switch (code) {
    case (int)0x80000006:
        FUN_001b1c44(DAT_0034179c, SE_ERROR);
        FUN_000149a8(recv->message, Text(recv, 9));
        break;
    case (int)0x80020321:
    case (int)0x80010013:
        FUN_001b1c44(DAT_0034179c, SE_ERROR);
        FUN_000149a8(recv->message, Text(recv, 10));
        break;
    case RECV_ERR_NO_SPACE: {
        FUN_001b1c44(DAT_0034179c, SE_ERROR);
        unsigned need = NeedKB(recv);
        if (need >= SIZE_LIMIT_KB)
            FUN_000143b0(recv->message, Text(recv, 12), (need + 1023) / 1024);
        else
            FUN_000143b0(recv->message, Text(recv, 11), need);
        break;
    }
    case (int)0x80000004:
    case (int)0x80010002:
        FUN_001b1c44(DAT_0034179c, SE_ERROR);
        FUN_000149a8(recv->message, Text(recv, 13));
        break;
    case (int)0x80000005:
        FUN_001b1c44(DAT_0034179c, SE_ERROR);
        FUN_000149a8(recv->message, Text(recv, 14));
        break;
    case (int)0x80010011:
        FUN_001b1c44(DAT_0034179c, SE_ERROR);
        FUN_000149a8(recv->message, Text(recv, 15));
        break;
    case (int)0x80410b03:
        FUN_001b1c44(DAT_0034179c, SE_ERROR);
        FUN_000149a8(recv->message, Text(recv, 23));
        break;
    case (int)0x80410b0f:
        FUN_001b1c44(DAT_0034179c, SE_ERROR);
        FUN_000149a8(recv->message, Text(recv, 24));
        break;
    default:
        FUN_001b1c44(DAT_0034179c, SE_ERROR);
        FUN_000143b0(recv->message, Text(recv, 16), code);
        break;
    }
}
