/* HSTMATCH module=hstp_trans_main.prx start=0x0022b498 end=0x0022bf8c symbol=FUN_0022b498 lang=c++ rodata=0x002d9f60 data=0x0039879c */
/* Reconstruction by an AI agent: port of item_banner_show_0021bf24.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/cell_sprite.h"
#include "hst/lobby_gauge.h"

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

/* Text and its colours. */
struct EaseTarget {
    char pad[0xf8];
    const char *text;    /* 0xf8 */
    char padfc[0x118 - 0xfc];
    unsigned color;      /* 0x118 */
    int pad11c;
    Vec4 light;          /* 0x120 the colour again, scaled */
    char pad130[0x138 - 0x130];
    int unk138;          /* 0x138 */
};

extern "C" {
extern int DAT_0039835c;
extern float DAT_00398354;
extern char DAT_0039855c[];
extern int DAT_00398668;
extern float DAT_00398794, DAT_00398798;
extern float DAT_003f34b0, DAT_003f34b4, DAT_003f34c0;
extern char DAT_003b7ebc[];
extern char DAT_003eaad8[];
int FUN_000143b0(char *, const char *, ...);
int FUN_00014934(const char *, const char *);
void *FUN_00000bcc(int);
void FUN_0001c5f4(void *, const char *);
void FUN_0001c684(void *, int, const char *);
void FUN_0001c73c(void *);
void FUN_000224c0(Vec4 *, const Vec4 *, float);
SpriteTexture *FUN_000518d4(void *);
void FUN_00051ad8(void *, const char *, int);
void FUN_00051d38(void *, float);
void FUN_00105470(PaneItem *, int);
void FUN_00108dac(CellSprite *);
void FUN_001104b0(const char *, int);
void FUN_00113a50(EaseTarget *);
void FUN_001c0bb0(void *, int);
const char *FUN_0020d1e0(int, int, int);
void FUN_00227bb4(int *, int *, int);
void FUN_00227d2c(int *, int *, int);
void FUN_00227f3c(int *, int *, int);
void FUN_0022bf8c(CellSprite *);
void FUN_0022c014(CellSprite *);
void FUN_0022d170(LobbyGauge *);
int FUN_0022d1f8(LobbyGauge *);
void FUN_0022da40(LobbyGauge *, int, int);
}

/* Texture of the sprite (its size is read through SpriteTexture). */
struct Texture {
    virtual ~Texture();
};

/* State that can be hidden. */
struct StatePane {
    virtual void v0();
    virtual void Hide(int on);
};

/* Pictures of one part of the clothing; one of them is shown. */
struct PictureSet {
    virtual void v0();
    virtual void Hide(int on);
    char pad04[0x10 - 4];
    PaneItem **item;     /* 0x10 */
    int count;           /* 0x14 */
    void Select(int n)
    {
        for (int i = 0; i < count; i++)
            FUN_00105470(Item(i), i != n);
    }
    PaneItem *Item(unsigned n) { return item[n]; }
};

static inline Vec4 Scale(const Vec4 &v, float s)
{
    Vec4 r;
    FUN_000224c0(&r, &v, s);
    return r;
}

static inline void SetColor(EaseTarget *target, unsigned color)
{
    target->color = color;
    Vec4 v;
    v.x = (float)(color & 0xff);
    v.y = (float)(color >> 8 & 0xff);
    v.z = (float)(color >> 16 & 0xff);
    v.w = (float)(color >> 24 & 0xff);
    target->light = Scale(v, 0.008f);
}

static inline void SetText(EaseTarget *target, const char *text)
{
    target->text = text;
    target->unk138 = 0;
    FUN_00113a50(target);
}

static inline void DeleteTexture(CellSprite *self)
{
    if (self->texture) {
        delete (Texture *)self->texture;
        self->texture = 0;
    }
}

static inline void SetFrame(PaneItem *item, int n) { item->unk24 = item->unk28 + n; }
static inline void SetFixedFrame(PaneItem *item, int n)
{
    item->unk24 = n;
    item->unk28 = n;
}
static inline float Limit(const float &v, const float &lo, const float &hi) { return v < lo ? lo : v > hi ? hi : v; }

/* Picture numbers inside CellSprite::picture. */
enum { PICTURE_RACKET = 0, PICTURE_JUDGE = 1, PICTURE_ITEM = 5, PICTURE_SET = 11, PICTURE_COUNT = 12 };

