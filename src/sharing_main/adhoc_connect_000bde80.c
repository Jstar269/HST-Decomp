/* HSTMATCH module=hstp_trans_main.prx start=0x000bde80 end=0x000bdf54 symbol=FUN_000bde80 lang=c99 */
/* Reconstruction by an AI agent: port of FUN_000bab10.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/adhoc_net.h"

extern const char DAT_0037b7e4[];
extern const char DAT_0037b810[];
extern const char DAT_0037b818[];
extern const char DAT_0037b8f0[];
extern const char DAT_0037b918[];
extern int FUN_002c7ae0(const void *);
extern void FUN_000bd6f0(const char *, ...);
extern AdhocNet *DAT_003e1e04;
extern int FUN_000c0fbc(AdhocNet *, void *, int, int, int);

/* Connects to the ad-hoc group named in the config; returns 1 on success. */
int FUN_000bde80(AdhocNet *self)
{
    int result = FUN_002c7ae0(self->config.groupName);
    if (result < 0) {
        FUN_000bd6f0(DAT_0037b8f0, result);
        return 0;
    }
    FUN_000bd6f0(DAT_0037b918);
    self->state = 1;
    switch (self->state) {
    case 4:
    case 8: {
        AdhocNet *net = DAT_003e1e04;
        self->unk17c =
            (unsigned char)FUN_000c0fbc(net, net->unk38, (unsigned short)self->config.unk0c, 0x5a4, 0);
        break;
    }
    case 10:
        FUN_000bd6f0(DAT_0037b7e4, DAT_0037b810, DAT_0037b818, 313);
        for (;;) {
        }
        break;
    }
    return 1;
}
