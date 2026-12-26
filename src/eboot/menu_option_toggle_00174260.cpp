/* HSTMATCH module=EBOOT.BIN start=0x00174260 end=0x001744b0 symbol=FUN_00174260 lang=c++ */
/* Reconstruction by an AI agent (lane p3, Claude Sonnet 5.6) from the disassembly, from an earlier draft of lane fm8 (decompiler-style pseudocode), rewritten against the disassembly; exact match verified; names and types await human review. */

#define ITEM_COUNT 15
#define OPTION_SOUND 3                       /* played when an option is switched */

struct Settings {
    char pad0000[0x1025];
    unsigned char item_state[ITEM_COUNT];    /* 0x1025 */
};

struct Preview;
struct PreviewView;
struct InfoPanel;

/* One option of the menu. */
struct OptionRow {
    int group;                               /* 0x00 */
    int choice;                              /* 0x04 */
    int unk08;
    int label;                               /* 0x0c */
    int unk10;
};

/* The options the menu switches on and off. */
struct OptionFlags {
    unsigned char unk00[8];
    unsigned char first;                     /* 0x08 */
    unsigned char second;                    /* 0x09 */
    unsigned char third;                     /* 0x0a */
};

struct OptionMenu {
    char pad000[0x174];
    PreviewView *view;                       /* 0x174 */
    InfoPanel *panel;                        /* 0x178 */
    char pad17c[0x550 - 0x17c];
    int (*entry_of)(int item);               /* 0x550 */
    char pad554[4];
    int (*current_item)(void);               /* 0x558 */
    char pad55c[0x59e - 0x55c];
    OptionFlags flags;                       /* 0x59e */
    char pad5a9[0x5b8 - 0x5a9];
    int cursor;                              /* 0x5b8 */
    char pad5bc[0x5cc - 0x5bc];
    OptionRow row[1];                        /* 0x5cc */
};

extern "C" {
extern int DAT_0034179c;                     /* the menu's sound bank */
Preview *FUN_0017947c(OptionMenu *menu, int group, int choice);
Preview *FUN_0017951c(OptionMenu *menu, int cursor);
Settings *FUN_0016bb88(void);
int FUN_001b1c44(int *bank, int sound);    /* plays a sound of the bank */
void FUN_00186a2c(PreviewView *view, int cursor, int label, Preview *preview);
void FUN_0017d728(InfoPanel *panel, int entry, bool first);
void FUN_0017d7ac(InfoPanel *panel, int entry, bool second, bool third, unsigned char special);
}

/* Switches the option under the cursor and shows the result. */
extern "C" void FUN_00174260(OptionMenu *self, int by_cursor)
{
    Preview *preview;

    if (by_cursor != 0) {
        preview = FUN_0017951c(self, self->cursor);
    } else {
        preview = FUN_0017947c(self, self->row[self->cursor].group, self->row[self->cursor].choice);
    }
    OptionFlags *flags = &self->flags;
    unsigned char special = 0;
    int item = self->current_item();
    Settings *settings = FUN_0016bb88();
    int state;                               /* items outside the table count as 1 */

    if (item >= 0 && item < ITEM_COUNT) {
        state = settings->item_state[item];
    } else {
        state = 1;
    }
    if (state == 2) {
        special = 1;
    }

    switch (self->cursor) {
    case 0:
        FUN_001b1c44(&DAT_0034179c, OPTION_SOUND);
        flags->first ^= 1;
        FUN_00186a2c(self->view, self->cursor, self->row[self->cursor].label, preview);
        FUN_0017d728(self->panel, self->entry_of(self->current_item()), flags->first != 0);
        break;
    case 2:
        FUN_001b1c44(&DAT_0034179c, OPTION_SOUND);
        flags->second ^= 1;
        FUN_00186a2c(self->view, self->cursor, self->row[self->cursor].label, preview);
        FUN_0017d7ac(self->panel, self->entry_of(self->current_item()), flags->second != 0, flags->third != 0, special);
        break;
    case 3:
        FUN_001b1c44(&DAT_0034179c, OPTION_SOUND);
        flags->third ^= 1;
        FUN_00186a2c(self->view, self->cursor, self->row[self->cursor].label, preview);
        FUN_0017d7ac(self->panel, self->entry_of(self->current_item()), flags->second != 0, flags->third != 0, special);
        break;
    }
}
