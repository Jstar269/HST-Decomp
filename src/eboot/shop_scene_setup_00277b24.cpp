/* HSTMATCH module=EBOOT.BIN start=0x00277b24 end=0x00278bd4 symbol=FUN_00277b24 lang=c++ data=0x002fe518 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Prepares the shop: finds the layouts and sprites of the scene, gives them their depths and first motions, and lists
   the goods on sale of each page, sorted. */

#include "hst/shop_room.h"

extern "C" {
extern SaveData *DAT_00341ccc;
extern void *DAT_003386c8;
extern void *DAT_00338b08;
extern RacketTable *DAT_0034150c;
extern const char DAT_002fe260[];   /* "oshirase" */
extern const char DAT_002fe26c[];   /* "banner0" */
extern const char DAT_002fe400[];   /* "s_gaugeao00" */
extern const char DAT_002fe40c[];   /* "s_gaugeao01" */
extern const char DAT_002fe240[];   /* "keyassigu" */
extern const char DAT_002fe274[];   /* "assign020_0" */
extern const char DAT_002fe280[];   /* "assign020_1" */
extern const char DAT_002fe214[];   /* "shadowboxbg" */
extern const char DAT_002fe354[];   /* "s_new%d" */
extern const char DAT_002fe35c[];   /* "s_toku%d" */

ShopPane *FUN_001039d8(ShopStage *, const char *, int);
Sprite *FUN_001026b8(ShopPane *, const char *);
void FUN_00278f7c(ShopRoom *, int value, unsigned char show);
void *FUN_0008d994(void *);
void FUN_00103628(void *, bool);
void FUN_0021e2d4(DigitPanel *, int);
void FUN_0021dd14(DigitPanel *);
int FUN_0026f4e4(SaveData *);
void FUN_000ffb3c(Sprite *, int);
void FUN_000ffc3c(Sprite *, int);
void FUN_000ffc70(Sprite *, int);
int FUN_000143b0(char *, const char *, ...);
int FUN_000d8bfc(void *, int);
GoodsRow *FUN_000d8c24(void *, int, int);
void FUN_00279f64(ShopEntry *, ShopEntry *);
}

extern "C" void FUN_0027a4ec(ShopList *, const ShopEntry *, Tag);   /* grows the list and adds the entry */

inline void ShopList::Append(const ShopEntry &entry, Tag)
{
    if (count < capacity) {
        ShopEntry *p = data + count;
        Construct(p, entry, Tag());
        count++;
    } else {
        FUN_0027a4ec(this, &entry, Tag());
    }
}

inline int RacketTable::Row(int id) const
{
    return index[id];
}

inline const RacketParam &RacketTable::Get(int index) const
{
    return rows[index];
}

/* Order of two shop entries, resolved inside the sort. */
struct ShopEntryLess {};

inline void Sort(ShopEntry *first, ShopEntry *last, ShopEntryLess)
{
    FUN_00279f64(first, last);
}

extern "C" {
void FUN_00277b24(ShopRoom *);
}

