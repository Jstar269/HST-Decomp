/* HSTMATCH module=EBOOT.BIN start=0x001b3bac end=0x001b3ce8 symbol=FUN_001b3bac lang=c99 */
/* Reconstruction by an AI agent: port of sound_load_ambient_001bdcfc.c from the other module, addresses and asserts taken from the disassembly (lane agy1224s25, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#include "hst/sound_mgr.h"

extern unsigned int DAT_0034178c;
extern unsigned char DAT_003417be;
extern char DAT_002c619c[];
extern char DAT_002c61a0[];
extern char DAT_002e961c[];
extern char DAT_0030ebf4[];
extern void FUN_0001ca58(char *, const char *, ...);
extern void FUN_001b0ef8(SoundMgr *, int, int, int, int);

void FUN_001b3bac(SoundMgrHolder *holder, int group, int mode)
{
    SoundMgr *self = holder->mgr;
    int sub;
    int idx;
    int sp;
    int stage;
    const char *tag;

    if (mode == 0) {
        unsigned int s = DAT_0034178c * 214013u + 2531011u;
        DAT_0034178c = s;
        sub = (int)((s >> 16) & 0x7fffu) % 2;
    } else {
        sub = (mode == 2);
    }
    if (DAT_003417be != 0) {
        group = 0;
        sub = 0;
    }
    stage = self->stage_id;
    idx = sub + (group * 2 + 362);
    if (stage < 0) {
        stage = self->fallback_id;
    }
    sp = 0;
    switch (stage) {
    case 1:
    case 15:
    case 16:
        sp = 1;
        break;
    default:
        break;
    }
    tag = sp ? DAT_002c61a0 : DAT_002c619c;
    FUN_0001ca58(DAT_0030ebf4, DAT_002e961c, group, sub, tag);
    FUN_001b0ef8(self, idx, 0, 0, 0);
    self->bgm_entry = self->entries[idx];
}
