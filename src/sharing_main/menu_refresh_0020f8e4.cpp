/* HSTMATCH module=hstp_trans_main.prx start=0x0020f8e4 end=0x0020f9f8 symbol=FUN_0020f8e4 lang=c++ */
/* Clone of src/eboot/menu_refresh_00201114.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/game.h"

struct Widget_0020f8e4 {
    virtual void Vfn0();
    virtual void Vfn1(int on);
};
struct RefreshMenu {
    void *source;          /* 0x00, passed to the lookup */
    char pad04[0xc];
    Widget_0020f8e4 *left;  /* 0x10 */
    Widget_0020f8e4 *right; /* 0x14 */
};
extern "C" {
void FUN_0019fb6c(int *a, int *b, void *arg);
void FUN_0020f718(void *self, void *entry, int mode, int idx);
extern Game *DAT_003f3474;
}

/* Shows both widgets, then hides and fills those whose lookup result is non-zero. */
extern "C" void FUN_0020f8e4(RefreshMenu *self)
{
    int leftEntry = 0;
    int rightEntry = 0;
    FUN_0019fb6c(&leftEntry, &rightEntry, self->source);
    self->left->Vfn1(1);
    self->right->Vfn1(1);
    if (DAT_003f3474->unkc4 == 0) {
        if (leftEntry == 0)
            return;
        self->left->Vfn1(0);
        FUN_0020f718(self, (void *)leftEntry, 3, 0);
    } else {
        if (leftEntry != 0) {
            self->left->Vfn1(0);
            FUN_0020f718(self, (void *)leftEntry, 3, 0);
        }
        if (rightEntry != 0) {
            self->right->Vfn1(0);
            FUN_0020f718(self, (void *)rightEntry, 8, 1);
        }
    }
}
