/* HSTMATCH module=hstp_trans_main.prx start=0x001a13b4 end=0x001a1630 symbol=FUN_001a13b4 lang=c++ */
/* Reconstruction by an AI agent: port of character_model_dress_00194ba4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Dresses a character model with the costume that the player has chosen for the character; `without` leaves out some of the parts. */
enum { CHARACTERS = 15, COSTUMES = 4, PART_KINDS = 6, PART_NONE = 0x7fffffff, WITHOUT_C = 8, WITHOUT_D = 0x10, WITHOUT_E = 0x20, HANDICAP_SPECIAL = 2 };

struct CharModel;
struct Costume {
    unsigned short parts[4];    /* 0x00 */
    unsigned char unk08;        /* 0x08 */
    unsigned char unk09;        /* 0x09 */
    unsigned char unk0a;        /* 0x0a */
    char pad0b;
};
struct CharacterRecord {
    unsigned char state;        /* 0x00 */
    unsigned char costume;      /* 0x01 */
    unsigned short racket;      /* 0x02 */
    char pad04[4];
    Costume costumes[COSTUMES]; /* 0x08 */
};
struct SaveData {
    int unk00;
    CharacterRecord characters[CHARACTERS]; /* 0x04 */
    CharacterRecord *Record(int i)
    {
        if (i >= 0 && i < CHARACTERS)
            return &characters[i];
        return 0;
    }
    Costume *GetCostume(short i, short k)
    {
        if (i >= 0 && i < CHARACTERS && k >= 0 && k < COSTUMES)
            return &characters[i].costumes[k];
        return 0;
    }
};
struct Character {
    char pad00[0x0c];
    unsigned char bodyType;     /* 0x0c */
    unsigned char variant;      /* 0x0d */
    char pad0e[0x9c - 0x0e];
};
struct CharacterTable {
    unsigned count;
    Character *items;
};
struct Handicaps {
    char pad0000[0x1025];
    unsigned char kind[CHARACTERS]; /* 0x1025 */
    int Kind(int i)
    {
        if (i >= 0 && i < CHARACTERS)
            return kind[i];
        return 1;
    }
};
struct Game {
    char pad00[0x80];
    Handicaps handicaps;        /* 0x80 */
};
struct Outfit {
    int character;
    unsigned parts[5];
    Outfit(int c) : character(c)
    {
        parts[0] = PART_NONE;
        parts[1] = PART_NONE;
        parts[2] = PART_NONE;
        parts[3] = PART_NONE;
        parts[4] = PART_NONE;
    }
};

extern "C" {
extern SaveData *DAT_003eb004;
extern CharacterTable *DAT_003eaa84;
extern Game *DAT_003ea8e8;
void FUN_000942c8(CharModel *, int);
void FUN_00094a98(CharModel *, int kind);
void FUN_002134f0(CharModel *, unsigned char *, unsigned char *, unsigned char *, const Outfit *, int, int, int, unsigned char variant, unsigned char bodyType, int);
}

static inline Character *GetCharacter(int i)
{
    CharacterTable *table = DAT_003eaa84;
    if (table != 0 && i >= 0 && (unsigned)i < table->count)
        return &table->items[i];
    return 0;
}

extern "C" void FUN_001a13b4(CharModel *model, short character, int without)
{
    for (int i = 0; i < PART_KINDS; i++)
        FUN_00094a98(model, i);
    const short id = character;
    SaveData *save = DAT_003eb004;
    unsigned char flagA = 0;
    unsigned char flagB = 0;
    unsigned char flagC = 0;
    const Costume *costume = save->GetCostume(id, save->Record((unsigned short)id)->costume);
    const Character *info = GetCharacter(id);
    short wearer = id;
    Outfit outfit(wearer);
    outfit.parts[0] = costume->parts[0];
    outfit.parts[1] = costume->parts[1];
    if (!(without & WITHOUT_C))
        outfit.parts[2] = costume->parts[2];
    if (!(without & WITHOUT_D))
        outfit.parts[3] = costume->parts[3];
    if (!(without & WITHOUT_E))
        outfit.parts[4] = save->Record((unsigned short)id)->racket;
    int special = 0;
    unsigned char variant = info->variant;
    unsigned char bodyType = info->bodyType;
    if (DAT_003ea8e8->handicaps.Kind(wearer) == HANDICAP_SPECIAL)
        special = 1;
    FUN_002134f0(model, &flagB, &flagA, &flagC, &outfit, costume->unk09 != 0, costume->unk0a != 0, special, variant, bodyType, 0);
    FUN_000942c8(model, costume->unk08 != 0);
}
