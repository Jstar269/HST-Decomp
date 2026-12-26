/* HSTMATCH module=EBOOT.BIN start=0x00174634 end=0x00174f40 symbol=FUN_00174634 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Picks a random outfit from the owned rackets, shoes and accessories (ten tries each, then the character's own
   item), marks new items as seen and shows the outfit. Unless `forLobby` is set it also stores the outfit, plays the
   level-up sound and redraws the item page. */
enum {
    ID_RANDOM = 0x7fff, ID_EMPTY = 0x7ffe, ITEM_NONE = 0x7fffffff, RANDOM_TRIES = 10, MODE_FOUR_SLOTS = 5,
    KIND_RACKET = 1, KIND_SHOES = 2, KIND_WEAR = 3, KIND_WEAR2 = 4, STATE_NEW = 4, STATE_SEEN = 5
};

struct Element {
    char pad00[0x63];
    signed char group : 6;  /* 0x63 */
};

struct Cell {
    int id;                 /* 0x00 */
};

template <class T> struct Vector {
    T *data;
    unsigned count;
    unsigned capacity;
    unsigned size() const { return count; }
    T &operator[](unsigned i) { return data[i]; }
};

struct Page {
    int column;             /* 0x00 */
    int row;                /* 0x04 */
    int cursor;             /* 0x08 */
    int top;                /* 0x0c */
    int unk10;
};

struct Ability {
    int unk00;
    float level;            /* 0x04 */
};

struct Outfit {
    int data[50];
};

struct ItemView;
struct Preview;

struct Game {
    char pad000[0x74];
    int fade;                       /* 0x074 */
    char pad078[0x174 - 0x78];
    ItemView *view;                 /* 0x174 */
    Preview *preview;               /* 0x178 */
    char pad17c[0x1e4 - 0x17c];
    Vector<Cell *> rackets;         /* 0x1e4 */
    char pad1f0[0x1fc - 0x1f0];
    Vector<Cell *> shoes;           /* 0x1fc */
    Vector<Cell *> wear;            /* 0x208 */
    char pad214[0x3e8 - 0x214];
    Ability *(*GetAbility)(int id); /* 0x3e8 */
    char pad3ec[0x548 - 0x3ec];
    int (*GetCostume)(int id);      /* 0x548 */
    char pad54c[0x558 - 0x54c];
    int (*GetCharacter)(void);      /* 0x558 */
    char pad55c[0x570 - 0x55c];
    int lobbyCharacter;             /* 0x570 */
    char pad574[0x588 - 0x574];
    int bonus[5];                   /* 0x588 */
    char pad59c[0x59e - 0x59c];
    unsigned short outfit[4];       /* 0x59e */
    char pad5a6[0x5b8 - 0x5a6];
    int tab;                        /* 0x5b8 */
    int mode;                       /* 0x5bc */
    char pad5c0[0x5cc - 0x5c0];
    Page pages[5];                  /* 0x5cc */
    char pad630[0x634 - 0x630];
    int voice;                      /* 0x634 */
    char pad638[0x63b - 0x638];
    unsigned char racketState[0x280]; /* 0x63b */
    unsigned char shoesState[0x280];  /* 0x8bb */
    unsigned char wearState[0x280];   /* 0xb3b */

    unsigned short *Outfit() { return outfit; }
    int Costume(int id)
    {
        int costume;
        if (id != ID_RANDOM && id != ID_EMPTY)
            costume = GetCostume(id);
        else
            costume = 0;
        return costume;
    }
};

