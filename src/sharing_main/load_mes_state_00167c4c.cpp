/* HSTMATCH module=hstp_trans_main.prx start=0x00167c4c end=0x00167f00 symbol=FUN_00167c4c lang=c++ rodata=0x002d2134 */
/* Clone of src/eboot/load_mes_state_0015b6a4.cpp (hstclone.py tag c21sn6s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): describe panel cleanup and message dispatch using the common PanelHost slots; exact match verified; names and types await human review. */
#include "hst/panel_host.h"

/* Object with a virtual destructor. */
struct VC {
    virtual ~VC();
};
extern char DAT_00385810[];
extern int DAT_003e9744;
extern "C" {
void FUN_00000020(void *);
void FUN_00000028();
void FUN_00166888(PanelHost *, int);
void FUN_00167f00(PanelHost *, int);
void FUN_00168028(PanelHost *, int);
void FUN_00168204(PanelHost *, int);
void FUN_0016841c(PanelHost *, int, int);
void FUN_00168620(PanelHost *, int);
void FUN_00168748(PanelHost *, int);
void FUN_00168870(PanelHost *, int, int);
void FUN_00168a88(PanelHost *, int);
void FUN_00168dfc(PanelHost *, int);
void FUN_0016916c(int, int *, int *);
void FUN_0016972c(PanelHost *, int);
}

/* Sets the panel up for message `id`: deletes the owned widgets and slot objects, asks FUN_0016916c for the
   message kind and value, runs the per-kind loader (or the direct loader when flag is set), then sets the
   countdown and the two state fields. */
extern "C" void FUN_00167c4c(PanelHost *self, int id, int flag, int extra)
{
    FUN_00000020(DAT_00385810);
    DAT_003e9744 = id;
    if (self->widgetA != 0) {
        delete (VC *)self->widgetA;
        self->widgetA = 0;
    }
    if (self->widgetB != 0) {
        delete (VC *)self->widgetB;
        self->widgetB = 0;
    }
    int i = 0;
    do {
        if (self->slot[i] != 0) {
            delete (VC *)self->slot[i];
            self->slot[i] = 0;
        }
        i++;
    } while (i < PANEL_HOST_SLOTS);
    self->node[0] = 0;
    self->node[1] = 0;
    int kind = 0;
    int v = 0;
    FUN_0016916c(id, &kind, &v);
    if (flag != 0) {
        FUN_00168a88(self, id);
    } else {
        switch (kind) {
        case 0:
            FUN_00167f00(self, v);
            break;
        case 1:
            FUN_00168204(self, v);
            break;
        case 2:
            FUN_0016841c(self, v, 0);
            break;
        case 3:
            FUN_00168620(self, v);
            break;
        case 4:
            FUN_00168748(self, v);
            break;
        case 6:
            FUN_00168870(self, v, extra);
            break;
        case 7:
            FUN_00168dfc(self, v);
            break;
        case 10:
            FUN_00168028(self, v);
            break;
        case 11:
            FUN_0016841c(self, v, 1);
            break;
        }
    }
    if (kind == 6 || (flag != 0 && id == 1) || (kind == 7 && v == 7)) {
        FUN_00166888(self, 2);
        self->unk18 = 0;
        self->unk1c = 1;
        self->countdown = 0x5a;
    } else {
        FUN_00166888(self, 2);
        self->unk18 = 0;
        self->unk1c = 0;
        self->countdown = 1;
    }
    if (flag == 0 && extra != 0) {
        FUN_0016972c(self, id);
    }
    FUN_00000028();
}
