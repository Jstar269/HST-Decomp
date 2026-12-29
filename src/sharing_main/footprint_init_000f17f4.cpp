/* HSTMATCH module=hstp_trans_main.prx start=0x000f17f4 end=0x000f1c54 symbol=FUN_000f17f4 lang=c++ data=0x0037d9e0 */
/* Reconstruction by an AI agent: port of footprint_init_000ec204.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the setup of a player comes from hst/player_setup.h; exact match verified; names and types await human review. */
/* Creates the footprint sprites: a player whose outfit has its own print gets that picture instead of the standard
   one. Then adds one record per player with the toe bones, the front foot first. */
#define FOOT_RECORDS_GROW FUN_000f2f44
#include "hst/footprint_mgr.h"
#include "hst/player_setup.h"

struct EntryTable;
extern "C" {
extern FootGame *DAT_003e19f0;
extern EntryTable *DAT_003e1e48;
extern const char *const DAT_002d0aa0[6];
extern PlayerSetup DAT_003eaaf0[4];

ItemEntry *FUN_000dca74(EntryTable *, int, int);
void FUN_000143b0(char *, const char *, ...);
void *FUN_00000bcc(unsigned);
FootSprite *FUN_00051908(void *, const char *, int);
void FUN_00051d38(FootSprite *, float);
void FUN_00051d40(FootSprite *, int);
void FUN_00051d9c(FootSprite *, int);
int FUN_0002fea8(List *, const char *);
}

struct FootSprite {
    char pad00[0x48];
};

inline int Find(List *list, const char *name)
{
    return list != 0 ? FUN_0002fea8(list, name) : -1;
}

extern "C" void FUN_000f17f4(FootprintMgr *self)
{
    bool large[4];
    char path[512];

    for (int i = 0; i < 6; i++) {
        if (i >= 0 && i < 4) {
            large[i] = false;
            FootPlayer *player = DAT_003e19f0->players[i];
            if (player == 0) {
                self->sprites[i] = 0;
                continue;
            }
            FootOutfit *outfit = player->outfit;
            int body = outfit->body;
            int etc0 = outfit->etc[0];
            int etc1 = outfit->etc[1];
            ItemEntry *bodyEntry = FUN_000dca74(DAT_003e1e48, 2, body);
            ItemEntry *etcEntry0 = FUN_000dca74(DAT_003e1e48, 3, etc0);
            ItemEntry *etcEntry1 = FUN_000dca74(DAT_003e1e48, 3, etc1);
            FUN_000143b0(path, "%s", DAT_002d0aa0[i]);
            if (bodyEntry != 0 && bodyEntry->lo64 == 1) {
                FUN_000143b0(path, "data/menu/game_eff/footprint/body%02d_footprint", body);
                large[i] = true;
            }
            if (etcEntry0 != 0 && etcEntry0->lo64 == 1) {
                FUN_000143b0(path, "data/menu/game_eff/footprint/etc%02d_footprint", etc0);
                large[i] = true;
            }
            if (etcEntry1 != 0 && etcEntry1->lo64 == 1) {
                FUN_000143b0(path, "data/menu/game_eff/footprint/etc%02d_footprint", etc1);
                large[i] = true;
            }
            FootSprite *sprite = (FootSprite *)FUN_00000bcc(sizeof(FootSprite));
            if (sprite != 0)
                sprite = FUN_00051908(sprite, path, 0);
            self->sprites[i] = sprite;
            FUN_00051d38(self->sprites[i], 3003.0f);
            FUN_00051d40(self->sprites[i], 2);
            FUN_00051d9c(self->sprites[i], 1);
        } else {
            FootSprite *sprite = (FootSprite *)FUN_00000bcc(sizeof(FootSprite));
            if (sprite != 0)
                sprite = FUN_00051908(sprite, DAT_002d0aa0[i], 0);
            self->sprites[i] = sprite;
            FUN_00051d38(self->sprites[i], 3003.0f);
            FUN_00051d40(self->sprites[i], 2);
            FUN_00051d9c(self->sprites[i], 1);
        }
    }
    for (int i = 0; i < 4; i++) {
        FootPlayer *player = DAT_003e19f0->players[i];
        if (player != 0 && player->motion != 0) {
            FootModel *model = player->motion->model;
            if (model != 0) {
                FootRecord rec;
                if (DAT_003eaaf0[i].hand == 1) {
                    rec.bones.a = Find(model->ctrl->list, "Bip01LToe0");
                    rec.bones.b = Find(model->ctrl->list, "Bip01RToe0");
                } else {
                    rec.bones.a = Find(model->ctrl->list, "Bip01RToe0");
                    rec.bones.b = Find(model->ctrl->list, "Bip01LToe0");
                }
                rec.times.unk00 = 12.0f;
                rec.times.start = 6.0f;
                if (large[i])
                    rec.large = true;
                self->records.push_back(rec);
            }
        }
    }
}