/* Shows an item: its name, and its picture from the layout (small form) or from a texture of its own. */
extern "C" void FUN_0022b498(CellSprite *self, int kind, int id)
{
    char path[256];
    const char *text;
    bool sound = true;
    FUN_000143b0(path, DAT_0039855c);
    self->kind = kind;
    self->id = id;
    self->unk64 = DAT_0039835c;
    self->group = 0;
    self->cell = 0;
    self->unkdc = 1;
    if (self->texture)
        DeleteTexture(self);
    FUN_0022c014(self);
    if (self->small) {
        for (int i = 3; i <= 14; i++)
            FUN_00105470((&self->item)[i], 1);
        for (int i = 0; i < 3; i++)
            self->part3[i]->Hide(1);
    }
    switch (self->kind) {
    case 1:
        text = FUN_0020d1e0(3, 0, self->id);
        FUN_00227bb4(&self->group, &self->cell, self->id);
        if (self->small) {
            self->part3[0]->Select(self->group);
            SetFrame(self->part3[0]->Item(self->group), self->cell);
        }
        FUN_000143b0(path, "data/menu/menu_common/info_n_head%02d", self->group);
        sound = false;
        break;
    case 2:
        text = FUN_0020d1e0(1, 0, self->id);
        FUN_00227d2c(&self->group, &self->cell, self->id);
        if (self->small) {
            self->part3[1]->Select(self->group);
            SetFrame(self->part3[1]->Item(self->group), self->cell);
        }
        FUN_000143b0(path, "data/menu/menu_common/info_n_body%02d", self->group);
        sound = false;
        break;
    case 3:
        text = FUN_0020d1e0(0, 0, self->id);
        FUN_00227f3c(&self->group, &self->cell, self->id);
        if (self->small) {
            self->part3[2]->Select(self->group);
            SetFrame(self->part3[2]->Item(self->group), self->cell);
        }
        FUN_000143b0(path, "data/menu/menu_common/info_acce%02d", self->group);
        sound = false;
        break;
    case 4:
        text = FUN_0020d1e0(13, 0, self->id);
        self->cell = self->id / 10;
        if (self->small) {
            FUN_00105470(self->picture[PICTURE_RACKET], 0);
            SetFrame(self->picture[PICTURE_RACKET], self->cell);
        }
        FUN_000143b0(path, "data/menu/menu_common/info_racket");
        break;
    case 5:
        text = FUN_0020d1e0(2, 0, self->id);
        break;
    case 6:
        text = FUN_0020d1e0(5, 2, self->id);
        self->cell = self->id;
        if (self->small) {
            FUN_00105470(self->picture[PICTURE_JUDGE], 0);
            SetFrame(self->picture[PICTURE_JUDGE], self->cell);
        }
        FUN_000143b0(path, "data/menu/menu_common/info_judge00");
        break;
    case 7:
        text = FUN_0020d1e0(4, 0, self->id);
        if (self->small) {
            self->cell = self->id;
            FUN_00105470(self->picture[PICTURE_ITEM], 0);
            SetFrame(self->picture[PICTURE_ITEM], self->cell);
        } else {
            self->cell = self->id;
        }
        FUN_000143b0(path, "data/menu/menu_common/info_n_item");
        break;
    case 8:
        text = FUN_0020d1e0(4, 1, self->id);
        if (self->small) {
            self->cell = self->id;
            FUN_00105470(self->picture[PICTURE_ITEM + 1], 0);
            SetFrame(self->picture[PICTURE_ITEM + 1], self->cell);
        } else {
            self->cell = self->id + 8;
        }
        FUN_000143b0(path, "data/menu/menu_common/info_n_item");
        break;
    case 9:
        text = FUN_0020d1e0(4, 2, self->id);
        if (self->small) {
            self->cell = self->id;
            FUN_00105470(self->picture[PICTURE_ITEM + 2], 0);
            SetFrame(self->picture[PICTURE_ITEM + 2], self->cell);
        } else {
            self->cell = self->id + 16;
        }
        FUN_000143b0(path, "data/menu/menu_common/info_n_item");
        break;
    case 10:
        text = FUN_0020d1e0(4, 3, self->id);
        if (self->small) {
            self->cell = self->id;
            FUN_00105470(self->picture[PICTURE_ITEM + 3], 0);
            SetFrame(self->picture[PICTURE_ITEM + 3], self->cell);
        } else {
            self->cell = self->id + 4;
        }
        FUN_000143b0(path, "data/menu/menu_common/info_n_item");
        break;
    case 11:
        text = FUN_0020d1e0(4, 4, self->id);
        if (self->small) {
            self->cell = self->id;
            FUN_00105470(self->picture[PICTURE_ITEM + 4], 0);
            SetFrame(self->picture[PICTURE_ITEM + 4], self->cell);
        } else {
            self->cell = self->id + 12;
        }
        FUN_000143b0(path, "data/menu/menu_common/info_n_item");
        break;
    case 13:
        text = FUN_0020d1e0(15, 0, self->id);
        self->cell = self->id + 15;
        FUN_000143b0(path, "data/menu/menu_common/info_n_item");
        break;
    case 15:
        text = FUN_0020d1e0(9, 4, self->id);
        break;
    case 12:
        text = FUN_0020d1e0(4, 5, self->id);
        if (self->small) {
            self->cell = self->id;
            FUN_00105470(self->picture[PICTURE_ITEM + 5], 0);
            SetFrame(self->picture[PICTURE_ITEM + 5], self->cell);
        } else {
            self->cell = self->id + 5;
        }
        FUN_000143b0(path, "data/menu/menu_common/info_n_item");
        break;
    case 16:
        text = FUN_0020d1e0(10, 0, self->id);
        if (self->small) {
            self->cell = self->id;
            FUN_00105470(self->picture[PICTURE_SET], 0);
            SetFrame(self->picture[PICTURE_SET], self->cell);
        } else {
            self->cell = self->id;
        }
        FUN_000143b0(path, "data/menu/menu_common/info_p_set");
        break;
    default:
        text = 0;
        break;
    }
    if (!self->small) {
        sound = false;
        if (FUN_00014934(path, DAT_0039855c)) {
            if (self->kind == 16 || FUN_00014934(path, "data/menu/menu_common/info_n_item") == 0)
                FUN_0001c684(DAT_003b7ebc, 1, "lobby/010_common/020_inpane.xb");
            else
                FUN_0001c5f4(DAT_003b7ebc, "game/700_prize/030_prize_display.xb");
            SpriteTexture *texture = (SpriteTexture *)FUN_00000bcc(72);
            if (texture)
                texture = FUN_000518d4(texture);
            self->texture = texture;
            FUN_00051ad8(self->texture, path, 0);
            FUN_00051d38(self->texture, 10.0f + DAT_00398354);
            FUN_0001c73c(DAT_003b7ebc);
        }
    }
    if (text) {
        SetText(self->target, text);
        SetColor(self->target, 0x80000000);
    } else {
        FUN_0022bf8c(self);
        self->unk64 = 200;
        FUN_001104b0("ItemGetBanner Error.", 0);
        return;
    }
    int gauge = 0;
    if ((self->kind <= 3 || self->kind == 16) && self->part) {
        gauge = 1;
        FUN_0022da40((LobbyGauge *)self->part, 0, 0);
        ((LobbyGauge *)self->part)->unk170 = self->gaugeHandle;
        FUN_0022d170((LobbyGauge *)self->part);
        if (FUN_0022d1f8((LobbyGauge *)self->part))
            gauge = 0;
    }
    if (gauge) {
        ((StatePane *)self->state[1])->Hide(0);
        if (self->kind <= 3) {
            FUN_00105470(self->kindItem, 0);
            SetFixedFrame(self->kindItem, DAT_00398668 + self->kind - 1);
        } else {
            FUN_00105470(self->kindItem, 1);
        }
    } else {
        ((StatePane *)self->state[1])->Hide(1);
        FUN_00105470(self->kindItem, 1);
        if (self->part)
            FUN_0022da40((LobbyGauge *)self->part, 1, 0);
    }
    for (int i = 0; i < 2; i++) {
        self->state[i]->x = DAT_003f34b0 + self->x;
        self->state[i]->y = DAT_003f34b4 + self->y;
        self->state[i]->unk78 = Limit(DAT_003f34c0, DAT_00398794, DAT_00398798);
    }
    FUN_00108dac(self);
    if (sound)
        FUN_001c0bb0(DAT_003eaad8, 13);
    else
        FUN_001c0bb0(DAT_003eaad8, 12);
}
