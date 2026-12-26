/* HSTMATCH module=EBOOT.BIN start=0x000bae98 end=0x000bafd0 symbol=FUN_000bae98 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/adhoc_net.h"
#include "hst/adhoc_address.h"
extern "C" char DAT_002d51a8[];
extern "C" AdhocNet *DAT_00338ac4;
extern "C" int FUN_002b7db8(int, char *, int, const void *);
extern "C" void FUN_000ba3ac(char *, int);
extern "C" unsigned char FUN_000bda40(AdhocNet *, char *, unsigned short, int, int);

extern "C" int FUN_000bae98(AdhocNet *self, const AdhocAddress *address, int data_len, const void *data)
{
    AdhocAddress buf;
    int r;
    buf = *address;
    r = FUN_002b7db8(self->matchingId, buf.value, data_len, data);
    if (r < 0) {
        FUN_000ba3ac(DAT_002d51a8, r);
        if (self->unk178 == 0) {
            self->state = 7;
            switch (self->state) {
            case 4:
            case 8:
                self->unk17c = FUN_000bda40(DAT_00338ac4, DAT_00338ac4->unk38,
                                            (unsigned short)self->config.unk0c, ADHOC_MAX_PAYLOAD, 0);
                break;
            case 10:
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
            self->unk17c = FUN_000bda40(DAT_00338ac4, DAT_00338ac4->unk38,
                                        (unsigned short)self->config.unk0c, ADHOC_MAX_PAYLOAD, 0);
            break;
        case 10:
            break;
        }
    }
    return 1;
}
