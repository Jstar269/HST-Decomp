/* HSTMATCH module=hstp_trans_main.prx start=0x00288cd4 end=0x00289eb8 symbol=FUN_00288cd4 lang=c++ data=0x003a7240 */
/* Reconstruction by an AI agent: port of shop_scene_setup_00277b24.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Prepares the shop: finds the layouts and sprites of the scene, gives them their depths and first motions, and lists
   the goods on sale of each page, sorted. */

#include "hst/shop_room.h"

extern "C" {
extern SaveData *DAT_003eb004;
extern void *DAT_003e1a08;
extern void *DAT_003e1e48;
extern RacketTable *DAT_003ea84c;
extern const char DAT_003a6f44[];   /* "oshirase" */
extern const char DAT_003a6f50[];   /* "banner0" */
extern const char DAT_003a7128[];   /* "s_gaugeao00" */
extern const char DAT_003a7134[];   /* "s_gaugeao01" */
extern const char DAT_003a6f24[];   /* "keyassigu" */
extern const char DAT_003a6f58[];   /* "assign020_0" */
extern const char DAT_003a6f64[];   /* "assign020_1" */
extern const char DAT_003a6ef8[];   /* "shadowboxbg" */
extern const char DAT_003a707c[];   /* "s_new%d" */
extern const char DAT_003a7084[];   /* "s_toku%d" */

ShopPane *FUN_00109304(ShopStage *, const char *, int);
Sprite *FUN_00108124(ShopPane *, const char *);
void FUN_0028a260(ShopRoom *, int value, unsigned char show);
void *FUN_0008f170(void *);
void FUN_00108f54(void *, bool);
void FUN_0022d848(DigitPanel *, int);
void FUN_0022d288(DigitPanel *);
int FUN_00280524(SaveData *);
void FUN_00105470(Sprite *, int);
void FUN_00105570(Sprite *, int);
void FUN_001055a4(Sprite *, int);
int FUN_000143b0(char *, const char *, ...);
int FUN_000dca08(void *, int);
GoodsRow *FUN_000dca74(void *, int, int);
void FUN_0028b248(ShopEntry *, ShopEntry *);
}

