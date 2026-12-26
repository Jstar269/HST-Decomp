/* HSTMATCH module=hstp_trans_main.prx start=0x001b8e10 end=0x001b93f4 symbol=FUN_001b8e10 lang=c++ */
/* Reconstruction by an AI agent: port of player_row_draw_001ab7e0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Fills one row of the player list: the five gauge numbers of the character with its outfit, up to four level texts
   and the player's name. An empty or unready slot only hides the row. */
#include "hst/match_entry_screen.h"

struct Outfit {
    int data[50];
};

struct Ability {
    int unk00;
    float level;            /* 0x04 */
};

struct Character {
    char pad00[0x68];
    char table[0x20];       /* 0x68 */
};

extern "C" {
extern const char DAT_003899a4[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003899d0[];   /* "strlen(pProfile->GetPlayerName())>0" */
extern const char DAT_003899f4[];   /* "kak_sprite.cpp" */
unsigned FUN_00014a40(const char *text);
void FUN_001b8b34(const char *format, ...);
MatchLobby *FUN_001aa91c(void);
LocalProfile *FUN_00177d40(void);
const char *FUN_0020d1e0(int table, int column, int row);
void FUN_00105470(ScreenIcon *icon, int hidden);
void FUN_00113a50(ScreenText *text);
extern int DAT_003f3aac;
extern const char DAT_00389a04[];   /* "Npc" */
char *FUN_00014d64(const char *text, const char *part);
void FUN_000dba70(Outfit *outfit);
void FUN_000dbb20(Outfit *outfit, int flags);
Ability *FUN_001773e0(int character);
Character *FUN_0019fc84(int id);
void FUN_00212e50(Outfit *outfit, int id, int a, int b, int c, int d, int costume, int level, int flags);
int FUN_00227284(int row, int isNpc, const char *table, int kind, Outfit *outfit);
void FUN_002273b8(int *levels, int row, int isNpc, const char *table);
int FUN_0025df78(int table, float value);
}

enum {
    ROW_ROOT = 6, ROW_ITEMS = 11, ROW_LABELS = 5, FIRST_ITEM = 60, FIRST_LABEL = 30, GAUGES = 5, LEVELS = 4,
    LEVEL_COUNT = 13, LEVEL_PLUS_FIRST = 14, LEVEL_PLUS_END = 27, TEXT_LEVEL_COLUMN = 3
};

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_001b8b34(DAT_003899a4, text, DAT_003899f4, line); for (;;) {} } } while (0)

static inline void SetText(ScreenText *text, const char *value, int fixed)
{
    text->text = value;
    text->fixedSize = fixed;
    FUN_00113a50(text);
}

extern "C" void FUN_001b8e10(PlayerListScreen *self, int index, int row)
{
    int firstItem = row * ROW_ITEMS + FIRST_ITEM;
    int firstLabel = row * ROW_LABELS + FIRST_LABEL;
    PlayerEntry *player = &FUN_001aa91c()->players[index];
    int level = 0;
    PlayerRecord *record = player->record;
    bool empty = false;
    int costume = record->costume;
    int character = record->character;
    PlayerLinks *links = FUN_001aa91c()->links;
    if (player->hidden)
        empty = true;
    else if (FUN_001aa91c()->online && !links->ready[index])
        empty = true;
    if (empty) {
        self->roots[ROW_ROOT + row]->Hide(1);
        return;
    }
    switch (index) {
    case 0:
        if (FUN_001aa91c()->online && !FUN_001aa91c()->levelsShared)
            level = record->level;
        else
            level = FUN_0025df78(DAT_003f3aac, FUN_001773e0(character)->level);
        break;
    case 1:
        if (FUN_001aa91c()->online) {
            if (FUN_001aa91c()->levelsShared)
                level = record->level;
            else
                level = FUN_0025df78(DAT_003f3aac, FUN_001773e0(character)->level);
        } else {
            level = FUN_0025df78(DAT_003f3aac, FUN_001773e0(character)->level);
        }
        break;
    case 2:
    case 3: {
        int slot = FUN_001aa91c()->doublesSlot;
        costume = record->doublesCostume;
        level = record->slots[slot].level;
        break;
    }
    }
    Outfit outfit;
    FUN_000dba70(&outfit);
    FUN_00212e50(&outfit, character, record->racket, record->shoes, record->wear, record->wear2, costume, level,
                 player->outfitFlags);
    int isNpc = 0;
    int key = record->character;
    const char *table;
    if (FUN_00014d64(record->name, DAT_00389a04)) {
        isNpc = 1;
        key = record->npcTable;
        table = record->name;
    } else {
        table = FUN_0019fc84(record->character)->table;
    }
    for (int i = 0; i < GAUGES; i++) {
        ScreenItem *item = &self->items[firstItem + 1 + i];
        FUN_00105470(item->icon, 0);
        item->icon->SetOffset(FUN_00227284(key, isNpc, table, i, &outfit));
    }
    int levels[LEVELS];
    FUN_002273b8(levels, key, isNpc, table);
    for (int i = 0; i < LEVELS; i++) {
        ScreenItem *item = &self->items[firstItem + 7 + i];
        ScreenLabel *label = &self->labels[firstLabel + 1 + i];
        if (levels[i] >= 0 && levels[i] < LEVEL_COUNT) {
            FUN_00105470(item->icon, 0);
            item->icon->SetFrame(item->frame);
            label->text->Hide(0);
            SetText(label->text, FUN_0020d1e0(TEXT_LEVEL, TEXT_LEVEL_COLUMN, levels[i]), 1);
        } else if (levels[i] >= LEVEL_PLUS_FIRST && levels[i] < LEVEL_PLUS_END) {
            FUN_00105470(item->icon, 0);
            item->icon->SetFrame(item->frame + 1);
            label->text->Hide(0);
            SetText(label->text, FUN_0020d1e0(TEXT_LEVEL, TEXT_LEVEL_COLUMN, levels[i] - LEVEL_PLUS_FIRST), 1);
        } else {
            FUN_00105470(item->icon, 1);
            label->text->Hide(1);
        }
    }
    ScreenLabel *name = &self->labels[firstLabel];
    switch (FUN_001aa91c()->NameKind(index)) {
    case NAME_LOCAL:
        SetText(name->text, FUN_00177d40()->name, 1);
        break;
    case NAME_CHARACTER:
        SetText(name->text, FUN_0020d1e0(TEXT_CHARACTER, 0, FUN_001aa91c()->Name(index)->id), 1);
        break;
    case NAME_NPC:
        SetText(name->text, FUN_0020d1e0(TEXT_NPC, 0, FUN_001aa91c()->Name(index)->id), 1);
        break;
    case NAME_NETWORK:
        HST_ASSERT(FUN_00014a40(player->name) > 0, DAT_003899d0, 1959);
        SetText(name->text, player->name, 1);
        break;
    }
    FUN_000dbb20(&outfit, -1);
}