extern "C" {
extern unsigned DAT_00310fc8;
extern void *DAT_00338b08;
extern char DAT_0034179c[];
extern int DAT_0034a77c;
extern const char DAT_002e0604[];   /* "KABURI12=%d\n" */
Element *FUN_000d8c24(void *table, int group, int index);
void FUN_000d7d80(Outfit *outfit);
void FUN_000d7e30(Outfit *outfit, int flags);
void FUN_000d8160(Outfit *outfit, int *bonus);
unsigned char *FUN_0016b300(int id);
unsigned char *FUN_0016b348(int id);
unsigned char *FUN_0016b390(int id);
void FUN_0016e6f8(const char *format, ...);
void FUN_00174040(Game *self, int, int, int, int);
void FUN_0017523c(Game *self, unsigned short *outfit);
int FUN_001791a8(Game *self, int id);
int FUN_00179210(Game *self, int id);
int FUN_00179260(Game *self, int id);
int FUN_0017947c(Game *self, int column, int row);
int FUN_00179560(Game *self, int tab);
void FUN_0017d590(Preview *preview, int *parts, int, int);
void FUN_001825ac(ItemView *view, int tab, int column, int row, int top, int cursor, int item, int total, int);
void FUN_001b1f84(char *sound, int *voice);
int FUN_001b2bb8(char *sound, int cue);
int FUN_001bb8b8(int kind, int character);
void FUN_002045e8(Outfit *outfit, int id, int a, int b, int c, int d, int costume, int level, int);
int FUN_0024dd40(int table, float value);
}

static inline unsigned Rand()
{
    DAT_00310fc8 = DAT_00310fc8 * 0x343fd + 0x269ec3;
    return (DAT_00310fc8 >> 16) & 0x7fff;
}

