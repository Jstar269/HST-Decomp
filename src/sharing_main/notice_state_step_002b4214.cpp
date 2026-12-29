/* HSTMATCH module=hstp_trans_main.prx start=0x002b4214 end=0x002b4498 symbol=FUN_002b4214 lang=c++ */
/* Reconstruction by an AI agent: clone of the source of notice_state_step_002a4a84.cpp in the other module, addresses substituted by a script (try/ow1104b/twinclone.py); corrected by an AI agent (Codex, gpt-6.3-astra): use NoticeState and TextGet for group 20 string 3; exact match verified; names and types await human review. */
#include "hst/play_flow.h"
#define HST_TEXT_BANK_SHARING
#include "hst/text_bank_lookup.h"

struct NoticeDevice;

extern "C" {
extern NoticeDevice *DAT_003e1a00;
extern int DAT_003ea8ec;
extern int DAT_003eaaac;
extern char DAT_003b8ec6;

extern int FUN_001204dc(int);
extern void FUN_00108f54(int, int);
extern int FUN_001205f0(int);
extern void FUN_002b46a8(NoticeState *, int);
extern TextBank *FUN_001991d4(int);
extern int FUN_001a4bcc(int, const char *, int, char *);
extern void FUN_0011fe78(int, int, int, int, int);

}

struct NoticeDevice {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(int);
    virtual void v6(float);
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
};

extern "C" void FUN_002b4214(NoticeState *self)
{
    TextBank *bank;
    int v;
    const char *msg;
    int u;

    if (self->state != 0) {
        DAT_003e1a00->v6(99980.0f);
        DAT_003e1a00->v5(0xffffff00);
        DAT_003e1a00->v11();
    }
    v = self->state;
    if (v == 1) {
        if (FUN_001204dc(DAT_003ea8ec) != 0) {
            FUN_00108f54(DAT_003ea8ec, 1);
            if (FUN_001205f0(DAT_003ea8ec) == 0) {
                FUN_002b46a8(self, 2);
            } else {
                bank = FUN_001991d4(TEXT_BANK_MESSAGES);
                msg = TextGet(bank, 20, 3);
                u = FUN_001a4bcc(DAT_003eaaac, msg, 0x180, self->buffer);
                FUN_0011fe78(DAT_003ea8ec, 2, u, 0, 0);
                FUN_002b46a8(self, 3);
            }
        }
    } else if (v == 2) {
        if (self->response != 0) {
            if (self->response < 0) {
                bank = FUN_001991d4(TEXT_BANK_MESSAGES);
                msg = TextGet(bank, 20, 3);
                u = FUN_001a4bcc(DAT_003eaaac, msg, 0x180, self->buffer);
                FUN_0011fe78(DAT_003ea8ec, 2, u, 0, 0);
                FUN_002b46a8(self, 3);
            } else {
                DAT_003b8ec6 = 1;
                FUN_002b46a8(self, 0);
            }
        }
    } else if (v == 3) {
        if (FUN_001204dc(DAT_003ea8ec) != 0) {
            FUN_00108f54(DAT_003ea8ec, 1);
            FUN_002b46a8(self, 0);
        }
    }
}
