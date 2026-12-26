/* HSTMATCH module=hstp_trans_main.prx start=0x002ae2b4 end=0x002aea50 symbol=FUN_002ae2b4 lang=c++ */
/* Reconstruction by an AI agent: port of recv_message_set_0029ef70.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#define HST_TEXT_BANK_SHARING
#include "hst/net_receive.h"
#include "hst/text_bank_lookup.h"

extern "C" {
extern char DAT_003eaad8[];
extern void *DAT_003eaaac;
int FUN_001bfc3c(void *, int);
char *FUN_000149a8(char *, const char *);
int FUN_000143b0(char *, const char *, ...);
char *FUN_001a4bcc(void *, const char *, int, char *);
TextBank *FUN_001991d4(int);
}

#define SE_ERROR 5
#define SIZE_LIMIT_KB 9999 /* from here on the needed size is given in MB */

static inline char *Text(Recv *recv, int index)
{
    return FUN_001a4bcc(DAT_003eaaac, TextGet(FUN_001991d4(TEXT_BANK_MESSAGES), TEXT_GROUP_ADHOC, index), sizeof(recv->text), recv->text);
}

static inline int NeedKB(Recv *recv)
{
    return ((recv->total + (BLOCK_SIZE - 1)) / BLOCK_SIZE + (recv->extra + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE / 1024 + RESERVE_KB;
}

/* Writes the closing message of the receive job for a result code (0 = received). */
extern "C" void FUN_002ae2b4(Recv *recv, int code)
{
    if (code == 0) {
        recv->failed = 0;
        FUN_000149a8(recv->message, Text(recv, 7));
        return;
    }
    switch (code) {
    case (int)0x80000006:
        FUN_001bfc3c(DAT_003eaad8, SE_ERROR);
        FUN_000149a8(recv->message, Text(recv, 9));
        break;
    case (int)0x80020321:
    case (int)0x80010013:
        FUN_001bfc3c(DAT_003eaad8, SE_ERROR);
        FUN_000149a8(recv->message, Text(recv, 10));
        break;
    case RECV_ERR_NO_SPACE: {
        FUN_001bfc3c(DAT_003eaad8, SE_ERROR);
        unsigned need = NeedKB(recv);
        if (need >= SIZE_LIMIT_KB)
            FUN_000143b0(recv->message, Text(recv, 12), (need + 1023) / 1024);
        else
            FUN_000143b0(recv->message, Text(recv, 11), need);
        break;
    }
    case (int)0x80000004:
    case (int)0x80010002:
        FUN_001bfc3c(DAT_003eaad8, SE_ERROR);
        FUN_000149a8(recv->message, Text(recv, 13));
        break;
    case (int)0x80000005:
        FUN_001bfc3c(DAT_003eaad8, SE_ERROR);
        FUN_000149a8(recv->message, Text(recv, 14));
        break;
    case (int)0x80010011:
        FUN_001bfc3c(DAT_003eaad8, SE_ERROR);
        FUN_000149a8(recv->message, Text(recv, 15));
        break;
    case (int)0x80410b03:
        FUN_001bfc3c(DAT_003eaad8, SE_ERROR);
        FUN_000149a8(recv->message, Text(recv, 23));
        break;
    case (int)0x80410b0f:
        FUN_001bfc3c(DAT_003eaad8, SE_ERROR);
        FUN_000149a8(recv->message, Text(recv, 24));
        break;
    default:
        FUN_001bfc3c(DAT_003eaad8, SE_ERROR);
        FUN_000143b0(recv->message, Text(recv, 16), code);
        break;
    }
}
