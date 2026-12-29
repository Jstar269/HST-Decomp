/* HSTMATCH module=hstp_trans_main.prx start=0x001c41bc end=0x001c437c symbol=FUN_001c41bc lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): index the signed save byte via SaveRecord; exact match verified; names and types await human review. */

#include "hst/state_obj.h"
#include "hst/save_record.h"

extern "C" {
extern int DAT_003f39a8;
extern int DAT_00391588;
extern int DAT_0039158c;
extern char DAT_003eaf88;
extern char DAT_003eaf89;
extern unsigned char DAT_003e19f8;
extern int DAT_003eaafc;
extern SaveRecord *DAT_003eb004;
extern char DAT_003eaad8;
void FUN_001c1d6c(void *p, int v);
void FUN_001c1f3c(void *p, int a, int b);
void FUN_001c2a10(int v);
unsigned char FUN_0023c334(void);
unsigned char FUN_0023c34c(void);
}

inline int Clamp(const char &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

/* Resets the state object: sets the mode flags from the current mode id (0x2a, 0x44 or 0x35), pushes the
   mode and a count to the sound manager and marks every handle as unused. */
extern "C" void FUN_001c41bc(StateObj *self)
{
    int mode;
    int idx;
    int cnt;
    self->unk90 = 0;
    self->unk91 = 0;
    self->unk92 = 0;
    self->unk93 = 0;
    self->unk94 = 0;
    mode = 0;
    switch (DAT_003f39a8) {
    case 0x2a:
        self->unk90 = 1;
        self->unk93 = FUN_0023c334();
        self->unk94 = FUN_0023c34c();
        if (self->unk93 != 0) {
            mode = 2;
        } else if (self->unk94 != 0) {
            mode = 1;
        }
        break;
    case 0x44:
        self->unk91 = 1;
        mode = 3;
        break;
    case 0x35:
        self->unk92 = 1;
        break;
    }
    FUN_001c1d6c(&DAT_003eaad8, mode);
    idx = DAT_003eaf88;
    cnt = (char)Clamp(DAT_003eaf89, DAT_00391588, DAT_0039158c);
    if (DAT_003e19f8 != 0) {
        cnt = 0;
        FUN_001c2a10(DAT_003eaafc);
    } else {
        if (self->unk93 != 0 || self->unk94 != 0) {
            cnt = 1;
        } else if ((char)DAT_003eb004->unk104a[idx] < 5) {
            cnt = 1;
        }
    }
    FUN_001c1f3c(&DAT_003eaad8, idx, cnt);
    self->handle4c = HANDLE_NONE;
    self->handle50 = HANDLE_NONE;
    self->handle54 = HANDLE_NONE;
    self->handle58 = HANDLE_NONE;
    self->handle64 = HANDLE_NONE;
    self->unk80 = 0;
}
