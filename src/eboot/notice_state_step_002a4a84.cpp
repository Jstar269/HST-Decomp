/* HSTMATCH module=EBOOT.BIN start=0x002a4a84 end=0x002a4d08 symbol=FUN_002a4a84 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): use NoticeState and TextGet for group 20 string 3; exact match verified; names and types await human review. */
#include "hst/play_flow.h"
#include "hst/text_bank_lookup.h"

struct NoticeDevice;

extern "C" {
extern NoticeDevice *DAT_003386c0;
extern int DAT_003415ac;
extern int DAT_0034176c;
extern char DAT_0030fbfe;

extern int FUN_001155c0(int);
extern void FUN_00103628(int, int);
extern int FUN_001156d4(int);
extern void FUN_002a4f18(NoticeState *, int);
extern TextBank *FUN_0018c9f4(int);
extern int FUN_00198278(int, const char *, int, char *);
extern void FUN_00115088(int, int, int, int, int);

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

extern "C" void FUN_002a4a84(NoticeState *self)
{
    TextBank *bank;
    int v;
    const char *msg;
    int u;

    if (self->state != 0) {
        DAT_003386c0->v6(99980.0f);
        DAT_003386c0->v5(0xffffff00);
        DAT_003386c0->v11();
    }
    v = self->state;
    if (v == 1) {
        if (FUN_001155c0(DAT_003415ac) != 0) {
            FUN_00103628(DAT_003415ac, 1);
            if (FUN_001156d4(DAT_003415ac) == 0) {
                FUN_002a4f18(self, 2);
            } else {
                bank = FUN_0018c9f4(TEXT_BANK_MESSAGES);
                msg = TextGet(bank, 20, 3);
                u = FUN_00198278(DAT_0034176c, msg, 0x180, self->buffer);
                FUN_00115088(DAT_003415ac, 2, u, 0, 0);
                FUN_002a4f18(self, 3);
            }
        }
    } else if (v == 2) {
        if (self->response != 0) {
            if (self->response < 0) {
                bank = FUN_0018c9f4(TEXT_BANK_MESSAGES);
                msg = TextGet(bank, 20, 3);
                u = FUN_00198278(DAT_0034176c, msg, 0x180, self->buffer);
                FUN_00115088(DAT_003415ac, 2, u, 0, 0);
                FUN_002a4f18(self, 3);
            } else {
                DAT_0030fbfe = 1;
                FUN_002a4f18(self, 0);
            }
        }
    } else if (v == 3) {
        if (FUN_001155c0(DAT_003415ac) != 0) {
            FUN_00103628(DAT_003415ac, 1);
            FUN_002a4f18(self, 0);
        }
    }
}
