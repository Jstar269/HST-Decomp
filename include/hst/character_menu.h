/* The character select menu as its per-frame update sees it: the lists of characters, the flow of its states and the
   outfit. The other sources of the menu (0x170000 to 0x179000) keep partial views of their own. C++ only. */
#ifndef HST_CHARACTER_MENU_H
#define HST_CHARACTER_MENU_H

/* Release build: assertions compile to nothing. The debug build defines ASSERT and the texts in front of this header. */
#ifndef ASSERT
#define ASSERT(cond, text, file, line) ((void)0)
#endif

enum { CHARACTER_RANDOM = 0x7fff, CHARACTER_EMPTY = 0x7ffe, POS_NONE = 0x7fffffff };

struct MenuItem {
    int id;                         /* 0x00 */
    int unk04;
    unsigned char locked;           /* 0x08 */
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char selected;         /* 0x0b */
    unsigned char hidden;           /* 0x0c */
    int unk10;                      /* 0x10 */
    MenuItem()
    {
        unk04 = 0;
        id = 0;
        unk10 = 0;
        locked = 0;
        unk09 = 0;
        unk0a = 0;
        selected = 0;
        hidden = 0;
    }
    bool IsFree() const
    {
        if (locked || selected || hidden)
            return false;
        return true;
    }
};

struct MenuItemVec {
    MenuItem **data;
    unsigned size;
    unsigned cap;
    unsigned Size() const { return size; }
    MenuItem *&operator[](unsigned i) { return data[i]; }
};

struct MenuGroupVec {
    MenuItemVec *data;
    unsigned size;
    unsigned cap;
    unsigned Size() const { return size; }
    MenuItemVec &operator[](unsigned i) { return data[i]; }
};

/* A place in a list: the item inside its group. */
struct MenuPos {
    unsigned idx;
    unsigned grp;
    MenuPos(unsigned i, unsigned g) : idx(i), grp(g) {}
};

/* The characters on show: all of them and the same ones in rows. */
struct MenuList {
    int unk00;
    MenuPos pos;                    /* 0x04 the cursor */
    MenuItemVec items;              /* 0x0c */
    MenuGroupVec groups;            /* 0x18 */
};

struct MenuAbility {
    short unk00;
    short unk02;                    /* 0x02 */
    float level;                    /* 0x04 */
};

struct MenuPage {
    int column;                     /* 0x00 */
    int row;                        /* 0x04 */
    int rows;                       /* 0x08 */
    int top;                        /* 0x0c first row on show */
    int count;                      /* 0x10 */
    int Column() const { return column; }
    int Row() const { return row; }
};

/* The pages of characters and items on the screen. */
struct MenuPanel {
    char pad00[0xf1];
    unsigned char ready;            /* 0xf1 */
};

struct MenuView {
    char pad0000[0x164d];
    unsigned char turned;           /* 0x164d the page has turned */
    char pad164e[0x2878 - 0x164e];
    MenuPanel *panel;               /* 0x2878 */
};

/* The character shown beside the list. */
struct MenuPreview {
    char pad00[0x40];
    unsigned char unk40;            /* 0x40 */
    char pad41[0x50 - 0x41];
    int loadedParts;                /* 0x50 */
    char pad54[0x59 - 0x54];
    unsigned char shown;            /* 0x59 */
};

struct MenuCard;

struct MenuSlot {
    int id;                         /* 0x00 */
};

struct MenuSlotVec {
    MenuSlot **data;
    unsigned size;
    unsigned cap;
    MenuSlot *&operator[](unsigned i) { return data[i]; }
};

struct MenuIntVec {
    int *data;
    unsigned size;
    unsigned cap;
    int &operator[](unsigned i) { return data[i]; }
};

