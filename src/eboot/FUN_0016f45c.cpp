/* HSTMATCH module=EBOOT.BIN start=0x0016f45c end=0x0016f970 symbol=FUN_0016f45c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): CharacterMenu members in place of offsets, and push_back of the item lists as an inline function in place of four unused parameters; exact match verified; names and types await human review. */
/* First step of the character menu: reads the menu's parameter files, builds the lists of characters and of outfit items
   and shows the character that is chosen now. */
#include "hst/character_menu.h"

struct Tag {};
struct FileCache;
struct SoundPlayer;

/* A player's character; the owner of the table deletes it through its virtual destructor. */
struct PlayerCharacter {
    virtual ~PlayerCharacter();
};

struct Scene {
    char pad00[0x40];
    int unk40;                      /* 0x40 */
};

/* The partner's record, with the number of the character. */
struct PartnerRecord {
    char pad00[0x40];
    short id;                       /* 0x40 */
};

extern "C" {
extern char DAT_002e0534[];
extern char DAT_002e0540[];
extern char DAT_002e055c[];
extern char DAT_002e0584[];
extern char DAT_002e05b0[];
extern char DAT_002e05dc[];
extern FileCache DAT_0030ebf4;
extern SoundPlayer DAT_0034179c;
extern PlayerCharacter *DAT_0034b340[];
extern int DAT_0034a678;
extern Scene *DAT_003386c8;

void FUN_00000020(const char *);
void FUN_00000028(void);
void FUN_0001ca58(FileCache *, const char *);
void FUN_0001cb88(FileCache *);
void FUN_002042c8(void);
void FUN_0017ae48(void *out, void *csv, const char *path, int size);
void FUN_0017b260(void *out, void *csv, const char *path, int size);
void FUN_000651b8(void *csv, const char *path, int, int, const char *separator);
void FUN_001b2d90(SoundPlayer *);
int FUN_0016ca34(MenuItemVec *, int id, int, int, int, int, MenuList *, int *, int);
int FUN_0016b164(void);
void FUN_0016c040(int group, MenuIntVec *, int, int, int, int, int, int);
void FUN_001798f4(MenuItemVec *, unsigned int);
void FUN_001797fc(MenuItemVec *, MenuItem *const *, Tag);
void FUN_0016c574(MenuIntVec *, MenuIntVec *, int, int);
void FUN_0016cf60(MenuGroupVec *, MenuItemVec *);
void FUN_0016f970(CharacterMenu *, int id);
PartnerRecord *FUN_001feec4(void);
void FUN_001705ac(CharacterMenu *, MenuList *, int id);
void FUN_0017fff4(MenuView *);
void FUN_0017bde0(MenuPreview *);
void FUN_00281128(int);
}

void *operator new(unsigned int) throw();

/* The vector functions of the library, for the item lists. */
static inline void Reserve(MenuItemVec &v, unsigned n)
{
    if (v.cap < n)
        FUN_001798f4(&v, n);
}

static inline void Append(MenuItemVec &v, MenuItem *const &item, Tag)
{
    if (v.size < v.cap) {
        ++v.size;
        v.data[v.size - 1] = item;
    } else {
        FUN_001797fc(&v, &item, Tag());
    }
}

static inline void PushBack(MenuItemVec &v, MenuItem *const &item)
{
    Append(v, item, Tag());
}

#define SAFE_DELETE(p) \
    if ((p) != 0) {    \
        delete (p);    \
        (p) = 0;       \
    }

extern "C" int FUN_0016f45c(CharacterMenu *self)
{
    FUN_00000020(DAT_002e0534);
    FUN_0001ca58(&DAT_0030ebf4, DAT_002e0540);
    FUN_002042c8();
    FUN_0017ae48(self->cardData, self->unk214, DAT_002e055c, sizeof(self->cardData));
    FUN_0017b260(self->unk31c, self->unk244, DAT_002e0584, sizeof(self->unk31c));
    FUN_000651b8(self->table, DAT_002e05b0, 1, 0, DAT_002e05dc);
    FUN_001b2d90(&DAT_0034179c);
    FUN_0001cb88(&DAT_0030ebf4);

    int id = self->GetCharacter();
    FUN_0016ca34(&self->list.items, id, self->keepOutfit, self->keepAbility, 0, 0, &self->list, &self->unk080, 0);
    id = FUN_0016b164();
    FUN_0016ca34(&self->teamList.items, id, self->keepOutfit, self->keepAbility, self->unk040, 1, &self->teamList,
                 &self->unk080, 1);

    FUN_0016c040(5, &self->unk1a4, 0, self->keepOutfit, self->keepAbility, 0, 0, 0);
    FUN_0016c040(1, &self->unk1d8, 1, self->keepOutfit, self->keepAbility, 0, 0, 0);
    FUN_0016c040(2, &self->unk1f0, 1, self->keepOutfit, self->keepAbility, 0, 0, 0);
    FUN_0016c040(3, &self->unk208, 0, self->keepOutfit, self->keepAbility, 0, 0, 0);

    Reserve(self->items1, self->unk1d8.size);
    for (int i = 0; (unsigned)i < self->unk1d8.size; i++) {
        MenuItem *item = new MenuItem();
        PushBack(self->items1, item);
    }
    Reserve(self->items2, self->unk1f0.size);
    for (int i = 0; (unsigned)i < self->unk1f0.size; i++) {
        MenuItem *item = new MenuItem();
        PushBack(self->items2, item);
    }

    FUN_0016c574(&self->unk1b0, &self->unk1a4, 2, self->keepAbility);
    FUN_0016c574(&self->unk1bc, &self->unk1a4, 1, self->keepAbility);
    FUN_0016c574(&self->unk1c8, &self->unk1a4, 0, self->keepAbility);
    FUN_0016cf60(&self->list.groups, &self->list.items);
    FUN_0016cf60(&self->teamList.groups, &self->teamList.items);

    if (self->fixedPair != 0) {
        int before = self->GetCharacter();
        PartnerRecord *partner = FUN_001feec4();
        FUN_0016f970(self, partner->id);
        if (before != self->GetCharacter()) {
            if (self->unk04f != 0) {
                self->unk04f = 0;
                SAFE_DELETE(DAT_0034b340[self->unk058]);
            }
        }
    } else {
        int before = self->GetCharacter();
        FUN_0016f970(self, -1);
        if (before != self->GetCharacter()) {
            if (self->unk04e != 0) {
                self->unk04e = 0;
                SAFE_DELETE(DAT_0034b340[self->unk054]);
            }
        }
    }

    id = self->GetCharacter();
    FUN_001705ac(self, &self->list, id);
    FUN_0017fff4(self->view);
    FUN_0017bde0(self->preview);

    switch (DAT_0034a678) {
    case 38:
    case 45:
        if (DAT_003386c8 != 0)
            FUN_00281128(DAT_003386c8->unk40);
        break;
    }

    self->phase = 1;
    FUN_00000028();
    return 1;
}