extern "C" void FUN_00280834(const char *, ...);
extern "C" const char DAT_002d2294[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern "C" const char DAT_002d2274[];   /* "0 <= id && id < m_Index.size()" */
extern "C" const char DAT_002d2264[];   /* "ShotParameter.h" */
extern "C" const char DAT_002d0154[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern "C" const char DAT_002d012c[];   /* "0 <= index && index < m_Param.size()" */
extern "C" const char DAT_002d011c[];   /* "ShotParameter.h" */

extern "C" void FUN_0028b7d0(ShopList *, const ShopEntry *, Tag);   /* grows the list and adds the entry */

inline void ShopList::Append(const ShopEntry &entry, Tag)
{
    if (count < capacity) {
        ShopEntry *p = data + count;
        Construct(p, entry, Tag());
        count++;
    } else {
        FUN_0028b7d0(this, &entry, Tag());
    }
}

inline int RacketTable::Row(int id) const
{
    if (!(0 <= id && id < index.count)) {
        FUN_00280834(DAT_002d2294, DAT_002d2274, DAT_002d2264, 231);
        for (;;) {
        }
    }
    return index[id];
}

inline const RacketParam &RacketTable::Get(int index) const
{
    if (!(0 <= index && index < rowCount)) {
        FUN_00280834(DAT_002d0154, DAT_002d012c, DAT_002d011c, 236);
        for (;;) {
        }
    }
    return rows[index];
}

/* Order of two shop entries, resolved inside the sort. */
struct ShopEntryLess {};

inline void Sort(ShopEntry *first, ShopEntry *last, ShopEntryLess)
{
    FUN_0028b248(first, last);
}

extern "C" {
void FUN_00288cd4(ShopRoom *);
}

static inline Sprite *GetSprite(ShopRoom *self, const char *group, const char *name)
{
    return FUN_00108124(FUN_00109304(&self->pane, group, 0), name);
}

inline unsigned char *RacketState(SaveData *save, int i)
{
    if (i >= 0 && i < GOODS_MAX)
        return &save->rackets[i].state;
    return 0;
}

inline unsigned char *HeadState(SaveData *save, int i)
{
    if (i >= 0 && i < GOODS_MAX)
        return &save->heads[i];
    return 0;
}

inline unsigned char *BodyState(SaveData *save, int i)
{
    if (i >= 0 && i < GOODS_MAX)
        return &save->bodies[i];
    return 0;
}

inline unsigned char *AccessoryState(SaveData *save, int i)
{
    if (i >= 0 && i < GOODS_MAX)
        return &save->accessories[i];
    return 0;
}

void FUN_00288cd4(ShopRoom *self)
{
    self->leftPane = FUN_00109304(&self->pane, "l", 0);
    Sprite *area = FUN_00108124(self->leftPane, "scissoring0");
    self->leftPane->SetScissor(0, area->left, area->top, area->right, area->bottom);
    self->hand = GetSprite(self, "yubi", "key040")->pane;
    self->points = DAT_003eb004->points;
    self->leftPane->SetHidden(1);
    self->hand->SetHidden(0);
    self->hand->moving = 0;
    self->hand->SetDepth(2002.0f);
    self->hand->SetPriority(8);
    self->hand->Rewind();
    self->leftMatrix = self->leftPane->matrix;
    self->rightPane = FUN_00109304(&self->pane, "r", 0);
    FUN_0028a260(self, self->points, 1);
    FUN_00108f54(FUN_0008f170(DAT_003e1a08), 0);
    self->racket = FUN_00109304(&self->pane, "raket", 0);
    self->court = FUN_00109304(&self->pane, "court", 0);
    self->gauge = FUN_00109304(&self->pane, "gauge", 0);
    self->judge = FUN_00109304(&self->pane, "judge", 0);
    self->parts = FUN_00109304(&self->pane, "parts", 0);
    self->others = FUN_00109304(&self->pane, "others", 0);
    self->racket->SetHidden(1);
    self->court->SetHidden(1);
    self->gauge->SetHidden(1);
    self->judge->SetHidden(1);
    self->parts->SetHidden(1);
    self->others->SetHidden(1);
    FUN_0022d848(self->digits, 2);
    self->digits->save = DAT_003eb004;
    FUN_0022d288(self->digits);
    if (FUN_00280524(DAT_003eb004)) {
        FUN_00105470(GetSprite(self, DAT_003a6f44, DAT_003a6f50), 0);
        FUN_00105570(GetSprite(self, DAT_003a6f44, DAT_003a6f50), -1);
        self->noticeShown = 1;
    } else {
        FUN_00105470(GetSprite(self, DAT_003a6f44, DAT_003a6f50), 1);
    }
    self->gaugeLow = *FUN_00108124(self->gauge, DAT_003a7128);
    self->gaugeHigh = *FUN_00108124(self->gauge, DAT_003a7134);
    ShopPane *keys = FUN_00109304(&self->pane, DAT_003a6f24, 0);
    self->key030 = FUN_00108124(keys, "key030");
    FUN_00105470(self->key030, 1);
    FUN_00105470(FUN_00108124(keys, DAT_003a6f58), 1);
    FUN_00105470(FUN_00108124(keys, DAT_003a6f64), 0);
    self->boxBack = GetSprite(self, DAT_003a6ef8, "s_boxbg10")->pane;
    self->box = GetSprite(self, DAT_003a6ef8, "s_box10")->pane;
    self->scroll = GetSprite(self, "scroll", "key030")->pane;
    FUN_00105570(FUN_00108124(self->rightPane, "s_pdneed0"), -2);
    for (int i = 0; i < 14; i++) {
        char name[64];
        FUN_000143b0(name, "s_number%d", i);
        FUN_00105570(FUN_00108124(self->rightPane, name), -1);
    }
    self->boxBack->SetPriority(4);
    self->box->SetPriority(5);
    self->itemRacket = FUN_00109304(self->itemPane, "raket", 0);
    self->itemJudge = FUN_00109304(self->itemPane, "judge", 0);
    self->itemParts = FUN_00109304(self->itemPane, "parts", 0);
    self->itemOthers = FUN_00109304(self->itemPane, "others", 0);
    self->itemCourt = FUN_00109304(self->itemPane, "court", 0);
    self->itemRacket->SetHidden(1);
    self->itemJudge->SetHidden(1);
    self->itemParts->SetHidden(1);
    self->itemOthers->SetHidden(1);
    self->itemCourt->SetHidden(1);
    self->itemRacket->SetPriority(-2);
    self->itemJudge->SetPriority(-2);
    self->itemParts->SetPriority(-2);
    self->itemOthers->SetPriority(-2);
    self->itemCourt->SetPriority(-2);
    for (int i = 0; i < ENTRY_MARKS; i++) {
        char name[64];
        FUN_000143b0(name, DAT_003a707c, i);
        FUN_00105570(FUN_00108124(self->leftPane, name), 7);
        FUN_000143b0(name, DAT_003a7084, i);
        FUN_00105570(FUN_00108124(self->leftPane, name), 5);
    }
    for (int i = 0; i < ENTRY_MARKS; i++) {
        char name[64];
        FUN_000143b0(name, "s_select1%d", i);
        self->marks[0][i].select = FUN_00108124(self->leftPane, name);
        FUN_000143b0(name, "s_lighting%d", i);
        self->marks[0][i].lighting = FUN_00108124(self->leftPane, name);
        self->marks[0][i].frame = self->marks[0][i].select->frame;
        FUN_00105570(self->marks[0][i].select, 6);
        FUN_00105570(self->marks[0][i].lighting, 6);
        FUN_001055a4(self->marks[0][i].lighting, 0x80007f7e);
    }
    for (int i = 0; i < ENTRY_MARKS; i++) {
        char name[64];
        FUN_000143b0(name, "s_select2%d", i);
        self->marks[1][i].select = FUN_00108124(self->leftPane, name);
        FUN_00105570(self->marks[1][i].select, 6);
    }
    for (int i = 0; i < ENTRY_MARKS; i++) {
        char name[64];
        FUN_000143b0(name, "s_select3%d", i);
        self->marks[2][i].select = FUN_00108124(self->leftPane, name);
        FUN_00105570(self->marks[2][i].select, 6);
    }
    for (int i = 0; i < ENTRY_MARKS; i++) {
        char name[64];
        FUN_000143b0(name, "s_select4%d", i);
        self->marks[3][i].select = FUN_00108124(self->leftPane, name);
        FUN_00105570(self->marks[3][i].select, 5);
    }
    ShopEntry entry;
    for (int i = 0; i < FUN_000dca08(DAT_003e1e48, 5); i++) {
        GoodsRow *goods = FUN_000dca74(DAT_003e1e48, 5, i);
        if (goods) {
            unsigned char state = *RacketState(DAT_003eb004, i);
            if (state == GOODS_NEW || state == GOODS_ON_SALE || state == GOODS_NEW_AGAIN) {
                if (state == GOODS_NEW || state == GOODS_NEW_AGAIN)
                    entry.isNew = true;
                else
                    entry.isNew = false;
                entry.hasPoints = 1;
                entry.inCart = 0;
                entry.sold = 0;
                entry.seen = 0;
                entry.id = i;
                entry.price = goods->price;
                entry.unk10 = goods->unk5a;
                entry.kind = ARTICLE_RACKET;
                const RacketTable *table = DAT_003ea84c;
                int row = table->Row(i);
                entry.power = table->Get(row).powerShop;
                entry.technique = table->Get(row).techniqueShop;
                entry.speed = table->Get(row).speedShop;
                entry.impact = table->Get(row).impactShop;
                entry.stamina = table->Get(row).staminaShop;
                self->rackets.push_back(entry);
            }
        }
    }
    Sort(self->rackets.begin(), self->rackets.end(), ShopEntryLess());
    for (int i = 0; i < FUN_000dca08(DAT_003e1e48, 1); i++) {
        GoodsRow *goods = FUN_000dca74(DAT_003e1e48, 1, i);
        if (goods) {
            unsigned char state = *HeadState(DAT_003eb004, i);
            if (state == GOODS_NEW || state == GOODS_ON_SALE || state == GOODS_NEW_AGAIN) {
                if (state == GOODS_NEW || state == GOODS_NEW_AGAIN)
                    entry.isNew = true;
                else
                    entry.isNew = false;
                entry.inCart = 0;
                entry.sold = 0;
                entry.hasPoints = 0;
                entry.seen = 0;
                entry.id = i;
                entry.price = goods->price;
                entry.unk10 = goods->unk5a;
                entry.kind = ARTICLE_HEAD;
                self->heads.push_back(entry);
            }
        }
    }
    Sort(self->heads.begin(), self->heads.end(), ShopEntryLess());
    for (int i = 0; i < FUN_000dca08(DAT_003e1e48, 2); i++) {
        GoodsRow *goods = FUN_000dca74(DAT_003e1e48, 2, i);
        if (goods) {
            unsigned char state = *BodyState(DAT_003eb004, i);
            if (state == GOODS_NEW || state == GOODS_ON_SALE || state == GOODS_NEW_AGAIN) {
                if (state == GOODS_NEW || state == GOODS_NEW_AGAIN)
                    entry.isNew = true;
                else
                    entry.isNew = false;
                entry.inCart = 0;
                entry.sold = 0;
                entry.hasPoints = 0;
                entry.seen = 0;
                entry.id = i;
                entry.price = goods->price;
                entry.unk10 = goods->unk5a;
                entry.kind = ARTICLE_BODY;
                self->bodies.push_back(entry);
            }
        }
    }
    Sort(self->bodies.begin(), self->bodies.end(), ShopEntryLess());
    for (int i = 0; i < FUN_000dca08(DAT_003e1e48, 3); i++) {
        GoodsRow *goods = FUN_000dca74(DAT_003e1e48, 3, i);
        if (goods) {
            unsigned char state = *AccessoryState(DAT_003eb004, i);
            if (state == GOODS_NEW || state == GOODS_ON_SALE || state == GOODS_NEW_AGAIN) {
                if (state == GOODS_NEW || state == GOODS_NEW_AGAIN)
                    entry.isNew = true;
                else
                    entry.isNew = false;
                entry.inCart = 0;
                entry.sold = 0;
                entry.hasPoints = 0;
                entry.seen = 0;
                entry.id = i;
                entry.price = goods->price;
                entry.unk10 = goods->unk5a;
                entry.kind = ARTICLE_ACCESSORY;
                self->accessories.push_back(entry);
            }
        }
    }
    Sort(self->accessories.begin(), self->accessories.end(), ShopEntryLess());
}
