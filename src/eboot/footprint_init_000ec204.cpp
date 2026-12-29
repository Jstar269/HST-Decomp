/* HSTMATCH module=EBOOT.BIN start=0x000ec204 end=0x000ec664 symbol=FUN_000ec204 lang=c++ data=0x002d6c08 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the setup of a player comes from hst/player_setup.h; exact match verified; names and types await human review. */
/* Creates the footprint sprites: a player whose outfit has its own print gets that picture instead of the standard
   one. Then adds one record per player with the toe bones, the front foot first. */
#include "hst/footprint_mgr.h"
#include "hst/player_setup.h"

struct EntryTable;
extern "C" {
extern FootGame *DAT_003386b0;
extern EntryTable *DAT_00338b08;
extern const char *const DAT_002c0830[6];
extern PlayerSetup DAT_003417b8[4];

ItemEntry *FUN_000d8c24(EntryTable *, int, int);
void FUN_000143b0(char *, const char *, ...);
void *FUN_00000bcc(unsigned);
FootSprite *FUN_00050ff4(void *, const char *, int);
void FUN_00051398(FootSprite *, float);
void FUN_000513a0(FootSprite *, int);
void FUN_000513fc(FootSprite *, int);
int FUN_0002fe80(List *, const char *);
}

struct FootSprite {
    char pad00[0x48];
};

inline int Find(List *list, const char *name)
{
    return list != 0 ? FUN_0002fe80(list, name) : -1;
}

extern "C" void FUN_000ec204(FootprintMgr *self)
{
    bool large[4];
    char path[512];

    for (int i = 0; i < 6; i++) {
        if (i >= 0 && i < 4) {
            large[i] = false;
            FootPlayer *player = DAT_003386b0->players[i];
            if (player == 0) {
                self->sprites[i] = 0;
                continue;
            }
            FootOutfit *outfit = player->outfit;
            int body = outfit->body;
            int etc0 = outfit->etc[0];
            int etc1 = outfit->etc[1];
            ItemEntry *bodyEntry = FUN_000d8c24(DAT_00338b08, 2, body);
            ItemEntry *etcEntry0 = FUN_000d8c24(DAT_00338b08, 3, etc0);
            ItemEntry *etcEntry1 = FUN_000d8c24(DAT_00338b08, 3, etc1);
            FUN_000143b0(path, "%s", DAT_002c0830[i]);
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
                sprite = FUN_00050ff4(sprite, path, 0);
            self->sprites[i] = sprite;
            FUN_00051398(self->sprites[i], 3003.0f);
            FUN_000513a0(self->sprites[i], 2);
            FUN_000513fc(self->sprites[i], 1);
        } else {
            FootSprite *sprite = (FootSprite *)FUN_00000bcc(sizeof(FootSprite));
            if (sprite != 0)
                sprite = FUN_00050ff4(sprite, DAT_002c0830[i], 0);
            self->sprites[i] = sprite;
            FUN_00051398(self->sprites[i], 3003.0f);
            FUN_000513a0(self->sprites[i], 2);
            FUN_000513fc(self->sprites[i], 1);
        }
    }
    for (int i = 0; i < 4; i++) {
        FootPlayer *player = DAT_003386b0->players[i];
        if (player != 0 && player->motion != 0) {
            FootModel *model = player->motion->model;
            if (model != 0) {
                FootRecord rec;
                if (DAT_003417b8[i].hand == 1) {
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