struct CharacterMenu {
    char pad000[0x3c];
    unsigned char teamPlay;         /* 0x03c the second list is on show */
    unsigned char entered;          /* 0x03d */
    unsigned char unk03e;           /* 0x03e */
    unsigned char fixedPair;        /* 0x03f */
    unsigned char unk040;
    char pad041;
    unsigned char hasPartner;       /* 0x042 another player chooses too */
    unsigned char quickItems;       /* 0x043 */
    unsigned char keepOutfit;       /* 0x044 */
    char pad045;
    unsigned char keepAbility;      /* 0x046 */
    char pad047;
    int saveResult;                 /* 0x048 */
    unsigned char asksQuit;         /* 0x04c */
    char pad04d;
    unsigned char unk04e;           /* 0x04e */
    unsigned char unk04f;           /* 0x04f */
    char pad050[4];
    int unk054;                     /* 0x054 index of a player whose character goes when unk04e is set */
    int unk058;                     /* 0x058 the same for unk04f */
    unsigned char hands[2];         /* 0x05c of the player and the partner */
    unsigned char showNotice;       /* 0x05e */
    char pad05f;
    char cursor[4];                 /* 0x060 */
    char teamCursor[4];             /* 0x064 */
    unsigned char changed;          /* 0x068 */
    char pad069[3];
    int phase;                      /* 0x06c */
    int state;                      /* 0x070 */
    int nextState;                  /* 0x074 */
    int result;                     /* 0x078 */
    int wait;                       /* 0x07c */
    int unk080;
    char pad084[0x8c - 0x84];
    int failedState;                /* 0x08c */
    char pad090[4];
    unsigned char canLeave;         /* 0x094 */
    unsigned char canGoBack;        /* 0x095 */
    unsigned char leaving;          /* 0x096 */
    char hostName[0xfc - 0x97];     /* 0x097 */
    int stamina[15];                /* 0x0fc of each character */
    char pad138[0x174 - 0x138];
    MenuView *view;                 /* 0x174 */
    MenuPreview *preview;           /* 0x178 */
    MenuCard *card;                 /* 0x17c */
    unsigned repeat[6];             /* 0x180 */
    int kind;                       /* 0x198 */
    int frame;                      /* 0x19c */
    int delay;                      /* 0x1a0 */
    MenuIntVec unk1a4;              /* 0x1a4 */
    MenuIntVec unk1b0;
    MenuIntVec unk1bc;
    MenuIntVec unk1c8;
    MenuSlotVec *slots;             /* 0x1d4 */
    MenuIntVec unk1d8;
    MenuItemVec items1;             /* 0x1e4 one for each number in unk1d8 */
    MenuIntVec unk1f0;
    MenuItemVec items2;             /* 0x1fc one for each number in unk1f0 */
    MenuIntVec unk208;
    char unk214[0x30];              /* 0x214 */
    char unk244[0x30];              /* 0x244 */
    char table[0x2a4 - 0x274];      /* 0x274 times of the menu */
    char cardData[0x78];            /* 0x2a4 */
    char unk31c[0xcc];              /* 0x31c */
    MenuAbility *(*GetAbility)(int id); /* 0x3e8 */
    void *(*GetOutfit)(int id, int costume); /* 0x3ec */
    char message[0x4f0 - 0x3f0];    /* 0x3f0 */
    MenuList list;                  /* 0x4f0 */
    MenuList teamList;              /* 0x514 */
    MenuList *shown;                /* 0x538 */
    void (*SetCharacter)(int id);   /* 0x53c */
    int (*GetCharacter)();          /* 0x540 */
    void (*SetSlot)(int id, int slot); /* 0x544 */
    int (*GetVoice)(int id);        /* 0x548 */
    void (*SetCostume)(int id, int costume); /* 0x54c */
    int (*GetCostume)(int id);      /* 0x550 */
    void (*SetShown)(int id);       /* 0x554 */
    int (*GetShown)();              /* 0x558 */
    char *shownCursor;              /* 0x55c */
    char pad560[4];
    int slot;                       /* 0x564 */
    int slotPage;                   /* 0x568 */
    int partnersReady;              /* 0x56c */
    char pad570[4];
    int askedState;                 /* 0x574 the state the question came from */
    int leaveFrames;                /* 0x578 */
    int returnState;                /* 0x57c */
    int partnerFrames;              /* 0x580 */
    char pad584[4];
    int bonus[5];                   /* 0x588 */
    unsigned char outfitSaved;      /* 0x59c */
    char pad59d;
    unsigned short outfit[4];       /* 0x59e */
    char pad5a6[0x5aa - 0x5a6];
    unsigned short savedOutfit[4];  /* 0x5aa */
    char pad5b2[0x5b8 - 0x5b2];
    int tab;                        /* 0x5b8 */
    char pad5bc[4];
    MenuIntVec tabKinds;            /* 0x5c0 */
    MenuPage pages[5];              /* 0x5cc */
    char pad630[4];
    int bonusSound;                 /* 0x634 */
    unsigned char groupClash[3];    /* 0x638 parts of the outfit that the new one does not go with */

    bool TeamIsOpen() const { return unk03e && entered; }
    int SlotPage() const { return slotPage; }
    int Tab() const { return tab; }
    /* The item slots of the character shown. */
    MenuSlotVec &Slots() const
    {
        ASSERT(slots, SLOTS_TEXT, MANAGER_FILE, 6423);
        return *slots;
    }
};

#endif