extern "C" void FUN_00174634(Game *self, bool forLobby)
{
    unsigned short *outfit = self->Outfit();
    int lobbyId = ITEM_NONE;
    int racketId = ITEM_NONE;
    int shoesId = ITEM_NONE;
    int wearId = ITEM_NONE;
    int wear2Id = ITEM_NONE;
    int character = self->GetCharacter();
    int racketGroup = 0;
    int wearGroup = 0;
    if (forLobby) {
        character = self->lobbyCharacter;
        lobbyId = character;
    }
    {
        Vector<Cell *> &cells = self->rackets;
        if (cells.size() > 1) {
            int current = FUN_001791a8(self, outfit[0]);
            bool found = false;
            int pick;
            for (int i = 0; i < RANDOM_TRIES; i++) {
                pick = Rand() % cells.size();
                Element *element = FUN_000d8c24(DAT_00338b08, KIND_RACKET, cells[pick]->id);
                if (element != 0) {
                    unsigned char state = *FUN_0016b300(cells[pick]->id);
                    if ((state == STATE_NEW || state == STATE_SEEN) && pick != current) {
                        found = true;
                        break;
                    }
                }
            }
            if (!found)
                pick = FUN_001bb8b8(KIND_RACKET, character);
            racketId = cells[pick]->id;
            outfit[0] = racketId;
            if (self->racketState[racketId] == STATE_NEW)
                self->racketState[racketId] = STATE_SEEN;
            Element *element = FUN_000d8c24(DAT_00338b08, KIND_RACKET, racketId);
            if (element != 0)
                racketGroup = element->group;
        }
    }
    {
        Vector<Cell *> &cells = self->shoes;
        if (cells.size() > 1) {
            int current = FUN_00179210(self, outfit[1]);
            bool found = false;
            int i;
            int pick;
            for (i = 0; i < RANDOM_TRIES; i++) {
                pick = Rand() % cells.size();
                unsigned char state = *FUN_0016b348(cells[pick]->id);
                if ((state == STATE_NEW || state == STATE_SEEN) && pick != current) {
                    found = true;
                    break;
                }
            }
            if (!found)
                pick = FUN_001bb8b8(KIND_SHOES, character);
            shoesId = cells[pick]->id;
            outfit[1] = shoesId;
            if (self->shoesState[shoesId] == STATE_NEW)
                self->shoesState[shoesId] = STATE_SEEN;
        }
    }
    if (self->wear.size() > 1) {
        int current = FUN_00179260(self, outfit[2]);
        bool found = false;
        int i;
        int pick;
        for (i = 0; i < RANDOM_TRIES; i++) {
            pick = Rand() % self->wear.size();
            Element *element = FUN_000d8c24(DAT_00338b08, KIND_WEAR, self->wear[pick]->id);
            if (element != 0) {
                unsigned char state = *FUN_0016b390(self->wear[pick]->id);
                if (state == STATE_NEW || state == STATE_SEEN) {
                    if (racketGroup != 0 && racketGroup == element->group)
                        continue;
                    if (pick != current) {
                        found = true;
                        break;
                    }
                }
            }
        }
        if (!found)
            pick = FUN_001bb8b8(KIND_WEAR, character);
        wearId = self->wear[pick]->id;
        outfit[2] = wearId;
        if (self->wearState[wearId] == STATE_NEW)
            self->wearState[wearId] = STATE_SEEN;
        Element *element = FUN_000d8c24(DAT_00338b08, KIND_WEAR, wearId);
        if (element != 0)
            wearGroup = element->group;
    }
    if (self->mode == MODE_FOUR_SLOTS) {
        if (self->wear.size() > 1) {
            int current = FUN_00179260(self, outfit[3]);
            bool found = false;
            int pick;
            for (int i = 0; i < RANDOM_TRIES; i++) {
                pick = Rand() % self->wear.size();
                Element *element = FUN_000d8c24(DAT_00338b08, KIND_WEAR2, self->wear[pick]->id);
                if (element != 0) {
                    unsigned char state = *FUN_0016b390(self->wear[pick]->id);
                    if (state == STATE_NEW || state == STATE_SEEN) {
                        if (racketGroup != 0 && racketGroup == element->group)
                            continue;
                        if (wearGroup != 0 && wearGroup == element->group)
                            continue;
                        if (wearId > 0 && wearId == self->wear[pick]->id) {
                            FUN_0016e6f8(DAT_002e0604, wearId);
                            continue;
                        }
                        if (pick != current) {
                            found = true;
                            break;
                        }
                    }
                }
            }
            if (!found)
                pick = FUN_001bb8b8(KIND_WEAR2, character);
            wear2Id = self->wear[pick]->id;
            outfit[3] = wear2Id;
            if (self->wearState[wear2Id] == STATE_NEW)
                self->wearState[wear2Id] = STATE_SEEN;
            FUN_000d8c24(DAT_00338b08, KIND_WEAR2, wear2Id);
        }
    }
    int parts[6];
    parts[0] = ITEM_NONE;
    parts[1] = ITEM_NONE;
    parts[2] = ITEM_NONE;
    parts[3] = ITEM_NONE;
    parts[4] = ITEM_NONE;
    parts[5] = ITEM_NONE;
    if (lobbyId != ITEM_NONE)
        parts[0] = lobbyId;
    if (racketId != ITEM_NONE)
        parts[1] = racketId;
    if (shoesId != ITEM_NONE)
        parts[2] = shoesId;
    if (wearId != ITEM_NONE)
        parts[3] = wearId;
    if (wear2Id != ITEM_NONE)
        parts[4] = wear2Id;
    if (forLobby) {
        parts[5] = self->GetCostume(lobbyId);
        FUN_0017d590(self->preview, parts, 0, 0);
    } else {
        FUN_0017d590(self->preview, parts, 0, 0);
    }
    if (!forLobby) {
        int id = self->GetCharacter();
        int costume = self->Costume(id);
        unsigned short *chosen = self->outfit;
        int level = FUN_0024dd40(DAT_0034a77c, self->GetAbility(id)->level);
        Outfit record;
        FUN_000d7d80(&record);
        FUN_002045e8(&record, id, chosen[0], chosen[1], chosen[2], chosen[3], costume, level, 0);
        FUN_000d8160(&record, self->bonus);
        int sum = 0;
        for (int i = 0; i < 5; i++)
            sum += self->bonus[i];
        if (sum >= 5) {
            if (self->voice >= 0)
                FUN_001b1f84(DAT_0034179c, &self->voice);
            self->voice = FUN_001b2bb8(DAT_0034179c, 88);
        }
        FUN_000d7e30(&record, -1);
        self->fade = 15;
        FUN_0017523c(self, outfit);
        FUN_00174040(self, 0, 0, 1, 4);
        int item = FUN_0017947c(self, self->pages[self->tab].column, self->pages[self->tab].row);
        int total = FUN_00179560(self, self->tab);
        FUN_001825ac(self->view, self->tab, self->pages[self->tab].column, self->pages[self->tab].row,
                     self->pages[self->tab].top, self->pages[self->tab].cursor, item, total, 0);
    }
}
