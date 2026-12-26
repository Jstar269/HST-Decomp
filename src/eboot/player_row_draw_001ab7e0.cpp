/* HSTMATCH module=EBOOT.BIN start=0x001ab7e0 end=0x001abd8c symbol=FUN_001ab7e0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
MatchLobby *FUN_0019d474(void);
LocalProfile *FUN_0016bb7c(void);
const char *FUN_001fea10(int table, int column, int row);
void FUN_000ffb3c(ScreenIcon *icon, int hidden);
void FUN_0010d4a8(ScreenText *text);
extern int DAT_0034a77c;
extern const char DAT_002e20d4[];   /* "Npc" */
char *FUN_00014d64(const char *text, const char *part);
void FUN_000d7d80(Outfit *outfit);
void FUN_000d7e30(Outfit *outfit, int flags);
Ability *FUN_0016b21c(int character);
Character *FUN_00193474(int id);
void FUN_002045e8(Outfit *outfit, int id, int a, int b, int c, int d, int costume, int level, int flags);
int FUN_002181a4(int row, int isNpc, const char *table, int kind, Outfit *outfit);
void FUN_002182a0(int *levels, int row, int isNpc, const char *table);
int FUN_0024dd40(int table, float value);
}

enum {
    ROW_ROOT = 6, ROW_ITEMS = 11, ROW_LABELS = 5, FIRST_ITEM = 60, FIRST_LABEL = 30, GAUGES = 5, LEVELS = 4,
    LEVEL_COUNT = 13, LEVEL_PLUS_FIRST = 14, LEVEL_PLUS_END = 27, TEXT_LEVEL_COLUMN = 3
};

static inline void SetText(ScreenText *text, const char *value, int fixed)
{
    text->text = value;
    text->fixedSize = fixed;
    FUN_0010d4a8(text);
}

extern "C" void FUN_001ab7e0(PlayerListScreen *self, int index, int row)
{
    int firstItem = row * ROW_ITEMS + FIRST_ITEM;
    int firstLabel = row * ROW_LABELS + FIRST_LABEL;
    PlayerEntry *player = &FUN_0019d474()->players[index];
    int level = 0;
    PlayerRecord *record = player->record;
    bool empty = false;
    int costume = record->costume;
    int character = record->character;
    PlayerLinks *links = FUN_0019d474()->links;
    if (player->hidden)
        empty = true;
    else if (FUN_0019d474()->online && !links->ready[index])
        empty = true;
    if (empty) {
        self->roots[ROW_ROOT + row]->Hide(1);
        return;
    }
    switch (index) {
    case 0:
        if (FUN_0019d474()->online && !FUN_0019d474()->levelsShared)
            level = record->level;
        else
            level = FUN_0024dd40(DAT_0034a77c, FUN_0016b21c(character)->level);
        break;
    case 1:
        if (FUN_0019d474()->online) {
            if (FUN_0019d474()->levelsShared)
                level = record->level;
            else
                level = FUN_0024dd40(DAT_0034a77c, FUN_0016b21c(character)->level);
        } else {
            level = FUN_0024dd40(DAT_0034a77c, FUN_0016b21c(character)->level);
        }
        break;
    case 2:
    case 3: {
        int slot = FUN_0019d474()->doublesSlot;
        costume = record->doublesCostume;
        level = record->slots[slot].level;
        break;
    }
    }
    Outfit outfit;
    FUN_000d7d80(&outfit);
    FUN_002045e8(&outfit, character, record->racket, record->shoes, record->wear, record->wear2, costume, level,
                 player->outfitFlags);
    int isNpc = 0;
    int key = record->character;
    const char *table;
    if (FUN_00014d64(record->name, DAT_002e20d4)) {
        isNpc = 1;
        key = record->npcTable;
        table = record->name;
    } else {
        table = FUN_00193474(record->character)->table;
    }
    for (int i = 0; i < GAUGES; i++) {
        ScreenItem *item = &self->items[firstItem + 1 + i];
        FUN_000ffb3c(item->icon, 0);
        item->icon->SetOffset(FUN_002181a4(key, isNpc, table, i, &outfit));
    }
    int levels[LEVELS];
    FUN_002182a0(levels, key, isNpc, table);
    for (int i = 0; i < LEVELS; i++) {
        ScreenItem *item = &self->items[firstItem + 7 + i];
        ScreenLabel *label = &self->labels[firstLabel + 1 + i];
        if (levels[i] >= 0 && levels[i] < LEVEL_COUNT) {
            FUN_000ffb3c(item->icon, 0);
            item->icon->SetFrame(item->frame);
            label->text->Hide(0);
            SetText(label->text, FUN_001fea10(TEXT_LEVEL, TEXT_LEVEL_COLUMN, levels[i]), 1);
        } else if (levels[i] >= LEVEL_PLUS_FIRST && levels[i] < LEVEL_PLUS_END) {
            FUN_000ffb3c(item->icon, 0);
            item->icon->SetFrame(item->frame + 1);
            label->text->Hide(0);
            SetText(label->text, FUN_001fea10(TEXT_LEVEL, TEXT_LEVEL_COLUMN, levels[i] - LEVEL_PLUS_FIRST), 1);
        } else {
            FUN_000ffb3c(item->icon, 1);
            label->text->Hide(1);
        }
    }
    ScreenLabel *name = &self->labels[firstLabel];
    switch (FUN_0019d474()->NameKind(index)) {
    case NAME_LOCAL:
        SetText(name->text, FUN_0016bb7c()->name, 1);
        break;
    case NAME_CHARACTER:
        SetText(name->text, FUN_001fea10(TEXT_CHARACTER, 0, FUN_0019d474()->Name(index)->id), 1);
        break;
    case NAME_NPC:
        SetText(name->text, FUN_001fea10(TEXT_NPC, 0, FUN_0019d474()->Name(index)->id), 1);
        break;
    case NAME_NETWORK:
        SetText(name->text, player->name, 1);
        break;
    }
    FUN_000d7e30(&outfit, -1);
}