static inline Sprite *GetSprite(ShopRoom *self, const char *group, const char *name)
{
    return FUN_001026b8(FUN_001039d8(&self->pane, group, 0), name);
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

void FUN_00277b24(ShopRoom *self)
{
    self->leftPane = FUN_001039d8(&self->pane, "l", 0);
    Sprite *area = FUN_001026b8(self->leftPane, "scissoring0");
    self->leftPane->SetScissor(0, area->left, area->top, area->right, area->bottom);
    self->hand = GetSprite(self, "yubi", "key040")->pane;
    self->points = DAT_00341ccc->points;
    self->leftPane->SetHidden(1);
    self->hand->SetHidden(0);
    self->hand->moving = 0;
    self->hand->SetDepth(2002.0f);
    self->hand->SetPriority(8);
    self->hand->Rewind();
    self->leftMatrix = self->leftPane->matrix;
    self->rightPane = FUN_001039d8(&self->pane, "r", 0);
    FUN_00278f7c(self, self->points, 1);
    FUN_00103628(FUN_0008d994(DAT_003386c8), 0);
    self->racket = FUN_001039d8(&self->pane, "raket", 0);
    self->court = FUN_001039d8(&self->pane, "court", 0);
    self->gauge = FUN_001039d8(&self->pane, "gauge", 0);
    self->judge = FUN_001039d8(&self->pane, "judge", 0);
    self->parts = FUN_001039d8(&self->pane, "parts", 0);
    self->others = FUN_001039d8(&self->pane, "others", 0);
    self->racket->SetHidden(1);
    self->court->SetHidden(1);
    self->gauge->SetHidden(1);
    self->judge->SetHidden(1);
    self->parts->SetHidden(1);
    self->others->SetHidden(1);
    FUN_0021e2d4(self->digits, 2);
    self->digits->save = DAT_00341ccc;
    FUN_0021dd14(self->digits);
    if (FUN_0026f4e4(DAT_00341ccc)) {
        FUN_000ffb3c(GetSprite(self, DAT_002fe260, DAT_002fe26c), 0);
        FUN_000ffc3c(GetSprite(self, DAT_002fe260, DAT_002fe26c), -1);
        self->noticeShown = 1;
    } else {
        FUN_000ffb3c(GetSprite(self, DAT_002fe260, DAT_002fe26c), 1);
    }
    self->gaugeLow = *FUN_001026b8(self->gauge, DAT_002fe400);
    self->gaugeHigh = *FUN_001026b8(self->gauge, DAT_002fe40c);
    ShopPane *keys = FUN_001039d8(&self->pane, DAT_002fe240, 0);
    self->key030 = FUN_001026b8(keys, "key030");
    FUN_000ffb3c(self->key030, 1);
    FUN_000ffb3c(FUN_001026b8(keys, DAT_002fe274), 1);
    FUN_000ffb3c(FUN_001026b8(keys, DAT_002fe280), 0);
    self->boxBack = GetSprite(self, DAT_002fe214, "s_boxbg10")->pane;
    self->box = GetSprite(self, DAT_002fe214, "s_box10")->pane;
    self->scroll = GetSprite(self, "scroll", "key030")->pane;
    FUN_000ffc3c(FUN_001026b8(self->rightPane, "s_pdneed0"), -2);
    for (int i = 0; i < 14; i++) {
        char name[64];
        FUN_000143b0(name, "s_number%d", i);
        FUN_000ffc3c(FUN_001026b8(self->rightPane, name), -1);
    }
    self->boxBack->SetPriority(4);
    self->box->SetPriority(5);
    self->itemRacket = FUN_001039d8(self->itemPane, "raket", 0);
    self->itemJudge = FUN_001039d8(self->itemPane, "judge", 0);
    self->itemParts = FUN_001039d8(self->itemPane, "parts", 0);
    self->itemOthers = FUN_001039d8(self->itemPane, "others", 0);
    self->itemCourt = FUN_001039d8(self->itemPane, "court", 0);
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
        FUN_000143b0(name, DAT_002fe354, i);
        FUN_000ffc3c(FUN_001026b8(self->leftPane, name), 7);
        FUN_000143b0(name, DAT_002fe35c, i);
        FUN_000ffc3c(FUN_001026b8(self->leftPane, name), 5);
    }
    for (int i = 0; i < ENTRY_MARKS; i++) {
        char name[64];
        FUN_000143b0(name, "s_select1%d", i);
        self->marks[0][i].select = FUN_001026b8(self->leftPane, name);
        FUN_000143b0(name, "s_lighting%d", i);
        self->marks[0][i].lighting = FUN_001026b8(self->leftPane, name);
        self->marks[0][i].frame = self->marks[0][i].select->frame;
        FUN_000ffc3c(self->marks[0][i].select, 6);
        FUN_000ffc3c(self->marks[0][i].lighting, 6);
        FUN_000ffc70(self->marks[0][i].lighting, 0x80007f7e);
    }
    for (int i = 0; i < ENTRY_MARKS; i++) {
        char name[64];
        FUN_000143b0(name, "s_select2%d", i);
        self->marks[1][i].select = FUN_001026b8(self->leftPane, name);
        FUN_000ffc3c(self->marks[1][i].select, 6);
    }
    for (int i = 0; i < ENTRY_MARKS; i++) {
        char name[64];
        FUN_000143b0(name, "s_select3%d", i);
        self->marks[2][i].select = FUN_001026b8(self->leftPane, name);
        FUN_000ffc3c(self->marks[2][i].select, 6);
    }
    for (int i = 0; i < ENTRY_MARKS; i++) {
        char name[64];
        FUN_000143b0(name, "s_select4%d", i);
        self->marks[3][i].select = FUN_001026b8(self->leftPane, name);
        FUN_000ffc3c(self->marks[3][i].select, 5);
    }
    ShopEntry entry;
    for (int i = 0; i < FUN_000d8bfc(DAT_00338b08, 5); i++) {
        GoodsRow *goods = FUN_000d8c24(DAT_00338b08, 5, i);
        if (goods) {
            unsigned char state = *RacketState(DAT_00341ccc, i);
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
                const RacketTable *table = DAT_0034150c;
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
    for (int i = 0; i < FUN_000d8bfc(DAT_00338b08, 1); i++) {
        GoodsRow *goods = FUN_000d8c24(DAT_00338b08, 1, i);
        if (goods) {
            unsigned char state = *HeadState(DAT_00341ccc, i);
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
    for (int i = 0; i < FUN_000d8bfc(DAT_00338b08, 2); i++) {
        GoodsRow *goods = FUN_000d8c24(DAT_00338b08, 2, i);
        if (goods) {
            unsigned char state = *BodyState(DAT_00341ccc, i);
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
    for (int i = 0; i < FUN_000d8bfc(DAT_00338b08, 3); i++) {
        GoodsRow *goods = FUN_000d8c24(DAT_00338b08, 3, i);
        if (goods) {
            unsigned char state = *AccessoryState(DAT_00341ccc, i);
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
