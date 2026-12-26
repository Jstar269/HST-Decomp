/* HSTMATCH module=hstp_trans_main.prx start=0x000f655c end=0x000f6758 symbol=FUN_000f655c lang=c++ */
/* Reconstruction by an AI agent: port of icon_pane_frames_000f0e94.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/icon_pane_frames_000f0e94.cpp. */
#include "hst/hud_icon_pane.h"
#include "hst/match_cfg.h"

extern "C" {
extern IconFrameRow DAT_0037e2d0[];
extern int DAT_0037e320;
extern MatchCfg *DAT_003e1e84;
int FUN_000e30f8(MatchCfg *);
int FUN_000e2c0c(MatchCfg *, int);
int FUN_000e2708(MatchCfg *, int);
int FUN_000e24b4(MatchCfg *, int);
int FUN_000e25dc(MatchCfg *, int);
void FUN_00105470(PaneItem *, int);
}

extern "C" void FUN_000f655c(HudIconPane *self, int frame0, int frame1)
{
    self->base_frame[0] = frame0;
    self->base_frame[1] = frame1;
    for (int i = 0; i < HUD_ICON_PAIRS; i++) {
        if (FUN_000e30f8(DAT_003e1e84)) {
            FUN_00105470(self->itemA[i], 1);
            FUN_00105470(self->itemB[i], 0);
            int frame = self->base_frame[i] + DAT_0037e2d0[i + 3].frame;
            PaneItem *item = self->itemB[i];
            item->unk24 = frame;
            item->unk28 = frame;
        } else {
            FUN_00105470(self->itemB[i], 1);
            FUN_00105470(self->itemA[i], 0);
            int frame = self->base_frame[i] + DAT_0037e2d0[i + 1].frame;
            PaneItem *item = self->itemA[i];
            item->unk24 = frame;
            item->unk28 = frame;
        }
    }
    FUN_00105470(self->itemC, 0);
    self->unka0 = 1;
    if (FUN_000e2c0c(DAT_003e1e84, -1)) {
        int frame = DAT_0037e320 + 2;
        PaneItem *item = self->itemC;
        item->unk24 = frame;
        item->unk28 = frame;
    } else if (FUN_000e2708(DAT_003e1e84, -1)) {
        int frame = DAT_0037e320 + 1;
        PaneItem *item = self->itemC;
        item->unk24 = frame;
        item->unk28 = frame;
    } else if (FUN_000e24b4(DAT_003e1e84, -1) || FUN_000e25dc(DAT_003e1e84, -1)) {
        int frame = DAT_0037e320;
        PaneItem *item = self->itemC;
        item->unk24 = frame;
        item->unk28 = frame;
    } else if (FUN_000e30f8(DAT_003e1e84)) {
        int frame = DAT_0037e320 + 3;
        PaneItem *item = self->itemC;
        item->unk24 = frame;
        item->unk28 = frame;
    } else {
        FUN_00105470(self->itemC, 1);
        self->unka0 = 0;
    }
    self->layerA->set_hidden((self->unka0 != 0) ^ 1);
    self->layerB->set_hidden(1);
}
