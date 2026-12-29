/* HSTMATCH module=hstp_trans_main.prx start=0x0017b6a8 end=0x0017bbbc symbol=FUN_0017b6a8 lang=c++ */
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
extern char DAT_00387b3c[];
extern char DAT_00387b48[];
extern char DAT_00387b64[];
extern char DAT_00387b8c[];
extern char DAT_00387bb8[];
extern char DAT_00387be4[];
extern FileCache DAT_003b7ebc;
extern SoundPlayer DAT_003eaad8;
extern PlayerCharacter *DAT_003f468c[];
extern int DAT_003f39a8;
extern Scene *DAT_003e1a08;

void FUN_00000020(const char *);
void FUN_00000028(void);
void FUN_0001c5f4(FileCache *, const char *);
void FUN_0001c73c(FileCache *);
void FUN_00212b30(void);
void FUN_0018753c(void *out, void *csv, const char *path, int size);
void FUN_00187954(void *out, void *csv, const char *path, int size);
void FUN_00066260(void *csv, const char *path, int, int, const char *separator);
void FUN_001c0ec0(SoundPlayer *);
int FUN_00178cac(MenuItemVec *, int id, int, int, int, int, MenuList *, int *, int);
int FUN_00177328(void);
void FUN_001782b8(int group, MenuIntVec *, int, int, int, int, int, int);
void FUN_00185fe8(MenuItemVec *, unsigned int);
void FUN_00185ef0(MenuItemVec *, MenuItem *const *, Tag);
void FUN_001787ec(MenuIntVec *, MenuIntVec *, int, int);
void FUN_001791d8(MenuGroupVec *, MenuItemVec *);
void FUN_0017bbbc(CharacterMenu *, int id);
PartnerRecord *FUN_0020d694(void);
void FUN_0017c7f8(CharacterMenu *, MenuList *, int id);
void FUN_0018c6e8(MenuView *);
void FUN_001884d4(MenuPreview *);
void FUN_002924a0(int);
}

void *operator new(unsigned int) throw();

/* The vector functions of the library, for the item lists. */
static inline void Reserve(MenuItemVec &v, unsigned n)
{
    if (v.cap < n)
        FUN_00185fe8(&v, n);
}

static inline void Append(MenuItemVec &v, MenuItem *const &item, Tag)
{
    if (v.size < v.cap) {
        ++v.size;
        v.data[v.size - 1] = item;
    } else {
        FUN_00185ef0(&v, &item, Tag());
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

extern "C" int FUN_0017b6a8(CharacterMenu *self)
{
    FUN_00000020(DAT_00387b3c);
    FUN_0001c5f4(&DAT_003b7ebc, DAT_00387b48);
    FUN_00212b30();
    FUN_0018753c(self->cardData, self->unk214, DAT_00387b64, sizeof(self->cardData));
    FUN_00187954(self->unk31c, self->unk244, DAT_00387b8c, sizeof(self->unk31c));
    FUN_00066260(self->table, DAT_00387bb8, 1, 0, DAT_00387be4);
    FUN_001c0ec0(&DAT_003eaad8);
    FUN_0001c73c(&DAT_003b7ebc);

    int id = self->GetCharacter();
    FUN_00178cac(&self->list.items, id, self->keepOutfit, self->keepAbility, 0, 0, &self->list, &self->unk080, 0);
    id = FUN_00177328();
    FUN_00178cac(&self->teamList.items, id, self->keepOutfit, self->keepAbility, self->unk040, 1, &self->teamList,
                 &self->unk080, 1);

    FUN_001782b8(5, &self->unk1a4, 0, self->keepOutfit, self->keepAbility, 0, 0, 0);
    FUN_001782b8(1, &self->unk1d8, 1, self->keepOutfit, self->keepAbility, 0, 0, 0);
    FUN_001782b8(2, &self->unk1f0, 1, self->keepOutfit, self->keepAbility, 0, 0, 0);
    FUN_001782b8(3, &self->unk208, 0, self->keepOutfit, self->keepAbility, 0, 0, 0);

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

    FUN_001787ec(&self->unk1b0, &self->unk1a4, 2, self->keepAbility);
    FUN_001787ec(&self->unk1bc, &self->unk1a4, 1, self->keepAbility);
    FUN_001787ec(&self->unk1c8, &self->unk1a4, 0, self->keepAbility);
    FUN_001791d8(&self->list.groups, &self->list.items);
    FUN_001791d8(&self->teamList.groups, &self->teamList.items);

    if (self->fixedPair != 0) {
        int before = self->GetCharacter();
        PartnerRecord *partner = FUN_0020d694();
        FUN_0017bbbc(self, partner->id);
        if (before != self->GetCharacter()) {
            if (self->unk04f != 0) {
                self->unk04f = 0;
                SAFE_DELETE(DAT_003f468c[self->unk058]);
            }
        }
    } else {
        int before = self->GetCharacter();
        FUN_0017bbbc(self, -1);
        if (before != self->GetCharacter()) {
            if (self->unk04e != 0) {
                self->unk04e = 0;
                SAFE_DELETE(DAT_003f468c[self->unk054]);
            }
        }
    }

    id = self->GetCharacter();
    FUN_0017c7f8(self, &self->list, id);
    FUN_0018c6e8(self->view);
    FUN_001884d4(self->preview);

    switch (DAT_003f39a8) {
    case 38:
    case 45:
        if (DAT_003e1a08 != 0)
            FUN_002924a0(DAT_003e1a08->unk40);
        break;
    }

    self->phase = 1;
    FUN_00000028();
    return 1;
}
