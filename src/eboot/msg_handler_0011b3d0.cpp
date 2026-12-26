/* HSTMATCH module=EBOOT.BIN start=0x0011b3d0 end=0x0011b468 symbol=FUN_0011b3d0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); exact match verified; names and types await human review. */
/* Message handler: for messages 8, 0xe/0x18 and 0x12 call 0x1f1fc(self, 0) and clear a byte flag; 0xe/0x18
   also clear the countdown. A switch whose compare chain tests the case labels in reverse source order
   while the bodies stay in source order. Names provisional. */
#include "hst/tick_obj.h"

extern "C" {
extern unsigned char DAT_0033b480;
void FUN_0001f1fc(void *self, int n);
}

extern "C" int FUN_0011b3d0(TickObj *self, int msg)
{
    switch (msg) {
    case 8:
        FUN_0001f1fc(self, 0);
        DAT_0033b480 = 0;
        break;
    case 0xe:
    case 0x18:
        FUN_0001f1fc(self, 0);
        DAT_0033b480 = 0;
        self->countdown = 0;
        break;
    case 0x12:
        FUN_0001f1fc(self, 0);
        DAT_0033b480 = 0;
        break;
    }
    return 0;
}
