/* HSTMATCH module=hstp_trans_main.prx start=0x000be288 end=0x000be418 symbol=FUN_000be288 lang=c++ */
/* Reconstruction by an AI agent: port of adhoc_select_000bae98.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/adhoc_net.h"
#include "hst/adhoc_address.h"
extern "C" const char DAT_0037b7e4[];
extern "C" const char DAT_0037b810[];
extern "C" const char DAT_0037b818[];
extern "C" char DAT_0037bab4[];
extern "C" AdhocNet *DAT_003e1e04;
extern "C" int FUN_002c7b40(int, char *, int, const void *);
extern "C" void FUN_000bd6f0(const char *, ...);
extern "C" unsigned char FUN_000c0fbc(AdhocNet *, char *, unsigned short, int, int);

extern "C" int FUN_000be288(AdhocNet *self, const AdhocAddress *address, int data_len, const void *data)
{
    AdhocAddress buf;
    int r;
    buf = *address;
    r = FUN_002c7b40(self->matchingId, buf.value, data_len, data);
    if (r < 0) {
        FUN_000bd6f0(DAT_0037bab4, r);
        if (self->unk178 == 0) {
            self->state = 7;
            switch (self->state) {
            case 4:
            case 8:
                self->unk17c = FUN_000c0fbc(DAT_003e1e04, DAT_003e1e04->unk38,
                                            (unsigned short)self->config.unk0c, ADHOC_MAX_PAYLOAD, 0);
                break;
            case 10:
                FUN_000bd6f0(DAT_0037b7e4, DAT_0037b810, DAT_0037b818, 313);
                for (;;) {
                }
                break;
            }
        }
        return 0;
    }
    if (self->unk178 == 0) {
        self->state = 6;
        switch (self->state) {
        case 4:
        case 8:
            self->unk17c = FUN_000c0fbc(DAT_003e1e04, DAT_003e1e04->unk38,
                                        (unsigned short)self->config.unk0c, ADHOC_MAX_PAYLOAD, 0);
            break;
        case 10:
            FUN_000bd6f0(DAT_0037b7e4, DAT_0037b810, DAT_0037b818, 313);
            for (;;) {
            }
            break;
        }
    }
    return 1;
}
