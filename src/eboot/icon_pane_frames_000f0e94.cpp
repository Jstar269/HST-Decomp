/* HSTMATCH module=EBOOT.BIN start=0x000f0e94 end=0x000f1090 symbol=FUN_000f0e94 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, starting from an earlier near-miss draft (lane km4, retyped); exact match verified; names and types await human review. MATCH-PENDING matching idiom: `(self->unka0 != 0) ^ 1` for the last set_hidden argument (`== 0`, `!x`, a bool local and `? 0 : 1` all give other words). */
#include "hst/hud_icon_pane.h"
#include "hst/match_cfg.h"

extern "C" {
extern IconFrameRow DAT_002d74f8[];
extern int DAT_002d7548;
extern MatchCfg *DAT_00338b44;
int FUN_000def0c(MatchCfg *);
int FUN_000dea20(MatchCfg *, int);
int FUN_000de51c(MatchCfg *, int);
int FUN_000de2c8(MatchCfg *, int);
int FUN_000de3f0(MatchCfg *, int);
void FUN_000ffb3c(PaneItem *, int);
}

extern "C" void FUN_000f0e94(HudIconPane *self, int frame0, int frame1)
{
    self->base_frame[0] = frame0;
    self->base_frame[1] = frame1;
    for (int i = 0; i < HUD_ICON_PAIRS; i++) {
        if (FUN_000def0c(DAT_00338b44)) {
            FUN_000ffb3c(self->itemA[i], 1);
            FUN_000ffb3c(self->itemB[i], 0);
            int frame = self->base_frame[i] + DAT_002d74f8[i + 3].frame;
            PaneItem *item = self->itemB[i];
            item->unk24 = frame;
            item->unk28 = frame;
        } else {
            FUN_000ffb3c(self->itemB[i], 1);
            FUN_000ffb3c(self->itemA[i], 0);
            int frame = self->base_frame[i] + DAT_002d74f8[i + 1].frame;
            PaneItem *item = self->itemA[i];
            item->unk24 = frame;
            item->unk28 = frame;
        }
    }
    FUN_000ffb3c(self->itemC, 0);
    self->unka0 = 1;
    if (FUN_000dea20(DAT_00338b44, -1)) {
        int frame = DAT_002d7548 + 2;
        PaneItem *item = self->itemC;
        item->unk24 = frame;
        item->unk28 = frame;
    } else if (FUN_000de51c(DAT_00338b44, -1)) {
        int frame = DAT_002d7548 + 1;
        PaneItem *item = self->itemC;
        item->unk24 = frame;
        item->unk28 = frame;
    } else if (FUN_000de2c8(DAT_00338b44, -1) || FUN_000de3f0(DAT_00338b44, -1)) {
        int frame = DAT_002d7548;
        PaneItem *item = self->itemC;
        item->unk24 = frame;
        item->unk28 = frame;
    } else if (FUN_000def0c(DAT_00338b44)) {
        int frame = DAT_002d7548 + 3;
        PaneItem *item = self->itemC;
        item->unk24 = frame;
        item->unk28 = frame;
    } else {
        FUN_000ffb3c(self->itemC, 1);
        self->unka0 = 0;
    }
    self->layerA->set_hidden((self->unka0 != 0) ^ 1);
    self->layerB->set_hidden(1);
}
